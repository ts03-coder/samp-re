// Differential test of dxut/Ime.cpp and dxut/IMEEditBox.cpp against the original samp.dll (32-bit, vcvarsall x86; D = samp-re\src\dxut):
//   cl /nologo /std:c++latest /EHa /O2 /utf-8 /I samp-re\src tools\difftest\dxutime_test.cpp D\StrSafe.cpp D\BasicControls.cpp D\SliderAndScrollBar.cpp D\ResourceManager.cpp
//      D\Dialog.cpp D\DialogDraw.cpp D\ListBox.cpp D\UniBuffer.cpp D\EditBox.cpp D\Ime.cpp D\IMEEditBox.cpp user32.lib advapi32.lib /link /dynamicbase:no /base:0x20000000
// Both versions take turns on the same memory; memory, all IME globals, the result and the call log are compared.
// imm32, version.dll, the registry, keyboard, messages and heap are stubs; for our functions they go into the test's own import table.
// SEED and ROUNDS are environment variables (several processes with different SEEDs can run in parallel).
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <random>
#include <string>
#include <vector>
#include "dxut/Ime.h"
#include "core/Hook.h"
using namespace dxut;
using namespace dxut::ime;
#pragma warning(disable : 4996)

struct Reg { std::string name; void* fn; };
static std::map<uintptr_t, Reg> g_reg;
size_t samp::hooks::Add(const char* name, uintptr_t ea, void* fn, bool) { g_reg[ea] = {name, fn}; return 0; }
void InjectDxutDialogDrawHooks(); void InjectDxutImeHooks(); void InjectDxutIMEEditBoxHooks();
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

constexpr int kArena = 0x3000;
constexpr uintptr_t kVars = 0x10141550, kTables = 0x10102BFC;
struct Analysis { int count; int width[200]; uint8_t attributes[200]; };
#pragma pack(push, 4)
struct World {
    CDXUTDialogResourceManager manager; CDXUTDialog dialog; CDXUTIMEEditBox box; uint8_t pad[0x400]; CDXUTControl other; CDXUTElement elements[10]; CDXUTControl* focus;
    uint8_t vars[0x2400]; uint8_t tables[0xC0]; Analysis an[8]; int nextAn; int failAt, failAnalyse; u used; uint8_t arena[kArena];
};
#pragma pack(pop)
static World W, before, after;
static u g_log[1 << 18]; static size_t g_n; static bool g_active;   // g_active: the function under test is running
static void Put(u v) { if (g_n == std::size(g_log)) RaiseException(0xE0000001, 0, 0, nullptr); g_log[g_n++] = v; }
static void Log(std::initializer_list<u> v) { for (u x : v) Put(x); }
static void LogMem(const void* p, size_t n) { for (size_t i = 0; i < n / 4; ++i) Put(((u*)p)[i]); }
static void LogText(const wchar_t* s) { int n = 0; while (s[n] && n < 600) Put(s[n++]); Put(n); }
static void LogText(const char* s) { int n = 0; while (s[n] && n < 600) Put(s[n++]); Put(n); }

// What the stubs answer during this call: the same for both versions.
struct PrivateBlock { u d[0x40]; };
static struct Config {
    bool progress, context, open, dbcs, codePage, regOpen, regQuery, directory, library, procs, info, value, hash; int platform, lang;
    u layout, layouts[8]; int layoutCount; char imeFile[32]; bool imeName; DWORD infoSize; VS_FIXEDFILEINFO version; DWORD mapping, conversion, tick;
    long cursor, resultBytes, compBytes, attrBytes, clauseBytes; wchar_t result[0x110], comp[0x110]; uint8_t attr[0x100]; u clause[0x100];
    DWORD listBytes; uint8_t list[0x1000]; u reading, readingError; BOOL vertical; wchar_t readingText[16]; bool async[3];
    uint8_t input[0x140]; PrivateBlock block[3]; char directoryName[MAX_PATH + 1];
} cfg;
static double g_time; static UINT g_blink; static bool g_shift, g_control;

static void* Alloc(u n) {
    if (!--W.failAt) { Log({90}); return nullptr; }
    const u need = (n + 7) & ~3u; if (W.used + need > kArena) { Log({95}); return nullptr; }
    uint8_t* p = W.arena + W.used; W.used += need; *(u*)p = n; return p + 4;
}
static void* __cdecl FNew(size_t n) { Log({91, n}); return Alloc(n); }
static void* __cdecl FRealloc(void* p, size_t n) { Log({92, (u)p, n}); void* q = Alloc(n); if (q && p) memcpy(q, p, min(n, (size_t)((u*)p)[-1])); return q; }
static void __cdecl FDelete(void* p) { Log({93, (u)p}); }
static void __cdecl FFree(void* p) { Log({94, (u)p}); }
static wchar_t __cdecl FLower(wchar_t c) { Log({96, c}); return c >= 'A' && c <= 'Z' ? c + 32 : c; }
static unsigned long __cdecl FToul(const wchar_t* s, wchar_t** end, int base) { LogText(s); Log({97, (u)end, (u)base}); u v = 0; while (*s) v = v * 10 + *s++ - '0'; return v; }
static int __cdecl FPrintf(wchar_t* out, size_t n, const wchar_t* format, va_list args) {
    Log({98, n}); LogText(format); const wchar_t* s = *(const wchar_t**)args; const size_t len = wcslen(s) + 1;   // only "%s "
    for (size_t i = 0; i < n && i <= len; ++i) out[i] = i < len - 1 ? s[i] : i == len - 1 ? L' ' : 0;
    return len > n ? -1 : (int)len;
}
static long __fastcall FSprite(void* t, int, CDXUTElement* e, const RECT* r) { Log({2, (u)t, (u)e}); LogMem(e, sizeof *e); LogMem(r, 16); return 0; }
static long __fastcall FRect(void* t, int, const RECT* r, u color) { Log({4, (u)t, color}); LogMem(r, 16); return 0; }
static long __fastcall FText(void* t, int, const wchar_t* s, CDXUTElement* e, const RECT* r, int shadow, int n) {
    Log({3, (u)t, (u)s, (u)e, (u)(uint8_t)shadow, (u)n}); LogText(s); LogMem(e, sizeof *e); LogMem(r, 16); return 0;
}
static long __fastcall FCalc(void* t, int, const wchar_t* s, CDXUTElement* e, RECT* r, int n) {
    Log({9, (u)t, (u)e, (u)n}); LogText(s); LogMem(r, 16); int w = 0; for (int i = 0; s[i] && i != n; ++i) w += 3 + s[i] % 7; r->right = r->left + w; r->bottom = r->top + 9 + (s[0] & 3); return 0;
}
static void __stdcall Callback(unsigned e, int id, CDXUTControl* c, void* user) { Log({1, e, (u)id, (u)c, (u)user, (u)W.box.m_nCaret, (u)W.box.m_nSelStart}); }
static HWND __cdecl FHwnd() { return (HWND)0x1234; }
static void* __cdecl FTimer() { return (void*)0x4321; }
static double __fastcall FTime(void* t) { Log({5, (u)t}); return g_time; }
static HDC __stdcall FGetDC(void* t) { Log({16, (u)t}); return (HDC)0x77; }
static void* g_fontVtable[16]; static struct { void* vt; } g_font = {g_fontVtable};

