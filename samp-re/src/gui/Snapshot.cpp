// CSnapshot (0x1026E8F0): model previews for textdraws: an RW camera renders a ped, vehicle or object into
// a 256×256 texture. Fields: +0 RwCamera, +8 RpLight, +0x14 z-raster (see CSnapshot::Init in gui/Labels.cpp).
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include <bit>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }

inline void* RasterCreate(int w, int h, int d, int f) { return samp::Cdecl<void*>(0x100B0E40, w, h, d, f); }
inline void* TextureCreate(void* raster) { return samp::Cdecl<void*>(0x100B0E90, raster); }
inline void  RwRenderStateSet(int state, int value) { samp::Cdecl<void>(0x100C46A0, state, value); }
inline void  RotateMatrixAxis(MATRIX4X4* m, int axis, float angle) { samp::Cdecl<void>(0x100B4F00, m, axis, angle); }
inline float GetModelColRadius(int model) { return samp::Cdecl<float>(0x100B5AD0, model); }
inline uint16_t GetModelRefCount(int model) { return samp::Stdcall<uint16_t>(0x100B3E70, model); }
inline void  VirtualCall(void* obj, int idx) { samp::Thiscall<void>((*reinterpret_cast<uintptr_t**>(obj))[idx], obj); }
inline void  DeleteVirtual(void* obj) { samp::Thiscall<void>((*reinterpret_cast<uintptr_t**>(obj))[0], obj, 1); }
}

class CSnapshot {
public:
    void* CreatePedSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom);         // 0x1006B9D0
    void* CreateVehicleSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom, int color1,
                                int color2);                                                 // 0x1006BC50
    void* CreateObjectSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom);      // 0x1006C240

private:
    // Snapshot camera: rasters, clear to the background color, begin the frame, light and render states.
    void BeginRender(void* raster, uint32_t* bgColor) {
        samp::Cdecl<void>(0x100B1120, F<void*>(this, 0), raster, F<void*>(this, 0x14));   // camera rasters
        samp::Cdecl<void*>(0x100B13B0, F<void*>(this, 0));
        samp::Cdecl<void*>(0x100B1060, F<void*>(this, 0), bgColor, 3);                     // RwCameraClear
        samp::Cdecl<void*>(0x100B1090, F<void*>(this, 0));                                 // RwCameraBeginUpdate
        samp::Cdecl<void*>(0x100B1330, F<void*>(this, 8));                                 // add the light to the world
    }
    void EndRender() {
        samp::Cdecl<void*>(0x100B10C0, F<void*>(this, 0));   // RwCameraEndUpdate
        samp::Cdecl<void*>(0x100B1370, F<void*>(this, 8));   // remove the light from the world
    }
};

// Puts ped 0xD0 at (0, −2.25·zoom, 50.05) (50.15 for model 162), rotates and renders it.
void* CSnapshot::CreatePedSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom) {
    void* raster = RasterCreate(0x100, 0x100, 0, 0x505);
    void* texture = TextureCreate(raster);
    CPlayerPed* ped = nullptr;
    if (void* mem = samp::crt::New(0x32D))
        ped = static_cast<CPlayerPed*>(mem)->ConstructRemote(0xD0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    if (!raster || !texture || !ped) return nullptr;
    const float z = std::bit_cast<float>(model == 0xA2 ? 0x42489999u : 0x42483333u);
    ped->Teleport(0.0f, zoom * -2.25f, z);
    ped->SetModelIndex(model);
    ped->SetVisible(0);
    ped->SetUsesCollision(0);
    MATRIX4X4 m = {};
    ped->GetMatrix(&m);
    if (rot->X != 0.0f) RotateMatrixAxis(&m, 0, rot->X);
    if (rot->Y != 0.0f) RotateMatrixAxis(&m, 1, rot->Y);
    if (rot->Z != 0.0f) RotateMatrixAxis(&m, 2, rot->Z);
    ped->Unk_1009F5F0(m);
    BeginRender(raster, &bgColor);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 1);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(0xE, 0);
    VirtualCall(ped, 1);   // render
    ped->Unk_100ADCA0(std::bit_cast<int>(100.0f), 1);
    ped->DestroyRwObject();
    EndRender();
    VirtualCall(ped, 2);
    DeleteVirtual(ped);
    if (!GetModelRefCount(model)) samp::pGame()->ReleaseModel(model, false);
    return texture;
}

