// CVehicle (samp.dll) (0x100B7B30–0x100B82B0): constructor and destructor, Add/Remove (virtual),
// SetEngineState.
// The last created GTA train/carriage is at 0x1026DD1C, its handle at 0x1026DD20.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cstring>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline CVehicleGta* GetVehicleFromRef(int h) { return samp::Stdcall<CVehicleGta*>(0x100B3340, h); }
inline int VehicleType(void* v) { return samp::Cdecl<int>(0x100B5950, v); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline void* Chat() { return G<void*>(0x1026E8C8); }
void WaitModel(int model) {
    while (!Game()->IsModelLoaded(model)) Sleep(0);
}
}

// 0x100B7B30: ctor. Trains 538/537 and tram 449 are created with opcode 0x06D8 (the direction is rotation > 180°),
// carriages 570/569 are taken from the previous one, everything else is 0x00A5 with heading 0x0175.
CVehicle* CVehicle::Construct(int model, float x, float y, float z, float rotation, int keepModelLoaded, int siren) {
    std::memset(reinterpret_cast<uint8_t*>(this) + 4, 0, 0x3C);
    int handle = 0;
    m_vtable = samp::VA(0x100ED6E8);
    m_pVehicle = nullptr;
    m_nGtaHandle = 0;
    m_pTrailer = nullptr;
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
        CVehicleGta* v = GetVehicleFromRef(handle);
        m_pVehicle = v;
        m_pGtaEntity = v;
        m_nGtaHandle = handle;
        G<int>(0x1026DD20) = handle;
        G<CVehicleGta*>(0x1026DD1C) = m_pVehicle;
        samp::Stdcall<void>(0x100B3A20, m_pVehicle);
    } else if (model == 570 || model == 569) {
        CTrainGta* prev = G<CTrainGta*>(0x1026DD1C);
        CTrainGta* v = prev ? prev->nextCarriage : nullptr;
        if (prev) m_pVehicle = v;
        if (!v) {
            if (prev) samp::Cdecl<void>(0x10067970, Chat(), "Warning: bad train carriages");
            m_pGtaEntity = nullptr;
            m_pVehicle = nullptr;
            G<CVehicleGta*>(0x1026DD1C) = nullptr;
            return this;
        }
        handle = samp::Stdcall<int>(0x100B3370, v);   // GetVehicleRef
        m_nGtaHandle = handle;
        m_pGtaEntity = m_pVehicle;
        G<int>(0x1026DD20) = handle;
        G<CVehicleGta*>(0x1026DD1C) = m_pVehicle;
    } else {
        if (!Game()->IsModelLoaded(model)) {
            Game()->RequestModel(model, 2);
            Game()->LoadRequestedModels();
            WaitModel(model);
        }
        if (siren) {
            G<int>(0x1015155C) = 1;
            m_bHasSiren = 1;
        } else {
            m_bHasSiren = 0;
        }
        ScriptCommand(0x100ED4A8, model, static_cast<double>(x), static_cast<double>(y), static_cast<double>(z), &handle);
        ScriptCommand(0x100ED4D0, handle, static_cast<double>(rotation));
        ScriptCommand(0x100ED5AC, handle, 0);
        ScriptCommand(0x100ED5D4, handle, 0);
        ScriptCommand(0x100ED64C, handle, 0);
        CVehicleGta* v = GetVehicleFromRef(handle);
        m_pVehicle = v;
        m_pGtaEntity = v;
        m_nGtaHandle = handle;
        if (!v) {
            samp::Cdecl<void>(0x10067970, Chat(), "Warning: couldn't create vehicle type: %u", model);
            return this;
        }
        G<int>(0x1026DD20) = handle;
        m_pVehicle->doorLock = 0;
        m_pVehicle->unk4B0 = 0;
        m_nUnk5C = 0;
        MATRIX4X4 m;
        GetMatrix(&m);
        float pz = z;
        if (GetVehicleSubtype() != 2 && GetVehicleSubtype() != 6) pz = static_cast<float>(static_cast<double>(z) + 0.25f);
        m.pos.X = x;
        m.pos.Y = y;
        m.pos.Z = pz;
        SetMatrix(m);
        m_bKeepModelLoaded = keepModelLoaded;
    }
    m_bInvulnerable = 0;
    m_bShowMarker = 0;
    m_bMarkerShown = 0;
    m_nMarker = 0;
    m_bDriverTimerStarted = 0;
    m_dwDriverTimer = GetTickCount();
    m_nEngineParam = -1;
    m_nLightsParam = -1;
    m_bDoorsLocked = 0;
    m_bColorChanged = 0;
    m_bInModShop = 0;
    m_bTrainEngineOn = 0;
    m_pPlateTexture = nullptr;
    std::memset(m_szNumberPlate, 0, sizeof(m_szNumberPlate));
    return this;
}

// 0x100B8050: dtor: marker, passengers, trailer, license plate; 0x07BD for a train, 0x00A6 for a vehicle, then unloads the
// model (CStreaming::RemoveModel) if nothing refers to it and more than 80 vehicle models are loaded.
void CVehicle::Destruct() {
    m_vtable = samp::VA(0x100ED6E8);
    m_pVehicle = GetVehicleFromRef(m_nGtaHandle);
    if (m_pVehicle) {
        if (m_nMarker) {
            ScriptCommand(0x100ED4F8, m_nMarker);
            m_nMarker = 0;
        }
        EjectOccupants();
        if (m_pTrailer) {
            Unk_100B73A0();
            m_pTrailer = nullptr;
        }
        if (void* t = m_pPlateTexture) {
            (*reinterpret_cast<unsigned long(__stdcall***)(void*)>(t))[2](t);
            m_pPlateTexture = nullptr;
        }
        uint16_t model = m_pVehicle->modelIndex;
        if (model == 538 || model == 537) {
            ScriptCommand(0x100ED598, m_nGtaHandle);
        } else {
            int m = model;
            ScriptCommand(0x100ED4BC, m_nGtaHandle);
            if (!samp::Stdcall<uint16_t>(0x100B3E70, m) && !m_bKeepModelLoaded &&
                static_cast<int>(Game()->GetLoadedVehicleModelCount()) > 0x50 && Game()->IsModelLoaded(m))
                samp::Cdecl<void>(0x4089A0, m);
        }
    }
    m_vtable = samp::VA(0x100EC28C);   // vtable CEntity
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

// 0x100B81D0: engine: bit 0x10 of the flags. Switching a train off also silences it (0x4FCF40 on its audio, the value
// at 0xB6B990 is kept); when a driver other than the local player switches it on, m_bTrainEngineOn is set.
void CVehicle::SetEngineState(int v) {
    CVehicleGta* veh = m_pVehicle;
    if (!veh) return;
    if (!v) {
        veh->flags1 &= 0xEF;
        if (!m_pVehicle || VehicleType(m_pVehicle) != 3 || !m_bTrainEngineOn) return;
        if (m_pVehicle && m_pVehicle->health > 0.0f) {
            uint32_t saved = *reinterpret_cast<uint32_t*>(0xB6B990);
            samp::Thiscall<void>(0x4FCF40, &veh->audio);
            *reinterpret_cast<uint32_t*>(0xB6B990) = saved;
        }
        m_bTrainEngineOn = 0;
        return;
    }
    veh->flags1 |= 0x10;
    if (!m_pVehicle || VehicleType(m_pVehicle) != 3) return;
    if (Unk_100B6850() && !Unk_100B6B60()) m_bTrainEngineOn = 1;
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
