// Entity pools that CNetGame::m_pPools points to (0x24 bytes, calloc).
// Sizes and ctor/dtor/Process addresses come from CNetGame::InitPools, ~CNetGame and Reset*Pool.
#pragma once
#include "../core/Base.h"
#include "../core/Msvc71String.h"
#include "../game/GameTypes.h"
#include "SyncData.h"
#include "CLocalPlayer.h"

class CPlayerPed;

class CVehicle;
class CObject;

inline constexpr int MAX_PLAYERS = 1004; // [v] loops go up to 0x3EC

#pragma pack(push, 1)
class CRemotePlayer {
public:
    static constexpr size_t kSize = 0x1FD;
    CPlayerPed* m_pPed;       // +0x000 [v]
    CVehicle*   m_pVehicle;   // +0x004 [v] current vehicle (WorldVehicleRemove)
    uint16_t    m_nID;        // +0x008 [v] set in CPlayerPool::New
    uint16_t    m_VehicleID;  // +0x00A [v] vehicle from incar/passenger sync
    int         m_nUnk0C;     // +0x00C [v]
    int         m_nUnk10;     // +0x010 [v] = 1 in the ctor and CPlayerPool::Unk_10013790
    int         m_bJetpack;   // +0x014 [v]
    uint8_t     m_byteSpecialAction; // +0x018 [v]
    // The last received sync packets (one after another, zeroed in ResetAllSyncAttributes)
    INCAR_SYNC_DATA     m_incarData;     // +0x019 [v]
    TRAILER_SYNC_DATA   m_trailerData;   // +0x058 [v]
    AIM_SYNC_DATA       m_aimData;       // +0x08E [v]
    PASSENGER_SYNC_DATA m_passengerData; // +0x0AD [v]
    ONFOOT_SYNC_DATA    m_onfootData;    // +0x0C5 [v] wSurfID (+0x103): vehicle (<2000) or object (2000..3000)
    uint8_t m_byteTeam;       // +0x109 [v] team: WorldPlayerAdd writes team, ShutdownForRestart = 0xFF
    uint8_t m_byteUnk10A;     // +0x10A [v] != 0: the player is in the world (required by SetPlayerSkillLevel and others)
    uint8_t m_byteSeatID;     // +0x10B [v]
    int     m_bIsNPC;         // +0x10C [v] CPlayerPool::New(isNPC)
    int        m_bPassengerDriveBy;  // +0x110 [v]
    VECTOR     m_vecPosOnFootTarget; // +0x114 [v] UpdateOnFootTarget
    VECTOR     m_vecMoveSpeedOnFoot; // +0x120 [v]
    VECTOR     m_vecPosInCarTarget;  // +0x12C [v] UpdateInCarTarget
    VECTOR     m_vecMoveSpeedInCar;  // +0x138 [v]
    PAD(_pad144, 0x190 - 0x144);
    VECTOR     m_vecPosDiff;         // +0x190 [v] |target - current| on each axis
    QUATERNION m_quatInCarTarget;    // +0x19C [v]
    float      m_fArmour;            // +0x1AC [v]
    float      m_fHealth;            // +0x1B0 [v]
    PAD(_pad1b4, 0x1C0 - 0x1B4);
    uint32_t m_dwLastAnimation; // +0x1C0 [v] dwAnimation applied to the ped
    uint8_t  m_byteUnk1C4;    // +0x1C4 [v] type of the last packet: 0x10 onfoot, 0x11 incar, 0x12 passenger, 0 already applied
    uint32_t m_dwUnk1C5;      // +0x1C5 [v] GetTickCount of the last packet
    int      m_nLastTimestamp;// +0x1C9 [v] RakNet::GetTime / packet timestamp
    int      m_nUnk1CD;       // +0x1CD [v]
    int      m_nUnk1D1;       // +0x1D1 [v] Unk_10015DB0
    VECTOR   m_vecFollowOffset; // +0x1D5 [v] Unk_10013FD0, every 1 s
    uint32_t m_dwFollowTick;  // +0x1E1 [v]
    uint32_t m_dwFollowTask;  // +0x1E5 [v]
    int      m_bShowGlobalMarker; // +0x1E9 [v]
    int      m_nGlobalMarkerX, m_nGlobalMarkerY, m_nGlobalMarkerZ; // +0x1ED [v]
    int      m_hGlobalMarker; // +0x1F9 [v]

