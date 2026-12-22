// Differential test of dxut/ListBox.cpp against the original samp.dll (32-bit, vcvarsall x86; D = samp-re\src\dxut):
//   cl /nologo /std:c++latest /EHa /O2 /utf-8 /I samp-re\src tools\difftest\dxutlistbox_test.cpp D\StrSafe.cpp D\BasicControls.cpp D\SliderAndScrollBar.cpp
//      D\ResourceManager.cpp D\Dialog.cpp D\DialogDraw.cpp D\ListBox.cpp user32.lib
// Both versions take turns on the same memory; memory, the result and the log are compared (drawing, events, allocations, mouse capture).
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
void InjectDxutDialogDrawHooks(); void InjectDxutListBoxHooks();
static void Write(uintptr_t at, const void* src, size_t n) {
    DWORD old; VirtualProtect((void*)at, n, PAGE_EXECUTE_READWRITE, &old); memcpy((void*)at, src, n);
}
static void Jump(uintptr_t p, void* fn) { uint8_t b[5] = {0xE9}; *(int32_t*)(b + 1) = (int32_t)((uintptr_t)fn - p - 5); Write(p, b, 5); }
static void Patch(uintptr_t ea, void* fn) { Jump(samp::VA(ea), fn); }
static void Import(uintptr_t ea, void* fn) { Write(samp::VA(ea), &fn, 4); }
using u = uint32_t;
static std::mt19937 rng(22);
static int R(int n) { return (int)(rng() % n); }
static float F(float n) { return (rng() % 100000) * n / 100000.0f; }

constexpr int kArena = 0x6000, kMaxItems = 12;
struct World {
    CDXUTDialogResourceManager manager; CDXUTDialog dialog; CDXUTListBox box; uint8_t pad[16]; CDXUTControl other;
    CDXUTElement elements[2]; char text[400]; CDXUTControl* focus; bool ready, drag; int thumbOffset; int failAt; u used; uint8_t arena[kArena];
} W, before, after;
static std::vector<u> g_log;
static double g_time; static int g_lines; static SHORT g_shift;
static void Log(std::initializer_list<u> v) { g_log.insert(g_log.end(), v); }
static void LogMem(const void* p, size_t n) { g_log.insert(g_log.end(), (u*)p, (u*)p + n / 4); }
static void* Alloc(u n) {
    if (!--W.failAt) { Log({90}); return nullptr; }
    const u need = (n + 7) & ~3u; if (W.used + need > kArena) { puts("arena overflow"); return nullptr; }
    uint8_t* p = W.arena + W.used; W.used += need; *(u*)p = n; return p + 4;
}
static void* __cdecl FNew(size_t n) { Log({91, n}); return Alloc(n); }
static void* __cdecl FRealloc(void* p, size_t n) {
    Log({92, (u)p, n}); void* r = Alloc(n); if (r && p) memcpy(r, p, min(n, (size_t)((u*)p)[-1])); return r;
}
static void __cdecl FDelete(void* p) { Log({93, (u)p}); }
static void __cdecl FFree(void* p) { Log({94, (u)p}); }
static long __fastcall FSprite(void* t, int, CDXUTElement* e, const RECT* r) { Log({2, (u)t, (u)e}); LogMem(e, sizeof *e); LogMem(r, 16); return 0; }
static long __fastcall FText(void* t, int, const char* s, CDXUTElement* e, const RECT* r, int shadow, int n) {
    Log({3, (u)t, (u)s, (u)e, (u)(uint8_t)shadow, (u)n}); LogMem(e, sizeof *e); LogMem(r, 16); return 0;
}
static void __stdcall Callback(unsigned e, int id, CDXUTControl* c, void* user) { Log({1, e, (u)id, (u)c, (u)user, (u)W.box.m_nSelected, (u)W.box.m_nSelStart}); }
static HWND __cdecl FHwnd() { return (HWND)0x1234; }
static double __cdecl FTime() { return g_time; }
static HWND __stdcall FSetCapture(HWND h) { Log({6, (u)h}); return 0; }
static BOOL __stdcall FReleaseCapture() { Log({7}); return 1; }
static SHORT __stdcall FKeyState(int k) { Log({8, (u)k}); return g_shift; }
static BOOL __stdcall FParameters(UINT a, UINT b, void* out, UINT c) { Log({9, a, b, c}); *(int*)out = g_lines; return 1; }

