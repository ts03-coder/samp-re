// CDialog: ShowPlayerDialog dialogs: message, input, password, list, table (with or without headers).
#include "CDialog.h"
#include "CChat.h"
#include "CInput.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../core/CConfig.h"
#include "../net/CNetGame.h"
#include "../raknet/BitStream.h"
#include "../raknet/RakClient.h"
#include "../game/CGame.h"
#include <cstring>

using raknet::BitStream;

namespace {
int g_rpcDialogResponse = 62;   // 0x100EA2C8

inline void StripColorCodes(char* t) { samp::Cdecl<void>(0x100B5830, t); }
inline HWND GameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }
inline int& I(void* obj, size_t off) { return *reinterpret_cast<int*>(static_cast<uint8_t*>(obj) + off); }
inline uint8_t& B(void* obj, size_t off) { return *(static_cast<uint8_t*>(obj) + off); }

// the original's CDXUTControl / CDXUTDialog / CDXUTListBox / CDXUTButton
namespace ctl {
inline void SetEnabled(void* c, bool v) { dx::VCall<void, 0x38>(c, v); }
inline void SetVisible(void* c, bool v) { dx::VCall<void, 0x40>(c, v); }
inline bool GetVisible(void* c)         { return dx::VCall<bool, 0x44>(c); }
inline void UpdateRects(void* c)        { dx::VCall<void, 0x4C>(c); }
inline void SetTextColor(void* c, uint32_t v) { dx::VCall<void, 0x48>(c, v); }
inline void OnInit(void* c)             { dx::VCall<void, 0x04>(c); }   // [~]
inline void SetPos(void* c, int x, int y) { I(c, 8) = x; I(c, 0xC) = y; }
}
namespace dlg {
inline void* GetControl(void* d, int id, int index) { return samp::Thiscall<void*>(0x10086B60, d, id, index); }
inline uint8_t* GetFont(void* d, int index) { return samp::Thiscall<uint8_t*>(0x100869B0, d, index); }
inline void RequestFocus(void* d, void* c) { samp::Thiscall<void>(0x10084320, d, c); }
inline void OnRender(void* d, float elapsed) { samp::Thiscall<void>(0x100901D0, d, elapsed); }
inline long AddButton(void* d, int id, const char* text, int x, int y, int w, int h, int hotkey, int isDefault, void** out) {
    return samp::Thiscall<long>(0x10090600, d, id, text, x, y, w, h, hotkey, isDefault, out);
}
inline long AddEditBox(void* d, int id, const char* text, int x, int y, int w, int h, int isDefault, void** out) {
    return samp::Thiscall<long>(0x100909A0, d, id, text, x, y, w, h, isDefault, out);
}
}
namespace lb {
inline void* Construct(void* mem, void* dialog) { return samp::Thiscall<void*>(0x1008E680, mem, dialog); }
inline void RemoveAllItems(void* l) { samp::Thiscall<void>(0x1008C0E0, l); }
inline void AddItem(void* l, const char* text, void* data, uint32_t color) { samp::Thiscall<void>(0x1008A0E0, l, text, data, color); }
inline void SetItemColumn(void* l, int row, int column, const char* text) { samp::Thiscall<void>(0x100886F0, l, row, column, text); }
inline int  GetSelectedIndex(void* l, int prev) { return samp::Thiscall<int>(0x10088760, l, prev); }
inline char* GetItem(void* l, int index) { return samp::Thiscall<char*>(0x1008A2B0, l, index); }   // DXUTListBoxItem*, starts with the text
inline void SelectItem(void* l, int index) { samp::Thiscall<void>(0x1008A2E0, l, index); }
inline int& Columns(void* l) { return I(l, 0x4D); }
inline int& ColumnWidth(void* l, int i) { return I(l, 0x51 + i * 4); }
}
inline void ButtonSetText(void* b, const char* t) { samp::Thiscall<void>(0x10087430, b, t); }
inline void BlendColorInit(void* c, uint32_t def, uint32_t disabled, uint32_t hidden) { samp::Thiscall<void>(0x10085D00, c, def, disabled, hidden); }
inline void* Element0Texture(void* control) { return **reinterpret_cast<uint8_t***>(static_cast<uint8_t*>(control) + 0x20) + 0x1C; }

