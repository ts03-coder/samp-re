// DXUTgui: CDXUTIMEEditBox, a text input with IME support. This is the class behind the chat input and dialogs.
// Not rebuilt because nothing calls them: PumpMessage 0x10085AB0, SetTextFloatArray 0x1008A9F0.
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "Ime.h"

using namespace dxut::ime;

namespace {
constexpr uint8_t kAttrTargetConverted = 1, kAttrTargetNotConverted = 3;   // ATTR_*
constexpr DWORD kNotifyCloseCandidate = 0x11, kNotifyCompositionStr = 0x15, kCompositionCancel = 4;   // NI_*, CPS_CANCEL

struct CandidateList {   // CANDIDATELIST
    DWORD size, style, count, selection, pageStart, pageSize, offset[1];
};
int Width(const RECT& r) { return r.right - r.left; }
int Height(const RECT& r) { return r.bottom - r.top; }
void SendGameKey(UINT msg, WPARAM key) { SendMessageA(GameWindow(), msg, key, 0); }
void SendKeys(int key, int count) {
    for (int i = 0; i < count; ++i) dxut::CDXUTIMEEditBox::SendKey(static_cast<uint8_t>(key));
}
} // namespace

dxut::CDXUTIMEEditBox* dxut::CDXUTIMEEditBox::ConstructImpl(CDXUTDialog* dialog) {
    CDXUTEditBox::Construct(nullptr);
    vptr = samp::VA(0x100EB5C0);
    CDXUTIMEEditBox::Initialize();
    m_pDialog = dialog;
    m_Type = CONTROL_IMEEDITBOX;
    Enabled() = false;
    m_ReadingColor = 0xF0FFFFFF;
    m_ReadingWinColor = 0xF0000000;
    m_ReadingSelColor = 0xFFFF0000;
    m_ReadingSelBkColor = 0xF0505050;
    m_CandidateColor = 0xFFC8C8C8;
    m_CandidateWinColor = 0xF0000000;
    m_CandidateSelColor = 0xFFFFFFFF;
    m_CandidateSelBkColor = 0xF09E9E9E;
    m_CompColor = 0xFFC8C8FF;
    m_CompWinColor = 0xF0000000;
    m_CompCaretColor = 0xFFFFFFFF;
    m_CompTargetColor = 0xFFFFFFFF;
    m_CompTargetBkColor = 0xFF969696;
    m_CompTargetNonColor = 0xFFFFFF00;
    m_CompTargetNonBkColor = 0xFF969696;
    m_IndicatorImeColor = 0xFFC8C8FF;
    m_IndicatorEngColor = 0xFFFFFFFF;
    m_IndicatorBkColor = 0xFFFFFFFF;
    m_nIndicatorWidth = 0;
    return this;
}

void dxut::CDXUTIMEEditBox::Destruct() {
    vptr = samp::VA(0x100EB5C0);
    CDXUTEditBox::Destruct();
}