// ---- user32, kernel32, advapi32 ----
static HWND __stdcall FSetCapture(HWND h) { Log({6, (u)h}); return 0; }
static BOOL __stdcall FReleaseCapture() { Log({7}); return 1; }
static SHORT __stdcall FKeyState(int k) { return (k == VK_SHIFT ? g_shift : k == VK_CONTROL && g_control) ? (SHORT)0x8000 : 1; }
static UINT __stdcall FBlink() { return g_blink; }
static BOOL __stdcall FOpen(HWND h) { Log({10, (u)h}); return 0; }
static LRESULT __stdcall FSendA(HWND h, UINT m, WPARAM w, LPARAM l) { Log({30, (u)h, m, w, (u)l}); return 0; }
static LRESULT __stdcall FSendW(HWND h, UINT m, WPARAM w, LPARAM l) { Log({31, (u)h, m, w, (u)l}); return 0; }
static BOOL __stdcall FPostW(HWND h, UINT m, WPARAM w, LPARAM l) { Log({32, (u)h, m, w, (u)l}); return 1; }
static HWND __stdcall FFocus() { return (HWND)0x4567; }
static void __stdcall FKeybd(BYTE k, BYTE s, DWORD f, ULONG_PTR x) { Log({33, k, s, f, (u)x}); }
static SHORT __stdcall FAsync(int k) { Log({34, (u)k}); return cfg.async[k == VK_MENU ? 0 : k == VK_CONTROL ? 1 : 2] ? (SHORT)0x8001 : 1; }
static HKL __stdcall FLayout(DWORD t) { Log({35, t}); return (HKL)cfg.layout; }
static int __stdcall FLayoutList(int n, HKL* out) { Log({36, (u)n, (u)out}); if (out) memcpy(out, cfg.layouts, 4 * n); return cfg.layoutCount; }
static DWORD __stdcall FTick() { Log({37}); return ++cfg.tick; }
static int __stdcall FLocale(LCID id, LCTYPE type, wchar_t* out, int n) {
    Log({38, id, type, (u)n}); if (type == LOCALE_IDEFAULTANSICODEPAGE) { if (!cfg.codePage) return 0; wcscpy(out, id == 0x804 ? L"936" : L"950"); return 4; }
    const int len = type == LOCALE_SABBREVLANGNAME ? 3 : 1 + (id * 7 + cfg.lang) % (n - 1); for (int i = 0; i < len; ++i) out[i] = 'A' + (id + i * 5 + cfg.lang) % 26; out[len] = 0; return len + 1;
}
static BOOL __stdcall FLead(UINT page, BYTE c) { if (g_active) Log({15, page, c}); return cfg.dbcs && c >= 0x81; }
static BOOL __stdcall FVersionEx(OSVERSIONINFOW* v) { Log({39, v->dwOSVersionInfoSize}); v->dwPlatformId = cfg.platform; return 1; }
static UINT __stdcall FDirectory(char* out, UINT n) { Log({40, n}); if (!cfg.directory) return 0; strcpy(out, cfg.directoryName); return (UINT)strlen(out); }
static HMODULE __stdcall FLoad(const char* s) { Log({41}); LogText(s); return cfg.library ? (HMODULE)(0x700000 + strlen(s)) : nullptr; }
static BOOL __stdcall FFreeLib(HMODULE m) { Log({42, (u)m}); return 1; }
static HANDLE(__stdcall* RealProcessHeap)(); static void*(__stdcall* RealHeapAlloc)(HANDLE, DWORD, SIZE_T); static BOOL(__stdcall* RealHeapFree)(HANDLE, DWORD, void*);
static HANDLE __stdcall FProcessHeap() { return g_active ? (HANDLE)0x66 : RealProcessHeap(); }
static void* __stdcall FHeapAlloc(HANDLE h, DWORD f, SIZE_T n) { if (!g_active) return RealHeapAlloc(h, f, n); Log({43, (u)h, f, n}); return Alloc(n); }
static BOOL __stdcall FHeapFree(HANDLE h, DWORD f, void* p) { if (!g_active) return RealHeapFree(h, f, p); Log({44, (u)h, f, (u)p}); return 1; }
static LSTATUS __stdcall FRegOpen(HKEY k, const char* path, DWORD o, REGSAM a, HKEY* out) { Log({45, (u)k, o, a}); LogText(path); if (!cfg.regOpen) return 2; *out = (HKEY)0x88; return 0; }
static LSTATUS __stdcall FRegQuery(HKEY k, const char* name, DWORD* r, DWORD*, BYTE* data, DWORD* n) { Log({46, (u)k, (u)r, *n}); LogText(name); if (!cfg.regQuery) return 2; *(DWORD*)data = cfg.mapping; return 0; }
static LSTATUS __stdcall FRegClose(HKEY k) { Log({47, (u)k}); return 0; }

