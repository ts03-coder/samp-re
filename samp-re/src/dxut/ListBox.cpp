// DXUTgui: CDXUTListBox, a scrolling list (scoreboard, list dialogs, download window).
// SA-MP changes: up to three extra columns, per-row color, rows without highlighting.
// Not rebuilt because nothing calls them: InsertItem 0x1008A1E0, RemoveItem 0x10088670.
#include <algorithm>
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "DXUT.h"

namespace {
bool& ScrollBarReady() { return samp::Var<bool>(0x10143955); }   // static bSBInit in Render, shared by all lists
} // namespace

dxut::CDXUTListBox* dxut::CDXUTListBox::ConstructImpl(CDXUTDialog* dialog) {
    CDXUTControl::Construct(nullptr);
    vptr = samp::VA(0x100EB520);
    m_ScrollBar.CDXUTScrollBar::Construct(dialog);
    m_Items = {};
    m_pDialog = dialog;
    m_dwStyle = 0;
    m_nSelStart = 0;
    m_bDrag = false;
    m_nTextHeight = 0;
    m_nColumns = 0;
    m_Type = CONTROL_LISTBOX;
    m_nSBWidth = 16;
    m_nSelected = -1;
    m_nBorder = 6;
    m_nMargin = 5;
    for (int& width : m_ColumnWidth) width = 0;
    return this;
}

void dxut::CDXUTListBox::Destruct() {
    vptr = samp::VA(0x100EB520);
    RemoveAllItems();
    m_Items.SetSize(0);
    m_ScrollBar.CDXUTScrollBar::Destruct();
    CDXUTControl::Destruct();
}