    // Implemented in src/net/pools/CRemotePlayer.cpp
    CRemotePlayer* Construct();                              // 0x10016040
    void   Destruct();                                       // 0x100160C0
    int    IsActive();                                       // 0x10001080 there is a ped and m_byteUnk10A != 0
    int    IsSurfing();                                      // 0x10014200
    void   ExitVehicleNow();                                 // 0x100144E0
    double GetDistanceFromCamera();                          // 0x10015BB0
    void   SetColor(uint32_t color);                         // 0x10015BE0
    uint32_t GetColorAsARGB();                               // 0x10015C10
    void   PutInVehicle(uint16_t vehId, int seat);           // 0x10015C30
    void   RemoveFromVehicle();                              // 0x10015CC0
    void   CheckCarJack(uint8_t newState, uint8_t oldState); // 0x10015CF0
    int    GetUnk1D1();                                      // 0x10015DB0
    void   ResetAfterException();                            // 0x10016E70
    void   HandleDeath();                                    // 0x10016EB0
    void   AddChatMessage(const char* text);                 // 0x10016F60
    void   HideGlobalMarker(int show);                       // 0x10014120 (the original also calls it with this == nullptr)
    void   ShowGlobalMarker(short x, short y, short z);      // 0x10014160
    void   UpdateSurfing();                                  // 0x10014260 put the ped on a vehicle/object at an offset

    // Per-frame processing and receiving sync data (also in src/net/pools/CRemotePlayer.cpp)
    void   Process();                                        // 0x10016110
    void   ResetAllSyncAttributes();                         // 0x10015A50
    int    Spawn(uint8_t team, int skin, int unused, VECTOR* pos, float rot, uint32_t color, uint8_t fightStyle); // 0x10016A90
    void   StoreOnFootFullSyncData(ONFOOT_SYNC_DATA* d, uint32_t timestamp); // 0x10016BB0
    void   StoreInCarFullSyncData(INCAR_SYNC_DATA* d, uint32_t timestamp);   // 0x10016C90
    void   StorePassengerFullSyncData(PASSENGER_SYNC_DATA* d);   // 0x10016D80
    void   StoreAimFullSyncData(AIM_SYNC_DATA* d);               // 0x10015230
    void   StoreTrailerFullSyncData(TRAILER_SYNC_DATA* d);       // 0x10015740
    void   StoreUnoccupiedSyncData(UNOCCUPIED_SYNC_DATA* d);     // 0x10015380
    void   StoreBulletSyncData(BULLET_SYNC_DATA* d);             // 0x10015DF0
    void   ProcessHeadTracking();                            // 0x10013FD0
    void   EnterVehicleFromSync();                           // 0x10014410
    void   ProcessSpecialActions();                          // 0x10014530
    void   UpdateOnFootPositionAndSpeed();                   // 0x10014780
    void   UpdateOnFootRotation();                           // 0x10014B10
    void   UpdateOnFootTarget(VECTOR* pos, VECTOR* speed);   // 0x10014BE0
    void   UpdateInCarPositionAndSpeed();                    // 0x10014C50
    void   UpdateInCarRotation();                            // 0x10014F50
    void   UpdateInCarTarget(MATRIX4X4* m, VECTOR* pos, VECTOR* speed); // 0x100150C0
    void   UpdateTrainDriving(MATRIX4X4* m, VECTOR* speed, float trainSpeed); // 0x10015130

