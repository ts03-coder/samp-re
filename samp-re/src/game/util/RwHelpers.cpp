// RenderWare/GTA helpers in samp.dll (0x100B0B60–0x100B1A40): thin wrappers around gta_sa.exe functions.
// The GTA address often depends on the game version (*0x1026E870: 1 is US, otherwise EU = US + 0x40/0x50/0x60).
// Wrappers that don't keep the result in the original (pop eax after the call) return whatever ends up in eax,
// which is the last pushed argument.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../gui/CChat.h"

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uintptr_t V(uintptr_t us, uintptr_t euDelta) { return G<int>(0x1026E870) == 1 ? us : us + euDelta; }
inline void* Scene() { return G<void*>(0xC17038); }   // Scene.m_pRpWorld
inline CChat* Chat() { return samp::Var<CChat*>(samp::addr::pChat); }
}

namespace rw {
using P = void*;

// 0x100B0B60: RwRenderStateSet(a, b); the result is overwritten (eax = a).
P __cdecl Unk_100B0B60(P a, P b) {
    RwGlobals* engine = G<RwGlobals*>(0xC97B24);
    reinterpret_cast<void(__cdecl*)(P, P)>(engine->renderStateSet)(a, b);
    return a;
}
// 0x100B0B80 — RpClumpGetNumAtomics.
P __cdecl ClumpGetNumAtomics(P a) { return samp::Cdecl<P>(0x7498E0, a); }
// 0x100B0BA0: render callback of an atomic (type 1).
P __cdecl AtomicGetRenderCallback(RpAtomic* o) { return o && o->type == 1 ? o->renderCallback : nullptr; }
// 0x100B0BC0: address of a field in an atomic (type 1).
P __cdecl Unk_100B0BC0(RpAtomic* o) { return o && o->type == 1 ? &o->unk7C : nullptr; }
// 0x100B0BE0: clears the collision model pointer of the model info.
P __cdecl Unk_100B0BE0(int model) {
    auto* mi = static_cast<CModelInfoGta*>(game::orig::GetModelInfo(model));
    if (mi) mi->colModel = nullptr;
    return mi;
}
// 0x100B0C00
P __cdecl Unk_100B0C00(P a, P b, P c) { return samp::Cdecl<P>(0x749B70, a, b, c); }
// 0x100B0C30 — RwFrameForAllObjects.
P __cdecl FrameForAllObjects(P frame, P cb, P data) { return samp::Cdecl<P>(V(0x7F1200, 0x40), frame, cb, data); }
// 0x100B0C70: the result is overwritten (eax = a).
P __cdecl Unk_100B0C70(P a) { samp::Cdecl<void>(0x74C800, a); return a; }
// 0x100B0C80: 0x74C7D0(a, 0xFFF); the result is overwritten (eax = a).
P __cdecl Unk_100B0C80(P a) { samp::Cdecl<void>(0x74C7D0, a, 0xFFF); return a; }
// 0x100B0CA0: D3D texture of a raster.
P __stdcall RasterToD3DTexture(RwRaster* r) { return r ? r->d3dTexture : nullptr; }
// 0x100B0CE0: replaces a raster's D3D texture and Release()s the old one. Does nothing if there was no old one.
void __stdcall Unk_100B0CE0(RwRaster* r, P tex) {
    if (!r) return;
    P& slot = r->d3dTexture;
    if (!slot) return;
    (*reinterpret_cast<unsigned long(__stdcall***)(P)>(slot))[2](slot);   // IUnknown::Release
    slot = tex;
}
// 0x100B0D30: callback: prints an atomic's materials and textures to the chat.
P __cdecl DumpAtomicMaterials(RpAtomic* atomic) {
    if (atomic->type != 1) return atomic;
    RpGeometry* geom = atomic->geometry;
    if (!geom) return atomic;
    int n = geom->materialCount;
    if (Chat()) Chat()->AddInfoMessage("NumMaterials = %d", n);
    for (int i = 0; i < n; ++i) {
        RpMaterial* mat = atomic->geometry->materials[i];
        if (!mat) continue;
        RwTexture* tex = mat->texture;
        if (!Chat()) continue;
        if (tex) Chat()->AddInfoMessage("Material Index: %d TextureName: %s", i, static_cast<const char*>(tex->name));
        else Chat()->AddInfoMessage("Material Index: %d Texture: NULL", i);
    }
    return atomic;
}
// 0x100B0DD0: prints the materials of all atomics in the entity's clump.
P __stdcall DumpEntityMaterials(P* e) {
    P clump = e[1];
    if (!clump) return nullptr;
    return FrameForAllObjects(clump, reinterpret_cast<P>(samp::VA(0x100B0D30)), nullptr);
}
// 0x100B0DF0: callback: an atomic (type 1) or 0.
P __cdecl AtomicOrNull(uint8_t* o) { return o[0] == 1 ? o : nullptr; }
// 0x100B0E10
P __stdcall Unk_100B0E10(P* e) {
    P clump = e[1];
    if (!clump) return nullptr;
    return FrameForAllObjects(clump, reinterpret_cast<P>(samp::VA(0x100B0DF0)), nullptr);
}
// 0x100B0E40 — RwRasterCreate.
P __cdecl RasterCreate(int w, int h, int depth, int flags) { return samp::Cdecl<P>(V(0x7FB230, 0x40), w, h, depth, flags); }
// 0x100B0E90 — RwTextureCreate.
P __cdecl TextureCreate(P raster) { return samp::Cdecl<P>(V(0x7F37C0, 0x40), raster); }
// 0x100B0ED0 — RwTextureDestroy.
P __cdecl TextureDestroy(P tex) { return samp::Cdecl<P>(V(0x7F3820, 0x40), tex); }
// 0x100B0F00 — RwFrameCreate.
P __cdecl FrameCreate() { return samp::Cdecl<P>(V(0x7F0410, 0x40)); }
// 0x100B0F40 — RwFrameDestroy.
P __cdecl FrameDestroy(P a) { return samp::Cdecl<P>(V(0x7F05A0, 0x40), a); }
// 0x100B0F70 — RpAtomicDestroy.
P __cdecl AtomicDestroy(P a) { return samp::Cdecl<P>(V(0x749DC0, 0x50), a); }
// 0x100B0FA0 — RwCameraCreate.
P __cdecl CameraCreate() { return samp::Cdecl<P>(V(0x7EE4F0, 0x40)); }
// 0x100B0FE0 — RwRasterDestroy.
P __cdecl RasterDestroy(P r) { return samp::Cdecl<P>(V(0x7FB020, 0x40), r); }
// 0x100B1010
P __cdecl Unk_100B1010(P a) { return samp::Cdecl<P>(0x705B60, a); }
// 0x100B1020 — RpWorldAddCamera(Scene.m_pRpWorld, a).
P __cdecl WorldAddCamera(P a) {
    P w = Scene();
    if (!w) return nullptr;
    return samp::Cdecl<P>(V(0x750F20, 0x50), w, a);
}
// 0x100B1060 — RwCameraClear.
P __cdecl CameraClear(P a, P b, P c) { return samp::Cdecl<P>(V(0x7EE340, 0x40), a, b, c); }
// 0x100B1090 — RwCameraBeginUpdate.
P __cdecl CameraBeginUpdate(P a) { return samp::Cdecl<P>(V(0x7EE190, 0x40), a); }
// 0x100B10C0 — RwCameraEndUpdate.
P __cdecl CameraEndUpdate(P a) { return samp::Cdecl<P>(V(0x7EE180, 0x40), a); }
// 0x100B10F0 — _rwObjectHasFrameSetFrame.
P __cdecl CameraSetFrame(P a, P b) { return samp::Cdecl<P>(V(0x804EF0, 0x40), a, b); }
// 0x100B1120: rasters of a camera.
void __cdecl CameraSetRasters(RwCamera* camera, RwRaster* frameBuffer, RwRaster* zBuffer) {
    camera->frameBuffer = frameBuffer;
    camera->zBuffer = zBuffer;
}
// 0x100B1140 — RpClumpRender.
P __cdecl ClumpRender(P a) { return samp::Cdecl<P>(V(0x749B20, 0x50), a); }
// 0x100B1170 / 0x100B11A0 / 0x100B11D0: world functions (US addresses only).
P __cdecl Unk_100B1170(P a) {
    P w = Scene();
    return w ? samp::Cdecl<P>(0x751300, w, a) : nullptr;
}
P __cdecl Unk_100B11A0(P a) {
    P w = Scene();
    return w ? samp::Cdecl<P>(0x751460, w, a) : nullptr;
}
P __cdecl Unk_100B11D0() {
    P w = Scene();
    return w ? samp::Cdecl<P>(0x74F570, w) : nullptr;
}
// 0x100B11F0 — RwCameraSetFarClipPlane(a, b), then RwCameraSetNearClipPlane(a, c).
P __cdecl CameraSetClipPlanes(P a, P b, P c) {
    uintptr_t f1 = 0x7EE2E0, f2 = 0x7EE210;
    if (G<int>(0x1026E870) == 1) {
        f1 = 0x7EE2A0;
        f2 = 0x7EE1D0;
    }
    samp::Cdecl<void>(f1, a, b);
    return samp::Cdecl<P>(f2, a, c);
}
// 0x100B1240 — RwCameraSetViewWindow.
P __cdecl CameraSetViewWindow(P a, P b) { return samp::Cdecl<P>(V(0x7EE410, 0x40), a, b); }
// 0x100B1270 — RpLightCreate.
P __cdecl LightCreate(P a) { return samp::Cdecl<P>(V(0x752110, 0x50), a); }
// 0x100B12B0
P __cdecl Unk_100B12B0(P a, P b) { return samp::Cdecl<P>(V(0x74A4F0, 0x50), a, b); }
// 0x100B12E0 — RpLightSetColor.
P __cdecl LightSetColor(P a, P b) { return samp::Cdecl<P>(V(0x751A90, 0x50), a, b); }
// 0x100B1310
P __cdecl Unk_100B1310(P a, P b) { return samp::Cdecl<P>(0x751A70, a, b); }
// 0x100B1330 / 0x100B1370 — RpWorldAddLight / RpWorldRemoveLight.
P __cdecl WorldAddLight(P a) {
    P w = Scene();
    return w ? samp::Cdecl<P>(V(0x751910, 0x50), w, a) : nullptr;
}
P __cdecl WorldRemoveLight(P a) {
    P w = Scene();
    return w ? samp::Cdecl<P>(V(0x751960, 0x50), w, a) : nullptr;
}
// 0x100B13B0 — CVisibilityPlugins::SetRenderWareCamera.
P __cdecl SetRenderWareCamera(P a) { return samp::Cdecl<P>(0x7328C0, a); }
// 0x100B13C0
P __cdecl Unk_100B13C0(P a) { return a ? samp::Cdecl<P>(0x749F70, a) : nullptr; }
// 0x100B13F0 — RpClumpDestroy.
P __cdecl ClumpDestroy(P a) { return samp::Cdecl<P>(V(0x74A310, 0x50), a); }
// 0x100B1430 — RwCameraSetProjection.
P __cdecl CameraSetProjection(P a, P b) { return samp::Cdecl<P>(V(0x7EE3A0, 0x40), a, b); }
// 0x100B1460 — RwFrameTranslate.
P __cdecl FrameTranslate(P a, P b, P c) { return samp::Cdecl<P>(V(0x7F0E30, 0x40), a, b, c); }
// 0x100B1490 — RwFrameRotate around axis idx (table 0x1011736C, 12 bytes each).
P __cdecl FrameRotate(P a, int idx, P c) {
    return samp::Cdecl<P>(V(0x7F1010, 0x40), a, reinterpret_cast<P>(samp::VA(0x1011736C) + idx * 12), c, 1);
}
// 0x100B14E0: frame of an atomic, a clump or a camera.
P __cdecl Unk_100B14E0(RwObject* p) { return p ? p->frame : nullptr; }
// 0x100B14F0 — RpHAnimHierarchyUpdateMatrices(GetAnimHierarchyFromSkinClump(clump)).
P __cdecl UpdateHierarchyMatrices(P clump) { return samp::Cdecl<P>(0x7C51D0, samp::Cdecl<P>(0x734A40, clump)); }
// 0x100B1510 — RpAnimBlendClumpUpdateAnimations.
P __cdecl ClumpUpdateAnimations(P a, P b, P c) { return samp::Cdecl<P>(0x4D34F0, a, b, c); }
// 0x100B1530 — RwStreamOpen(type, access, data).
P __cdecl StreamOpen(int type, int access, P data) { return samp::Cdecl<P>(V(0x7ECEF0, 0x40), type, access, data); }
// 0x100B1570 — RwStreamClose.
P __cdecl StreamClose(P s, P data) { return samp::Cdecl<P>(V(0x7ECE20, 0x40), s, data); }
// 0x100B15B0 — RwStreamRead.
P __cdecl StreamRead(P s, P buf, int len) { return samp::Cdecl<P>(V(0x7EC9D0, 0x40), s, buf, len); }
// 0x100B15F0 — RwStreamFindChunk.
P __cdecl StreamFindChunk(P s, int type, P len, P ver) { return samp::Cdecl<P>(V(0x7ED2D0, 0x40), s, type, len, ver); }
// 0x100B1640 — RpClumpStreamRead.
P __cdecl ClumpStreamRead(P s) { return samp::Cdecl<P>(V(0x74B420, 0x50), s); }

namespace {
inline void BlockTexDictLoad(bool on) {   // 0x41B1D0: set to ret while loading from memory
    if (on) game::orig::UnprotectMemory(0x41B1D0, 1);
    *reinterpret_cast<uint8_t*>(0x41B1D0) = on ? 0xC3 : 0x64;
}
}

// 0x100B1680: a clump from memory (RW memory stream, chunk 0x10).
P __cdecl LoadClumpFromMemory(P mem) {
    P s = StreamOpen(2, 1, mem);
    if (!s) return nullptr;
    BlockTexDictLoad(true);
    G<uint8_t>(0x1015156C) = 1;
    if (!StreamFindChunk(s, 0x10, nullptr, nullptr)) {
        StreamClose(s, nullptr);
        *reinterpret_cast<uint8_t*>(0x41B1D0) = 0x64;
        G<uint8_t>(0x1015156C) = 0;
        return nullptr;
    }
    P clump = ClumpStreamRead(s);
    StreamClose(s, nullptr);
    *reinterpret_cast<uint8_t*>(0x41B1D0) = 0x64;
    G<uint8_t>(0x1015156C) = 0;
    return clump;
}
// 0x100B1710 — 0x5371F0(stream, model) → bool.
int __cdecl Unk_100B1710(P s, int model) { return samp::Cdecl<uint8_t>(0x5371F0, s, model); }
// 0x100B1730: a model's atomic from memory; on failure the stream isn't closed (same as in the original).
int __cdecl LoadAtomicFromMemory(P mem, int model) {
    P s = StreamOpen(2, 1, mem);
    if (!s) return 0;
    BlockTexDictLoad(true);
    G<uint8_t>(0x1015156C) = 1;
    if (!Unk_100B1710(s, model)) {
        *reinterpret_cast<uint8_t*>(0x41B1D0) = 0x64;
        G<uint8_t>(0x1015156C) = 0;
        return 0;
    }
    StreamClose(s, nullptr);
    game::orig::SetModelRefCount(model, 0);
    *reinterpret_cast<uint8_t*>(0x41B1D0) = 0x64;
    G<uint8_t>(0x1015156C) = 0;
    return 1;
}
// 0x100B17B0: frees a model and its texture dictionary if nobody else needs that.
int __cdecl Unk_100B17B0(int model) {
    void* mi = game::orig::GetModelInfo(model);
    if (!mi) return 0;
    int txd = game::orig::GetModelTxd(model);
    samp::Thiscall<void>(0x4C4D50, mi);
    if (!game::orig::TxdGetNumRefs(txd)) {
        game::orig::TxdRemove(txd);
        game::orig::TxdRemoveSlot(txd);
    }
    return 1;
}
// 0x100B1810
P __cdecl Unk_100B1810(P a) { return samp::Cdecl<P>(V(0x734820, 0x60), a); }
// 0x100B1850
P __cdecl Unk_100B1850(P a) { return samp::Cdecl<P>(V(0x7C7550, 0x40), a); }
// 0x100B1890
P __cdecl Unk_100B1890(P a) { return Unk_100B1850(static_cast<RpAtomic*>(Unk_100B1810(a))->geometry); }
// 0x100B18B0
P __cdecl Unk_100B18B0(P a) { return samp::Cdecl<P>(0x734B10, a); }
// 0x100B18E0
P __cdecl Unk_100B18E0(P a) { return samp::Cdecl<P>(0x4D60E0, a); }
// 0x100B1900
int __cdecl Unk_100B1900() { return 0; }
// 0x100B1910: registers GTA's collision plugin for clumps, with flag 0xC97B20 = 0 during the call.
P __cdecl RegisterCollisionPlugin(P a) {
    G<int>(0xC97B20) = 0;
    P r = samp::Cdecl<P>(V(0x74BDD0, 0x50), 0, a, 0x41B1A0, 0x41B1C0, 0x41B1B0);
    G<int>(0xC97B20) = 1;
    return r;
}
// 0x100B1970: the read/write callbacks of that plugin.
P __cdecl RegisterCollisionPluginStream(P a, P b) {
    G<int>(0xC97B20) = 0;
    P r = samp::Cdecl<P>(V(0x74BE70, 0x50), a, b, 0x41B2F0, 0x41B300);
    G<int>(0xC97B20) = 1;
    return r;
}
// 0x100B19D0
P __cdecl Unk_100B19D0() { return samp::Cdecl<P>(V(0x7F3560, 0x40), 1); }
// 0x100B1A00
P __cdecl Unk_100B1A00(RpClump* p, int n) {
    int count = reinterpret_cast<int>(ClumpGetNumAtomics(p));
    if (!count || n > count) return nullptr;
    return p->firstAtomicLink - offsetof(RpAtomic, clumpLink);
}
// 0x100B1A40: calls the pointer at 0x101173A0 with flag 0x1026B2B0 and buffer 0x1026B1A8 in object 0x1026B2A8.
int __cdecl Unk_100B1A40() {
    G<int>(0x1026B2B0) = 1;
    CRunningScriptGta* script = G<CRunningScriptGta*>(0x1026B2A8);
    script->currentIP = samp::VA(0x1026B1A8);
    reinterpret_cast<void(__thiscall*)(void*)>(G<uintptr_t>(0x101173A0))(script);
    int r = G<CRunningScriptGta*>(0x1026B2A8)->conditionResult;
    G<int>(0x1026B2B0) = 0;
    return r;
}
} // namespace rw

