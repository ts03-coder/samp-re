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
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline bool InVehicle(CPedGta* gta) { return gta->pedFlags & 0x100; }
inline double D(float f) { return static_cast<double>(f); }
inline CPedGta* GetPedFromRef(int h)  { return samp::Stdcall<CPedGta*>(0x100B32E0, h); }
inline int GetTaskType(void* task) { return samp::Cdecl<int>(0x100B3810, task); }
inline bool IsPedRefValid(CPlayerPed* p) { return GetPedFromRef(p->GtaHandle()) != nullptr; }
inline uint8_t* CurrentPlayerNumPtr() { return G<uint8_t*>(0x10113960); }
// Type of a task (ePedTask) of a ped on foot.
int TaskTypeInSlot(CPlayerPed* p, ePedTask slot) {
    CPedGta* g = p->m_pPed;
    if (!g || InVehicle(g)) return -1;
    void* task = g->intelligence->tasks[slot];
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
    CPedGta* g = m_pPed;
    if (g) {
        uint8_t reason = static_cast<uint8_t>(g->lastDamageWeapon);
        CEntityGta* damager = g->lastDamageEntity;
        if (reason < 43 || reason == 50 || reason == 51) {
            if (damager) {
                uint16_t id = pp->FindRemotePlayerIDFromGtaPtr(damager);
                if (id == 0xFFFF && vp->FindIDFromGtaPtr(m_pPed->lastDamageEntity) != 0xFFFF)
                    id = pp->FindRemotePlayerIDFromGtaPtr(static_cast<CVehicleGta*>(m_pPed->lastDamageEntity)->driver);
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
                uint16_t id = pp->FindRemotePlayerIDFromGtaPtr(static_cast<CVehicleGta*>(m_pPed->lastDamageEntity)->driver);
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
            uint16_t id = pp->FindRemotePlayerIDFromGtaPtr(static_cast<CVehicleGta*>(m_pPed->lastDamageEntity)->driver);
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
    CPedGta* g = m_pPed;
    if (!g || InVehicle(g) || !IsPedRefValid(this)) return nullptr;
    const VECTOR& pos = m_pPed->matrix->pos;
    VECTOR from{pos.X, pos.Y, static_cast<float>(D(pos.Z) - 0.25f)};
    VECTOR to{from.X, from.Y, static_cast<float>(D(from.Z) - 1.75f)};
    uint8_t colPoint[0x2C];
    void* entity = nullptr;
    game::orig::ProcessLineOfSight(&from, &to, colPoint, &entity, 0, 1, 0, 1, 0, 0, 0, 0);
    return entity;
}

// 0x100AC230
float* CPlayerPed::Unk_100AC230() {
    CPedGta* g = m_pPed;
    if (!g) return nullptr;   // an uninitialized value in the original
    CWeaponSlot* slot = &g->weapons[g->activeWeapon];
    CWeaponInfoGta* info = samp::pGame()->Unk_100A0CB0(slot->type, 1);
    return &info->fireOffset.X;
}

// 0x100AC280: opcode 0x05C4 task_hands_up.
void CPlayerPed::HandsUp() {
    CPedGta* g = m_pPed;
    if (!g || InVehicle(g) || !Unk_1009ECC0() || !IsPedRefValid(this)) return;
    ScriptCommand(0x100ED05C, GtaHandle(), -2);
}

// 0x100AC2D0: the active task is CTaskSimpleHandsUp (vtable 0x85A29C).
int CPlayerPed::HasHandsUp() {
    CPedGta* g = m_pPed;
    if (!g || InVehicle(g) || !Unk_1009ECC0() || !IsPedRefValid(this)) return 0;
    void* task = m_pPed->intelligence->tasks[TASK_PRIMARY];
    return task && *static_cast<uintptr_t*>(task) == 0x85A29C ? 1 : 0;
}

// 0x100AC330
void CPlayerPed::Unk_100AC330(int v) {
    if (!m_pPed || !Unk_1009ECC0() || !IsPedRefValid(this)) return;
    samp::Thiscall<void>(0x5E4390, m_pPed, v, 1);
}

// 0x100AC380 / 0x100AC3C0 / 0x100AC400 / 0x100AC440: type of the task in a slot.
int CPlayerPed::Unk_100AC380() { return TaskTypeInSlot(this, TASK_PRIMARY) == 0xD3 ? 1 : 0; }
int CPlayerPed::Unk_100AC3C0() { return TaskTypeInSlot(this, TASK_SECONDARY_ATTACK) == 0x3F8 ? 1 : 0; }
int CPlayerPed::Unk_100AC400() { return TaskTypeInSlot(this, TASK_PHYSICAL_RESPONSE) == 0xD0 ? 1 : 0; }
int CPlayerPed::Unk_100AC440() { return TaskTypeInSlot(this, TASK_EVENT_RESPONSE_NONTEMP) == 0x10C ? 1 : 0; }

// 0x100AC480: gives a jetpack (puts the ped in place, then GTA's CPlayerPed::GiveJetpack).
void CPlayerPed::StartJetpack() {
    if (!m_pPed) return;
    *CurrentPlayerNumPtr() = m_bytePlayerNumber;
    const VECTOR& pos = m_pPed->matrix->pos;
    Teleport(pos.X, pos.Y, pos.Z);
    samp::Cdecl<void>(0x439600);
    *CurrentPlayerNumPtr() = 0;
}

// 0x100AC4D0: removes the jetpack task (vtable 0x8705C4).
void CPlayerPed::StopJetpack() {
    CPedGta* g = m_pPed;
    if (!g || InVehicle(g)) return;
    void* task = g->intelligence->tasks[TASK_PRIMARY];
    if (!task || *static_cast<uintptr_t*>(task) != 0x8705C4) return;
    samp::Thiscall<void>(0x6801D0, task, 1);
    m_pPed->intelligence->tasks[TASK_PRIMARY] = nullptr;
}

// 0x100AC530
int CPlayerPed::IsUsingJetpack() {
    CPedGta* g = m_pPed;
    if (!g || InVehicle(g)) return 0;
    void* task = g->intelligence->tasks[TASK_PRIMARY];
    return task && *static_cast<uintptr_t*>(task) == 0x8705C4 ? 1 : 0;
}

// 0x100AC570
int CPlayerPed::Unk_100AC570() {
    CPedGta* g = m_pPed;
    if (!g) return 0;
    return g->goggles || m_bUsingGoggles ? 1 : 0;
}

// 0x100AC5A0
int CPlayerPed::Unk_100AC5A0() { return 0; }

// 0x100AC5B0
int CPlayerPed::IsCarrying() { return m_bCarrying != 0; }

// 0x100AC5C0
void CPlayerPed::SetCarrying(int v) {
    m_bCarrying = v;
    uint8_t b = v ? 1 : 0;
    m_bCrouchDisabled = b;
    m_bJumpDisabled = b;
    m_bSprintDisabled = b;
}

// 0x100AC600: the weapon is put away while carrying a box.
void CPlayerPed::Unk_100AC600() {
    if (!m_bCarrying || !m_pPed || !IsPedRefValid(this)) return;
    int weapon;
    ScriptCommand(0x100ECE04, GtaHandle(), &weapon);
    if (static_cast<uint8_t>(weapon)) SetArmedWeapon(0, 0);
}

// 0x100AC660
int CPlayerPed::IsCuffed() { return m_bCuffed != 0; }

// 0x100AC670
void CPlayerPed::Unk_100AC670(int v) {
    m_bCuffed = v;
    m_bSprintDisabled = v != 0;
}

// 0x100AC690: the weapon is put away while handcuffed (in the object editor, while control is enabled).
void CPlayerPed::Unk_100AC690() {
    if (!m_bCuffed) return;
    if (CObjectEdit* edit = samp::Var<CObjectEdit*>(samp::addr::pObjEditA); edit && edit->m_bEnabled) m_bSprintDisabled = 0;
    if (!m_pPed || !IsPedRefValid(this)) return;
    int weapon;
    ScriptCommand(0x100ECE04, GtaHandle(), &weapon);
    if (static_cast<uint8_t>(weapon)) SetArmedWeapon(0, 0);
}

// 0x100AC700: starts a drive-by (0x0713); not possible with a parachute.
int CPlayerPed::Unk_100AC700() {
    CPedGta* g = m_pPed;
    if (!g || !InVehicle(g) || !g->vehicle) return 0;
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
    if (!m_pPed || !IsPedRefValid(this)) return 0;
    void* task = m_pPed->intelligence->tasks[TASK_PRIMARY];
    return task && GetTaskType(task) == 0x3FE ? 1 : 0;
}

// 0x100AC7F0: ends the drive-by.
void CPlayerPed::Unk_100AC7F0() {
    if (!m_pPed || !IsPedRefValid(this)) return;
    void* task = m_pPed->intelligence->tasks[TASK_PRIMARY];
    if (!task || GetTaskType(task) != 0x3FE) return;
    samp::Thiscall<void>(0x6275E0, task, 1);
    m_pPed->intelligence->tasks[TASK_PRIMARY] = nullptr;
}

// 0x100AC860: puts out fire on the ped and its vehicle (CFire::Extinguish).
void CPlayerPed::Unk_100AC860() {
    CPedGta* g = m_pPed;
    if (!g) return;
    if (void* fire = g->fire) samp::Thiscall<void>(0x5393F0, fire);
    g = m_pPed;
    if (!InVehicle(g)) return;
    CVehicleGta* veh = g->vehicle;
    if (!veh) return;
    if (void* fire = veh->fire) samp::Thiscall<void>(0x5393F0, fire);
}

// 0x100AC8C0: firearm ammo (0xFFFF for melee weapons and the parachute).
uint16_t CPlayerPed::GetCurrentWeaponAmmo() {
    CPedGta* g = m_pPed;
    if (!g) return 0;
    CWeaponSlot* slot = &g->weapons[g->activeWeapon];
    if (!slot || static_cast<uint32_t>(slot->type) <= 15 || slot->type == 46) return 0xFFFF;
    return static_cast<uint16_t>(slot->totalAmmo);
}

// 0x100AC900
CWeaponSlot* CPlayerPed::FindWeaponSlot(int type) {
    CPedGta* g = m_pPed;
    if (!g) return nullptr;
    for (uint8_t i = 0; i < 13; ++i) {
        CWeaponSlot* slot = &g->weapons[i];
        if (slot->type == type) return slot;
    }
    return nullptr;
}

// 0x100AC940
void CPlayerPed::Unk_100AC940(const char* s) {
    if (m_pPed) ScriptCommand(0x100ECF44, GtaHandle(), s);
}

// 0x100AC970
void CPlayerPed::Unk_100AC970(int v) {
    ScriptCommand(0x100ECF94, GtaHandle(), 0);
    ScriptCommand(0x100ECF94, GtaHandle(), v);
}

// 0x100AC9A0: animation (0x0812); the "SEX" library is banned, waits up to 15 ms for loading.
void CPlayerPed::ApplyAnimation(const char* anim, const char* lib, float delta, int loop, int lockX, int lockY, int freeze, int time) {
    if (!m_pPed || !IsPedRefValid(this)) return;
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
    if (!m_pPed) return 0;
    return ScriptCommand(0x100ECF6C, GtaHandle(), s) ? 1 : 0;
}

// 0x100ACAB0: interior (0x04BB for the local player, 0x0860 for a ped); with refresh, loads the world around it (0x04E4).
void CPlayerPed::Unk_100ACAB0(int interior, int refresh) {
    if (!m_pPed) return;
    int id = static_cast<uint8_t>(interior);
    if (m_bytePlayerNumber) {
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
    int& obj = m_nParachuteObject;
    if (!obj) return;
    ScriptCommand(0x100ED00C, obj, 0.0, 0.0, 0.0, 0);
    ScriptCommand(0x100ED084, m_nParachuteObject);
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
