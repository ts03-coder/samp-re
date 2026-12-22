// Differential test of detours/Detours.cpp against Detours 1.5 in samp.dll (32-bit, vcvarsall x86):
//   cl /nologo /std:c++latest /EHa /O2 /utf-8 /I samp-re\src tools\difftest\detours_test.cpp samp-re\src\detours\Detours.cpp
// Both versions take turns on the same memory filled with random x86 code; all memory, the result and the log are compared. Win32 and imagehlp are stubs.
// The instruction tables are checked completely: every opcode (and 0F xx) with every ModR/M. SEED and ROUNDS are environment variables.
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <random>
#include <string>
#include <vector>
#include "detours/Detours.h"
using namespace detours;
#pragma warning(disable : 4996)

struct Reg { std::string name; void* fn; };
static std::map<uintptr_t, Reg> g_reg;
size_t samp::hooks::Add(const char* name, uintptr_t ea, void* fn, bool) { g_reg[ea] = {name, fn}; return 0; }
void InjectDetoursHooks();
static void Write(uintptr_t at, const void* src, size_t n) {
    DWORD old; VirtualProtect((void*)at, n, PAGE_EXECUTE_READWRITE, &old); memcpy((void*)at, src, n);
}
static void Jump(uintptr_t p, void* fn) { uint8_t b[5] = {0xE9}; *(int32_t*)(b + 1) = (int32_t)((uintptr_t)fn - p - 5); Write(p, b, 5); }
static void Patch(uintptr_t ea, void* fn) { Jump(samp::VA(ea), fn); }
using u = uint32_t;
static std::mt19937 rng;
static int R(int n) { return (int)(rng() % n); }
static float F(float n) { return (rng() % 100000) * n / 100000.0f; }
template <class T, size_t N> static T Pick(const T (&a)[N]) { return a[rng() % N]; }


constexpr uintptr_t kVars = 0x1026EEA0;
#pragma pack(push, 4)
struct World {
    uint8_t vars[0x2C]; CDetourDis dis; CEnableWriteOnCodePage page; uint8_t* target; int extra; uint8_t* slots[8]; uint8_t* slotOfSlots[8];
    uint8_t gap[0x80]; uint8_t code[0x200]; uint8_t dst[0x80]; uint8_t hook[0x40]; char names[2][0x60]; u used; uint8_t arena[0x100];
};
#pragma pack(pop)
static World W, before, after;
static u g_log[1 << 18]; static size_t g_n; static bool g_active;   // g_active: the function under test is running
static void Put(u v) { if (g_n == std::size(g_log)) RaiseException(0xE0000001, 0, 0, nullptr); g_log[g_n++] = v; }
static void Log(std::initializer_list<u> v) { for (u x : v) Put(x); }
static void LogMem(const void* p, size_t n) { for (size_t i = 0; i < n / 4; ++i) Put(((u*)p)[i]); }
static void LogText(const char* s) { int n = 0; while (s[n] && n < 600) Put(s[n++]); Put(n); }



