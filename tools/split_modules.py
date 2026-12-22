"""Splits the Ghidra export (export/functions.jsonl) into the modules from modules.csv.

Output:
  decomp/<module>.c      - pseudo-C of all the module's functions in address order
  inventory.csv          - one line per function: address, name, module, kind, size, status
  decomp/INDEX.md        - summary by module

The status comes from samp-re: a function counts as rebuilt if its address
appears in RH_FN/RH_METHOD inside samp-re/src.
Run: python -P tools/split_modules.py
"""
import json, os, re, glob, collections

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
mods = []
with open(os.path.join(ROOT, 'analysis', 'modules.csv'), encoding='utf-8') as f:
    next(f)
    for line in f:
        s, e, name, kind, ev = line.rstrip('\n').split(';', 4)
        mods.append((int(s, 16), int(e, 16), name, kind, ev))

def module_of(ea):
    for s, e, n, k, _ in mods:
        if s <= ea < e:
            return n, k
    return 'unknown', 'unknown'

reversed_addrs = set()
for p in glob.glob(os.path.join(ROOT, 'samp-re', 'src', '**', '*.cpp'), recursive=True):
    for m in re.finditer(r'RH_(?:FN|METHOD)\(\s*"[^"]+"\s*,\s*0x([0-9A-Fa-f]{8})', open(p, encoding='utf-8').read()):
        reversed_addrs.add(int(m.group(1), 16))

funcs = []
with open(os.path.join(ROOT, 'export', 'functions.jsonl'), encoding='utf-8') as f:
    for line in f:
        funcs.append(json.loads(line))
funcs.sort(key=lambda x: int(x['ea'], 16))

by_mod = collections.defaultdict(list)
os.makedirs(os.path.join(ROOT, 'decomp'), exist_ok=True)
with open(os.path.join(ROOT, 'analysis', 'inventory.csv'), 'w', encoding='utf-8') as inv:
    inv.write('ea;name;module;kind;size;callers;callees;status\n')
    for fn in funcs:
        ea = int(fn['ea'], 16)
        mod, kind = module_of(ea)
        nm = fn['name']
        inlined = nm.startswith(('std::', 'BitStream::', 'Catch@')) or 'scalar_deleting_dtor' in nm
        status = 'reversed' if ea in reversed_addrs else ('library' if kind != 'own' or inlined else 'todo')
        fn['_mod'], fn['_kind'], fn['_status'] = mod, kind, status
        by_mod[mod].append(fn)
        inv.write('%08x;%s;%s;%s;%d;%d;%d;%s\n' % (ea, fn['name'], mod, kind, fn['size'],
                  len(fn['callers']), len(fn['callees']), status))

index = ['# Декомпиляция samp.dll 0.3.7-R3-1 по модулям', '',
         'Сгенерировано `tools/split_modules.py` из экспорта Ghidra. Это сырой псевдо-C, а не компилируемый код:',
         'используй как справочник при реконструкции в `samp-re/`.', '',
         '| Модуль | Тип | Функций | Байт кода | Реконструировано |', '|---|---|---:|---:|---:|']
for s, e, name, kind, ev in mods + [(0, 0, 'unknown', 'unknown', '')]:
    fl = by_mod.get(name)
    if not fl:
        continue
    path = os.path.join(ROOT, 'decomp', name.replace('/', os.sep) + '.c')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w', encoding='utf-8') as out:
        out.write('/*\n * Module: %s (%s)\n * Range: 0x%08X-0x%08X\n * Notes: %s\n * Functions: %d\n */\n\n'
                  % (name, kind, s, e, ev, len(fl)))
        if kind == 'crt':
            out.write('/* The MSVC 7.1 CRT is not decompiled: a rebuild uses the modern CRT instead. */\n')
            for fn in fl:
                out.write('// %s %s\n' % (fn['ea'], fn['name']))
        else:
            for fn in fl:
                out.write('/* ---- %s %s  size=%d  callers=%d  [%s] ----\n' % (fn['ea'], fn['name'], fn['size'], len(fn['callers']), fn['_status']))
                if fn['strings']:
                    out.write(' * strings: %s\n' % '; '.join(repr(x)[:80] for x in fn['strings'][:8]))
                out.write(' */\n%s\n\n' % fn['c'].strip())
    nrev = sum(1 for fn in fl if fn['_status'] == 'reversed')
    index.append('| [%s](%s.c) | %s | %d | %d | %d |' % (name, name, kind, len(fl), sum(fn['size'] for fn in fl), nrev))

total_own = [fn for fn in funcs if fn['_kind'] == 'own' and fn['_status'] != 'library']
index += ['', 'Своих функций SA-MP: %d, реконструировано: %d.' % (len(total_own), sum(1 for fn in total_own if fn['_status'] == 'reversed'))]
open(os.path.join(ROOT, 'decomp', 'INDEX.md'), 'w', encoding='utf-8').write('\n'.join(index) + '\n')
print('\n'.join(index[-1:]))
print('functions:', len(funcs), 'modules:', len(by_mod))
