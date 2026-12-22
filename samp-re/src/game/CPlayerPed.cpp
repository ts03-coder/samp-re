// CPlayerPed: SA-MP's player ped: constructor for the local ped, health/armour, weapons, heading,
// getting in and out of vehicles, crouching. The GTA ped is at +0x2A4, the script handle at +0x44.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include <cmath>
#include <cstring>

namespace {
using game::orig::ScriptCommand;
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uint8_t*& Ped(CPlayerPed* p) { return F<uint8_t*>(p, 0x2A4); }
inline uint8_t PlayerNum(CPlayerPed* p) { return F<uint8_t>(p, 0x2B0); }
inline uint32_t& PedFlags(uint8_t* gta) { return F<uint32_t>(gta, 0x46C); }   // CPed::m_nPedFlags
inline bool InVehicle(uint8_t* gta) { return gta && (PedFlags(gta) & 0x100); }
inline uint8_t* PedVehicle(uint8_t* gta) { return F<uint8_t*>(gta, 0x58C); }
inline double D(float f) { return static_cast<double>(f); }

inline void* GetPedFromRef(int h)       { return samp::Stdcall<void*>(0x100B32E0, h); }
inline uint8_t* GetVehicleFromRef(int h){ return samp::Stdcall<uint8_t*>(0x100B3340, h); }
inline uint8_t* FindPlayerPedGta()      { return samp::Cdecl<uint8_t*>(0x100B33D0); }
inline float DegToHeading(float deg)    { return samp::Cdecl<float>(0x100B50E0, deg); }
inline int GetVehicleType(void* v)      { return samp::Cdecl<int>(0x100B5950, v); }
inline int GetTaskType(void* task)      { return samp::Cdecl<int>(0x100B3810, task); }
// Switches the pad context to this player (for remote peds) and back.
inline uint8_t* CurrentPlayerNumPtr()   { return G<uint8_t*>(0x10113960); }
inline void SwitchToPlayerContext(uint8_t num) { samp::Cdecl<void>(0x1009C420); samp::Stdcall<void>(0x1009C610, static_cast<int>(num)); }
inline void RestoreLocalContext()       { samp::Cdecl<void>(0x1009C4B0); }
inline bool IsPedRefValid(CPlayerPed* p){ return GetPedFromRef(p->GtaHandle()) != nullptr; }
}

// 0x100AB1C0
void* CPlayerPed::Unk_100AB1C0() {
    return F<int>(this, 0x329) ? reinterpret_cast<uint8_t*>(this) + 0x2FD : nullptr;
}

// 0x100AB1E0: wraps GTA's local player ped (handle 1).
CPlayerPed* CPlayerPed::Construct() {
    std::memset(reinterpret_cast<uint8_t*>(this) + 4, 0, 0x3C);
    F<uintptr_t>(this, 0) = samp::VA(0x100ED0FC);   // vtable CPlayerPed
    F<int>(this, 0x44) = 1;
    Ped(this) = FindPlayerPedGta();
    F<uint8_t*>(this, 0x40) = FindPlayerPedGta();
    F<uint8_t>(this, 0x2B0) = 0;
    samp::Stdcall<void>(0x100B3A90, 0, Ped(this));
    ScriptCommand(0x100ECF80, F<int>(this, 0x44), 1);   // 0x087E
    ScriptCommand(0x100ECE40, F<int>(this, 0x44), 0);   // 0x0446
    F<int>(this, 0x2A8) = 1;
    F<int>(this, 0x2AC) = 1;
    for (size_t off : {0x2CD, 0x2B9, 0x2F2, 0x2D2, 0x2DE, 0x2E2, 0x48, 0x2E6, 0x2C1, 0x2C5, 0x2C9}) F<int>(this, off) = 0;
    F<uint8_t>(this, 0x2F6) = 0;
    F<uint8_t>(this, 0x2F7) = 0;
    F<uint8_t>(this, 0x2F8) = 0;
    for (int i = 0; i < 10; ++i) {   // attached objects
        F<int>(this, 0x4C + i * 4) = 0;
        F<int>(this, 0x27C + i * 4) = 0;
        std::memset(reinterpret_cast<uint8_t*>(this) + 0x74 + i * 0x34, 0, 0x34);
    }
    F<int>(this, 0x2F9) = 0;
    return this;
}

// 0x100AB320
void CPlayerPed::Unk_100AB320() {
    uint8_t* g = static_cast<uint8_t*>(GetPedFromRef(GtaHandle()));
    Ped(this) = g;
    F<uint8_t*>(this, 0x40) = g;
}

