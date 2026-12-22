// CVehicle (samp.dll) (0x100B6C40–0x100B7570): siren, landing gear, Hydra thrust, vehicle marker, locks,
// train speed, tires and damage, trailer and towing vehicle, model checks.
// Fields: +0x48 trailer (samp's CVehicle), +0x60 doors locked, +0x64 show the marker, +0x65 marker is shown,
// +0x69/+0x6D driver timer, +0xB4 marker handle.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline void* GetVehicleFromRef(int h) { return samp::Stdcall<void*>(0x100B3340, h); }
inline int VehicleType(void* v) { return samp::Cdecl<int>(0x100B5950, v); }
inline int Handle(void* v) { return F<int>(v, 0x44); }
inline uint8_t* Gta(void* v) { return F<uint8_t*>(v, 0x4C); }
inline bool InWorld(CVehicle* v) { return Gta(v) && GetVehicleFromRef(Handle(v)); }
inline int ModelOf(CVehicle* v) { return F<uint16_t>(Gta(v), 0x22); }
// Finds samp's CVehicle for a GTA vehicle through the vehicle pool.
CVehicle* FromGta(void* gta) {
    CNetGame* ng = samp::pNetGame();
    if (!gta || !ng) return nullptr;
    CVehiclePool* pool = ng->m_pPools->m_pVehicle;
    uint16_t id = pool->FindIDFromGtaPtr(gta);
    if (id == 0xFFFF || !pool->GetSlotState(id)) return nullptr;
    return pool->GetAt(id);
}
}

