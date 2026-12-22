// CRemotePlayer: a remote player: creation and removal, radar markers, entering/leaving vehicles,
// receiving sync data (Store*) and applying it to the ped and vehicle every frame (Process).
#include "../Pools.h"
#include "../CNetGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../game/CGame.h"
#include "../../game/GameObjects.h"
#include "../../gui/CChat.h"
#include "../CLocalPlayer.h"
#include <cmath>
#include <cstring>

namespace {
// Player color table (stdcall): SetPlayerColor(id, rgba), GetPlayerColor(id) -> rgba.
inline void     SetPlayerColor(uint16_t id, uint32_t color) { samp::Stdcall<void>(0x100A6AD0, static_cast<uint32_t>(id), color); }
inline uint32_t GetPlayerColor(uint16_t id)                 { return samp::Stdcall<uint32_t>(0x100A6AF0, static_cast<uint32_t>(id)); }

inline constexpr uint8_t PLAYER_STATE_ONFOOT = 0x11;
inline constexpr uint8_t PLAYER_STATE_DRIVER = 0x13;
inline constexpr uint8_t PLAYER_STATE_WASTED = 0x20;
}

// 0x10016040
CRemotePlayer* CRemotePlayer::Construct() {
    m_VehicleID = 0;
    m_byteUnk10A = 0;
    m_nID = 0xFFFF;
    m_pPed = nullptr;
    m_byteUnk1C4 = 0;
    m_nUnk109 = 0xFF;
    m_nUnk10 = 1;
    m_nUnk0C = 0;
    m_bJetpack = 0;
    m_hGlobalMarker = 0;
    m_byteSpecialAction = 0;
    m_bIsNPC = 0;
    m_nUnk1CD = 0;
    m_dwFollowTick = GetTickCount();
    m_dwFollowTask = GetTickCount();
    m_dwUnk1C5 = GetTickCount();
    Unk_10015A50();
    return this;
}

// 0x100160C0
void CRemotePlayer::Destruct() {
    if (m_hGlobalMarker) {
        samp::pGame()->DisableMarker(m_hGlobalMarker);
        m_hGlobalMarker = 0;
    }
    m_bShowGlobalMarker = 0;
    if (m_pPed) {
        samp::pGame()->RemovePlayer(m_pPed);
        m_pPed = nullptr;
    }
}

// 0x10014120
void CRemotePlayer::HideGlobalMarker(int show) {
    if (!show && m_hGlobalMarker) {
        samp::pGame()->DisableMarker(m_hGlobalMarker);
        m_hGlobalMarker = show;
    }
    m_bShowGlobalMarker = show;
}

// 0x10014160: a marker for a player who isn't streamed in is only set if there is no ped. The color is the player ID.
void CRemotePlayer::ShowGlobalMarker(short x, short y, short z) {
    m_bShowGlobalMarker = 1;
    if (m_hGlobalMarker) {
        samp::pGame()->DisableMarker(m_hGlobalMarker);
        m_hGlobalMarker = 0;
    }
    if (m_pPed) return;
    int handle = samp::pGame()->CreateRadarMarkerIcon(0, static_cast<float>(x), static_cast<float>(y),
                                                      static_cast<float>(z), m_nID, 0);
    m_nGlobalMarkerZ = z;
    m_nGlobalMarkerX = x;
    m_nGlobalMarkerY = y;
    m_hGlobalMarker = handle;
}

// 0x10014200: the player is standing on a vehicle or object.
int CRemotePlayer::IsSurfing() {
    return m_byteUnk10A == PLAYER_STATE_ONFOOT && m_onfootData.wSurfID != 0 && m_onfootData.wSurfID != 0xFFFF && m_onfootData.wSurfID < 3000;
}

// 0x10014260: puts a ped standing on a vehicle (wSurfID < 2000) or object (2000..3000) at that entity's position
// plus vecSurfOffsets (each axis within ±100). The entity's speeds are read but never used.
void CRemotePlayer::UpdateSurfing() {
    if (m_byteUnk10A != PLAYER_STATE_ONFOOT) return;
    uint16_t id = m_onfootData.wSurfID;
    if (!id || id == 0xFFFF || id >= 3000) return;
    auto* pools = samp::pNetGame()->m_pPools;
    CEntity* entity;
    if (id < 2000) {
        if (!pools->m_pVehicle->m_bNotEmpty[id]) return;
        entity = pools->m_pVehicle->m_pObject[id];
    } else {
        id = static_cast<uint16_t>(id - 2000);
        if (id > 1000) return;
        if (!pools->m_pObject->m_bNotEmpty[id]) return;
        entity = pools->m_pObject->m_pObject[id];
    }
    if (!entity) return;
    VECTOR* off = &m_onfootData.vecSurfOffsets;
    if (off->X > 100.0f || off->X < -100.0f) return;
    if (off->Y > 100.0f || off->Y < -100.0f) return;
    if (off->Z > 100.0f || off->Z < -100.0f) return;
    MATRIX4X4 entityMat, pedMat;
    VECTOR move, turn, pos;
    entity->GetMatrix(&entityMat);
    entity->GetMoveSpeedVector(&move);
    entity->GetTurnSpeedVector(&turn);
    m_pPed->GetMatrix(&pedMat);
    game::orig::ProjectPoint(&pos, &entityMat, off);   // 0x100B4480
    pedMat.pos = pos;
    m_pPed->Unk_1009F5F0(pedMat);
}

// 0x100144E0: takes the player out of the vehicle at once (places them where it is).
void CRemotePlayer::ExitVehicleNow() {
    if (!m_pPed || !m_pPed->Unk_100AB5E0()) return;
    MATRIX4X4 m;
    m_pPed->GetMatrix(&m);
    m_pPed->Unk_100ABCE0(m.pos.X, m.pos.Y, m.pos.Z);
    m_pVehicle = nullptr;
}

// 0x10015BB0: for a driver, the distance to the vehicle is used.
double CRemotePlayer::GetDistanceFromCamera() {
    if (!m_pPed) return 10000.0f;
    CEntity* e = m_pPed;
    if (m_byteUnk10A == PLAYER_STATE_DRIVER && m_pVehicle) e = m_pVehicle;
    return e->GetDistanceFromCamera();
}

// 0x10015BE0
void CRemotePlayer::SetColor(uint32_t color) { SetPlayerColor(m_nID, color); }

// 0x10015C10: RGBA -> ARGB with an opaque alpha.
uint32_t CRemotePlayer::GetColorAsARGB() { return (GetPlayerColor(m_nID) >> 8) | 0xFF000000; }

// 0x10015C30 — RPC EnterVehicle.
void CRemotePlayer::PutInVehicle(uint16_t vehId, int seat) {
    CVehiclePool* vp = samp::pNetGame()->m_pPools->m_pVehicle;
    CVehicle* veh = (vehId < MAX_VEHICLES && vp->m_bNotEmpty[vehId]) ? vp->m_pObject[vehId] : nullptr;
    if (!m_pPed || !veh || m_pPed->Unk_100AB5E0()) return;
    int ref = vp->GetRefFromId(vehId);
    if (!ref || ref == 0xFFFF) return;
    m_pPed->SetKeys(0, 0, 0);
    m_pPed->PutDirectlyInVehicle(ref, seat);
}

