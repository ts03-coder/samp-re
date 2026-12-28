// samp's hooks inside GTA code (samp.dll 0x100A2210–0x100A2F96, installed by 0x100A5BC0 from the init thread
// 0x100C4300). A remote player's ped or vehicle is processed in that player's context: the pad, camera mode and aim,
// zoom, weapon skills and the current player number (0x10113960) are swapped for the call and then restored.
// Hooks with pushad/popad are naked stubs (GTA code keeps all its registers) with a C++ body.
// Swapping the pad state is here too: 0x100A6B80, 0x100A6BC0, 0x100A6C20 (0x100A6C00 is game::SetPad in FontMenuPad.cpp).
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../net/CNetGame.h"
#include "../../net/Pools.h"
#include "../../net/CLocalPlayer.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
// GTA variables whose addresses samp keeps.
inline uint8_t& CurPlayerNum() { return *G<uint8_t*>(0x10113960); }
inline uint8_t& CamModeByte() { return *G<uint8_t*>(0x1011395C); }
inline uint16_t& CamModeWord() { return *G<uint16_t*>(0x10113964); }
// State saved for the duration of the swap (samp's variables).
inline CPedGta* CtxPed() { return G<CPedGta*>(0x10150418); }
inline uint8_t& CtxSlot() { return G<uint8_t>(0x1015136C); }
inline uint8_t& CtxSavedNum() { return G<uint8_t>(0x10151364); }
inline uint8_t& SavedCamByte() { return G<uint8_t>(0x10150910); }
inline uint16_t& SavedCamWord() { return G<uint16_t>(0x10150480); }
inline MATRIX4X4& SavedMatrix() { return G<MATRIX4X4>(0x10150798); }
inline VECTOR& SavedSpeed() { return G<VECTOR>(0x1015096C); }
// Saves the matrix and speed of a vehicle/ped.
inline void SaveMatrixAndSpeed(CPhysicalGta* e) {
    if (MATRIX4X4* m = e->matrix) {
        std::memcpy(&SavedMatrix(), m, sizeof(MATRIX4X4));
        SavedSpeed() = e->moveSpeed;
    }
}
inline void WriteNops(uintptr_t addr, size_t n) {
    for (size_t i = 0; i < n; ++i) Abs<uint8_t>(addr + i) = 0x90;
}
}

