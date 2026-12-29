// DXUTgui: CDXUTDialog (creation, controls, focus, messages) and CDXUTControl::SetElement.
// Not rebuilt because nothing calls them: SetNextDialog 0x100846C0, GetDefaultElement 0x10086AE0, ClearRadioButtonGroup 0x10086C30,
// GetControlEnabled 0x10089AE0, SetControlEnabled 0x10089B00, ClearComboBox 0x1008C930, AddStatic 0x10090560, AddCheckBox 0x100906A0,
// AddRadioButton 0x10090750, AddListBox 0x100908C0, AddComboBox 0x10090A80.
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "DXUT.h"

namespace {
using dxut::VCall;
bool IsEnabled(dxut::CDXUTControl* c) { return VCall<bool, 0x3C>(c); }
void FocusIn(dxut::CDXUTControl* c) { VCall<void, 0x20>(c); }
void FocusOut(dxut::CDXUTControl* c) { VCall<void, 0x24>(c); }
void VUpdateRects(dxut::CDXUTControl* c) { VCall<void, 0x4C>(c); }
bool KeyboardFlag() { return dxut::DXUTGetKeyboardFlag(); }   // DXUTState +0x232

void Place(dxut::CDXUTControl* c, int x, int y, int width, int height) {
    c->m_x = x;
    c->m_y = y;
    VUpdateRects(c);
    c->m_width = width;
    c->m_height = height;
    VUpdateRects(c);
}
} // namespace

// ---- creation ----

dxut::CDXUTDialog* dxut::CDXUTDialog::ConstructImpl() {
    m_Textures = {};
    m_Fonts = {};
    m_Controls = {};
    m_DefaultElements = {};
    m_fTimeLastRefresh = 0.0;
    m_x = m_y = m_width = m_height = 0;
    m_pManager = nullptr;
    m_bVisible = true;
    m_bCaption = false;
    m_bMinimized = false;
    m_szCaption[0] = 0;
    m_nCaptionHeight = 18;
    m_colorTopLeft = m_colorTopRight = m_colorBottomLeft = m_colorBottomRight = 0;
    m_pCallbackEvent = nullptr;
    m_pCallbackEventUserContext = nullptr;
    m_pControlMouseOver = nullptr;
    m_pNextDialog = this;
    m_pPrevDialog = this;
    m_nDefaultControlID = 0xFFFF;
    m_bNonUserEvents = false;
    m_bKeyboardInput = false;
    m_bMouseInput = true;
    return this;
}

void dxut::CDXUTDialog::DestructImpl() {
    RemoveAllControls();
    m_Fonts.SetSize(0);
    m_Textures.SetSize(0);
    for (int i = 0; i < m_DefaultElements.m_nSize; ++i)
        if (DXUTElementHolder* holder = m_DefaultElements.m_pData[i]) samp::crt::Delete(holder);
    m_DefaultElements.SetSize(0);
    // array destructors
    m_DefaultElements.SetSize(0);
    m_Controls.SetSize(0);
    m_Fonts.SetSize(0);
    m_Textures.SetSize(0);
}

void dxut::CDXUTDialog::InitImpl(CDXUTDialogResourceManager* manager) {
    m_pManager = manager;
    InitDefaultElements();
}

void dxut::CDXUTDialog::Refresh() {
    if (ControlFocus()) FocusOut(ControlFocus());
    if (m_pControlMouseOver) VCall<void, 0x2C>(m_pControlMouseOver);   // OnMouseLeave
    ControlFocus() = nullptr;
    ControlPressed() = nullptr;
    m_pControlMouseOver = nullptr;
    for (int i = 0; i < m_Controls.m_nSize; ++i) VCall<void, 0x08>(m_Controls.m_pData[i]);
    if (m_bKeyboardInput) FocusDefaultControl();
}

void dxut::CDXUTDialog::RemoveAllControls() {
    if (ControlFocus() && ControlFocus()->m_pDialog == this) ControlFocus() = nullptr;
    if (ControlPressed() && ControlPressed()->m_pDialog == this) ControlPressed() = nullptr;
    m_pControlMouseOver = nullptr;
    for (int i = 0; i < m_Controls.m_nSize; ++i)
        if (CDXUTControl* control = m_Controls.m_pData[i]) VCall<void*, 0x00>(control, 1u);
    m_Controls.SetSize(0);
}