// 0x10015CC0 — RPC ExitVehicle.
void CRemotePlayer::RemoveFromVehicle() {
    if (!m_pPed || !m_pPed->Unk_100AB5E0()) return;
    m_pPed->SetKeys(0, 0, 0);
    m_pPed->RemoveFromVehicle();
}

// 0x10015CF0: a remote player became the driver (ONFOOT -> DRIVER) of the vehicle the local player is driving:
// it was stolen, so the local player is put one meter above it.
void CRemotePlayer::CheckCarJack(uint8_t newState, uint8_t oldState) {
    if (newState != PLAYER_STATE_DRIVER || oldState != PLAYER_STATE_ONFOOT) return;
    CPlayerPed* local = samp::pGame()->FindPlayerPed();
    if (!local || !local->Unk_100AB5E0() || local->IsAPassenger()) return;
    CVehiclePool* vp = samp::pNetGame()->m_pPools->m_pVehicle;
    if (vp->FindIDFromGtaPtr(local->GetGtaVehicle()) != m_VehicleID) return;
    MATRIX4X4 m;
    local->GetMatrix(&m);
    local->Unk_100ABCE0(m.pos.X, m.pos.Y, m.pos.Z + 1.0f);
    samp::pGame()->DisplayGameText("~r~Car Jacked~w~!", 1000, 5);
}

// 0x10015DB0
int CRemotePlayer::GetUnk1D1() {
    if (!m_pPed || !m_pPed->Unk_1009ECC0() || m_pPed->IsEnteringVehicle() || m_pPed->IsExitingVehicle()) return 0;
    return m_nUnk1D1;
}

// 0x10016E70: after an exception in Process the ped is deleted and the player leaves the world.
void CRemotePlayer::ResetAfterException() {
    if (m_pPed) {
        Unk_10015A50();
        samp::pGame()->RemovePlayer(m_pPed);
        m_pPed = nullptr;
    }
    m_byteUnk10A = 0;
    m_nUnk10 = 1;
}

// 0x10016EB0 — RPC WorldPlayerDeath.
void CRemotePlayer::HandleDeath() {
    if (m_pPed) {
        m_pPed->SetKeys(0, 0, 0);
        m_pPed->Unk_100AF740();
    }
    if (m_byteUnk10A != PLAYER_STATE_WASTED) m_byteUnk10A = PLAYER_STATE_WASTED;
    Unk_10015A50();
}

// 0x10016F60 — RPC Chat.
void CRemotePlayer::AddChatMessage(const char* text) {
    uint16_t id = m_nID;
    const char* name = samp::pNetGame()->m_pPools->m_pPlayer->GetPlayerName(id);
    uint32_t color = (GetPlayerColor(id) >> 8) | 0xFF000000;
    samp::pChat()->AddChatMessage(name, color, text);
}

// 0x10016F00: nick, ours or a remote player's (id <= 1004).
const char* CPlayerPool::GetPlayerName(uint16_t id) {
    if (id == m_localPlayerId) return m_localPlayerName.c_str();
    if (id > MAX_PLAYERS || !m_pObject[id]) return nullptr;
    return m_pObject[id]->m_szNick.c_str();
}

// ============================================================================
// Sync: receiving packets (Store*) and applying them every frame (Process)
// ============================================================================

namespace {
inline constexpr uint8_t PLAYER_STATE_PASSENGER = 0x12;
inline constexpr uint8_t PLAYER_STATE_SPAWNED   = 0x21;
inline constexpr uint8_t SYNC_ONFOOT    = 0x10;
inline constexpr uint8_t SYNC_INCAR     = 0x11;
inline constexpr uint8_t SYNC_PASSENGER = 0x12;

// Factors for pulling the speed towards the target (globals in the original's .data).
inline float OnFootLerp() { return samp::Var<float>(0x100FE498); }   // 0.1
inline float InCarLerp()  { return samp::Var<float>(0x100FE49C); }   // 0.06
inline int   ClampTurnSpeed() { return samp::Var<int>(0x100FE4A0); } // 1

// (target - cur) * k + speed with x87 precision (53 bits), stored as float.
inline float Approach(float target, float cur, float k, float speed) {
    return static_cast<float>((static_cast<double>(target) - cur) * k + speed);
}

// Vehicle by ID without calling GetAt (inlined in the original).
inline CVehicle* VehicleById(CVehiclePool* vp, uint16_t id) {
    return (id < MAX_VEHICLES && vp->m_bNotEmpty[id]) ? vp->m_pObject[id] : nullptr;
}

// Gives the ped the weapon from the packet: tries to switch to it first and, if the ped doesn't have it, gives it with 9999 ammo.
void SyncWeapon(CPlayerPed* ped, const uint8_t& weaponField, bool mask, int flag) {
    auto w = [&] { return static_cast<uint8_t>(mask ? (weaponField & 0x3F) : weaponField); };
    if (ped->GetCurrentWeapon() == w()) return;
    ped->SetArmedWeapon(w(), flag);
    if (ped->GetCurrentWeapon() == w()) return;
    ped->GiveWeapon(w(), 9999);
    ped->SetArmedWeapon(w(), flag);
}

struct CAMERA_AIM { VECTOR front, source, sourceBeforeLookBehind, up; };
}

// 0x10015A50: zeroes all received state. The trailer block (+0x58) is left alone.
void CRemotePlayer::ResetAllSyncAttributes() {
    m_VehicleID = 0;
    m_fHealth = 0.0f;
    m_fArmour = 0.0f;
    m_pVehicle = nullptr;
    m_byteSeatID = 0;
    m_bPassengerDriveBy = 0;
    m_nGlobalMarkerX = m_nGlobalMarkerY = m_nGlobalMarkerZ = 0;
    m_byteSpecialAction = 0;
    m_dwLastAnimation = 0;
    m_nUnk1D1 = 2;
    std::memset(&m_onfootData, 0, sizeof(m_onfootData));
    std::memset(&m_incarData, 0, sizeof(m_incarData));
    std::memset(&m_passengerData, 0, sizeof(m_passengerData));
    std::memset(&m_aimData, 0, sizeof(m_aimData));
    m_vecFollowOffset = {0.0f, 0.0f, 0.0f};
    if (m_hGlobalMarker) {
        samp::pGame()->DisableMarker(m_hGlobalMarker);
        m_hGlobalMarker = 0;
    }
    m_bShowGlobalMarker = 0;
    if (CNetGame* ng = samp::pNetGame())
        m_nLastTimestamp = samp::Thiscall<int>(0x10008570, ng);   // CNetGame::GetTime → RakNet::GetTime
}

