"""Which samp.dll functions are reachable: the call graph from export/functions.jsonl + references to functions from data
(vtables, callbacks, tables) and from code (push/mov imm). The roots are the entry point, the exports and every function
that something other than its own code refers to. Prints live functions that aren't rebuilt yet,
grouped by region (between the rebuilt ones), and dead blocks.
python -P tools/liveness.py [--dead]"""
import json, os, re, glob, struct, sys, bisect
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
P = pefile.PE(os.path.join(ROOT, 'bin', 'samp.dll'))
base = P.OPTIONAL_HEADER.ImageBase
img = P.get_memory_mapped_image()
F = {}
for l in open(os.path.join(ROOT, 'export', 'functions.jsonl'), encoding='utf-8'):
    j = json.loads(l)
    F[int(j['ea'], 16)] = j
starts = sorted(F)
def owner(a):
    k = bisect.bisect_right(starts, a) - 1
    if k < 0: return None
    s = starts[k]
    return s if a < s + max(F[s]['size'], 1) else None
# call edges
edges = {ea: set() for ea in F}
for ea, j in F.items():
    for c in j.get('callees') or []:
        a = c.split('|')[0]
        if a.startswith('EXTERNAL'): continue
        t = int(a, 16)
        if t in F: edges[ea].add(t)
# pointer references: any dword in the image equal to the start of a function (except that start itself, which isn't a reference)
roots = set()
fset = set(F)
text = next(s for s in P.sections if s.Name.startswith(b'.text'))
md = Cs(CS_ARCH_X86, CS_MODE_32)
data_refs = []                      # (address in data, function)
code_imm = {}                       # imm32 value in code -> functions that contain it
for off in range(0, len(img) - 3):
    v = struct.unpack_from('<I', img, off)[0]
    src = off + base
    o = owner(src)
    if o is not None:
        code_imm.setdefault(v, set()).add(o)
    if v in fset:
        if o is None:
            data_refs.append((src, v))  # data (vtables, callback tables)
        else:
            edges[o].add(v)             # another function's code takes the address (push/mov imm)
# Reference from a pointer table (vtable): an edge from the code that takes the address of the table's start
# (a constructor); a table that no code refers to is a root.
for src, v in data_refs:
    s = src
    while struct.unpack_from('<I', img, s - 4 - base)[0] in fset and s - 4 not in code_imm: s -= 4
    users = code_imm.get(s)
    if users:
        for u in users: edges[u].add(v)
    else:
        roots.add(v)
# direct call/jmp rel32 from the raw .text bytes: catches thunks that are missing in the Ghidra export
# (for example, the CRT calls DllMain 0x100C5950 through jmp 0x100C5B00)
# A call from code outside known functions (a piece Ghidra didn't make into a function) is an edge from the pseudo node
# "start of this piece" (the end of the previous function aligned to 16); the pseudo node is live only if
# something refers to it.
t0 = text.VirtualAddress
def gap_start(a):
    k = bisect.bisect_right(starts, a) - 1
    if k < 0: return a
    e = starts[k] + max(F[starts[k]]['size'], 1)
    return (e + 15) & ~15
sites = []
for off in range(t0, t0 + text.Misc_VirtualSize - 5):
    if img[off] not in (0xE8, 0xE9): continue
    tgt = off + base + 5 + struct.unpack_from('<i', img, off + 1)[0]
    if t0 + base <= tgt < t0 + base + text.Misc_VirtualSize: sites.append((off + base, tgt))
pseudo = {gap_start(s) for s, t in sites if owner(s) is None}
for s, tgt in sites:
    if tgt not in fset and tgt not in pseudo: continue
    o = owner(s)
    src = o if o is not None else gap_start(s)
    if src != tgt: edges.setdefault(src, set()).add(tgt)
for p in pseudo:
    for u in code_imm.get(p, ()): edges[u].add(p)
roots.add(P.OPTIONAL_HEADER.AddressOfEntryPoint + base)
if hasattr(P, 'DIRECTORY_ENTRY_EXPORT'):
    for e in P.DIRECTORY_ENTRY_EXPORT.symbols: roots.add(e.address + base)
roots = {r for r in roots if r in F}
# walk the graph
live = set()
stack = list(roots)
while stack:
    x = stack.pop()
    if x in live: continue
    live.add(x)
    stack.extend(edges.get(x, ()))
# rebuilt ones
done = set()
for p in glob.glob(os.path.join(ROOT, 'samp-re', 'src', '**', '*.cpp'), recursive=True):
    for m in re.finditer(r'RH_(?:FN|METHOD)\(\s*"[^"]+"\s*,\s*0x([0-9A-Fa-f]{8})', open(p, encoding='utf-8').read()):
        done.add(int(m.group(1), 16))
own = [ea for ea in starts if 0x10001000 <= ea < 0x100C6000]   # samp's own code (without the CRT/libraries at the end)
lim = int(sys.argv[sys.argv.index('--max') + 1], 16) if '--max' in sys.argv else 0x100E0000
own = [ea for ea in starts if 0x10001000 <= ea < lim]
todo = [ea for ea in own if ea in live and ea not in done]
dead = [ea for ea in own if ea not in live and ea not in done]
print('own funcs %d: reconstructed %d, live todo %d, dead (not reconstructed) %d' % (len(own), len([e for e in own if e in done]), len(todo), len(dead)))
def runs(lst):
    out = []
    for ea in lst:
        if out and ea - out[-1][-1] < 0x400: out[-1].append(ea)
        else: out.append([ea])
    return out
show = dead if '--dead' in sys.argv else todo
for r in runs(show):
    names = [F[e]['name'] for e in r]
    print('%08x-%08x %3d  %s' % (r[0], r[-1] + F[r[-1]]['size'], len(r), ', '.join(n for n in names[:4] if not n.startswith('FUN_')) or names[0]))
if '--list' in sys.argv:   # one function per line: address, size, name
    print('--- list ---')
    for ea in show: print('%08x %5d %s' % (ea, F[ea]['size'], F[ea]['name']))
