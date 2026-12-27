// Leftovers still in use, 0x100A33B0–0x100C4790: finding a player by GTA ped, friendly fire (teams), GTA patches for
// manual engine/lights, paths of SA-MP's user folder, fog/RW state, /quit, command line parsing.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../gui/CChat.h"
#include <cstdio>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline uint8_t* NetGame() { return G<uint8_t*>(0x1026E8DC); }
inline uint8_t* Pools() { return F<uint8_t*>(NetGame(), 0x3DE); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline char* UserDir() { return &G<char>(0x1026E660); }
inline char* CacheDir() { return &G<char>(0x1026E768); }
inline int FileExists(const char* p) { return samp::Cdecl<int>(0x100B5530, p); }
// Fills GTA code with NOPs (unprotects the page and never restores the protection, same as in the original).
void Nop(uintptr_t at, size_t n) {
    DWORD old;
    VirtualProtect(reinterpret_cast<void*>(at), n, PAGE_EXECUTE_READWRITE, &old);
    std::memset(reinterpret_cast<void*>(at), 0x90, n);
}
}

namespace game {
// 0x100A33B0: remote player number by GTA ped. For a vehicle, the player whose field +0xA (of the first member of
// CRemotePlayer) equals the vehicle's number. 0xFFFF means not found.
uint16_t __cdecl FindPlayerIdByGtaEntity(void* gta) {
    if (!gta) return 0xFFFF;
    uint8_t* pp = F<uint8_t*>(Pools(), 8);
    uint16_t id = samp::Thiscall<uint16_t>(0x10013570, pp, gta);   // CPlayerPool::FindRemotePlayerIDFromGtaPtr
    if (id != 0xFFFF) return id;
    uint16_t vid = samp::Thiscall<uint16_t>(0x1001E440, F<void*>(Pools(), 0xC), gta);   // CVehiclePool::FindIDFromGtaPtr
    if (vid == 0xFFFF) return 0xFFFF;
    int last = F<int>(pp, 0);
    for (int i = 0; i <= last; ++i) {
        uint16_t slot = static_cast<uint16_t>(i);
        if (slot >= 1004 || !F<int>(pp, 0xFB4 + slot * 4)) continue;
        uint8_t* rp = F<uint8_t*>(pp, 4 + slot * 4);
        uint8_t* first = rp ? F<uint8_t*>(rp, 0) : nullptr;
        if (F<uint16_t>(first, 0xA) == vid) return slot;
    }
    return 0xFFFF;
}
// 0x100A4B30: handler for shots at a vehicle (patched jmp at 0x6D7C90): if the local player drives this vehicle and the
// shooter is on the same team, returns 1 (no damage).
int __cdecl IsTeammateShootingMyVehicle(void* veh, void* shooter) {
    if (!NetGame() || !Game() || !Game()->FindPlayerPed()) return 0;
    if (!Game()->FindPlayerPed()->Unk_100AB5E0() || Game()->FindPlayerPed()->IsAPassenger()) return 0;
    if (Game()->FindPlayerPed()->GetGtaVehicle() != veh) return 0;
    uint16_t id = FindPlayerIdByGtaEntity(shooter);
    G<uint16_t>(0x10113B04) = id;
    if (id == 0xFFFF) return 0;
    uint8_t* pp = F<uint8_t*>(Pools(), 8);
    G<uint8_t*>(0x101514DC) = pp;
    if (!pp) return 0;
    uint8_t* settings = F<uint8_t*>(NetGame(), 0x3D5);
    if (!F<uint8_t>(settings, 0x22)) return 0;
    uint8_t team = F<uint8_t>(F<uint8_t*>(pp, 0x2F3A), 0x10C);   // the local player's team
    if (team == 0xFF) return 0;
    uint8_t* rp = samp::Thiscall<uint8_t*>(0x100010F0, F<void*>(Pools(), 8), static_cast<uint32_t>(id));   // CPlayerPool::GetAt
    return F<uint8_t>(rp, 0x109) == team ? 1 : 0;
}
// 0x100A51E0: calls 0x736010 with arguments 5–7 multiplied by 50, then 0x7360D0 (patched call at 0x73AC4B).
int __cdecl ScaledGtaCall(int a1, int a2, int a3, int a4, int a5, float a6, float a7, float a8) {
    a6 *= 50.0f;
    a7 *= 50.0f;
    a8 *= 50.0f;
    samp::Cdecl<void>(0x736010, a1, a2, a3, a4, a5, a6, a7, a8);
    return samp::Cdecl<int>(0x7360D0);
}
// 0x100A9C30: unprotects a page (PAGE_EXECUTE_READWRITE).
BOOL __cdecl UnprotectMemory(void* addr, size_t size) {
    DWORD old;
    return VirtualProtect(addr, size, PAGE_EXECUTE_READWRITE, &old);
}
// 0x100AA350: manual engine and light control: cuts CAutomobile's automatic logic (0x6E1Bxx) and puts in a check
// of bit 0x40 in the flags at +0x428 (mov al,[esi+428h]; test al,40h; jz +28h). Done once.
void __cdecl EnableManualEngineAndLights() {
    if (G<int>(0x1026B130)) return;
    Nop(0x6E1BE3, 0x25);
    Nop(0x6E1C38, 8);
    Nop(0x6E1D98, 0xF);
    Nop(0x6E1DBC, 8);
    Nop(0x6E1BA0, 6);
    Nop(0x6E1BB1, 6);
    Nop(0x6E1BD2, 7);
    static const uint8_t code[10] = {0x8A, 0x86, 0x28, 0x04, 0x00, 0x00, 0xA8, 0x40, 0x74, 0x28};
    std::memcpy(reinterpret_cast<void*>(0x6E1BE5), code, sizeof code);
    G<int>(0x1026B130) = 1;
    G<int>(0x1026B134) = 1;
}
// 0x100C4350: SA-MP's user folder.
char* __cdecl UserFilesDir() { return UserDir(); }
// 0x100C4370: model cache folder: <user>\cache or HKCU\Software\SAMP\model_cache; creates it and \local inside.
void __cdecl InitCacheDir() {
    std::memset(CacheDir(), 0, 0x105);
    char reg[0x105] = {};
    DWORD size = 0x104, type;
    HKEY key;
    std::sprintf(CacheDir(), "%s\\cache", UserDir());
    if (!RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\SAMP", 0, KEY_READ, &key) &&
        !RegQueryValueExA(key, "model_cache", nullptr, &type, reinterpret_cast<BYTE*>(reg), &size))
        std::strncpy(CacheDir(), reg, 0x105);   // the key is never closed, same as in the original
    if (!FileExists(CacheDir())) CreateDirectoryA(CacheDir(), nullptr);
    char local[0x105];
    std::sprintf(local, "%s\\local", CacheDir());
    if (!FileExists(local)) CreateDirectoryA(local, nullptr);
}
// 0x100C44F0: user folder: <GTA User Files>\SAMP (+ \screens) and the cache; without a GTA path, the current folder.
void __cdecl InitUserFilesDir() {
    std::memset(UserDir(), 0, 0x105);
    const char* gtaUser = reinterpret_cast<const char*>(0xC92368);
    if (!std::strlen(gtaUser)) {
        GetCurrentDirectoryA(0x105, UserDir());
        return;
    }
    std::sprintf(UserDir(), "%s\\SAMP", gtaUser);
    if (!FileExists(UserDir())) CreateDirectoryA(UserDir(), nullptr);
    char screens[0x105];
    std::sprintf(screens, "%s\\screens", UserDir());
    if (!FileExists(screens)) CreateDirectoryA(screens, nullptr);
    InitCacheDir();
}
// 0x100C45B0: D3D fog: FOGENABLE (off if 0x1026E928 is set), FOGTABLEMODE = NONE, FOGVERTEXMODE = LINEAR.
void __cdecl SetFogEnabled(int on) {
    int v = G<int>(0x1026E928) ? 0 : on;
    void* dev = G<void*>(0x1026E888);
    if (!dev) return;
    dx::ComCall<long, 0xE4>(dev, 0x1C, v);                 // SetRenderState(D3DRS_FOGENABLE)
    dx::ComCall<long, 0xE4>(G<void*>(0x1026E888), 0x23, 0); // D3DRS_FOGTABLEMODE
    dx::ComCall<long, 0xE4>(G<void*>(0x1026E888), 0x8C, 3); // D3DRS_FOGVERTEXMODE = D3DFOG_LINEAR
}
// 0x100C46A0: RwRenderStateSet through RwEngineInstance (0xC97B24) +0x20.
int __cdecl RwRenderStateSet(int state, int value) {
    void* engine = *reinterpret_cast<void**>(0xC97B24);
    return (*reinterpret_cast<int(__cdecl**)(int, int)>(static_cast<uint8_t*>(engine) + 0x20))(state, value);
}
// 0x100C4700: /quit: disconnects from the server (RakClient::Disconnect(500, 0)) and marks that we are exiting.
void __cdecl QuitGame() {
    uint8_t* ng = NetGame();
    if (ng && F<int>(ng, 0x3CD) == 5) {
        void* rak = F<void*>(ng, 0x2C);
        (*reinterpret_cast<void(__thiscall***)(void*, int, int)>(rak))[2](rak, 500, 0);
    }
    G<int>(0x1026E878) = 1;
    G<uint32_t>(0x1026E87C) = GetTickCount();
}
// 0x100C4740: value of a command line argument: skips spaces, then reads up to a space/'-'/'/'.
void __cdecl ParseArgToken(const char* s, char* out) {
    while (*s == ' ') ++s;
    for (; *s && *s != ' ' && *s != '-' && *s != '/'; ++s) *out++ = *s;
    *out = 0;
}
// 0x100C4790: a value in quotes (doesn't check for the end of the string before the first quote, same as in the original).
void __cdecl ParseQuotedArg(const char* s, char* out) {
    while (*s != '"') ++s;
    for (++s; *s && *s != '"'; ++s) *out++ = *s;
    *out = 0;
}
} // namespace game