// 0x10016A90: RPC WorldPlayerAdd. team is unused.
int CRemotePlayer::Spawn(uint8_t, int skin, int, VECTOR* pos, float rot, uint32_t color, uint8_t fightStyle) {
    if (!samp::pGame()->Unk_100A0220()) return 0;
    if (m_pPed) {
        samp::pGame()->RemovePlayer(m_pPed);
        m_pPed = nullptr;
    }
    CPlayerPed* ped = samp::pGame()->NewPlayer(skin, pos->X, pos->Y, pos->Z, rot, 1, m_bIsNPC);
    if (!ped) {
        if (m_byteUnk10A) m_byteUnk10A = 0;
        return 0;
    }
    if (color) SetPlayerColor(m_nID, color);
    if (m_hGlobalMarker) {
        samp::pGame()->DisableMarker(m_hGlobalMarker);
        m_hGlobalMarker = 0;
    }
    if (samp::pNetGame()->m_pSettings->m_nPlayerMarkersMode) ped->Unk_100AEEA0(m_nID);
    m_pPed = ped;
    m_fHealth = 100.0f;
    ped->SetKeys(0, 0, 0);
    if (fightStyle != 4) ped->SetFightingStyle(fightStyle);
    if (m_byteUnk10A != PLAYER_STATE_SPAWNED) m_byteUnk10A = PLAYER_STATE_SPAWNED;
    return 1;
}

// 0x10016BB0: ID_PLAYER_SYNC. Packets older than the last one (by timestamp) are dropped.
void CRemotePlayer::StoreOnFootFullSyncData(ONFOOT_SYNC_DATA* d, uint32_t timestamp) {
    m_pVehicle = nullptr;
    if (timestamp && static_cast<int>(timestamp - m_nLastTimestamp) < 0) return;
    m_nLastTimestamp = timestamp;
    m_onfootData = *d;
    m_fHealth = static_cast<float>(d->byteHealth);
    m_byteUnk1C4 = SYNC_ONFOOT;
    m_fArmour = static_cast<float>(d->byteArmour);
    m_dwUnk1C5 = GetTickCount();
    m_byteSpecialAction = d->byteSpecialAction;
    if (static_cast<int>(m_onfootData.dwAnimation) < 0) m_onfootData.dwAnimation = 0;
    if (m_pPed && m_pPed->Unk_100AB5E0() && m_byteSpecialAction != 3 && m_byteSpecialAction != 4 &&
        !m_pPed->IsExitingVehicle())
        ExitVehicleNow();
    if (m_byteUnk10A != PLAYER_STATE_ONFOOT) m_byteUnk10A = PLAYER_STATE_ONFOOT;
}

// 0x10016C90 — ID_VEHICLE_SYNC.
void CRemotePlayer::StoreInCarFullSyncData(INCAR_SYNC_DATA* d, uint32_t timestamp) {
    if (timestamp && static_cast<int>(timestamp - m_nLastTimestamp) < 0) return;
    m_nLastTimestamp = timestamp;
    m_incarData = *d;
    m_VehicleID = d->VehicleID;
    m_pVehicle = VehicleById(samp::pNetGame()->m_pPools->m_pVehicle, m_VehicleID);
    m_byteSeatID = 0;
    m_fHealth = static_cast<float>(d->bytePlayerHealth);
    m_byteUnk1C4 = SYNC_INCAR;
    m_fArmour = static_cast<float>(d->bytePlayerArmour);
    m_dwUnk1C5 = GetTickCount();
    m_byteSpecialAction = 0;
    if (m_pPed && !m_pPed->Unk_100AB5E0()) EnterVehicleFromSync();
    if (m_byteUnk10A != PLAYER_STATE_DRIVER) {
        CheckCarJack(PLAYER_STATE_DRIVER, m_byteUnk10A);
        m_byteUnk10A = PLAYER_STATE_DRIVER;
    }
}

// 0x10016D80: ID_PASSENGER_SYNC (no timestamp).
void CRemotePlayer::StorePassengerFullSyncData(PASSENGER_SYNC_DATA* d) {
    m_passengerData = *d;
    m_VehicleID = d->VehicleID;
    m_byteSeatID = d->byteSeatFlags & 0x3F;
    m_pVehicle = VehicleById(samp::pNetGame()->m_pPools->m_pVehicle, m_VehicleID);
    m_fHealth = static_cast<float>(d->bytePlayerHealth);
    m_byteUnk1C4 = SYNC_PASSENGER;
    m_fArmour = static_cast<float>(d->bytePlayerArmour);
    m_dwUnk1C5 = GetTickCount();
    m_byteSpecialAction = 0;
    if (m_pPed && !m_pPed->Unk_100AB5E0()) EnterVehicleFromSync();
    if (m_byteUnk10A != PLAYER_STATE_PASSENGER) m_byteUnk10A = PLAYER_STATE_PASSENGER;
}

// 0x10015230: ID_AIM_SYNC: camera, aim and weapon state (reloading, empty clip).
void CRemotePlayer::StoreAimFullSyncData(AIM_SYNC_DATA* d) {
    if (!m_pPed) return;
    game::orig::SetPlayerCameraMode(d->byteCamMode, m_pPed->m_bytePlayerNumber);
    VECTOR front = d->vecAimf1;
    VECTOR up{0.0f, 0.0f, 0.0f};
    game::orig::CalcCameraUp(&front, &up);
    CAMERA_AIM aim;
    aim.front = d->vecAimf1;
    aim.source = d->vecAimPos;
    aim.sourceBeforeLookBehind = d->vecAimPos;
    aim.up = up;
    m_pPed->SetCameraAim(reinterpret_cast<float*>(&aim));
    m_pPed->SetAimZ(d->fAimZ);
    float aspect = static_cast<float>(static_cast<double>(d->byteAspectRatio) * 0.003921569f);
    float zoom = static_cast<float>(static_cast<double>(d->byteCamZoomWeaponState & 0x3F) * 0.015873017f);
    game::orig::SetPlayerCameraZoomAspect(m_pPed->m_bytePlayerNumber, zoom, aspect);
    CWeaponSlot* slot = m_pPed->GetCurrentWeaponSlot();
    uint8_t state = d->byteCamZoomWeaponState >> 6;
    if (state == 3) slot->state = 2;
    else if (state != 2) slot->ammoInClip = state;
    else if (static_cast<uint32_t>(slot->ammoInClip) < 2) slot->ammoInClip = 2;
}

