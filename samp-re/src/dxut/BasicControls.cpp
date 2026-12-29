// DXUTgui: colors and elements, dialog events and focus, CDXUTControl, CDXUTStatic, CDXUTButton.
// Not rebuilt because nobody creates these objects: CDXUTCheckBox (ctor 0x1008DF90, 0x10084870, 0x100848E0, 0x10084990, 0x100849B0,
// 0x10084A00, 0x1008DFC0, 0x1008DFF0, 0x1008E000, 0x10090B70), CDXUTRadioButton (ctor 0x1008E0F0) and CDXUTComboBox (ctor 0x10090BC0).
#include <cmath>
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "DXUT.h"

namespace {
constexpr uint32_t kDisabledColor = 0xC8808080;   // D3DCOLOR_ARGB(200, 128, 128, 128)

} // namespace

// ---- DXUTBlendColor, CDXUTElement ----

void dxut::DXUTBlendColor::InitImpl(uint32_t defaultColor, uint32_t disabledColor, uint32_t hiddenColor) {
    for (uint32_t& state : States) state = defaultColor;
    States[STATE_DISABLED] = disabledColor;
    States[STATE_HIDDEN] = hiddenColor;
    ToColor(hiddenColor, Current);
}

void dxut::DXUTBlendColor::Blend(unsigned state, float elapsed, float rate) {
    float dest[4];
    ToColor(States[state], dest);
    const double t = 1.0 - std::pow(static_cast<double>(rate), static_cast<double>(elapsed) * 30.0);
    for (int i = 0; i < 4; ++i)
        Current[i] = static_cast<float>((static_cast<double>(dest[i]) - Current[i]) * t + Current[i]);
}

void dxut::CDXUTElement::SetTexture(unsigned texture, const RECT* rect, uint32_t defaultColor) {
    iTexture = texture;
    if (rect) rcTexture = *rect;
    else SetRectEmpty(&rcTexture);
    TextureColor.Init(defaultColor, kDisabledColor, 0);
}

void dxut::CDXUTElement::SetFont(unsigned font, uint32_t defaultColor, uint32_t textFormat) {
    iFont = font;
    dwTextFormat = textFormat;
    FontColor.Init(defaultColor, kDisabledColor, 0);
}

void dxut::CDXUTElement::Refresh() {
    ToColor(TextureColor.States[STATE_HIDDEN], TextureColor.Current);
    ToColor(FontColor.States[STATE_HIDDEN], FontColor.Current);
}

// ---- CDXUTDialog: events and focus ----

void dxut::CDXUTDialog::SetCallbackImpl(GuiEventCallback callback, void* userContext) {
    m_pCallbackEvent = callback;
    m_pCallbackEventUserContext = userContext;
}

void dxut::CDXUTDialog::SendEvent(unsigned event, bool triggeredByUser, CDXUTControl* control) {
    if (!m_pCallbackEvent) return;
    if (!triggeredByUser && !m_bNonUserEvents) return;
    m_pCallbackEvent(event, control->m_ID, control, m_pCallbackEventUserContext);
}

void dxut::CDXUTDialog::RequestFocusImpl(CDXUTControl* control) {
    if (ControlFocus() == control) return;
    if (!VCall<bool, 0x1C>(control)) return;            // CanHaveFocus
    if (ControlFocus()) VCall<void, 0x24>(ControlFocus());   // OnFocusOut
    VCall<void, 0x20>(control);                         // OnFocusIn
    ControlFocus() = control;
}

void dxut::CDXUTDialog::SetBackgroundColorsImpl(uint32_t topLeft, uint32_t topRight, uint32_t bottomLeft, uint32_t bottomRight) {
    m_colorTopLeft = topLeft;
    m_colorTopRight = topRight;
    m_colorBottomLeft = bottomLeft;
    m_colorBottomRight = bottomRight;
}

void __cdecl dxut::CDXUTDialog::ClearFocus() {
    if (ControlFocus()) {
        VCall<void, 0x24>(ControlFocus());   // OnFocusOut
        ControlFocus() = nullptr;
    }
    ReleaseCapture();
}

// ---- CDXUTControl ----

// The parameter is unused: derived classes pass 0 and set m_pDialog themselves. m_nHotkey is left uninitialized.
dxut::CDXUTControl* dxut::CDXUTControl::Construct(CDXUTDialog*) {
    vptr = samp::VA(0x100EB2E0);
    m_Elements = {};
    m_bEnabled = true;
    m_bVisible = true;
    m_Type = 0;
    m_ID = 0;
    m_Index = 0;
    m_pUserData = nullptr;
    m_bMouseOver = false;
    m_bHasFocus = false;
    m_bIsDefault = false;
    m_pDialog = nullptr;
    m_x = m_y = m_width = m_height = 0;
    m_rcBoundingBox = {};
    return this;
}

