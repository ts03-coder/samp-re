"""Is our own samp.dll complete: does every code address reachable from our sources lead to our implementation.

Reachable = addresses in samp-re/src plus code pointers in .rdata/.data objects that our code refers to (directly or through other data).
Prints `unresolved: N`, which has to be 0. Also looks for jmps that overlap each other.
"""
import bisect, glob, re, struct, sys, os
import pefile
os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
B, TEXT, DATA, END = 0x10000000, 0x10001000, 0x100E5000, 0x10271000
pe = pefile.PE('bin/samp.dll')
rd = lambda a: struct.unpack('<I', pe.get_data(a - B, 4))[0]
code = lambda a: TEXT <= a < DATA
hooks, refs = set(), {}
for p in glob.glob('samp-re/src/**/*.*', recursive=True):
    t = open(p, encoding='utf-8', errors='replace').read()
    hooks |= {int(m, 16) for m in re.findall(r'RH_\w+\(\s*"[^"]+",\s*(0x[0-9A-Fa-f]+)', t)}
    t = re.sub(r'//[^\n]*|/\*.*?\*/', '', t, flags=re.S)
    for m in re.findall(r'0x(10[0-2][0-9A-Fa-f]{5})\b', t):
        refs.setdefault(int(m, 16), p)
own = open('samp-re/standalone/Standalone.cpp', encoding='utf-8').read()
runtime = {int(a, 16) for a in re.findall(r'CRT\((0x[0-9A-F]+),', own)}
thunks = {int(a, 16): int(b, 16) for a, b in re.findall(r'\{(0x100[0-9A-F]{5}), (0x100[0-9A-F]{5})\}', own)}
assert len(runtime) > 40 and len(thunks) == 3
slots = {i.address for d in pe.DIRECTORY_ENTRY_IMPORT for i in d.imports}
jumps = {a for a in range(0x100C6000, 0x100C6B00) if pe.get_data(a - B, 2) == b'\xFF\x25' and rd(a + 2) in slots}
known = hooks | runtime | set(thunks) | jumps
relocs = sorted(e.rva + B for b in pe.DIRECTORY_ENTRY_BASERELOC for e in b.entries if e.type == 3)
value = {r: rd(r) for r in relocs}
bounds = sorted({a for a in [*refs, *value.values(), DATA] if DATA <= a < END})
data = [r for r in relocs if r >= DATA]
bad = {a: p for a, p in refs.items() if code(a) and a not in known}
bad |= {b: 'thunk' for b in thunks.values() if b not in known}
queue, seen = [a for a in refs if DATA <= a < END], set()
while queue:
    i = bisect.bisect_right(bounds, queue.pop()) - 1
    if i in seen:
        continue
    seen.add(i)
    lo, hi = bounds[i], bounds[i + 1] if i + 1 < len(bounds) else END
    for r in data[bisect.bisect_left(data, lo):bisect.bisect_left(data, hi)]:
        if code(value[r]):
            if value[r] not in known:
                bad.setdefault(value[r], f'data {r:#x}')
        elif DATA <= value[r] < END:
            queue.append(value[r])
# Copying a ttmath exception by value: it is in the tables, but there is no such catch (see raknet/TTMath.cpp).
for a in (0x100581B0, 0x10058250, 0x100C9910):
    bad.pop(a, None)
# CDownloader: only 0x10011B60 creates pDownloader and nobody calls it, so in R3-1 it is always 0.
for a in [a for a in bad if 0x1000CB00 <= a <= 0x1000D5E0]:
    bad.pop(a)
for a, p in sorted(bad.items()):
    print(hex(a), p)
order = sorted(hooks | runtime | set(thunks))
over = [(hex(a), hex(b)) for a, b in zip(order, order[1:]) if b - a < 5]
print('overlapping jumps:', len(over), over[:5])
print(f'unresolved: {len(bad)}   ({len(hooks)} functions, {len(runtime)} runtime, {len(jumps)} imports, {len(seen)} live data objects)')
sys.exit(bool(bad or over))
