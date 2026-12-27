// samp's hooks inside GTA code (samp.dll 0x100A4430–0x100A49F7): turning off bits of GTA code for the length of a
// call (special models, draw distance), the local ped's aim before a shot, FPS limiter, samp objects attached to
// moving ones (they turn with their carrier), drawing samp objects together with GTA's.
#include "../CGame.h"
#include "../GameObjects.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../net/CNetGame.h"
#include "../../net/Pools.h"

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
inline void* Pools() { return F<void*>(samp::pNetGame(), 0x3DE); }
inline void Unprotect(uintptr_t a, size_t n) { samp::Cdecl<void>(0x100A9C30, a, n); }   // game::UnprotectMemory
}
void* g_h5_14C8;   // 0x101514C8

namespace gamehooks {
static void __cdecl Store5A2BD0(uint32_t ret, uint32_t ecx) {
    G<uint32_t>(0x1015147C) = ret;
    G<uint32_t>(0x10151480) = ecx;
}
// 0x100A4430: remembers the caller and this, jumps to 0x5A2BD0.
__declspec(naked) void Hook5A2BD0() {
    __asm {
        mov eax, dword ptr [esp]
        pushad
        push ecx
        push eax
        call Store5A2BD0
        add esp, 8
        popad
        mov eax, 0x5A2BD0
        jmp eax
    }
}
// Bodies of 0x100A4450: for models 3586, 3743, 8980, 8979, disables 5 bytes of code at 0x71791F while 0x534030 runs.
static int __cdecl SpecialModelBody(uint32_t ret, uint8_t* e) {
    G<uint32_t>(0x1015147C) = ret;
    G<uint8_t*>(0x10151484) = e;
    uint16_t m = F<uint16_t>(G<uint8_t*>(0x10151484), 0x22);
    if (m != 0xE02 && m != 0xE9F && m != 0x2314 && m != 0x2313) return 0;
    Unprotect(0x71791F, 5);
    Abs<uint32_t>(0x71791F) = 0x90909090;
    Abs<uint8_t>(0x717923) = 0x90;
    return 1;
}
static void __cdecl Restore71791F() {
    Abs<uint32_t>(0x71791F) = G<uint32_t>(0x10113AD4);
    Abs<uint8_t>(0x717923) = G<uint8_t>(0x10113AD8);
}
__declspec(naked) void SpecialModelHook() {
    __asm {
        mov eax, dword ptr [esp]
        pushad
        push ecx
        push eax
        call SpecialModelBody
        add esp, 8
        test eax, eax
        popad
        jz orig
        mov eax, 0x534030
        call eax
        pushad
        call Restore71791F
        popad
        ret
    orig:
        mov eax, 0x534030
        jmp eax
    }
}
static void __cdecl SetFarClip() {
    Unprotect(0x858BA4, 4);
    Unprotect(0x858F84, 4);
    G<uint32_t>(0x1015148C) = Abs<uint32_t>(0x858BA4);
    G<uint32_t>(0x10151490) = Abs<uint32_t>(0x858F84);
    Abs<uint32_t>(0x858BA4) = 0x42200000;   // 40.0
    Abs<uint32_t>(0x858F84) = 0x42480000;   // 50.0
}
static void __cdecl RestoreFarClip() {
    Abs<uint32_t>(0x858BA4) = G<uint32_t>(0x1015148C);
    Abs<uint32_t>(0x858F84) = G<uint32_t>(0x10151490);
}
// 0x100A44F0: 0x717D30 with GTA constants 0x858BA4 = 40 and 0x858F84 = 50.
__declspec(naked) void Call717D30Hook() {
    __asm {
        pushad
        call SetFarClip
        popad
        mov eax, 0x717D30
        call eax
        pushad
        call RestoreFarClip
        popad
        ret
    }
}
// Body of 0x100A4560: a ped with a target vehicle (+0x4C4) and positive +0x4C0: if the samp vehicle isn't "special" (Unk_100B6B60)
// and has +0x48, the call to 0x6A4400 is skipped.
static int __cdecl SkipVehicleTaskBody(uint8_t* ped) {
    G<uint8_t*>(0x10150438) = ped;
    if (!samp::pNetGame() || G<int>(0x10151494) || !G<uint8_t*>(0x10150438)) return 0;
    if (!(F<float>(G<uint8_t*>(0x10150438), 0x4C0) > G<float>(0x100E5940))) return 0;
    G<void*>(0x101506B4) = samp::Thiscall<void*>(0x10001170, samp::pNetGame());   // CNetGame::GetVehiclePool
    G<uint16_t>(0x101506A8) = samp::Thiscall<uint16_t>(0x1001E440, G<void*>(0x101506B4), F<void*>(G<uint8_t*>(0x10150438), 0x4C4));
    if (G<uint16_t>(0x101506A8) == 0xFFFF) return 0;
    G<void*>(0x10151498) = samp::Thiscall<void*>(0x10001110, G<void*>(0x101506B4), G<uint16_t>(0x101506A8));
    if (!G<void*>(0x10151498)) return 0;
    if (samp::Thiscall<int>(0x100B6B60, G<void*>(0x10151498))) return 0;   // CVehicle::Unk_100B6B60
    return F<int>(G<void*>(0x10151498), 0x48) != 0;
}
// 0x100A4560: runs before 0x6A4400 (ecx is the ped).
__declspec(naked) void SkipVehicleTaskHook() {
    __asm {
        pushad
        push ecx
        call SkipVehicleTaskBody
        add esp, 4
        test eax, eax
        popad
        jz orig
        ret
    orig:
        mov eax, 0x6A4400
        jmp eax
    }
}
static void __cdecl Store514970Args(uint32_t ecx, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    G<uint32_t>(0x101503F8) = ecx;
    G<uint32_t>(0x10151218) = a1;
    G<uint32_t>(0x10150958) = a2;
    G<uint32_t>(0x1015072C) = a3;
    G<uint32_t>(0x10150A28) = a4;
    G<uint32_t>(0x101506D0) = a5;
    G<uint32_t>(0x101507DC) = a6;
}
// 0x100A4630: 0x514970 (thiscall, 6 arguments), remembering the arguments.
__declspec(naked) void Call514970Hook() {
    __asm {
        pushad
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push ecx
        call Store514970Args
        add esp, 0x1C
        popad
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        push dword ptr [esp + 0x18]
        mov eax, 0x514970
        call eax
        ret 0x18
    }
}
// Bodies of 0x100A46B0 / 0x100A4710: before a shot, puts the local ped's muzzle and aim points in 0x101508F8 / 0x101506B8.
static void __cdecl UpdateAim() {
    CGame* g = samp::pGame();
    if (!g || !g->FindPlayerPed()) return;
    samp::pGame()->FindPlayerPed()->GetAimTarget(&G<VECTOR>(0x101508F8), &G<VECTOR>(0x101506B8));
}
static void __cdecl FireBullet3Body(uint32_t a1, uint32_t a2, uint32_t a3) {
    G<uint32_t>(0x1015149C) = a1;
    G<uint32_t>(0x1015041C) = a2;
    G<uint32_t>(0x101506CC) = a3;
    UpdateAim();
}
static void __cdecl FireBullet7Body(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    G<uint32_t>(0x1015149C) = a1;
    G<uint32_t>(0x1015041C) = a2;
    G<uint32_t>(0x101506CC) = a3;
    G<uint32_t>(0x1015078C) = a4;
    G<uint32_t>(0x10151204) = a5;
    G<uint32_t>(0x10150724) = a6;
    G<uint32_t>(0x10151220) = a7;
    UpdateAim();
}
// 0x100A46B0: runs before 0x742300.
__declspec(naked) void FireHook742300() {
    __asm {
        mov ebx, dword ptr [esp + 0xC]
        pushad
        push dword ptr [esp + 0x2C]
        push dword ptr [esp + 0x2C]
        push dword ptr [esp + 0x2C]
        call FireBullet3Body
        add esp, 0xC
        popad
        mov ebx, 0x742300
        jmp ebx
    }
}
// 0x100A4710: runs before 0x73FB10.
__declspec(naked) void FireHook73FB10() {
    __asm {
        mov ebx, dword ptr [esp + 0x1C]
        pushad
        push dword ptr [esp + 0x3C]
        push dword ptr [esp + 0x3C]
        push dword ptr [esp + 0x3C]
        push dword ptr [esp + 0x3C]
        push dword ptr [esp + 0x3C]
        push dword ptr [esp + 0x3C]
        push dword ptr [esp + 0x3C]
        call FireBullet7Body
        add esp, 0x1C
        popad
        mov ebx, 0x73FB10
        jmp ebx
    }
}
static void __cdecl FrameLimiterBody() {
    if (CGame* g = samp::pGame()) g->ProcessFrameLimiter();
}
// 0x100A47A0: 0x5618D0(arg), then samp's FPS limiter.
__declspec(naked) void FrameLimiterHook() {
    __asm {
        mov eax, dword ptr [esp + 4]
        push eax
        mov eax, 0x5618D0
        call eax
        pop edx
        pushad
        call FrameLimiterBody
        popad
        ret
    }
}
// Body of 0x100A47C0: 0x546FF0 for the entity, then the samp object turns together with its carrier.
static uint32_t __cdecl AttachedObjectBody(uint8_t* e, uint32_t esp0) {
    G<uint32_t>(0x101514B8) = esp0;
    G<uint8_t*>(0x101514B0) = e;
    G<uint32_t>(0x101514BC) = samp::Thiscall<uint32_t>(0x546FF0, G<uint8_t*>(0x101514B0));
    if (CNetGame* ng = samp::pNetGame()) {
        if (void* op = F<void*>(Pools(), 0x14)) {
            void* obj = samp::Thiscall<void*>(0x10012680, op, G<uint8_t*>(0x101514B0));   // CObjectPool::GetObjectFromGtaPtr
            G<void*>(0x101514B4) = obj;
            if (obj) samp::Thiscall<void>(0x100A7590, obj);   // CObject::Unk_100A7590
        }
    }
    return G<uint32_t>(0x101514BC);
}
// 0x100A47C0: replaces the call to 0x546FF0 (ecx is the entity); its result is returned.
__declspec(naked) void AttachedObjectHook() {
    __asm {
        mov eax, esp
        pushad
        push eax
        push ecx
        call AttachedObjectBody
        add esp, 8
        mov dword ptr [esp + 0x1C], eax
        popad
        ret
    }
}
static int __cdecl InMenuBody() { return samp::pGame()->Unk_100A0210(); }
// 0x100A4820: skips 0x69EFC0 in the pause menu.
__declspec(naked) void SkipInMenuHook() {
    __asm {
        call InMenuBody
        test eax, eax
        je go
        ret
    go:
        mov edx, 0x69EFC0
        jmp edx
    }
}
// 0x100A4840: jumps to 0x61E3F0.
__declspec(naked) void Jmp61E3F0() {
    __asm {
        mov eax, 0x61E3F0
        jmp eax
    }
}
// Body of 0x100A4850: for a samp entity (0x101514C0), runs 0x554230 with the vector 0xB76870 replaced and the code
// at 0x5543C0 (0x16 bytes) and 0x5543DC (2 bytes) disabled.
static int __cdecl Call554230Body(uint32_t a1, uint32_t a2) {
    if (a1 != G<uint32_t>(0x101514C0)) return 0;
    G<uint32_t>(0x101514C4) = a1;
    G<uint32_t>(0x10151200) = a2;
    uint32_t* v = &Abs<uint32_t>(0xB76870);
    G<uint32_t>(0x1015069C) = v[0];
    G<uint32_t>(0x101506A0) = v[1];
    G<uint32_t>(0x101506A4) = v[2];
    v[0] = G<uint32_t>(0x10113ADC);
    v[1] = G<uint32_t>(0x10113AE0);
    v[2] = G<uint32_t>(0x10113AE4);
    Unprotect(0x5543C0, 0x20);
    uint32_t* c = &Abs<uint32_t>(0x5543C0);
    c[0] = c[1] = c[2] = c[3] = c[4] = 0x90909090;
    Abs<uint16_t>(0x5543D4) = 0x9090;
    Abs<uint16_t>(0x5543DC) = 0x9090;
    G<uint32_t>(0x101514C8) = reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t)>(0x554230)(G<uint32_t>(0x101514C4), G<uint32_t>(0x10151200));
    v[0] = G<uint32_t>(0x1015069C);
    v[1] = G<uint32_t>(0x101506A0);
    v[2] = G<uint32_t>(0x101506A4);
    c[0] = G<uint32_t>(0x10113AE8);
    c[1] = G<uint32_t>(0x10113AEC);
    c[2] = G<uint32_t>(0x10113AF0);
    c[3] = G<uint32_t>(0x10113AF4);
    c[4] = G<uint32_t>(0x10113AF8);
    Abs<uint16_t>(0x5543D4) = G<uint16_t>(0x10113AFC);
    Abs<uint16_t>(0x5543DC) = G<uint16_t>(0x10113B00);
    return 1;
}
// 0x100A4850: replaces 0x554230 (cdecl, 2 arguments).
__declspec(naked) void Call554230Hook() {
    __asm {
        pushad
        push dword ptr [esp + 0x28]
        push dword ptr [esp + 0x28]
        call Call554230Body
        add esp, 8
        test eax, eax
        popad
        jz orig
        mov eax, g_h5_14C8
        mov eax, dword ptr [eax]
        ret
    orig:
        mov edx, 0x554230
        jmp edx
    }
}
// 0x100A4980: unsorted GTA objects (0x553AA0), then samp objects.
void __cdecl RenderUnsortedHook() {
    reinterpret_cast<void(__cdecl*)()>(0x553AA0)();
    if (CNetGame* ng = samp::pNetGame()) {
        void* op = F<void*>(Pools(), 0x14);
        G<void*>(0x101514CC) = op;
        if (op) samp::Thiscall<void>(0x10012840, op);   // CObjectPool::RenderUnsorted
    }
    if (void* p = G<void*>(0x1014FCFC)) samp::Thiscall<void>(0x10012840, p);
}
// 0x100A49C0: sorted GTA objects (0x5531E0), then samp objects.
void __cdecl RenderSortedHook() {
    reinterpret_cast<void(__cdecl*)()>(0x5531E0)();
    if (CNetGame* ng = samp::pNetGame()) {
        void* op = F<void*>(Pools(), 0x14);
        G<void*>(0x101514CC) = op;
        if (op) samp::Thiscall<void>(0x10012880, op);   // CObjectPool::RenderSorted
    }
    if (void* p = G<void*>(0x1014FCFC)) samp::Thiscall<void>(0x10012880, p);
}
} // namespace gamehooks