namespace gamehooks {
// ---- pads: GTA's local pad (0x4D words) and two flag bytes; player pads at 0x10152650, 0x134 bytes each ----
// 0x100A6B80: saves the local pad.
void __cdecl SaveLocalPad() {
    std::memcpy(&G<uint8_t>(0x10152518), G<void*>(0x10114AD0), 0x4D * 4);
    G<uint8_t>(0x101622F8) = *G<uint8_t*>(0x10114AD4);
    G<uint8_t>(0x101622F9) = *G<uint8_t*>(0x10114AD8);
}
// 0x100A6BC0: restores the local pad.
void __cdecl RestoreLocalPad() {
    std::memcpy(G<void*>(0x10114AD0), &G<uint8_t>(0x10152518), 0x4D * 4);
    *G<uint8_t*>(0x10114AD4) = G<uint8_t>(0x101622F8);
    *G<uint8_t*>(0x10114AD8) = G<uint8_t>(0x101622F9);
}
// 0x100A6C20: copies a player's pad over the local one; the flags come from its shoulder buttons.
void __cdecl ApplyPlayerPad(int slot) {
    CPadGta* p = &G<CPadGta>(0x10152650 + slot * 0x134);
    std::memcpy(G<void*>(0x10114AD0), p, 0x4D * 4);
    *G<uint8_t*>(0x10114AD4) = p->now.leftShoulder2 != 0;
    *G<uint8_t*>(0x10114AD8) = p->now.rightShoulder2 != 0;
}

// Switches the camera and pad to player slot (shared by the ped hooks).
static void EnterPadCam(uint8_t slot) {
    samp::Cdecl<void>(0x100A6B80);              // SaveLocalPad
    samp::Cdecl<void>(0x100A6C20, slot);        // ApplyPlayerPad
    SavedCamByte() = CamModeByte();
    CamModeByte() = samp::Cdecl<uint8_t>(0x1009C1A0, slot);   // GetPlayerCameraMode
    SavedCamWord() = CamModeWord();
    CamModeWord() = samp::Cdecl<uint8_t>(0x1009C1A0, slot);
    if (CamModeWord() == 4) CamModeWord() = 0;
}

// 0x100A2210: restores the original 5 bytes of GTA code at 0x5E92F4.
void __cdecl RestoreCode5E92F4() {
    Abs<uint32_t>(0x5E92F4) = G<uint32_t>(0x10113A98);
    Abs<uint8_t>(0x5E92F8) = G<uint8_t>(0x10113A9C);
}

// 0x100A2230: CPlayerPed::ProcessControl (0x60EA90). A remote ped runs in its own context, with the code at 0x5E92F4
// disabled and under SEH (0x100A2090). The local one runs with pad restrictions (zone, freeze, samp's ped flags)
// and with the code at 0x6884C4/0x688200 disabled after the call.
static void __cdecl ProcessPedBody(CPedGta* ecx) {
    G<CPedGta*>(0x10151368) = ecx;
    CPedGta* ped = G<CPedGta*>(0x10151368);
    G<CPedGta*>(0x10150418) = ped;
    CtxSavedNum() = CurPlayerNum();
    CtxSlot() = samp::Stdcall<uint8_t>(0x100B3AD0, ped);   // FindPedSlot
    if (G<CPedGta*>(0x10151368) && CtxSlot() && !CtxSavedNum()) {
        EnterPadCam(CtxSlot());
        samp::Cdecl<void>(0x1009C0B0);                        // SaveCameraZoomAspect
        samp::Cdecl<void>(0x1009C140, CtxSlot());             // ApplyPlayerZoomAspect
        samp::Cdecl<void>(0x1009C230);                        // SaveLocalCameraAim
        samp::Cdecl<void>(0x1009C2B0, CtxSlot());             // ApplyPlayerCameraAim
        samp::Cdecl<void>(0x1009C420);                        // SaveLocalWeaponSkills
        samp::Cdecl<void>(0x1009C610, CtxSlot());             // ApplyPlayerWeaponSkills
        CurPlayerNum() = CtxSlot();
        G<float>(0x10150778) = CtxPed()->health;
        samp::Cdecl<void>(0x100A9C30, 0x5E92F4u, 5u);         // UnprotectMemory
        WriteNops(0x5E92F4, 5);
        samp::Cdecl<void>(0x100A2090);                        // ProcessPedGuarded
        Abs<uint32_t>(0x5E92F4) = G<uint32_t>(0x10113A98);
        Abs<uint8_t>(0x5E92F8) = G<uint8_t>(0x10113A9C);
        samp::Cdecl<void>(0x1009C4B0);                        // RestoreLocalWeaponSkills
        CamModeByte() = SavedCamByte();
        CamModeWord() = SavedCamWord();
        samp::Cdecl<void>(0x1009C0D0);                        // RestoreCameraZoomAspect
        CurPlayerNum() = 0;
        samp::Cdecl<void>(0x100A6BC0);                        // RestoreLocalPad
        samp::Cdecl<void>(0x1009C250);                        // RestoreLocalCameraAim
        return;
    }
    if (CNetGame* ng = samp::pNetGame()) {
        if (ng->m_pPools->m_pPlayer->m_pLocalPlayer->m_bIsActive) {
            const float* bounds = ng->m_pSettings->m_fWorldBounds;
            CPlayerPed* lp = samp::pGame()->FindPlayerPed();
            if (lp->IsOutsideBounds(bounds[0], bounds[1], bounds[2], bounds[3]) &&
                !samp::pGame()->Unk_100A07B0()) {
                uint32_t f = CtxPed()->pedFlags;
                if (!(f & 0x100) && (f & 3)) {
                    CPadGta* pad = samp::Cdecl<CPadGta*>(0x100A6C70);   // GetPadState
                    G<CPadGta*>(0x101507EC) = pad;
                    pad->now.square = 0xFF;
                    G<CPadGta*>(0x101507EC)->previous.square = 0;
                }
            }
        }
    }
    if (samp::pGame()->FindPlayerPed()) {
        static const struct { uint8_t CPlayerPed::*disabled; int16_t CControllerState::*button; } locks[3] = {
            {&CPlayerPed::m_bCrouchDisabled, &CControllerState::leftStickButton},
            {&CPlayerPed::m_bJumpDisabled, &CControllerState::square},
            {&CPlayerPed::m_bSprintDisabled, &CControllerState::cross}};
        for (const auto& l : locks) {
            if (!(samp::pGame()->FindPlayerPed()->*l.disabled)) continue;
            CPadGta* pad = samp::Cdecl<CPadGta*>(0x100A6C70);
            G<CPadGta*>(0x101507EC) = pad;
            pad->now.*l.button = 0;
            G<CPadGta*>(0x101507EC)->previous.*l.button = 0;
        }
    }
    Abs<uint32_t>(0x6884C4) = G<uint32_t>(0x10113A78);
    Abs<uint16_t>(0x6884C8) = G<uint16_t>(0x10113A7C);
    Abs<uint32_t>(0x688200) = G<uint32_t>(0x10113A90);
    Abs<uint16_t>(0x688204) = G<uint16_t>(0x10113A94);
    samp::Thiscall<void>(0x60EA90, G<CPedGta*>(0x10151368));
    WriteNops(0x6884C4, 6);
    WriteNops(0x688200, 6);
}
__declspec(naked) void ProcessPedHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x18]   ; the caller's ecx
        call ProcessPedBody
        add esp, 4
        popad
        ret
    }
}

