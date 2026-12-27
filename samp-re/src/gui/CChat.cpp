// CChat: the chat window: history of 100 messages, scrolling, drawing with ID3DXFont
// (into a texture or directly), chatlog.txt.
#include "CChat.h"
#include "CInput.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../core/CConfig.h"
#include "../game/CGame.h"
#include "../game/GameObjects.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>

namespace {
// Strips {RRGGBB} color codes from the shadow text (cdecl).
inline void StripColorCodes(char* text) { samp::Cdecl<void>(0x100B5830, text); }
// GTA screen width (RsGlobal.maximumWidth): on wide screens the shadow is drawn in 8 directions.
inline int ScreenWidth() { return *reinterpret_cast<int*>(0x00C17044); }

inline constexpr uint32_t DT_SINGLELINE_ = 0x20;
inline constexpr uint32_t DT_NOCLIP_     = 0x100;
inline constexpr uint32_t DT_CALCRECT_   = 0x400;

void ReplaceControlChars(char* p) {
    for (; *p; ++p)
        if (*p > 0 && *p < ' ') *p = ' ';
}
}

// 0x10066960
void dx::CDXUTScrollBar::SetTrackPos(int pos) {
    m_nPosition = pos;
    Cap();
    UpdateThumbRect();
}

// 0x10067C00: InitSamp allocates the memory.
CChat* CChat::Construct(void* device, CFonts* fonts, const char* logPath) {
    m_pDevice = device;
    m_pFonts = fonts;
    m_nMode = 2;
    dx::CreateSprite(device, &m_pSprite);
    dx::CreateSprite(device, &m_pSprite2);
    std::memset(m_entries, 0, sizeof(m_entries));
    m_textColor = 0xFFFFFFFF;
    m_debugColor = 0xFF88AA62;
    m_infoColor = 0xFFA9C4E4;
    m_nPageSize = 10;
    m_bTimestamps = 0;
    if (logPath && *logPath) {
        std::memset(m_szLogPath, 0, sizeof(m_szLogPath));
        std::strncpy(m_szLogPath, logPath, 0x104);
        if (FILE* f = std::fopen(m_szLogPath, "w")) {   // the log is cleared at startup
            m_bLogEnabled = 1;
            std::fclose(f);
        }
    }
    m_pSurface = nullptr;
    m_pTexture = nullptr;
    m_pRenderToSurface = nullptr;
    m_dwLastRender = GetTickCount();
    m_nLastScrollPos = 1;
    m_pScrollBar = nullptr;
    m_pDialog = nullptr;
    m_pUnk11A = nullptr;
    OnResetDevice();
    return this;
}

// 0x100669A0: line height ("Y") and width of the timestamp.
void CChat::UpdateFontMetrics() {
    RECT r{};
    dx::DrawText(m_pFonts->m_pFont, nullptr, "Y", -1, &r, DT_CALCRECT_ | DT_SINGLELINE_, 0xFF000000);
    m_nFontHeight = r.bottom - r.top;
    dx::DrawText(m_pFonts->m_pFont, nullptr, "[19:58:34]", -1, &r, DT_CALCRECT_ | DT_SINGLELINE_, 0xFF000000);
    m_nTimestampWidth = r.right - r.left;
}

// 0x10066A20
void CChat::OnLostDevice() {
    if (m_pSurface) { dx::Release(m_pSurface); m_pSurface = nullptr; }
    if (m_pTexture) { dx::Release(m_pTexture); m_pTexture = nullptr; }
    if (m_pRenderToSurface) { dx::Release(m_pRenderToSurface); m_pRenderToSurface = nullptr; }
}

// 0x10066A80: scroll bar on the left of the chat, scrolled to the end.
void CChat::UpdateScrollBar() {
    dx::CDXUTScrollBar* sb = m_pScrollBar;
    if (!sb) return;
    sb->m_x = 10;
    sb->m_y = 40;
    sb->UpdateRects();
    m_pScrollBar->m_width = 20;
    m_pScrollBar->m_height = (m_nFontHeight + 1) * m_nPageSize - 60;
    m_pScrollBar->UpdateRects();
    m_pScrollBar->SetTrackRange(1, 100);
    sb = m_pScrollBar;
    sb->m_nPageSize = m_nPageSize;
    sb->Cap();
    sb->UpdateThumbRect();
    sb = m_pScrollBar;
    sb->m_nPosition = 100 - m_nPageSize;
    sb->Cap();
    sb->UpdateThumbRect();
}

