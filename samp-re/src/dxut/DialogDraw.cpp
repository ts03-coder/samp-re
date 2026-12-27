// DXUTgui: drawing CDXUTDialog and the default look of its controls (coordinates in sampgui.png).
// Not rebuilt because nothing calls them: DrawPolyLine 0x10084560, the ANSI CalcTextRect 0x10086F50.
#include <cstring>
#include "../core/Hook.h"
#include "DXUT.h"

namespace {
using dxut::ComCall;
using dxut::VCall;

struct Vertex {   // D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1
    float x, y, z, rhw;
    uint32_t color;
    float tu, tv;
};
VALIDATE_SIZE(Vertex, 0x1C);

struct Matrix { float m[4][4]; };

// _ftol2: the low 32 bits of a 64-bit result, NaN gives 0.
int Ftol(double v) { return static_cast<int>(static_cast<int64_t>(v)); }

uint32_t Channel(float c) {
    if (c >= 1.0f) return 0xFF;
    if (c <= 0.0f) return 0;
    return Ftol(static_cast<double>(c) * 255.0 + 0.5);
}

// D3DXCOLOR::operator DWORD
uint32_t ToArgb(const float* c) {
    const uint32_t r = Channel(c[0]), g = Channel(c[1]), b = Channel(c[2]), a = Channel(c[3]);
    return (((a << 8 | r) << 8 | g) << 8) | b;
}

RECT ToScreen(const dxut::CDXUTDialog* d, const RECT* rect) {
    RECT rc = *rect;
    OffsetRect(&rc, d->m_x, d->m_y);
    if (d->m_bCaption) OffsetRect(&rc, 0, d->m_nCaptionHeight);
    return rc;
}

void SetTransform(void* sprite, const Matrix* m) { ComCall<long, 0x14>(sprite, m); }
void SetRenderState(void* device, unsigned state, unsigned value) { ComCall<long, 0xE4>(device, state, value); }
void SetStage(void* device, unsigned type, unsigned value) { ComCall<long, 0x10C>(device, 0u, type, value); }   // SetTextureStageState(0, …)
void SetFvf(void* device) { ComCall<long, 0x164>(device, samp::Var<uint32_t>(0x10102BF8)); }
void DrawQuad(void* device, const Vertex* v) { ComCall<long, 0x14C>(device, 6u, 2u, v, sizeof(Vertex)); }   // DrawPrimitiveUP(D3DPT_TRIANGLEFAN)

// ID3DXFont: +0x38 DrawTextA, +0x3C DrawTextW
template <size_t Off, class Ch>
long FontDraw(void* font, void* sprite, const Ch* text, int count, RECT* rect, uint32_t format, uint32_t color) {
    return ComCall<long, Off>(font, sprite, text, count, rect, format, color);
}

template <size_t Off, class Ch>
long DrawTextImpl(dxut::CDXUTDialog* d, const Ch* text, dxut::CDXUTElement* element, const RECT* dest, bool shadow, int count) {
    const float* color = element->FontColor.Current;
    if (color[3] == 0.0f) return S_OK;
    RECT screen = ToScreen(d, dest);
    const Matrix identity = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    SetTransform(d->m_pManager->m_pSprite, &identity);
    dxut::DXUTFontNode* node = d->GetFont(element->iFont);
    long hr = S_OK;
    if (shadow) {
        RECT rc = screen;
        OffsetRect(&rc, 1, 1);
        if (node->pFont) {
            const uint32_t black = static_cast<uint32_t>(Ftol(static_cast<double>(color[3]) * 255.0)) << 24;
            hr = FontDraw<Off>(node->pFont, d->m_pManager->m_pSprite, text, count, &rc, element->dwTextFormat, black);
            if (hr < 0) return hr;
        } else {
            d->m_pManager->CreateFont_(element->iFont);   // same as the original: this is the dialog's font index, not the manager's cache index
        }
    }
    if (node->pFont) hr = FontDraw<Off>(node->pFont, d->m_pManager->m_pSprite, text, count, &screen, element->dwTextFormat, ToArgb(color));
    else d->m_pManager->CreateFont_(element->iFont);
    return hr < 0 ? hr : S_OK;
}
} // namespace