void InjectGtaObjectHooks() {
    g_h5_14C8 = reinterpret_cast<void*>(samp::VA(0x101514C8));
    RH_FN("gamehooks::Hook5A2BD0",           0x100A4430, &gamehooks::Hook5A2BD0);
    RH_FN("gamehooks::SpecialModelHook",     0x100A4450, &gamehooks::SpecialModelHook);
    RH_FN("gamehooks::Call717D30Hook",       0x100A44F0, &gamehooks::Call717D30Hook);
    RH_FN("gamehooks::SkipVehicleTaskHook",  0x100A4560, &gamehooks::SkipVehicleTaskHook);
    RH_FN("gamehooks::Call514970Hook",       0x100A4630, &gamehooks::Call514970Hook);
    RH_FN("gamehooks::FireHook742300",       0x100A46B0, &gamehooks::FireHook742300);
    RH_FN("gamehooks::FireHook73FB10",       0x100A4710, &gamehooks::FireHook73FB10);
    RH_FN("gamehooks::FrameLimiterHook",     0x100A47A0, &gamehooks::FrameLimiterHook);
    RH_FN("gamehooks::AttachedObjectHook",   0x100A47C0, &gamehooks::AttachedObjectHook);
    RH_FN("gamehooks::SkipInMenuHook",       0x100A4820, &gamehooks::SkipInMenuHook);
    RH_FN("gamehooks::Jmp61E3F0",            0x100A4840, &gamehooks::Jmp61E3F0);
    RH_FN("gamehooks::Call554230Hook",       0x100A4850, &gamehooks::Call554230Hook);
    RH_FN("gamehooks::RenderUnsortedHook",   0x100A4980, &gamehooks::RenderUnsortedHook);
    RH_FN("gamehooks::RenderSortedHook",     0x100A49C0, &gamehooks::RenderSortedHook);
}