// 0x10066B20: the /pagesize command.
void CChat::SetPageSize(int lines) {
    if (lines > 9 && lines < 101) {
        m_nPageSize = lines;
        UpdateScrollBar();
        m_bRedraw = 1;
    }
}

// 0x10066B50
void CChat::PageUp() {
    if (!m_nMode || !m_pScrollBar) return;
    if (samp::pGame()->Unk_100A0210()) return;
    if (samp::pInput()->Unk_100690A0()) return;
    int pos = m_pScrollBar->m_nPosition - m_nPageSize;
    if (pos < 1) pos = 1;
    m_pScrollBar->SetTrackPos(pos);
}

// 0x10066BB0
void CChat::PageDown() {
    if (!m_nMode || !m_pScrollBar) return;
    if (samp::pGame()->Unk_100A0210()) return;
    if (samp::pInput()->Unk_100690A0()) return;
    int pos = m_pScrollBar->m_nPosition;
    pos = pos == 1 ? m_nPageSize : pos + m_nPageSize;
    if (pos > 100) pos = 100;
    m_pScrollBar->SetTrackPos(pos);
}

// 0x10066C10: position 90 whatever the page size is (same as in the original).
void CChat::ScrollToBottom() {
    if (!m_pScrollBar) return;
    m_pScrollBar->m_nPosition = 90;
    m_pScrollBar->Cap();
    m_pScrollBar->UpdateThumbRect();
}

// 0x10066CA0
void CChat::FilterInvalidChars(char* text) { ReplaceControlChars(text); }

// 0x10066CF0: a line with a black shadow (in mode 2): 8 offsets on screens wider than 1280, otherwise 4.
void CChat::RenderText(const char* text, RECT rect, uint32_t color) {
    void* shadowFont = m_pFonts->m_pShadowFont;
    void* font = m_pFonts->m_pFont;
    int len = static_cast<int>(std::strlen(text));
    if (m_nMode == 2) {
        char buf[0x200] = {};
        std::strncpy(buf, text, 0x1FF);
        StripColorCodes(buf);
        int slen = static_cast<int>(std::strlen(buf));
        auto shadow = [&] { dx::DrawText(shadowFont, m_pSprite, buf, slen, &rect, DT_NOCLIP_ | DT_SINGLELINE_, 0xFF000000); };
        auto moveY = [&](int d) { rect.top += d; rect.bottom += d; };
        auto moveX = [&](int d) { rect.left += d; rect.right += d; };
        if (ScreenWidth() > 0x500) {
            moveY(-2); shadow();
            moveY(1); moveX(-1); shadow();
            moveX(2); shadow();
            moveX(-1); moveY(3); shadow();
            moveY(-1); moveX(-1); shadow();
            moveX(2); shadow();
            moveY(-1); moveX(-3); shadow();
            moveX(4); shadow();
            moveX(-2);
        } else {
            rect.top -= 1; shadow();
            rect.top += 2; shadow();
            rect.top -= 1; rect.left -= 1; shadow();
            rect.left += 2; shadow();
            rect.left -= 1;
        }
    }
    dx::DrawText(font, m_pSprite, text, len, &rect, DT_NOCLIP_ | DT_SINGLELINE_, color | 0xFF000000);
}

// 0x10067050: appends a line to chatlog.txt.
void CChat::WriteLog(int type, const char* text, const char* prefix) {
    __time32_t now = _time32(nullptr);
    if (!m_bLogEnabled) return;
    FILE* f = std::fopen(m_szLogPath, "a");
    if (!f) return;
    char ts[0x40];
    std::strftime(ts, sizeof(ts), "[%H:%M:%S]", _localtime32(&now));
    if (type == CHAT_TYPE_CHAT) std::fprintf(f, "%s <%s> %s\r\n", ts, prefix, text);
    else if (type == CHAT_TYPE_MESSAGE || type == CHAT_TYPE_SYSTEM) std::fprintf(f, "%s %s\r\n", ts, text);
    std::fclose(f);
}

// 0x10067120
void CChat::CreateScrollBar(void* dialog) {
    m_pDialog = dialog;
    if (!dialog) return;
    void* mem = samp::crt::New(dx::CDXUTScrollBar::kSize);
    m_pScrollBar = mem ? dx::CDXUTScrollBar::Construct(mem, dialog) : nullptr;
    dx::DialogAddControl(dialog, m_pScrollBar);
    m_pScrollBar->SetVisible(true);
    m_pScrollBar->SetEnabled(true);
    UpdateScrollBar();
}

