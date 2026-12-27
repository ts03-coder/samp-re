// samp's hooks inside GTA code: the installers (samp.dll 0x100A5780–0x100A6B7C).
// 0x100A5BC0 installs almost all hooks from the other files in this folder (call/jmp patches, replaced GTA vtable slots and
// "jmp [ptr]" stubs through 0x100A5920); CGame::Unk_100A01D0 calls it on the init thread.
// 0x100A59D0 handles the main loop and fog, 0x100A68B0 the 0x100A5780 stub in CStreaming.
// Dead (nothing refers to them in R3-1), not rebuilt: 0x100A57A0 (FrameNode name too long), 0x100A5820, 0x100A58B0,
// 0x100A58D0, 0x100A58E0, 0x100A5990.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include <windows.h>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
// Patches inlined in the original: VirtualProtect(RWX) -> write -> VirtualProtect(old).
inline void WriteDword(uintptr_t addr, uintptr_t value) {
    DWORD old, tmp;
    VirtualProtect(reinterpret_cast<void*>(addr), 4, PAGE_EXECUTE_READWRITE, &old);
    *reinterpret_cast<uint32_t*>(addr) = static_cast<uint32_t>(value);
    VirtualProtect(reinterpret_cast<void*>(addr), 4, old, &tmp);
}
inline void WriteRel(uintptr_t addr, uint8_t opcode, uintptr_t target) {
    DWORD old, tmp;
    VirtualProtect(reinterpret_cast<void*>(addr), 5, PAGE_EXECUTE_READWRITE, &old);
    *reinterpret_cast<uint8_t*>(addr) = opcode;
    *reinterpret_cast<uint32_t*>(addr + 1) = static_cast<uint32_t>(target - (addr + 5));
    VirtualProtect(reinterpret_cast<void*>(addr), 5, old, &tmp);
}
inline void WriteCall(uintptr_t addr, uintptr_t target) { WriteRel(addr, 0xE8, target); }
inline void WriteJmp(uintptr_t addr, uintptr_t target) { WriteRel(addr, 0xE9, target); }
} // namespace

