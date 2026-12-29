// Game layer helpers (0x100B3590–0x100B4010): weapon models, GTA tasks, model info,
// ped slot tables (0x1026BC60/0x1026BFA8/0x1026B908), sphere visibility, replacing building models.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
inline uintptr_t V(uintptr_t us, uintptr_t d) { return G<int>(0x1026E870) == 1 ? us : us + d; }
inline uintptr_t Vtbl(const void* p) { return *static_cast<const uintptr_t*>(p); }
inline bool IsGtaVtbl(uintptr_t v) { return v >= 0x800000 && v <= 0x900000; }
inline void** PedSlotPtrs() { return &G<void*>(0x1026BC60); }          // 210 GTA peds
inline uint8_t* PedSlotData() { return &G<uint8_t>(0x1026BFA8); }       // 210 × 16 bytes
inline bool IsPedModelInfo(int model) {
    if (model < 0 || model > 30000) return false;
    CModelInfoGta* mi = game::orig::GetModelInfo(model);
    return mi && Vtbl(mi) == 0x85BDC0;
}
}

namespace game {
// 0x100B3590: weapon model by weapon id (1..46), otherwise -1.
int __stdcall GetWeaponModel(int weapon) {
    static const int16_t kModels[46] = {
        331, 333, 334, 335, 336, 337, 338, 339, 341, 321, 322, 323, 324, 325, 326, 342, 343, 344, -1, -1, -1, 346, 347,
        348, 349, 350, 351, 352, 353, 355, 356, 372, 357, 358, 359, 360, 361, 362, 363, 364, 365, 366, 367, 368, 369, 371};
    if (static_cast<unsigned>(weapon - 1) > 0x2D) return -1;
    return kModels[weapon - 1];
}
// 0x100B37C0 / 0x100B3810: subtask (vtable +8) / task type (vtable +0x10), if the vtable points into GTA code.
void* __cdecl GetSubTask(void* task) {
    if (!task || !IsGtaVtbl(Vtbl(task))) return nullptr;
    return (*reinterpret_cast<void*(__thiscall***)(void*)>(task))[2](task);
}
int __cdecl GetTaskType(void* task) {
    if (!task || !IsGtaVtbl(Vtbl(task))) return 0;
    return (*reinterpret_cast<int(__thiscall***)(void*)>(task))[4](task);
}
// 0x100B3860: address of the string 0x100ED41C.
const char* __cdecl Unk_100B3860() { return reinterpret_cast<const char*>(samp::VA(0x100ED41C)); }
// 0x100B3870 / 0x100B38B0 / 0x100B38F0: CPedModelInfo vtable entries (+0x28/+0x2C/+0x24) for a ped model.
int __cdecl GetModelAnimGroup(int model) {
    if (!IsPedModelInfo(model)) return 0;
    return reinterpret_cast<int*>(Vtbl(game::orig::GetModelInfo(model)))[0x28 / 4];
}
int __cdecl Unk_100B38B0(int model) {
    if (!IsPedModelInfo(model)) return 0;
    return reinterpret_cast<int*>(Vtbl(game::orig::GetModelInfo(model)))[0x2C / 4];
}
int __cdecl Unk_100B38F0(int model) {
    if (!IsPedModelInfo(model)) return 0;
    return reinterpret_cast<int*>(Vtbl(game::orig::GetModelInfo(model)))[0x24 / 4];
}
// 0x100B3930 — CEntity::GetIsOnScreen (0x534540), returned as bool.
int __stdcall IsEntityOnScreen(void* e) { return samp::Thiscall<void*>(0x534540, e) != nullptr; }
// 0x100B3960 — RwCameraFrustumTestSphere with GTA's camera (0xC1703C).
void* __cdecl CameraTestSphere(void* a) {
    void* cam = Abs<void*>(0xC1703C);
    if (!cam) return nullptr;
    return samp::Cdecl<void*>(V(0x7EE2D0, 0x40), cam, a);
}
// 0x100B39B0: a sphere (center, radius) is in view of the RW camera.
int __stdcall IsSphereVisible(const float* center, float radius) {
    float sphere[4] = {center[0], center[1], center[2], radius};
    void* cam = Abs<void*>(0xC1703C);
    if (!cam) return 0;
    return samp::Cdecl<int>(V(0x7EE2D0, 0x40), cam, sphere);
}
// 0x100B3A20: deletes the driver of a vehicle if it is not a player (ped types 0 and 1).
void __stdcall DeleteVehicleDriver(CVehicleGta* e) {
    if (!e) return;
    CPedGta* driver = e->driver;
    if (!driver) return;
    int type = driver->pedType;
    if (!type || type == 1) return;
    (*reinterpret_cast<void(__thiscall***)(void*, int)>(driver))[0](driver, 1);
    e->driver = nullptr;
}
// 0x100B3A70: clears the ped slot tables.
void __cdecl ClearPedSlots() {
    std::memset(PedSlotPtrs(), 0, 0xD2 * 4);
    std::memset(PedSlotData(), 0, 0x348 * 4);
}
// 0x100B3A90: puts a GTA ped into a slot (the slot data is zeroed).
void __stdcall SetPedSlot(uint8_t slot, void* ped) {
    PedSlotPtrs()[slot] = ped;
    std::memset(PedSlotData() + slot * 16, 0, 16);
}
// 0x100B3AC0: the GTA ped in a slot.
void* __stdcall GetPedSlot(uint8_t slot) { return PedSlotPtrs()[slot]; }
// 0x100B3AD0: slot of a GTA ped (0 if there is none).
uint8_t __stdcall FindPedSlot(void* ped) {
    for (uint8_t i = 0; i != 0xD2; ++i)
        if (PedSlotPtrs()[i] == ped) return i;
    return 0;
}
// 0x100B3B00: slot data (4 dwords).
void __stdcall SetPedSlotData(uint8_t slot, int a, int b, int c, int d) {
    if (slot >= 0xD2) return;
    int* p = reinterpret_cast<int*>(PedSlotData() + slot * 16);
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
}
// 0x100B3B40
void* __stdcall GetPedSlotData(uint8_t slot) { return slot < 0xD2 ? PedSlotData() + slot * 16 : nullptr; }
// 0x100B3B60: finds a ped's slot by its RwObject.
uint8_t __stdcall FindPedSlotByRwObject(void* rw) {
    for (uint8_t i = 0; i != 0xD2; ++i) {
        auto* p = static_cast<CPedGta*>(PedSlotPtrs()[i]);
        if (p && p->rwObject && p->rwObject == rw) return i;
    }
    return 0;
}
// 0x100B3BA0: the first dword of the nodes of an animation association (0x4D3A60).
int __stdcall GetAnimHash(void* a, void* b) {
    auto* r = samp::Cdecl<CAnimAssociationGta*>(0x4D3A60, a, b);
    return r ? *r->nodes : 0;
}
// 0x100B3BF0 — CKeyGen::GetUppercaseKey.
int __stdcall GetUppercaseKey(void* a) { return samp::Cdecl<int>(0x53CF30, a); }
// 0x100B3C20 / 0x100B3C30: table 0x1026B908 (one byte each).
int __stdcall GetSlotValue_B908(uint8_t i) { return (&G<int>(0x1026B908))[i]; }
void __stdcall SetSlotValue_B908(uint8_t i, int v) { (&G<int>(0x1026B908))[i] = v; }
// 0x100B3C50: the model has a draw distance (5 kinds of CBaseModelInfo).
int __stdcall ModelHasDrawDist(void* mi) {
    if (!mi) return 0;
    uintptr_t v = Vtbl(mi);
    return v == 0x85BBF0 || v == 0x85BC30 || v == 0x85BC70 || v == 0x85BCB0 || v == 0x85BCF0;
}
// 0x100B3C90
int __stdcall Unk_100B3C90(int* p) { return *p; }
// 0x100B3CA0: swaps vtable 0x85BBF0 for 0x85BD30.
void __stdcall Unk_100B3CA0(uintptr_t* mi) {
    if (mi && *mi == 0x85BBF0) *mi = 0x85BD30;
}
// 0x100B3CC0 / 0x100B3CD0: draw distance of a model.
void __stdcall SetModelDrawDist(CModelInfoGta* mi, float d) { mi->drawDistance = d; }
float __stdcall GetModelDrawDist(CModelInfoGta* mi) { return mi->drawDistance; }
// 0x100B3CE0
int __stdcall IsValidModel(int model) {
    CModelInfoGta* mi = game::orig::GetModelInfo(model);
    return mi && Vtbl(mi) + 0x14 != 0;
}
// 0x100B3D10: the RwObject of a model.
int __stdcall GetModelRwObject(int model) { return game::orig::GetModelInfo(model)->rwObject; }
// 0x100B3D40 / 0x100B3D70: sets the RwObject and calls vtable +0x40 / +0x3C (v).
void __stdcall SetModelClump(int model, int v) {
    CModelInfoGta* mi = game::orig::GetModelInfo(model);
    mi->rwObject = v;
    (*reinterpret_cast<void(__thiscall***)(void*, int)>(mi))[0x40 / 4](mi, v);
}
void __stdcall SetModelAtomic(int model, int v) {
    CModelInfoGta* mi = game::orig::GetModelInfo(model);
    mi->rwObject = v;
    (*reinterpret_cast<void(__thiscall***)(void*, int)>(mi))[0x3C / 4](mi, v);
}
// 0x100B3DA0 — CBaseModelInfo 0x4C4BC0(v, 0).
int __stdcall SetModelColModel(int model, int v) { return samp::Thiscall<int>(0x4C4BC0, game::orig::GetModelInfo(model), v, 0); }
// 0x100B3DD0 / 0x100B3DF0: texture dictionary of a model.
void __stdcall SetModelTxd(int model, int txd) { game::orig::GetModelInfo(model)->txd = static_cast<uint16_t>(txd); }
int __stdcall GetModelTxd(int model) {
    CModelInfoGta* mi = game::orig::GetModelInfo(model);
    return mi ? mi->txd : -1;
}
// 0x100B3E30
void __cdecl Unk_100B3E30(int v) { Abs<int>(0x9689E0) = v; }
// 0x100B3E40: collision of a model.
void* __stdcall GetModelColInfo(int model) { return game::orig::GetModelInfo(model)->colModel; }
// 0x100B3E70 / 0x100B3EA0: reference count of a model.
uint16_t __stdcall GetModelRefCount(int model) { return game::orig::GetModelInfo(model)->refCount; }
void __stdcall SetModelRefCount(int model, int v) {
    if (CModelInfoGta* mi = game::orig::GetModelInfo(model)) mi->refCount = static_cast<uint16_t>(v);
}
// 0x100B3ED0: changes buildings with the given model to newModel (pool 0xB74498).
// Same as in the original, it walks from the slot map of the pool, not from its objects.
void __cdecl ReplaceBuildingModel(int model, int newModel) {
    struct { uintptr_t vtbl; uint8_t pad[0x3C]; void* gta; int handle; } fake = {};   // CEntity on the stack
    fake.vtbl = samp::VA(0x100EC28C);
    auto* e = reinterpret_cast<CEntityGta*>(Abs<CPoolGta*>(0xB74498)->slots);
    for (int i = 0; i < 14000; ++i, ++e) {
        if (!e || e->modelIndex != model) continue;
        fake.gta = e;
        reinterpret_cast<CEntity*>(&fake)->RemoveFromWorld();
        reinterpret_cast<CEntity*>(&fake)->SetModelIndex(newModel);
    }
}
// 0x100B3F60 — 0x410CE0(a, 0) → bool.
uint8_t __cdecl Unk_100B3F60(void* a) { return samp::Cdecl<uint8_t>(0x410CE0, a, 0); }
// 0x100B3F80: train/tram (538, 570, 537, 569, 449); the model is stored in 0x1026B8FC.
int __stdcall IsTrainModel(CVehicleGta* veh) {
    if (!veh) return 0;
    int m = veh->modelIndex;
    G<int>(0x1026B8FC) = m;
    return m == 538 || m == 570 || m == 537 || m == 569 || m == 449;
}
// 0x100B3FD0: the vehicle is towed by one with a driver inside.
int __stdcall IsTowedByOccupiedVehicle(CVehicleGta* p) {
    if (!p) return 0;
    CVehicleGta* t = p->tractor;
    if (!t) return 0;
    G<CVehicleGta*>(0x1026B900) = t;
    CPedGta* d = t->driver;
    return d && (d->pedFlags & 0x100) ? 1 : 0;
}
// 0x100B4010
double __cdecl FloatSub(float a, float b) { return static_cast<double>(a) - b; }
} // namespace game