// 0x100A2540: physics (0x5DDBF0): "pinned" entities (flags 0x40000|0x800000|0x200000) have their speed
// cleared before and after, and go back to their saved position.
static void __cdecl PinnedPhysicsBody(CPedGta* ecx) {
    G<CPedGta*>(0x10151368) = ecx;
    CPedGta* e = G<CPedGta*>(0x10151368);
    G<CPedGta*>(0x10150418) = e;
    uint32_t f = e->physicalFlags;
    if ((f & 0x40000) && (f & 0x800000) && (f & 0x200000)) {
        e->moveSpeed.X = 0.0f;
        CtxPed()->moveSpeed.Y = 0.0f;
    }
    SaveMatrixAndSpeed(CtxPed());
    samp::Thiscall<void>(0x5DDBF0, G<CPedGta*>(0x10151368));
    e = CtxPed();
    f = e->physicalFlags;
    if ((f & 0x40000) && (f & 0x800000) && (f & 0x200000)) {
        if (MATRIX4X4* m = e->matrix) {
            m->pos.X = SavedMatrix().pos.X;
            CtxPed()->matrix->pos.Y = SavedMatrix().pos.Y;
            CtxPed()->matrix->pos.Z = SavedMatrix().pos.Z;
            e = CtxPed();
        }
        e->moveSpeed.X = 0.0f;
        CtxPed()->moveSpeed.Y = 0.0f;
    }
}
__declspec(naked) void PinnedPhysicsHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x18]
        call PinnedPhysicsBody
        add esp, 4
        popad
        ret
    }
}

