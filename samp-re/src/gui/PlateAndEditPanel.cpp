// Small GUI/D3D objects of samp.dll:
//   CLicensePlate (0x1026E8E8, 0x1006D040–0x1006D270): license plate textures: the text is drawn into a 128×32 render
//   target through ID3DXRenderToSurface and copied into a new 64×32 texture;
//   CObjectEditPanel (0x1026E89C, 0x10070F70–0x100713F9): the object editor's "Transform" panel: three sliders
//   (X/Y/Z) in the bottom right corner move the object by value × 0.001 per frame;
//   GetCursorRay 0x10073850: a ray from the camera through the cursor; SaveRenderTarget 0x100739F0: render target to PNG;
//   D3DXMATRIX::operator* 0x10073800; CRemotePlayer::GetHealth/GetArmour 0x10073830/0x10073840.
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/Pools.h"
#include "CChat.h"
#include "CFonts.h"
#include "CLicensePlate.h"
#include "CObjectEdit.h"
#include "CObjectEditPanel.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
template <typename R = long, typename... A> inline R VCall(void* obj, size_t off, A... a) {
    return (*reinterpret_cast<R(__stdcall***)(void*, A...)>(obj))[off / 4](obj, a...);
}
inline void Release(void* p) { VCall(p, 0x08); }
inline CFonts* Fonts() { return G<CFonts*>(0x1026E8E4); }
inline CObjectEdit* ObjEdit() { return G<CObjectEdit*>(0x1026E8A8); }
// D3DX9 through samp.dll's thunks.
inline void* MatrixMultiply(void* out, const void* a, const void* b) { return samp::Stdcall<void*>(0x100C652E, out, a, b); }
inline void* MatrixInverse(void* out, float* det, const void* m) { return samp::Stdcall<void*>(0x100C6534, out, det, m); }
inline long SaveSurfaceToFile(const char* file, int fmt, void* surf, void* pal, const RECT* r) {
    return samp::Stdcall<long>(0x100C653A, file, fmt, surf, pal, r);
}
inline long LoadSurfaceFromSurface(void* dst, void* dstPal, const RECT* dstRect, void* src, void* srcPal,
                                   const RECT* srcRect, uint32_t filter, uint32_t colorKey) {
    return samp::Stdcall<long>(0x100C6516, dst, dstPal, dstRect, src, srcPal, srcRect, filter, colorKey);
}
// DXUT: CDXUTDialog::AddSlider / GetControl / OnRender.
inline long AddSlider(void* dlg, int id, int x, int y, int w, int h, int min, int max, int value, int isDefault, void** out) {
    return samp::Thiscall<long>(0x10090810, dlg, id, x, y, w, h, min, max, value, isDefault, out);
}
inline dxut::CDXUTSlider* GetSlider(void* dlg, int id) { return samp::Thiscall<dxut::CDXUTSlider*>(0x10086B60, dlg, id, 5); }   // DXUT_CONTROL_SLIDER
inline void OnRender(void* dlg, float t) { samp::Thiscall<long>(0x100901D0, dlg, t); }
}

