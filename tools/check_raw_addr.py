"""Looks for samp.dll address literals (0x10000000..0x1027E000) that are used without converting them with samp::VA.
python -P tools/check_raw_addr.py"""
import re, glob, os
ROOT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'samp-re', 'src')
LIT = re.compile(r'\b0x10[0-2][0-9A-Fa-f]{5}\b')
# functions that convert the address with samp::VA themselves (or take an address of the original)
SAFE = {'AtExit', 'Cdecl', 'Import', 'PrintStats', 'PatchRel32', 'NewDxutDialog', 'SetDialogBackground', 'DeleteDxutDialog', 'NewWithDevice', 'NewPlain', 'Stdcall', 'Thiscall', 'Var', 'VA', 'ComCall', 'RH_METHOD', 'RH_FN', 'ScriptCommand', 'G', 'Add',
        'VALIDATE_OFFSET', 'VALIDATE_SIZE', 'NakedJmp', 'Patch', 'Orig', 'Fn', 'Call', 'FnAt', 'Jmp',
        'Str', 'Code', 'KD', 'ClumpForAllAtomics', 'GuardedProcess', 'SetVehicleParam01', 'InitFields'}

def enclosing_call(pre):
    depth = 0
    for i in range(len(pre) - 1, -1, -1):
        c = pre[i]
        if c == ')': depth += 1
        elif c == '(':
            if depth == 0:
                m = re.search(r'(\w+)\s*(<[^()]*>)?\s*$', pre[:i])
                return m.group(1) if m else ''
            depth -= 1
    return None

hits = 0
for p in sorted(glob.glob(os.path.join(ROOT, '**', '*.*'), recursive=True)):
    if not p.endswith(('.cpp', '.h')): continue
    for n, line in enumerate(open(p, encoding='utf-8', errors='replace'), 1):
        code = re.sub(r'"(\\.|[^"\\])*"', '""', line.split('//')[0])
        if re.match(r'\s*(call|jmp|mov|push|cmp|add|jne|je)\b', code): code = code.split(';')[0]   # a comment in __asm
        for m in LIT.finditer(code):
            pre = code[:m.start()]
            if enclosing_call(pre) in SAFE: continue
            if re.search(r'(constexpr|const)\s+uintptr_t\s+\w+\s*=\s*$', pre): continue   # named addresses
            if re.search(r'case\s+$|#define|^\s*//', pre): continue
            print('%s:%d: %s' % (os.path.relpath(p, ROOT), n, line.strip()[:160])); hits += 1
print('hits:', hits)