    void Unk_10016E70()  { ResetAfterException(); }
    void Unk_10015A50()  { ResetAllSyncAttributes(); }
};
#pragma pack(pop)
VALIDATE_OFFSET(CRemotePlayer, m_nID, 0x8);
VALIDATE_OFFSET(CRemotePlayer, m_nUnk10, 0x10);
VALIDATE_OFFSET(CRemotePlayer, m_byteTeam, 0x109);
VALIDATE_OFFSET(CRemotePlayer, m_bIsNPC, 0x10C);
VALIDATE_OFFSET(CRemotePlayer, m_incarData, 0x19);
VALIDATE_OFFSET(CRemotePlayer, m_trailerData, 0x58);
VALIDATE_OFFSET(CRemotePlayer, m_aimData, 0x8E);
VALIDATE_OFFSET(CRemotePlayer, m_passengerData, 0xAD);
VALIDATE_OFFSET(CRemotePlayer, m_onfootData, 0xC5);
VALIDATE_OFFSET(CRemotePlayer, m_bPassengerDriveBy, 0x110);
VALIDATE_OFFSET(CRemotePlayer, m_vecPosInCarTarget, 0x12C);
VALIDATE_OFFSET(CRemotePlayer, m_vecPosDiff, 0x190);
VALIDATE_OFFSET(CRemotePlayer, m_fHealth, 0x1B0);
VALIDATE_OFFSET(CRemotePlayer, m_dwLastAnimation, 0x1C0);
VALIDATE_OFFSET(CRemotePlayer, m_nLastTimestamp, 0x1C9);
VALIDATE_OFFSET(CRemotePlayer, m_nUnk1D1, 0x1D1);
VALIDATE_OFFSET(CRemotePlayer, m_hGlobalMarker, 0x1F9);
VALIDATE_SIZE(CRemotePlayer, CRemotePlayer::kSize);

#pragma pack(push, 1)
class CPlayerInfo {
public:
    CRemotePlayer* m_pPlayer; // +0x00 [v]
    int            m_nPing;   // +0x04 [v] UpdateScoresPingsIPs
    msvc71::string m_szNick;  // +0x08 [v]
    int            m_nScore;  // +0x24 [v]
    int            m_bIsNPC;  // +0x28 [v]

    CPlayerInfo* Construct(const char* name, int isNPC);   // 0x10013DE0
    void         Destruct();                              // 0x10013B60
};
#pragma pack(pop)
VALIDATE_OFFSET(CPlayerInfo, m_szNick, 0x08);
VALIDATE_OFFSET(CPlayerInfo, m_nScore, 0x24);
VALIDATE_SIZE(CPlayerInfo, 0x2C);

#pragma pack(push, 1)
class CPlayerPool {
public:
    static constexpr size_t kSize = 0x2F3E;
    int            m_nLastIndex;                // +0x0000 [v]
    CPlayerInfo*   m_pObject[MAX_PLAYERS];      // +0x0004 [v]
    int            m_bNotEmpty[MAX_PLAYERS];    // +0x0FB4 [v] compared with 1
    int            m_bSavedFlag[MAX_PLAYERS];   // +0x1F64 [v] Unk_100138C0 / Unk_10013930
    int            m_nLocalPing;                // +0x2F14 [v]
    int            m_nLocalScore;               // +0x2F18 [v]
    uint16_t       m_localPlayerId;             // +0x2F1C [v] SendUnoccupiedData
    msvc71::string m_localPlayerName;           // +0x2F1E [v] nick, set in CNetGame::CNetGame
    CLocalPlayer*  m_pLocalPlayer;              // +0x2F3A [v]

