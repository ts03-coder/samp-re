// DXUTgui: CDXUTEditBox, the text input. The game actually uses its subclass CDXUTIMEEditBox (chat input, input dialogs).
// SA-MP changes: ANSI text up to 128 characters, password mode, a caret that doesn't blink and stays visible without focus.
// Not rebuilt because nothing calls them: ClearText 0x10084E40, GetTextCopy 0x100887C0, ParseFloatArray 0x10088E70.
#include <algorithm>
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "DXUT.h"

namespace {
constexpr size_t kMaxText = 0x80;
bool& HideCaret() { return samp::Var<bool>(0x10141554); }   // s_bHideCaret: only ever cleared
bool KeyDown(int key) { return GetKeyState(key) < 0; }
} // namespace

dxut::CDXUTEditBox* dxut::CDXUTEditBox::Construct(CDXUTDialog* dialog) {
    CDXUTControl::Construct(nullptr);
    vptr = samp::VA(0x100EB570);
    m_Buffer.CUniBuffer::Construct(1);
    m_Type = CONTROL_EDITBOX;
    m_pDialog = dialog;
    m_nBorder = 5;
    m_nSpacing = 4;
    m_bCaretOn = true;
    m_dfBlink = GetCaretBlinkTime() * static_cast<double>(0.001f);
    m_dfLastBlink = DXUTTimerAbsoluteTime(DXUTGetGlobalTimer());
    HideCaret() = false;
    m_nFirstVisible = 0;
    m_nSelStart = 0;
    m_nCaret = 0;
    m_bMouseDrag = false;
    m_bPassword = false;
    m_TextColor = 0xFF101010;
    m_SelTextColor = 0xFFFFFFFF;
    m_SelBkColor = 0xFF28325C;
    m_CaretColor = 0xFF000000;
    m_bInsertMode = true;
    return this;
}

void dxut::CDXUTEditBox::Destruct() {
    vptr = samp::VA(0x100EB570);
    m_Buffer.CUniBuffer::Destruct();
    CDXUTControl::Destruct();
}

