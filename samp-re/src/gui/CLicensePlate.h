#pragma once
#include "../core/Base.h"

// CLicensePlate: license plate textures. Singleton 0x1026E8E8, size 0x24.
#pragma pack(push, 1)
class CLicensePlate {
public:
    void*    m_pDevice;            // +0x00 IDirect3DDevice9
    void*    m_pRenderToSurface;   // +0x04 ID3DXRenderToSurface
    void*    m_pTexture;           // +0x08 128×32 render target
    void*    m_pSurface;           // +0x0C surface of m_pTexture
    uint32_t m_displayMode[4];     // +0x10 D3DDISPLAYMODE: Width, Height, RefreshRate, Format
    void*    m_pDefaultTexture;    // +0x20 plate "XYZSR998", created by CVehiclePool::ProcessLicensePlates

    CLicensePlate* Construct(void* device) { return samp::Thiscall<CLicensePlate*>(0x1006D240, this, device); }
    void Release() { samp::Thiscall<void>(0x1006D040, this); }   // (thunk 0x1006D270)
    void Init() { samp::Thiscall<void>(0x1006D090, this); }
    void* Create(const char* text) { return samp::Thiscall<void*>(0x1006D110, this, text); }
    void  ReleaseThunk() { Release(); }       // 0x1006D270

    // Implementations of the methods above that are called through their original addresses.
    CLicensePlate* ConstructImpl(void* device);
    void ReleaseImpl();
    void InitImpl();
    void* CreateImpl(const char* text);
};
#pragma pack(pop)
VALIDATE_SIZE(CLicensePlate, 0x24);