    CPlayerPool*   Construct();                                     // 0x10013BE0
    void           Destruct();                                      // 0x10013D40
    void           UpdateLastIndex();                               // 0x10013400
    int            Process();                                       // 0x10013470
    uint16_t       FindRemotePlayerIDFromGtaPtr(void* gtaPed);      // 0x10013570
    void           Unk_100135F0();                                  // 0x100135F0
    int            GetCount(int includeNPC);                        // 0x10013670
    void           Unk_10013790();                                  // 0x10013790 before a restart
    CObject*       FindAttachedObject(void* gtaEntity);             // 0x100137F0
    void           Unk_100138C0();                                  // 0x100138C0
    void           Unk_10013930();                                  // 0x10013930
    uint16_t       FindAlongRay(float maxDist, VECTOR* from, VECTOR* to, int unused); // 0x100139A0
    int            Delete(uint16_t id, uint8_t reason);             // 0x10013CB0
    int            New(uint16_t id, const char* name, int isNPC);   // 0x10013E80
    int            GetSlotState(uint16_t id);                       // 0x100010B0
    CRemotePlayer* GetAt(uint16_t id);                              // 0x100010F0
    CLocalPlayer*  GetLocalPlayer();                                // 0x10001A30
    const char*    GetPlayerName(uint16_t id);                      // 0x10016F00
    int            IsNPC(uint16_t id);                              // 0x1000E130
};
#pragma pack(pop)
VALIDATE_OFFSET(CPlayerPool, m_bNotEmpty, 0xFB4);
VALIDATE_OFFSET(CPlayerPool, m_bSavedFlag, 0x1F64);
VALIDATE_OFFSET(CPlayerPool, m_nLocalPing, 0x2F14);
VALIDATE_OFFSET(CPlayerPool, m_localPlayerId, 0x2F1C);
VALIDATE_OFFSET(CPlayerPool, m_localPlayerName, 0x2F1E);
VALIDATE_OFFSET(CPlayerPool, m_pLocalPlayer, 0x2F3A);
VALIDATE_SIZE(CPlayerPool, CPlayerPool::kSize);

inline constexpr int MAX_VEHICLES = 2000; // [v] cmp 0x7D0

#pragma pack(push, 1)
// Body of RPC 164 WorldVehicleAdd, the part CVehiclePool::New reads (0x28 bytes, same as a queue entry).
struct NEW_VEHICLE {
    uint16_t wVehicleID;        // +0x00
    int      iModel;            // +0x02
    VECTOR   vecPos;            // +0x06
    float    fRotation;         // +0x12
    int8_t   byteColor1;        // +0x16 -1 means not set
    int8_t   byteColor2;        // +0x17
    float    fHealth;           // +0x18
    uint8_t  byteInterior;      // +0x1C
    uint32_t dwDoorDamage;      // +0x1D
    uint32_t dwPanelDamage;     // +0x21
    uint8_t  byteLightDamage;   // +0x25
    uint8_t  byteTireDamage;    // +0x26
    uint8_t  byteSiren;         // +0x27
};
class CVehiclePool {
public:
    int          m_nLastIndex;                    // +0x00000 [v]
    NEW_VEHICLE  m_waitingList[100];              // +0x00004 [v] vehicles waiting for their model to load
    int          m_bIsWaiting[100];               // +0x00FA4 [v]
    CVehicle*    m_pObject[MAX_VEHICLES];         // +0x01134 [v]
    int          m_bNotEmpty[MAX_VEHICLES];       // +0x03074 [v]
    void*        m_pGameObject[MAX_VEHICLES];     // +0x04FB4 [v] CVehicle GTA (CVehicle+0x4C)
    PAD(_pad6ef4, 0x8E34 - 0x6EF4);
    uint16_t     m_lastUndrivenBy[MAX_VEHICLES];  // +0x08E34 [v] who sent unoccupied sync last
    uint32_t     m_lastUndrivenTick[MAX_VEHICLES];// +0x09DD4 [v] when we last sent unoccupied sync
    int          m_bIsActive[MAX_VEHICLES];       // +0x0BD14 [v]
    int          m_bIsDestroyed[MAX_VEHICLES];    // +0x0DC54 [v]
    uint32_t     m_tickWhenDestroyed[MAX_VEHICLES];// +0x0FB94 [v] the vehicle is deleted after 15 s
    VECTOR       m_spawnedAt[MAX_VEHICLES];       // +0x11AD4 [v]
    int          m_bNeedsToInitLicensePlates;     // +0x17894 [v]