// ---- imm32, version.dll, the IME library ----
static uint8_t* __stdcall ILock(HANDLE c) { Log({60, (u)c}); return cfg.input; }
static BOOL __stdcall IUnlock(HANDLE c) { Log({61, (u)c}); return 1; }
static void* __stdcall ILockC(HANDLE c) { Log({62, (u)c}); return &cfg.block[0]; }
static BOOL __stdcall IUnlockC(HANDLE c) { Log({63, (u)c}); return 1; }
static BOOL __stdcall IFrame(DWORD t) { Log({64, t}); return 1; }
static long __stdcall IComposition(HANDLE c, DWORD index, void* out, DWORD n) {
    Log({65, (u)c, index, n}); const auto give = [&](const void* p, long bytes) { if (bytes > 0) memcpy(out, p, bytes); return bytes; };
    switch (index) { case GCS_CURSORPOS: return cfg.cursor; case GCS_RESULTSTR: return give(cfg.result, cfg.resultBytes); case GCS_COMPSTR: return give(cfg.comp, cfg.compBytes);
    case GCS_COMPATTR: Put((u)out); return give(cfg.attr, cfg.attrBytes); case GCS_COMPCLAUSE: Put((u)out); return give(cfg.clause, cfg.clauseBytes); } return -1;
}
static DWORD __stdcall ICandidates(HANDLE c, DWORD index, void* out, DWORD n) { Log({66, (u)c, index, (u)out, n}); if (out) memcpy(out, cfg.list, min(n, cfg.listBytes)); return cfg.listBytes; }
static HANDLE __stdcall IContext(HWND h) { Log({67, (u)h}); return cfg.context ? (HANDLE)0x99 : nullptr; }
static BOOL __stdcall IRelease(HWND h, HANDLE c) { Log({68, (u)h, (u)c}); return 1; }
static HANDLE __stdcall IAssociate(HWND h, HANDLE c) { Log({69, (u)h, (u)c}); return nullptr; }
static BOOL __stdcall IOpen(HANDLE c) { Log({70, (u)c}); return cfg.open; }
static BOOL __stdcall IConversion(HANDLE c, DWORD* a, DWORD* b) { Log({71, (u)c}); *a = cfg.conversion; *b = 0; return 1; }
static UINT __stdcall IFileName(HKL l, char* out, UINT n) { Log({72, (u)l, n}); if (!cfg.imeName) return 0; strcpy(out, cfg.imeFile); return (UINT)strlen(out); }
static BOOL __stdcall INotify(HANDLE c, DWORD a, DWORD i, DWORD v) { Log({73, (u)c, a, i, v, Finalizing()}); return 1; }
static BOOL __stdcall IIsIme(HKL l) { Log({74, (u)l}); return ((u)l >> 28) == 0xE || cfg.hash; }
static UINT __stdcall IReading(HANDLE c, UINT n, wchar_t* out, int* error, BOOL* vertical, UINT* most) { Log({75, (u)c, n, (u)out}); *error = cfg.readingError; *vertical = cfg.vertical; *most = 9; if (out) memcpy(out, cfg.readingText, 2 * min(n, 16u)); return cfg.reading; }
static BOOL __stdcall IShow(HANDLE c, BOOL s) { Log({76, (u)c, (u)s}); return 1; }
static BOOL __stdcall IValue(const void* b, const char* path, void** out, UINT* n) { Log({77, (u)b}); LogText(path); if (!cfg.value) return 0; *out = &cfg.version; *n = sizeof cfg.version; return 1; }
static BOOL __stdcall IInfo(const char* f, DWORD, DWORD n, void* b) { Log({78, n, (u)b}); LogText(f); return cfg.info; }
static DWORD __stdcall IInfoSize(const char* f, DWORD* h) { Log({79}); LogText(f); *h = 0; return cfg.infoSize; }
static FARPROC __stdcall FProc(HMODULE m, const char* name) {
    Log({80, (u)m}); LogText(name); u h = 17; for (const char* s = name; *s; ++s) h = h * 31 + *s; if (!cfg.procs && h % 3 == 1) return nullptr;
    return !strcmp(name, "GetReadingString") ? (FARPROC)&IReading : !strcmp(name, "ShowReadingWindow") ? (FARPROC)&IShow : (FARPROC)h;
}

static void Measure(Analysis& a, const wchar_t* s, int n) {
    a.count = min(n, 199); for (int i = 0; i < 200; ++i) { const u c = i < a.count ? s[i] : 0; a.width[i] = 3 + c % 7; a.attributes[i] = (c == ' ' ? 2 : 0) | (c % 11 == 5 ? 8 : 0) | 4 | (c & 0xF0); }
}
static long __stdcall SDigits(const void* d, u* control, uint16_t* state) { Log({20, (u)d, *control, *state}); *control = 0x99; *state = 0x7; return 0; }
static long __stdcall SAnalyse(HDC dc, const wchar_t* s, int n, int glyphs, int charset, DWORD flags, int width, u* control, uint16_t* state, const int* dx, void* tabs, const uint8_t* cls, void** out) {
    Log({21, (u)dc, (u)n, (u)glyphs, (u)charset, flags, (u)width, *control, *state, (u)dx, (u)tabs, (u)cls, (u)out}); LogText(s);
    if (!--W.failAnalyse) return E_FAIL;
    Analysis& a = W.an[W.nextAn++ & 3]; Measure(a, s, n); *out = &a; return 0;
}
static long __stdcall SCPtoX(Analysis* a, int cp, BOOL trail, int* x) {
    Log({22, (u)a, (u)cp, (u)trail}); if (cp < 0 || cp > a->count) return E_INVALIDARG; int v = 0; for (int i = 0; i < cp + (trail ? 1 : 0); ++i) v += a->width[i]; *x = v; return 0;
}
static long __stdcall SXtoCP(Analysis* a, int x, int* cp, int* trail) {
    Log({23, (u)a, (u)x}); if (cfg.progress) { int i = 0; while (i < a->count && x >= a->width[i]) x -= a->width[i++]; *cp = i ? i : 1; *trail = 0; return 0; }
    if (x % 29 == 7) return E_FAIL; if (x < 0) { *cp = -1; *trail = x % 4 != 0; return 0; }
    int i = 0; while (i < a->count && x >= a->width[i]) x -= a->width[i++]; if (i == a->count) i += x % 3; *cp = i; *trail = i < a->count && x * 2 > a->width[i]; return 0;
}
static long __stdcall SFree(void** a) { Log({24, (u)*a}); *a = nullptr; return 0; }
static const uint8_t* __stdcall SAttributes(Analysis* a) { return a && a->count % 13 != 12 ? a->attributes : nullptr; }
static const int* __stdcall SOut(Analysis* a) { return a && a->count % 17 != 16 ? &a->count : nullptr; }

