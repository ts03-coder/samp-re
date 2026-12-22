// CPlayerPed: cause of death and killer, what the ped stands on, hands up, jetpack, carrying a box,
// handcuffs, drive-by, weapon by type, animations, interior.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../gui/CObjectEdit.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include <cstring>

namespace {
using game::orig::ScriptCommand;
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uint8_t*& Ped(CPlayerPed* p) { return F<uint8_t*>(p, 0x2A4); }
inline uint8_t PlayerNum(CPlayerPed* p) { return F<uint8_t>(p, 0x2B0); }
inline uint32_t& PedFlags(uint8_t* gta) { return F<uint32_t>(gta, 0x46C); }
inline bool InVehicle(uint8_t* gta) { return PedFlags(gta) & 0x100; }
inline uint8_t* Intelligence(uint8_t* gta) { return F<uint8_t*>(gta, 0x47C); }   // CPedIntelligence
inline double D(float f) { return static_cast<double>(f); }
inline void* GetPedFromRef(int h)  { return samp::Stdcall<void*>(0x100B32E0, h); }
inline int GetTaskType(void* task) { return samp::Cdecl<int>(0x100B3810, task); }
inline bool IsPedRefValid(CPlayerPed* p) { return GetPedFromRef(p->GtaHandle()) != nullptr; }
inline uint8_t* CurrentPlayerNumPtr() { return G<uint8_t*>(0x10113960); }
// Task in a CPedIntelligence slot (+4 / +0xC / +0x10 / +0x18) of a ped on foot, and its type.
int TaskTypeInSlot(CPlayerPed* p, size_t slot) {
    uint8_t* g = Ped(p);
    if (!g || InVehicle(g)) return -1;
    void* task = F<void*>(Intelligence(g), slot);
    return task ? GetTaskType(task) : -1;
}
}

// 0x100ABFC0: cause of death (weapon) and the killer's id: a player directly, or the driver of the vehicle.
uint8_t CPlayerPed::GetDeathInfo(uint16_t* killerId) {
    CNetGame* ng = samp::pNetGame();
    if (!ng) {
        *killerId = 0xFFFF;
        return 0xFF;
    }
    CVehiclePool* vp = ng->m_pPools->m_pVehicle;
    CPlayerPool* pp = ng->m_pPools->m_pPlayer;
    uint8_t* g = Ped(this);
    if (g) {
        uint8_t reason = F<uint8_t>(g, 0x760);       // CPed::m_nLastWeaponDamage
        uint8_t* damager = F<uint8_t*>(g, 0x764);    // CPed::m_pLastEntityDamage
        if (reason < 43 || reason == 50 || reason == 51) {
            if (damager) {
                uint16_t id = pp->FindRemotePlayerIDFromGtaPtr(damager);
                if (id == 0xFFFF && vp->FindIDFromGtaPtr(F<uint8_t*>(Ped(this), 0x764)) != 0xFFFF)
                    id = pp->FindRemotePlayerIDFromGtaPtr(F<uint8_t*>(F<uint8_t*>(Ped(this), 0x764), 0x460));
                if (id != 0xFFFF) {
                    *killerId = id;
                    return reason;
                }
            }
            *killerId = 0xFFFF;
            return 0xFF;
        }
        if (reason == 53) {   // drowned
            *killerId = 0xFFFF;
            return reason;
        }
        if (reason == 49) {   // by a vehicle
            if (damager && vp->FindIDFromGtaPtr(damager) != 0xFFFF) {
                uint16_t id = pp->FindRemotePlayerIDFromGtaPtr(F<uint8_t*>(F<uint8_t*>(Ped(this), 0x764), 0x460));
                if (id != 0xFFFF) {
                    *killerId = id;
                    return reason;
                }
            }
        } else if (reason == 54 && damager) {   // collision
            if (vp->FindIDFromGtaPtr(damager) == 0xFFFF) {
                *killerId = 0xFFFF;
                return 54;
            }
            uint16_t id = pp->FindRemotePlayerIDFromGtaPtr(F<uint8_t*>(F<uint8_t*>(Ped(this), 0x764), 0x460));
            if (id != 0xFFFF) {
                *killerId = id;
                return reason;
            }
        }
    }
    *killerId = 0xFFFF;
    return 0xFF;
}

