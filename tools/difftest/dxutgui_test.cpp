// Differential test of dxut/StrSafe.cpp, BasicControls.cpp, SliderAndScrollBar.cpp against the original samp.dll (32-bit, vcvarsall x86; D = samp-re\src\dxut):
//   cl /nologo /std:c++latest /EHa /O2 /utf-8 /I samp-re\src tools\difftest\dxutgui_test.cpp D\StrSafe.cpp D\BasicControls.cpp D\SliderAndScrollBar.cpp
//      D\ResourceManager.cpp D\Dialog.cpp D\DialogDraw.cpp user32.lib   (the last three are only needed to link; difftest/dxutdialog_test.cpp tests them)
// Both versions take turns on the same memory: the state is restored, then the result and the log of external calls are compared.
// While our version runs, the image's vtable entries point to our functions.
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <string>
#include <vector>
#include "dxut/DXUT.h"
#include "core/Hook.h"
using namespace dxut;

struct Reg { std::string name; void* fn; };
static std::map<uintptr_t, Reg> g_reg;
size_t samp::hooks::Add(const char* name, uintptr_t ea, void* fn, bool) { g_reg[ea] = {name, fn}; return 0; }
void InjectDxutStrSafeHooks(); void InjectDxutBasicControlsHooks(); void InjectDxutSliderAndScrollBarHooks(); void InjectDxutDialogDrawHooks();

static void Write(uintptr_t at, const void* src, size_t n) {
    DWORD old; VirtualProtect((void*)at, n, PAGE_EXECUTE_READWRITE, &old); memcpy((void*)at, src, n);
}
static void Patch(uintptr_t ea, void* fn) {
    uint8_t b[5] = {0xE9}; const uintptr_t p = samp::VA(ea);
    *(int32_t*)(b + 1) = (int32_t)((uintptr_t)fn - p - 5); Write(p, b, 5);
}
static void Import(uintptr_t ea, void* fn) { Write(samp::VA(ea), &fn, 4); }
static int g_fails = 0; static std::map<std::string, int> g_failed, g_crashed, g_calls;
static std::mt19937 rng(20);
static int R(int n) { return (int)(rng() % n); }
static float F(float n) { return (rng() % 100000) * n / 100000.0f; }

struct World {
    CDXUTDialog dialog; uint8_t pad[14];
    CDXUTStatic text; CDXUTButton button; CDXUTSlider slider; CDXUTScrollBar bar; CDXUTControl base; uint8_t pad2[64];
    CDXUTElement* lists[5][4]; CDXUTElement elements[8];
    CDXUTControl* focus; bool drag; int thumbOffset; char source[600]; RECT rect;
} W, before, after;
static double g_time;
static std::vector<uint32_t> g_log;
static void Log(std::initializer_list<uint32_t> v) { g_log.insert(g_log.end(), v); }
static void LogMem(const void* p, size_t n) { g_log.insert(g_log.end(), (uint32_t*)p, (uint32_t*)p + n / 4); }
static void __stdcall Callback(unsigned e, int id, CDXUTControl* c, void* u) { Log({1, e, (uint32_t)id, (uint32_t)c, (uint32_t)u, c->m_bHasFocus, (uint32_t)ControlFocus()}); }
static long __fastcall FSprite(void* t, int, CDXUTElement* e, RECT* r) { Log({2, (uint32_t)t, (uint32_t)e}); LogMem(e, sizeof *e); LogMem(r, 16); return 0; }
static long __fastcall FText(void* t, int, const char* s, CDXUTElement* e, RECT* r, int shadow, int n) {
    Log({3, (uint32_t)t, (uint32_t)s, (uint32_t)e, (uint32_t)(uint8_t)shadow, (uint32_t)n}); LogMem(e, sizeof *e); LogMem(r, 16); return 0;
}
static void __cdecl FDelete(void* p) { Log({4, (uint32_t)p}); }
static void __cdecl FFree(void* p) { Log({5, (uint32_t)p}); }
static HWND __cdecl FHwnd() { return (HWND)0x1234; }
static double __cdecl FTime() { return g_time; }
static HWND __stdcall FSetCapture(HWND h) { Log({6, (uint32_t)h}); return 0; }
static BOOL __stdcall FReleaseCapture() { Log({7}); return 1; }