// the original's CFonts (0x1026E8E4)
void* Fonts() { return samp::Var<void*>(samp::addr::pFonts); }
SIZE* MeasureText(SIZE* out, const char* text, uint32_t format) { return samp::Thiscall<SIZE*>(0x1006AB40, Fonts(), out, text, format); }
SIZE* MeasureCaption(SIZE* out, const char* text, uint32_t format) { return samp::Thiscall<SIZE*>(0x1006AA90, Fonts(), out, text, format); }
void FontsDrawText(void* sprite, const char* text, RECT rect, uint32_t format, uint32_t color, int shadow) {
    samp::Thiscall<void>(0x1006AD70, Fonts(), sprite, text, rect, format, color, shadow);
}
}

// 0x1006F070: next column (leading tabs are skipped). nullptr means the end of the line.
const char* __stdcall DialogNextColumn(const char* src, char* out, int max) {
    while (*src == '\t') ++src;
    int n = 0;
    while (*src && n < max && *src != '\n' && *src != '\t') out[n++] = *src++;
    out[n] = 0;
    if (!*src || *src == '\n') return nullptr;
    return src;
}

// 0x1006F0D0: next line. nullptr means the end of the text.
const char* __stdcall DialogNextLine(const char* src, char* out, int max) {
    int n = 0;
    while (*src && n < max && *src != '\n') out[n++] = *src++;
    out[n] = 0;
    return *src ? src : nullptr;
}

// 0x1006ED30
CDialog* CDialog::Construct(void* device) {
    m_pDevice = device;
    m_pDXUTDialog = nullptr;
    m_bIsActive = 0;
    m_pText = nullptr;
    m_nID = 0;
    m_nStyle = 0;
    m_width = 600;
    m_height = 300;
    m_buttonWidth = 100;
    m_buttonHeight = 30;
    std::memset(m_columnHeaders, 0, sizeof(m_columnHeaders));
    return this;
}

// 0x1006EDB0: centered in the window; buttons at the bottom (one or two), the edit box above them.
void CDialog::UpdateRects() {
    if (m_width < m_buttonWidth * 2 + 30) m_width = m_buttonWidth * 2 + 30;
    I(m_pDXUTDialog, 0x11E) = m_width;
    I(m_pDXUTDialog, 0x122) = m_height;
    RECT r;
    GetClientRect(GameWindow(), &r);
    m_x = r.right / 2 - m_width / 2;
    m_y = r.bottom / 2 - m_height / 2;
    I(m_pDXUTDialog, 0x116) = m_x;
    I(m_pDXUTDialog, 0x11A) = m_y;
    int bodyH = m_height - I(m_pDXUTDialog, 0x126);   // no title
    if (ctl::GetVisible(dlg::GetControl(m_pDXUTDialog, 0x15, 0))) {
        void* b1 = dlg::GetControl(m_pDXUTDialog, 0x14, 0);
        ctl::SetPos(b1, m_width / 2 - m_buttonWidth - 10, bodyH - m_buttonHeight - 5);
        ctl::UpdateRects(b1);
        void* b2 = dlg::GetControl(m_pDXUTDialog, 0x15, 0);
        ctl::SetPos(b2, m_width / 2 + 10, bodyH - m_buttonHeight - 5);
        ctl::UpdateRects(b2);
    } else {
        void* b1 = dlg::GetControl(m_pDXUTDialog, 0x14, 0);
        ctl::SetPos(b1, m_width / 2 - m_buttonWidth / 2, bodyH - m_buttonHeight - 5);
        ctl::UpdateRects(b1);
    }
    int h = static_cast<int>(static_cast<double>(I(dlg::GetFont(m_pDXUTDialog, 0), 0x108)) * -1.5f);
    I(m_pEditBox, 0x14) = 14 - h;
    I(m_pEditBox, 0x10) = m_width - 10;
    ctl::UpdateRects(m_pEditBox);
    int v = static_cast<int>(static_cast<double>(I(dlg::GetFont(m_pDXUTDialog, 0), 0x108)) * 1.5f);
    ctl::SetPos(m_pEditBox, 5, bodyH - v - m_buttonHeight - 0x18);
    ctl::UpdateRects(m_pEditBox);
}

