// CActorPed (samp.dll 0x1009BB80–0x1009C090): a server actor, i.e. a GTA ped created by script (opcode 0x009A, type 5).
#include "GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cstring>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline CPedGta* GetPedFromRef(int h) { return samp::Stdcall<CPedGta*>(0x100B32E0, h); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline bool InWorld(CActorPed* a) { return a->m_pPed && GetPedFromRef(a->m_nGtaHandle); }
}

// 0x1009BB80: scalar deleting dtor of the base CEntity (vtable 0x100EC28C).
CEntity* CEntity::ScalarDelete(uint8_t flags) {
    m_vtable = samp::VA(0x100EC28C);
    if (flags & 1) samp::Cdecl<void>(0x100C6CC3, this);   // crt::Delete samp.dll
    return this;
}

// 0x1009BBA0: ctor(model, x, y, z, angle): loads the model (waiting 1 ms at a time), 0x009A create_char (type 5, z − 1),
// heading 0x0173, 0x0446 (0) and 0x060B (0x10006).
CActorPed* CActorPed::ConstructImpl(int model, float x, float y, float z, float angle) {
    std::memset(reinterpret_cast<uint8_t*>(this) + 4, 0, 0x3C);
    m_vtable = samp::VA(0x100EC298);
    m_pPed = nullptr;
    m_nGtaHandle = 0;
    m_bInvulnerable = 0;
    int handle = 0;
    if (!Game()->IsModelLoaded(model)) {
        Game()->RequestModel(model, 2);
        Game()->LoadRequestedModels();
        while (!Game()->IsModelLoaded(model)) Sleep(1);
    }
    ScriptCommand(0x100EC200, 5, model, static_cast<double>(x), static_cast<double>(y),
                  static_cast<double>(z) - 1.0f, &handle);
    ScriptCommand(0x100EC23C, handle, static_cast<double>(angle));
    m_nGtaHandle = handle;
    CPedGta* ped = GetPedFromRef(handle);
    m_pPed = ped;
    m_pGtaEntity = ped;
    ScriptCommand(0x100EC228, m_nGtaHandle, 0);
    ScriptCommand(0x100EC278, m_nGtaHandle, 0x10006);
    return this;
}
// 0x1009BCF0: deletes the GTA ped (its scalar deleting dtor) and clears references to it.
void CActorPed::DestroyPed() {
    CPedGta* ped = m_pPed;
    if (ped && GetPedFromRef(m_nGtaHandle) && m_pPed->vtable != kPlaceableVtable) {
        (*reinterpret_cast<void(__thiscall***)(void*, int)>(ped))[0](ped, 1);
        m_pPed = nullptr;
        m_pGtaEntity = nullptr;
        return;
    }
    m_nGtaHandle = 0;
    m_pPed = nullptr;
    m_pGtaEntity = nullptr;
}
// 0x1009BD50: animation (0x0812). The original refuses to play the "SEX" library; waits up to 15 ms for the block to load.
void CActorPed::ApplyAnimation(const char* name, const char* lib, float delta, int loop, int lockX, int lockY, int freeze, int time) {
    if (!InWorld(this)) return;
    if (!_stricmp(lib, "SEX")) return;
    if (!Game()->Unk_100A0560(lib)) {
        Game()->Unk_100A0540(lib);
        if (!Game()->Unk_100A0560(lib)) {
            int tries = 0;
            do {
                Sleep(1);
                if (++tries == 15) return;
            } while (!Game()->Unk_100A0560(lib));
        }
    }
    ScriptCommand(0x100EC264, m_nGtaHandle, name, lib, static_cast<double>(delta), loop, lockX, lockY, freeze, time);
}
// 0x1009BE20 / 0x1009BE40: clears the ped's tasks (CPedIntelligence::FlushImmediately through 0x10143D1C).
namespace game {
int __cdecl FlushActorTasks() {
    samp::Thiscall<void>(0x601640, G<CPedGta*>(0x10143D1C)->intelligence, 1);
    return 1;
}
} // namespace game
void CActorPed::ClearAnimations() {
    G<CPedGta*>(0x10143D1C) = m_pPed;
    if (m_pPed) game::FlushActorTasks();
}
// 0x1009BE60: heading in degrees.
void CActorPed::SetFacingAngle(float deg) {
    if (!InWorld(this)) return;
    m_pPed->aimingRotation = samp::Cdecl<float>(0x100B50E0, deg);   // DegToHeading
}
// 0x1009BEA0 / 0x1009BEC0: health; zero or less kills the ped (0x0321).
float CActorPed::GetHealth() { return m_pPed ? m_pPed->health : 0.0f; }
void CActorPed::SetHealth(float h) {
    if (!m_pPed) return;
    m_pPed->health = h;
    if (!(m_pPed->health > 0.0f)) ScriptCommand(0x100EC250, m_nGtaHandle);
}
// 0x1009BF00 / 0x1009BF20: armour.
float CActorPed::GetArmour() { return m_pPed ? m_pPed->armour : 0.0f; }
void CActorPed::SetArmour(float a) {
    if (m_pPed) m_pPed->armour = a;
}
// 0x1009BF40 / 0x1009BF50: ped flags.
uint32_t CActorPed::GetPedFlags() { return m_pPed ? m_pPed->pedFlags : 0; }
void CActorPed::SetPedFlags(uint32_t f) {
    if (m_pPed) m_pPed->pedFlags = f;
}
// 0x1009BF70
int CActorPed::IsDead() { return m_pPed && m_pPed->health > 0.0f ? 0 : 1; }
// 0x1009BFA0 / 0x1009BFB0: ped state.
uint8_t CActorPed::GetState() { return static_cast<uint8_t>(m_pPed->state); }
void CActorPed::SetState(uint8_t s) {
    if (m_pPed) m_pPed->state = s;
}
// 0x1009BFD0: flag 0x100: in a vehicle.
int CActorPed::IsInVehicle() { return m_pPed ? (m_pPed->pedFlags >> 8) & 1 : 0; }
// 0x1009BFF0: invulnerability (0x02AB set_char_proofs).
void CActorPed::SetInvulnerable(uint8_t v) {
    if (!m_pPed) return;
    m_bInvulnerable = v;
    if (v) ScriptCommand(0x100EC214, m_nGtaHandle, 1, 1, 1, 1, 1);
    else ScriptCommand(0x100EC214, m_nGtaHandle, 0, 0, 0, 1, 0);
}
// 0x1009C040 / 0x1009C090 — dtor / scalar deleting dtor.
void CActorPed::Destruct() {
    m_vtable = samp::VA(0x100EC298);
    DestroyPed();
    m_vtable = samp::VA(0x100EC28C);
}
CActorPed* CActorPed::ScalarDelete(uint8_t flags) {
    Destruct();
    if (flags & 1) samp::Cdecl<void>(0x100C6CC3, this);
    return this;
}

