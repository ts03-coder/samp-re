// CPlayerPed: bullet hit data, pad keys (SetKeys/GetKeys), blip, giving weapons,
// aim target, shooting on behalf of a remote player, jetpack, changing the skin, dance moves.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "../net/CLocalPlayer.h"
#include <cstring>

namespace {
using game::orig::ScriptCommand;
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline CPedGta* GetPedFromRef(int h) { return samp::Stdcall<CPedGta*>(0x100B32E0, h); }
inline bool IsPedRefValid(CPlayerPed* p) { return GetPedFromRef(p->GtaHandle()) != nullptr; }
inline bool PedAlive(CPedGta* g) { return g && g->vtable != kPlaceableVtable; }
inline CPadGta* PadOf(int num) { return samp::Cdecl<CPadGta*>(0x100A6C90, num); }
inline CPadGta* LocalPad() { return game::orig::GetPadState(); }
// On foot and the active simple task is the jetpack (vtable 0x8705C4).
inline bool OnJetpack(CPedGta* g) {
    if (!g || (g->pedFlags & 0x100)) return false;
    void* t = g->intelligence->tasks[TASK_PRIMARY];
    return t && *reinterpret_cast<uintptr_t*>(t) == 0x8705C4;
}
// Current weapon slot of the GTA ped.
inline CWeaponSlot* ActiveWeaponSlot(CPedGta* g) { return &g->weapons[g->activeWeapon]; }

inline uint8_t*& CurrentPlayerNumPtr() { return G<uint8_t*>(0x10113960); }
inline uint8_t*& CamModeBytePtr() { return G<uint8_t*>(0x1011395C); }
inline uint16_t*& CamModeWordPtr() { return G<uint16_t*>(0x10113964); }
inline void SwitchToPlayerContext() { samp::Cdecl<void>(0x1009C420); }
inline void RestoreLocalContext() { samp::Cdecl<void>(0x1009C4B0); }

// Switches GTA's camera and context to remote player num (prologue of 0x100AF1E0 / 0x100AF3E0).
inline void EnterRemoteContext(uint8_t num, uint8_t& savedByte, uint16_t& savedWord) {
    savedByte = *CamModeBytePtr();
    *CamModeBytePtr() = game::orig::GetPlayerCameraMode(num);
    savedWord = *CamModeWordPtr();
    *CamModeWordPtr() = static_cast<uint16_t>(game::orig::GetPlayerCameraMode(num));
    if (*CamModeWordPtr() == 4) *CamModeWordPtr() = 0;
    samp::Cdecl<void>(0x1009C0B0);
    samp::Stdcall<void>(0x1009C140, static_cast<uint32_t>(num));
    samp::Cdecl<void>(0x1009C230);
    samp::Stdcall<void>(0x1009C2B0, static_cast<uint32_t>(num));
    SwitchToPlayerContext();
    samp::Stdcall<void>(0x1009C610, static_cast<uint32_t>(num));
}

using PadKey = int16_t CControllerState::*;
// Pad button: current and previous state.
inline void SetButton(CPadGta* pad, PadKey key, uint16_t v) {
    bool was = pad->now.*key != 0;
    pad->now.*key = v;
    pad->previous.*key = (was && v) ? v : 0;
}
// Same, but "was pressed" is stored as 0xFF (right stick button and pedWalk).
inline void SetButtonFF(CPadGta* pad, PadKey key, bool on) {
    if (!on) {
        pad->now.*key = 0;
        pad->previous.*key = 0;
        return;
    }
    bool was = pad->now.*key == 0xFF;
    pad->now.*key = 0xFF;
    pad->previous.*key = was ? 0xFF : 0;
}
// Axis (2 bits): 2 -> 0x80, 1 -> 0xFF80, otherwise 0; previous = current.
inline void SetAxis(CPadGta* pad, PadKey key, unsigned v) {
    uint16_t a = v == 2 ? 0x80 : v == 1 ? 0xFF80 : 0;
    pad->now.*key = a;
    pad->previous.*key = a;
}

const char* DanceLib(CPlayerPed* p) { return reinterpret_cast<const char*>(samp::VA(0x10116DC0) + p->m_nDanceStyle * 16); }
const char* DanceIdleAnim(CPlayerPed* p) { return reinterpret_cast<const char*>(samp::VA(0x10116E00) + p->m_nDanceStyle * 16); }
}