// 0x10015380: ID_UNOCCUPIED_SYNC: a vehicle without a driver. A small difference is corrected with
// speed, a large one (> 6/6/3 m) with a teleport.
void CRemotePlayer::StoreUnoccupiedSyncData(UNOCCUPIED_SYNC_DATA* d) {
    uint16_t id = d->VehicleID;
    if (!id || id == 0xFFFF) return;
    CVehiclePool* vp = samp::pNetGame()->m_pPools->m_pVehicle;
    if (!vp) return;
    CVehicle* veh = VehicleById(vp, id);
    vp->m_lastUndrivenBy[id] = m_nID;
    if (!veh || veh->Unk_100B6850() || veh->GetTractor()) return;
    if (!game::orig::IsValidNormal(&d->vecDirection) || !game::orig::IsValidNormal(&d->vecRoll) ||
        !game::orig::IsValidPosition(&d->vecPos) || !game::orig::IsValidSpeed(&d->vecMoveSpeed) ||
        !game::orig::IsValidSpeed(&d->vecTurnSpeed))
        return;
    MATRIX4X4 m;
    veh->GetMatrix(&m);
    m.up = d->vecDirection;
    m.right = d->vecRoll;
    using game::orig::FloatDifference;
    if (FloatDifference(d->vecPos.X, m.pos.X) <= 0.1f && FloatDifference(d->vecPos.Y, m.pos.Y) <= 0.1f &&
        FloatDifference(d->vecPos.Z, m.pos.Z) <= 0.1f)
        return;
    if (!(FloatDifference(d->vecPos.X, m.pos.X) > 6.0f) && !(FloatDifference(d->vecPos.Y, m.pos.Y) > 6.0f) &&
        !(FloatDifference(d->vecPos.Z, m.pos.Z) > 3.0f)) {
        veh->SetMatrix(m);                         // new rotation, old position
        veh->SetMoveSpeedVector(d->vecMoveSpeed);
        veh->SetTurnSpeedVector(d->vecTurnSpeed);
        VECTOR v{0.0f, 0.0f, 0.0f};
        veh->GetMoveSpeedVector(&v);
        if (FloatDifference(d->vecPos.X, m.pos.X) > 0.05) v.X = Approach(d->vecPos.X, m.pos.X, InCarLerp(), v.X);
        if (FloatDifference(d->vecPos.Y, m.pos.Y) > 0.05) v.Y = Approach(d->vecPos.Y, m.pos.Y, InCarLerp(), v.Y);
        if (FloatDifference(d->vecPos.Z, m.pos.Z) > 0.05) v.Z = Approach(d->vecPos.Z, m.pos.Z, InCarLerp(), v.Z);
        veh->SetMoveSpeedVector(v);
        *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(veh) + 0x83) = 1;   // [~] moves according to unoccupied sync
        return;
    }
    m.pos = d->vecPos;
    veh->SetMatrix(m);
    veh->SetMoveSpeedVector(d->vecMoveSpeed);
    veh->SetTurnSpeedVector(d->vecTurnSpeed);
}

// 0x10015740: ID_TRAILER_SYNC: the trailer of the vehicle this player drives.
void CRemotePlayer::StoreTrailerFullSyncData(TRAILER_SYNC_DATA* d) {
    uint16_t id = d->TrailerID;
    if (!id || id == 0xFFFF) return;
    CVehicle* trailer = VehicleById(samp::pNetGame()->m_pPools->m_pVehicle, id);
    CVehicle* tractor = m_pVehicle;
    if (!tractor || !trailer) return;
    if (!trailer->Unk_100B74E0() && !tractor->Unk_100B7540()) return;
    if (tractor->GetTrailer() != trailer) {
        tractor->SetTrailer(trailer);
        tractor->Unk_100B7380();
    }
    MATRIX4X4 m;
    trailer->GetMatrix(&m);
    game::orig::QuaternionToMatrix(&d->quat, &m);
    using game::orig::FloatDifference;
    if (FloatDifference(d->vecPos.X, m.pos.X) <= 0.5f && FloatDifference(d->vecPos.Y, m.pos.Y) <= 0.5f &&
        FloatDifference(d->vecPos.Z, m.pos.Z) <= 0.5f)
        return;
    if (!(FloatDifference(d->vecPos.X, m.pos.X) > 6.0f) && !(FloatDifference(d->vecPos.Y, m.pos.Y) > 6.0f) &&
        !(FloatDifference(d->vecPos.Z, m.pos.Z) > 3.0f)) {
        trailer->SetMatrix(m);
        trailer->SetTurnSpeedVector(d->vecTurnSpeed);
        VECTOR v{0.0f, 0.0f, 0.0f};
        trailer->GetMoveSpeedVector(&v);
        if (FloatDifference(d->vecPos.X, m.pos.X) > 0.05f) v.X = Approach(d->vecPos.X, m.pos.X, 0.025f, v.X);
        if (FloatDifference(d->vecPos.Y, m.pos.Y) > 0.05f) v.Y = Approach(d->vecPos.Y, m.pos.Y, 0.025f, v.Y);
        if (FloatDifference(d->vecPos.Z, m.pos.Z) > 0.05f) v.Z = Approach(d->vecPos.Z, m.pos.Z, 0.025f, v.Z);
        trailer->SetMoveSpeedVector(v);
        return;
    }
    m.pos = d->vecPos;
    trailer->SetMatrix(m);
    trailer->SetMoveSpeedVector(d->vecMoveSpeed);
    trailer->SetTurnSpeedVector(d->vecTurnSpeed);
}

// 0x10015DF0: ID_BULLET_SYNC: a remote player's shot that hit a player/vehicle.
void CRemotePlayer::StoreBulletSyncData(BULLET_SYNC_DATA* d) {
    if (!m_pPed || !m_pPed->Unk_1009ECC0()) return;
    BULLET_HIT_INFO info{};
    info.vecOrigin = d->vecOrigin;
    info.vecHitPos = d->vecHitPos;
    info.vecOffsets = d->vecOffsets;
    if (d->byteHitType != BULLET_HIT_NONE) {
        if (info.vecOffsets.X > 300.0f || info.vecOffsets.X < -300.0f || info.vecOffsets.Y > 300.0f ||
            info.vecOffsets.Y < -300.0f || info.vecOffsets.Z > 300.0f || info.vecOffsets.Z < -300.0f)
            return;
        if (d->byteHitType == BULLET_HIT_PLAYER) {
            if (CPlayerPool* pp = samp::pNetGame()->m_pPools->m_pPlayer) {
                uint16_t hit = d->wHitID;
                if (hit == pp->m_localPlayerId) {
                    info.pHitEntity = reinterpret_cast<uint8_t*>(samp::pGame()->FindPlayerPed()->m_pPed);
                } else {
                    if (hit == m_nID) return;
                    if (pp->GetSlotState(hit)) {
                        CRemotePlayer* rp = pp->GetAt(hit);
                        if (rp->m_pPed) info.pHitEntity = reinterpret_cast<uint8_t*>(rp->m_pPed->m_pPed);
                    }
                }
            }
        } else if (d->byteHitType == BULLET_HIT_VEHICLE) {
            if (CVehiclePool* vp = samp::pNetGame()->m_pPools->m_pVehicle) {
                uint16_t hit = d->wHitID;
                if (vp->GetSlotState(hit)) info.pHitEntity = static_cast<uint8_t*>(vp->GetAt(hit)->m_pVehicle);
            }
        }
    }
    if (m_pPed->Unk_1009ECC0()) SyncWeapon(m_pPed, d->byteWeaponID, false, 1);
    m_pPed->ProcessBulletData(&info);
    m_pPed->Unk_100AF1E0();
}