void* dxut::CDXUTIMEEditBox::ScalarDelete(unsigned flags) {
    CDXUTIMEEditBox::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

void dxut::CDXUTIMEEditBox::OnFocusIn() {
    CDXUTEditBox::OnFocusIn();
    if (!Enabled()) return;
    Imm().AssociateContext(GameWindow(), DefaultContext());
    CheckToggleState();
    if (const HANDLE context = Imm().GetContext(GameWindow())) {
        if (!Enabled()) ImeState() = IME_OFF;
        Imm().ReleaseContext(GameWindow(), context);
        CheckToggleState();
    }
}

void dxut::CDXUTIMEEditBox::OnFocusOut() {
    m_bHasFocus = false;
    if (!Enabled()) return;
    FinalizeString(false);
    Imm().AssociateContext(GameWindow(), nullptr);
}

// With the IME on, some room is left to the right of the text for the language indicator.
void dxut::CDXUTIMEEditBox::UpdateRects() {
    if (!Enabled()) {
        CDXUTEditBox::UpdateRects();
        return;
    }
    const int width = m_width;
    m_width = width - m_nBorder * 2 - m_nIndicatorWidth;
    CDXUTEditBox::UpdateRects();
    m_width = width;
    SetRect(&m_rcIndicator, m_rcBoundingBox.right, m_rcBoundingBox.top, m_x + m_width, m_rcBoundingBox.bottom);
    m_rcBoundingBox.right = m_rcBoundingBox.left + m_width;
}

// ---- composition string ----

// Korean input is already shown in the field: erase it with key presses, or go back to its start to overwrite it.
void dxut::CDXUTIMEEditBox::TruncateCompString(bool useBackSpace, int newLength) {
    if (!InsertOnType()) return;
    const int length = CompString().Length();
    for (int i = 0; i < length - CompCaret(); ++i) SendGameKey(WM_KEYDOWN, VK_RIGHT);
    SendGameKey(WM_KEYUP, VK_RIGHT);

    if (useBackSpace || m_bInsertMode) newLength = 0;
    if (newLength < length) {
        for (int i = length - newLength; i > 0; --i) {
            SendGameKey(WM_KEYDOWN, VK_BACK);
            SendMessageW(GameWindow(), WM_CHAR, VK_BACK, 0);
        }
        SendGameKey(WM_KEYUP, VK_BACK);
    } else {
        newLength = length;
    }
    for (int i = 0; i < newLength; ++i) SendGameKey(WM_KEYDOWN, VK_LEFT);
    SendGameKey(WM_KEYUP, VK_LEFT);
}

void dxut::CDXUTIMEEditBox::SendCompString() {
    for (int i = 0; i < CompString().Length(); ++i)
        VCall<bool, 0x10>(this, static_cast<unsigned>(WM_CHAR), static_cast<WPARAM>(*CompString().CUniBuffer::At(i)), static_cast<LPARAM>(0));
}

void dxut::CDXUTIMEEditBox::FinalizeString(bool send) {
    const HANDLE context = Imm().GetContext(GameWindow());
    if (!context) return;
    if (Finalizing()) {   // ImmNotifyIME calls us again
        Imm().ReleaseContext(GameWindow(), context);
        return;
    }
    Finalizing() = true;
    if (!InsertOnType() && send) {
        const int last = CompString().Length() - 1;
        if (Language() == kTaiwan && *CompString().CUniBuffer::At(last) == 0x3000) *CompString().CUniBuffer::At(last) = 0;   // trailing wide space
        SendCompString();
    }
    ResetCompositionString();
    Imm().NotifyIME(context, kNotifyCompositionStr, kCompositionCancel, 0);
    Imm().NotifyIME(context, kNotifyCloseCandidate, 0, 0);
    Imm().ReleaseContext(GameWindow(), context);
    Finalizing() = false;
}

// ---- input ----

bool dxut::CDXUTIMEEditBox::HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam) {
    if (!m_bEnabled || !m_bVisible) return false;
    if (msg != WM_LBUTTONDOWN && msg != WM_LBUTTONDBLCLK) return CDXUTEditBox::HandleMouse(msg, pt, wParam, lParam);
    const DXUTFontNode* font = m_pDialog->CDXUTDialog::GetFont(m_Elements.m_pData[9]->iFont);
    ImeCandList& list = CandList();

    // Click on the composition string: move the IME caret with arrow keys.
    int compWidth;
    CompString().CUniBuffer::CPtoX(CompString().Length(), FALSE, &compWidth);
    const POINT comp = CompPoint();
    if (comp.x <= pt.x && comp.y <= pt.y && comp.x + compWidth > pt.x && comp.y + font->nHeight > pt.y) {
        int cp, trail;
        CompString().CUniBuffer::XtoCP(pt.x - comp.x, &cp, &trail);
        int target = cp;
        if (trail && target < CompString().Length()) ++target;
        const HANDLE context = Imm().GetContext(GameWindow());
        if (!context) return true;
        Imm().NotifyIME(context, kNotifyCloseCandidate, 0, 0);
        Imm().ReleaseContext(GameWindow(), context);
        const unsigned language = PrimaryLanguage();
        if (language == LANG_JAPANESE && FirstTargetConv() != -1) {   // Japanese moves by clause
            const auto clauseOf = [](int position) {
                int clause = 0;
                while (static_cast<int>(CompClauses()[clause + 1]) <= position) ++clause;
                return clause;
            };
            const int clicked = clauseOf(cp), current = clauseOf(FirstTargetConv());
            SendKeys(clicked > current ? VK_RIGHT : VK_LEFT, std::abs(clicked - current));
        } else if (language == LANG_JAPANESE || language == LANG_CHINESE) {
            const int caret = CompCaret();
            SendKeys(target > caret ? VK_RIGHT : VK_LEFT, std::abs(target - caret));
        }
        return true;
    }

    // Click on a candidate: press its number key.
    if (list.bShowWindow && PtInRect(&list.rcCandidate, pt)) {
        if (VerticalCand()) {
            const int row = (pt.y - list.rcCandidate.top) / font->nHeight;
            if (row >= static_cast<int>(list.dwCount)) return true;
            if (PrimaryLanguage() == LANG_CHINESE || PrimaryLanguage() == LANG_KOREAN) {
                SendKey(static_cast<uint8_t>('1' + row));
            } else if (PrimaryLanguage() == LANG_JAPANESE) {
                const int selected = static_cast<int>(list.dwSelection);
                SendKeys(row > selected ? VK_DOWN : VK_UP, std::abs(row - selected));
                SendKey(VK_RIGHT);
                SendKey(VK_LEFT);
            }
            return true;
        }
        int cp, trail;
        list.HoriCand.CUniBuffer::XtoCP(pt.x - list.rcCandidate.left, &cp, &trail);
        int clicked = static_cast<int>(list.dwCount) - 1, start = 0;
        for (unsigned i = 0; i < list.dwCount; ++i) {
            if (cp < start) {
                clicked = static_cast<int>(i) - 1;
                break;
            }
            start += lstrlenW(list.awszCandidate[i]) + 1;
        }
        if (PrimaryLanguage() == LANG_CHINESE || PrimaryLanguage() == LANG_KOREAN) SendKey(static_cast<uint8_t>('1' + clicked));
        return true;
    }
    return CDXUTEditBox::HandleMouse(msg, pt, wParam, lParam);
}