// 0x100AE9F0: stores the hit data; the local player sends it to the server.
void CPlayerPed::ProcessBulletData(void* hitInfo) {
    auto* hit = static_cast<BULLET_HIT_INFO*>(hitInfo);
    if (!hit) {
        std::memset(&m_bulletHit, 0, sizeof(m_bulletHit));
        m_bHasBulletHit = 0;
        return;
    }
    m_bHasBulletHit = 1;
    m_bulletHit.pHitEntity = hit->pHitEntity;
    m_bulletHit.vecOrigin = hit->vecOrigin;
    m_bulletHit.vecHitPos = hit->vecHitPos;
    m_bulletHit.vecOffsets = hit->vecOffsets;
    if (m_bytePlayerNumber) return;
    CNetGame* ng = samp::pNetGame();
    if (!ng || !ng->m_pPools->m_pPlayer) return;
    ng->m_pPools->m_pPlayer->m_pLocalPlayer->SendBulletData(hit);
}

// 0x100AEAB0: writes sync keys into the player's pad.
void CPlayerPed::SetKeys(uint16_t keys, uint16_t lr, uint16_t ud) {
    CPadGta* pad = PadOf(m_bytePlayerNumber);
    SetButton(pad, &CControllerState::leftStickX, lr);
    SetButton(pad, &CControllerState::leftStickY, ud);
    unsigned k = keys;
    SetButton(pad, &CControllerState::leftShoulder1, (k & 1) ? 0xFF : 0);
    k >>= 1;
    CPedGta* g = m_pPed;
    SetButton(pad, &CControllerState::leftStickButton, (g && (g->pedFlags & 0x100) && (k & 1)) ? 0xFF : 0);
    k >>= 1;
    SetButton(pad, &CControllerState::circle, (k & 1) ? 0xFF : 0);
    k >>= 1;
    SetButton(pad, &CControllerState::cross, (k & 1) ? 0xFF : 0);
    k >>= 1;
    SetButton(pad, &CControllerState::triangle, ((k & 1) && !OnJetpack(m_pPed)) ? 0xFF : 0);
    k >>= 1;
    SetButton(pad, &CControllerState::square, (k & 1) ? 0xFF : 0);
    k >>= 1;
    SetButton(pad, &CControllerState::rightShoulder2, (k & 1) ? 0xFF : 0);
    k >>= 1;
    SetButton(pad, &CControllerState::rightShoulder1, (k & 1) ? 0xFF : 0);
    k >>= 1;
    SetButton(pad, &CControllerState::leftShoulder2, (k & 1) ? 0xFF : 0);
    k >>= 1;
    SetButtonFF(pad, &CControllerState::rightStickButton, k & 1);
    k >>= 1;
    SetButtonFF(pad, &CControllerState::pedWalk, k & 1);
    k >>= 1;
    SetAxis(pad, &CControllerState::rightStickY, k & 3);
    SetAxis(pad, &CControllerState::rightStickX, (k >> 2) & 3);
    samp::Cdecl<void>(0x100A6C00, static_cast<int>(m_bytePlayerNumber), pad);
}

// 0x100AED40: reads sync keys from the local player's pad.
uint16_t CPlayerPed::GetKeys(uint16_t* lr, uint16_t* ud) {
    CPadGta* pad = LocalPad();
    *lr = pad->now.leftStickX;
    *ud = pad->now.leftStickY;
    int16_t ax4 = pad->now.rightStickX, ax6 = pad->now.rightStickY;
    CPedGta* g = m_pPed;
    bool inVeh = g && (g->pedFlags & 0x100);
    unsigned k = ax4 > 0 ? 1 : 0;
    k = k << 1 | (ax4 < 0);
    k = k << 1 | (ax6 > 0);
    k = k << 1 | (ax6 < 0);
    k = k << 1 | (pad->now.pedWalk != 0);
    k = k << 1 | (pad->now.rightStickButton != 0);
    k = k << 1 | (inVeh && pad->now.leftShoulder2 != 0);
    k = k << 1 | (pad->now.rightShoulder1 != 0);
    k = k << 1 | (inVeh && pad->now.rightShoulder2 != 0);
    k = k << 1 | (pad->now.square != 0);
    k = k << 1 | (!OnJetpack(g) && pad->now.triangle != 0);
    k = k << 1 | (pad->now.cross != 0);
    // fire isn't sent if a firearm (other than 46) has an empty clip
    bool noAmmo = false;
    if (g) {
        CWeaponSlot* s = ActiveWeaponSlot(m_pPed);
        uint32_t type = s->type;
        noAmmo = type > 0xF && type != 0x2E && s->totalAmmo == 0;
    }
    k = k << 1 | (!noAmmo && pad->now.circle != 0);
    k = k << 1 | (pad->now.leftStickButton != 0);
    k = k << 1 | (pad->now.leftShoulder1 != 0);
    return static_cast<uint16_t>(k);
}

