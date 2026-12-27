// samp's hooks inside GTA code (samp.dll 0x100A3AC0–0x100A4429; 0x100A3D60 is in gui/D3DProxy.cpp) and the
// removed-building check 0x1009C940: local ped animations, samp's raster/texture, rendering samp objects (Pre/PostRender),
// handcuffs, lights, the camera in a vehicle, surfing and processing remote players, RemoveBuilding.
// "jmp [samp variable]" is done with push/xchg/ret, so all registers and flags survive.
#include "../CGame.h"
#include "../GameObjects.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../net/CNetGame.h"
#include "../../net/Pools.h"
#include "../../net/CLocalPlayer.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
inline uint8_t* LocalGtaPed() { return samp::Cdecl<uint8_t*>(0x100B33D0); }   // game::FindPlayerPedGta
inline void* Pools() { return F<void*>(samp::pNetGame(), 0x3DE); }
// Remembers the local player's GTA ped and its clump (+0x18) in 0x10150A48 / 0x10150A40.
inline void StoreLocalClump() {
    G<uint8_t*>(0x10150A48) = LocalGtaPed();
    G<uint32_t>(0x10150A40) = G<uint8_t*>(0x10150A48) ? F<uint32_t>(G<uint8_t*>(0x10150A48), 0x18) : 0;
}
}
// Addresses of samp variables that hold where to continue in GTA code.
void* g_h4_AAC;    // 0x10113AAC
void* g_h4_AB0;    // 0x10113AB0
void* g_h4_AB4;    // 0x10113AB4
void* g_h4_AB8;    // 0x10113AB8
void* g_h4_1424;   // 0x10151424
void* g_h4_1428;   // 0x10151428

namespace game {
// 0x1009C940: a building of this model (−1 in an entry means any model) lies within a RemoveBuildingForPlayer radius.
int __cdecl IsBuildingRemoved(int model, float x, float y, float z) {
    const uint32_t& count = G<uint32_t>(0x1014FAD8);   // read on every iteration
    for (uint32_t i = 0; i < count; ++i) {
        uint8_t* e = &G<uint8_t>(0x1014ACB8 + i * 0x14);
        int m = F<int>(e, 0);
        if (m != -1 && model != m) continue;
        float d = samp::Stdcall<float>(0x100B40E0, x, y, z, F<float>(e, 4), F<float>(e, 8), F<float>(e, 0xC));   // Distance3D
        if (d <= F<float>(e, 0x10)) return 1;
    }
    return 0;
}
}

