import sys, pickle, bisect, pefile, re
db = pickle.load(open('analysis/db.pkl','rb')); base=db['base']
P = pefile.PE('bin/samp.dll'); img = P.get_memory_mapped_image()
funcs = sorted(db['calls']); insns = db['insns']; addrs=[i[0] for i in insns]
def func_of(r):
    k = bisect.bisect_right(funcs, r)-1
    return funcs[k] if k>=0 else None
def cstr(rva, n=80):
    s = img[rva:rva+n].split(b'\0')[0]; return s.decode('latin1')
def dis(rva, n=20):
    k = bisect.bisect_left(addrs, rva)
    for r,sz,m,o in insns[k:k+n]: print("  %08x  %s %s" % (r+base, m, o))
# refine function starts: call targets + pushed code ptrs + addresses after int3 padding
_fs=set(funcs)
for _j in range(1,len(insns)):
    _r,_s,_m,_o=insns[_j]
    if insns[_j-1][2]=='int3' and _m!='int3': _fs.add(_r)
    if _m=='push' and _o.startswith('0x10'):
        _v=int(_o,16)-base
        if 0x1000<=_v<0xe5000: _fs.add(_v)
funcs=sorted(_fs)