void* dxut::CDXUTEditBox::ScalarDelete(unsigned flags) {
    CDXUTEditBox::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

int dxut::CDXUTEditBox::CanHaveFocus() { return m_bVisible && m_bEnabled; }

void dxut::CDXUTEditBox::SetTextColor(uint32_t color) { m_TextColor = color; }

void dxut::CDXUTEditBox::ResetCaretBlink() {
    m_bCaretOn = true;
    m_dfLastBlink = DXUTTimerAbsoluteTime(DXUTGetGlobalTimer());
}

void dxut::CDXUTEditBox::OnFocusIn() {
    m_bHasFocus = true;
    ResetCaretBlink();
}

void dxut::CDXUTEditBox::UpdateRects() {
    CDXUTControl::UpdateRects();
    m_rcText = m_rcBoundingBox;
    InflateRect(&m_rcText, -m_nBorder, -m_nBorder);

    // The center and the eight border pieces: corners and sides.
    const RECT &box = m_rcBoundingBox, &text = m_rcText;
    m_rcRender[0] = text;
    SetRect(&m_rcRender[1], box.left, box.top, text.left, text.top);
    SetRect(&m_rcRender[2], text.left, box.top, text.right, text.top);
    SetRect(&m_rcRender[3], text.right, box.top, box.right, text.top);
    SetRect(&m_rcRender[4], box.left, text.top, text.left, text.bottom);
    SetRect(&m_rcRender[5], text.right, text.top, box.right, text.bottom);
    SetRect(&m_rcRender[6], box.left, text.bottom, text.left, box.bottom);
    SetRect(&m_rcRender[7], text.left, text.bottom, text.right, box.bottom);
    SetRect(&m_rcRender[8], text.right, text.bottom, box.right, box.bottom);
    InflateRect(&m_rcText, -m_nSpacing, -m_nSpacing);
}

// ---- text and caret ----

void dxut::CDXUTEditBox::PlaceCaret(int cp) {
    m_nCaret = cp;
    int firstX, caretX, trailX;
    m_Buffer.CUniBuffer::CPtoX(m_nFirstVisible, FALSE, &firstX);
    m_Buffer.CUniBuffer::CPtoX(cp, FALSE, &caretX);
    if (cp == m_Buffer.Length()) trailX = caretX;
    else m_Buffer.CUniBuffer::CPtoX(cp, TRUE, &trailX);

    if (caretX < firstX) {
        m_nFirstVisible = cp;
        return;
    }
    const int width = m_rcText.right - m_rcText.left;
    if (trailX <= firstX + width) return;
    const int left = trailX - width;   // scroll until the character at the caret fits on the right
    int first, trail, x;
    m_Buffer.CUniBuffer::XtoCP(left, &first, &trail);
    m_Buffer.CUniBuffer::CPtoX(first, FALSE, &x);
    m_nFirstVisible = x < left ? first + 1 : first;
}

void dxut::CDXUTEditBox::SetTextImpl(const char* text, bool selected) {
    m_Buffer.CUniBuffer::SetTextAnsi(text);
    m_nFirstVisible = 0;
    PlaceCaret(m_Buffer.Length());
    m_nSelStart = selected ? 0 : m_nCaret;
}

char* dxut::CDXUTEditBox::GetTextImpl() { return WideToAnsi(m_Buffer.m_pwszBuffer); }

void dxut::CDXUTEditBox::DeleteSelectionText() {
    const int first = (std::min)(m_nCaret, m_nSelStart), last = (std::max)(m_nCaret, m_nSelStart);
    PlaceCaret(first);
    m_nSelStart = m_nCaret;
    for (int i = first; i < last; ++i) m_Buffer.CUniBuffer::RemoveChar(first);
}

void dxut::CDXUTEditBox::CopyToClipboard() {
    if (m_nCaret == m_nSelStart || !OpenClipboard(nullptr)) return;
    EmptyClipboard();
    const HGLOBAL block = GlobalAlloc(GMEM_MOVEABLE, static_cast<size_t>(m_Buffer.Length() + 1) * sizeof(wchar_t));
    if (block) {
        if (auto* out = static_cast<wchar_t*>(GlobalLock(block))) {
            const int first = (std::min)(m_nCaret, m_nSelStart), count = (std::max)(m_nCaret, m_nSelStart) - first;
            if (count > 0) std::memcpy(out, m_Buffer.m_pwszBuffer + first, static_cast<size_t>(count) * sizeof(wchar_t));
            out[count] = 0;
            GlobalUnlock(block);
        }
        SetClipboardData(CF_UNICODETEXT, block);
    }
    CloseClipboard();
    if (block) GlobalFree(block);   // DXUT bug: the clipboard already owns this block
}

void dxut::CDXUTEditBox::PasteFromClipboard() {
    DeleteSelectionText();
    if (!OpenClipboard(nullptr)) return;
    if (const HANDLE block = GetClipboardData(CF_UNICODETEXT)) {
        if (const auto* text = static_cast<const wchar_t*>(GlobalLock(block))) {
            if (m_Buffer.CUniBuffer::InsertString(m_nCaret, text, -1)) PlaceCaret(m_nCaret + lstrlenW(text));
            m_nSelStart = m_nCaret;
            GlobalUnlock(block);
        }
    }
    CloseClipboard();
}

// ---- input ----

bool dxut::CDXUTEditBox::HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM) {
    if (!m_bEnabled || !m_bVisible || msg != WM_KEYDOWN) return false;
    switch (wParam) {
    case VK_TAB:
        return false;   // the dialog handles moving the focus
    case VK_HOME:
        PlaceCaret(0);
        if (!KeyDown(VK_SHIFT)) m_nSelStart = m_nCaret;
        ResetCaretBlink();
        return true;
    case VK_END:
        PlaceCaret(m_Buffer.Length());
        if (!KeyDown(VK_SHIFT)) m_nSelStart = m_nCaret;
        ResetCaretBlink();
        return true;
    case VK_UP:
    case VK_DOWN:
        return true;
    case VK_LEFT:
        if (KeyDown(VK_CONTROL)) {
            m_Buffer.CUniBuffer::GetPriorItemPos(m_nCaret, &m_nCaret);
            PlaceCaret(m_nCaret);
        } else if (m_nCaret > 0) {
            PlaceCaret(m_nCaret - 1);
        }
        if (!KeyDown(VK_SHIFT)) m_nSelStart = m_nCaret;
        ResetCaretBlink();
        return true;
    case VK_RIGHT:
        if (KeyDown(VK_CONTROL)) {
            m_Buffer.CUniBuffer::GetNextItemPos(m_nCaret, &m_nCaret);
            PlaceCaret(m_nCaret);
        } else if (m_nCaret < m_Buffer.Length()) {
            PlaceCaret(m_nCaret + 1);
        }
        if (!KeyDown(VK_SHIFT)) m_nSelStart = m_nCaret;
        ResetCaretBlink();
        return true;
    case VK_INSERT:
        if (KeyDown(VK_CONTROL)) CopyToClipboard();
        else if (KeyDown(VK_SHIFT)) PasteFromClipboard();
        else m_bInsertMode = !m_bInsertMode;
        return false;
    case VK_DELETE:
        if (m_nCaret != m_nSelStart) {
            DeleteSelectionText();
            NotifyChange();
        } else if (m_Buffer.CUniBuffer::RemoveChar(m_nCaret)) {
            NotifyChange();
        }
        ResetCaretBlink();
        return true;
    default:
        return wParam != VK_ESCAPE;
    }
}