void* dxut::CDXUTListBox::ScalarDelete(unsigned flags) {
    CDXUTListBox::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

long dxut::CDXUTListBox::OnInit() { return m_pDialog->CDXUTDialog::InitControl(&m_ScrollBar); }

int dxut::CDXUTListBox::CanHaveFocus() { return m_bVisible && m_bEnabled; }

void dxut::CDXUTListBox::UpdateRects() {
    CDXUTControl::UpdateRects();
    m_rcSelection = m_rcBoundingBox;
    m_rcSelection.right -= m_nSBWidth;
    InflateRect(&m_rcSelection, -m_nBorder, -m_nBorder);
    m_rcText = m_rcSelection;
    InflateRect(&m_rcText, -m_nMargin, 0);

    m_ScrollBar.m_x = m_rcBoundingBox.right - m_nSBWidth;
    m_ScrollBar.m_y = m_rcBoundingBox.top;
    VCall<void, 0x4C>(&m_ScrollBar);
    m_ScrollBar.m_width = m_nSBWidth;
    m_ScrollBar.m_height = m_height;
    VCall<void, 0x4C>(&m_ScrollBar);

    const DXUTFontNode* font = m_pDialog->CDXUTDialog::GetFont(m_Elements.m_pData[0]->iFont);
    if (!font || !font->nHeight) return;
    m_ScrollBar.m_nPageSize = (m_rcText.bottom - m_rcText.top) / font->nHeight;
    m_ScrollBar.CDXUTScrollBar::Cap();
    m_ScrollBar.UpdateThumbRect();
    m_ScrollBar.ShowItem(m_nSelected);   // keep the selected row visible
}

// ---- list items ----

long dxut::CDXUTListBox::AddItemImpl(const char* text, void* data, uint32_t color) {
    auto* item = static_cast<DXUTListBoxItem*>(samp::crt::New(sizeof(DXUTListBoxItem)));
    if (!item) return E_OUTOFMEMORY;
    StringCchCopyA_(item->strText, sizeof item->strText, text);
    item->pData = data;
    SetRect(&item->rcActive, 0, 0, 0, 0);
    item->bSelected = false;
    item->color = color;
    item->bNoHighlight = false;
    for (auto& column : item->strColumns) std::memset(column, 0, 0x40);   // same as the original: only half of the string
    if (const long hr = m_Items.Add(item); hr < 0) {
        samp::crt::Delete(item);
        return hr;
    }
    m_ScrollBar.CDXUTScrollBar::SetTrackRange(0, m_Items.m_nSize);
    return S_OK;
}

void dxut::CDXUTListBox::SetItemColumnImpl(int row, int column, const char* text) {
    if (row < 0 || row >= m_Items.m_nSize || column < 0 || column >= m_nColumns) return;
    char* out = m_Items.m_pData[row]->strColumns[column];
    std::memset(out, 0, 0x80);
    std::strncpy(out, text, 0x80);
}

void dxut::CDXUTListBox::RemoveAllItemsImpl() {
    for (int i = 0; i < m_Items.m_nSize; ++i) samp::crt::Delete(m_Items.m_pData[i]);
    m_Items.SetSize(0);
    m_ScrollBar.CDXUTScrollBar::SetTrackRange(0, 1);
}

dxut::DXUTListBoxItem* dxut::CDXUTListBox::GetItemImpl(int index) {
    return index < 0 || index >= m_Items.m_nSize ? nullptr : m_Items.m_pData[index];
}

// For a multi-select list, returns the next selected row after previous.
int dxut::CDXUTListBox::GetSelectedIndexImpl(int previous) {
    if (previous < -1) return -1;
    if (!IsMultiSelect()) return m_nSelected;
    for (int i = previous + 1; i < m_Items.m_nSize; ++i)
        if (m_Items.m_pData[i]->bSelected) return i;
    return -1;
}

void dxut::CDXUTListBox::SelectItemImpl(int index) {
    if (!m_Items.m_nSize) return;
    const int old = m_nSelected;
    m_nSelected = index < 0 ? 0 : index;
    if (m_nSelected >= m_Items.m_nSize) m_nSelected = m_Items.m_nSize - 1;
    if (old != m_nSelected) {
        if (IsMultiSelect()) m_Items.m_pData[m_nSelected]->bSelected = true;
        m_nSelStart = m_nSelected;
        m_ScrollBar.CDXUTScrollBar::ShowItem(m_nSelected);
    }
    NotifySelection();
}

// ---- input ----

bool dxut::CDXUTListBox::HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM lParam) {
    if (!m_bEnabled || !m_bVisible) return false;
    if (VCall<bool, 0x14>(&m_ScrollBar, msg, wParam, lParam)) return true;
    if (msg != WM_KEYDOWN) return false;

    int selected = m_nSelected;
    switch (wParam) {
    case VK_UP: --selected; break;
    case VK_DOWN: ++selected; break;
    case VK_NEXT: selected += m_ScrollBar.m_nPageSize - 1; break;
    case VK_PRIOR: selected += 1 - m_ScrollBar.m_nPageSize; break;
    case VK_HOME: selected = 0; break;
    case VK_END: selected = m_Items.m_nSize - 1; break;
    default: return false;
    }
    const int count = m_Items.m_nSize;
    if (!count) return true;
    if (selected < 0) selected = 0;
    if (selected >= count) selected = count - 1;
    const int old = m_nSelected;
    m_nSelected = selected;
    if (old == selected) return true;

    if (IsMultiSelect()) {
        for (int i = 0; i < m_Items.m_nSize; ++i) m_Items.m_pData[i]->bSelected = false;
        if (GetKeyState(VK_SHIFT) < 0) {
            const int end = (std::max)(m_nSelStart, m_nSelected);
            for (int i = (std::min)(m_nSelStart, m_nSelected); i <= end; ++i) m_Items.m_pData[i]->bSelected = true;
        } else {
            m_Items.m_pData[m_nSelected]->bSelected = true;
            m_nSelStart = m_nSelected;
        }
    } else {
        m_nSelStart = m_nSelected;
    }
    m_ScrollBar.CDXUTScrollBar::ShowItem(m_nSelected);
    NotifySelection();
    return true;
}

