// samp's hooks inside GTA code: gta_sa.exe memory patches (samp.dll 0x100A9BE0–0x100AB1B8) and two GTA
// script opcodes (0x10001C10–0x100020E0: the ScriptEvent RPC and the "not driving" condition).
// Here VirtualProtect(RWX) never restores the old protection, same as in the original.
// 0x100A9E80 detects the GTA version (US/EU), 0x100AA620 moves the model info pools and GTA arrays
// into samp.dll and applies about 90 patches. CGame calls both (CGameWorld.cpp).
// Dead (nothing refers to them in R3-1), not rebuilt: 0x100A9C50, 0x100A9CB0, 0x100AA5A0.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../net/CNetGame.h"
#include "../../net/Pools.h"
#include "../../raknet/BitStream.h"
#include "../../raknet/RakClient.h"
using raknet::BitStream;
#include <windows.h>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline void Unprotect(uintptr_t addr, size_t size) {
    DWORD old;
    VirtualProtect(reinterpret_cast<void*>(addr), size, PAGE_EXECUTE_READWRITE, &old);
}
template <typename T> inline void Poke(uintptr_t addr, T value) { *reinterpret_cast<T*>(addr) = value; }
inline void Fill(uintptr_t addr, uint8_t value, size_t size) { std::memset(reinterpret_cast<void*>(addr), value, size); }
inline void PatchBytes(uintptr_t addr, const char* bytes, size_t size) { std::memcpy(reinterpret_cast<void*>(addr), bytes, size); }
inline uint8_t Peek8(uintptr_t addr) { return *reinterpret_cast<volatile uint8_t*>(addr); }
int g_rpcScriptEvent = 96;   // 0x100E5620
inline void WriteEventFields(BitStream& bs, uint32_t vehicleId, uint32_t p1, uint32_t p2, uint32_t type) {
    bs.WriteBits(&vehicleId, 32, true);
    bs.WriteBits(&p1, 32, true);
    bs.WriteBits(&p2, 32, true);
    bs.WriteBits(&type, 32, true);
}
inline void SendEvent(BitStream& bs) {
    samp::pNetGame()->m_pRakClient->RPC(&g_rpcScriptEvent, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_SEQUENCED, 0, false);
}
} // namespace

