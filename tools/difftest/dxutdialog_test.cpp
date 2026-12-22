// Differential test of dxut/ResourceManager.cpp, Dialog.cpp, DialogDraw.cpp against the original samp.dll (32-bit, vcvarsall x86; D = samp-re\src\dxut):
//   cl /nologo /std:c++latest /EHa /O2 /utf-8 /I samp-re\src tools\difftest\dxutdialog_test.cpp D\StrSafe.cpp D\BasicControls.cpp D\SliderAndScrollBar.cpp
//      D\ResourceManager.cpp D\Dialog.cpp D\DialogDraw.cpp user32.lib
// Both versions take turns on the same memory (its state is restored in between). Compared: memory, the result, and the log of calls to D3D9, D3DX,
// the controls' virtual methods and the allocator. The stubs answer pseudo-randomly, but the same way for both sides.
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
void InjectDxutResourceManagerHooks(); void InjectDxutDialogHooks(); void InjectDxutDialogDrawHooks();

static void Write(uintptr_t at, const void* src, size_t n) {
    DWORD old; VirtualProtect((void*)at, n, PAGE_EXECUTE_READWRITE, &old); memcpy((void*)at, src, n);
}
static void Jump(uintptr_t p, void* fn) { uint8_t b[5] = {0xE9}; *(int32_t*)(b + 1) = (int32_t)((uintptr_t)fn - p - 5); Write(p, b, 5); }
static void Patch(uintptr_t ea, void* fn) { Jump(samp::VA(ea), fn); }
static void Import(uintptr_t ea, void* fn) { Write(samp::VA(ea), &fn, 4); }
static std::mt19937 rng(21);
static int R(int n) { return (int)(rng() % n); }
static uint32_t Bits(float f) { return *(uint32_t*)&f; }

struct Com { void** vtable; uint32_t id; };
constexpr int kControls = 9, kDialogs = 3, kArena = 0x7000;
struct World {
    CDXUTDialogResourceManager manager; CDXUTDialog dialogs[kDialogs]; uint8_t pad[16];
    union { CDXUTControl c; uint8_t raw[0x60]; } controls[kControls];
    IntArray ints; ListItemArray list; LocaleArray items; CDXUTElement element; CDXUTElement* elementPtr; CDXUTControl* out; int value; RECT rect;
    uint8_t source[0x200]; char name[400]; wchar_t wide[40];
    CDXUTControl *focus, *pressed; double refreshTime; int failAt; uint32_t used; uint8_t arena[kArena];
} W, before, after;
static Com g_device, g_sprite, g_block, g_decl, g_font, g_texture, g_control;
static std::vector<uint32_t> g_log;
static uint32_t g_seed, g_sequence;
static uint32_t Rnd(uint32_t n) { uint32_t h = (g_seed + ++g_sequence * 0x9E3779B9u) * 0x85EBCA6Bu; h ^= h >> 15; h *= 0xC2B2AE35u; h ^= h >> 13; return h % n; }
static void Log(std::initializer_list<uint32_t> v) { g_log.insert(g_log.end(), v); }
static void LogMem(const void* p, size_t n) { if (p) g_log.insert(g_log.end(), (uint32_t*)p, (uint32_t*)p + n / 4); else Log({0}); }
static void LogStr(const char* s) { uint32_t h = 7; while (*s) h = h * 31 + (uint8_t)*s++; Log({h}); }

// ---- memory ----
static void* Alloc(uint32_t n) {
    if (!--W.failAt) { Log({90}); return nullptr; }
    const uint32_t need = (n + 7) & ~3u;
    if (W.used + need > kArena) { static int once = 0; if (!once++) puts("arena overflow"); return nullptr; }
    uint8_t* p = W.arena + W.used; W.used += need; *(uint32_t*)p = n; return p + 4;
}
static void* __cdecl FNew(size_t n) { Log({91, n}); return Alloc(n); }
static void* __cdecl FRealloc(void* p, size_t n) {
    Log({92, (uint32_t)p, n}); void* r = Alloc(n);
    if (r && p) memcpy(r, p, min(n, (size_t)((uint32_t*)p)[-1]));
    return r;
}
static void __cdecl FDelete(void* p) { Log({93, (uint32_t)p}); }
static void __cdecl FFree(void* p) { Log({94, (uint32_t)p}); }

