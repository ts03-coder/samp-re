// Game layer helpers (0x100B1A80–0x100B2410): running SCM opcodes (ScriptCommand),
// wrappers for GTA tasks (CSampTask and its subclasses), texture slots for textdraws, loading TXDs.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../core/OrigCrt.h"
#include "../../core/SehFilter.h"
#include <cstdarg>
#include <cstdio>
#include <cstring>

namespace rw { int __cdecl Unk_100B1A40(); }

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline uint8_t* ScriptBuf() { return &G<uint8_t>(0x1026B1A8); }            // the compiled opcode
inline uint8_t* ScriptThread() { return G<uint8_t*>(0x1026B2A8); }         // CRunningScript (0xE0)
inline int** ScriptVarPtrs() { return &G<int*>(0x1026B160); }              // where to return the 'v' variables
}

// 0x100B1A80: builds an opcode from a format string ("i" int, "f" float, "v" variable, "s" string, "z" end)
// in buffer 0x1026B1A8 and runs it on thread 0x1026B2A8. The 'v' variables go back to the caller.
int __cdecl ScriptCommandImpl(const uint8_t* cmd, ...) {
    uint8_t* buf = ScriptBuf();
    *reinterpret_cast<uint16_t*>(buf) = *reinterpret_cast<const uint16_t*>(cmd);
    int pos = 2;
    uint16_t vars = 0;
    for (int off = 0x3C; off < 0x84; off += 4) F<int>(ScriptThread(), off) = 0;
    G<int>(0x1026B2AC) = *reinterpret_cast<const uint16_t*>(cmd);
    va_list ap;
    va_start(ap, cmd);
    for (const char* f = reinterpret_cast<const char*>(cmd + 2); *f; ++f) {
        switch (*f) {
            case 'i':
                buf[pos++] = 1;
                *reinterpret_cast<int*>(buf + pos) = va_arg(ap, int);
                pos += 4;
                break;
            case 'f':
                buf[pos++] = 6;
                *reinterpret_cast<float*>(buf + pos) = static_cast<float>(va_arg(ap, double));
                pos += 4;
                break;
            case 'v': {
                buf[pos++] = 3;
                int* var = va_arg(ap, int*);
                ScriptVarPtrs()[vars] = var;
                F<int>(ScriptThread(), 0x3C + vars * 4) = *var;
                *reinterpret_cast<uint16_t*>(buf + pos) = vars;
                pos += 2;
                ++vars;
                break;
            }
            case 's': {
                const char* s = va_arg(ap, const char*);
                uint8_t len = static_cast<uint8_t>(std::strlen(s));
                buf[pos++] = 0xE;
                buf[pos++] = len;
                std::memcpy(buf + pos, s, len);
                pos += len;
                break;
            }
            case 'z':
                buf[pos++] = 0;
                break;
            default:
                va_end(ap);
                return 0;
        }
    }
    va_end(ap);
    int result = 0;
    __try {
        result = rw::Unk_100B1A40();
        for (int i = 0; i < vars; ++i) *ScriptVarPtrs()[i] = F<int>(ScriptThread(), 0x3C + i * 4);
    } __except (samp::SehFilter(GetExceptionCode(), GetExceptionInformation(), "opcode")) {}
    return result;
}

// 0x100B1CC0: the thread for ScriptCommand (0xE0 bytes, zeroed).
void __cdecl InitScriptThread() {
    auto* t = static_cast<uint8_t*>(samp::crt::New(0xE0));
    G<uint8_t*>(0x1026B2A8) = t;
    std::memset(t, 0, 0x38 * 4);
}