// 0x100AC180: vehicle or object under the feet (a ray down from the position, −0.25 to 1.75).
void* CPlayerPed::GetContactEntity() {
    uint8_t* g = Ped(this);
    if (!g || InVehicle(g) || !IsPedRefValid(this)) return nullptr;
    const float* m = F<float*>(Ped(this), 0x14);
    VECTOR from{m[12], m[13], static_cast<float>(D(m[14]) - 0.25f)};
    VECTOR to{from.X, from.Y, static_cast<float>(D(from.Z) - 1.75f)};
    uint8_t colPoint[0x2C];
    void* entity = nullptr;
    game::orig::ProcessLineOfSight(&from, &to, colPoint, &entity, 0, 1, 0, 1, 0, 0, 0, 0);
    return entity;
}

// 0x100AC230
float* CPlayerPed::Unk_100AC230() {
    uint8_t* g = Ped(this);
    if (!g) return nullptr;   // an uninitialized value in the original
    auto* slot = reinterpret_cast<CWeaponSlot*>(g + 0x5A0 + F<uint8_t>(g, 0x718) * 0x1C);
    uint8_t* info = reinterpret_cast<uint8_t*>(samp::pGame()->Unk_100A0CB0(slot->type, 1));   // CWeaponInfo::GetWeaponInfo
    return reinterpret_cast<float*>(info + 0x24);
}

// 0x100AC280: opcode 0x05C4 task_hands_up.
void CPlayerPed::HandsUp() {
    uint8_t* g = Ped(this);
    if (!g || InVehicle(g) || !Unk_1009ECC0() || !IsPedRefValid(this)) return;
    ScriptCommand(0x100ED05C, GtaHandle(), -2);
}

// 0x100AC2D0: the active task is CTaskSimpleHandsUp (vtable 0x85A29C).
int CPlayerPed::HasHandsUp() {
    uint8_t* g = Ped(this);
    if (!g || InVehicle(g) || !Unk_1009ECC0() || !IsPedRefValid(this)) return 0;
    void* task = F<void*>(Intelligence(Ped(this)), 0x10);
    return task && *static_cast<uintptr_t*>(task) == 0x85A29C ? 1 : 0;
}

// 0x100AC330
void CPlayerPed::Unk_100AC330(int v) {
    if (!Ped(this) || !Unk_1009ECC0() || !IsPedRefValid(this)) return;
    samp::Thiscall<void>(0x5E4390, Ped(this), v, 1);
}

// 0x100AC380 / 0x100AC3C0 / 0x100AC400 / 0x100AC440: type of the task in a slot.
int CPlayerPed::Unk_100AC380() { return TaskTypeInSlot(this, 0x10) == 0xD3 ? 1 : 0; }
int CPlayerPed::Unk_100AC3C0() { return TaskTypeInSlot(this, 0x18) == 0x3F8 ? 1 : 0; }
int CPlayerPed::Unk_100AC400() { return TaskTypeInSlot(this, 0x04) == 0xD0 ? 1 : 0; }
int CPlayerPed::Unk_100AC440() { return TaskTypeInSlot(this, 0x0C) == 0x10C ? 1 : 0; }

// 0x100AC480: gives a jetpack (puts the ped in place, then GTA's CPlayerPed::GiveJetpack).
void CPlayerPed::StartJetpack() {
    if (!Ped(this)) return;
    *CurrentPlayerNumPtr() = PlayerNum(this);
    const float* m = F<float*>(Ped(this), 0x14);
    Teleport(m[12], m[13], m[14]);
    samp::Cdecl<void>(0x439600);
    *CurrentPlayerNumPtr() = 0;
}

// 0x100AC4D0: removes the jetpack task (vtable 0x8705C4).
void CPlayerPed::StopJetpack() {
    uint8_t* g = Ped(this);
    if (!g || InVehicle(g)) return;
    void* task = F<void*>(Intelligence(g), 0x10);
    if (!task || *static_cast<uintptr_t*>(task) != 0x8705C4) return;
    samp::Thiscall<void>(0x6801D0, task, 1);
    F<void*>(Intelligence(Ped(this)), 0x10) = nullptr;
}