struct PedHooksA {
    // 0x100A2620: CPed::GetWeaponSkill (0x5E3B60) with the skills of the player who owns the ped.
    int GetWeaponSkillHook() {
        G<void*>(0x10151368) = this;
        CPedGta* ped = G<CPedGta*>(0x10151368);
        G<CPedGta*>(0x10150418) = ped;
        CtxSavedNum() = CurPlayerNum();
        CtxSlot() = samp::Stdcall<uint8_t>(0x100B3AD0, ped);
        if (G<CPedGta*>(0x10151368) && CtxSlot() && !CtxSavedNum()) {
            samp::Cdecl<void>(0x1009C420);
            samp::Cdecl<void>(0x1009C610, CtxSlot());
            G<int>(0x101513D8) = 1;
        }
        CPedGta* p = G<CPedGta*>(0x10151368);
        uint32_t weapon = p->weapons[static_cast<int8_t>(p->activeWeapon)].type;
        G<int>(0x101513D4) = samp::Thiscall<int>(0x5E3B60, G<CPedGta*>(0x10151368), weapon);
        if (G<int>(0x101513D8)) {
            samp::Cdecl<void>(0x1009C4B0);
            G<int>(0x101513D8) = 0;
        }
        return G<int>(0x101513D4);
    }
    // 0x100A26C0: shooting task (0x624ED0, this is the task) in the context of the ped's owner.
    void FireTaskHook(CPedGta* ped) {
        G<void*>(0x10151378) = this;
        G<CPedGta*>(0x10151368) = ped;
        CtxSavedNum() = CurPlayerNum();
        CtxSlot() = samp::Stdcall<uint8_t>(0x100B3AD0, G<CPedGta*>(0x10151368));
        if (G<CPedGta*>(0x10151368) && CtxSlot() && !CtxSavedNum()) {
            EnterPadCam(CtxSlot());
            samp::Cdecl<void>(0x1009C0B0);
            samp::Cdecl<void>(0x1009C140, CtxSlot());
            samp::Cdecl<void>(0x1009C230);
            samp::Cdecl<void>(0x1009C2B0, CtxSlot());
            samp::Cdecl<void>(0x1009C420);
            samp::Cdecl<void>(0x1009C610, CtxSlot());
            CurPlayerNum() = CtxSlot();
            samp::Thiscall<void>(0x624ED0, G<void*>(0x10151378), G<CPedGta*>(0x10151368));
            CamModeByte() = SavedCamByte();
            CamModeWord() = SavedCamWord();
            samp::Cdecl<void>(0x1009C4B0);
            samp::Cdecl<void>(0x1009C0D0);
            CurPlayerNum() = 0;
            samp::Cdecl<void>(0x1009C250);
            samp::Cdecl<void>(0x100A6BC0);
            return;
        }
        G<int>(0x101513DC) = 1;
        samp::Thiscall<void>(0x624ED0, G<void*>(0x10151378), G<CPedGta*>(0x10151368));
        G<int>(0x101513DC) = 0;
    }
    // 0x100A2840: 0x62A380 with 0x858EF0 temporarily set to 2.0.
    int Call62A380Hook(CPedGta* ped) {
        G<void*>(0x10151378) = this;
        G<CPedGta*>(0x10151368) = ped;
        samp::Cdecl<void>(0x100A9C30, 0x858EF0u, 4u);   // UnprotectMemory
        G<uint32_t>(0x10150440) = Abs<uint32_t>(0x858EF0);
        Abs<uint32_t>(0x858EF0) = 0x40000000;          // 2.0f
        G<int>(0x10151234) = samp::Thiscall<int>(0x62A380, G<void*>(0x10151378), G<CPedGta*>(0x10151368));
        Abs<uint32_t>(0x858EF0) = G<uint32_t>(0x10150440);
        return G<int>(0x10151234);
    }
    // 0x100A28A0: 0x6857E0(ped, a, b) with the weapon skills of the ped's owner.
    void Call6857E0Hook(CPedGta* ped, uint32_t a, uint32_t b) {
        G<void*>(0x10151344) = this;
        G<CPedGta*>(0x10151368) = ped;
        G<uint32_t>(0x10150400) = a;
        G<uint32_t>(0x1015121C) = b;
        CtxSavedNum() = CurPlayerNum();
        CtxSlot() = samp::Stdcall<uint8_t>(0x100B3AD0, G<CPedGta*>(0x10151368));
        if (G<CPedGta*>(0x10151368) && CtxSlot() && !CtxSavedNum()) {
            samp::Cdecl<void>(0x1009C420);
            samp::Cdecl<void>(0x1009C610, CtxSlot());
            samp::Thiscall<void>(0x6857E0, G<void*>(0x10151344), G<CPedGta*>(0x10151368), G<uint32_t>(0x10150400), G<uint32_t>(0x1015121C));
            samp::Cdecl<void>(0x1009C4B0);
            return;
        }
        samp::Thiscall<void>(0x6857E0, G<void*>(0x10151344), G<CPedGta*>(0x10151368), G<uint32_t>(0x10150400), G<uint32_t>(0x1015121C));
    }
    // 0x100A2950: 0x688810(ped) with the weapon skills of the ped's owner.
    void Call688810Hook(CPedGta* ped) {
        G<CPedGta*>(0x10151368) = ped;
        G<void*>(0x10151344) = this;
        CtxSavedNum() = CurPlayerNum();
        CtxSlot() = samp::Stdcall<uint8_t>(0x100B3AD0, G<CPedGta*>(0x10151368));
        if (G<CPedGta*>(0x10151368) && CtxSlot() && !CtxSavedNum()) {
            samp::Cdecl<void>(0x1009C420);
            samp::Cdecl<void>(0x1009C610, CtxSlot());
            samp::Thiscall<void>(0x688810, G<void*>(0x10151344), G<CPedGta*>(0x10151368));
            samp::Cdecl<void>(0x1009C4B0);
            return;
        }
        samp::Thiscall<void>(0x688810, G<void*>(0x10151344), G<CPedGta*>(0x10151368));
    }
    // 0x100A2F30: 0x5002C0(arg) with the vehicle's type and status temporarily changed (2 if the owner has flag 0x100, otherwise 0x22).
    struct AudioParams { uint8_t _unk0[0x10]; CVehicleGta* vehicle; };
    void Call5002C0Hook(AudioParams* arg) {
        G<void*>(0x101513E8) = this;
        G<AudioParams*>(0x101513E4) = arg;
        G<CVehicleGta*>(0x101509DC) = arg->vehicle;   // the owner of an audio entity
        CVehicleGta* e = G<CVehicleGta*>(0x101509DC);
        G<uint8_t>(0x101513EC) = e->typeAndStatus;
        CPedGta* drv = e->driver;
        e->typeAndStatus = (drv && (drv->pedFlags & 0x100)) ? 2 : 0x22;
        samp::Thiscall<void>(0x5002C0, G<void*>(0x101513E8), G<uint8_t*>(0x101513E4));
        G<CVehicleGta*>(0x101509DC)->typeAndStatus = G<uint8_t>(0x101513EC);
    }
};

