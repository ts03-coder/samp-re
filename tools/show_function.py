"""Prints a function by address: python -P tools/show_function.py [-d] ADDR [ADDR...]
   by default the pseudo-C from export/functions.jsonl; -d adds the disassembly (capstone database analysis/db.pkl)."""
import sys, json, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = sys.argv[1:]; asm = '-d' in args; args = [a for a in args if a != '-d']
want = {int(a, 16) for a in args}
F = {}
for l in open(os.path.join(ROOT, 'export', 'functions.jsonl'), encoding='utf-8'):
    j = json.loads(l); ea = int(j['ea'], 16)
    if ea in want: F[ea] = j
if asm:
    os.chdir(ROOT); exec(open('tools/samp_db.py').read())
for ea in sorted(want):
    j = F.get(ea)
    if not j: print('// %08x: not a function in export' % ea); continue
    print('// ===== %08x %s size=%d callers=%s' % (ea, j['name'], j['size'], ','.join(j['callers'][:6])))
    print('\n'.join(l for l in j['c'].splitlines() if l.strip()))
    if asm:
        k = bisect.bisect_left(addrs, ea - base)
        for r, sz, m, o in insns[k:]:
            if r >= ea - base + j['size'] + 16 or (m == 'int3'): break
            print('    %08x  %s %s' % (r + base, m, o))