bool dxut::CDXUTIMEEditBox::MsgProc(unsigned msg, WPARAM wParam, LPARAM lParam) {
    if (!m_bEnabled || !m_bVisible) return false;
    if (!Enabled()) return CDXUTEditBox::MsgProc(msg, wParam, lParam);

    // The IME sometimes swallows the release of Alt, Ctrl or Shift, so send it ourselves.
    const auto releaseLost = [&](LPARAM saved, int key) {
        if (saved & 0x80000000 || wParam == static_cast<WPARAM>(key) || GetAsyncKeyState(key) & 0x8000) return false;
        PostMessageW(GetFocus(), WM_KEYUP, static_cast<WPARAM>(key), (saved & 0x01FF0000) | 0xC0000001);
        return true;
    };
    switch (msg) {
    case WM_KEYUP:
    case WM_SYSKEYUP:
        if (!releaseLost(AltParam(), VK_MENU) && !releaseLost(ControlParam(), VK_CONTROL)) releaseLost(ShiftParam(), VK_SHIFT);
        [[fallthrough]];
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        if (wParam == VK_SHIFT) ShiftParam() = lParam;
        else if (wParam == VK_CONTROL) ControlParam() = lParam;
        else if (wParam == VK_MENU) AltParam() = lParam;
        break;
    case WM_IME_COMPOSITION:
        OnImeComposition(lParam);
        return true;
    case WM_IME_ENDCOMPOSITION:
        TruncateCompString(true, 0);
        ResetCompositionString();
        HideCaret() = false;
        ShowReading() = false;
        LastTick() = GetTickCount();
        return false;
    case WM_IME_NOTIFY:
        switch (wParam) {
        case IMN_CHANGECANDIDATE:
        case IMN_OPENCANDIDATE:
            OnImeOpenCandidate();
            return true;
        case IMN_CLOSECANDIDATE:
            CandList().bShowWindow = false;
            LastTick() = GetTickCount();
            if (!ShowReading()) {
                CandList().dwCount = 0;
                std::memset(CandList().awszCandidate, 0, sizeof CandList().awszCandidate);
            }
            return true;
        case IMN_SETCONVERSIONMODE:
        case IMN_SETOPENSTATUS:
            CheckToggleState();
            return false;
        case IMN_PRIVATE:
            if (!CandList().bShowWindow) GetPrivateReadingString();
            switch (GetImeId(0)) {   // reading string message: don't show the IME's own window
            case 0x04010804:
            case 0x04020404:
            case 0x04020804:
            case 0x04030404:
            case 0x04040404:
                return lParam == 1 || lParam == 2;
            case 0x05000404:
            case 0x05010404:
            case 0x05020404:
            case 0x05030804:
            case 0x06000404:
                return lParam == 0x10 || lParam == 0x11 || lParam == 0x1A || lParam == 0x1B || lParam == 0x1C;
            }
            return false;
        }
        return true;
    }
    return CDXUTEditBox::MsgProc(msg, wParam, lParam);
}

