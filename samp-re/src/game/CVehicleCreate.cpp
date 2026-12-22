// CVehicle (samp.dll) (0x100B7B30–0x100B82B0): constructor and destructor, Add/Remove (virtual),
// SetEngineState. Fields: +0x87 don't unload the model, +0x8B siren, +0x75 train engine sound [~].
// The last created GTA train/carriage is at 0x1026DD1C, its handle at 0x1026DD20.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cstring>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline void* GetVehicleFromRef(int h) { return samp::Stdcall<void*>(0x100B3340, h); }
inline int VehicleType(void* v) { return samp::Cdecl<int>(0x100B5950, v); }
inline uint8_t* Gta(void* v) { return F<uint8_t*>(v, 0x4C); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline void* Chat() { return G<void*>(0x1026E8C8); }
void WaitModel(int model) {
    while (!Game()->IsModelLoaded(model)) Sleep(0);
}
}

// 0x100B7B30: ctor. Trains 538/537 and tram 449 are created with opcode 0x06D8 (the direction is rotation > 180°),
// carriages 570/569 are taken from the previous one through the +0x5D4 chain, everything else is 0x00A5 with heading 0x0175.
CVehicle* CVehicle::Construct(int model, float x, float y, float z, float rotation, int keepModelLoaded, int siren) {
    std::memset(reinterpret_cast<uint8_t*>(this) + 4, 0, 0x3C);
    int handle = 0;
    F<uintptr_t>(this, 0) = samp::VA(0x100ED6E8);
    F<void*>(this, 0x4C) = nullptr;
    F<int>(this, 0x44) = 0;
    F<void*>(this, 0x48) = nullptr;
    int trainType = 0;
    if (model == 538) trainType = 5;
    else if (model == 537) trainType = 3;
    else if (model == 449) trainType = 9;
    if (trainType) {
        int direction = rotation > 180.0f ? 1 : 0;
        for (int m : {538, 570, 537, 569, 449}) Game()->RequestModel(m, 2);
        Game()->LoadRequestedModels();
        for (int m : {538, 570, 537, 569, 449}) WaitModel(m);
        ScriptCommand(0x100ED584, trainType, static_cast<double>(x), static_cast<double>(y), static_cast<double>(z),
                      direction, &handle);
        void* v = GetVehicleFromRef(handle);
        F<void*>(this, 0x4C) = v;
        F<void*>(this, 0x40) = v;
        F<int>(this, 0x44) = handle;
        G<int>(0x1026DD20) = handle;
        G<void*>(0x1026DD1C) = Gta(this);
        samp::Stdcall<void>(0x100B3A20, Gta(this));
    } else if (model == 570 || model == 569) {
        uint8_t* prev = G<uint8_t*>(0x1026DD1C);
        uint8_t* v = prev ? F<uint8_t*>(prev, 0x5D4) : nullptr;
        if (prev) F<uint8_t*>(this, 0x4C) = v;
        if (!v) {
            if (prev) samp::Cdecl<void>(0x10067970, Chat(), "Warning: bad train carriages");
            F<void*>(this, 0x40) = nullptr;
            F<void*>(this, 0x4C) = nullptr;
            G<void*>(0x1026DD1C) = nullptr;
            return this;
        }
        handle = samp::Stdcall<int>(0x100B3370, v);   // GetVehicleRef
        F<int>(this, 0x44) = handle;
        F<void*>(this, 0x40) = Gta(this);
        G<int>(0x1026DD20) = handle;
        G<void*>(0x1026DD1C) = Gta(this);
    } else {
        if (!Game()->IsModelLoaded(model)) {
            Game()->RequestModel(model, 2);
            Game()->LoadRequestedModels();
            WaitModel(model);
        }
        if (siren) {
            G<int>(0x1015155C) = 1;
            F<int>(this, 0x8B) = 1;
        } else {
            F<int>(this, 0x8B) = 0;
        }
        ScriptCommand(0x100ED4A8, model, static_cast<double>(x), static_cast<double>(y), static_cast<double>(z), &handle);
        ScriptCommand(0x100ED4D0, handle, static_cast<double>(rotation));
        ScriptCommand(0x100ED5AC, handle, 0);
        ScriptCommand(0x100ED5D4, handle, 0);
        ScriptCommand(0x100ED64C, handle, 0);
        void* v = GetVehicleFromRef(handle);
        F<void*>(this, 0x4C) = v;
        F<void*>(this, 0x40) = v;
        F<int>(this, 0x44) = handle;
        if (!v) {
            samp::Cdecl<void>(0x10067970, Chat(), "Warning: couldn't create vehicle type: %u", model);
            return this;
        }
        G<int>(0x1026DD20) = handle;
        F<int>(Gta(this), 0x4F8) = 0;
        F<int>(Gta(this), 0x4B0) = 0;
        F<int>(this, 0x5C) = 0;
        MATRIX4X4 m;
        GetMatrix(&m);
        float pz = z;
        if (GetVehicleSubtype() != 2 && GetVehicleSubtype() != 6) pz = static_cast<float>(static_cast<double>(z) + 0.25f);
        m.pos.X = x;
        m.pos.Y = y;
        m.pos.Z = pz;
        SetMatrix(m);
        F<int>(this, 0x87) = keepModelLoaded;
    }
    F<int>(this, 0x58) = 0;
    F<uint8_t>(this, 0x64) = 0;
    F<int>(this, 0x65) = 0;
    F<int>(this, 0xB4) = 0;
    F<int>(this, 0x6D) = 0;
    F<uint32_t>(this, 0x69) = GetTickCount();
    F<int>(this, 0x50) = -1;
    F<int>(this, 0x54) = -1;
    F<int>(this, 0x60) = 0;
    F<int>(this, 0x7B) = 0;
    F<int>(this, 0x71) = 0;
    F<int>(this, 0x75) = 0;
    F<void*>(this, 0x8F) = nullptr;
    std::memset(reinterpret_cast<uint8_t*>(this) + 0x93, 0, 0x21);
    return this;
}

