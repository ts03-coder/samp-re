// Game layer leftovers still in use, 0x1009F730–0x100A7424: CFont wrappers, patched GTA calls, player colors,
// pads of remote players, CMenu (GTA menus), model info and clones for custom models.
#include "CGame.h"
#include "GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cstring>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline uint32_t* PlayerColors() { return &G<uint32_t>(0x10151578); }   // 4000 colors
inline uint8_t* Pads() { return &G<uint8_t>(0x10152650); }              // player pads, 0x134 bytes each
inline void** CustomModelInfos() { return G<void**>(0x10114AF0); }
inline void* Chat() { return G<void*>(0x1026E8C8); }
// Writes call/jmp rel32 to a samp.dll function into GTA code (VirtualProtect only while writing).
void PatchRel32(uintptr_t at, uint8_t op, uintptr_t sampTarget) {
    DWORD old, tmp;
    VirtualProtect(reinterpret_cast<void*>(at), 5, PAGE_EXECUTE_READWRITE, &old);
    *reinterpret_cast<uint8_t*>(at) = op;
    *reinterpret_cast<int32_t*>(at + 1) = static_cast<int32_t>(samp::VA(sampTarget) - (at + 5));
    VirtualProtect(reinterpret_cast<void*>(at), 5, old, &tmp);
}
}

// ---- GTA CFont: jumps with the same arguments ----
namespace font {
// 0x1009F730 — CFont::PrintString(x, y, text).
int __cdecl PrintString(float x, float y, const char* s) { return samp::Cdecl<int>(0x71A700, x, y, s); }
#define SAMP_JMP(name, addr) __declspec(naked) void name() { __asm { mov eax, addr } __asm { jmp eax } }
SAMP_JMP(SetColor, 0x719430)            // 0x1009F750
SAMP_JMP(SetDropColor, 0x719510)        // 0x1009F760
SAMP_JMP(SetEdge, 0x719590)             // 0x1009F770
SAMP_JMP(SetJustify, 0x719600)          // 0x1009F780
SAMP_JMP(SetScale, 0x719380)            // 0x1009F790
SAMP_JMP(SetOrientation, 0x719610)      // 0x1009F7A0
SAMP_JMP(SetFontStyle, 0x719490)        // 0x1009F7B0
SAMP_JMP(SetProportional, 0x7195B0)     // 0x1009F7C0
SAMP_JMP(SetBackground, 0x7195C0)       // 0x1009F7E0
SAMP_JMP(SetBackgroundColor, 0x7195E0)  // 0x1009F7F0
SAMP_JMP(SetWrapx, 0x7194D0)            // 0x1009F800
SAMP_JMP(SetCentreSize, 0x7194E0)       // 0x1009F810
SAMP_JMP(SetDropShadowPosition, 0x719570) // 0x1009F820
SAMP_JMP(InsertControlKeys, 0x69E160)   // 0x1009F840 CMessages::InsertPlayerControlKeysInString
#undef SAMP_JMP
// 0x1009F830: same as in the original, returns the address of CMessages::InsertNumberInString instead of calling it,
// so numbers never get inserted into textdraws.
__declspec(naked) void InsertNumbers() {
    __asm {
        mov eax, 0x69DE90
        ret
    }
}
} // namespace font