void dxut::CDXUTIMEEditBox::OnImeOpenCandidate() {
    ImeCandList& list = CandList();
    list.bShowWindow = true;
    LastTick() = GetTickCount();
    const HANDLE context = Imm().GetContext(GameWindow());
    if (!context) return;
    ShowReading() = false;
    const DWORD bytes = Imm().GetCandidateList(context, 0, nullptr, 0);
    if (!bytes) return;   // the context is not released, same as in the original
    auto* source = static_cast<CandidateList*>(HeapAlloc(GetProcessHeap(), 0, bytes));
    Imm().GetCandidateList(context, 0, source, bytes);
    if (!source) return;

    list.dwSelection = source->selection;
    list.dwCount = source->count;
    list.dwPageSize = (std::min)(source->pageSize, 10ul);
    const DWORD first = PrimaryLanguage() == LANG_JAPANESE ? source->selection / list.dwPageSize * list.dwPageSize : source->pageStart;
    if (Language() == kChina && !GetImeId(0)) list.dwSelection = static_cast<uint32_t>(-1);
    else list.dwSelection -= first;

    // Lines look like "1 text" (vertical list) or "1text " (single line).
    std::memset(list.awszCandidate, 0, sizeof list.awszCandidate);
    for (DWORD i = first, row = 0; i < source->count && row < list.dwPageSize; ++i, ++row) {
        wchar_t* out = list.awszCandidate[row];
        *out++ = static_cast<wchar_t>(L'0' + (row + 1) % 10);
        if (VerticalCand()) *out++ = L' ';
        for (auto* text = reinterpret_cast<const wchar_t*>(reinterpret_cast<const uint8_t*>(source) + source->offset[i]); *text; ++text) *out++ = *text;
        if (!VerticalCand()) *out++ = L' ';
        *out = 0;
    }
    list.dwCount = (std::min)(source->count - source->pageStart, source->pageSize);
    HeapFree(GetProcessHeap(), 0, source);
    Imm().ReleaseContext(GameWindow(), context);
    if (PrimaryLanguage() == LANG_KOREAN || (Language() == kTaiwan && !GetImeId(0))) list.dwSelection = static_cast<uint32_t>(-1);
    if (VerticalCand()) return;

    wchar_t line[0x100]{};
    list.nFirstSelected = 0;
    list.nHoriSelectedLen = 0;
    for (unsigned i = 0; i < 10 && list.awszCandidate[i][0]; ++i) {
        wchar_t entry[0x20];
        dxut::StringCchPrintfW_(entry, 0x20, L"%s ", list.awszCandidate[i]);
        const int length = lstrlenW(line);
        if (list.dwSelection == i) {
            list.nFirstSelected = length;
            list.nHoriSelectedLen = lstrlenW(entry) - 1;
        }
        StringCopyWorkerW(line + length, static_cast<size_t>(0x100 - length), entry);
    }
    if (const int length = lstrlenW(line)) line[length - 1] = 0;
    list.HoriCand.CUniBuffer::SetText(line);
}