// 0x100A29E0: CVehicle::ProcessControl, chosen by the vehicle's vtable. With a remote driver it runs in that player's context
// (pad, camera) and the position, speed and bike lean are smoothed. With a local driver the pad is restricted.
// Without a driver, only trains, special vehicles and those near the player are processed.
static void __cdecl ProcessVehicleBody(CVehicleGta* veh) {
    G<CVehicleGta*>(0x10150788) = veh;
    G<uint32_t>(0x1015090C) = veh->vtable;
    static const uint32_t vt[10] = {0x871120, 0x8721A0, 0x871360, 0x871948, 0x871680, 0x871528, 0x8717D8, 0x871AE8, 0x872370, 0x871C28};
    static const uint32_t fn[10] = {0x6B1880, 0x6F1770, 0x6B9250, 0x6C9260, 0x6C7050, 0x6BFA30, 0x6C8250, 0x6CDCC0, 0x6F86A0, 0x6CED20};
    for (int i = 0; i < 10; ++i)
        if (G<uint32_t>(0x1015090C) == vt[i]) {
            G<uint32_t>(0x101506C8) = fn[i];
            break;
        }
    const bool isBoat = G<uint32_t>(0x1015090C) == 0x871680;
    auto V = []() { return G<CVehicleGta*>(0x10150788); };
    auto Bike = [&]() { return static_cast<CBikeGta*>(V()); };
    auto CallProcess = [&]() { samp::Thiscall<void>(G<uint32_t>(0x101506C8), V()); };
    CtxSavedNum() = Abs<uint8_t>(0xB7CD74);
    CPedGta* drv = V()->driver;
    if (drv) {
        if (!drv->pedType && drv != samp::Cdecl<CPedGta*>(0x100B33D0) && !CtxSavedNum()) {   // FindPlayerPedGta
            CtxSlot() = samp::Stdcall<uint8_t>(0x100B3AD0, drv);
            EnterPadCam(CtxSlot());
            samp::Cdecl<void>(0x1009C230);
            samp::Cdecl<void>(0x1009C2B0, CtxSlot());
            if (!(V()->flags1 & 0x10)) {
                if (isBoat) V()->typeAndStatus |= 0x20;
                CPadGta* pad = samp::Cdecl<CPadGta*>(0x100A6C70);
                G<CPadGta*>(0x101507EC) = pad;
                pad->now.square = 0;
                G<CPadGta*>(0x101507EC)->previous.square = 0;
                G<CPadGta*>(0x101507EC)->now.cross = 0;
                G<CPadGta*>(0x101507EC)->previous.cross = 0;
            } else {
                V()->typeAndStatus &= 0xDF;
            }
            G<float>(0x101509D8) = Bike()->leanAngle;
            G<float>(0x10150784) = Bike()->targetLeanAngle;
            CurPlayerNum() = 0;
            V()->driver->pedType = 4;
            G<uint8_t>(0x101507F0) = V()->typeAndStatus;
            V()->typeAndStatus = 0x1A;
            samp::Thiscall<void>(0x502280, &V()->audio);
            V()->typeAndStatus = G<uint8_t>(0x101507F0);
            V()->driver->pedType = 0;
            CurPlayerNum() = CtxSlot();
            SaveMatrixAndSpeed(V());
            CallProcess();
            bool keepZ = false;
            if (V()->matrix && !samp::Stdcall<int>(0x100B60C0, V()) && !samp::Stdcall<int>(0x100B3F80, V())) {   // IsNearPlayer, IsTrainModel
                V()->matrix->pos.Z = SavedMatrix().pos.Z;
                keepZ = true;
            } else if (MATRIX4X4* m = V()->matrix) {
                uint32_t f = G<uint32_t>(0x101506C8);
                if (f == 0x6F1770 || f == 0x6C9260 || f == 0x6C7050) {
                    m->pos.Z = SavedMatrix().pos.Z;
                    keepZ = true;
                }
            }
            if (keepZ) V()->moveSpeed.Z = SavedSpeed().Z;
            uint32_t f = G<uint32_t>(0x101506C8);
            if (f == 0x6BFA30 || f == 0x6B9250) {   // bikes: smooth lean
                Bike()->leanAngle = G<float>(0x101509D8);
                Bike()->targetLeanAngle = G<float>(0x10150784);
                CBikeGta* v = Bike();
                float to = v->targetLeanAngle, from = v->leanAngle, k = G<float>(0x100E5814);
                if (to > from) v->leanAngle = (to - from) * k + from;
                else if (to < from) v->leanAngle = from - (from - to) * k;
            }
            CurPlayerNum() = 0;
            samp::Cdecl<void>(0x100A6BC0);
            CamModeByte() = SavedCamByte();
            CamModeWord() = SavedCamWord();
            samp::Cdecl<void>(0x1009C250);
            return;
        }
        if (drv && !drv->pedType && V()->driver == samp::Cdecl<CPedGta*>(0x100B33D0)) {
            if (!(V()->flags1 & 0x10)) {
                if (isBoat) V()->typeAndStatus |= 0x20;
                G<int>(0x101513E0) = 1;
                samp::Cdecl<void>(0x100A6B80);
                CPadGta* pad = samp::Cdecl<CPadGta*>(0x100A6C70);
                G<CPadGta*>(0x101507EC) = pad;
                pad->now.square = 0;
                G<CPadGta*>(0x101507EC)->previous.square = 0;
                G<CPadGta*>(0x101507EC)->now.cross = 0;
                G<CPadGta*>(0x101507EC)->previous.cross = 0;
            } else {
                V()->typeAndStatus &= 0xDF;
            }
            samp::Thiscall<void>(0x502280, &V()->audio);
            CallProcess();
            if (G<int>(0x101513E0)) {
                G<int>(0x101513E0) = 0;
                samp::Cdecl<void>(0x100A6BC0);
            }
            return;
        }
    }
    if (samp::Stdcall<int>(0x100B3FD0, V()) || samp::Stdcall<int>(0x100B3F80, V()) || samp::Stdcall<int>(0x100B60C0, V())) {
        SaveMatrixAndSpeed(V());
        samp::Thiscall<void>(0x502280, &V()->audio);
        CallProcess();
    }
}
__declspec(naked) void ProcessVehicleHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x18]
        call ProcessVehicleBody
        add esp, 4
        popad
        ret
    }
}
} // namespace gamehooks