namespace game {
// 0x100A68D0: patches calls in GTA code to go to samp's handlers (0x100A50D0, 0x100A4EF0, 0x100A5190, 0x100A51E0).
void __cdecl InstallGtaCallPatches() {
    PatchRel32(0x742495, 0xE8, 0x100A50D0);
    PatchRel32(0x7424EC, 0xE8, 0x100A50D0);
    PatchRel32(0x742548, 0xE8, 0x100A50D0);
    PatchRel32(0x740721, 0xE8, 0x100A4EF0);
    PatchRel32(0x740B69, 0xE8, 0x100A4EF0);
    PatchRel32(0x736247, 0xE8, 0x100A4EF0);
    PatchRel32(0x7424CB, 0xE8, 0x100A5190);
    PatchRel32(0x73AC4B, 0xE8, 0x100A51E0);
}
// 0x100A6A80: friendly fire on vehicles: jmp 0x6D7C90 -> 0x100A4C20.
void __cdecl InstallVehicleFriendlyFirePatch() { PatchRel32(0x6D7C90, 0xE9, 0x100A4C20); }
// 0x100A6AD0 / 0x100A6AF0: player color (id < 4000); 1004–1006 are fixed colors, outside the table the id itself is returned.
void __stdcall SetPlayerColor(uint32_t id, uint32_t color) {
    if (id < 4000) PlayerColors()[id] = color;
}
uint32_t __stdcall GetPlayerColor(uint32_t id) {
    if (id == 1004) return 0x89A4C440;
    if (id == 1005) return 0xAA0000FF;
    if (id == 1006) return 0xE2C063FF;
    if (id < 4000) return PlayerColors()[id];
    return id;
}
// 0x100A6B40: default colors (1000 entries from 0x10113B30).
void __cdecl ResetPlayerColors() { std::memcpy(PlayerColors(), &G<uint32_t>(0x10113B30), 1000 * 4); }
// 0x100A6C00 / 0x100A6C90 / 0x100A6CA0: a player's pad: write / address / clear.
void __cdecl SetPad(int slot, const void* src) { std::memcpy(Pads() + slot * 0x134, src, 0x134); }
void* __cdecl GetPadState() { return G<void*>(0x10114AD0); }   // 0x100A6C70: GTA's local player pad
uint8_t* __cdecl PadOf(int slot) { return Pads() + slot * 0x134; }
void __cdecl ClearPad(int slot) { std::memset(Pads() + slot * 0x134, 0, 0x134); }
// 0x100A70E0: moves GTA code references from the CModelInfo* array 0xA9B0C8 to ours (0x10114AF0). The table has
// 707 entries {instruction address, expected opcode} per version (US 0x10114AF8, EU 0x101158C8).
// In mov/cmp r,[mem+X] (8B/89/39) the array address is at +3, in mov esi/edi,imm (BE/BF) at +1.
int __cdecl RedirectModelInfoRefs() {
    for (uintptr_t i = 0; i != 0xDCF; i += 5) {
        uint8_t* code;
        uint8_t op;
        if (G<int>(0x1026E870) == 1) {
            code = G<uint8_t*>(0x10114AF8 + i);
            op = G<uint8_t>(0x10114AFC + i);
        } else {
            code = G<uint8_t*>(0x101158C8 + i);
            op = G<uint8_t>(0x101158CC + i);
        }
        if (op != *code) continue;
        if (op == 0x8B || op == 0x89 || op == 0x39) {
            samp::Cdecl<void>(0x100A9C30, code + 3, 4);   // game::UnprotectMemory
            *reinterpret_cast<void***>(code + 3) = CustomModelInfos();
        } else if (op == 0xBE || op == 0xBF) {
            samp::Cdecl<void>(0x100A9C30, code + 1, 4);   // game::UnprotectMemory
            *reinterpret_cast<void***>(code + 1) = CustomModelInfos();
        }
    }
    G<int>(0x101A22FC) = 1;
    return 1;
}
// 0x100A7170: our own CModelInfo* array (0xFFFF slots): copies GTA's 20000 entries, redirects the references
// and installs the CStreaming stub.
int __cdecl InitCustomModelInfos() {
    std::memset(&G<uint8_t>(0x10162300), 0, 0xFFFF * 4);
    std::memcpy(CustomModelInfos(), reinterpret_cast<void*>(0xA9B0C8), 0x4E20 * 4);
    samp::Cdecl<int>(0x100A70E0);   // game::RedirectModelInfoRefs
    samp::Cdecl<void>(0x100A68B0);  // gamehooks::InstallStreamingIndexHook
    return 1;
}
// 0x100A71B0: CModelInfo by id: from our model table (0x10114AF0) if it is enabled, otherwise from GTA's.
void* __stdcall GetModelInfo(int id) {
    if (G<int>(0x101A22FC)) return CustomModelInfos()[id];
    if (id < 0 || id > 20000) return nullptr;
    return reinterpret_cast<void**>(0xA9B0C8)[id];
}
// 0x100A71F0: clones the CPedModelInfo (0x44 bytes) of model base under a new id. Uses samp's CRT memory,
// which isn't freed on failure, same as in the original.
void* __cdecl ClonePedModelInfo(int base, int id) {
    void* mem = samp::Cdecl<void*>(0x100C71BA, 1, 0x44);   // SampCalloc
    void* src = GetModelInfo(base);
    if (!src || !samp::Stdcall<int>(0x100B3540, base)) return nullptr;   // game::IsPedModel
    std::memcpy(mem, src, 0x44);
    CustomModelInfos()[id] = mem;
    return mem;
}
// 0x100A7240: clones the CAtomicModelInfo (0x20 bytes) of model base under a new id (if it doesn't exist yet). Uses samp's CRT memory.
void* __cdecl CloneAtomicModelInfo(int base, int id) {
    if (void* mi = CustomModelInfos()[id]) return mi;
    void* mem = samp::Cdecl<void*>(0x100C71BA, 1, 0x20);
    void* src = GetModelInfo(base);
    if (!src || !samp::Stdcall<int>(0x100B3C50, src)) return nullptr;   // ModelHasDrawDist; mem leaks, same as in the original
    std::memcpy(mem, src, 0x20);
    CustomModelInfos()[id] = mem;
    return mem;
}
// 0x100A72A0: frees our CModelInfo for an id.
void __cdecl FreeCustomModelInfo(int id) {
    if (void* mi = CustomModelInfos()[id]) {
        samp::Cdecl<void>(0x100C7275, mi);   // crt::free
        CustomModelInfos()[id] = nullptr;
    }
}
// 0x100A72D0: TXD of a model: finds the slot by name, or adds one and loads it from a file, then makes it current.
bool __cdecl LoadModelTxd(int model, const char* txd, const char* path) {
    int slot = samp::Cdecl<int>(0x100B2FF0, txd);   // TxdFindSlot
    if (slot == -1) {
        slot = samp::Cdecl<int>(0x100B3010, txd);   // TxdAddSlot
        if (!samp::Cdecl<int>(0x100B5530, path)) return false;   // FileExists
        samp::Cdecl<int>(0x100B3030, slot, path);  // TxdLoad
    }
    samp::Stdcall<void>(0x100B3DD0, model, slot);  // SetModelTxd
    samp::Cdecl<int>(0x100B3080);                  // TxdPushCurrent
    samp::Cdecl<int>(0x100B30A0, slot);            // TxdSetCurrent
    return true;
}
// 0x100A7340: custom ped model: clones base -> id, TXD, clump from a DFF in memory.
int __cdecl LoadCustomPedModel(int base, int id, const char* txd, const void* dff, const char* txdPath) {
    if (!samp::Cdecl<void*>(0x100A71F0, base, id)) return 0;   // game::ClonePedModelInfo
    if (!LoadModelTxd(id, txd, txdPath)) return 0;
    void* clump = samp::Cdecl<void*>(0x100B1680, dff);   // rw::LoadClumpFromMemory
    if (!clump) return 0;
    samp::Stdcall<void>(0x100B3D40, id, clump);   // game::Unk_100B3D40
    return 1;
}
// 0x100A73A0: custom object model: clones base -> id, TXD, atomic from a DFF in memory.
int __cdecl LoadCustomObjectModel(int base, int id, const char* txd, const void* dff, const char* txdPath) {
    G<int>(0x101A2300) = id;
    if (!CloneAtomicModelInfo(base, id)) return 0;
    if (!LoadModelTxd(id, txd, txdPath)) {
        if (Chat()) samp::Cdecl<void>(0x10067970, Chat(), "[error] Failed to load texture for model ID: %d", id);
        return 0;
    }
    if (samp::Cdecl<void*>(0x100B1730, dff, id)) return 1;   // rw::LoadAtomicFromMemory
    if (Chat()) samp::Cdecl<void>(0x10067970, Chat(), "[error] Failed to load model ID: %d", id);
    return 0;
}
// 0x100A7430: reads collision chunk 0x253F2FF from an RW stream (up to 256 KB): COL3 goes to model G(0x101A2300).
int __cdecl ReadCustomCollision(void* stream, uint32_t size) {
    if (size > 0x40000) return 0;
    uint8_t* buf = samp::Cdecl<uint8_t*>(0x100C71BA, 1, size);   // SampCalloc
    samp::Cdecl<void>(0x100B15B0, stream, buf, size);   // rw::StreamRead
    if (*reinterpret_cast<uint32_t*>(buf) != 0x334C4F43) {   // 'COL3'
        if (Chat()) samp::Cdecl<void>(0x10067970, Chat(), "[Error] not a COL3 collision");
        samp::Cdecl<void>(0x100C7275, buf);   // crt::free
        return 0;
    }
    if (void* col = samp::Cdecl<void*>(0x100B5FC0)) {   // game::Unk_100B5FC0: a new CColModel
        if (samp::Cdecl<int>(0x100B5FF0, buf, size, col)) {   // game::Unk_100B5FF0
            samp::Stdcall<void>(0x100B3DA0, G<int>(0x101A2300), col);   // game::Unk_100B3DA0
            samp::Cdecl<void>(0x100C7275, buf);   // crt::free
            return 1;
        }
        if (Chat()) samp::Cdecl<void>(0x10067970, Chat(), "[Error] model loader failed to load col.");
    } else {
        if (Chat()) samp::Cdecl<void>(0x10067970, Chat(), "[Error] model loader failed to allocated a new col.");
    }
    samp::Cdecl<void>(0x100C7275, buf);   // crt::free
    return 0;
}
// 0x100A7500: registers a plugin for chunk 0x253F2FF with reader 0x100A7430.
void __cdecl RegisterCollisionChunk() {
    samp::Cdecl<void>(0x100B1910, 0x253F2FF);   // rw::Unk_100B1910
    samp::Cdecl<void>(0x100B1970, 0x253F2FF, samp::VA(0x100A7430));   // rw::Unk_100B1970, game::ReadCustomCollision
}
} // namespace game