void dxut::CDXUTIMEEditBox::OnImeComposition(LPARAM lParam) {
    const HANDLE context = Imm().GetContext(GameWindow());
    if (!context) return;
    ImeCandList& list = CandList();
    wchar_t text[0x101];   // the original has 0x100 here: a composition of exactly 256 characters corrupts the return address

    if (lParam & GCS_CURSORPOS) {
        CompCaret() = Imm().GetCompositionString(context, GCS_CURSORPOS, nullptr, 0);
        if (CompCaret() < 0) CompCaret() = 0;
    }
    if (lParam & GCS_RESULTSTR) {   // the finished text goes into the field
        if (const long bytes = Imm().GetCompositionString(context, GCS_RESULTSTR, text, 0x200); bytes > 0) {
            text[bytes / 2] = 0;
            TruncateCompString(false, static_cast<int>(std::wcslen(text)));
            CompString().CUniBuffer::SetText(text);
            SendCompString();
            ResetCompositionString();
        }
    }
    if (lParam & GCS_COMPSTR) {
        if (const long bytes = Imm().GetCompositionString(context, GCS_COMPSTR, text, 0x200); bytes > 0) {
            text[bytes / 2] = 0;
            TruncateCompString(false, static_cast<int>(std::wcslen(text)));
            CompString().CUniBuffer::SetText(text);
            if (Language() == kTaiwan && !GetImeId(0)) {   // old Taiwanese IMEs: the composition is the reading string, up to 4 characters
                if (CompString().Length()) {
                    list.dwCount = 4;
                    list.dwSelection = static_cast<uint32_t>(-1);
                    for (int i = 3; i >= 0; --i) {
                        if (i > CompString().Length() - 1) {
                            list.awszCandidate[i][0] = 0;
                        } else {
                            list.awszCandidate[i][0] = *CompString().CUniBuffer::At(i);
                            list.awszCandidate[i][1] = 0;
                        }
                    }
                    list.dwPageSize = 10;
                    std::memset(CompString().m_pwszBuffer, 0, 4 * sizeof(wchar_t));
                    ShowReading() = true;
                    GetReadingWindowOrientation(0);
                    if (HorizontalReading()) BuildReadingString();
                } else {
                    list.dwCount = 0;
                    ShowReading() = false;
                }
            }
            if (InsertOnType()) {
                SendCompString();
                for (int i = lstrlenW(CompString().m_pwszBuffer + CompCaret()); i > 0; --i) SendGameKey(WM_KEYDOWN, VK_LEFT);
                SendGameKey(WM_KEYUP, VK_LEFT);
            }
        }
        ResetCaretBlink();
    }
    if (lParam & GCS_COMPATTR) {
        if (const long bytes = Imm().GetCompositionString(context, GCS_COMPATTR, CompAttributes(), 0x100); bytes > 0) CompAttributes()[bytes] = 0;
    }
    if (lParam & GCS_COMPCLAUSE) {   // the error code isn't checked: -2 writes before the array, same as in the original
        const auto bytes = static_cast<uint32_t>(Imm().GetCompositionString(context, GCS_COMPCLAUSE, CompClauses(), 0x400));
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(CompClauses()) + (bytes & ~3u)) = 0;
    }
    Imm().ReleaseContext(GameWindow(), context);
}

// ---- drawing ----

