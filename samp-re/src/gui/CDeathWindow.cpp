// CDeathWindow: the kill list on the right: "killer [weapon icon] victim", the last 5 lines.
// Nicks use the chat font with a black outline, icons use the GTAWEAPON3 font over a "G" background.
#include "CDeathWindow.h"
#include "CChat.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cstring>

namespace {
inline int ScreenW() { return *reinterpret_cast<int*>(0x00C17044); }
inline int ScreenH() { return *reinterpret_cast<int*>(0x00C17048); }
// _ftol from MSVC 7.1: truncates an x87 value.
inline int FtoL(double v) { return static_cast<int>(v); }

// Font settings from sa-mp.cfg (cdecl, no arguments).
inline int GetFontSize()           { return samp::Cdecl<int>(0x100C5B70); }   // fontsize
inline uint32_t GetFontWeight()    { return samp::Cdecl<uint32_t>(0x100C5BD0); }
inline const char* GetFontFace()   { return samp::Cdecl<const char*>(0x100C5C00); }

constexpr uint32_t kBlack = 0xFF000000;
constexpr const char* kIconBack = "G";   // 0x100E62C4: icon background in GTAWEAPON3

void ReleaseCom(void*& p) {
    if (p) {
        dx::Release(p);
        p = nullptr;
    }
}
}

// 0x10069EE0
CDeathWindow* CDeathWindow::Construct(void* device) {
    m_pFont = nullptr;
    m_pWeaponFont1 = nullptr;
    m_pWeaponFont2 = nullptr;
    m_pSprite = nullptr;
    m_bAuxFontInited = 0;
    m_pAuxFont1 = nullptr;
    m_pAuxFont2 = nullptr;
    m_bEnabled = 1;
    m_pDevice = device;
    ResetFonts();
    std::memset(m_entries, 0, sizeof(m_entries));
    return this;
}

// 0x100693D0
void CDeathWindow::ReleaseFonts() {
    ReleaseCom(m_pFont);
    ReleaseCom(m_pWeaponFont1);
    ReleaseCom(m_pWeaponFont2);
    ReleaseCom(m_pSprite);
}

// 0x10069440: the SAMPAUX3 font (icons above players), created on demand.
void CDeathWindow::CreateAuxFonts() {
    dx::CreateD3DXFont(m_pDevice, 0x14, 0, 400, 1, 0, 2, 0, 0, 0, "SAMPAUX3", &m_pAuxFont1);
    dx::CreateD3DXFont(m_pDevice, 0x16, 0, 400, 1, 0, 2, 0, 0, 0, "SAMPAUX3", &m_pAuxFont2);
    m_bAuxFontInited = 1;
}

// 0x100694B0
void CDeathWindow::PushBack() {
    std::memmove(&m_entries[0], &m_entries[1], sizeof(DeathWindowEntry) * 4);
}

// 0x100694D0: four black passes shifted by 1 pixel, then the text itself.
void CDeathWindow::DrawOutlinedText(const char* text, RECT rect, uint32_t color, uint32_t format) {
    format |= DT_NOCLIP;
    rect.top -= 1;
    dx::DrawText(m_pFont, m_pSprite, text, -1, &rect, format, kBlack);
    rect.top += 2;
    dx::DrawText(m_pFont, m_pSprite, text, -1, &rect, format, kBlack);
    rect.top -= 1;
    rect.left -= 1;
    dx::DrawText(m_pFont, m_pSprite, text, -1, &rect, format, kBlack);
    rect.left += 2;
    dx::DrawText(m_pFont, m_pSprite, text, -1, &rect, format, kBlack);
    rect.left -= 1;
    dx::DrawText(m_pFont, m_pSprite, text, -1, &rect, format, color);
}

// 0x100695D0: black "G" background, then the weapon character in its center.
void CDeathWindow::DrawWeaponIcon(const char* icon, RECT rect, uint32_t color) {
    rect.top -= 5;
    dx::DrawText(m_pWeaponFont2, m_pSprite, kIconBack, -1, &rect, DT_NOCLIP, kBlack);
    dx::DrawText(m_pWeaponFont2, m_pSprite, kIconBack, -1, &rect, DT_NOCLIP | DT_CALCRECT, kBlack);
    dx::DrawText(m_pWeaponFont1, m_pSprite, icon, -1, &rect, DT_NOCLIP | DT_CENTER | DT_VCENTER, color);
}