// ---- CMenu ----
CMenu* CMenu::ConstructImpl(const char* title, float x, float y, uint32_t columns, float w1, float w2, const void* interaction) {
    for (int i = 0; i < 12; ++i) {
        F<char>(this, 0x21 + i * 0x40) = 0;
        F<char>(this, 0x41 + i * 0x40) = 0;
    }
    F<char>(this, 1) = 0;
    F<char>(this, 0x321) = 0;
    F<char>(this, 0x341) = 0;
    std::strcpy(&F<char>(this, 1), title);
    F<float>(this, 0x361) = x;
    F<float>(this, 0x369) = w1;
    F<uint8_t>(this, 0x371) = static_cast<uint8_t>(static_cast<uint8_t>(columns) == 2 ? 2 : 1);
    F<float>(this, 0x365) = y;
    F<float>(this, 0x36D) = w2;
    std::memcpy(&F<uint8_t>(this, 0x372), interaction, 0x40);
    F<int>(this, 0x3B4) = 0;
    return this;
}
void CMenu::SetItem(uint8_t column, uint8_t row, const char* text) { std::strcpy(&F<char>(this, 0x21 + (column + row * 2) * 0x20), text); }
void CMenu::SetColumnHeader(uint8_t column, const char* text) { std::strcpy(&F<char>(this, 0x321 + column * 0x20), text); }
char* CMenu::GetItemImpl(uint8_t column, uint8_t row) { return &F<char>(this, 0x21 + (column + row * 2) * 0x20); }
char* CMenu::GetTitleImpl() { return &F<char>(this, 1); }
char* CMenu::GetColumnTitleImpl(uint8_t column) { return &F<char>(this, 0x321 + column * 0x20); }
void CMenu::Hide() { ScriptCommand(0x100ECB2C, F<int>(this, 0x3B4)); }
const char* CMenu::GetItemKey(uint8_t row, uint8_t column) {
    int off = (column + row * 2) * 0x20;
    if (!F<char>(this, 0x21 + off)) return reinterpret_cast<const char*>(samp::VA(0x100ECBA4));   // "DUMMY"
    return reinterpret_cast<const char*>(samp::VA(0x100FE0C8 + off));                         // "SAMPnnn"
}
uint8_t CMenu::GetSelectedRow() {
    if (!F<int>(this, 0x372)) return 0xFF;
    int row;
    ScriptCommand(0x100ECB90, F<int>(this, 0x3B4), &row);
    return static_cast<uint8_t>(row);
}
// 0x100A6EB0: creates a GTA menu (0x08D4), its columns (0x08DB, width 0x09DB) and which rows are enabled (0x08D9).
void CMenu::Show() {
    const char* dummy = reinterpret_cast<const char*>(samp::VA(0x100ECBA4));
    const char* title = F<char>(this, 1) ? reinterpret_cast<const char*>(samp::VA(0x100ECBBC)) : dummy;   // SAMPHED
    int cols = F<uint8_t>(this, 0x371);
    double width = (static_cast<double>(F<float>(this, 0x36D)) + F<float>(this, 0x369)) / cols;
    int& handle = F<int>(this, 0x3B4);
    ScriptCommand(0x100ECB40, title, static_cast<double>(F<float>(this, 0x361)), static_cast<double>(F<float>(this, 0x365)),
                  width, cols, F<int>(this, 0x372), 1, 1, &handle);
    for (int c = 0; c < cols && c < 2; ++c) {
        const char* hdr = F<char>(this, 0x321 + c * 0x20)
                              ? reinterpret_cast<const char*>(samp::VA(c ? 0x100ECBAC : 0x100ECBB4))   // SAMPRW2 / SAMPRW1
                              : dummy;
        const char* k[12];
        for (int r = 11; r >= 0; --r) k[r] = GetItemKey(static_cast<uint8_t>(r), static_cast<uint8_t>(c));
        ScriptCommand(0x100ECB54, handle, c, hdr, k[0], k[1], k[2], k[3], k[4], k[5], k[6], k[7], k[8], k[9], k[10], k[11]);
        ScriptCommand(0x100ECB68, handle, c, static_cast<int>(F<float>(this, 0x369)));   // both columns use the width at +0x369
    }
    for (int i = 0; i < 12; ++i) ScriptCommand(0x100ECB7C, handle, i, F<int>(this, 0x376 + i * 4));
}