// 0x1006EF60
void CDialog::GetRect(RECT* r) {
    r->left = m_x;
    r->right = m_width + m_x;
    r->top = m_y;
    r->bottom = m_height + m_y;
}

// 0x1006EF90: line width without color codes. The original's buffer is 0x7C bytes and can overflow;
// ours is bigger so that long lines don't corrupt the stack.
int CDialog::GetTextWidth(const char* text) {
    void* font = *reinterpret_cast<void**>(dlg::GetFont(m_pDXUTDialog, 1) + 0x104);
    RECT r{};
    if (!text || !std::strlen(text) || !font) return -1;
    char buf[0x104];
    std::strcpy(buf, text);
    StripColorCodes(buf);
    dx::DrawText(font, nullptr, buf, -1, &r, 0x540, 0xFFFFFFFF);   // DT_CALCRECT | DT_NOCLIP | DT_EXPANDTABS
    return r.right - r.left;
}

// 0x1006F050
int CDialog::GetFontHeight() { return I(dlg::GetFont(m_pDXUTDialog, 1), 0x108); }

// 0x1006F110
void CDialog::Hide() {
    samp::pGame()->Unk_1009FFE0(0, 0);
    B(m_pDXUTDialog, 0x13) = 0;
    m_bIsActive = 0;
}

// 0x1006F140: message text (or table headers) on top of the DXUT dialog.
void CDialog::Draw() {
    if (!m_bIsActive || samp::pInput()->m_bEnabled || *reinterpret_cast<int*>(samp::pScoreboard())) return;
    samp::pGame()->Unk_1009FFE0(2, 0);
    if (!m_pDXUTDialog) return;
    dlg::OnRender(m_pDXUTDialog, 10.0f);
    RECT r;
    GetRect(&r);
    if (m_pText && (m_nStyle == DIALOG_STYLE_INPUT || m_nStyle == DIALOG_STYLE_MSGBOX || m_nStyle == DIALOG_STYLE_PASSWORD)) {
        RECT t{r.left + 20, r.top + I(m_pDXUTDialog, 0x126) + 5, r.right, r.bottom};
        FontsDrawText(nullptr, m_pText, t, 0x140, 0xFFA9C4E4, 1);
        return;
    }
    if (m_nStyle != DIALOG_STYLE_TABLIST_HEADERS) return;
    int y = r.top + I(m_pDXUTDialog, 0x126) + 3;
    int x = r.left + 16;
    for (int i = 0; i < m_nColumns; ++i) {
        FontsDrawText(nullptr, m_columnHeaders[i], RECT{x, y, r.right, r.bottom}, 0x120, 0xFFA9C4E4, 1);
        x += m_columnWidths[i];
    }
}