static uint32_t Color() { return R(5) ? rng() : (R(2) ? 0 : 0xFFFFFFFF); }
static RECT Rect() { RECT r; r.left = R(60); r.top = R(60); r.right = r.left + R(80); r.bottom = r.top + R(120); return r; }
static void FillControl(CDXUTControl* c, size_t size, uintptr_t vtable, int type, int list) {
    for (size_t i = 0; i < size; ++i) ((uint8_t*)c)[i] = (uint8_t)rng();
    c->vptr = samp::VA(vtable); c->m_bVisible = R(6) != 0; c->m_bMouseOver = R(2); c->m_bHasFocus = R(2); c->m_bIsDefault = R(2); c->m_bEnabled = R(6) != 0;
    c->m_x = R(60); c->m_y = R(60); c->m_width = R(8) ? 1 + R(200) : 0; c->m_height = 1 + R(150);
    c->m_pDialog = &W.dialog; c->m_Type = type; c->m_Elements = {W.lists[list], 4, 4}; c->m_rcBoundingBox = Rect();
}
static void Randomize() {
    for (auto& b : W.pad) b = (uint8_t)rng();
    for (size_t i = 0; i < sizeof W.dialog; ++i) ((uint8_t*)&W.dialog)[i] = (uint8_t)rng();
    W.dialog.m_bNonUserEvents = R(2); W.dialog.m_bKeyboardInput = R(2); W.dialog.m_pCallbackEvent = R(6) ? &Callback : nullptr;
    FillControl(&W.text, sizeof W.text, 0x100EB330, 1, 0); FillControl(&W.button, sizeof W.button, 0x100EB380, 0, 1);
    FillControl(&W.slider, sizeof W.slider, 0x100EB480, 5, 2); FillControl(&W.bar, sizeof W.bar, 0x100EB4D0, 9, 3); FillControl(&W.base, sizeof W.base, 0x100EB2E0, 0, 4);
    W.button.m_bPressed = R(2);
    auto& s = W.slider; s.m_nMin = R(20) - 10; s.m_nMax = s.m_nMin + R(120); s.m_nValue = s.m_nMin + R(s.m_nMax - s.m_nMin + 1); s.m_bPressed = R(2);
    s.m_nButtonX = R(100); s.m_nDragX = R(100); s.m_nDragOffset = R(60) - 30; s.m_rcButton = Rect(); s.m_bCustomButtonColor = R(2);
    auto& b = W.bar; b.m_bShowThumb = R(4) != 0; b.m_rcUpButton = Rect(); b.m_rcDownButton = Rect(); b.m_rcTrack = Rect(); b.m_rcThumb = Rect();
    b.m_nStart = R(4) ? 0 : R(20) - 5; b.m_nEnd = b.m_nStart + R(120); b.m_nPageSize = 1 + R(30); b.m_nPosition = b.m_nStart + R(130) - 5; b.m_LastMouse = {R(120), R(150)};
    if (!R(4)) b.m_nPosition = b.m_nEnd - b.m_nPageSize - 1 + R(3);   // scroll limits
    if (R(2)) { b.m_rcTrack = {10, 20, 30, 150 + R(100)}; b.m_rcThumb = {10, 25 + R(60), 30, 0}; b.m_rcThumb.bottom = b.m_rcThumb.top + 8 + R(30); }
    b.m_Arrow = R(5); b.m_dArrowTS = 100 + F(1);
    g_time = b.m_dArrowTS + (R(3) ? F(0.6f) : R(2) ? 0.33 : 0.05);
    for (int i = 0; i < 5; ++i) for (int j = 0; j < 4; ++j) W.lists[i][j] = &W.elements[R(4) + (j & 1) * 4];
    if (!R(6)) W.lists[4][0] = nullptr;
    for (auto& e : W.elements) {
        for (size_t i = 0; i < sizeof e; ++i) ((uint8_t*)&e)[i] = (uint8_t)rng();
        for (auto& c : e.TextureColor.Current) c = F(1); for (auto& c : e.FontColor.Current) c = F(1);
    }
    CDXUTControl* all[6] = {nullptr, &W.text, &W.button, &W.slider, &W.bar, &W.base}; W.focus = all[R(6)];
    W.drag = R(2); W.thumbOffset = R(40) - 10; const int n = R(5) ? R(40) : 255 + R(20);
    for (int i = 0; i < n; ++i) W.source[i] = 'a' + R(26); W.source[n] = 0; W.rect = Rect();
}
static void Globals(bool store) {
    if (store) { ControlFocus() = W.focus; samp::Var<bool>(0x1014394D) = W.drag; samp::Var<int>(0x10143950) = W.thumbOffset; }
    else { W.focus = ControlFocus(); W.drag = samp::Var<bool>(0x1014394D); W.thumbOffset = samp::Var<int>(0x10143950); }
}
static std::vector<std::pair<uintptr_t, uint32_t[2]>> g_vtables;   // entry address, {original, ours}
static void UseVtables(int which) { for (auto& [at, v] : g_vtables) *(uint32_t*)at = v[which]; }