void InjectFontMenuPadHooks() {
    RH_FN("font::PrintString",          0x1009F730, &font::PrintString);
    RH_FN("font::SetColor",             0x1009F750, &font::SetColor);
    RH_FN("font::SetDropColor",         0x1009F760, &font::SetDropColor);
    RH_FN("font::SetEdge",              0x1009F770, &font::SetEdge);
    RH_FN("font::SetJustify",           0x1009F780, &font::SetJustify);
    RH_FN("font::SetScale",             0x1009F790, &font::SetScale);
    RH_FN("font::SetOrientation",       0x1009F7A0, &font::SetOrientation);
    RH_FN("font::SetFontStyle",         0x1009F7B0, &font::SetFontStyle);
    RH_FN("font::SetProportional",      0x1009F7C0, &font::SetProportional);
    RH_FN("font::SetBackground",        0x1009F7E0, &font::SetBackground);
    RH_FN("font::SetBackgroundColor",   0x1009F7F0, &font::SetBackgroundColor);
    RH_FN("font::SetWrapx",             0x1009F800, &font::SetWrapx);
    RH_FN("font::SetCentreSize",        0x1009F810, &font::SetCentreSize);
    RH_FN("font::SetDropShadowPosition",0x1009F820, &font::SetDropShadowPosition);
    RH_FN("font::InsertNumbers",        0x1009F830, &font::InsertNumbers);
    RH_FN("font::InsertControlKeys",    0x1009F840, &font::InsertControlKeys);
    RH_FN("game::InstallGtaCallPatches",          0x100A68D0, &game::InstallGtaCallPatches);
    RH_FN("game::InstallVehicleFriendlyFirePatch", 0x100A6A80, &game::InstallVehicleFriendlyFirePatch);
    RH_FN("game::SetPlayerColor",       0x100A6AD0, &game::SetPlayerColor);
    RH_FN("game::GetPlayerColor",       0x100A6AF0, &game::GetPlayerColor);
    RH_FN("game::ResetPlayerColors",    0x100A6B40, &game::ResetPlayerColors);
    RH_FN("game::SetPad",               0x100A6C00, &game::SetPad);
    RH_FN("game::GetPadState",          0x100A6C70, &game::GetPadState);
    RH_FN("game::PadOf",                0x100A6C90, &game::PadOf);
    RH_FN("game::ClearPad",             0x100A6CA0, &game::ClearPad);
    RH_METHOD("CMenu::Construct",       0x100A6CE0, &CMenu::ConstructImpl);
    RH_METHOD("CMenu::SetItem",         0x100A6D80, &CMenu::SetItem);
    RH_METHOD("CMenu::SetColumnHeader", 0x100A6DB0, &CMenu::SetColumnHeader);
    RH_METHOD("CMenu::GetItem",         0x100A6E00, &CMenu::GetItemImpl);
    RH_METHOD("CMenu::GetTitle",        0x100A6E20, &CMenu::GetTitleImpl);
    RH_METHOD("CMenu::GetColumnTitle",  0x100A6E30, &CMenu::GetColumnTitleImpl);
    RH_METHOD("CMenu::Hide",            0x100A6DE0, &CMenu::Hide);
    RH_METHOD("CMenu::GetItemKey",      0x100A6E50, &CMenu::GetItemKey);
    RH_METHOD("CMenu::GetSelectedRow",  0x100A6E80, &CMenu::GetSelectedRow);
    RH_METHOD("CMenu::Show",            0x100A6EB0, &CMenu::Show);
    RH_FN("game::RedirectModelInfoRefs", 0x100A70E0, &game::RedirectModelInfoRefs);
    RH_FN("game::InitCustomModelInfos", 0x100A7170, &game::InitCustomModelInfos);
    RH_FN("game::GetModelInfo",         0x100A71B0, &game::GetModelInfo);
    RH_FN("game::ClonePedModelInfo",    0x100A71F0, &game::ClonePedModelInfo);
    RH_FN("game::CloneAtomicModelInfo", 0x100A7240, &game::CloneAtomicModelInfo);
    RH_FN("game::FreeCustomModelInfo",  0x100A72A0, &game::FreeCustomModelInfo);
    RH_FN("game::LoadModelTxd",         0x100A72D0, &game::LoadModelTxd);
    RH_FN("game::LoadCustomPedModel",   0x100A7340, &game::LoadCustomPedModel);
    RH_FN("game::LoadCustomObjectModel",0x100A73A0, &game::LoadCustomObjectModel);
    RH_FN("game::ReadCustomCollision",  0x100A7430, &game::ReadCustomCollision);
    RH_FN("game::RegisterCollisionChunk",0x100A7500, &game::RegisterCollisionChunk);
}
