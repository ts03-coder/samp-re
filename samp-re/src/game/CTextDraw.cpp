// CTextDraw (0x9D6 bytes): a server textdraw. The text (+0x000) and a copy for CFont (+0x321), parameters from
// TEXTDRAW_TRANSMIT (+0x963…), texture slot for the sprite/preview (+0x9A3), rectangle on the screen (+0x9C1).
#include "GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CDownloader.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline void*& TdTexture(int slot) { return (&G<void*>(0x1026B2B8))[slot]; }
inline int AllocTextDrawSlot() { return samp::Cdecl<int>(0x100B2290); }
inline void FreeTextDrawSlot(int s) { samp::Cdecl<void>(0x100B22C0, s); }
inline int TextureLoadTxd(const char* name, const char* file, int samp) { return samp::Cdecl<int>(0x100B2300, name, file, samp); }
inline void* TextureRead(const char* txd, const char* tex) { return samp::Cdecl<void*>(0x100B23D0, txd, tex); }
inline CDownloader* Downloader() { return samp::Var<CDownloader*>(samp::addr::pDownloader); }
inline int ModelExists(int m) { return samp::Stdcall<int>(0x100B3540, m); }
inline int ModelLoaded(int m) { return samp::Stdcall<int>(0x100B3520, m); }
inline int IsValidModel(int m) { return samp::Stdcall<int>(0x100B3CE0, m); }
inline int Ftol(double v) { return static_cast<int>(v); }
// samp.dll's CFont wrappers (0x1009F730…).
namespace font {
inline void PrintString(float x, float y, char* s) { samp::Cdecl<void>(0x1009F730, x, y, s); }
inline void SetColor(uint32_t c)        { samp::Cdecl<void>(0x1009F750, c); }
inline void SetDropColor(uint32_t c)    { samp::Cdecl<void>(0x1009F760, c); }
inline void SetEdge(int v)              { samp::Cdecl<void>(0x1009F770, v); }
inline void SetJustify(int v)           { samp::Cdecl<void>(0x1009F780, v); }
inline void SetScale(float x, float y)  { samp::Cdecl<void>(0x1009F790, x, y); }
inline void SetOrientation(int v)       { samp::Cdecl<void>(0x1009F7A0, v); }
inline void SetFontStyle(int v)         { samp::Cdecl<void>(0x1009F7B0, v); }
inline void SetProportional(int v)      { samp::Cdecl<void>(0x1009F7C0, v); }
inline void SetBackground(int on, int a){ samp::Cdecl<void>(0x1009F7E0, on, a); }
inline void SetBackgroundColor(uint32_t c) { samp::Cdecl<void>(0x1009F7F0, c); }
inline void SetWrapx(float v)           { samp::Cdecl<void>(0x1009F800, v); }
inline void SetCentreSize(float v)      { samp::Cdecl<void>(0x1009F810, v); }
inline void SetDropShadowPosition(int v){ samp::Cdecl<void>(0x1009F820, v); }
inline void InsertNumbers(char* s)      { samp::Cdecl<void>(0x1009F830, s, -1, -1, -1, -1, -1, -1, s); }
inline void InsertControlKeys(char* s)  { samp::Cdecl<void>(0x1009F840, s); }
}
// Screen scale: window width/height × 1/640, 1/448 (0x859520/0x859524).
inline float ScaleX() { return static_cast<float>(*reinterpret_cast<int*>(0xC17044) * static_cast<double>(*reinterpret_cast<float*>(0x859520))); }
inline float ScaleY() { return static_cast<float>(*reinterpret_cast<int*>(0xC17048) * static_cast<double>(*reinterpret_cast<float*>(0x859524))); }
}