    CVehiclePool* Construct();                                                        // 0x1001E2C0
    void      Destruct();                                                             // 0x1001E910
    void      UpdateLastIndex();                                                      // 0x1001E260
    int       New(NEW_VEHICLE* data);                                                 // 0x1001E930
    int       Delete(uint16_t id);                                                    // 0x1001E330
    CVehicle* GetAt(uint16_t id);                                                     // 0x10001110
    int       GetSlotState(uint16_t id);                                              // 0x10001140
    void      LinkToInterior(uint16_t id, int interior);                              // 0x1001E3B0
    void      SetParamsForPlayer(uint16_t id, uint8_t objective, uint8_t doorsLocked);// 0x1001E3E0
    uint16_t  FindIDFromGtaPtr(void* gtaVehicle);                                     // 0x1001E440
    int       GetRefFromId(int id);                                                   // 0x1001E470
    uint16_t  FindNearestToCamera();                                                  // 0x1001E4B0
    void      ProcessLicensePlates();                                                 // 0x1001E620
    void      Unk_1001E690();                                                         // 0x1001E690
    bool      IsLineBlocked(VECTOR* from, VECTOR* to);                                // 0x1001E6D0
    uint16_t  FindIDByLineOfSight(int unused, VECTOR* from, VECTOR* to);              // 0x1001E760
    uint16_t  FindAlongRay(float maxDist, VECTOR* from, VECTOR* to, int unused);      // 0x1001E7E0
    void      SendVehicleDestroyed(uint16_t id);                                      // 0x1001EAE0
    void      ProcessWaitingList();                                                   // 0x1001EBC0
    void      Process();                                                              // 0x1001EC80
};
#pragma pack(pop)
VALIDATE_SIZE(NEW_VEHICLE, 0x28);
VALIDATE_OFFSET(CVehiclePool, m_bIsWaiting, 0xFA4);
VALIDATE_OFFSET(CVehiclePool, m_pObject, 0x1134);
VALIDATE_OFFSET(CVehiclePool, m_bNotEmpty, 0x3074);
VALIDATE_OFFSET(CVehiclePool, m_pGameObject, 0x4FB4);
VALIDATE_OFFSET(CVehiclePool, m_lastUndrivenBy, 0x8E34);
VALIDATE_OFFSET(CVehiclePool, m_lastUndrivenTick, 0x9DD4);
VALIDATE_OFFSET(CVehiclePool, m_bIsActive, 0xBD14);
VALIDATE_OFFSET(CVehiclePool, m_bIsDestroyed, 0xDC54);
VALIDATE_OFFSET(CVehiclePool, m_tickWhenDestroyed, 0xFB94);
VALIDATE_OFFSET(CVehiclePool, m_spawnedAt, 0x11AD4);
VALIDATE_SIZE(CVehiclePool, 0x17898);
// ---------------------------------------------------------------------------
// Simple pools (implemented in src/net/pools/SimplePools.cpp)
// ---------------------------------------------------------------------------
class CActorPed; class CObject; class CMenu; class CTextDraw;

inline constexpr int MAX_GANG_ZONES = 1024;
#pragma pack(push, 1)
// Gang zone: GTA radar format (left, top, right, bottom) + two colors for flashing.
struct GANGZONE {
    float    fMinX, fMaxY, fMaxX, fMinY;  // +0x00 [v] in the same order as in New: p2, p5, p4, p3
    uint32_t dwColor;                     // +0x10 [v]
    uint32_t dwAltColor;                  // +0x14 [v] flash color (Flash), StopFlash sets it to dwColor
};
class CGangZonePool {
public:
    GANGZONE* m_pObject[MAX_GANG_ZONES];  // +0x0000 [v] the original's malloc (0x100C73F4)
    int       m_bNotEmpty[MAX_GANG_ZONES];// +0x1000 [v]

    CGangZonePool* Construct();                                                       // 0x10002100
    void Destruct();                                                                  // 0x10002130
    void New(uint16_t id, float minX, float minY, float maxX, float maxY, uint32_t color); // 0x10002160
    void Flash(uint16_t id, uint32_t color);                                          // 0x100021E0
    void StopFlash(uint16_t id);                                                      // 0x10002200
    void Delete(uint16_t id);                                                         // 0x10002220
    void Draw();                                                                      // 0x10002250
};
#pragma pack(pop)
VALIDATE_SIZE(GANGZONE, 0x18);
VALIDATE_OFFSET(CGangZonePool, m_bNotEmpty, 0x1000);
VALIDATE_SIZE(CGangZonePool, 0x2000);

