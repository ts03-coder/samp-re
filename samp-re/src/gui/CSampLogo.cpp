// CSampLogo: the SA-MP logo with the version: a textured quad (XYZRHW|DIFFUSE|TEX1) drawn with its own state block.
#include "CSampLogo.h"
#include "CChat.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include <cstring>

namespace {
inline int ScreenH() { return *reinterpret_cast<int*>(0x00C17048); }
void* Archive() { return samp::Var<void*>(samp::addr::pArchive); }
void* GlobalFonts() { return samp::Var<void*>(samp::addr::pFonts); }
inline void* NewArray(size_t n) { return samp::Cdecl<void*>(0x100C6C05, n); }   // operator new[]

// CArchiveFS (thiscall, virtual).
inline int   ArchiveFindFile(uint32_t hash) { return dx::VCall<int, 0x1C>(Archive(), hash); }
inline void* ArchiveGetData(int index)      { return dx::VCall<void*, 0x14>(Archive(), index); }
inline uint32_t ArchiveGetSize(int index)   { return dx::VCall<uint32_t, 0x10>(Archive(), index); }
inline long CreateTextureFromFileInMemory(void* dev, void* data, uint32_t size, void** out) {
    return samp::Stdcall<long>(0x100C6522, dev, data, size, out);
}

// CFonts
inline void FontsOnLostDevice(void* f)  { samp::Thiscall<void>(0x1006AA10, f); }
inline void FontsOnResetDevice(void* f) { samp::Thiscall<void>(0x1006AA50, f); }
inline void FontsDestroy(void* f)       { samp::Thiscall<void>(0x1006A990, f); }
SIZE* MeasureCaption(void* f, SIZE* out, const char* text, uint32_t format) { return samp::Thiscall<SIZE*>(0x1006AA90, f, out, text, format); }
void DrawCaption(void* f, const char* text, RECT r, uint32_t color, int shadow) {
    samp::Thiscall<void>(0x1006ABF0, f, static_cast<void*>(nullptr), text, r, color, shadow);
}

// IDirect3DDevice9
inline void SetRenderState(void* d, uint32_t s, uint32_t v)                { dx::ComCall<long, 0xE4>(d, s, v); }
inline void BeginStateBlock(void* d)                                       { dx::ComCall<long, 0xF0>(d); }
inline void EndStateBlock(void* d, void** sb)                              { dx::ComCall<long, 0xF4>(d, sb); }
inline void SetTexture(void* d, uint32_t stage, void* t)                   { dx::ComCall<long, 0x104>(d, stage, t); }
inline void SetTextureStageState(void* d, uint32_t st, uint32_t t, uint32_t v) { dx::ComCall<long, 0x10C>(d, st, t, v); }
inline void SetSamplerState(void* d, uint32_t s, uint32_t t, uint32_t v)   { dx::ComCall<long, 0x114>(d, s, t, v); }
inline void DrawPrimitiveUP(void* d, uint32_t type, uint32_t count, const void* v, uint32_t stride) {
    dx::ComCall<long, 0x14C>(d, type, count, v, stride);
}
inline void SetFVF(void* d, uint32_t fvf)                                  { dx::ComCall<long, 0x164>(d, fvf); }
inline void SetPixelShader(void* d, void* ps)                              { dx::ComCall<long, 0x1AC>(d, ps); }
// IDirect3DStateBlock9
inline void Capture(void* sb) { dx::ComCall<long, 0x10>(sb); }
inline void Apply(void* sb)   { dx::ComCall<long, 0x14>(sb); }

#pragma pack(push, 1)
struct LogoVertex { float x, y, z, rhw; uint32_t color; float u, v; };
#pragma pack(pop)
static_assert(sizeof(LogoVertex) == 0x1C);
// `eh vector constructor iterator' (the vertex constructor 0x10070430 is empty).
inline void ConstructVertices(LogoVertex* v, int n) {
    samp::Stdcall<void>(0x1002C6A0, static_cast<void*>(v), static_cast<uint32_t>(sizeof(LogoVertex)), n, static_cast<uint32_t>(samp::VA(0x10070430)));   // vertex constructor (relocated)
}
constexpr const char* kVersion = "SA-MP 0.3.7-R3";
}

