// samp's hooks inside GTA code (samp.dll 0x100A4EF0–0x100A5779):
// bullet tracing (CWorld::ProcessLineOfSight and CWeapon::Fire), visibility checks for
// objects/vehicles, turning off vehicle collisions in network play, the siren (UsesSiren)
// and weather updates. 0x100A51E0 is game::ScaledGtaCall in GameMisc.cpp, so it isn't here.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../net/CNetGame.h"
#include "../../net/Pools.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
// gta_sa.exe variables (samp::VA leaves them alone, but this makes it clear they belong to GTA).
template <typename T> inline T& A(uintptr_t a) { return *reinterpret_cast<T*>(a); }
inline uint8_t* LocalGtaPed() { return samp::Cdecl<uint8_t*>(0x100B33D0); }   // game::FindPlayerPedGta
// CNetGame flag +0x232 (the original reads it as a byte).
inline bool NetFlag232() { return samp::pNetGame() && F<uint8_t>(samp::pNetGame(), 0x232); }
} // namespace

namespace gamehooks {
// 0x100A4EF0: replaces CWorld::ProcessLineOfSight (0x56BA00) in three places of CWeapon::Fire
// (0x740721, 0x740B69, 0x736247). If lag compensation (0x10118970) isn't 2, the shooter
// (0x1015151C) isn't local, and BULLET_HIT_INFO (0x10151520) has a hit entity
// (vtable other than 0x863C40) with a matrix, the end of the segment moves beyond the target: target = (C - origin) + C,
// where C is the hit point in the world (ProjectPoint if mode is 0, otherwise matrix.pos + vecOffset).
// After the original call, hits on the local player or their vehicle are cancelled, and
// gamehooks::BulletHitHook (0x100A4D00) runs for a local shooter. Returns the original's full eax.
static uint32_t __cdecl ProcessLineOfSightHook(float* origin, float* target, uint32_t* colPoint, void** outEntity,
        int buildings, int vehicles, int peds, int objects, int dummies, int seeThrough, int camera, int shootThrough) {
    if (G<int>(0x10118970) != 2 && G<CPlayerPed*>(0x1015151C)
            && G<CPlayerPed*>(0x1015151C) != samp::pGame()->FindPlayerPed()) {
        uint8_t* bi = G<uint8_t*>(0x10151520);
        if (bi && F<uint8_t*>(bi, 0x28) && F<uint32_t>(F<uint8_t*>(bi, 0x28), 0) != 0x863C40
                && F<float*>(F<uint8_t*>(bi, 0x28), 0x14)) {
            float* c = &G<float>(0x10150A34);
            if (G<int>(0x10118970) == 0) {
                samp::Cdecl<void>(0x100B4480, c, F<float*>(F<uint8_t*>(bi, 0x28), 0x14), bi + 0x1C);   // game::ProjectPoint
            } else {
                // The original rereads bi->hitEntity->matrix for every component.
                for (int i = 0; i < 3; ++i)
                    c[i] = F<float*>(F<uint8_t*>(bi, 0x28), 0x14)[12 + i] + F<float>(bi, 0x1C + 4 * i);
            }
            for (int i = 0; i < 3; ++i) target[i] = (c[i] - origin[i]) + c[i];
        }
    }
    G<uint32_t>(0x10151500) = samp::Cdecl<uint32_t>(0x100B3280, origin, target, colPoint, outEntity, buildings,
            vehicles, peds, objects, dummies, seeThrough, camera, shootThrough);   // game::ProcessLineOfSight
    if (G<int>(0x10118970) != 2) {
        if (!G<CPlayerPed*>(0x1015151C)) return G<uint32_t>(0x10151500);
        if (G<CPlayerPed*>(0x1015151C) != samp::pGame()->FindPlayerPed()) {
            uint8_t* bi = G<uint8_t*>(0x10151520);
            if (bi && !F<uint8_t*>(bi, 0x28)) {
                // A hit on the local player or their vehicle (ped flag 0x100 = in a vehicle) is cancelled.
                bool cancel = *outEntity == LocalGtaPed();
                if (!cancel && (F<uint32_t>(LocalGtaPed(), 0x46C) & 0x100))
                    cancel = *outEntity == F<void*>(LocalGtaPed(), 0x58C);
                if (cancel) {
                    *outEntity = nullptr;
                    colPoint[0] = colPoint[1] = colPoint[2] = 0;
                    return 0;
                }
            }
        }
    }
    if (G<CPlayerPed*>(0x1015151C) && G<CPlayerPed*>(0x1015151C) == samp::pGame()->FindPlayerPed())
        samp::Stdcall<void>(0x100A4D00, origin, target, colPoint, outEntity);   // gamehooks::BulletHitHook
    return G<uint32_t>(0x10151500);
}

// Common part of 0x100A50D0/0x100A5190: CPlayerPed::Unk_100AF1E0 for the local player
// (the original calls FindPlayerPed twice).
static void UpdateLocalPedAfterShot() {
    if (CGame* game = samp::pGame())
        if (game->FindPlayerPed()) game->FindPlayerPed()->Unk_100AF1E0();   // 0x100AF1E0
}
// 0x100A50D0: replaces CWeapon::FireInstantHit (0x73FB10) at 0x742495/0x7424EC/0x742548.
// Stores the 8 arguments in 0x10151524..0x10151540; for the local player (arg1 == FindPlayerPedGta)
// runs CPlayerPool::Unk_100138C0, CPlayerPed::Unk_100AF1E0 and CPlayerPool::Unk_10013930.
// The GTA original isn't called; eax = arg8 (1 in all three calls, meaning "the shot was fired").
static uint32_t __cdecl FireInstantHitBody(uint32_t firingEntity, uint32_t origin, uint32_t muzzle, uint32_t targetEntity,
        uint32_t target, uint32_t damageOrigin, uint32_t a7, uint32_t a8) {
    G<uint32_t>(0x10151524) = firingEntity;
    G<uint32_t>(0x10151528) = origin;
    G<uint32_t>(0x1015152C) = muzzle;
    G<uint32_t>(0x10151530) = targetEntity;
    G<uint32_t>(0x10151534) = target;
    G<uint32_t>(0x10151538) = damageOrigin;
    G<uint32_t>(0x1015153C) = a7;
    G<uint32_t>(0x10151540) = a8;
    if (G<uint32_t>(0x10151524) != reinterpret_cast<uint32_t>(LocalGtaPed())) return a8;
    if (CNetGame* ng = samp::pNetGame())
        if (CPlayerPool* pool = ng->m_pPools->m_pPlayer) pool->Unk_100138C0();   // 0x100138C0
    UpdateLocalPedAfterShot();
    if (CNetGame* ng = samp::pNetGame())
        if (CPlayerPool* pool = ng->m_pPools->m_pPlayer) pool->Unk_10013930();   // 0x10013930
    return a8;
}
__declspec(naked) int FireInstantHitHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x40]   // 8 arguments: [esp+0x24..0x40] after pushad, moving by 4 with every push
        push dword ptr [esp + 0x40]
        push dword ptr [esp + 0x40]
        push dword ptr [esp + 0x40]
        push dword ptr [esp + 0x40]
        push dword ptr [esp + 0x40]
        push dword ptr [esp + 0x40]
        push dword ptr [esp + 0x40]
        call FireInstantHitBody
        add esp, 0x20
        mov dword ptr [esp + 0x1C], eax
        popad
        ret 0x20
    }
}
// 0x100A5190: replaces 0x73AAC0 (sniper shot, 0x7424CB): CPlayerPed::Unk_100AF1E0 for the
// local player. The GTA original isn't called; eax = arg1.
static uint32_t __cdecl FireSniperBody(uint32_t a1) {
    G<uint32_t>(0x10151524) = a1;
    if (G<uint32_t>(0x10151524) == reinterpret_cast<uint32_t>(LocalGtaPed())) UpdateLocalPedAfterShot();
    return a1;
}
__declspec(naked) int FireSniperHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x24]
        call FireSniperBody
        add esp, 4
        mov dword ptr [esp + 0x1C], eax
        popad
        ret 0xC
    }
}
// 0x100A5240: replaces the call to 0x41AC40 inside 0x41B02E (line of sight check).
// Copies 5 dwords of both arguments to 0x10150978/0x10150424 and calls the original. Then, only if the target
// is outside [-3000, 3000] on x or y, asks the object pools (ours and 0x1014FCFC) and the vehicle pool
// (unless flag +0x232 is set) and returns 1 if something is in the way. The pools aren't checked for null.
static uint8_t __cdecl ObjectLineOfSightHook(float* origin, float* target) {
    std::memcpy(&G<uint8_t>(0x10150978), origin, 0x14);
    std::memcpy(&G<uint8_t>(0x10150424), target, 0x14);
    G<uint8_t>(0x10151544) = 0;
    G<uint8_t>(0x10151544) = samp::Cdecl<uint8_t>(0x41AC40, origin, target);
    if (!(target[0] > 3000.0f || target[0] < -3000.0f || target[1] > 3000.0f || target[1] < -3000.0f))
        return G<uint8_t>(0x10151544);
    VECTOR* from = &G<VECTOR>(0x10150978);
    VECTOR* to = &G<VECTOR>(0x10150424);
    if (samp::pNetGame() && !G<uint8_t>(0x10151544)
            && samp::pNetGame()->m_pPools->m_pObject->IsLineBlocked(from, to))   // CObjectPool::IsLineBlocked 0x10012A90
        G<uint8_t>(0x10151544) = 1;
    if (G<CObjectPool*>(0x1014FCFC) && !G<uint8_t>(0x10151544)
            && G<CObjectPool*>(0x1014FCFC)->IsLineBlocked(from, to))
        G<uint8_t>(0x10151544) = 1;
    if (samp::pNetGame() && !F<uint8_t>(samp::pNetGame(), 0x232) && !G<uint8_t>(0x10151544)
            && samp::pNetGame()->m_pPools->m_pVehicle->IsLineBlocked(from, to))   // CVehiclePool::IsLineBlocked 0x1001E6D0
        G<uint8_t>(0x10151544) = 1;
    return G<uint8_t>(0x10151544);
}
// 0x100A53B0: replaces the call to 0x41A990 at 0x41AF80: with CNetGame flag +0x232 the physics
// is skipped (eax = 0), otherwise the original runs with its registers untouched.
static int __cdecl SkipPhysicalProcessingBody() { return NetFlag232(); }
__declspec(naked) int SkipPhysicalProcessingHook() {
    __asm {
        pushad
        call SkipPhysicalProcessingBody
        test eax, eax
        popad
        jz orig
        xor eax, eax
        ret
    orig:
        mov eax, 0x41A990
        jmp eax
    }
}
// 0x100A53E0: replaces the call to CWorld::CameraToIgnoreThisObject (0x563F40) at 0x41AB78:
// an entity with zero at +0xFC goes to the original, all others (and null) return 1.
__declspec(naked) int CameraIgnoreEntityHook() {
    __asm {
        mov eax, dword ptr [esp + 4]
        test eax, eax
        je ret1
        mov ecx, dword ptr [eax + 0xFC]
        cmp ecx, 0
        jne ret1
        mov edx, 0x563F40
        jmp edx
    ret1:
        mov eax, 1
        ret
    }
}
// 0x100A5400/0x100A54A0/0x100A5540/0x100A55E0: slot 22 (ProcessEntityCollision, thiscall, 2 args) of the
// vehicle vtables (0x871178/0x8716D8/0x8719A0/0x871B40/0x8713B8/0x871580/0x871830/0x8721F8).
// They store ecx/return address/arg1 in 0x10151548/0x10151550/0x1015154C. With flag +0x232 set, if
// arg1 is a vehicle (model 400..611) and both have +0x460 filled in, the collision is skipped (0).
static int __cdecl BlockVehicleCollisionBody(uint32_t self, uint32_t retAddr, uint32_t other) {
    G<uint32_t>(0x10151548) = self;
    G<uint32_t>(0x10151550) = retAddr;
    G<uint32_t>(0x1015154C) = other;
    if (!NetFlag232() || !G<uint8_t*>(0x10151548) || !G<uint8_t*>(0x1015154C)) return 0;
    uint16_t model = F<uint16_t>(G<uint8_t*>(0x1015154C), 0x22);
    if (model < 400 || model > 611) return 0;
    return F<uint32_t>(G<uint8_t*>(0x10151548), 0x460) && F<uint32_t>(G<uint8_t*>(0x1015154C), 0x460);
}
// Stub: pushad -> Body(ecx [esp+0x18], ret [esp+0x20], arg1 [esp+0x24]); every push moves these by 4.
__declspec(naked) int BlockVehicleCollisionA() {
    __asm {
        pushad
        push dword ptr [esp + 0x24]
        push dword ptr [esp + 0x24]
        push dword ptr [esp + 0x20]
        call BlockVehicleCollisionBody
        add esp, 0xC
        test eax, eax
        popad
        jz pass
        xor eax, eax
        ret 8
    pass:
        mov edx, 0x6ACE70
        jmp edx
    }
}
__declspec(naked) int BlockVehicleCollisionB() {
    __asm {
        pushad
        push dword ptr [esp + 0x24]
        push dword ptr [esp + 0x24]
        push dword ptr [esp + 0x20]
        call BlockVehicleCollisionBody
        add esp, 0xC
        test eax, eax
        popad
        jz pass
        xor eax, eax
        ret 8
    pass:
        mov edx, 0x6BDEA0
        jmp edx
    }
}
__declspec(naked) int BlockVehicleCollisionC() {
    __asm {
        pushad
        push dword ptr [esp + 0x24]
        push dword ptr [esp + 0x24]
        push dword ptr [esp + 0x20]
        call BlockVehicleCollisionBody
        add esp, 0xC
        test eax, eax
        popad
        jz pass
        xor eax, eax
        ret 8
    pass:
        mov edx, 0x6C8AE0
        jmp edx
    }
}
__declspec(naked) int BlockVehicleCollisionD() {
    __asm {
        pushad
        push dword ptr [esp + 0x24]
        push dword ptr [esp + 0x24]
        push dword ptr [esp + 0x20]
        call BlockVehicleCollisionBody
        add esp, 0xC
        test eax, eax
        popad
        jz pass
        xor eax, eax
        ret 8
    pass:
        mov edx, 0x546D00
        jmp edx
    }
}
// 0x100A5680: replaces CVehicle::UsesSiren (0x6D8470) at 0x6E0954/0x6B2BCB/0x4F77DA.
// Flag 0x1015155C (a vehicle was just created with a siren, set in CVehicleCreate.cpp) is consumed and
// the answer is 1. Otherwise asks the original, and if that says false, a vehicle from samp's pool
// (FindIDFromGtaPtr -> 0x10113B14, GetAt -> HasField8B) may still count as having a siren.
static uint8_t __cdecl UsesSirenBody(uint32_t vehicle) {
    if (G<int>(0x1015155C)) {
        G<int>(0x1015155C) = 0;
        return 1;
    }
    G<uint32_t>(0x10151554) = vehicle;
    G<uint8_t>(0x10151558) = samp::Thiscall<uint8_t>(0x6D8470, reinterpret_cast<void*>(vehicle));
    if (!G<uint8_t>(0x10151558) && samp::pNetGame()) {
        if (CVehiclePool* pool = samp::pNetGame()->m_pPools->m_pVehicle) {
            G<uint16_t>(0x10113B14) = pool->FindIDFromGtaPtr(reinterpret_cast<void*>(G<uint32_t>(0x10151554)));   // 0x1001E440
            if (G<uint16_t>(0x10113B14) != 0xFFFF
                    && samp::pNetGame()->m_pPools->m_pVehicle->GetAt(G<uint16_t>(0x10113B14))->HasField8B())   // 0x10001110, 0x100B7A90
                G<uint8_t>(0x10151558) = 1;
        }
    }
    return G<uint8_t>(0x10151558);
}
__declspec(naked) int UsesSirenHook() {
    __asm {
        pushad
        push ecx
        call UsesSirenBody
        add esp, 4
        mov dword ptr [esp + 0x1C], eax
        popad
        ret
    }
}
// 0x100A5710: wrapper for CWeather::Update (0x72B850); samp never calls it.
static void __cdecl WeatherUpdateHook() {
    samp::Cdecl<void>(0x72B850);
}
// 0x100A5720: slot 0 of the weather object 0xC81360 (vtable 0x872A74, original 0x505A00, stdcall, 2 args).
// Saves the arguments and CGame::currArea (0xB72914). If g_pGame->[+0]->[+4] is set (sound/radio is on),
// sets currArea = 1 (outside) for the call and then restores it.
static uint32_t __stdcall WeatherAreaHook(uint32_t a1, uint32_t a2) {
    G<uint32_t>(0x10151564) = a1;
    G<uint32_t>(0x10151568) = a2;
    G<int>(0x10151560) = A<int>(0xB72914);   // CGame::currArea
    if (uint8_t* game = G<uint8_t*>(0x1026E8F4))
        if (F<uint8_t>(F<uint8_t*>(game, 0), 4)) A<int>(0xB72914) = 1;
    uint32_t result = samp::Stdcall<uint32_t>(0x505A00, G<uint32_t>(0x10151564), G<uint32_t>(0x10151568));
    A<int>(0xB72914) = G<int>(0x10151560);
    return result;
}
} // namespace gamehooks

