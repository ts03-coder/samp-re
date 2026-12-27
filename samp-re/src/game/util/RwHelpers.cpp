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
inline void* GetModelInfo(int model) { return samp::Stdcall<void*>(0x100A71B0, model); }
inline CChat* Chat() { return samp::Var<CChat*>(samp::addr::pChat); }
}

namespace rw {
using P = void*;

// 0x100B0B60: a function from RwEngineInstance (+0x20)(a, b); the result is overwritten (eax = a).
P __cdecl Unk_100B0B60(P a, P b) {
    auto* eng = G<uint8_t*>(0xC97B24);
    reinterpret_cast<void(__cdecl*)(P, P)>(*reinterpret_cast<uintptr_t*>(eng + 0x20))(a, b);
    return a;
}
// 0x100B0B80
P __cdecl Unk_100B0B80(P a) { return samp::Cdecl<P>(0x7498E0, a); }
// 0x100B0BA0: field +0x48 of an atomic (type 1).
P __cdecl Unk_100B0BA0(uint8_t* o) { return o && o[0] == 1 ? *reinterpret_cast<P*>(o + 0x48) : nullptr; }
// 0x100B0BC0: address of +0x7C in an atomic (type 1).
P __cdecl Unk_100B0BC0(uint8_t* o) { return o && o[0] == 1 ? o + 0x7C : nullptr; }
// 0x100B0BE0: clears field +0x14 of the model info.
P __cdecl Unk_100B0BE0(int model) {
    auto* mi = static_cast<uint8_t*>(GetModelInfo(model));
    if (mi) *reinterpret_cast<int*>(mi + 0x14) = 0;
    return mi;
}
// 0x100B0C00
P __cdecl Unk_100B0C00(P a, P b, P c) { return samp::Cdecl<P>(0x749B70, a, b, c); }
// 0x100B0C30 — RpClumpForAllAtomics.
P __cdecl ClumpForAllAtomics(P clump, P cb, P data) { return samp::Cdecl<P>(V(0x7F1200, 0x40), clump, cb, data); }
// 0x100B0C70: the result is overwritten (eax = a).
P __cdecl Unk_100B0C70(P a) { samp::Cdecl<void>(0x74C800, a); return a; }
// 0x100B0C80: 0x74C7D0(a, 0xFFF); the result is overwritten (eax = a).
P __cdecl Unk_100B0C80(P a) { samp::Cdecl<void>(0x74C7D0, a, 0xFFF); return a; }
// 0x100B0CA0: D3D texture of a raster (+0x34).
P __stdcall RasterToD3DTexture(uint8_t* r) { return r ? *reinterpret_cast<P*>(r + 0x34) : nullptr; }
// 0x100B0CE0: replaces a raster's D3D texture and Release()s the old one. Does nothing if there was no old one.
void __stdcall Unk_100B0CE0(uint8_t* r, P tex) {
    if (!r) return;
    P& slot = *reinterpret_cast<P*>(r + 0x34);
    if (!slot) return;
    (*reinterpret_cast<unsigned long(__stdcall***)(P)>(slot))[2](slot);   // IUnknown::Release
    slot = tex;
}
// 0x100B0D30: callback: prints an atomic's materials and textures to the chat.
P __cdecl DumpAtomicMaterials(uint8_t* atomic) {
    if (atomic[0] != 1) return atomic;
    uint8_t* geom = *reinterpret_cast<uint8_t**>(atomic + 0x18);
    if (!geom) return atomic;
    int n = *reinterpret_cast<int*>(geom + 0x24);
    if (Chat()) Chat()->AddInfoMessage("NumMaterials = %d", n);
    for (int i = 0; i < n; ++i) {
        auto* mat = (*reinterpret_cast<uint8_t***>((*reinterpret_cast<uint8_t**>(atomic + 0x18)) + 0x20))[i];
        if (!mat) continue;
        uint8_t* tex = *reinterpret_cast<uint8_t**>(mat);
        if (!Chat()) continue;
        if (tex) Chat()->AddInfoMessage("Material Index: %d TextureName: %s", i, reinterpret_cast<const char*>(tex + 0x10));
        else Chat()->AddInfoMessage("Material Index: %d Texture: NULL", i);
    }
    return atomic;
}
// 0x100B0DD0: prints the materials of all atomics in the entity's clump (+4).
P __stdcall DumpEntityMaterials(uint8_t* e) {
    P clump = *reinterpret_cast<P*>(e + 4);
    if (!clump) return nullptr;
    return ClumpForAllAtomics(clump, reinterpret_cast<P>(samp::VA(0x100B0D30)), nullptr);
}
// 0x100B0DF0: callback: an atomic (type 1) or 0.
P __cdecl AtomicOrNull(uint8_t* o) { return o[0] == 1 ? o : nullptr; }
// 0x100B0E10
P __stdcall Unk_100B0E10(uint8_t* e) {
    P clump = *reinterpret_cast<P*>(e + 4);
    if (!clump) return nullptr;
    return ClumpForAllAtomics(clump, reinterpret_cast<P>(samp::VA(0x100B0DF0)), nullptr);
}
// 0x100B0E40 — RwRasterCreate.
P __cdecl RasterCreate(int w, int h, int depth, int flags) { return samp::Cdecl<P>(V(0x7FB230, 0x40), w, h, depth, flags); }
// 0x100B0E90 — RwTextureCreate.
P __cdecl TextureCreate(P raster) { return samp::Cdecl<P>(V(0x7F37C0, 0x40), raster); }
// 0x100B0ED0 — RwTextureDestroy.
P __cdecl TextureDestroy(P tex) { return samp::Cdecl<P>(V(0x7F3820, 0x40), tex); }
// 0x100B0F00
P __cdecl Unk_100B0F00() { return samp::Cdecl<P>(V(0x7F0410, 0x40)); }
// 0x100B0F40
P __cdecl Unk_100B0F40(P a) { return samp::Cdecl<P>(V(0x7F05A0, 0x40), a); }
// 0x100B0F70
P __cdecl Unk_100B0F70(P a) { return samp::Cdecl<P>(V(0x749DC0, 0x50), a); }
// 0x100B0FA0
P __cdecl Unk_100B0FA0() { return samp::Cdecl<P>(V(0x7EE4F0, 0x40)); }
// 0x100B0FE0 — RwRasterDestroy.
P __cdecl RasterDestroy(P r) { return samp::Cdecl<P>(V(0x7FB020, 0x40), r); }
// 0x100B1010
P __cdecl Unk_100B1010(P a) { return samp::Cdecl<P>(0x705B60, a); }
// 0x100B1020: a world function (Scene.m_pRpWorld, a).
P __cdecl Unk_100B1020(P a) {
    P w = Scene();
    if (!w) return nullptr;
    return samp::Cdecl<P>(V(0x750F20, 0x50), w, a);
}
// 0x100B1060
P __cdecl Unk_100B1060(P a, P b, P c) { return samp::Cdecl<P>(V(0x7EE340, 0x40), a, b, c); }
// 0x100B1090
P __cdecl Unk_100B1090(P a) { return samp::Cdecl<P>(V(0x7EE190, 0x40), a); }
// 0x100B10C0
P __cdecl Unk_100B10C0(P a) { return samp::Cdecl<P>(V(0x7EE180, 0x40), a); }
// 0x100B10F0
P __cdecl Unk_100B10F0(P a, P b) { return samp::Cdecl<P>(V(0x804EF0, 0x40), a, b); }
// 0x100B1120: two fields, +0x60/+0x64.
void __cdecl Unk_100B1120(uint8_t* p, int a, int b) {
    *reinterpret_cast<int*>(p + 0x60) = a;
    *reinterpret_cast<int*>(p + 0x64) = b;
}
// 0x100B1140
P __cdecl Unk_100B1140(P a) { return samp::Cdecl<P>(V(0x749B20, 0x50), a); }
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
// 0x100B11F0: f1(a, b), then f2(a, c).
P __cdecl Unk_100B11F0(P a, P b, P c) {
    uintptr_t f1 = 0x7EE2E0, f2 = 0x7EE210;
    if (G<int>(0x1026E870) == 1) {
        f1 = 0x7EE2A0;
        f2 = 0x7EE1D0;
    }
    samp::Cdecl<void>(f1, a, b);
    return samp::Cdecl<P>(f2, a, c);
}
// 0x100B1240
P __cdecl Unk_100B1240(P a, P b) { return samp::Cdecl<P>(V(0x7EE410, 0x40), a, b); }
// 0x100B1270
P __cdecl Unk_100B1270(P a) { return samp::Cdecl<P>(V(0x752110, 0x50), a); }
// 0x100B12B0
P __cdecl Unk_100B12B0(P a, P b) { return samp::Cdecl<P>(V(0x74A4F0, 0x50), a, b); }
// 0x100B12E0
P __cdecl Unk_100B12E0(P a, P b) { return samp::Cdecl<P>(V(0x751A90, 0x50), a, b); }
// 0x100B1310
P __cdecl Unk_100B1310(P a, P b) { return samp::Cdecl<P>(0x751A70, a, b); }
// 0x100B1330 / 0x100B1370
P __cdecl Unk_100B1330(P a) {
    P w = Scene();
    return w ? samp::Cdecl<P>(V(0x751910, 0x50), w, a) : nullptr;
}
P __cdecl Unk_100B1370(P a) {
    P w = Scene();
    return w ? samp::Cdecl<P>(V(0x751960, 0x50), w, a) : nullptr;
}
// 0x100B13B0
P __cdecl Unk_100B13B0(P a) { return samp::Cdecl<P>(0x7328C0, a); }
// 0x100B13C0
P __cdecl Unk_100B13C0(P a) { return a ? samp::Cdecl<P>(0x749F70, a) : nullptr; }
// 0x100B13F0
P __cdecl Unk_100B13F0(P a) { return samp::Cdecl<P>(V(0x74A310, 0x50), a); }
// 0x100B1430
P __cdecl Unk_100B1430(P a, P b) { return samp::Cdecl<P>(V(0x7EE3A0, 0x40), a, b); }
// 0x100B1460
P __cdecl Unk_100B1460(P a, P b, P c) { return samp::Cdecl<P>(V(0x7F0E30, 0x40), a, b, c); }
// 0x100B1490: with element idx of table 0x1011736C (12 bytes each).
P __cdecl Unk_100B1490(P a, int idx, P c) {
    return samp::Cdecl<P>(V(0x7F1010, 0x40), a, reinterpret_cast<P>(samp::VA(0x1011736C) + idx * 12), c, 1);
}
// 0x100B14E0: field +4.
P __cdecl Unk_100B14E0(uint8_t* p) { return p ? *reinterpret_cast<P*>(p + 4) : nullptr; }
// 0x100B14F0 — RpHAnimHierarchyUpdateMatrices(GetAnimHierarchyFromSkinClump(clump)).
P __cdecl UpdateHierarchyMatrices(P clump) { return samp::Cdecl<P>(0x7C51D0, samp::Cdecl<P>(0x734A40, clump)); }
// 0x100B1510
P __cdecl Unk_100B1510(P a, P b, P c) { return samp::Cdecl<P>(0x4D34F0, a, b, c); }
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
    samp::Stdcall<void>(0x100B3EA0, model, 0);
    *reinterpret_cast<uint8_t*>(0x41B1D0) = 0x64;
    G<uint8_t>(0x1015156C) = 0;
    return 1;
}
// 0x100B17B0: frees a model and its texture dictionary if nobody else needs that.
int __cdecl Unk_100B17B0(int model) {
    void* mi = GetModelInfo(model);
    if (!mi) return 0;
    int txd = samp::Stdcall<int>(0x100B3DF0, model);
    samp::Thiscall<void>(0x4C4D50, mi);
    if (!samp::Cdecl<int>(0x100B3160, txd)) {
        samp::Cdecl<void>(0x100B3120, txd);
        samp::Cdecl<void>(0x100B3140, txd);
    }
    return 1;
}
// 0x100B1810
P __cdecl Unk_100B1810(P a) { return samp::Cdecl<P>(V(0x734820, 0x60), a); }
// 0x100B1850
P __cdecl Unk_100B1850(P a) { return samp::Cdecl<P>(V(0x7C7550, 0x40), a); }
// 0x100B1890
P __cdecl Unk_100B1890(P a) { return Unk_100B1850(*reinterpret_cast<P*>(static_cast<uint8_t*>(Unk_100B1810(a)) + 0x18)); }
// 0x100B18B0
P __cdecl Unk_100B18B0(P a) { return samp::Cdecl<P>(0x734B10, a); }
// 0x100B18E0
P __cdecl Unk_100B18E0(P a) { return samp::Cdecl<P>(0x4D60E0, a); }
// 0x100B1900
int __cdecl Unk_100B1900() { return 0; }
// 0x100B1910: with flag 0xC97B20 = 0 during the call.
P __cdecl Unk_100B1910(P a) {
    G<int>(0xC97B20) = 0;
    P r = samp::Cdecl<P>(V(0x74BDD0, 0x50), 0, a, 0x41B1A0, 0x41B1C0, 0x41B1B0);
    G<int>(0xC97B20) = 1;
    return r;
}
// 0x100B1970
P __cdecl Unk_100B1970(P a, P b) {
    G<int>(0xC97B20) = 0;
    P r = samp::Cdecl<P>(V(0x74BE70, 0x50), a, b, 0x41B2F0, 0x41B300);
    G<int>(0xC97B20) = 1;
    return r;
}
// 0x100B19D0
P __cdecl Unk_100B19D0() { return samp::Cdecl<P>(V(0x7F3560, 0x40), 1); }
// 0x100B1A00
P __cdecl Unk_100B1A00(uint8_t* p, int n) {
    int count = reinterpret_cast<int>(Unk_100B0B80(p));
    if (!count || n > count) return nullptr;
    return *reinterpret_cast<uint8_t**>(p + 8) - 0x40;
}
// 0x100B1A40: calls the pointer at 0x101173A0 with flag 0x1026B2B0 and buffer 0x1026B1A8 in object 0x1026B2A8.
int __cdecl Unk_100B1A40() {
    G<int>(0x1026B2B0) = 1;
    uint8_t* obj = G<uint8_t*>(0x1026B2A8);
    *reinterpret_cast<uintptr_t*>(obj + 0x14) = samp::VA(0x1026B1A8);
    reinterpret_cast<void(__thiscall*)(void*)>(G<uintptr_t>(0x101173A0))(obj);
    int r = *reinterpret_cast<int*>(G<uint8_t*>(0x1026B2A8) + 0xC5);
    G<int>(0x1026B2B0) = 0;
    return r;
}
} // namespace rw