// 0x1006F2D0: list, buttons BUTTON1/BUTTON2 (ids 20, 21) and the edit box (id 19).
void CDialog::Create(void* dxutDialog) {
    m_pDXUTDialog = dxutDialog;
    if (!dxutDialog) return;
    void* mem = samp::crt::New(0x158);
    m_pListBox = mem ? lb::Construct(mem, m_pDXUTDialog) : nullptr;
    dx::DialogAddControl(m_pDXUTDialog, m_pListBox);
    ctl::SetPos(m_pListBox, 10, 10);
    ctl::UpdateRects(m_pListBox);
    I(m_pListBox, 0x14) = m_height - 100;
    I(m_pListBox, 0x10) = m_width;
    ctl::UpdateRects(m_pListBox);
    ctl::OnInit(m_pListBox);
    BlendColorInit(Element0Texture(m_pListBox), 0xC8FFFFFF, 0xC8808080, 0);
    lb::Columns(m_pListBox) = 0;
    ctl::SetEnabled(m_pListBox, false);
    ctl::SetVisible(m_pListBox, false);
    dlg::AddButton(m_pDXUTDialog, 0x14, "BUTTON1", 10, 5, m_buttonWidth, m_buttonHeight, 0, 0, nullptr);
    dlg::AddButton(m_pDXUTDialog, 0x15, "BUTTON2", 110, 5, m_buttonWidth, m_buttonHeight, 0, 0, nullptr);
    dlg::AddEditBox(m_pDXUTDialog, 0x13, "", 10, 0xAF, 0x23A, 0x28, 1, &m_pEditBox);
    if (samp::pConfig()->GetIntValue("ime")) {
        samp::Cdecl<void>(0x100857B0, 1);   // CDXUTIMEEditBox::EnableImeSystem
        samp::Cdecl<void>(0x100852D0);
    }
    BlendColorInit(Element0Texture(m_pEditBox), 0xF0050505, 0xC8808080, 0);
    ctl::SetTextColor(m_pEditBox, 0xFFFFFFFF);
    I(m_pEditBox, 0x133) = static_cast<int>(0xFF969696);
    I(m_pEditBox, 0x12F) = static_cast<int>(0xFFB92228);
    I(m_pEditBox, 0x12B) = static_cast<int>(0xFF0A0A0F);
    ctl::SetEnabled(m_pEditBox, false);
    ctl::SetVisible(m_pEditBox, false);
}

// 0x1006F4A0: DIALOG_STYLE_LIST: lines become list items; size = width of the longest one + 20, total height.
int CDialog::FillList(const char* text, SIZE* size) {
    lb::RemoveAllItems(m_pListBox);
    lb::Columns(m_pListBox) = 0;
    int index = 0, maxW = 0, totalH = 0;
    while (text && *text) {
        char buf[0x101] = {};   // 0x100 in the original (+1 for the null when a line has 256 characters)
        text = DialogNextLine(text, buf, 0x100);
        if (std::strlen(buf)) {
            int w = GetTextWidth(buf);
            if (maxW < w) maxW = w;
            totalH += GetFontHeight();
            lb::AddItem(m_pListBox, buf, reinterpret_cast<void*>(static_cast<intptr_t>(index)), 0xFFFFFFFF);
            ++index;
        }
        if (!text) break;
        if (*text == '\n') ++text;
    }
    if (size) {
        size->cx = maxW + 20;
        size->cy = totalH;
    }
    return 1;
}

