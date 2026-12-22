// Player contexts (samp.dll 0x1009C0B0–0x1009CCC0): each ped (210 numbers) has its own camera zoom/aspect, camera mode,
// aim direction (0x30 bytes) and weapon skills (11 floats). Before processing a remote ped, SA-MP swaps GTA's
// global values for that ped's and later puts the local ones back.
// Also here: finding animations by name and removing buildings (RemoveBuildingForPlayer).
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <bit>
#include <cstdio>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
// Pointers to GTA variables, stored in samp's data.
inline uint8_t* LocalAim()   { return G<uint8_t*>(0x101039B0); }   // 0xB6F32C, 0x30 bytes
inline uint8_t* LocalStats() { return G<uint8_t*>(0x101039B4); }   // 0xB79380, weapon skills at +0x114
inline float*   Aspect()     { return G<float*>(0x101039B8); }     // 0xC3EFA4
inline float*   Zoom()       { return G<float*>(0x101039BC); }     // 0xB6F250
constexpr float kFov = 35.0f, kInvFov = 0.0285714287f;
inline float* ZoomOf()       { return &G<float>(0x10143E00); }      // [210]
inline float* AspectOf()     { return &G<float>(0x10146908); }      // [210]
inline uint8_t* ModeOf()     { return &G<uint8_t>(0x10143D28); }    // [210]
inline uint8_t* AimOf(int p) { return &G<uint8_t>(0x10144178) + p * 0x30; }
inline float* SkillsOf()     { return &G<float>(0x10146C50); }      // [210][11]
inline float* SavedSkills()  { return &G<float>(0x101468DC); }      // [11]
inline float* LocalSkills()  { return reinterpret_cast<float*>(LocalStats() + 0x114); }
}