// 0x100B2440: loads the "lib:tex" sprite texture (font 4) into the textdraw's slot. hud/samaps/vehicleprev come from samp's
// own TXDs, mdlN is the TXD of the downloader's custom model N, anything else is models\txd\<lib>.txd.
void CTextDraw::LoadSprite() {
    char lib[0x41] = {}, tex[0x41] = {}, txd[0x41] = {};
    const char* text = reinterpret_cast<const char*>(this);
    const char* sep = std::strchr(text, ':');
    if (!sep || std::strlen(text) >= 0x40 || std::strchr(text, '\\') || std::strchr(text, '/')) return;
    std::strncpy(lib, text, static_cast<size_t>(sep - text));
    std::strcpy(tex, sep + 1);
    if (F<int>(this, 0x9A3) == -1) return;
    if (!std::memcmp(lib, "hud", 4)) {
        std::memcpy(txd, "hud", 4);
    } else {
        int ok;
        if (!std::memcmp(lib, "samaps", 7)) {
            std::memcpy(txd, "samaps", 7);
            ok = TextureLoadTxd(txd, "samaps", 1);
        } else if (!std::memcmp(lib, "vehicleprev", 12)) {
            std::memcpy(txd, "vehicleprev", 12);
            ok = TextureLoadTxd(txd, "vehicles128", 1);
        } else if (Downloader() && std::strlen(lib) < 10 && !std::strncmp(lib, "mdl", 3)) {
            int id = std::atoi(lib + 3);
            if (!Downloader()->IsCustomModel(id)) return;
            if (!Downloader()->Unk_1000CE50(id) && !Downloader()->Unk_1000CFE0(id)) return;
            uint32_t v = samp::Thiscall<uint32_t>(0x1000CF40, Downloader(), id);
            if (!v) return;
            std::sprintf(txd, "%X", v);
            ok = 1;
        } else {
            std::strncpy(txd, lib, 10);
            ok = TextureLoadTxd(txd, lib, 0);
        }
        if (!ok) return;
    }
    TdTexture(F<int>(this, 0x9A3)) = TextureRead(txd, tex);
}

// 0x100B26C0
void CTextDraw::Destruct() { FreeTextDrawSlot(F<int>(this, 0x9A3)); }

// 0x100B26D0: sets new text: checks that '~' come in pairs (at most 24 characters inside); ~k~ isn't allowed
// in strings longer than 255; a sprite reloads its texture.
void CTextDraw::SetText(const char* s) {
    char* text = reinterpret_cast<char*>(this);
    std::memset(text, 0, 0x320);
    if (std::strlen(s) >= 0x320) return;
    std::strncpy(text, s, 0x320);
    text[0x320] = 0;
    F<uint8_t>(this, 0x9C0) = 0;
    bool inTilde = false, ok = true;
    int count = 0;
    for (const char* p = text; *p; ++p) {
        if (*p == '~') {
            if (inTilde) {
                count = 0;
                inTilde = false;
                continue;
            }
            inTilde = true;
            if (p[1] == 'k' || p[1] == 'K') F<uint8_t>(this, 0x9C0) = 1;
        } else if (!inTilde) {
            continue;
        }
        if (++count > 0x18) ok = false;
    }
    if (!ok || inTilde) {
        std::memcpy(text, "Error: unmatched tilde", 23);
        F<uint8_t>(this, 0x9C0) = 0;
    }
    if (F<uint8_t>(this, 0x9C0) && std::strlen(text) > 0xFF) {
        std::memcpy(text, "Error: can't use k-codes in long string", 40);
        F<uint8_t>(this, 0x9C0) = 0;
    }
    if (F<int>(this, 0x987) == 4 && F<int>(this, 0x9A3) != -1) {
        FreeTextDrawSlot(F<int>(this, 0x9A3));
        F<int>(this, 0x9A3) = AllocTextDrawSlot();
        LoadSprite();
    }
}

