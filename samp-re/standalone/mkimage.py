"""Prepares the compatibility area of our own samp.dll: a COFF object file and the import table.

  python mkimage.py <original samp.dll> <output folder>

The area has the same address layout as the 0.3.7-R3-1 image (RVA 0x1000–0x271000). ONLY .rdata and .data come from the original
(strings, vtables, constants, initial values of variables). None of the original's code is here: the .text range is filled with int3,
and Standalone.cpp puts in the jumps to our functions. The exception is the 6-byte import thunks `jmp [IAT]`, which we make ourselves.
"""
import bisect, hashlib, pathlib, struct, sys
import pefile

BASE, START, RDATA, END = 0x10000000, 0x1000, 0xE5000, 0x271000
THUNKS = (0xC6000, 0xC6B00)   # where the original's linker collected the import thunks
SHA1 = None

source, out = sys.argv[1], pathlib.Path(sys.argv[2])
pe = pefile.PE(source)
if (pe.OPTIONAL_HEADER.AddressOfEntryPoint, pe.FILE_HEADER.TimeDateStamp) != (0xCC4D0, 0x5C0B4243):
    sys.exit(f'{source}: this is not samp.dll 0.3.7-R3-1')

image = bytearray(b'\xCC' * (RDATA - START))
for s in pe.sections[1:3]:   # .rdata, .data
    image += bytes(s.VirtualAddress - START - len(image))
    image += s.get_data()[:s.Misc_VirtualSize]
image += bytes(END - START - len(image))

imports = [(d.dll.decode(), i.name.decode() if i.name else None, i.ordinal, i.address - BASE)
           for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports]
slots = {rva for *_, rva in imports}
relocs = [e.rva for b in pe.DIRECTORY_ENTRY_BASERELOC for e in b.entries if e.type == 3 and RDATA <= e.rva < END]
text = pe.get_data(THUNKS[0], THUNKS[1] - THUNKS[0])
for i in range(len(text) - 5):
    if text[i:i + 2] == b'\xFF\x25' and struct.unpack_from('<I', text, i + 2)[0] - BASE in slots:
        at = THUNKS[0] + i
        image[at - START:at - START + 6] = text[i:i + 6]
        relocs.append(at + 2)

# Pointers: DIR32 to the symbol at the start of the area, the offset stays in the data itself.
entries = b''
for rva in sorted(relocs):
    at = rva - START
    target = struct.unpack_from('<I', image, at)[0] - BASE
    assert START <= target < END, hex(rva)
    struct.pack_into('<I', image, at, target - START)
    entries += struct.pack('<IIH', at, 0, 6)
assert len(relocs) < 0xFFFF

name = b'_samp_image'
# The linker sorts .text$00 before the rest of .text, so the area starts exactly at RVA 0x1000, same as in the original.
flags = 0x20 | 0x20000000 | 0x40000000 | 0x00D00000   # CODE | EXECUTE | READ | ALIGN_4096BYTES
raw = 20 + 40
section = struct.pack('<8sIIIIIIHHI', b'.text$00', 0, 0, len(image), raw, raw + len(image), 0, len(relocs), 0, flags)
symbols = struct.pack('<IIIhHBB', 0, 4, 0, 1, 0, 2, 0)
header = struct.pack('<HHIIIHH', 0x14C, 1, 0, raw + len(image) + len(entries), 1, 0, 0)
strings = struct.pack('<I', 4 + len(name) + 1) + name + b'\0'
out.mkdir(parents=True, exist_ok=True)
(out / 'image.obj').write_bytes(header + section + bytes(image) + entries + symbols + strings)

lines = []
for dll, fn, ordinal, rva in imports:
    lines.append(f'{{"{dll}", {chr(34) + fn + chr(34) if fn else f"MAKEINTRESOURCEA({ordinal})"}, 0x{rva:X}}},')
(out / 'imports.inc').write_text('\n'.join(lines) + '\n')
# Libraries that aren't in the Windows SDK are linked statically, so that the system loader loads them before DllMain.
for dll, symbol in (('BASS.dll', 'BASS_Init'), ('d3dx9_25.dll', 'D3DXCreateSprite')):
    (out / (dll.split('.')[0] + '.def')).write_text(f'LIBRARY {dll}\nEXPORTS\n  {symbol}\n')
print(f'{len(image):#x} bytes, {len(relocs)} pointers, {len(imports)} imports')