static uint64_t Call(void* fn, void* self, const uint32_t* a, int n, bool isDouble) {
    (void)isDouble; uint32_t lo, hi;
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
        mov hi, edx
    }
    return lo | (uint64_t)hi << 32;
}
static bool SafeCall(void* fn, void* self, const uint32_t* a, int n, uint64_t& r) {
    __try { r = Call(fn, self, a, n, false); return true; } __except (1) { return false; }
}
// Arguments: m mouse message, k keyboard message, w key, p point (2 words), f time, r rate, b bool, i small integer, c color, s state,
// t text or null, T texture rect or null, o control, 0 zero, u flags. Result: v none, b al, i eax.
struct Op { uintptr_t ea; int cls; const char* args; char ret; };
static const Op kOps[] = {
    {0x10085D00, 7, "ccc", 'v'}, {0x10085DB0, 7, "sfr", 'v'}, {0x10085E80, 6, "iTc", 'v'}, {0x10085ED0, 6, "ici", 'v'}, {0x10085F00, 6, "", 'v'},
    {0x100842B0, 0, "cc", 'v'}, {0x100842D0, 0, "cbo", 'v'}, {0x10084320, 0, "o", 'v'}, {0x10084690, 0, "cccc", 'v'}, {0x100846F0, 0, "", 'v'},
    {0x1008DB30, 5, "0", 'i'}, {0x1008DC70, 5, "", 'v'}, {0x10090B10, 5, "u", 'i'}, {0x1008DB80, 5, "", 'i'}, {0x100873D0, 5, "", 'v'}, {0x1008DB90, 5, "if", 'v'},
    {0x1008DBA0, 5, "mii", 'b'}, {0x1008DBB0, 5, "mii", 'b'}, {0x1008DBC0, 5, "mpii", 'b'}, {0x1008DBD0, 5, "", 'b'}, {0x10083F40, 5, "", 'v'}, {0x10083F50, 5, "", 'v'},
    {0x1008DBE0, 5, "", 'v'}, {0x1008DBF0, 5, "", 'v'}, {0x1008DC00, 5, "", 'v'}, {0x1008DC10, 5, "p", 'i'}, {0x1008DC30, 5, "b", 'v'}, {0x1008DC40, 5, "", 'b'},
    {0x1008DC50, 5, "b", 'v'}, {0x1008DC60, 5, "", 'b'}, {0x100873B0, 5, "c", 'v'}, {0x10084710, 5, "", 'v'},
    {0x1008DCC0, 1, "c", 'i'}, {0x1008DD30, 1, "", 'v'}, {0x10090B30, 1, "u", 'i'}, {0x1008DD40, 1, "if", 'v'}, {0x1008DD20, 1, "p", 'i'}, {0x10087430, 1, "t", 'i'},
    {0x1008DD90, 2, "c", 'i'}, {0x1008DE30, 2, "", 'v'}, {0x10090B50, 2, "u", 'i'}, {0x1008DE40, 2, "if", 'v'}, {0x10084740, 2, "kwi", 'b'}, {0x100847A0, 2, "mpii", 'b'},
    {0x1008DDF0, 2, "", 'b'}, {0x1008DE10, 2, "", 'v'}, {0x1008DDD0, 2, "p", 'i'},
    {0x1008E550, 3, "c", 'i'}, {0x10090CB0, 3, "", 'v'}, {0x10090C90, 3, "u", 'i'}, {0x10087F40, 3, "if", 'v'}, {0x10087CF0, 3, "kwi", 'b'}, {0x10087D90, 3, "mpii", 'b'},
    {0x1008E5A0, 3, "", 'b'}, {0x10084AA0, 3, "p", 'i'}, {0x10084AE0, 3, "", 'v'}, {0x10084B80, 3, "i", 'i'}, {0x10084BD0, 3, "ib", 'v'}, {0x10087F10, 3, "ii", 'v'},
    {0x1008E5C0, 4, "c", 'i'}, {0x1008E670, 4, "", 'v'}, {0x10090CC0, 4, "u", 'i'}, {0x10088340, 4, "if", 'v'}, {0x10084CE0, 4, "kwi", 'b'}, {0x100880C0, 4, "mpii", 'b'},
    {0x10088020, 4, "", 'v'}, {0x10084C10, 4, "", 'v'}, {0x10084CF0, 4, "", 'v'}, {0x100880A0, 4, "i", 'v'}, {0x10084CA0, 4, "i", 'v'}, {0x10088540, 4, "ii", 'v'},
};
static bool SameResult(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b) { return a == b; }