void InjectModelInfoHooks() {
    RH_FN("game::GetWeaponModel",         0x100B3590, &game::GetWeaponModel);
    RH_FN("game::GetSubTask",             0x100B37C0, &game::GetSubTask);
    RH_FN("game::GetTaskType",            0x100B3810, &game::GetTaskType);
    RH_FN("game::Unk_100B3860",           0x100B3860, &game::Unk_100B3860);
    RH_FN("game::GetModelAnimGroup",      0x100B3870, &game::GetModelAnimGroup);
    RH_FN("game::Unk_100B38B0",           0x100B38B0, &game::Unk_100B38B0);
    RH_FN("game::Unk_100B38F0",           0x100B38F0, &game::Unk_100B38F0);
    RH_FN("game::IsEntityOnScreen",           0x100B3930, &game::IsEntityOnScreen);
    RH_FN("game::CameraTestSphere",           0x100B3960, &game::CameraTestSphere);
    RH_FN("game::IsSphereVisible",        0x100B39B0, &game::IsSphereVisible);
    RH_FN("game::DeleteVehicleDriver",           0x100B3A20, &game::DeleteVehicleDriver);
    RH_FN("game::ClearPedSlots",          0x100B3A70, &game::ClearPedSlots);
    RH_FN("game::SetPedSlot",             0x100B3A90, &game::SetPedSlot);
    RH_FN("game::GetPedSlot",             0x100B3AC0, &game::GetPedSlot);
    RH_FN("game::FindPedSlot",            0x100B3AD0, &game::FindPedSlot);
    RH_FN("game::SetPedSlotData",         0x100B3B00, &game::SetPedSlotData);
    RH_FN("game::GetPedSlotData",         0x100B3B40, &game::GetPedSlotData);
    RH_FN("game::FindPedSlotByRwObject",  0x100B3B60, &game::FindPedSlotByRwObject);
    RH_FN("game::GetAnimHash",           0x100B3BA0, &game::GetAnimHash);
    RH_FN("game::GetUppercaseKey",           0x100B3BF0, &game::GetUppercaseKey);
    RH_FN("game::GetSlotValue_B908",      0x100B3C20, &game::GetSlotValue_B908);
    RH_FN("game::SetSlotValue_B908",      0x100B3C30, &game::SetSlotValue_B908);
    RH_FN("game::ModelHasDrawDist",       0x100B3C50, &game::ModelHasDrawDist);
    RH_FN("game::Unk_100B3C90",           0x100B3C90, &game::Unk_100B3C90);
    RH_FN("game::Unk_100B3CA0",           0x100B3CA0, &game::Unk_100B3CA0);
    RH_FN("game::SetModelDrawDist",       0x100B3CC0, &game::SetModelDrawDist);
    RH_FN("game::GetModelDrawDist",       0x100B3CD0, &game::GetModelDrawDist);
    RH_FN("game::IsValidModel",           0x100B3CE0, &game::IsValidModel);
    RH_FN("game::GetModelRwObject",    0x100B3D10, &game::GetModelRwObject);
    RH_FN("game::SetModelClump",           0x100B3D40, &game::SetModelClump);
    RH_FN("game::SetModelAtomic",           0x100B3D70, &game::SetModelAtomic);
    RH_FN("game::SetModelColModel",           0x100B3DA0, &game::SetModelColModel);
    RH_FN("game::SetModelTxd",            0x100B3DD0, &game::SetModelTxd);
    RH_FN("game::GetModelTxd",            0x100B3DF0, &game::GetModelTxd);
    RH_FN("game::Unk_100B3E30",           0x100B3E30, &game::Unk_100B3E30);
    RH_FN("game::GetModelColInfo",        0x100B3E40, &game::GetModelColInfo);
    RH_FN("game::GetModelRefCount",       0x100B3E70, &game::GetModelRefCount);
    RH_FN("game::SetModelRefCount",       0x100B3EA0, &game::SetModelRefCount);
    RH_FN("game::ReplaceBuildingModel",   0x100B3ED0, &game::ReplaceBuildingModel);
    RH_FN("game::Unk_100B3F60",           0x100B3F60, &game::Unk_100B3F60);
    RH_FN("game::IsTrainModel",           0x100B3F80, &game::IsTrainModel);
    RH_FN("game::IsTowedByOccupiedVehicle",           0x100B3FD0, &game::IsTowedByOccupiedVehicle);
    RH_FN("game::FloatSub",               0x100B4010, &game::FloatSub);
}
