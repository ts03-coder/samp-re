"""Compares how rebuilt samp-re functions clean the stack (ret N) with the original.
python -P tools/check_abi.py"""
import re, os, glob, pefile, bisect
from capstone import *
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
md = Cs(CS_ARCH_X86, CS_MODE_32)
def rets(img, base, start, limit=0x3000, STARTS=frozenset(), size=None):
    out = set()
    prev = prev_real = None
    tables = []   # switch tables (jmp [reg*4 + X]) that sit inside the function after its code
    for i in md.disasm(img[start - base:start - base + limit], start):
        if i.address != start and i.address in STARTS: break   # start of the next function
        if any(i.address >= t for t in tables): break
        m = re.match(r'dword ptr \[\w+\*4 \+ (0x[0-9a-f]+)\]', i.op_str)
        if i.mnemonic == 'jmp' and m and int(m.group(1), 16) > start: tables.append(int(m.group(1), 16))
        # past the size from the export: a function that ended with an unconditional jmp doesn't go on
        if size is not None and i.address >= start + size and prev == 'jmp': break
        prev = i.mnemonic
        if i.mnemonic == 'ret':
            n = int(i.op_str, 16) if i.op_str else 0
            if n > 0x100: break   # a switch jump table read as code, so the function has already ended
            out.add(n)
        if i.mnemonic == 'int3' and (out or prev_real == 'jmp'): break
        if i.mnemonic != 'int3': prev_real = i.mnemonic
    return out
# the original (function sizes come from the Ghidra export, so that we don't run into jump tables)
import json
OSIZE = {int(j['ea'],16): j['size'] for j in map(json.loads, open(os.path.join(ROOT,'export','functions.jsonl'),encoding='utf-8'))}
P = pefile.PE(os.path.join(ROOT, 'bin', 'samp.dll')); oimg = P.get_memory_mapped_image(); obase = P.OPTIONAL_HEADER.ImageBase
# our module
asi = os.path.join(ROOT, 'samp-re', 'build', 'RelWithDebInfo', 'samp-re.asi')
A = pefile.PE(asi); aimg = A.get_memory_mapped_image(); abase = A.OPTIONAL_HEADER.ImageBase
mapsyms = {}
for l in open(asi[:-4] + '.map', encoding='latin1'):
    m = re.match(r'\s*\w+:\w+\s+(\S+)\s+([0-9a-f]{8})\s', l)
    if m: mapsyms[m.group(1)] = int(m.group(2), 16)
# Starts of functions that are missing in the Ghidra export (otherwise the ret scan runs into the next function).
OSIZE.setdefault(0x1002C6D0, 3)   # mov eax, ecx; ret, right after `vector constructor iterator'
OSIZE.setdefault(0x10033AB0, 5)   # jmp RakPeer::Disconnect — RakClient::Disconnect
OSIZE[0x10043B30] = 0xA0           # List::Replace: Ghidra glues it to the dead Size that follows
OSIZE.setdefault(0x10043BD0, 4)
OSIZE.setdefault(0x10046A80, 5)      # jmp List<SplitPacketChannel*>::RemoveAtIndex — OrderedList::RemoveAtIndex
OSIZE.setdefault(0x100893F0, 5)      # jmp ElementArray::SetSizeInternal — ElementArray::SetSize (dxut)
OSIZE.setdefault(0x100459F0, 0x40)
OSTARTS = frozenset(OSIZE.keys()); ASTARTS = frozenset(mapsyms.values())
# Aliases of template instantiations (RakNet DataStructures): using X = Tmpl<Arg>;
ALIASES = {}
for p in glob.glob(os.path.join(ROOT, 'samp-re', 'src', '**', '*.h'), recursive=True) + \
         glob.glob(os.path.join(ROOT, 'samp-re', 'src', '**', '*.cpp'), recursive=True):
    for m in re.finditer(r'\busing\s+(\w+)\s*=\s*(?:\w+::)*(\w+)\s*<\s*([\w:\s*,]+?)\s*>\s*;', open(p, encoding='utf-8').read()):
        ALIASES[m.group(1)] = (m.group(2), m.group(3))


def mangle_arg(arg):
    """Start of the MSVC decoration of a template argument: char* -> PAD, T* -> PAUT@, T -> UT@."""
    BUILTIN = {'char': 'D', 'int': 'H', 'unsigned': 'I', 'short': 'F', 'uint8_t': 'E', 'uint16_t': 'G', 'uint32_t': 'I', 'uint64_t': '_K'}
    a = arg.replace(' ', '')
    if ',' in a: return ''.join(mangle_arg(x) for x in a.split(','))
    if a.isdigit():   # a numeric argument: 1..10 -> '0'..'9', above that hex digits A..P and '@'
        n = int(a)
        return '$0' + (str(n - 1) if 1 <= n <= 10 else ''.join(chr(65 + int(c, 16)) for c in '%X' % n) + '@')
    ptr = a.endswith('*')
    base_t = a.rstrip('*').split('::')[-1]
    core = BUILTIN.get(base_t) or 'U%s@' % base_t
    return ('PA' + core) if ptr else core


