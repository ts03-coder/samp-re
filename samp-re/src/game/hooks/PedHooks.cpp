// samp's hooks inside GTA code (samp.dll 0x100A2FA0–0x100A36C1): getting in and out of vehicles (checks and
// messages to the server), ped damage (SendTakeDamage/SendGiveDamage/actor damage, friendly fire), delayed exit,
// short snippets inserted into GTA code (they jmp back). Also the CNetGame pool getters 0x10001160/0x10001170.
// 0x100A3650 is a single ret byte: a hook won't fit there and isn't needed.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../net/CNetGame.h"
#include "../../net/Pools.h"
#include "../../net/CLocalPlayer.h"

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
}
// Addresses of samp variables for the naked stubs (samp::VA, set when the hooks are installed).
void* g_h2_13F0;   // 0x101513F0 damage event
void* g_h2_13F4;   // 0x101513F4 the victim ped
void* g_h2_1384;   // 0x10151384
void* g_h2_1388;   // 0x10151388
void* g_h2_1354;   // 0x10151354 address to continue at
void* g_h2_396C;   // 0x1011396C
void* g_h2_0408;   // 0x10150408
void* g_h2_3AA8;   // 0x10113AA8

// CNetGame: +0x3DE pools.
struct CNetGamePools {
    void* GetPlayerPool() { return F<void*>(F<void*>(this, 0x3DE), 8); }    // 0x10001160
    void* GetVehiclePool() { return F<void*>(F<void*>(this, 0x3DE), 0xC); } // 0x10001170
};

