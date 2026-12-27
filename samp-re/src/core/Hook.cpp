#include "Hook.h"
#include "Log.h"
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <tlhelp32.h>

namespace samp::hooks {

std::vector<Hook>& Registry() {
    static std::vector<Hook> r;
    return r;
}

size_t Add(const char* name, uintptr_t origAddr, void* impl, bool enabledByDefault) {
    auto& r = Registry();
    r.push_back(Hook{name, origAddr, impl, false, enabledByDefault, {}});
    return r.size() - 1;
}

static bool WriteBytes(void* dst, const void* src, size_t n) {
    DWORD old{};
    if (!VirtualProtect(dst, n, PAGE_EXECUTE_READWRITE, &old)) return false;
    std::memcpy(dst, src, n);
    VirtualProtect(dst, n, old, &old);
    FlushInstructionCache(GetCurrentProcess(), dst, n);
    return true;
}

// A clean copy of samp.dll from disk (sections placed by RVA, no relocations), used to notice patches made by others.
static const uint8_t* PristineImage() {
    static const uint8_t* img = [] () -> const uint8_t* {
        char path[MAX_PATH] = {};
        HMODULE m = GetModuleHandleA("samp.dll");
        if (!m || !GetModuleFileNameA(m, path, MAX_PATH)) return nullptr;
        HMODULE h = LoadLibraryExA(path, nullptr, LOAD_LIBRARY_AS_IMAGE_RESOURCE | LOAD_LIBRARY_AS_DATAFILE);
        return h ? reinterpret_cast<const uint8_t*>(reinterpret_cast<uintptr_t>(h) & ~uintptr_t(3)) : nullptr;
    }();
    return img;
}

static void DescribeTarget(const uint8_t* p, char* out) {
    char mod[MAX_PATH] = "?";
    if (p[0] == 0xE9 || p[0] == 0xE8) {
        uintptr_t dst = reinterpret_cast<uintptr_t>(p) + 5 + *reinterpret_cast<const int32_t*>(p + 1);
        HMODULE m = nullptr;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<LPCSTR>(dst), &m) && m) {
            GetModuleFileNameA(m, mod, MAX_PATH);
            const char* n = mod;
            for (const char* c = mod; *c; ++c) if (*c == '\\' || *c == '/') n = c + 1;
            wsprintfA(out, "%02X %02X %02X %02X %02X -> %s+0x%X", p[0], p[1], p[2], p[3], p[4], n,
                      static_cast<unsigned>(dst - reinterpret_cast<uintptr_t>(m)));
            return;
        }
        wsprintfA(out, "%02X %02X %02X %02X %02X -> 0x%08X", p[0], p[1], p[2], p[3], p[4], static_cast<unsigned>(dst));
        return;
    }
    wsprintfA(out, "%02X %02X %02X %02X %02X", p[0], p[1], p[2], p[3], p[4]);
}

// A version of Enable that doesn't log or allocate memory, safe to run while the other threads are frozen.
// *why = 1: someone else's patch, 3: VirtualProtect failed.
static bool EnableQuiet(Hook& h, char* why) {
    if (h.enabled) return true;
    auto* target = reinterpret_cast<uint8_t*>(VA(h.origAddr));
    if (const uint8_t* img = PristineImage()) {
        if (target[0] != img[h.origAddr - kOrigImageBase]) { *why = 1; return false; }
    }
    std::memcpy(h.saved.data(), target, 5);
    uint8_t jmp[5] = {0xE9};
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(h.impl) - (reinterpret_cast<uintptr_t>(target) + 5));
    std::memcpy(jmp + 1, &rel, 4);
    if (!WriteBytes(target, jmp, 5)) { *why = 3; return false; }
    h.enabled = true;
    return true;
}

bool Enable(Hook& h) {
    if (h.enabled) return true;
    auto* target = reinterpret_cast<uint8_t*>(VA(h.origAddr));
    // Someone has already hooked this function (a server or launcher mod), so leave their patch alone.
    if (const uint8_t* img = PristineImage()) {
        if (target[0] != img[h.origAddr - kOrigImageBase]) {
            char d[MAX_PATH + 64];
            DescribeTarget(target, d);
            log::Write("hook %s skipped: already patched (%s)", h.name.c_str(), d);
            return false;
        }
    }
    std::memcpy(h.saved.data(), target, 5);
    uint8_t jmp[5] = {0xE9};
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(h.impl) - (reinterpret_cast<uintptr_t>(target) + 5));
    std::memcpy(jmp + 1, &rel, 4);
    if (!WriteBytes(target, jmp, 5)) { log::Write("hook %s: VirtualProtect failed", h.name.c_str()); return false; }
    h.enabled = true;
    return true;
}

bool Disable(Hook& h) {
    if (!h.enabled) return true;
    if (!WriteBytes(reinterpret_cast<void*>(VA(h.origAddr)), h.saved.data(), 5)) return false;
    h.enabled = false;
    return true;
}

