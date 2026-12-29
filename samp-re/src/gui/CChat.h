#pragma once
#include "../core/Base.h"
#include "CFonts.h"
#include <ctime>

namespace dxut {
struct CDXUTDialog;
}

// Minimal DXUT/D3DX wrappers that the chat needs.
namespace dx {
// Calls a COM interface method by its vtable offset (stdcall, this goes first).
template <typename R, size_t Off, typename... A> R ComCall(void* obj, A... a) {
    auto vt = *reinterpret_cast<void***>(obj);
    return reinterpret_cast<R(__stdcall*)(void*, A...)>(vt[Off / 4])(obj, a...);
}
// Calls a virtual method of a C++ class (thiscall).
template <typename R, size_t Off, typename... A> R VCall(void* obj, A... a) {
    auto vt = *reinterpret_cast<void***>(obj);
    return reinterpret_cast<R(__thiscall*)(void*, A...)>(vt[Off / 4])(obj, a...);
}
inline void Release(void* p) { ComCall<unsigned long, 0x08>(p); }

// ID3DXFont::DrawTextA (+0x38)
inline int DrawText(void* font, void* sprite, const char* text, int count, RECT* rect, uint32_t format, uint32_t color) {
    return ComCall<int, 0x38>(font, sprite, text, count, rect, format, color);
}
// D3DX9 (_25), called through samp.dll's import thunks.
inline long CreateSprite(void* device, void** out) { return samp::Stdcall<long>(0x100C6504, device, out); }
inline long CreateTexture(void* device, uint32_t w, uint32_t h, uint32_t mips, uint32_t usage, uint32_t fmt, uint32_t pool, void** out) {
    return samp::Stdcall<long>(0x100C64FE, device, w, h, mips, usage, fmt, pool, out);
}
// D3DXCreateFontA (0x100C650A)
inline long CreateD3DXFont(void* device, int height, uint32_t width, uint32_t weight, uint32_t mips, int italic, uint32_t charset,
                       uint32_t precision, uint32_t quality, uint32_t pitch, const char* face, void** out) {
    return samp::Stdcall<long>(0x100C650A, device, height, width, weight, mips, italic, charset, precision, quality, pitch, face, out);
}
inline long CreateRenderToSurface(void* device, uint32_t w, uint32_t h, uint32_t fmt, int depth, uint32_t depthFmt, void** out) {
    return samp::Stdcall<long>(0x100C64F8, device, w, h, fmt, depth, depthFmt, out);
}

#pragma pack(push, 1)
class CDXUTScrollBar {
public:
    static constexpr size_t kSize = 0xB2;
    PAD(_pad0, 8);
    int m_x, m_y, m_width, m_height;  // +0x08 [v]
    PAD(_pad18, 0x8E - 0x18);
    int m_nPosition;                  // +0x8E [v]
    int m_nPageSize;                  // +0x92 [v]

    static CDXUTScrollBar* Construct(void* mem, void* dialog) { return samp::Thiscall<CDXUTScrollBar*>(0x1008E5C0, mem, dialog); }
    void SetEnabled(bool v)  { VCall<void, 0x38>(this, v); }
    void SetVisible(bool v)  { VCall<void, 0x40>(this, v); }
    void UpdateRects()       { VCall<void, 0x4C>(this); }
    void Cap()               { samp::Thiscall<void>(0x10084CF0, this); }
    void UpdateThumbRect()   { samp::Thiscall<void>(0x10084C10, this); }
    void SetTrackRange(int start, int end) { samp::Thiscall<void>(0x10088540, this, start, end); }
    void Scroll(int delta)   { samp::Thiscall<void>(0x100880A0, this, delta); }
    void SetTrackPos(int pos);        // 0x10066960 (inlined into the chat module)
};
#pragma pack(pop)
VALIDATE_OFFSET(CDXUTScrollBar, m_nPosition, 0x8E);
inline void DialogAddControl(void* dialog, void* control) { samp::Thiscall<void>(0x1008BFB0, dialog, control); }
}

inline constexpr int MAX_CHAT_MESSAGES = 100;
enum eChatMessageType : int { CHAT_TYPE_NONE = 0, CHAT_TYPE_CHAT = 2, CHAT_TYPE_MESSAGE = 4, CHAT_TYPE_SYSTEM = 8 };

#pragma pack(push, 1)
struct ChatEntry {
    long     m_time;            // +0x00 [v] __time32_t
    char     m_szPrefix[0x1C];  // +0x04 [v] "nick:"
    char     m_szText[0xD0];    // +0x20 [v] up to 144 characters
    int      m_nType;           // +0xF0 [v] eChatMessageType
    uint32_t m_textColor;       // +0xF4 [v]
    uint32_t m_prefixColor;     // +0xF8 [v]
};