void dxut::CDXUTIMEEditBox::Render(void* device, float elapsed) {
    if (!m_bVisible) return;
    if (!m_nIndicatorWidth) {   // the widest language indicator
        for (int i = 0; i < 5; ++i) {
            RECT rect{};
            m_pDialog->CDXUTDialog::CalcTextRectWide(Indicators()[i], m_Elements.m_pData[9], &rect, -1);
            m_nIndicatorWidth = (std::max)(m_nIndicatorWidth, Width(rect));
        }
        VCall<void, 0x4C>(this);
    }
    CDXUTEditBox::Render(device, elapsed);
    if (const CDXUTElement* element = m_Elements.m_pData[1]) {
        CompString().m_pFontNode = m_pDialog->CDXUTDialog::GetFont(element->iFont);
        CandList().HoriCand.m_pFontNode = m_pDialog->CDXUTDialog::GetFont(element->iFont);
    }
    if (!Enabled()) return;
    VCall<void, 0x58>(this, device, elapsed);
    VCall<void, 0x54>(this, device, elapsed);
    if (ShowReading()) VCall<void, 0x50>(this, device, elapsed, true);
    else if (CandList().bShowWindow) VCall<void, 0x50>(this, device, elapsed, false);
}

void dxut::CDXUTIMEEditBox::RenderIndicator(void*, float elapsed) {
    CDXUTElement* element = m_Elements.m_pData[9];
    element->TextureColor.DXUTBlendColor::Blend(STATE_NORMAL, elapsed, 0.7f);
    m_pDialog->CDXUTDialog::DrawSprite(element, &m_rcIndicator);
    RECT rect = m_rcIndicator;
    InflateRect(&rect, -m_nSpacing, -m_nSpacing);
    ToColor(ImeState() == IME_ON && Enabled() ? m_IndicatorImeColor : m_IndicatorEngColor, element->FontColor.Current);
    RECT measured{};
    const wchar_t* text = Enabled() ? CurrentIndicator() : Indicators()[INDICATOR_NON_IME];
    m_pDialog->CDXUTDialog::CalcTextRectWide(text, element, &measured, -1);
    m_pDialog->CDXUTDialog::DrawTextWide(text, element, &rect, false, -1);
}

void dxut::CDXUTIMEEditBox::RenderComposition(void*, float) {
    CUniBuffer& comp = CompString();
    CDXUTElement* element = m_Elements.m_pData[1];
    RECT caret{};
    int x, firstX;
    m_Buffer.CUniBuffer::CPtoX(m_nCaret, FALSE, &x);
    m_Buffer.CUniBuffer::CPtoX(m_nFirstVisible, FALSE, &firstX);
    const long start = m_rcText.left - firstX + x;
    RECT rect = {start, m_rcText.top, start, m_rcText.bottom};
    m_pDialog->CDXUTDialog::CalcTextRectWide(comp.m_pwszBuffer, element, &rect, -1);
    const auto nextLine = [&] { OffsetRect(&rect, m_rcText.left - rect.left, Height(rect)); };
    if (rect.right > m_rcText.right) nextLine();
    CompPoint() = {rect.left, rect.top};
    const RECT saved = rect;

    // The whole string, wrapped to the width of the field.
    uint32_t color = m_CompColor;
    ToColor(color, element->FontColor.Current);
    const wchar_t* text = comp.m_pwszBuffer;
    int left = lstrlenW(text);
    for (;;) {
        int fit, trail;
        comp.CUniBuffer::XtoCP(m_rcText.right - rect.left, &fit, &trail);
        const int count = (std::min)(left, fit);
        m_pDialog->CDXUTDialog::CalcTextRectWide(text, element, &rect, count);
        if (PrimaryLanguage() != LANG_KOREAN || m_bCaretOn) m_pDialog->CDXUTDialog::DrawRect(&rect, m_CompWinColor);
        else color = m_Elements.m_pData[0]->FontColor.States[STATE_NORMAL];
        ToColor(color, element->FontColor.Current);
        m_pDialog->CDXUTDialog::DrawTextWide(text, element, &rect, false, count);
        left -= count;
        text += count;
        if (left <= 0) break;
        nextLine();
    }

    // Second pass: highlighted clauses and the caret.
    rect = saved;
    firstX = 0;
    FirstTargetConv() = -1;
    const auto placeCaret = [&](int caretX) {
        caret = rect;
        caret.left = rect.left + caretX - firstX - 1;
        caret.right = caret.left + 2;
    };
    for (int i = 0; comp.m_pwszBuffer[i]; ++i) {
        int leftX, rightX;
        comp.CUniBuffer::CPtoX(i, FALSE, &leftX);
        comp.CUniBuffer::CPtoX(i, TRUE, &rightX);
        if (rightX - firstX > m_rcText.right - rect.left) {
            nextLine();
            comp.CUniBuffer::CPtoX(i, FALSE, &firstX);
        }
        if (CompCaret() == i) placeCaret(leftX);
        const uint8_t attribute = CompAttributes()[i];
        if (attribute != kAttrTargetConverted && attribute != kAttrTargetNotConverted) continue;
        const bool converted = attribute == kAttrTargetConverted;
        ToColor(converted ? m_CompTargetColor : m_CompTargetNonColor, element->FontColor.Current);
        const RECT target = {rect.left + leftX - firstX, rect.top, rect.left + rightX - firstX, rect.bottom};
        m_pDialog->CDXUTDialog::DrawRect(&target, converted ? m_CompTargetBkColor : m_CompTargetNonBkColor);
        m_pDialog->CDXUTDialog::DrawTextWide(comp.m_pwszBuffer + i, element, &target, false, 1);
        if (FirstTargetConv() == -1) FirstTargetConv() = i;
    }
    if (!m_bCaretOn) return;
    if (comp.Length() == CompCaret()) {
        comp.CUniBuffer::CPtoX(CompCaret(), FALSE, &x);
        placeCaret(x);
    }
    m_pDialog->CDXUTDialog::DrawRect(&caret, m_CompCaretColor);
}

