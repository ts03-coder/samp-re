# Converts the disassembly of an installer (VirtualProtect patches) to C++: python -P tools/disasm_range.py A B > x.txt; python -P tools/gen_patches.py x.txt
# python -P geninst.py <da-output-file> [start] [end]
import re, sys

lines = [l.rstrip('\n') for l in open(sys.argv[1], encoding='utf-8')]
lo = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0
hi = int(sys.argv[3], 16) if len(sys.argv) > 3 else 1 << 32
names = {}
for l in open('D:/samp.dll/ghidra/symbols.csv', encoding='utf-8'):
    a = l.split(';'); names[int(a[0], 16)] = a[1]

def V(v):
    if not isinstance(v, int): return "NONE%r" % (v,)
    if 0x10000000 <= v < 0x10280000:
        return 'samp::VA(0x%08X)' % v
    return '0x%X' % v

def N(v):
    return ('   // ' + names[v]) if v in names else ''

reg = {}
stack = []
vp_open = None      # (addr, size)
stores = []         # (kind, addr, value)
out = []

def flush_vp(addr, size):
    global stores
    bytes_ = {a: v for k, a, v in stores if k == 'b'}
    dwords = {a: v for k, a, v in stores if k == 'd'}
    if size == 5 and bytes_.get(addr) in (0xE8, 0xE9) and (addr + 1) in dwords and isinstance(dwords[addr + 1], tuple):
        t, k = dwords[addr + 1]
        assert k == addr + 5, (hex(addr), hex(k))
        out.append('%s(0x%X, %s);%s' % ('WriteCall' if bytes_[addr] == 0xE8 else 'WriteJmp', addr, V(t), N(t)))
    elif size == 4 and set(dwords) == {addr} and not bytes_ and isinstance(dwords[addr], int):
        out.append('WriteDword(0x%X, %s);%s' % (addr, V(dwords[addr]), N(dwords[addr])))
    else:
        out.append('// ??? VP 0x%X size %d stores %r' % (addr, size, stores))
    stores = []

for l in lines:
    m = re.match(r'([0-9a-f]{8})  (\S+) ?(.*?)(?: ; .*)?$', l)
    if not m: continue
    ea = int(m.group(1), 16)
    if ea < lo or ea >= hi: continue
    mn, op = m.group(2), m.group(3).strip()
    if mn == 'push':
        if re.fullmatch(r'0x[0-9a-f]+|\d+', op): stack.append(int(op, 0))
        elif op in reg: stack.append(reg[op])
        else: stack.append(None)
    elif mn == 'mov' and re.fullmatch(r'e[a-d]x|e[sd]i', op.split(',')[0]):
        r, src = [x.strip() for x in op.split(',', 1)]
        reg[r] = int(src, 16) if src.startswith('0x') else None
    elif mn == 'sub' and op.split(',')[0] in reg:
        r, k = [x.strip() for x in op.split(',')]
        reg[r] = (reg[r], int(k, 16))
    elif mn == 'lea':
        reg[op.split(',')[0]] = None
    elif mn == 'mov' and op.startswith('byte ptr [edi]'):
        stores.append(('b', reg['edi'], int(op.split(',')[1], 16)))
    elif mn == 'mov' and op.startswith('dword ptr [edi]'):
        stores.append(('d', reg['edi'], int(op.split(',')[1], 16)))
    elif mn == 'mov' and re.match(r'dword ptr \[0x[0-9a-f]+\], ', op):
        a = int(re.search(r'\[(0x[0-9a-f]+)\]', op).group(1), 16)
        s = op.split(',')[1].strip()
        val = int(s, 16) if s.startswith('0x') else reg[s]
        if a >= 0x10000000:
            out.append('G<uint32_t>(0x%08X) = %s;' % (a, V(val)))
        else:
            stores.append(('d', a, val))
    elif mn == 'call' and op == 'esi':
        a, size, prot, _ = stack.pop(), stack.pop(), stack.pop(), stack.pop()
        if prot == 0x40:
            vp_open = (a, size)
        else:
            assert vp_open == (a, size), (hex(ea), vp_open, a, size)
            flush_vp(a, size); vp_open = None
    elif mn == 'call' and op.startswith('0x'):
        t = int(op, 16)
        if t == 0x100a5920:
            args = [stack.pop() for _ in range(5)]
            out.append('samp::Cdecl<void>(0x100A5920, %s);   // game::PatchPointerAndCopy' % ', '.join(V(x) for x in args))
            stack += list(reversed(args))   # the arguments are removed with add esp
        elif t == 0x100a59d0:
            out.append('samp::Cdecl<void>(0x100A59D0);')
        else:
            out.append('// call 0x%X' % t)
    elif mn == 'add' and op.startswith('esp'):
        n = int(op.split(',')[1], 16) // 4
        del stack[len(stack) - n:]
    elif mn in ('pop', 'ret', 'sub', 'cmp', 'jne', 'jmp', 'test'):
        if mn in ('cmp', 'jne', 'jmp'): out.append('// %s %s @%08x' % (mn, op, ea))
    else:
        out.append('// UNHANDLED %s' % l)
print('\n'.join(out))