// 0x100AC530
int CPlayerPed::IsUsingJetpack() {
    uint8_t* g = Ped(this);
    if (!g || InVehicle(g)) return 0;
    void* task = F<void*>(Intelligence(g), 0x10);
    return task && *static_cast<uintptr_t*>(task) == 0x8705C4 ? 1 : 0;
}

// 0x100AC570
int CPlayerPed::Unk_100AC570() {
    uint8_t* g = Ped(this);
    if (!g) return 0;
    return F<int>(g, 0x500) || F<int>(this, 0x2E6) ? 1 : 0;
}

// 0x100AC5A0
int CPlayerPed::Unk_100AC5A0() { return 0; }

// 0x100AC5B0
int CPlayerPed::IsCarrying() { return F<int>(this, 0x2E2) != 0; }

// 0x100AC5C0
void CPlayerPed::SetCarrying(int v) {
    F<int>(this, 0x2E2) = v;
    uint8_t b = v ? 1 : 0;
    F<uint8_t>(this, 0x2F7) = b;
    F<uint8_t>(this, 0x2F6) = b;
    F<uint8_t>(this, 0x2F8) = b;
}

// 0x100AC600: the weapon is put away while carrying a box.
void CPlayerPed::Unk_100AC600() {
    if (!F<int>(this, 0x2E2) || !Ped(this) || !IsPedRefValid(this)) return;
    int weapon;
    ScriptCommand(0x100ECE04, GtaHandle(), &weapon);
    if (static_cast<uint8_t>(weapon)) SetArmedWeapon(0, 0);
}

// 0x100AC660
int CPlayerPed::IsCuffed() { return F<int>(this, 0x2DE) != 0; }

// 0x100AC670
void CPlayerPed::Unk_100AC670(int v) {
    F<int>(this, 0x2DE) = v;
    F<uint8_t>(this, 0x2F8) = v != 0;
}

// 0x100AC690: the weapon is put away while handcuffed (in the object editor, while control is enabled).
void CPlayerPed::Unk_100AC690() {
    if (!F<int>(this, 0x2DE)) return;
    if (CObjectEdit* edit = samp::Var<CObjectEdit*>(samp::addr::pObjEditA); edit && edit->m_bEnabled) F<uint8_t>(this, 0x2F8) = 0;
    if (!Ped(this) || !IsPedRefValid(this)) return;
    int weapon;
    ScriptCommand(0x100ECE04, GtaHandle(), &weapon);
    if (static_cast<uint8_t>(weapon)) SetArmedWeapon(0, 0);
}

// 0x100AC700: starts a drive-by (0x0713); not possible with a parachute.
int CPlayerPed::Unk_100AC700() {
    uint8_t* g = Ped(this);
    if (!g || !InVehicle(g) || !F<void*>(g, 0x58C)) return 0;
    int weapon = GetCurrentWeapon();
    if (weapon == 46) {
        SetArmedWeapon(0, 0);
        return 0;
    }
    SetArmedWeapon(weapon, 0);
    ScriptCommand(0x100ECEE0, GtaHandle(), -1, -1, 0.0, 0.0, 0.0, 300.0, 8, 1, 20);
    return 1;
}

// 0x100AC7A0: drive-by task (type 0x3FE).
int CPlayerPed::Unk_100AC7A0() {
    if (!Ped(this) || !IsPedRefValid(this)) return 0;
    void* task = F<void*>(Intelligence(Ped(this)), 0x10);
    return task && GetTaskType(task) == 0x3FE ? 1 : 0;
}

// 0x100AC7F0: ends the drive-by.
void CPlayerPed::Unk_100AC7F0() {
    if (!Ped(this) || !IsPedRefValid(this)) return;
    void* task = F<void*>(Intelligence(Ped(this)), 0x10);
    if (!task || GetTaskType(task) != 0x3FE) return;
    samp::Thiscall<void>(0x6275E0, task, 1);
    F<void*>(Intelligence(Ped(this)), 0x10) = nullptr;
}

// 0x100AC860: puts out fire on the ped and its vehicle (CFire::Extinguish).
void CPlayerPed::Unk_100AC860() {
    uint8_t* g = Ped(this);
    if (!g) return;
    if (void* fire = F<void*>(g, 0x730)) samp::Thiscall<void>(0x5393F0, fire);
    g = Ped(this);
    if (!InVehicle(g)) return;
    uint8_t* veh = F<uint8_t*>(g, 0x58C);
    if (!veh) return;
    if (void* fire = F<void*>(veh, 0x490)) samp::Thiscall<void>(0x5393F0, fire);
}

