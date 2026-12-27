// CFonts: fonts shared by the GUI: measuring and drawing text with a shadow (4 black passes shifted by 1 px).
// {RRGGBB} color codes are stripped into the temporary buffer m_pBuffer for measuring and for the shadow.
#include "CFonts.h"
#include "CChat.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include <cstring>

namespace {
constexpr size_t kMaxText = 100000;
constexpr uint32_t kBlack = 0xFF000000;
constexpr uint32_t kLabelOutline = 0xB4F0EEE4;

inline void StripColorCodes(char* t) { samp::Cdecl<void>(0x100B5830, t); }
inline int GetCaptionFontSize()    { return samp::Cdecl<int>(0x100C5B20); }   // by screen width + fontsize from sa-mp.cfg
inline uint32_t GetFontWeight()    { return samp::Cdecl<uint32_t>(0x100C5BD0); }
inline const char* GetFontFace()   { return samp::Cdecl<const char*>(0x100C5C00); }

// The original's ID3DXFont proxy (vtable 0x100EA3B8); its ctor 0x1006B160 is inlined.
void* NewFontProxy(void* font) {
    auto* p = static_cast<uintptr_t*>(samp::crt::New(8));
    if (p) p[0] = samp::VA(0x100EA3B8);
    p[1] = reinterpret_cast<uintptr_t>(font);
    return p;
}

void ReleaseCom(void*& p) {
    if (p) {
        dx::Release(p);
        p = nullptr;
    }
}
inline void FontOnLost(void* f)    { dx::ComCall<long, 0x40>(f); }
inline void FontOnReset(void* f)   { dx::ComCall<long, 0x44>(f); }
inline void SpriteBegin(void* s)   { dx::ComCall<long, 0x20>(s, 0x10u); }   // D3DXSPRITE_ALPHABLEND
inline void SpriteEnd(void* s)     { dx::ComCall<long, 0x2C>(s); }
inline void SpriteOnLost(void* s)  { dx::ComCall<long, 0x30>(s); }
inline void SpriteOnReset(void* s) { dx::ComCall<long, 0x34>(s); }
}

// 0x1006B380
CFonts* CFonts::Construct(void* device) {
    m_pDevice = device;
    m_pFont = nullptr;
    m_pTextFont = nullptr;
    m_pShadowFont = nullptr;
    m_pTextShadowFont = nullptr;
    m_pSprite = nullptr;
    m_pLabelFont = nullptr;
    Reset();
    return this;
}

// 0x1006A990
void CFonts::Destroy() {
    ReleaseCom(m_pFont);
    ReleaseCom(m_pTextFont);
    ReleaseCom(m_pShadowFont);
    ReleaseCom(m_pTextShadowFont);
    ReleaseCom(m_pSprite);
    ReleaseCom(m_pLabelFont);
}

// 0x1006AA10
void CFonts::OnLostDevice() {
    FontOnLost(m_pFont);
    FontOnLost(m_pTextFont);
    FontOnLost(m_pShadowFont);
    FontOnLost(m_pTextShadowFont);
    SpriteOnLost(m_pSprite);
    FontOnLost(m_pLabelFont);
}

// 0x1006AA50
void CFonts::OnResetDevice() {
    FontOnReset(m_pFont);
    FontOnReset(m_pTextFont);
    FontOnReset(m_pShadowFont);
    FontOnReset(m_pTextShadowFont);
    SpriteOnReset(m_pSprite);
    FontOnReset(m_pLabelFont);
}

// 0x1006AA90
SIZE* CFonts::MeasureText(SIZE* out, const char* text, uint32_t format) {
    if (std::strlen(text) > kMaxText) {
        out->cx = 0;
        out->cy = 0;
        return out;
    }
    std::strcpy(m_pBuffer, text);
    StripColorCodes(m_pBuffer);
    RECT r{};   // uninitialized in the original
    dx::DrawText(m_pFont, nullptr, m_pBuffer, -1, &r, format | DT_CALCRECT, kBlack);
    out->cx = r.right - r.left;
    out->cy = r.bottom - r.top;
    return out;
}

