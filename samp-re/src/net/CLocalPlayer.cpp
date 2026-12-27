// CLocalPlayer: sending sync data.
#include "CLocalPlayer.h"
#include "CNetGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../raknet/BitStream.h"
#include "../game/CGame.h"
#include <cstring>

using namespace raknet;

namespace {
NetGamePools* Pools() { return samp::pNetGame()->m_pPools; }
RakClientInterface* Rak() { return samp::pNetGame()->m_pRakClient; }

inline uint8_t ToByte(double v) { return static_cast<uint8_t>(static_cast<int>(v)); } // _ftol + low byte

// If the quaternion barely changed, keep the old one (removes jitter), same as in the original.
void KeepQuatIfUnchanged(QUATERNION& q, const QUATERNION& last) {
    using game::orig::FloatDifference;
    if (FloatDifference(q.W, last.W) < kQuatEpsilon &&
        FloatDifference(q.X, last.X) < kQuatEpsilon &&
        FloatDifference(q.Y, last.Y) < kQuatEpsilon &&
        FloatDifference(q.Z, last.Z) < kQuatEpsilon)
        q = last;
}

template <typename T>
void SendPacket(uint8_t id, const T& data, PacketPriority prio, PacketReliability rel, char channel) {
    BitStream bs;
    bs.Write(id);
    bs.Write(reinterpret_cast<const char*>(&data), sizeof(T));
    Rak()->Send(&bs, prio, rel, channel);
}
} // namespace

void InjectLocalPlayerProcessHooks(); // CLocalPlayerProcess.cpp
void InjectLocalPlayerSpawnHooks();   // CLocalPlayerSpawn.cpp

void CLocalPlayer::InjectHooks() {
    InjectLocalPlayerProcessHooks();
    InjectLocalPlayerSpawnHooks();
    RH_METHOD("CLocalPlayer::SendOnFootFullSyncData",    0x10004D40, &CLocalPlayer::SendOnFootFullSyncData);
    RH_METHOD("CLocalPlayer::SendInCarFullSyncData",     0x10006E40, &CLocalPlayer::SendInCarFullSyncData);
    RH_METHOD("CLocalPlayer::SendPassengerFullSyncData", 0x100053B0, &CLocalPlayer::SendPassengerFullSyncData);
    RH_METHOD("CLocalPlayer::SendAimSyncData",           0x10005040, &CLocalPlayer::SendAimSyncData);
    RH_METHOD("CLocalPlayer::SendTrailerData",           0x100051F0, &CLocalPlayer::SendTrailerData);
    RH_METHOD("CLocalPlayer::SendUnoccupiedData",        0x10004B60, &CLocalPlayer::SendUnoccupiedData);
    RH_METHOD("CLocalPlayer::SendBulletData",            0x10006990, &CLocalPlayer::SendBulletData);
    RH_METHOD("CLocalPlayer::SendStatsUpdate",           0x10005B10, &CLocalPlayer::SendStatsUpdate);
    RH_METHOD("CLocalPlayer::SendWeaponsUpdate",         0x10006090, &CLocalPlayer::SendWeaponsUpdate);
    RH_METHOD("CLocalPlayer::ShouldSendSync",            0x10003920, &CLocalPlayer::ShouldSendSync);
    RH_METHOD("CLocalPlayer::GetSpecialAction",          0x10003340, &CLocalPlayer::GetSpecialAction);
}

// 0x10003920: throttling: at most once every 500 ms if the data hasn't changed.
int CLocalPlayer::ShouldSendSync(const void* last, const void* cur, int size) {
    if (GetTickCount() - m_lastSendTick < 501 && std::memcmp(last, cur, size) == 0)
        return 0;
    m_lastSendTick = GetTickCount();
    return 1;
}

// 0x10003340: SPECIAL_ACTION_* code for ONFOOT_SYNC_DATA.
uint8_t CLocalPlayer::GetSpecialAction() {
    CPlayerPed* ped = m_pPed;
    if (ped->IsUsingJetpack()) return 2;
    if (ped->IsDancing()) {
        switch (ped->m_nDanceStyle) {
        case 0: return 5;
        case 1: return 6;
        case 2: return 7;
        case 3: return 8;
        }
    }
    if (ped->HasHandsUp())        return 10;
    if (ped->IsUsingCellphone())  return 11;
    if (ped->IsPissing())         return 68;
    if (ped->IsDucking())         return 1;
    if (ped->IsEnteringVehicle()) return 3;
    if (ped->IsExitingVehicle())  return 4;
    if (ped->GetStuffType()) {
        if (ped->GetStuffType() == 1) return 20; // beer
        if (ped->GetStuffType() == 2) return 22; // cigarette
        if (ped->GetStuffType() == 3) return 23; // wine
        if (ped->GetStuffType() == 4) return 21; // sprunk
    }
    if (ped->IsCuffed()) return 24;
    return ped->IsCarrying() ? 25 : 0;
}