// ---- CLicensePlate ----
// 0x1006D040: releases the surfaces and textures (device lost/exit).
void CLicensePlate::Release() {
    for (void** p : {&m_pSurface, &m_pTexture, &m_pRenderToSurface, &m_pDefaultTexture}) {
        if (*p) {
            ::Release(*p);
            *p = nullptr;
        }
    }
}
// 0x1006D090: 128×32 render target in the screen format, its surface, and an ID3DXRenderToSurface with a D16 depth buffer.
void CLicensePlate::Init() {
    void* dev = m_pDevice;
    VCall(dev, 0x20, 0u, &m_displayMode[0]);   // GetDisplayMode
    if (dx::CreateTexture(m_pDevice, 0x80, 0x20, 1, 1, m_displayMode[3], 0, &m_pTexture) < 0) return;
    VCall(m_pTexture, 0x48, 0u, &m_pSurface);   // GetSurfaceLevel
    uint32_t desc[8];   // D3DSURFACE_DESC: +0 format, +0x18 width, +0x1C height
    VCall(m_pSurface, 0x30, static_cast<void*>(desc));
    dx::CreateRenderToSurface(m_pDevice, desc[6], desc[7], desc[0], 1, 0x50, &m_pRenderToSurface);
}
// 0x1006D110: a plate: dark blue text on a light background, 64×32 texture with auto-generated mips (linear filter).
void* CLicensePlate::Create(const char* text) {
    void* dev = m_pDevice;
    if (!dev || !Fonts() || !m_pRenderToSurface || !m_pTexture || !m_pSurface) return nullptr;
    void* tex = nullptr;
    if (dx::CreateTexture(dev, 0x40, 0x20, 1, 0, m_displayMode[3], 0, &tex) < 0) return nullptr;
    VCall(m_pRenderToSurface, 0x14, m_pSurface, static_cast<void*>(nullptr));   // BeginScene
    VCall(m_pDevice, 0xAC, 0u, static_cast<void*>(nullptr), 3u, 0xFFBEB6A8u, 1.0f, 0u);   // Clear
    Fonts()->DrawLabel(text, RECT{0, 3, 0x80, 0x20}, 0xEE444470);
    VCall(m_pRenderToSurface, 0x18, 0u);   // EndScene
    VCall(tex, 0x38, 2u);                 // SetAutoGenFilterType(LINEAR)
    void* dst = nullptr;
    VCall(tex, 0x48, 0u, &dst);
    LoadSurfaceFromSurface(dst, nullptr, nullptr, m_pSurface, nullptr, nullptr, 3, 0);
    ::Release(dst);
    return tex;
}
// 0x1006D240 — ctor(device).
CLicensePlate* CLicensePlate::Construct(void* device) {
    m_pDefaultTexture = nullptr;
    m_pSurface = nullptr;
    m_pTexture = nullptr;
    m_pRenderToSurface = nullptr;
    m_pDevice = device;
    Init();
    return this;
}

// ---- CObjectEditPanel ----
namespace objpanel {
// 0x10071120: the panel's event handler (does nothing).
int __stdcall OnEvent(int, int, void*) { return 0; }
}
CObjectEditPanel* CObjectEditPanel::Construct(void* device) {
    m_pDevice = device;
    m_pDialog = nullptr;
    m_bVisible = 0;
    m_width = 0x118;
    m_height = 0x96;
    m_sliderWidth = 0xD2;
    m_sliderHeight = 0x1E;
    m_nSliderStep = 0x26;
    return this;
}
// Three sliders, −100…100 (ids 30/32/34), filled with the color of their axis.
void CObjectEditPanel::SetDialog(dxut::CDXUTDialog* dlg) {
    m_pDialog = dlg;
    if (!dlg) return;
    static const int ids[3] = {0x1E, 0x20, 0x22};
    static const float rgb[3][3] = {{0.6f, 0.6f, 0.8f}, {0.8f, 0.6f, 0.6f}, {0.6f, 0.8f, 0.6f}};
    int y = 0xA;
    for (int i = 0; i < 3; ++i) {
        AddSlider(m_pDialog, ids[i], 0x32, y, m_sliderWidth, m_sliderHeight, -100, 100, 0, 0, nullptr);
        dxut::CDXUTSlider* slider = GetSlider(m_pDialog, ids[i]);
        slider->m_bCustomButtonColor = true;
        float* c = slider->m_buttonColor;
        c[0] = rgb[i][0];
        c[1] = rgb[i][1];
        c[2] = rgb[i][2];
        c[3] = 1.0f;
        y += m_nSliderStep;
    }
}
// Bottom right corner of the client area (5 from the right, 10 from the bottom).
void CObjectEditPanel::UpdatePosition() {
    dxut::CDXUTDialog* dlg = m_pDialog;
    dlg->m_width = m_width;
    dlg->m_height = m_height;
    RECT r;
    GetClientRect(Abs<HWND>(0xC97C1C), &r);
    int x = r.right - m_width - 5;
    int y = r.bottom - m_height - 10;
    m_x = x;
    m_y = y;
    m_pDialog->m_x = x;
    m_pDialog->m_y = y;
}
RECT* CObjectEditPanel::GetRect(RECT* out) {
    out->left = m_x;
    out->right = m_width + m_x;
    out->top = m_y;
    out->bottom = m_height + m_y;
    return out;
}
// "Transform" title, font height + 4.
void CObjectEditPanel::Show() {
    SIZE sz;
    Fonts()->MeasureText(&sz, reinterpret_cast<const char*>(samp::VA(0x100E6370)), 0);   // "Y"
    std::strcpy(m_pDialog->m_szCaption, reinterpret_cast<const char*>(samp::VA(0x100EA6DC)));   // "Transform"
    m_pDialog->m_bCaption = true;
    m_pDialog->m_nCaptionHeight = sz.cy + 4;
    m_pDialog->m_bVisible = true;
    UpdatePosition();
    m_bVisible = 1;
}
void CObjectEditPanel::Hide() {
    m_pDialog->m_bVisible = false;
    m_bVisible = 0;
}
// A non-zero slider moves the object along its axis by value × 0.001.
void CObjectEditPanel::ApplySliders() {
    if (!m_pDialog) return;
    static const int ids[3] = {0x1E, 0x20, 0x22};
    for (int axis = 0; axis < 3; ++axis) {
        int v = GetSlider(m_pDialog, ids[axis])->m_nValue;
        if (v) ObjEdit()->Move(axis, static_cast<float>(v) * 0.001f);
    }
}
// Axis icons (SAMPAUX3 from the editor) on the left of the sliders.
void CObjectEditPanel::DrawAxisIcons() {
    void* font = ObjEdit()->m_pIconFont;
    if (!font) return;
    static const uint32_t colors[3] = {0xFF9999CC, 0xFFCC9999, 0xFF99CC99};
    RECT r;
    r.left = m_x + 0x19;
    r.right = r.left + 1;
    r.top = m_pDialog->m_nCaptionHeight + m_y + 0x1E;
    r.bottom = r.top + 1;
    for (int axis = 0; axis < 3; ++axis) {
        if (axis) {
            r.top += m_nSliderStep;
            r.bottom = r.top + 1;
        }
        dx::DrawText(font, nullptr, ObjEdit()->GetAxisIcon(axis), 1, &r, 0x105, colors[axis]);
    }
}
void CObjectEditPanel::Draw() {
    if (!m_bVisible) return;
    ApplySliders();
    if (dxut::CDXUTDialog* dlg = m_pDialog) OnRender(dlg, 10.0f);
    DrawAxisIcons();
}