// 0x10013FD0: the ped looks where the remote player's camera looks ("FollowPedSA" task).
void CRemotePlayer::ProcessHeadTracking() {
    if (!m_pPed || !m_pPed->Unk_1009ECC0() || m_bIsNPC) return;
    if (CGame* g = samp::pGame(); g && !*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(g) + 0x59)) return;
    if (m_pPed->GetStuffType()) return;
    MATRIX4X4 m;
    m_pPed->GetMatrix(&m);
    uint32_t now = GetTickCount();
    if (now - m_dwFollowTick > 1000) {
        float* front = game::orig::GetPlayerCameraFront(m_pPed->m_bytePlayerNumber);
        // x and y stay in x87 registers, but the original stores z as a float
        double ax = static_cast<double>(front[0]) * 20.0f + m.pos.X;
        double ay = static_cast<double>(front[1]) * 20.0f + m.pos.Y;
        float az = static_cast<float>(static_cast<double>(front[2]) * 20.0f + m.pos.Z);
        m_dwFollowTick = now;
        m_vecFollowOffset.X = static_cast<float>(ax - m.pos.X);
        m_vecFollowOffset.Y = static_cast<float>(ay - m.pos.Y);
        m_vecFollowOffset.Z = static_cast<float>(static_cast<double>(az) - m.pos.Z);
    }
    if (now - m_dwFollowTask > 200) {
        VECTOR target{m.pos.X + m_vecFollowOffset.X, m.pos.Y + m_vecFollowOffset.Y, m.pos.Z + m_vecFollowOffset.Z};
        m_pPed->TaskFollow("FollowPedSA", 0, 1000, -1, &target, 0, 0.1f, 500, 3, 0);
        m_dwFollowTask = now;
    }
}

// 0x10014410: puts the ped into the vehicle from incar/passenger sync.
void CRemotePlayer::EnterVehicleFromSync() {
    CVehiclePool* vp = samp::pNetGame()->m_pPools->m_pVehicle;
    if (!m_pPed || m_pPed->Unk_100AB5E0()) return;
    uint16_t id = m_VehicleID;
    if (id >= MAX_VEHICLES || !vp->m_bNotEmpty[id] || !vp->m_pObject[id]) return;
    const uint8_t& weapon = m_byteSeatID ? m_passengerData.byteWeapon : m_incarData.byteWeapon;
    SyncWeapon(m_pPed, weapon, true, 0);
    m_pPed->PutInVehicleSeat(vp->GetRefFromId(m_VehicleID), m_byteSeatID);
}

// 0x10014530: special actions: crouch, phone, jetpack, hands up, beer/cigarettes, handcuffs, box.
void CRemotePlayer::ProcessSpecialActions() {
    if (!m_pPed || !m_pPed->Unk_1009ECC0()) return;
    CPlayerPed* ped = m_pPed;
    if (m_byteSpecialAction == 1) {
        if (!ped->IsDucking()) { ped->StartDucking(); return; }
    }
    if (m_byteSpecialAction != 1 && ped->IsDucking()) ped->StopDucking();

    if (m_byteSpecialAction == 11) {
        if (!ped->IsUsingCellphone()) { ped->Unk_100AD7E0(1); return; }
    }
    if (m_byteSpecialAction != 11 && ped->IsUsingCellphone()) { ped->Unk_100AD7E0(0); return; }

    if (m_byteSpecialAction == 2) {
        if (!ped->IsUsingJetpack()) { m_bJetpack = 1; ped->StartJetpack(); return; }
    }
    if (m_byteSpecialAction != 2 && ped->IsUsingJetpack()) { m_bJetpack = 0; ped->StopJetpack(); return; }

    if (m_byteSpecialAction == 10 && !ped->HasHandsUp()) ped->HandsUp();
    if (m_byteSpecialAction != 10 && ped->HasHandsUp()) ped->StopDancing();   // 0x100AD290 also ends "hands up"

    if (!ped->IsPissing() && m_byteSpecialAction == 68) ped->StartPissing();
    if (ped->IsPissing() && m_byteSpecialAction != 68) ped->StopPissing();

    if (m_byteSpecialAction == 20 && ped->GetStuffType() != 1) ped->GiveStuff(1);   // beer
    if (m_byteSpecialAction == 22 && ped->GetStuffType() != 2) ped->GiveStuff(2);   // cigarette
    if (m_byteSpecialAction == 23 && ped->GetStuffType() != 3) ped->GiveStuff(3);   // wine
    if (m_byteSpecialAction == 21 && ped->GetStuffType() != 4) ped->GiveStuff(4);   // sprunk
    if (ped->GetStuffType()) {
        uint8_t a = m_byteSpecialAction;
        if (a == 20 || a == 22 || a == 23 || a == 21) ped->Unk_100AD410();
        else ped->Unk_100AD370();
    }

    if (!ped->IsCuffed() && m_byteSpecialAction == 24) ped->Unk_100AC670(1);
    if (ped->IsCuffed()) {
        uint8_t a = m_byteSpecialAction;
        if (a != 24 && a != 3 && a != 4) ped->Unk_100AC670(0);
    }
    if (!ped->IsCarrying() && m_byteSpecialAction == 25) ped->SetCarrying(1);
    if (ped->IsCarrying()) {
        uint8_t a = m_byteSpecialAction;
        if (a != 25 && a != 3 && a != 4) ped->SetCarrying(0);
    }
    ped->Unk_100ACBB0();
}

// 0x10014780: on foot: a difference of up to 2/2/1 m is corrected with speed, anything more with a teleport.
void CRemotePlayer::UpdateOnFootPositionAndSpeed() {
    if (!m_pPed) return;
    MATRIX4X4 m;
    m_pPed->GetMatrix(&m);
    if (m_pPed->Unk_1009ECC0()) {
        using game::orig::FloatDifference;
        m_vecPosDiff.X = static_cast<float>(FloatDifference(m_vecPosOnFootTarget.X, m.pos.X));
        m_vecPosDiff.Y = static_cast<float>(FloatDifference(m_vecPosOnFootTarget.Y, m.pos.Y));
        float dz = static_cast<float>(FloatDifference(m_vecPosOnFootTarget.Z, m.pos.Z));
        m_vecPosDiff.Z = dz;
        if (m_vecPosDiff.X <= 1e-05f && m_vecPosDiff.Y <= 1e-05f && dz <= 1e-05f) return;
        if (!(m_vecPosDiff.X > 2.0f) && !(m_vecPosDiff.Y > 2.0f) && !(dz > 1.0f)) {
            VECTOR v;
            m_pPed->GetMoveSpeedVector(&v);
            float k = OnFootLerp();
            if (m_vecPosDiff.X > 1e-05f) v.X = Approach(m_vecPosOnFootTarget.X, m.pos.X, k, v.X);
            if (m_vecPosDiff.Y > 1e-05f) v.Y = Approach(m_vecPosOnFootTarget.Y, m.pos.Y, k, v.Y);
            if (m_vecPosDiff.Z > 1e-05f) v.Z = Approach(m_vecPosOnFootTarget.Z, m.pos.Z, k, v.Z);
            m_pPed->SetMoveSpeedVector(v);
            return;
        }
    }
    m.pos = m_vecPosOnFootTarget;
    m_pPed->SetMatrix(m);
}

// 0x10014B10: ped rotation: slerp to the packet's quaternion (t = 0.75) and the heading angle.
void CRemotePlayer::UpdateOnFootRotation() {
    if (!m_pPed) return;
    MATRIX4X4 m;
    m_pPed->GetMatrix(&m);
    QUATERNION cur, out;
    game::orig::MatrixToQuaternion(&m, &cur);
    game::orig::Slerp(&out, &m_onfootData.quat, &cur, 0.75f);
    game::orig::QuaternionToMatrix(&out, &m);
    m_pPed->SetMatrix(m);
    double heading = std::atan2(-static_cast<double>(m.up.X), static_cast<double>(m.up.Y)) * 57.29578f;
    float rot = static_cast<float>(heading);
    if (heading < 0.0) rot = rot + 360.0f;
    else if (rot >= 360.0f) rot = rot - 360.0f;
    m_pPed->ForceTargetRotation(rot);
}