inline constexpr int MAX_TEXT_LABELS = 2048;
#pragma pack(push, 1)
struct TEXT_LABEL {
    char*    pText;                       // +0x00 [v] crt::Calloc
    uint32_t dwColor;                     // +0x04 [v] RGBA → ARGB (ror 8)
    VECTOR   vecPos;                      // +0x08 [v] an offset if the label is attached
    float    fDrawDistance;               // +0x14 [v]
    uint8_t  bTestLOS;                    // +0x18 [v]
    uint16_t wAttachedToPlayer;           // +0x19 [v] 0xFFFF means none
    uint16_t wAttachedToVehicle;          // +0x1B [v] 0xFFFF means none
};
class CLabelPool {
public:
    TEXT_LABEL m_labels[MAX_TEXT_LABELS]; // +0x0000 [v]
    int        m_bNotEmpty[MAX_TEXT_LABELS]; // +0xE800 [v]

    CLabelPool* Construct();                                                          // 0x10001180
    void Destruct();                                                                  // 0x100015D0
    void New(uint16_t id, char* text, uint32_t color, float x, float y, float z, float drawDist,
             uint8_t testLOS, uint16_t attachedPlayer, uint16_t attachedVehicle);     // 0x100011C0
    int  Delete(uint16_t id);                                                         // 0x100012D0
    void Draw();                                                                      // 0x10001340
};
#pragma pack(pop)
VALIDATE_SIZE(TEXT_LABEL, 0x1D);
VALIDATE_OFFSET(CLabelPool, m_bNotEmpty, 0xE800);
VALIDATE_SIZE(CLabelPool, 0x10800);

inline constexpr int MAX_ACTORS = 1000;
#pragma pack(push, 1)
// Body of RPC 171 WorldActorAdd (CActorPool::New gets a pointer to it).
struct ACTOR_ADD {
    uint16_t wActorID;      // +0x00
    int      iModel;        // +0x02
    VECTOR   vecPos;        // +0x06
    float    fRotation;     // +0x12
    float    fHealth;       // +0x16
    uint8_t  bInvulnerable; // +0x1A
};
class CActorPool {
public:
    int        m_nLastIndex;              // +0x0000 [v] highest ID in use
    CActorPed* m_pObject[MAX_ACTORS];     // +0x0004 [v]
    int        m_bNotEmpty[MAX_ACTORS];   // +0x0FA4 [v]
    void*      m_pGtaPed[MAX_ACTORS];     // +0x1F44 [v] CActorPed+0x48, for FindIDFromGtaPtr
    int        m_nUnk2EE4[MAX_ACTORS];    // +0x2EE4 [v] = 1 on creation
    int        m_nUnk3E84[MAX_ACTORS];    // +0x3E84 [v] = 0 on creation

    CActorPool* Construct();                                                          // 0x100016B0
    void Destruct();                                                                  // 0x100018D0
    void UpdateLastIndex();                                                           // 0x10001650
    int  Delete(uint16_t id);                                                         // 0x100016E0
    int  New(ACTOR_ADD* data);                                                        // 0x100018F0
    uint16_t FindIDFromGtaPtr(void* gtaPed);                                          // 0x100018A0
    uint16_t FindAlongRay(float maxDist, VECTOR* from, VECTOR* to, int unused);       // 0x10001760
};
#pragma pack(pop)
VALIDATE_SIZE(ACTOR_ADD, 0x1B);
VALIDATE_OFFSET(CActorPool, m_bNotEmpty, 0xFA4);
VALIDATE_OFFSET(CActorPool, m_pGtaPed, 0x1F44);
VALIDATE_SIZE(CActorPool, 0x4E24);

inline constexpr int MAX_MENUS = 128;
#pragma pack(push, 1)
class CMenuPool {
public:
    CMenu*  m_pObject[MAX_MENUS];         // +0x000 [v]
    int     m_bNotEmpty[MAX_MENUS];       // +0x200 [v]
    uint8_t m_nCurrent;                   // +0x400 [v] the menu being shown, 0x80 means none
    uint8_t m_bExited;                    // +0x401 [v] the player picked a row or left

