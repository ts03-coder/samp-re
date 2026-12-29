#pragma once
#include "../game/GtaTypes.h"

// CSnapshot: model previews for textdraws: an RW camera renders a ped, vehicle or object into a 256×256 texture.
// Singleton 0x1026E8F0, size 0x1C.
#pragma pack(push, 1)
class CSnapshot {
public:
    RwCamera*  m_pCamera;    // +0x00
    RwFrame*   m_pFrame;     // +0x04 frame of the camera
    void*      m_pLight;     // +0x08 RpLight
    RwTexture* m_pTexture;   // +0x0C made of m_pRaster, only DrawDebug shows it
    RwRaster*  m_pRaster;    // +0x10
    RwRaster*  m_pZRaster;   // +0x14
    int        m_nUnk18;     // +0x18 = 0 in the ctor

    CSnapshot* Construct() { return samp::Thiscall<CSnapshot*>(0x1006C550, this); }
    bool Init() { return samp::Thiscall<bool>(0x1006B6D0, this); }
    void  DrawDebug();                                                                       // 0x1006C500 (unused)
    void* CreatePedSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom) {
        return samp::Thiscall<void*>(0x1006B9D0, this, model, bgColor, rot, zoom);
    }
    void* CreateVehicleSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom, int color1, int color2) {
        return samp::Thiscall<void*>(0x1006BC50, this, model, bgColor, rot, zoom, color1, color2);
    }
    void* CreateObjectSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom) {
        return samp::Thiscall<void*>(0x1006C240, this, model, bgColor, rot, zoom);
    }

    // Implementations of the methods above that are called through their original addresses.
    CSnapshot* ConstructImpl();
    bool InitImpl();
    void* CreatePedSnapshotImpl(int model, uint32_t bgColor, VECTOR* rot, float zoom);
    void* CreateVehicleSnapshotImpl(int model, uint32_t bgColor, VECTOR* rot, float zoom, int color1, int color2);
    void* CreateObjectSnapshotImpl(int model, uint32_t bgColor, VECTOR* rot, float zoom);
private:
    void BeginRender(RwRaster* raster, uint32_t* bgColor);
    void EndRender();
};
#pragma pack(pop)
VALIDATE_SIZE(CSnapshot, 0x1C);
