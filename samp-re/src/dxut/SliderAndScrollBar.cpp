// DXUTgui: CDXUTSlider and CDXUTScrollBar.
#include <algorithm>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "DXUT.h"

namespace {
constexpr int kMinThumbSize = 8;              // SCROLLBAR_MINTHUMBSIZE
constexpr double kArrowClickDelay = 0.33;     // SCROLLBAR_ARROWCLICK_DELAY
constexpr double kArrowClickRepeat = 0.05;    // SCROLLBAR_ARROWCLICK_REPEAT

// Static variables of CDXUTScrollBar::HandleMouse, shared by all scroll bars.
bool& ThumbDrag() { return samp::Var<bool>(0x1014394D); }
int& ThumbOffsetY() { return samp::Var<int>(0x10143950); }

int Width(const RECT& r) { return r.right - r.left; }
int Height(const RECT& r) { return r.bottom - r.top; }
// _ftol2: the low 32 bits of a 64-bit result, so dividing by zero gives 0.
int Ftol(double v) { return static_cast<int>(static_cast<int64_t>(v)); }
} // namespace

// ---- CDXUTSlider ----

dxut::CDXUTSlider* dxut::CDXUTSlider::Construct(CDXUTDialog* dialog) {
    CDXUTControl::Construct(nullptr);
    m_pDialog = dialog;
    vptr = samp::VA(0x100EB480);
    m_Type = CONTROL_SLIDER;
    m_nMin = 0;
    m_nMax = 100;
    m_nValue = 50;
    m_bPressed = false;
    m_bCustomButtonColor = false;
    return this;
}

void dxut::CDXUTSlider::Destruct() { CDXUTControl::Destruct(); }

void* dxut::CDXUTSlider::ScalarDelete(unsigned flags) {
    CDXUTSlider::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

bool dxut::CDXUTSlider::CanHaveFocus() { return m_bVisible && m_bEnabled; }

int dxut::CDXUTSlider::ContainsPoint(POINT pt) { return PtInRect(&m_rcBoundingBox, pt) || PtInRect(&m_rcButton, pt); }

void dxut::CDXUTSlider::UpdateRects() {
    CDXUTControl::UpdateRects();
    m_rcButton = m_rcBoundingBox;
    m_rcButton.right = m_rcButton.left + Height(m_rcButton);
    OffsetRect(&m_rcButton, -Width(m_rcButton) / 2, 0);
    m_nButtonX = Ftol(static_cast<double>(m_nValue - m_nMin) * Width(m_rcBoundingBox) / (m_nMax - m_nMin));
    OffsetRect(&m_rcButton, m_nButtonX, 0);
}

int dxut::CDXUTSlider::ValueFromPos(int x) {
    const double valuePerPixel = static_cast<double>(m_nMax - m_nMin) / Width(m_rcBoundingBox);
    return Ftol(valuePerPixel * (x - m_rcBoundingBox.left) + m_nMin + 0.5);
}

void dxut::CDXUTSlider::SetValueInternal(int value, bool fromInput) {
    value = std::max(m_nMin, value);
    value = std::min(m_nMax, value);
    if (value == m_nValue) return;
    m_nValue = value;
    VCall<void, 0x4C>(this);   // UpdateRects
    m_pDialog->SendEvent(EVENT_SLIDER_VALUE_CHANGED, fromInput, this);
}

void dxut::CDXUTSlider::SetRange(int min, int max) {
    m_nMin = min;
    m_nMax = max;
    SetValueInternal(m_nValue, false);
}

bool dxut::CDXUTSlider::HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM) {
    if (!m_bEnabled || !m_bVisible || msg != WM_KEYDOWN) return false;
    switch (wParam) {
    case VK_HOME: SetValueInternal(m_nMin, true); return true;
    case VK_END: SetValueInternal(m_nMax, true); return true;
    case VK_PRIOR:
    case VK_LEFT:
    case VK_DOWN: SetValueInternal(m_nValue - 1, true); return true;
    case VK_NEXT:
    case VK_RIGHT:
    case VK_UP: SetValueInternal(m_nValue + 1, true); return true;
    }
    return false;
}