// ---- GTA task wrappers: +0 vtable, +4 we created the task, +8 CPlayerPed, +0xC GTA task ----
class CSampTask {
public:
    CSampTask* Construct();                       // 0x100B1CF0
    void       Destruct();                        // 0x100B1D10
    void       CreateTask(int size);              // 0x100B1D20
    void       AttachTask(void* task);            // 0x100B1D50
    void       DestroyTask();                     // 0x100B1D70
    void       ApplyToPed(CPlayerPed* ped);       // 0x100B1DD0
    int        GetTaskType();                     // 0x100B1E30
    int        IsTaskNone();                      // 0x100B1E50
    int        IsSimpleTask();                    // 0x100B1E70
    CSampTask* ScalarDelete(uint8_t flags);       // 0x100B20B0
    CSampTask* ConstructSized(int size);          // 0x100B20D0
    CSampTask* ConstructFrom(void* task);         // 0x100B2100
    CSampTask* Clone();                           // 0x100B2120
    // subclasses
    CSampTask* ConstructKill();                   // 0x100B1EA0 (vtable 0x100ED300)
    CSampTask* ConstructKillFrom(void* task);     // 0x100B1EF0
    void       DestructKill();                    // 0x100B1F20
    CSampTask* ScalarDeleteKill(uint8_t flags);   // 0x100B2160
    CSampTask* ConstructB(int a, int b);          // 0x100B1F80 (vtable 0x100ED31C)
    CSampTask* ConstructC();                      // 0x100B1FD0 (vtable 0x100ED338)
    CSampTask* ConstructD(int a, int b, int c, int d, int e);   // 0x100B2010 (vtable 0x100ED354)
    CSampTask* ConstructE(int a, int b, int c, int d, int e);   // 0x100B2060 (vtable 0x100ED370)
    CSampTask* ScalarDelete_100B2180(uint8_t flags);
    void       Destruct_100B21A0();
    CSampTask* ScalarDelete_100B21B0(uint8_t flags);
    void       Destruct_100B21D0();
    CSampTask* ScalarDelete_100B21E0(uint8_t flags);
    void       Destruct_100B2200();
    CSampTask* ScalarDelete_100B2210(uint8_t flags);
    void       Destruct_100B2230();
private:
    void* Task() { return F<void*>(this, 0xC); }
    template <typename R, size_t Off, typename... A> R TaskV(A... a) {
        void* t = Task();
        return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(t))[Off / 4](t, a...);
    }
    CSampTask* DeleteIf(uint8_t flags) {
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
    void InitFields(uintptr_t vtbl) {
        F<uintptr_t>(this, 0) = samp::VA(vtbl);
        F<void*>(this, 8) = nullptr;
    }
};

CSampTask* CSampTask::Construct() {
    F<uintptr_t>(this, 0) = samp::VA(0x100ED2E4);
    F<void*>(this, 0xC) = nullptr;
    F<void*>(this, 8) = nullptr;
    return this;
}
void CSampTask::Destruct() { F<uintptr_t>(this, 0) = samp::VA(0x100ED2E4); }
// CTask::operator new (0x61A5A0): GTA's task pool.
void CSampTask::CreateTask(int size) {
    void* t = samp::Cdecl<void*>(0x61A5A0, size);
    F<int>(this, 4) = 1;
    F<void*>(this, 0xC) = t;
}
void CSampTask::AttachTask(void* task) {
    F<int>(this, 4) = 0;
    F<void*>(this, 0xC) = task;
}
// Deletes the GTA task unless the wrapper says it is still needed (vtable +0x14).
void CSampTask::DestroyTask() {
    using Fn = int(__thiscall*)(CSampTask*);
    if ((*reinterpret_cast<Fn**>(this))[0x14 / 4](this)) return;
    void* t = Task();
    using Del = void(__thiscall*)(void*, int);
    (*reinterpret_cast<Del**>(t))[0](t, F<int>(this, 4) ? 0 : 1);
    F<void*>(this, 0xC) = nullptr;
    F<void*>(this, 8) = nullptr;
}
// CTaskManager::SetTask(task, 3 is the primary slot, 0) in the context of the ped's player.
void CSampTask::ApplyToPed(CPlayerPed* ped) {
    F<CPlayerPed*>(this, 8) = ped;
    uint8_t* intel = F<uint8_t*>(F<uint8_t*>(ped, 0x2A4), 0x47C);
    void* t = Task();
    *G<uint8_t*>(0x10113960) = F<uint8_t>(ped, 0x2B0);
    samp::Thiscall<void>(0x681AF0, intel + 4, t, 3, 0);
    *G<uint8_t*>(0x10113960) = 0;
}
int CSampTask::GetTaskType() { return TaskV<int, 0x10>(); }
int CSampTask::IsTaskNone() {
    void* t = Task();
    if (!t) return 1;
    return *reinterpret_cast<uintptr_t*>(t) == 0x86D48C;
}
int CSampTask::IsSimpleTask() { return TaskV<uint8_t, 0xC>(); }
CSampTask* CSampTask::ScalarDelete(uint8_t flags) {
    Destruct();
    return DeleteIf(flags);
}
CSampTask* CSampTask::ConstructSized(int size) {
    F<void*>(this, 0xC) = nullptr;
    F<void*>(this, 8) = nullptr;
    F<uintptr_t>(this, 0) = samp::VA(0x100ED2E4);
    CreateTask(size);
    return this;
}
CSampTask* CSampTask::ConstructFrom(void* task) {
    F<void*>(this, 0xC) = nullptr;
    F<void*>(this, 8) = nullptr;
    F<uintptr_t>(this, 0) = samp::VA(0x100ED2E4);
    AttachTask(task);
    return this;
}
// A copy of the GTA task (vtable +4 Clone) in a new wrapper.
CSampTask* CSampTask::Clone() {
    void* copy = TaskV<void*, 4>();
    void* mem = samp::crt::New(0x10);
    return mem ? static_cast<CSampTask*>(mem)->ConstructFrom(copy) : nullptr;
}