// 0x1006AB40
SIZE* CFonts::MeasureSmallText(SIZE* out, const char* text, uint32_t format) {
    if (std::strlen(text) > kMaxText) {
        out->cx = 0;
        out->cy = 0;
        return out;
    }
    std::strcpy(m_pBuffer, text);
    StripColorCodes(m_pBuffer);
    RECT r{};
    dx::DrawText(m_pTextFont, nullptr, m_pBuffer, -1, &r, format | DT_CALCRECT, kBlack);
    out->cx = r.right - r.left;
    out->cy = r.bottom - r.top;
    return out;
}

// 0x1006ABF0: text in the main font (DT_NOCLIP); without a sprite it does its own Begin/End.
void CFonts::RenderText(void* sprite, const char* text, RECT r, uint32_t color, int shadow) {
    if (!text || !*text) return;
    bool ownSprite = false;
    if (!sprite) {
        sprite = m_pSprite;
        ownSprite = true;
        SpriteBegin(sprite);
    }
    if (shadow) {
        if (std::strlen(text) > kMaxText) return;   // same as in the original: no End
        std::strcpy(m_pBuffer, text);
        StripColorCodes(m_pBuffer);
        int len = static_cast<int>(std::strlen(m_pBuffer));
        r.top -= 1;
        dx::DrawText(m_pShadowFont, sprite, m_pBuffer, len, &r, DT_NOCLIP, kBlack);
        r.top += 2;
        dx::DrawText(m_pShadowFont, sprite, m_pBuffer, len, &r, DT_NOCLIP, kBlack);
        r.top -= 1;
        r.left -= 1;
        dx::DrawText(m_pShadowFont, sprite, m_pBuffer, len, &r, DT_NOCLIP, kBlack);
        r.left += 2;
        dx::DrawText(m_pShadowFont, sprite, m_pBuffer, len, &r, DT_NOCLIP, kBlack);
        r.left -= 1;
    }
    dx::DrawText(m_pFont, sprite, text, -1, &r, DT_NOCLIP, color);
    if (ownSprite) SpriteEnd(sprite);
}

// 0x1006AD70: same, in the smaller font and with a given format.
void CFonts::RenderSmallText(void* sprite, const char* text, RECT r, uint32_t format, uint32_t color, int shadow) {
    if (!text || !*text) return;
    bool ownSprite = false;
    if (!sprite) {
        sprite = m_pSprite;
        ownSprite = true;
        SpriteBegin(sprite);
    }
    if (shadow) {
        if (std::strlen(text) > kMaxText) return;
        std::strcpy(m_pBuffer, text);
        StripColorCodes(m_pBuffer);
        int len = static_cast<int>(std::strlen(m_pBuffer));
        r.top -= 1;
        dx::DrawText(m_pTextShadowFont, sprite, m_pBuffer, len, &r, format, kBlack);
        r.top += 2;
        dx::DrawText(m_pTextShadowFont, sprite, m_pBuffer, len, &r, format, kBlack);
        r.top -= 1;
        r.left -= 1;
        dx::DrawText(m_pTextShadowFont, sprite, m_pBuffer, len, &r, format, kBlack);
        r.left += 2;
        dx::DrawText(m_pTextShadowFont, sprite, m_pBuffer, len, &r, format, kBlack);
        r.left -= 1;
    }
    dx::DrawText(m_pTextFont, sprite, text, -1, &r, format, color);
    if (ownSprite) SpriteEnd(sprite);
}