// 0x100AC8C0: firearm ammo (0xFFFF for melee weapons and the parachute).
uint16_t CPlayerPed::GetCurrentWeaponAmmo() {
    uint8_t* g = Ped(this);
    if (!g) return 0;
    auto* slot = reinterpret_cast<CWeaponSlot*>(g + 0x5A0 + F<uint8_t>(g, 0x718) * 0x1C);
    if (!slot || static_cast<uint32_t>(slot->type) <= 15 || slot->type == 46) return 0xFFFF;
    return static_cast<uint16_t>(slot->totalAmmo);
}

// 0x100AC900
CWeaponSlot* CPlayerPed::FindWeaponSlot(int type) {
    uint8_t* g = Ped(this);
    if (!g) return nullptr;
    for (uint8_t i = 0; i < 13; ++i) {
        auto* slot = reinterpret_cast<CWeaponSlot*>(g + 0x5A0 + i * 0x1C);
        if (slot->type == type) return slot;
    }
    return nullptr;
}

// 0x100AC940
void CPlayerPed::Unk_100AC940(const char* s) {
    if (Ped(this)) ScriptCommand(0x100ECF44, GtaHandle(), s);
}

// 0x100AC970
void CPlayerPed::Unk_100AC970(int v) {
    ScriptCommand(0x100ECF94, GtaHandle(), 0);
    ScriptCommand(0x100ECF94, GtaHandle(), v);
}

// 0x100AC9A0: animation (0x0812); the "SEX" library is banned, waits up to 15 ms for loading.
void CPlayerPed::ApplyAnimation(const char* anim, const char* lib, float delta, int loop, int lockX, int lockY, int freeze, int time) {
    if (!Ped(this) || !IsPedRefValid(this)) return;
    if (!samp::Cdecl<int>(0x100C87B2, lib, "SEX")) return;   // _stricmp
    CGame* game = samp::pGame();
    if (!game->Unk_100A0560(lib)) {
        game->Unk_100A0540(lib);
        int tries = 0;
        while (!samp::pGame()->Unk_100A0560(lib)) {
            Sleep(1);
            if (++tries == 15) return;
        }
    }
    ScriptCommand(0x100ECF58, GtaHandle(), anim, lib, D(delta), loop, lockX, lockY, freeze, time);
}

// 0x100ACA70
int CPlayerPed::Unk_100ACA70(const char* s) {
    if (!Ped(this)) return 0;
    return ScriptCommand(0x100ECF6C, GtaHandle(), s) ? 1 : 0;
}

// 0x100ACAB0: interior (0x04BB for the local player, 0x0860 for a ped); with refresh, loads the world around it (0x04E4).
void CPlayerPed::Unk_100ACAB0(int interior, int refresh) {
    if (!Ped(this)) return;
    int id = static_cast<uint8_t>(interior);
    if (PlayerNum(this)) {
        ScriptCommand(0x100ECFA8, GtaHandle(), id);
        return;
    }
    ScriptCommand(0x100ECD78, id);
    ScriptCommand(0x100ECFA8, GtaHandle(), id);
    if (!refresh) return;
    MATRIX4X4 m;
    GetMatrix(&m);
    ScriptCommand(0x100ECF08, D(m.pos.X), D(m.pos.Y));
}

// 0x100ACB50: removes the item in hand (0x0682 + 0x0108).
void CPlayerPed::Unk_100ACB50() {
    int& obj = F<int>(this, 0x2B9);
    if (!obj) return;
    ScriptCommand(0x100ED00C, obj, 0.0, 0.0, 0.0, 0);
    ScriptCommand(0x100ED084, F<int>(this, 0x2B9));
    obj = 0;
}