long dxut::CDXUTDialog::InitControl(CDXUTControl* control) {
    if (!control) return E_INVALIDARG;
    control->m_Index = m_Controls.m_nSize;
    for (int i = 0; i < m_DefaultElements.m_nSize; ++i) {
        const DXUTElementHolder* holder = m_DefaultElements.m_pData[i];
        if (holder->nControlType == control->m_Type) control->CDXUTControl::SetElement(holder->iElement, &holder->Element);
    }
    return S_OK;
}

long dxut::CDXUTDialog::AddControlImpl(CDXUTControl* control) {
    if (const long hr = InitControl(control); hr < 0) return hr;
    const long hr = m_Controls.Add(control);
    return hr < 0 ? hr : S_OK;
}

long dxut::CDXUTDialog::AddButtonImpl(int id, const char* text, int x, int y, int width, int height, unsigned hotkey,
                                      bool isDefault, CDXUTButton** out) {
    auto* button = static_cast<CDXUTButton*>(samp::crt::New(sizeof(CDXUTButton)));
    if (button) button = button->CDXUTButton::Construct(this);
    if (out) *out = button;
    if (!button) return E_OUTOFMEMORY;
    if (const long hr = AddControl(button); hr < 0) return hr;
    button->m_ID = id;
    button->CDXUTStatic::SetText(text);
    Place(button, x, y, width, height);
    button->m_nHotkey = hotkey;
    button->m_bIsDefault = isDefault;
    return S_OK;
}

long dxut::CDXUTDialog::AddSliderImpl(int id, int x, int y, int width, int height, int min, int max, int value, bool isDefault, CDXUTSlider** out) {
    auto* slider = static_cast<CDXUTSlider*>(samp::crt::New(sizeof(CDXUTSlider)));
    if (slider) slider = slider->CDXUTSlider::Construct(this);
    if (out) *out = slider;
    if (!slider) return E_OUTOFMEMORY;
    if (const long hr = AddControl(slider); hr < 0) return hr;
    slider->m_ID = id;
    Place(slider, x, y, width, height);
    slider->m_bIsDefault = isDefault;
    slider->SetRange(min, max);
    slider->SetValueInternal(value, false);
    return S_OK;
}

long dxut::CDXUTDialog::AddEditBoxImpl(int id, const char* text, int x, int y, int width, int height, bool isDefault, CDXUTEditBox** out) {
    auto* edit = static_cast<CDXUTIMEEditBox*>(samp::crt::New(sizeof(CDXUTIMEEditBox)));
    if (edit) edit = edit->Construct(this);
    if (out) *out = edit;
    if (!edit) return E_OUTOFMEMORY;
    if (const long hr = AddControl(edit); hr < 0) return hr;
    edit->m_ID = id;
    Place(edit, x, y, width, height);
    edit->m_bIsDefault = isDefault;
    if (text) edit->SetText(text, false);
    return S_OK;
}

// ---- finding controls, focus ----

dxut::CDXUTControl* dxut::CDXUTDialog::GetControl(int id) {
    for (int i = 0; i < m_Controls.m_nSize; ++i)
        if (m_Controls.m_pData[i]->m_ID == id) return m_Controls.m_pData[i];
    return nullptr;
}

dxut::CDXUTControl* dxut::CDXUTDialog::GetControlOfTypeImpl(int id, int type) {
    for (int i = 0; i < m_Controls.m_nSize; ++i)
        if (m_Controls.m_pData[i]->m_ID == id && m_Controls.m_pData[i]->m_Type == type) return m_Controls.m_pData[i];
    return nullptr;
}

dxut::CDXUTControl* dxut::CDXUTDialog::GetControlAtPoint(POINT pt) {
    for (int i = 0; i < m_Controls.m_nSize; ++i) {
        CDXUTControl* control = m_Controls.m_pData[i];
        if (control && control->VContainsPoint(pt) && IsEnabled(control) && VCall<bool, 0x44>(control)) return control;
    }
    return nullptr;
}