namespace d3dutil {
// 0x10073800: D3DXMATRIX::operator*(const D3DXMATRIX&) const (result through a hidden pointer).
struct Matrix {
    float m[16];
    Matrix* Mul(Matrix* out, const Matrix* rhs) {
        Matrix t;
        MatrixMultiply(&t, this, rhs);
        *out = t;
        return out;
    }
};
// 0x10073850: ray from the camera through the cursor: a point in view space from the back buffer size and samp's projection
// matrix (0x10140B00), then the inverse of (0x10140B40 × view 0x10140AC0). from is the camera position, to = from + dir × dist.
void __cdecl GetCursorRay(float dist, VECTOR* from, VECTOR* to) {
    void* bb = nullptr;
    VCall(G<void*>(0x1026E888), 0x48, 0u, 0u, 0u, &bb);   // GetBackBuffer
    uint32_t desc[8];
    VCall(bb, 0x30, static_cast<void*>(desc));   // GetDesc
    ::Release(bb);
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(Abs<HWND>(0xC97C1C), &pt);
    const float* proj = &G<float>(0x10140B00);
    float vx = static_cast<float>((static_cast<double>(pt.x) * 2.0 / static_cast<double>(desc[6]) - 1.0) / proj[0]);
    float vy = static_cast<float>(-((static_cast<double>(pt.y) * 2.0 / static_cast<double>(desc[7]) - 1.0) / proj[5]));
    float m[16], inv[16];
    MatrixMultiply(m, &G<float>(0x10140B40), &G<float>(0x10140AC0));
    MatrixInverse(inv, nullptr, m);
    to->X = vy * inv[4] + vx * inv[0] + inv[8];
    to->Y = vy * inv[5] + vx * inv[1] + inv[9];
    to->Z = vy * inv[6] + vx * inv[2] + inv[10];
    from->Y = inv[13];
    from->X = inv[12];
    from->Z = inv[14];
    to->X = dist * to->X + inv[12];
    to->Y = dist * to->Y + from->Y;
    to->Z = dist * to->Z + from->Z;
}
// 0x100739F0: saves the current render target (the GTA window area) as PNG. Error codes 1–4 tell which step failed (on an error
// the original doesn't release the surfaces).
int __cdecl SaveRenderTarget(void* dev, const char* file) {
    void* rt = nullptr;
    void* copy = nullptr;
    POINT pt{0, 0};
    ClientToScreen(Abs<HWND>(0xC97C1C), &pt);
    RECT r;
    GetClientRect(Abs<HWND>(0xC97C1C), &r);
    r.left += pt.x;
    r.right += pt.x;
    r.top += pt.y;
    r.bottom += pt.y;
    if (VCall(dev, 0x98, 0u, &rt) < 0) return 1;   // GetRenderTarget
    uint32_t desc[8];
    if (VCall(rt, 0x30, static_cast<void*>(desc)) < 0) return 2;
    if (VCall(dev, 0x90, desc[6], desc[7], desc[0], 2u, &copy, static_cast<void*>(nullptr)) < 0) return 3;   // SYSTEMMEM
    if (VCall(dev, 0x80, rt, copy) < 0) return 4;   // GetRenderTargetData
    SaveSurfaceToFile(file, 3, copy, nullptr, &r);
    ::Release(rt);
    ::Release(copy);
    return 0;
}
// 0x10073830 / 0x10073840: CRemotePlayer: health and armour.
struct RemoteHp : CRemotePlayer {
    float GetHealth() { return m_fHealth; }
    float GetArmour() { return m_fArmour; }
};
} // namespace d3dutil

