import sys, pefile, struct, bisect, csv
p=pefile.PE('D:/samp.dll/bin/samp.dll'); m=p.get_memory_mapped_image()
# function starts from ghidra export via list_functions.py logic: reuse ghidra/functions? use symbols + fl
import subprocess
out=subprocess.run([sys.executable,'-P','tools/list_functions.py','10001000','100E5000'],capture_output=True,text=True).stdout.split('\n')
starts=[];names={}
for l in out:
    t=l.split()
    if len(t)>=2:
        a=int(t[0],16); starts.append(a); names[a]=' '.join(t[2:])
starts.sort()
targets=[int(x,16) for x in sys.argv[1:]]
res={t:set() for t in targets}
for i in range(0x1000,0xE5000):
    if m[i] in (0xE8,0xE9):
        d=0x10000000+i+5+struct.unpack('<i',m[i+1:i+5])[0]
        if d in res:
            a=0x10000000+i; k=bisect.bisect_right(starts,a)-1
            res[d].add(starts[k])
for t in targets:
    print('==',hex(t), ' '.join('%x(%s)'%(s,names.get(s,'')) for s in sorted(res[t])))
