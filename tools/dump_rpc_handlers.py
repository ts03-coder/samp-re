"""Dumps RPC handlers for the reconstruction: pseudo-C + call sites with how ecx/arguments are set up.
python -P tools/dump_rpc_handlers.py [core|script|ID...] > out.txt
"""
import os, re, sys, json, bisect, pickle
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
db = pickle.load(open(os.path.join(ROOT, 'analysis', 'db.pkl'), 'rb'))
base, insns = db['base'], db['insns']; addrs = [i[0] for i in insns]
F = {int(j['ea'], 16): j for j in map(json.loads, open(os.path.join(ROOT, 'export', 'functions.jsonl'), encoding='utf-8'))}
S = {int(l.split(';')[0], 16): l.split(';')[1] for l in open(os.path.join(ROOT, 'ghidra', 'symbols.csv'), encoding='utf-8')}
import pefile
P = pefile.PE(os.path.join(ROOT, 'bin', 'samp.dll')); img = P.get_memory_mapped_image()
def cstr(v):
    s = img[v - base:v - base + 60].split(b'\0')[0]
    return s.decode('latin1') if len(s) >= 3 and all(32 <= c < 127 for c in s) else None

rpc = []
for l in open(os.path.join(ROOT, 'analysis', 'rpc_table.txt'), encoding='utf-8'):
    m = re.search(r'reg=(\w+) id=\s*(\d+) handler=(\w+)', l)
    rpc.append((int(m.group(2)), int(m.group(3), 16), int(m.group(1), 16)))
args = sys.argv[1:]
sel = []
for i, ea, reg in sorted(rpc):
    if not args or ('core' in args and reg == 0x10012100) or ('script' in args and reg == 0x1001D9E0) or str(i) in args:
        sel.append((i, ea))

DECL = re.compile(r'^\s*(undefined\d?|char|byte|int|uint\w*|ushort|short|float|bool|void \*(local|pv|puStack)|DWORD|float10|undefined4 \*|CPlayer\w* \*|CVehicle\w* \*|RakClient\w* \*)[^(=]*;$')
for i, ea in sel:
    j = F[ea]
    print('=' * 100)
    print('RPC %d  %s  %08x  size=%d' % (i, j['name'], ea, j['size']))
    for line in j['c'].splitlines():
        if not line.strip() or DECL.match(line) or 'ExceptionList' in line or 'puStack_' in line or 'local_4 = ' in line or 'uStack_1c' in line:
            continue
        print('  ' + line)
    print('  --- calls:')
    k = bisect.bisect_left(addrs, ea - base); end = ea - base + j['size'] + 8
    window = []
    for r, sz, m, o in insns[k:]:
        if r >= end: break
        if m == 'int3' or 'fs:[0]' in o: continue
        if m == 'call':
            tgt = S.get(int(o, 16), '') if o.startswith('0x') else o
            prep = [w for w in window[-6:] if re.search(r'\becx\b|push', w)]
            print('    %08x call %-40s <- %s' % (r + base, tgt or o, ' | '.join(prep)))
            window = []
        else:
            ann = ''
            for h in re.findall(r'0x(10[0-9a-f]{6})', o):
                v = int(h, 16)
                if v in S: ann = '{%s}' % S[v]
                elif cstr(v): ann = '"%s"' % cstr(v)
            window.append('%s %s%s' % (m, o, ann))