// 0x100B2800: sprite/preview: rectangle (x, y, x + lineW, y + lineH) in pixels.
void CTextDraw::DrawSpriteBox() {
    float sx = ScaleX(), sy = ScaleY();
    float x = F<float>(this, 0x98B), y = F<float>(this, 0x98F);
    struct { float left, bottom, right, top; } rect;
    rect.left = static_cast<float>(static_cast<double>(x) * sx);
    rect.top = static_cast<float>(static_cast<double>(sy) * y);
    rect.right = static_cast<float>((static_cast<double>(x) + F<float>(this, 0x972)) * sx);
    rect.bottom = static_cast<float>((static_cast<double>(y) + F<float>(this, 0x976)) * sy);
    void* color = F<uint8_t>(this, 0x9D1) ? &F<uint32_t>(this, 0x9D2) : &F<uint32_t>(this, 0x96B);
    samp::Cdecl<void>(0x100B2410, TdTexture(F<int>(this, 0x9A3)), &rect, color);   // DrawSprite
    int left = Ftol(rect.left);
    F<int>(this, 0x9C1) = left;
    F<int>(this, 0x9C9) = Ftol(static_cast<double>(sx) * F<float>(this, 0x972) + left);
    int top = Ftol(rect.top);
    F<int>(this, 0x9C5) = top;
    F<int>(this, 0x9CD) = Ftol(static_cast<double>(sy) * F<float>(this, 0x976) + top);
    F<uint8_t>(this, 0x9BF) = 1;
}

// 0x100B2910: draws text through CFont and remembers the rectangle for mouse selection.
void CTextDraw::RenderText() {
    if (!this) return;
    char* text = reinterpret_cast<char*>(this);
    if (!std::strlen(text)) return;
    char* buf = text + 0x321;
    std::strcpy(buf, text);
    float fh = static_cast<float>(*reinterpret_cast<int*>(0xC17048));
    float fw = static_cast<float>(*reinterpret_cast<int*>(0xC17044));
    float sy = *reinterpret_cast<float*>(0x859524);
    float sx = *reinterpret_cast<float*>(0x859520);
    font::SetScale(static_cast<float>(static_cast<double>(fw) * F<float>(this, 0x963) * sx),
                   static_cast<float>(static_cast<double>(fh) * F<float>(this, 0x967) * sy * 0.5f));
    font::SetColor(F<uint8_t>(this, 0x9D1) ? F<uint32_t>(this, 0x9D2) : F<uint32_t>(this, 0x96B));
    font::SetJustify(0);
    if (F<uint8_t>(this, 0x986)) font::SetOrientation(2);
    else if (F<uint8_t>(this, 0x970)) font::SetOrientation(0);
    else font::SetOrientation(1);
    float wrap = static_cast<float>(static_cast<double>(fw) * F<float>(this, 0x972) * sx);
    font::SetWrapx(wrap);
    float centre = static_cast<float>(static_cast<double>(fw) * F<float>(this, 0x976) * sx);
    font::SetCentreSize(centre);
    font::SetBackground(F<uint8_t>(this, 0x971), 0);
    font::SetBackgroundColor(F<uint32_t>(this, 0x97A));
    font::SetProportional(F<uint8_t>(this, 0x97E));
    font::SetDropColor(F<uint32_t>(this, 0x97F));
    if (F<uint8_t>(this, 0x984)) font::SetEdge(F<uint8_t>(this, 0x984));
    else font::SetDropShadowPosition(F<uint8_t>(this, 0x983));
    font::SetFontStyle(F<int>(this, 0x987));
    font::InsertNumbers(buf);
    if (F<uint8_t>(this, 0x9C0)) font::InsertControlKeys(buf);
    float screenY = static_cast<float>(fh - (448.0f - static_cast<double>(F<float>(this, 0x98F))) * (static_cast<double>(fh) * sy));
    float screenX = static_cast<float>(fw - (640.0f - static_cast<double>(F<float>(this, 0x98B))) * (static_cast<double>(fw) * sx));
    font::PrintString(screenX, screenY, buf);
    font::SetEdge(0);
    int left, right;
    double bottom;
    if (F<uint8_t>(this, 0x986)) {
        left = Ftol(screenX - (static_cast<double>(wrap) - screenX));
        right = Ftol(screenX);
        bottom = static_cast<double>(screenY) + centre;
    } else if (F<uint8_t>(this, 0x970)) {
        left = Ftol(screenX - static_cast<double>(centre) * 0.5f);
        right = Ftol(centre) + left;
        bottom = static_cast<double>(screenY) + wrap;
    } else {
        left = Ftol(screenX);
        right = Ftol(static_cast<double>(wrap) - screenX + screenX);
        bottom = static_cast<double>(screenY) + centre;
    }
    F<int>(this, 0x9C1) = left;
    F<int>(this, 0x9C9) = right;
    F<int>(this, 0x9C5) = Ftol(screenY);
    F<int>(this, 0x9CD) = Ftol(bottom);
    F<uint8_t>(this, 0x9BF) = 1;
}