// 0x100671C0: visible lines starting at the scroll position. The first line is at y = 10, the bottom at 110.
void CChat::RenderEntries() {
    dx::CDXUTScrollBar* sb = m_pScrollBar;
    char ts[0x40] = {};
    int y = 10, x = 45, bottom = 0x6E;
    if (sb->m_nPosition < 1) {
        sb->m_nPosition = 1;
        sb->Cap();
        sb->UpdateThumbRect();
    }
    int pos = m_pScrollBar->m_nPosition;
    if (pos < 1) pos = 1;
    if (!m_nPageSize) {
        m_nWindowBottom = bottom;
        return;
    }
    // The original walks a pointer to m_szPrefix of line pos, so index 0 is never shown.
    ChatEntry* e = reinterpret_cast<ChatEntry*>(reinterpret_cast<uint8_t*>(this) + 0x132 + pos * sizeof(ChatEntry));
    for (int line = 0;; ++line) {
        if (m_bTimestamps) {
            tm* t = _localtime32(&e->m_time);
            std::memset(ts, 0, sizeof(ts));
            if (t) std::strftime(ts, sizeof(ts), "[%H:%M:%S]", t);
        }
        int type = e->m_nType;
        if (type == CHAT_TYPE_CHAT) {
            if (m_bTimestamps && std::strlen(ts) && e->m_szPrefix[0]) {
                RenderText(ts, RECT{x, y, 0x226, bottom}, e->m_textColor);
                x = m_nTimestampWidth + 50;
            }
            if (std::strlen(e->m_szPrefix)) {
                RECT r{};
                dx::DrawText(m_pFonts->m_pFont, nullptr, e->m_szPrefix, -1, &r, DT_CALCRECT_, 0xFF000000);
                RenderText(e->m_szPrefix, RECT{x, y, 0x226, bottom}, e->m_prefixColor);
                x = (r.right - r.left) + x + 5;
            }
            RenderText(e->m_szText, RECT{x, y, 0x226, bottom}, e->m_textColor);
        } else if (type == CHAT_TYPE_MESSAGE || type == CHAT_TYPE_SYSTEM) {
            if (m_bTimestamps && std::strlen(ts)) {
                RenderText(ts, RECT{x, y, 0x226, bottom}, e->m_textColor);
                x = m_nTimestampWidth + 50;
            }
            RenderText(e->m_szText, RECT{x, y, 0x226, bottom}, e->m_textColor);
        }
        y = y + m_nFontHeight + 1;
        bottom = m_nFontHeight + y + 1;
        ++e;
        x = 45;
        if (line + 1 == m_nPageSize) break;
    }
    m_nWindowBottom = bottom;
}

// 0x10067460: adds a new message at the end of the history. A long chat message (> 72 characters) wraps to a second
// line at its last space (if that is no more than 12 characters before the limit).
// The shift copies 100 entries starting at [1], so it also takes the 0xFC bytes after the array (same as in the original).
void CChat::AddEntry(int type, const char* text, const char* prefix, uint32_t textColor, uint32_t prefixColor) {
    uint8_t* self = reinterpret_cast<uint8_t*>(this);
    auto shift = [&] { std::memmove(self + 0x132, self + 0x22E, 0x189C * 4); };
    ChatEntry& last = m_entries[MAX_CHAT_MESSAGES - 1];
    shift();
    if (prefix && std::strlen(prefix) > 0x18) return;
    last.m_nType = type;
    last.m_textColor = textColor;
    last.m_prefixColor = prefixColor;
    last.m_time = _time32(nullptr);
    if (!prefix) {
        last.m_szPrefix[0] = 0;
    } else {
        std::strcpy(last.m_szPrefix, prefix);
        std::strcat(last.m_szPrefix, ":");
    }
    WriteLog(type, text, prefix);
    if (last.m_nType == CHAT_TYPE_CHAT && std::strlen(text) > 0x48) {
        size_t count = 0x48;
        char c = text[0x48];
        while (c != ' ' && count != 0) {
            c = text[count - 1];
            --count;
        }
        const char* rest;
        if (static_cast<int>(0x48 - count) > 12) {
            std::strncpy(last.m_szText, text, 0x48);
            last.m_szText[0x48] = 0;
            rest = text + 0x48;
        } else {
            std::strncpy(last.m_szText, text, count);
            last.m_szText[count] = 0;
            rest = text + count + 1;
        }
        shift();
        last.m_prefixColor = prefixColor;
        last.m_nType = type;
        last.m_textColor = textColor;
        last.m_szPrefix[0] = 0;
        std::strcpy(last.m_szText, rest);   // the second line's time isn't updated (same as in the original)
        m_bRedraw = 1;
        return;
    }
    std::strncpy(last.m_szText, text, 0x90);
    last.m_szText[0x90] = 0;
    m_bRedraw = 1;
}