static int RandomText(wchar_t* s, int max) {
    const int n = R(8) ? R(min(max, 40) + 1) : R(max + 1); for (int i = 0; i < n; ++i) s[i] = !R(5) ? L' ' : !R(12) ? 0x410 + R(64) : !R(40) ? 0x2500 + R(300) : 33 + R(94); s[n] = 0; return n;
}
static const u kLayouts[] = {0x0409, 0x04220422, 0x0411, 0xE0010411, 0x0412, 0xE0010412, 0x0404, 0x0404, 0x0804, 0xE0080404, 0xE0080404, 0xE0090404, 0xE00E0804, 0xE00E0804, 0x0C04, 0x1004};
static const u kIds[] = {0, 0, 0x04010804, 0x04020804, 0x04020404, 0x04030404, 0x04040404, 0x05000404, 0x05010404, 0x05020404, 0x05030804, 0x06000404, 0x04010404, 0x07000404};
static CUniBuffer MakeBuffer(const wchar_t* text, DXUTFontNode* node, int an) {
    CUniBuffer s; memset(&s, 0, sizeof s); const int n = (int)wcslen(text); s.m_nBufferSize = n + 1 + R(60); s.m_pwszBuffer = (wchar_t*)Alloc(s.m_nBufferSize * 2); wcscpy(s.m_pwszBuffer, text);
    s.m_pFontNode = node; s.m_bAnalyseRequired = R(2); s.m_Analysis = s.m_bAnalyseRequired && R(2) ? nullptr : &W.an[an]; Measure(W.an[an], text, n + 1); return s;
}
static void RandomConfig() {
    memset(&cfg, 0, sizeof cfg); cfg.context = R(10) != 0; cfg.open = R(2); cfg.dbcs = R(2); cfg.codePage = R(5) != 0; cfg.regOpen = R(7) != 0; cfg.regQuery = R(7) != 0; cfg.directory = R(9) != 0;
    cfg.library = R(7) != 0; cfg.procs = R(2); cfg.info = R(9) != 0; cfg.value = R(9) != 0; cfg.hash = R(2); cfg.platform = 1 + R(2); cfg.lang = R(99); cfg.layoutCount = R(8); for (u& l : cfg.layouts) l = Pick(kLayouts);
    static const char* const files[] = {"TINTLGNT.IME", "CINTLGNT.IME", "MSTCIPHA.IME", "PINTLGNT.IME", "MSSCIPYA.IME", "tintlgnt.ime", "MsScIpYa.ime", "OTHER.IME", "TINTLGNT.IM"};
    strcpy(cfg.imeFile, Pick(files)); cfg.imeName = R(9) != 0; cfg.infoSize = R(9) ? 60 + R(90) : 0;
    static const u versions[] = {0x40001, 0x40002, 0x40003, 0x40004, 0x50000, 0x50001, 0x50002, 0x50003, 0x60000, 0x70000}; cfg.version.dwFileVersionMS = Pick(versions) | (R(3) ? 0 : rng() & 0xFF00FF00); cfg.version.dwFileVersionLS = R(4);
    cfg.mapping = (0x20 + R(7)) | (rng() & 0xFFFFFF00); cfg.conversion = rng(); cfg.tick = rng(); for (bool& a : cfg.async) a = R(3) == 0;
    cfg.cursor = R(9) ? R(12) : -1 - R(2); const auto text = [](wchar_t* s, long& bytes) { memset(s, 0x41, 0x220); const int n = R(9) ? R(14) : R(40) ? R(41) : 0xFF; for (int i = 0; i < n; ++i) s[i] = R(3) ? 0x3040 + R(80) : 33 + R(90); bytes = R(9) ? n * 2 : -2; if (n && !R(5)) s[n - 1] = 0x3000; if (n && !R(20)) s[R(n)] = 0; };
    text(cfg.result, cfg.resultBytes); text(cfg.comp, cfg.compBytes); for (uint8_t& a : cfg.attr) a = (uint8_t)R(5); cfg.attrBytes = R(9) ? R(20) : R(3) ? 0x100 : -2; u at = 0; for (u& c : cfg.clause) { c = at; at += 1 + R(5); } cfg.clauseBytes = R(9) ? 4 * R(9) : R(3) ? 0x3FC : -2;
    auto* list = (u*)cfg.list; const u count = R(12) ? R(26) : 0; list[1] = 0; list[2] = count; list[3] = count ? R(count) : 0; list[5] = R(20) ? 1 + R(12) : 9; list[4] = count ? (R(2) ? list[3] / list[5] * list[5] : R(count)) : 0;
    u offset = 24 + 4 * (count + 1); for (u i = 0; i < count; ++i) { list[6 + i] = offset; auto* s = (wchar_t*)(cfg.list + offset); const int n = R(25) ? 1 + R(5) : 25 + R(20); for (int k = 0; k < n; ++k) s[k] = 0x4E00 + R(500); s[n] = 0; offset += 2 * n + 2; }
    list[0] = offset; cfg.listBytes = R(12) ? offset : 0; cfg.reading = R(6) ? R(9) : 0; cfg.readingError = R(3) ? R(10) : 99; cfg.vertical = R(2); for (wchar_t& c : cfg.readingText) c = 0x3100 + R(40);
    for (uint8_t& c : cfg.input) c = (uint8_t)rng(); *(u*)(cfg.input + 0x124) = 0x5A5A;
    for (int b = 0; b < 3; ++b) { u* d = cfg.block[b].d; for (int i = 0; i < 0x40; ++i) d[i] = rng(); for (int i : {0x50, 0x60, 0x70, 0x9C}) { d[i / 4] = R(9); d[i / 4 + 1] = R(3) ? R(10) : 99; } d[0x64 / 4] = R(10); d[0x54 / 4] = R(10); if (b < 2) for (int i : {1, 3, 6, 7, 8}) d[i] = R(9) ? (u)&cfg.block[b + 1] : 0; }
    strcpy(cfg.directoryName, "C:\\Windows\\system32"); if (!R(6)) { memset(cfg.directoryName, 'x', MAX_PATH); cfg.directoryName[MAX_PATH - R(14)] = 0; }
}
static void Globals(bool store) {
    void* const vars = (void*)samp::VA(kVars); void* const tables = (void*)samp::VA(kTables);
    if (store) { memcpy(vars, W.vars, sizeof W.vars); memcpy(tables, W.tables, sizeof W.tables); ControlFocus() = W.focus; }
    else { memcpy(W.vars, vars, sizeof W.vars); memcpy(W.tables, tables, sizeof W.tables); W.focus = ControlFocus(); }
}
static uint8_t g_tables[0xC0];
static void Randomize() {
    static World noise; static bool ready = false;
    if (!ready || !R(50)) { for (size_t i = 0; i + 4 <= sizeof W; i += 4) *(u*)((char*)&noise + i) = rng(); ready = true; }
    W = noise; W.used = 0; W.nextAn = R(4); W.failAt = 1 << 30; W.failAnalyse = R(20) ? 1 << 30 : 1 + R(3); memcpy(W.tables, g_tables, sizeof g_tables); RandomConfig();
    const auto node = (DXUTFontNode*)Alloc(sizeof(DXUTFontNode)); node->pFont = &g_font; node->nHeight = 9 + R(9);
    W.manager.m_FontCache = {(DXUTFontNode**)Alloc(4), 1, 1}; W.manager.m_FontCache.m_pData[0] = node;
    CDXUTDialog& d = W.dialog; d.m_pManager = &W.manager; d.m_Fonts = {(int*)Alloc(4), 1, 1}; d.m_Fonts.m_pData[0] = 0; d.m_width = 60 + R(400);
    d.m_bNonUserEvents = R(2); d.m_bKeyboardInput = R(2); d.m_pCallbackEvent = R(8) ? &Callback : nullptr;
    CDXUTIMEEditBox& b = W.box; b.vptr = samp::VA(0x100EB5C0); b.m_bVisible = R(20) != 0; b.m_bEnabled = R(20) != 0; b.m_bHasFocus = R(2); b.m_bMouseOver = R(2); b.m_pDialog = &d;
    b.m_x = R(50); b.m_y = R(50); b.m_width = 60 + R(200); b.m_height = 20 + R(30); b.m_nBorder = R(9); b.m_nSpacing = R(7); b.m_nIndicatorWidth = R(2) ? R(30) : 0; b.m_rcIndicator = {R(99), R(99), R(99), R(99)};
    b.m_rcBoundingBox = {b.m_x, b.m_y, b.m_x + b.m_width, b.m_y + b.m_height}; b.m_rcText = {b.m_x + 9, b.m_y + 9, b.m_x + b.m_width - 9, b.m_y + b.m_height - 9}; for (RECT& r : b.m_rcRender) r = {R(99), R(99), R(99), R(99)};
    b.m_Elements = {(CDXUTElement**)Alloc(40), 10, 10}; for (int i = 0; i < 10; ++i) { b.m_Elements.m_pData[i] = &W.elements[i]; auto& e = W.elements[i]; e.iFont = 0; for (auto& c : e.TextureColor.Current) c = F(1); for (auto& c : e.TextureColor.States) c = rng(); for (auto& c : e.FontColor.Current) c = F(1); }
    static wchar_t text[0x200]; const int n = R(15) ? RandomText(text, 30) : (text[0] = 0); b.m_Buffer = MakeBuffer(text, node, 7);
    b.m_nCaret = R(4) ? R(n + 1) : n; b.m_nSelStart = R(2) ? b.m_nCaret : R(n + 1); b.m_nFirstVisible = R(2) ? 0 : R(n + 1); b.m_bInsertMode = R(3) != 0; b.m_bPassword = 0; b.m_bMouseDrag = R(2); b.m_bCaretOn = R(3) != 0;
    W.other.vptr = samp::VA(0x100EB2E0); W.other.m_pDialog = &d; CDXUTControl* const all[] = {nullptr, &b, &W.other}; W.focus = all[R(3)];
    g_time = 100 + F(1); g_blink = R(4) ? 100 + R(900) : rng() | 0x80000000; g_shift = R(2); g_control = !R(3);

    Globals(true);
    const wchar_t* const none = L""; int length = R(8) ? 1 + R(12) : 0; for (int i = 0; i < length; ++i) text[i] = 0x3040 + R(60); if (length && !R(4)) text[length - 1] = 0x3000; text[length] = 0; CompString() = MakeBuffer(R(9) ? text : none, node, 6); length = CompString().Length();
    CompCaret() = R(3) ? R(length + 1) : length; for (bool* f : {&HideCaret(), &InsertOnType(), &ShowReading(), &VerticalCand(), &ChineseIme(), &HorizontalReading()}) *f = R(2); Enabled() = R(9) != 0; Finalizing() = !R(7);
    CompPoint() = {R(60), R(60)}; VersionDll() = R(2) ? (HMODULE)0x51 : nullptr; Imm32Dll() = R(2) ? (HMODULE)0x52 : nullptr; ImeDll() = R(2) ? (HMODULE)0x53 : nullptr; DefaultContext() = R(3) ? (HANDLE)0x98 : nullptr; samp::Var<HMODULE>(0x101424D8) = (HMODULE)0x55;
    FirstTargetConv() = R(4) ? R(length + 1) : -1; for (int i = 0; i < 0x100; ++i) { CompAttributes()[i] = (uint8_t)(R(2) ? R(4) : 0); CompClauses()[i] = cfg.clause[i]; }
    Layout() = Pick(kLayouts); cfg.layout = R(2) ? Layout() : Pick(kLayouts); LocaleLayout() = R(3) ? Pick(kLayouts) : cfg.layout; ImeIdLayout() = R(4) ? Layout() : Pick(kLayouts); ImeIds()[0] = Pick(kIds); ImeIds()[1] = R(4); ImeState() = R(3);
    CurrentIndicator() = Indicators()[R(5)]; for (LPARAM* p : {&ShiftParam(), &ControlParam(), &AltParam()}) *p = rng();
    ImeCandList& c = CandList(); c.dwCount = R(11); c.dwSelection = R(4) ? R(10) : -1; c.dwPageSize = 1 + R(10); c.nReadingError = R(5) - 1; c.bShowWindow = R(2);
    for (int i = 0; i < 10; ++i) { int k = i < (int)c.dwCount ? R(6) : 0; if (k > 4) k = R(12); for (int j = 0; j < k; ++j) c.awszCandidate[i][j] = 0x4E00 + R(90); c.awszCandidate[i][k] = 0; }
    RandomText(text, 60); c.HoriCand = MakeBuffer(text, node, 5); c.nFirstSelected = R(lstrlenW(text) + 1); c.nHoriSelectedLen = R(6); RandomText(text, 31); text[31] = 0; wcscpy(ReadingString(), text);
    const int x = R(200), y = R(100); c.rcCandidate = {x, y, x + 20 + R(100), y + 10 + R(150)};
    const int locales = R(3); Locales() = {locales ? (CInputLocale*)Alloc(locales * sizeof(CInputLocale)) : nullptr, locales, locales};
    ImmApi& imm = Imm(); imm.LockIMC = &ILock; imm.UnlockIMC = &IUnlock; imm.LockIMCC = &ILockC; imm.UnlockIMCC = &IUnlockC; imm.DisableTextFrameService = &IFrame; imm.GetCompositionString = &IComposition; imm.GetCandidateList = &ICandidates;
    imm.GetContext = &IContext; imm.ReleaseContext = &IRelease; imm.AssociateContext = &IAssociate; imm.GetOpenStatus = &IOpen; imm.GetConversionStatus = &IConversion; imm.GetIMEFileName = &IFileName; imm.NotifyIME = &INotify; imm.IsIME = &IIsIme;
    imm.GetReadingString = R(4) ? nullptr : &IReading; imm.ShowReadingWindow = R(3) ? nullptr : &IShow; imm.VerQueryValue = &IValue; imm.GetFileVersionInfo = &IInfo; imm.GetFileVersionInfoSize = &IInfoSize;
    void* const usp[] = {(void*)&SDigits, (void*)&SAnalyse, (void*)&SCPtoX, (void*)&SXtoCP, (void*)&SFree, (void*)&SAttributes, (void*)&SOut}; memcpy((void*)samp::VA(kTables), usp, sizeof usp);
    Globals(false);
}
// The ends of strings in the layout list are stack garbage.
static void CleanLocales() {
    const LocaleArray& l = Locales(); if ((uint8_t*)l.m_pData < W.arena || (uint8_t*)l.m_pData >= W.arena + kArena) return;
    for (int i = 0; i < l.m_nSize; ++i) { CInputLocale& c = l.m_pData[i]; for (int k = (int)wcsnlen(c.wszLang, 0x40); k < 0x40; ++k) c.wszLang[k] = 0; for (int k = (int)wcsnlen(c.wszLangAbb, 3); k < 3; ++k) c.wszLangAbb[k] = 0; }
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
static bool SafeCall(void* fn, void* self, const u* a, int n, u& r) {
    __try { r = Call(fn, self, a, n); return true; } __except (1) { return false; }
}
using Args = std::vector<u>;
struct Op { uintptr_t ea; std::function<void(Args&)> args; char ret; int weight; };   // ret: v none, b al, i eax
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!getenv("IME_CHILD")) {   // the game address 0xC90000 has to be taken before the heap settles there; the parent process does that
        _putenv_s("IME_CHILD", "1"); char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, MAX_PATH);
        for (int i = 0; i < 50; ++i) {
            STARTUPINFOA start = {sizeof start}; PROCESS_INFORMATION child; if (!CreateProcessA(path, nullptr, nullptr, nullptr, TRUE, CREATE_SUSPENDED, nullptr, nullptr, &start, &child)) break;
            if (VirtualAllocEx(child.hProcess, (void*)0xC90000, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) { DWORD code = 5; ResumeThread(child.hThread); WaitForSingleObject(child.hProcess, INFINITE); GetExitCodeProcess(child.hProcess, &code); return (int)code; }
            TerminateProcess(child.hProcess, 3); WaitForSingleObject(child.hProcess, INFINITE);
        }
        puts("0xC90000 busy"); return 3;
    }
    *(HWND*)0xC97C1C = (HWND)0xABCD;
    const auto env = [](const char* n, int d) { const char* v = getenv(n); return v ? atoi(v) : d; }; const int rounds = env("ROUNDS", 400); rng.seed(env("SEED", 23));
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h; g_fontVtable[8] = (void*)&FGetDC;
    InjectDxutDialogDrawHooks();
    const struct { uintptr_t ea; void* fn; } draws[] = {{0x10086C90, (void*)&FSprite}, {0x10084360, (void*)&FRect}, {0x1008CCC0, (void*)&FText}, {0x100870D0, (void*)&FCalc}};
    for (auto& d : draws) { Jump((uintptr_t)g_reg.at(d.ea).fn, d.fn); Patch(d.ea, d.fn); }
    g_reg.clear(); InjectDxutImeHooks(); InjectDxutIMEEditBoxHooks();
    Patch(0x1007BD40, (void*)&FHwnd); Patch(0x10095CA0, (void*)&FTimer); Patch(0x10092FC0, (void*)&FTime);
    Patch(0x100C6B0A, (void*)&FNew); Patch(0x100C79E6, (void*)&FRealloc); Patch(0x100C6CC3, (void*)&FDelete); Patch(0x100C7275, (void*)&FFree);
    Patch(0x100CB3E5, (void*)&FLower); Patch(0x100CB7A1, (void*)&FToul); Patch(0x100CB2FA, (void*)&FPrintf);
    const std::map<std::string, void*> fakes = {
        {"SetCapture", &FSetCapture}, {"ReleaseCapture", &FReleaseCapture}, {"GetKeyState", &FKeyState}, {"GetCaretBlinkTime", &FBlink}, {"OpenClipboard", &FOpen}, {"SendMessageA", &FSendA}, {"SendMessageW", &FSendW}, {"PostMessageW", &FPostW},
        {"GetFocus", &FFocus}, {"keybd_event", &FKeybd}, {"GetAsyncKeyState", &FAsync}, {"GetKeyboardLayout", &FLayout}, {"GetKeyboardLayoutList", &FLayoutList}, {"GetTickCount", &FTick}, {"GetLocaleInfoW", &FLocale}, {"IsDBCSLeadByteEx", &FLead},
        {"GetVersionExW", &FVersionEx}, {"GetSystemDirectoryA", &FDirectory}, {"LoadLibraryA", &FLoad}, {"FreeLibrary", &FFreeLib}, {"GetProcessHeap", &FProcessHeap}, {"HeapAlloc", &FHeapAlloc}, {"HeapFree", &FHeapFree},
        {"RegOpenKeyExA", &FRegOpen}, {"RegQueryValueExA", &FRegQuery}, {"RegCloseKey", &FRegClose}, {"GetProcAddress", &FProc}};
    RealProcessHeap = &GetProcessHeap; RealHeapAlloc = &HeapAlloc; RealHeapFree = &HeapFree; int patched = 0;
    const auto imports = [&](uintptr_t base, bool resolve) {   // resolve: the loader hasn't filled in samp.dll's table yet
        const auto* nt = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew); auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + nt->OptionalHeader.DataDirectory[1].VirtualAddress);
        std::vector<std::pair<u*, void*>> slots;
        for (; d->Name; ++d) { const auto dll = std::string((char*)(base + d->Name)); auto* names = (u*)(base + d->OriginalFirstThunk); auto* slot = (u*)(base + d->FirstThunk); HMODULE m = resolve ? GetModuleHandleA(dll.c_str()) : nullptr;
            for (; *names; ++names, ++slot) { if (*names >> 31) continue; const char* name = (char*)(base + *names + 2); const auto f = fakes.find(name); void* to = f != fakes.end() ? f->second : m ? (void*)GetProcAddress(m, name) : nullptr; if (to) slots.push_back({slot, to}); } }
        return slots; };
    auto ours = imports((uintptr_t)GetModuleHandleA(nullptr), false), theirs = imports((uintptr_t)h, true);
    for (auto& list : {theirs, ours}) for (auto& [slot, to] : list) { DWORD old; VirtualProtect(slot, 4, PAGE_READWRITE, &old); *slot = (u)to; ++patched; }
    memcpy(g_tables, (void*)samp::VA(kTables), sizeof g_tables);

    const auto none = [](Args&) {}; const auto dummy = [](Args& a) { a.assign(6, 0); }; const auto elapsed = [] { const float t = F(0.1f); return *(u*)&t; };
    const auto wrap = [](auto f) { return [f](Args& a) { cfg.progress = true; f(a); }; };
    const auto edit = [](auto f) { Globals(true); f(); Globals(false); };
    std::vector<Op> ops = {
        {0x1008BB30, none, 'v', 8}, {0x100852D0, none, 'i', 2}, {0x10085CD0, none, 'b', 4}, {0x100857B0, [](Args& a) { a = {(u)R(2)}; }, 'v', 1}, {0x100852A0, [](Args& a) { a = {rng()}; }, 'v', 1}, {0x10085370, [](Args& a) { a = {(u)R(3)}; }, 'i', 40}, {0x100855D0, none, 'v', 15},
        {0x100856D0, none, 'v', 10}, {0x100857C0, none, 'v', 4}, {0x10085850, none, 'v', 2}, {0x1008AAE0, [](Args& a) { a = {R(9) ? Pick(kIds) : rng()}; }, 'v', 25}, {0x1008AC40, [](Args&) { if (!R(12)) W.failAt = 1; }, 'v', 40},
        {0x1008C130, [](Args& a) { static const u m[] = {0x51, 0x1C, 0x1C, 0x10D, 0x10F}; a = {R(9) ? Pick(m) : 0x100 + (u)R(20), (u)R(6), rng()}; if (!R(20)) W.failAt = 1 + R(2); }, 'b', 25},
        {0x1008F1E0, [](Args& a) { a = {(u)&W.dialog}; }, 'i', 2}, {0x1008F2E0, none, 'v', 1}, {0x10090D20, [](Args& a) { a = {(u)R(4)}; }, 'i', 1}, {0x100900A0, wrap([&](Args& a) { a = {0x5555, elapsed()}; }), 'v', 10}, {0x10088F20, none, 'v', 5}, {0x10085B30, none, 'v', 5}, {0x10085300, none, 'v', 3},
        {0x1008F2F0, [&](Args& a) { a = {0x5555, elapsed(), (u)R(2)}; }, 'v', 40}, {0x1008F910, wrap([&](Args& a) { a = {0x5555, elapsed()}; }), 'v', 40}, {0x1008FF50, [&](Args& a) { a = {0x5555, elapsed()}; }, 'v', 4},
        {0x10085880, [](Args& a) { a = {(u)R(2), (u)R(14)}; }, 'v', 10}, {0x10085990, none, 'v', 3}, {0x100859E0, [&](Args& a) { a = {(u)R(2)}; if (!R(3)) edit([] { Layout() = 0x404; InsertOnType() = false; }); }, 'v', 12},
        {0x1008B170, [](Args& a) { static const u m[] = {0x100, 0x101, 0x101, 0x104, 0x105, 0x105, 0x102, 0x10E, 0x10D, 0x281, 0x200}; static const u keys[] = {0x10, 0x11, 0x12}; static const u notify[] = {3, 5, 5, 4, 6, 14}; const int k = R(10);
            if (k < 4) a = {0x10F, 0, (u)((R(2) ? 0x800 : 0) | (R(2) ? 8 : 0) | (R(2) ? 0x80 : 0) | (R(2) ? 0x10 : 0) | (R(2) ? 0x20 : 0))}; else if (k < 8) a = {0x282, (u)(R(3) ? Pick(notify) : R(16)), R(9) ? (u)R(0x1E) : rng()}; else a = {Pick(m), R(3) ? Pick(keys) : (u)R(0x60), rng()};
            if (!R(25)) W.failAt = 1 + R(2); }, 'b', 160},
        {0x10088F80, [&](Args& a) { edit([&] { int x = R(260), y = R(100); const auto& r = CandList().rcCandidate; if (R(2)) x = CompPoint().x - 2 + R(90), y = CompPoint().y - 1 + R(20); else if (R(3)) x = r.left - 1 + R(r.right - r.left + 2), y = r.top - 1 + R(r.bottom - r.top + 2); a = {R(12) ? 0x201u + 2 * R(2) : 0x200u + R(4), (u)x, (u)y, rng(), rng()}; }); }, 'b', 80},
    };
    for (uintptr_t ea = 0x100840C0; ea <= 0x10084240; ea += 0x10) ops.push_back({ea, dummy, 'i', 1});
    std::map<std::string, int> failed, crashed, calls; int total = 0; size_t compared = 0;
    for (int round = 0; round < rounds; ++round) for (const Op& op : ops) for (int k = 0; k < (round < 3 || op.weight > 1 ? op.weight : 0); ++k) {
        const std::string& name = g_reg.at(op.ea).name; Randomize(); Args a; op.args(a);
        before = W; const Config config = cfg; u r[2] = {}; bool ok[2]; static std::vector<u> log[2];
        for (int side = 0; side < 2; ++side) {
            if (side) { W = before; cfg = config; }
            Globals(true); g_n = 0; g_active = true; ok[side] = SafeCall(side ? g_reg.at(op.ea).fn : (void*)samp::VA(op.ea), &W.box, a.data(), (int)a.size(), r[side]); g_active = false;
            CleanLocales(); Globals(false); log[side].assign(g_log, g_log + g_n); if (!side) after = W;
        }
        ++calls[name]; compared += log[0].size();
        const auto fail = [&](const char* what) { if (!failed[name + " " + what]++) ++total; };
        if (ok[0] != ok[1]) { if (!failed.count(name + " crash")) printf("%s: ok %d/%d log %zu/%zu\n", name.c_str(), ok[0], ok[1], log[0].size(), log[1].size()); fail("crash"); continue; }
        if (!ok[0]) { ++crashed[name]; continue; }
        if (memcmp(&after, &W, sizeof W)) {
            size_t i = 0; while (((uint8_t*)&after)[i] == ((uint8_t*)&W)[i]) ++i;
            if (!failed.count(name + " state")) printf("%s(%x,%x,%x): state +%zx (box+%zx, var %zx, arena+%zx) %08x %08x\n", name.c_str(), a.size() > 0 ? a[0] : 0, a.size() > 1 ? a[1] : 0, a.size() > 2 ? a[2] : 0, i, i - offsetof(World, box), i - offsetof(World, vars) + kVars, i - offsetof(World, arena), *(u*)((char*)&after + i), *(u*)((char*)&W + i));
            fail("state");
        }
        if (log[0] != log[1]) {
            if (!failed.count(name + " log")) { size_t i = 0; while (i < log[0].size() && i < log[1].size() && log[0][i] == log[1][i]) ++i; printf("[%x lang %x caret %d focus %d] ", Layout(), cfg.layout, CompCaret(), W.focus == &W.box); printf("%s(%x,%x,%x): log at %zu of %zu/%zu:", name.c_str(), a.size() > 0 ? a[0] : 0, a.size() > 1 ? a[1] : 0, a.size() > 2 ? a[2] : 0, i, log[0].size(), log[1].size());
                for (int s = 0; s < 2; ++s) { printf(s ? " |" : ""); for (size_t j = i > 6 ? i - 6 : 0; j < log[s].size() && j < i + 8; ++j) printf(" %x", log[s][j]); } puts(""); }
            fail("log");
        }
        if (op.ret == 'b' ? (uint8_t)r[0] != (uint8_t)r[1] : op.ret == 'i' && r[0] != r[1]) { if (!failed.count(name + " result")) printf("%s(%x,%x,%x): result %x %x\n", name.c_str(), a.size() > 0 ? a[0] : 0, a.size() > 1 ? a[1] : 0, a.size() > 2 ? a[2] : 0, r[0], r[1]); fail("result"); }
    }
    for (auto& [ea, r] : g_reg) if (!calls.count(r.name)) { printf("not tested: %s\n", r.name.c_str()); ++total; }
    for (auto& [n, c] : failed) printf("FAIL %s x%d\n", n.c_str(), c);
    for (auto& [n, c] : crashed) printf("both crash: %s x%d of %d\n", n.c_str(), c, calls[n]);
    printf("functions %zu, imports %d, log words %zu, fails: %d\n", g_reg.size(), patched, compared, total);
    TerminateProcess(GetCurrentProcess(), total != 0);   // a normal exit would go through the replaced imports
}
