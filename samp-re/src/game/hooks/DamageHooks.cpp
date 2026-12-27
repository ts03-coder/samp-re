// samp's hooks inside GTA code (samp.dll 0x100A4A00–0x100A4EE2; 0x100A4B30 is in another file):
// draw distance of samp objects, friendly fire on vehicles, ped context for GTA, bullet hits
// (CPlayerPed::ProcessBulletData), debug output for the aim. Also CNetGame::GetObjectPool 0x10002DF0.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../gui/CChat.h"
#include "../../net/CNetGame.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
}

struct CNetGameObjects {
    void* GetObjectPool() { return F<void*>(F<void*>(this, 0x3DE), 0x14); }   // 0x10002DF0
};

namespace gamehooks {
// Body of 0x100A4A00: a samp object (vtable 0x866F60, flag 0x80000000) isn't drawn past its own distance (+0x54 > 300)
// or if flag +0x118B is set; for pool 0x1014FCFC the same, but without checking +0x1199.
static int __cdecl SkipObjectBody(uint8_t* e) {
    G<uint8_t*>(0x101514D0) = e;
    auto isObj = [](uint8_t* p) { return p && F<uint32_t>(p, 0) == 0x866F60 && (F<uint32_t>(p, 0x1C) & 0x80000000); };
    if (samp::pNetGame() && isObj(G<uint8_t*>(0x101514D0))) {
        void* pool = samp::Thiscall<void*>(0x10002DF0, samp::pNetGame());   // CNetGame::GetObjectPool
        uint8_t* obj = samp::Thiscall<uint8_t*>(0x10012680, pool, G<uint8_t*>(0x101514D0));   // GetObjectFromGtaPtr
        G<uint8_t*>(0x10151430) = obj;
        if (obj) {
            if (F<int>(obj, 0x118B)) return 1;
            if (F<float>(obj, 0x54) > G<float>(0x100E6170)) return 1;
            if (F<uint8_t>(obj, 0x1199)) return 1;
        }
    }
    if (G<void*>(0x1014FCFC) && isObj(G<uint8_t*>(0x101514D0))) {
        uint8_t* obj = samp::Thiscall<uint8_t*>(0x10012680, G<void*>(0x1014FCFC), G<uint8_t*>(0x101514D0));
        G<uint8_t*>(0x10151430) = obj;
        if (obj) {
            if (F<int>(obj, 0x118B)) return 1;
            if (F<float>(obj, 0x54) > G<float>(0x100E6170)) return 1;
        }
    }
    return 0;
}
// 0x100A4A00: start of 0x5534B0 (push esi was moved here; esi = entity = 0x101514D0).
__declspec(naked) void SkipObjectHook() {
    __asm {
        push esi
        mov esi, dword ptr [esp + 8]
        pushad
        push esi
        call SkipObjectBody
        add esp, 4
        test eax, eax
        popad
        jz draw
        pop esi
        ret
    draw:
        movsx eax, word ptr [esi + 0x22]
        mov edx, 0x5534B9
        jmp edx
    }
}
// Body of 0x100A4C20: 1: ignore a teammate's shot at the vehicle, 2/3: continue (US/EU).
static int __cdecl VehicleDamageBody(uint32_t ecx, uint32_t ret, uint32_t a1, uint32_t a2) {
    G<uint32_t>(0x101514E4) = ecx;
    G<uint32_t>(0x101514F0) = ret;
    G<uint32_t>(0x101514E0) = a1;
    G<uint32_t>(0x101514E8) = a2;
    G<int>(0x101514EC) = samp::Cdecl<int>(0x100A4B30, G<uint32_t>(0x101514E4), G<uint32_t>(0x101514E0), G<uint32_t>(0x101514E8));   // game::IsTeammateShootingMyVehicle
    if (G<int>(0x101514EC)) return 1;
    return G<int>(0x1026E870) == 1 ? 2 : 3;
}
// 0x100A4C20: start of CVehicle::InflictDamage (0x404CD0/0x404CE0).
__declspec(naked) void VehicleDamageHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x28]
        push dword ptr [esp + 0x28]
        push dword ptr [esp + 0x28]
        push ecx
        call VehicleDamageBody
        add esp, 0x10
        mov dword ptr [esp + 0x1C], eax
        popad
        cmp eax, 1
        jne go
        xor eax, eax
        ret 0x18
    go:
        cmp eax, 2
        jne eu
        push -1
        mov eax, 0x404CDC
        jmp eax
    eu:
        push -1
        mov eax, 0x404CE3
        jmp eax
    }
}
static int __cdecl LocalInContextBody(uint32_t ecx, uint32_t ped) {
    G<uint32_t>(0x101514F4) = ecx;
    G<uint32_t>(0x101514F8) = ped;
    if (!samp::pNetGame()) return 0;
    if (G<uint32_t>(0x101514F8) != reinterpret_cast<uint32_t>(samp::Cdecl<void*>(0x100B33D0))) return 0;   // FindPlayerPedGta
    return *G<uint8_t*>(0x10113960) != 0;   // a remote player is being processed
}
// 0x100A4C90: start of 0x4B35A0: returns 1 for the local ped while in a remote player's context.
__declspec(naked) void LocalInContextHook() {
    __asm {
        mov eax, dword ptr [esp + 4]
        pushad
        push eax
        push ecx
        call LocalInContextBody
        add esp, 8
        test eax, eax
        popad
        jz orig
        mov eax, 1
        ret 4
    orig:
        sub esp, 0xC
        push esi
        mov esi, ecx
        mov eax, 0x4B35A6
        jmp eax
    }
}
// 0x100A4CE0: jumps to 0x6FF350 if the argument is non-zero.
__declspec(naked) void Hook6FF350() {
    __asm {
        mov eax, dword ptr [esp + 4]
        test eax, eax
        je skip
        mov eax, 0x6FF350
        jmp eax
    skip:
        ret
    }
}
// 0x100A4CF0
int __cdecl Return2() { return 2; }
// 0x100A4D00: a bullet hit (from, —, to, &entity): data for CPlayerPed::ProcessBulletData (0x10150448):
// +4 from, +0x10 to, +0x1C point in the entity's coordinates, +0x28 entity.
void __stdcall BulletHitHook(const float* from, uint32_t, const float* to, uint8_t** hit) {
    std::memset(&G<uint8_t>(0x10150448), 0, 0xB * 4);
    G<float>(0x1015044C) = from[0];
    G<float>(0x10150450) = from[1];
    G<float>(0x10150454) = from[2];
    G<float>(0x10150458) = to[0];
    G<float>(0x1015045C) = to[1];
    G<float>(0x10150460) = to[2];
    if (hit && (G<uint8_t*>(0x101514FC) = *hit) && F<void*>(*hit, 0x14)) {
        uint8_t* e = G<uint8_t*>(0x101514FC);
        if (!G<int>(0x10118970)) {
            std::memset(&G<uint8_t>(0x101506E0), 0, 0x40);
            std::memset(&G<uint8_t>(0x10150918), 0, 0x40);
            samp::Cdecl<void>(0x100B5080, &G<uint8_t>(0x10150918), F<void*>(e, 0x14));                  // game::Unk_100B5080
            samp::Cdecl<void>(0x100B4EB0, &G<uint8_t>(0x101506E0), &G<uint8_t>(0x10150918));           // game::InvertMatrix
            samp::Cdecl<void>(0x100B4480, &G<uint8_t>(0x10150464), &G<uint8_t>(0x101506E0), to);       // game::ProjectPoint
            e = G<uint8_t*>(0x101514FC);
        } else {
            uint8_t* m = F<uint8_t*>(e, 0x14);
            G<float>(0x10150464) = to[0] - F<float>(m, 0x30);
            G<float>(0x10150468) = to[1] - F<float>(m, 0x34);
            G<float>(0x1015046C) = to[2] - F<float>(m, 0x38);
        }
        G<uint8_t*>(0x10150470) = e;
    }
    samp::pGame()->FindPlayerPed()->ProcessBulletData(&G<uint8_t>(0x10150448));
}
static void __cdecl Call60DC50Body(uint32_t ecx) {
    G<uint32_t>(0x10151510) = ecx;
    if (CGame* g = samp::pGame())
        if (g->Unk_100A1490()) return;
    samp::Thiscall<void>(0x60DC50, G<uint32_t>(0x10151510));
}
// 0x100A4E20: 0x60DC50 (thiscall) is not called when CGame::Unk_100A1490 is true.
__declspec(naked) void Call60DC50Hook() {
    __asm {
        pushad
        push ecx
        call Call60DC50Body
        add esp, 4
        popad
        ret
    }
}
static void __cdecl CameraAimDebugBody(uint32_t ecx, const float* v) {
    G<uint32_t>(0x10151518) = ecx;
    G<const float*>(0x10151514) = v;
    if (samp::pNetGame() && samp::pChat()) {
        const float* p = G<const float*>(0x10151514);
        int joypad = samp::pGame()->Unk_100A1490();
        samp::pChat()->AddInfoMessage(reinterpret_cast<const char*>(samp::VA(0x100ECAB4)), joypad, G<uint32_t>(0x101513DC),
                                      static_cast<double>(p[0]), static_cast<double>(p[1]), static_cast<double>(p[2]));   // "Joypad: %d LocalContext: %u UpdateCameraAim: %f %f %f"
    }
    samp::Thiscall<void>(0x50CB10, G<uint32_t>(0x10151518), G<const float*>(0x10151514));
}
// 0x100A4E60: 0x50CB10 (thiscall, 1 argument), printing the aim to the chat.
__declspec(naked) void CameraAimDebugHook() {
    __asm {
        mov eax, dword ptr [esp + 4]
        pushad
        push eax
        push ecx
        call CameraAimDebugBody
        add esp, 8
        popad
        ret 4
    }
}
// 0x100A4EE0
int __cdecl Return0() { return 0; }
} // namespace gamehooks

void InjectGtaDamageHooks() {
    RH_METHOD("CNetGame::GetObjectPool",     0x10002DF0, &CNetGameObjects::GetObjectPool);
    RH_FN("gamehooks::SkipObjectHook",       0x100A4A00, &gamehooks::SkipObjectHook);
    RH_FN("gamehooks::VehicleDamageHook",    0x100A4C20, &gamehooks::VehicleDamageHook);
    RH_FN("gamehooks::LocalInContextHook",   0x100A4C90, &gamehooks::LocalInContextHook);
    RH_FN("gamehooks::Hook6FF350",           0x100A4CE0, &gamehooks::Hook6FF350);
    RH_FN("gamehooks::Return2",              0x100A4CF0, &gamehooks::Return2);
    RH_FN("gamehooks::BulletHitHook",        0x100A4D00, &gamehooks::BulletHitHook);
    RH_FN("gamehooks::Call60DC50Hook",       0x100A4E20, &gamehooks::Call60DC50Hook);
    RH_FN("gamehooks::CameraAimDebugHook",   0x100A4E60, &gamehooks::CameraAimDebugHook);
    RH_FN("gamehooks::Return0",              0x100A4EE0, &gamehooks::Return0);
}