void InjectPlayerPedStateHooks() {
    RH_METHOD("CPlayerPed::GetDeathInfo",          0x100ABFC0, &CPlayerPed::GetDeathInfo);
    RH_METHOD("CPlayerPed::GetContactEntity",      0x100AC180, &CPlayerPed::GetContactEntity);
    RH_METHOD("CPlayerPed::Unk_100AC230",          0x100AC230, &CPlayerPed::Unk_100AC230);
    RH_METHOD("CPlayerPed::HandsUp",               0x100AC280, &CPlayerPed::HandsUp);
    RH_METHOD("CPlayerPed::HasHandsUp",            0x100AC2D0, &CPlayerPed::HasHandsUp);
    RH_METHOD("CPlayerPed::Unk_100AC330",          0x100AC330, &CPlayerPed::Unk_100AC330);
    RH_METHOD("CPlayerPed::Unk_100AC380",          0x100AC380, &CPlayerPed::Unk_100AC380);
    RH_METHOD("CPlayerPed::Unk_100AC3C0",          0x100AC3C0, &CPlayerPed::Unk_100AC3C0);
    RH_METHOD("CPlayerPed::Unk_100AC400",          0x100AC400, &CPlayerPed::Unk_100AC400);
    RH_METHOD("CPlayerPed::Unk_100AC440",          0x100AC440, &CPlayerPed::Unk_100AC440);
    RH_METHOD("CPlayerPed::StartJetpack",          0x100AC480, &CPlayerPed::StartJetpack);
    RH_METHOD("CPlayerPed::StopJetpack",           0x100AC4D0, &CPlayerPed::StopJetpack);
    RH_METHOD("CPlayerPed::IsUsingJetpack",        0x100AC530, &CPlayerPed::IsUsingJetpack);
    RH_METHOD("CPlayerPed::Unk_100AC570",          0x100AC570, &CPlayerPed::Unk_100AC570);
    RH_METHOD("CPlayerPed::Unk_100AC5A0",          0x100AC5A0, &CPlayerPed::Unk_100AC5A0);
    RH_METHOD("CPlayerPed::IsCarrying",            0x100AC5B0, &CPlayerPed::IsCarrying);
    RH_METHOD("CPlayerPed::SetCarrying",           0x100AC5C0, &CPlayerPed::SetCarrying);
    RH_METHOD("CPlayerPed::Unk_100AC600",          0x100AC600, &CPlayerPed::Unk_100AC600);
    RH_METHOD("CPlayerPed::IsCuffed",              0x100AC660, &CPlayerPed::IsCuffed);
    RH_METHOD("CPlayerPed::Unk_100AC670",          0x100AC670, &CPlayerPed::Unk_100AC670);
    RH_METHOD("CPlayerPed::Unk_100AC690",          0x100AC690, &CPlayerPed::Unk_100AC690);
    RH_METHOD("CPlayerPed::Unk_100AC700",          0x100AC700, &CPlayerPed::Unk_100AC700);
    RH_METHOD("CPlayerPed::Unk_100AC7A0",          0x100AC7A0, &CPlayerPed::Unk_100AC7A0);
    RH_METHOD("CPlayerPed::Unk_100AC7F0",          0x100AC7F0, &CPlayerPed::Unk_100AC7F0);
    RH_METHOD("CPlayerPed::Unk_100AC860",          0x100AC860, &CPlayerPed::Unk_100AC860);
    RH_METHOD("CPlayerPed::GetCurrentWeaponAmmo",  0x100AC8C0, &CPlayerPed::GetCurrentWeaponAmmo);
    RH_METHOD("CPlayerPed::FindWeaponSlot",        0x100AC900, &CPlayerPed::FindWeaponSlot);
    RH_METHOD("CPlayerPed::Unk_100AC940",          0x100AC940, &CPlayerPed::Unk_100AC940);
    RH_METHOD("CPlayerPed::Unk_100AC970",          0x100AC970, &CPlayerPed::Unk_100AC970);
    RH_METHOD("CPlayerPed::ApplyAnimation",        0x100AC9A0, &CPlayerPed::ApplyAnimation);
    RH_METHOD("CPlayerPed::Unk_100ACA70",          0x100ACA70, &CPlayerPed::Unk_100ACA70);
    RH_METHOD("CPlayerPed::Unk_100ACAB0",          0x100ACAB0, &CPlayerPed::Unk_100ACAB0);
    RH_METHOD("CPlayerPed::Unk_100ACB50",          0x100ACB50, &CPlayerPed::Unk_100ACB50);
}