void InjectActorPedHooks() {
    RH_METHOD("CEntity::ScalarDelete",     0x1009BB80, &CEntity::ScalarDelete);
    RH_METHOD("CActorPed::Construct",      0x1009BBA0, &CActorPed::ConstructImpl);
    RH_METHOD("CActorPed::DestroyPed",     0x1009BCF0, &CActorPed::DestroyPed);
    RH_METHOD("CActorPed::ApplyAnimation", 0x1009BD50, &CActorPed::ApplyAnimation);
    RH_FN("game::FlushActorTasks",         0x1009BE20, &game::FlushActorTasks);
    RH_METHOD("CActorPed::ClearAnimations",0x1009BE40, &CActorPed::ClearAnimations);
    RH_METHOD("CActorPed::SetFacingAngle", 0x1009BE60, &CActorPed::SetFacingAngle);
    RH_METHOD("CActorPed::GetHealth",      0x1009BEA0, &CActorPed::GetHealth);
    RH_METHOD("CActorPed::SetHealth",      0x1009BEC0, &CActorPed::SetHealth);
    RH_METHOD("CActorPed::GetArmour",      0x1009BF00, &CActorPed::GetArmour);
    RH_METHOD("CActorPed::SetArmour",      0x1009BF20, &CActorPed::SetArmour);
    RH_METHOD("CActorPed::GetPedFlags",    0x1009BF40, &CActorPed::GetPedFlags);
    RH_METHOD("CActorPed::SetPedFlags",    0x1009BF50, &CActorPed::SetPedFlags);
    RH_METHOD("CActorPed::IsDead",         0x1009BF70, &CActorPed::IsDead);
    RH_METHOD("CActorPed::GetState",       0x1009BFA0, &CActorPed::GetState);
    RH_METHOD("CActorPed::SetState",       0x1009BFB0, &CActorPed::SetState);
    RH_METHOD("CActorPed::IsInVehicle",    0x1009BFD0, &CActorPed::IsInVehicle);
    RH_METHOD("CActorPed::SetInvulnerable",0x1009BFF0, &CActorPed::SetInvulnerable);
    RH_METHOD("CActorPed::Destruct",       0x1009C040, &CActorPed::Destruct);
    RH_METHOD("CActorPed::ScalarDelete",   0x1009C090, &CActorPed::ScalarDelete);
}