// 0x100AB340
void CPlayerPed::Unk_100AB340() { samp::Thiscall<void>(0x60CD20, Ped(this), 0); }

// 0x100AB360: Space/Enter/F from the pad: 1, 2, 3.
uint8_t CPlayerPed::GetSpecialKey() {
    uint8_t* pad = reinterpret_cast<uint8_t*>(game::orig::GetPadState());
    if (F<uint16_t>(pad, 0x16)) return 1;
    if (F<uint16_t>(pad, 0x14)) return 2;
    return F<uint16_t>(pad, 0x12) ? 3 : 0;
}

// 0x100AB390
float* CPlayerPed::GetCameraAim() { return game::orig::GetLocalCameraAim(); }

// 0x100AB3A0
void CPlayerPed::SetCameraAim(float* aim) { samp::Stdcall<void>(0x1009C280, static_cast<int>(PlayerNum(this)), aim); }

// 0x100AB3C0: opcode 0x0470 get_current_char_weapon.
uint8_t CPlayerPed::GetCurrentWeapon() {
    if (!Ped(this) || !IsPedRefValid(this)) return 0;
    int weapon;
    ScriptCommand(0x100ECE04, GtaHandle(), &weapon);
    return static_cast<uint8_t>(weapon);
}

// 0x100AB400
int CPlayerPed::GetVehicleRef() {
    uint8_t* g = Ped(this);
    if (!g) return 0;
    return game::orig::GetVehicleRef(PedVehicle(g));
}

// 0x100AB420
void CPlayerPed::Unk_100AB420() {
    int& marker = F<int>(this, 0x2CD);
    if (marker) ScriptCommand(0x100ECDA0, marker);   // 0x0164 disable_marker
    marker = 0;
}

// 0x100AB450
int CPlayerPed::Unk_100AB450() {
    uint8_t* g = Ped(this);
    return g ? samp::Stdcall<int>(0x100B3930, g) : 0;
}

// 0x100AB470
void CPlayerPed::Unk_100AB470(int a, int b, int c, int d, int e) {
    if (!Ped(this) || !IsPedRefValid(this)) return;
    ScriptCommand(0x100ECE2C, GtaHandle(), a, b, c, d, e);   // 0x02AB set_char_proofs
}

// 0x100AB4C0
double CPlayerPed::GetHealth() {
    uint8_t* g = Ped(this);
    return g ? F<float>(g, 0x540) : 0.0f;
}
// 0x100AB4E0
void CPlayerPed::SetHealth(float h) {
    if (uint8_t* g = Ped(this)) F<float>(g, 0x540) = h;
}
// 0x100AB500
double CPlayerPed::GetArmour() {
    uint8_t* g = Ped(this);
    return g ? F<float>(g, 0x548) : 0.0f;
}
// 0x100AB520
void CPlayerPed::Unk_100AB520(int v) {
    if (uint8_t* g = Ped(this)) F<int>(g, 0x548) = v;   // armour (float bits)
}
// 0x100AB540
uint32_t CPlayerPed::GetPedFlags() {
    uint8_t* g = Ped(this);
    return g ? PedFlags(g) : 0;
}
// 0x100AB560
void CPlayerPed::SetPedFlags(uint32_t flags) {
    if (uint8_t* g = Ped(this)) PedFlags(g) = flags;
}
// 0x100AB580: dead (health ≤ 0) or no ped.
int CPlayerPed::Unk_100AB580() {
    uint8_t* g = Ped(this);
    if (g && F<float>(g, 0x540) > 0.0f) return 0;
    return 1;
}
// 0x100AB5B0
uint8_t CPlayerPed::GetPedState() { return F<uint8_t>(Ped(this), 0x530); }
// 0x100AB5C0
void CPlayerPed::SetPedStateRaw(int state) {
    if (uint8_t* g = Ped(this)) F<int>(g, 0x530) = static_cast<uint8_t>(state);
}
// 0x100AB5E0: in a vehicle.
int CPlayerPed::Unk_100AB5E0() {
    uint8_t* g = Ped(this);
    return g ? (PedFlags(g) >> 8) & 1 : 0;
}

