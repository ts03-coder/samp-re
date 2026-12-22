exec(open('tools/samp_db.py').read())
import csv
names={}
for l in open('ghidra/symbols.csv',encoding='utf-8'):
    a=l.split(';'); names[int(a[0],16)]=a[1]
lo,hi=int(sys.argv[1],16)-base,int(sys.argv[2],16)-base
fl=[f for f in funcs if lo<=f<hi]
for i,f in enumerate(fl):
    print("%08x %5d %s"%(f+base,(fl[i+1] if i+1<len(fl) else hi)-f,names.get(f+base,'')))