// 0x1006F5A0: TABLIST/TABLIST_HEADERS: columns separated by '\t' (up to 4). The first line sets the number of columns
// and, with headers, is the header row itself. Columns 2..3 go to SetItemColumn.
int CDialog::FillTabList(const char* text, SIZE* size, bool headers) {
    lb::RemoveAllItems(m_pListBox);
    lb::Columns(m_pListBox) = 0;
    int row = 0, totalH = 0;
    int widths[5] = {};   // 4 in the original (index m_nColumns goes past the array)
    char buf[0x101] = {};
    const char* p = text;
    if (!headers) DialogNextLine(text, buf, 0x100);
    else p = DialogNextLine(text, buf, 0x100);
    if (!std::strlen(buf)) return -1;
    int col = 0;
    const char* q = buf;
    char* dst = m_columnHeaders[0];
    do {
        if (col > 3) break;
        char tmp[0x81] = {};
        q = DialogNextColumn(q, tmp, 0x80);
        std::memset(dst, 0, 0x81);
        if (headers) {
            std::strncpy(dst, tmp, 0x80);
            int w = GetTextWidth(tmp);
            if (widths[col] < w) widths[col] = w;
        }
        ++col;
        dst += 0x81;
    } while (q);
    m_nColumns = col;
    lb::Columns(m_pListBox) = col - 1;
    while (p && *p) {
        std::memset(buf, 0, 0x100);
        p = DialogNextLine(p, buf, 0x100);
        bool added = false;
        if (std::strlen(buf)) {
            int c = 0;
            q = buf;
            do {
                if (m_nColumns < c) break;
                char tmp[0x81] = {};
                q = DialogNextColumn(q, tmp, 0x80);
                int w = GetTextWidth(tmp);
                if (widths[c] < w) widths[c] = w;
                if (c == 0) {
                    lb::AddItem(m_pListBox, tmp, reinterpret_cast<void*>(static_cast<intptr_t>(row)), 0xFFFFFFFF);
                    added = true;
                    totalH += GetFontHeight();
                } else {
                    lb::SetItemColumn(m_pListBox, row, c - 1, tmp);
                }
                ++c;
            } while (q);
            if (added) ++row;
        }
        if (!p) break;
        if (*p == '\n') ++p;
    }
    for (int i = 0; i < 3; ++i) {
        lb::ColumnWidth(m_pListBox, i) = widths[i] + 20;
        m_columnWidths[i] = widths[i] + 20;
    }
    if (size) {
        size->cx = widths[2] + widths[1] + widths[0] + 0x50 + widths[3];
        size->cy = totalH;
    }
    return 1;
}

namespace {
// The table is at least 400 wide: the missing width is split between columns 2..n.
void StretchColumns(CDialog* d, int textW) {
    int n = lb::Columns(d->m_pListBox);
    if (n <= 0) return;
    int extra = (360 - textW) / n;
    for (int i = 0; i != lb::Columns(d->m_pListBox); ++i) {
        int w = lb::ColumnWidth(d->m_pListBox, i);
        d->m_columnWidths[i] += extra;
        lb::ColumnWidth(d->m_pListBox, i) = w + extra;
    }
}
int ClampListHeight(int h) { return h < 200 ? 200 : (h > 400 ? 400 : h); }
}