// 0x10067680: the scroll bar is visible when the history is scrolled up or the input is open.
void CChat::Draw() {
    if (!m_pScrollBar) return;
    if (m_nMode && (m_pScrollBar->m_nPosition != 100 - m_nPageSize || samp::pInput()->m_bEnabled))
        m_pScrollBar->SetVisible(true);
    else
        m_pScrollBar->SetVisible(false);
    if (!m_nMode) return;
    if (m_bRenderToSurface && m_bTextureReady) {
        dx::ComCall<long, 0x20>(m_pSprite2, 0x10u);                                   // Begin(D3DXSPRITE_ALPHABLEND)
        dx::ComCall<long, 0x24>(m_pSprite2, m_pTexture, nullptr, nullptr, nullptr, 0xFFFFFFFFu); // Draw
        dx::ComCall<long, 0x2C>(m_pSprite2);                                          // End
        return;
    }
    dx::ComCall<long, 0x20>(m_pSprite, 0x10u);
    RenderEntries();
    dx::ComCall<long, 0x2C>(m_pSprite);
}

// 0x10067750: redraws the chat texture after changes or scrolling.
void CChat::RenderToSurface() {
    if (!m_bRenderToSurface || !m_pDevice || !m_pRenderToSurface || !m_pTexture || !m_pSurface || !m_pFonts->m_pFont)
        return;
    if (samp::pGame()->Unk_100A0210()) {
        m_bTextureReady = 0;
        m_bRedraw = 1;
        return;
    }
    if (!m_nMode) return;
    if (!m_bRedraw && m_nLastScrollPos == m_pScrollBar->m_nPosition) return;
    dx::ComCall<long, 0x14>(m_pRenderToSurface, m_pSurface, nullptr);            // BeginScene
    dx::ComCall<long, 0xAC>(m_pDevice, 0u, nullptr, 3u, 0u, 0.0f, 0u);          // Clear(target | zbuffer)
    dx::ComCall<long, 0x20>(m_pSprite, 0x10u);
    dx::ComCall<long, 0xE4>(m_pDevice, 0x14u, 0xEu);                             // SetRenderState
    RenderEntries();
    dx::ComCall<long, 0x2C>(m_pSprite);
    dx::ComCall<long, 0x18>(m_pRenderToSurface, 0u);                             // EndScene
    m_bRedraw = 0;
    m_bTextureReady = 1;
    m_dwLastRender = GetTickCount();
    m_nLastScrollPos = m_pScrollBar->m_nPosition;
}

// 0x100678A0: RPC Chat: control characters in the text become spaces (right in the caller's buffer).
void CChat::AddChatMessage(const char* prefix, uint32_t color, const char* text) {
    char* p = const_cast<char*>(text);
    ReplaceControlChars(p);
    AddEntry(CHAT_TYPE_CHAT, p, prefix, m_textColor, color);
}

// 0x100679F0 — RPC ClientMessage (RGBA → ARGB).
void CChat::AddMessage(uint32_t color, const char* text) {
    char* p = const_cast<char*>(text);
    if (std::strlen(p) >= 0x91) return;
    game::orig::Unk_100B5870(p, 0xFF);
    FilterInvalidChars(p);
    AddEntry(CHAT_TYPE_MESSAGE, p, nullptr, (color >> 8) | 0xFF000000, 0);
}