long dxut::CDXUTDialog::DrawRect(const RECT* rect, uint32_t color) {
    const RECT rc = ToScreen(this, rect);
    const float left = static_cast<float>(rc.left - 0.5), top = static_cast<float>(rc.top - 0.5);
    const float right = static_cast<float>(rc.right - 0.5), bottom = static_cast<float>(rc.bottom - 0.5);
    const Vertex vertices[4] = {
        {left, top, 0.5f, 1.0f, color, 0, 0},
        {right, top, 0.5f, 1.0f, color, 0, 0},
        {right, bottom, 0.5f, 1.0f, color, 0, 0},
        {left, bottom, 0.5f, 1.0f, color, 0, 0},
    };
    void* device = m_pManager->m_pd3dDevice;
    ComCall<long, 0x28>(m_pManager->m_pSprite);   // Flush: the buffered sprites must be drawn before the rectangle
    void* decl = nullptr;
    ComCall<long, 0x160>(device, &decl);   // GetVertexDeclaration
    SetFvf(device);
    SetStage(device, 1, 3);   // COLOROP, ALPHAOP = SELECTARG2 (vertex color)
    SetStage(device, 4, 3);
    DrawQuad(device, vertices);
    SetStage(device, 1, 4);   // MODULATE
    SetStage(device, 4, 4);
    ComCall<long, 0x15C>(device, decl);   // SetVertexDeclaration
    ComCall<unsigned long, 0x08>(decl);
    return S_OK;
}

long dxut::CDXUTDialog::DrawSprite(CDXUTElement* element, const RECT* dest) {
    if (element->TextureColor.Current[3] == 0.0f) return S_OK;
    const RECT texture = element->rcTexture;
    const RECT screen = ToScreen(this, dest);
    DXUTTextureNode* node = GetTexture(element->iTexture);
    if (!node) return E_FAIL;
    const float scaleX = static_cast<float>(static_cast<double>(screen.right - screen.left) / (texture.right - texture.left));
    const float scaleY = static_cast<float>(static_cast<double>(screen.bottom - screen.top) / (texture.bottom - texture.top));
    Matrix transform;
    samp::Stdcall<void*>(0x100C6546, &transform, scaleX, scaleY, 1.0f);   // D3DXMatrixScaling
    SetTransform(m_pManager->m_pSprite, &transform);
    const float position[3] = {static_cast<float>(static_cast<double>(screen.left) / scaleX),
                               static_cast<float>(static_cast<double>(screen.top) / scaleY), 0.0f};
    return ComCall<long, 0x24>(m_pManager->m_pSprite, node->pTexture, &texture, nullptr, &position[0], ToArgb(element->TextureColor.Current));
}

long dxut::CDXUTDialog::DrawText_(const char* text, CDXUTElement* element, const RECT* dest, bool shadow, int count) {
    return DrawTextImpl<0x38>(this, text, element, dest, shadow, count);
}

long dxut::CDXUTDialog::DrawTextWide(const wchar_t* text, CDXUTElement* element, const RECT* dest, bool shadow, int count) {
    return DrawTextImpl<0x3C>(this, text, element, dest, shadow, count);
}

long dxut::CDXUTDialog::CalcTextRectWide(const wchar_t* text, CDXUTElement* element, RECT* dest, int count) {
    DXUTFontNode* node = GetFont(element->iFont);
    if (!node) return E_FAIL;
    const long hr = FontDraw<0x3C>(node->pFont, nullptr, text, count, dest, element->dwTextFormat | DT_CALCRECT, ToArgb(element->FontColor.Current));
    return hr < 0 ? hr : S_OK;
}