namespace gamehooks {
// Bodies of 0x100A3AC0 / 0x100A3B70: an animation on the local ped's clump (except group 0 / animation 0xA0) is remembered
// (type 1 or 2 and the arguments) so it can be sent to the server.
static void __cdecl AnimBlendBody(uint32_t ret, uint32_t clump, uint32_t group, uint32_t anim) {
    G<uint32_t>(0x1015137C) = ret;
    G<uint32_t>(0x1015043C) = clump;
    G<uint32_t>(0x10151400) = group;
    G<uint32_t>(0x10151404) = anim;
    StoreLocalClump();
    if (G<uint32_t>(0x1015043C) != G<uint32_t>(0x10150A40)) return;
    if (!G<uint32_t>(0x10151400) && G<uint32_t>(0x10151404) == 0xA0) return;
    G<int>(0x101513A4) = 1;
    G<uint32_t>(0x101513A8) = G<uint32_t>(0x10151400);
    G<uint32_t>(0x101513AC) = G<uint32_t>(0x10151404);
}
static void __cdecl AnimBlend2Body(uint32_t ret, uint32_t clump, uint32_t group, uint32_t anim, uint32_t delta) {
    G<uint32_t>(0x1015137C) = ret;
    G<uint32_t>(0x1015043C) = clump;
    G<uint32_t>(0x10151400) = group;
    G<uint32_t>(0x10151404) = anim;
    G<uint32_t>(0x10151408) = delta;
    StoreLocalClump();
    if (G<uint32_t>(0x1015043C) != G<uint32_t>(0x10150A40)) return;
    if (!G<uint32_t>(0x10151400) && G<uint32_t>(0x10151404) == 0xA0) return;
    G<int>(0x101513A4) = 2;
    G<uint32_t>(0x101513A8) = G<uint32_t>(0x10151400);
    G<uint32_t>(0x101513AC) = G<uint32_t>(0x10151404);
    G<uint32_t>(0x101513B0) = G<uint32_t>(0x10151408);
}
// 0x100A3AC0 — CAnimManager::AddAnimation (0x4D3AA0).
__declspec(naked) void AddAnimationHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x2C]
        push dword ptr [esp + 0x2C]
        push dword ptr [esp + 0x2C]
        push dword ptr [esp + 0x2C]
        call AnimBlendBody
        add esp, 0x10
        popad
        mov eax, dword ptr [esp + 0xC]
        mov edx, dword ptr ds:[0xB4EA34]
        push eax
        mov eax, g_h4_AAC
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        ret
    }
}
// 0x100A3B70 — CAnimManager::BlendAnimation (0x4D4610).
__declspec(naked) void BlendAnimationHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        call AnimBlend2Body
        add esp, 0x14
        popad
        sub esp, 0x14
        mov ecx, dword ptr [esp + 0x18]
        push eax
        mov eax, g_h4_AB0
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        ret
    }
}
static void __cdecl AnimBlend3Body(uint32_t ret, uint32_t clump, uint32_t a2, uint32_t a3, uint32_t a4) {
    G<uint32_t>(0x1015137C) = ret;
    G<uint32_t>(0x1015043C) = clump;
    G<uint32_t>(0x101509D4) = a2;
    G<uint32_t>(0x10151404) = a3;
    G<uint32_t>(0x10151408) = a4;
    StoreLocalClump();
}
// 0x100A3C30: 0x4D4410 (its prologue push −1 / push 0x83BD6B was moved here).
__declspec(naked) void BlendAnimation2Hook() {
    __asm {
        pushad
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        call AnimBlend3Body
        add esp, 0x14
        popad
        push -1
        push 0x83BD6B
        push eax
        mov eax, g_h4_AB4
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        ret
    }
}
static void __cdecl AnimIdBody(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    G<uint32_t>(0x1015043C) = a1;
    G<uint32_t>(0x10151410) = a2;
    G<uint32_t>(0x10151400) = a3;
    G<uint32_t>(0x10151404) = a4;
    G<int>(0x10151414) = samp::Stdcall<int>(0x100B3BA0, G<uint32_t>(0x10151400), G<uint32_t>(0x10151404));   // game::Unk_100B3BA0
    G<uint16_t>(0x10113ABC) = samp::Cdecl<uint16_t>(0x1009C8C0, G<int>(0x10151414));                     // game::FindAnimByValue
}
// 0x100A3CA0: 0x4D3B30: stores the animation number for a group/name in 0x10113ABC.
__declspec(naked) void AnimIdHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        call AnimIdBody
        add esp, 0x10
        popad
        push eax
        mov eax, g_h4_AB8
        mov eax, dword ptr [eax]
        xchg eax, dword ptr [esp]
        ret
    }
}
static void __cdecl StoreRet0770(uint32_t ret) { G<uint32_t>(0x10150770) = ret; }
// 0x100A3D00: remembers the caller's address and jumps to 0x4C95C0.
__declspec(naked) void Hook4C95C0() {
    __asm {
        mov eax, dword ptr [esp]
        pushad
        push eax
        call StoreRet0770
        add esp, 4
        popad
        mov eax, 0x4C95C0
        jmp eax
    }
}
static int __cdecl IsSampRasterBody(uint32_t r) {
    G<uint32_t>(0x10151420) = r;
    return G<int>(0x10113AC0) && G<uint32_t>(0x10151418) && G<uint32_t>(0x10151420) == G<uint32_t>(0x10151418);
}
// 0x100A3D20: samp's raster (0x10151418) must not be destroyed: returns 1. Others go to the original at the address from 0x10151424.
__declspec(naked) void KeepSampRasterHook() {
    __asm {
        mov eax, dword ptr [esp + 4]
        pushad
        push eax
        call IsSampRasterBody
        add esp, 4
        test eax, eax
        popad
        jz orig
        mov eax, 1
        ret
    orig:
        push esi
        mov esi, dword ptr [esp + 8]
        push esi
        mov edx, g_h4_1424
        mov edx, dword ptr [edx]
        jmp edx
    }
}
// 0x100A3D90: destroys samp's raster (RwRasterDestroy, US/EU).
void __cdecl DestroySampRaster() {
    uint32_t fn = G<int>(0x1026E870) == 1 ? 0x7FB020 : 0x7FB060;
    if (G<void*>(0x10151418)) reinterpret_cast<int(__cdecl*)(void*)>(fn)(G<void*>(0x10151418));
    G<void*>(0x10151418) = nullptr;
}
// 0x100A3DD0: a 64×16×32 raster (RwRasterCreate, flags 0x604; 0x7FB230 on EU).
void __cdecl CreateSampRaster() {
    if (G<int>(0x1026E870) == 1) G<uint32_t>(0x10113AC4) = 0x7FB230;
    G<void*>(0x10151418) = reinterpret_cast<void*(__cdecl*)(int, int, int, int)>(G<uint32_t>(0x10113AC4))(0x40, 0x10, 0x20, 0x604);
}
// 0x100A3E10: samp's raster (created on first use).
void* __cdecl GetSampRaster() {
    if (!G<void*>(0x10151418)) {
        if (G<int>(0x1026E870) == 1) G<uint32_t>(0x10113AC4) = 0x7FB230;
        G<void*>(0x10151418) = reinterpret_cast<void*(__cdecl*)(int, int, int, int)>(G<uint32_t>(0x10113AC4))(0x40, 0x10, 0x20, 0x604);
    }
    return G<void*>(0x10151418);
}
// 0x100A3E50: remembers esi.
__declspec(naked) void StoreEsi1428() {
    __asm {
        push eax
        mov eax, g_h4_1428
        mov dword ptr [eax], esi
        pop eax
        ret
    }
}
// Bodies of 0x100A3E60: the samp object behind this entity (object pool, objects attached to players, pool 0x1014FCFC):
// PreRender before CEntity::Render (0x59F180) and PostRender after it.
static void __cdecl ObjectPreRenderBody(uint32_t ret, uint8_t* e) {
    G<uint32_t>(0x10151438) = ret;
    G<uint8_t*>(0x1015142C) = e;
    if (e) G<uint16_t>(0x1015143C) = F<uint16_t>(e, 0x22);
    G<void*>(0x10151430) = nullptr;
    if (samp::pNetGame() && e && (F<uint32_t>(e, 0x1C) & 0x80000000)) {
        void* obj = samp::Thiscall<void*>(0x10012680, F<void*>(Pools(), 0x14), e);   // CObjectPool::GetObjectFromGtaPtr
        G<void*>(0x10151430) = obj;
        if (!obj) {
            void* pp = F<void*>(Pools(), 8);
            G<void*>(0x10151434) = pp;
            if (pp) {
                obj = samp::Thiscall<void*>(0x100137F0, pp, G<uint8_t*>(0x1015142C));   // CPlayerPool::FindAttachedObject
                G<void*>(0x10151430) = obj;
            }
        }
        if (obj) samp::Thiscall<void>(0x100A95A0, obj);   // CObject::PreRender
        e = G<uint8_t*>(0x1015142C);
    }
    if (G<void*>(0x1014FCFC) && e && (F<uint32_t>(e, 0x1C) & 0x80000000)) {
        void* obj = samp::Thiscall<void*>(0x10012680, G<void*>(0x1014FCFC), e);
        G<void*>(0x10151430) = obj;
        if (obj) samp::Thiscall<void>(0x100A95A0, obj);
    }
}
static void __cdecl ObjectPostRenderBody() {
    void* obj = G<void*>(0x10151430);
    if (samp::pNetGame() && obj) {
        samp::Thiscall<void>(0x100A95E0, obj);   // CObject::PostRender
        obj = G<void*>(0x10151430);
    }
    if (G<void*>(0x1014FCFC) && obj) samp::Thiscall<void>(0x100A95E0, obj);
}
// 0x100A3E60: replaces the call to CEntity::Render (ecx is the entity).
__declspec(naked) void EntityRenderHook() {
    __asm {
        mov eax, dword ptr [esp]
        pushad
        push ecx
        push eax
        call ObjectPreRenderBody
        add esp, 8
        popad
        mov eax, 0x59F180
        call eax
        pushad
        call ObjectPostRenderBody
        popad
        ret
    }
}
static int __cdecl CuffedBlockBody(uint32_t ret, uint32_t ped, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    G<uint32_t>(0x10150960) = ret;
    G<uint32_t>(0x1015144C) = ped;
    G<uint32_t>(0x10150A30) = a2;
    G<uint32_t>(0x1015047C) = a3;
    G<uint32_t>(0x10150490) = a4;
    G<uint32_t>(0x1015120C) = a5;
    if (G<uint32_t>(0x1015144C) != reinterpret_cast<uint32_t>(LocalGtaPed()) || !samp::pNetGame()) return 0;
    void* pp = samp::Thiscall<void*>(0x10001160, samp::pNetGame());   // CNetGame::GetPlayerPool
    void* lp = samp::Thiscall<void*>(0x10001A30, pp);                  // CPlayerPool::GetLocalPlayer
    void* ped2 = samp::Thiscall<void*>(0x10002D50, lp);                // CLocalPlayer::GetPlayerPed
    return samp::Thiscall<int>(0x100AC660, ped2);                      // CPlayerPed::IsCuffed
}
// 0x100A3F60: skips 0x6A6AE0 for a handcuffed local player (ret 0x14).
__declspec(naked) void CuffedBlockHook() {
    __asm {
        mov eax, dword ptr [esp + 0x14]
        pushad
        push dword ptr [esp + 0x34]
        push dword ptr [esp + 0x34]
        push dword ptr [esp + 0x34]
        push dword ptr [esp + 0x34]
        push dword ptr [esp + 0x34]
        push dword ptr [esp + 0x34]
        call CuffedBlockBody
        add esp, 0x18
        test eax, eax
        popad
        jz orig
        ret 0x14
    orig:
        mov eax, 0x6A6AE0
        jmp eax
    }
}
static void __cdecl VehicleLightsBody(uint8_t* veh) {
    G<uint8_t*>(0x10151450) = veh;
    if (!samp::pNetGame()) return;
    G<void*>(0x10151454) = samp::Thiscall<void*>(0x10001170, samp::pNetGame());   // CNetGame::GetVehiclePool
    G<uint16_t>(0x10113ACC) = samp::Thiscall<uint16_t>(0x1001E440, G<void*>(0x10151454), G<uint8_t*>(0x10151450));
    if (G<uint16_t>(0x10113ACC) == 0xFFFF) return;
    G<void*>(0x10151458) = samp::Thiscall<void*>(0x10001110, G<void*>(0x10151454), G<uint16_t>(0x10113ACC));
    if (!G<void*>(0x10151458)) return;
    if (samp::Thiscall<int>(0x100B79A0, G<void*>(0x10151458)))   // CVehicle::GetLightsState
        F<uint8_t>(G<uint8_t*>(0x10151450), 0x428) |= 0x40;
    else
        F<uint8_t>(G<uint8_t*>(0x10151450), 0x428) &= 0xBF;
}
// 0x100A3FE0: runs before 0x6D55C0 (esi is the GTA vehicle): sets the lights from samp's state.
__declspec(naked) void VehicleLightsHook() {
    __asm {
        pushad
        push esi
        call VehicleLightsBody
        add esp, 4
        popad
        mov eax, 0x6D55C0
        jmp eax
    }
}
static void __cdecl CameraProcessBody(uint8_t* cam, uint32_t ret, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    G<uint8_t*>(0x101506C4) = cam;
    G<uint32_t>(0x10151214) = ret;
    G<uint32_t>(0x10151210) = a1;
    G<uint32_t>(0x10150404) = a2;
    G<uint32_t>(0x101507E4) = a3;
    G<uint32_t>(0x101511F0) = a4;
    samp::Thiscall<void>(0x521500, G<uint8_t*>(0x101506C4), G<uint32_t>(0x10151210), G<uint32_t>(0x10150404),
                         G<uint32_t>(0x101507E4), G<uint32_t>(0x101511F0));
    CGame* game = samp::pGame();
    game->FindPlayerPed()->Unk_100AE650(&G<MATRIX4X4>(0x10150730));
    if (game->FindPlayerPed()->Unk_100AB5E0()) {
        uint8_t* veh = static_cast<uint8_t*>(samp::pGame()->FindPlayerPed()->GetGtaVehicle());
        G<uint8_t*>(0x10151238) = veh;
        if (veh) {
            std::memcpy(&G<uint8_t>(0x10150990), F<void*>(veh, 0x14), 0x40);
            samp::Cdecl<void>(0x100B4F00, &G<uint8_t>(0x10150990), 2, 90.0f);   // game::RotateMatrixAxis
            samp::Cdecl<void>(0x100B4F00, &G<uint8_t>(0x10150990), 0, 90.0f);
            float* aim = samp::Cdecl<float*>(0x1009C270);   // game::GetLocalCameraAim
            G<float*>(0x10150A2C) = aim;
            aim[0] = G<float>(0x10150990);
            aim[1] = G<float>(0x10150994);
            aim[2] = G<float>(0x10150998);
            aim[9] = G<float>(0x101509A0);
            aim[10] = G<float>(0x101509A4);
            aim[11] = G<float>(0x101509A8);
        }
    }
    F<float>(G<uint8_t*>(0x101506C4), 0x19C) = G<float>(0x10150760);
    F<float>(G<uint8_t*>(0x101506C4), 0x1A0) = G<float>(0x10150764);
    F<float>(G<uint8_t*>(0x101506C4), 0x1A4) = G<float>(0x10150768);
}
// 0x100A40A0: replaces the call to 0x521500 (thiscall, 4 arguments): the local player's aim in a vehicle and the camera position.
__declspec(naked) void CameraProcessHook() {
    __asm {
        mov eax, dword ptr [esp + 0x10]
        pushad
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push dword ptr [esp + 0x30]
        push ecx
        call CameraProcessBody
        add esp, 0x18
        popad
        ret 0x10
    }
}
static void __cdecl Store40C6B0Args(uint32_t a1, uint32_t a2, uint32_t a3) {
    G<uint32_t>(0x10150964) = a1;
    G<uint32_t>(0x10151348) = a2;
    G<uint32_t>(0x101511FC) = a3;
}
// 0x100A4210: remembers the arguments and jumps to 0x40C6B0.
__declspec(naked) void Hook40C6B0() {
    __asm {
        pushad
        push dword ptr [esp + 0x2C]
        push dword ptr [esp + 0x2C]
        push dword ptr [esp + 0x2C]
        call Store40C6B0Args
        add esp, 0xC
        popad
        mov eax, 0x40C6B0
        jmp eax
    }
}
static void __cdecl AfterWorldProcessBody() {
    CNetGame* ng = samp::pNetGame();
    if (!ng) return;
    if (void* pp = F<void*>(Pools(), 8)) samp::Thiscall<void>(0x10003460, F<void*>(pp, 0x2F3A));   // CLocalPlayer::UpdateSurfing
    if (!samp::pNetGame()) return;
    if (!F<void*>(Pools(), 8)) return;
    for (uint32_t i = 0; i < 0x3EC; ++i) {
        G<uint32_t>(0x1015145C) = i;
        uint8_t* pp = F<uint8_t*>(Pools(), 8);
        if (!F<int>(pp, 0xFB4 + i * 4)) continue;
        uint8_t* info = F<uint8_t*>(pp, 4 + i * 4);
        uint8_t* rp = info ? F<uint8_t*>(info, 0) : nullptr;
        G<uint8_t*>(0x101506AC) = rp;
        if (!rp || !F<void*>(rp, 0) || !F<uint8_t>(rp, 0x10A)) continue;
        samp::Thiscall<void>(0x10014260, rp);   // CRemotePlayer::Unk_10014260
    }
    G<uint32_t>(0x1015145C) = 0x3EC;
}
// 0x100A4240: after 0x5647F0: surfing for the local player and processing of remote players in the world.
__declspec(naked) void AfterWorldProcessHook() {
    __asm {
        mov edx, 0x5647F0
        call edx
        pushad
        call AfterWorldProcessBody
        popad
        ret
    }
}
static int __cdecl LocalPassengerBody() {
    CGame* g = samp::pGame();
    return g && g->FindPlayerPed() && g->FindPlayerPed()->Unk_100AB5E0() && samp::pGame()->FindPlayerPed()->IsAPassenger();
}
static void* __cdecl Buffer1460() { return &G<uint8_t>(0x10151460); }
// 0x100A4300: if the local player is a passenger, returns samp's buffer 0x10151460, otherwise 0x56E090.
__declspec(naked) void PassengerHook() {
    __asm {
        push ecx
        call LocalPassengerBody
        pop ecx
        test eax, eax
        jz orig
        call Buffer1460
        ret
    orig:
        mov edx, 0x56E090
        jmp edx
    }
}
static void __cdecl RemoveBuildingBody(uint8_t* e, uint32_t a2) {
    G<uint8_t*>(0x1015146C) = e;
    G<uint32_t>(0x10151470) = a2;
    if (uint8_t* p = G<uint8_t*>(0x1015146C)) {
        if (samp::Cdecl<int>(0x1009C940, F<int>(p, 0x1C), F<float>(p, 0), F<float>(p, 4), F<float>(p, 8)))   // game::IsBuildingRemoved
            F<uint32_t>(G<uint8_t*>(0x1015146C), 0x1C) = 0x4B64;
    }
    if (G<int>(0x10151474)) F<uint32_t>(G<uint8_t*>(0x1015146C), 0x1C) = 0x4B64;
}
// 0x100A4360: 0x538090 (loading an IPL entry): removed buildings get the empty model 19300.
__declspec(naked) void RemoveBuildingHook() {
    __asm {
        mov eax, dword ptr [esp + 8]
        pushad
        push dword ptr [esp + 0x28]
        push dword ptr [esp + 0x28]
        call RemoveBuildingBody
        add esp, 8
        popad
        push -1
        push 0x83C931
        mov eax, 0x538097
        jmp eax
    }
}
static void __cdecl Nop4096AA(uint32_t ret) {
    G<uint32_t>(0x1015147C) = ret;
    samp::Cdecl<void>(0x100A9C30, 0x4096AAu, 3u);   // game::UnprotectMemory
    Abs<uint16_t>(0x4096AA) = 0x9090;
    Abs<uint8_t>(0x4096AC) = 0x90;
}
static void __cdecl Restore4096AA() {
    Abs<uint16_t>(0x4096AA) = G<uint16_t>(0x10113AD0);
    Abs<uint8_t>(0x4096AC) = G<uint8_t>(0x10113AD2);
}
// 0x100A43E0: 0x533D30 with 3 bytes of code at 0x4096AA disabled.
__declspec(naked) void Call533D30Hook() {
    __asm {
        mov eax, dword ptr [esp]
        pushad
        push eax
        call Nop4096AA
        add esp, 4
        popad
        mov eax, 0x533D30
        call eax
        pushad
        call Restore4096AA
        popad
        ret
    }
}
} // namespace gamehooks