namespace gamehooks {
// 0x100A3650: an empty function; the call at 0x73ACE2 is redirected to it.
void __cdecl SkipCall73ACE2() {}

// 0x100A5780: rest of the stub at 0x4087EA (CStreaming): ebp is an index. If ebp < 0, leaves the GTA function
// (pop ebp/ebx, ret); otherwise runs the prologue of 0x4087EA and returns to 0x4087F0.
__declspec(naked) void StreamingIndexHook() {
    __asm {
        cmp ebp, 0
        jl skip
        push esi
        push edi
        lea edi, [ebp + ebp * 4]
        mov eax, 0x4087F0
        jmp eax
    skip:
        pop ebp
        pop ebx
        ret
    }
}

// 0x100A5920: *ptr = value (the pointer for "jmp [ptr]"), then copies the stub src[size] to dest.
void __cdecl PatchPointerAndCopy(uint8_t* dest, uint32_t value, uint32_t* ptr, const uint8_t* src, uint32_t size) {
    DWORD old, tmp;
    VirtualProtect(ptr, 4, PAGE_EXECUTE_READWRITE, &old);
    *ptr = value;
    VirtualProtect(ptr, 4, old, &tmp);
    VirtualProtect(dest, size, PAGE_EXECUTE_READWRITE, &old);
    std::memcpy(dest, src, size);
    VirtualProtect(dest, size, old, &tmp);
}

// 0x100A59D0: samp's main loop is called instead of 0x53EB12 (call rel32 to game::MainLoopHook from
// 0x1026E884, protection isn't restored); also the aspect ratio, frame and fog hooks and a Sleep before 0x561A80.
void __cdecl InstallMainLoopHooks() {
    samp::Cdecl<void>(0x100A9C30, 0x53EB13, 4);   // game::UnprotectMemory
    *reinterpret_cast<uint32_t*>(0x53EB13) = G<uint32_t>(0x1026E884) - 0x53EB17;
    WriteCall(0x58FC53, samp::VA(0x100A1DD0));   // game::HookAspect58A330
    WriteCall(0x58FBBF, samp::VA(0x100A1E20));   // game::HookAspect58E020
    WriteCall(0x53C104, samp::VA(0x100A1F00));   // game::HookBefore52B730
    WriteCall(0x53E981, samp::VA(0x100A1F30));   // game::ProcessFrameGuarded
    WriteDword(0x86D1B0, samp::VA(0x100A3720));   // gamehooks::NoFogCall5E7680
    WriteDword(0x86C0F0, samp::VA(0x100A3720));   // gamehooks::NoFogCall5E7680
    WriteDword(0x86C168, samp::VA(0x100A3720));   // gamehooks::NoFogCall5E7680
    WriteDword(0x86C248, samp::VA(0x100A3720));   // gamehooks::NoFogCall5E7680
    WriteDword(0x86C3A0, samp::VA(0x100A3720));   // gamehooks::NoFogCall5E7680
    WriteCall(0x53E930, samp::VA(0x100A1CB0));   // game::HookSleepBefore561A80
}

// 0x100A5BC0: installs samp's hooks in GTA code (written in the same order as the original).
void __cdecl InstallGameHooks() {
    samp::Cdecl<void>(0x100A59D0);   // gamehooks::InstallMainLoopHooks
    samp::Cdecl<void>(0x100A5920, 0x4D3AA0, samp::VA(0x100A3AC0), 0x4D3934, samp::VA(0x10113A10), 0xA);   // gamehooks::PatchPointerAndCopy
    samp::Cdecl<void>(0x100A5920, 0x4D4610, samp::VA(0x100A3B70), 0x4D4609, samp::VA(0x10113A1C), 0x7);   // gamehooks::PatchPointerAndCopy
    WriteDword(0x86D190, samp::VA(0x100A2230));   // gamehooks::ProcessPedHook
    WriteDword(0x86C0D0, samp::VA(0x100A2540));   // gamehooks::PinnedPhysicsHook
    WriteDword(0x86D744, samp::VA(0x100A26C0));   // gamehooks::FireTaskHook
    WriteCall(0x7330A2, samp::VA(0x100A2620));   // gamehooks::GetWeaponSkillHook
    WriteDword(0x86D194, samp::VA(0x100A39E0));   // gamehooks::Hook54DFB0
    WriteCall(0x5689FD, samp::VA(0x100A4240));   // gamehooks::AfterWorldProcessHook
    WriteCall(0x53EA03, samp::VA(0x100A1ED0));   // game::HookAfter563430
    WriteDword(0x871148, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x8721C8, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x871388, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x871970, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x8716A8, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x871550, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x871800, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x871B10, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x872398, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteDword(0x871C50, samp::VA(0x100A29E0));   // gamehooks::ProcessVehicleHook
    WriteCall(0x501B1D, samp::VA(0x100A2F30));   // gamehooks::Call5002C0Hook
    WriteCall(0x501B42, samp::VA(0x100A2F30));   // gamehooks::Call5002C0Hook
    WriteCall(0x501FC2, samp::VA(0x100A2F30));   // gamehooks::Call5002C0Hook
    WriteCall(0x502067, samp::VA(0x100A2F30));   // gamehooks::Call5002C0Hook
    WriteCall(0x5021AE, samp::VA(0x100A2F30));   // gamehooks::Call5002C0Hook
    WriteCall(0x5869BF, samp::VA(0x100A37F0));   // gamehooks::DrawGangZonesHook
    WriteCall(0x5759E4, samp::VA(0x100A37F0));   // gamehooks::DrawGangZonesHook
    WriteCall(0x609A4E, samp::VA(0x100A3810));   // gamehooks::Store4D4Hook
    WriteJmp(0x4579C6, samp::VA(0x100A3830));   // gamehooks::PickupHook
    WriteJmp(0x73C252, samp::VA(0x100A3660));   // gamehooks::Hook73C260
    WriteCall(0x73ACE2, samp::VA(0x100A3650));
    WriteCall(0x6F8CF8, samp::VA(0x100A3690));   // gamehooks::SetUnitSign5A4
    samp::Cdecl<void>(0x100A5920, 0x6402F0, samp::VA(0x100A30F0), 0x6919BB, samp::VA(0x1011397C), 0x7);   // gamehooks::PatchPointerAndCopy
    samp::Cdecl<void>(0x100A5920, 0x63B8C0, samp::VA(0x100A3150), 0x63B8BA, samp::VA(0x10113984), 0x7);   // gamehooks::PatchPointerAndCopy
    samp::Cdecl<void>(0x100A5920, 0x438576, samp::VA(0x100A3330), 0x4385AA, samp::VA(0x10113994), 0x7);   // gamehooks::PatchPointerAndCopy
    samp::Cdecl<void>(0x100A5920, 0x584770, samp::VA(0x100A3310), 0x584A79, samp::VA(0x1011398C), 0x7);   // gamehooks::PatchPointerAndCopy
    samp::Cdecl<void>(0x100A5920, 0x53C900, samp::VA(0x100A3370), 0x53C8F1, samp::VA(0x101139B0), 0x7);   // gamehooks::PatchPointerAndCopy
    samp::Cdecl<void>(0x100A5920, 0x4B5AC0, samp::VA(0x100A3600), 0x4B5ABC, samp::VA(0x101139B8), 0x6);   // gamehooks::PatchPointerAndCopy
    WriteJmp(0x4D41C0, samp::VA(0x100A36B0));   // gamehooks::Hook4D41C0
    WriteCall(0x4E7427, samp::VA(0x100A3A50));   // gamehooks::GetBuffer150A50
    samp::Cdecl<void>(0x100A5920, 0x738F3A, samp::VA(0x100A3870), 0x738B1B, samp::VA(0x101139E8), 0x6);   // gamehooks::PatchPointerAndCopy
    samp::Cdecl<void>(0x100A5920, 0x738877, samp::VA(0x100A38B0), 0x73885B, samp::VA(0x101139F0), 0x6);   // gamehooks::PatchPointerAndCopy
    samp::Cdecl<void>(0x100A5920, 0x6A0050, samp::VA(0x100A3920), 0x6A0043, samp::VA(0x101139D4), 0x9);   // gamehooks::PatchPointerAndCopy
    WriteCall(0x6FDED6, samp::VA(0x100A3E10));   // gamehooks::GetSampRaster
    // The stub address depends on the gta_sa.exe version (0x1026E870 == 1 is US).
    if (G<int>(0x1026E870) == 1) {
        samp::Cdecl<void>(0x100A5920, 0x7FB020, samp::VA(0x100A3D20), 0x59C721, samp::VA(0x10113A34), 0x6);   // gamehooks::PatchPointerAndCopy
        G<uint32_t>(0x10151424) = 0x7FB026;
    } else {
        samp::Cdecl<void>(0x100A5920, 0x7FB060, samp::VA(0x100A3D20), 0x59C721, samp::VA(0x10113A34), 0x6);   // gamehooks::PatchPointerAndCopy
        G<uint32_t>(0x10151424) = 0x7FB066;
    }
    WriteCall(0x6D0E7E, samp::VA(0x100A3E50));   // gamehooks::StoreEsi1428
    WriteDword(0x866FA8, samp::VA(0x100A3E60));   // gamehooks::EntityRenderHook
    WriteCall(0x586C0A, samp::VA(0x100A4300));   // gamehooks::PassengerHook
    samp::Cdecl<void>(0x100A5920, 0x538090, samp::VA(0x100A4360), 0x538084, samp::VA(0x10113A3C), 0x7);   // gamehooks::PatchPointerAndCopy
    WriteCall(0x718599, samp::VA(0x100A44F0));   // gamehooks::Call717D30Hook
    WriteDword(0x866F7C, samp::VA(0x100A43E0));   // gamehooks::Call533D30Hook
    WriteDword(0x866F80, samp::VA(0x100A4450));   // gamehooks::SpecialModelHook
    WriteDword(0x8585E8, samp::VA(0x100A4450));   // gamehooks::SpecialModelHook
    WriteDword(0x871218, samp::VA(0x100A4560));   // gamehooks::SkipVehicleTaskHook
    WriteDword(0x871778, samp::VA(0x100A4560));   // gamehooks::SkipVehicleTaskHook
    WriteDword(0x8718D0, samp::VA(0x100A4560));   // gamehooks::SkipVehicleTaskHook
    WriteDword(0x871A40, samp::VA(0x100A4560));   // gamehooks::SkipVehicleTaskHook
    WriteDword(0x871BE0, samp::VA(0x100A4560));   // gamehooks::SkipVehicleTaskHook
    WriteCall(0x5648D3, samp::VA(0x100A47C0));   // gamehooks::AttachedObjectHook
    WriteCall(0x53DFDD, samp::VA(0x100A4980));   // gamehooks::RenderUnsortedHook
    WriteCall(0x53E019, samp::VA(0x100A49C0));   // gamehooks::RenderSortedHook
    samp::Cdecl<void>(0x100A5920, 0x5534B0, samp::VA(0x100A4A00), 0x5534A6, samp::VA(0x10113A44), 0x9);   // gamehooks::PatchPointerAndCopy
    WriteCall(0x5342F9, samp::VA(0x100A4CE0));   // gamehooks::Hook6FF350
    samp::Cdecl<void>(0x100A5920, 0x4B35A0, samp::VA(0x100A4C90), 0x4B3433, samp::VA(0x10113A50), 0x6);   // gamehooks::PatchPointerAndCopy
    WriteCall(0x41B02E, samp::VA(0x100A5240));   // gamehooks::ObjectLineOfSightHook
    WriteCall(0x41AF80, samp::VA(0x100A53B0));   // gamehooks::SkipPhysicalProcessingHook
    WriteCall(0x41AB78, samp::VA(0x100A53E0));   // gamehooks::CameraIgnoreEntityHook
    WriteDword(0x871178, samp::VA(0x100A5400));   // gamehooks::BlockVehicleCollisionA
    WriteDword(0x8716D8, samp::VA(0x100A5400));   // gamehooks::BlockVehicleCollisionA
    WriteDword(0x8719A0, samp::VA(0x100A5400));   // gamehooks::BlockVehicleCollisionA
    WriteDword(0x871B40, samp::VA(0x100A5400));   // gamehooks::BlockVehicleCollisionA
    WriteDword(0x8713B8, samp::VA(0x100A54A0));   // gamehooks::BlockVehicleCollisionB
    WriteDword(0x871580, samp::VA(0x100A54A0));   // gamehooks::BlockVehicleCollisionB
    WriteDword(0x871830, samp::VA(0x100A5540));   // gamehooks::BlockVehicleCollisionC
    WriteDword(0x8721F8, samp::VA(0x100A55E0));   // gamehooks::BlockVehicleCollisionD
    WriteCall(0x6E0954, samp::VA(0x100A5680));   // gamehooks::UsesSirenHook
    WriteCall(0x6B2BCB, samp::VA(0x100A5680));   // gamehooks::UsesSirenHook
    WriteCall(0x4F77DA, samp::VA(0x100A5680));   // gamehooks::UsesSirenHook
    WriteDword(0x872A74, samp::VA(0x100A5720));   // gamehooks::WeatherAreaHook
}

// 0x100A68B0: a "jmp [0x4087D7]" stub at 0x4087EA -> gamehooks::StreamingIndexHook.
void __cdecl InstallStreamingIndexHook() {
    samp::Cdecl<void>(0x100A5920, 0x4087EA, samp::VA(0x100A5780), 0x4087D7, samp::VA(0x10113A60), 6);   // gamehooks::PatchPointerAndCopy
}

// 0x100A6B60: clears the hook state: 0x4D dwords at 0x10152518 and 0x3F2A dwords at 0x10152650.
void __cdecl ClearHookState() {
    std::memset(&G<uint8_t>(0x10152518), 0, 0x4D * 4);
    std::memset(&G<uint8_t>(0x10152650), 0, 0x3F2A * 4);
}
} // namespace gamehooks

void InjectGtaHookInstallers() {
    RH_FN("gamehooks::SkipCall73ACE2", 0x100A3650, &gamehooks::SkipCall73ACE2);
    RH_FN("gamehooks::StreamingIndexHook", 0x100A5780, &gamehooks::StreamingIndexHook);
    RH_FN("gamehooks::PatchPointerAndCopy", 0x100A5920, &gamehooks::PatchPointerAndCopy);
    RH_FN("gamehooks::InstallMainLoopHooks", 0x100A59D0, &gamehooks::InstallMainLoopHooks);
    RH_FN("gamehooks::InstallGameHooks", 0x100A5BC0, &gamehooks::InstallGameHooks);
    RH_FN("gamehooks::InstallStreamingIndexHook", 0x100A68B0, &gamehooks::InstallStreamingIndexHook);
    RH_FN("gamehooks::ClearHookState", 0x100A6B60, &gamehooks::ClearHookState);
}