bool dxut::CDXUTEditBox::MsgProc(unsigned msg, WPARAM wParam, LPARAM) {
    if (!m_bEnabled || !m_bVisible) return false;
    if (msg == WM_KEYUP) {   // SA-MP change: Enter acts on release
        if (wParam != VK_RETURN) return false;
        m_pDialog->CDXUTDialog::SendEvent(EVENT_EDITBOX_STRING, true, this);
        return true;
    }
    if (msg != WM_CHAR) return false;

    const auto ch = static_cast<wchar_t>(wParam);
    switch (ch) {
    case 1:   // Ctrl+A
        if (m_nSelStart == m_nCaret) {
            m_nSelStart = 0;
            PlaceCaret(m_Buffer.Length());
        }
        return true;
    case 3:      // Ctrl+C
    case 0x18:   // Ctrl+X
        CopyToClipboard();
        if (ch == 0x18) {
            DeleteSelectionText();
            NotifyChange();
        }
        return true;
    case 0x16:   // Ctrl+V
        PasteFromClipboard();
        NotifyChange();
        return true;
    case VK_BACK:
        if (m_nCaret != m_nSelStart) {
            DeleteSelectionText();
            NotifyChange();
        } else if (m_nCaret > 0) {
            PlaceCaret(m_nCaret - 1);
            m_nSelStart = m_nCaret;
            m_Buffer.CUniBuffer::RemoveChar(m_nCaret);
            NotifyChange();
        }
        ResetCaretBlink();
        return true;
    default:
        break;
    }
    if (ch >= 1 && ch <= 0x1D) return true;   // all other control characters are ignored

    if (m_nCaret != m_nSelStart) DeleteSelectionText();
    if (std::strlen(GetText()) >= kMaxText) return true;
    bool changed;
    if (!m_bInsertMode && m_nCaret < m_Buffer.Length()) {
        if (ch > 0xFF) {
            *m_Buffer.CUniBuffer::At(m_nCaret) = ch;
            changed = true;
        } else {
            changed = m_Buffer.CUniBuffer::SetCharAnsi(m_nCaret, static_cast<char>(ch));
        }
    } else {
        changed = ch > 0xFF ? m_Buffer.CUniBuffer::InsertChar(m_nCaret, ch) : m_Buffer.CUniBuffer::InsertCharAnsi(m_nCaret, static_cast<char>(ch));
    }
    if (changed) {
        PlaceCaret(m_nCaret + 1);
        m_nSelStart = m_nCaret;
    }
    ResetCaretBlink();
    NotifyChange();
    return true;
}

bool dxut::CDXUTEditBox::HandleMouse(unsigned msg, POINT pt, WPARAM, LPARAM) {
    if (!m_bEnabled || !m_bVisible) return false;
    const auto place = [&] {   // put the caret at the character boundary closest to the mouse
        int firstX, cp, trail;
        m_Buffer.CUniBuffer::CPtoX(m_nFirstVisible, FALSE, &firstX);
        if (m_Buffer.CUniBuffer::XtoCP(pt.x - m_rcText.left + firstX, &cp, &trail) < 0) return false;
        PlaceCaret(trail && cp < m_Buffer.Length() ? cp + 1 : cp);
        return true;
    };
    switch (msg) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (!m_bHasFocus) m_pDialog->CDXUTDialog::RequestFocus(this);
        if (!VContainsPoint(pt)) return false;
        m_bMouseDrag = true;
        SetCapture(DXUTGetHWND());
        if (place()) {
            m_nSelStart = m_nCaret;
            ResetCaretBlink();
        }
        return true;
    case WM_LBUTTONUP:
        ReleaseCapture();
        m_bMouseDrag = false;
        return false;
    case WM_MOUSEMOVE:
        if (m_bMouseDrag) place();
        return false;
    }
    return false;
}

// ---- drawing ----