bool dxut::CDXUTListBox::HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam) {
    if (!m_bEnabled || !m_bVisible) return false;
    if (msg == WM_LBUTTONDOWN && !m_bHasFocus) m_pDialog->CDXUTDialog::RequestFocus(this);
    if (VCall<bool, 0x18>(&m_ScrollBar, msg, pt, wParam, lParam)) return true;

    const auto& bar = m_ScrollBar;
    switch (msg) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK: {
        if (m_Items.m_nSize <= 0 || !PtInRect(&m_rcSelection, pt)) break;
        const int clicked = ItemFromY(pt.y);
        if (clicked < bar.m_nPosition || clicked >= m_Items.m_nSize || clicked >= bar.m_nPosition + bar.m_nPageSize) return true;
        SetCapture(DXUTGetHWND());
        if (msg == WM_LBUTTONDBLCLK) {
            m_pDialog->CDXUTDialog::SendEvent(EVENT_LISTBOX_ITEM_DBLCLK, true, this);
            return true;
        }
        m_nSelected = clicked;
        if (!(wParam & MK_SHIFT)) m_nSelStart = clicked;
        if (IsMultiSelect()) {
            DXUTListBoxItem* item = m_Items.m_pData[clicked];
            const int begin = (std::min)(m_nSelStart, clicked), end = (std::max)(m_nSelStart, clicked);
            switch (wParam & (MK_CONTROL | MK_SHIFT)) {
            case MK_CONTROL:
                item->bSelected = !item->bSelected;
                break;
            case MK_SHIFT:
                for (int i = 0; i < begin; ++i) m_Items.m_pData[i]->bSelected = false;
                for (int i = end + 1; i < m_Items.m_nSize; ++i) m_Items.m_pData[i]->bSelected = false;
                for (int i = begin; i <= end; ++i) m_Items.m_pData[i]->bSelected = true;
                break;
            case MK_CONTROL | MK_SHIFT: {   // the range takes the state of the starting row, and the selection moves back there
                const bool last = m_Items.m_pData[m_nSelStart]->bSelected;
                for (int i = begin + 1; i < end; ++i) m_Items.m_pData[i]->bSelected = last;
                item->bSelected = true;
                m_nSelected = m_nSelStart;
                break;
            }
            default:
                for (int i = 0; i < m_Items.m_nSize; ++i) m_Items.m_pData[i]->bSelected = false;
                item->bSelected = true;
            }
        }
        NotifySelection();
        return true;
    }
    case WM_LBUTTONUP: {
        ReleaseCapture();
        m_bDrag = false;
        if (m_nSelected >= m_Items.m_nSize || m_nSelected == -1) break;
        const int end = (std::max)(m_nSelStart, m_nSelected);
        for (int i = (std::min)(m_nSelStart, m_nSelected) + 1; i < end; ++i)
            m_Items.m_pData[i]->bSelected = m_Items.m_pData[m_nSelStart]->bSelected;
        m_Items.m_pData[m_nSelected]->bSelected = m_Items.m_pData[m_nSelStart]->bSelected;
        if (m_nSelStart != m_nSelected) NotifySelection();
        break;
    }
    case WM_MOUSEMOVE: {   // nothing in this build ever sets m_bDrag
        if (!m_bDrag) break;
        const int item = ItemFromY(pt.y);
        if (item < bar.m_nPosition) {
            m_ScrollBar.CDXUTScrollBar::Scroll(-1);
            m_nSelected = bar.m_nPosition;
        } else if (item >= bar.m_nPosition + bar.m_nPageSize) {
            m_ScrollBar.CDXUTScrollBar::Scroll(1);
            m_nSelected = (std::min)(m_Items.m_nSize, bar.m_nPosition + bar.m_nPageSize) - 1;
        } else if (item < m_Items.m_nSize) {
            m_nSelected = item;
        } else {
            break;
        }
        NotifySelection();
        break;
    }
    case WM_MOUSEWHEEL: {
        int lines;
        SystemParametersInfoA(SPI_GETWHEELSCROLLLINES, 0, &lines, 0);
        m_ScrollBar.CDXUTScrollBar::Scroll(static_cast<short>(HIWORD(wParam)) / -WHEEL_DELTA * lines);
        return true;
    }
    }
    return false;
}

// ---- drawing ----

