// CNetGame: receiving sync data of other players (packets 200, 203, 206-211).
#include "CNetGame.h"
#include "../core/Hook.h"
#include "../raknet/BitStream.h"

using namespace raknet;

namespace {
// The original checks id < 0x3ED (1005) although the array has 1004 elements, so id 1004 reads the
// first element of m_bNotEmpty. We do the same with raw pointer arithmetic.
CRemotePlayer* RemoteById(CPlayerPool* pool, uint16_t id) {
    if (id >= 0x3ED) return nullptr;
    CPlayerInfo* info = reinterpret_cast<CPlayerInfo**>(pool->m_pObject)[id];
    return info ? info->m_pPlayer : nullptr;
}
} // namespace

void CNetGame::InjectSyncHooks() {
    RH_METHOD("CNetGame::Packet_PlayerSync",     0x1000A3E0, &CNetGame::Packet_PlayerSync);
    RH_METHOD("CNetGame::Packet_VehicleSync",    0x1000A6B0, &CNetGame::Packet_VehicleSync);
    RH_METHOD("CNetGame::Packet_PassengerSync",  0x100099C0, &CNetGame::Packet_PassengerSync);
    RH_METHOD("CNetGame::Packet_BulletSync",     0x100097D0, &CNetGame::Packet_BulletSync);
    RH_METHOD("CNetGame::Packet_AimSync",        0x100098D0, &CNetGame::Packet_AimSync);
    RH_METHOD("CNetGame::Packet_TrailerSync",    0x10009AB0, &CNetGame::Packet_TrailerSync);
    RH_METHOD("CNetGame::Packet_UnoccupiedSync", 0x100096D0, &CNetGame::Packet_UnoccupiedSync);
    RH_METHOD("CNetGame::Packet_MarkersSync",    0x10009BA0, &CNetGame::Packet_MarkersSync);
}

// 0x1000A3E0: ID_PLAYER_SYNC: compressed format (flag bits, quaternion, health packed into nibbles).
void CNetGame::Packet_PlayerSync(Packet* pkt) {
    BitStream bs(pkt->data, pkt->length, false);
    uint8_t packetId = 0;
    uint8_t hasSurf = 0, hasAnim = 0, flag = 0;
    if (m_nGameState != GAMESTATE_CONNECTED) return;

    ONFOOT_SYNC_DATA d{};
    uint32_t timestamp = 0;
    if (pkt->data[0] == ID_TIMESTAMP) {
        bs.ReadBits(&packetId, 8);
        bs.ReadBits(&timestamp, 32);
    }
    bs.ReadBits(&packetId, 8);
    uint16_t playerId;
    bs.ReadBits(&playerId, 16);

    bs.ReadBit(&flag);
    if (flag) bs.ReadBits(&d.lrAnalog, 16);
    bs.ReadBit(&flag);
    if (flag) bs.ReadBits(&d.udAnalog, 16);
    bs.ReadBits(&d.wKeys, 16);
    bs.Read(reinterpret_cast<char*>(&d.vecPos), sizeof(VECTOR));
    bs.ReadNormQuat(&d.quat.W, &d.quat.X, &d.quat.Y, &d.quat.Z);

    uint8_t healthArmour;
    bs.ReadBits(&healthArmour, 8);
    d.byteArmour = UnpackHealthNibble(healthArmour & 0x0F);
    d.byteHealth = UnpackHealthNibble(healthArmour >> 4);

    uint8_t weapon = 0;
    bs.ReadBits(&weapon, 8);
    d.byteWeapon = static_cast<uint8_t>((d.byteWeapon & 0xC0) | (weapon & 0x3F));
    bs.ReadBits(&d.byteSpecialAction, 8);
    bs.ReadVector(&d.vecMoveSpeed.X, &d.vecMoveSpeed.Y, &d.vecMoveSpeed.Z);

    bs.ReadBit(&hasSurf);
    if (hasSurf) {
        bs.ReadBits(&d.wSurfID, 16);
        bs.Read(reinterpret_cast<char*>(&d.vecSurfOffsets), sizeof(VECTOR));
    } else {
        d.wSurfID = 0xFFFF;
    }
    bs.ReadBit(&hasAnim);
    if (hasAnim) bs.ReadBits(&d.dwAnimation, 32);
    else d.dwAnimation = 0;

    if (CRemotePlayer* rp = RemoteById(GetPlayerPool(), playerId))
        rp->StoreOnFootFullSyncData(&d, timestamp);
}