// 0x10067A50: 1024×512 texture (2048×1024 on screens wider than 1024) to render the chat into. If that fails, or
// "directmode" is set in sa-mp.cfg, the chat is drawn directly.
void CChat::OnResetDevice() {
    m_bRenderToSurface = 1;
    if (m_pSurface) { dx::Release(m_pSurface); m_pSurface = nullptr; }
    if (m_pTexture) { dx::Release(m_pTexture); m_pTexture = nullptr; }
    if (m_pRenderToSurface) { dx::Release(m_pRenderToSurface); m_pRenderToSurface = nullptr; }
    dx::ComCall<long, 0x20>(m_pDevice, 0u, m_displayMode);                       // GetDisplayMode
    if (samp::pConfig()->GetIntValue("directmode")) {
        AddInfoMessage("ChatWindow: Using direct drawing mode.");
        UpdateFontMetrics();
        m_bRenderToSurface = 0;
        return;
    }
    long hr = m_displayMode[0] <= 0x400
        ? dx::CreateTexture(m_pDevice, 0x400, 0x200, 1, 1, 0x15, 0, &m_pTexture)
        : dx::CreateTexture(m_pDevice, 0x800, 0x400, 1, 1, 0x15, 0, &m_pTexture);
    if (hr < 0) {
        AddInfoMessage("ChatWindow: Can't create a render surface texture. Will use direct drawing.");
        m_bRenderToSurface = 0;
        return;
    }
    dx::ComCall<long, 0x48>(m_pTexture, 0u, &m_pSurface);                        // GetSurfaceLevel
    uint32_t desc[8];                                                           // D3DSURFACE_DESC
    dx::ComCall<long, 0x30>(m_pSurface, desc);                                   // GetDesc
    if (dx::CreateRenderToSurface(m_pDevice, desc[6], desc[7], desc[0], 1, 0x50, &m_pRenderToSurface) < 0) {
        AddInfoMessage("ChatWindow: Can't create a render to surface. Will use direct drawing.");
        UpdateFontMetrics();
        m_bRenderToSurface = 0;
        return;
    }
    UpdateFontMetrics();
    m_bTextureReady = 0;
    m_bRedraw = 1;
}

// 0x10067970 / 0x100678F0: formatted system messages.
namespace {
void __cdecl AddInfoMessageImpl(CChat* chat, const char* fmt, ...) {
    char buf[0x200] = {};
    va_list va;
    va_start(va, fmt);
    std::vsprintf(buf, fmt, va);
    va_end(va);
    ReplaceControlChars(buf);
    chat->AddEntry(CHAT_TYPE_SYSTEM, buf, nullptr, chat->m_infoColor, 0);
}
void __cdecl AddDebugMessageImpl(CChat* chat, const char* fmt, ...) {
    char buf[0x200] = {};
    va_list va;
    va_start(va, fmt);
    std::vsprintf(buf, fmt, va);
    va_end(va);
    ReplaceControlChars(buf);
    chat->AddEntry(CHAT_TYPE_MESSAGE, buf, nullptr, chat->m_debugColor, 0);
}
}

void InjectChatHooks() {
    RH_METHOD("CDXUTScrollBar::SetTrackPos",   0x10066960, &dx::CDXUTScrollBar::SetTrackPos);
    RH_METHOD("CChat::CChat",                  0x10067C00, &CChat::Construct);
    RH_METHOD("CChat::UpdateFontMetrics",      0x100669A0, &CChat::UpdateFontMetrics);
    RH_METHOD("CChat::OnLostDevice",           0x10066A20, &CChat::OnLostDevice);
    RH_METHOD("CChat::UpdateScrollBar",        0x10066A80, &CChat::UpdateScrollBar);
    RH_METHOD("CChat::SetPageSize",            0x10066B20, &CChat::SetPageSize);
    RH_METHOD("CChat::PageUp",                 0x10066B50, &CChat::PageUp);
    RH_METHOD("CChat::PageDown",               0x10066BB0, &CChat::PageDown);
    RH_METHOD("CChat::ScrollToBottom",         0x10066C10, &CChat::ScrollToBottom);
    RH_METHOD("CChat::FilterInvalidChars",     0x10066CA0, &CChat::FilterInvalidChars);
    RH_METHOD("CChat::RenderText",             0x10066CF0, &CChat::RenderText);
    RH_METHOD("CChat::WriteLog",               0x10067050, &CChat::WriteLog);
    RH_METHOD("CChat::CreateScrollBar",        0x10067120, &CChat::CreateScrollBar);
    RH_METHOD("CChat::RenderEntries",          0x100671C0, &CChat::RenderEntries);
    RH_METHOD("CChat::AddEntry",               0x10067460, &CChat::AddEntry);
    RH_METHOD("CChat::Draw",                   0x10067680, &CChat::Draw);
    RH_METHOD("CChat::RenderToSurface",        0x10067750, &CChat::RenderToSurface);
    RH_METHOD("CChat::AddChatMessage",         0x100678A0, &CChat::AddChatMessage);
    RH_METHOD("CChat::AddMessage",             0x100679F0, &CChat::AddMessage);
    RH_METHOD("CChat::OnResetDevice",          0x10067A50, &CChat::OnResetDevice);
    RH_FN("CChat::AddInfoMessage",             0x10067970, &AddInfoMessageImpl);
    RH_FN("CChat::AddDebugMessage",            0x100678F0, &AddDebugMessageImpl);
}