void dxut::CDXUTListBox::Render(void* device, float elapsed) {
    if (!m_bVisible) return;
    CDXUTElement* normal = m_Elements.m_pData[0];
    normal->TextureColor.DXUTBlendColor::Blend(STATE_NORMAL, elapsed, 0.7f);
    normal->FontColor.DXUTBlendColor::Blend(STATE_NORMAL, elapsed, 0.7f);
    CDXUTElement* highlight = m_Elements.m_pData[1];
    highlight->TextureColor.DXUTBlendColor::Blend(STATE_NORMAL, elapsed, 0.7f);
    highlight->FontColor.DXUTBlendColor::Blend(STATE_NORMAL, elapsed, 0.7f);
    m_pDialog->CDXUTDialog::DrawSprite(normal, &m_rcBoundingBox);

    if (m_Items.m_nSize > 0) {
        RECT row = m_rcText, selection = m_rcSelection;
        m_nTextHeight = m_pDialog->CDXUTDialog::GetFont(normal->iFont)->nHeight;
        row.bottom = row.top + m_nTextHeight;
        if (m_ScrollBar.m_nPosition < 0) {
            m_ScrollBar.m_nPosition = 0;
            m_ScrollBar.CDXUTScrollBar::Cap();
            m_ScrollBar.UpdateThumbRect();
        }
        if (!ScrollBarReady()) {
            const int height = m_rcText.bottom - m_rcText.top;
            m_ScrollBar.m_nPageSize = m_nTextHeight ? height / m_nTextHeight : height;
            m_ScrollBar.CDXUTScrollBar::Cap();
            m_ScrollBar.UpdateThumbRect();
            ScrollBarReady() = true;
        }

        for (int i = m_ScrollBar.m_nPosition; i < m_Items.m_nSize && row.bottom <= m_rcText.bottom; ++i) {
            DXUTListBoxItem* item = m_Items.m_pData[i];
            bool selected = i == m_nSelected;
            if (IsMultiSelect()) {   // while the mouse is dragged, the range is shown in the state of the starting row
                const bool dragged = m_bDrag && ((i >= m_nSelected && i < m_nSelStart) || (i <= m_nSelected && i > m_nSelStart));
                selected = (dragged ? m_Items.m_pData[m_nSelStart] : item)->bSelected;
            }
            CDXUTElement* element = normal;
            if (selected && !item->bNoHighlight) {
                element = highlight;
                selection.top = row.top;
                selection.bottom = row.bottom;
                m_pDialog->CDXUTDialog::DrawSprite(highlight, &selection);
            } else if (item->color) {
                ToColor(item->color, normal->FontColor.Current);
            }
            m_pDialog->CDXUTDialog::DrawText_(item->strText, element, &row, false, -1);
            const long left = row.left;
            for (int column = 0; column < m_nColumns; ++column) {
                row.left += m_ColumnWidth[column];
                m_pDialog->CDXUTDialog::DrawText_(item->strColumns[column], element, &row, false, -1);
            }
            row.left = left;
            OffsetRect(&row, 0, m_nTextHeight);
        }
    }
    VCall<void, 0x0C>(&m_ScrollBar, device, elapsed);
}

void InjectDxutListBoxHooks() {
    RH_METHOD("CDXUTListBox::CDXUTListBox", 0x1008E680, &dxut::CDXUTListBox::ConstructImpl);
    RH_METHOD("CDXUTListBox::~CDXUTListBox", 0x1008E740, &dxut::CDXUTListBox::Destruct);
    RH_METHOD("CDXUTListBox::ScalarDelete", 0x10090CE0, &dxut::CDXUTListBox::ScalarDelete);
    RH_METHOD("CDXUTListBox::OnInit", 0x1008E730, &dxut::CDXUTListBox::OnInit);
    RH_METHOD("CDXUTListBox::Render", 0x1008E770, &dxut::CDXUTListBox::Render);
    RH_METHOD("CDXUTListBox::HandleKeyboard", 0x1008A370, &dxut::CDXUTListBox::HandleKeyboard);
    RH_METHOD("CDXUTListBox::HandleMouse", 0x1008A550, &dxut::CDXUTListBox::HandleMouse);
    RH_METHOD("CDXUTListBox::CanHaveFocus", 0x1008E710, &dxut::CDXUTListBox::CanHaveFocus);
    RH_METHOD("CDXUTListBox::UpdateRects", 0x10088570, &dxut::CDXUTListBox::UpdateRects);
    RH_METHOD("CDXUTListBox::AddItem", 0x1008A0E0, &dxut::CDXUTListBox::AddItemImpl);
    RH_METHOD("CDXUTListBox::SetItemColumn", 0x100886F0, &dxut::CDXUTListBox::SetItemColumnImpl);
    RH_METHOD("CDXUTListBox::RemoveAllItems", 0x1008C0E0, &dxut::CDXUTListBox::RemoveAllItemsImpl);
    RH_METHOD("CDXUTListBox::GetItem", 0x1008A2B0, &dxut::CDXUTListBox::GetItemImpl);
    RH_METHOD("CDXUTListBox::GetSelectedIndex", 0x10088760, &dxut::CDXUTListBox::GetSelectedIndexImpl);
    RH_METHOD("CDXUTListBox::SelectItem", 0x1008A2E0, &dxut::CDXUTListBox::SelectItemImpl);
}
