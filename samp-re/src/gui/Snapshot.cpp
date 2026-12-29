// CSnapshot (0x1026E8F0): model previews for textdraws: an RW camera renders a ped, vehicle or object into
// a 256×256 texture. CSnapshot::Init is in gui/Labels.cpp.
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "CSnapshot.h"
#include <bit>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }

inline void  VirtualCall(void* obj, int idx) { samp::Thiscall<void>((*reinterpret_cast<uintptr_t**>(obj))[idx], obj); }
inline void  DeleteVirtual(void* obj) { samp::Thiscall<void>((*reinterpret_cast<uintptr_t**>(obj))[0], obj, 1); }
}

// Snapshot camera: rasters, clear to the background color, begin the frame, light and render states.
inline void CSnapshot::BeginRender(RwRaster* raster, uint32_t* bgColor) {
    rw::orig::CameraSetRasters(m_pCamera, raster, m_pZRaster);
    rw::orig::SetRenderWareCamera(m_pCamera);
    rw::orig::CameraClear(m_pCamera, bgColor, 3);
    rw::orig::CameraBeginUpdate(m_pCamera);
    rw::orig::WorldAddLight(m_pLight);
}
inline void CSnapshot::EndRender() {
    rw::orig::CameraEndUpdate(m_pCamera);
    rw::orig::WorldRemoveLight(m_pLight);
}

// Puts ped 0xD0 at (0, −2.25·zoom, 50.05) (50.15 for model 162), rotates and renders it.
void* CSnapshot::CreatePedSnapshotImpl(int model, uint32_t bgColor, VECTOR* rot, float zoom) {
    RwRaster* raster = rw::orig::RasterCreate(0x100, 0x100, 0, 0x505);
    void* texture = rw::orig::TextureCreate(raster);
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
    if (rot->X != 0.0f) game::orig::RotateMatrixAxis(&m, 0, rot->X);
    if (rot->Y != 0.0f) game::orig::RotateMatrixAxis(&m, 1, rot->Y);
    if (rot->Z != 0.0f) game::orig::RotateMatrixAxis(&m, 2, rot->Z);
    ped->Unk_1009F5F0(m);
    BeginRender(raster, &bgColor);
    game::orig::RwRenderStateSet(6, 1);
    game::orig::RwRenderStateSet(8, 1);
    game::orig::RwRenderStateSet(7, 2);
    game::orig::RwRenderStateSet(0xE, 0);
    VirtualCall(ped, 1);   // render
    ped->Unk_100ADCA0(std::bit_cast<int>(100.0f), 1);
    ped->DestroyRwObject();
    EndRender();
    VirtualCall(ped, 2);
    DeleteVirtual(ped);
    if (!game::orig::GetModelRefCount(model)) samp::pGame()->ReleaseModel(model, false);
    return texture;
}

// Places a vehicle (trains 569/570 like carriages 537/538) at a distance based on its collision radius, paints and renders it.
void* CSnapshot::CreateVehicleSnapshotImpl(int model, uint32_t bgColor, VECTOR* rot, float zoom, int color1, int color2) {
    RwRaster* raster = rw::orig::RasterCreate(0x100, 0x100, 0, 0x505);
    void* texture = rw::orig::TextureCreate(raster);
    if (model == 0x23A) model = 0x21A;
    else if (model == 0x239) model = 0x219;
    CVehicle* veh = nullptr;
    if (void* mem = samp::crt::New(0xB8))
        veh = static_cast<CVehicle*>(mem)->Construct(model, 0.0f, 0.0f, 50.0f, 0.0f, 0, 0);
    if (!raster || !texture || !veh) return nullptr;
    veh->SetVisible(0);
    veh->SetUsesCollision(0);
    const float r = game::orig::GetModelColRadius(model);
    float y = (-1.0f - (r + r)) * zoom;
    if (veh->GetVehicleSubtype() == 4) y = -5.5f - game::orig::GetModelColRadius(model) * 2.5f;
    veh->Teleport(0.0f, y, 50.0f);
    if (color1 != -1 && color2 != -1) veh->SetColor(color1, color2);
    MATRIX4X4 m = {};
    veh->GetMatrix(&m);
    if (rot->X != 0.0f) game::orig::RotateMatrixAxis(&m, 0, rot->X);
    if (rot->Y != 0.0f) game::orig::RotateMatrixAxis(&m, 1, rot->Y);
    if (rot->Z != 0.0f) game::orig::RotateMatrixAxis(&m, 2, rot->Z);
    veh->Unk_1009F5F0(m);
    BeginRender(raster, &bgColor);
    game::orig::RwRenderStateSet(6, 1);
    game::orig::RwRenderStateSet(8, 1);
    game::orig::RwRenderStateSet(7, 2);
    game::orig::RwRenderStateSet(0xE, 0);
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
void* CSnapshot::CreateObjectSnapshotImpl(int model, uint32_t bgColor, VECTOR* rot, float zoom) {
    RwRaster* raster = rw::orig::RasterCreate(0x100, 0x100, 0, 0x505);
    void* texture = rw::orig::TextureCreate(raster);
    if (!raster || !texture) return nullptr;
    if (model == 0x55D || model == 0xC2E || model == 0xDE0 || model == 0xDE1) model = 0x48C7;
    int requested = 0;
    if (!samp::pGame()->IsModelLoaded(model)) {
        requested = 1;
        samp::pGame()->RequestModel(model, 2);
        samp::pGame()->LoadRequestedModels();
        while (!samp::pGame()->IsModelLoaded(model)) Sleep(1);
    }
    RwObject* obj = game::orig::CreateModelInstance(model);
    if (!obj) return texture;
    const float dist = (-0.1f - game::orig::GetModelColRadius(model) * 2.25f) * zoom;
    VECTOR center = {};
    game::orig::GetModelBoundCenter(model, &center);
    if (RwFrame* frame = obj->frame) {
        VECTOR trans = {-center.X, dist, 50.0f - center.Z};
        rw::orig::FrameTranslate(frame, &trans, 1);
        if (model == 0x48C7) {
            rw::orig::FrameRotate(frame, 2, 180.0f);
        } else {
            if (rot->X != 0.0f) rw::orig::FrameRotate(frame, 0, rot->X);
            if (rot->Y != 0.0f) rw::orig::FrameRotate(frame, 1, rot->Y);
            if (rot->Z != 0.0f) rw::orig::FrameRotate(frame, 2, rot->Z);
        }
    }
    BeginRender(raster, &bgColor);
    game::orig::RwRenderStateSet(6, 1);
    game::orig::RwRenderStateSet(8, 1);
    game::orig::RwRenderStateSet(7, 2);
    game::orig::RwRenderStateSet(0x1E, 0);
    game::orig::RwRenderStateSet(0x14, 0);
    game::orig::RwRenderStateSet(0xE, 0);
    game::orig::RenderRwObject(obj);
    game::orig::Unk_100B3C90(game::orig::GetModelInfo(model));
    EndRender();
    game::orig::DestroyRwObject(obj);
    if (requested) samp::pGame()->ReleaseModel(model, false);
    return texture;
}

void InjectSnapshotHooks() {
    RH_METHOD("CSnapshot::CreatePedSnapshot", 0x1006B9D0, &CSnapshot::CreatePedSnapshotImpl);
    RH_METHOD("CSnapshot::CreateVehicleSnapshot", 0x1006BC50, &CSnapshot::CreateVehicleSnapshotImpl);
    RH_METHOD("CSnapshot::CreateObjectSnapshot", 0x1006C240, &CSnapshot::CreateObjectSnapshotImpl);
}