void dxut::CDXUTIMEEditBox::RenderCandidateReadingWindow(void*, float, bool reading) {
    ImeCandList& list = CandList();
    const unsigned entries = reading ? 4 : 10;
    int x, firstX;   // measured but never used
    m_Buffer.CUniBuffer::CPtoX(m_nCaret, FALSE, &x);
    m_Buffer.CUniBuffer::CPtoX(m_nFirstVisible, FALSE, &firstX);
    const uint32_t textColor = reading ? m_ReadingColor : m_CandidateColor, windowColor = reading ? m_ReadingWinColor : m_CandidateWinColor;
    const uint32_t selectedColor = reading ? m_ReadingSelColor : m_CandidateSelColor, selectedBack = reading ? m_ReadingSelBkColor : m_CandidateSelBkColor;

    int compX = 0;
    if (Language() != kTaiwan || GetImeId(0))
        CompString().CUniBuffer::CPtoX(PrimaryLanguage() == LANG_JAPANESE ? FirstTargetConv() : CompCaret(), FALSE, &compX);

    const auto measure = [&](const wchar_t* text) {
        RECT r;
        SetRect(&r, 0, 0, 0, 0);
        m_pDialog->CDXUTDialog::CalcTextRectWide(text, m_Elements.m_pData[1], &r, -1);
        return SIZE{Width(r), Height(r)};
    };
    const bool vertical = reading ? !HorizontalReading() : VerticalCand();
    const wchar_t* line = reading ? ReadingString() : list.HoriCand.m_pwszBuffer;
    int widest = 0, lineHeight = 0, height;
    if (vertical) {
        for (unsigned i = 0; i < entries && list.awszCandidate[i][0]; ++i) {
            const SIZE size = measure(list.awszCandidate[i]);
            widest = (std::max)(widest, static_cast<int>(size.cx));
            lineHeight = (std::max)(lineHeight, static_cast<int>(size.cy));
        }
        height = lineHeight * static_cast<int>(entries);
    } else {
        const SIZE size = measure(line);
        widest = size.cx;
        height = size.cy;
    }

    // A window below the composition string, kept within the dialog's width.
    const int left = CompPoint().x + compX, top = CompPoint().y + Height(m_rcText);
    RECT rect;
    SetRect(&rect, left, top, left + widest, top + height);
    if (rect.right > m_pDialog->m_width) {
        rect.left += m_pDialog->m_width - rect.right;
        rect.right = m_pDialog->m_width;
    }
    if (!reading) list.rcCandidate = rect;
    m_pDialog->CDXUTDialog::DrawRect(&rect, windowColor);

    const auto draw = [&](const wchar_t* text, uint32_t color, int count) {
        CDXUTElement* element = m_Elements.m_pData[1];
        ToColor(color, element->FontColor.Current);
        m_pDialog->CDXUTDialog::DrawTextWide(text, element, &rect, false, count);
    };
    if (vertical) {
        for (unsigned i = 0; i < entries; ++i) {
            rect.bottom = rect.top + lineHeight;
            const bool selected = list.dwSelection == i;
            if (selected) m_pDialog->CDXUTDialog::DrawRect(&rect, selectedBack);
            draw(list.awszCandidate[i], selected ? selectedColor : textColor, -1);
            rect.top += lineHeight;
        }
        return;
    }
    draw(line, textColor, -1);
    if (reading) return;
    int leftX, rightX;
    list.HoriCand.CUniBuffer::CPtoX(list.nFirstSelected, FALSE, &leftX);
    list.HoriCand.CUniBuffer::CPtoX(list.nFirstSelected + list.nHoriSelectedLen, FALSE, &rightX);
    rect.right = rect.left + rightX;
    rect.left += leftX;
    m_pDialog->CDXUTDialog::DrawRect(&rect, selectedBack);
    draw(list.HoriCand.m_pwszBuffer + list.nFirstSelected, selectedColor, list.nHoriSelectedLen);
}

