"""Dumps the threads of a 32-bit process (WOW64) from outside: EIP and return addresses from the stack with module names.
For a hung gta_sa.exe when there is no debugger. python -P tools/dump_threads.py <pid> [frames]"""
import ctypes, ctypes.wintypes as W, sys

k = ctypes.WinDLL('kernel32', use_last_error=True)
psapi = ctypes.WinDLL('psapi', use_last_error=True)
pid = int(sys.argv[1])
frames = int(sys.argv[2]) if len(sys.argv) > 2 else 12

PROCESS_QUERY_INFORMATION, PROCESS_VM_READ = 0x400, 0x10
THREAD_ALL = 0x001F03FF
TH32CS_SNAPTHREAD = 4

class THREADENTRY32(ctypes.Structure):
    _fields_ = [('dwSize', W.DWORD), ('cntUsage', W.DWORD), ('th32ThreadID', W.DWORD), ('th32OwnerProcessID', W.DWORD),
                ('tpBasePri', W.LONG), ('tpDeltaPri', W.LONG), ('dwFlags', W.DWORD)]

class WOW64_CONTEXT(ctypes.Structure):   # only the part we need: flags, debug registers, FPU, segments, integer and control registers
    _fields_ = [('ContextFlags', W.DWORD), ('Dr', W.DWORD * 6), ('FloatSave', ctypes.c_byte * 112),
                ('SegGs', W.DWORD), ('SegFs', W.DWORD), ('SegEs', W.DWORD), ('SegDs', W.DWORD),
                ('Edi', W.DWORD), ('Esi', W.DWORD), ('Ebx', W.DWORD), ('Edx', W.DWORD), ('Ecx', W.DWORD), ('Eax', W.DWORD),
                ('Ebp', W.DWORD), ('Eip', W.DWORD), ('SegCs', W.DWORD), ('EFlags', W.DWORD), ('Esp', W.DWORD), ('SegSs', W.DWORD),
                ('Ext', ctypes.c_byte * 512)]

hp = k.OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, False, pid)
if not hp:
    sys.exit('OpenProcess failed %d' % ctypes.get_last_error())

# modules (32-bit)
mods = (ctypes.c_void_p * 1024)()
need = W.DWORD()
psapi.EnumProcessModulesEx(hp, mods, ctypes.sizeof(mods), ctypes.byref(need), 1)   # LIST_MODULES_32BIT
class MODINFO(ctypes.Structure):
    _fields_ = [('base', ctypes.c_void_p), ('size', W.DWORD), ('entry', ctypes.c_void_p)]
table = []
for i in range(need.value // ctypes.sizeof(ctypes.c_void_p)):
    if not mods[i]: continue
    name = ctypes.create_string_buffer(260)
    psapi.GetModuleBaseNameA(hp, ctypes.c_void_p(mods[i]), name, 260)
    mi = MODINFO()
    psapi.GetModuleInformation(hp, ctypes.c_void_p(mods[i]), ctypes.byref(mi), ctypes.sizeof(mi))
    table.append((mi.base or 0, mi.size, name.value.decode('latin1')))

def where(a):
    for b, s, n in table:
        if b <= a < b + s: return '%s+0x%X' % (n, a - b)
    return None

def read(addr, n):
    buf = ctypes.create_string_buffer(n)
    got = ctypes.c_size_t()
    if not k.ReadProcessMemory(hp, ctypes.c_void_p(addr), buf, n, ctypes.byref(got)): return b''
    return buf.raw[:got.value]

snap = k.CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0)
te = THREADENTRY32(); te.dwSize = ctypes.sizeof(te)
ok = k.Thread32First(snap, ctypes.byref(te))
tids = []
while ok:
    if te.th32OwnerProcessID == pid: tids.append(te.th32ThreadID)
    ok = k.Thread32Next(snap, ctypes.byref(te))
k.CloseHandle(snap)

for tid in tids:
    ht = k.OpenThread(THREAD_ALL, False, tid)
    if not ht: print('thread %d: OpenThread failed' % tid); continue
    k.Wow64SuspendThread(ht)
    ctx = WOW64_CONTEXT(); ctx.ContextFlags = 0x10001 | 0x10002   # CONTROL | INTEGER
    okc = k.Wow64GetThreadContext(ht, ctypes.byref(ctx))
    stack = read(ctx.Esp, 0x4000) if okc else b''
    k.ResumeThread(ht); k.CloseHandle(ht)
    print('thread %d: eip %s' % (tid, (where(ctx.Eip) or hex(ctx.Eip)) if okc else '?'))
    shown = 0
    for i in range(0, len(stack) - 3, 4):
        v = int.from_bytes(stack[i:i + 4], 'little')
        w = where(v)
        if w and not w.lower().startswith(('ntdll', 'kernel', 'win32u')):
            print('   [%d] %s' % (i // 4, w)); shown += 1
            if shown >= frames: break