void dxut::CDXUTDialog::OnMouseMove(POINT pt) {
    CDXUTControl* control = GetControlAtPoint(pt);
    if (control == m_pControlMouseOver) return;
    if (m_pControlMouseOver) VCall<void, 0x2C>(m_pControlMouseOver);   // OnMouseLeave
    m_pControlMouseOver = control;
    if (control) VCall<void, 0x28>(control);   // OnMouseEnter
}

dxut::CDXUTControl* __cdecl dxut::CDXUTDialog::GetNextControl(CDXUTControl* control) {
    int index = static_cast<int>(control->m_Index) + 1;
    CDXUTDialog* dialog = control->m_pDialog;
    if (index >= dialog->m_Controls.m_nSize) {
        index = 0;
        do dialog = dialog->m_pNextDialog; while (dialog->m_Controls.m_nSize <= 0);
    }
    return dialog->m_Controls.m_pData[index];
}

dxut::CDXUTControl* __cdecl dxut::CDXUTDialog::GetPrevControl(CDXUTControl* control) {
    int index = static_cast<int>(control->m_Index) - 1;
    CDXUTDialog* dialog = control->m_pDialog;
    while (index < 0) {
        dialog = dialog->m_pPrevDialog;
        if (!dialog) dialog = control->m_pDialog;
        index = dialog->m_Controls.m_nSize - 1;
    }
    return dialog->m_Controls.m_pData[index];
}

void dxut::CDXUTDialog::FocusDefaultControl() {
    for (int i = 0; i < m_Controls.m_nSize; ++i) {
        CDXUTControl* control = m_Controls.m_pData[i];
        if (!control->m_bIsDefault) continue;
        ClearFocus();
        ControlFocus() = control;
        FocusIn(control);
        return;
    }
}

bool dxut::CDXUTDialog::OnCycleFocus(bool forward) {
    if (!ControlFocus() || ControlFocus()->m_pDialog != this) return false;
    CDXUTControl* control = ControlFocus();
    for (int i = 0; i < 0xFFFF; ++i) {
        control = forward ? GetNextControl(control) : GetPrevControl(control);
        if (control == ControlFocus()) return true;   // went all the way around
        if (!control->m_pDialog->m_bKeyboardInput || !VCall<bool, 0x1C>(control)) continue;   // CanHaveFocus
        FocusOut(ControlFocus());
        ControlFocus() = control;
        FocusIn(control);
        return true;
    }
    return false;
}

// ---- messages ----