void InjectGameMiscHooks() {
    RH_FN("game::FindPlayerIdByGtaEntity",     0x100A33B0, &game::FindPlayerIdByGtaEntity);
    RH_FN("game::IsTeammateShootingMyVehicle", 0x100A4B30, &game::IsTeammateShootingMyVehicle);
    RH_FN("game::ScaledGtaCall",               0x100A51E0, &game::ScaledGtaCall);
    RH_FN("game::UnprotectMemory",             0x100A9C30, &game::UnprotectMemory);
    RH_FN("game::EnableManualEngineAndLights", 0x100AA350, &game::EnableManualEngineAndLights);
    RH_FN("game::UserFilesDir",                0x100C4350, &game::UserFilesDir);
    RH_FN("game::InitCacheDir",                0x100C4370, &game::InitCacheDir);
    RH_FN("game::InitUserFilesDir",            0x100C44F0, &game::InitUserFilesDir);
    RH_FN("game::SetFogEnabled",               0x100C45B0, &game::SetFogEnabled);
    RH_FN("game::RwRenderStateSet",            0x100C46A0, &game::RwRenderStateSet);
    RH_FN("game::QuitGame",                    0x100C4700, &game::QuitGame);
    RH_FN("game::ParseArgToken",               0x100C4740, &game::ParseArgToken);
    RH_FN("game::ParseQuotedArg",              0x100C4790, &game::ParseQuotedArg);
}