static struct Config { bool noMemory; int flushFail, protectFail; DWORD perm; bool library, exported, imagehlp; int missing; uint16_t version; BOOL moduleInfo, symbol; char module[0x40]; } cfg;
static void* __cdecl FNew(size_t n) { Log({90, n}); if (cfg.noMemory) return nullptr; void* p = W.arena + W.used; W.used += n; return p; }
static void __cdecl FDelete(void* p) { Log({91, (u)p}); }
static HANDLE __stdcall FProcess() { Log({1}); return (HANDLE)0x1234; }
static BOOL __stdcall FFlush(HANDLE h, void* p, SIZE_T n) { Log({2, (u)h, (u)p, n}); return --cfg.flushFail != 0; }
static BOOL __stdcall FProtect(void* p, SIZE_T n, DWORD perm, DWORD* old) { Log({3, (u)p, n, perm}); if (!--cfg.protectFail) return 0; *old = cfg.perm; return 1; }
static void __stdcall FError(DWORD e) { Log({4, e}); }
static BOOL __stdcall FFree(HMODULE h) { Log({5, (u)h}); return 1; }
static HMODULE __stdcall FLoad(const char* n) { Log({6}); LogText(n); return !strcmp(n, "imagehlp.dll") ? (HMODULE)(cfg.imagehlp ? 0x7777 : 0) : (HMODULE)(cfg.library ? 0x5555 : 0); }
static DWORD g_options;
static void* __stdcall SVersion(uint16_t* v) { Log({10}); LogMem(v, 8); v[0] = cfg.version; return v; }
static BOOL __stdcall SInit(HANDLE h, const char* p, BOOL b) { Log({11, (u)h, (u)p, (u)b}); return 1; }
static DWORD __stdcall SSet(DWORD o) { Log({12, o}); return o; }
static DWORD __stdcall SGet() { Log({13}); return g_options; }
static DWORD __stdcall SLoad(HANDLE h, HANDLE f, const char* i, const char* m, HMODULE b, DWORD n) { Log({14, (u)h, (u)f, (u)m, (u)b, n}); LogText(i); return 0; }
static BOOL __stdcall SInfo(HANDLE h, HMODULE b, char* info) { Log({15, (u)h, (u)b}); LogMem(info, 0x23C); strcpy(info + 0x1C, cfg.module); return cfg.moduleInfo; }
static BOOL __stdcall SFind(HANDLE h, const char* n, u* s) { Log({16, (u)h}); LogText(n); LogMem(s, 0x218); s[1] = 0xABCD1234; return cfg.symbol; }
static void* __stdcall FProc(HMODULE h, const char* n) {
    Log({7, (u)h}); LogText(n); if (h != (HMODULE)0x7777) return cfg.exported ? (void*)0x4321 : nullptr;
    static const std::pair<const char*, void*> table[] = {{"ImagehlpApiVersionEx", &SVersion}, {"SymInitialize", &SInit}, {"SymSetOptions", &SSet}, {"SymGetOptions", &SGet}, {"SymLoadModule", &SLoad}, {"SymGetModuleInfo", &SInfo}, {"SymGetSymFromName", &SFind}, {"BindImage", (void*)0x99}};
    for (int i = 0; i < 8; ++i) if (!strcmp(n, table[i].first)) return cfg.missing == i ? nullptr : table[i].second;
    return nullptr;
}

