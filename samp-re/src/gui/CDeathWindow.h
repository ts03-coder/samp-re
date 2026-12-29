#pragma once
#include "../core/Base.h"

// CDeathWindow: the kill list (5 lines of "killer [weapon icon] victim").
// Singleton samp::pDeathWindow() (0x1026E8D0), ctor 0x10069EE0, size 0x157.
#pragma pack(push, 1)
struct DeathWindowEntry {
    char     m_szKiller[0x19];   // +0x00 [v]
    char     m_szVictim[0x19];   // +0x19 [v]
    uint32_t m_killerColor;      // +0x32 [v]
    uint32_t m_victimColor;      // +0x36 [v]
    uint8_t  m_nReason;          // +0x3A [v] weapon; 200/201 are special icons (red/blue)
};

class CDeathWindow {
public:
    int              m_bEnabled;            // +0x000 [v] 1 in the ctor
    DeathWindowEntry m_entries[5];          // +0x004 [v] the newest entry is the last one
    int              m_nLongestNickWidth;   // +0x12B [v] width of "LONGESTNICKNICK_"
    int              m_nIconWidth;          // +0x12F [v] size of the icon background ("G" in GTAWEAPON3)
    int              m_nIconHeight;         // +0x133 [v]
    void*            m_pFont;               // +0x137 [v] ID3DXFont for nicks (chat font)
    void*            m_pWeaponFont1;        // +0x13B [v] GTAWEAPON3, chat size + 8
    void*            m_pWeaponFont2;        // +0x13F [v] GTAWEAPON3, chat size + 12 (icon background)
    void*            m_pSprite;             // +0x143 [v] ID3DXSprite
    void*            m_pDevice;             // +0x147 [v] IDirect3DDevice9
    int              m_bAuxFontInited;      // +0x14B [v]
    void*            m_pAuxFont1;           // +0x14F [v] SAMPAUX3, 20
    void*            m_pAuxFont2;           // +0x153 [v] SAMPAUX3, 22

    CDeathWindow* Construct(void* device) { return samp::Thiscall<CDeathWindow*>(0x10069EE0, this, device); }
    void        ReleaseFonts();                                                             // 0x100693D0 (unused)
    int         IsAuxFontInited();                                                          // 0x1006C570
    void        CreateAuxFonts();                                                           // 0x10069440
    void        PushBack();                                                                 // 0x100694B0 shift the entries up
    void        DrawOutlinedText(const char* text, RECT rect, uint32_t color, uint32_t format); // 0x100694D0
    void        DrawWeaponIcon(const char* icon, RECT rect, uint32_t color);                // 0x100695D0
    SIZE*       GetIconSize(SIZE* out);                                                     // 0x10069660
    const char* GetWeaponIcon(uint8_t reason);                                              // 0x100696E0 GTAWEAPON3 character
    void ResetFonts() { samp::Thiscall<void>(0x100699E0, this); }   // (ctor, /fontsize)
    void        Draw();                                                                     // 0x10069B70
    void AddMessage(const char* killer, const char* victim, uint32_t killerColor, uint32_t victimColor, uint8_t reason) {
        samp::Thiscall<void>(0x10069F40, this, killer, victim, killerColor, victimColor, reason);
    }

    // Implementations of the methods above that are called through their original addresses.
    CDeathWindow* ConstructImpl(void* device);
    void AddMessageImpl(const char* killer, const char* victim, uint32_t killerColor, uint32_t victimColor, uint8_t reason);
    void ResetFontsImpl();
};
#pragma pack(pop)
VALIDATE_SIZE(DeathWindowEntry, 0x3B);
VALIDATE_OFFSET(CDeathWindow, m_nLongestNickWidth, 0x12B);
VALIDATE_OFFSET(CDeathWindow, m_pFont, 0x137);
VALIDATE_OFFSET(CDeathWindow, m_pDevice, 0x147);
VALIDATE_SIZE(CDeathWindow, 0x157);