// 0x100B2BF0
void CTextDraw::Draw() {
    if (F<int>(this, 0x9A3) != -1) DrawSpriteBox();
    else RenderText();
}

// 0x100B2C10: model preview (font 5): a snapshot of a ped/vehicle/object in the texture slot.
void CTextDraw::CreatePreview() {
    if (F<int>(this, 0x987) != 5 || F<int>(this, 0x9A3) != -1) return;
    int16_t& model = F<int16_t>(this, 0x9A8);
    if (Downloader()) {
        if (samp::Thiscall<bool>(0x1000CDD0, Downloader(), static_cast<int>(model))) {
            if (!ModelExists(model)) {
                int r = samp::Thiscall<int>(0x1000CF80, Downloader(), static_cast<int>(model));
                if (!r) model = static_cast<int16_t>(r);
            }
        } else if (Downloader()->IsCustomModel(model) && !Downloader()->Unk_1000CE50(model) &&
                   !Downloader()->Unk_1000CFE0(model)) {
            model = 0x48C7;
        }
    }
    void* snap = G<void*>(0x1026E8F0);
    void* rot = &F<uint8_t>(this, 0x9AA);
    float zoom = F<float>(this, 0x9B6);
    uint32_t back = F<uint32_t>(this, 0x97F);
    void* tex;
    if (ModelExists(model)) {
        int r = ModelLoaded(model);
        if (!r) model = static_cast<int16_t>(r);
        tex = samp::Thiscall<void*>(0x1006B9D0, snap, static_cast<int>(model), back, rot, zoom);   // peds
    } else if (model >= 0x190 && model <= 0x263) {
        tex = samp::Thiscall<void*>(0x1006BC50, snap, static_cast<int>(model), back, rot, zoom,
                                    static_cast<int>(F<int16_t>(this, 0x9BA)), static_cast<int>(F<int16_t>(this, 0x9BC)));   // vehicles
    } else if ((model > 0x140 && model <= 0x175) || model >= 0x267) {
        if (!ModelLoaded(model)) model = 0x48C7;
        tex = samp::Thiscall<void*>(0x1006C240, snap, static_cast<int>(model), back, rot, zoom);   // objects
    } else if (model < 0) {
        if (!IsValidModel(model)) model = 0x48C7;
        tex = samp::Thiscall<void*>(0x1006C240, snap, static_cast<int>(model), back, rot, zoom);
    } else {
        return;
    }
    if (!tex) return;
    int slot = AllocTextDrawSlot();
    F<int>(this, 0x9A3) = slot;
    TdTexture(slot) = tex;
}

// 0x100B2E20: frees the preview texture.
void CTextDraw::DestroyPreview() {
    if (F<int>(this, 0x987) != 5 || F<int>(this, 0x9A3) == -1) return;
    FreeTextDrawSlot(F<int>(this, 0x9A3));
    F<int>(this, 0x9A3) = -1;
}

