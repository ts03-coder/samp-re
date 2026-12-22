import struct,sys
d=open('D:/samp.dll/bin/samp.dll','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; osz=struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,pe+24+osz+i*40) for i in range(ns)]
def rd(va):
    rva=va-0x10000000
    for n,vs,va_,rs,ro in secs:
        if va_<=rva<va_+max(vs,rs): return struct.unpack_from('<I',d,ro+rva-va_)[0]
va=int(sys.argv[1],16); n=int(sys.argv[2])
for i in range(n):
    x=rd(va+4*i); print('%3d +%03X %08X'%(i,4*i,x))