// ---- D3D ----
template <int Id, class... A> long __stdcall Method(void* self, A... a) { Log({(uint32_t)Id, (uint32_t)self, (uint32_t)a...}); return 0; }
using u = uint32_t;
static long __stdcall SetTransform(void* s, const void* m) { Log({20, (u)s}); LogMem(m, 64); return 0; }
static long __stdcall SpriteDraw(void* s, void* t, const RECT* r, const float* c, const float* pos, u color) {
    Log({21, (u)s, (u)t, (u)c, color}); LogMem(r, 16); LogMem(pos, 12); return (long)Rnd(3) - 1;
}
template <int Id> long __stdcall FontDraw(void* f, void* s, const void* text, int n, RECT* r, u format, u color) {
    if (!(format & DT_CALCRECT) && Id == 23) Log({(u)text}); else if (Id == 23) Log({(u)text}); else LogStr((const char*)text);
    Log({(u)Id, (u)f, (u)s, (u)n, format, color}); LogMem(r, 16); if (format & DT_CALCRECT) r->right += 7; return (long)Rnd(5) - 1;
}
static long __stdcall DrawUp(void* d, u type, u count, const void* v, u stride) { Log({24, (u)d, type, count, stride}); LogMem(v, 4 * 0x1C); return 0; }
static long __stdcall GetDecl(void* d, void** out) { Log({25, (u)d}); *out = &g_decl; return 0; }
static long __stdcall CreateBlock(void* d, u type, void** out) { Log({26, (u)d, type, (u)out}); *out = &g_block; return 0; }
static void __stdcall Unexpected() { Log({99}); }
static void** Table(std::initializer_list<std::pair<int, void*>> slots) {
    auto** t = new void*[128]; for (int i = 0; i < 128; ++i) t[i] = (void*)&Unexpected; for (auto [off, fn] : slots) t[off / 4] = fn; return t;
}
static long __stdcall CreateFontA9(void* dev, int h, u w, u weight, u mips, u italic, u cs, u op, u q, u pitch, const char* face, void** out) {
    Log({30, (u)dev, (u)h, w, weight, mips, italic, cs, op, q, pitch, (u)out}); LogStr(face); const bool ok = Rnd(6) != 0; if (ok) *out = &g_font; return ok ? 0 : -1;
}
static long __stdcall CreateTex(void* dev, const char* path, int w, int h, u mips, u usage, u fmt, u pool, u filter, u mipFilter, u key, u* info, u pal, void** out) {
    Log({31, (u)dev, (u)w, (u)h, mips, usage, fmt, pool, filter, mipFilter, key, pal, (u)out}); LogStr(path);
    if (!Rnd(6)) return -5; info[0] = 256 + Rnd(9); info[1] = 128 + Rnd(9); *out = &g_texture; return 0;
}
static long __stdcall CreateSprite(void* dev, void** out) { Log({32, (u)dev, (u)out}); if (!Rnd(6)) return -7; *out = &g_sprite; return Rnd(2); }
static void* __stdcall Scaling(float* m, float x, float y, float z) { Log({33, Bits(x), Bits(y), Bits(z)}); memset(m, 0, 64); m[0] = x; m[5] = y; m[10] = z; m[15] = 1; return m; }
static long __cdecl FindMedia(char* path, int cch, const char* name) { Log({34, (u)cch, (u)name}); strcpy(path, "media\\"); strncat(path, name, 40); return Rnd(6) ? 0 : -9; }
static void __cdecl ImeInit() { Log({35}); }
static double __cdecl FTime() { return 12.5 + Rnd(10); }
static bool __cdecl KeyboardFlag() { return Rnd(2) != 0; }
static int __cdecl FontSize() { Log({36}); return 14 + Rnd(9); }
static int __cdecl FontWeight() { Log({37}); return Rnd(2) ? 700 : 400; }
static const char* __cdecl FontFace() { Log({38}); return Rnd(2) ? "Arial" : "Tahoma"; }
static SHORT __stdcall KeyState(int vk) { Log({39, (u)vk}); return Rnd(2) ? (SHORT)0x8001 : 1; }
static CDXUTControl* __fastcall EditCtor(CDXUTControl* self, int, CDXUTDialog* dialog) {
    Log({40, (u)self, (u)dialog}); self->vptr = (uintptr_t)g_control.vtable; self->m_Elements = {}; self->m_Type = 7; self->m_pDialog = dialog; return self;
}
static void __fastcall EditSetText(void* self, int, const char* text, int selected) { Log({41, (u)self, (u)text, (u)selected}); }