// 0x100B8050: dtor: marker, passengers, trailer, license plate; 0x07BD for a train, 0x00A6 for a vehicle, then unloads the
// model (CStreaming::RemoveModel) if nothing refers to it and more than 80 vehicle models are loaded.
void CVehicle::Destruct() {
    F<uintptr_t>(this, 0) = samp::VA(0x100ED6E8);
    F<void*>(this, 0x4C) = GetVehicleFromRef(F<int>(this, 0x44));
    if (Gta(this)) {
        if (F<int>(this, 0xB4)) {
            ScriptCommand(0x100ED4F8, F<int>(this, 0xB4));
            F<int>(this, 0xB4) = 0;
        }
        EjectOccupants();
        if (F<void*>(this, 0x48)) {
            Unk_100B73A0();
            F<void*>(this, 0x48) = nullptr;
        }
        if (void* t = F<void*>(this, 0x8F)) {
            (*reinterpret_cast<unsigned long(__stdcall***)(void*)>(t))[2](t);
            F<void*>(this, 0x8F) = nullptr;
        }
        uint16_t model = F<uint16_t>(Gta(this), 0x22);
        if (model == 538 || model == 537) {
            ScriptCommand(0x100ED598, F<int>(this, 0x44));
        } else {
            int m = model;
            ScriptCommand(0x100ED4BC, F<int>(this, 0x44));
            if (!samp::Stdcall<uint16_t>(0x100B3E70, m) && !F<int>(this, 0x87) &&
                static_cast<int>(Game()->GetLoadedVehicleModelCount()) > 0x50 && Game()->IsModelLoaded(m))
                samp::Cdecl<void>(0x4089A0, m);
        }
    }
    F<uintptr_t>(this, 0) = samp::VA(0x100EC28C);   // vtable CEntity
}

// 0x100B8170 / 0x100B81A0: Add / Remove, together with the trailer (its virtual +4 / +8).
void CVehicle::Add() {
    if (Unk_1009ECC0()) return;
    AddToWorld();
    if (CVehicle* t = GetTrailer()) (*reinterpret_cast<void(__thiscall***)(void*)>(t))[1](t);
}
void CVehicle::Remove() {
    if (!Unk_1009ECC0()) return;
    if (CVehicle* t = GetTrailer()) (*reinterpret_cast<void(__thiscall***)(void*)>(t))[2](t);
    RemoveFromWorld();
}

// 0x100B81D0: engine: bit 0x10 of the flags at +0x428. Switching a train off also silences it (0x4FCF40 on +0x138, the value
// at 0xB6B990 is kept); when a driver other than the local player switches it on, +0x75 is set.
void CVehicle::SetEngineState(int v) {
    uint8_t* veh = Gta(this);
    if (!veh) return;
    if (!v) {
        F<uint8_t>(veh, 0x428) &= 0xEF;
        if (!Gta(this) || VehicleType(Gta(this)) != 3 || !F<int>(this, 0x75)) return;
        if (Gta(this) && F<float>(Gta(this), 0x4C0) > 0.0f) {
            uint32_t saved = *reinterpret_cast<uint32_t*>(0xB6B990);
            samp::Thiscall<void>(0x4FCF40, veh + 0x138);
            *reinterpret_cast<uint32_t*>(0xB6B990) = saved;
        }
        F<int>(this, 0x75) = 0;
        return;
    }
    F<uint8_t>(veh, 0x428) |= 0x10;
    if (!Gta(this) || VehicleType(Gta(this)) != 3) return;
    if (Unk_100B6850() && !Unk_100B6B60()) F<int>(this, 0x75) = 1;
}

// 0x100B82B0
CVehicle* CVehicle::ScalarDelete(uint8_t flags) {
    Destruct();
    if (flags & 1) samp::Cdecl<void>(0x100C6CC3, this);   // crt::Delete samp.dll
    return this;
}

void InjectVehicleCreateHooks() {
    RH_METHOD("CVehicle::Construct",      0x100B7B30, &CVehicle::Construct);
    RH_METHOD("CVehicle::Destruct",       0x100B8050, &CVehicle::Destruct);
    RH_METHOD("CVehicle::Add",            0x100B8170, &CVehicle::Add);
    RH_METHOD("CVehicle::Remove",         0x100B81A0, &CVehicle::Remove);
    RH_METHOD("CVehicle::SetEngineState", 0x100B81D0, &CVehicle::SetEngineState);
    RH_METHOD("CVehicle::ScalarDelete",   0x100B82B0, &CVehicle::ScalarDelete);
}
