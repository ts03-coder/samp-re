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

    CFonts* Construct(void* device);                                                         // 0x1006B380
    void    Destroy();                                                                       // 0x1006A990
    void    OnLostDevice();                                                                  // 0x1006AA10
    void    OnResetDevice();                                                                 // 0x1006AA50
    SIZE*   MeasureText(SIZE* out, const char* text, uint32_t format);                       // 0x1006AA90 (m_pFont)
    SIZE*   MeasureSmallText(SIZE* out, const char* text, uint32_t format);                  // 0x1006AB40 (m_pTextFont)
    void    RenderText(void* sprite, const char* text, RECT r, uint32_t color, int shadow);    // 0x1006ABF0
    void    RenderSmallText(void* sprite, const char* text, RECT r, uint32_t format,
                          uint32_t color, int shadow);                                       // 0x1006AD70
    void    DrawLabel(const char* text, RECT r, uint32_t color);                             // 0x1006AEE0 outline 0xB4F0EEE4
    void    Reset();                                                                         // 0x1006B170 recreate (ctor, /fontsize)
};
#pragma pack(pop)
VALIDATE_OFFSET(CFonts, m_pShadowFont, 0x8);
VALIDATE_OFFSET(CFonts, m_pBuffer, 0x1C);
VALIDATE_SIZE(CFonts, 0x28);