void dxut::CDXUTControl::Destruct() {
    vptr = samp::VA(0x100EB2E0);
    for (int i = 0; i < m_Elements.m_nSize; ++i) samp::crt::Delete(m_Elements.m_pData[i]);
    m_Elements.SetSize(0);   // RemoveAll
    m_Elements.SetSize(0);   // ~CGrowableArray
}

void* dxut::CDXUTControl::ScalarDelete(unsigned flags) {
    CDXUTControl::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

long dxut::CDXUTControl::OnInit() { return 0; }

void dxut::CDXUTControl::Refresh() {
    m_bMouseOver = false;
    m_bHasFocus = false;
    for (int i = 0; i < m_Elements.m_nSize; ++i) m_Elements.m_pData[i]->CDXUTElement::Refresh();
}

void dxut::CDXUTControl::Render(void*, float) {}
bool dxut::CDXUTControl::MsgProc(unsigned, WPARAM, LPARAM) { return false; }
bool dxut::CDXUTControl::HandleKeyboard(unsigned, WPARAM, LPARAM) { return false; }
bool dxut::CDXUTControl::HandleMouse(unsigned, POINT, WPARAM, LPARAM) { return false; }
bool dxut::CDXUTControl::CanHaveFocus() { return false; }
void dxut::CDXUTControl::OnFocusIn() { m_bHasFocus = true; }
void dxut::CDXUTControl::OnFocusOut() { m_bHasFocus = false; }
void dxut::CDXUTControl::OnMouseEnter() { m_bMouseOver = true; }
void dxut::CDXUTControl::OnMouseLeave() { m_bMouseOver = false; }
void dxut::CDXUTControl::OnHotkey() {}
int dxut::CDXUTControl::ContainsPoint(POINT pt) { return PtInRect(&m_rcBoundingBox, pt); }
void dxut::CDXUTControl::SetEnabled(bool enabled) { m_bEnabled = enabled; }
bool dxut::CDXUTControl::GetEnabled() { return m_bEnabled; }
void dxut::CDXUTControl::SetVisible(bool visible) { m_bVisible = visible; }
bool dxut::CDXUTControl::GetVisible() { return m_bVisible; }

void dxut::CDXUTControl::SetTextColor(uint32_t color) {
    if (CDXUTElement* element = m_Elements.m_pData[0]) element->FontColor.States[STATE_NORMAL] = color;
}

void dxut::CDXUTControl::UpdateRects() { SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height); }

// ---- CDXUTStatic ----

dxut::CDXUTStatic* dxut::CDXUTStatic::Construct(CDXUTDialog* dialog) {
    CDXUTControl::Construct(nullptr);
    m_pDialog = dialog;
    vptr = samp::VA(0x100EB330);
    m_Type = CONTROL_STATIC;
    std::memset(m_strText, 0, sizeof m_strText);
    for (int i = 0; i < m_Elements.m_nSize; ++i)   // the array was just created empty, so this loop never runs
        if (m_Elements.m_pData[i]) samp::crt::Delete(m_Elements.m_pData[i]);
    m_Elements.SetSize(0);
    return this;
}

void dxut::CDXUTStatic::Destruct() { CDXUTControl::Destruct(); }