long dxut::CDXUTDialog::OnRender(float elapsed) {
    if (m_fTimeLastRefresh < TimeRefresh()) {
        m_fTimeLastRefresh = DXUTGetTime();
        Refresh();
    }
    if (!m_bVisible) return S_OK;

    const float left = static_cast<float>(m_x), top = static_cast<float>(m_y);
    const float right = static_cast<float>(static_cast<double>(m_x) + m_width), bottom = static_cast<float>(static_cast<double>(m_y) + m_height);
    const Vertex vertices[4] = {
        {left, top, 0.5f, 1.0f, m_colorTopLeft, 0.0f, 0.5f},
        {right, top, 0.5f, 1.0f, m_colorTopRight, 1.0f, 0.5f},
        {right, bottom, 0.5f, 1.0f, m_colorBottomRight, 1.0f, 1.0f},
        {left, bottom, 0.5f, 1.0f, m_colorBottomLeft, 0.0f, 1.0f},
    };
    void* device = m_pManager->m_pd3dDevice;
    ComCall<long, 0x10>(m_pManager->m_pStateBlock);     // Capture
    ComCall<long, 0x20>(m_pManager->m_pSprite, 1u);     // Begin(D3DXSPRITE_DONOTSAVESTATE)

    SetRenderState(device, 27, 1);   // ALPHABLENDENABLE
    SetRenderState(device, 19, 5);   // SRCBLEND = SRCALPHA
    SetRenderState(device, 20, 6);   // DESTBLEND = INVSRCALPHA
    SetRenderState(device, 15, 0);   // ALPHATESTENABLE
    SetStage(device, 1, 3);          // COLOROP = SELECTARG2
    SetStage(device, 3, 0);          // COLORARG2 = DIFFUSE
    SetStage(device, 4, 2);          // ALPHAOP = SELECTARG1
    SetStage(device, 5, 0);          // ALPHAARG1 = DIFFUSE
    ComCall<long, 0x170>(device, nullptr);   // SetVertexShader
    ComCall<long, 0x1AC>(device, nullptr);   // SetPixelShader
    SetRenderState(device, 7, 0);    // ZENABLE
    if (!m_bMinimized) {
        SetFvf(device);
        DrawQuad(device, vertices);
    }
    SetStage(device, 1, 4);          // COLOROP = MODULATE
    SetStage(device, 2, 2);          // COLORARG1 = TEXTURE
    SetStage(device, 3, 0);
    SetStage(device, 4, 4);          // ALPHAOP = MODULATE
    SetStage(device, 5, 2);          // ALPHAARG1 = TEXTURE
    SetStage(device, 6, 0);          // ALPHAARG2 = DIFFUSE
    ComCall<long, 0x114>(device, 0u, 6u, 2u);   // SetSamplerState(0, MINFILTER, LINEAR)
    ComCall<long, 0x104>(device, 0u, GetTexture(0)->pTexture);

    if (m_bCaption) {
        RECT rc = {0, -m_nCaptionHeight, m_width, 0};
        DrawSprite(&m_CapElement, &rc);
        rc.left += 5;
        char text[0x100];
        StringCchCopyA_(text, sizeof text, m_szCaption);
        DrawText_(text, &m_CapElement, &rc, false, -1);
    }
    if (!m_bMinimized) {
        for (int i = 0; i < m_Controls.m_nSize; ++i) {   // the focused control is drawn last, on top
            CDXUTControl* control = m_Controls.m_pData[i];
            if (control != ControlFocus()) VCall<void, 0x0C>(control, device, elapsed);
        }
        if (ControlFocus() && ControlFocus()->m_pDialog == this) VCall<void, 0x0C>(ControlFocus(), device, elapsed);
    }
    ComCall<long, 0x2C>(m_pManager->m_pSprite);         // End
    ComCall<long, 0x14>(m_pManager->m_pStateBlock);     // Apply
    return S_OK;
}

// ---- default look ----

// SA-MP change: fonts 0 and 1 come from the game settings, and the second one is 2 points smaller.
void dxut::CDXUTDialog::SetFonts() {
    const int size = samp::Cdecl<int>(0x100C5BB0);     // game::GetLargeFontSize
    const int weight = samp::Cdecl<int>(0x100C5BD0);   // game::GetFontWeight
    SetFont(0, samp::Cdecl<const char*>(0x100C5C00), size, weight);   // game::GetFontFace
    SetFont(1, samp::Cdecl<const char*>(0x100C5C00), size - 2, weight);
}

