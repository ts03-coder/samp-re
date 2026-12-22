import sys, pefile, math, collections
p = pefile.PE(sys.argv[1])
fh, oh = p.FILE_HEADER, p.OPTIONAL_HEADER
print("Machine %#x TimeDateStamp %#x" % (fh.Machine, fh.TimeDateStamp))
import datetime; print("Built:", datetime.datetime.utcfromtimestamp(fh.TimeDateStamp))
print("ImageBase %#x EP RVA %#x SizeOfImage %#x Subsystem %d DllChars %#x" % (oh.ImageBase, oh.AddressOfEntryPoint, oh.SizeOfImage, oh.Subsystem, oh.DllCharacteristics))
print("Linker %d.%d" % (oh.MajorLinkerVersion, oh.MinorLinkerVersion))
def ent(d):
    if not d: return 0
    c = collections.Counter(d); n=len(d)
    return -sum(v/n*math.log2(v/n) for v in c.values())
for s in p.sections:
    print("%-8s VA %#08x VS %#08x RS %#08x ent %.2f ch %#x" % (s.Name.rstrip(b'\0').decode(errors='replace'), s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData, ent(s.get_data()), s.Characteristics))
for i,d in enumerate(oh.DATA_DIRECTORY):
    if d.VirtualAddress: print("DIR", d.name, hex(d.VirtualAddress), hex(d.Size))
if hasattr(p,'DIRECTORY_ENTRY_IMPORT'):
    for e in p.DIRECTORY_ENTRY_IMPORT:
        print("IMPORT", e.dll.decode(), len(e.imports))
        for i in e.imports: print("   ", hex(i.address), i.name.decode() if i.name else "ord%d"%i.ordinal)
if hasattr(p,'DIRECTORY_ENTRY_EXPORT'):
    for e in p.DIRECTORY_ENTRY_EXPORT.symbols: print("EXPORT", e.ordinal, e.name, hex(e.address))
if hasattr(p,'DIRECTORY_ENTRY_DEBUG'):
    for d in p.DIRECTORY_ENTRY_DEBUG:
        if d.entry: print("DEBUG", d.entry)
if hasattr(p,'VS_FIXEDFILEINFO'):
    for fi in getattr(p,'FileInfo',[]):
        for x in fi:
            for st in getattr(x,'StringTable',[]):
                for k,v in st.entries.items(): print("VER", k.decode(), v.decode())
if hasattr(p,'DIRECTORY_ENTRY_TLS'): print("TLS callbacks at", hex(p.DIRECTORY_ENTRY_TLS.struct.AddressOfCallBacks))
