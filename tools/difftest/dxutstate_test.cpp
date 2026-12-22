// Differential test of dxut/State.cpp and dxut/TimerAndCache.cpp (and CDXUTIMEEditBox::IsImeActive) against the original samp.dll (32-bit, vcvarsall x86; D = samp-re\src\dxut):
//   cl /nologo /std:c++latest /EHa /O2 /utf-8 /I samp-re\src tools\difftest\dxutstate_test.cpp D\*.cpp user32.lib advapi32.lib
// Both versions take turns on the same memory; globals, objects, the result and the log are compared. Win32, files and COM are stubs.
// SEED and ROUNDS are environment variables.
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <random>
#include <string>
#include <vector>
#include "dxut/Ime.h"
#include "dxut/State.h"
#include "core/Hook.h"
using namespace dxut;
#pragma warning(disable : 4996)

struct Reg { std::string name; void* fn; };
static std::map<uintptr_t, Reg> g_reg;
size_t samp::hooks::Add(const char* name, uintptr_t ea, void* fn, bool) { g_reg[ea] = {name, fn}; return 0; }
void InjectDxutImeHooks(); void InjectDxutStateHooks(); void InjectDxutTimerAndCacheHooks();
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


constexpr uintptr_t kVars = 0x10140CE0, kSafe = 0x10102BF4;
struct Com { void* vt; int refs; };
#pragma pack(push, 4)
struct World {
    uint8_t vars[0x2E00]; uint8_t safe[4]; DXUTState state; DXUTDeviceSettings settings; CDXUTTimer timer; CDXUTResourceCache cache; Com com[24];
    char out[0x140]; char leaf[0x140]; char text[3][0x140]; u used; uint8_t arena[0x6000];
};
#pragma pack(pop)
static World W, before, after;
static u g_log[1 << 18]; static size_t g_n; static bool g_active;   // g_active: the function under test is running
static void Put(u v) { if (g_n == std::size(g_log)) RaiseException(0xE0000001, 0, 0, nullptr); g_log[g_n++] = v; }
static void Log(std::initializer_list<u> v) { for (u x : v) Put(x); }
static void LogMem(const void* p, size_t n) { for (size_t i = 0; i < n / 4; ++i) Put(((u*)p)[i]); }
static void LogText(const char* s) { int n = 0; while (s[n] && n < 600) Put(s[n++]); Put(n); }