void InjectRwHelpersHooks() {

    RH_FN("rw::Unk_100B0B60",           0x100B0B60, &rw::Unk_100B0B60);
    RH_FN("rw::ClumpGetNumAtomics",           0x100B0B80, &rw::ClumpGetNumAtomics);
    RH_FN("rw::AtomicGetRenderCallback",           0x100B0BA0, &rw::AtomicGetRenderCallback);
    RH_FN("rw::Unk_100B0BC0",           0x100B0BC0, &rw::Unk_100B0BC0);
    RH_FN("rw::Unk_100B0BE0",           0x100B0BE0, &rw::Unk_100B0BE0);
    RH_FN("rw::Unk_100B0C00",           0x100B0C00, &rw::Unk_100B0C00);
    RH_FN("rw::FrameForAllObjects",     0x100B0C30, &rw::FrameForAllObjects);
    RH_FN("rw::Unk_100B0C70",           0x100B0C70, &rw::Unk_100B0C70);
    RH_FN("rw::Unk_100B0C80",           0x100B0C80, &rw::Unk_100B0C80);
    RH_FN("rw::RasterToD3DTexture",     0x100B0CA0, &rw::RasterToD3DTexture);
    RH_FN("rw::Unk_100B0CE0",           0x100B0CE0, &rw::Unk_100B0CE0);
    RH_FN("rw::DumpAtomicMaterials",    0x100B0D30, &rw::DumpAtomicMaterials);
    RH_FN("rw::DumpEntityMaterials",    0x100B0DD0, &rw::DumpEntityMaterials);
    RH_FN("rw::AtomicOrNull",           0x100B0DF0, &rw::AtomicOrNull);
    RH_FN("rw::Unk_100B0E10",           0x100B0E10, &rw::Unk_100B0E10);
    RH_FN("rw::RasterCreate",           0x100B0E40, &rw::RasterCreate);
    RH_FN("rw::TextureCreate",          0x100B0E90, &rw::TextureCreate);
    RH_FN("rw::TextureDestroy",         0x100B0ED0, &rw::TextureDestroy);
    RH_FN("rw::FrameCreate",           0x100B0F00, &rw::FrameCreate);
    RH_FN("rw::FrameDestroy",           0x100B0F40, &rw::FrameDestroy);
    RH_FN("rw::AtomicDestroy",           0x100B0F70, &rw::AtomicDestroy);
    RH_FN("rw::CameraCreate",           0x100B0FA0, &rw::CameraCreate);
    RH_FN("rw::RasterDestroy",          0x100B0FE0, &rw::RasterDestroy);
    RH_FN("rw::Unk_100B1010",           0x100B1010, &rw::Unk_100B1010);
    RH_FN("rw::WorldAddCamera",           0x100B1020, &rw::WorldAddCamera);
    RH_FN("rw::CameraClear",           0x100B1060, &rw::CameraClear);
    RH_FN("rw::CameraBeginUpdate",           0x100B1090, &rw::CameraBeginUpdate);
    RH_FN("rw::CameraEndUpdate",           0x100B10C0, &rw::CameraEndUpdate);
    RH_FN("rw::CameraSetFrame",           0x100B10F0, &rw::CameraSetFrame);
    RH_FN("rw::CameraSetRasters",           0x100B1120, &rw::CameraSetRasters);
    RH_FN("rw::ClumpRender",           0x100B1140, &rw::ClumpRender);
    RH_FN("rw::Unk_100B1170",           0x100B1170, &rw::Unk_100B1170);
    RH_FN("rw::Unk_100B11A0",           0x100B11A0, &rw::Unk_100B11A0);
    RH_FN("rw::Unk_100B11D0",           0x100B11D0, &rw::Unk_100B11D0);
    RH_FN("rw::CameraSetClipPlanes",           0x100B11F0, &rw::CameraSetClipPlanes);
    RH_FN("rw::CameraSetViewWindow",           0x100B1240, &rw::CameraSetViewWindow);
    RH_FN("rw::LightCreate",           0x100B1270, &rw::LightCreate);
    RH_FN("rw::Unk_100B12B0",           0x100B12B0, &rw::Unk_100B12B0);
    RH_FN("rw::LightSetColor",           0x100B12E0, &rw::LightSetColor);
    RH_FN("rw::Unk_100B1310",           0x100B1310, &rw::Unk_100B1310);
    RH_FN("rw::WorldAddLight",           0x100B1330, &rw::WorldAddLight);
    RH_FN("rw::WorldRemoveLight",           0x100B1370, &rw::WorldRemoveLight);
    RH_FN("rw::SetRenderWareCamera",           0x100B13B0, &rw::SetRenderWareCamera);
    RH_FN("rw::Unk_100B13C0",           0x100B13C0, &rw::Unk_100B13C0);
    RH_FN("rw::ClumpDestroy",           0x100B13F0, &rw::ClumpDestroy);
    RH_FN("rw::CameraSetProjection",           0x100B1430, &rw::CameraSetProjection);
    RH_FN("rw::FrameTranslate",           0x100B1460, &rw::FrameTranslate);
    RH_FN("rw::FrameRotate",           0x100B1490, &rw::FrameRotate);
    RH_FN("rw::Unk_100B14E0",           0x100B14E0, &rw::Unk_100B14E0);
    RH_FN("rw::UpdateHierarchyMatrices", 0x100B14F0, &rw::UpdateHierarchyMatrices);
    RH_FN("rw::ClumpUpdateAnimations",           0x100B1510, &rw::ClumpUpdateAnimations);
    RH_FN("rw::StreamOpen",             0x100B1530, &rw::StreamOpen);
    RH_FN("rw::StreamClose",            0x100B1570, &rw::StreamClose);
    RH_FN("rw::StreamRead",             0x100B15B0, &rw::StreamRead);
    RH_FN("rw::StreamFindChunk",        0x100B15F0, &rw::StreamFindChunk);
    RH_FN("rw::ClumpStreamRead",        0x100B1640, &rw::ClumpStreamRead);
    RH_FN("rw::LoadClumpFromMemory",    0x100B1680, &rw::LoadClumpFromMemory);
    RH_FN("rw::Unk_100B1710",           0x100B1710, &rw::Unk_100B1710);
    RH_FN("rw::LoadAtomicFromMemory",   0x100B1730, &rw::LoadAtomicFromMemory);
    RH_FN("rw::Unk_100B17B0",           0x100B17B0, &rw::Unk_100B17B0);
    RH_FN("rw::Unk_100B1810",           0x100B1810, &rw::Unk_100B1810);
    RH_FN("rw::Unk_100B1850",           0x100B1850, &rw::Unk_100B1850);
    RH_FN("rw::Unk_100B1890",           0x100B1890, &rw::Unk_100B1890);
    RH_FN("rw::Unk_100B18B0",           0x100B18B0, &rw::Unk_100B18B0);
    RH_FN("rw::Unk_100B18E0",           0x100B18E0, &rw::Unk_100B18E0);
    RH_FN("rw::Unk_100B1900",           0x100B1900, &rw::Unk_100B1900);
    RH_FN("rw::RegisterCollisionPlugin",           0x100B1910, &rw::RegisterCollisionPlugin);
    RH_FN("rw::RegisterCollisionPluginStream",           0x100B1970, &rw::RegisterCollisionPluginStream);
    RH_FN("rw::Unk_100B19D0",           0x100B19D0, &rw::Unk_100B19D0);
    RH_FN("rw::Unk_100B1A00",           0x100B1A00, &rw::Unk_100B1A00);
    RH_FN("rw::Unk_100B1A40",           0x100B1A40, &rw::Unk_100B1A40);
}