void InjectPlateAndEditPanelHooks() {
    RH_METHOD("CLicensePlate::Release",         0x1006D040, &CLicensePlate::Release);
    RH_METHOD("CLicensePlate::Init",            0x1006D090, &CLicensePlate::Init);
    RH_METHOD("CLicensePlate::Create",          0x1006D110, &CLicensePlate::Create);
    RH_METHOD("CLicensePlate::CLicensePlate",   0x1006D240, &CLicensePlate::Construct);
    RH_METHOD("CLicensePlate::ReleaseThunk",    0x1006D270, &CLicensePlate::ReleaseThunk);
    RH_METHOD("CObjectEditPanel::CObjectEditPanel", 0x10070F70, &CObjectEditPanel::Construct);
    RH_METHOD("CObjectEditPanel::SetDialog",    0x10070FB0, &CObjectEditPanel::SetDialog);
    RH_FN("objpanel::OnEvent",                  0x10071120, &objpanel::OnEvent);
    RH_METHOD("CObjectEditPanel::UpdatePosition", 0x10071130, &CObjectEditPanel::UpdatePosition);
    RH_METHOD("CObjectEditPanel::GetRect",      0x10071190, &CObjectEditPanel::GetRect);
    RH_METHOD("CObjectEditPanel::Show",         0x100711C0, &CObjectEditPanel::Show);
    RH_METHOD("CObjectEditPanel::Hide",         0x10071230, &CObjectEditPanel::Hide);
    RH_METHOD("CObjectEditPanel::ApplySliders", 0x10071240, &CObjectEditPanel::ApplySliders);
    RH_METHOD("CObjectEditPanel::DrawAxisIcons",0x100712F0, &CObjectEditPanel::DrawAxisIcons);
    RH_METHOD("CObjectEditPanel::Draw",         0x100713D0, &CObjectEditPanel::Draw);
    RH_METHOD("D3DXMATRIX::operator*",          0x10073800, &d3dutil::Matrix::Mul);
    RH_METHOD("CRemotePlayer::GetHealthF",      0x10073830, &d3dutil::RemoteHp::GetHealth);
    RH_METHOD("CRemotePlayer::GetArmourF",      0x10073840, &d3dutil::RemoteHp::GetArmour);
    RH_FN("GetCursorRay",                       0x10073850, &d3dutil::GetCursorRay);
    RH_FN("d3dutil::SaveRenderTarget",          0x100739F0, &d3dutil::SaveRenderTarget);
}