CSampTask* CSampTask::ConstructKill() {
    Construct();
    InitFields(0x100ED300);
    CreateTask(0x70);
    samp::Thiscall<void>(0x67B4E0, Task(), 0, 10.0f, 0, 0);
    return this;
}
CSampTask* CSampTask::ConstructKillFrom(void* task) {
    Construct();
    InitFields(0x100ED300);
    AttachTask(task);
    return this;
}
// Clears the ped's primary task and deletes ours.
void CSampTask::DestructKill() {
    F<uintptr_t>(this, 0) = samp::VA(0x100ED300);
    if (CPlayerPed* ped = F<CPlayerPed*>(this, 8))
        F<void*>(F<uint8_t*>(F<uint8_t*>(ped, 0x2A4), 0x47C), 0x10) = nullptr;
    DestroyTask();
    Destruct();
}
CSampTask* CSampTask::ScalarDeleteKill(uint8_t flags) {
    DestructKill();
    return DeleteIf(flags);
}
CSampTask* CSampTask::ConstructB(int a, int b) {
    Construct();
    InitFields(0x100ED31C);
    CreateTask(0x18);
    samp::Thiscall<void>(0x6786C0, Task(), a, 0, b);
    return this;
}
CSampTask* CSampTask::ConstructC() {
    Construct();
    InitFields(0x100ED338);
    CreateTask(0xC);
    samp::Thiscall<void>(0x634EF0, Task());
    return this;
}
CSampTask* CSampTask::ConstructD(int a, int b, int c, int d, int e) {
    Construct();
    InitFields(0x100ED354);
    CreateTask(0x30);
    samp::Thiscall<void>(0x667CD0, Task(), a, b, c, d, e);
    return this;
}
CSampTask* CSampTask::ConstructE(int a, int b, int c, int d, int e) {
    Construct();
    InitFields(0x100ED370);
    CreateTask(0x5C);
    samp::Thiscall<void>(0x621190, Task(), e, d, b, c, a);
    return this;
}
void CSampTask::Destruct_100B21A0() { Destruct(); }
void CSampTask::Destruct_100B21D0() { Destruct(); }
void CSampTask::Destruct_100B2200() { Destruct(); }
void CSampTask::Destruct_100B2230() { Destruct(); }
CSampTask* CSampTask::ScalarDelete_100B2180(uint8_t flags) { Destruct_100B21A0(); return DeleteIf(flags); }
CSampTask* CSampTask::ScalarDelete_100B21B0(uint8_t flags) { Destruct_100B21D0(); return DeleteIf(flags); }
CSampTask* CSampTask::ScalarDelete_100B21E0(uint8_t flags) { Destruct_100B2200(); return DeleteIf(flags); }
CSampTask* CSampTask::ScalarDelete_100B2210(uint8_t flags) { Destruct_100B2230(); return DeleteIf(flags); }