// 0x100AB600: heading from the matrix (0..360).
float CPlayerPed::GetRotation() {
    if (!Ped(this) || !IsPedRefValid(this)) return 0.0f;
    MATRIX4X4 m;
    GetMatrix(&m);
    double a = std::atan2(-D(m.up.X), D(m.up.Y)) * 57.2957763671875f;
    if (a < 0.0f) return static_cast<float>(a + 360.0f);
    if (!(a < 360.0f)) a -= 360.0f;
    return static_cast<float>(a);
}

// 0x100AB680
void CPlayerPed::ForceTargetRotation(float rot) {
    if (!Ped(this) || !IsPedRefValid(this)) return;
    F<float>(Ped(this), 0x55C) = DegToHeading(rot);   // m_fCurrentRotation
    F<float>(Ped(this), 0x558) = DegToHeading(rot);   // m_fAimingRotation
}

// 0x100AB6D0: also opcode 0x0173 set_char_heading.
void CPlayerPed::SetRotation(float rot) {
    if (!Ped(this) || !IsPedRefValid(this)) return;
    F<float>(Ped(this), 0x55C) = DegToHeading(rot);
    F<float>(Ped(this), 0x558) = DegToHeading(rot);
    ScriptCommand(0x100ECECC, GtaHandle(), D(rot));
}

// 0x100AB730: is a passenger (a train driver counts as one too).
int CPlayerPed::IsAPassenger() {
    uint8_t* g = Ped(this);
    uint8_t* veh = PedVehicle(g);
    if (!veh || !(PedFlags(g) & 0x100)) return 0;
    if (F<uint8_t*>(veh, 0x460) != g) return 1;
    uint16_t model = F<uint16_t>(veh, 0x22);
    return model == 570 || model == 569 ? 1 : 0;
}

// 0x100AB770
void* CPlayerPed::GetGtaVehicle() { return PedVehicle(Ped(this)); }

// 0x100AB780
void CPlayerPed::Unk_100AB780() {
    *CurrentPlayerNumPtr() = PlayerNum(this);
    if (uint8_t* g = Ped(this)) samp::Thiscall<void>(0x5E6320, g);
    *CurrentPlayerNumPtr() = 0;
}

// 0x100AB7D0: puts a weapon in hand (opcode 0x01B9 on foot; CPed::SetCurrentWeapon in a vehicle or if the flag is set).
void CPlayerPed::SetArmedWeapon(int weapon, int flag) {
    if (!Ped(this) || !IsPedRefValid(this)) return;
    *CurrentPlayerNumPtr() = PlayerNum(this);
    SwitchToPlayerContext(PlayerNum(this));
    uint8_t* g = Ped(this);
    if (!InVehicle(g) && !static_cast<uint8_t>(flag)) {
        ScriptCommand(0x100ECDF0, GtaHandle(), weapon);
        RestoreLocalContext();
        *CurrentPlayerNumPtr() = 0;
        return;
    }
    if (g) samp::Thiscall<void>(0x5E6280, g, weapon);
    RestoreLocalContext();
    *CurrentPlayerNumPtr() = 0;
}

// 0x100AB880
void CPlayerPed::Unk_100AB880() {
    if (uint8_t* g = Ped(this)) samp::Thiscall<void>(0x5E6370, g, 0);
}

// 0x100AB8B0
CWeaponSlot* CPlayerPed::GetCurrentWeaponSlot() {
    uint8_t* g = Ped(this);
    if (!g) return nullptr;
    return reinterpret_cast<CWeaponSlot*>(g + 0x5A0 + F<uint8_t>(g, 0x718) * 0x1C);
}

// 0x100AB8D0: 0 if a firearm is out of ammo.
int CPlayerPed::Unk_100AB8D0() {
    uint8_t* g = Ped(this);
    if (!g) return 1;
    auto* slot = reinterpret_cast<CWeaponSlot*>(g + 0x5A0 + F<uint8_t>(g, 0x718) * 0x1C);
    if (!slot) return 1;
    if (static_cast<uint32_t>(slot->type) <= 15 || slot->type == 46 || slot->totalAmmo) return 1;
    return 0;
}