// 0x10004D40 — ID_PLAYER_SYNC (207).
void CLocalPlayer::SendOnFootFullSyncData() {
    BitStream bs;
    ONFOOT_SYNC_DATA d{};
    uint16_t lr, ud;
    const uint16_t keys = m_pPed->GetKeys(&lr, &ud);
    const uint8_t specialKey = m_pPed->GetSpecialKey();
    MATRIX4X4 mat;
    m_pPed->GetMatrix(&mat);
    VECTOR speed;
    m_pPed->GetMoveSpeedVector(&speed);

    d.lrAnalog = lr;
    d.udAnalog = ud;
    d.byteWeapon = static_cast<uint8_t>((d.byteWeapon & 0x3F) | (specialKey << 6));
    d.vecPos = mat.pos;
    d.wKeys = keys;
    game::orig::MatrixToQuaternion(&mat, &d.quat);
    game::orig::NormalizeQuaternion(&d.quat);
    KeepQuatIfUnchanged(d.quat, m_onfootData.quat);

    d.byteHealth = ToByte(m_pPed->GetHealth());
    d.byteArmour = ToByte(m_pPed->GetArmour());
    d.byteWeapon = static_cast<uint8_t>((d.byteWeapon & 0xC0) | (m_pPed->GetCurrentWeapon() & 0x3F));
    d.byteSpecialAction = GetSpecialAction();
    d.vecMoveSpeed = speed;
    if (m_nSurfingMode) {
        d.vecSurfOffsets = m_vecSurfOffset;
        d.wSurfID = m_surfVehicleId;
    } else {
        d.vecSurfOffsets = {0, 0, 0};
        d.wSurfID = 0;
    }
    d.dwAnimation = m_dwAnimation;
    m_bUnk104 = 1;

    if (ShouldSendSync(&m_onfootData, &d, sizeof(d))) {
        const uint8_t id = ID_PLAYER_SYNC;
        bs.Write(id);
        bs.Write(reinterpret_cast<const char*>(&d), sizeof(d));
        Rak()->Send(&bs, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        m_onfootData = d;
    }
}

// 0x10006E40: ID_VEHICLE_SYNC (200), plus trailer and aim.
void CLocalPlayer::SendInCarFullSyncData() {
    BitStream bs;
    CVehiclePool* vp = Pools()->m_pVehicle;
    uint16_t lr, ud;
    const uint16_t keys = m_pPed->GetKeys(&lr, &ud);   // same as in the original, before m_pPed is checked
    const uint8_t specialKey = m_pPed->GetSpecialKey();
    INCAR_SYNC_DATA d{};
    if (!m_pPed) return;

    d.VehicleID = vp->FindIDFromGtaPtr(m_pPed->GetGtaVehicle());
    if (d.VehicleID == 0xFFFF) return;
    d.lrAnalog = lr;
    d.udAnalog = ud;
    d.wKeys = keys;
    d.byteWeapon = static_cast<uint8_t>((d.byteWeapon & 0x3F) | (specialKey << 6));
    if (d.VehicleID >= MAX_VEHICLES || !vp->m_bNotEmpty[d.VehicleID]) return;
    CVehicle* veh = vp->m_pObject[d.VehicleID];
    if (!veh) return;

    MATRIX4X4 mat;
    veh->GetMatrix(&mat);
    VECTOR speed;
    veh->GetMoveSpeedVector(&speed);
    game::orig::MatrixToQuaternion(&mat, &d.quat);
    game::orig::NormalizeQuaternion(&d.quat);
    KeepQuatIfUnchanged(d.quat, m_incarData.quat);
    d.vecPos = mat.pos;
    d.vecMoveSpeed = speed;
    d.fCarHealth = veh->GetHealth();
    d.bytePlayerHealth = ToByte(m_pPed->GetHealth());
    d.bytePlayerArmour = ToByte(m_pPed->GetArmour());
    d.byteWeapon = static_cast<uint8_t>((d.byteWeapon & 0xC0) | (m_pPed->GetCurrentWeapon() & 0x3F));
    d.TrailerID = 0;

    CVehicle* trailer = veh->GetTrailer();
    if (trailer && trailer->m_pVehicle && trailer->GetTractor() == veh) {
        veh->SetTrailer(trailer);
        d.TrailerID = vp->FindIDFromGtaPtr(trailer->m_pVehicle);
    } else {
        veh->SetTrailer(nullptr);
    }

    if (veh->GetModelIndex() == 520) {                              // Hydra
        d.dwHydraThrustAngle = veh->GetHydraThrusterAngle();
    } else if (veh->GetModelIndex() == 538 || veh->GetModelIndex() == 537 || veh->GetModelIndex() == 449) {
        d.fTrainSpeed = veh->GetTrainSpeed();                       // trains, tram
    } else if (veh->GetVehicleSubtype() == 2 || veh->GetVehicleSubtype() == 6) {
        d.fTrainSpeed = veh->GetBikeLean();
    } else {
        d.dwHydraThrustAngle = 0;
    }
    d.byteSirenOn = veh->IsSirenOn() != 0;
    d.byteLandingGearState = veh->GetLandingGearState() != 0;

    if (ShouldSendSync(&m_incarData, &d, sizeof(d))) {
        const uint8_t id = ID_VEHICLE_SYNC;
        bs.Write(id);
        bs.Write(reinterpret_cast<const char*>(&d), sizeof(d));
        Rak()->Send(&bs, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        m_incarData = d;
    }

    if (d.TrailerID != 0 && d.TrailerID < MAX_VEHICLES)
        SendTrailerData(d.TrailerID);

    if (veh->Unk_100B6C10() || GetTickCount() - m_lastAimSync > 1000) {
        m_lastAimSync = GetTickCount();
        SendAimSyncData();
    }
}

// 0x100053B0 — ID_PASSENGER_SYNC (211).
void CLocalPlayer::SendPassengerFullSyncData() {
    BitStream bs;
    CVehiclePool* vp = Pools()->m_pVehicle;
    uint16_t lr, ud;
    const uint16_t keys = m_pPed->GetKeys(&lr, &ud);
    const uint8_t specialKey = m_pPed->GetSpecialKey();
    PASSENGER_SYNC_DATA d{};

    d.VehicleID = vp->FindIDFromGtaPtr(m_pPed->GetGtaVehicle());
    if (d.VehicleID == 0xFFFF) return;
    d.byteWeapon = static_cast<uint8_t>((d.byteWeapon & 0x3F) | (specialKey << 6));
    d.lrAnalog = lr;
    d.udAnalog = ud;
    d.wKeys = keys;
    d.bytePlayerHealth = ToByte(m_pPed->GetHealth());
    d.bytePlayerArmour = ToByte(m_pPed->GetArmour());

    uint8_t seat = static_cast<uint8_t>((d.byteSeatFlags & 0xC0) | (m_pPed->GetVehicleSeatID() & 0x3F));
    seat = m_pPed->IsCuffed() ? (seat | 0x80) : (seat & 0x7F);
    seat = static_cast<uint8_t>((seat & ~0x40) | ((static_cast<uint8_t>(m_bPassengerDriveBy) << 6) & 0x40));
    d.byteSeatFlags = seat;
    d.byteWeapon = static_cast<uint8_t>((d.byteWeapon & 0xC0) | (m_pPed->GetCurrentWeapon() & 0x3F));

    MATRIX4X4 mat;
    m_pPed->GetMatrix(&mat);
    d.vecPos = mat.pos;

    if (ShouldSendSync(&m_passengerData, &d, sizeof(d))) {
        const uint8_t id = ID_PASSENGER_SYNC;
        bs.Write(id);
        bs.Write(reinterpret_cast<const char*>(&d), sizeof(d));
        Rak()->Send(&bs, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        m_passengerData = d;
    }

    const uint32_t aimInterval = m_bPassengerDriveBy ? 100 : 1000;
    if (GetTickCount() - m_lastAimSync > aimInterval) {
        m_lastAimSync = GetTickCount();
        SendAimSyncData();
    }
}

// 0x10005040 — ID_AIM_SYNC (203).
void CLocalPlayer::SendAimSyncData() {
    BitStream bs;
    const float* aim = m_pPed->GetCameraAim();
    AIM_SYNC_DATA d{};
    d.byteCamMode = m_pPed->m_bytePlayerNumber == 0
        ? game::orig::GetLocalCameraMode()
        : game::orig::GetPlayerCameraMode(m_pPed->m_bytePlayerNumber);
    std::memcpy(&d.vecAimf1, aim, sizeof(VECTOR));
    std::memcpy(&d.vecAimPos, aim + 3, sizeof(VECTOR));
    d.fAimZ = m_pPed->GetAimZ();

    // The original stores zoom as a float before multiplying, while aspect stays in ST0 (double).
    const float zoom = static_cast<float>(game::orig::GetCameraZoomNormalized());
    d.byteAspectRatio = ToByte(game::orig::GetAspectRatioMinusOne() * 255.0);
    const uint8_t zoomBits = ToByte(static_cast<double>(zoom) * 63.0);
    d.byteCamZoomWeaponState = static_cast<uint8_t>((d.byteCamZoomWeaponState & 0xC0) | (zoomBits & 0x3F));

    CWeaponSlot* ws = m_pPed->GetCurrentWeaponSlot();
    uint8_t state;
    if (ws->state == 2) {
        state = 3;                                            // reloading
    } else {
        const uint32_t clip = static_cast<uint32_t>(ws->ammoInClip);
        state = static_cast<uint8_t>(clip > 1 ? 2 : clip);    // 0 empty, 1 last bullet, 2 has ammo
    }
    d.byteCamZoomWeaponState = static_cast<uint8_t>((d.byteCamZoomWeaponState & 0x3F) | (state << 6));

    if (ShouldSendSync(&m_aimData, &d, sizeof(d))) {
        const uint8_t id = ID_AIM_SYNC;
        bs.Write(id);
        bs.Write(reinterpret_cast<const char*>(&d), sizeof(d));
        Rak()->Send(&bs, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        m_aimData = d;
    }
}

// 0x100051F0 — ID_TRAILER_SYNC (210).
void CLocalPlayer::SendTrailerData(uint16_t trailerId) {
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (trailerId >= MAX_VEHICLES || !vp->m_bNotEmpty[trailerId]) return;
    CVehicle* veh = vp->m_pObject[trailerId];
    if (!veh) return;

    TRAILER_SYNC_DATA d{};
    MATRIX4X4 mat;
    veh->GetMatrix(&mat);
    game::orig::MatrixToQuaternion(&mat, &d.quat);
    game::orig::NormalizeQuaternion(&d.quat);
    d.vecPos = mat.pos;
    d.TrailerID = trailerId;
    veh->GetMoveSpeedVector(&d.vecMoveSpeed);
    veh->GetTurnSpeedVector(&d.vecTurnSpeed);

    if (ShouldSendSync(&m_trailerData, &d, sizeof(d))) {
        SendPacket(ID_TRAILER_SYNC, d, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        m_trailerData = d;
    }
}

// 0x10004B60: ID_UNOCCUPIED_SYNC (209). No throttling here: the caller decides how often to send it.
void CLocalPlayer::SendUnoccupiedData(uint16_t vehicleId, uint8_t seatId) {
    CPlayerPool* pp = Pools()->m_pPlayer;
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (vehicleId >= MAX_VEHICLES || !vp->m_bNotEmpty[vehicleId]) return;
    CVehicle* veh = vp->m_pObject[vehicleId];               // no null check, same as in the original

    BitStream bs;
    UNOCCUPIED_SYNC_DATA d{};
    MATRIX4X4 mat;
    veh->GetMatrix(&mat);
    veh->GetMoveSpeedVector(&d.vecMoveSpeed);
    veh->GetTurnSpeedVector(&d.vecTurnSpeed);
    d.vecRoll = mat.right;
    d.vecDirection = mat.up;
    d.vecPos = mat.pos;
    d.VehicleID = vehicleId;
    d.byteSeatID = seatId;
    d.fCarHealth = veh->GetHealth();

    const uint8_t id = ID_UNOCCUPIED_SYNC;
    bs.Write(id);
    bs.Write(reinterpret_cast<const char*>(&d), sizeof(d));
    Rak()->Send(&bs, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);

    vp->m_lastUndrivenBy[vehicleId] = pp->m_localPlayerId;
    veh->m_bUnk7F = 1;
}

// 0x10006990: ID_BULLET_SYNC (206). Works out what the bullet hit.
void CLocalPlayer::SendBulletData(BULLET_HIT_INFO* hit) {
    if (!m_pPed) return;
    BULLET_SYNC_DATA d{};
    uint8_t hitType = BULLET_HIT_NONE;
    uint16_t hitId = 0xFFFF;

    if (m_pPed->GetCurrentWeapon() == 34 && !hit->pHitEntity) return; // a sniper shot that hits nothing isn't synced

    if (uint8_t* ent = hit->pHitEntity) {
        CPlayerPool* pp = Pools()->m_pPlayer;
        CVehiclePool* vp = Pools()->m_pVehicle;
        CObjectPool* op = Pools()->m_pObject;
        if (pp && vp) {
            uint16_t id;
            if ((id = pp->FindRemotePlayerIDFromGtaPtr(ent)) != 0xFFFF) {
                hitType = BULLET_HIT_PLAYER; hitId = id;
            } else if ((id = vp->FindIDFromGtaPtr(ent)) != 0xFFFF) {
                hitType = BULLET_HIT_VEHICLE; hitId = id;
            } else if ((id = op->FindIDFromGtaPtr(ent)) != 0xFFFF) {
                hitType = BULLET_HIT_OBJECT; hitId = id;
            } else {
                // Hit in the world: the offset is converted to world coordinates.
                void* rwMatrix = *reinterpret_cast<void**>(ent + 0x14);
                if (rwMatrix) {
                    VECTOR out{0, 0, 0};
                    game::orig::ProjectPoint(&out, rwMatrix, &hit->vecOffsets);
                    hit->vecOffsets = out;
                } else {
                    const VECTOR* pos = reinterpret_cast<const VECTOR*>(ent + 4);
                    hit->vecOffsets.X = pos->X + hit->vecOffsets.X;
                    hit->vecOffsets.Y = pos->Y + hit->vecOffsets.Y;
                    hit->vecOffsets.Z = pos->Z + hit->vecOffsets.Z;
                }
            }
        }
    }

    d.vecOrigin = hit->vecOrigin;
    d.vecHitPos = hit->vecHitPos;
    d.vecOffsets = hit->vecOffsets;
    d.byteHitType = hitType;
    d.wHitID = hitId;
    d.byteWeaponID = m_pPed->GetCurrentWeapon();

    SendPacket(ID_BULLET_SYNC, d, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 0);
}

// 0x10005B10: ID_STATS_UPDATE (205): money and drunk level.
void CLocalPlayer::SendStatsUpdate() {
    BitStream bs;
    const int money = samp::pGame()->GetLocalMoney();
    const int drunk = m_pPed->GetDrunkLevel();
    const uint8_t id = ID_STATS_UPDATE;
    bs.Write(id);
    bs.Write(money);
    bs.Write(drunk);
    Rak()->Send(&bs, HIGH_PRIORITY, UNRELIABLE, 0);
}

// 0x10006090: ID_WEAPONS_UPDATE (204): the aim target and the weapon slots that changed.
void CLocalPlayer::SendWeaponsUpdate() {
    const uint8_t weapon = m_pPed->GetCurrentWeapon();
    bool changed = false;

    uint16_t targetPlayer = 0xFFFF, targetActor = 0xFFFF;
    if (m_pPed) {
        if (void* e = m_pPed->GetTargetedEntity(); e && Pools()->m_pPlayer)
            targetPlayer = Pools()->m_pPlayer->FindRemotePlayerIDFromGtaPtr(e);
    }
    if (m_pPed) {
        if (void* e = m_pPed->GetTargetedEntity(); e && Pools()->m_pActor)
            targetActor = Pools()->m_pActor->FindIDFromGtaPtr(e);
    }

    if (targetPlayer == m_lastTargetPlayer && targetActor == m_lastTargetActor) {
        if (weapon == m_lastWeapon) {
            if (GetTickCount() - m_lastWeaponsUpdate < 100) return;
        } else {
            m_lastWeapon = weapon;                 // weapon switch: the packet is built, but this alone doesn't send it
        }
    } else {
        m_lastTargetPlayer = targetPlayer;
        m_lastTargetActor = targetActor;
        changed = true;
    }
    if (weapon != m_lastWeapon) m_lastWeapon = weapon;

    BitStream bs;
    const uint8_t id = ID_WEAPONS_UPDATE;
    bs.Write(id);
    bs.Write(m_lastTargetPlayer);
    bs.Write(m_lastTargetActor);
    for (uint8_t slot = 0; slot < 13; ++slot) {
        const CWeaponSlot& w = m_pPed->m_pPed->weapons[slot];
        if (static_cast<int>(m_lastSlotWeapon[slot]) != w.type || m_lastSlotAmmo[slot] != w.totalAmmo) {
            m_lastSlotWeapon[slot] = static_cast<uint8_t>(w.type);
            m_lastSlotAmmo[slot] = w.totalAmmo;
            bs.Write(slot);
            bs.Write(m_lastSlotWeapon[slot]);
            bs.Write(static_cast<uint16_t>(m_lastSlotAmmo[slot]));
            changed = true;
        }
    }
    if (changed) {
        m_lastWeaponsUpdate = GetTickCount();
        Rak()->Send(&bs, HIGH_PRIORITY, UNRELIABLE, 0);
    }
}