// 0x1006F8C0: RPC ShowDialog. id < 0 closes the open dialog.
void CDialog::Show(int id, int style, const char* caption, const char* text,
                   const char* button1, const char* button2, int serverside) {
    if (id < 0) {
        if (m_bIsActive) Hide();
        return;
    }
    if (samp::pInput() && samp::pInput()->m_bEnabled) samp::pInput()->Close();
    m_nID = id;
    m_nStyle = style;
    m_bServerside = serverside;
    std::memset(m_szCaption, 0, sizeof(m_szCaption));
    std::strncpy(m_szCaption, caption, 0x40);
    if (m_pText) samp::crt::Free(m_pText);
    m_pText = static_cast<char*>(samp::crt::Calloc(1, std::strlen(text) + 0x40));
    std::strcpy(m_pText, text);
    SIZE s;
    m_textSize = *MeasureText(&s, m_pText, 0x40);
    if (std::strlen(caption)) {   // without a title, the title and height of the previous dialog stay
        SIZE cs;
        MeasureCaption(&cs, "Y", 0);
        std::strcpy(reinterpret_cast<char*>(m_pDXUTDialog) + 0x16, caption);
        B(m_pDXUTDialog, 0x14) = 1;
        I(m_pDXUTDialog, 0x126) = cs.cy + 4;
    }
    SIZE list{0, 0};
    int capH = I(m_pDXUTDialog, 0x126);
    switch (m_nStyle) {
    case DIALOG_STYLE_MSGBOX:
        m_width = m_textSize.cx + 40;
        m_height = I(m_pDXUTDialog, 0x126) + m_textSize.cy + m_buttonHeight + 25;
        ctl::SetVisible(m_pEditBox, false);
        ctl::SetEnabled(m_pEditBox, false);
        ctl::SetVisible(m_pListBox, false);
        ctl::SetEnabled(m_pListBox, false);
        break;
    case DIALOG_STYLE_INPUT:
    case DIALOG_STYLE_PASSWORD: {
        m_width = m_textSize.cx + 40;
        int h = static_cast<int>(static_cast<double>(I(dlg::GetFont(m_pDXUTDialog, 1), 0x108)) * 1.6f + 14.0f);
        m_height = h + m_textSize.cy + m_buttonHeight + capH + 25;
        ctl::SetVisible(m_pEditBox, true);
        ctl::SetEnabled(m_pEditBox, true);
        uint8_t password = m_nStyle == DIALOG_STYLE_PASSWORD;
        B(m_pEditBox, 0x126) = password;
        B(m_pEditBox, 0x5F) = password;
        samp::Thiscall<void>(0x10084E70, m_pEditBox, "", false);   // SetText
        ctl::SetVisible(m_pListBox, false);
        ctl::SetEnabled(m_pListBox, false);
        break;
    }
    case DIALOG_STYLE_LIST: {
        FillList(m_pText, &list);
        m_width = list.cx + 40;
        if (m_width < 400) m_width = 400;
        if (m_width > 800) m_width = 800;
        if (m_width < m_buttonWidth * 2 + 30) m_width = m_buttonWidth * 2 + 30;
        int h = ClampListHeight(list.cy + I(m_pListBox, 0x133) * 2);
        m_height = I(m_pDXUTDialog, 0x126) + m_buttonHeight + h + 15;
        ctl::SetPos(m_pListBox, 5, 5);
        ctl::UpdateRects(m_pListBox);
        I(m_pListBox, 0x10) = m_width - 10;
        I(m_pListBox, 0x14) = h;
        ctl::UpdateRects(m_pListBox);
        ctl::SetVisible(m_pEditBox, false);
        ctl::SetEnabled(m_pEditBox, false);
        ctl::SetVisible(m_pListBox, true);
        ctl::SetEnabled(m_pListBox, true);
        ctl::UpdateRects(m_pListBox);
        break;
    }
    case DIALOG_STYLE_TABLIST:
    case DIALOG_STYLE_TABLIST_HEADERS: {
        bool headers = m_nStyle == DIALOG_STYLE_TABLIST_HEADERS;
        FillTabList(m_pText, &list, headers);
        m_width = list.cx + 40;
        if (m_width < 400) {
            m_width = 400;
            StretchColumns(this, list.cx);
        }
        if (m_width < m_buttonWidth * 2 + 30) m_width = m_buttonWidth * 2 + 30;
        int h = ClampListHeight(list.cy + I(m_pListBox, 0x133) * 2);
        int top = 5;
        if (headers) {
            SIZE hs;
            MeasureText(&hs, "Y", 0);
            m_height = I(m_pDXUTDialog, 0x126) + m_buttonHeight + hs.cy + h + 15;
            top = hs.cy + 5;
        } else {
            m_height = I(m_pDXUTDialog, 0x126) + m_buttonHeight + h + 15;
        }
        I(m_pListBox, 0xC) = top;
        I(m_pListBox, 8) = 5;
        ctl::UpdateRects(m_pListBox);
        I(m_pListBox, 0x14) = h;
        I(m_pListBox, 0x10) = m_width - 10;
        ctl::UpdateRects(m_pListBox);
        ctl::SetVisible(m_pEditBox, false);
        ctl::SetEnabled(m_pEditBox, false);
        ctl::SetVisible(m_pListBox, true);
        ctl::SetEnabled(m_pListBox, true);
        ctl::UpdateRects(m_pListBox);
        break;
    }
    default:
        break;
    }
    bool twoButtons = std::strlen(button2) != 0;
    ButtonSetText(dlg::GetControl(m_pDXUTDialog, 0x14, 0), button1);
    ButtonSetText(dlg::GetControl(m_pDXUTDialog, 0x15, 0), twoButtons ? button2 : "");
    ctl::SetVisible(dlg::GetControl(m_pDXUTDialog, 0x15, 0), twoButtons);
    B(m_pDXUTDialog, 0x13) = 1;
    if (m_nStyle == DIALOG_STYLE_INPUT || m_nStyle == DIALOG_STYLE_PASSWORD) dlg::RequestFocus(m_pDXUTDialog, m_pEditBox);
    if (m_nStyle == DIALOG_STYLE_LIST || m_nStyle == DIALOG_STYLE_TABLIST || m_nStyle == DIALOG_STYLE_TABLIST_HEADERS) {
        dlg::RequestFocus(m_pDXUTDialog, m_pListBox);
        lb::SelectItem(m_pListBox, 0);
    }
    UpdateRects();
    m_bIsActive = 1;
}