// ---- misc ----
// 0x100B2240 / 0x100B2250: fields 0x859524 / 0x859520 (GTA screen size).
float __cdecl Unk_100B2240() { return *reinterpret_cast<float*>(0x859524); }
float __cdecl Unk_100B2250() { return *reinterpret_cast<float*>(0x859520); }

// 0x100B2260: textdraw texture slots: 200 "used" flags (0x1026B5D8) and textures (0x1026B2B8).
int __cdecl InitTextDrawFonts() {
    std::memset(&G<int>(0x1026B5D8), 0, 200 * 4);
    std::memset(&G<int>(0x1026B2B8), 0, 200 * 4);
    return 1;
}
// 0x100B2290: takes a free slot.
int __cdecl AllocTextDrawSlot() {
    int* used = &G<int>(0x1026B5D8);
    for (int i = 0; i < 200; ++i) {
        if (!used[i]) {
            used[i] = 1;
            return i;
        }
    }
    return -1;
}
// 0x100B22C0: frees a slot and its texture.
void __cdecl FreeTextDrawSlot(int i) {
    if (i < 0 || i >= 200) return;
    (&G<int>(0x1026B5D8))[i] = 0;
    void*& tex = (&G<void*>(0x1026B2B8))[i];
    if (tex) samp::Cdecl<void>(0x100B30D0, tex);   // TextureDestroy
    tex = nullptr;
}
// 0x100B2300: loads the texture dictionary name from "models\txd" (or from "SAMP\" if samp is set) into CTxdStore.
int __cdecl TextureLoadTxd(const char* name, const char* file, int samp) {
    char dir[0x40];
    if (static_cast<uint8_t>(samp)) std::memcpy(dir, "SAMP\\", 6);
    else std::memcpy(dir, "models\\txd", 11);
    if (samp::Cdecl<int>(0x100B2FF0, name) != -1) return 1;   // already loaded
    int slot = samp::Cdecl<int>(0x100B3010, name);
    char path[0x88];
    std::sprintf(path, "%s\\%s.txd", dir, file);
    if (!samp::Cdecl<int>(0x100B5530, path)) return 0;          // no such file
    samp::Cdecl<void>(0x100B3030, slot, path);
    samp::Cdecl<void>(0x100B3060, slot);
    return 1;
}
// 0x100B23D0: texture name from the dictionary txd (Push/SetCurrent/Read/PopCurrent).
void* __cdecl TextureRead(const char* txd, const char* name) {
    int idx = samp::Cdecl<int>(0x100B2FF0, txd);
    if (idx == -1) return nullptr;
    samp::Cdecl<void>(0x100B3080);
    samp::Cdecl<void>(0x100B30A0, idx);
    void* tex = samp::Cdecl<void*>(0x100B30B0, name);
    samp::Cdecl<void>(0x100B3090);
    return tex;
}
// 0x100B2410: draws a sprite (CSprite2d 0x728350) with filtering (RwRenderState 9 = 2).
void __cdecl DrawSprite(void* sprite, void* rect, void* color) {
    if (!sprite) return;
    samp::Cdecl<void>(0x100C46A0, 9, 2);
    samp::Thiscall<void>(0x728350, sprite, rect, color);
}

