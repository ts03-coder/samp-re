import sys, pefile, pickle, bisect, collections
from capstone import *
from capstone.x86 import *
p = pefile.PE(sys.argv[1]); base = p.OPTIONAL_HEADER.ImageBase
img = p.get_memory_mapped_image()
text = [s for s in p.sections if s.Name.startswith(b'.text')][0]
ts, te = text.VirtualAddress, text.VirtualAddress+text.Misc_VirtualSize
md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True; md.skipdata = True
insns = []  # (rva, size, mnem, opstr)
xrefs = collections.defaultdict(list)   # target rva -> [from rva]
calls = collections.Counter()
lo, hi = base, base+p.OPTIONAL_HEADER.SizeOfImage
code = img[ts:te]
for i in md.disasm(code, base+ts):
    rva = i.address-base
    insns.append((rva, i.size, i.mnemonic, i.op_str))
    if i.mnemonic == '.byte': continue
    for op in i.operands:
        v = None
        if op.type == X86_OP_IMM: v = op.imm & 0xffffffff
        elif op.type == X86_OP_MEM and op.mem.base == 0: v = op.mem.disp & 0xffffffff
        if v is not None and lo <= v < hi:
            xrefs[v-base].append(rva)
            if i.mnemonic == 'call' and op.type == X86_OP_IMM: calls[v-base]+=1
pickle.dump(dict(insns=insns, xrefs=dict(xrefs), calls=calls, base=base), open(sys.argv[2],'wb'))
print(len(insns), "insns", len(calls), "call targets")