bool dxut::CDXUTDialog::MsgProcImpl(HWND, unsigned msg, WPARAM wParam, LPARAM lParam) {
    if (!m_bVisible) return false;
    // SA-MP change: a click or a key press turns keyboard navigation back on if the DXUT state allows it.
    if (KeyboardFlag() && (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK || msg == WM_KEYDOWN)) m_bKeyboardInput = true;
    if (m_bMinimized) return false;

    const auto ownsFocus = [this] { return ControlFocus() && ControlFocus()->m_pDialog == this; };
    if (ownsFocus() && IsEnabled(ControlFocus()) && VCall<bool, 0x10>(ControlFocus(), msg, wParam, lParam)) return true;

    switch (msg) {
    case WM_MOVE:
    case WM_SIZE:
        OnMouseMove({-1, -1});
        break;
    case WM_ACTIVATEAPP:
        if (ownsFocus() && IsEnabled(ControlFocus())) {
            if (wParam) FocusIn(ControlFocus());
            else FocusOut(ControlFocus());
        }
        break;
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP: {
        if (ownsFocus() && IsEnabled(ControlFocus()) && VCall<bool, 0x14>(ControlFocus(), msg, wParam, lParam)) return true;   // HandleKeyboard
        if (msg != WM_KEYDOWN) break;
        CDXUTControl* focus = ControlFocus();
        if (!focus || (focus->m_Type != CONTROL_EDITBOX && focus->m_Type != CONTROL_IMEEDITBOX)) {
            for (int i = 0; i < m_Controls.m_nSize; ++i) {
                CDXUTControl* control = m_Controls.m_pData[i];
                if (control->m_nHotkey == wParam) {
                    VCall<void, 0x30>(control);   // OnHotkey
                    return true;
                }
            }
        }
        if (!m_bKeyboardInput) break;
        switch (wParam) {
        case VK_RIGHT:
        case VK_DOWN:
            if (focus) return OnCycleFocus(true);
            break;
        case VK_LEFT:
        case VK_UP:
            if (focus) return OnCycleFocus(false);
            break;
        case VK_TAB:
            if (!focus) {
                FocusDefaultControl();
                return true;
            }
            return OnCycleFocus((GetAsyncKeyState(VK_SHIFT) & 0x8000) == 0);
        }
        break;
    }
    default: {
        if (msg < WM_MOUSEMOVE || msg > 0x20C || !m_bMouseInput) break;   // up to WM_XBUTTONUP
        POINT pt = {static_cast<short>(LOWORD(lParam)) - m_x, static_cast<short>(HIWORD(lParam)) - m_y};
        if (m_bCaption) pt.y -= m_nCaptionHeight;
        if (ownsFocus() && IsEnabled(ControlFocus()) && VCall<bool, 0x18>(ControlFocus(), msg, pt, wParam, lParam)) return true;   // HandleMouse
        CDXUTControl* control = GetControlAtPoint(pt);
        if (control && IsEnabled(control)) {
            if (VCall<bool, 0x18>(control, msg, pt, wParam, lParam)) return true;
        } else if (msg == WM_LBUTTONDOWN) {   // clicking outside the controls clears the focus
            if (ownsFocus()) {
                FocusOut(ControlFocus());
                ControlFocus() = nullptr;
            }
            break;
        }
        if (msg == WM_MOUSEMOVE) OnMouseMove(pt);
        break;
    }
    }
    return false;
}

// ---- fonts, textures, default elements ----

dxut::DXUTFontNode* dxut::CDXUTDialog::GetFontImpl(unsigned index) {
    return m_pManager ? m_pManager->m_FontCache.m_pData[m_Fonts.m_pData[index]] : nullptr;
}

dxut::DXUTTextureNode* dxut::CDXUTDialog::GetTexture(unsigned index) {
    return m_pManager ? m_pManager->m_TextureCache.m_pData[m_Textures.m_pData[index]] : nullptr;
}

long dxut::CDXUTDialog::SetFont(unsigned index, const char* face, int height, int weight) {
    if (static_cast<unsigned>(m_Fonts.m_nSize) <= index)
        for (unsigned i = index - m_Fonts.m_nSize + 1; i; --i) m_Fonts.Add(-1);
    m_Fonts.SetAt(index, m_pManager->CDXUTDialogResourceManager::AddFont(face, height, weight));
    return S_OK;
}

long dxut::CDXUTDialog::SetTexture(unsigned index, const char* filename) {
    if (static_cast<unsigned>(m_Textures.m_nSize) <= index)
        for (unsigned i = index - m_Textures.m_nSize + 1; i; --i) m_Textures.Add(-1);
    m_Textures.SetAt(index, m_pManager->CDXUTDialogResourceManager::AddTexture(filename));
    return S_OK;
}

long dxut::CDXUTDialog::SetDefaultElement(int controlType, unsigned element, const CDXUTElement* value) {
    for (int i = 0; i < m_DefaultElements.m_nSize; ++i) {
        DXUTElementHolder* holder = m_DefaultElements.m_pData[i];
        if (holder->nControlType == controlType && holder->iElement == element) {
            holder->Element = *value;
            return S_OK;
        }
    }
    auto* holder = static_cast<DXUTElementHolder*>(samp::crt::New(sizeof(DXUTElementHolder)));
    if (!holder) return E_OUTOFMEMORY;
    holder->nControlType = controlType;
    holder->iElement = element;
    holder->Element = *value;
    m_DefaultElements.Add(holder);
    return S_OK;
}

