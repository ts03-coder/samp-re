// Microsoft Detours 1.5, statically linked into samp.dll (0x100DE810–0x100E0543). FileHooks.cpp uses it to hook the kernel32 file functions and ShowCursor.
#pragma once
#include <windows.h>
#include <cstdint>
#include "../core/Hook.h"

namespace detours {
constexpr int kTrampolineSize = 0x20;   // the last byte holds how many bytes of the target were moved

struct __single_inheritance CDetourDis;   // keeps a method pointer at 4 bytes
#pragma pack(push, 1)
struct CopyEntry {
    using CopyFn = uint8_t*(CDetourDis::*)(const CopyEntry* entry, uint8_t* dst, uint8_t* src);
    uint32_t nOpcode : 8;
    uint32_t nFixedSize : 3;     // instruction size
    uint32_t nFixedSize16 : 3;   // same, with a 66 prefix (or 67 if the ADDRESS flag is set)
    uint32_t nModOffset : 3;     // offset of the ModR/M byte, 0 if there is none
    int32_t nRelOffset : 3;      // offset of the relative address, 0 if there is none
    uint32_t nFlagBits : 4;
    uint32_t _unused : 8;
    CopyFn pfCopy;               // +4
};

// Copies one x86 instruction to a new place and fixes up its relative addresses.
struct CDetourDis {
    enum : uint32_t { DYNAMIC = 1, ADDRESS = 2, NOENLARGE = 4 };

    int m_bOperandOverride;      // +0x00
    int m_bAddressOverride;      // +0x04
    uint8_t** m_ppbTarget;       // +0x08 where the jump goes, -1 if unknown
    int* m_plExtra;              // +0x0C how much the instruction would grow with a 32-bit address
    int m_lScratchExtra;         // +0x10
    uint8_t* m_pbScratchTarget;  // +0x14
    uint8_t m_rbScratchDst[64];  // +0x18

    CDetourDis* Construct(uint8_t** target, int* extra);                               // 0x100DFDA0
    void Set16BitOperand();                                                            // 0x100DFE20
    void Set32BitOperand();                                                            // 0x100DFE40
    void Set16BitAddress();                                                            // 0x100DFE60
    void Set32BitAddress();                                                            // 0x100DFE80
    uint8_t* CopyInstruction(uint8_t* dst, uint8_t* src);                              // 0x100DFEA0
    uint8_t* CopyBytes(const CopyEntry* entry, uint8_t* dst, uint8_t* src);            // 0x100DFF00
    uint8_t* CopyBytesPrefix(const CopyEntry* entry, uint8_t* dst, uint8_t* src);      // 0x100E0100
    uint8_t* AdjustTarget(uint8_t* dst, uint8_t* src, int opSize, int targetOffset);   // 0x100E0150
    uint8_t* CopyInvalid(const CopyEntry* entry, uint8_t* dst, uint8_t* src);          // 0x100E0230
    uint8_t* Copy0F(const CopyEntry* entry, uint8_t* dst, uint8_t* src);               // 0x100E0250
    uint8_t* Copy66(const CopyEntry* entry, uint8_t* dst, uint8_t* src);               // 0x100E02A0
    uint8_t* Copy67(const CopyEntry* entry, uint8_t* dst, uint8_t* src);               // 0x100E02D0
    uint8_t* CopyF6(const CopyEntry* entry, uint8_t* dst, uint8_t* src);               // 0x100E0300
    uint8_t* CopyF7(const CopyEntry* entry, uint8_t* dst, uint8_t* src);               // 0x100E0370
    uint8_t* CopyFF(const CopyEntry* entry, uint8_t* dst, uint8_t* src);               // 0x100E03E0
};

// Makes code pages writable for as long as the object lives.
struct CEnableWriteOnCodePage {
    HANDLE m_hProcess;           // +0x0
    uint8_t* m_pbCode;           // +0x4
    int m_cbCode;                // +0x8
    DWORD m_dwOldPerm;           // +0xC 0 means it failed

    CEnableWriteOnCodePage* Construct(uint8_t* code, int size);   // 0x100DE980
    void Destruct();                                              // 0x100DEA00
    BOOL SetPermission(DWORD perms);                              // 0x100DEDA0 which protection to leave behind
    BOOL IsValid();                                               // 0x100DEDE0
};

struct ImageHlp {
    HANDLE hProcess;                                                                          // +0x00
    HMODULE hDbgHelp;                                                                         // +0x04
    void*(WINAPI* pfImagehlpApiVersionEx)(void* version);                                     // +0x08
    BOOL(WINAPI* pfSymInitialize)(HANDLE, const char* path, BOOL invade);                     // +0x0C
    DWORD(WINAPI* pfSymSetOptions)(DWORD);                                                    // +0x10
    DWORD(WINAPI* pfSymGetOptions)();                                                         // +0x14
    DWORD(WINAPI* pfSymLoadModule)(HANDLE, HANDLE, const char*, const char*, HMODULE, DWORD); // +0x18
    BOOL(WINAPI* pfSymGetModuleInfo)(HANDLE, HMODULE, void* info);                            // +0x1C
    BOOL(WINAPI* pfSymGetSymFromName)(HANDLE, const char* name, void* symbol);                // +0x20
    void* pfBindImage;                                                                        // +0x24
};
#pragma pack(pop)
VALIDATE_SIZE(CopyEntry, 8);
VALIDATE_SIZE(CDetourDis, 0x58);
VALIDATE_SIZE(CEnableWriteOnCodePage, 0x10);
VALIDATE_SIZE(ImageHlp, 0x28);

uint8_t* __stdcall DetourCopyInstruction(uint8_t* dst, uint8_t* src, uint8_t** target);   // 0x100DFD70
uint8_t* __stdcall FindFinalCode(uint8_t* code, BOOL skipJump);                           // 0x100DF280
uint8_t* __cdecl GenJump(uint8_t* code, uint8_t* dest, uint8_t* from);                    // 0x100DEE80
uint8_t* __cdecl GenBreak(uint8_t* code);                                                 // 0x100DEEC0
BOOL __cdecl InsertJump(uint8_t* code, uint8_t* dest, int size);                          // 0x100DEE20
BOOL __cdecl InsertDetour(uint8_t* target, uint8_t* trampoline, uint8_t* detour);         // 0x100DEAF0
uint8_t* __stdcall DetourFunction(uint8_t* target, uint8_t* detour);                      // 0x100DEA70
BOOL __stdcall DetourRemove(uint8_t* trampoline, uint8_t* detour);                        // 0x100DE810
ImageHlp* __cdecl LoadImageHlp();                                                         // 0x100DF0C0
uint8_t* __stdcall DetourFindFunction(const char* module, const char* function);          // 0x100DF2F0
} // namespace detours
