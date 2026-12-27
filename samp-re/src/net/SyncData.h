// SA-MP 0.3.7 sync structures. This is the protocol: the layout has to match the server and the original
// client byte for byte. All offsets are confirmed by the Send*/Packet_* code [v].
#pragma once
#include "../core/Base.h"
#include "../game/GameTypes.h"

#pragma pack(push, 1)

// ID_PLAYER_SYNC (207). Sent by CLocalPlayer::SendOnFootFullSyncData, received by CNetGame::Packet_PlayerSync.
struct ONFOOT_SYNC_DATA {
    uint16_t lrAnalog;            // +0x00
    uint16_t udAnalog;            // +0x02
    uint16_t wKeys;               // +0x04
    VECTOR   vecPos;              // +0x06
    QUATERNION quat;              // +0x12 (w, x, y, z)
    uint8_t  byteHealth;          // +0x22
    uint8_t  byteArmour;          // +0x23
    uint8_t  byteWeapon;          // +0x24 bits 0-5 weapon, 6-7 special key
    uint8_t  byteSpecialAction;   // +0x25
    VECTOR   vecMoveSpeed;        // +0x26
    VECTOR   vecSurfOffsets;      // +0x32
    uint16_t wSurfID;             // +0x3E
    uint32_t dwAnimation;         // +0x40 animId | flags << 16
};
VALIDATE_SIZE(ONFOOT_SYNC_DATA, 0x44);
VALIDATE_OFFSET(ONFOOT_SYNC_DATA, quat, 0x12);
VALIDATE_OFFSET(ONFOOT_SYNC_DATA, vecMoveSpeed, 0x26);
VALIDATE_OFFSET(ONFOOT_SYNC_DATA, wSurfID, 0x3E);

// ID_VEHICLE_SYNC (200).
struct INCAR_SYNC_DATA {
    uint16_t VehicleID;           // +0x00
    uint16_t lrAnalog;            // +0x02
    uint16_t udAnalog;            // +0x04
    uint16_t wKeys;               // +0x06
    QUATERNION quat;              // +0x08
    VECTOR   vecPos;              // +0x18
    VECTOR   vecMoveSpeed;        // +0x24
    float    fCarHealth;          // +0x30
    uint8_t  bytePlayerHealth;    // +0x34
    uint8_t  bytePlayerArmour;    // +0x35
    uint8_t  byteWeapon;          // +0x36 bits 0-5 weapon, 6-7 special key
    uint8_t  byteSirenOn;         // +0x37
    uint8_t  byteLandingGearState;// +0x38
    uint16_t TrailerID;           // +0x39
    union {                       // +0x3B
        float    fTrainSpeed;     //   train/tram, bike lean
        uint32_t dwHydraThrustAngle; // Hydra (model 520)
    };
};
VALIDATE_SIZE(INCAR_SYNC_DATA, 0x3F);
VALIDATE_OFFSET(INCAR_SYNC_DATA, fCarHealth, 0x30);
VALIDATE_OFFSET(INCAR_SYNC_DATA, TrailerID, 0x39);

// ID_PASSENGER_SYNC (211).
struct PASSENGER_SYNC_DATA {
    uint16_t VehicleID;           // +0x00
    uint8_t  byteSeatFlags;       // +0x02 bits 0-5 seat, 6 drive-by, 7 handcuffed
    uint8_t  byteWeapon;          // +0x03 bits 0-5 weapon, 6-7 special key
    uint8_t  bytePlayerHealth;    // +0x04
    uint8_t  bytePlayerArmour;    // +0x05
    uint16_t lrAnalog;            // +0x06
    uint16_t udAnalog;            // +0x08
    uint16_t wKeys;               // +0x0A
    VECTOR   vecPos;              // +0x0C
};
VALIDATE_SIZE(PASSENGER_SYNC_DATA, 0x18);

// ID_AIM_SYNC (203).
struct AIM_SYNC_DATA {
    uint8_t  byteCamMode;         // +0x00
    VECTOR   vecAimf1;            // +0x01 camera direction
    VECTOR   vecAimPos;           // +0x0D source
    float    fAimZ;               // +0x19
    uint8_t  byteCamZoomWeaponState; // +0x1D bits 0-5 zoom*63, 6-7 weapon state (0..3)
    uint8_t  byteAspectRatio;     // +0x1E (aspect-1)*255
};
VALIDATE_SIZE(AIM_SYNC_DATA, 0x1F);

// ID_TRAILER_SYNC (210).
struct TRAILER_SYNC_DATA {
    uint16_t TrailerID;           // +0x00
    VECTOR   vecPos;              // +0x02
    QUATERNION quat;              // +0x0E
    VECTOR   vecMoveSpeed;        // +0x1E
    VECTOR   vecTurnSpeed;        // +0x2A
};
VALIDATE_SIZE(TRAILER_SYNC_DATA, 0x36);

// ID_UNOCCUPIED_SYNC (209).
struct UNOCCUPIED_SYNC_DATA {
    uint16_t VehicleID;           // +0x00
    uint8_t  byteSeatID;          // +0x02
    VECTOR   vecRoll;             // +0x03 matrix.right
    VECTOR   vecDirection;        // +0x0F matrix.up
    VECTOR   vecPos;              // +0x1B
    VECTOR   vecMoveSpeed;        // +0x27
    VECTOR   vecTurnSpeed;        // +0x33
    float    fCarHealth;          // +0x3F
};
VALIDATE_SIZE(UNOCCUPIED_SYNC_DATA, 0x43);

// ID_BULLET_SYNC (206).
enum eBulletHitType : uint8_t { BULLET_HIT_NONE, BULLET_HIT_PLAYER, BULLET_HIT_VEHICLE, BULLET_HIT_OBJECT };
struct BULLET_SYNC_DATA {
    uint8_t  byteHitType;         // +0x00
    uint16_t wHitID;              // +0x01
    VECTOR   vecOrigin;           // +0x03
    VECTOR   vecHitPos;           // +0x0F
    VECTOR   vecOffsets;          // +0x1B
    uint8_t  byteWeaponID;        // +0x27
};
VALIDATE_SIZE(BULLET_SYNC_DATA, 0x28);

// RPC SetSpawnInfo (68) -> CLocalPlayer::SetSpawnInfo; used in CLocalPlayer::Spawn.
struct PLAYER_SPAWN_INFO {
    uint8_t  byteTeam;            // +0x00
    int      iSkin;               // +0x01 [v] SetModelIndex
    uint8_t  byteUnk5;            // +0x05
    VECTOR   vecPos;              // +0x06 [v]
    float    fRotation;           // +0x12 [v]
    int      iSpawnWeapons[3];    // +0x16 [v] -1 = none
    int      iSpawnWeaponsAmmo[3];// +0x22 [v]
};
VALIDATE_SIZE(PLAYER_SPAWN_INFO, 0x2E);

#pragma pack(pop)

// Health/armour packed into a nibble (Packet_PlayerSync/VehicleSync): 15 -> 100, otherwise n*7.
inline uint8_t UnpackHealthNibble(uint8_t n) {
    return n == 0xF ? 100 : (n == 0 ? 0 : static_cast<uint8_t>(n * 7));
}
