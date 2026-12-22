"""Collects names from the samp-re sources and merges them into ghidra/symbols.csv.

Sources (the code is the single source of truth):
  * RH_FN/RH_METHOD("Name", 0xADDR, ...)             -> rebuilt functions
  * Method() { ... samp::Thiscall/Cdecl<..>(0xADDR ... -> wrappers around the original (Class::Method)
  * PoolDesc {off, size, ctor, dtor}                  -> CXxxPool::CXxxPool / ~CXxxPool
  * inline constexpr uintptr_t name = 0xADDR (in .data) -> data labels

Lines added to symbols.csv by hand are kept unless the code covers the same address.
python -P tools/sync_symbols.py
"""
import os, re, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'samp-re', 'src')
CSV = os.path.join(ROOT, 'ghidra', 'symbols.csv')

gen = {}  # addr -> (name, kind, comment)

def put(addr, name, kind, comment='', prio=1):
    if not (0x10001000 <= addr < 0x10280000):
        return
    old = gen.get(addr)
    if old is None or prio > old[3]:
        gen[addr] = (name, kind, comment, prio)

wrap_re = re.compile(r'(~?\w+)\s*\([^;{}\n]*\)\s*(?:const\s*)?\{\s*(?:return\s+)?(?:samp::)?(Thiscall|Cdecl|Stdcall)<[^>]*>\(\s*0x([0-9A-Fa-f]{8})', re.S)
for path in glob.glob(os.path.join(SRC, '**', '*.*'), recursive=True):
    if not path.endswith(('.h', '.cpp')):
        continue
    raw = open(path, encoding='utf-8').read()
    # comments become spaces of the same length, so that positions don't shift
    text = re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), raw)
    for m in re.finditer(r'RH_(?:FN|METHOD)\(\s*"([^"]+)"\s*,\s*0x([0-9A-Fa-f]{8})', text):
        put(int(m.group(2), 16), m.group(1), 'func', 'samp-re: reversed', prio=3)
    # Scopes follow the real nesting of braces:
    # a class/struct/namespace X { ... } header opens a scope at its '{' and closes it at the matching '}'.
    opens = {}  # position of '{' -> scope name
    for sm in re.finditer(r'\b(class|struct|namespace)\s+([\w:]+)[^;{()]*\{', text):
        sc = sm.group(2)
        if sc.startswith('samp::'): sc = sc[len('samp::'):]
        sc = sc.replace('::orig', '')
        sc = {'raknet': 'RakNet', 'msvc71': 'std', 'string': 'std::string'}.get(sc, sc)
        opens[sm.end() - 1] = sc
    scope_at = []   # (position, current scope) wherever it changes
    stack = []      # (name or None, depth)
    depth = 0
    for i, ch in enumerate(text):
        if ch == '{':
            depth += 1
            if i in opens:
                stack.append((opens[i], depth))
                scope_at.append((i, list(stack)))
        elif ch == '}':
            if stack and stack[-1][1] == depth:
                stack.pop()
                scope_at.append((i, list(stack)))
            depth -= 1

    def scope_of(pos):
        st = []
        for p, s_ in scope_at:
            if p < pos: st = s_
            else: break
        names = [n for n, _ in st if n not in ('samp', 'addr', 'orig')]
        return names[-1] if names else None

    for wm in wrap_re.finditer(text):
        sc = scope_of(wm.start())
        name = wm.group(1)
        if name in ('if', 'for', 'while', 'switch', 'return', 'else', 'catch'):
            continue  # `if (x) samp::Thiscall(...)` isn't a wrapper definition
        full = '%s::%s' % (sc, name) if sc else name
        put(int(wm.group(3), 16), full, 'func', 'samp-re wrapper', prio=2)
    for m in re.finditer(r'PoolDesc\s+(\w+)\s*\{\s*0x[0-9A-Fa-f]+,\s*0x[0-9A-Fa-f]+,\s*0x([0-9A-Fa-f]{8}),\s*0x([0-9A-Fa-f]{8})\}', text):
        cls = 'C%sPool' % m.group(1)
        put(int(m.group(2), 16), '%s::%s' % (cls, cls), 'func', 'pool ctor', prio=2)
        put(int(m.group(3), 16), '%s::~%s' % (cls, cls), 'func', 'pool dtor', prio=2)
    for m in re.finditer(r'inline\s+constexpr\s+uintptr_t\s+(\w+)\s*=\s*0x([0-9A-Fa-f]{8});\s*(?://\s*(.*))?', raw):
        a = int(m.group(2), 16)
        if a >= 0x100FE000:
            put(a, 'g_' + m.group(1), 'data', (m.group(3) or '').strip(), prio=2)
    for m in re.finditer(r'Var<[^>]+>\(\s*0x([0-9A-Fa-f]{8})\s*\)', text):
        put(int(m.group(1), 16), 'g_%08X' % int(m.group(1), 16), 'data', 'used by samp-re', prio=0)

manual = {}
if os.path.exists(CSV):
    for line in open(CSV, encoding='utf-8'):
        p = line.rstrip('\n').split(';', 3)
        if len(p) >= 3:
            manual[int(p[0], 16)] = (p[1], p[2], p[3] if len(p) > 3 else '')

# outdated names from the first analysis
RENAME = {'NetGame::': 'CNetGame::', 'Chat::': 'CChat::', 'Input::': 'CInput::', 'LocalPlayer::': 'CLocalPlayer::'}
out = {}
for a, (n, k, c) in manual.items():
    for old, new in RENAME.items():
        if n.startswith(old):
            n = new + n[len(old):]
    if n == 'BitStream::InitSamp': n = 'InitSamp'
    if n.endswith('::if'):
        continue  # left over from when `if (...) samp::Thiscall` was parsed wrong
    if n.startswith('Packet::'):
        continue  # covered by CNetGame::Packet_*
    out[a] = (n, k, c)
for a, (n, k, c, _) in gen.items():
    out[a] = (n, k, c)

with open(CSV, 'w', encoding='utf-8') as f:
    for a in sorted(out):
        n, k, c = out[a]
        f.write('%08x;%s;%s;%s\n' % (a, n, k, c.replace(';', ',')))
print('symbols:', len(out), '(from code:', len(gen), ')')
