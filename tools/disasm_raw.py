import pefile,sys
from capstone import *
P=pefile.PE('D:/samp.dll/bin/samp.dll');b=0x10000000;img=P.get_memory_mapped_image()
s,e=int(sys.argv[1],16),int(sys.argv[2],16)
md=Cs(CS_ARCH_X86,CS_MODE_32)
for i in md.disasm(img[s-b:e-b],s): print('%08x  %s %s'%(i.address,i.mnemonic,i.op_str))