// 0x100AEEA0: blip above the ped (0x0187) with color id and display mode 2.
void CPlayerPed::Unk_100AEEA0(uint16_t id) {
    int& blip = m_nMarker;
    if (blip) {
        ScriptCommand(0x100ECDA0, blip);
        blip = 0;
    }
    ScriptCommand(0x100ECD3C, GtaHandle(), &blip);
    ScriptCommand(0x100ECDB4, blip, static_cast<uint32_t>(id));
    ScriptCommand(0x100ED034, blip, 2);
}

// 0x100AEF00: CPed::GiveWeapon, loading the weapon model first.
void CPlayerPed::GiveWeapon(int weapon, int ammo) {
    if (!m_pPed || !IsPedRefValid(this)) return;
    int model = samp::Stdcall<int>(0x100B3590, weapon);
    if (model == -1) return;
    CGame* game = samp::pGame();
    if (!game->IsModelLoaded(model)) {
        game->RequestModel(model, 2);
        game->LoadRequestedModels();
        while (!samp::pGame()->IsModelLoaded(model)) samp::Stdcall<void>(samp::Var<uintptr_t>(0x100E5254), 1);   // Sleep
    }
    *CurrentPlayerNumPtr() = m_bytePlayerNumber;
    SwitchToPlayerContext();
    samp::Stdcall<void>(0x1009C610, static_cast<uint32_t>(m_bytePlayerNumber));
    samp::Thiscall<void>(0x5E6080, m_pPed, weapon, ammo, 1);
    RestoreLocalContext();
    SetArmedWeapon(weapon, 0);
    *CurrentPlayerNumPtr() = 0;
}

// 0x100AF000: what the sniper scope is looking at (camera mode 4): the entity under the ray and the hit point.
void* CPlayerPed::GetSniperTarget(VECTOR* out) {
    if (!m_pPed) return nullptr;
    uint8_t mode = m_bytePlayerNumber ? game::orig::GetPlayerCameraMode(m_bytePlayerNumber) : game::orig::GetLocalCameraMode();
    if (mode != 4) return nullptr;
    MATRIX4X4 mat;
    GetMatrix(&mat);
    float* aim = game::orig::GetLocalCameraAim();
    VECTOR bone;
    GetBonePosition(8, &bone);
    VECTOR from, to;
    from.X = static_cast<float>(static_cast<double>(aim[0]) * G<float>(0x100E9C38) + bone.X);
    from.Y = static_cast<float>(static_cast<double>(aim[1]) * G<float>(0x100E9C38) + bone.Y);
    from.Z = static_cast<float>(static_cast<double>(aim[2]) * G<float>(0x100E9C38) + bone.Z);
    to.X = static_cast<float>(static_cast<double>(aim[0]) * G<float>(0x100EA5E4) + bone.X);
    to.Y = static_cast<float>(static_cast<double>(aim[1]) * G<float>(0x100EA5E4) + bone.Y);
    to.Z = static_cast<float>(static_cast<double>(aim[2]) * G<float>(0x100EA5E4) + bone.Z);
    uint8_t colPoint[0x34];
    void* entity = nullptr;
    samp::Cdecl<bool>(0x100B3280, &from, &to, colPoint, &entity, 1, 1, 1, 1, 0, 1, 0, 1);
    if (entity) *out = *reinterpret_cast<VECTOR*>(colPoint);
    return entity;
}

// 0x100AF130: muzzle position: bone 0x18 (0x22 for the other hand) + the weapon's offset.
int CPlayerPed::GetWeaponFirePoint(int leftHand, VECTOR* bonePos, VECTOR* muzzle) {
    int bone = leftHand ? 0x22 : 0x18;
    float* off = Unk_100AC230();
    muzzle->X = off[0];
    muzzle->Y = off[1];
    muzzle->Z = off[2];
    if (PedAlive(m_pPed)) samp::Thiscall<void*>(0x5E4280, m_pPed, bonePos, bone, 0);
    bonePos->Z = static_cast<float>(static_cast<double>(off[2]) + bonePos->Z + G<float>(0x100ED238));
    if (PedAlive(m_pPed)) samp::Thiscall<void*>(0x5E01C0, m_pPed, muzzle, bone, 0);
    return 1;
}