void InjectScriptAndTasksHooks() {
    RH_FN("game::ScriptCommand",          0x100B1A80, &ScriptCommandImpl);
    RH_FN("game::InitScriptThread",       0x100B1CC0, &InitScriptThread);
    RH_METHOD("CSampTask::Construct",     0x100B1CF0, &CSampTask::Construct);
    RH_METHOD("CSampTask::Destruct",      0x100B1D10, &CSampTask::Destruct);
    RH_METHOD("CSampTask::CreateTask",    0x100B1D20, &CSampTask::CreateTask);
    RH_METHOD("CSampTask::AttachTask",    0x100B1D50, &CSampTask::AttachTask);
    RH_METHOD("CSampTask::DestroyTask",   0x100B1D70, &CSampTask::DestroyTask);
    RH_METHOD("CSampTask::ApplyToPed",    0x100B1DD0, &CSampTask::ApplyToPed);
    RH_METHOD("CSampTask::GetTaskType",   0x100B1E30, &CSampTask::GetTaskType);
    RH_METHOD("CSampTask::IsTaskNone",    0x100B1E50, &CSampTask::IsTaskNone);
    RH_METHOD("CSampTask::IsSimpleTask",  0x100B1E70, &CSampTask::IsSimpleTask);
    RH_METHOD("CSampTask::ConstructKill", 0x100B1EA0, &CSampTask::ConstructKill);
    RH_METHOD("CSampTask::ConstructKillFrom", 0x100B1EF0, &CSampTask::ConstructKillFrom);
    RH_METHOD("CSampTask::DestructKill",  0x100B1F20, &CSampTask::DestructKill);
    RH_METHOD("CSampTask::ConstructB",    0x100B1F80, &CSampTask::ConstructB);
    RH_METHOD("CSampTask::ConstructC",    0x100B1FD0, &CSampTask::ConstructC);
    RH_METHOD("CSampTask::ConstructD",    0x100B2010, &CSampTask::ConstructD);
    RH_METHOD("CSampTask::ConstructE",    0x100B2060, &CSampTask::ConstructE);
    RH_METHOD("CSampTask::ScalarDelete",  0x100B20B0, &CSampTask::ScalarDelete);
    RH_METHOD("CSampTask::ConstructSized", 0x100B20D0, &CSampTask::ConstructSized);
    RH_METHOD("CSampTask::ConstructFrom", 0x100B2100, &CSampTask::ConstructFrom);
    RH_METHOD("CSampTask::Clone",         0x100B2120, &CSampTask::Clone);
    RH_METHOD("CSampTask::ScalarDeleteKill", 0x100B2160, &CSampTask::ScalarDeleteKill);
    RH_METHOD("CSampTask::ScalarDelete_100B2180", 0x100B2180, &CSampTask::ScalarDelete_100B2180);
    RH_METHOD("CSampTask::Destruct_100B21A0",     0x100B21A0, &CSampTask::Destruct_100B21A0);
    RH_METHOD("CSampTask::ScalarDelete_100B21B0", 0x100B21B0, &CSampTask::ScalarDelete_100B21B0);
    RH_METHOD("CSampTask::Destruct_100B21D0",     0x100B21D0, &CSampTask::Destruct_100B21D0);
    RH_METHOD("CSampTask::ScalarDelete_100B21E0", 0x100B21E0, &CSampTask::ScalarDelete_100B21E0);
    RH_METHOD("CSampTask::Destruct_100B2200",     0x100B2200, &CSampTask::Destruct_100B2200);
    RH_METHOD("CSampTask::ScalarDelete_100B2210", 0x100B2210, &CSampTask::ScalarDelete_100B2210);
    RH_METHOD("CSampTask::Destruct_100B2230",     0x100B2230, &CSampTask::Destruct_100B2230);
    RH_FN("game::Unk_100B2240",           0x100B2240, &Unk_100B2240);
    RH_FN("game::Unk_100B2250",           0x100B2250, &Unk_100B2250);
    RH_FN("game::InitTextDrawFonts",      0x100B2260, &InitTextDrawFonts);
    RH_FN("game::AllocTextDrawSlot",      0x100B2290, &AllocTextDrawSlot);
    RH_FN("game::FreeTextDrawSlot",       0x100B22C0, &FreeTextDrawSlot);
    RH_FN("game::TextureLoadTxd",         0x100B2300, &TextureLoadTxd);
    RH_FN("game::TextureRead",            0x100B23D0, &TextureRead);
    RH_FN("game::DrawSprite",             0x100B2410, &DrawSprite);
}