// SA-MP change: the slider snaps back to 0 when the mouse is released (the object editor uses it like a joystick).
bool dxut::CDXUTSlider::HandleMouse(unsigned msg, POINT pt, WPARAM, LPARAM) {
    if (!m_bEnabled || !m_bVisible) return false;
    switch (msg) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (PtInRect(&m_rcButton, pt)) {
            m_bPressed = true;
            SetCapture(DXUTGetHWND());
            m_nDragX = pt.x;
            m_nDragOffset = m_nButtonX - m_nDragX;
            if (!m_bHasFocus) m_pDialog->RequestFocus(this);
            return true;
        }
        if (PtInRect(&m_rcBoundingBox, pt)) {
            m_nDragX = pt.x;
            m_nDragOffset = 0;
            m_bPressed = true;
            if (!m_bHasFocus) m_pDialog->RequestFocus(this);
            if (pt.x > m_nButtonX + m_x) {
                SetValueInternal(m_nValue + 1, true);
                return true;
            }
            if (pt.x < m_nButtonX + m_x) {
                SetValueInternal(m_nValue - 1, true);
                return true;
            }
        }
        return false;
    case WM_LBUTTONUP:
        if (!m_bPressed) return false;
        m_bPressed = false;
        ReleaseCapture();
        m_pDialog->SendEvent(EVENT_SLIDER_VALUE_CHANGED, true, this);
        SetValueInternal(0, false);
        return true;
    case WM_MOUSEMOVE:
        if (!m_bPressed) return false;
        SetValueInternal(ValueFromPos(m_x + pt.x + m_nDragOffset), true);
        return true;
    }
    return false;
}

void dxut::CDXUTSlider::Render(void*, float elapsed) {
    unsigned state = STATE_NORMAL;
    if (!m_bVisible) state = STATE_HIDDEN;
    else if (!m_bEnabled) state = STATE_DISABLED;
    else if (m_bPressed) state = STATE_PRESSED;
    else if (m_bMouseOver) state = STATE_MOUSEOVER;
    else if (m_bHasFocus) state = STATE_FOCUS;
    const float rate = state == STATE_PRESSED ? 0.0f : 0.8f;

    CDXUTElement* element = m_Elements.m_pData[0];
    element->TextureColor.Blend(state, elapsed, rate);
    m_pDialog->DrawSprite(element, &m_rcBoundingBox);

    element = m_Elements.m_pData[1];
    if (m_bCustomButtonColor) std::copy(m_buttonColor, m_buttonColor + 4, element->TextureColor.Current);
    else element->TextureColor.Blend(state, elapsed, rate);
    m_pDialog->DrawSprite(element, &m_rcButton);
}

// ---- CDXUTScrollBar ----

dxut::CDXUTScrollBar* dxut::CDXUTScrollBar::ConstructImpl(CDXUTDialog* dialog) {
    CDXUTControl::Construct(nullptr);
    vptr = samp::VA(0x100EB4D0);
    m_Type = CONTROL_SCROLLBAR;
    m_pDialog = dialog;
    m_bShowThumb = true;
    SetRect(&m_rcUpButton, 0, 0, 0, 0);
    SetRect(&m_rcDownButton, 0, 0, 0, 0);
    SetRect(&m_rcTrack, 0, 0, 0, 0);
    SetRect(&m_rcThumb, 0, 0, 0, 0);
    m_dArrowTS = 0.0;
    m_nPosition = 0;
    m_nPageSize = 1;
    m_nStart = 0;
    m_nEnd = 1;
    m_Arrow = ARROW_CLEAR;
    return this;
}

void dxut::CDXUTScrollBar::Destruct() {
    vptr = samp::VA(0x100EB4D0);
    CDXUTControl::Destruct();
}