// 0x1006AEE0: large text (Arial 38) with a semi-transparent outline: shifted 2 px up, right, down and left.
void CFonts::DrawLabel(const char* text, RECT r, uint32_t color) {
    if (!text || !*text) return;
    void* sprite = m_pSprite;
    SpriteBegin(sprite);
    if (std::strlen(text) > kMaxText) return;   // no End, same as in the original
    std::strcpy(m_pBuffer, text);
    StripColorCodes(m_pBuffer);
    int len = static_cast<int>(std::strlen(m_pBuffer));
    constexpr uint32_t fmt = DT_CENTER | DT_VCENTER | DT_NOCLIP;   // 0x105
    r.top -= 2;
    dx::DrawText(m_pLabelFont, sprite, m_pBuffer, len, &r, fmt, kLabelOutline);
    r.left += 2;
    r.top += 2;
    dx::DrawText(m_pLabelFont, sprite, m_pBuffer, len, &r, fmt, kLabelOutline);
    r.top += 2;
    r.left -= 2;
    dx::DrawText(m_pLabelFont, sprite, m_pBuffer, len, &r, fmt, kLabelOutline);
    r.left -= 2;
    r.top -= 2;
    dx::DrawText(m_pLabelFont, sprite, m_pBuffer, len, &r, fmt, kLabelOutline);
    r.left += 2;
    dx::DrawText(m_pLabelFont, sprite, text, -1, &r, fmt, color);
    SpriteEnd(sprite);
}

// 0x1006B170: recreates the fonts for the current screen size and fontsize.
void CFonts::Reset() {
    if (!m_pDevice) return;
    ReleaseCom(m_pFont);
    ReleaseCom(m_pTextFont);
    ReleaseCom(m_pShadowFont);
    ReleaseCom(m_pTextShadowFont);
    ReleaseCom(m_pSprite);
    ReleaseCom(m_pLabelFont);
    int size = GetCaptionFontSize();
    int smallSize = size - 2;
    uint32_t weight = GetFontWeight();
    const char* face = GetFontFace();
    void* font = nullptr;
    dx::CreateD3DXFont(m_pDevice, size, 0, weight, 1, 0, 1, 0, 4, 0, face, &font);
    m_pFont = NewFontProxy(font);
    dx::CreateD3DXFont(m_pDevice, size, 0, weight, 1, 0, 1, 0, 4, 0, face, &m_pShadowFont);
    dx::CreateD3DXFont(m_pDevice, smallSize, 0, weight, 1, 0, 1, 0, 4, 0, face, &font);
    m_pTextFont = NewFontProxy(font);
    dx::CreateD3DXFont(m_pDevice, smallSize, 0, weight, 1, 0, 1, 0, 4, 0, face, &m_pTextShadowFont);
    dx::CreateSprite(m_pDevice, &m_pSprite);
    m_pBuffer = static_cast<char*>(samp::crt::Calloc(1, kMaxText + 1));   // the old buffer isn't freed (same as in the original)
    dx::CreateD3DXFont(m_pDevice, 0x26, 10, 700, 1, 0, 1, 0, 4, 0, "Arial", &m_pLabelFont);
    m_pLabelFont = NewFontProxy(m_pLabelFont);
    SIZE s;
    m_nFontHeight = MeasureText(&s, "Y", 0)->cy;
    m_nTextFontHeight = MeasureSmallText(&s, "Y", 0)->cy;
}

void InjectFontsHooks() {
    RH_METHOD("CFonts::CFonts",          0x1006B380, &CFonts::Construct);
    RH_METHOD("CFonts::Destroy",         0x1006A990, &CFonts::Destroy);
    RH_METHOD("CFonts::OnLostDevice",    0x1006AA10, &CFonts::OnLostDevice);
    RH_METHOD("CFonts::OnResetDevice",   0x1006AA50, &CFonts::OnResetDevice);
    RH_METHOD("CFonts::MeasureText",     0x1006AA90, &CFonts::MeasureText);
    RH_METHOD("CFonts::MeasureSmallText",0x1006AB40, &CFonts::MeasureSmallText);
    RH_METHOD("CFonts::RenderText",      0x1006ABF0, &CFonts::RenderText);
    RH_METHOD("CFonts::RenderSmallText", 0x1006AD70, &CFonts::RenderSmallText);
    RH_METHOD("CFonts::DrawLabel",       0x1006AEE0, &CFonts::DrawLabel);
    RH_METHOD("CFonts::Reset",           0x1006B170, &CFonts::Reset);
}