// 0x10069660
SIZE* CDeathWindow::GetIconSize(SIZE* out) {
    RECT r{0, 0, 100, 100};
    if (m_pWeaponFont2)
        dx::DrawText(m_pWeaponFont2, nullptr, kIconBack, -1, &r, DT_NOCLIP | DT_CALCRECT | DT_VCENTER, kBlack);
    out->cx = r.right - r.left;
    out->cy = r.bottom - r.top;
    return out;
}

// 0x100696E0: cause of death -> GTAWEAPON3 character.
const char* CDeathWindow::GetWeaponIcon(uint8_t reason) {
    switch (reason) {
    case 0:  return "%";   // fist
    case 1:  return "B";   // brass knuckles
    case 2:  return ">";
    case 3:  return "(";
    case 4:  return "C";
    case 5:  return "?";
    case 6:  return "&";
    case 7:  return "\"";
    case 8:  return "!";
    case 9:  return "1";
    case 10: case 11: case 12: case 13: return "E";   // dildo, vibrators
    case 14: return "$";
    case 15: return "#";
    case 16: return "@";
    case 17: return "D";
    case 22: return "6";
    case 23: return "2";
    case 24: return "3";
    case 25: return "=";
    case 26: return "0";
    case 27: return "+";
    case 28: return "I";
    case 29: return "8";
    case 30: return "H";
    case 31: return "5";
    case 32: return "7";
    case 33: return ".";
    case 34: return "A";
    case 35: return "4";
    case 36: return ")";
    case 37: return "P";
    case 38: return "F";
    case 39: return "<";
    case 40: return ";";
    case 41: return "/";
    case 42: return ",";
    case 46: return ":";
    case 49: return "L";   // vehicle
    case 50: return "R";   // helicopter blades
    case 51: return "Q";   // explosion
    case 54: return "K";   // fall
    case 200: case 201: return "N";   // connect/disconnect
    default: return "J";
    }
}

// 0x100699E0: recreates the fonts for the current chat font size.
void CDeathWindow::ResetFonts() {
    if (!m_pDevice) return;
    RECT r{0, 0, 0, 0};
    ReleaseFonts();
    int size = GetFontSize();
    dx::CreateSprite(m_pDevice, &m_pSprite);
    dx::CreateD3DXFont(m_pDevice, size, 0, GetFontWeight(), 1, 0, 1, 0, 0, 0, GetFontFace(), &m_pFont);
    if (m_pFont) dx::DrawText(m_pFont, nullptr, "LONGESTNICKNICK_", -1, &r, DT_CALCRECT, kBlack);
    m_nLongestNickWidth = r.right - r.left;
    dx::CreateD3DXFont(m_pDevice, size + 8, 0, 400, 1, 0, 2, 0, 0, 0, "GTAWEAPON3", &m_pWeaponFont1);
    dx::CreateD3DXFont(m_pDevice, size + 12, 0, 400, 1, 0, 2, 0, 0, 0, "GTAWEAPON3", &m_pWeaponFont2);
    SIZE s;
    m_nIconWidth = GetIconSize(&s)->cx;
    m_nIconHeight = GetIconSize(&s)->cy;
}