namespace game {
// 0x1009C1C0: initial context values: aim zeroed, camera mode 4, weapon skills 1000,
// aspect ≈1/3, zoom 1.
void __cdecl InitPlayerContexts() {
    std::memset(&G<uint8_t>(0x10144148), 0, 0xC * 4);
    std::memset(&G<uint8_t>(0x10144178), 0, 0x9D8 * 4);
    std::memset(ModeOf(), 4, 0xD2);
    for (int i = 0; i < 0x906; ++i) SkillsOf()[i] = 1000.0f;
    for (int i = 0; i < 0xD2; ++i) AspectOf()[i] = std::bit_cast<float>(0x3EAAAA9Fu);   // ≈0.333333
    for (int i = 0; i < 0xD2; ++i) ZoomOf()[i] = 1.0f;
}
// 0x1009C0B0 / 0x1009C0D0: save / restore the local camera's zoom and aspect.
void __cdecl SaveCameraZoomAspect() {
    G<float>(0x10143D20) = *Zoom();
    G<float>(0x101468D8) = *Aspect();
}
void __cdecl RestoreCameraZoomAspect() {
    *Zoom() = G<float>(0x10143D20);
    *Aspect() = G<float>(0x101468D8);
}
// 0x1009C0F0: a ped's zoom and aspect (normalized).
void __stdcall SetPlayerCameraZoomAspect(uint8_t player, float zoom, float aspect) {
    ZoomOf()[player] = zoom;
    AspectOf()[player] = aspect;
}
// 0x1009C110 / 0x1009C120: aspect − 1, and the zoom normalized to 0..1 (field of view 35…70).
double __cdecl GetAspectRatioMinusOne() { return static_cast<double>(*Aspect()) - 1.0f; }
double __cdecl GetCameraZoomNormalized() { return (static_cast<double>(*Zoom()) - kFov) * kInvFov; }
// 0x1009C140: applies a ped's zoom/aspect to GTA's camera.
void __stdcall ApplyPlayerZoomAspect(uint8_t player) {
    *Zoom() = static_cast<float>(static_cast<double>(ZoomOf()[player]) * kFov + kFov);
    *Aspect() = static_cast<float>(static_cast<double>(AspectOf()[player]) + 1.0f);
}
// 0x1009C180 / 0x1009C1A0 / 0x1009C1B0: camera mode of a ped and the local one (0xB6F1A8).
void __stdcall SetPlayerCameraMode(uint8_t mode, uint8_t player) { ModeOf()[player] = mode; }
uint8_t __stdcall GetPlayerCameraMode(uint8_t player) { return ModeOf()[player]; }
uint8_t __cdecl GetLocalCameraMode() { return *G<uint8_t*>(0x1011395C); }
// 0x1009C230 / 0x1009C250 / 0x1009C270: save / restore / address of the local camera's aim.
void __cdecl SaveLocalCameraAim() { std::memcpy(&G<uint8_t>(0x10144148), LocalAim(), 0x30); }
void __cdecl RestoreLocalCameraAim() { std::memcpy(LocalAim(), &G<uint8_t>(0x10144148), 0x30); }
uint8_t* __cdecl GetLocalCameraAim() { return LocalAim(); }
// 0x1009C280 / 0x1009C2B0 / 0x1009C2E0: a ped's aim: store / apply to the camera / address.
void __stdcall SetCameraAim(int player, const void* aim) { std::memcpy(AimOf(player), aim, 0x30); }
void __stdcall ApplyPlayerCameraAim(int player) { std::memcpy(LocalAim(), AimOf(player), 0x30); }
uint8_t* __stdcall GetPlayerCameraFront(int player) { return AimOf(player); }
// 0x1009C300: a ped's weapon skill (skill < 11, player < 210).
void __stdcall SetPlayerWeaponSkill(int player, int skill, uint16_t level) {
    if (skill >= 11 || player >= 210) return;
    SkillsOf()[player * 11 + skill] = static_cast<float>(static_cast<int>(level));
}
// 0x1009C330: the local player's skill: written both to the saved copy and to GTA's stats.
void __stdcall SetLocalWeaponSkill(int skill, uint16_t level) {
    if (skill >= 11) return;
    float v = static_cast<float>(static_cast<int>(level));
    SavedSkills()[skill] = v;
    LocalSkills()[skill] = v;
}
// 0x1009C420 / 0x1009C4B0: save / restore the local player's skills (GTA stats +0x114).
void __cdecl SaveLocalWeaponSkills() {
    for (int i = 0; i < 11; ++i) SavedSkills()[i] = LocalSkills()[i];
}
void __cdecl RestoreLocalWeaponSkills() {
    for (int i = 0; i < 11; ++i) LocalSkills()[i] = SavedSkills()[i];
}
// 0x1009C580: sets all skills to 999 and saves them.
void __cdecl MaxLocalWeaponSkills() {
    for (int i = 0; i < 11; ++i) LocalSkills()[i] = 999.0f;
    SaveLocalWeaponSkills();
}
// 0x1009C610: applies a ped's skills to GTA's stats.
void __stdcall ApplyPlayerWeaponSkills(int player) {
    for (int i = 0; i < 11; ++i) LocalSkills()[i] = SkillsOf()[player * 11 + i];
}
// 0x1009C6E0: number of animation "LIB:NAME" in samp's table (1812 entries of 0x24), 1-based; −1 if not found.
int16_t __cdecl GetAnimIndex(const char* lib, const char* name) {
    if (!lib || !name) return -1;
    if (std::strlen(name) + std::strlen(lib) > 0x24) return -1;
    char buf[0x28];
    std::sprintf(buf, "%s:%s", lib, name);
    samp::Cdecl<void>(0x10017250, buf);   // to upper case
    const char* e = reinterpret_cast<const char*>(samp::VA(0x101039D0));
    for (int i = 0; i < 0x714; ++i, e += 0x24)
        if (!std::strcmp(buf, e)) return static_cast<int16_t>(i + 1);
    return -1;
}
// 0x1009C7C0: animation name by number 1..1812.
const char* __cdecl GetAnimName(int16_t id) {
    if (id > 0x714 || id < 1) return nullptr;
    return reinterpret_cast<const char*>(samp::VA(0x101039AC)) + id * 0x24;
}
// 0x1009C7F0: table 0x10149068: for every "BLOCK:ANIM" entry (0x24 bytes each, from 0x101039D0) stores
// 0x100B3BF0(animation name); entries without ':' are left alone. The block name is copied but never used.
void __cdecl InitAnimTable() {
    int* t = &G<int>(0x10149068);
    for (int i = 0; i < 0x714; ++i) {
        char anim[0x20] = {};
        char block[0x20] = {};
        const char* e = reinterpret_cast<const char*>(samp::VA(0x101039D0)) + i * 0x24;
        const char* colon = samp::Cdecl<const char*>(0x100C7420, e, ':');   // strchr
        if (!colon) continue;
        samp::Cdecl<void>(0x100C8030, block, e, static_cast<size_t>(colon - e));   // strncpy
        const char* src = colon + 1;
        char* dst = anim;
        while ((*dst++ = *src++) != 0) {}
        t[i] = samp::Stdcall<int>(0x100B3BF0, anim);   // game::Unk_100B3BF0
    }
}
// 0x1009C8C0: animation number by its value in table 0x10149068 (1-based), −1 if not found.
int16_t __cdecl FindAnimByValue(int v) {
    const int* t = &G<int>(0x10149068);
    for (int i = 0; i < 0x714; ++i)
        if (t[i] == v) return static_cast<int16_t>(i + 1);
    return -1;
}
// 0x1009C8E0 / 0x1009C910: hides a building: 2000 down (CPlacement and matrix), flag +0x2F.
__declspec(noinline) void __cdecl HideBuilding(uint8_t* e) {
    F<uint8_t>(e, 0x2F) = 1;
    F<float>(e, 0xC) = static_cast<float>(static_cast<double>(F<float>(e, 0xC)) - 2000.0f);
    if (uint8_t* m = F<uint8_t*>(e, 0x14)) F<float>(m, 0x38) = static_cast<float>(static_cast<double>(F<float>(m, 0x38)) - 2000.0f);
}
__declspec(noinline) void __cdecl HideBuildingChecked(uint8_t* e) {
    if (e) HideBuilding(e);
}
// 0x1009C9B0: clears the entries of 0xC73FA0 (0x12 bytes each, coordinates int16 × 0.25) within a radius of a point.
void __cdecl ClearNodesNear(float x, float y, float z, float radius) {
    int n = *reinterpret_cast<int*>(0xC73F98);
    auto* p = reinterpret_cast<int16_t*>(0xC73FA0);
    for (; n > 0; --n, p += 9) {
        float px = static_cast<float>(p[0] * 0.25f), py = static_cast<float>(p[1] * 0.25f), pz = static_cast<float>(p[2] * 0.25f);
        if (samp::Stdcall<float>(0x100B40E0, px, py, pz, x, y, z) < radius) std::memset(p, 0, 12);
    }
}
// 0x1009CA70: hides GTA buildings, dummies and objects of the given model (−1 for any) inside a sphere.
// A live pool entity (vtable isn't 0x863C40) with that model (−1 for any) no farther than r from the point.
static bool InSphere(uint8_t* e, int model, float x, float y, float z, float r) {
    uintptr_t vt = *reinterpret_cast<uintptr_t*>(e);
    if (!vt || vt == 0x863C40) return false;
    if (F<uint16_t>(e, 0x22) != model && model != -1) return false;
    uint8_t* m = F<uint8_t*>(e, 0x14);
    float px = m ? F<float>(m, 0x30) : F<float>(e, 4);
    float py = m ? F<float>(m, 0x34) : F<float>(e, 8);
    float pz = m ? F<float>(m, 0x38) : F<float>(e, 0xC);
    return samp::Stdcall<float>(0x100B40E0, px, py, pz, x, y, z) <= r;
}
void __cdecl RemoveBuildingsInSphere(int model, float x, float y, float z, float radius) {
    uint8_t* e = samp::Cdecl<uint8_t*>(0x100B33E0);   // buildings
    ClearNodesNear(x, y, z, 500.0f);
    for (int i = 0; i < 20000; ++i, e += 0x38)
        if (InSphere(e, model, x, y, z, radius)) HideBuildingChecked(e);
    e = samp::Cdecl<uint8_t*>(0x100B3400);             // dummy
    for (int i = 0; i < 4000; ++i, e += 0x38)
        if (InSphere(e, model, x, y, z, radius)) HideBuildingChecked(e);
    e = samp::Cdecl<uint8_t*>(0x100B3420);             // objects
    for (int i = 0; i < 3000; ++i, e += 0x19C)
        if (InSphere(e, model, x, y, z, radius)) HideBuilding(e);
}
// 0x1009CCC0: RemoveBuildingForPlayer: hides and remembers (entries at 0x1014ACB8, 0x14 bytes each).
void __cdecl RemoveBuilding(int model, float x, float y, float z, float radius) {
    RemoveBuildingsInSphere(model, x, y, z, radius);
    int& n = G<int>(0x1014FAD8);
    uint8_t* r = &G<uint8_t>(0x1014ACB8) + n * 0x14;
    F<int>(r, 0) = model;
    F<float>(r, 4) = x;
    F<float>(r, 8) = y;
    F<float>(r, 0xC) = z;
    F<float>(r, 0x10) = radius;
    ++n;
}
} // namespace game