void dxut::CDXUTEditBox::Render(void*, float elapsed) {
    if (!m_bVisible) return;
    if (const CDXUTElement* element = m_Elements.m_pData[0]) {
        m_Buffer.m_pFontNode = m_pDialog->CDXUTDialog::GetFont(element->iFont);
        PlaceCaret(m_nCaret);   // the font may have changed
    }
    for (int i = 0; i < 9; ++i) {
        CDXUTElement* element = m_Elements.m_pData[i];
        element->TextureColor.DXUTBlendColor::Blend(STATE_NORMAL, elapsed, 0.7f);
        m_pDialog->CDXUTDialog::DrawSprite(element, &m_rcRender[i]);
    }

    int firstX, caretX, selectionX;
    m_Buffer.CUniBuffer::CPtoX(m_nFirstVisible, FALSE, &firstX);
    m_Buffer.CUniBuffer::CPtoX(m_nCaret, FALSE, &caretX);
    selectionX = caretX;
    if (m_nCaret != m_nSelStart) m_Buffer.CUniBuffer::CPtoX(m_nSelStart, FALSE, &selectionX);

    RECT selection{};
    if (m_nCaret != m_nSelStart) {
        SetRect(&selection, (std::min)(caretX, selectionX), m_rcText.top, (std::max)(caretX, selectionX), m_rcText.bottom);
        OffsetRect(&selection, m_rcText.left - firstX, 0);
        IntersectRect(&selection, &m_rcText, &selection);
        m_pDialog->CDXUTDialog::DrawRect(&selection, m_SelBkColor);
    }

    const auto draw = [&](int from, const RECT* rect, uint32_t color, int count) {
        CDXUTElement* element = m_Elements.m_pData[0];
        ToColor(color, element->FontColor.Current);
        const wchar_t* text = m_Buffer.m_pwszBuffer + from;
        m_pDialog->CDXUTDialog::DrawTextWide(m_bPassword ? PasswordMask(text) : text, element, rect, false, count);
    };
    draw(m_nFirstVisible, &m_rcText, m_TextColor, -1);
    if (m_nCaret != m_nSelStart) {   // the selection is drawn on top in a different color
        const int first = (std::max)(m_nFirstVisible, (std::min)(m_nCaret, m_nSelStart));
        draw(first, &selection, m_SelTextColor, (std::max)(m_nCaret, m_nSelStart) - first);
    }

    if (!m_bVisible || !m_bEnabled) return;
    const int x = m_rcText.left - firstX + caretX;
    RECT caret = {x - 1, m_rcText.top, x + 1, m_rcText.bottom};
    if (!m_bInsertMode) {   // overwrite mode: the caret is as wide as the character
        int trailX;
        m_Buffer.CUniBuffer::CPtoX(m_nCaret, TRUE, &trailX);
        caret.right = m_rcText.left - firstX + trailX;
    }
    m_pDialog->CDXUTDialog::DrawRect(&caret, m_CaretColor);
}

void InjectDxutEditBoxHooks() {
    RH_METHOD("CDXUTEditBox::CDXUTEditBox", 0x1008EB70, &dxut::CDXUTEditBox::Construct);
    RH_METHOD("CDXUTEditBox::~CDXUTEditBox", 0x1008ECA0, &dxut::CDXUTEditBox::Destruct);
    RH_METHOD("CDXUTEditBox::ScalarDelete", 0x10090D00, &dxut::CDXUTEditBox::ScalarDelete);
    RH_METHOD("CDXUTEditBox::Render", 0x1008ECF0, &dxut::CDXUTEditBox::Render);
    RH_METHOD("CDXUTEditBox::MsgProc", 0x10088C10, &dxut::CDXUTEditBox::MsgProc);
    RH_METHOD("CDXUTEditBox::HandleKeyboard", 0x100887E0, &dxut::CDXUTEditBox::HandleKeyboard);
    RH_METHOD("CDXUTEditBox::HandleMouse", 0x10088A50, &dxut::CDXUTEditBox::HandleMouse);
    RH_METHOD("CDXUTEditBox::CanHaveFocus", 0x1008EC70, &dxut::CDXUTEditBox::CanHaveFocus);
    RH_METHOD("CDXUTEditBox::OnFocusIn", 0x10088C00, &dxut::CDXUTEditBox::OnFocusIn);
    RH_METHOD("CDXUTEditBox::SetTextColor", 0x1008EC90, &dxut::CDXUTEditBox::SetTextColor);
    RH_METHOD("CDXUTEditBox::UpdateRects", 0x10084FA0, &dxut::CDXUTEditBox::UpdateRects);
    RH_METHOD("CDXUTEditBox::PlaceCaret", 0x10084D60, &dxut::CDXUTEditBox::PlaceCaret);
    RH_METHOD("CDXUTEditBox::SetText", 0x10084E70, &dxut::CDXUTEditBox::SetTextImpl);
    RH_METHOD("CDXUTEditBox::GetText", 0x10084F40, &dxut::CDXUTEditBox::GetTextImpl);
    RH_METHOD("CDXUTEditBox::DeleteSelectionText", 0x10084F50, &dxut::CDXUTEditBox::DeleteSelectionText);
    RH_METHOD("CDXUTEditBox::CopyToClipboard", 0x100850D0, &dxut::CDXUTEditBox::CopyToClipboard);
    RH_METHOD("CDXUTEditBox::PasteFromClipboard", 0x10085190, &dxut::CDXUTEditBox::PasteFromClipboard);
    RH_METHOD("CDXUTEditBox::ResetCaretBlink", 0x10085B60, &dxut::CDXUTEditBox::ResetCaretBlink);
}
