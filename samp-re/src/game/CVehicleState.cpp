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
inline bool InWorld(CVehicle* v) { return v->m_pVehicle && game::orig::GetVehicleFromRef(v->m_nGtaHandle); }
inline CAutomobileGta* Automobile(CVehicle* v) { return static_cast<CAutomobileGta*>(v->m_pVehicle); }
inline CBikeGta* Bike(CVehicle* v) { return static_cast<CBikeGta*>(v->m_pVehicle); }
inline CTrainGta* Train(CVehicle* v) { return static_cast<CTrainGta*>(v->m_pVehicle); }
inline int ModelOf(CVehicle* v) { return v->m_pVehicle->modelIndex; }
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

// 0x100B6C40: horn (not for helicopters, planes and trains).
void CVehicle::SetHornFlags(uint8_t v) {
    if (!InWorld(this)) return;
    if (m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 4) return;
    if (m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 5) return;
    if (m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 3) return;
    m_pVehicle->hornSound = v;
    m_pVehicle->horn = v;
}
// 0x100B6CB0 / 0x100B6CD0: siren.
void CVehicle::SetSirenOnImpl(uint8_t v) {
    uint8_t& f = m_pVehicle->flags6;
    f = static_cast<uint8_t>((f & 0x7F) | (v << 7));
}
int CVehicle::IsSirenOn() { return (m_pVehicle->flags6 & 0x80) ? 1 : 0; }
// 0x100B6CF0
void CVehicle::SetField45CImpl(uint16_t v) { m_pVehicle->alarmState = v; }
// 0x100B6D10: plane landing gear (0 down, 1 up): 1 lowers it (0x6CAC20), 0 raises it (0x6CAC70).
void CVehicle::SetLandingGearState(int v) {
    if (!m_pVehicle || game::orig::GetVehicleType(m_pVehicle) != 5) return;
    CAutomobileGta* p = Automobile(this);
    float gear = p->landingGear;
    if (v == 1) {
        if (gear == 0.0f) samp::Thiscall<void>(0x6CAC20, p);
    } else if (v == 0) {
        if (gear == 1.0f) samp::Thiscall<void>(0x6CAC70, p);
    }
}
// 0x100B6DA0: the landing gear isn't at position 0.
int CVehicle::GetLandingGearState() {
    if (!m_pVehicle || game::orig::GetVehicleType(m_pVehicle) != 5) return 0;
    return !(Automobile(this)->landingGear == 0.0f) ? 1 : 0;
}
// 0x100B6E00
int CVehicle::Unk_100B6E00() { return 0; }
// 0x100B6E10 / 0x100B6E30: Hydra nozzle angle.
void CVehicle::SetHydraThrusters(uint32_t v) {
    if (m_pVehicle) Automobile(this)->thrusterAngle = v;
}
uint32_t CVehicle::GetHydraThrusterAngle() { return m_pVehicle ? Automobile(this)->thrusterAngle : 0; }
// 0x100B6E50: marker above the vehicle. If the server asked for it, a red one (0x0161 / 0x0165 color 0x3EE / 0x0168
// size 3); otherwise an empty vehicle within 200 m of the camera gets marker 0x3EC of size 2.
void CVehicle::Unk_100B6E50() {
    if (!m_pVehicle) return;
    int& shown = m_bMarkerShown;
    int& marker = m_nMarker;
    if (m_bShowMarker) {
        if (shown) return;
        if (marker) {
            ScriptCommand(0x100ED4F8, marker);
            marker = 0;
        }
        ScriptCommand(0x100ED4E4, m_nGtaHandle, 1, 3, &marker);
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
        ScriptCommand(0x100ED4E4, m_nGtaHandle, 1, 2, &marker);
        ScriptCommand(0x100ED50C, marker, 0x3EC);
        return;
    }
    if (!HasOccupants() && GetDistanceFromCamera() < 200.0f) return;
    if (marker) {
        ScriptCommand(0x100ED4F8, marker);
        marker = 0;
    }
}
// 0x100B6FB0: door locks.
void CVehicle::SetDoorsLockedImpl(int locked) {
    if (locked) {
        m_pVehicle->doorLock = 2;
        m_bDoorsLocked = 1;
    } else {
        m_pVehicle->doorLock = 0;
        m_bDoorsLocked = 0;
    }
}
// 0x100B6FE0: has a driver: remember the time (GetTickCount).
int CVehicle::StartDriverTimer() {
    if (!m_pVehicle || !m_pVehicle->driver) return 0;
    m_bDriverTimerStarted = 1;
    m_dwDriverTimer = GetTickCount();
    return 1;
}
// 0x100B7010 / 0x100B7030 / 0x100B7040: turret angles.
void CVehicle::SetField94C(float a, float b) {
    Automobile(this)->turretRotation = a;
    Automobile(this)->turretPitch = b;
}
float CVehicle::GetField94C() { return Automobile(this)->turretRotation; }
float CVehicle::GetField950() { return Automobile(this)->turretPitch; }
// 0x100B7050 / 0x100B7070: train speed, allowed range −100…100.
float CVehicle::GetTrainSpeed() { return m_pVehicle ? Train(this)->speed : 0.0f; }
void CVehicle::SetTrainSpeed(float v) {
    if (v > 100.0f || v < -100.0f) return;
    if (m_pVehicle) Train(this)->speed = v;
}
// 0x100B70B0: tires: 4 bits for a car, 2 for a bike, the last wheel first.
void CVehicle::SetTireDamageStatusImpl(uint8_t t) {
    if (m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 1) {
        CAutomobileGta* v = Automobile(this);
        v->wheelDamage[3] = (t & 1) ? 1 : 0;
        v->wheelDamage[2] = (t & 2) ? 1 : 0;
        v->wheelDamage[1] = (t & 4) ? 1 : 0;
        v->wheelDamage[0] = (t & 8) ? 1 : 0;
        return;
    }
    if (m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 2) {
        Bike(this)->wheelDamage[1] = (t & 1) ? 1 : 0;
        Bike(this)->wheelDamage[0] = (t & 2) ? 1 : 0;
    }
}
uint8_t CVehicle::GetTireDamageStatus() {
    uint8_t r = 0;
    if (!m_pVehicle) return 0;
    if (game::orig::GetVehicleType(m_pVehicle) == 1) {
        CAutomobileGta* v = Automobile(this);
        if (v->wheelDamage[0]) r = 1;
        r = static_cast<uint8_t>(r << 1);
        if (v->wheelDamage[1]) r |= 1;
        r = static_cast<uint8_t>(r << 1);
        if (v->wheelDamage[2]) r |= 1;
        r = static_cast<uint8_t>(r << 1);
        if (v->wheelDamage[3]) r |= 1;
    } else if (m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 2) {
        CBikeGta* v = Bike(this);
        if (v->wheelDamage[0]) r = 1;
        r = static_cast<uint8_t>(r << 1);
        if (v->wheelDamage[1]) r |= 1;
    }
    return r;
}
// 0x100B7230: damage (car/plane): all zeros on a damaged vehicle means repair it (0x6A3440);
// otherwise store the panels, doors and lights and apply them (0x6B3E90).
void CVehicle::UpdateDamageStatusImpl(uint32_t panels, uint32_t doors, uint8_t lights) {
    if (!m_pVehicle) return;
    if (game::orig::GetVehicleType(m_pVehicle) != 1 && !(m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 5)) return;
    CAutomobileGta* v = Automobile(this);
    if (!panels && !doors && !lights && (v->panelDamage || v->doorDamage || v->lightDamage)) {
        samp::Thiscall<void>(0x6A3440, v);
        return;
    }
    Automobile(this)->panelDamage = panels;
    Automobile(this)->doorDamage = doors;
    Automobile(this)->lightDamage = lights;
    samp::Thiscall<void>(0x6B3E90, m_pVehicle);
}
// 0x100B72F0 / 0x100B7320 / 0x100B7350: damage state of a car.
uint32_t CVehicle::GetPanelDamageStatus() { return m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 1 ? Automobile(this)->panelDamage : 0; }
uint32_t CVehicle::GetDoorDamageStatus() { return m_pVehicle && game::orig::GetVehicleType(m_pVehicle) == 1 ? Automobile(this)->doorDamage : 0; }
uint8_t CVehicle::GetLightDamageStatus() {
    if (!m_pVehicle || game::orig::GetVehicleType(m_pVehicle) != 1) return 0;
    return static_cast<uint8_t>(Automobile(this)->lightDamage);
}
// 0x100B7380: attaches m_pTrailer (opcode 0x0893 attach_trailer_to_cab).
void CVehicle::Unk_100B7380Impl() {
    CVehicle* t = m_pTrailer;
    if (t) ScriptCommand(0x100ED674, t->m_nGtaHandle, m_nGtaHandle);
}
// 0x100B73A0: detaches the trailer (opcode 0x07AC detach_trailer_from_cab); 0x10151494 is 1 during the call.
void CVehicle::Unk_100B73A0Impl() {
    G<int>(0x10151494) = 1;
    CVehicle* t = m_pTrailer;
    if (t && t->m_nGtaHandle && game::orig::GetVehicleFromRef(t->m_nGtaHandle) && t->m_pVehicle) ScriptCommand(0x100ED688,
                                                              t->m_nGtaHandle, m_nGtaHandle);
    G<int>(0x10151494) = 0;
}
// 0x100B73F0
void CVehicle::SetTrailer(CVehicle* t) { m_pTrailer = t; }
// 0x100B7400: the GTA vehicle's trailer as samp's CVehicle.
CVehicle* CVehicle::GetTrailer() {
    if (!m_pVehicle) return nullptr;
    return FromGta(m_pVehicle->trailer);
}
// 0x100B7460: towing vehicle; not for boats, helicopters, bicycles and type 7.
CVehicle* CVehicle::GetTractor() {
    if (!m_pVehicle) return nullptr;
    int t = game::orig::GetVehicleType(m_pVehicle);
    if (t == 2 || t == 4 || t == 7 || t == 6) return nullptr;
    return FromGta(m_pVehicle->tractor);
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
    RH_METHOD("CVehicle::SetSirenOn",            0x100B6CB0, &CVehicle::SetSirenOnImpl);
    RH_METHOD("CVehicle::IsSirenOn",             0x100B6CD0, &CVehicle::IsSirenOn);
    RH_METHOD("CVehicle::SetField45C",           0x100B6CF0, &CVehicle::SetField45CImpl);
    RH_METHOD("CVehicle::SetLandingGearState",   0x100B6D10, &CVehicle::SetLandingGearState);
    RH_METHOD("CVehicle::GetLandingGearState",   0x100B6DA0, &CVehicle::GetLandingGearState);
    RH_METHOD("CVehicle::Unk_100B6E00",          0x100B6E00, &CVehicle::Unk_100B6E00);
    RH_METHOD("CVehicle::SetHydraThrusters",     0x100B6E10, &CVehicle::SetHydraThrusters);
    RH_METHOD("CVehicle::GetHydraThrusterAngle", 0x100B6E30, &CVehicle::GetHydraThrusterAngle);
    RH_METHOD("CVehicle::Unk_100B6E50",          0x100B6E50, &CVehicle::Unk_100B6E50);
    RH_METHOD("CVehicle::SetDoorsLocked",        0x100B6FB0, &CVehicle::SetDoorsLockedImpl);
    RH_METHOD("CVehicle::StartDriverTimer",      0x100B6FE0, &CVehicle::StartDriverTimer);
    RH_METHOD("CVehicle::SetField94C",           0x100B7010, &CVehicle::SetField94C);
    RH_METHOD("CVehicle::GetField94C",           0x100B7030, &CVehicle::GetField94C);
    RH_METHOD("CVehicle::GetField950",           0x100B7040, &CVehicle::GetField950);
    RH_METHOD("CVehicle::GetTrainSpeed",         0x100B7050, &CVehicle::GetTrainSpeed);
    RH_METHOD("CVehicle::SetTrainSpeed",         0x100B7070, &CVehicle::SetTrainSpeed);
    RH_METHOD("CVehicle::SetTireDamageStatus",   0x100B70B0, &CVehicle::SetTireDamageStatusImpl);
    RH_METHOD("CVehicle::GetTireDamageStatus",   0x100B71A0, &CVehicle::GetTireDamageStatus);
    RH_METHOD("CVehicle::UpdateDamageStatus",    0x100B7230, &CVehicle::UpdateDamageStatusImpl);
    RH_METHOD("CVehicle::GetPanelDamageStatus",  0x100B72F0, &CVehicle::GetPanelDamageStatus);
    RH_METHOD("CVehicle::GetDoorDamageStatus",   0x100B7320, &CVehicle::GetDoorDamageStatus);
    RH_METHOD("CVehicle::GetLightDamageStatus",  0x100B7350, &CVehicle::GetLightDamageStatus);
    RH_METHOD("CVehicle::Unk_100B7380",          0x100B7380, &CVehicle::Unk_100B7380Impl);
    RH_METHOD("CVehicle::Unk_100B73A0",          0x100B73A0, &CVehicle::Unk_100B73A0Impl);
    RH_METHOD("CVehicle::SetTrailer",            0x100B73F0, &CVehicle::SetTrailer);
    RH_METHOD("CVehicle::GetTrailer",            0x100B7400, &CVehicle::GetTrailer);
    RH_METHOD("CVehicle::GetTractor",            0x100B7460, &CVehicle::GetTractor);
    RH_METHOD("CVehicle::Unk_100B74E0",          0x100B74E0, &CVehicle::Unk_100B74E0);
    RH_METHOD("CVehicle::Unk_100B7540",          0x100B7540, &CVehicle::Unk_100B7540);
    RH_METHOD("CVehicle::Unk_100B7570",          0x100B7570, &CVehicle::Unk_100B7570);
}