// Random code: typical prologues, jumps, prefixes and completely random instructions.
static void Code(uint8_t* p, int n) {
    static const char* const parts[] = {"\x8B\xFF", "\x55", "\x8B\xEC", "\x83\xEC\x20", "\x6A\x10", "\x68\x11\x22\x33\x44", "\xE8\x10\x20\x30\x40", "\xEB\x12", "\x74\x33", "\x0F\x84\x44\x33\x22\x11", "\x64\xA1\x18\x11\x11\x11", "\x66\x81\xF9\x34\x12", "\x66\xB8\x34\x12", "\x67\x8B\x44\x24\x08", "\xF6\x44\x24\x04\x01", "\xF7\x44\x24\x04\x01\x02\x03\x04", "\xFF\x74\x24\x08", "\xFF\xD0", "\xC2\x08\x11", "\xC3", "\x8D\x64\x24\x11", "\x81\xEC\x11\x02\x01\x01", "\x90", "\x8B\x04\x25\x11\x11\x11\x11", "\x8B\x44\x25\x05", "\xE9\x10\x11\x12\x13"};
    for (int i = 0; i < n;) {
        if (!R(25)) { for (int k = 14 + R(14); k > 0 && i < n; --k) p[i++] = 0x3E; if (i < n) p[i++] = 0x90; continue; }   // a long instruction: the 26-byte limit
        if (R(3)) { const char* s = parts[R((int)std::size(parts))]; while (*s && i < n) p[i++] = (uint8_t)*s++; }
        else if (R(6)) { p[i++] = (uint8_t)rng(); }
        else { if (R(2)) p[i++] = (uint8_t)Pick({0x26, 0x2E, 0x36, 0x3E, 0x64, 0x65, 0x66, 0x67}); if (i + 6 > n) break; p[i++] = 0xFF; p[i++] = (uint8_t)Pick({0x25, 0x15, 0x10, 0x18, 0x20, 0x28}); *(void**)(p + i) = &W.slotOfSlots[R(8)]; i += 4; }
    }
}
static void Randomize() {
    for (size_t i = 0; i + 4 <= sizeof W; i += 4) *(u*)((char*)&W + i) = rng();
    W.used = 0; W.dis.m_bOperandOverride = R(3) ? 0 : 1; W.dis.m_bAddressOverride = R(3) ? 0 : 1; W.dis.m_ppbTarget = &W.target; W.dis.m_plExtra = &W.extra;
    for (int i = 0; i < 8; ++i) { W.slots[i] = W.code + 0x40 + R(0x80); W.slotOfSlots[i] = W.slots[i]; }
    Code(W.code, sizeof W.code); Code(W.hook, sizeof W.hook); if (!R(6)) { W.code[0x40] = 0xE9; *(int*)&W.code[0x41] = R(0x40); }
    for (DWORD i : {1, 2, 3}) if (!R(4)) ((u*)&W.page)[i] = 0;
    for (auto& s : W.names) { const int n = R(0x5F); for (int i = 0; i < n; ++i) s[i] = (char)('a' + R(26)); s[n] = 0; }
    memset(W.vars, 0, sizeof W.vars); if (!R(6)) *(u*)&W.vars[0x28] = (u)samp::VA(kVars);
    cfg.noMemory = !R(12); cfg.flushFail = R(5) ? 100 : 1 + R(4); cfg.protectFail = R(5) ? 100 : 1 + R(4); cfg.perm = R(12) ? 0x20 : 0; cfg.library = R(12) != 0; cfg.exported = !R(4); cfg.imagehlp = R(8) != 0; cfg.missing = R(2) ? -1 : R(8); cfg.version = (uint16_t)(5 + R(5)); if (!R(8)) cfg.version = 0x8007;
    cfg.moduleInfo = R(6); cfg.symbol = R(6); g_options = rng(); { const int n = R(0x3F); for (int i = 0; i < n; ++i) cfg.module[i] = (char)('A' + R(26)); cfg.module[n] = 0; }
}
static void Globals(bool store) { void* const vars = (void*)samp::VA(kVars); if (store) memcpy(vars, W.vars, sizeof W.vars); else memcpy(W.vars, vars, sizeof W.vars); }
static u Call(void* fn, void* self, const u* a, int n) {
    u lo;
    __asm {
        mov edx, a
        mov ecx, n
        push esi
        mov esi, esp
    next:
        test ecx, ecx
        jz go
        dec ecx
        push dword ptr [edx + ecx * 4]
        jmp next
    go:
        mov ecx, self
        mov eax, fn
        call eax
        mov esp, esi
        pop esi
        mov lo, eax
    }
    return lo;
}
static double CallDouble(void* fn, void* self) {
    double value;
    __asm {
        mov ecx, self
        call fn
        fstp value
    }
    return value;
}
static bool SafeCall(void* fn, void* self, const u* a, int n, char ret, uint64_t& r) {
    __try { if (ret == 'd') *(double*)&r = CallDouble(fn, self); else r = Call(fn, self, a, n); return true; } __except (1) { return false; }
}
using Args = std::vector<u>;
enum Self { NONE, DIS, PAGE };
struct Op { uintptr_t ea; std::function<void(Args&)> args; char ret; int weight; Self self; };
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    const auto env = [](const char* n, int d) { const char* v = getenv(n); return v ? atoi(v) : d; }; const int rounds = env("ROUNDS", 1500); rng.seed(env("SEED", 25));
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES); if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h; InjectDetoursHooks();
    Patch(0x100C6B0A, (void*)&FNew); Patch(0x100C6CC3, (void*)&FDelete);
    const std::map<std::string, void*> fakes = {{"GetCurrentProcess", &FProcess}, {"FlushInstructionCache", &FFlush}, {"VirtualProtect", &FProtect}, {"SetLastError", &FError}, {"FreeLibrary", &FFree}, {"LoadLibraryA", &FLoad}, {"GetProcAddress", &FProc}};
    static std::map<u*, std::pair<u, u>> own;   // the test's own slots: replaced only during the call, because its CRT uses them too
    const auto imports = [&](uintptr_t base, bool theirs) {
        const auto* nt = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew); auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + nt->OptionalHeader.DataDirectory[1].VirtualAddress);
        for (; d->Name; ++d) { auto* names = (u*)(base + d->OriginalFirstThunk); auto* slot = (u*)(base + d->FirstThunk);
            for (; *names; ++names, ++slot) { if (*names >> 31) continue; const auto f = fakes.find((char*)(base + *names + 2)); if (f == fakes.end()) continue;
                DWORD old; VirtualProtect(slot, 4, PAGE_READWRITE, &old); if (theirs) *slot = (u)f->second; else own[slot] = {*slot, (u)f->second}; } } };
    imports((uintptr_t)h, true); imports((uintptr_t)GetModuleHandleA(nullptr), false);


    const auto none = [](Args&) {}; const auto table = [](uintptr_t ea, u i) { return (u)samp::VA(ea) + i * 8; };
    const auto at = [] { return (u)(W.code + 0x40 + R(0x40)); };
    const auto entry = [&](Args& a) { const u p = at(); a = {table(0x100F62E8, *(uint8_t*)p), (u)W.dst, p}; };   // the same table row as for the instruction
    const auto fixedEntry = [&](u op) { return [&, op](Args& a) { const u p = at(); *(uint8_t*)p = (uint8_t)op; if (op == 0xFF && ((((uint8_t*)p)[1] & 0xEF) == 5 || (((uint8_t*)p)[1] & 0xCF) == 5)) *(void**)(p + 2) = &W.slotOfSlots[R(8)]; a = {table(0x100F62E8, op), (u)W.dst, p}; }; };
    const auto any = [&](Args& a) { const u p = at(); if (R(2)) *(uint8_t*)p = (uint8_t)rng(); if (!R(3)) *(uint8_t*)p = 0x0F; a = {R(4) ? (u)W.dst : 0, R(40) ? p : 0}; };
    // A trampoline made by the original, sometimes with a damaged byte.
    const auto installed = [&](Args& a) { cfg.noMemory = false; cfg.flushFail = cfg.protectFail = 100; cfg.perm = 0x20; a = {(u)(W.code + 0x40), (u)W.hook}; if (W.hook[0] == 0xFF) W.hook[0] = 0x55; uint64_t r = 0; g_n = 0; g_active = true; SafeCall((void*)samp::VA(0x100DEA70), nullptr, a.data(), 2, 'i', r); g_active = false;
        a[0] = r ? (u)r : (u)W.arena; if (!R(3)) a[0] = (u)W.arena; if (!R(4)) W.arena[R(0x20)] = (uint8_t)rng(); if (!R(6)) W.arena[0x1F] = (uint8_t)R(0x22); if (!R(6)) W.code[0x40 + R(5)] ^= 1; if (!R(8)) a[1] += 1; cfg.flushFail = R(5) ? 100 : 1 + R(3); cfg.protectFail = R(5) ? 100 : 1 + R(3); cfg.perm = R(12) ? 0x20 : 0; };
    const std::vector<Op> ops = {
        {0x100DFDA0, [](Args& a) { a = {R(2) ? (u)&W.target : 0, R(2) ? (u)&W.extra : 0}; }, 'i', 2, DIS}, {0x100DFE20, none, 'v', 1, DIS}, {0x100DFE40, none, 'v', 1, DIS}, {0x100DFE60, none, 'v', 1, DIS}, {0x100DFE80, none, 'v', 1, DIS},
        {0x100DFEA0, any, 'i', 20, DIS}, {0x100DFF00, entry, 'i', 12, DIS}, {0x100E0100, entry, 'i', 6, DIS}, {0x100E0150, [&](Args& a) { const int off = R(4), size = Pick({1, 2, 4, 4, 3}); a = {(u)W.dst, at(), (u)(off + size), (u)off}; }, 'i', 4, DIS}, {0x100E0230, entry, 'i', 1, DIS},
        {0x100E0250, fixedEntry(0x0F), 'i', 10, DIS}, {0x100E02A0, fixedEntry(0x66), 'i', 8, DIS}, {0x100E02D0, fixedEntry(0x67), 'i', 8, DIS}, {0x100E0300, fixedEntry(0xF6), 'i', 4, DIS}, {0x100E0370, fixedEntry(0xF7), 'i', 4, DIS}, {0x100E03E0, fixedEntry(0xFF), 'i', 8, DIS},
        {0x100DE980, [](Args& a) { a = {R(6) ? (u)W.code : 0, (u)R(5)}; }, 'i', 4, PAGE}, {0x100DEA00, none, 'v', 4, PAGE}, {0x100DEDA0, [](Args& a) { a = {rng()}; }, 'i', 3, PAGE}, {0x100DEDE0, none, 'i', 3, PAGE},
        {0x100DFD70, [&](Args& a) { any(a); a.push_back(R(2) ? (u)&W.target : 0); }, 'i', 10, NONE}, {0x100DF280, [&](Args& a) { const u p = at(); if (R(2)) { *(uint8_t*)p = 0xFF; ((uint8_t*)p)[1] = 0x25; *(void**)(p + 2) = &W.slotOfSlots[R(8)]; } else if (R(2)) *(uint8_t*)p = 0xE9; a = {R(9) ? p : 0, (u)R(2)}; }, 'i', 6, NONE},
        {0x100DEE80, [&](Args& a) { a = {at(), (u)W.hook, R(2) ? at() : 0}; }, 'i', 2, NONE}, {0x100DEEC0, [&](Args& a) { a = {at()}; }, 'i', 1, NONE}, {0x100DEE20, [&](Args& a) { a = {at(), (u)W.hook, (u)(R(30) - 2)}; }, 'i', 3, NONE},
        {0x100DEAF0, [&](Args& a) { a = {at(), (u)W.arena, (u)W.hook}; }, 'i', 20, NONE}, {0x100DEA70, [&](Args& a) { a = {at(), (u)W.hook}; }, 'i', 20, NONE}, {0x100DE810, installed, 'i', 25, NONE}, {0x100DF0C0, none, 'i', 6, NONE}, {0x100DF2F0, [](Args& a) { a = {(u)W.names[0], (u)W.names[1]}; }, 'i', 10, NONE},
    };
    // All combinations: opcode × ModR/M, without a prefix and after 0F, 66, 67.
    int total = 0, tried = 0, wrong = 0;
    for (int prefix : {-1, 0x0F, 0x66, 0x67}) for (int op = 0; op < 256; ++op) for (int mod = 0; mod < 256; ++mod) {
        uint8_t* p = W.code + 0x40; memset(W.code, 0x25, sizeof W.code); int n = 0; if (prefix >= 0) p[n++] = (uint8_t)prefix; p[n++] = (uint8_t)op; p[n++] = (uint8_t)mod; *(void**)(p + n) = &W.slotOfSlots[0]; W.slotOfSlots[0] = W.hook; W.extra = 5;
        u a[3] = {(u)W.dst, (u)p, (u)&W.target}; uint64_t r[2]{}; bool ok[2]; uint8_t copy[2][0x80]; uint8_t* target[2];
        for (int side = 0; side < 2; ++side) { memset(W.dst, 0xAA, sizeof W.dst); W.target = nullptr; g_n = 0; ok[side] = SafeCall(side ? g_reg.at(0x100DFD70).fn : (void*)samp::VA(0x100DFD70), nullptr, a, 3, 'i', r[side]); memcpy(copy[side], W.dst, sizeof W.dst); target[side] = W.target; }
        ++tried; if (ok[0] != ok[1] || r[0] != r[1] || memcmp(copy[0], copy[1], sizeof copy[0]) || target[0] != target[1]) if (!wrong++) printf("FAIL opcode table: prefix %x op %02x modrm %02x: %x %x\n", prefix, op, mod, (u)r[0] - (u)p, (u)r[1] - (u)p);
    }
    if (wrong) ++total;
    std::map<std::string, int> failed, crashed, calls; size_t compared = 0;
    for (int round = 0; round < rounds; ++round) for (const Op& op : ops) for (int k = 0; k < op.weight; ++k) {
        const std::string& name = g_reg.at(op.ea).name; Randomize(); Args a; op.args(a); void* const selves[] = {nullptr, &W.dis, &W.page};
        before = W; const Config config = cfg; uint64_t r[2] = {}; bool ok[2]; static std::vector<u> log[2];
        for (int side = 0; side < 2; ++side) {
            if (side) { W = before; cfg = config; }
            Globals(true); g_n = 0; if (side) for (auto& [slot, v] : own) *slot = v.second;
            g_active = true; ok[side] = SafeCall(side ? g_reg.at(op.ea).fn : (void*)samp::VA(op.ea), selves[op.self], a.data(), (int)a.size(), op.ret, r[side]); g_active = false;
            if (side) for (auto& [slot, v] : own) *slot = v.first;
            Globals(false); log[side].assign(g_log, g_log + g_n); if (!side) after = W;
        }
        ++calls[name]; compared += log[0].size();
        const auto fail = [&](const char* what) { const bool first = !failed[name + " " + what]++; if (first) ++total; return first; };
        if (ok[0] != ok[1]) { fail("crash"); continue; }
        if (!ok[0]) { ++crashed[name]; continue; }
        if (memcmp(&after, &W, sizeof W)) { size_t i = 0; while (((uint8_t*)&after)[i] == ((uint8_t*)&W)[i]) ++i; if (fail("state")) printf("%s: state +%zx (code+%zx, dst+%zx, arena+%zx)\n", name.c_str(), i, i - offsetof(World, code), i - offsetof(World, dst), i - offsetof(World, arena)); }
        if (log[0] != log[1] && fail("log")) { size_t i = 0; while (i < log[0].size() && i < log[1].size() && log[0][i] == log[1][i]) ++i; printf("%s: log at %zu of %zu/%zu:", name.c_str(), i, log[0].size(), log[1].size());
            for (int s = 0; s < 2; ++s) { printf(s ? " |" : ""); for (size_t j = i > 6 ? i - 6 : 0; j < log[s].size() && j < i + 8; ++j) printf(" %x", log[s][j]); } puts(""); }
        if (op.ret == 'b' ? (uint8_t)r[0] != (uint8_t)r[1] : op.ret != 'v' && r[0] != r[1]) if (fail("result")) printf("%s: result %llx %llx\n", name.c_str(), r[0], r[1]);
    }
    for (auto& [ea, r] : g_reg) if (!calls.count(r.name)) { printf("not tested: %s\n", r.name.c_str()); ++total; }
    for (auto& [n, c] : failed) printf("FAIL %s x%d\n", n.c_str(), c);
    for (auto& [n, c] : crashed) printf("both crash: %s x%d of %d\n", n.c_str(), c, calls[n]);
    printf("table cases %d wrong %d; ", tried, wrong); printf("functions %zu, log words %zu, fails: %d\n", g_reg.size(), compared, total);
    return total != 0;
}