static void Fail(const Op& op, const char* what) { if (g_failed[g_reg[op.ea].name + " " + what]++ == 0) g_fails++; }
static void TestControls(int rounds) {
    void* objects[] = {&W.dialog, &W.text, &W.button, &W.slider, &W.bar, &W.base, &W.elements[0], &W.elements[0].FontColor};
    const uint32_t mouse[] = {0x200, 0x201, 0x202, 0x203, 0x204, 0x1FF}, keys[] = {0x100, 0x101, 0x102, 0xFF};
    CDXUTControl* controls[] = {&W.text, &W.button, &W.slider, &W.bar, &W.base};
    for (int k = 0; k < rounds; ++k) for (const Op& op : kOps) for (int repeat = strchr(op.args, 'p') ? 8 : 1; repeat; --repeat) {
        Randomize();
        uint32_t a[8]; int n = 0;
        for (const char* p = op.args; *p; ++p) switch (*p) {
        case 'm': a[n++] = mouse[R(6)]; break;
        case 'k': a[n++] = keys[R(4)]; break;
        case 'w': a[n++] = R(2) ? 0x20 : 0x1F + R(12); break;
        case 'p': {   // mostly a point inside one of the control's rectangles
            const RECT* zones[] = {&W.bar.m_rcUpButton, &W.bar.m_rcDownButton, &W.bar.m_rcTrack, &W.bar.m_rcThumb, &W.slider.m_rcButton, &W.slider.m_rcBoundingBox, &W.button.m_rcBoundingBox, &W.base.m_rcBoundingBox};
            const RECT& z = *zones[op.cls == 4 ? R(4) : op.cls == 3 ? 4 + R(2) : op.cls == 2 ? 6 : 7];
            if (R(5)) { a[n++] = z.left + R(z.right - z.left + 1); a[n++] = z.top + R(z.bottom - z.top + 1); } else { a[n++] = R(140); a[n++] = R(180); }
            break;
        }
        case 'f': { float f = R(4) ? F(0.1f) : F(3); a[n++] = *(uint32_t*)&f; break; }
        case 'r': { float f = R(5) ? F(1) : 0; a[n++] = *(uint32_t*)&f; break; }
        case 'b': a[n++] = (rng() & 0xFFFFFF00) | R(2); break;
        case 'i': a[n++] = R(140) - 20; break;
        case 'c': a[n++] = Color(); break;
        case 's': a[n++] = R(6); break;
        case 't': a[n++] = R(10) ? (uint32_t)W.source : 0; break;
        case 'T': a[n++] = R(4) ? (uint32_t)&W.rect : 0; break;
        case 'o': a[n++] = (uint32_t)controls[R(5)]; break;
        case 'u': a[n++] = R(4); break;
        case '0': a[n++] = 0; break;
        }
        before = W; uint64_t r[2] = {}; bool ok[2]; std::vector<uint32_t> log[2];
        for (int side = 0; side < 2; ++side) {
            W = before; Globals(true); g_log.clear(); UseVtables(side);
            ok[side] = SafeCall(side ? g_reg[op.ea].fn : (void*)samp::VA(op.ea), objects[op.cls], a, n, r[side]);
            Globals(false); log[side] = g_log; if (!side) after = W;
        }
        UseVtables(0); g_calls[g_reg[op.ea].name]++;
        if (ok[0] != ok[1]) { Fail(op, "crash"); continue; }
        if (!ok[0]) { g_crashed[g_reg[op.ea].name]++; continue; }
        if (memcmp(&after, &W, sizeof W)) {
            size_t i = 0; while (((uint8_t*)&after)[i] == ((uint8_t*)&W)[i]) ++i;
            if (!g_failed.count(g_reg[op.ea].name + " state")) printf("%s: state +%zx %08x %08x\n", g_reg[op.ea].name.c_str(), i, *(uint32_t*)((char*)&after + i), *(uint32_t*)((char*)&W + i));
            Fail(op, "state");
        }
        if (!SameResult(log[0], log[1])) Fail(op, "log");
        if (op.ret == 'b' ? (uint8_t)r[0] != (uint8_t)r[1] : op.ret == 'i' && (uint32_t)r[0] != (uint32_t)r[1]) Fail(op, "result");
    }
}
template <class Ch> static void TestStrings(uintptr_t worker, uintptr_t printfEa, uintptr_t cchCopy, const Ch* format, int rounds) {
    using Copy = long(__stdcall*)(Ch*, size_t, const Ch*); using Print = long(__cdecl*)(Ch*, size_t, const Ch*, ...);
    for (int k = 0; k < rounds; ++k) {
        Ch src[40], out[2][40]; const int n = R(30); for (int i = 0; i < n; ++i) src[i] = (Ch)('a' + R(26)); src[n] = 0;
        for (uintptr_t ea : {worker, cchCopy}) {
            if (!ea) continue;
            const size_t cch = R(30) ? R(33) : (ea == cchCopy ? 0x80000000u + R(5) : 0); long hr[2];
            for (int s = 0; s < 2; ++s) { memset(out[s], 0x55, sizeof out[s]); hr[s] = ((Copy)(s ? g_reg[ea].fn : (void*)samp::VA(ea)))(out[s], cch, src); }
            g_calls[g_reg[ea].name]++;
            if (hr[0] != hr[1] || memcmp(out[0], out[1], sizeof out[0])) { if (!g_failed[g_reg[ea].name]++) g_fails++; }
        }
        const size_t cch = R(30) ? R(45) % 40 : 0x80000000u; const int num = R(10000); long hr[2];
        for (int s = 0; s < 2; ++s) { memset(out[s], 0x55, sizeof out[s]); hr[s] = ((Print)(s ? g_reg[printfEa].fn : (void*)samp::VA(printfEa)))(out[s], cch, format, num, src); }
        g_calls[g_reg[printfEa].name]++;
        if (hr[0] != hr[1] || memcmp(out[0], out[1], sizeof out[0])) { if (!g_failed[g_reg[printfEa].name]++) g_fails++; }
    }
}
#pragma warning(disable : 4996)
int main() {
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h;
    InjectDxutDialogDrawHooks();   // drawing is stubbed in our version too
    void* const ourSprite = g_reg[0x10086C90].fn; void* const ourText = g_reg[0x1008C950].fn; g_reg.clear();
    InjectDxutStrSafeHooks(); InjectDxutBasicControlsHooks(); InjectDxutSliderAndScrollBarHooks();
    Import(0x100E53D0, (void*)&PtInRect); Import(0x100E5300, (void*)&SetRect); Import(0x100E5350, (void*)&OffsetRect); Import(0x100E52B4, (void*)&SetRectEmpty);
    Import(0x100E53E8, (void*)&FSetCapture); Import(0x100E53F0, (void*)&FReleaseCapture);
    Patch(0x10086C90, (void*)&FSprite); Patch(0x1008C950, (void*)&FText); Patch(0x1007BD40, (void*)&FHwnd); Patch(0x1007D2C0, (void*)&FTime);
    Patch(0x100C6CC3, (void*)&FDelete); Patch(0x100C7275, (void*)&FFree); Patch(0x100C920F, (void*)&_vsnprintf);
    Patch(0x100CB2FA, (void*)static_cast<int(__cdecl*)(wchar_t*, size_t, const wchar_t*, va_list)>(&_vsnwprintf));
    for (auto [ours, fake] : {std::pair{ourSprite, (void*)&FSprite}, std::pair{ourText, (void*)&FText}}) {
        uint8_t b[5] = {0xE9}; *(int32_t*)(b + 1) = (int32_t)((uintptr_t)fake - (uintptr_t)ours - 5); Write((uintptr_t)ours, b, 5);
    }
    // our functions import user32 themselves, so the same stubs are patched right into SetCapture / ReleaseCapture
    for (auto [name, fn] : {std::pair{"SetCapture", (void*)&FSetCapture}, std::pair{"ReleaseCapture", (void*)&FReleaseCapture}}) {
        const uintptr_t p = (uintptr_t)GetProcAddress(GetModuleHandleA("user32.dll"), name);
        uint8_t b[5] = {0xE9}; *(int32_t*)(b + 1) = (int32_t)((uintptr_t)fn - p - 5); Write(p, b, 5);
    }
    for (uintptr_t ea = 0x100EB2E0; ea < 0x100EB520; ea += 4) {
        const uintptr_t at = samp::VA(ea); const uint32_t orig = *(uint32_t*)at; auto it = g_reg.find(orig - samp::g_base + 0x10000000);
        Write(at, &orig, 4);
        if (it != g_reg.end()) { g_vtables.emplace_back(); g_vtables.back().first = at; g_vtables.back().second[0] = orig; g_vtables.back().second[1] = (uint32_t)it->second.fn; }
    }
    TestControls(6000);
    TestStrings<char>(0x10077A00, 0x1007BAF0, 0x1007BAD0, "%d:%s", 100000);
    TestStrings<wchar_t>(0x10083E10, 0x10086720, 0, L"%d:%s", 100000);
    for (auto& [ea, r] : g_reg) if (!g_calls.count(r.name) && ea != 0x10077A50 && ea != 0x10083E70) { printf("not tested: %s\n", r.name.c_str()); g_fails++; }
    for (auto& [n, c] : g_failed) printf("FAIL %s x%d\n", n.c_str(), c);
    for (auto& [n, c] : g_crashed) printf("both crash: %s x%d\n", n.c_str(), c);
    printf("functions %zu, vtable entries %zu, fails: %d\n", g_reg.size(), g_vtables.size(), g_fails);
    return g_fails != 0;
}