// 0x1006FF40: reply to the server (RPC 62): id, button, list item, text. The length is a signed byte, so
// a string of exactly 128 characters gives -128 (same as in the original).
void CDialog::Close(uint8_t response) {
    if (!m_bIsActive) return;
    uint16_t id = static_cast<uint16_t>(m_nID);
    char buf[0x81] = {};
    int8_t len = 0;
    int listItem = -1;
    if (m_nStyle == DIALOG_STYLE_LIST || m_nStyle == DIALOG_STYLE_TABLIST || m_nStyle == DIALOG_STYLE_TABLIST_HEADERS) {
        listItem = lb::GetSelectedIndex(m_pListBox, -1);
        if (char* item = lb::GetItem(m_pListBox, lb::GetSelectedIndex(m_pListBox, -1))) std::strncpy(buf, item, 0x80);
        StripColorCodes(buf);
        len = static_cast<int8_t>(std::strlen(buf));
    } else if (m_nStyle == DIALOG_STYLE_INPUT || m_nStyle == DIALOG_STYLE_PASSWORD) {
        std::strncpy(buf, samp::Thiscall<const char*>(0x10084F40, m_pEditBox), 0x80);   // GetText
        len = static_cast<int8_t>(std::strlen(buf));
    }
    if (m_bServerside) {
        BitStream bs;
        bs.Write(id);
        bs.Write(response);
        uint16_t item = static_cast<uint16_t>(listItem);
        bs.Write(item);
        bs.Write(len);
        if (len) bs.Write(buf, len);
        samp::pNetGame()->m_pRakClient->RPC(&g_rpcDialogResponse, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
    }
    Hide();
}

void InjectDialogHooks() {
    RH_METHOD("CDialog::CDialog",        0x1006ED30, &CDialog::Construct);
    RH_METHOD("CDialog::UpdateRects",    0x1006EDB0, &CDialog::UpdateRects);
    RH_METHOD("CDialog::GetRect",        0x1006EF60, &CDialog::GetRect);
    RH_METHOD("CDialog::GetTextWidth",   0x1006EF90, &CDialog::GetTextWidth);
    RH_METHOD("CDialog::GetFontHeight",  0x1006F050, &CDialog::GetFontHeight);
    RH_METHOD("CDialog::Hide",           0x1006F110, &CDialog::Hide);
    RH_METHOD("CDialog::Draw",           0x1006F140, &CDialog::Draw);
    RH_METHOD("CDialog::Create",         0x1006F2D0, &CDialog::Create);
    RH_METHOD("CDialog::FillList",       0x1006F4A0, &CDialog::FillList);
    RH_METHOD("CDialog::FillTabList",    0x1006F5A0, &CDialog::FillTabList);
    RH_METHOD("CDialog::Show",           0x1006F8C0, &CDialog::Show);
    RH_METHOD("CDialog::Close",          0x1006FF40, &CDialog::Close);
    RH_FN("DialogNextColumn",            0x1006F070, &DialogNextColumn);
    RH_FN("DialogNextLine",              0x1006F0D0, &DialogNextLine);
}
