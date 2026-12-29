#pragma once
#include "../core/Base.h"

// CFonts: fonts shared by the GUI. Singleton samp::pFonts() (0x1026E8E4), ctor 0x1006B380, size 0x28.
// The fonts at +0/+4/+0x10 are ID3DXFont proxies (8 bytes: vtable 0x100EA3B8, the real font); +8/+0xC are the shadow fonts.
#pragma pack(push, 1)
class CFonts {
public:
    void*    m_pFont;             // +0x00 [v] titles and chat (proxy)
    void*    m_pTextFont;         // +0x04 [v] 2 sizes smaller (proxy)
    void*    m_pShadowFont;       // +0x08 [v] shadow for m_pFont
    void*    m_pTextShadowFont;   // +0x0C [v] shadow for m_pTextFont
    void*    m_pLabelFont;        // +0x10 [v] Arial 38/10, bold (proxy)
    void*    m_pSprite;           // +0x14 [v] ID3DXSprite
    void*    m_pDevice;           // +0x18 [v]
    char*    m_pBuffer;           // +0x1C [v] crt::Calloc 100001: text without color codes
    int      m_nFontHeight;       // +0x20 [v] height of "Y" in m_pFont
    int      m_nTextFontHeight;   // +0x24 [v]

    CFonts* Construct(void* device) { return samp::Thiscall<CFonts*>(0x1006B380, this, device); }
    void Destroy() { samp::Thiscall<void>(0x1006A990, this); }
    void OnLostDevice() { samp::Thiscall<void>(0x1006AA10, this); }
    void OnResetDevice() { samp::Thiscall<void>(0x1006AA50, this); }
    // (m_pFont)
    SIZE* MeasureText(SIZE* out, const char* text, uint32_t format) {
        return samp::Thiscall<SIZE*>(0x1006AA90, this, out, text, format);
    }
    // (m_pTextFont)
    SIZE* MeasureSmallText(SIZE* out, const char* text, uint32_t format) {
        return samp::Thiscall<SIZE*>(0x1006AB40, this, out, text, format);
    }
    void RenderText(void* sprite, const char* text, RECT r, uint32_t color, int shadow) {
        samp::Thiscall<void>(0x1006ABF0, this, sprite, text, r, color, shadow);
    }
    void RenderSmallText(void* sprite, const char* text, RECT r, uint32_t format, uint32_t color, int shadow) {
        samp::Thiscall<void>(0x1006AD70, this, sprite, text, r, format, color, shadow);
    }
    void    DrawLabel(const char* text, RECT r, uint32_t color);                             // 0x1006AEE0 outline 0xB4F0EEE4
    void Reset() { samp::Thiscall<void>(0x1006B170, this); }   // recreate (ctor, /fontsize)

    // Implementations of the methods above that are called through their original addresses.
    CFonts* ConstructImpl(void* device);
    void DestroyImpl();
    void OnLostDeviceImpl();
    void OnResetDeviceImpl();
    SIZE* MeasureTextImpl(SIZE* out, const char* text, uint32_t format);
    SIZE* MeasureSmallTextImpl(SIZE* out, const char* text, uint32_t format);
    void RenderTextImpl(void* sprite, const char* text, RECT r, uint32_t color, int shadow);
    void RenderSmallTextImpl(void* sprite, const char* text, RECT r, uint32_t format, uint32_t color, int shadow);
    void ResetImpl();
};
#pragma pack(pop)
VALIDATE_OFFSET(CFonts, m_pShadowFont, 0x8);
VALIDATE_OFFSET(CFonts, m_pBuffer, 0x1C);
VALIDATE_SIZE(CFonts, 0x28);
