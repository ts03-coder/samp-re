# Converts the disassembly of installers like "VirtualProtect(RWX) without restoring, then writes" to C++.
# python -P tools/disasm_range.py A B > x.txt; python -P tools/gen_unprotect.py x.txt [start] [end]
# Output: Unprotect(a, n); Fill(a, byte, n); Poke<T>(a, v); PatchBytes(a, "\x..", n); G<T>(samp) = v;
# Branches (cmp/jne/jmp) and calls are printed as comments and have to be written by hand.
import re, sys

lines = [l.rstrip() for l in open(sys.argv[1], encoding='utf-8')]
lo = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0
hi = int(sys.argv[3], 16) if len(sys.argv) > 3 else 1 << 32

SAMP = lambda v: isinstance(v, int) and 0x10000000 <= v < 0x10280000
SZ = {'byte': 1, 'word': 2, 'dword': 4}
T = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}
FULL = {'al': 'eax', 'ax': 'eax', 'bl': 'ebx', 'bx': 'ebx', 'cl': 'ecx', 'cx': 'ecx', 'dl': 'edx', 'dx': 'edx'}
SUBSZ = {'al': 1, 'bl': 1, 'cl': 1, 'dl': 1, 'ax': 2, 'bx': 2, 'cx': 2, 'dx': 2}

reg, sub = {}, {}   # sub: symbolic values of partial registers
stack, out, recs = [], [], []   # recs: (addr, size, int value) in the order they are written

def hx(v): return '0x%X' % v

def getval(s):
    s = s.strip()
    if re.fullmatch(r'0x[0-9a-f]+|\d+', s): return int(s, 0)
    if s in sub: return sub[s]
    if s in FULL:
        v = reg.get(FULL[s])
        return v & ((1 << (8 * SUBSZ[s])) - 1) if isinstance(v, int) else None
    return reg.get(s)

def flush():
    global recs
    if not recs: return
    bm = {}
    for a, n, v in recs:
        for i in range(n): bm[a + i] = (v >> (8 * i)) & 0xFF
    keys = sorted(bm); segs, cur = [], [keys[0]]
    for k in keys[1:]:
        if k == cur[-1] + 1: cur.append(k)
        else: segs.append(cur); cur = [k]
    segs.append(cur)
    for s in segs:
        a, n = s[0], len(s); bs = [bm[k] for k in s]
        single = [r for r in recs if r[0] == a and r[1] == n]
        if n > 1 and len(set(bs)) == 1:
            out.append('Fill(%s, %s, %d);' % (hx(a), hx(bs[0]), n))
        elif single and n in T:
            out.append('Poke<%s>(%s, %s);' % (T[n], hx(a), hx(single[-1][2])))
        else:
            out.append('PatchBytes(%s, "%s", %d);' % (hx(a), ''.join('\\x%02X' % b for b in bs), n))
    recs = []

def store(addr, n, v):
    if addr is None: out.append('// ??? store to unknown addr'); return
    if addr >= 0x10000000:
        flush(); out.append('G<%s>(0x%08X) = %s;' % (T[n], addr, ('samp::VA(0x%08X)' % v) if SAMP(v) else (hx(v) if isinstance(v, int) else v))); return
    if isinstance(v, int) and not SAMP(v):
        recs.append((addr, n, v & ((1 << (8 * n)) - 1))); return
    flush()
    val = ('samp::VA(0x%08X)' % v) if SAMP(v) else v
    out.append('Poke<%s>(%s, %s);' % (T[n], hx(addr), val))

def addr_of(m):
    inner = m.strip('[]')
    mm = re.fullmatch(r'(e[a-d]x|e[sd]i)(?: \+ (0x[0-9a-f]+|\d+))?', inner)
    if mm:
        b = reg.get(mm.group(1)); off = int(mm.group(2), 0) if mm.group(2) else 0
        return b + off if isinstance(b, int) else None
    if re.fullmatch(r'0x[0-9a-f]+', inner): return int(inner, 16)
    return None

for l in lines:
    m = re.match(r'([0-9a-f]{8})  (\S+) ?(.*?)(?: ; .*)?$', l)
    if not m: continue
    ea = int(m.group(1), 16)
    if ea < lo or ea >= hi: continue
    mn, op = m.group(2), m.group(3).strip()
    ops = [x.strip() for x in op.split(',', 1)] if op else []
    if mn == 'push':
        stack.append(getval(op))
    elif mn == 'lea':
        reg[ops[0]] = None
    elif mn == 'mov' and (ops[0] in reg or re.fullmatch(r'e[a-d]x|e[sd]i|ebx|ebp', ops[0])) and not ops[0].startswith('['):
        src = ops[1]
        mm = re.fullmatch(r'(byte|word|dword) ptr \[(0x[0-9a-f]+)\]', src)
        if mm:
            a = int(mm.group(2), 16)
            reg[ops[0]] = ('G<uint32_t>(0x%08X)' % a) if a >= 0x10000000 else '*(uint32_t*)0x%X' % a
        else:
            reg[ops[0]] = getval(src)
        for k in [k for k in sub if FULL[k] == ops[0]]: del sub[k]
    elif mn == 'mov' and ops[0] in FULL:
        mm = re.fullmatch(r'(byte|word|dword) ptr \[(0x[0-9a-f]+)\]', ops[1])
        if mm:
            a = int(mm.group(2), 16)
            sub[ops[0]] = 'G<%s>(0x%08X)' % (T[SZ[mm.group(1)]], a)
        else:
            sub[ops[0]] = getval(ops[1])
    elif mn == 'mov' and re.match(r'(byte|word|dword) ptr \[', ops[0]):
        mm = re.match(r'(byte|word|dword) ptr (\[.*\])', ops[0])
        store(addr_of(mm.group(2)), SZ[mm.group(1)], getval(ops[1]))
    elif mn in ('rep', 'stosd', 'stosw', 'stosb'):
        kind = (op.split()[0] if mn == 'rep' else mn)
        n = {'stosd': 4, 'stosw': 2, 'stosb': 1}[kind]
        cnt = reg['ecx'] if mn == 'rep' else 1
        v = reg['eax']
        for i in range(cnt):
            store(reg['edi'], n, v & ((1 << (8 * n)) - 1)); reg['edi'] += n
        if mn == 'rep': reg['ecx'] = 0
    elif mn == 'or' and ops[1] == '0xffffffff':
        reg[ops[0]] = 0xFFFFFFFF
    elif mn == 'xor' and ops[0] == ops[1]:
        reg[ops[0]] = 0
    elif mn == 'call' and op in ('esi', 'dword ptr [0x100e5184]'):
        a, n, prot, _ = stack.pop(), stack.pop(), stack.pop(), stack.pop()
        assert prot == 0x40, hex(ea)
        flush(); out.append('Unprotect(%s, %s);' % (hx(a), hx(n) if n > 9 else n))
    elif mn == 'call':
        flush(); out.append('// call %s  stack-top %r @%08x' % (op, [hex(x) if isinstance(x, int) else x for x in stack[-3:]][::-1], ea))
    elif mn == 'add' and ops[0] == 'esp':
        del stack[len(stack) - int(ops[1], 0) // 4:]
    elif mn in ('cmp', 'jne', 'je', 'jmp'):
        flush(); out.append('// %s %s @%08x' % (mn, op, ea))
    elif mn in ('pop', 'ret', 'sub', 'test'):
        pass
    else:
        out.append('// UNHANDLED %s' % l)
flush()
print('\n'.join(out))