namespace gamehooks {
// 0x100A2FA0: can the player enter vehicle G(0x10150788): it is in the pool, not locked (+0x60), not train 570; the player isn't
// handcuffed or carrying anything; the driver isn't an NPC. If so, removes the parachute and sends EnterVehicle.
int __cdecl CanEnterVehicle() {
    CNetGame* ng = samp::pNetGame();
    if (!ng) return 1;
    G<void*>(0x1015048C) = F<void*>(F<void*>(ng, 0x3DE), 0xC);
    void* pp = F<void*>(F<void*>(ng, 0x3DE), 8);
    void* vp = G<void*>(0x1015048C);
    G<void*>(0x101509D0) = F<void*>(pp, 0x2F3A);   // CLocalPlayer
    uint16_t id = samp::Thiscall<uint16_t>(0x1001E440, vp, G<void*>(0x10150788));   // CVehiclePool::FindIDFromGtaPtr
    G<uint16_t>(0x10150420) = id;
    if (id == 0xFFFF || id >= 2000) return 0;
    if (!F<int>(G<void*>(0x1015048C), 0x3074 + id * 4)) return 0;
    G<void*>(0x101506D4) = F<void*>(G<void*>(0x1015048C), 0x1134 + id * 4);
    uint8_t* v = G<uint8_t*>(0x101506D4);
    if (F<int>(v, 0x60)) return 0;
    if (F<uint16_t>(F<uint8_t*>(v, 0x4C), 0x22) == 0x23A) return 0;
    if (void* lp = G<void*>(0x101509D0)) {
        if (void* ped = F<void*>(lp, 0))
            if (samp::Thiscall<int>(0x100AC660, ped)) return 0;   // CPlayerPed::IsCuffed
        if (void* ped = F<void*>(G<void*>(0x101509D0), 0))
            if (samp::Thiscall<int>(0x100AC5B0, ped)) return 0;   // CPlayerPed::IsCarrying
    }
    uint8_t* drv = F<uint8_t*>(F<uint8_t*>(G<uint8_t*>(0x101506D4), 0x4C), 0x460);
    if (drv) {
        if (F<int>(drv, 0x598)) return 0;
        uint16_t pid = samp::Thiscall<uint16_t>(0x10013570, pp, drv);   // CPlayerPool::FindRemotePlayerIDFromGtaPtr
        if (samp::Thiscall<int>(0x100010B0, pp, pid) && samp::Thiscall<int>(0x1000E130, pp, pid)) return 0;   // GetSlotState, IsNPC
    }
    if (void* ped = F<void*>(G<void*>(0x101509D0), 0))
        if (samp::Thiscall<uint8_t>(0x100AB3C0, ped) == 0x2E)   // GetCurrentWeapon is the parachute
            samp::Thiscall<void>(0x100AB7D0, F<void*>(G<void*>(0x101509D0), 0), 0, 0);   // SetArmedWeapon
    samp::Thiscall<void>(0x100058E0, G<void*>(0x101509D0), G<uint16_t>(0x10150420), 0);   // SendEnterVehicleNotification
    return 1;
}
// Body of 0x100A30F0: a call from 0x570A20/0x570A99 (entering) runs the check; 1 means refuse.
static int __cdecl EnterVehicleCheck(uint32_t ret, uint32_t veh) {
    G<uint32_t>(0x1015137C) = ret;
    G<uint32_t>(0x10150788) = veh;
    if ((G<uint32_t>(0x1015137C) == 0x570A20 || G<uint32_t>(0x1015137C) == 0x570A99) && !samp::Cdecl<int>(0x100A2FA0)) return 1;
    return 0;
}
// 0x100A30F0: start of the enter task (0x6402F0). If refused, the task is deleted and we return to 0x570A9E.
__declspec(naked) void EnterVehicleHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x24]   ; [esp+4] is the vehicle
        push dword ptr [esp + 0x24]   ; [esp] is the return address
        call EnterVehicleCheck
        add esp, 8
        test eax, eax
        jz allow
        popad
        mov ebx, dword ptr [ecx]
        test ebx, ebx
        je nodel
        push 1
        call dword ptr [ebx]
    nodel:
        pop eax
        pop eax
        mov eax, 0x570A9E
        jmp eax
    allow:
        popad
        mov eax, dword ptr [esp + 4]
        push esi
        push 0
        mov ebx, 0x6402F7
        jmp ebx
    }
}
// Body of 0x100A3150: the local player leaves their vehicle (called from 0x5704A1/0x5703FC), so tell the server.
// For vehicles with Unk_100B6BD0 set, the player is placed next to it (+1.5 on X/Y) and the first argument of 0x63B8C0 becomes 1.
static void __cdecl ExitVehicleBody(uint32_t ecx, uint32_t ret, uint32_t veh) {
    G<uint32_t>(0x10150408) = ecx;
    G<uint32_t>(0x1015137C) = ret;
    G<uint32_t>(0x10150788) = veh;
    G<int>(0x10113AA8) = -1;
    if (G<int>(0x10151360)) {
        G<int>(0x10151360) = 0;
        return;
    }
    if (G<uint32_t>(0x1015137C) != 0x5704A1 && G<uint32_t>(0x1015137C) != 0x5703FC) return;
    if (!samp::pNetGame()) return;
    if (F<uint32_t>(samp::Cdecl<uint8_t*>(0x100B33D0), 0x58C) != G<uint32_t>(0x10150788)) return;   // FindPlayerPedGta
    G<void*>(0x1015048C) = samp::Thiscall<void*>(0x10001170, samp::pNetGame());   // CNetGame::GetVehiclePool
    G<uint16_t>(0x10150420) = samp::Thiscall<uint16_t>(0x1001E440, G<void*>(0x1015048C), F<void*>(samp::Cdecl<uint8_t*>(0x100B33D0), 0x58C));
    if (G<uint16_t>(0x10150420) == 0xFFFF) return;
    G<void*>(0x10150720) = samp::Thiscall<void*>(0x10001110, G<void*>(0x1015048C), G<uint16_t>(0x10150420));   // CVehiclePool::GetAt
    G<void*>(0x101509D0) = samp::Thiscall<void*>(0x10001A30, samp::Thiscall<void*>(0x10001160, samp::pNetGame()));   // GetLocalPlayer
    if (!G<void*>(0x10150720) || !G<void*>(0x101509D0)) return;
    if (samp::Thiscall<int>(0x100B6BD0, G<void*>(0x10150720))) {   // CVehicle::Unk_100B6BD0
        G<int>(0x10113AA8) = 1;
        samp::Thiscall<void>(0x1009E400, G<void*>(0x10150720), &G<uint8_t>(0x101509E8));   // CEntity::GetMatrix
        float z = G<float>(0x10150A20);
        float y = G<float>(0x10150A1C) + G<float>(0x100EA5DC);
        float x = G<float>(0x10150A18) + G<float>(0x100EA5DC);
        void* ped = samp::Thiscall<void*>(0x10002D50, G<void*>(0x101509D0));   // CLocalPlayer::GetPlayerPed
        samp::Thiscall<void>(0x100ABCE0, ped, x, y, z);
    } else {
        samp::Thiscall<void>(0x10005A00, G<void*>(0x101509D0), G<uint16_t>(0x10150420));   // SendExitVehicleNotification
    }
}
// 0x100A3150: replaces the prologue of 0x63B8C0 (push −1 / push 0x841618), taking the first word from 0x10113AA8.
__declspec(naked) void ExitVehicleHook() {
    __asm {
        mov ebp, esp
        push dword ptr [ebp + 4]
        push dword ptr [ebp]
        push ecx
        call ExitVehicleBody
        add esp, 12
        mov eax, g_h2_3AA8
        push dword ptr [eax]
        push 0x841618
        mov ecx, g_h2_0408
        mov ecx, dword ptr [ecx]
        mov edx, 0x63B8C0
        add edx, 7
        jmp edx
    }
}
// 0x100A32F0: returns 0 if 0x10151388 == 0, otherwise continues at 0x421446.
__declspec(naked) void Hook421440() {
    __asm {
        pushad
        mov eax, g_h2_1388
        cmp dword ptr [eax], 0
        jne cont
        popad
        xor eax, eax
        ret
    cont:
        popad
        mov eax, 0x421446
        jmp eax
    }
}
// 0x100A3310: player color by number (remembered in 0x10151380).
int __cdecl PlayerColorHook(int player) {
    G<int>(0x10151380) = player;
    return samp::Stdcall<int>(0x100A6AF0, G<int>(0x10151380));   // game::GetPlayerColor
}
// 0x100A3330: saves eax in 0x10151384, sets GTA's byte 0x96918C = 1, continues at 0x438581 with the flags of cmp eax, 0.
__declspec(naked) void Hook438580() {
    __asm {
        push ecx
        mov ecx, g_h2_1384
        mov dword ptr [ecx], eax
        pop ecx
        mov byte ptr ds:[0x96918C], 1
        mov edx, 0x438581
        cmp eax, 0
        jmp edx
    }
}
// 0x100A3350: loads the float 0x1011396C and continues at the address from 0x10151354.
__declspec(naked) void HookLoadFloat396C() {
    __asm {
        mov edx, g_h2_396C
        fld dword ptr [edx]
        push esi
        mov esi, dword ptr [esp + 8]
        mov edx, g_h2_1354
        mov edx, dword ptr [edx]
        jmp edx
    }
}
// 0x100A3370: exit: disconnects (game::QuitGame), waits up to 2 s, then ExitProcess.
void __cdecl QuitAfterDelay() {
    G<DWORD>(0x10150474) = GetTickCount() + 2000;
    samp::Cdecl<void>(0x100C4700);   // game::QuitGame
    while (GetTickCount() < G<DWORD>(0x10150474)) Sleep(100);
    ExitProcess(0);
}
// 0x100A3450: actor id by GTA ped (−1 if there is none).
uint16_t __cdecl ActorIdFromGtaPed(void* ped) {
    if (!ped) return 0xFFFF;
    return samp::Thiscall<uint16_t>(0x100018A0, F<void*>(F<void*>(samp::pNetGame(), 0x3DE), 4), ped);   // CActorPool::FindIDFromGtaPtr
}
// 0x100A3480: damage to a ped (ev: +0 who, +4 damage, +8 body part, +0xC weapon). 1 means samp handled it and GTA should skip it.
// Damage to the local player: SendTakeDamage (from a player or their vehicle, friendly fire). Damage by the local player:
// SendGiveDamage to a player, or actor damage.
int __stdcall OnPedDamage(uint32_t* ev, uint8_t* victim) {
    uint8_t* local = samp::Cdecl<uint8_t*>(0x100B33D0);
    CNetGame* ng = samp::pNetGame();
    if (!ng) return 0;
    uint8_t* src = reinterpret_cast<uint8_t*>(ev[0]);
    if (src != local && victim && F<uint32_t>(victim, 0) == 0x86C0A8) return 1;
    bool localVictim = victim == local;
    if (!localVictim && src != local) return 0;
    void* pp = F<void*>(F<void*>(ng, 0x3DE), 8);
    uint16_t id;
    if (localVictim) {
        if (uint8_t* e = F<uint8_t*>(F<void*>(pp, 0x2F3A), 0x2DA)) {
            if (F<uint8_t*>(e, 0x40) == src) return 1;
            if (ev[3] == 0x36) return 1;
        }
        id = samp::Cdecl<uint16_t>(0x100A33B0, src);   // game::FindPlayerIdByGtaEntity
        samp::Thiscall<void>(0x10006670, F<void*>(pp, 0x2F3A), id, ev[1], ev[3], ev[2]);   // SendTakeDamage
    } else {
        id = samp::Cdecl<uint16_t>(0x100A33B0, victim);
        if (id != 0xFFFF) {
            samp::Thiscall<void>(0x10006780, F<void*>(pp, 0x2F3A), id, ev[1], ev[3], ev[2]);   // SendGiveDamage
            if (F<int>(samp::Thiscall<void*>(0x100010F0, pp, id), 0x10C)) return 1;   // CPlayerPool::GetAt
        } else {
            uint16_t aid = samp::Cdecl<uint16_t>(0x100A3450, victim);
            if (aid != 0xFFFF) {
                samp::Thiscall<void>(0x10006890, F<void*>(pp, 0x2F3A), aid, ev[1], ev[3], ev[2]);   // SendGiveActorDamage
                return 1;
            }
        }
    }
    // Friendly fire is off on the server (+0x22), so damage from a teammate is dropped.
    uint8_t* settings = F<uint8_t*>(samp::pNetGame(), 0x3D5);
    if (F<uint8_t>(settings, 0x22)) {
        uint8_t team = F<uint8_t>(F<void*>(pp, 0x2F3A), 0x10C);
        if (team != 0xFF && id != 0xFFFF &&
            F<uint8_t>(samp::Thiscall<void*>(0x100010F0, F<void*>(F<void*>(samp::pNetGame(), 0x3DE), 8), id), 0x109) == team)
            return 1;
    }
    return 0;
}
// 0x100A3600: start of GTA's damage handling (0x4B5AC0, its first instruction mov eax, fs:[0] was moved here).
__declspec(naked) void PedDamageHook() {
    __asm {
        mov eax, dword ptr fs:[0]
        test ecx, ecx
        je cont
        push eax
        mov eax, g_h2_13F0
        mov dword ptr [eax], ecx
        pop eax
        mov ebx, dword ptr [esp + 4]
        test ebx, ebx
        je cont
        push eax
        mov eax, g_h2_13F4
        mov dword ptr [eax], ebx
        pop eax
        pushad
        push ebx
        push ecx
        call OnPedDamage   ; 0x100A3480
        test eax, eax
        je keep
        popad
        ret 0xC
    keep:
        popad
    cont:
        mov edx, 0x4B5AC6
        jmp edx
    }
}
// Body of 0x100A3660: if the ped is the local player, set GTA flags 0xC8A7C0/0xC8A7C1.
static void __cdecl Hook73C260Body(uint32_t ped) {
    G<uint32_t>(0x10151368) = ped;
    if (G<uint32_t>(0x10151368) == reinterpret_cast<uint32_t>(samp::Cdecl<uint8_t*>(0x100B33D0))) {
        Abs<uint8_t>(0xC8A7C0) = 1;
        Abs<uint8_t>(0xC8A7C1) = 1;
    }
}
// 0x100A3660: runs before 0x73C260 (ebx = second argument; it gets clobbered, same as in the original).
__declspec(naked) void Hook73C260() {
    __asm {
        mov ebx, dword ptr [esp + 8]
        pushad
        push ebx
        call Hook73C260Body
        add esp, 4
        popad
        mov ebx, 0x73C260
        jmp ebx
    }
}
// 0x100A3690: sets the float at ped+0x5A4 to 1.0, keeping its sign (esi is the caller's ped).
__declspec(naked) void SetUnitSign5A4() {
    __asm {
        mov eax, dword ptr [esi + 0x5A4]
        and eax, 0x80000000
        or eax, 0x3F800000
        mov dword ptr [esi + 0x5A4], eax
        ret
    }
}
// 0x100A36B0: returns if the argument is zero, otherwise continues at 0x4D41C5 (edi is saved on the stack).
__declspec(naked) void Hook4D41C0() {
    __asm {
        push edi
        mov edi, dword ptr [esp + 8]
        test edi, edi
        je skip
        mov eax, 0x4D41C5
        jmp eax
    skip:
        pop edi
        ret
    }
}
} // namespace gamehooks

