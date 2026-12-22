// Differential test of dxut/UniBuffer.cpp and dxut/EditBox.cpp against the original samp.dll (32-bit, vcvarsall x86; D = samp-re\src\dxut):
//   cl /nologo /std:c++latest /EHa /O2 /utf-8 /I samp-re\src tools\difftest\dxuteditbox_test.cpp D\StrSafe.cpp D\BasicControls.cpp D\SliderAndScrollBar.cpp
//      D\ResourceManager.cpp D\Dialog.cpp D\DialogDraw.cpp D\UniBuffer.cpp D\EditBox.cpp user32.lib
// Both versions take turns on the same memory; memory, the result and the log are compared. Uniscribe, the clipboard and keys are stubs.
// SEED and ROUNDS are environment variables (several processes with different SEEDs can run in parallel).
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <random>
#include <string>
#include <vector>
#include "dxut/DXUT.h"
#include "core/Hook.h"
using namespace dxut;
#pragma warning(disable : 4996)

struct Reg { std::string name; void* fn; };
static std::map<uintptr_t, Reg> g_reg;
size_t samp::hooks::Add(const char* name, uintptr_t ea, void* fn, bool) { g_reg[ea] = {name, fn}; return 0; }
void InjectDxutDialogDrawHooks(); void InjectDxutUniBufferHooks(); void InjectDxutEditBoxHooks();
static void Write(uintptr_t at, const void* src, size_t n) {
    DWORD old; VirtualProtect((void*)at, n, PAGE_EXECUTE_READWRITE, &old); memcpy((void*)at, src, n);
}
static void Jump(uintptr_t p, void* fn) { uint8_t b[5] = {0xE9}; *(int32_t*)(b + 1) = (int32_t)((uintptr_t)fn - p - 5); Write(p, b, 5); }
static void Patch(uintptr_t ea, void* fn) { Jump(samp::VA(ea), fn); }
static void Import(uintptr_t ea, void* fn) { Write(samp::VA(ea), &fn, 4); }
using u = uint32_t;
static std::mt19937 rng;
static int R(int n) { return (int)(rng() % n); }
static float F(float n) { return (rng() % 100000) * n / 100000.0f; }