// ---- controls ----
#define SLOT(id, ret, args, ...) static ret __fastcall V##id args { Log({50 + id, (u)self, (u)ControlFocus()}); __VA_ARGS__ }
SLOT(0, void*, (CDXUTControl* self, int, u flags), Log({flags}); return self;)
SLOT(2, void, (CDXUTControl* self, int), self->m_bMouseOver = false;)
SLOT(3, void, (CDXUTControl* self, int, void* device, u time), Log({(u)device, time});)
SLOT(4, bool, (CDXUTControl* self, int, u m, u w, u l), Log({m, w, l}); return Rnd(6) == 0;)
SLOT(5, bool, (CDXUTControl* self, int, u m, u w, u l), Log({m, w, l}); return Rnd(6) == 0;)
SLOT(6, bool, (CDXUTControl* self, int, u m, POINT p, u w, u l), Log({m, (u)p.x, (u)p.y, w, l}); return Rnd(3) == 0;)
SLOT(7, bool, (CDXUTControl* self, int), return Rnd(3) == 0;)
SLOT(8, void, (CDXUTControl* self, int), self->m_bHasFocus = true;)
SLOT(9, void, (CDXUTControl* self, int), self->m_bHasFocus = false;)
SLOT(10, void, (CDXUTControl* self, int), self->m_bMouseOver = true;)
SLOT(11, void, (CDXUTControl* self, int), self->m_bMouseOver = false;)
SLOT(12, void, (CDXUTControl* self, int), )
SLOT(13, int, (CDXUTControl* self, int, POINT p), Log({(u)p.x, (u)p.y}); return PtInRect(&self->m_rcBoundingBox, p);)
SLOT(15, bool, (CDXUTControl* self, int), return self->m_bEnabled && Rnd(12) != 0;)
SLOT(17, bool, (CDXUTControl* self, int), return self->m_bVisible;)
SLOT(19, void, (CDXUTControl* self, int), Log({(u)self->m_x, (u)self->m_y, (u)self->m_width, (u)self->m_height});)

static void __stdcall Event(unsigned e, int id, CDXUTControl* c, void* user) { Log({42, e, (u)id, (u)c, (u)user}); }