void InjectGtaPedHooks() {
    g_h2_13F0 = reinterpret_cast<void*>(samp::VA(0x101513F0));
    g_h2_13F4 = reinterpret_cast<void*>(samp::VA(0x101513F4));
    g_h2_1384 = reinterpret_cast<void*>(samp::VA(0x10151384));
    g_h2_1388 = reinterpret_cast<void*>(samp::VA(0x10151388));
    g_h2_1354 = reinterpret_cast<void*>(samp::VA(0x10151354));
    g_h2_396C = reinterpret_cast<void*>(samp::VA(0x1011396C));
    g_h2_0408 = reinterpret_cast<void*>(samp::VA(0x10150408));
    g_h2_3AA8 = reinterpret_cast<void*>(samp::VA(0x10113AA8));
    RH_METHOD("CNetGame::GetPlayerPool",     0x10001160, &CNetGamePools::GetPlayerPool);
    RH_METHOD("CNetGame::GetVehiclePool",    0x10001170, &CNetGamePools::GetVehiclePool);
    RH_FN("gamehooks::CanEnterVehicle",      0x100A2FA0, &gamehooks::CanEnterVehicle);
    RH_FN("gamehooks::EnterVehicleHook",     0x100A30F0, &gamehooks::EnterVehicleHook);
    RH_FN("gamehooks::ExitVehicleHook",      0x100A3150, &gamehooks::ExitVehicleHook);
    RH_FN("gamehooks::Hook421440",           0x100A32F0, &gamehooks::Hook421440);
    RH_FN("gamehooks::PlayerColorHook",      0x100A3310, &gamehooks::PlayerColorHook);
    RH_FN("gamehooks::Hook438580",           0x100A3330, &gamehooks::Hook438580);
    RH_FN("gamehooks::HookLoadFloat396C",    0x100A3350, &gamehooks::HookLoadFloat396C);
    RH_FN("gamehooks::QuitAfterDelay",       0x100A3370, &gamehooks::QuitAfterDelay);
    RH_FN("gamehooks::ActorIdFromGtaPed",    0x100A3450, &gamehooks::ActorIdFromGtaPed);
    RH_FN("gamehooks::OnPedDamage",          0x100A3480, &gamehooks::OnPedDamage);
    RH_FN("gamehooks::PedDamageHook",        0x100A3600, &gamehooks::PedDamageHook);
    RH_FN("gamehooks::Hook73C260",           0x100A3660, &gamehooks::Hook73C260);
    RH_FN("gamehooks::SetUnitSign5A4",       0x100A3690, &gamehooks::SetUnitSign5A4);
    RH_FN("gamehooks::Hook4D41C0",           0x100A36B0, &gamehooks::Hook4D41C0);
}