// 0x10014BE0
void CRemotePlayer::UpdateOnFootTarget(VECTOR* pos, VECTOR* speed) {
    m_vecPosOnFootTarget = *pos;
    m_vecMoveSpeedOnFoot = *speed;
    m_pPed->SetMoveSpeedVector(m_vecMoveSpeedOnFoot);
}

// 0x10014C50: in a vehicle: the limits are 8/8 m and 0.5 m of height (2 m for boats, planes, helicopters).
void CRemotePlayer::UpdateInCarPositionAndSpeed() {
    VECTOR v{0.0f, 0.0f, 0.0f};
    if (!m_pVehicle) return;
    MATRIX4X4 m;
    m_pVehicle->GetMatrix(&m);
    if (!m_pVehicle->Unk_1009ECC0()) {
        m.pos = m_vecPosInCarTarget;
        m_pVehicle->SetMatrix(m);
        return;
    }
    using game::orig::FloatDifference;
    m_vecPosDiff.X = static_cast<float>(FloatDifference(m_vecPosInCarTarget.X, m.pos.X));
    m_vecPosDiff.Y = static_cast<float>(FloatDifference(m_vecPosInCarTarget.Y, m.pos.Y));
    double dz = FloatDifference(m_vecPosInCarTarget.Z, m.pos.Z);   // the value from ST0 is compared
    m_vecPosDiff.Z = static_cast<float>(dz);
    if (m_vecPosDiff.X <= 0.05f && m_vecPosDiff.Y <= 0.05f && dz <= 0.05f) return;
    float maxZ = 0.5f;
    if (m_pVehicle->GetVehicleSubtype() == 4 || m_pVehicle->GetVehicleSubtype() == 5 || m_pVehicle->GetVehicleSubtype() == 3)
        maxZ = 2.0f;
    if (!(m_vecPosDiff.X > 8.0f) && !(m_vecPosDiff.Y > 8.0f) && !(m_vecPosDiff.Z > maxZ)) {
        m_pVehicle->GetMoveSpeedVector(&v);
        if (m_vecPosDiff.X > 0.05f) v.X = Approach(m_vecPosInCarTarget.X, m.pos.X, InCarLerp(), v.X);
        if (m_vecPosDiff.Y > 0.05f) v.Y = Approach(m_vecPosInCarTarget.Y, m.pos.Y, InCarLerp(), v.Y);
        if (m_vecPosDiff.Z > 0.05f) v.Z = Approach(m_vecPosInCarTarget.Z, m.pos.Z, InCarLerp(), v.Z);
        if (FloatDifference(v.X, 0.0f) > 0.01f || FloatDifference(v.Y, 0.0f) > 0.01f || FloatDifference(v.Z, 0.0f) > 0.01f)
            m_pVehicle->SetMoveSpeedVector(v);
        return;
    }
    m.pos = m_vecPosInCarTarget;
    m_pVehicle->SetMatrix(m);
    m_pVehicle->SetMoveSpeedVector(m_vecMoveSpeedInCar);
}

// 0x10014F50: vehicle rotation: limits the turn speed to ±0.02 and slerps to the target (t = 0.75).
void CRemotePlayer::UpdateInCarRotation() {
    VECTOR turn{0.0f, 0.0f, 0.0f};
    if (!m_pVehicle) return;
    if (ClampTurnSpeed()) {
        m_pVehicle->GetTurnSpeedVector(&turn);
        for (float* t : {&turn.X, &turn.Y, &turn.Z}) {
            if (*t > 0.02f) *t = 0.02f;
            else if (*t < -0.02f) *t = -0.02f;
        }
        m_pVehicle->SetTurnSpeedVector(turn);
    }
    MATRIX4X4 m;
    m_pVehicle->GetMatrix(&m);
    QUATERNION cur, out;
    game::orig::MatrixToQuaternion2(&m, &cur);
    game::orig::Slerp(&out, &m_quatInCarTarget, &cur, 0.75f);
    game::orig::NormalizeQuaternion(&out);
    game::orig::QuaternionToMatrix2(&out, &m);
    m_pVehicle->SetMatrix(m);
}

// 0x100150C0
void CRemotePlayer::UpdateInCarTarget(MATRIX4X4* m, VECTOR* pos, VECTOR* speed) {
    game::orig::MatrixToQuaternion2(m, &m_quatInCarTarget);
    m_vecPosInCarTarget = *pos;
    m_vecMoveSpeedInCar = *speed;
    m_pVehicle->SetMoveSpeedVector(*speed);
}

// 0x10015130: train/tram: teleports if it is off by more than 10 m on X or Y, speed from the packet.
void CRemotePlayer::UpdateTrainDriving(MATRIX4X4* m, VECTOR* speed, float trainSpeed) {
    if (!m_pPed || !m_pVehicle) return;
    MATRIX4X4 cur;
    m_pVehicle->GetMatrix(&cur);
    double dx = m->pos.X < cur.pos.X ? static_cast<double>(cur.pos.X) - m->pos.X : static_cast<double>(m->pos.X) - cur.pos.X;
    double dy = m->pos.Y < cur.pos.Y ? static_cast<double>(cur.pos.Y) - m->pos.Y : static_cast<double>(m->pos.Y) - cur.pos.Y;
    if (dy > 10.0f || dx > 10.0f)
        samp::Thiscall<void>(0x1009E930, m_pVehicle, m->pos.X, m->pos.Y, m->pos.Z);   // CEntity::Teleport
    VECTOR v;
    m_pVehicle->GetMoveSpeedVector(&v);
    v = *speed;
    m_pVehicle->SetMoveSpeedVector(v);
    m_pVehicle->SetTrainSpeed(trainSpeed);
}