constexpr int kArena = 0x2800;
struct Analysis { int count; int width[200]; uint8_t attributes[200]; };
#pragma pack(push, 4)
struct World {
    CDXUTDialogResourceManager manager; CDXUTDialog dialog; CDXUTEditBox box; uint8_t pad[0x13 * 200]; CDXUTControl other;
    CDXUTElement elements[9]; char text[0x500]; wchar_t wide[200]; int out[4]; CDXUTControl* focus; bool hideCaret; char ansi[0x804]; wchar_t mask[0x100];
    u usp[7]; HMODULE uspDll; Analysis an[4]; int nextAn; int failAt, failAnalyse; u used; uint8_t arena[kArena];
};
#pragma pack(pop)
static World W, before, after;
static std::vector<u> g_log;
static double g_time; static UINT g_blink; static bool g_shift, g_control, g_open, g_dbcs, g_hasClip; static wchar_t g_clip[200];
static void Log(std::initializer_list<u> v) { g_log.insert(g_log.end(), v); }
static void LogMem(const void* p, size_t n) { g_log.insert(g_log.end(), (u*)p, (u*)p + n / 4); }
static void LogText(const wchar_t* s) { int n = 0; while (s[n] && n < 400) g_log.push_back(s[n++]); g_log.push_back(n); }
static void* Alloc(u n) {
    if (!--W.failAt) { Log({90}); return nullptr; }
    const u need = (n + 7) & ~3u; if (W.used + need > kArena) { Log({95}); return nullptr; }   // a large allocation: only the size is checked
    uint8_t* p = W.arena + W.used; W.used += need; *(u*)p = n; return p + 4;
}
static void* __cdecl FNew(size_t n) { Log({91, n}); return Alloc(n); }
static void* __cdecl FRealloc(void* p, size_t n) { Log({92, (u)p, n}); return nullptr; }
static void __cdecl FDelete(void* p) { Log({93, (u)p}); }
static void __cdecl FFree(void* p) { Log({94, (u)p}); }
static long __fastcall FSprite(void* t, int, CDXUTElement* e, const RECT* r) { Log({2, (u)t, (u)e}); LogMem(e, sizeof *e); LogMem(r, 16); return 0; }
static long __fastcall FRect(void* t, int, const RECT* r, u color) { Log({4, (u)t, color}); LogMem(r, 16); return 0; }
static long __fastcall FText(void* t, int, const wchar_t* s, CDXUTElement* e, const RECT* r, int shadow, int n) {
    Log({3, (u)t, (u)s, (u)e, (u)(uint8_t)shadow, (u)n}); LogText(s); LogMem(e, sizeof *e); LogMem(r, 16); return 0;
}
static void __stdcall Callback(unsigned e, int id, CDXUTControl* c, void* user) { Log({1, e, (u)id, (u)c, (u)user, (u)W.box.m_nCaret, (u)W.box.m_nSelStart}); }
static HWND __cdecl FHwnd() { return (HWND)0x1234; }
static void* __cdecl FTimer() { return (void*)0x4321; }
static double __fastcall FTime(void* t) { Log({5, (u)t}); return g_time; }
static HWND __stdcall FSetCapture(HWND h) { Log({6, (u)h}); return 0; }
static BOOL __stdcall FReleaseCapture() { Log({7}); return 1; }
static SHORT __stdcall FKeyState(int k) { return (k == VK_SHIFT ? g_shift : k == VK_CONTROL && g_control) ? (SHORT)0x8000 : 1; }
static UINT __stdcall FBlink() { return g_blink; }
static BOOL __stdcall FOpen(HWND h) { Log({10, (u)h}); return g_open; }
static BOOL __stdcall FEmpty() { Log({11}); return 1; }
static BOOL __stdcall FClose() { Log({12}); return 1; }
static HANDLE g_clipBlock;
static HANDLE __stdcall FSetClip(UINT f, HANDLE h) { g_clipBlock = h; Log({13, f, (u)GlobalSize(h)}); LogText((wchar_t*)GlobalLock(h)); GlobalUnlock(h); return h; }
static HANDLE __stdcall FGetClip(UINT f) { Log({14, f}); return g_hasClip ? g_clip : nullptr; }   // GMEM_FIXED: block = pointer
static BOOL __stdcall FLead(UINT page, BYTE c) { Log({15, page, c}); return g_dbcs && c >= 0x81 && c < 0xC0; }
static HDC __stdcall FGetDC(void* t) { Log({16, (u)t}); return (HDC)0x77; }
static void* g_fontVtable[16]; static struct { void* vt; } g_font = {g_fontVtable};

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
    Log({23, (u)a, (u)x}); if (x % 29 == 7) return E_FAIL; if (x < 0) { *cp = -1; *trail = x % 4 != 0; return 0; }
    int i = 0; while (i < a->count && x >= a->width[i]) x -= a->width[i++]; if (i == a->count) i += x % 3; *cp = i; *trail = i < a->count && x * 2 > a->width[i]; return 0;
}
static long __stdcall SFree(void** a) { Log({24, (u)*a}); *a = nullptr; return 0; }
static const uint8_t* __stdcall SAttributes(Analysis* a) { return a && a->count % 13 != 12 ? a->attributes : nullptr; }
static const int* __stdcall SOut(Analysis* a) { return a && a->count % 17 != 16 ? &a->count : nullptr; }