static struct Config { int existsAt, attributes; char module[MAX_PATH + 1]; int moduleResult; BOOL remote, qpf; int64_t ticks, now; DWORD tick; bool noRealloc; } cfg;
static void* Alloc(u n) { uint8_t* p = W.arena + W.used; if (W.used + n > sizeof W.arena) return nullptr; W.used += (n + 3) & ~3u; return p; }
static void* __cdecl FRealloc(void* p, size_t n) { Log({92, (u)p, n}); return cfg.noRealloc ? nullptr : Alloc(min(n, 0x100u)); }
static void __cdecl FDelete(void* p) { Log({93, (u)p}); }
static void __cdecl FFree(void* p) { Log({94, (u)p}); }
static int __cdecl FAtExit(void* f) { Log({95, (u)f}); return 0; }
static int __cdecl FPrintf(char* out, size_t n, const char* format, va_list args) { g_active = false; const int r = _vsnprintf(out, n, format, args); g_active = true; Log({96, n}); LogText(format); return r; }
static void __stdcall FInit(void* p) { Log({1, (u)p}); }
static void __stdcall FEnter(void* p) { Log({2, (u)p, (u)*(uint8_t*)samp::VA(kSafe)}); }
static void __stdcall FLeave(void* p) { Log({3, (u)p}); }
static void __stdcall FDeleteCs(void* p) { Log({4, (u)p}); }
static int __stdcall FMessage(HWND h, const char* text, const char* title, UINT type) { Log({5, (u)h, type}); LogText(text); LogText(title); return 1; }
static LRESULT __stdcall FSend(HWND h, UINT m, WPARAM w, LPARAM l) { Log({6, (u)h, m, w, (u)l}); return 0; }
static int __stdcall FMetrics(int i) { Log({7, (u)i}); return cfg.remote; }
static BOOL __stdcall FFrequency(LARGE_INTEGER* v) { Log({8}); v->QuadPart = cfg.ticks; return cfg.qpf; }
static BOOL __stdcall FCounter(LARGE_INTEGER* v) { Log({9}); v->QuadPart = cfg.now; return 1; }
static DWORD __stdcall FTick() { Log({10}); return cfg.tick; }
static DWORD __stdcall FAttributes(const char* path) { Log({11}); LogText(path); return --cfg.existsAt ? INVALID_FILE_ATTRIBUTES : cfg.attributes; }
static DWORD __stdcall FModule(HMODULE m, char* out, DWORD n) { Log({12, (u)m, n}); if (cfg.moduleResult) strcpy(out, cfg.module); return cfg.moduleResult; }
static DWORD __stdcall FFull(const char* path, DWORD n, char* out, char** part) {   // resolves "." and ".." without touching the disk
    Log({13, n}); LogText(path); char full[0x300]; if (path[0] == '.' || path[1] != ':') sprintf(full, "D:\\games\\san\\%s", path); else strcpy(full, path); std::vector<std::string> parts;
    for (char* s = strtok(full + 2, "\\"); s; s = strtok(nullptr, "\\")) { if (!strcmp(s, "..")) { if (!parts.empty()) parts.pop_back(); } else if (strcmp(s, ".")) parts.push_back(s); }
    std::string r = std::string(full, 2); for (auto& p : parts) r += "\\" + p; if (parts.empty()) r += "\\"; if (r.size() >= n) return (DWORD)r.size() + 1;
    strcpy(out, r.c_str()); *part = parts.empty() ? (strlen(path) % 2 ? nullptr : out + r.size()) : out + r.size() - parts.back().size(); return (DWORD)r.size();
}
// COM: logs the method number and the object; Release returns the count that is left.
template <int I> static long __stdcall Method(Com* c) { Log({20, (u)I, (u)c}); return I == 2 ? c->refs : 0; }
template <int... I> static void Fill(void** t, std::integer_sequence<int, I...>) { ((t[I] = (void*)&Method<I>), ...); }
static void* g_vtable[0x50];
static void __stdcall CallbackA(void* user) { Log({30, (u)user, samp::Var<DXUTState>(0x10140D20).m_InsideDeviceCallback}); }
static void __stdcall CallbackB(void* user) { Log({31, (u)user, samp::Var<DXUTState>(0x10140D20).m_InsideDeviceCallback}); }