long dxut::CDXUTControl::SetElement(unsigned element, const CDXUTElement* value) {
    if (!value) return E_INVALIDARG;
    for (unsigned i = m_Elements.m_nSize; i <= element; ++i) {
        auto* created = static_cast<CDXUTElement*>(samp::crt::New(sizeof(CDXUTElement)));
        if (!created) return E_OUTOFMEMORY;
        if (const long hr = m_Elements.Add(created); hr < 0) {
            samp::crt::Delete(created);
            return hr;
        }
    }
    *m_Elements.m_pData[element] = *value;
    return S_OK;
}

void InjectDxutDialogHooks() {
    RH_METHOD("CDXUTDialog::CDXUTDialog", 0x1008C450, &dxut::CDXUTDialog::ConstructImpl);
    RH_METHOD("CDXUTDialog::~CDXUTDialog", 0x1008C520, &dxut::CDXUTDialog::DestructImpl);
    RH_METHOD("CDXUTDialog::Init", 0x100901B0, &dxut::CDXUTDialog::InitImpl);
    RH_METHOD("CDXUTDialog::Refresh", 0x100895C0, &dxut::CDXUTDialog::Refresh);
    RH_METHOD("CDXUTDialog::MsgProc", 0x10089770, &dxut::CDXUTDialog::MsgProcImpl);
    RH_METHOD("CDXUTDialog::RemoveAllControls", 0x1008BEC0, &dxut::CDXUTDialog::RemoveAllControls);
    RH_METHOD("CDXUTDialog::InitControl", 0x1008BF40, &dxut::CDXUTDialog::InitControl);
    RH_METHOD("CDXUTDialog::AddControl", 0x1008BFB0, &dxut::CDXUTDialog::AddControlImpl);
    RH_METHOD("CDXUTDialog::AddButton", 0x10090600, &dxut::CDXUTDialog::AddButtonImpl);
    RH_METHOD("CDXUTDialog::AddSlider", 0x10090810, &dxut::CDXUTDialog::AddSliderImpl);
    RH_METHOD("CDXUTDialog::AddEditBox", 0x100909A0, &dxut::CDXUTDialog::AddEditBoxImpl);
    RH_METHOD("CDXUTDialog::GetControl", 0x10086B30, &dxut::CDXUTDialog::GetControl);
    RH_METHOD("CDXUTDialog::GetControlOfType", 0x10086B60, &dxut::CDXUTDialog::GetControlOfTypeImpl);
    RH_METHOD("CDXUTDialog::GetControlAtPoint", 0x10086A10, &dxut::CDXUTDialog::GetControlAtPoint);
    RH_METHOD("CDXUTDialog::OnMouseMove", 0x10086A90, &dxut::CDXUTDialog::OnMouseMove);
    RH_METHOD("CDXUTDialog::FocusDefaultControl", 0x10087250, &dxut::CDXUTDialog::FocusDefaultControl);
    RH_METHOD("CDXUTDialog::OnCycleFocus", 0x10087290, &dxut::CDXUTDialog::OnCycleFocus);
    RH_FN("CDXUTDialog::GetNextControl", 0x10086BA0, &dxut::CDXUTDialog::GetNextControl);
    RH_FN("CDXUTDialog::GetPrevControl", 0x10086BF0, &dxut::CDXUTDialog::GetPrevControl);
    RH_METHOD("CDXUTDialog::GetFont", 0x100869B0, &dxut::CDXUTDialog::GetFontImpl);
    RH_METHOD("CDXUTDialog::GetTexture", 0x100869E0, &dxut::CDXUTDialog::GetTexture);
    RH_METHOD("CDXUTDialog::SetFont", 0x1008C8C0, &dxut::CDXUTDialog::SetFont);
    RH_METHOD("CDXUTDialog::SetTexture", 0x10089700, &dxut::CDXUTDialog::SetTexture);
    RH_METHOD("CDXUTDialog::SetDefaultElement", 0x10089B20, &dxut::CDXUTDialog::SetDefaultElement);
    RH_METHOD("CDXUTControl::SetElement", 0x10089BC0, &dxut::CDXUTControl::SetElement);
}