// 0x100B6C40: bytes +0x1F6 and +0x514 of the GTA vehicle (not for helicopters, planes and trains).
void CVehicle::SetHornFlags(uint8_t v) {
    if (!InWorld(this)) return;
    if (Gta(this) && VehicleType(Gta(this)) == 4) return;
    if (Gta(this) && VehicleType(Gta(this)) == 5) return;
    if (Gta(this) && VehicleType(Gta(this)) == 3) return;
    F<uint8_t>(Gta(this), 0x1F6) = v;
    F<uint8_t>(Gta(this), 0x514) = v;
}
// 0x100B6CB0 / 0x100B6CD0: siren: bit 7 of byte +0x42D.
void CVehicle::SetSirenOn(uint8_t v) {
    uint8_t& f = F<uint8_t>(Gta(this), 0x42D);
    f = static_cast<uint8_t>((f & 0x7F) | (v << 7));
}
int CVehicle::IsSirenOn() { return (F<uint8_t>(Gta(this), 0x42D) & 0x80) ? 1 : 0; }
// 0x100B6CF0
void CVehicle::SetField45C(uint16_t v) { F<uint16_t>(Gta(this), 0x45C) = v; }
// 0x100B6D10: plane landing gear (+0x9CC: 0 down, 1 up): 1 lowers it (0x6CAC20), 0 raises it (0x6CAC70).
void CVehicle::SetLandingGearState(int v) {
    if (!Gta(this) || VehicleType(Gta(this)) != 5) return;
    uint8_t* p = Gta(this);
    float gear = F<float>(p, 0x9CC);
    if (v == 1) {
        if (gear == 0.0f) samp::Thiscall<void>(0x6CAC20, p);
    } else if (v == 0) {
        if (gear == 1.0f) samp::Thiscall<void>(0x6CAC70, p);
    }
}
// 0x100B6DA0: the landing gear isn't at position 0.
int CVehicle::GetLandingGearState() {
    if (!Gta(this) || VehicleType(Gta(this)) != 5) return 0;
    return !(F<float>(Gta(this), 0x9CC) == 0.0f) ? 1 : 0;
}
// 0x100B6E00
int CVehicle::Unk_100B6E00() { return 0; }
// 0x100B6E10 / 0x100B6E30: Hydra nozzle angle (+0x86C).
void CVehicle::SetHydraThrusters(uint32_t v) {
    if (Gta(this)) F<uint32_t>(Gta(this), 0x86C) = v;
}
uint32_t CVehicle::GetHydraThrusterAngle() { return Gta(this) ? F<uint32_t>(Gta(this), 0x86C) : 0; }
// 0x100B6E50: marker above the vehicle. If the server asked for it (+0x64), a red one (0x0161 / 0x0165 color 0x3EE / 0x0168
// size 3); otherwise an empty vehicle within 200 m of the camera gets marker 0x3EC of size 2.
void CVehicle::Unk_100B6E50() {
    if (!Gta(this)) return;
    int& shown = F<int>(this, 0x65);
    int& marker = F<int>(this, 0xB4);
    if (F<uint8_t>(this, 0x64)) {
        if (shown) return;
        if (marker) {
            ScriptCommand(0x100ED4F8, marker);
            marker = 0;
        }
        ScriptCommand(0x100ED4E4, Handle(this), 1, 3, &marker);
        ScriptCommand(0x100ED50C, marker, 0x3EE);
        ScriptCommand(0x100ED520, marker, 3);
        shown = 1;
        return;
    }
    if (shown && marker) {
        ScriptCommand(0x100ED4F8, marker);
        shown = 0;
        marker = 0;
    }
    if (GetDistanceFromCamera() < 200.0f && !HasOccupants()) {
        if (marker) return;
        ScriptCommand(0x100ED4E4, Handle(this), 1, 2, &marker);
        ScriptCommand(0x100ED50C, marker, 0x3EC);
        return;
    }
    if (!HasOccupants() && GetDistanceFromCamera() < 200.0f) return;
    if (marker) {
        ScriptCommand(0x100ED4F8, marker);
        marker = 0;
    }
}
// 0x100B6FB0: door locks (+0x4F8: 2 is locked).
void CVehicle::SetDoorsLocked(int locked) {
    if (locked) {
        F<int>(Gta(this), 0x4F8) = 2;
        F<int>(this, 0x60) = 1;
    } else {
        F<int>(Gta(this), 0x4F8) = 0;
        F<int>(this, 0x60) = 0;
    }
}
// 0x100B6FE0: has a driver: remember the time (GetTickCount) in +0x69.
int CVehicle::StartDriverTimer() {
    if (!Gta(this) || !F<void*>(Gta(this), 0x460)) return 0;
    F<int>(this, 0x6D) = 1;
    F<uint32_t>(this, 0x69) = GetTickCount();
    return 1;
}
// 0x100B7010 / 0x100B7030 / 0x100B7040: fields +0x94C / +0x950 of the GTA vehicle.
void CVehicle::SetField94C(float a, float b) {
    F<float>(Gta(this), 0x94C) = a;
    F<float>(Gta(this), 0x950) = b;
}
float CVehicle::GetField94C() { return F<float>(Gta(this), 0x94C); }
float CVehicle::GetField950() { return F<float>(Gta(this), 0x950); }
// 0x100B7050 / 0x100B7070: train speed (+0x5A4), allowed range −100…100.
float CVehicle::GetTrainSpeed() { return Gta(this) ? F<float>(Gta(this), 0x5A4) : 0.0f; }
void CVehicle::SetTrainSpeed(float v) {
    if (v > 100.0f || v < -100.0f) return;
    if (Gta(this)) F<float>(Gta(this), 0x5A4) = v;
}
// 0x100B70B0: tires: 4 bits for a car (+0x5A8, +0x5A7, +0x5A6, +0x5A5), 2 for a bike (+0x65D, +0x65C).
void CVehicle::SetTireDamageStatus(uint8_t t) {
    if (Gta(this) && VehicleType(Gta(this)) == 1) {
        uint8_t* v = Gta(this);
        F<uint8_t>(v, 0x5A8) = (t & 1) ? 1 : 0;
        F<uint8_t>(v, 0x5A7) = (t & 2) ? 1 : 0;
        F<uint8_t>(v, 0x5A6) = (t & 4) ? 1 : 0;
        F<uint8_t>(v, 0x5A5) = (t & 8) ? 1 : 0;
        return;
    }
    if (Gta(this) && VehicleType(Gta(this)) == 2) {
        F<uint8_t>(Gta(this), 0x65D) = (t & 1) ? 1 : 0;
        F<uint8_t>(Gta(this), 0x65C) = (t & 2) ? 1 : 0;
    }
}
uint8_t CVehicle::GetTireDamageStatus() {
    uint8_t r = 0;
    if (!Gta(this)) return 0;
    if (VehicleType(Gta(this)) == 1) {
        uint8_t* v = Gta(this);
        if (F<uint8_t>(v, 0x5A5)) r = 1;
        r = static_cast<uint8_t>(r << 1);
        if (F<uint8_t>(v, 0x5A6)) r |= 1;
        r = static_cast<uint8_t>(r << 1);
        if (F<uint8_t>(v, 0x5A7)) r |= 1;
        r = static_cast<uint8_t>(r << 1);
        if (F<uint8_t>(v, 0x5A8)) r |= 1;
    } else if (Gta(this) && VehicleType(Gta(this)) == 2) {
        uint8_t* v = Gta(this);
        if (F<uint8_t>(v, 0x65C)) r = 1;
        r = static_cast<uint8_t>(r << 1);
        if (F<uint8_t>(v, 0x65D)) r |= 1;
    }
    return r;
}
// 0x100B7230: damage (car/plane): all zeros on a damaged vehicle means repair it (0x6A3440);
// otherwise store the panels (+0x5B4), doors (+0x5A9) and lights (+0x5B0) and apply them (0x6B3E90).
void CVehicle::UpdateDamageStatus(uint32_t panels, uint32_t doors, uint8_t lights) {
    if (!Gta(this)) return;
    if (VehicleType(Gta(this)) != 1 && !(Gta(this) && VehicleType(Gta(this)) == 5)) return;
    uint8_t* v = Gta(this);
    if (!panels && !doors && !lights && (F<int>(v, 0x5B4) || F<int>(v, 0x5A9) || F<int>(v, 0x5B0))) {
        samp::Thiscall<void>(0x6A3440, v);
        return;
    }
    F<uint32_t>(Gta(this), 0x5B4) = panels;
    F<uint32_t>(Gta(this), 0x5A9) = doors;
    F<uint32_t>(Gta(this), 0x5B0) = lights;
    samp::Thiscall<void>(0x6B3E90, Gta(this));
}
// 0x100B72F0 / 0x100B7320 / 0x100B7350: damage state of a car.
uint32_t CVehicle::GetPanelDamageStatus() { return Gta(this) && VehicleType(Gta(this)) == 1 ? F<uint32_t>(Gta(this), 0x5B4) : 0; }
uint32_t CVehicle::GetDoorDamageStatus() { return Gta(this) && VehicleType(Gta(this)) == 1 ? F<uint32_t>(Gta(this), 0x5A9) : 0; }
uint8_t CVehicle::GetLightDamageStatus() { return Gta(this) && VehicleType(Gta(this)) == 1 ? F<uint8_t>(Gta(this), 0x5B0) : 0; }
// 0x100B7380: attaches the trailer in +0x48 (opcode 0x0893 attach_trailer_to_cab).
void CVehicle::Unk_100B7380() {
    void* t = F<void*>(this, 0x48);
    if (t) ScriptCommand(0x100ED674, Handle(t), Handle(this));
}
// 0x100B73A0: detaches the trailer (opcode 0x07AC detach_trailer_from_cab); 0x10151494 is 1 during the call.
void CVehicle::Unk_100B73A0() {
    G<int>(0x10151494) = 1;
    void* t = F<void*>(this, 0x48);
    if (t && Handle(t) && GetVehicleFromRef(Handle(t)) && Gta(t)) ScriptCommand(0x100ED688, Handle(t), Handle(this));
    G<int>(0x10151494) = 0;
}
// 0x100B73F0
void CVehicle::SetTrailer(CVehicle* t) { F<CVehicle*>(this, 0x48) = t; }
// 0x100B7400: the GTA vehicle's trailer (+0x4C8) as samp's CVehicle.
CVehicle* CVehicle::GetTrailer() {
    if (!Gta(this)) return nullptr;
    return FromGta(F<void*>(Gta(this), 0x4C8));
}
// 0x100B7460: towing vehicle (+0x4C4); not for boats, helicopters, bicycles and type 7.
CVehicle* CVehicle::GetTractor() {
    if (!Gta(this)) return nullptr;
    int t = VehicleType(Gta(this));
    if (t == 2 || t == 4 || t == 7 || t == 6) return nullptr;
    return FromGta(F<void*>(Gta(this), 0x4C4));
}
// 0x100B74E0: trailer models (435, 450, 584, 591, 606, 607, 608, 610, 611).
int CVehicle::Unk_100B74E0() {
    if (!InWorld(this)) return 0;
    int m = ModelOf(this);
    return m == 435 || m == 450 || m == 584 || m == 591 || m == 606 || m == 607 || m == 608 || m == 610 || m == 611;
}
// 0x100B7540: tow truck (525).
int CVehicle::Unk_100B7540() { return InWorld(this) && ModelOf(this) == 525 ? 1 : 0; }
// 0x100B7570: RC models (441, 464, 465, 594, 501, 564).
int CVehicle::Unk_100B7570() {
    if (!InWorld(this)) return 0;
    int m = ModelOf(this);
    return m == 441 || m == 464 || m == 465 || m == 594 || m == 501 || m == 564;
}

