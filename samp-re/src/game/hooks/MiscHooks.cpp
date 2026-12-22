// samp's hooks inside GTA code (samp.dll 0x100A36D0–0x100A3AB0): short snippets: fog around the rendering,
// logging CPed::Say to the chat, gang zones, picking up pickups, "SAMP…" menu texts, rand with the caller's address and so on.
// Snippets that only use absolute GTA addresses are exact asm copies; those that use samp's data are a naked stub plus a C++ body.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../gui/CChat.h"
#include "../../net/CNetGame.h"
#include "../../net/Pools.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
template <typename R = long, typename... A> inline R VThis(void* obj, size_t off, A... a) {
    return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(obj))[off / 4](obj, a...);
}
}
void* g_h3_rand;   // samp::VA(0x100CB8B6) — rand CRT samp

namespace gamehooks {
// 0x100A36D0: if 0xC17054 is set, jump to 0x746929, otherwise return 0.
__declspec(naked) void Hook746920() {
    __asm {
        mov eax, dword ptr ds:[0xC17054]
        test eax, eax
        je none
        push 0x746929
        ret
    none:
        xor eax, eax
        ret
    }
}
// Body of 0x100A36F0: remembers the object (edi = [esp+4]), the caller, and the result of the object's virtual method +4.
static void __cdecl Hook4C3870Body(uint8_t* obj, uint32_t ecx) {
    G<uint8_t*>(0x101506B0) = obj;
    G<uint32_t>(0x10150A44) = ecx;
    G<uint32_t>(0x10150444) = VThis<uint32_t>(obj, 4);
}
// 0x100A36F0: runs before 0x4C3870 (its first instruction mov eax, fs:[0] was moved; edi = argument, same as in the original).
__declspec(naked) void Hook4C3870() {
    __asm {
        mov edi, dword ptr [esp + 4]
        pushad
        push ecx
        push edi
        call Hook4C3870Body
        add esp, 8
        popad
        mov eax, dword ptr fs:[0]
        mov edx, 0x4C3876
        jmp edx
    }
}
static void __cdecl FogOff() { samp::Cdecl<void>(0x100C45B0, 0); }   // game::SetFogEnabled
static void __cdecl FogRestore() { samp::Cdecl<void>(0x100C45B0, G<int>(0x1026E924) ? 1 : 0); }
// 0x100A3720: 0x5E7680 without fog, then fog according to setting 0x1026E924.
__declspec(naked) void NoFogCall5E7680() {
    __asm {
        pushad
        call FogOff
        popad
        mov edx, 0x5E7680
        call edx
        pushad
        call FogRestore
        popad
        ret
    }
}
// Body of 0x100A3750: copies the CPed::Say arguments to samp's data and to the chat (except phrase 0x2D).
static void __cdecl PedSayBody(uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    G<uint32_t>(0x10150780) = a1;
    G<uint32_t>(0x101511F8) = a2;
    G<uint32_t>(0x1015095C) = a3;
    G<uint32_t>(0x101511F4) = a4;
    G<uint32_t>(0x101503FC) = a5;
    G<uint32_t>(0x101507E0) = a6;
    if (G<uint32_t>(0x10150780) == 0x2D || !samp::pChat()) return;
    samp::pChat()->AddInfoMessage(reinterpret_cast<const char*>(samp::VA(0x100ECA94)), G<uint32_t>(0x10150780),
                                  G<uint32_t>(0x101511F8), static_cast<double>(G<float>(0x1015095C)), G<uint32_t>(0x101511F4),
                                  G<uint32_t>(0x101503FC), G<uint32_t>(0x101507E0));   // "CPed::Say(%u,%u,%f,%u,%u,%u)"
}
// 0x100A3750: start of CPed::Say (0x5EFFE0).
__declspec(naked) void PedSayHook() {
    __asm {
        pushad
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        push dword ptr [esp + 0x38]
        call PedSayBody
        add esp, 0x18
        popad
        mov eax, dword ptr [esp + 4]
        test ax, ax
        mov edx, 0x5EFFE7
        jmp edx
    }
}
static void __cdecl DrawGangZonesBody() {
    if (CNetGame* ng = samp::pNetGame())
        if (void* gz = F<void*>(F<void*>(ng, 0x3DE), 0x18)) samp::Thiscall<void>(0x10002250, gz);   // CGangZonePool::Draw
}
// 0x100A37F0: draws the gang zones (all registers are kept).
__declspec(naked) void DrawGangZonesHook() {
    __asm {
        pushad
        call DrawGangZonesBody
        popad
        ret
    }
}
static int __cdecl Store4D4Allowed() {
    CNetGame* ng = samp::pNetGame();
    return ng && F<uint8_t>(F<uint8_t*>(ng, 0x3D5), 0) ? 1 : 0;
}
// 0x100A3810: writes eax to [esi+0x4D4] only if server setting +0 is on.
__declspec(naked) void Store4D4Hook() {
    __asm {
        pushad
        call Store4D4Allowed
        test eax, eax
        popad
        jz skip
        mov dword ptr [esi + 0x4D4], eax
    skip:
        ret
    }
}
// Body of 0x100A3830: a GTA pickup (esi, array 0x9788C0, stride 0x20) was picked up, tell the server (CPickupPool::PickedUp).
static void __cdecl PickupBody(uint32_t pickup) {
    G<uint32_t>(0x101506B0) = pickup;
    CNetGame* ng = samp::pNetGame();
    if (!ng) return;
    if (void* pp = F<void*>(F<void*>(ng, 0x3DE), 0x10))
        samp::Thiscall<void>(0x100130F0, pp, (G<uint32_t>(0x101506B0) + 0xFF687740u) >> 5);
}
// 0x100A3830: called at 0x4579C0 (continues at 0x4579CB after cmp [esi+0x1C], 6).
__declspec(naked) void PickupHook() {
    __asm {
        pushad
        push esi
        call PickupBody
        add esp, 4
        popad
        mov al, byte ptr [esi + 0x1C]
        cmp al, 6
        push 0x4579CB
        ret
    }
}
// Body of 0x100A3870: if ebx has no +4, calls 0x739A40(esi); 1 means that was the case.
static int __cdecl Hook738F30Body(uint32_t esi, uint8_t* ebx) {
    G<uint32_t>(0x101513F8) = esi;
    G<uint8_t*>(0x101513FC) = ebx;
    if (F<void*>(G<uint8_t*>(0x101513FC), 4)) return 0;
    samp::Cdecl<void>(0x739A40, G<uint32_t>(0x101513F8));
    return 1;
}
// 0x100A3870: dl = 0xFF (no entity) or its byte +0x36, continues at 0x738F40.
__declspec(naked) void Hook738F30() {
    __asm {
        pushad
        push ebx
        push esi
        call Hook738F30Body
        add esp, 8
        test eax, eax
        popad
        jz has
        mov dl, 0xFF
        jmp fin
    has:
        mov ecx, dword ptr [ebx + 4]
        mov dl, byte ptr [ecx + 0x36]
    fin:
        push 0x738F40
        ret
    }
}
// 0x100A38B0: conditional jump to 0x738880 / 0x7388DB.
__declspec(naked) void Hook7388B0() {
    __asm {
        cmp dword ptr ds:[esi - 0x20], 0x27
        mov edi, dword ptr ss:[ebp]
        jne other
        mov eax, dword ptr [esp]
        cmp dword ptr ds:[esi - 0x1C], eax
        jne other
        mov eax, 0x738880
        jmp eax
    other:
        mov eax, 0x7388DB
        jmp eax
    }
}
// 0x100A38E0: without this (ecx = 0) goes to 0x63A04D, otherwise continues at 0x63A047.
__declspec(naked) void Hook63A040() {
    __asm {
        push esi
        test ecx, ecx
        je skip
        mov esi, dword ptr ss:[esp + 8]
        mov eax, dword ptr ds:[esi]
        mov edx, 0x63A047
        jmp edx
    skip:
        mov esi, 0x63A04D
        jmp esi
    }
}
// 0x100A3900: if eax == 0 goes to 0x47EACA, otherwise to 0x47EAB8 with cl = [0xA43C7C].
__declspec(naked) void Hook47EAB0() {
    __asm {
        test eax, eax
        je skip
        mov ecx, 0x47EAB8
        mov cl, byte ptr ds:[0xA43C7C]
        jmp ecx
    skip:
        mov esi, 0x47EACA
        jmp esi
    }
}
// Body of 0x100A3920: GXT text key "SAMPnnn": returns a string from samp's menu pool (0 if it isn't ours).
static uint32_t __cdecl GxtLookupBody(const char* key) {
    G<const char*>(0x10151378) = key;
    G<uint32_t>(0x10150484) = 0;
    if (!samp::pNetGame()) return 0;
    const char* k = G<const char*>(0x10151378);
    if (k[0] != 'S' || k[1] != 'A' || k[2] != 'M' || k[3] != 'P') return 0;
    if (!samp::Thiscall<void*>(0x10008180, samp::pNetGame())) return 0;   // CNetGame::GetMenuPool
    void* menus = samp::Thiscall<void*>(0x10008180, samp::pNetGame());
    G<uint32_t>(0x10150484) = samp::Thiscall<uint32_t>(0x10007CF0, menus, G<const char*>(0x10151378) + 4);   // CMenuPool::GetTextPointer
    return G<uint32_t>(0x10150484);
}
// 0x100A3920: CText::Get (0x6A0050): our own keys are answered right away (ret 4), the rest go to 0x6A0059.
__declspec(naked) void GxtLookupHook() {
    __asm {
        sub esp, 0x20
        push esi
        push edi
        mov edi, dword ptr [esp + 0x2C]
        pushad
        push edi
        call GxtLookupBody
        add esp, 4
        mov dword ptr [esp + 0x1C], eax   ; into the saved eax
        popad
        test eax, eax
        je gta
        pop edi
        pop esi
        add esp, 0x20
        ret 4
    gta:
        mov eax, 0x6A0059
        jmp eax
    }
}
static void __cdecl StoreRandCaller(uint32_t ret) { G<uint32_t>(0x101509E4) = ret; }
// 0x100A39D0: rand from samp's CRT, remembering the caller's address.
__declspec(naked) void RandHook() {
    __asm {
        mov eax, dword ptr [esp]
        push eax
        call StoreRandCaller
        add esp, 4
        call dword ptr [g_h3_rand]   ; 0x100CB8B6
        ret
    }
}
// 0x100A39E0: returns if there is no object or the top bit of +0x1C is set, otherwise 0x54DFB0.
__declspec(naked) void Hook54DFB0() {
    __asm {
        test ecx, ecx
        jne has
        ret
    has:
        mov eax, dword ptr [ecx + 0x1C]
        shr eax, 0x1F
        cmp eax, 1
        jne go
        ret
    go:
        mov edx, 0x54DFB0
        jmp edx
    }
}
// Body of 0x100A3A00: remembers the arguments and turns 0x6D64F0 into a ret.
static uint32_t __cdecl Hook4C8840Body(uint32_t a, uint32_t b) {
    G<uint32_t>(0x10150968) = a;
    G<uint32_t>(0x10151208) = b;
    samp::Cdecl<void>(0x100A9C30, 0x6D64F0u, 1u);   // game::UnprotectMemory
    Abs<uint8_t>(0x6D64F0) = 0xC3;
    return G<uint32_t>(0x10150968);
}
// 0x100A3A00: 0x811C80(a, 0), then continues at 0x4C8848 with the flags of cmp byte [esp+8], 0xFF.
__declspec(naked) void Hook4C8840() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        call Hook4C8840Body
        add esp, 8
        push 0
        push eax
        mov edx, 0x811C80
        call edx
        pop edx
        pop edx
        mov edx, 0x4C8848
        cmp byte ptr [esp + 8], 0xFF
        jmp edx
    }
}
// 0x100A3A50: samp's buffer 0x10150A50.
void* __cdecl GetBuffer150A50() { return &G<uint8_t>(0x10150A50); }
// 0x100A3A60: writes a string to 0x10113950 (the first 8 bytes are zeroed; the length isn't checked).
void __cdecl SetString113950(const char* s) {
    G<uint32_t>(0x10113950) = 0;
    G<uint32_t>(0x10113954) = 0;
    std::strcpy(&G<char>(0x10113950), s);
}
// 0x100A3A90: 8 bytes from 0x10113950.
bool __cdecl GetString113950(uint32_t* out) {
    out[0] = 0;
    out[1] = 0;
    out[0] = G<uint32_t>(0x10113950);
    out[1] = G<uint32_t>(0x10113954);
    return true;
}
} // namespace gamehooks