    CMenuPool* Construct();                                                           // 0x10007AE0
    void   Destruct();                                                                // 0x10007E50
    CMenu* New(uint8_t id, char* title, float x, float y, uint32_t columns, float w1, float w2, void* interaction); // 0x10007B30
    int    Delete(uint8_t id);                                                        // 0x10007C00
    void   ShowMenu(uint8_t id);                                                      // 0x10007C50
    void   HideMenu(uint8_t id);                                                      // 0x10007CB0
    char*  GetTextPointer(const char* gxtKey);                                        // 0x10007CF0
    void   Process();                                                                 // 0x10007E90
};
#pragma pack(pop)
VALIDATE_OFFSET(CMenuPool, m_nCurrent, 0x400);
VALIDATE_SIZE(CMenuPool, 0x402);

inline constexpr int MAX_PICKUPS = 4096;
#pragma pack(push, 1)
struct PICKUP {
    int   iModel;                         // +0x00
    int   iType;                          // +0x04 14 can be picked up in a vehicle
    float fX, fY, fZ;                     // +0x08
};
struct DROPPED_WEAPON {
    uint8_t  bDroppedWeapon;              // +0x00 [v] a weapon dropped by a player
    uint16_t wFromPlayer;                 // +0x01 [v]
};
class CPickupPool {
public:
    int            m_nCount;                    // +0x00000 [v]
    int            m_hPickup[MAX_PICKUPS];      // +0x00004 [v] GTA script handle
    int            m_nGtaId[MAX_PICKUPS];       // +0x04004 [v] index in GTA's pickup pool, -1
    int            m_nTimer[MAX_PICKUPS];       // +0x08004 [v] pickup spam protection (frames)
    DROPPED_WEAPON m_droppedWeapon[MAX_PICKUPS];// +0x0C004 [v]
    PICKUP         m_pickups[MAX_PICKUPS];      // +0x0F004 [v]

    CPickupPool* Construct();                                                         // 0x10008130
    void Destruct();                                                                  // 0x100130C0
    void New(PICKUP* pickup, int id);                                                 // 0x10012F20
    void Delete(int id);                                                              // 0x10012FD0
    void DeleteDroppedWeapons(uint16_t fromPlayer);                                   // 0x10013030
    int  GetIdFromGtaId(int gtaId);                                                   // 0x10013090
    void PickedUp(int gtaId);                                                         // 0x100130F0
    void Process();                                                                   // 0x100131D0
};
#pragma pack(pop)
VALIDATE_SIZE(PICKUP, 0x14);
VALIDATE_SIZE(DROPPED_WEAPON, 3);
VALIDATE_OFFSET(CPickupPool, m_nGtaId, 0x4004);
VALIDATE_OFFSET(CPickupPool, m_nTimer, 0x8004);
VALIDATE_OFFSET(CPickupPool, m_droppedWeapon, 0xC004);
VALIDATE_OFFSET(CPickupPool, m_pickups, 0xF004);
VALIDATE_SIZE(CPickupPool, 0x23004);

inline constexpr int MAX_OBJECTS = 1000;
#pragma pack(push, 1)
class CObjectPool {
public:
    int      m_nLastIndex;                // +0x0000 [v]
    int      m_bNotEmpty[MAX_OBJECTS];    // +0x0004 [v]
    CObject* m_pObject[MAX_OBJECTS];      // +0x0FA4 [v]

    CObjectPool* Construct();                                                         // 0x100124B0
    void Destruct();                                                                  // 0x10012E10
    void UpdateLastIndex();                                                           // 0x10012450
    int  GetCount();                                                                  // 0x100124E0
    int  Delete(uint16_t id);                                                         // 0x10012500
    int  New(uint16_t id, int model, VECTOR pos, VECTOR rot, float drawDist);         // 0x10012580
    CObject* GetObjectFromGtaPtr(void* gtaEntity);                                    // 0x10012680
    CObject* GetAt(uint16_t id);                                                      // 0x10002DC0
    uint16_t FindIDFromGtaPtr(void* gtaEntity);                                       // 0x100126C0
    void Process();                                                                   // 0x10012700
    void Unk_10012780();                                                              // 0x10012780
    void Unk_100127C0();                                                              // 0x100127C0
    void Unk_10012800();                                                              // 0x10012800
    void RenderUnsorted();                                                            // 0x10012840
    void RenderSorted();                                                              // 0x10012880
    bool IsLineBlocked(VECTOR* from, VECTOR* to);                                     // 0x10012A90
    uint16_t FindAlongRay(float maxDist, VECTOR* from, VECTOR* to);                   // 0x10012B20
};
#pragma pack(pop)
VALIDATE_OFFSET(CObjectPool, m_pObject, 0xFA4);
VALIDATE_SIZE(CObjectPool, 0x1F44);