// 0x10016110: every frame: applies the last packet, then updates the ped's state.
void CRemotePlayer::Process() {
    if (!m_pPed) return;
    if (!m_byteUnk10A) {
        ResetAllSyncAttributes();
        samp::pGame()->RemovePlayer(m_pPed);
        m_pPed = nullptr;
        return;
    }
    int sinceUpdate = static_cast<int>(GetTickCount() - m_dwUnk1C5);

    // 1. Apply a new packet (m_byteUnk1C4 is its type)
    if (m_byteUnk10A == PLAYER_STATE_ONFOOT && m_byteUnk1C4 == SYNC_ONFOOT && !m_pPed->Unk_100AB5E0()) {
        if (!IsSurfing()) {
            UpdateOnFootTarget(&m_onfootData.vecPos, &m_onfootData.vecMoveSpeed);
            UpdateOnFootPositionAndSpeed();
        } else {
            UpdateOnFootTarget(&m_onfootData.vecPos, &m_onfootData.vecMoveSpeed);
        }
        if (m_pPed->Unk_1009ECC0()) SyncWeapon(m_pPed, m_onfootData.byteWeapon, true, 0);
        if (static_cast<int8_t>(m_onfootData.wKeys & 0xFF) < 0) {   // aiming
            if (m_pPed->GetCurrentWeapon() == 34 || m_pPed->GetCurrentWeapon() == 35 || m_pPed->GetCurrentWeapon() == 36)
                m_pPed->SetPedStateRaw(12);
        } else if (m_pPed->GetPedState() == 12) {
            m_pPed->SetPedStateRaw(1);
        }
        uint32_t anim = m_onfootData.dwAnimation;
        if (m_dwLastAnimation != anim) {
            if (anim) m_pPed->PlayAnimationById(anim);
            if (m_onfootData.dwAnimation == 0 && m_dwLastAnimation == 0x1804067C) {
                m_pPed->ApplyAnimation("VEND_EAT_P", "VENDING", 4.0f, 0, 0, 0, 0, -1);
                m_onfootData.dwAnimation = 0xFFFFFFFF;
            }
            anim = m_onfootData.dwAnimation;
            m_dwLastAnimation = anim;
            m_nUnk1CD = 0;
        }
        if (m_nUnk1CD == 0 && anim == 0 && m_pPed->Unk_100AD1B0())
            m_pPed->ApplyAnimation("crry_prtial", "CARRY", 4.0f, 0, 0, 0, 0, 0);
        m_pVehicle = nullptr;
        m_byteUnk1C4 = 0;
    } else if (m_byteUnk10A == PLAYER_STATE_DRIVER && m_byteUnk1C4 == SYNC_INCAR && m_pPed->Unk_100AB5E0()) {
        if (!m_pVehicle || !m_pVehicle->Unk_100B78A0()) return;
        game::orig::NormalizeQuaternion(&m_incarData.quat);
        MATRIX4X4 m{};
        game::orig::QuaternionToMatrix(&m_incarData.quat, &m);
        m.pos = m_incarData.vecPos;
        if (m_pVehicle->GetModelIndex() == 538 || m_pVehicle->GetModelIndex() == 537 || m_pVehicle->GetModelIndex() == 449) {
            UpdateTrainDriving(&m, &m_incarData.vecMoveSpeed, m_incarData.fTrainSpeed);
        } else {
            UpdateInCarTarget(&m, &m_incarData.vecPos, &m_incarData.vecMoveSpeed);
            UpdateInCarPositionAndSpeed();
        }
        if (m_pVehicle->GetModelIndex() == 520) m_pVehicle->SetHydraThrusters(m_incarData.dwHydraThrustAngle);
        if (m_pVehicle->GetVehicleSubtype() == 2 || m_pVehicle->GetVehicleSubtype() == 6) m_pVehicle->SetBikeLean(m_incarData.fTrainSpeed);
        m_pVehicle->SetSirenOn(m_incarData.byteSirenOn);
        m_pVehicle->SetLandingGearState(m_incarData.byteLandingGearState);
        m_pVehicle->SetHealth(m_incarData.fCarHealth);
        if (m_incarData.TrailerID == 0 || m_incarData.TrailerID >= MAX_VEHICLES) {
            if (m_pVehicle->GetTrailer()) {
                m_pVehicle->Unk_100B73A0();
                m_pVehicle->SetTrailer(nullptr);
            }
        }
        SyncWeapon(m_pPed, m_incarData.byteWeapon, true, 0);
        m_byteUnk1C4 = 0;
    } else if (m_byteUnk10A == PLAYER_STATE_PASSENGER && m_byteUnk1C4 == SYNC_PASSENGER && m_pPed->Unk_100AB5E0()) {
        if (!m_pVehicle || !m_pVehicle->Unk_100B78A0()) return;
        if (m_pPed->Unk_1009ECC0()) SyncWeapon(m_pPed, m_passengerData.byteWeapon, true, 0);
        if (m_pPed->GetPedState() == 50) {                 // drive-by (bit 6 of the seat flags)
            bool done = false;
            if (m_passengerData.byteSeatFlags & 0x40) {
                if (!m_pPed->Unk_100AC7A0() && m_pPed->Unk_1009ECC0() && m_pPed->Unk_100AC700()) m_bPassengerDriveBy = 1;
                done = (m_passengerData.byteSeatFlags & 0x40) != 0;
            }
            if (!done && m_pPed->Unk_100AC7A0() && m_pPed->Unk_1009ECC0()) {
                m_pPed->Unk_100AC7F0();
                m_bPassengerDriveBy = 0;
            }
        }
        // handcuffs (bit 7)
        if (m_passengerData.byteSeatFlags & 0x80) {
            if (!m_pPed->IsCuffed()) m_pPed->Unk_100AC670(1);
            else if (!(m_passengerData.byteSeatFlags & 0x80) && m_pPed->IsCuffed()) m_pPed->Unk_100AC670(0);
        } else if (m_pPed->IsCuffed()) {
            m_pPed->Unk_100AC670(0);
        }
        m_byteUnk1C4 = 0;
    }

    // 2. The ped's state in the current mode
    if (m_byteUnk10A == PLAYER_STATE_ONFOOT && !m_pPed->Unk_100AB5E0()) {
        UpdateOnFootRotation();
        ProcessHeadTracking();
        ProcessSpecialActions();
        m_bPassengerDriveBy = 0;
        m_pPed->SetKeys(m_onfootData.wKeys, m_onfootData.lrAnalog, m_onfootData.udAnalog);
        if (IsSurfing()) {
            if (m_onfootData.wSurfID < MAX_VEHICLES) {
                m_pPed->Unk_1009EF70(0);
                m_pPed->Unk_1009EF20(0);
            }
        } else if (m_byteSpecialAction == 3) {
            m_pPed->Unk_1009EF70(0);
            m_pPed->Unk_1009EF20(0);
        } else {
            m_pPed->Unk_1009EF70(1);
            m_pPed->Unk_1009EF20(1);
        }
        const VECTOR& s = m_onfootData.vecMoveSpeed;
        if (s.X == 0.0f && s.Y == 0.0f && s.Z == 0.0f) {
            m_pPed->SetMoveSpeedVector(s);
            if (m_nUnk1D1 != 2 && sinceUpdate >= 3000) m_nUnk1D1 = 2;
        } else if (m_nUnk1D1 != 2 && sinceUpdate >= 1500) {
            m_nUnk1D1 = 2;
        }
        if (GetTickCount() - m_dwUnk1C5 > 3000) {         // no packets for 3 s: stop at the last position
            m_onfootData.lrAnalog = 0;
            m_onfootData.udAnalog = 0;
            m_pPed->SetMoveSpeedVector(VECTOR{0.0f, 0.0f, 0.0f});
            MATRIX4X4 m;
            m_pPed->GetMatrix(&m);
            m.pos = m_onfootData.vecPos;
            m_pPed->SetMatrix(m);
        }
    } else if (m_byteUnk10A == PLAYER_STATE_DRIVER && m_pPed->Unk_100AB5E0()) {
        if (m_pVehicle && m_pVehicle->GetModelIndex() != 538 && m_pVehicle->GetModelIndex() != 537 &&
            m_pVehicle->GetModelIndex() != 449)
            UpdateInCarRotation();
        m_bPassengerDriveBy = 0;
        m_pPed->Unk_100ACB50();
        if (m_pVehicle && m_pVehicle->Unk_100B7570()) m_pPed->VFunc08();
        const VECTOR& s = m_incarData.vecMoveSpeed;
        if (m_bIsNPC && s.X == 0.0f && s.Y == 0.0f && s.Z == 0.0f && m_pVehicle) m_pVehicle->SetMoveSpeedVector(s);
        m_pPed->SetKeys(m_incarData.wKeys, m_incarData.lrAnalog, m_incarData.udAnalog);
        m_pPed->Unk_100AD9E0();
        if (s.X == 0.0f && s.Y == 0.0f && s.Z == 0.0f) {
            if (m_nUnk1D1 != 2 && sinceUpdate > 3000) m_nUnk1D1 = 2;
        } else if (m_nUnk1D1 != 2 && sinceUpdate > 1500) {
            m_nUnk1D1 = 2;
        }
        ProcessHeadTracking();
    } else if (m_byteUnk10A == PLAYER_STATE_PASSENGER && m_pPed->Unk_100AB5E0()) {
        m_pPed->Unk_100ACB50();
        m_pPed->SetKeys(m_passengerData.wKeys, 0, 0);
        if (m_nUnk1D1 != 2 && sinceUpdate >= 3000) m_nUnk1D1 = 2;
        ProcessHeadTracking();
    } else {
        m_pPed->SetMoveSpeedVector(VECTOR{0.0f, 0.0f, 0.0f});
        m_pPed->SetKeys(0, 0, 0);
        m_bPassengerDriveBy = 0;
    }

    if (m_byteUnk10A != PLAYER_STATE_WASTED) m_pPed->SetHealth(1000.0f);   // the server works out the damage to a remote ped
    if (m_nUnk1D1 == 2 && sinceUpdate < 1500) m_nUnk1D1 = 0;
}