// CChat: the chat window. Singleton: samp::pChat() (0x1026E8C8). ctor 0x10067C00, size 0x63EA.
class CChat {
public:
    int        m_nPageSize;          // +0x0000 [v] lines on screen (10..100)
    PAD(_pad4, 4);
    int        m_nMode;              // +0x0008 [v] 0 hidden, 2 with a shadow
    uint8_t    m_bTimestamps;        // +0x000C [v]
    int        m_bLogEnabled;        // +0x000D [v]
    char       m_szLogPath[0x105];   // +0x0011 [v] chatlog.txt
    dxut::CDXUTDialog* m_pDialog;    // +0x0116 [v]
    void*      m_pUnk11A;            // +0x011A
    dx::CDXUTScrollBar* m_pScrollBar;// +0x011E [v]
    uint32_t   m_textColor;          // +0x0122 [v] 0xFFFFFFFF
    uint32_t   m_debugColor;         // +0x0126 [v] 0xFF88AA62
    uint32_t   m_infoColor;          // +0x012A [v] 0xFFA9C4E4
    int        m_nWindowBottom;      // +0x012E [v]
    ChatEntry  m_entries[MAX_CHAT_MESSAGES]; // +0x0132 [v] the newest message is [99]
    CFonts*    m_pFonts;             // +0x63A2 [v]
    void*      m_pSprite;            // +0x63A6 [v] ID3DXSprite (text)
    void*      m_pSprite2;           // +0x63AA [v] ID3DXSprite (finished texture)
    void*      m_pDevice;            // +0x63AE [v] IDirect3DDevice9
    int        m_bRenderToSurface;   // +0x63B2 [v]
    void*      m_pRenderToSurface;   // +0x63B6 [v] ID3DXRenderToSurface
    void*      m_pTexture;           // +0x63BA [v] IDirect3DTexture9
    void*      m_pSurface;           // +0x63BE [v] IDirect3DSurface9
    uint32_t   m_displayMode[4];     // +0x63C2 [v] D3DDISPLAYMODE: Width, Height, RefreshRate, Format
    uint32_t   m_dwLastRender;       // +0x63D2 [v]
    int        m_bTextureReady;      // +0x63D6 [v]
    int        m_bRedraw;            // +0x63DA [v]
    int        m_nLastScrollPos;     // +0x63DE [v]
    int        m_nFontHeight;        // +0x63E2 [v]
    int        m_nTimestampWidth;    // +0x63E6 [v]

    CChat* Construct(void* device, CFonts* fonts, const char* logPath) {
        return samp::Thiscall<CChat*>(0x10067C00, this, device, fonts, logPath);
    }
    void   UpdateFontMetrics();                                          // 0x100669A0
    void   OnLostDevice();                                               // 0x10066A20
    void   UpdateScrollBar();                                            // 0x10066A80
    void SetPageSize(int lines) { samp::Thiscall<void>(0x10066B20, this, lines); }
    void ToggleMode() { samp::Thiscall<void>(0x10060B50, this); }
    void Scroll(int lines) { samp::Thiscall<void>(0x10066C40, this, lines); }
    void   PageUp();                                                     // 0x10066B50
    void   PageDown();                                                   // 0x10066BB0
    void   ScrollToBottom();                                             // 0x10066C10
    void   FilterInvalidChars(char* text);                               // 0x10066CA0
    void   RenderText(const char* text, RECT rect, uint32_t color);      // 0x10066CF0
    void   WriteLog(int type, const char* text, const char* prefix);     // 0x10067050
    void CreateScrollBar(dxut::CDXUTDialog* dialog) { samp::Thiscall<void>(0x10067120, this, dialog); }
    void   RenderEntries();                                              // 0x100671C0
    void   AddEntry(int type, const char* text, const char* prefix, uint32_t textColor, uint32_t prefixColor); // 0x10067460
    void Draw() { samp::Thiscall<void>(0x10067680, this); }
    void   RenderToSurface();                                            // 0x10067750
    // (changes text in place)
    void AddChatMessage(const char* prefix, uint32_t color, const char* text) {
        samp::Thiscall<void>(0x100678A0, this, prefix, color, text);
    }
    void AddMessage(uint32_t color, const char* text) { samp::Thiscall<void>(0x100679F0, this, color, text); }   // (changes text in place)
    void   OnResetDevice();                                              // 0x10067A50

    // 0x10067970 / 0x100678F0: __cdecl(CChat*, fmt, ...), so they are free functions.
    template <typename... Args> void AddInfoMessage(const char* fmt, Args... args)  { samp::Cdecl<void>(0x10067970, this, fmt, args...); }
    template <typename... Args> void AddDebugMessage(const char* fmt, Args... args) { samp::Cdecl<void>(0x100678F0, this, fmt, args...); }

    // Implementations of the methods above that are called through their original addresses.
    void ToggleModeImpl();
    void SetPageSizeImpl(int lines);
    void ScrollImpl(int lines);
    void CreateScrollBarImpl(dxut::CDXUTDialog* dialog);
    void DrawImpl();
    void AddChatMessageImpl(const char* prefix, uint32_t color, const char* text);
    void AddMessageImpl(uint32_t color, const char* text);
    CChat* ConstructImpl(void* device, CFonts* fonts, const char* logPath);
};
#pragma pack(pop)
VALIDATE_SIZE(ChatEntry, 0xFC);
VALIDATE_OFFSET(CChat, m_szLogPath, 0x11);
VALIDATE_OFFSET(CChat, m_pScrollBar, 0x11E);
VALIDATE_OFFSET(CChat, m_entries, 0x132);
VALIDATE_OFFSET(CChat, m_pFonts, 0x63A2);
VALIDATE_OFFSET(CChat, m_displayMode, 0x63C2);
VALIDATE_OFFSET(CChat, m_nTimestampWidth, 0x63E6);
VALIDATE_SIZE(CChat, 0x63EA);