// 0x10069B70: lines from top to bottom, starting at (0.75·width, 0.3·height) of the screen.
void CDeathWindow::Draw() {
    int top = FtoL(static_cast<double>(ScreenH()) * 0.3f);
    int left = FtoL(static_cast<double>(ScreenW()) * 0.75f);
    int lineWidth = m_nLongestNickWidth * 2 + m_nIconWidth;
    if (lineWidth + left > ScreenW()) left = ScreenW() - lineWidth;
    const int baseLeft = left;
    int right = left + 0x3C;
    int bottom = top + 0x1E;
    if (!m_pFont || !m_pWeaponFont1 || !m_bEnabled) return;

    dx::ComCall<long, 0x20>(m_pSprite, 0x10u);   // Begin(D3DXSPRITE_ALPHABLEND)
    for (DeathWindowEntry& e : m_entries) {
        RECT calc{};
        if (std::strlen(e.m_szKiller) && std::strlen(e.m_szVictim)) {
            dx::DrawText(m_pFont, nullptr, e.m_szKiller, -1, &calc, DT_CALCRECT, 0xFFFFFFFF);
            DrawOutlinedText(e.m_szKiller, RECT{left + m_nLongestNickWidth - (calc.right - calc.left), top, right, bottom}, e.m_killerColor, 0);
            left += m_nLongestNickWidth + 3;
            right = left + 0x23;
            DrawWeaponIcon(GetWeaponIcon(e.m_nReason), RECT{left, top, right, bottom}, 0xFFFFFFFF);
            left += m_nIconWidth;
            right += m_nIconWidth;
            DrawOutlinedText(e.m_szVictim, RECT{left, top, right, bottom}, e.m_victimColor, 0);
            left = baseLeft;
        } else if (!std::strlen(e.m_szKiller) && std::strlen(e.m_szVictim)) {
            // Connect/disconnect and deaths without a killer: just the victim and an icon.
            uint32_t color = 0xFFFFFFFF;
            dx::DrawText(m_pFont, nullptr, e.m_szVictim, -1, &calc, DT_CALCRECT, kBlack);
            DrawOutlinedText(e.m_szVictim, RECT{left + m_nLongestNickWidth - (calc.right - calc.left), top, right, bottom}, e.m_victimColor, 0);
            int x = left + m_nLongestNickWidth + 3;
            right = x + 0x23;
            if (e.m_nReason == 200) color = 0xFF1111AA;
            else if (e.m_nReason == 201) color = 0xFFAA1111;
            DrawWeaponIcon(GetWeaponIcon(e.m_nReason), RECT{x, top, right, bottom}, color);
        }
        top += m_nIconHeight + 5;
        bottom += m_nIconHeight + 5;
        right = left + 0x3C;
    }
    dx::ComCall<long, 0x2C>(m_pSprite);          // End
}

// 0x10069E60
void CDeathWindow::AddMessage(const char* killer, const char* victim, uint32_t killerColor, uint32_t victimColor, uint8_t reason) {
    PushBack();
    DeathWindowEntry& e = m_entries[4];
    e.m_nReason = reason;
    e.m_killerColor = killerColor;
    e.m_victimColor = victimColor;
    if (killer) std::strcpy(e.m_szKiller, killer);
    else e.m_szKiller[0] = '\0';
    if (victim) std::strcpy(e.m_szVictim, victim);
    else e.m_szVictim[0] = '\0';
}

void InjectDeathWindowHooks() {
    RH_METHOD("CDeathWindow::CDeathWindow",     0x10069EE0, &CDeathWindow::Construct);
    RH_METHOD("CDeathWindow::ReleaseFonts",     0x100693D0, &CDeathWindow::ReleaseFonts);
    RH_METHOD("CDeathWindow::CreateAuxFonts",   0x10069440, &CDeathWindow::CreateAuxFonts);
    RH_METHOD("CDeathWindow::PushBack",         0x100694B0, &CDeathWindow::PushBack);
    RH_METHOD("CDeathWindow::DrawOutlinedText", 0x100694D0, &CDeathWindow::DrawOutlinedText);
    RH_METHOD("CDeathWindow::DrawWeaponIcon",   0x100695D0, &CDeathWindow::DrawWeaponIcon);
    RH_METHOD("CDeathWindow::GetIconSize",      0x10069660, &CDeathWindow::GetIconSize);
    RH_METHOD("CDeathWindow::GetWeaponIcon",    0x100696E0, &CDeathWindow::GetWeaponIcon);
    RH_METHOD("CDeathWindow::ResetFonts",       0x100699E0, &CDeathWindow::ResetFonts);
    RH_METHOD("CDeathWindow::Draw",             0x10069B70, &CDeathWindow::Draw);
    RH_METHOD("CDeathWindow::AddMessage",       0x10069E60, &CDeathWindow::AddMessage);
}
