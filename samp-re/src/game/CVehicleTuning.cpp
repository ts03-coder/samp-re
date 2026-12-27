// CVehicle (samp.dll) (0x100B75C0–0x100B7B00): lights, ejecting everyone, tuning components, paint jobs,
// license plate (+0x8F texture, +0x93 text), heading, bike lean, engine/light parameters (+0x50/+0x54).
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cstring>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline void* GetVehicleFromRef(int h) { return samp::Stdcall<void*>(0x100B3340, h); }
inline int PedRef(void* ped) { return samp::Stdcall<int>(0x100B3310, ped); }
inline int VehicleType(void* v) { return samp::Cdecl<int>(0x100B5950, v); }
inline int Handle(void* v) { return F<int>(v, 0x44); }
inline uint8_t* Gta(void* v) { return F<uint8_t*>(v, 0x4C); }
inline bool InWorld(CVehicle* v) { return Gta(v) && GetVehicleFromRef(Handle(v)); }
}

// 0x100B75C0: lights: to turn on, clear bit 3 of +0x4A8 and set 0x40 in +0x428; to turn off, the opposite.
void CVehicle::SetLightsState(int v) {
    if (!InWorld(this)) return;
    if (!static_cast<uint8_t>(v)) {
        F<uint8_t>(Gta(this), 0x4A8) |= 8;
        F<uint8_t>(Gta(this), 0x428) &= 0xBF;
    } else {
        F<uint8_t>(Gta(this), 0x4A8) &= 0xF7;
        F<uint8_t>(Gta(this), 0x428) |= 0x40;
    }
}
// 0x100B7620
uint8_t CVehicle::AreLightsOff() {
    if (!InWorld(this)) return 1;
    return (F<uint8_t>(Gta(this), 0x4A8) >> 3) & 1;
}
// 0x100B7650: puts the driver and passengers 2 m above the vehicle (opcode 0x0362).
void CVehicle::EjectOccupants() {
    if (!InWorld(this)) return;
    uint8_t* v = Gta(this);
    uint8_t* m = F<uint8_t*>(v, 0x14);
    float x = F<float>(m, 0x30), y = F<float>(m, 0x34), z = F<float>(m, 0x38);
    if (F<void*>(v, 0x460))
        ScriptCommand(0x100ED570, PedRef(F<void*>(v, 0x460)), static_cast<double>(x), static_cast<double>(y),
                      static_cast<double>(z) + 2.0f);
    for (size_t off = 0x464; off < 0x480; off += 4) {
        void* p = F<void*>(Gta(this), off);
        if (!p) continue;
        ScriptCommand(0x100ED570, PedRef(p), static_cast<double>(x), static_cast<double>(y), static_cast<double>(z) + 2.0f);
    }
}
// 0x100B7730: tuning component: waits for the model (up to 20 tries, 1 ms each) and installs it on the car.
int CVehicle::AddComponent(uint16_t c) {
    if (!InWorld(this) || !Gta(this) || VehicleType(Gta(this)) != 1) return 0;
    int comp = c;
    if (!ScriptCommand(0x100ED610, comp)) {
        samp::Thiscall<void>(0x100A0230, G<void*>(0x1026E8F4), comp, 2);   // CGame::RequestModel
        samp::Thiscall<void>(0x100A0250, G<void*>(0x1026E8F4));            // CGame::LoadRequestedModels
        ScriptCommand(0x100ED624, comp);
        for (int i = 20; i; --i) {
            if (ScriptCommand(0x100ED610, comp)) break;
            Sleep(1);
        }
    }
    if (!ScriptCommand(0x100ED610, comp)) return 0;
    int slot;
    ScriptCommand(0x100ED5FC, Handle(this), comp, &slot);
    return 1;
}
// 0x100B7810
int CVehicle::RemoveComponent(uint16_t c) {
    if (!InWorld(this)) return 0;
    ScriptCommand(0x100ED638, Handle(this), static_cast<int>(c));
    return 1;
}
// 0x100B7850: paint job 0..3 (cars only).
void CVehicle::SetPaintjob(uint8_t p) {
    if (!InWorld(this) || !Gta(this) || VehicleType(Gta(this)) != 1 || p > 3) return;
    ScriptCommand(0x100ED5E8, Handle(this), static_cast<int>(p));
}
// 0x100B78A0
int CVehicle::Unk_100B78A0() { return GetVehicleFromRef(Handle(this)) ? 1 : 0; }
// 0x100B78B0
void CVehicle::SetNumberPlate(const char* s) { std::strncpy(reinterpret_cast<char*>(this) + 0x93, s, 0x20); }
// 0x100B78D0: vehicle heading (opcode 0x0175).
void CVehicle::SetZAngle(float a) {
    if (GetVehicleFromRef(Handle(this))) ScriptCommand(0x100ED4D0, Handle(this), static_cast<double>(a));
}
// 0x100B7900: license plate texture from the text at +0x93 (holder 0x1026E8E8, 0x1006D110).
void CVehicle::Unk_100B7900() {
    if (F<void*>(this, 0x8F)) return;
    const char* text = reinterpret_cast<const char*>(this) + 0x93;
    if (!std::strlen(text)) return;
    F<void*>(this, 0x8F) = samp::Thiscall<void*>(0x1006D110, G<void*>(0x1026E8E8), text);
}
// 0x100B7950: releases the license plate texture (IUnknown::Release).
void CVehicle::Unk_100B7950() {
    void* t = F<void*>(this, 0x8F);
    if (!t) return;
    (*reinterpret_cast<unsigned long(__stdcall***)(void*)>(t))[2](t);
    F<void*>(this, 0x8F) = nullptr;
}
// 0x100B7970 / 0x100B7980 / 0x100B7990 / 0x100B79A0: engine (+0x50) and light (+0x54) parameters from the server.
void CVehicle::SetEngineParam(int v) { F<int>(this, 0x50) = v; }
int CVehicle::GetEngineState() { return F<int>(this, 0x50); }
void CVehicle::SetLightsParam(int v) { F<int>(this, 0x54) = v; }
int CVehicle::GetLightsState() { return F<int>(this, 0x54); }
// 0x100B79B0 — CAutomobile 0x6A6AE0(0, b, a, c, 1).
void CVehicle::Unk_100B79B0(int a, int b, int c) {
    if (!Gta(this) || VehicleType(Gta(this)) != 1) return;
    samp::Thiscall<void>(0x6A6AE0, Gta(this), 0, b, a, c, 1);
}
// 0x100B7A10 / 0x100B7A40: bike lean: read +0x648, write +0x64C (−1…1).
float CVehicle::GetBikeLean() { return InWorld(this) ? F<float>(Gta(this), 0x648) : 0.0f; }
void CVehicle::SetBikeLean(float v) {
    if (!InWorld(this)) return;
    if (v > 1.0f || v < -1.0f) return;
    F<float>(Gta(this), 0x64C) = v;
}
// 0x100B7A90
int CVehicle::HasField8B() { return F<int>(this, 0x8B) != 0; }
// 0x100B7AA0
uint8_t CVehicle::GetField488() { return InWorld(this) ? F<uint8_t>(Gta(this), 0x488) : 0; }
// 0x100B7AD0 / 0x100B7B00: thiscalls to GTA's 0x6D3080 / 0x6D30B0 with a byte.
void CVehicle::Unk_100B7AD0(uint8_t v) {
    if (Gta(this)) samp::Thiscall<void>(0x6D3080, Gta(this), static_cast<uint32_t>(v));
}
void CVehicle::Unk_100B7B00(uint8_t v) {
    if (Gta(this)) samp::Thiscall<void>(0x6D30B0, Gta(this), static_cast<uint32_t>(v));
}