void InjectGtaMiscHooks() {
    g_h3_rand = reinterpret_cast<void*>(samp::VA(0x100CB8B6));
    RH_FN("gamehooks::Hook746920",         0x100A36D0, &gamehooks::Hook746920);
    RH_FN("gamehooks::Hook4C3870",         0x100A36F0, &gamehooks::Hook4C3870);
    RH_FN("gamehooks::NoFogCall5E7680",    0x100A3720, &gamehooks::NoFogCall5E7680);
    RH_FN("gamehooks::PedSayHook",         0x100A3750, &gamehooks::PedSayHook);
    RH_FN("gamehooks::DrawGangZonesHook",  0x100A37F0, &gamehooks::DrawGangZonesHook);
    RH_FN("gamehooks::Store4D4Hook",       0x100A3810, &gamehooks::Store4D4Hook);
    RH_FN("gamehooks::PickupHook",         0x100A3830, &gamehooks::PickupHook);
    RH_FN("gamehooks::Hook738F30",         0x100A3870, &gamehooks::Hook738F30);
    RH_FN("gamehooks::Hook7388B0",         0x100A38B0, &gamehooks::Hook7388B0);
    RH_FN("gamehooks::Hook63A040",         0x100A38E0, &gamehooks::Hook63A040);
    RH_FN("gamehooks::Hook47EAB0",         0x100A3900, &gamehooks::Hook47EAB0);
    RH_FN("gamehooks::GxtLookupHook",      0x100A3920, &gamehooks::GxtLookupHook);
    RH_FN("gamehooks::RandHook",           0x100A39D0, &gamehooks::RandHook);
    RH_FN("gamehooks::Hook54DFB0",         0x100A39E0, &gamehooks::Hook54DFB0);
    RH_FN("gamehooks::Hook4C8840",         0x100A3A00, &gamehooks::Hook4C8840);
    RH_FN("gamehooks::GetBuffer150A50",    0x100A3A50, &gamehooks::GetBuffer150A50);
    RH_FN("gamehooks::SetString113950",    0x100A3A60, &gamehooks::SetString113950);
    RH_FN("gamehooks::GetString113950",    0x100A3A90, &gamehooks::GetString113950);
}
