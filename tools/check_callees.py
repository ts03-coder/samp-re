"""Compares calls: for every RH_* hook, takes the direct call targets of the original function (samp.dll's
own code, without the CRT and imports) and checks that the reconstruction calls each of them.

The reconstruction's body is expanded recursively: called functions (including inline wrappers and templates
from headers) are substituted, pooldesc::X becomes the ctor/dtor addresses, and a local object
`Class name;` counts as a call of its constructor and destructor.

python -P tools/check_callees.py        - problems only
python -P tools/check_callees.py -v     - all hooks
"""
import os, re, glob, json, sys, bisect, pickle, functools

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
verbose = '-v' in sys.argv

db = pickle.load(open(os.path.join(ROOT, 'analysis', 'db.pkl'), 'rb'))
base, insns = db['base'], db['insns']
addrs = [i[0] for i in insns]
size = {int(j['ea'], 16): j['size']
        for j in map(json.loads, open(os.path.join(ROOT, 'export', 'functions.jsonl'), encoding='utf-8'))}
# Thunks that are missing in the Ghidra export (otherwise the scan runs into the code next to them).
size.setdefault(0x100C5B00, 5)   # jmp DllMain, the entry point
size.setdefault(0x10063BB0, 5)   # jmp SHA1::Input(const unsigned char*) from Input(const char*)
SYM = {}
for line in open(os.path.join(ROOT, 'ghidra', 'symbols.csv'), encoding='utf-8'):
    p = line.split(';')
    SYM[int(p[0], 16)] = p[1]


FUNC_STARTS = sorted(size)


def orig_callees(ea):
    out = {}
    k = bisect.bisect_left(addrs, ea - base)
    end = ea - base + size.get(ea, 0x400) + 8
    nxt = bisect.bisect_right(FUNC_STARTS, ea)
    if nxt < len(FUNC_STARTS):
        end = min(end, FUNC_STARTS[nxt] - base)   # don't run into the next function
    for r, _sz, m, o in (insns[i] for i in range(k, len(insns))):   # without copying the rest of the list
        if r >= end:
            break
        if m == 'call' and re.fullmatch(r'0x10[0-9a-f]{6}', o):
            t = int(o, 16)
            if 0x10001000 <= t < 0x100C64F8 or 0x100DE810 <= t < 0x100E0544:   # the second range is Detours, which sits among the CRT
                out[t] = out.get(t, 0) + 1
    return out


def strip_comments(t):
    return re.sub(r'//[^\n]*', '', t)


SRC = {p: strip_comments(open(p, encoding='utf-8').read())
       for p in glob.glob(os.path.join(ROOT, 'samp-re', 'src', '**', '*.*'), recursive=True)
       if p.endswith(('.cpp', '.h'))}
ALL = '\n'.join(SRC.values())

KEYWORDS = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'static_cast', 'reinterpret_cast', 'catch'}
DEF_RE = re.compile(r'(~?\w+)\s*\(([^;{}()]|\([^;{}()]*\))*\)\s*(?:const\s*)?(?:->[^{;]*)?\{')


def block_from(text, i):
    depth = 0
    for j in range(i, len(text)):
        if text[j] == '{':
            depth += 1
        elif text[j] == '}':
            depth -= 1
            if depth == 0:
                return text[i:j + 1]
    return text[i:]


DEFS = {}
for m in DEF_RE.finditer(ALL):
    if m.group(1) in KEYWORDS:
        continue
    DEFS.setdefault(m.group(1), []).append(block_from(ALL, m.end() - 1))
POOLDESC = {m.group(1): m.group(0) for m in re.finditer(r'PoolDesc\s+(\w+)\s*\{[^}]*\}', ALL)}


ALIAS_TMPL = {}   # using Alias = Tmpl<Arg>; -> Tmpl
def _alias_scan():
    for _t in SRC.values():
        for _m in re.finditer(r'\busing\s+(\w+)\s*=\s*(\w+)\s*<', _t):
            ALIAS_TMPL[_m.group(1)] = _m.group(2)


def find_body(impl, prefer=None):
    cls, _, fn = impl.rpartition('::')
    tmpl = ALIAS_TMPL.get(cls.split('::')[-1]) if cls else None
    if tmpl:   # a method of a template instantiation: look inside `struct Tmpl {`
        for text in SRC.values():
            for sm in re.finditer(r'\bstruct\s+%s\b[^;{]*\{' % re.escape(tmpl), text):
                blk = block_from(text, sm.end() - 1)
                for m in re.finditer(r'(?<![:\w.>])' + re.escape(fn) + r'\s*\(', blk):
                    j = blk.find('{', m.end())
                    if j != -1 and ';' not in blk[m.end():j] and ')' in blk[m.end():j + 1]:
                        return block_from(blk, j)
    pats = [(re.escape(cls) + r'::' if cls else r'(?<![:\w])') + re.escape(fn) + r'\s*\(']
    if cls:  # defined inside namespace X { ... } without qualification
        pats.append(r'(?<![:\w.>])' + re.escape(fn) + r'\s*\(')
    order = ([prefer] if prefer else []) + [t for t in SRC.values() if t is not prefer]
    for pat in pats:
        for text in order:
            for m in re.finditer(pat, text):
                j = text.find('{', m.end())
                if j != -1 and ';' not in text[m.end():j] and ')' in text[m.end():j + 1]:
                    return block_from(text, j)
    return None


