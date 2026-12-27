// Microsoft Detours 1.5: hooks a function by moving its first instructions into a trampoline.
// Not rebuilt because nothing calls them: 0x100DEEE0, 0x100DEF00, 0x100DEFB0, 0x100DEFD0, 0x100DF460–0x100DFBC0
// (DetourFunctionWithTrampoline and friends), CDetourDis::SanityCheckSystem 0x100E04A0.
#include <cstring>
#include "../core/OrigCrt.h"
#include "Detours.h"

using namespace detours;

namespace {
inline ImageHlp& Dbg() { return samp::Var<ImageHlp>(0x1026EEA0); }
inline ImageHlp*& DbgPointer() { return samp::Var<ImageHlp*>(0x1026EEC8); }

// ---- opcode tables ----

struct Kind {
    uint8_t size, size16, mod;
    int8_t rel;
    uint8_t flags;
    uint8_t _pad[3]{};
    CopyEntry::CopyFn fn = &CDetourDis::CopyBytes;
};
constexpr Kind Bytes1{1, 1, 0, 0, 0};
constexpr Kind Bytes2{2, 2, 0, 0, 0};
constexpr Kind Bytes2Jump{2, 2, 0, 1, 0};
constexpr Kind Bytes3Or5{5, 3, 0, 0, 0};
constexpr Kind Bytes2ModOperand{6, 4, 1, 0, 0};
constexpr Kind Bytes2Mod1{3, 3, 1, 0, 0};
constexpr Kind Bytes2Mod{2, 2, 1, 0, 0};
constexpr Kind Bytes3{3, 3, 0, 0, 0};
constexpr Kind Bytes4{4, 4, 0, 0, 0};
constexpr Kind Bytes5Or7Dynamic{7, 5, 0, 0, 1};
constexpr Kind Bytes3Or5Address{5, 3, 0, 0, 2};
constexpr Kind Bytes1Dynamic{1, 1, 0, 0, 1};
constexpr Kind Bytes3Dynamic{3, 3, 0, 0, 1};
constexpr Kind Bytes2Dynamic{2, 2, 0, 0, 1};
constexpr Kind Bytes2CantJump{2, 2, 0, 1, 4};
constexpr Kind Bytes3Or5Target{5, 3, 0, 1, 0};
constexpr Kind BytesPrefix{1, 1, 0, 0, 0, {}, &CDetourDis::CopyBytesPrefix};
constexpr Kind Invalid{1, 1, 0, 0, 0, {}, &CDetourDis::CopyInvalid};
constexpr Kind Op0F{1, 1, 0, 0, 0, {}, &CDetourDis::Copy0F};
constexpr Kind Op66{1, 1, 0, 0, 0, {}, &CDetourDis::Copy66};
constexpr Kind Op67{1, 1, 0, 0, 0, {}, &CDetourDis::Copy67};
constexpr Kind OpF6{0, 0, 0, 0, 0, {}, &CDetourDis::CopyF6};
constexpr Kind OpF7{0, 0, 0, 0, 0, {}, &CDetourDis::CopyF7};
constexpr Kind OpFF{0, 0, 0, 0, 0, {}, &CDetourDis::CopyFF};

constexpr CopyEntry MakeEntry(int opcode, const Kind& k) {
    return {static_cast<uint8_t>(opcode), k.size, k.size16, k.mod, k.rel, k.flags, 0, k.fn};
}
struct CopyTable {
    CopyEntry entries[256];
    constexpr CopyTable(const Kind (&kinds)[256]) : entries{} {
        for (int i = 0; i < 256; ++i) entries[i] = MakeEntry(i, kinds[i]);
    }
    const CopyEntry* operator[](uint8_t opcode) const { return &entries[opcode]; }
};

constexpr Kind kKinds[256] = {   // original at 0x100F62E8
    /* 00 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes3Or5, Bytes1, Bytes1,
    /* 08 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes3Or5, Bytes1, Op0F,
    /* 10 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes3Or5, Bytes1, Bytes1,
    /* 18 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes3Or5, Bytes1, Bytes1,
    /* 20 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes3Or5, BytesPrefix, Bytes1,
    /* 28 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes3Or5, BytesPrefix, Bytes1,
    /* 30 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes3Or5, BytesPrefix, Bytes1,
    /* 38 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes3Or5, BytesPrefix, Bytes1,
    /* 40 */ Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1,
    /* 48 */ Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1,
    /* 50 */ Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1,
    /* 58 */ Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1,
    /* 60 */ Bytes1, Bytes1, Bytes2Mod, Bytes2Mod, BytesPrefix, BytesPrefix, Op66, Op67,
    /* 68 */ Bytes3Or5, Bytes2ModOperand, Bytes2, Bytes2Mod1, Bytes1, Bytes1, Bytes1, Bytes1,
    /* 70 */ Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump,
    /* 78 */ Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump, Bytes2Jump,
    /* 80 */ Bytes2Mod1, Bytes2ModOperand, Bytes2, Bytes2Mod1, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* 88 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* 90 */ Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1,
    /* 98 */ Bytes1, Bytes1, Bytes5Or7Dynamic, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1,
    /* A0 */ Bytes3Or5Address, Bytes3Or5Address, Bytes3Or5Address, Bytes3Or5Address, Bytes1, Bytes1, Bytes1, Bytes1,
    /* A8 */ Bytes2, Bytes3Or5, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1,
    /* B0 */ Bytes2, Bytes2, Bytes2, Bytes2, Bytes2, Bytes2, Bytes2, Bytes2,
    /* B8 */ Bytes3Or5, Bytes3Or5, Bytes3Or5, Bytes3Or5, Bytes3Or5, Bytes3Or5, Bytes3Or5, Bytes3Or5,
    /* C0 */ Bytes2Mod1, Bytes2Mod1, Bytes3, Bytes1, Bytes2Mod, Bytes2Mod, Bytes2Mod1, Bytes2ModOperand,
    /* C8 */ Bytes4, Bytes1, Bytes3Dynamic, Bytes1Dynamic, Bytes1Dynamic, Bytes2Dynamic, Bytes1Dynamic, Bytes1Dynamic,
    /* D0 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2, Bytes2, Invalid, Bytes1,
    /* D8 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* E0 */ Bytes2CantJump, Bytes2CantJump, Bytes2CantJump, Bytes2Jump, Bytes2, Bytes2, Bytes2, Bytes2,
    /* E8 */ Bytes3Or5Target, Bytes3Or5Target, Bytes5Or7Dynamic, Bytes2Jump, Bytes1, Bytes1, Bytes1, Bytes1,
    /* F0 */ BytesPrefix, Invalid, BytesPrefix, BytesPrefix, Bytes1, Bytes1, OpF6, OpF7,
    /* F8 */ Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes1, Bytes2Mod, OpFF,
};
constexpr Kind kKinds0F[256] = {   // opcodes after a 0F byte; original at 0x100F6AF0
    /* 00 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid, Invalid, Bytes2, Invalid,
    /* 08 */ Bytes2, Bytes2, Invalid, Bytes2, Invalid, Invalid, Invalid, Invalid,
    /* 10 */ Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid,
    /* 18 */ Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid,
    /* 20 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid, Invalid, Invalid, Invalid,
    /* 28 */ Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid,
    /* 30 */ Bytes2, Bytes2, Bytes2, Bytes2, Bytes2, Bytes2, Invalid, Invalid,
    /* 38 */ Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid,
    /* 40 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* 48 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* 50 */ Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid,
    /* 58 */ Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Invalid,
    /* 60 */ Bytes2Mod, Invalid, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* 68 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid, Invalid, Bytes2Mod, Bytes2Mod,
    /* 70 */ Invalid, Bytes2Mod1, Bytes2Mod1, Bytes2Mod1, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2,
    /* 78 */ Invalid, Invalid, Invalid, Invalid, Invalid, Invalid, Bytes2Mod, Bytes2Mod,
    /* 80 */ Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target,
    /* 88 */ Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target, Bytes3Or5Target,
    /* 90 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* 98 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* A0 */ Bytes2, Bytes2, Bytes2, Bytes2Mod, Bytes2Mod1, Bytes2Mod, Invalid, Invalid,
    /* A8 */ Bytes2, Bytes2, Bytes2, Bytes2Mod, Bytes2Mod1, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* B0 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* B8 */ Invalid, Invalid, Bytes2Mod1, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod, Bytes2Mod,
    /* C0 */ Bytes2Mod, Bytes2Mod, Invalid, Invalid, Invalid, Invalid, Invalid, Bytes2Mod,
    /* C8 */ Bytes2, Bytes2, Bytes2, Bytes2, Bytes2, Bytes2, Bytes2, Bytes2,
    /* D0 */ Invalid, Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid, Bytes2Mod, Invalid, Invalid,
    /* D8 */ Bytes2Mod, Bytes2Mod, Invalid, Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid, Bytes2Mod,
    /* E0 */ Invalid, Bytes2Mod, Bytes2Mod, Invalid, Invalid, Bytes2Mod, Invalid, Invalid,
    /* E8 */ Bytes2Mod, Bytes2Mod, Invalid, Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid, Bytes2Mod,
    /* F0 */ Invalid, Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid, Bytes2Mod, Invalid, Invalid,
    /* F8 */ Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid, Bytes2Mod, Bytes2Mod, Bytes2Mod, Invalid,
};
const CopyTable s_rceCopyTable{kKinds};
const CopyTable s_rceCopyTable0F{kKinds0F};

constexpr uint8_t SIB = 0x10;
constexpr uint8_t s_rbModRm[256] = {   // how many bytes ModR/M adds; original at 0x100F61E8
    0, 0, 0, 0, 0x11, 4, 0, 0, 0, 0, 0, 0, 0x11, 4, 0, 0,
    0, 0, 0, 0, 0x11, 4, 0, 0, 0, 0, 0, 0, 0x11, 4, 0, 0,
    0, 0, 0, 0, 0x11, 4, 0, 0, 0, 0, 0, 0, 0x11, 4, 0, 0,
    0, 0, 0, 0, 0x11, 4, 0, 0, 0, 0, 0, 0, 0x11, 4, 0, 0,
    1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1,
    1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1,
    1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1,
    1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1,
    4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4,
    4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4,
    4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4,
    4, 4, 4, 4, 5, 4, 4, 4, 4, 4, 4, 4, 5, 4, 4, 4,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
uint8_t* const kDynamicTarget = reinterpret_cast<uint8_t*>(-1);
} // namespace

// ---- CDetourDis ----

CDetourDis* detours::CDetourDis::Construct(uint8_t** target, int* extra) {
    CDetourDis::Set32BitOperand();
    CDetourDis::Set32BitAddress();
    m_ppbTarget = target ? target : &m_pbScratchTarget;
    m_plExtra = extra ? extra : &m_lScratchExtra;
    *m_ppbTarget = nullptr;
    *m_plExtra = 0;
    return this;
}

void detours::CDetourDis::Set16BitOperand() { m_bOperandOverride = 1; }
void detours::CDetourDis::Set32BitOperand() { m_bOperandOverride = 0; }
void detours::CDetourDis::Set16BitAddress() { m_bAddressOverride = 1; }
void detours::CDetourDis::Set32BitAddress() { m_bAddressOverride = 0; }

// Returns the address of the next instruction in src.
uint8_t* detours::CDetourDis::CopyInstruction(uint8_t* dst, uint8_t* src) {
    if (!dst) dst = m_rbScratchDst;
    if (!src) {
        SetLastError(ERROR_INVALID_DATA);
        return nullptr;
    }
    const CopyEntry* entry = s_rceCopyTable[src[0]];
    return (this->*entry->pfCopy)(entry, dst, src);
}

uint8_t* detours::CDetourDis::CopyBytes(const CopyEntry* entry, uint8_t* dst, uint8_t* src) {
    const int override = entry->nFlagBits & ADDRESS ? m_bAddressOverride : m_bOperandOverride;
    const int fixed = static_cast<int>(override ? entry->nFixedSize16 : entry->nFixedSize);
    int size = fixed;
    if (entry->nModOffset > 0) {
        const uint8_t modRm = src[entry->nModOffset];
        const uint8_t flags = s_rbModRm[modRm];
        if (flags & SIB) {
            const uint8_t sib = src[entry->nModOffset + 1];
            if ((sib & 7) == 5) {   // the base is a disp32 instead of ebp
                if ((modRm & 0xC0) == 0x00) size += 4;
                else if ((modRm & 0xC0) == 0x40) size += 1;
                else if ((modRm & 0xC0) == 0x80) size += 4;
            }
        }
        size += flags & 0xF;
    }
    std::memcpy(dst, src, static_cast<size_t>(size));
    if (entry->nRelOffset) *m_ppbTarget = CDetourDis::AdjustTarget(dst, src, fixed, entry->nRelOffset);
    if (entry->nFlagBits & NOENLARGE) *m_plExtra = -*m_plExtra;
    if (entry->nFlagBits & DYNAMIC) *m_ppbTarget = kDynamicTarget;
    return src + size;
}

uint8_t* detours::CDetourDis::CopyBytesPrefix(const CopyEntry* entry, uint8_t* dst, uint8_t* src) {
    CDetourDis::CopyBytes(entry, dst, src);
    entry = s_rceCopyTable[src[1]];
    return (this->*entry->pfCopy)(entry, dst + 1, src + 1);
}

uint8_t* detours::CDetourDis::AdjustTarget(uint8_t* dst, uint8_t* src, int opSize, int targetOffset) {
    const int targetSize = opSize - targetOffset;
    uint8_t* const place = dst + targetOffset;
    int oldOffset = 0;
    switch (targetSize) {
    case 1: oldOffset = *reinterpret_cast<int8_t*>(place); *m_plExtra = 3; break;
    case 2: oldOffset = *reinterpret_cast<int16_t*>(place); *m_plExtra = 2; break;
    case 4: oldOffset = *reinterpret_cast<int32_t*>(place); *m_plExtra = 0; break;
    }
    uint8_t* const target = src + opSize + oldOffset;
    const int newOffset = oldOffset - static_cast<int>(dst - src);
    switch (targetSize) {   // the short address gets truncated, same as in the original
    case 1: *place = static_cast<uint8_t>(newOffset); break;
    case 2: *reinterpret_cast<uint16_t*>(place) = static_cast<uint16_t>(newOffset); break;
    case 4: *reinterpret_cast<int32_t*>(place) = newOffset; break;
    }
    return target;
}

uint8_t* detours::CDetourDis::CopyInvalid(const CopyEntry*, uint8_t*, uint8_t* src) { return src + 1; }

uint8_t* detours::CDetourDis::Copy0F(const CopyEntry* entry, uint8_t* dst, uint8_t* src) {
    CDetourDis::CopyBytes(entry, dst, src);
    entry = s_rceCopyTable0F[src[1]];
    return (this->*entry->pfCopy)(entry, dst + 1, src + 1);
}

uint8_t* detours::CDetourDis::Copy66(const CopyEntry* entry, uint8_t* dst, uint8_t* src) {
    CDetourDis::Set16BitOperand();
    return CDetourDis::CopyBytesPrefix(entry, dst, src);
}

uint8_t* detours::CDetourDis::Copy67(const CopyEntry* entry, uint8_t* dst, uint8_t* src) {
    CDetourDis::Set16BitAddress();
    return CDetourDis::CopyBytesPrefix(entry, dst, src);
}

uint8_t* detours::CDetourDis::CopyF6(const CopyEntry*, uint8_t* dst, uint8_t* src) {
    static const CopyEntry test = MakeEntry(0xF6, Bytes2Mod1), other = MakeEntry(0xF6, Bytes2Mod);
    return CDetourDis::CopyBytes((src[1] & 0x38) == 0x00 ? &test : &other, dst, src);   // TEST BYTE /0 also carries an imm8
}

uint8_t* detours::CDetourDis::CopyF7(const CopyEntry*, uint8_t* dst, uint8_t* src) {
    static const CopyEntry test = MakeEntry(0xF7, Bytes2ModOperand), other = MakeEntry(0xF7, Bytes2Mod);
    return CDetourDis::CopyBytes((src[1] & 0x38) == 0x00 ? &test : &other, dst, src);
}

uint8_t* detours::CDetourDis::CopyFF(const CopyEntry*, uint8_t* dst, uint8_t* src) {
    static const CopyEntry entry = MakeEntry(0xFF, Bytes2Mod);
    const uint8_t modRm = src[1], op = modRm & 0x38;
    if (modRm == 0x15 || modRm == 0x25) *m_ppbTarget = **reinterpret_cast<uint8_t***>(src + 2);   // CALL/JMP [addr]
    else if (op == 0x10 || op == 0x18 || op == 0x20 || op == 0x28) *m_ppbTarget = kDynamicTarget;
    return CDetourDis::CopyBytes(&entry, dst, src);
}

uint8_t* __stdcall detours::DetourCopyInstruction(uint8_t* dst, uint8_t* src, uint8_t** target) {
    CDetourDis dis;
    dis.CDetourDis::Construct(target, nullptr);
    return dis.CDetourDis::CopyInstruction(dst, src);
}

// ---- CEnableWriteOnCodePage ----

CEnableWriteOnCodePage* detours::CEnableWriteOnCodePage::Construct(uint8_t* code, int size) {
    m_pbCode = code;
    m_cbCode = size;
    m_dwOldPerm = 0;
    m_hProcess = GetCurrentProcess();
    if (m_pbCode && m_cbCode && FlushInstructionCache(m_hProcess, code, static_cast<SIZE_T>(size)))
        VirtualProtect(code, static_cast<SIZE_T>(size), PAGE_EXECUTE_READWRITE, &m_dwOldPerm);
    return this;
}

void detours::CEnableWriteOnCodePage::Destruct() {
    if (!m_dwOldPerm || !m_pbCode || !m_cbCode) return;
    DWORD ignored = 0;
    if (FlushInstructionCache(m_hProcess, m_pbCode, static_cast<SIZE_T>(m_cbCode)))
        VirtualProtect(m_pbCode, static_cast<SIZE_T>(m_cbCode), m_dwOldPerm, &ignored);
}

BOOL detours::CEnableWriteOnCodePage::SetPermission(DWORD perms) {
    if (!m_dwOldPerm || !m_pbCode || !m_cbCode) return FALSE;
    m_dwOldPerm = perms;
    return TRUE;
}

BOOL detours::CEnableWriteOnCodePage::IsValid() { return m_pbCode && m_cbCode && m_dwOldPerm; }

namespace {
struct WritableCode : CEnableWriteOnCodePage {
    WritableCode(uint8_t* code, int size) { CEnableWriteOnCodePage::Construct(code, size); }
    ~WritableCode() { CEnableWriteOnCodePage::Destruct(); }
};
constexpr uint8_t OP_JMP = 0xE9, OP_BRK = 0xCC;
} // namespace

// ---- hooking ----

// Skips an import thunk (JMP [addr]) and, optionally, one JMP rel32.
uint8_t* __stdcall detours::FindFinalCode(uint8_t* code, BOOL skipJump) {
    if (!code) return nullptr;
    if (code[0] == 0xFF && code[1] == 0x25) return **reinterpret_cast<uint8_t***>(code + 2);
    if (code[0] == OP_JMP && skipJump) return code + 5 + *reinterpret_cast<int32_t*>(code + 1);
    return code;
}

uint8_t* __cdecl detours::GenJump(uint8_t* code, uint8_t* dest, uint8_t* from) {
    if (!from) from = code;
    code[0] = OP_JMP;
    *reinterpret_cast<int32_t*>(code + 1) = static_cast<int32_t>(dest - (from + 5));
    return code + 5;
}

uint8_t* __cdecl detours::GenBreak(uint8_t* code) {
    *code = OP_BRK;
    return code + 1;
}

BOOL __cdecl detours::InsertJump(uint8_t* code, uint8_t* dest, int size) {
    if (size < 5) return FALSE;
    code = GenJump(code, dest, nullptr);
    for (size -= 5; size > 0; --size) code = GenBreak(code);
    return TRUE;
}

BOOL __cdecl detours::InsertDetour(uint8_t* target, uint8_t* trampoline, uint8_t* detour) {
    uint8_t* next = target;
    int size = 0;
    while (size < 5) {
        const uint8_t* const at = next;
        const uint8_t op = at[0];
        next = DetourCopyInstruction(nullptr, next, nullptr);
        size = static_cast<int>(next - target);
        if (op == OP_JMP || op == 0xE0 || op == 0xC2 || op == 0xC3) break;   // nothing follows this code
        if (op == 0xFF && at[1] == 0x25) break;
        if ((op == 0x26 || op == 0x2E || op == 0x36 || op == 0x3E || op == 0x64 || op == 0x65) && at[1] == 0xFF && at[2] == 0x25) break;
    }
    if (size < 5 || size > kTrampolineSize - 6) return FALSE;

    auto writeTrampoline = WritableCode(trampoline, kTrampolineSize);
    auto writeTarget = WritableCode(target, size);
    if (!writeTrampoline.CEnableWriteOnCodePage::SetPermission(PAGE_EXECUTE_READWRITE)) return FALSE;
    if (!writeTarget.CEnableWriteOnCodePage::IsValid()) return FALSE;

    uint8_t* src = target;
    uint8_t* dst = trampoline;
    int copied = 0;
    while (copied < size) {
        src = DetourCopyInstruction(dst, src, nullptr);
        copied = static_cast<int>(src - target);
        dst = trampoline + copied;
    }
    if (copied != size) return FALSE;
    if (!InsertJump(dst, target + size, 5)) return FALSE;
    trampoline[kTrampolineSize - 1] = static_cast<uint8_t>(size);
    return InsertJump(target, detour, size) != 0;
}

// Returns the trampoline, which is how you call the original function.
uint8_t* __stdcall detours::DetourFunction(uint8_t* target, uint8_t* detour) {
    auto* trampoline = static_cast<uint8_t*>(samp::crt::New(kTrampolineSize));
    if (!trampoline) return nullptr;
    target = FindFinalCode(target, FALSE);
    detour = FindFinalCode(detour, FALSE);
    if (InsertDetour(target, trampoline, detour)) return trampoline;
    samp::crt::Delete(trampoline);
    return nullptr;
}

// The trampoline is never freed: some thread may still be running it.
BOOL __stdcall detours::DetourRemove(uint8_t* trampoline, uint8_t* detour) {
    trampoline = FindFinalCode(trampoline, TRUE);
    detour = FindFinalCode(detour, FALSE);
    const int size = trampoline[kTrampolineSize - 1];
    if (size == 0 || size >= kTrampolineSize - 1) {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    if (trampoline[size] != OP_JMP) {
        SetLastError(ERROR_INVALID_HANDLE);
        return FALSE;
    }
    uint8_t* const target = trampoline + size + 5 + *reinterpret_cast<int32_t*>(trampoline + size + 1) - size;
    if (target[0] != OP_JMP) {
        SetLastError(ERROR_INVALID_BLOCK);
        return FALSE;
    }
    if (target + 5 + *reinterpret_cast<int32_t*>(target + 1) != detour) {
        SetLastError(ERROR_INVALID_ACCESS);
        return FALSE;
    }

    auto writeTarget = WritableCode(target, size);
    uint8_t* src = trampoline;
    int copied = 0;
    while (copied < size) {
        src = DetourCopyInstruction(target + copied, src, nullptr);
        copied = static_cast<int>(src - trampoline);
    }
    if (copied == size) return TRUE;
    SetLastError(ERROR_INVALID_DATA);
    return FALSE;
}

// ---- finding a function by symbol name ----

// After a failure, the next call returns a zeroed structure. The original does the same.
ImageHlp* __cdecl detours::LoadImageHlp() {
    if (DbgPointer()) return DbgPointer();
    ImageHlp& dbg = Dbg();
    DbgPointer() = &dbg;
    std::memset(&dbg, 0, sizeof dbg);
    dbg.hProcess = GetCurrentProcess();
    dbg.hDbgHelp = LoadLibraryA("imagehlp.dll");
    if (!dbg.hDbgHelp) return nullptr;
    const auto load = [&dbg](auto& slot, const char* name) { slot = reinterpret_cast<std::remove_reference_t<decltype(slot)>>(GetProcAddress(dbg.hDbgHelp, name)); };
    load(dbg.pfImagehlpApiVersionEx, "ImagehlpApiVersionEx");
    load(dbg.pfSymInitialize, "SymInitialize");
    load(dbg.pfSymSetOptions, "SymSetOptions");
    load(dbg.pfSymGetOptions, "SymGetOptions");
    load(dbg.pfSymLoadModule, "SymLoadModule");
    load(dbg.pfSymGetModuleInfo, "SymGetModuleInfo");
    load(dbg.pfSymGetSymFromName, "SymGetSymFromName");
    load(dbg.pfBindImage, "BindImage");

    uint16_t version[4]{7};   // API_VERSION: Major, Minor, Revision, Reserved
    if (dbg.pfImagehlpApiVersionEx) dbg.pfImagehlpApiVersionEx(version);
    if (!dbg.pfImagehlpApiVersionEx || version[0] < 7) {
        FreeLibrary(dbg.hDbgHelp);
        dbg.hDbgHelp = nullptr;
        return nullptr;
    }
    if (dbg.pfSymInitialize) dbg.pfSymInitialize(dbg.hProcess, nullptr, FALSE);
    if (dbg.pfSymGetOptions && dbg.pfSymSetOptions) dbg.pfSymSetOptions(dbg.pfSymGetOptions() & 7);
    return DbgPointer();
}

uint8_t* __stdcall detours::DetourFindFunction(const char* module, const char* function) {
    const HMODULE handle = LoadLibraryA(module);
    if (!handle) return nullptr;
    if (auto* const code = reinterpret_cast<uint8_t*>(GetProcAddress(handle, function))) return code;

    // Not exported, so look through the debug symbols.
    ImageHlp* const dbg = LoadImageHlp();
    if (!dbg || !dbg->pfSymLoadModule || !dbg->pfSymGetModuleInfo || !dbg->pfSymGetSymFromName) return nullptr;
    dbg->pfSymLoadModule(dbg->hProcess, nullptr, module, nullptr, handle, 0);

    struct {
        uint32_t head[7];        // SizeOfStruct stays zero, a Detours 1.5 bug
        char ModuleName[0x220];  // +0x1C
    } info;                      // IMAGEHLP_MODULE
    static_assert(sizeof info == 0x23C);
    std::memset(&info, 0, sizeof info);
    if (!dbg->pfSymGetModuleInfo(dbg->hProcess, handle, &info)) return nullptr;

    char name[512];
    std::strcpy(name, info.ModuleName);
    std::strcat(name, "!");
    std::strcat(name, function);

    struct {
        uint32_t SizeOfStruct;
        uint8_t* Address;        // +0x04
        uint32_t Size, Flags;
        uint32_t MaxNameLength;  // +0x10
        char Name[0x204];
    } symbol;                    // IMAGEHLP_SYMBOL with room for the name
    static_assert(sizeof symbol == 0x218);
    std::memset(&symbol, 0, sizeof symbol);
    symbol.SizeOfStruct = 0x18;
    symbol.MaxNameLength = 0x80;
    if (!dbg->pfSymGetSymFromName(dbg->hProcess, name, &symbol)) return nullptr;
    return symbol.Address;
}

void InjectDetoursHooks() {
    RH_METHOD("detours::CDetourDis::CDetourDis", 0x100DFDA0, &detours::CDetourDis::Construct);
    RH_METHOD("detours::CDetourDis::Set16BitOperand", 0x100DFE20, &detours::CDetourDis::Set16BitOperand);
    RH_METHOD("detours::CDetourDis::Set32BitOperand", 0x100DFE40, &detours::CDetourDis::Set32BitOperand);
    RH_METHOD("detours::CDetourDis::Set16BitAddress", 0x100DFE60, &detours::CDetourDis::Set16BitAddress);
    RH_METHOD("detours::CDetourDis::Set32BitAddress", 0x100DFE80, &detours::CDetourDis::Set32BitAddress);
    RH_METHOD("detours::CDetourDis::CopyInstruction", 0x100DFEA0, &detours::CDetourDis::CopyInstruction);
    RH_METHOD("detours::CDetourDis::CopyBytes", 0x100DFF00, &detours::CDetourDis::CopyBytes);
    RH_METHOD("detours::CDetourDis::CopyBytesPrefix", 0x100E0100, &detours::CDetourDis::CopyBytesPrefix);
    RH_METHOD("detours::CDetourDis::AdjustTarget", 0x100E0150, &detours::CDetourDis::AdjustTarget);
    RH_METHOD("detours::CDetourDis::CopyInvalid", 0x100E0230, &detours::CDetourDis::CopyInvalid);
    RH_METHOD("detours::CDetourDis::Copy0F", 0x100E0250, &detours::CDetourDis::Copy0F);
    RH_METHOD("detours::CDetourDis::Copy66", 0x100E02A0, &detours::CDetourDis::Copy66);
    RH_METHOD("detours::CDetourDis::Copy67", 0x100E02D0, &detours::CDetourDis::Copy67);
    RH_METHOD("detours::CDetourDis::CopyF6", 0x100E0300, &detours::CDetourDis::CopyF6);
    RH_METHOD("detours::CDetourDis::CopyF7", 0x100E0370, &detours::CDetourDis::CopyF7);
    RH_METHOD("detours::CDetourDis::CopyFF", 0x100E03E0, &detours::CDetourDis::CopyFF);
    RH_METHOD("detours::CEnableWriteOnCodePage::CEnableWriteOnCodePage", 0x100DE980, &detours::CEnableWriteOnCodePage::Construct);
    RH_METHOD("detours::CEnableWriteOnCodePage::~CEnableWriteOnCodePage", 0x100DEA00, &detours::CEnableWriteOnCodePage::Destruct);
    RH_METHOD("detours::CEnableWriteOnCodePage::SetPermission", 0x100DEDA0, &detours::CEnableWriteOnCodePage::SetPermission);
    RH_METHOD("detours::CEnableWriteOnCodePage::IsValid", 0x100DEDE0, &detours::CEnableWriteOnCodePage::IsValid);
    RH_FN("detours::DetourCopyInstruction", 0x100DFD70, &detours::DetourCopyInstruction);
    RH_FN("detours::FindFinalCode", 0x100DF280, &detours::FindFinalCode);
    RH_FN("detours::GenJump", 0x100DEE80, &detours::GenJump);
    RH_FN("detours::GenBreak", 0x100DEEC0, &detours::GenBreak);
    RH_FN("detours::InsertJump", 0x100DEE20, &detours::InsertJump);
    RH_FN("detours::InsertDetour", 0x100DEAF0, &detours::InsertDetour);
    RH_FN("detours::DetourFunction", 0x100DEA70, &detours::DetourFunction);
    RH_FN("detours::DetourRemove", 0x100DE810, &detours::DetourRemove);
    RH_FN("detours::LoadImageHlp", 0x100DF0C0, &detours::LoadImageHlp);
    RH_FN("detours::DetourFindFunction", 0x100DF2F0, &detours::DetourFindFunction);
}