void InjectGtaRenderAndAnimHooks() {
    g_h4_AAC = reinterpret_cast<void*>(samp::VA(0x10113AAC));
    g_h4_AB0 = reinterpret_cast<void*>(samp::VA(0x10113AB0));
    g_h4_AB4 = reinterpret_cast<void*>(samp::VA(0x10113AB4));
    g_h4_AB8 = reinterpret_cast<void*>(samp::VA(0x10113AB8));
    g_h4_1424 = reinterpret_cast<void*>(samp::VA(0x10151424));
    g_h4_1428 = reinterpret_cast<void*>(samp::VA(0x10151428));
    RH_FN("game::IsBuildingRemoved",          0x1009C940, &game::IsBuildingRemoved);
    RH_FN("gamehooks::AddAnimationHook",      0x100A3AC0, &gamehooks::AddAnimationHook);
    RH_FN("gamehooks::BlendAnimationHook",    0x100A3B70, &gamehooks::BlendAnimationHook);
    RH_FN("gamehooks::BlendAnimation2Hook",   0x100A3C30, &gamehooks::BlendAnimation2Hook);
    RH_FN("gamehooks::AnimIdHook",            0x100A3CA0, &gamehooks::AnimIdHook);
    RH_FN("gamehooks::Hook4C95C0",            0x100A3D00, &gamehooks::Hook4C95C0);
    RH_FN("gamehooks::KeepSampRasterHook",    0x100A3D20, &gamehooks::KeepSampRasterHook);
    RH_FN("gamehooks::DestroySampRaster",     0x100A3D90, &gamehooks::DestroySampRaster);
    RH_FN("gamehooks::CreateSampRaster",      0x100A3DD0, &gamehooks::CreateSampRaster);
    RH_FN("gamehooks::GetSampRaster",         0x100A3E10, &gamehooks::GetSampRaster);
    RH_FN("gamehooks::StoreEsi1428",          0x100A3E50, &gamehooks::StoreEsi1428);
    RH_FN("gamehooks::EntityRenderHook",      0x100A3E60, &gamehooks::EntityRenderHook);
    RH_FN("gamehooks::CuffedBlockHook",       0x100A3F60, &gamehooks::CuffedBlockHook);
    RH_FN("gamehooks::VehicleLightsHook",     0x100A3FE0, &gamehooks::VehicleLightsHook);
    RH_FN("gamehooks::CameraProcessHook",     0x100A40A0, &gamehooks::CameraProcessHook);
    RH_FN("gamehooks::Hook40C6B0",            0x100A4210, &gamehooks::Hook40C6B0);
    RH_FN("gamehooks::AfterWorldProcessHook", 0x100A4240, &gamehooks::AfterWorldProcessHook);
    RH_FN("gamehooks::PassengerHook",         0x100A4300, &gamehooks::PassengerHook);
    RH_FN("gamehooks::RemoveBuildingHook",    0x100A4360, &gamehooks::RemoveBuildingHook);
    RH_FN("gamehooks::Call533D30Hook",        0x100A43E0, &gamehooks::Call533D30Hook);
}