static void* RandomCom() { return R(4) ? &W.com[R(24)] : nullptr; }
template <class A> static void FillArray(A& a, int max, bool nulls) {
    const int n = R(3) ? R(max + 1) : 0, extra = R(4); a.m_pData = n + extra || R(2) ? (decltype(a.m_pData))Alloc((n + extra + 1) * sizeof *a.m_pData) : nullptr; a.m_nSize = n; a.m_nMaxSize = a.m_pData ? n + extra : 0;
    for (int i = 0; i < n * (int)(sizeof *a.m_pData / 4); ++i) ((u*)a.m_pData)[i] = rng();
    for (int i = 0; i < n; ++i) { void** object = (void**)((uint8_t*)&a.m_pData[i + 1] - 4); *object = nulls ? RandomCom() : &W.com[R(24)]; }
    if constexpr (requires { a.m_pData->Pool; }) for (int i = 0; i < n; ++i) a.m_pData[i].Pool = R(2) ? 0 : R(4);
}
static void RandomState(DXUTState& s) {
    s.m_D3D = RandomCom(); s.m_D3DDevice = R(8) ? RandomCom() : nullptr; s.m_CurrentDeviceSettings = R(4) ? &W.settings : nullptr; for (bool* b : {&s.m_AllowShortcutKeys, &s.m_ShowMsgBoxOnError, &s.m_DeviceCreated, &s.m_DeviceObjectsCreated, &s.m_DeviceObjectsReset, &s.m_InsideDeviceCallback, &s.m_KeyboardFlag}) *b = R(3) != 0;
    if (!R(4)) s.m_HWNDDeviceWindowed = s.m_HWNDDeviceFullScreen = nullptr; s.m_DeviceLostFunc = R(3) ? &CallbackA : nullptr; s.m_DeviceDestroyedFunc = R(3) ? &CallbackB : nullptr; s.m_WindowTitle[0] = R(2) ? 'T' : 0; s.m_WindowTitle[R(20) + 1] = 0; s.m_Time = F(1000);
}
static void Text(char* s, int max, bool slashes) { const int n = R(max); for (int i = 0; i < n; ++i) s[i] = slashes && !R(9) ? '\\' : !R(12) ? '.' : (char)('a' + R(26)); s[n] = 0; }
static void Randomize() {
    static World noise; static int left = 0; if (!left--) { left = 50; for (size_t i = 0; i + 4 <= sizeof W; i += 4) *(u*)((char*)&noise + i) = rng(); }
    W = noise; W.used = 0; W.safe[0] = R(3) != 0; for (Com& c : W.com) c = {g_vtable, R(3)}; W.settings.Windowed = R(3) ? R(2) : rng();
    const auto at = [](uintptr_t ea) { return W.vars + (ea - kVars); };
    RandomState(W.state); RandomState(*(DXUTState*)at(0x10140D20)); *(u*)at(0x101414E0) = R(5) ? rng() | 1 : rng() & ~1u; *(u*)at(0x10143AD8) = R(4) ? rng() | 1 : rng() & ~1u; *(u*)at(0x10143AB0) = R(3) ? rng() | 1 : rng() & ~1u;
    for (CDXUTResourceCache* c : {&W.cache, (CDXUTResourceCache*)at(0x10143AB4)}) { FillArray(c->m_TextureCache, 5, true); FillArray(c->m_EffectCache, 4, false); FillArray(c->m_FontCache, 4, false); }
    for (CDXUTTimer* t : {&W.timer, (CDXUTTimer*)at(0x10143A8C)}) { t->m_bUsingQPF = R(5) != 0; t->m_llStopTime = R(2) ? 0 : ((int64_t)rng() << 16) - R(2) * (1ll << 40); if (!R(5)) t->m_llStopTime = 1ll << 32; if (!R(5)) t->m_llStopTime = -t->m_llStopTime; t->m_llQPFTicksPerSec = 1 + ((int64_t)rng() >> R(20)); }
    at(0x1014392B)[0] = !R(3); at(0x10141556)[0] = !R(3); cfg.tick = rng(); *(u*)at(0x10141558) = cfg.tick - (R(8) ? 280 + R(40) : rng());
    Text((char*)at(0x10143988), 40, true); if (R(2)) *at(0x10143988) = 0; Text(W.leaf, R(6) ? 30 : 0x130, true); for (auto& t : W.text) Text(t, R(6) ? 40 : 0x130, true); if (R(4)) memcpy(W.text[0], "C:\\", 3);
    cfg.existsAt = R(3) ? 1 + R(34) : 1000; cfg.attributes = R(100); cfg.moduleResult = R(12); strcpy(cfg.module, "C:\\"); Text(cfg.module + (R(9) ? 3 : 0), R(9) ? 60 : MAX_PATH - 4, true); if (R(3)) strcat(cfg.module, ".ex"); cfg.module[MAX_PATH - 1] = 0;
    cfg.remote = R(2) ? rng() : 0; cfg.qpf = R(3) ? 1 + R(300) : 0; cfg.ticks = 1 + ((int64_t)rng() << R(10)); cfg.now = (int64_t)rng() << R(18); cfg.noRealloc = !R(5);
}
static void Globals(bool store) {
    void* const vars = (void*)samp::VA(kVars); void* const safe = (void*)samp::VA(kSafe);
    if (store) { memcpy(vars, W.vars, sizeof W.vars); memcpy(safe, W.safe, 1); } else { memcpy(W.vars, vars, sizeof W.vars); memcpy(W.safe, safe, 1); }
}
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
enum Self { NONE, STATE, TIMER, CACHE, TEXTURES, EFFECTS, FONTS };
struct Op { uintptr_t ea; std::function<void(Args&)> args; char ret; int weight; Self self; };   // ret: v none, b al, i eax, d st0
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    const auto env = [](const char* n, int d) { const char* v = getenv(n); return v ? atoi(v) : d; }; const int rounds = env("ROUNDS", 1500); rng.seed(env("SEED", 23));
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES); if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h; Fill(g_vtable, std::make_integer_sequence<int, 0x50>());
    InjectDxutImeHooks(); const Reg active = g_reg.at(0x10085CD0); g_reg.clear(); g_reg[0x10085CD0] = active; InjectDxutStateHooks(); InjectDxutTimerAndCacheHooks();
    Patch(0x100C79E6, (void*)&FRealloc); Patch(0x100C6CC3, (void*)&FDelete); Patch(0x100C7275, (void*)&FFree); Patch(0x100C9345, (void*)&FAtExit); Patch(0x100C920F, (void*)&FPrintf);
    const std::map<std::string, void*> fakes = {{"InitializeCriticalSection", &FInit}, {"EnterCriticalSection", &FEnter}, {"LeaveCriticalSection", &FLeave}, {"DeleteCriticalSection", &FDeleteCs}, {"MessageBoxA", &FMessage}, {"SendMessageA", &FSend}, {"GetSystemMetrics", &FMetrics},
        {"QueryPerformanceFrequency", &FFrequency}, {"QueryPerformanceCounter", &FCounter}, {"GetTickCount", &FTick}, {"GetFileAttributesA", &FAttributes}, {"GetModuleFileNameA", &FModule}, {"GetFullPathNameA", &FFull}};
    static std::map<u*, std::pair<u, u>> own;   // the test's own slots: replaced only during the call, because its CRT uses them too
    const auto imports = [&](uintptr_t base, bool theirs) {
        const auto* nt = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew); auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + nt->OptionalHeader.DataDirectory[1].VirtualAddress);
        for (; d->Name; ++d) { auto* names = (u*)(base + d->OriginalFirstThunk); auto* slot = (u*)(base + d->FirstThunk);
            for (; *names; ++names, ++slot) { if (*names >> 31) continue; const auto f = fakes.find((char*)(base + *names + 2)); if (f == fakes.end()) continue;
                DWORD old; VirtualProtect(slot, 4, PAGE_READWRITE, &old); if (theirs) *slot = (u)f->second; else own[slot] = {*slot, (u)f->second}; } } };
    imports((uintptr_t)h, true); imports((uintptr_t)GetModuleHandleA(nullptr), false);

    const auto none = [](Args&) {}; const auto pointer = [](Args& a) { a = {(u)RandomCom()}; }; const auto flag = [](Args& a) { a = {(u)R(2)}; }; const auto index = [](Args& a) { a = {(u)(R(8) - 1)}; }; const auto size = [](Args& a) { a = {(u)(R(3) ? R(50) - 2 : 0)}; };
    const std::vector<Op> ops = {
        {0x100780B0, none, 'v', 1, STATE}, {0x10078110, pointer, 'v', 1, STATE}, {0x10078150, none, 'i', 1, STATE}, {0x10078190, pointer, 'v', 1, STATE}, {0x100781D0, none, 'i', 1, STATE}, {0x10078210, pointer, 'v', 1, STATE}, {0x10078290, pointer, 'v', 1, STATE}, {0x100782D0, none, 'i', 1, STATE},
        {0x10078310, none, 'i', 1, STATE}, {0x10078350, none, 'i', 1, STATE}, {0x10078450, none, 'i', 1, STATE}, {0x100784D0, none, 'i', 1, STATE}, {0x10078B10, none, 'd', 1, STATE}, {0x10078FB0, flag, 'v', 1, STATE}, {0x100791B0, none, 'b', 1, STATE}, {0x10079530, pointer, 'v', 1, STATE},
        {0x100796B0, flag, 'v', 1, STATE}, {0x100798B0, flag, 'v', 1, STATE}, {0x100799B0, flag, 'v', 1, STATE}, {0x100799F0, none, 'b', 1, STATE}, {0x10079A30, flag, 'v', 1, STATE}, {0x10079A70, none, 'b', 1, STATE}, {0x10079E30, none, 'b', 1, STATE}, {0x1007A8B0, none, 'i', 1, STATE},
        {0x1007A930, none, 'i', 1, STATE}, {0x1007ADF0, none, 'i', 1, STATE}, {0x1007AE70, none, 'i', 1, STATE}, {0x1007B2B0, none, 'i', 1, STATE}, {0x1007B2F0, flag, 'v', 1, NONE}, {0x1007B310, none, 'i', 1, NONE}, {0x1007B320, none, 'i', 1, NONE}, {0x1007B330, none, 'b', 2, NONE},
        {0x1007BD40, none, 'i', 3, NONE}, {0x1007BDB0, [](Args& a) { a = {0x80040900u + R(12)}; }, 'v', 8, NONE}, {0x1007C1C0, flag, 'v', 8, NONE}, {0x1007C970, pointer, 'v', 8, NONE}, {0x1007CA30, none, 'i', 3, NONE}, {0x1007D1D0, none, 'i', 1, NONE}, {0x1007D2C0, none, 'd', 1, NONE}, {0x1007D370, none, 'b', 1, NONE}, {0x100E4C20, none, 'v', 2, NONE},
        {0x10085CD0, none, 'b', 6, NONE}, {0x10092E30, none, 'i', 2, TIMER}, {0x10092FC0, none, 'd', 4, TIMER}, {0x10095CA0, none, 'i', 2, NONE}, {0x100958D0, index, 'i', 2, TEXTURES}, {0x10095930, index, 'i', 2, EFFECTS}, {0x10095990, index, 'i', 2, FONTS}, {0x10095A10, size, 'i', 3, TEXTURES}, {0x10095AA0, size, 'i', 3, EFFECTS}, {0x10095B30, size, 'i', 3, FONTS},
        {0x10096F20, size, 'i', 1, TEXTURES}, {0x10096F70, size, 'i', 1, EFFECTS}, {0x10096FC0, size, 'i', 1, FONTS}, {0x100984A0, none, 'i', 4, CACHE}, {0x10098560, none, 'i', 4, CACHE}, {0x10098FC0, none, 'v', 3, CACHE}, {0x100E4C80, none, 'v', 1, NONE}, {0x100990D0, none, 'i', 2, NONE}, {0x10093100, none, 'i', 1, NONE},
        {0x10096030, [](Args& a) { a = {(u)W.out, R(4) ? 0x104u : (u)R(40), (u)W.leaf, (u)W.text[0], (u)W.text[1]}; }, 'b', 6, NONE}, {0x10096190, [](Args& a) { a = {(u)W.out, R(4) ? 0x104u : R(9) ? (u)R(40) : ~0u, R(3) ? (u)W.text[0] : (u)".", (u)W.leaf}; }, 'b', 6, NONE},
        {0x10097120, [](Args& a) { a = {R(20) ? (u)W.out : 0, R(4) ? 0x104u : (u)(R(24) - 2), R(20) ? (u)W.leaf : 0}; }, 'i', 12, NONE},
    };
    std::map<std::string, int> failed, crashed, calls; int total = 0; size_t compared = 0;
    for (int round = 0; round < rounds; ++round) for (const Op& op : ops) for (int k = 0; k < op.weight; ++k) {
        const std::string& name = g_reg.at(op.ea).name; Randomize(); Args a; op.args(a); void* const selves[] = {nullptr, &W.state, &W.timer, &W.cache, &W.cache.m_TextureCache, &W.cache.m_EffectCache, &W.cache.m_FontCache};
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
        if (memcmp(&after, &W, sizeof W)) { size_t i = 0; while (((uint8_t*)&after)[i] == ((uint8_t*)&W)[i]) ++i; if (fail("state")) printf("%s: state +%zx (var %zx, state +%zx, arena+%zx)\n", name.c_str(), i, i + kVars, i - offsetof(World, state), i - offsetof(World, arena)); }
        if (log[0] != log[1] && fail("log")) { size_t i = 0; while (i < log[0].size() && i < log[1].size() && log[0][i] == log[1][i]) ++i; printf("%s: log at %zu of %zu/%zu:", name.c_str(), i, log[0].size(), log[1].size());
            for (int s = 0; s < 2; ++s) { printf(s ? " |" : ""); for (size_t j = i > 6 ? i - 6 : 0; j < log[s].size() && j < i + 8; ++j) printf(" %x", log[s][j]); } puts(""); }
        if (op.ret == 'b' ? (uint8_t)r[0] != (uint8_t)r[1] : op.ret != 'v' && r[0] != r[1]) if (fail("result")) printf("%s: result %llx %llx\n", name.c_str(), r[0], r[1]);
    }
    for (auto& [ea, r] : g_reg) if (!calls.count(r.name)) { printf("not tested: %s\n", r.name.c_str()); ++total; }
    for (auto& [n, c] : failed) printf("FAIL %s x%d\n", n.c_str(), c);
    for (auto& [n, c] : crashed) printf("both crash: %s x%d of %d\n", n.c_str(), c, calls[n]);
    printf("functions %zu, log words %zu, fails: %d\n", g_reg.size(), compared, total);
    return total != 0;
}