// 0x100AF1E0: fires the ped's weapon (FireSniper for the sniper rifle, otherwise CWeapon::Fire) in its player's context.
int CPlayerPed::Unk_100AF1E0() {
    uint8_t num = m_bytePlayerNumber;
    uint8_t savedByte = 0;
    uint16_t savedWord = 0;
    if (num) EnterRemoteContext(num, savedByte, savedWord);
    G<CPlayerPed*>(0x1015151C) = this;
    G<void*>(0x10151520) = m_bHasBulletHit ? &m_bulletHit : nullptr;
    VECTOR target = {0, 0, 0}, origin = {0, 0, 0};
    bool sniper = false;
    if (m_pPed && IsPedRefValid(this)) {
        int weapon;
        ScriptCommand(0x100ECE04, GtaHandle(), &weapon);
        sniper = static_cast<uint8_t>(weapon) == 0x22;
    }
    if (sniper) {
        CPedGta* g = m_pPed;
        samp::Stdcall<void>(0x100B5C80, g ? ActiveWeaponSlot(g) : nullptr, g);
    } else {
        GetWeaponFirePoint(0, &target, &origin);
        CPedGta* g = m_pPed;
        samp::Stdcall<void>(0x100B5C50, g ? ActiveWeaponSlot(g) : nullptr, g, &target, &origin, 0, 0, 0, 0, 1);
    }
    G<CPlayerPed*>(0x1015151C) = nullptr;
    G<void*>(0x10151520) = nullptr;
    if (m_bytePlayerNumber) {
        *CamModeBytePtr() = savedByte;
        *CamModeWordPtr() = savedWord;
        samp::Cdecl<void>(0x1009C0D0);
        samp::Cdecl<void>(0x1009C250);
        RestoreLocalContext();
    }
    return 1;
}

// 0x100AF3E0: muzzle point and third-person aim target (CCamera::Find3rdPersonCamTargetVector, 300 m).
void CPlayerPed::GetAimTarget(VECTOR* firePoint, VECTOR* target) {
    uint8_t num = m_bytePlayerNumber;
    uint8_t savedByte = 0;
    uint16_t savedWord = 0;
    VECTOR src = {0, 0, 0}, dst = {0, 0, 0};
    if (num) EnterRemoteContext(num, savedByte, savedWord);
    if (m_bytePlayerNumber) game::orig::GetPlayerCameraMode(m_bytePlayerNumber);
    else game::orig::GetLocalCameraMode();
    float* off = Unk_100AC230();
    if (*CamModeBytePtr() == 0x37) {
        MATRIX4X4 m;
        GetNodeMatrix(&m, m_pPed->bones[6]->nodeId);
        samp::Cdecl<void>(0x100B4E60, firePoint, off, &m);
    } else {
        if (PedAlive(m_pPed)) samp::Thiscall<void*>(0x5E4280, m_pPed, firePoint, 0x18, 0);
        firePoint->Z = static_cast<float>(static_cast<double>(off[2]) + firePoint->Z + G<float>(0x100ED238));
    }
    VECTOR p = *firePoint;
    samp::Thiscall<void>(0x514970, reinterpret_cast<void*>(0xB6F028), 300.0f, p.X, p.Y, p.Z, &src, &dst);
    *target = dst;
    if (m_bytePlayerNumber) {
        *CamModeBytePtr() = savedByte;
        *CamModeWordPtr() = savedWord;
        RestoreLocalContext();
        samp::Cdecl<void>(0x1009C0D0);
        samp::Cdecl<void>(0x1009C250);
    }
}

// 0x100AF5D0: gives weapon 44 (unless the ped has 44/45) and starts samp's task 0x100B1FD0 (vtable +0xC).
void CPlayerPed::Unk_100AF5D0() {
    CPedGta* g = m_pPed;
    if (g && (g->goggles || m_bUsingGoggles)) return;
    if (!FindWeaponSlot(0x2C) && !FindWeaponSlot(0x2D)) GiveWeapon(0x2C, 1);
    void* mem = samp::crt::New(0x10);
    void* task = mem ? samp::Thiscall<void*>(0x100B1FD0, mem) : nullptr;
    using Fn = void(__thiscall*)(void*, CPlayerPed*);
    (*reinterpret_cast<Fn**>(task))[3](task, this);
    m_bUsingGoggles = 1;
}

// 0x100AF680: undoes 0x100AF5D0 (CPed 0x5E6010).
void CPlayerPed::Unk_100AF680() {
    CPedGta* g = m_pPed;
    if (!g || (!g->goggles && !m_bUsingGoggles)) return;
    m_bUsingGoggles = 0;
    samp::Thiscall<void>(0x5E6010, g);
}

// 0x100AF6C0: changes the ped's skin.
void CPlayerPed::SetModelIndex(int model) {
    CPedGta* g = m_pPed;
    if (!IsPedRefValid(this)) return;
    if (!samp::Stdcall<int>(0x100B3540, model)) model = 0;
    if (!g) return;
    game::orig::UnprotectMemory(0x5A82C0, 1);
    G<uint8_t>(0x5A82C0) = 0xC3;
    Unk_100AD790();
    CEntity::SetModelIndex(model);
    samp::Thiscall<void>(0x4E68D0, &g->speechAudio, g);
}