void* dxut::CDXUTStatic::ScalarDelete(unsigned flags) {
    CDXUTStatic::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

void dxut::CDXUTStatic::Render(void*, float elapsed) {
    if (!m_bVisible) return;
    CDXUTElement* element = m_Elements.m_pData[0];
    element->FontColor.Blend(m_bEnabled ? STATE_NORMAL : STATE_DISABLED, elapsed, 0.7f);
    m_pDialog->CDXUTDialog::DrawText_(m_strText, element, &m_rcBoundingBox, true, -1);
}

int dxut::CDXUTStatic::ContainsPoint(POINT) { return 0; }

long dxut::CDXUTStatic::SetTextImpl(const char* text) {
    if (!text) {
        m_strText[0] = 0;
        return 0;
    }
    size_t left = sizeof m_strText;   // inlined StringCchCopy; truncation is not treated as an error
    char* out = m_strText;
    while (*text && left) {
        *out++ = *text++;
        --left;
    }
    if (!left) --out;
    *out = 0;
    return 0;
}

// ---- CDXUTButton ----

dxut::CDXUTButton* dxut::CDXUTButton::Construct(CDXUTDialog* dialog) {
    CDXUTStatic::Construct(nullptr);
    m_pDialog = dialog;
    vptr = samp::VA(0x100EB380);
    m_Type = CONTROL_BUTTON;
    m_bPressed = false;
    m_nHotkey = 0;
    return this;
}

void dxut::CDXUTButton::Destruct() { CDXUTControl::Destruct(); }

void* dxut::CDXUTButton::ScalarDelete(unsigned flags) {
    CDXUTButton::Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

bool dxut::CDXUTButton::CanHaveFocus() { return m_bVisible && m_bEnabled; }
int dxut::CDXUTButton::ContainsPoint(POINT pt) { return PtInRect(&m_rcBoundingBox, pt); }

void dxut::CDXUTButton::OnHotkey() {
    m_pDialog->RequestFocus(this);
    m_pDialog->SendEvent(EVENT_BUTTON_CLICKED, true, this);
}

bool dxut::CDXUTButton::HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM) {
    if (!m_bEnabled || !m_bVisible) return false;
    if (wParam != VK_SPACE) return false;
    if (msg == WM_KEYDOWN) {
        m_bPressed = true;
        return true;
    }
    if (msg == WM_KEYUP) {
        if (m_bPressed) {
            m_bPressed = false;
            m_pDialog->SendEvent(EVENT_BUTTON_CLICKED, true, this);
        }
        return true;
    }
    return false;
}

bool dxut::CDXUTButton::HandleMouse(unsigned msg, POINT pt, WPARAM, LPARAM) {
    if (!m_bEnabled || !m_bVisible) return false;
    switch (msg) {
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
        if (!VContainsPoint(pt)) return false;
        m_bPressed = true;
        SetCapture(DXUTGetHWND());
        m_pDialog->SendEvent(EVENT_BUTTON_PRESSED, true, this);
        if (!m_bHasFocus) m_pDialog->RequestFocus(this);
        return true;
    case WM_LBUTTONUP:
        if (!m_bPressed) return false;
        m_bPressed = false;
        ReleaseCapture();
        if (!m_pDialog->m_bKeyboardInput) CDXUTDialog::ClearFocus();
        if (VContainsPoint(pt)) m_pDialog->SendEvent(EVENT_BUTTON_CLICKED, true, this);
        return true;
    }
    return false;
}

void dxut::CDXUTButton::Render(void*, float elapsed) {
    int offsetX = 0, offsetY = 0;
    unsigned state = STATE_NORMAL;
    if (!m_bVisible) {
        state = STATE_HIDDEN;
    } else if (!m_bEnabled) {
        state = STATE_DISABLED;
    } else if (m_bPressed) {
        state = STATE_PRESSED;
        offsetX = 1;
        offsetY = 2;
    } else if (m_bMouseOver) {
        state = STATE_MOUSEOVER;
        offsetX = -1;
        offsetY = -2;
    } else if (m_bHasFocus) {
        state = STATE_FOCUS;
    }
    const float rate = state == STATE_PRESSED ? 0.0f : 0.8f;
    RECT window = m_rcBoundingBox;
    OffsetRect(&window, offsetX, offsetY);
    for (int i = 0; i < 2; ++i) {   // background first, then the highlight layer
        CDXUTElement* element = m_Elements.m_pData[i];
        element->TextureColor.Blend(state, elapsed, rate);
        element->FontColor.Blend(state, elapsed, rate);
        m_pDialog->DrawSprite(element, &window);
        m_pDialog->CDXUTDialog::DrawText_(m_strText, element, &window, false, -1);
    }
}

void InjectDxutBasicControlsHooks() {
    RH_METHOD("DXUTBlendColor::Init", 0x10085D00, &dxut::DXUTBlendColor::InitImpl);
    RH_METHOD("DXUTBlendColor::Blend", 0x10085DB0, &dxut::DXUTBlendColor::Blend);
    RH_METHOD("CDXUTElement::SetTexture", 0x10085E80, &dxut::CDXUTElement::SetTexture);
    RH_METHOD("CDXUTElement::SetFont", 0x10085ED0, &dxut::CDXUTElement::SetFont);
    RH_METHOD("CDXUTElement::Refresh", 0x10085F00, &dxut::CDXUTElement::Refresh);
    RH_METHOD("CDXUTDialog::SetCallback", 0x100842B0, &dxut::CDXUTDialog::SetCallbackImpl);
    RH_METHOD("CDXUTDialog::SendEvent", 0x100842D0, &dxut::CDXUTDialog::SendEvent);
    RH_METHOD("CDXUTDialog::RequestFocus", 0x10084320, &dxut::CDXUTDialog::RequestFocusImpl);
    RH_METHOD("CDXUTDialog::SetBackgroundColors", 0x10084690, &dxut::CDXUTDialog::SetBackgroundColorsImpl);
    RH_FN("CDXUTDialog::ClearFocus", 0x100846F0, &dxut::CDXUTDialog::ClearFocus);
    RH_METHOD("CDXUTControl::CDXUTControl", 0x1008DB30, &dxut::CDXUTControl::Construct);
    RH_METHOD("CDXUTControl::~CDXUTControl", 0x1008DC70, &dxut::CDXUTControl::Destruct);
    RH_METHOD("CDXUTControl::ScalarDelete", 0x10090B10, &dxut::CDXUTControl::ScalarDelete);
    RH_METHOD("CDXUTControl::OnInit", 0x1008DB80, &dxut::CDXUTControl::OnInit);
    RH_METHOD("CDXUTControl::Refresh", 0x100873D0, &dxut::CDXUTControl::Refresh);
    RH_METHOD("CDXUTControl::Render", 0x1008DB90, &dxut::CDXUTControl::Render);
    RH_METHOD("CDXUTControl::MsgProc", 0x1008DBA0, &dxut::CDXUTControl::MsgProc);
    RH_METHOD("CDXUTControl::HandleKeyboard", 0x1008DBB0, &dxut::CDXUTControl::HandleKeyboard);
    RH_METHOD("CDXUTControl::HandleMouse", 0x1008DBC0, &dxut::CDXUTControl::HandleMouse);
    RH_METHOD("CDXUTControl::CanHaveFocus", 0x1008DBD0, &dxut::CDXUTControl::CanHaveFocus);
    RH_METHOD("CDXUTControl::OnFocusIn", 0x10083F40, &dxut::CDXUTControl::OnFocusIn);
    RH_METHOD("CDXUTControl::OnFocusOut", 0x10083F50, &dxut::CDXUTControl::OnFocusOut);
    RH_METHOD("CDXUTControl::OnMouseEnter", 0x1008DBE0, &dxut::CDXUTControl::OnMouseEnter);
    RH_METHOD("CDXUTControl::OnMouseLeave", 0x1008DBF0, &dxut::CDXUTControl::OnMouseLeave);
    RH_METHOD("CDXUTControl::OnHotkey", 0x1008DC00, &dxut::CDXUTControl::OnHotkey);
    RH_METHOD("CDXUTControl::ContainsPoint", 0x1008DC10, &dxut::CDXUTControl::ContainsPoint);
    RH_METHOD("CDXUTControl::SetEnabled", 0x1008DC30, &dxut::CDXUTControl::SetEnabled);
    RH_METHOD("CDXUTControl::GetEnabled", 0x1008DC40, &dxut::CDXUTControl::GetEnabled);
    RH_METHOD("CDXUTControl::SetVisible", 0x1008DC50, &dxut::CDXUTControl::SetVisible);
    RH_METHOD("CDXUTControl::GetVisible", 0x1008DC60, &dxut::CDXUTControl::GetVisible);
    RH_METHOD("CDXUTControl::SetTextColor", 0x100873B0, &dxut::CDXUTControl::SetTextColor);
    RH_METHOD("CDXUTControl::UpdateRects", 0x10084710, &dxut::CDXUTControl::UpdateRects);
    RH_METHOD("CDXUTStatic::CDXUTStatic", 0x1008DCC0, &dxut::CDXUTStatic::Construct);
    RH_METHOD("CDXUTStatic::~CDXUTStatic", 0x1008DD30, &dxut::CDXUTStatic::Destruct);
    RH_METHOD("CDXUTStatic::ScalarDelete", 0x10090B30, &dxut::CDXUTStatic::ScalarDelete);
    RH_METHOD("CDXUTStatic::Render", 0x1008DD40, &dxut::CDXUTStatic::Render);
    RH_METHOD("CDXUTStatic::ContainsPoint", 0x1008DD20, &dxut::CDXUTStatic::ContainsPoint);
    RH_METHOD("CDXUTStatic::SetText", 0x10087430, &dxut::CDXUTStatic::SetTextImpl);
    RH_METHOD("CDXUTButton::CDXUTButton", 0x1008DD90, &dxut::CDXUTButton::Construct);
    RH_METHOD("CDXUTButton::~CDXUTButton", 0x1008DE30, &dxut::CDXUTButton::Destruct);
    RH_METHOD("CDXUTButton::ScalarDelete", 0x10090B50, &dxut::CDXUTButton::ScalarDelete);
    RH_METHOD("CDXUTButton::Render", 0x1008DE40, &dxut::CDXUTButton::Render);
    RH_METHOD("CDXUTButton::HandleKeyboard", 0x10084740, &dxut::CDXUTButton::HandleKeyboard);
    RH_METHOD("CDXUTButton::HandleMouse", 0x100847A0, &dxut::CDXUTButton::HandleMouse);
    RH_METHOD("CDXUTButton::CanHaveFocus", 0x1008DDF0, &dxut::CDXUTButton::CanHaveFocus);
    RH_METHOD("CDXUTButton::OnHotkey", 0x1008DE10, &dxut::CDXUTButton::OnHotkey);
    RH_METHOD("CDXUTButton::ContainsPoint", 0x1008DDD0, &dxut::CDXUTButton::ContainsPoint);
}