void* dxut::CDXUTScrollBar::ScalarDelete(unsigned flags) {
    CDXUTScrollBar::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

void dxut::CDXUTScrollBar::UpdateRects() {
    CDXUTControl::UpdateRects();
    const RECT& box = m_rcBoundingBox;
    SetRect(&m_rcUpButton, box.left, box.top, box.right, box.top + Width(box));   // the buttons are square
    SetRect(&m_rcDownButton, box.left, box.bottom - Width(box), box.right, box.bottom);
    SetRect(&m_rcTrack, m_rcUpButton.left, m_rcUpButton.bottom, m_rcDownButton.right, m_rcDownButton.top);
    m_rcThumb.left = m_rcUpButton.left;
    m_rcThumb.right = m_rcUpButton.right;
    UpdateThumbRect();
}

void dxut::CDXUTScrollBar::UpdateThumbRect() {
    const int range = m_nEnd - m_nStart;
    if (range > m_nPageSize) {
        const int thumb = std::max(Height(m_rcTrack) * m_nPageSize / range, kMinThumbSize);
        m_rcThumb.top = m_rcTrack.top + (Height(m_rcTrack) - thumb) * (m_nPosition - m_nStart) / (range - m_nPageSize);
        m_rcThumb.bottom = m_rcThumb.top + thumb;
        m_bShowThumb = true;
    } else {
        m_rcThumb.bottom = m_rcThumb.top;
        m_bShowThumb = false;
    }
}

void dxut::CDXUTScrollBar::Cap() {
    if (m_nPosition < m_nStart || m_nEnd - m_nStart <= m_nPageSize) m_nPosition = m_nStart;
    else if (m_nPosition + m_nPageSize > m_nEnd) m_nPosition = m_nEnd - m_nPageSize;   // later SDKs add + 1 here
}

void dxut::CDXUTScrollBar::ScrollImpl(int delta) {
    m_nPosition += delta;
    Cap();
    UpdateThumbRect();
}

void dxut::CDXUTScrollBar::ShowItem(int index) {
    if (index < 0) index = 0;
    if (index >= m_nEnd) index = m_nEnd - 1;
    if (m_nPosition > index) m_nPosition = index;
    else if (m_nPosition + m_nPageSize <= index) m_nPosition = index - m_nPageSize + 1;
    UpdateThumbRect();
}

void dxut::CDXUTScrollBar::SetTrackRange(int start, int end) {
    m_nStart = start;
    m_nEnd = end;
    Cap();
    UpdateThumbRect();
}

bool dxut::CDXUTScrollBar::HandleKeyboard(unsigned, WPARAM, LPARAM) { return false; }

bool dxut::CDXUTScrollBar::HandleMouse(unsigned msg, POINT pt, WPARAM, LPARAM) {
    m_LastMouse = pt;
    switch (msg) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (PtInRect(&m_rcUpButton, pt)) {
            SetCapture(DXUTGetHWND());
            if (m_nPosition > m_nStart) --m_nPosition;
            UpdateThumbRect();
            m_Arrow = ARROW_CLICKED_UP;
            m_dArrowTS = DXUTGetTime();
            return true;
        }
        if (PtInRect(&m_rcDownButton, pt)) {
            SetCapture(DXUTGetHWND());
            if (m_nPosition + m_nPageSize < m_nEnd) ++m_nPosition;
            UpdateThumbRect();
            m_Arrow = ARROW_CLICKED_DOWN;
            m_dArrowTS = DXUTGetTime();
            return true;
        }
        if (PtInRect(&m_rcThumb, pt)) {
            SetCapture(DXUTGetHWND());
            ThumbOffsetY() = pt.y - m_rcThumb.top;
            ThumbDrag() = true;
            return true;
        }
        if (m_rcThumb.left <= pt.x && m_rcThumb.right > pt.x) {   // the track outside the thumb
            SetCapture(DXUTGetHWND());
            if (m_rcThumb.top > pt.y && m_rcTrack.top <= pt.y) {
                Scroll(1 - m_nPageSize);
                return true;
            }
            if (m_rcThumb.bottom <= pt.y && m_rcTrack.bottom > pt.y) {
                Scroll(m_nPageSize - 1);
                return true;
            }
        }
        return false;
    case WM_LBUTTONUP:
        ThumbDrag() = false;
        ReleaseCapture();
        UpdateThumbRect();
        m_Arrow = ARROW_CLEAR;
        return false;
    case WM_MOUSEMOVE: {
        if (!ThumbDrag()) return false;
        m_rcThumb.bottom += pt.y - ThumbOffsetY() - m_rcThumb.top;
        m_rcThumb.top = pt.y - ThumbOffsetY();
        if (m_rcThumb.top < m_rcTrack.top) OffsetRect(&m_rcThumb, 0, m_rcTrack.top - m_rcThumb.top);
        else if (m_rcThumb.bottom > m_rcTrack.bottom) OffsetRect(&m_rcThumb, 0, m_rcTrack.bottom - m_rcThumb.bottom);
        const int maxFirstItem = m_nEnd - m_nPageSize - m_nStart;
        const int maxThumb = Height(m_rcTrack) - Height(m_rcThumb);
        // shift by half a row so the last row doesn't end up one pixel tall
        m_nPosition = m_nStart + (m_rcThumb.top - m_rcTrack.top + maxThumb / (maxFirstItem * 2)) * maxFirstItem / maxThumb;
        return true;
    }
    }
    return false;
}