// 0x100AF740: removes the jetpack/tasks and puts the ped back where it stands (0x0792 clears the tasks).
void CPlayerPed::Unk_100AF740() {
    if (!GtaHandle() || !m_pPed) return;
    if (OnJetpack(m_pPed)) StopJetpack();
    Unk_100AC860();
    MATRIX4X4 m;
    GetMatrix(&m);
    Teleport(m.pos.X, m.pos.Y, m.pos.Z);
    m_pPed->health = 0.0f;
    *CurrentPlayerNumPtr() = m_bytePlayerNumber;
    ScriptCommand(0x100ECF30, GtaHandle());
    *CurrentPlayerNumPtr() = 0;
}

// 0x100AF7F0: ammo of the weapon in a slot.
void CPlayerPed::SetWeaponAmmo(uint8_t weapon, uint16_t ammo) {
    if (!m_pPed) return;
    if (CWeaponSlot* s = FindWeaponSlot(weapon)) s->totalAmmo = ammo;
}

// 0x100AF820: dancing: moves on arrows/button (16 variants); when waiting, the style's idle animation.
void CPlayerPed::Unk_100AF820() {
    if (!m_bDancing || !m_pPed || !Unk_1009ECC0() || m_bytePlayerNumber) return;
    CPadGta* pad = LocalPad();
    int16_t ud = pad->previous.leftStickY;
    int16_t lr = pad->previous.leftStickX;
    if (!Unk_100AD170()) ApplyAnimation(DanceIdleAnim(this), DanceLib(this), 4.0f, 1, 0, 0, 0, 0);
    bool button = pad->now.cross != 0;
    static const int8_t kMove[3][3] = {{0, 4, 5}, {1, 6, 7}, {-1, 2, 3}};   // [ud >0/<0/0][lr 0/<0/>0]
    int move = kMove[ud > 0 ? 0 : ud < 0 ? 1 : 2][lr == 0 ? 0 : lr < 0 ? 1 : 2];
    if (move < 0) return;
    if (button) move += 8;
    if (move == m_nDanceMove) return;
    m_nDanceMove = move;
    if (const char* anim = GetDanceMoveAnim(move)) ApplyAnimation(anim, DanceLib(this), 4.0f, 0, 0, 0, 0, 0);
}

void InjectPlayerPedWeaponsHooks() {
    RH_METHOD("CPlayerPed::ProcessBulletData",   0x100AE9F0, &CPlayerPed::ProcessBulletData);
    RH_METHOD("CPlayerPed::SetKeys",             0x100AEAB0, &CPlayerPed::SetKeys);
    RH_METHOD("CPlayerPed::GetKeys",             0x100AED40, &CPlayerPed::GetKeys);
    RH_METHOD("CPlayerPed::Unk_100AEEA0",        0x100AEEA0, &CPlayerPed::Unk_100AEEA0);
    RH_METHOD("CPlayerPed::GiveWeapon",          0x100AEF00, &CPlayerPed::GiveWeapon);
    RH_METHOD("CPlayerPed::GetSniperTarget",     0x100AF000, &CPlayerPed::GetSniperTarget);
    RH_METHOD("CPlayerPed::GetWeaponFirePoint",  0x100AF130, &CPlayerPed::GetWeaponFirePoint);
    RH_METHOD("CPlayerPed::Unk_100AF1E0",        0x100AF1E0, &CPlayerPed::Unk_100AF1E0);
    RH_METHOD("CPlayerPed::GetAimTarget",        0x100AF3E0, &CPlayerPed::GetAimTarget);
    RH_METHOD("CPlayerPed::Unk_100AF5D0",        0x100AF5D0, &CPlayerPed::Unk_100AF5D0);
    RH_METHOD("CPlayerPed::Unk_100AF680",        0x100AF680, &CPlayerPed::Unk_100AF680);
    RH_METHOD("CPlayerPed::SetModelIndex",       0x100AF6C0, &CPlayerPed::SetModelIndex);
    RH_METHOD("CPlayerPed::Unk_100AF740",        0x100AF740, &CPlayerPed::Unk_100AF740);
    RH_METHOD("CPlayerPed::SetWeaponAmmo",       0x100AF7F0, &CPlayerPed::SetWeaponAmmo);
    RH_METHOD("CPlayerPed::Unk_100AF820",        0x100AF820, &CPlayerPed::Unk_100AF820);
}