hooks = []
for p in glob.glob(os.path.join(ROOT, 'samp-re', 'src', '**', '*.cpp'), recursive=True):
    for m in re.finditer(r'RH_(FN|METHOD)\(\s*"([^"]+)"\s*,\s*0x([0-9A-Fa-f]{8})\s*,\s*&([\w:]+)\)', open(p, encoding='utf-8').read()):
        hooks.append((m.group(2), int(m.group(3), 16), m.group(4)))
bad = 0
starts_sorted = sorted(OSTARTS)
for name, oaddr, impl in hooks:
    # room for a 5-byte jmp: up to the next function (int3 padding is fine)
    k = bisect.bisect_right(starts_sorted, oaddr)
    nxt = starts_sorted[k] if k < len(starts_sorted) else oaddr + 0x1000
    if nxt - oaddr < 5:
        print('!! %-45s до следующей функции только %d байт — jmp не помещается' % (name, nxt - oaddr)); bad += 1
    cls, _, fn = impl.rpartition('::')
    # MSVC decorated name: ?Fn@Class@@... or ?Fn@@...
    # MSVC writes nested scopes in reverse order: dx::C::Fn -> ?Fn@C@dx@@
    pat = '?%s@%s@@' % (fn, '@'.join(reversed(cls.split('::')))) if cls else '?%s@@' % fn
    cand = [v for k, v in mapsyms.items() if k.startswith(pat)]
    if not cand and not cls:  # a function in an anonymous namespace: ?Fn@?A0x...@@
        cand = [v for k, v in mapsyms.items() if k.startswith('?%s@?A' % fn)]
    if not cand and cls:  # a template alias: using Alias = Tmpl<Arg>;
        alias = ALIASES.get(cls.split('::')[-1])
        if alias:
            tmpl, arg = alias
            pat = '?%s@?$%s@%s' % (fn, tmpl, mangle_arg(arg))
            cand = [v for k, v in mapsyms.items() if k.startswith(pat)]
    if not cand: print('?? %-45s symbol not found (%s)' % (name, pat)); bad += 1; continue
    o = rets(oimg, obase, oaddr, OSIZE.get(oaddr, 0x3000) + 8, OSTARTS, OSIZE.get(oaddr))
    if not o and oaddr in OSIZE:   # the size from the export can be a few bytes shorter than the body
        o = rets(oimg, obase, oaddr, OSIZE[oaddr] + 0x20, OSTARTS, OSIZE[oaddr])
    if not o and oaddr in OSIZE:   # a tail jmp to another function: use that one's ret
        last = list(md.disasm(oimg[oaddr - obase:oaddr - obase + OSIZE[oaddr]], oaddr))
        if last and last[-1].mnemonic == 'jmp' and last[-1].op_str.startswith('0x'):
            t = int(last[-1].op_str, 16)
            if t in OSIZE: o = rets(oimg, obase, t, OSIZE[t] + 0x20, OSTARTS, OSIZE[t])
    a = rets(aimg, abase, cand[0], 0x3000, ASTARTS)
    ok = o == a or (not o and a == {0})   # an empty set for the original = a tail jmp to a function with ret 0
    if not ok and o and not a:   # we have a tail jmp (MSVC only uses one when the stack cleanup is compatible)
        ok = True; a = {'tail-call'}
    if ok and not o: o = {'tail-call'}
    print('%s %-45s orig ret %s  ours ret %s' % ('OK' if ok else '!!', name, sorted(o), sorted(a)))
    bad += not ok
print('mismatches:', bad)

# Duplicates: an address must not be hooked twice (the second hook silently overwrites the first).
import glob as _g, re as _re, collections as _c
_seen = _c.defaultdict(list)
for _p in _g.glob(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'samp-re', 'src', '**', '*.cpp'), recursive=True):
    for _m in _re.finditer(r'RH_(?:FN|METHOD)\(\s*"([^"]+)"\s*,\s*0x([0-9A-Fa-f]{8})', open(_p, encoding='utf-8').read()):
        _seen[_m.group(2).upper()].append(_m.group(1))
_dups = {k: v for k, v in _seen.items() if len(v) > 1}
for k, v in _dups.items(): print('DUP 0x%s %s' % (k, ', '.join(v)))
print('duplicates: %d' % len(_dups))
