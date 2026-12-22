exec(open('tools/samp_db.py').read())
names={}
for l in open('ghidra/symbols.csv',encoding='utf-8'):
    a=l.split(';'); names[int(a[0],16)]=a[1]
lo,hi=int(sys.argv[1],16)-base,int(sys.argv[2],16)-base
k=bisect.bisect_left(addrs,lo)
for r,sz,m,o in insns[k:]:
    if r>=hi: break
    if m=='int3': continue
    ex=''
    for tok in re.findall(r'0x[0-9a-f]+',o):
        v=int(tok,16)
        if v in names: ex+=' ; '+names[v]
        elif base<=v<base+0xe5000 and P.get_section_by_rva(v-base) and P.get_section_by_rva(v-base).Name.startswith(b'.rdata'):
            s=cstr(v-base,60)
            if len(s)>2 and s.isprintable(): ex+=' ; "%s"'%s
    print("%08x  %s %s%s"%(r+base,m,o,ex))