void InjectGtaContextSwapHooks() {
    RH_FN("gamehooks::RestoreCode5E92F4",    0x100A2210, &gamehooks::RestoreCode5E92F4);
    RH_FN("gamehooks::ProcessPedHook",       0x100A2230, &gamehooks::ProcessPedHook);
    RH_FN("gamehooks::PinnedPhysicsHook",    0x100A2540, &gamehooks::PinnedPhysicsHook);
    RH_METHOD("gamehooks::GetWeaponSkillHook", 0x100A2620, &gamehooks::PedHooksA::GetWeaponSkillHook);
    RH_METHOD("gamehooks::FireTaskHook",     0x100A26C0, &gamehooks::PedHooksA::FireTaskHook);
    RH_METHOD("gamehooks::Call62A380Hook",   0x100A2840, &gamehooks::PedHooksA::Call62A380Hook);
    RH_METHOD("gamehooks::Call6857E0Hook",   0x100A28A0, &gamehooks::PedHooksA::Call6857E0Hook);
    RH_METHOD("gamehooks::Call688810Hook",   0x100A2950, &gamehooks::PedHooksA::Call688810Hook);
    RH_FN("gamehooks::ProcessVehicleHook",   0x100A29E0, &gamehooks::ProcessVehicleHook);
    RH_METHOD("gamehooks::Call5002C0Hook",   0x100A2F30, &gamehooks::PedHooksA::Call5002C0Hook);
    RH_FN("gamehooks::SaveLocalPad",         0x100A6B80, &gamehooks::SaveLocalPad);
    RH_FN("gamehooks::RestoreLocalPad",      0x100A6BC0, &gamehooks::RestoreLocalPad);
    RH_FN("gamehooks::ApplyPlayerPad",       0x100A6C20, &gamehooks::ApplyPlayerPad);
}