// ---- random state ----
static uint32_t Color() { return R(5) ? rng() : (R(2) ? 0 : 0xFFFFFFFF); }
static float ColorPart() { static const float edge[] = {0, 1, -0.0f, 1.5f, -2, 0.999999f, 0.5f, 1e-30f, NAN}; return R(3) ? (rng() % 10000) / 9999.0f : edge[R(9)]; }
static RECT Rect() { RECT r; r.left = R(90) - 20; r.top = R(90) - 20; r.right = r.left + R(80); r.bottom = r.top + R(90); return r; }
static void Element(CDXUTElement& e) {
    for (size_t i = 0; i < sizeof e; ++i) ((uint8_t*)&e)[i] = (uint8_t)rng();
    e.iTexture = R(2); e.iFont = R(3); e.rcTexture = Rect(); if (!R(12)) e.rcTexture.right = e.rcTexture.left;
    for (auto& c : e.TextureColor.Current) c = ColorPart(); for (auto& c : e.FontColor.Current) c = ColorPart();
}
template <class T> T* Data(CGrowableArray<T>& a, int size, int extra) {   // an array in the test's heap; sometimes completely full
    a = {}; if (!size && R(2)) return nullptr;
    a.m_nSize = size; a.m_nMaxSize = size + extra; if (!a.m_nMaxSize) return nullptr;
    a.m_pData = (T*)Alloc(a.m_nMaxSize * sizeof(T)); return a.m_pData;
}
static const char* const kNames[] = {"Arial", "ARIAL", "Tahoma", "sampgui.png", "SampGui.PNG", "", "x.png"};
static void Name(char* out) {
    if (R(5)) { strcpy(out, kNames[R(7)]); return; }
    const int n = 250 + R(30); for (int i = 0; i < n; ++i) out[i] = 'a' + (i & 7); out[n] = 0;   // longer than 0x103
}
static void Randomize() {
    for (size_t i = 0; i + 4 <= sizeof W; i += 4) *(uint32_t*)((char*)&W + i) = i > offsetof(World, arena) ? i * 0x01010101u ^ 0x5A : rng();
    W.used = 0; W.failAt = 1 << 30;
    const bool device = R(12) != 0;
    W.manager.m_pd3dDevice = device ? &g_device : nullptr; W.manager.m_pSprite = R(25) ? &g_sprite : nullptr; W.manager.m_pStateBlock = R(25) ? &g_block : nullptr;
    const int fonts = 3 + R(3), textures = 1 + R(3);   // CreateFont uses the dialog's font index as a cache index
    Data(W.manager.m_FontCache, fonts, R(2)); Data(W.manager.m_TextureCache, textures, R(2));
    for (int i = 0; i < fonts; ++i) {
        auto* n = (DXUTFontNode*)Alloc(sizeof(DXUTFontNode)); W.manager.m_FontCache.m_pData[i] = n; char s[400]; Name(s); s[0x103] = 0; strcpy(n->strFace, s);
        n->pFont = R(5) ? &g_font : nullptr; n->nHeight = 12 + R(3); n->nWeight = R(2) ? 400 : 700;
    }
    for (int i = 0; i < textures; ++i) {
        auto* n = (DXUTTextureNode*)Alloc(sizeof(DXUTTextureNode)); W.manager.m_TextureCache.m_pData[i] = n; char s[400]; Name(s); s[0x103] = 0; strcpy(n->strFilename, s);
        n->pTexture = R(5) ? &g_texture : nullptr;
    }
    int next = 0;
    for (int d = 0; d < kDialogs; ++d) {
        CDXUTDialog& g = W.dialogs[d];
        g.m_bNonUserEvents = R(2); g.m_bKeyboardInput = R(3) != 0; g.m_bMouseInput = R(6) != 0; g.m_bVisible = R(6) != 0; g.m_bCaption = R(2); g.m_bMinimized = !R(6);
        g.m_pManager = &W.manager; g.m_pCallbackEvent = R(4) ? &Event : nullptr; g.m_fTimeLastRefresh = R(9); g.m_x = R(80) - 20; g.m_y = R(80) - 20; g.m_width = R(400); g.m_height = R(300); g.m_nCaptionHeight = R(30);
        const int len = R(6) ? R(30) : 0xFF; for (int i = 0; i < len; ++i) g.m_szCaption[i] = 'A' + R(26); g.m_szCaption[len] = 0;
        g.m_pNextDialog = &W.dialogs[(d + 1) % kDialogs]; g.m_pPrevDialog = R(10) ? &W.dialogs[(d + kDialogs - 1) % kDialogs] : nullptr;
        Data(g.m_Textures, 2, 0); Data(g.m_Fonts, 3, 0); Element(g.m_CapElement);
        for (int i = 0; i < 2; ++i) g.m_Textures.m_pData[i] = R(textures); for (int i = 0; i < 3; ++i) g.m_Fonts.m_pData[i] = R(fonts);
        const int count = d == 0 ? 1 + R(3) : R(4); Data(g.m_Controls, count, R(2));
        for (int i = 0; i < count; ++i) {
            CDXUTControl& c = W.controls[next++].c; g.m_Controls.m_pData[i] = &c;
            c.vptr = (uintptr_t)g_control.vtable; c.m_bVisible = R(6) != 0; c.m_bEnabled = R(6) != 0; c.m_bHasFocus = R(2); c.m_bMouseOver = R(2); c.m_bIsDefault = !R(3);
            c.m_pDialog = &g; c.m_Index = i; c.m_ID = R(4); c.m_Type = R(4) ? R(10) : 6 + R(2); c.m_nHotkey = R(3) ? 0x30 + R(3) : 9 + R(3); c.m_rcBoundingBox = Rect(); c.m_Elements = {};
        }
        const int holders = d ? 0 : R(5); Data(g.m_DefaultElements, holders, R(2));
        for (int i = 0; i < holders; ++i) {
            auto* h = (DXUTElementHolder*)Alloc(sizeof(DXUTElementHolder)); g.m_DefaultElements.m_pData[i] = h; h->nControlType = R(3) ? R(3) : W.controls[0].c.m_Type; h->iElement = R(3); Element(h->Element);
        }
        g.m_pControlMouseOver = R(3) ? count ? g.m_Controls.m_pData[R(count)] : nullptr : nullptr;
    }
    while (next < kControls) { auto& c = W.controls[next++].c; c.vptr = (uintptr_t)g_control.vtable; c.m_pDialog = &W.dialogs[R(3)]; c.m_Type = R(10); c.m_Elements = {}; }
    if (W.controls[0].c.m_Type != 1 && R(2)) {
        auto& a = W.controls[0].c.m_Elements; const int n = R(3); Data(a, n, 0); for (int i = 0; i < n; ++i) a.m_pData[i] = (CDXUTElement*)Alloc(sizeof(CDXUTElement));
    }
    Data(W.ints, R(18), R(3)); Data(W.list, R(18), R(3)); Data(W.items, R(18), R(3));
    Element(W.element); W.elementPtr = &W.element; W.rect = Rect(); Name(W.name); W.wide[39] = 0;
    const auto pick = [&](CDXUTDialog& g) { return g.m_Controls.m_nSize ? g.m_Controls.m_pData[R(g.m_Controls.m_nSize)] : nullptr; };
    W.focus = R(4) ? pick(W.dialogs[R(4) ? 0 : 1]) : nullptr; W.pressed = R(3) ? pick(W.dialogs[R(3)]) : nullptr; W.refreshTime = R(9);
    if (!R(5)) W.failAt = 1 + R(4);
}
static void Globals(bool store) {
    if (store) { ControlFocus() = W.focus; ControlPressed() = W.pressed; samp::Var<double>(0x101424C8) = W.refreshTime; }
    else { W.focus = ControlFocus(); W.pressed = ControlPressed(); W.refreshTime = samp::Var<double>(0x101424C8); }
}
static uint32_t Call(void* fn, void* self, const uint32_t* a, int n) {
    uint32_t lo;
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
static bool SafeCall(void* fn, void* self, const uint32_t* a, int n, uint32_t& r) {
    __try { r = Call(fn, self, a, n); return true; } __except (1) { return false; }
}
// The texture of a Static control is stack garbage in the original (CDXUTElement without a constructor), so it isn't compared.
static void MaskStatic() {   // over all heap blocks: a failed Add leaves the control outside the array
    for (uint32_t at = 0; at < W.used; at += (*(uint32_t*)(W.arena + at) + 7) & ~3u) {
        auto* h = (DXUTElementHolder*)(W.arena + at + 4);
        if (*(uint32_t*)(W.arena + at) != sizeof *h || h->nControlType != 1 || h->iElement) continue;
        h->Element.iTexture = 0; h->Element.rcTexture = {}; h->Element.TextureColor = {};
    }
}
using Args = std::vector<uint32_t>;
struct Op { uintptr_t ea; std::function<void*()> self; std::function<void(Args&)> args; char ret; int weight; };   // ret: v none, b al, i eax
static long __stdcall Trace(EXCEPTION_POINTERS* e) {
    printf("  exception %08lx at %08lx (samp+%lx) access %08lx\n", e->ExceptionRecord->ExceptionCode, (u)e->ExceptionRecord->ExceptionAddress,
           (u)e->ExceptionRecord->ExceptionAddress - samp::g_base, (u)e->ExceptionRecord->ExceptionInformation[1]);
    if ((u)e->ExceptionRecord->ExceptionAddress < 0x10000 || e->ExceptionRecord->ExceptionInformation[1] == (u)e->ExceptionRecord->ExceptionAddress)   // corrupted stack
        for (size_t i = g_log.size() > 40 ? g_log.size() - 40 : 0; i < g_log.size(); ++i) printf(" %x", g_log[i]);
    return EXCEPTION_CONTINUE_SEARCH;
}
int main() {
    if (getenv("TRACE")) AddVectoredExceptionHandler(1, &Trace);
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h;
    InjectDxutResourceManagerHooks(); InjectDxutDialogHooks(); InjectDxutDialogDrawHooks();
    Import(0x100E5300, (void*)&SetRect); Import(0x100E5350, (void*)&OffsetRect); Import(0x100E52B4, (void*)&SetRectEmpty); Import(0x100E53D0, (void*)&PtInRect);
    Import(0x100E53F0, (void*)&Unexpected); Import(0x100E536C, (void*)&KeyState);
    Patch(0x100C6B0A, (void*)&FNew); Patch(0x100C79E6, (void*)&FRealloc); Patch(0x100C6CC3, (void*)&FDelete); Patch(0x100C7275, (void*)&FFree);
    Patch(0x100C8D0E, (void*)&_strnicmp); Patch(0x100C7B93, (void*)static_cast<int(__cdecl*)(char*, const char*, ...)>(&sprintf));
    Patch(0x100C650A, (void*)&CreateFontA9); Patch(0x100C651C, (void*)&CreateTex); Patch(0x100C6504, (void*)&CreateSprite); Patch(0x100C6546, (void*)&Scaling);
    Patch(0x10097120, (void*)&FindMedia); Patch(0x100852D0, (void*)&ImeInit); Patch(0x1007D2C0, (void*)&FTime); Patch(0x1007D370, (void*)&KeyboardFlag);
    Patch(0x100C5BB0, (void*)&FontSize); Patch(0x100C5BD0, (void*)&FontWeight); Patch(0x100C5C00, (void*)&FontFace);
    Patch(0x1008F1E0, (void*)&EditCtor); Patch(0x10084E70, (void*)&EditSetText);
    // our functions import user32 themselves
    HMODULE user = GetModuleHandleA("user32.dll");
    Jump((uintptr_t)GetProcAddress(user, "GetAsyncKeyState"), (void*)&KeyState); Jump((uintptr_t)GetProcAddress(user, "ReleaseCapture"), (void*)&Unexpected);

    g_device = {Table({{0xE4, &Method<1, u, u>}, {0xEC, &CreateBlock}, {0x104, &Method<2, u, u>}, {0x10C, &Method<3, u, u, u>}, {0x114, &Method<4, u, u, u>}, {0x14C, &DrawUp},
                       {0x15C, &Method<5, u>}, {0x160, &GetDecl}, {0x164, &Method<6, u>}, {0x170, &Method<7, u>}, {0x1AC, &Method<8, u>}}), 1};
    g_sprite = {Table({{0x14, &SetTransform}, {0x20, &Method<9, u>}, {0x24, &SpriteDraw}, {0x28, &Method<10>}, {0x2C, &Method<11>}, {0x30, &Method<12>}, {0x34, &Method<13>}}), 2};
    g_block = {Table({{0x08, &Method<14>}, {0x10, &Method<15>}, {0x14, &Method<16>}}), 3};
    g_decl = {Table({{0x08, &Method<17>}}), 4};
    g_font = {Table({{0x08, &Method<18>}, {0x38, &FontDraw<22>}, {0x3C, &FontDraw<23>}, {0x40, &Method<19>}, {0x44, &Method<27>}}), 5};
    Write(samp::VA(0x100EA3B8), g_font.vtable, 0x48);   // the ID3DXFont proxies made by CreateFont
    g_texture = {Table({}), 6};
    g_control = {Table({{0, &V0}, {8, &V2}, {12, &V3}, {16, &V4}, {20, &V5}, {24, &V6}, {28, &V7}, {32, &V8}, {36, &V9}, {40, &V10}, {44, &V11}, {48, &V12}, {52, &V13}, {60, &V15}, {68, &V17}, {76, &V19}}), 7};

    const auto dlg = [] { return (void*)&W.dialogs[0]; }; const auto man = [] { return (void*)&W.manager; }; const auto ctl = [] { return (void*)&W.controls[0]; };
    const auto none = [](Args&) {}; const auto size = [](Args& a) { a = {(u)(R(3) ? R(40) : R(4) - 2)}; };
    const auto any = [] { return (u)&W.controls[R(kControls)]; };
    const auto draw = [](Args& a) { a = {(u)&W.name, (u)&W.element, (u)&W.rect, (u)R(2), (u)-1}; };
    const auto live = [](Args& a) { const auto& c = W.dialogs[0].m_Controls; a = {(u)c.m_pData[R(c.m_nSize)]}; };
    std::vector<Op> ops = {
        {0x1007B930, [] { return (void*)&W.ints; }, [](Args& a) { a = {(u)(R(22) - 2), (u)&W.value}; }, 'i', 1},
        {0x1008C5F0, man, none, 'i', 1}, {0x1008C6D0, man, [](Args& a) { a = {(u)&g_device}; }, 'i', 2}, {0x10086870, man, none, 'i', 1}, {0x100868D0, man, none, 'v', 1},
        {0x1008C760, man, [](Args& a) { a = {(u)&W.name, (u)(12 + R(3)), (u)(R(2) ? 400 : 700)}; }, 'i', 3}, {0x10089640, man, [](Args& a) { a = {(u)&W.name}; }, 'i', 3},
        {0x1008BFE0, man, [](Args& a) { a = {(u)R(W.manager.m_FontCache.m_nSize)}; }, 'i', 1}, {0x10087320, man, [](Args& a) { a = {(u)R(W.manager.m_TextureCache.m_nSize)}; }, 'i', 2},
        {0x1008C450, dlg, none, 'i', 1}, {0x1008C520, dlg, none, 'v', 1}, {0x100901B0, dlg, [](Args& a) { a = {(u)&W.manager}; }, 'v', 1}, {0x100895C0, dlg, none, 'v', 2},
        {0x10089770, dlg, [](Args& a) {
            static const u keys[] = {0x100, 0x101, 0x104, 0x105, 0xFF, 0x102, 0x103, 0x106}, other[] = {3, 5, 0x1C, 1, 0x20D, 0x1FF};
            const CDXUTDialog& g = W.dialogs[0]; const int k = R(10); const RECT r = Rect();
            const RECT z = g.m_Controls.m_nSize && R(4) ? g.m_Controls.m_pData[R(g.m_Controls.m_nSize)]->m_rcBoundingBox : r;
            const int x = z.left + R(z.right - z.left + 1) + g.m_x, y = z.top + R(z.bottom - z.top + 1) + g.m_y + (g.m_bCaption ? g.m_nCaptionHeight : 0);
            const u wide = k < 4 ? 0x25 + R(4) : 0, w = R(3) == 0 ? 9 : R(2) ? (wide ? wide : 8 + R(0x24)) : 0x30 + R(3);
            a = {0x77, k < 5 ? 0x200 + (R(3) ? R(4) : R(13)) : k < 8 ? (R(4) ? 0x100 : keys[R(8)]) : other[R(6)], k < 5 || k >= 8 ? (u)R(2) : w, (u)MAKELONG(x, y)};
        }, 'b', 60},
        {0x1008BEC0, dlg, none, 'v', 2}, {0x1008BF40, dlg, [](Args& a) { a = {R(8) ? (u)&W.controls[0] : 0}; }, 'i', 3}, {0x1008BFB0, dlg, [](Args& a) { a = {R(8) ? (u)&W.controls[0] : 0}; }, 'i', 3},
        {0x10090600, dlg, [](Args& a) { a = {(u)R(9), (u)&W.name, (u)R(99), (u)R(99), (u)R(99), (u)R(99), (u)R(99), (u)R(2), R(3) ? (u)&W.out : 0}; }, 'i', 2},
        {0x10090810, dlg, [](Args& a) { a = {(u)R(9), (u)R(99), (u)R(99), (u)R(99), (u)R(99), (u)R(20), (u)(20 + R(99)), (u)R(99), (u)R(2), R(3) ? (u)&W.out : 0}; }, 'i', 2},
        {0x100909A0, dlg, [](Args& a) { a = {(u)R(9), R(3) ? (u)&W.name : 0, (u)R(99), (u)R(99), (u)R(99), (u)R(99), (u)R(2), R(3) ? (u)&W.out : 0}; }, 'i', 2},
        {0x10086B30, dlg, [](Args& a) { a = {(u)R(5)}; }, 'i', 1}, {0x10086B60, dlg, [](Args& a) { const auto& c = W.controls[R(3)].c; a = {(u)(R(3) ? c.m_ID : R(5)), (u)(R(3) ? c.m_Type : R(9))}; }, 'i', 2},
        {0x10086A10, dlg, [](Args& a) { a = {(u)(R(90) - 20), (u)(R(90) - 20)}; }, 'i', 4}, {0x10086A90, dlg, [](Args& a) { a = {(u)(R(90) - 20), (u)(R(90) - 20)}; }, 'v', 4},
        {0x10087250, dlg, none, 'v', 2}, {0x10087290, dlg, [](Args& a) { a = {(rng() & 0xFFFFFF00) | R(2)}; }, 'b', 10}, {0x10086BA0, dlg, live, 'i', 4}, {0x10086BF0, dlg, live, 'i', 4},
        {0x100869B0, dlg, [](Args& a) { a = {(u)R(3)}; if (!R(5)) W.dialogs[0].m_pManager = nullptr; }, 'i', 1}, {0x100869E0, dlg, [](Args& a) { a = {(u)R(2)}; if (!R(5)) W.dialogs[0].m_pManager = nullptr; }, 'i', 1},
        {0x1008C8C0, dlg, [](Args& a) { a = {(u)R(7), (u)&W.name, (u)(12 + R(3)), (u)(R(2) ? 400 : 700)}; }, 'i', 3}, {0x10089700, dlg, [](Args& a) { a = {(u)R(7), (u)&W.name}; }, 'i', 3},
        {0x10089B20, dlg, [](Args& a) { a = {(u)R(3), (u)R(3), (u)&W.element}; }, 'i', 3}, {0x10089BC0, ctl, [](Args& a) { a = {(u)R(5), R(8) ? (u)&W.element : 0}; }, 'i', 4},
        {0x10084360, dlg, [](Args& a) { a = {(u)&W.rect, Color()}; }, 'i', 2}, {0x10086C90, dlg, [](Args& a) { a = {(u)&W.element, (u)&W.rect}; if (!R(9)) W.dialogs[0].m_pManager = nullptr; }, 'i', 12},
        {0x1008C950, dlg, draw, 'i', 12}, {0x1008CCC0, dlg, draw, 'i', 12}, {0x100870D0, dlg, [](Args& a) { a = {(u)&W.name, (u)&W.element, (u)&W.rect, (u)R(50)}; }, 'i', 6},
        {0x100901D0, dlg, [](Args& a) { a = {Bits(R(100) / 50.0f)}; }, 'i', 12}, {0x1008D030, dlg, none, 'v', 1}, {0x1008D070, dlg, none, 'v', 2},
    };
    const auto array = [&](std::function<void*()> self, uintptr_t internal, uintptr_t remove, uintptr_t add, std::function<u()> value) {
        ops.push_back({internal, self, size, 'i', 1}); if (remove) ops.push_back({remove, self, size, 'i', 1});
        ops.push_back({add, self, [value](Args& a) { a = {value()}; }, 'i', 1});
    };
    const auto word = [] { return (u)&W.value; };
    array([] { return (void*)&W.ints; }, 0x1007B9B0, 0x1007C110, 0x1007C120, word); array([] { return (void*)&W.dialogs[0].m_Controls; }, 0x10086280, 0x100892F0, 0x10089300, word);
    array([] { return (void*)&W.dialogs[0].m_DefaultElements; }, 0x10086310, 0x10089330, 0x10089340, word); array([] { return (void*)&W.manager.m_TextureCache; }, 0x100863A0, 0, 0x10089380, word);
    array([] { return (void*)&W.manager.m_FontCache; }, 0x10086430, 0, 0x100893C0, word); array([] { return (void*)&W.ints; }, 0x100864C0, 0x100893F0, 0x10089400, word);
    array([] { return (void*)&W.list; }, 0x10086550, 0x10089430, 0x10089440, word); array([] { return (void*)&W.items; }, 0x10086670, 0x10089510, 0x10089520, [] { return (u)&W.source; });
    (void)any;

    std::map<std::string, int> failed, crashed, calls; int total = 0; size_t compared = 0;
    for (int round = 0; round < 1500; ++round) for (const Op& op : ops) for (int k = 0; k < op.weight; ++k) {
        if (getenv("TRACE")) puts(g_reg[op.ea].name.c_str());
        const std::string& name = g_reg[op.ea].name; Randomize(); Args a; op.args(a);
        g_seed = rng(); before = W; uint32_t r[2] = {}; bool ok[2]; static std::vector<uint32_t> log[2];
        for (int side = 0; side < 2; ++side) {
            if (side) W = before;
            Globals(true); g_log.clear(); g_sequence = 0;
            ok[side] = SafeCall(side ? g_reg[op.ea].fn : (void*)samp::VA(op.ea), op.self(), a.data(), (int)a.size(), r[side]);
            Globals(false); if (op.ea == 0x1008D070 || op.ea == 0x100901B0) MaskStatic();
            log[side].swap(g_log); if (!side) after = W;
        }
        ++calls[name]; compared += log[0].size();
        const auto fail = [&](const char* what) { if (!failed[name + " " + what]++) ++total; };
        if (ok[0] != ok[1]) { fail("crash"); continue; }
        if (!ok[0]) { ++crashed[name]; if (log[0] != log[1]) fail("log before crash"); continue; }
        if (memcmp(&after, &W, sizeof W)) {
            size_t i = 0; while (((uint8_t*)&after)[i] == ((uint8_t*)&W)[i]) ++i;
            if (!failed.count(name + " state")) printf("%s: state +%zx %08x %08x\n", name.c_str(), i, *(uint32_t*)((char*)&after + i), *(uint32_t*)((char*)&W + i));
            fail("state");
        }
        if (log[0] != log[1]) {
            size_t i = 0; while (i < min(log[0].size(), log[1].size()) && log[0][i] == log[1][i]) ++i;
            if (!failed.count(name + " log")) printf("%s: log #%zu of %zu/%zu: %08x %08x\n", name.c_str(), i, log[0].size(), log[1].size(), i < log[0].size() ? log[0][i] : 0, i < log[1].size() ? log[1][i] : 0);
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