// 0x1000A6B0 — ID_VEHICLE_SYNC.
void CNetGame::Packet_VehicleSync(Packet* pkt) {
    BitStream bs(pkt->data, pkt->length, false);
    uint8_t packetId = 0;
    if (m_nGameState != GAMESTATE_CONNECTED) return;

    INCAR_SYNC_DATA d{};
    uint32_t timestamp = 0;
    if (pkt->data[0] == ID_TIMESTAMP) {
        bs.ReadBits(&packetId, 8);
        bs.ReadBits(&timestamp, 32);
    }
    bs.ReadBits(&packetId, 8);
    uint16_t playerId;
    bs.ReadBits(&playerId, 16);
    bs.ReadBits(&d.VehicleID, 16);
    bs.ReadBits(&d.lrAnalog, 16);
    bs.ReadBits(&d.udAnalog, 16);
    bs.ReadBits(&d.wKeys, 16);
    bs.ReadNormQuat(&d.quat.W, &d.quat.X, &d.quat.Y, &d.quat.Z);
    bs.Read(reinterpret_cast<char*>(&d.vecPos), sizeof(VECTOR));
    bs.ReadVector(&d.vecMoveSpeed.X, &d.vecMoveSpeed.Y, &d.vecMoveSpeed.Z);

    uint16_t carHealth;
    bs.ReadBits(&carHealth, 16);
    d.fCarHealth = static_cast<float>(static_cast<uint32_t>(carHealth));

    uint8_t healthArmour;
    bs.ReadBits(&healthArmour, 8);
    d.bytePlayerArmour = UnpackHealthNibble(healthArmour & 0x0F);
    d.bytePlayerHealth = UnpackHealthNibble(healthArmour >> 4);

    uint8_t weapon = 0;
    bs.ReadBits(&weapon, 8);
    d.byteWeapon = static_cast<uint8_t>((d.byteWeapon & 0xC0) | (weapon & 0x3F));

    uint8_t flag = 0;
    bs.ReadBit(&flag);
    if (flag) d.byteSirenOn = 1;
    bs.ReadBit(&flag);
    if (flag) d.byteLandingGearState = 1;
    bs.ReadBit(&flag);
    if (flag) bs.ReadBits(&d.dwHydraThrustAngle, 32);
    bs.ReadBit(&flag);
    if (flag) bs.ReadBits(&d.TrailerID, 16);

    if (CRemotePlayer* rp = RemoteById(GetPlayerPool(), playerId))
        rp->StoreInCarFullSyncData(&d, timestamp);
}

// Packets 203/209/210/211 carry the structure as is: [id][playerId 16][data].
namespace {
template <typename T, typename Store>
void ReceiveRaw(CNetGame* ng, Packet* pkt, Store store) {
    BitStream bs(pkt->data, pkt->length, false);
    uint8_t packetId = 0;
    if (ng->m_nGameState != GAMESTATE_CONNECTED) return;
    T d{};
    uint16_t playerId;
    bs.ReadBits(&packetId, 8);
    bs.ReadBits(&playerId, 16);
    bs.Read(reinterpret_cast<char*>(&d), sizeof(T));
    if (CRemotePlayer* rp = RemoteById(ng->GetPlayerPool(), playerId))
        (rp->*store)(&d);
}
} // namespace

// 0x100096D0
void CNetGame::Packet_UnoccupiedSync(Packet* pkt) {
    ReceiveRaw<UNOCCUPIED_SYNC_DATA>(this, pkt, &CRemotePlayer::StoreUnoccupiedSyncData);
}
// 0x100098D0
void CNetGame::Packet_AimSync(Packet* pkt) {
    ReceiveRaw<AIM_SYNC_DATA>(this, pkt, &CRemotePlayer::StoreAimFullSyncData);
}
// 0x100099C0
void CNetGame::Packet_PassengerSync(Packet* pkt) {
    ReceiveRaw<PASSENGER_SYNC_DATA>(this, pkt, &CRemotePlayer::StorePassengerFullSyncData);
}
// 0x10009AB0
void CNetGame::Packet_TrailerSync(Packet* pkt) {
    ReceiveRaw<TRAILER_SYNC_DATA>(this, pkt, &CRemotePlayer::StoreTrailerFullSyncData);
}

// 0x100097D0: ID_BULLET_SYNC: unlike the others, checks m_bNotEmpty and id < 1004.
void CNetGame::Packet_BulletSync(Packet* pkt) {
    BitStream bs(pkt->data, pkt->length, false);
    if (m_nGameState != GAMESTATE_CONNECTED) return;
    uint8_t packetId = 0;
    uint16_t playerId = 0;
    BULLET_SYNC_DATA d;
    bs.ReadBits(&packetId, 8);
    bs.ReadBits(&playerId, 16);
    bs.Read(reinterpret_cast<char*>(&d), sizeof(d));
    CPlayerPool* pool = GetPlayerPool();
    if (playerId < MAX_PLAYERS && pool->m_bNotEmpty[playerId]) {
        CPlayerInfo* info = pool->m_pObject[playerId];
        if (info && info->m_pPlayer) info->m_pPlayer->StoreBulletSyncData(&d);
    }
}

// 0x10009BA0: ID_MARKERS_SYNC: markers of players who aren't streamed in.
// A quirk of the original: when the bits run out, the flag keeps its value from the previous iteration
// (on the first one that is the packet ID byte, i.e. "true"). ReadBit leaves the flag alone on failure.
void CNetGame::Packet_MarkersSync(Packet* pkt) {
    BitStream bs(pkt->data, pkt->length, false);
    if (m_nGameState != GAMESTATE_CONNECTED) return;

    uint8_t active = 0;
    uint32_t count = 0;
    CPlayerPool* pool = GetPlayerPool();
    bs.ReadBits(&active, 8);         // the packet ID byte becomes the flag's initial value
    bs.ReadBits(&count, 32);
    for (uint32_t i = 0; i != count; ++i) {
        uint16_t playerId;
        int16_t x = 0, y = 0, z = 0;
        bs.ReadBits(&playerId, 16);
        bs.ReadBit(&active);
        if (active) {
            bs.ReadBits(&x, 16);
            bs.ReadBits(&y, 16);
            bs.ReadBits(&z, 16);
        }
        if (playerId < MAX_PLAYERS && pool->m_bNotEmpty[playerId]) {
            CPlayerInfo* info = pool->m_pObject[playerId];
            CRemotePlayer* rp = info ? info->m_pPlayer : nullptr;
            // rp can be nullptr; the original calls the method anyway. We go through Thiscall, because calling
            // a C++ method on a null pointer is UB.
            if (active) samp::Thiscall<void>(0x10014160, rp, static_cast<short>(x), static_cast<short>(y), static_cast<short>(z));
            else        samp::Thiscall<void>(0x10014120, rp, 0);
        }
    }
}