// All other threads are frozen while the jmps are written. The game and samp.dll's thread are already running code, and
// overwriting 5 bytes of a function while it runs causes random crashes at startup. While the threads are stopped we must not
// touch the heap, the loader or the CRT (a frozen thread may hold their lock), so everything is prepared beforehand.
namespace {
struct Frozen { HANDLE h; uintptr_t ip; };
size_t FreezeOthers(Frozen* out, size_t cap) {
    DWORD pid = GetCurrentProcessId(), self = GetCurrentThreadId();
    DWORD ids[512];
    size_t n = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    THREADENTRY32 te{sizeof te};
    for (BOOL ok = Thread32First(snap, &te); ok && n < 512; ok = Thread32Next(snap, &te))
        if (te.th32OwnerProcessID == pid && te.th32ThreadID != self) ids[n++] = te.th32ThreadID;
    CloseHandle(snap);
    size_t k = 0;
    for (size_t i = 0; i < n && k < cap; ++i) {
        HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, ids[i]);
        if (!h) continue;
        if (SuspendThread(h) == static_cast<DWORD>(-1)) { CloseHandle(h); continue; }
        CONTEXT c{};
        c.ContextFlags = CONTEXT_CONTROL;
        out[k++] = Frozen{h, GetThreadContext(h, &c) ? c.Eip : 0};
    }
    return k;
}
void Thaw(Frozen* f, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        ResumeThread(f[i].h);
        CloseHandle(f[i].h);
    }
}
}

void InstallAll() {
    auto& r = Registry();
    PristineImage();   // LoadLibraryEx, before the freeze
    std::vector<uintptr_t> busy;   // functions that have some thread's EIP inside their first 5 bytes
    busy.reserve(64);
    std::vector<char> skipped(r.size(), 0);
    static Frozen frozen[512];
    size_t nf = FreezeOthers(frozen, 512);
    for (size_t i = 0; i < nf; ++i)
        for (auto& h : r) {
            uintptr_t t = VA(h.origAddr);
            if (frozen[i].ip >= t && frozen[i].ip < t + 5 && busy.size() < busy.capacity()) busy.push_back(t);
        }
    size_t on = 0;
    for (size_t i = 0; i < r.size(); ++i) {
        Hook& h = r[i];
        if (!h.wanted) continue;
        if (std::find(busy.begin(), busy.end(), VA(h.origAddr)) != busy.end()) { skipped[i] = 2; continue; }
        if (EnableQuiet(h, &skipped[i])) ++on;
    }
    Thaw(frozen, nf);
    for (size_t i = 0; i < r.size(); ++i) {
        if (skipped[i] == 1) {
            char d[MAX_PATH + 64];
            DescribeTarget(reinterpret_cast<const uint8_t*>(VA(r[i].origAddr)), d);
            log::Write("hook %s skipped: already patched (%s)", r[i].name.c_str(), d);
        } else if (skipped[i] == 2) {
            log::Write("hook %s skipped: a thread was executing its first bytes", r[i].name.c_str());
        } else if (skipped[i] == 3) {
            log::Write("hook %s: VirtualProtect failed", r[i].name.c_str());
        }
    }
    log::Write("hooks: %zu/%zu installed (%zu threads frozen)", on, r.size(), nf);
}

void VerifyAll(const char* when) {
    size_t bad = 0;
    for (auto& h : Registry()) {
        if (!h.enabled) continue;
        auto* target = reinterpret_cast<const uint8_t*>(VA(h.origAddr));
        const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(h.impl) - (reinterpret_cast<uintptr_t>(target) + 5));
        if (target[0] == 0xE9 && *reinterpret_cast<const int32_t*>(target + 1) == rel) continue;
        char d[MAX_PATH + 64];
        DescribeTarget(target, d);
        log::Write("hook %s overwritten (%s): %s", h.name.c_str(), when, d);
        ++bad;
    }
    log::Write("hooks verify (%s): %zu overwritten", when, bad);
}

void UninstallAll() {
    for (auto& h : Registry()) Disable(h);
}

Hook* Find(const char* name) {
    for (auto& h : Registry()) if (h.name == name) return &h;
    return nullptr;
}

void LoadConfig(const char* iniPath) {
    // [settings] disable=CPlayerPed::,CGame:: turns off every hook whose name starts with one of these (handy for finding the culprit).
    char prefixes[4096] = {};
    GetPrivateProfileStringA("settings", "disable", "", prefixes, sizeof prefixes, iniPath);
    // The [hooks] section is read in one call: with GetPrivateProfileInt per hook the file would be read 1500 times.
    std::vector<char> sec(1 << 18);
    DWORD len = GetPrivateProfileSectionA("hooks", sec.data(), static_cast<DWORD>(sec.size()), iniPath);
    std::unordered_map<std::string, int> values;
    for (const char* p = sec.data(); p < sec.data() + len && *p; p += std::strlen(p) + 1) {
        const char* eq = std::strchr(p, '=');
        if (!eq) continue;
        std::string key(p, eq);
        while (!key.empty() && key.back() == ' ') key.pop_back();
        values[key] = std::atoi(eq + 1);
    }
    for (auto& h : Registry()) {
        auto it = values.find(h.name);
        if (it != values.end()) h.wanted = it->second != 0;
        for (const char* p = prefixes; *p;) {
            while (*p == ' ' || *p == ',') ++p;
            const char* e = p;
            while (*e && *e != ',' && *e != ' ' && *e != ';') ++e;
            if (e - p == 1 && *p == '*') h.wanted = false;   // disable=* turns off all hooks (plain samp.dll)
            else if (e > p && h.name.compare(0, static_cast<size_t>(e - p), p, static_cast<size_t>(e - p)) == 0) h.wanted = false;
            if (*e == ';') break;
            p = e;
        }
    }
}

} // namespace samp::hooks