void InjectRwHelpersHooks() {

    RH_FN("rw::Unk_100B0B60",           0x100B0B60, &rw::Unk_100B0B60);
    RH_FN("rw::Unk_100B0B80",           0x100B0B80, &rw::Unk_100B0B80);
    RH_FN("rw::Unk_100B0BA0",           0x100B0BA0, &rw::Unk_100B0BA0);
    RH_FN("rw::Unk_100B0BC0",           0x100B0BC0, &rw::Unk_100B0BC0);
    RH_FN("rw::Unk_100B0BE0",           0x100B0BE0, &rw::Unk_100B0BE0);
    RH_FN("rw::Unk_100B0C00",           0x100B0C00, &rw::Unk_100B0C00);
    RH_FN("rw::ClumpForAllAtomics",     0x100B0C30, &rw::ClumpForAllAtomics);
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
    RH_FN("rw::Unk_100B0F00",           0x100B0F00, &rw::Unk_100B0F00);
    RH_FN("rw::Unk_100B0F40",           0x100B0F40, &rw::Unk_100B0F40);
    RH_FN("rw::Unk_100B0F70",           0x100B0F70, &rw::Unk_100B0F70);
    RH_FN("rw::Unk_100B0FA0",           0x100B0FA0, &rw::Unk_100B0FA0);
    RH_FN("rw::RasterDestroy",          0x100B0FE0, &rw::RasterDestroy);
    RH_FN("rw::Unk_100B1010",           0x100B1010, &rw::Unk_100B1010);
    RH_FN("rw::Unk_100B1020",           0x100B1020, &rw::Unk_100B1020);
    RH_FN("rw::Unk_100B1060",           0x100B1060, &rw::Unk_100B1060);
    RH_FN("rw::Unk_100B1090",           0x100B1090, &rw::Unk_100B1090);
    RH_FN("rw::Unk_100B10C0",           0x100B10C0, &rw::Unk_100B10C0);
    RH_FN("rw::Unk_100B10F0",           0x100B10F0, &rw::Unk_100B10F0);
    RH_FN("rw::Unk_100B1120",           0x100B1120, &rw::Unk_100B1120);
    RH_FN("rw::Unk_100B1140",           0x100B1140, &rw::Unk_100B1140);
    RH_FN("rw::Unk_100B1170",           0x100B1170, &rw::Unk_100B1170);
    RH_FN("rw::Unk_100B11A0",           0x100B11A0, &rw::Unk_100B11A0);
    RH_FN("rw::Unk_100B11D0",           0x100B11D0, &rw::Unk_100B11D0);
    RH_FN("rw::Unk_100B11F0",           0x100B11F0, &rw::Unk_100B11F0);
    RH_FN("rw::Unk_100B1240",           0x100B1240, &rw::Unk_100B1240);
    RH_FN("rw::Unk_100B1270",           0x100B1270, &rw::Unk_100B1270);
    RH_FN("rw::Unk_100B12B0",           0x100B12B0, &rw::Unk_100B12B0);
    RH_FN("rw::Unk_100B12E0",           0x100B12E0, &rw::Unk_100B12E0);
    RH_FN("rw::Unk_100B1310",           0x100B1310, &rw::Unk_100B1310);
    RH_FN("rw::Unk_100B1330",           0x100B1330, &rw::Unk_100B1330);
    RH_FN("rw::Unk_100B1370",           0x100B1370, &rw::Unk_100B1370);
    RH_FN("rw::Unk_100B13B0",           0x100B13B0, &rw::Unk_100B13B0);
    RH_FN("rw::Unk_100B13C0",           0x100B13C0, &rw::Unk_100B13C0);
    RH_FN("rw::Unk_100B13F0",           0x100B13F0, &rw::Unk_100B13F0);
    RH_FN("rw::Unk_100B1430",           0x100B1430, &rw::Unk_100B1430);
    RH_FN("rw::Unk_100B1460",           0x100B1460, &rw::Unk_100B1460);
    RH_FN("rw::Unk_100B1490",           0x100B1490, &rw::Unk_100B1490);
    RH_FN("rw::Unk_100B14E0",           0x100B14E0, &rw::Unk_100B14E0);
    RH_FN("rw::UpdateHierarchyMatrices", 0x100B14F0, &rw::UpdateHierarchyMatrices);
    RH_FN("rw::Unk_100B1510",           0x100B1510, &rw::Unk_100B1510);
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
    RH_FN("rw::Unk_100B1910",           0x100B1910, &rw::Unk_100B1910);
    RH_FN("rw::Unk_100B1970",           0x100B1970, &rw::Unk_100B1970);
    RH_FN("rw::Unk_100B19D0",           0x100B19D0, &rw::Unk_100B19D0);
    RH_FN("rw::Unk_100B1A00",           0x100B1A00, &rw::Unk_100B1A00);
    RH_FN("rw::Unk_100B1A40",           0x100B1A40, &rw::Unk_100B1A40);
}
