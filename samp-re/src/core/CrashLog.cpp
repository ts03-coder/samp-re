// Vectored handler: writes the first access violations and illegal instructions in the process to samp-re.log
// (first chance only; nothing is handled here, the exception goes on to the SEH handlers of the game and samp.dll).
#include "SehFilter.h"
#include <cstring>

namespace samp {
namespace {
volatile LONG g_logged = 0;
LONG CALLBACK CrashVeh(EXCEPTION_POINTERS* ep) {
    DWORD code = ep->ExceptionRecord->ExceptionCode;
    if (code != EXCEPTION_ACCESS_VIOLATION && code != EXCEPTION_ILLEGAL_INSTRUCTION && code != EXCEPTION_PRIV_INSTRUCTION)
        return EXCEPTION_CONTINUE_SEARCH;
    if (InterlockedIncrement(&g_logged) <= 8) LogException(code, ep, "first-chance");
    return EXCEPTION_CONTINUE_SEARCH;
}
}
void InstallCrashLog() {
    if (log::kEnabled) AddVectoredExceptionHandler(1, CrashVeh);
}
}

#include <tlhelp32.h>
namespace samp {
// Dumps all threads of the process except the current one: EIP and return addresses from the stack. Useful for hangs.
// A thread is suspended only while its context and stack are copied; the log is written after it resumes.
void DumpThreads(const char* why) {
    log::Write("thread dump: %s", why);
    DWORD pid = GetCurrentProcessId(), self = GetCurrentThreadId();
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE) return;
    THREADENTRY32 te{sizeof te};
    static uintptr_t stack[1024];
    for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
        if (te.th32OwnerProcessID != pid || te.th32ThreadID == self) continue;
        HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, te.th32ThreadID);
        if (!h) continue;
        CONTEXT c{};
        c.ContextFlags = CONTEXT_CONTROL;
        size_t n = 0;
        if (SuspendThread(h) != static_cast<DWORD>(-1)) {
            if (GetThreadContext(h, &c)) {
                MEMORY_BASIC_INFORMATION mbi;
                if (VirtualQuery(reinterpret_cast<void*>(c.Esp), &mbi, sizeof mbi)) {
                    uintptr_t end = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
                    n = (end - c.Esp) / 4;
                    if (n > 1024) n = 1024;
                    std::memcpy(stack, reinterpret_cast<void*>(c.Esp), n * 4);
                }
            }
            ResumeThread(h);
        }
        CloseHandle(h);
        char where[MAX_PATH + 16];
        log::Write(" thread %lu: eip %s", te.th32ThreadID, DescribeAddress(c.Eip, where, sizeof where));
        if (n) {
            stack[n < 1024 ? n : 1023] = 0;
            LogStack(stack, 10);
        }
    }
    CloseHandle(snap);
}
}
