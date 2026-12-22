exec(open('tools/samp_db.py').read())
import re, glob
# void implementations: looks for RH_ hooks whose implementation is declared void
src = '\n'.join(open(p, encoding='utf-8').read() for p in glob.glob('samp-re/src/**/*.cpp', recursive=True))
hdr = '\n'.join(open(p, encoding='utf-8').read() for p in glob.glob('samp-re/src/**/*.h', recursive=True))
allt = src + hdr
hooks = re.findall(r'RH_(?:FN|METHOD)\(\s*"[^"]+"\s*,\s*0x([0-9A-Fa-f]{8})\s*,\s*&([\w:]+)\)', src)
# One pass over the text instead of a regex per hook: every `void [__cc] [Cls::]Fn(`.
VOID = re.compile(r'\bvoid\s+(?:__\w+\s+)?(?:(\w+)::)?(\w+)\s*\(')
void_all = set(VOID.findall(allt))                       # (class or '', name)
void_hdr = {f for c, f in VOID.findall(hdr) if not c}    # `void Fn(` in headers
class_void = {}
ALIAS = dict(re.findall(r'\busing\s+(\w+)\s*=\s*(?:\w+::)*(\w+)\s*<', allt))   # using X = Tmpl<Arg>;
def class_decls(cls):
    """`void Fn(` inside the class declaration (DataStructures.h has many methods of the same name in different templates)."""
    cls = ALIAS.get(cls, cls)
    if cls not in class_void:
        cm = re.search(r'\b(?:struct|class)\s+%s\b[^;{]*\{' % re.escape(cls), hdr)
        if cm:
            depth, i = 1, cm.end()
            for b in re.finditer(r'[{}]', hdr[cm.end():]):
                depth += 1 if b.group() == '{' else -1
                if depth == 0: i = cm.end() + b.end(); break
            else: i = len(hdr)
            class_void[cls] = {f for c, f in VOID.findall(hdr[cm.end():i]) if not c}
        else:
            class_void[cls] = void_hdr
    return class_void[cls]
voidimpl = {}
for a, impl in hooks:
    fn = impl.split('::')[-1]
    cls = impl.rpartition('::')[0].split('::')[-1]
    if (cls, fn) in void_all or (cls and fn in class_decls(cls)):
        voidimpl[int(a,16)-base] = impl
for k,(r,sz,m,o) in enumerate(insns):
    if m=='call' and o.startswith('0x'):
        t=int(o,16)-base
        if t in voidimpl:
            nm, no = insns[k+1][2], insns[k+1][3]
            if (nm in ('test','cmp') and ('eax' in no or 'al' in no.split(',')[0] or 'ax' in no)) or (nm=='mov' and (', eax' in no or ', al' in no or ', ax' in no)) or (nm=='push' and ('eax' in no or ' al' in no)) or (nm=='movzx' and re.search(r',\s*(?:\w+ ptr )?(?:eax|ax|al)\b', no)):
                print('%08x -> %s : %s %s' % (r+base, voidimpl[t], nm, no))