namespace gamehooks {
// Functions of this file that are called through their original addresses.
namespace orig {
// ---- GTA memory patches ----
inline void SendScriptEvent(int vehicleRef, int p1, int p2, int type) { samp::Cdecl<void>(0x10001CC0, vehicleRef, p1, p2, type); }
inline void InstallScriptOpcodeHooks() { samp::Cdecl<void>(0x100020E0); }
inline void WaitByteAndUnprotect(uintptr_t addr, uint32_t size, uint8_t expected) { samp::Cdecl<void>(0x100A9BE0, addr, size, expected); }
inline void PatchPopulationLimits() { samp::Cdecl<void>(0x100A9D00); }
inline void RelocatePedModelInfos() { samp::Cdecl<void>(0x100AA130); }
inline void RelocateAtomicModelInfos() { samp::Cdecl<void>(0x100AA180); }
inline void RelocateModelArrays() { samp::Cdecl<void>(0x100AA1F0); }
inline void RelocateTable1026AD28() { samp::Cdecl<void>(0x100AA4D0); }
}

// 0x100020E0: handlers for two GTA script opcodes (CRunningScript jump table).
void __cdecl InstallScriptOpcodeHooks() {
    Poke<uint32_t>(0x47BF54, samp::VA(0x10002070));
    Poke<uint32_t>(0x47BF88, samp::VA(0x10001C10));
}

// 0x10001CC0: RPC ScriptEvent (96) from a GTA script: 1 paint job, 2 tuning part,
// 3 color (also repaints the vehicle), 4 entering/leaving a mod shop (CVehicle flag +0x71; on leaving,
// the colors are taken back from the GTA vehicle's +0x434/+0x435).
void __cdecl SendScriptEvent(int vehicleRef, int p1, int p2, int type) {
    if (!samp::pNetGame()) return;
    CVehiclePool* pool = samp::pNetGame()->m_pPools->m_pVehicle;
    BitStream bs;
    switch (type) {
    case 1:
    case 2: {
        const uint16_t id = pool->FindIDFromGtaPtr(game::orig::GetVehicleFromRef(vehicleRef));
        if (id == 0xFFFF) break;
        WriteEventFields(bs, id, p1, p2, type);
        SendEvent(bs);
        break;
    }
    case 3: {
        const uint16_t id = pool->FindIDFromGtaPtr(game::orig::GetVehicleFromRef(vehicleRef));
        if (id == 0xFFFF) break;
        WriteEventFields(bs, id, p1, p2, type);
        SendEvent(bs);
        if (CVehicle* v = pool->GetAt(id)) v->SetColor(p1, p2);
        break;
    }
    case 4: {
        const uint16_t id = pool->FindIDFromGtaPtr(game::orig::GetVehicleFromRef(vehicleRef));
        CVehicle* v = pool->GetAt(id);
        if (id == 0xFFFF) break;
        WriteEventFields(bs, id, p1, p2, type);
        SendEvent(bs);
        if (!v) break;
        CVehicleGta* gta = v->m_pVehicle;
        if (!gta) break;
        int& inModShop = v->m_bInModShop;
        if (p1) {
            inModShop = 1;
        } else {
            v->SetColor(gta->primaryColor, gta->secondaryColor);
            inModShop = 0;
        }
        break;
    }
    }
}

// Bodies of the opcode handlers (esi is GTA's CRunningScript).
void __cdecl ScriptEventOpcodeBody(void* script) {
    samp::Thiscall<void>(0x464080, script, 4);   // CRunningScript::CollectParameters
    G<int>(0x1011884C) = *reinterpret_cast<int*>(0xA43C7C);   // ScriptParams[1..3], [0]
    G<int>(0x10118850) = *reinterpret_cast<int*>(0xA43C80);
    G<int>(0x10118854) = *reinterpret_cast<int*>(0xA43C84);
    G<int>(0x10118848) = *reinterpret_cast<int*>(0xA43C78);
    orig::SendScriptEvent(G<int>(0x1011884C), G<int>(0x10118850), G<int>(0x10118854), G<int>(0x10118848));
}
void __cdecl NotDrivingOpcodeBody(void* script) {
    G<void*>(0x1011885C) = script;
    G<int>(0x10118858) = 1;
    if (samp::pGame()) {
        G<CPlayerPed*>(0x10118840) = samp::pGame()->FindPlayerPed();
        if (G<CPlayerPed*>(0x10118840)->Unk_100AB5E0() && !G<CPlayerPed*>(0x10118840)->IsAPassenger())
            G<int>(0x10118858) = 0;
    }
    samp::Thiscall<void>(0x4859D0, G<void*>(0x1011885C), G<int>(0x10118858));   // CRunningScript::UpdateCompareFlag
}

// 0x10002070: the "script event" opcode: 4 parameters -> SendScriptEvent, back to the opcode loop at 0x47BF2B.
__declspec(naked) void ScriptEventOpcode() {
    __asm {
        pushad
        push esi
        call ScriptEventOpcodeBody
        add esp, 4
        popad
        mov ebx, 0x47BF2B
        jmp ebx
    }
}

// 0x10001C10: a condition opcode: false if the local player is driving.
__declspec(naked) void NotDrivingOpcode() {
    __asm {
        pushad
        push esi
        call NotDrivingOpcodeBody
        add esp, 4
        popad
        mov ebx, 0x47BF2B
        jmp ebx
    }
}

// 0x100A9BE0: unprotects memory and waits until the exe unpacker writes the expected byte to addr;
// after waiting, unprotects it once more.
void __cdecl WaitByteAndUnprotect(uint8_t* addr, uint32_t size, uint8_t expected) {
    DWORD old;
    VirtualProtect(addr, size, PAGE_EXECUTE_READWRITE, &old);
    if (expected != *reinterpret_cast<volatile uint8_t*>(addr)) {
        do Sleep(1);
        while (expected != *reinterpret_cast<volatile uint8_t*>(addr));
        VirtualProtect(addr, size, PAGE_EXECUTE_READWRITE, &old);
    }
}

// 0x100A9D00: CPopulation/streaming limits (0x550F46…0x551283, 0x54F3A1) and two stubs from samp.
void __cdecl PatchPopulationLimits() {
    orig::WaitByteAndUnprotect(0x551024, 7, 0x68);
    Poke<uint32_t>(0x551024, G<uint32_t>(0x101166C0));
    Poke<uint16_t>(0x551028, G<uint16_t>(0x101166C4));
    Poke<uint8_t>(0x55102A, G<uint8_t>(0x101166C6));
    Unprotect(0x55105F, 4);
    Poke<uint32_t>(0x55105F, 0x4E20);
    Unprotect(0x5510CF, 4);
    Poke<uint32_t>(0x5510CF, 0xFA0);
    Unprotect(0x550F46, 4);
    Poke<uint32_t>(0x550F46, 0x186A0);
    Unprotect(0x550F82, 4);
    Poke<uint32_t>(0x550F82, 0x1F40);
    Unprotect(0x550FBA, 4);
    Poke<uint32_t>(0x550FBA, 0x1388);
    Unprotect(0x551097, 4);
    Poke<uint32_t>(0x551097, 0xBB8);
    Unprotect(0x550FF2, 1);
    Poke<uint8_t>(0x550FF2, 0xF0);
    Unprotect(0x551283, 1);
    Poke<uint8_t>(0x551283, 0xF0);
    Unprotect(0x551140, 1);
    Poke<uint8_t>(0x551140, 0x5);
    Unprotect(0x551178, 1);
    Poke<uint8_t>(0x551178, 0x1);
    Unprotect(0x54F3A1, 4);
    Poke<uint32_t>(0x54F3A1, 0x1770);
    Unprotect(0x551106, 5);
    Poke<uint32_t>(0x551106, G<uint32_t>(0x101166C8));
    Poke<uint8_t>(0x55110A, G<uint8_t>(0x101166CC));
}

// 0x100A9E80: waits for gta_sa.exe to unpack and detects its version by the byte at 0x747483
// (0x89 is US -> 0x1026E870 = 1, 0xC8 is EU -> 2), then applies common patches and sets the streaming budget
// based on the amount of RAM. Returns 0 if the version isn't recognized.
int __cdecl DetectGameVersion() {
    uint8_t c = Peek8(0x747483);
    uintptr_t nopAt;
    if (c == 0x89) {
        G<int>(0x1026E870) = 1;
        goto us;
    }
    for (int waited = 0; c != 0xC8;) {
        if (Peek8(0xBA6831) == 1) return 0;
        Sleep(10);
        if (++waited > 6000) return 0;
        c = Peek8(0x747483);
        if (c == 0x89) {
            G<int>(0x1026E870) = 1;
            goto us;
        }
    }
    c = Peek8(0x747483);
    if (c == 0x89) {
        G<int>(0x1026E870) = 1;
        goto us;
    }
    if (c == 0xC8) {
        G<int>(0x1026E870) = 2;
        goto eu;
    }
    if (G<int>(0x1026E870) == 1) goto us;
    if (G<int>(0x1026E870) == 2) goto eu;
    goto common;
us:
    Unprotect(0x747483, 6);
    nopAt = 0x747483;
    goto nop6;
eu:
    Unprotect(0x7474D3, 6);
    nopAt = 0x7474D3;
nop6:
    Poke<uint8_t>(0xC8D4C0, 5);
    Fill(nopAt, 0x90, 6);
common:
    Unprotect(0x866CD8, 0xA);
    Unprotect(0x866CCC, 0xA);
    Poke<uint32_t>(0x866CD8, G<uint32_t>(0x100ECD34));
    Poke<uint16_t>(0x866CDC, G<uint16_t>(0x100ECD38));
    Poke<uint32_t>(0x866CCC, G<uint32_t>(0x100ECD34));
    Poke<uint16_t>(0x866CD0, G<uint16_t>(0x100ECD38));
    Unprotect(0x745B87, 0x44);
    Fill(0x745B87, 0x90, 0x44);
    Unprotect(0x7459E1, 2);
    Fill(0x7459E1, 0x90, 2);
    orig::WaitByteAndUnprotect(0x561872, 0x1E, 0x85);
    PatchBytes(0x561872, "\x33\xC0", 2);   // xor eax, eax
    Fill(0x561874, 0x90, 0x1B);

    MEMORYSTATUSEX ms;
    ms.dwLength = sizeof(ms);
    GlobalMemoryStatusEx(&ms);
    const uint32_t mb = static_cast<uint32_t>(ms.ullTotalPhys >> 20);
    G<uint32_t>(0x1026B128) = mb;
    if (mb > 4000)
        G<uint32_t>(0x1026B12C) = 1024u << 20;   // MB
    else if (mb > 2000)
        G<uint32_t>(0x1026B12C) = 512u << 20;
    else if (mb > 1000)
        G<uint32_t>(0x1026B12C) = 256u << 20;
    else
        G<uint32_t>(0x1026B12C) = mb > 500 ? 128u << 20 : 96u << 20;
    Unprotect(0x5B8E6A, 4);
    Poke<uint32_t>(0x5B8E6A, G<uint32_t>(0x1026B12C));   // streaming memory budget
    orig::WaitByteAndUnprotect(0x4083C0, 1, 0xB8);
    Poke<uint8_t>(0x4083C0, 0xC3);
    Unprotect(0x590099, 5);
    Fill(0x590099, 0x90, 5);
    Unprotect(0x53E94C, 1);
    Poke<uint8_t>(0x53E94C, 0x2);
    Unprotect(0x731F60, 4);
    Poke<uint32_t>(0x731F60, 0x4E20);
    return 1;
}

// 0x100AA130: CPedModelInfo pool (0x44 bytes each, vtable 0x85BDC0) in samp.dll at 0x101C9468.
void __cdecl RelocatePedModelInfos() {
    for (uintptr_t p = samp::VA(0x101C9468); p != samp::VA(0x101CE924); p += 0x44) {
        Poke<uint32_t>(p, 0x85BDC0);
        std::memset(reinterpret_cast<void*>(p + 4), 0, 0x40);
    }
    Unprotect(0x4C67AD, 4);
    Poke<uint32_t>(0x4C67AD, samp::VA(0x101C9468));
}

// 0x100AA180: CAtomicModelInfo pool (0x20 bytes each, vtable 0x85BBF0) in samp.dll at 0x101CE928;
// the references to it are a table of 14 GTA addresses at 0x10116708.
void __cdecl RelocateAtomicModelInfos() {
    for (uintptr_t p = samp::VA(0x101CE928); p != samp::VA(0x1026AD28); p += 0x20) {
        Poke<uint32_t>(p, 0x85BBF0);
        std::memset(reinterpret_cast<void*>(p + 4), 0, 0x1C);
    }
    for (uintptr_t i = 0; i != 0x38; i += 4) {
        Unprotect(G<uint32_t>(0x10116708 + i), 4);
        Poke<uint32_t>(G<uint32_t>(0x10116708 + i), samp::VA(0x101CE928));
    }
}

// 0x100AA1F0: array 0x101A2368 (0x9C40 dwords) replaces a GTA array; reference tables for each version
// (US 0x10116740/0x101167B0, EU 0x10116778/0x10116890), then the common references and clearing 0xB7D0B8.
void __cdecl RelocateModelArrays() {
    std::memset(&G<uint8_t>(0x101A2368), 0, 0x9C40 * 4);
    for (uintptr_t i = 0; i != 0x38; i += 4) {
        uintptr_t a;
        if (G<int>(0x1026E870) == 1) {
            Unprotect(G<uint32_t>(0x10116740 + i), 4);
            a = G<uint32_t>(0x10116740 + i);
        } else if (G<int>(0x1026E870) == 2) {
            Unprotect(G<uint32_t>(0x10116778 + i), 4);
            a = G<uint32_t>(0x10116778 + i);
        } else {
            continue;
        }
        Poke<uint32_t>(a, samp::VA(0x101A2368));
    }
    for (uintptr_t i = 0; i != 0xE0; i += 4) {
        uintptr_t a;
        if (G<int>(0x1026E870) == 1) {
            Unprotect(G<uint32_t>(0x101167B0 + i), 8);
            a = G<uint32_t>(0x101167B0 + i);
        } else if (G<int>(0x1026E870) == 2) {
            Unprotect(G<uint32_t>(0x10116890 + i), 8);
            a = G<uint32_t>(0x10116890 + i);
        } else {
            continue;
        }
        Poke<uint32_t>(a + 3, samp::VA(0x101A2368));
    }
    for (uintptr_t i = 0; i != 0x2C; i += 4) {
        Unprotect(G<uint32_t>(0x10116970 + i), 8);
        Poke<uint32_t>(G<uint32_t>(0x10116970 + i) + 3, samp::VA(0x101A236C));
    }
    for (uintptr_t i = 0; i != 0x10; i += 4) {
        Unprotect(G<uint32_t>(0x1011699C + i), 4);
        Poke<uint32_t>(G<uint32_t>(0x1011699C + i), samp::VA(0x101C9468));
    }
    Unprotect(0x564DC7, 4);
    Poke<uint32_t>(0x564DC7, samp::VA(0x101BE568));
    Unprotect(0x40936A, 4);
    Poke<uint32_t>(0x40936A, samp::VA(0x101A236C));
    std::memset(reinterpret_cast<void*>(0xB7D0B8), 0, 0x7080 * 4);
}

// 0x100AA4D0: copies a 0x400-byte table from 0x101169B0 to 0x1026AD28 and points GTA at the copy.
void __cdecl RelocateTable1026AD28() {
    std::memcpy(&G<uint8_t>(0x1026AD28), &G<uint8_t>(0x101169B0), 0x400);
    Unprotect(0x44B1C1, 4);
    Poke<uint32_t>(0x44B1C1, samp::VA(0x1026AD28));
    Unprotect(0x4C8390, 4);
    Poke<uint32_t>(0x4C8390, samp::VA(0x1026AD28));
    Unprotect(0x4C8399, 4);
    Poke<uint32_t>(0x4C8399, samp::VA(0x1026AD29));
    Unprotect(0x4C83A3, 4);
    Poke<uint32_t>(0x4C83A3, samp::VA(0x1026AD2A));
    Unprotect(0x5817CC, 4);
    Poke<uint32_t>(0x5817CC, samp::VA(0x1026AD28));
    Unprotect(0x582176, 4);
    Poke<uint32_t>(0x582176, samp::VA(0x1026AD28));
    Unprotect(0x6A6FFA, 4);
    Poke<uint32_t>(0x6A6FFA, samp::VA(0x1026AD28));
}

// 0x100AA620: the main set of GTA memory patches (CGame::Unk_100A01D0 calls it before 0x100A5BC0).
// A long list of writes in the same order as in the original, with branches for the US and EU versions.
void __cdecl ApplyGamePatches() {
    if (G<int>(0x1026E870) == 1) {
        G<uint32_t>(0x10151350) = 0x7EE2A0;
        G<uint32_t>(0x10151354) = 0x7EE2A9;
    } else {
        G<uint32_t>(0x10151350) = 0x7EE2E0;
        G<uint32_t>(0x10151354) = 0x7EE2E9;
    }
    orig::RelocateModelArrays();
    orig::RelocatePedModelInfos();
    orig::RelocateTable1026AD28();
    orig::RelocateAtomicModelInfos();
    orig::PatchPopulationLimits();
    Unprotect(0x4DF7E2, 2);
    Fill(0x4DF7E2, 0x90, 5);
    Unprotect(0x5B8FE4, 1);
    Poke<uint8_t>(0x5B8FE4, 0x7F);
    Unprotect(0x5720A5, 5);
    Fill(0x5720A5, 0x90, 5);
    Unprotect(0x53C159, 5);
    Fill(0x53C159, 0x90, 5);
    Unprotect(0x53C136, 5);
    Fill(0x53C136, 0x90, 5);
    const uintptr_t nop748 = G<int>(0x1026E870) == 1 ? 0x748063 : 0x7480B3;   // US / EU
    Unprotect(nop748, 5);
    Fill(nop748, 0x90, 5);
    Unprotect(0x58FBE9, 5);
    Fill(0x58FBE9, 0x90, 5);
    Unprotect(0x86D1EC, 1);
    Poke<uint8_t>(0x86D1EC, 0x0);
    Unprotect(0x53C090, 5);
    Fill(0x53C090, 0x90, 5);
    Unprotect(0x440833, 8);
    Fill(0x440833, 0x90, 8);
    Unprotect(0x53EA08, 0xA);
    Fill(0x53EA08, 0x90, 10);
    Unprotect(0x71162C, 1);
    Poke<uint8_t>(0x71162C, 0x50);
    Unprotect(0x609C08, 0x27);
    Fill(0x609C08, 0x90, 39);
    Unprotect(0x56E0FA, 0x12);
    Fill(0x56E0FA, 0x90, 18);
    Unprotect(0x6BC9EB, 2);
    Fill(0x6BC9EB, 0x90, 2);
    Unprotect(0x4BC6C1, 3);
    PatchBytes(0x4BC6C1, "\xB0\x00\x90", 3);
    Unprotect(0x44AC75, 5);
    PatchBytes(0x44AC75, "\xB0\x01\x90\x90\x90", 5);
    Unprotect(0x5B47B0, 1);
    Poke<uint8_t>(0x5B47B0, 0xC3);
    Unprotect(0x5E63A6, 0x13);
    Fill(0x5E63A6, 0x90, 19);
    Unprotect(0x621AEA, 0xC);
    Fill(0x621AEA, 0x90, 12);
    Unprotect(0x62D331, 0xB);
    Fill(0x62D331, 0x90, 11);
    Unprotect(0x741FFF, 0x1B);
    Fill(0x741FFF, 0x90, 27);
    Unprotect(0x704E8A, 5);
    Fill(0x704E8A, 0x90, 5);
    Unprotect(0x4090A0, 1);
    Poke<uint8_t>(0x4090A0, 0xC3);
    Unprotect(0x441482, 5);
    Fill(0x441482, 0x90, 5);
    Unprotect(0x588BE0, 1);
    Poke<uint8_t>(0x588BE0, 0xC3);
    Unprotect(0x53C06A, 5);
    Fill(0x53C06A, 0x90, 5);
    Unprotect(0x434272, 5);
    Fill(0x434272, 0x90, 5);
    Unprotect(0x60D64D, 2);
    Poke<uint8_t>(0x60D64E, 0x84);
    Unprotect(0x542485, 0xB);
    Fill(0x542485, 0x90, 11);
    Unprotect(0x612710, 3);
    PatchBytes(0x612710, "\x33\xC0\xC3", 3);
    Unprotect(0x613BA7, 5);
    Fill(0x613BA7, 0x90, 5);
    Unprotect(0x609A4E, 6);
    Fill(0x609A4E, 0x90, 6);
    Unprotect(0x6F8CF8, 0xC);
    Fill(0x6F8CF8, 0x90, 5);
    Poke<uint32_t>(0x6F8CFD, G<uint32_t>(0x101166D0));
    Poke<uint16_t>(0x6F8D01, G<uint16_t>(0x101166D4));
    Poke<uint8_t>(0x6F8D03, G<uint8_t>(0x101166D6));
    Unprotect(0x53C1C1, 5);
    Fill(0x53C1C1, 0x90, 5);
    Unprotect(0x540040, 0xA);
    PatchBytes(0x540040, "\x90\x90\x90\x90\x90\x90\x85\xC9\x74", 9);
    Unprotect(0x56E5AD, 5);
    Fill(0x56E5AD, 0x90, 5);
    Unprotect(0x541DF5, 5);
    Unprotect(0x609CB4, 5);
    Fill(0x609CB4, 0x90, 5);
    Unprotect(0x60F2C4, 0x19);
    Fill(0x60F2C4, 0x90, 25);
    Unprotect(0x6B18F1, 5);
    Fill(0x6B18F1, 0x90, 5);
    Unprotect(0x6B9298, 5);
    Fill(0x6B9298, 0x90, 5);
    Unprotect(0x6F1793, 5);
    Fill(0x6F1793, 0x90, 5);
    Unprotect(0x6F86B6, 5);
    Fill(0x6F86B6, 0x90, 5);
    Unprotect(0x47C477, 1);
    Poke<uint8_t>(0x47C477, 0xEB);
    Unprotect(0x53A984, 2);
    PatchBytes(0x53A984, "\xEB\x77", 2);
    Unprotect(0x60F289, 8);
    Fill(0x60F289, 0x90, 8);
    Unprotect(0x60F29D, 0x13);
    Fill(0x60F29D, 0x90, 19);
    Unprotect(0x58DB5F, 9);
    PatchBytes(0x58DB5F, "\xBD\x00\x00\x00\x00\x90\x90\x90\x90", 9);
    Unprotect(0x575B0E, 5);
    Fill(0x575B0E, 0x90, 5);
    Unprotect(0x63ADC8, 6);
    Fill(0x63ADC8, 0x90, 6);
    Unprotect(0x58FC2E, 0x1E);
    Fill(0x58FC2E, 0x90, 30);
    Unprotect(0x5E1E70, 2);
    PatchBytes(0x5E1E70, "\x33\xC0", 2);
    Unprotect(0x6A8500, 0x77);
    Fill(0x6A8500, 0xC3, 119);
    Unprotect(0x593D7C, 5);
    Fill(0x593D7C, 0x90, 5);
    if (G<int>(0x1026E870) == 1) {
        Unprotect(0x7469AF, 2);
        PatchBytes(0x7469AF, "\x33\xC0", 2);   // xor eax, eax
    } else {
        Unprotect(0x7469FF, 2);
        PatchBytes(0x7469FF, "\x33\xC0", 2);
    }
    Unprotect(0x61E0C2, 4);
    Poke<uint32_t>(0x61E0C2, samp::VA(0x10116700));
    Unprotect(0x454CC9, 4);
    Poke<uint32_t>(0x454CC9, samp::VA(0x10116704));
    Unprotect(0x5952A6, 5);
    Fill(0x5952A6, 0x90, 5);
    Unprotect(0x6884C4, 6);
    Unprotect(0x688200, 6);
    Fill(0x688200, 0x90, 6);
    Fill(0x6884C4, 0x90, 6);
    Unprotect(0x570535, 0xF);
    Fill(0x570535, 0x90, 15);
    Unprotect(0x5E7847, 0x11);
    Fill(0x5E7847, 0x90, 17);
    Unprotect(0x570546, 0xAF);
    Fill(0x570546, 0x90, 175);
    Unprotect(0x6D1874, 0x18);
    for (int i = 0; i < 6; ++i) Poke<uint32_t>(0x6D1874 + i * 4, 0x6D17D5);
    Unprotect(0x64DB49, 9);
    Fill(0x64DB49, 0x90, 9);
    Unprotect(0x64BC9F, 9);
    Fill(0x64BC9F, 0x90, 9);
    Unprotect(0x64B872, 9);
    Fill(0x64B872, 0x90, 9);
    Unprotect(0x5E7D62, 5);
    PatchBytes(0x5E7D62, "\x5E\x5D\xC2\x1C\x00", 5);
    Unprotect(0x6348F6, 4);
    Poke<uint32_t>(0x6348F6, 0xFFFFFFFF);
    Unprotect(0x634DE2, 4);
    Poke<uint32_t>(0x634DE2, 0xFFFFFFFF);
    Unprotect(0x71A220, 0x400);
    Poke<uint8_t>(0x71A223, 0x3);
    Poke<uint8_t>(0x71A247, 0x3);
    Poke<uint8_t>(0x71A26A, 0x3);
    Poke<uint8_t>(0x71A282, 0x3);
    Poke<uint8_t>(0x71A2E5, 0x3);
    Poke<uint8_t>(0x71A37F, 0x3);
    Poke<uint8_t>(0x71A3AC, 0x3);
    Poke<uint8_t>(0x71A3BB, 0x3);
    Poke<uint8_t>(0x71A4B9, 0x3);
    Poke<uint8_t>(0x71A518, 0x3);
    Poke<uint8_t>(0x71A525, 0x3);
    Poke<uint8_t>(0x71A53C, 0x3);
    Poke<uint8_t>(0x71A54B, 0x3);
    Poke<uint8_t>(0x71A5B6, 0x3);
    Poke<uint8_t>(0x71A5D5, 0x3);
    Unprotect(0x7361B2, 4);
    Poke<uint32_t>(0x7361B2, samp::VA(0x101166DC));
    Unprotect(0x7361CB, 4);
    Poke<uint32_t>(0x7361CB, samp::VA(0x101166D8));
    Unprotect(0x7361E0, 4);
    Poke<uint32_t>(0x7361E0, samp::VA(0x101166DC));
    Unprotect(0x7361F5, 4);
    Poke<uint32_t>(0x7361F5, samp::VA(0x101166D8));
    Unprotect(0x524582, 5);
    Fill(0x524582, 0x90, 5);
    Unprotect(0x712025, 1);
    Poke<uint8_t>(0x712025, 0x1);
    Unprotect(0x858B90, 4);
    Unprotect(0x53BF28, 5);
    Fill(0x53BF28, 0x90, 5);
    Unprotect(0x859520, 8);
    Unprotect(0xC17044, 8);
    Unprotect(0x4C3A5B, 0xA);
    Fill(0x4C3A5B, 0x90, 10);
    Unprotect(0x47BF54, 4);
    orig::InstallScriptOpcodeHooks();
}
} // namespace gamehooks

