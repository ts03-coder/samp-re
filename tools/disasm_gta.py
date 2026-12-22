# Disassembles gta_sa.exe: python -P tools/disasm_gta.py <addr> [number of instructions]
import sys, pefile
from capstone import *
P = pefile.PE(r'D:\Games\GTA_San_Andreas\gta_sa.exe')
base = P.OPTIONAL_HEADER.ImageBase
img = P.get_memory_mapped_image()
md = Cs(CS_ARCH_X86, CS_MODE_32)
start = int(sys.argv[1], 16)
n = int(sys.argv[2]) if len(sys.argv) > 2 else 20
for i in md.disasm(img[start - base:start - base + n * 16], start):
    print('%08x  %-8s %s' % (i.address, i.mnemonic, i.op_str))
    n -= 1
    if n <= 0: break
