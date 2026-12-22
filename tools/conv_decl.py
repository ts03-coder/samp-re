# Turns CGame.h's inline wrappers with the given addresses into declarations.
# usage: python -P tools/conv_decl.py file 0xADDR [0xADDR...]
import re, sys
path = sys.argv[1]
addrs = {a.upper().replace('0X', '0x') for a in sys.argv[2:]}
src = open(path, encoding='utf-8', newline='').read().split('\n')
pat = re.compile(r'^(\s*)(\S.*?\))\s*\{[^{}]*?(0x[0-9A-Fa-f]{8})[^{}]*\}(.*)$')
done = set()
for i, l in enumerate(src):
    m = pat.match(l)
    if not m: continue
    a = '0x' + m.group(3)[2:].upper()
    if a not in addrs: continue
    cr = chr(13) if l.endswith(chr(13)) else ''
    rest = m.group(4).strip()
    rest = re.sub(r'^//\s*', '', rest)
    src[i] = '%s%s;   // %s%s' % (m.group(1), m.group(2), a, (' ' + rest) if rest else '') + cr
    done.add(a)
open(path, 'w', encoding='utf-8', newline='').write('\n'.join(src))
print('converted', sorted(done), 'missing', sorted(addrs - done))