static int RandomText(wchar_t* s, int max) {
    const int n = R(8) ? R(min(max, 40) + 1) : R(max + 1); for (int i = 0; i < n; ++i) s[i] = !R(5) ? L' ' : !R(12) ? 0x410 + R(64) : !R(40) ? 0x2500 + R(300) : 33 + R(94); s[n] = 0; return n;
}
static void Randomize() {
    static World noise; static bool ready = false;
    if (!ready || !R(50)) { for (size_t i = 0; i + 4 <= sizeof W; i += 4) *(u*)((char*)&noise + i) = rng(); ready = true; }
    W = noise; W.used = 0; W.nextAn = R(4); W.failAt = 1 << 30; W.failAnalyse = R(12) ? 1 << 30 : 1 + R(3);
    const auto node = (DXUTFontNode*)Alloc(sizeof(DXUTFontNode)); node->pFont = R(12) ? &g_font : nullptr;
    W.manager.m_FontCache = {(DXUTFontNode**)Alloc(4), 1, 1}; W.manager.m_FontCache.m_pData[0] = node;
    CDXUTDialog& d = W.dialog; d.m_pManager = R(25) ? &W.manager : nullptr; d.m_Fonts = {(int*)Alloc(4), 1, 1}; d.m_Fonts.m_pData[0] = 0;
    d.m_bNonUserEvents = R(2); d.m_bKeyboardInput = R(2); d.m_pCallbackEvent = R(8) ? &Callback : nullptr;
    CDXUTEditBox& b = W.box; b.vptr = samp::VA(0x100EB570); b.m_bVisible = R(12) != 0; b.m_bEnabled = R(12) != 0; b.m_bHasFocus = R(2); b.m_bMouseOver = R(2); b.m_pDialog = &d;
    b.m_x = R(50); b.m_y = R(50); b.m_width = 40 + R(200); b.m_height = 20 + R(30); b.m_nBorder = R(9); b.m_nSpacing = R(7);
    b.m_rcBoundingBox = {b.m_x, b.m_y, b.m_x + b.m_width, b.m_y + b.m_height}; b.m_rcText = {b.m_x + 9, b.m_y + 9, b.m_x + b.m_width - 9, b.m_y + b.m_height - 9}; for (RECT& r : b.m_rcRender) r = {R(99), R(99), R(99), R(99)};
    b.m_Elements = {(CDXUTElement**)Alloc(36), 9, 9}; for (int i = 0; i < 9; ++i) { b.m_Elements.m_pData[i] = &W.elements[i]; auto& e = W.elements[i]; e.iFont = 0; for (auto& c : e.TextureColor.Current) c = F(1); for (auto& c : e.FontColor.Current) c = F(1); }
    static wchar_t text[200]; const int n = R(15) ? RandomText(text, 135) : (text[0] = 0), extra = R(3) ? R(60) : 0;
    CUniBuffer& s = b.m_Buffer; s.m_nBufferSize = n + 1 + extra; s.m_pwszBuffer = (wchar_t*)Alloc(s.m_nBufferSize * 2); wcscpy(s.m_pwszBuffer, text);
    s.m_cLeadByte = R(8) ? 0 : (char)rng(); s.m_pFontNode = R(20) ? node : nullptr; s.m_bPassword = !R(4); s.m_bAnalyseRequired = R(2); s.m_Analysis = s.m_bAnalyseRequired && R(2) ? nullptr : &W.an[3];
    static wchar_t dots[200]; for (int i = 0; i < n; ++i) dots[i] = 0x25CF; Measure(W.an[3], s.m_bPassword ? dots : text, n + 1);
    b.m_nCaret = R(4) ? R(n + 1) : R(3) ? n : 0; b.m_nSelStart = R(2) ? b.m_nCaret : R(n + 1); b.m_nFirstVisible = R(2) ? 0 : R(n + 1); b.m_bInsertMode = R(4) != 0; b.m_bPassword = R(8) ? s.m_bPassword : R(2); b.m_bMouseDrag = R(2); b.m_bCaretOn = R(2);
    W.other.vptr = samp::VA(0x100EB2E0); W.other.m_pDialog = &d; CDXUTControl* const all[] = {nullptr, &b, &W.other}; W.focus = all[R(3)];
    const int m = R(5) ? R(60) : R(30) ? R(300) : 0x3F0 + R(0x20); for (int i = 0; i < m; ++i) W.text[i] = R(6) ? (char)(32 + R(95)) : (char)(0xC0 + R(64)); W.text[m] = 0; RandomText(W.wide, 199);
    void* const usp[] = {(void*)&SDigits, (void*)&SAnalyse, (void*)&SCPtoX, (void*)&SXtoCP, (void*)&SFree, (void*)&SAttributes, (void*)&SOut}; memcpy(W.usp, usp, sizeof usp); W.uspDll = (HMODULE)0x55;
    g_time = 100 + F(1); g_blink = R(4) ? 100 + R(900) : rng() | 0x80000000; g_shift = R(2); g_control = !R(3); g_open = R(6) != 0; g_hasClip = R(6) != 0; g_dbcs = !R(3); RandomText(g_clip, R(4) ? 30 : 199);
}
static void Globals(bool store) {
    const struct { void* ours; uintptr_t ea; size_t n; } vars[] = {{&W.hideCaret, 0x10141554, 1}, {W.ansi, 0x10141A78, 0x801}, {W.mask, 0x101422C0, 0x200}, {W.usp, 0x10102BFC, 28}, {&W.uspDll, 0x101424D8, 4}};
    for (auto& v : vars) store ? memcpy((void*)samp::VA(v.ea), v.ours, v.n) : memcpy(v.ours, (void*)samp::VA(v.ea), v.n);
    if (store) ControlFocus() = W.focus; else W.focus = ControlFocus();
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
struct Op { uintptr_t ea; std::function<void(Args&)> args; char ret; int weight; int self; };   // ret: v none, b al, i eax; self: 0 edit box, 1 buffer
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    const auto env = [](const char* n, int d) { const char* v = getenv(n); return v ? atoi(v) : d; }; const int rounds = env("ROUNDS", 1500); rng.seed(env("SEED", 23));
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h; g_fontVtable[8] = (void*)&FGetDC;
    InjectDxutDialogDrawHooks();
    const struct { uintptr_t ea; void* fn; } draws[] = {{0x10086C90, (void*)&FSprite}, {0x10084360, (void*)&FRect}, {0x1008CCC0, (void*)&FText}};
    for (auto& d : draws) { Jump((uintptr_t)g_reg[d.ea].fn, d.fn); Patch(d.ea, d.fn); }
    g_reg.clear(); InjectDxutUniBufferHooks(); InjectDxutEditBoxHooks();
    Patch(0x1007BD40, (void*)&FHwnd); Patch(0x10095CA0, (void*)&FTimer); Patch(0x10092FC0, (void*)&FTime);
    Patch(0x100C6B0A, (void*)&FNew); Patch(0x100C79E6, (void*)&FRealloc); Patch(0x100C6CC3, (void*)&FDelete); Patch(0x100C7275, (void*)&FFree);
    const struct { uintptr_t iat; const char* dll; const char* name; void* fake; } imports[] = {   // fake: patched into the library itself too, because our functions import it directly
        {0x100E5300, "user32", "SetRect"}, {0x100E5350, "user32", "OffsetRect"}, {0x100E5354, "user32", "IntersectRect"}, {0x100E52E0, "user32", "InflateRect"}, {0x100E53D0, "user32", "PtInRect"}, {0x100E52B4, "user32", "SetRectEmpty"},
        {0x100E53E8, "user32", "SetCapture", &FSetCapture}, {0x100E53F0, "user32", "ReleaseCapture", &FReleaseCapture}, {0x100E52B0, "user32", "GetKeyState", &FKeyState}, {0x100E52A0, "user32", "GetCaretBlinkTime", &FBlink},
        {0x100E52D0, "user32", "OpenClipboard", &FOpen}, {0x100E52D4, "user32", "EmptyClipboard", &FEmpty}, {0x100E52DC, "user32", "CloseClipboard", &FClose}, {0x100E52D8, "user32", "SetClipboardData", &FSetClip}, {0x100E52CC, "user32", "GetClipboardData", &FGetClip},
        {0x100E51B0, "kernel32", "GlobalAlloc"}, {0x100E51B4, "kernel32", "GlobalLock"}, {0x100E51B8, "kernel32", "GlobalUnlock"}, {0x100E51BC, "kernel32", "GlobalFree"}, {0x100E51C0, "kernel32", "lstrlenW"}, {0x100E51F4, "kernel32", "lstrlenA"},
        {0x100E5200, "kernel32", "MultiByteToWideChar"}, {0x100E51E4, "kernel32", "WideCharToMultiByte"}, {0x100E51C8, "kernel32", "GetSystemDirectoryA"}, {0x100E51DC, "kernel32", "LoadLibraryA"}, {0x100E5208, "kernel32", "GetProcAddress"},
        {0x100E5198, "kernel32", "IsDBCSLeadByteEx", &FLead}};
    for (auto& i : imports) { void* real = (void*)GetProcAddress(GetModuleHandleA(i.dll), i.name); Import(i.iat, i.fake ? i.fake : real); if (i.fake) Jump((uintptr_t)real, i.fake); }

    const auto none = [](Args&) {}; const auto cp = [] { const int n = lstrlenW(W.box.m_Buffer.m_pwszBuffer); return (u)(R(12) ? R(n + 1) : R(n + 5) - 2); };
    const auto dummy = [](Args& a) { a.assign(13, 0); };
    const Op ops[] = {
        {0x1008EB70, [](Args& a) { a = {(u)&W.dialog}; }, 'i', 1}, {0x1008ECA0, none, 'v', 1}, {0x10090D00, [](Args& a) { a = {(u)R(4)}; }, 'i', 1}, {0x1008EC70, none, 'i', 1}, {0x1008EC90, [](Args& a) { a = {rng()}; }, 'v', 1},
        {0x10085B60, none, 'v', 1}, {0x10088C00, none, 'v', 1}, {0x10084FA0, none, 'v', 2}, {0x1008ECF0, [](Args& a) { const float t = F(0.1f); a = {0x5555, *(u*)&t}; }, 'v', 20},
        {0x10084D60, [&](Args& a) { a = {cp()}; }, 'v', 8}, {0x10084E70, [](Args& a) { a = {(u)W.text, (u)R(2)}; if (!R(5)) W.failAt = 1 + R(2); }, 'v', 4}, {0x10084F40, none, 'i', 2}, {0x10084F50, none, 'v', 4}, {0x100850D0, none, 'v', 3}, {0x10085190, none, 'v', 6},
        {0x10088C10, [](Args& a) { static const u keys[] = {1, 3, 8, 0x16, 0x18}; const int k = R(10); a = {R(8) ? 0x102u : 0x100u + R(4), k < 4 ? keys[R(5)] : k == 4 ? (u)R(0x24) : k == 5 ? 0x3A0u + R(0x100) : k == 6 ? 0x80u + R(0x82) : 32u + R(95), rng()}; if (a[0] == 0x101 && R(2)) a[1] = 0xD; }, 'b', 50},
        {0x100887E0, [](Args& a) { static const u keys[] = {0x23, 0x24, 0x25, 0x27, 0x25, 0x27, 0x2D, 0x2E}; a = {R(15) ? 0x100u : 0x101u, R(5) ? keys[R(8)] : (u)R(0x40), rng()}; }, 'b', 25},
        {0x10088A50, [](Args& a) { const RECT& r = R(5) ? W.box.m_rcText : W.box.m_rcBoundingBox; a = {R(15) ? 0x200u + R(4) : 0x1FEu + R(12), (u)(r.left - 3 + R(r.right - r.left + 6)), (u)(r.top + R(max(1l, r.bottom - r.top))), rng(), rng()}; }, 'b', 25},
        {0x1009B570, [](Args& a) { a = {(u)W.text, (u)W.wide, (u)R(200)}; }, 'v', 2}, {0x10084ED0, [](Args& a) { a = {(u)W.wide}; }, 'i', 2}, {0x10085210, [](Args& a) { a = {(u)W.wide}; }, 'i', 2},
        {0x10084050, dummy, 'i', 1}, {0x10084060, dummy, 'i', 1}, {0x10084070, dummy, 'i', 1}, {0x10084080, dummy, 'i', 1}, {0x10084090, dummy, 'i', 1}, {0x100840A0, dummy, 'i', 1}, {0x100840B0, dummy, 'i', 1},
        {0x1009B8D0, [](Args&) { if (R(4)) W.uspDll = nullptr; }, 'v', 1}, {0x1009BA20, [](Args& a) { a = {(u)(R(300) - 3)}; if (!R(5)) W.failAt = 1; }, 'i', 2, 1}, {0x1009B2B0, none, 'v', 1, 1},
        {0x1009B0B0, [](Args& a) { a = {(u)(R(3) ? R(400) - 1 : 0x7FF0 + R(0x9000))}; if (!R(6)) W.box.m_Buffer.m_nBufferSize = 0xFFFF; if (!R(5)) W.box.m_Buffer = {}; if (!R(5)) W.failAt = 1; }, 'b', 4, 1},
        {0x1009B180, none, 'i', 3, 1}, {0x1009B2E0, [&](Args& a) { a = {cp()}; }, 'i', 1, 1}, {0x1009B300, [&](Args& a) { a = {cp(), rng()}; if (!R(9)) W.failAt = 1; }, 'b', 5, 1},
        {0x1009B390, [&](Args& a) { a = {cp(), rng() & 0xFF}; }, 'b', 4, 1}, {0x1009BA60, [&](Args& a) { a = {(u)R(5), rng() & 0xFF}; if (W.box.m_Buffer.m_cLeadByte) a[0] = cp(); }, 'b', 4, 1},
        {0x1009B440, [&](Args& a) { a = {cp()}; }, 'b', 3, 1}, {0x1009B4A0, [](Args& a) { const int n = lstrlenW(W.box.m_Buffer.m_pwszBuffer); a = {(u)R(n + 3), (u)W.wide, (u)(R(3) ? -1 : R(lstrlenW(W.wide) + 1))}; if (!R(6)) W.failAt = 1; }, 'b', 5, 1},
        {0x1009B810, [](Args& a) { a = {(u)W.wide}; if (!R(4)) W.failAt = 1 + R(2); }, 'b', 3, 1}, {0x1009B870, [](Args& a) { a = {(u)W.text}; if (!R(6)) W.failAt = 1 + R(2); }, 'b', 3, 1},
        {0x1009B5E0, [&](Args& a) { a = {cp(), (u)R(2), (u)&W.out[0]}; }, 'i', 3, 1}, {0x1009B620, [](Args& a) { a = {(u)(R(700) - 40), (u)&W.out[0], (u)&W.out[1]}; }, 'i', 5, 1},
        {0x1009B6B0, [&](Args& a) { a = {cp(), (u)&W.out[0]}; }, 'v', 5, 1}, {0x1009B740, [&](Args& a) { a = {cp(), (u)&W.out[0]}; }, 'v', 5, 1},
    };
    std::map<std::string, int> failed, crashed, calls; int total = 0; size_t compared = 0;
    for (int round = 0; round < rounds; ++round) for (const Op& op : ops) for (int k = 0; k < op.weight; ++k) {
        const std::string& name = g_reg[op.ea].name; Randomize(); Args a; op.args(a);
        before = W; u r[2] = {}; bool ok[2]; static std::vector<u> log[2]; void* self = op.self ? (void*)&W.box.m_Buffer : &W.box;
        for (int side = 0; side < 2; ++side) {
            if (side) W = before;
            Globals(true); g_log.clear(); g_clipBlock = nullptr; ok[side] = SafeCall(side ? g_reg[op.ea].fn : (void*)samp::VA(op.ea), self, a.data(), (int)a.size(), r[side]);
            if (g_clipBlock) Log({17, GlobalFlags(g_clipBlock)});   // was the block freed after CloseClipboard
            Globals(false); log[side].swap(g_log); if (!side) after = W;
        }
        ++calls[name]; compared += log[0].size();
        const auto fail = [&](const char* what) { if (!failed[name + " " + what]++) ++total; };
        if (ok[0] != ok[1]) { fail("crash"); continue; }
        if (!ok[0]) { ++crashed[name]; continue; }
        if (memcmp(&after, &W, sizeof W)) {
            size_t i = 0; while (((uint8_t*)&after)[i] == ((uint8_t*)&W)[i]) ++i;
            if (!failed.count(name + " state")) printf("%s: state +%zx (box+%zx, arena+%zx) %08x %08x\n", name.c_str(), i, i - offsetof(World, box), i - offsetof(World, arena), *(u*)((char*)&after + i), *(u*)((char*)&W + i));
            fail("state");
        }
        if (log[0] != log[1]) {
            if (!failed.count(name + " log")) { size_t i = 0; while (i < log[0].size() && i < log[1].size() && log[0][i] == log[1][i]) ++i; printf("%s: log at %zu of %zu/%zu\n", name.c_str(), i, log[0].size(), log[1].size()); }
            fail("log");
        }
        if (op.ret == 'b' ? (uint8_t)r[0] != (uint8_t)r[1] : op.ret == 'i' && r[0] != r[1]) fail("result");
    }
    for (auto& [ea, r] : g_reg) if (!calls.count(r.name)) { printf("not tested: %s\n", r.name.c_str()); ++total; }
    for (auto& [n, c] : failed) printf("FAIL %s x%d\n", n.c_str(), c);
    for (auto& [n, c] : crashed) printf("both crash: %s x%d of %d\n", n.c_str(), c, calls[n]);
    printf("functions %zu, log words %zu, fails: %d\n", g_reg.size(), compared, total);
    return total != 0;
}
