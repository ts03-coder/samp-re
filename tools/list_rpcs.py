exec(open("tools/samp_db.py").read())
import re, struct, collections
G={0x26e8dc:'NetGame',0x26e8c8:'Chat',0x26e8cc:'Input',0x26e8f4:'Game',0x26e898:'g898',0x26e894:'g894',0x26e8d0:'g8d0',0x26e8e4:'g8e4',0x26e8a0:'g8a0',0x26e8d8:'g8d8',0x26e890:'g890',0x26e8a4:'g8a4',0x26e8a8:'g8a8',0x26e8ac:'g8ac',0x26e8e8:'g8e8',0x26e8ec:'g8ec',0x26e8f0:'g8f0',0x26e8c0:'g8c0',0x26e8bc:'g8bc',0x26e870:'g870',0x26e888:'Device'}
regs=[]
for j in range(len(insns)-3):
    a,b,c,d = insns[j:j+4]
    if a[2]=='push' and b[2]=='push' and re.fullmatch(r'0x10[0-9a-f]{6}',a[3]) and re.fullmatch(r'0x10[0-9a-f]{6}',b[3]):
        h=int(a[3],16)-base; idv=int(b[3],16)-base
        if 0x1000<=h<0xe5000 and 0xe5000<=idv<0xfe000:
            for x in (c,d):
                if x[2]=='call' and x[3].endswith('+ 0x58]'):
                    regs.append((func_of(a[0]),struct.unpack('<I',img[idv:idv+4])[0],h)); break
def info(f):
    k=bisect.bisect_left(funcs,f); e=funcs[k+1] if k+1<len(funcs) else f+0x400
    j=bisect.bisect_left(addrs,f); gs=set(); ss=[]
    while j<len(insns) and insns[j][0]<e:
        for hx in re.findall(r'0x(10[0-9a-f]{6})', insns[j][3]):
            v=int(hx,16)-base
            if v in G: gs.add(G[v])
            elif 0xe5000<=v<0xfe000:
                s=cstr(v,40)
                if len(s)>=4 and s.isprintable(): ss.append(s)
        j+=1
    return sorted(gs), ss[:3], e-f
out=open('analysis/rpc_table.txt','w',encoding='utf-8')
for f,i,h in sorted(regs,key=lambda x:(x[0],x[1])):
    gs,ss,sz=info(h)
    out.write("reg=%08x id=%3d handler=%08x size=%5d globals=%s strings=%s\n"%(f+base,i,h+base,sz,",".join(gs),ss))
print(len(regs), collections.Counter("%08x"%(r[0]+base) for r in regs))