void InjectGtaPatches() {
    RH_FN("gamehooks::InstallScriptOpcodeHooks", 0x100020E0, &gamehooks::InstallScriptOpcodeHooks);
    RH_FN("gamehooks::NotDrivingOpcode", 0x10001C10, &gamehooks::NotDrivingOpcode);
    RH_FN("gamehooks::SendScriptEvent", 0x10001CC0, &gamehooks::SendScriptEvent);
    RH_FN("gamehooks::ScriptEventOpcode", 0x10002070, &gamehooks::ScriptEventOpcode);
    RH_FN("gamehooks::WaitByteAndUnprotect", 0x100A9BE0, &gamehooks::WaitByteAndUnprotect);
    RH_FN("gamehooks::PatchPopulationLimits", 0x100A9D00, &gamehooks::PatchPopulationLimits);
    RH_FN("gamehooks::DetectGameVersion", 0x100A9E80, &gamehooks::DetectGameVersion);
    RH_FN("gamehooks::RelocatePedModelInfos", 0x100AA130, &gamehooks::RelocatePedModelInfos);
    RH_FN("gamehooks::RelocateAtomicModelInfos", 0x100AA180, &gamehooks::RelocateAtomicModelInfos);
    RH_FN("gamehooks::RelocateModelArrays", 0x100AA1F0, &gamehooks::RelocateModelArrays);
    RH_FN("gamehooks::RelocateTable1026AD28", 0x100AA4D0, &gamehooks::RelocateTable1026AD28);
    RH_FN("gamehooks::ApplyGamePatches", 0x100AA620, &gamehooks::ApplyGamePatches);
}