void InjectRemotePlayerHooks() {
    RH_METHOD("CRemotePlayer::CRemotePlayer",         0x10016040, &CRemotePlayer::Construct);
    RH_METHOD("CRemotePlayer::~CRemotePlayer",        0x100160C0, &CRemotePlayer::Destruct);
    RH_METHOD("CRemotePlayer::HideGlobalMarker",      0x10014120, &CRemotePlayer::HideGlobalMarker);
    RH_METHOD("CRemotePlayer::ShowGlobalMarker",      0x10014160, &CRemotePlayer::ShowGlobalMarker);
    RH_METHOD("CRemotePlayer::IsSurfing",             0x10014200, &CRemotePlayer::IsSurfing);
    RH_METHOD("CRemotePlayer::UpdateSurfing",         0x10014260, &CRemotePlayer::UpdateSurfing);
    RH_METHOD("CRemotePlayer::ExitVehicleNow",        0x100144E0, &CRemotePlayer::ExitVehicleNow);
    RH_METHOD("CRemotePlayer::GetDistanceFromCamera", 0x10015BB0, &CRemotePlayer::GetDistanceFromCamera);
    RH_METHOD("CRemotePlayer::SetColor",              0x10015BE0, &CRemotePlayer::SetColor);
    RH_METHOD("CRemotePlayer::GetColorAsARGB",        0x10015C10, &CRemotePlayer::GetColorAsARGB);
    RH_METHOD("CRemotePlayer::PutInVehicle",          0x10015C30, &CRemotePlayer::PutInVehicle);
    RH_METHOD("CRemotePlayer::RemoveFromVehicle",     0x10015CC0, &CRemotePlayer::RemoveFromVehicle);
    RH_METHOD("CRemotePlayer::CheckCarJack",          0x10015CF0, &CRemotePlayer::CheckCarJack);
    RH_METHOD("CRemotePlayer::GetUnk1D1",             0x10015DB0, &CRemotePlayer::GetUnk1D1);
    RH_METHOD("CRemotePlayer::ResetAfterException",   0x10016E70, &CRemotePlayer::ResetAfterException);
    RH_METHOD("CRemotePlayer::HandleDeath",           0x10016EB0, &CRemotePlayer::HandleDeath);
    RH_METHOD("CRemotePlayer::AddChatMessage",        0x10016F60, &CRemotePlayer::AddChatMessage);
    RH_METHOD("CPlayerPool::GetPlayerName",           0x10016F00, &CPlayerPool::GetPlayerName);
    RH_METHOD("CRemotePlayer::ResetAllSyncAttributes",0x10015A50, &CRemotePlayer::ResetAllSyncAttributes);
    RH_METHOD("CRemotePlayer::Spawn",                 0x10016A90, &CRemotePlayer::Spawn);
    RH_METHOD("CRemotePlayer::StoreOnFootFullSyncData",   0x10016BB0, &CRemotePlayer::StoreOnFootFullSyncData);
    RH_METHOD("CRemotePlayer::StoreInCarFullSyncData",    0x10016C90, &CRemotePlayer::StoreInCarFullSyncData);
    RH_METHOD("CRemotePlayer::StorePassengerFullSyncData",0x10016D80, &CRemotePlayer::StorePassengerFullSyncData);
    RH_METHOD("CRemotePlayer::StoreAimFullSyncData",      0x10015230, &CRemotePlayer::StoreAimFullSyncData);
    RH_METHOD("CRemotePlayer::StoreUnoccupiedSyncData",   0x10015380, &CRemotePlayer::StoreUnoccupiedSyncData);
    RH_METHOD("CRemotePlayer::StoreTrailerFullSyncData",  0x10015740, &CRemotePlayer::StoreTrailerFullSyncData);
    RH_METHOD("CRemotePlayer::StoreBulletSyncData",       0x10015DF0, &CRemotePlayer::StoreBulletSyncData);
    RH_METHOD("CRemotePlayer::ProcessHeadTracking",       0x10013FD0, &CRemotePlayer::ProcessHeadTracking);
    RH_METHOD("CRemotePlayer::EnterVehicleFromSync",      0x10014410, &CRemotePlayer::EnterVehicleFromSync);
    RH_METHOD("CRemotePlayer::ProcessSpecialActions",     0x10014530, &CRemotePlayer::ProcessSpecialActions);
    RH_METHOD("CRemotePlayer::UpdateOnFootPositionAndSpeed", 0x10014780, &CRemotePlayer::UpdateOnFootPositionAndSpeed);
    RH_METHOD("CRemotePlayer::UpdateOnFootRotation",      0x10014B10, &CRemotePlayer::UpdateOnFootRotation);
    RH_METHOD("CRemotePlayer::UpdateOnFootTarget",        0x10014BE0, &CRemotePlayer::UpdateOnFootTarget);
    RH_METHOD("CRemotePlayer::UpdateInCarPositionAndSpeed", 0x10014C50, &CRemotePlayer::UpdateInCarPositionAndSpeed);
    RH_METHOD("CRemotePlayer::UpdateInCarRotation",       0x10014F50, &CRemotePlayer::UpdateInCarRotation);
    RH_METHOD("CRemotePlayer::UpdateInCarTarget",         0x100150C0, &CRemotePlayer::UpdateInCarTarget);
    RH_METHOD("CRemotePlayer::UpdateTrainDriving",        0x10015130, &CRemotePlayer::UpdateTrainDriving);
    RH_METHOD("CRemotePlayer::Process",                   0x10016110, &CRemotePlayer::Process);
}