// Places a vehicle (trains 569/570 like carriages 537/538) at a distance based on its collision radius, paints and renders it.
void* CSnapshot::CreateVehicleSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom, int color1, int color2) {
    void* raster = RasterCreate(0x100, 0x100, 0, 0x505);
    void* texture = TextureCreate(raster);
    if (model == 0x23A) model = 0x21A;
    else if (model == 0x239) model = 0x219;
    CVehicle* veh = nullptr;
    if (void* mem = samp::crt::New(0xB8))
        veh = static_cast<CVehicle*>(mem)->Construct(model, 0.0f, 0.0f, 50.0f, 0.0f, 0, 0);
    if (!raster || !texture || !veh) return nullptr;
    veh->SetVisible(0);
    veh->SetUsesCollision(0);
    const float r = GetModelColRadius(model);
    float y = (-1.0f - (r + r)) * zoom;
    if (veh->GetVehicleSubtype() == 4) y = -5.5f - GetModelColRadius(model) * 2.5f;
    veh->Teleport(0.0f, y, 50.0f);
    if (color1 != -1 && color2 != -1) veh->SetColor(color1, color2);
    MATRIX4X4 m = {};
    veh->GetMatrix(&m);
    if (rot->X != 0.0f) RotateMatrixAxis(&m, 0, rot->X);
    if (rot->Y != 0.0f) RotateMatrixAxis(&m, 1, rot->Y);
    if (rot->Z != 0.0f) RotateMatrixAxis(&m, 2, rot->Z);
    veh->Unk_1009F5F0(m);
    BeginRender(raster, &bgColor);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 1);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(0xE, 0);
    VirtualCall(veh, 1);   // render
    G<int>(0x1026E928) = 1;
    veh->DestroyRwObject();
    G<int>(0x1026E928) = 0;
    EndRender();
    DeleteVirtual(veh);
    return texture;
}

// An object (some models are replaced with 18631 turned by 180°): loads the model if needed, creates an RwObject,
// moves its frame away according to the radius and renders it. A model that was loaded here is unloaded again.
void* CSnapshot::CreateObjectSnapshot(int model, uint32_t bgColor, VECTOR* rot, float zoom) {
    void* raster = RasterCreate(0x100, 0x100, 0, 0x505);
    void* texture = TextureCreate(raster);
    if (!raster || !texture) return nullptr;
    if (model == 0x55D || model == 0xC2E || model == 0xDE0 || model == 0xDE1) model = 0x48C7;
    int requested = 0;
    if (!samp::pGame()->IsModelLoaded(model)) {
        requested = 1;
        samp::Thiscall<void>(0x100A0230, samp::pGame(), model, 2);   // CGame::RequestModel
        samp::Thiscall<void>(0x100A0250, samp::pGame());             // CGame::LoadRequestedModels
        while (!samp::pGame()->IsModelLoaded(model)) Sleep(1);
    }
    uint8_t* obj = samp::Cdecl<uint8_t*>(0x100B59C0, model);   // game::Unk_100B59C0: the model's RwObject
    if (!obj) return texture;
    const float dist = (-0.1f - GetModelColRadius(model) * 2.25f) * zoom;
    VECTOR center = {};
    samp::Cdecl<int>(0x100B5B80, model, &center);   // game::GetModelBoundCenter
    if (void* frame = F<void*>(obj, 4)) {
        VECTOR trans = {-center.X, dist, 50.0f - center.Z};
        samp::Cdecl<void*>(0x100B1460, frame, &trans, 1);   // RwFrameTranslate
        if (model == 0x48C7) {
            samp::Cdecl<void*>(0x100B1490, frame, 2, 180.0f);   // RwFrameRotate
        } else {
            if (rot->X != 0.0f) samp::Cdecl<void*>(0x100B1490, frame, 0, rot->X);
            if (rot->Y != 0.0f) samp::Cdecl<void*>(0x100B1490, frame, 1, rot->Y);
            if (rot->Z != 0.0f) samp::Cdecl<void*>(0x100B1490, frame, 2, rot->Z);
        }
    }
    BeginRender(raster, &bgColor);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(8, 1);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(0x1E, 0);
    RwRenderStateSet(0x14, 0);
    RwRenderStateSet(0xE, 0);
    samp::Stdcall<void>(0x100B5AA0, obj);   // game::RenderRwObject
    samp::Stdcall<int>(0x100B3C90, samp::Stdcall<void*>(0x100A71B0, model));   // game::Unk_100B3C90(GetModelInfo)
    EndRender();
    samp::Cdecl<void>(0x100B5A20, obj);   // game::DestroyRwObject
    if (requested) samp::pGame()->ReleaseModel(model, false);
    return texture;
}

void InjectSnapshotHooks() {
    RH_METHOD("CSnapshot::CreatePedSnapshot", 0x1006B9D0, &CSnapshot::CreatePedSnapshot);
    RH_METHOD("CSnapshot::CreateVehicleSnapshot", 0x1006BC50, &CSnapshot::CreateVehicleSnapshot);
    RH_METHOD("CSnapshot::CreateObjectSnapshot", 0x1006C240, &CSnapshot::CreateObjectSnapshot);
}