// One CDXUTElement is reused for every control: whatever a step doesn't set (font, Current) carries over to the next one.
void dxut::CDXUTDialog::InitDefaultElements() {
    constexpr uint32_t kWhite = 0xFFFFFFFF, kGrey = 0xC8808080, kRed = 0xFFB92228, kBlue = 0xFF95B0D0;
    constexpr uint32_t kWhite200 = 0xC8FFFFFF, kWhite150 = 0x96FFFFFF, kDisabledText = 0xC8C8C8C8;
    CDXUTElement e = {};   // uninitialized in the original; it only affects the texture part of the Static element, which nobody reads
    uint32_t* tex = e.TextureColor.States;
    uint32_t* font = e.FontColor.States;
    const auto image = [&e](int left, int top, int right, int bottom, uint32_t color = 0xFFFFFFFF) {
        RECT rc;
        SetRect(&rc, left, top, right, bottom);
        e.CDXUTElement::SetTexture(0, &rc, color);
    };

    SetTexture(0, "sampgui.png");
    SetFonts();

    // Title bar
    m_CapElement.CDXUTElement::SetFont(1, kWhite, DT_VCENTER | DT_CENTER);
    RECT rc;
    SetRect(&rc, 17, 269, 241, 287);
    m_CapElement.CDXUTElement::SetTexture(0, &rc, kWhite);
    m_CapElement.TextureColor.States[STATE_NORMAL] = 0xC80A0A0A;
    m_CapElement.FontColor.States[STATE_NORMAL] = 0xFFD2D2D2;
    m_CapElement.CDXUTElement::SetFont(1, 0xFFD2D2D2, DT_VCENTER);
    m_CapElement.TextureColor.DXUTBlendColor::Blend(STATE_NORMAL, 10.0f, 0.7f);
    m_CapElement.FontColor.DXUTBlendColor::Blend(STATE_NORMAL, 10.0f, 0.7f);

    // Static
    e.CDXUTElement::SetFont(1, kWhite, DT_VCENTER | DT_CENTER);
    e.CDXUTElement::SetFont(1, 0xFFBEBEBE, DT_VCENTER | DT_EXPANDTABS);
    font[STATE_DISABLED] = kDisabledText;
    SetDefaultElement(CONTROL_STATIC, 0, &e);

    // Button: background, fill
    image(0, 0, 136, 54);
    e.CDXUTElement::SetFont(0, kWhite, DT_VCENTER | DT_CENTER);
    tex[STATE_NORMAL] = kWhite200;
    tex[STATE_PRESSED] = kBlue;
    tex[STATE_MOUSEOVER] = kRed;
    font[STATE_MOUSEOVER] = kWhite;
    font[STATE_NORMAL] = 0xFFC8C8C8;
    SetDefaultElement(CONTROL_BUTTON, 0, &e);
    image(0, 0, 136, 54, 0x00FFFFFF);
    tex[STATE_MOUSEOVER] = kRed;
    tex[STATE_PRESSED] = 0x3C505050;
    tex[STATE_FOCUS] = kWhite200;
    SetDefaultElement(CONTROL_BUTTON, 1, &e);

    // CheckBox: box, check mark
    image(0, 54, 27, 81);
    e.CDXUTElement::SetFont(0, kWhite, DT_VCENTER);
    font[STATE_DISABLED] = kDisabledText;
    tex[STATE_NORMAL] = kWhite150;
    tex[STATE_FOCUS] = kWhite200;
    tex[STATE_PRESSED] = kWhite;
    SetDefaultElement(CONTROL_CHECKBOX, 0, &e);
    image(27, 54, 54, 81);
    SetDefaultElement(CONTROL_CHECKBOX, 1, &e);

    // RadioButton
    image(54, 54, 81, 81);
    e.CDXUTElement::SetFont(0, kWhite, DT_VCENTER);
    font[STATE_DISABLED] = kDisabledText;
    tex[STATE_NORMAL] = kWhite150;
    tex[STATE_FOCUS] = kWhite200;
    tex[STATE_PRESSED] = kWhite;
    SetDefaultElement(CONTROL_RADIOBUTTON, 0, &e);
    image(81, 54, 108, 81);
    SetDefaultElement(CONTROL_RADIOBUTTON, 1, &e);

    // ComboBox: field, button, list, selection
    image(7, 81, 247, 123);
    e.CDXUTElement::SetFont(0, kWhite, DT_VCENTER | DT_CENTER);
    tex[STATE_NORMAL] = kWhite200;
    tex[STATE_MOUSEOVER] = kRed;
    tex[STATE_FOCUS] = kRed;
    tex[STATE_DISABLED] = 0x46C8C8C8;
    font[STATE_MOUSEOVER] = kWhite;
    font[STATE_PRESSED] = 0xFF000000;
    font[STATE_DISABLED] = kDisabledText;
    SetDefaultElement(CONTROL_COMBOBOX, 0, &e);
    image(272, 0, 325, 49);
    tex[STATE_NORMAL] = kWhite200;
    tex[STATE_PRESSED] = 0xFF969696;
    tex[STATE_FOCUS] = 0xFF969696;
    tex[STATE_DISABLED] = 0x46FFFFFF;
    SetDefaultElement(CONTROL_COMBOBOX, 1, &e);
    image(7, 123, 241, 265);
    e.CDXUTElement::SetFont(0, kWhite, DT_LEFT);
    e.TextureColor.DXUTBlendColor::Init(kRed, kGrey, 0);
    SetDefaultElement(CONTROL_COMBOBOX, 2, &e);
    image(7, 266, 241, 289);
    e.CDXUTElement::SetFont(0, kWhite, DT_LEFT);
    e.TextureColor.DXUTBlendColor::Init(0xFFC8C8C8, kGrey, 0);
    SetDefaultElement(CONTROL_COMBOBOX, 3, &e);

    // Slider: track, thumb
    image(1, 290, 280, 331);
    tex[STATE_NORMAL] = kWhite150;
    tex[STATE_FOCUS] = kWhite200;
    tex[STATE_DISABLED] = 0x46FFFFFF;
    SetDefaultElement(CONTROL_SLIDER, 0, &e);
    image(54, 54, 81, 81);
    e.TextureColor.DXUTBlendColor::Init(kRed, kBlue, 0);
    tex[STATE_MOUSEOVER] = 0xFFF0F0F0;
    tex[STATE_PRESSED] = kRed;
    tex[STATE_FOCUS] = 0xFFDCDCDC;
    SetDefaultElement(CONTROL_SLIDER, 1, &e);

    // ScrollBar: track, arrows, thumb
    image(243, 144, 265, 155);
    e.TextureColor.DXUTBlendColor::Init(kWhite, kWhite, 0);
    SetDefaultElement(CONTROL_SCROLLBAR, 0, &e);
    image(243, 124, 265, 144);
    e.TextureColor.DXUTBlendColor::Init(kWhite, kWhite, 0);
    SetDefaultElement(CONTROL_SCROLLBAR, 1, &e);
    image(243, 155, 265, 176);
    e.TextureColor.DXUTBlendColor::Init(kWhite, kWhite, 0);
    SetDefaultElement(CONTROL_SCROLLBAR, 2, &e);
    image(266, 123, 286, 167);
    e.TextureColor.DXUTBlendColor::Init(kRed, kBlue, 0);
    SetDefaultElement(CONTROL_SCROLLBAR, 3, &e);

    // EditBox and IMEEditBox: text and an eight-piece border
    static constexpr int kFrame[9][4] = {{14, 90, 241, 113}, {8, 82, 14, 90},  {14, 82, 241, 90},   {241, 82, 246, 90}, {8, 90, 14, 113},
                                         {241, 90, 246, 113}, {8, 113, 14, 121}, {14, 113, 241, 121}, {241, 113, 246, 121}};
    for (const int type : {CONTROL_EDITBOX, CONTROL_IMEEDITBOX}) {
        e.CDXUTElement::SetFont(0, 0xFF000000, DT_VCENTER);
        for (unsigned i = 0; i < 9; ++i) {
            image(kFrame[i][0], kFrame[i][1], kFrame[i][2], kFrame[i][3]);
            SetDefaultElement(type, i, &e);
        }
    }
    image(0, 0, 136, 54);   // IME button
    e.CDXUTElement::SetFont(0, kWhite, DT_VCENTER | DT_CENTER);
    SetDefaultElement(CONTROL_IMEEDITBOX, 9, &e);

    // ListBox: background, selection
    image(13, 124, 241, 265);
    e.CDXUTElement::SetFont(1, kWhite, DT_EXPANDTABS);
    SetDefaultElement(CONTROL_LISTBOX, 0, &e);
    image(17, 269, 241, 287);
    e.CDXUTElement::SetFont(1, kWhite, DT_EXPANDTABS);
    e.TextureColor.DXUTBlendColor::Init(kRed, kGrey, 0);
    SetDefaultElement(CONTROL_LISTBOX, 1, &e);
}

void InjectDxutDialogDrawHooks() {
    RH_METHOD("CDXUTDialog::DrawRect", 0x10084360, &dxut::CDXUTDialog::DrawRect);
    RH_METHOD("CDXUTDialog::DrawSprite", 0x10086C90, &dxut::CDXUTDialog::DrawSprite);
    RH_METHOD("CDXUTDialog::DrawText", 0x1008C950, &dxut::CDXUTDialog::DrawText_);
    RH_METHOD("CDXUTDialog::DrawTextWide", 0x1008CCC0, &dxut::CDXUTDialog::DrawTextWide);
    RH_METHOD("CDXUTDialog::CalcTextRectWide", 0x100870D0, &dxut::CDXUTDialog::CalcTextRectWide);
    RH_METHOD("CDXUTDialog::OnRender", 0x100901D0, &dxut::CDXUTDialog::OnRender);
    RH_METHOD("CDXUTDialog::SetFonts", 0x1008D030, &dxut::CDXUTDialog::SetFonts);
    RH_METHOD("CDXUTDialog::InitDefaultElements", 0x1008D070, &dxut::CDXUTDialog::InitDefaultElements);
}