void InjectVehicleStateHooks() {
    RH_METHOD("CVehicle::SetHornFlags",          0x100B6C40, &CVehicle::SetHornFlags);
    RH_METHOD("CVehicle::SetSirenOn",            0x100B6CB0, &CVehicle::SetSirenOn);
    RH_METHOD("CVehicle::IsSirenOn",             0x100B6CD0, &CVehicle::IsSirenOn);
    RH_METHOD("CVehicle::SetField45C",           0x100B6CF0, &CVehicle::SetField45C);
    RH_METHOD("CVehicle::SetLandingGearState",   0x100B6D10, &CVehicle::SetLandingGearState);
    RH_METHOD("CVehicle::GetLandingGearState",   0x100B6DA0, &CVehicle::GetLandingGearState);
    RH_METHOD("CVehicle::Unk_100B6E00",          0x100B6E00, &CVehicle::Unk_100B6E00);
    RH_METHOD("CVehicle::SetHydraThrusters",     0x100B6E10, &CVehicle::SetHydraThrusters);
    RH_METHOD("CVehicle::GetHydraThrusterAngle", 0x100B6E30, &CVehicle::GetHydraThrusterAngle);
    RH_METHOD("CVehicle::Unk_100B6E50",          0x100B6E50, &CVehicle::Unk_100B6E50);
    RH_METHOD("CVehicle::SetDoorsLocked",        0x100B6FB0, &CVehicle::SetDoorsLocked);
    RH_METHOD("CVehicle::StartDriverTimer",      0x100B6FE0, &CVehicle::StartDriverTimer);
    RH_METHOD("CVehicle::SetField94C",           0x100B7010, &CVehicle::SetField94C);
    RH_METHOD("CVehicle::GetField94C",           0x100B7030, &CVehicle::GetField94C);
    RH_METHOD("CVehicle::GetField950",           0x100B7040, &CVehicle::GetField950);
    RH_METHOD("CVehicle::GetTrainSpeed",         0x100B7050, &CVehicle::GetTrainSpeed);
    RH_METHOD("CVehicle::SetTrainSpeed",         0x100B7070, &CVehicle::SetTrainSpeed);
    RH_METHOD("CVehicle::SetTireDamageStatus",   0x100B70B0, &CVehicle::SetTireDamageStatus);
    RH_METHOD("CVehicle::GetTireDamageStatus",   0x100B71A0, &CVehicle::GetTireDamageStatus);
    RH_METHOD("CVehicle::UpdateDamageStatus",    0x100B7230, &CVehicle::UpdateDamageStatus);
    RH_METHOD("CVehicle::GetPanelDamageStatus",  0x100B72F0, &CVehicle::GetPanelDamageStatus);
    RH_METHOD("CVehicle::GetDoorDamageStatus",   0x100B7320, &CVehicle::GetDoorDamageStatus);
    RH_METHOD("CVehicle::GetLightDamageStatus",  0x100B7350, &CVehicle::GetLightDamageStatus);
    RH_METHOD("CVehicle::Unk_100B7380",          0x100B7380, &CVehicle::Unk_100B7380);
    RH_METHOD("CVehicle::Unk_100B73A0",          0x100B73A0, &CVehicle::Unk_100B73A0);
    RH_METHOD("CVehicle::SetTrailer",            0x100B73F0, &CVehicle::SetTrailer);
    RH_METHOD("CVehicle::GetTrailer",            0x100B7400, &CVehicle::GetTrailer);
    RH_METHOD("CVehicle::GetTractor",            0x100B7460, &CVehicle::GetTractor);
    RH_METHOD("CVehicle::Unk_100B74E0",          0x100B74E0, &CVehicle::Unk_100B74E0);
    RH_METHOD("CVehicle::Unk_100B7540",          0x100B7540, &CVehicle::Unk_100B7540);
    RH_METHOD("CVehicle::Unk_100B7570",          0x100B7570, &CVehicle::Unk_100B7570);
}