void InjectPlayerContextHooks() {
    RH_FN("game::SaveCameraZoomAspect",      0x1009C0B0, &game::SaveCameraZoomAspect);
    RH_FN("game::RestoreCameraZoomAspect",   0x1009C0D0, &game::RestoreCameraZoomAspect);
    RH_FN("game::SetPlayerCameraZoomAspect", 0x1009C0F0, &game::SetPlayerCameraZoomAspect);
    RH_FN("game::GetAspectRatioMinusOne",    0x1009C110, &game::GetAspectRatioMinusOne);
    RH_FN("game::GetCameraZoomNormalized",   0x1009C120, &game::GetCameraZoomNormalized);
    RH_FN("game::ApplyPlayerZoomAspect",     0x1009C140, &game::ApplyPlayerZoomAspect);
    RH_FN("game::SetPlayerCameraMode",       0x1009C180, &game::SetPlayerCameraMode);
    RH_FN("game::GetPlayerCameraMode",       0x1009C1A0, &game::GetPlayerCameraMode);
    RH_FN("game::GetLocalCameraMode",        0x1009C1B0, &game::GetLocalCameraMode);
    RH_FN("game::SaveLocalCameraAim",        0x1009C230, &game::SaveLocalCameraAim);
    RH_FN("game::RestoreLocalCameraAim",     0x1009C250, &game::RestoreLocalCameraAim);
    RH_FN("game::GetLocalCameraAim",         0x1009C270, &game::GetLocalCameraAim);
    RH_FN("game::SetCameraAim",              0x1009C280, &game::SetCameraAim);
    RH_FN("game::ApplyPlayerCameraAim",      0x1009C2B0, &game::ApplyPlayerCameraAim);
    RH_FN("game::GetPlayerCameraFront",      0x1009C2E0, &game::GetPlayerCameraFront);
    RH_FN("game::SetPlayerWeaponSkill",      0x1009C300, &game::SetPlayerWeaponSkill);
    RH_FN("game::SetLocalWeaponSkill",       0x1009C330, &game::SetLocalWeaponSkill);
    RH_FN("game::SaveLocalWeaponSkills",     0x1009C420, &game::SaveLocalWeaponSkills);
    RH_FN("game::RestoreLocalWeaponSkills",  0x1009C4B0, &game::RestoreLocalWeaponSkills);
    RH_FN("game::MaxLocalWeaponSkills",      0x1009C580, &game::MaxLocalWeaponSkills);
    RH_FN("game::ApplyPlayerWeaponSkills",   0x1009C610, &game::ApplyPlayerWeaponSkills);
    RH_FN("game::GetAnimIndex",              0x1009C6E0, &game::GetAnimIndex);
    RH_FN("game::InitPlayerContexts",       0x1009C1C0, &game::InitPlayerContexts);
    RH_FN("game::InitAnimTable",            0x1009C7F0, &game::InitAnimTable);
    RH_FN("game::GetAnimName",               0x1009C7C0, &game::GetAnimName);
    RH_FN("game::FindAnimByValue",           0x1009C8C0, &game::FindAnimByValue);
    RH_FN("game::HideBuilding",              0x1009C8E0, &game::HideBuilding);
    RH_FN("game::HideBuildingChecked",       0x1009C910, &game::HideBuildingChecked);
    RH_FN("game::ClearNodesNear",            0x1009C9B0, &game::ClearNodesNear);
    RH_FN("game::RemoveBuildingsInSphere",   0x1009CA70, &game::RemoveBuildingsInSphere);
    RH_FN("game::RemoveBuilding",            0x1009CCC0, &game::RemoveBuilding);
}