void InjectDxutIMEEditBoxHooks() {
    RH_METHOD("CDXUTIMEEditBox::CDXUTIMEEditBox", 0x1008F1E0, &dxut::CDXUTIMEEditBox::ConstructImpl);
    RH_METHOD("CDXUTIMEEditBox::~CDXUTIMEEditBox", 0x1008F2E0, &dxut::CDXUTIMEEditBox::Destruct);
    RH_METHOD("CDXUTIMEEditBox::ScalarDelete", 0x10090D20, &dxut::CDXUTIMEEditBox::ScalarDelete);
    RH_METHOD("CDXUTIMEEditBox::Render", 0x100900A0, &dxut::CDXUTIMEEditBox::Render);
    RH_METHOD("CDXUTIMEEditBox::MsgProc", 0x1008B170, &dxut::CDXUTIMEEditBox::MsgProc);
    RH_METHOD("CDXUTIMEEditBox::HandleMouse", 0x10088F80, &dxut::CDXUTIMEEditBox::HandleMouse);
    RH_METHOD("CDXUTIMEEditBox::OnFocusIn", 0x10088F20, &dxut::CDXUTIMEEditBox::OnFocusIn);
    RH_METHOD("CDXUTIMEEditBox::OnFocusOut", 0x10085B30, &dxut::CDXUTIMEEditBox::OnFocusOut);
    RH_METHOD("CDXUTIMEEditBox::UpdateRects", 0x10085300, &dxut::CDXUTIMEEditBox::UpdateRects);
    RH_METHOD("CDXUTIMEEditBox::RenderCandidateReadingWindow", 0x1008F2F0, &dxut::CDXUTIMEEditBox::RenderCandidateReadingWindow);
    RH_METHOD("CDXUTIMEEditBox::RenderComposition", 0x1008F910, &dxut::CDXUTIMEEditBox::RenderComposition);
    RH_METHOD("CDXUTIMEEditBox::RenderIndicator", 0x1008FF50, &dxut::CDXUTIMEEditBox::RenderIndicator);
    RH_METHOD("CDXUTIMEEditBox::TruncateCompString", 0x10085880, &dxut::CDXUTIMEEditBox::TruncateCompString);
    RH_METHOD("CDXUTIMEEditBox::SendCompString", 0x10085990, &dxut::CDXUTIMEEditBox::SendCompString);
    RH_METHOD("CDXUTIMEEditBox::FinalizeString", 0x100859E0, &dxut::CDXUTIMEEditBox::FinalizeString);
}