void InjectGtaLineOfSightHooks() {
    RH_FN("gamehooks::ProcessLineOfSightHook",     0x100A4EF0, &gamehooks::ProcessLineOfSightHook);
    RH_FN("gamehooks::FireInstantHitHook",         0x100A50D0, &gamehooks::FireInstantHitHook);
    RH_FN("gamehooks::FireSniperHook",             0x100A5190, &gamehooks::FireSniperHook);
    RH_FN("gamehooks::ObjectLineOfSightHook",      0x100A5240, &gamehooks::ObjectLineOfSightHook);
    RH_FN("gamehooks::SkipPhysicalProcessingHook", 0x100A53B0, &gamehooks::SkipPhysicalProcessingHook);
    RH_FN("gamehooks::CameraIgnoreEntityHook",     0x100A53E0, &gamehooks::CameraIgnoreEntityHook);
    RH_FN("gamehooks::BlockVehicleCollisionA",     0x100A5400, &gamehooks::BlockVehicleCollisionA);
    RH_FN("gamehooks::BlockVehicleCollisionB",     0x100A54A0, &gamehooks::BlockVehicleCollisionB);
    RH_FN("gamehooks::BlockVehicleCollisionC",     0x100A5540, &gamehooks::BlockVehicleCollisionC);
    RH_FN("gamehooks::BlockVehicleCollisionD",     0x100A55E0, &gamehooks::BlockVehicleCollisionD);
    RH_FN("gamehooks::UsesSirenHook",              0x100A5680, &gamehooks::UsesSirenHook);
    RH_FN("gamehooks::WeatherUpdateHook",          0x100A5710, &gamehooks::WeatherUpdateHook);
    RH_FN("gamehooks::WeatherAreaHook",            0x100A5720, &gamehooks::WeatherAreaHook);
}
