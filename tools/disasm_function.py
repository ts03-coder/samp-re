"""Compact disassembly of a function without the BitStream prologue: python -P tools/disasm_function.py ADDR [from_off]"""
import sys, os, re, json, bisect, pickle
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
db = pickle.load(open(os.path.join(ROOT, 'analysis', 'db.pkl'),'rb')); base=db['base']; insns=db['insns']; addrs=[i[0] for i in insns]
F={int(j['ea'],16):j for j in map(json.loads,open(os.path.join(ROOT,'export','functions.jsonl'),encoding='utf-8'))}
S={int(l.split(';')[0],16):l.split(';')[1] for l in open(os.path.join(ROOT,'ghidra','symbols.csv'),encoding='utf-8')}
NAMES={0x1001f270:'ReadBits',0x1001f760:'Read',0x100080b0:'ReadBit',0x1001f100:'BS()',0x1001f190:'~BS'}
for a in sys.argv[1:]:
    ea=int(a,16); j=F[ea]; k=bisect.bisect_left(addrs,ea-base); end=ea-base+j['size']+4
    print('== %08x %s'%(ea,j['name']))
    for r,sz,m,o in insns[k:]:
        if r>=end: break
        if m=='int3' or 'fs:[0]' in o: continue
        ann=''
        if m=='call' and o.startswith('0x'):
            t=int(o,16); ann='  ; '+NAMES.get(t,S.get(t,''))
        else:
            for h in re.findall(r'0x(10[0-9a-f]{6})',o):
                v=int(h,16)
                if v in S: ann='  {%s}'%S[v]
        print('%05x %s %s%s'%(r+base&0xfffff,m,o,ann))
