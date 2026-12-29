#pragma once
#include "../core/Base.h"

namespace dxut {
struct CDXUTDialog;
struct CDXUTListBox;
struct CDXUTEditBox;
}

enum eDialogStyle : int {
    DIALOG_STYLE_MSGBOX = 0, DIALOG_STYLE_INPUT = 1, DIALOG_STYLE_LIST = 2,
    DIALOG_STYLE_PASSWORD = 3, DIALOG_STYLE_TABLIST = 4, DIALOG_STYLE_TABLIST_HEADERS = 5,
};

// CDialog: ShowPlayerDialog dialogs. Singleton samp::pDialog() (0x1026E898), ctor 0x1006ED30, size 0x299.
#pragma pack(push, 1)
class CDialog {
public:
    void*    m_pDevice;               // +0x000 [v]
    int      m_x, m_y;                // +0x004 [v]
    int      m_width, m_height;       // +0x00C [v] 600×300 in the ctor
    int      m_buttonWidth;           // +0x014 [v] 100
    int      m_buttonHeight;          // +0x018 [v] 30
    dxut::CDXUTDialog*  m_pDXUTDialog; // +0x01C [v]
    dxut::CDXUTListBox* m_pListBox;    // +0x020 [v]
    dxut::CDXUTEditBox* m_pEditBox;    // +0x024 [v] with IME support
    int      m_bIsActive;             // +0x028 [v]
    int      m_nStyle;                // +0x02C [v] eDialogStyle
    int      m_nID;                   // +0x030 [v]
    char*    m_pText;                 // +0x034 [v] crt::Calloc
    SIZE     m_textSize;              // +0x038 [v]
    char     m_szCaption[0x41];       // +0x040 [v]
    int      m_bServerside;           // +0x081 [v] reply to the server (RPC 62)
    int      m_nColumns;              // +0x085 [v] tablist columns
    char     m_columnHeaders[4][0x81];// +0x089 [v]
    int      m_columnWidths[3];       // +0x28D [v]

    CDialog* Construct(void* device) { return samp::Thiscall<CDialog*>(0x1006ED30, this, device); }
    void     UpdateRects();                                              // 0x1006EDB0
    void     GetRect(RECT* r);                                           // 0x1006EF60
    int      GetTextWidth(const char* text);                             // 0x1006EF90
    int      GetFontHeight();                                            // 0x1006F050
    void     Hide();                                                     // 0x1006F110
    void Draw() { samp::Thiscall<void>(0x1006F140, this); }
    int MsgProc(UINT msg, WPARAM wp, LPARAM lp) { return samp::Thiscall<int>(0x1006ED80, this, msg, wp, lp); }
    bool Unk_1006EDA0() { return samp::Thiscall<bool>(0x1006EDA0, this); }
    void Create(dxut::CDXUTDialog* dxutDialog) { samp::Thiscall<void>(0x1006F2D0, this, dxutDialog); }
    int      FillList(const char* text, SIZE* size);                     // 0x1006F4A0
    int      FillTabList(const char* text, SIZE* size, bool headers);   // 0x1006F5A0
    // (id < 0 closes it)
    void Show(int id, int style, const char* caption, const char* text, const char* button1, const char* button2, int serverside) {
        samp::Thiscall<void>(0x1006F8C0, this, id, style, caption, text, button1, button2, serverside);
    }
    void     Close(uint8_t response);                                    // 0x1006FF40

    // Implementations of the methods above that are called through their original addresses.
    CDialog* ConstructImpl(void* device);
    int MsgProcImpl(UINT msg, WPARAM wp, LPARAM lp);
    bool Unk_1006EDA0Impl();
    void DrawImpl();
    void CreateImpl(dxut::CDXUTDialog* dxutDialog);
    void ShowImpl(int id, int style, const char* caption, const char* text, const char* button1, const char* button2, int serverside);
};
#pragma pack(pop)
VALIDATE_OFFSET(CDialog, m_bIsActive, 0x28);
VALIDATE_OFFSET(CDialog, m_szCaption, 0x40);
VALIDATE_OFFSET(CDialog, m_bServerside, 0x81);
VALIDATE_OFFSET(CDialog, m_columnHeaders, 0x89);
VALIDATE_OFFSET(CDialog, m_columnWidths, 0x28D);
VALIDATE_SIZE(CDialog, 0x299);

// 0x1006F070 / 0x1006F0D0: split the dialog text (stdcall, ret 0xC; CDialog methods that don't use this in the original).
const char* __stdcall DialogNextColumn(const char* src, char* out, int max);   // up to '\t' or '\n'
const char* __stdcall DialogNextLine(const char* src, char* out, int max);     // up to '\n'