// 0x10070800
CSampLogo* CSampLogo::Construct(void* device) {
    m_pDevice = device;
    m_szText = nullptr;
    m_pTexture = nullptr;
    m_pStateDraw = nullptr;
    m_pStateSaved = nullptr;
    if (device) m_pFonts = GlobalFonts();
    OnResetDevice();
    return this;
}

// 0x10070840
void CSampLogo::Destruct() {
    if (m_szText) samp::crt::Delete(m_szText);
    if (m_pTexture || m_pStateDraw || m_pStateSaved) OnLostDevice();
    void* f = m_pFonts;
    if (f != GlobalFonts() && f) {
        FontsDestroy(f);
        samp::crt::Delete(f);
        m_pFonts = nullptr;
    }
}

// 0x100704A0
void CSampLogo::SetText(const char* text) {
    if (m_szText) samp::crt::Delete(m_szText);
    m_szText = nullptr;
    if (text) {
        m_szText = static_cast<char*>(NewArray(std::strlen(text) + 1));
        std::strcpy(m_szText, text);
    }
}

// 0x10070500: loads the texture and records two identical state blocks.
void CSampLogo::OnResetDevice() {
    if (m_pDevice) {
        if (m_pTexture) dx::Release(m_pTexture);   // the pointer isn't cleared, same as in the original
        int index = ArchiveFindFile(0xBADDEA6B);
        if (index != -1) {
            void* data = ArchiveGetData(index);
            CreateTextureFromFileInMemory(m_pDevice, data, ArchiveGetSize(index), &m_pTexture);
        }
        for (int i = 0; i < 2; ++i) {
            void* d = m_pDevice;
            BeginStateBlock(d);
            SetTexture(d, 0, m_pTexture);
            SetRenderState(d, 0x1B, 1);     // ALPHABLENDENABLE
            SetRenderState(d, 0x13, 5);     // SRCBLEND = SRCALPHA
            SetRenderState(d, 0x14, 6);     // DESTBLEND = INVSRCALPHA
            SetRenderState(d, 0x0F, 1);     // ALPHATESTENABLE
            SetRenderState(d, 0x18, 8);     // ALPHAREF
            SetRenderState(d, 0x19, 7);     // ALPHAFUNC = GREATEREQUAL
            SetRenderState(d, 0x08, 3);     // FILLMODE = SOLID
            SetRenderState(d, 0x16, 3);     // CULLMODE = CCW
            SetRenderState(d, 0x34, 0);     // STENCILENABLE
            SetRenderState(d, 0x88, 1);     // LIGHTING
            SetRenderState(d, 0x98, 0);     // VERTEXBLEND
            SetRenderState(d, 0x97, 0);     // INDEXEDVERTEXBLENDENABLE
            SetRenderState(d, 0xA7, 0);
            SetRenderState(d, 0x1C, 0);     // FOGENABLE
            SetRenderState(d, 0xA8, 0xF);   // COLORWRITEENABLE
            SetTextureStageState(d, 0, 1, 4);     // COLOROP = MODULATE
            SetTextureStageState(d, 0, 2, 2);     // COLORARG1 = TEXTURE
            SetTextureStageState(d, 0, 3, 0);     // COLORARG2 = DIFFUSE
            SetTextureStageState(d, 0, 4, 4);     // ALPHAOP = MODULATE
            SetTextureStageState(d, 0, 5, 2);
            SetTextureStageState(d, 0, 6, 0);
            SetTextureStageState(d, 0, 0xB, 0);   // TEXCOORDINDEX
            SetTextureStageState(d, 0, 0x18, 0);  // TEXTURETRANSFORMFLAGS
            SetTextureStageState(d, 1, 1, 1);     // stage 1 COLOROP = DISABLE
            SetTextureStageState(d, 1, 4, 1);
            SetSamplerState(d, 0, 6, 1);          // MINFILTER = POINT
            SetSamplerState(d, 0, 5, 1);          // MAGFILTER = POINT
            SetSamplerState(d, 0, 7, 0);          // MIPFILTER = NONE
            EndStateBlock(d, i == 0 ? &m_pStateSaved : &m_pStateDraw);
        }
    }
    if (m_pFonts && m_pFonts != GlobalFonts()) FontsOnResetDevice(m_pFonts);
}