static void Randomize() {
    for (size_t i = 0; i + 4 <= sizeof W; i += 4) *(u*)((char*)&W + i) = i > offsetof(World, arena) ? i * 0x01010101u ^ 0x5A : rng();
    W.used = 0; W.failAt = 1 << 30;
    const auto node = (DXUTFontNode*)Alloc(sizeof(DXUTFontNode)); node->nHeight = R(12) ? 5 + R(16) : 0;
    W.manager.m_FontCache = {(DXUTFontNode**)Alloc(4), 1, 1}; W.manager.m_FontCache.m_pData[0] = node;
    CDXUTDialog& d = W.dialog; d.m_pManager = R(15) ? &W.manager : nullptr; d.m_Fonts = {(int*)Alloc(4), 1, 1}; d.m_Fonts.m_pData[0] = 0;
    d.m_bNonUserEvents = R(2); d.m_bKeyboardInput = R(2); d.m_pCallbackEvent = R(8) ? &Callback : nullptr;
    const int holders = R(4); d.m_DefaultElements = {(DXUTElementHolder**)Alloc(16), holders, 4};
    for (int i = 0; i < holders; ++i) { auto* h = d.m_DefaultElements.m_pData[i] = (DXUTElementHolder*)Alloc(sizeof(DXUTElementHolder)); h->nControlType = R(5) ? 9 : 8; h->iElement = R(4); }
    CDXUTListBox& b = W.box;
    b.vptr = samp::VA(0x100EB520); b.m_bVisible = R(9) != 0; b.m_bEnabled = R(9) != 0; b.m_bHasFocus = R(2); b.m_bMouseOver = R(2); b.m_pDialog = &d;
    b.m_x = R(50); b.m_y = R(50); b.m_width = 60 + R(100); b.m_height = 40 + R(150); b.m_nSBWidth = R(4) ? 16 : R(30); b.m_nBorder = R(4) ? 6 : R(9); b.m_nMargin = R(4) ? 5 : R(9);
    b.m_rcBoundingBox = {b.m_x, b.m_y, b.m_x + b.m_width, b.m_y + b.m_height}; b.m_rcSelection = {b.m_x + 6, b.m_y + 6, b.m_x + b.m_width - 22, b.m_y + b.m_height - 6};
    b.m_rcText = {b.m_rcSelection.left + 5, b.m_rcSelection.top, b.m_rcSelection.right - 5, b.m_rcSelection.bottom}; b.m_nTextHeight = R(12) ? 5 + R(16) : 0;
    b.m_Elements = {(CDXUTElement**)Alloc(8), 2, 2}; for (int i = 0; i < 2; ++i) { b.m_Elements.m_pData[i] = &W.elements[i]; auto& e = W.elements[i]; e.iFont = 0; for (auto& c : e.TextureColor.Current) c = F(1); for (auto& c : e.FontColor.Current) c = F(1); }
    b.m_nColumns = R(4); for (int& w : b.m_ColumnWidth) w = R(60); b.m_dwStyle = R(3) ? rng() | 1 : rng() & ~1u; b.m_bDrag = R(2);
    const int count = R(8) ? 1 + R(kMaxItems) : 0, extra = R(3); b.m_Items = {count + extra ? (DXUTListBoxItem**)Alloc((count + extra) * 4) : nullptr, count, count + extra};
    for (int i = 0; i < count; ++i) {
        auto* it = b.m_Items.m_pData[i] = (DXUTListBoxItem*)Alloc(sizeof(DXUTListBoxItem)); sprintf(it->strText, "item %d", i);
        it->bSelected = R(2); it->bNoHighlight = !R(5); it->color = R(2) ? rng() : 0;
    }
    b.m_nSelected = count && R(8) ? R(count) : -1 + R(count + 3); b.m_nSelStart = count ? R(count) : 0;
    CDXUTScrollBar& s = b.m_ScrollBar;
    s.vptr = samp::VA(0x100EB4D0); s.m_bVisible = R(9) != 0; s.m_bEnabled = R(6) != 0; s.m_bHasFocus = R(2); s.m_pDialog = &d; s.m_Elements = {(CDXUTElement**)Alloc(16), 4, 4};
    for (int i = 0; i < 4; ++i) s.m_Elements.m_pData[i] = &W.elements[i & 1];
    s.m_rcBoundingBox = {b.m_rcBoundingBox.right - 16, b.m_y, b.m_rcBoundingBox.right, b.m_y + b.m_height}; s.m_x = s.m_rcBoundingBox.left; s.m_y = b.m_y; s.m_width = 16; s.m_height = b.m_height;
    s.m_rcUpButton = {s.m_x, s.m_y, s.m_x + 16, s.m_y + 16}; s.m_rcDownButton = {s.m_x, s.m_y + s.m_height - 16, s.m_x + 16, s.m_y + s.m_height};
    s.m_rcTrack = {s.m_x, s.m_y + 16, s.m_x + 16, s.m_y + s.m_height - 16}; s.m_rcThumb = {s.m_x, s.m_y + 18, s.m_x + 16, s.m_y + 28}; s.m_bShowThumb = R(4) != 0;
    s.m_nStart = 0; s.m_nEnd = count; s.m_nPageSize = 1 + R(8); s.m_nPosition = R(10) ? R(max(1, count - s.m_nPageSize + 1)) : R(6) - 3; s.m_Arrow = R(5); s.m_LastMouse = {R(90), R(90)}; s.m_dArrowTS = 100;
    W.other.vptr = samp::VA(0x100EB2E0); W.other.m_pDialog = &d;
    CDXUTControl* const all[] = {nullptr, &b, &W.other}; W.focus = all[R(3)]; W.ready = R(2); W.drag = !R(6); W.thumbOffset = R(20);
    const int n = R(5) ? R(40) : 90 + R(200); for (int i = 0; i < n; ++i) W.text[i] = 'a' + R(26); W.text[n] = 0;
    g_time = 100 + F(1); g_lines = R(6) - 1; g_shift = R(2) ? (SHORT)0x8000 : 1;
}
static void Globals(bool store) {
    bool& ready = samp::Var<bool>(0x10143955); bool& drag = samp::Var<bool>(0x1014394D); int& offset = samp::Var<int>(0x10143950);
    if (store) { ControlFocus() = W.focus; ready = W.ready; drag = W.drag; offset = W.thumbOffset; } else { W.focus = ControlFocus(); W.ready = ready; W.drag = drag; W.thumbOffset = offset; }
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
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h;
    InjectDxutDialogDrawHooks(); Jump((uintptr_t)g_reg[0x10086C90].fn, (void*)&FSprite); Jump((uintptr_t)g_reg[0x1008C950].fn, (void*)&FText); g_reg.clear();   // drawing is stubbed
    InjectDxutListBoxHooks();
    Patch(0x10086C90, (void*)&FSprite); Patch(0x1008C950, (void*)&FText); Patch(0x1007BD40, (void*)&FHwnd); Patch(0x1007D2C0, (void*)&FTime);
    Patch(0x100C6B0A, (void*)&FNew); Patch(0x100C79E6, (void*)&FRealloc); Patch(0x100C6CC3, (void*)&FDelete); Patch(0x100C7275, (void*)&FFree); Patch(0x100C8030, (void*)&strncpy);
    Import(0x100E53D0, (void*)&PtInRect); Import(0x100E5300, (void*)&SetRect); Import(0x100E5350, (void*)&OffsetRect); Import(0x100E52B4, (void*)&SetRectEmpty); Import(0x100E52E0, (void*)&InflateRect);
    HMODULE user = GetModuleHandleA("user32.dll");   // our functions import user32 themselves, so the stubs are patched there too
    const struct { uintptr_t iat; const char* name; void* fn; } fakes[] = {{0x100E53E8, "SetCapture", &FSetCapture}, {0x100E53F0, "ReleaseCapture", &FReleaseCapture},
                                                                           {0x100E52B0, "GetKeyState", &FKeyState}, {0x100E53CC, "SystemParametersInfoA", &FParameters}};
    for (auto& f : fakes) { Import(f.iat, f.fn); Jump((uintptr_t)GetProcAddress(user, f.name), f.fn); }

    const auto none = [](Args&) {}; const auto draw = [](Args& a) { const float t = R(4) ? F(0.1f) : F(3); a = {0x5555, *(u*)&t}; };
    const Op ops[] = {
        {0x1008E680, [](Args& a) { a = {(u)&W.dialog}; }, 'i', 1}, {0x1008E740, none, 'v', 1}, {0x10090CE0, [](Args& a) { a = {(u)R(4)}; }, 'i', 1}, {0x1008E730, none, 'i', 2},
        {0x1008E710, none, 'i', 1}, {0x10088570, none, 'v', 4}, {0x1008E770, draw, 'v', 12},
        {0x1008A370, [](Args& a) { a = {R(12) ? 0x100u : 0x101u, (u)(R(12) ? 0x21 + R(8) : 0x1F + R(12)), rng()}; }, 'b', 20},
        {0x1008A550, [](Args& a) {
            static const u messages[] = {0x200, 0x201, 0x202, 0x203, 0x20A, 0x201, 0x201, 0x204};
            const RECT& r = R(4) ? W.box.m_rcSelection : W.box.m_rcBoundingBox; const u m = R(20) ? messages[R(8)] : 0x1FF + R(14);
            a = {m, (u)(r.left + R(r.right - r.left + 1)), (u)(r.top + R(r.bottom - r.top + 1) + (R(8) ? 0 : R(200) - 100)), (u)(R(4) * 4 | R(4)) | (u)(R(3) ? 120 * (R(7) - 3) : (int)rng()) << 16, rng()};
        }, 'b', 60},
        {0x1008A0E0, [](Args& a) { a = {(u)W.text, rng(), rng()}; if (!R(3)) W.failAt = 1 + R(2); }, 'i', 4},
        {0x100886F0, [](Args& a) { a = {(u)(R(kMaxItems + 2) - 1), (u)(R(6) - 1), (u)W.text}; }, 'v', 4}, {0x1008C0E0, none, 'v', 1},
        {0x1008A2B0, [](Args& a) { a = {(u)(R(kMaxItems + 4) - 2)}; }, 'i', 2}, {0x10088760, [](Args& a) { a = {(u)(R(kMaxItems + 4) - 3)}; }, 'i', 4}, {0x1008A2E0, [](Args& a) { a = {(u)(R(kMaxItems + 4) - 2)}; }, 'v', 4},
    };
    std::map<std::string, int> failed, crashed, calls; int total = 0; size_t compared = 0;
    const int rounds = getenv("ROUNDS") ? atoi(getenv("ROUNDS")) : 4000;
    for (int round = 0; round < rounds; ++round) for (const Op& op : ops) for (int k = 0; k < op.weight; ++k) {
        const std::string& name = g_reg[op.ea].name; Randomize(); Args a; op.args(a);
        before = W; u r[2] = {}; bool ok[2]; static std::vector<u> log[2];
        for (int side = 0; side < 2; ++side) {
            if (side) W = before;
            Globals(true); g_log.clear(); ok[side] = SafeCall(side ? g_reg[op.ea].fn : (void*)samp::VA(op.ea), &W.box, a.data(), (int)a.size(), r[side]);
            Globals(false); log[side].swap(g_log); if (!side) after = W;
        }
        ++calls[name]; compared += log[0].size();
        const auto fail = [&](const char* what) { if (!failed[name + " " + what]++) ++total; };
        if (ok[0] != ok[1]) { fail("crash"); continue; }
        if (!ok[0]) { ++crashed[name]; continue; }
        if (memcmp(&after, &W, sizeof W)) {
            size_t i = 0; while (((uint8_t*)&after)[i] == ((uint8_t*)&W)[i]) ++i;
            if (!failed.count(name + " state")) printf("%s: state +%zx (box+%zx) %08x %08x\n", name.c_str(), i, i - offsetof(World, box), *(u*)((char*)&after + i), *(u*)((char*)&W + i));
            fail("state");
        }
        if (log[0] != log[1]) fail("log");
        if (op.ret == 'b' ? (uint8_t)r[0] != (uint8_t)r[1] : op.ret == 'i' && r[0] != r[1]) fail("result");
    }
    for (auto& [ea, r] : g_reg) if (!calls.count(r.name)) { printf("not tested: %s\n", r.name.c_str()); ++total; }
    for (auto& [n, c] : failed) printf("FAIL %s x%d\n", n.c_str(), c);
    for (auto& [n, c] : crashed) printf("both crash: %s x%d of %d\n", n.c_str(), c, calls[n]);
    printf("functions %zu, log words %zu, fails: %d\n", g_reg.size(), compared, total);
    return total != 0;
}