@functools.lru_cache(maxsize=None)
def called_names(t):
    """Pools (pooldesc::X) and names called in the text; the same body gets expanded for many hooks."""
    pools = [POOLDESC.get(pd, '') for pd in re.findall(r'pooldesc::(\w+)', t)]
    names = set(re.findall(r'(~?\w+)\s*(?:<[^<>;()]*>)?\s*\(', t))
    names |= set(re.findall(r'\bcall\s+([A-Za-z_]\w*)', t))   # calls from __asm in naked functions
    return pools, frozenset(names - KEYWORDS)


def expand(body, depth=4):
    """Breadth-first, so the result doesn't depend on set order (depth-first with a shared seen
    lost calls when a function was first met at the depth limit, depending on PYTHONHASHSEED)."""
    seen, parts, level = set(), [], [body]
    for d in range(depth + 1):
        parts += level
        names = set()
        for t in level:
            pools, called = called_names(t)
            parts += pools
            names |= called
        if d == depth:
            break
        names -= seen
        seen |= names
        level = [b for n in sorted(names) for b in DEFS.get(n, [])]
    return '\n'.join(parts)


# Hooks: address -> implementation. Constructors/destructors are hooked as Construct/Destruct,
# so a call counts if the body calls the implementing method and mentions its class.
HOOK_IMPL = {}
for _t in SRC.values():
    for _m in re.finditer(r'RH_(?:FN|METHOD)\(\s*"[^"]+"\s*,\s*0x([0-9A-Fa-f]{8})\s*,\s*&([\w:]+)\)', _t):
        HOOK_IMPL[int(_m.group(1), 16)] = _m.group(2)


def satisfied(t, sym, body):
    if '0x%08X' % t in body or '0x%08x' % t in body:
        return True
    impl = HOOK_IMPL.get(t)
    if impl:
        icls, _, ifn = impl.rpartition('::')
        # calling a method of the same class (this->Fn / Fn in a DataStructures.h template): the name is enough
        if icls and icls == CUR_CLS and re.search(r'\b%s\s*\(' % re.escape(ifn), body):
            return True
        if re.search(r'\b%s\s*\(' % re.escape(ifn), body) and (not icls or re.search(r'\b%s\b' % re.escape(icls.split('::')[-1]), body)):
            return True
        if re.search(r'\bcall\s+%s\b' % re.escape(ifn), body):   # __asm { call Fn } in a naked function
            return True
        if re.search(r'&[\w:]*\b%s\b' % re.escape(ifn), body):   # pointer to the implementation (called through a template)
            return True
    if not sym:
        return False
    cls, _, fn = sym.rpartition('::')
    fn = re.sub(r'\(.*\)$', '', fn)   # overloads in hook names: BitStream::BitStream(data)
    short = fn
    if fn.startswith('operator') and fn[8:] and not fn[8].isalnum():
        # comparison operator: `a == b` (the operand types aren't checked)
        op = fn[8:]
        return re.search(r'[^=!<>]\s*%s\s*[^=]' % re.escape(op), body) is not None
    cls_short = cls.split('::')[-1] if cls else ''
    if cls_short and fn in (cls_short, '~' + cls_short):
        # constructor/destructor: a local object of this class
        if re.search(r'\b%s\s+\w+\s*[;({]' % re.escape(cls_short), body):
            return True
    if re.search(r'&[\w:]*\b%s\b' % re.escape(short), body):  # pointer to a method (called through a template)
        return True
    return re.search(r'\b%s\s*(?:<[^<>;()]*>)?\s*\(' % re.escape(short), body) is not None


_alias_scan()
CUR_CLS = ''
problems = 0
for text in SRC.values():
    for m in re.finditer(r'RH_(?:FN|METHOD)\(\s*"([^"]+)"\s*,\s*0x([0-9A-Fa-f]{8})\s*,\s*&([\w:]+)\)', text):
        name, ea, impl = m.group(1), int(m.group(2), 16), m.group(3)
        CUR_CLS = impl.rpartition('::')[0]
        body = find_body(impl, text)
        if body is None:
            print('?? %-45s тело %s не найдено' % (name, impl))
            problems += 1
            continue
        full = expand(body)
        cal = orig_callees(ea)
        miss = ['%08x %s' % (t, SYM.get(t, '?')) for t in sorted(cal) if not satisfied(t, SYM.get(t, ''), full)]
        if miss:
            problems += 1
            print('!! %-45s нет вызовов: %s' % (name, ', '.join(miss)))
        elif verbose:
            print('OK %-45s %d целей' % (name, len(cal)))
print('проблем:', problems)