inline constexpr int MAX_TEXT_DRAWS = 2304;   // 2048 global + 256 per-player
#pragma pack(push, 1)
class CTextDrawPool {
public:
    int        m_bNotEmpty[MAX_TEXT_DRAWS];   // +0x0000 [v]
    CTextDraw* m_pObject[MAX_TEXT_DRAWS];     // +0x2400 [v]

    CTextDrawPool* Construct();                                                       // 0x1001E050
    void Destruct();                                                                  // 0x1001E180
    CTextDraw* New(uint16_t id, void* transmit, char* text);                          // 0x1001E1C0
    void Delete(uint16_t id);                                                         // 0x1001E0A0
    void Draw();                                                                      // 0x1001E0E0
    void Unk_1001E120();                                                              // 0x1001E120
    void Unk_1001E150();                                                              // 0x1001E150
};
#pragma pack(pop)
VALIDATE_OFFSET(CTextDrawPool, m_pObject, 0x2400);
VALIDATE_SIZE(CTextDrawPool, 0x4800);


struct NetGamePools {
    CMenuPool*     m_pMenu;      // +0x00  0x402   ctor 0x10007AE0 dtor 0x10007E50
    CActorPool*    m_pActor;     // +0x04  0x4E24  ctor 0x100016B0 dtor 0x100018D0
    CPlayerPool*   m_pPlayer;    // +0x08  0x2F3E  ctor 0x10013BE0 dtor 0x10013D40
    CVehiclePool*  m_pVehicle;   // +0x0C  0x17898 ctor 0x1001E2C0 dtor 0x1001E910
    CPickupPool*   m_pPickup;    // +0x10  0x23004 ctor 0x10008130 dtor 0x100130C0
    CObjectPool*   m_pObject;    // +0x14  0x1F44  ctor 0x100124B0 dtor 0x10012E10
    CGangZonePool* m_pGangZone;  // +0x18  0x2000  ctor 0x10002100 dtor 0x10002130
    CLabelPool*    m_pLabel;     // +0x1C  0x10800 ctor 0x10001180 dtor 0x100015D0
    CTextDrawPool* m_pTextDraw;  // +0x20  0x4800  ctor 0x1001E050 dtor 0x1001E180
};
VALIDATE_SIZE(NetGamePools, 0x24);

// Describes a pool so that all of them can be created/recreated the same way.
struct PoolDesc {
    size_t    offset;   // offset of the pointer in NetGamePools
    size_t    size;
    uintptr_t ctor;
    uintptr_t dtor;
};
namespace pooldesc {
inline constexpr PoolDesc Menu     {0x00, 0x402,   0x10007AE0, 0x10007E50};
inline constexpr PoolDesc Actor    {0x04, 0x4E24,  0x100016B0, 0x100018D0};
inline constexpr PoolDesc Player   {0x08, 0x2F3E,  0x10013BE0, 0x10013D40};
inline constexpr PoolDesc Vehicle  {0x0C, 0x17898, 0x1001E2C0, 0x1001E910};
inline constexpr PoolDesc Pickup   {0x10, 0x23004, 0x10008130, 0x100130C0};
inline constexpr PoolDesc Object   {0x14, 0x1F44,  0x100124B0, 0x10012E10};
inline constexpr PoolDesc GangZone {0x18, 0x2000,  0x10002100, 0x10002130};
inline constexpr PoolDesc Label    {0x1C, 0x10800, 0x10001180, 0x100015D0};
inline constexpr PoolDesc TextDraw {0x20, 0x4800,  0x1001E050, 0x1001E180};
}