// 0x100B2E50 — ctor(TEXTDRAW_TRANSMIT*, text).
CTextDraw* CTextDraw::ConstructImpl(uint8_t* t, const char* text) {
    std::memset(&F<uint8_t>(this, 0x963), 0, 0x5B);
    F<uint32_t>(this, 0x963) = F<uint32_t>(t, 1);      // letter width
    F<uint32_t>(this, 0x967) = F<uint32_t>(t, 5);      // letter height
    F<uint32_t>(this, 0x96B) = F<uint32_t>(t, 9);      // color
    F<uint8_t>(this, 0x96F) = 0;
    F<uint8_t>(this, 0x970) = (t[0] >> 3) & 1;         // center
    F<uint8_t>(this, 0x971) = t[0] & 1;                // box
    F<uint32_t>(this, 0x972) = F<uint32_t>(t, 0xD);    // lineWidth
    F<uint32_t>(this, 0x976) = F<uint32_t>(t, 0x11);   // lineHeight
    F<uint32_t>(this, 0x97A) = F<uint32_t>(t, 0x15);   // boxColor
    F<uint8_t>(this, 0x97E) = (t[0] >> 4) & 1;         // proportional
    F<uint32_t>(this, 0x97F) = F<uint32_t>(t, 0x1B);   // backgroundColor
    F<uint8_t>(this, 0x983) = t[0x19];                 // shadow
    F<uint8_t>(this, 0x984) = t[0x1A];                 // outline
    F<uint8_t>(this, 0x985) = (t[0] >> 1) & 1;         // left
    F<uint8_t>(this, 0x986) = (t[0] >> 2) & 1;         // right
    F<int>(this, 0x987) = t[0x1F];                     // font
    F<uint32_t>(this, 0x98B) = F<uint32_t>(t, 0x21);   // x
    F<uint32_t>(this, 0x98F) = F<uint32_t>(t, 0x25);   // y
    F<int>(this, 0x99B) = -1;
    F<int>(this, 0x99F) = -1;
    F<uint8_t>(this, 0x9A7) = t[0x20];                 // selectable
    F<uint16_t>(this, 0x9A8) = F<uint16_t>(t, 0x29);   // preview model
    F<uint32_t>(this, 0x9AA) = F<uint32_t>(t, 0x2B);   // rotation
    F<uint32_t>(this, 0x9AE) = F<uint32_t>(t, 0x2F);
    F<uint32_t>(this, 0x9B2) = F<uint32_t>(t, 0x33);
    F<uint32_t>(this, 0x9B6) = F<uint32_t>(t, 0x37);   // zoom
    F<uint16_t>(this, 0x9BA) = F<uint16_t>(t, 0x3B);   // vehicle colors
    F<uint16_t>(this, 0x9BC) = F<uint16_t>(t, 0x3D);
    F<uint8_t>(this, 0x9C0) = 0;
    F<int>(this, 0x9A3) = -1;
    SetText(text);
    if (F<int>(this, 0x987) == 4) {
        F<int>(this, 0x9A3) = AllocTextDrawSlot();
        LoadSprite();
    }
    F<uint8_t>(this, 0x9BF) = 0;
    F<int>(this, 0x9C1) = 0;
    F<int>(this, 0x9C9) = 0;
    F<int>(this, 0x9C5) = 0;
    F<int>(this, 0x9CD) = 0;
    F<uint8_t>(this, 0x9D1) = 0;
    F<uint32_t>(this, 0x9D2) = 0;
    return this;
}

void InjectTextDrawHooks() {
    RH_METHOD("CTextDraw::LoadSprite",     0x100B2440, &CTextDraw::LoadSprite);
    RH_METHOD("CTextDraw::Destruct",       0x100B26C0, &CTextDraw::Destruct);
    RH_METHOD("CTextDraw::SetText",        0x100B26D0, &CTextDraw::SetText);
    RH_METHOD("CTextDraw::DrawSpriteBox",  0x100B2800, &CTextDraw::DrawSpriteBox);
    RH_METHOD("CTextDraw::RenderText",       0x100B2910, &CTextDraw::RenderText);
    RH_METHOD("CTextDraw::Draw",           0x100B2BF0, &CTextDraw::Draw);
    RH_METHOD("CTextDraw::CreatePreview",  0x100B2C10, &CTextDraw::CreatePreview);
    RH_METHOD("CTextDraw::DestroyPreview", 0x100B2E20, &CTextDraw::DestroyPreview);
    RH_METHOD("CTextDraw::Construct",      0x100B2E50, &CTextDraw::ConstructImpl);
}