// 0x100AB910
double CPlayerPed::GetDistanceToVehicle(CVehicle* v) {
    MATRIX4X4 a, b;
    GetMatrix(&a);
    reinterpret_cast<CEntity*>(v)->GetMatrix(&b);
    double dz = D(a.pos.Z) - b.pos.Z;
    double dy = D(a.pos.Y) - b.pos.Y;
    double dx = D(a.pos.X) - b.pos.X;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x100AB970: 0 driver, 1..7 passenger, −1 not in a vehicle.
uint8_t CPlayerPed::GetVehicleSeatID() {
    uint8_t* g = Ped(this);
    if (F<uint8_t>(g, 0x530) != 50) return 0xFF;
    uint8_t* veh = PedVehicle(g);
    if (!veh) return 0xFF;
    for (int i = 0; i < 8; ++i)
        if (F<uint8_t*>(veh, 0x460 + i * 4) == g) return static_cast<uint8_t>(i);
    return 0xFF;
}

// 0x100ABA00: puts the ped into a vehicle instantly (0x036A driver, 0x0430 passenger).
void CPlayerPed::PutInVehicleSeat(int vehRef, int seat) {
    if (!Ped(this) || !GetVehicleFromRef(vehRef) || !IsPedRefValid(this)) return;
    if (GetCurrentWeapon() == 46) SetArmedWeapon(0, 0);   // parachute
    uint8_t* veh = GetVehicleFromRef(vehRef);
    if (F<float>(veh, 0x4C0) == 0.0f) return;   // the vehicle has blown up
    if (*reinterpret_cast<uintptr_t*>(veh) == 0x863C40) return;
    if ((GetVehicleType(veh) == 1 || GetVehicleType(veh) == 2) && seat > F<uint8_t>(veh, 0x488)) return;
    if (seat == 0) {
        uint8_t* driver = F<uint8_t*>(veh, 0x460);
        if (driver && (PedFlags(driver) & 0x100)) return;
        ScriptCommand(0x100ECE18, GtaHandle(), vehRef);
    } else {
        ScriptCommand(0x100ECF1C, GtaHandle(), vehRef, seat - 1);
    }
    uint8_t* g = Ped(this);
    if (g == FindPlayerPedGta() && (PedFlags(g) & 0x100)) samp::pGame()->m_pCamera->Unk_1009D030();
    CNetGame* ng = samp::pNetGame();
    if (!ng) return;
    CVehiclePool* vp = ng->m_pPools->m_pVehicle;
    uint16_t id = vp->FindIDFromGtaPtr(veh);
    if (id == 0xFFFF || id > MAX_VEHICLES) return;
    CVehicle* v = vp->GetAt(id);
    if (v && v->Unk_100B6BD0() && Ped(this) == FindPlayerPedGta())
        ScriptCommand(0x100ECD8C, v->GtaHandle(), 3, 2);   // 0x0158 camera_on_vehicle
}

// 0x100ABB80: gets in using a task (0x05CB driver / 0x05CA passenger, 3 s timeout).
void CPlayerPed::PutDirectlyInVehicle(int vehRef, int passenger) {
    if (!Ped(this)) return;
    uint8_t* veh = GetVehicleFromRef(vehRef);
    if (!veh || !IsPedRefValid(this)) return;
    G<int>(0x1015135C) = 1;
    if (GetCurrentWeapon() == 46) SetArmedWeapon(0, 0);
    if (passenger) {
        if (F<uint16_t>(veh, 0x22) == 570 && Ped(this) == FindPlayerPedGta()) {
            ScriptCommand(0x100ECF1C, GtaHandle(), vehRef, -1);
            return;
        }
        ScriptCommand(0x100ECEA4, GtaHandle(), vehRef, 3000, -1);
        return;
    }
    ScriptCommand(0x100ECE90, GtaHandle(), vehRef, 3000);
}

// 0x100ABC50: leaves the vehicle using task 0x05CD (doesn't work for trains).
void CPlayerPed::RemoveFromVehicle() {
    if (!Ped(this) || !IsPedRefValid(this)) return;
    uint8_t* g = Ped(this);
    if (!(PedFlags(g) & 0x100) || !g || !game::orig::GetVehicleRef(PedVehicle(g))) return;
    int ref = Ped(this) ? game::orig::GetVehicleRef(PedVehicle(Ped(this))) : 0;
    uint8_t* veh = GetVehicleFromRef(ref);
    if (!veh) return;
    uint16_t model = F<uint16_t>(veh, 0x22);
    if (model == 570 || model == 538) return;
    ScriptCommand(0x100ECEB8, GtaHandle(), GetVehicleRef());
}

// 0x100ABCE0: drops the ped at a point (0x0362).
void CPlayerPed::Unk_100ABCE0(float x, float y, float z) {
    if (!IsPedRefValid(this) || !InVehicle(Ped(this))) return;
    ScriptCommand(0x100ECE7C, GtaHandle(), D(x), D(y), D(z));
}

// 0x100ABD40: vehicle entry task: 2 is walking up/opening the door, 1 is getting in.
int CPlayerPed::IsEnteringVehicle() {
    if (!IsPedRefValid(this) || !Ped(this)) return 0;
    uint8_t* intel = F<uint8_t*>(Ped(this), 0x47C);
    if (!intel || !F<void*>(intel, 0x10)) return 0;
    int type = GetTaskType(F<void*>(intel, 0x10));
    if (type == 700 || type == 712) return 2;
    if (type == 701 || type == 713) return 1;
    return 0;
}

// 0x100ABDB0
int CPlayerPed::IsExitingVehicle() {
    if (!IsPedRefValid(this) || !Ped(this)) return 0;
    uint8_t* intel = F<uint8_t*>(Ped(this), 0x47C);
    if (!intel || !F<void*>(intel, 0x10)) return 0;
    return GetTaskType(F<void*>(intel, 0x10)) == 704 ? 1 : 0;
}

// 0x100ABE00
int CPlayerPed::IsDucking() {
    if (!IsPedRefValid(this) || !Ped(this)) return 0;
    return (PedFlags(Ped(this)) >> 26) & 1;
}

// 0x100ABE30
void CPlayerPed::StartDucking() {
    if (!IsPedRefValid(this) || !Ped(this) || InVehicle(Ped(this)) || IsDucking()) return;
    if (uint8_t* intel = F<uint8_t*>(Ped(this), 0x47C)) samp::Thiscall<void>(0x601230, intel, 0);
}

// 0x100ABE90
void CPlayerPed::StopDucking() {
    if (!IsPedRefValid(this) || !Ped(this)) return;
    PedFlags(Ped(this)) &= 0xFBFFFFFF;
}

// 0x100ABEC0: respawn point (0x016C restart_if_wasted_at).
void CPlayerPed::SetInitialState(VECTOR* pos, float rot) {
    ScriptCommand(0x100ECDC8, D(pos->X), D(pos->Y), D(pos->Z), D(rot), 0);
}

// 0x100ABF00: player control (0x01B4) and invulnerability/freeze (0x04D7).
void CPlayerPed::Unk_100ABF00(int controllable) {
    if (!IsPedRefValid(this)) return;
    if (!controllable) {
        ScriptCommand(0x100ECDDC, static_cast<int>(PlayerNum(this)), 0);
        ScriptCommand(0x100ECEF4, GtaHandle(), 1);
        return;
    }
    ScriptCommand(0x100ECDDC, static_cast<int>(PlayerNum(this)), 1);
    ScriptCommand(0x100ECEF4, GtaHandle(), 0);
    if (InVehicle(Ped(this))) return;
    MATRIX4X4 m;
    GetMatrix(&m);
    Teleport(m.pos.X, m.pos.Y, m.pos.Z);
}

void InjectPlayerPedHooks() {
    RH_METHOD("CPlayerPed::Unk_100AB1C0",          0x100AB1C0, &CPlayerPed::Unk_100AB1C0);
    RH_METHOD("CPlayerPed::CPlayerPed",            0x100AB1E0, &CPlayerPed::Construct);
    RH_METHOD("CPlayerPed::Unk_100AB320",          0x100AB320, &CPlayerPed::Unk_100AB320);
    RH_METHOD("CPlayerPed::Unk_100AB340",          0x100AB340, &CPlayerPed::Unk_100AB340);
    RH_METHOD("CPlayerPed::GetSpecialKey",         0x100AB360, &CPlayerPed::GetSpecialKey);
    RH_METHOD("CPlayerPed::GetCameraAim",          0x100AB390, &CPlayerPed::GetCameraAim);
    RH_METHOD("CPlayerPed::SetCameraAim",          0x100AB3A0, &CPlayerPed::SetCameraAim);
    RH_METHOD("CPlayerPed::GetCurrentWeapon",      0x100AB3C0, &CPlayerPed::GetCurrentWeapon);
    RH_METHOD("CPlayerPed::GetVehicleRef",         0x100AB400, &CPlayerPed::GetVehicleRef);
    RH_METHOD("CPlayerPed::Unk_100AB420",          0x100AB420, &CPlayerPed::Unk_100AB420);
    RH_METHOD("CPlayerPed::Unk_100AB450",          0x100AB450, &CPlayerPed::Unk_100AB450);
    RH_METHOD("CPlayerPed::Unk_100AB470",          0x100AB470, &CPlayerPed::Unk_100AB470);
    RH_METHOD("CPlayerPed::GetHealth",             0x100AB4C0, &CPlayerPed::GetHealth);
    RH_METHOD("CPlayerPed::SetHealth",             0x100AB4E0, &CPlayerPed::SetHealth);
    RH_METHOD("CPlayerPed::GetArmour",             0x100AB500, &CPlayerPed::GetArmour);
    RH_METHOD("CPlayerPed::Unk_100AB520",          0x100AB520, &CPlayerPed::Unk_100AB520);
    RH_METHOD("CPlayerPed::GetPedFlags",           0x100AB540, &CPlayerPed::GetPedFlags);
    RH_METHOD("CPlayerPed::SetPedFlags",           0x100AB560, &CPlayerPed::SetPedFlags);
    RH_METHOD("CPlayerPed::Unk_100AB580",          0x100AB580, &CPlayerPed::Unk_100AB580);
    RH_METHOD("CPlayerPed::GetPedState",           0x100AB5B0, &CPlayerPed::GetPedState);
    RH_METHOD("CPlayerPed::SetPedStateRaw",        0x100AB5C0, &CPlayerPed::SetPedStateRaw);
    RH_METHOD("CPlayerPed::Unk_100AB5E0",          0x100AB5E0, &CPlayerPed::Unk_100AB5E0);
    RH_METHOD("CPlayerPed::GetRotation",           0x100AB600, &CPlayerPed::GetRotation);
    RH_METHOD("CPlayerPed::ForceTargetRotation",   0x100AB680, &CPlayerPed::ForceTargetRotation);
    RH_METHOD("CPlayerPed::SetRotation",           0x100AB6D0, &CPlayerPed::SetRotation);
    RH_METHOD("CPlayerPed::IsAPassenger",          0x100AB730, &CPlayerPed::IsAPassenger);
    RH_METHOD("CPlayerPed::GetGtaVehicle",         0x100AB770, &CPlayerPed::GetGtaVehicle);
    RH_METHOD("CPlayerPed::Unk_100AB780",          0x100AB780, &CPlayerPed::Unk_100AB780);
    RH_METHOD("CPlayerPed::SetArmedWeapon",        0x100AB7D0, &CPlayerPed::SetArmedWeapon);
    RH_METHOD("CPlayerPed::Unk_100AB880",          0x100AB880, &CPlayerPed::Unk_100AB880);
    RH_METHOD("CPlayerPed::GetCurrentWeaponSlot",  0x100AB8B0, &CPlayerPed::GetCurrentWeaponSlot);
    RH_METHOD("CPlayerPed::Unk_100AB8D0",          0x100AB8D0, &CPlayerPed::Unk_100AB8D0);
    RH_METHOD("CPlayerPed::GetDistanceToVehicle",  0x100AB910, &CPlayerPed::GetDistanceToVehicle);
    RH_METHOD("CPlayerPed::GetVehicleSeatID",      0x100AB970, &CPlayerPed::GetVehicleSeatID);
    RH_METHOD("CPlayerPed::PutInVehicleSeat",      0x100ABA00, &CPlayerPed::PutInVehicleSeat);
    RH_METHOD("CPlayerPed::PutDirectlyInVehicle",  0x100ABB80, &CPlayerPed::PutDirectlyInVehicle);
    RH_METHOD("CPlayerPed::RemoveFromVehicle",     0x100ABC50, &CPlayerPed::RemoveFromVehicle);
    RH_METHOD("CPlayerPed::Unk_100ABCE0",          0x100ABCE0, &CPlayerPed::Unk_100ABCE0);
    RH_METHOD("CPlayerPed::IsEnteringVehicle",     0x100ABD40, &CPlayerPed::IsEnteringVehicle);
    RH_METHOD("CPlayerPed::IsExitingVehicle",      0x100ABDB0, &CPlayerPed::IsExitingVehicle);
    RH_METHOD("CPlayerPed::IsDucking",             0x100ABE00, &CPlayerPed::IsDucking);
    RH_METHOD("CPlayerPed::StartDucking",          0x100ABE30, &CPlayerPed::StartDucking);
    RH_METHOD("CPlayerPed::StopDucking",           0x100ABE90, &CPlayerPed::StopDucking);
    RH_METHOD("CPlayerPed::SetInitialState",       0x100ABEC0, &CPlayerPed::SetInitialState);
    RH_METHOD("CPlayerPed::Unk_100ABF00",          0x100ABF00, &CPlayerPed::Unk_100ABF00);
}
