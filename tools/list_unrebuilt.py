# Live own functions that aren't rebuilt yet, by refined boundaries (int3 padding + push of code) instead of the Ghidra export.
# Roots: all samp-re hooks, DllMain, code pointers in data (vtables). usage: python -P tools/list_unrebuilt.py
exec(open('tools/samp_db.py').read())
import glob,re,struct,bisect
hooked=set()
for p in glob.glob('samp-re/src/**/*.cpp',recursive=True):
    for m in re.finditer(r'RH_(?:FN|METHOD)\(\s*"[^"]+"\s*,\s*0x([0-9A-Fa-f]{8})',open(p,encoding='utf-8').read()): hooked.add(int(m.group(1),16)-base)
LIB='--lib' in sys.argv
if LIB:
    # The Ghidra export and int3 boundaries miss RakNet functions (padded with nops), so call targets and code pointers
    # in consecutive vtable slots (of vtables that code refers to) are added as function starts.
    code=[(s.VirtualAddress,s.VirtualAddress+s.Misc_VirtualSize) for s in P.sections if s.Characteristics & 0x20]
    def incode(v): return any(a<=v<b for a,b in code)
    for r,sz,m,o in insns:
        if m=='call' and o.startswith('0x10'):
            t=int(o,16)-base
            if incode(t): _fs.add(t)
        for h in re.findall(r'0x10[0-9a-f]{6}',o):
            t=int(h,16)-base
            if incode(t) or not (0xE0000<=t<0x120000): continue
            k=t; n=0
            while n<512:
                d=img[k:k+4]
                if len(d)<4: break
                v=struct.unpack('<I',d)[0]-base
                if not incode(v) or not (v in _fs or v in hooked or img[v-1] in (0xCC,0x90,0xC3) or img[v-3]==0xC2): break
                _fs.add(v); k+=4; n+=1
fs=sorted(set(funcs)|_fs)
def owner(r):
    k=bisect.bisect_right(fs,r)-1; return fs[k] if k>=0 else None
# edges from instructions
edges={}
for r,sz,m,o in insns:
    f=owner(r)
    for h in re.findall(r'0x10[0-9a-f]{6}',o):
        t=int(h,16)-base
        if t in _fs or t in hooked: edges.setdefault(f,set()).add(owner(t) if owner(t)==t else t)
# data refs: dwords in non-code sections pointing to function starts (vtables)
dataref=set()
for s in P.sections:
    if s.Characteristics & 0x20: continue
    a=s.VirtualAddress; d=img[a:a+s.Misc_VirtualSize]
    for i in range(0,len(d)-3,4):
        v=struct.unpack('<I',d[i:i+4])[0]-base
        if v in _fs: dataref.add(v)
own=[(0x1000,0x1F100),(0x5F900,0x75750),(0x9C000,0xC64F8)]
if LIB:
    # RakNet: live library functions that aren't rebuilt. The library's vtables aren't roots (classes like
    # CommandParserInterface are never created); a method is live only if live code (a ctor) refers to its vtable.
    code=[(s.VirtualAddress,s.VirtualAddress+s.Misc_VirtualSize) for s in P.sections if s.Characteristics & 0x20]
    def incode(v): return any(a<=v<b for a,b in code)
    for r,sz,m,o in insns:
        for h in re.findall(r'0x10[0-9a-f]{6}',o):
            t=int(h,16)-base
            if incode(t): continue
            k=t; n=0
            while n<512:
                d=img[k:k+4]
                if len(d)<4: break
                v=struct.unpack('<I',d)[0]-base
                if v not in _fs: break
                edges.setdefault(owner(r),set()).add(v); k+=4; n+=1
skip=[(0xB7E0,0xE000),(0xB82D0,0xC4370)]
def isown(f): return any(a<=f<b for a,b in own) and not any(a<=f<b for a,b in skip)
ownr=[(0x1000,0x1F100),(0x5F900,0x75750),(0x9C000,0xC64F8)]
roots=set(hooked)|{0xC5950-0,0xC5B00}|{v for v in dataref if (isown(v) if not LIB else any(a<=v<b for a,b in ownr))}
if LIB: own=[(0x1F000,0x5F900)]
live=set(); st=list(roots)
while st:
    f=st.pop()
    if f in live: continue
    live.add(f)
    for t in edges.get(f,()): 
        if t not in live: st.append(t)
todo=sorted(f for f in live if isown(f) and f not in hooked)
print(len(todo))
for f in todo:
    k=fs.index(f); sz=(fs[k+1]-f) if k+1<len(fs) else 0
    print('%08x %5d %s'%(f+base,sz,'D' if f in dataref else ''))