void dxut::CDXUTScrollBar::Render(void*, float elapsed) {
    if (m_Arrow != ARROW_CLEAR) {   // holding an arrow keeps scrolling
        const double now = DXUTGetTime();
        int delta = 0;
        ArrowState clicked = ARROW_CLEAR, held = ARROW_CLEAR;
        if (PtInRect(&m_rcUpButton, m_LastMouse)) {
            delta = -1;
            clicked = ARROW_CLICKED_UP;
            held = ARROW_HELD_UP;
        } else if (PtInRect(&m_rcDownButton, m_LastMouse)) {
            delta = 1;
            clicked = ARROW_CLICKED_DOWN;
            held = ARROW_HELD_DOWN;
        }
        if (delta && m_Arrow == clicked && now - m_dArrowTS > kArrowClickDelay) {
            Scroll(delta);
            m_Arrow = held;
            m_dArrowTS = now;
        } else if (delta && m_Arrow == held && now - m_dArrowTS > kArrowClickRepeat) {
            Scroll(delta);
            m_dArrowTS = now;
        }
    }

    unsigned state = STATE_NORMAL;
    if (!m_bVisible) state = STATE_HIDDEN;
    else if (!m_bEnabled || !m_bShowThumb) state = STATE_DISABLED;
    else if (m_bMouseOver) state = STATE_MOUSEOVER;
    else if (m_bHasFocus) state = STATE_FOCUS;

    RECT* const rects[4] = {&m_rcTrack, &m_rcUpButton, &m_rcDownButton, &m_rcThumb};
    for (int i = 0; i < 4; ++i) {
        CDXUTElement* element = m_Elements.m_pData[i];
        element->TextureColor.Blend(state, elapsed, 0.8f);
        m_pDialog->DrawSprite(element, rects[i]);
    }
}

void InjectDxutSliderAndScrollBarHooks() {
    RH_METHOD("CDXUTSlider::CDXUTSlider", 0x1008E550, &dxut::CDXUTSlider::Construct);
    RH_METHOD("CDXUTSlider::~CDXUTSlider", 0x10090CB0, &dxut::CDXUTSlider::Destruct);
    RH_METHOD("CDXUTSlider::ScalarDelete", 0x10090C90, &dxut::CDXUTSlider::ScalarDelete);
    RH_METHOD("CDXUTSlider::Render", 0x10087F40, &dxut::CDXUTSlider::Render);
    RH_METHOD("CDXUTSlider::HandleKeyboard", 0x10087CF0, &dxut::CDXUTSlider::HandleKeyboard);
    RH_METHOD("CDXUTSlider::HandleMouse", 0x10087D90, &dxut::CDXUTSlider::HandleMouse);
    RH_METHOD("CDXUTSlider::CanHaveFocus", 0x1008E5A0, &dxut::CDXUTSlider::CanHaveFocus);
    RH_METHOD("CDXUTSlider::ContainsPoint", 0x10084AA0, &dxut::CDXUTSlider::ContainsPoint);
    RH_METHOD("CDXUTSlider::UpdateRects", 0x10084AE0, &dxut::CDXUTSlider::UpdateRects);
    RH_METHOD("CDXUTSlider::ValueFromPos", 0x10084B80, &dxut::CDXUTSlider::ValueFromPos);
    RH_METHOD("CDXUTSlider::SetValueInternal", 0x10084BD0, &dxut::CDXUTSlider::SetValueInternal);
    RH_METHOD("CDXUTSlider::SetRange", 0x10087F10, &dxut::CDXUTSlider::SetRange);
    RH_METHOD("CDXUTScrollBar::CDXUTScrollBar", 0x1008E5C0, &dxut::CDXUTScrollBar::ConstructImpl);
    RH_METHOD("CDXUTScrollBar::~CDXUTScrollBar", 0x1008E670, &dxut::CDXUTScrollBar::Destruct);
    RH_METHOD("CDXUTScrollBar::ScalarDelete", 0x10090CC0, &dxut::CDXUTScrollBar::ScalarDelete);
    RH_METHOD("CDXUTScrollBar::Render", 0x10088340, &dxut::CDXUTScrollBar::Render);
    RH_METHOD("CDXUTScrollBar::HandleKeyboard", 0x10084CE0, &dxut::CDXUTScrollBar::HandleKeyboard);
    RH_METHOD("CDXUTScrollBar::HandleMouse", 0x100880C0, &dxut::CDXUTScrollBar::HandleMouse);
    RH_METHOD("CDXUTScrollBar::UpdateRects", 0x10088020, &dxut::CDXUTScrollBar::UpdateRects);
    RH_METHOD("CDXUTScrollBar::UpdateThumbRect", 0x10084C10, &dxut::CDXUTScrollBar::UpdateThumbRect);
    RH_METHOD("CDXUTScrollBar::Cap", 0x10084CF0, &dxut::CDXUTScrollBar::Cap);
    RH_METHOD("CDXUTScrollBar::Scroll", 0x100880A0, &dxut::CDXUTScrollBar::ScrollImpl);
    RH_METHOD("CDXUTScrollBar::ShowItem", 0x10084CA0, &dxut::CDXUTScrollBar::ShowItem);
    RH_METHOD("CDXUTScrollBar::SetTrackRange", 0x10088540, &dxut::CDXUTScrollBar::SetTrackRange);
}