void InjectVehicleTuningHooks() {
    RH_METHOD("CVehicle::SetLightsState",   0x100B75C0, &CVehicle::SetLightsState);
    RH_METHOD("CVehicle::AreLightsOff",     0x100B7620, &CVehicle::AreLightsOff);
    RH_METHOD("CVehicle::EjectOccupants",   0x100B7650, &CVehicle::EjectOccupants);
    RH_METHOD("CVehicle::AddComponent",     0x100B7730, &CVehicle::AddComponent);
    RH_METHOD("CVehicle::RemoveComponent",  0x100B7810, &CVehicle::RemoveComponent);
    RH_METHOD("CVehicle::SetPaintjob",      0x100B7850, &CVehicle::SetPaintjob);
    RH_METHOD("CVehicle::Unk_100B78A0",     0x100B78A0, &CVehicle::Unk_100B78A0);
    RH_METHOD("CVehicle::SetNumberPlate",   0x100B78B0, &CVehicle::SetNumberPlate);
    RH_METHOD("CVehicle::SetZAngle",        0x100B78D0, &CVehicle::SetZAngle);
    RH_METHOD("CVehicle::Unk_100B7900",     0x100B7900, &CVehicle::Unk_100B7900);
    RH_METHOD("CVehicle::Unk_100B7950",     0x100B7950, &CVehicle::Unk_100B7950);
    RH_METHOD("CVehicle::SetEngineParam",   0x100B7970, &CVehicle::SetEngineParam);
    RH_METHOD("CVehicle::GetEngineState",   0x100B7980, &CVehicle::GetEngineState);
    RH_METHOD("CVehicle::SetLightsParam",   0x100B7990, &CVehicle::SetLightsParam);
    RH_METHOD("CVehicle::GetLightsState",   0x100B79A0, &CVehicle::GetLightsState);
    RH_METHOD("CVehicle::Unk_100B79B0",     0x100B79B0, &CVehicle::Unk_100B79B0);
    RH_METHOD("CVehicle::GetBikeLean",      0x100B7A10, &CVehicle::GetBikeLean);
    RH_METHOD("CVehicle::SetBikeLean",      0x100B7A40, &CVehicle::SetBikeLean);
    RH_METHOD("CVehicle::HasField8B",       0x100B7A90, &CVehicle::HasField8B);
    RH_METHOD("CVehicle::GetField488",      0x100B7AA0, &CVehicle::GetField488);
    RH_METHOD("CVehicle::Unk_100B7AD0",     0x100B7AD0, &CVehicle::Unk_100B7AD0);
    RH_METHOD("CVehicle::Unk_100B7B00",     0x100B7B00, &CVehicle::Unk_100B7B00);
}
