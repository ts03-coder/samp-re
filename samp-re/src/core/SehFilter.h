#pragma once
// __except filter: in Debug builds writes the exception to samp-re.log (module+offset of EIP and return addresses from the stack), then
// calls the original filter 0x10060270 (stdcall, ret 0xC), which prints "Warning(tag): Exception ..." to the chat and
// lets the first 10 exceptions be handled.
#include "Base.h"
#include "Log.h"
#include <windows.h>

namespace samp {
inline const char* DescribeAddress(uintptr_t a, char* buf, size_t n) {
    HMODULE m = nullptr;
    char path[MAX_PATH] = "?";
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCSTR>(a), &m) && m) {
        GetModuleFileNameA(m, path, MAX_PATH);
        const char* name = path;
        for (const char* p = path; *p; ++p) if (*p == '\\' || *p == '/') name = p + 1;
        wsprintfA(buf, "%s+0x%X", name, static_cast<unsigned>(a - reinterpret_cast<uintptr_t>(m)));
    } else {
        wsprintfA(buf, "0x%08X", static_cast<unsigned>(a));
    }
    (void)n;
    return buf;
}

// Logs an exception: code, place (module+offset), accessed address and return addresses from the stack.
inline void LogException(unsigned long code, EXCEPTION_POINTERS* ep, const char* tag) {
    __try {
        char where[MAX_PATH + 16];
        uintptr_t eip = ep->ContextRecord->Eip;
        log::Write("exception %s: code 0x%08X at %s", tag, static_cast<unsigned>(code), DescribeAddress(eip, where, sizeof where));
        if (code == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2)
            log::Write("  %s 0x%08X", ep->ExceptionRecord->ExceptionInformation[0] ? "write" : "read",
                       static_cast<unsigned>(ep->ExceptionRecord->ExceptionInformation[1]));
        // likely return addresses: stack values that point into module code
        auto* sp = reinterpret_cast<uintptr_t*>(ep->ContextRecord->Esp);
        int shown = 0;
        for (int i = 0; i < 256 && shown < 12; ++i) {
            uintptr_t v = sp[i];
            MEMORY_BASIC_INFORMATION mbi;
            if (v < 0x10000 || !VirtualQuery(reinterpret_cast<void*>(v), &mbi, sizeof mbi)) continue;
            if (!(mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) continue;
            log::Write("  stack[%d] %s", i, DescribeAddress(v, where, sizeof where));
            ++shown;
        }
    } __except (1) {}
}

// Return addresses (stack values that fall in executable pages of modules), starting at sp.
inline void LogStack(const uintptr_t* sp, int maxShown, bool skipSystem = false, int depth = 1024) {
    __try {
        char where[MAX_PATH + 16];
        int shown = 0;
        const auto* tib = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());   // on our own stack, don't read past its base
        const auto* base = static_cast<const uintptr_t*>(tib->StackBase);
        if (sp >= tib->StackLimit && sp < base && depth > base - sp) depth = static_cast<int>(base - sp);
        for (int i = 0; i < depth && shown < maxShown; ++i) {
            uintptr_t v = sp[i];
            MEMORY_BASIC_INFORMATION mbi;
            if (v < 0x10000 || !VirtualQuery(reinterpret_cast<void*>(v), &mbi, sizeof mbi)) continue;
            if (!(mbi.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) continue;
            DescribeAddress(v, where, sizeof where);
            if (skipSystem && (!_strnicmp(where, "ntdll", 5) || !_strnicmp(where, "KERNEL", 6) || !_strnicmp(where, "samp-re", 7))) continue;
            log::Write("  stack[%d] %s", i, where);
            ++shown;
        }
    } __except (1) {}
}

inline int SehFilter(unsigned long code, EXCEPTION_POINTERS* ep, const char* tag) {
    if constexpr (log::kEnabled) LogException(code, ep, tag);
    return Stdcall<int>(0x10060270, code, ep, tag);
}
}