// 0x100707B0
void CSampLogo::OnLostDevice() {
    if (m_pTexture) dx::Release(m_pTexture);
    if (m_pStateSaved) dx::Release(m_pStateSaved);
    if (m_pStateDraw) dx::Release(m_pStateDraw);
    m_pTexture = nullptr;
    m_pStateSaved = nullptr;
    m_pStateDraw = nullptr;
    if (m_pFonts && m_pFonts != GlobalFonts()) {
        FontsOnLostDevice(m_pFonts);
        m_pFonts = nullptr;
    }
}

// 0x100708A0: text 30 px from the bottom of the screen, the 186×73 logo above it, the version below the logo.
void CSampLogo::Draw() {
    if (!m_pFonts || !m_szText) return;
    SIZE s;
    MeasureCaption(m_pFonts, &s, m_szText, 0);
    int bottom = ScreenH() - 30;
    int textTop = bottom - s.cy;
    DrawCaption(m_pFonts, m_szText, RECT{20, textTop, s.cx + 20, bottom}, 0xFFFFFFFF, 1);
    int logoTop = textTop - 0x67;
    int logoBottom = logoTop + 0x49;
    if (m_pTexture) {
        LogoVertex v[4];
        ConstructVertices(v, 4);
        float top = static_cast<float>(logoTop - 0.5f);
        float bot = static_cast<float>(logoBottom + 0.5f);
        v[0] = {19.5f,  bot, 0.1f, 1.0f, 0xFFFFFFFF, 0.0f, 1.0f};
        v[1] = {19.5f,  top, 0.1f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f};
        v[2] = {205.5f, bot, 0.1f, 1.0f, 0xFFFFFFFF, 1.0f, 1.0f};
        v[3] = {205.5f, top, 0.1f, 1.0f, 0xFFFFFFFF, 1.0f, 0.0f};
        Capture(m_pStateSaved);
        Apply(m_pStateDraw);
        SetSamplerState(m_pDevice, 0, 6, 2);   // LINEAR
        SetSamplerState(m_pDevice, 0, 5, 2);
        SetFVF(m_pDevice, 0x144);              // XYZRHW | DIFFUSE | TEX1
        SetPixelShader(m_pDevice, nullptr);
        DrawPrimitiveUP(m_pDevice, 5, 2, v, sizeof(LogoVertex));   // TRIANGLESTRIP
        Apply(m_pStateSaved);
    }
    SIZE vs = *MeasureCaption(m_pFonts, &s, kVersion, 0);
    int x = (0xB9 - vs.cx) / 2 + 20;
    DrawCaption(m_pFonts, kVersion, RECT{x, logoBottom, x + vs.cx, logoBottom + vs.cy}, 0xFF27ABFA, 1);
}

// 0x10070430: empty constructor of the logo's vertex (for `eh vector constructor iterator').
struct LogoVertexInit {
    LogoVertexInit* Construct();
};
LogoVertexInit* LogoVertexInit::Construct() { return this; }

void InjectSampLogoHooks() {
    RH_METHOD("CSampLogo::Vertex::Vertex",  0x10070430, &LogoVertexInit::Construct);
    RH_METHOD("CSampLogo::CSampLogo",     0x10070800, &CSampLogo::Construct);
    RH_METHOD("CSampLogo::~CSampLogo",    0x10070840, &CSampLogo::Destruct);
    RH_METHOD("CSampLogo::SetText",       0x100704A0, &CSampLogo::SetText);
    RH_METHOD("CSampLogo::OnResetDevice", 0x10070500, &CSampLogo::OnResetDevice);
    RH_METHOD("CSampLogo::OnLostDevice",  0x100707B0, &CSampLogo::OnLostDevice);
    RH_METHOD("CSampLogo::Draw",          0x100708A0, &CSampLogo::Draw);
}
