/* Types for Ghidra (a subset of C). Keep in sync with samp-re/src.
   The ApplyTypes script copies the *Layout structures into the class structures
   (/CNetGame, /CPlayerPool, ...), which Ghidra uses as the type of `this`. */
typedef unsigned char  uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int   uint32_t;

#pragma pack(push,1)

typedef struct PlayerID { uint32_t binaryAddress; uint16_t port; } PlayerID;

typedef struct Packet {
    uint16_t playerIndex;
    PlayerID playerId;
    uint32_t length;
    uint32_t bitSize;
    uint8_t *data;
    char     deleteData;
} Packet;

typedef struct RPCParameters {
    uint8_t *input;
    uint32_t numberOfBitsOfData;
    PlayerID sender;
    void    *recipient;
    void    *replyToSender;
} RPCParameters;

typedef struct RakClientInterface { void **vtable; } RakClientInterface;

typedef struct BitStreamLayout {
    int      numberOfBitsUsed;
    int      numberOfBitsAllocated;
    int      readOffset;
    uint8_t *data;
    char     copyData;
    uint8_t  _pad[3];
    uint8_t  stackData[256];
} BitStreamLayout;

/* std::string MSVC 7.1 */
typedef struct msvc71_string {
    uint32_t _alloc;
    char     buf[16];        /* or char* when capacity >= 16 */
    uint32_t size;
    uint32_t capacity;
} msvc71_string;

typedef struct NetGameSettings {
    uint8_t  bUseCJWalk;
    int      nDeadDropMoney;
    float    fWorldBounds[4];
    uint8_t  bAllowWeapons;
    float    fGravity;
    uint8_t  bDisableEnterExits;
    int      bVehicleFriendlyFire;
    uint8_t  bHoldTime;
    uint8_t  bInstagib;
    uint8_t  bZoneNames;
    uint8_t  bFriendlyFire;
    int      iClassesAvailable;
    float    fNameTagsDrawDist;
    uint8_t  bManualVehEngine;
    uint8_t  nWorldTimeHour;
    uint8_t  nWorldTimeMinute;
    uint8_t  nWeather;
    uint8_t  bNoNametagsBehindWalls;
    int      nPlayerMarkersMode;
    float    fChatRadius;
    uint8_t  bNameTags;
    uint8_t  bLimitChatRadius;
} NetGameSettings;

typedef struct VECTOR { float X, Y, Z; } VECTOR;
typedef struct QUATERNION { float W, X, Y, Z; } QUATERNION;

typedef struct ONFOOT_SYNC_DATA {
    uint16_t lrAnalog; uint16_t udAnalog; uint16_t wKeys; VECTOR vecPos; QUATERNION quat;
    uint8_t byteHealth; uint8_t byteArmour; uint8_t byteWeapon; uint8_t byteSpecialAction;
    VECTOR vecMoveSpeed; VECTOR vecSurfOffsets; uint16_t wSurfID; uint32_t dwAnimation;
} ONFOOT_SYNC_DATA;

typedef struct INCAR_SYNC_DATA {
    uint16_t VehicleID; uint16_t lrAnalog; uint16_t udAnalog; uint16_t wKeys; QUATERNION quat;
    VECTOR vecPos; VECTOR vecMoveSpeed; float fCarHealth; uint8_t bytePlayerHealth; uint8_t bytePlayerArmour;
    uint8_t byteWeapon; uint8_t byteSirenOn; uint8_t byteLandingGearState; uint16_t TrailerID; float fTrainSpeed;
} INCAR_SYNC_DATA;

typedef struct PASSENGER_SYNC_DATA {
    uint16_t VehicleID; uint8_t byteSeatFlags; uint8_t byteWeapon; uint8_t bytePlayerHealth; uint8_t bytePlayerArmour;
    uint16_t lrAnalog; uint16_t udAnalog; uint16_t wKeys; VECTOR vecPos;
} PASSENGER_SYNC_DATA;

typedef struct AIM_SYNC_DATA {
    uint8_t byteCamMode; VECTOR vecAimf1; VECTOR vecAimPos; float fAimZ; uint8_t byteCamZoomWeaponState; uint8_t byteAspectRatio;
} AIM_SYNC_DATA;

typedef struct TRAILER_SYNC_DATA {
    uint16_t TrailerID; VECTOR vecPos; QUATERNION quat; VECTOR vecMoveSpeed; VECTOR vecTurnSpeed;
} TRAILER_SYNC_DATA;

typedef struct UNOCCUPIED_SYNC_DATA {
    uint16_t VehicleID; uint8_t byteSeatID; VECTOR vecRoll; VECTOR vecDirection; VECTOR vecPos;
    VECTOR vecMoveSpeed; VECTOR vecTurnSpeed; float fCarHealth;
} UNOCCUPIED_SYNC_DATA;

typedef struct BULLET_SYNC_DATA {
    uint8_t byteHitType; uint16_t wHitID; VECTOR vecOrigin; VECTOR vecHitPos; VECTOR vecOffsets; uint8_t byteWeaponID;
} BULLET_SYNC_DATA;

typedef struct PLAYER_SPAWN_INFO {
    uint8_t byteTeam; int iSkin; uint8_t byteUnk5; VECTOR vecPos; float fRotation;
    int iSpawnWeapons[3]; int iSpawnWeaponsAmmo[3];
} PLAYER_SPAWN_INFO;

typedef struct BULLET_HIT_INFO {
    uint32_t _unk0; VECTOR vecOrigin; VECTOR vecHitPos; VECTOR vecOffsets; uint8_t *pHitEntity;
} BULLET_HIT_INFO;

typedef struct CLocalPlayerLayout {
    void    *pPed;
    INCAR_SYNC_DATA     incarData;
    AIM_SYNC_DATA       aimData;
    TRAILER_SYNC_DATA   trailerData;
    ONFOOT_SYNC_DATA    onfootData;
    PASSENGER_SYNC_DATA passengerData;
    int      bIsActive;
    int      bIsWasted;
    uint16_t nCurrentVehicle;
    uint16_t nLastVehicle;
    uint32_t dwAnimation;
    int      bUnk104;
    int      bIsSpectating;
    uint8_t  byteUnk10C;
    uint16_t wUnk10D;
    uint32_t lastUpdateTick;
    uint32_t lastSpectatorSync;
    uint32_t lastAimSync;
    uint32_t lastStatsUpdate;
    uint8_t  _pad11f[0x137 - 0x11F];
    uint32_t dwUnk137;
    uint32_t dwUnk13B;
    uint32_t lastSendTick;
    int      bClassAccepted;
    uint32_t lastClassArrowTick;
    uint32_t classSelectionStart;
    PLAYER_SPAWN_INFO spawnInfo;
    int      bHasSpawnInfo;
    uint32_t lastWeaponsUpdate;
    uint16_t lastTargetPlayer;
    uint16_t lastTargetActor;
    uint8_t  lastWeapon;
    uint8_t  lastSlotWeapon[13];
    int      lastSlotAmmo[13];
    int      bPassengerDriveBy;
    uint8_t  byteCurrentInterior;
    int      bInRCMode;
    uint8_t  _pad1d4[0x2D4 - 0x1D4];
    uint16_t surfVehicleId;
    uint32_t dwUnk2D6;
    int      nUnk2DA;
    int      nUnk2DE;
    int      nSurfingMode;
    VECTOR   vecSurfOffset;
    uint8_t  _pad2f2[0x2F6 - 0x2F2];
    int      nUnk2F6;
    int      bClassSelectionRequested;
    int      iSelectedClass;
    int      bWaitingForSpawnReply;
    int      bClassSelectionActive;
    int      nZoneNamesTick;
    uint8_t  _pad30e;
    uint8_t  byteSpectateType;
    uint32_t nSpectateID;
    int      bSpectateProcessed;
} CLocalPlayerLayout;

typedef struct CRemotePlayerLayout {
    uint8_t _pad0[0x109];
    uint8_t nUnk109;
} CRemotePlayerLayout;

typedef struct CPlayerInfo { CRemotePlayerLayout *pPlayer; } CPlayerInfo;

typedef struct CPlayerPoolLayout {
    uint32_t       nUnk0;
    CPlayerInfo   *pObject[1004];
    int            bNotEmpty[1004];
    uint8_t        _pad1f64[0x2F1C - 0x1F64];
    uint16_t       localPlayerId;
    msvc71_string  localPlayerName;
    CLocalPlayerLayout *pLocalPlayer;
} CPlayerPoolLayout;

typedef struct CVehiclePoolLayout {
    uint8_t  _pad0[0x1134];
    void    *pObject[2000];
    int      bNotEmpty[2000];
    uint8_t  _pad4fb4[0x8E34 - 0x4FB4];
    uint16_t lastUndrivenBy[2000];
} CVehiclePoolLayout;

typedef struct NetGamePools {
    void              *pMenu;
    void              *pActor;
    CPlayerPoolLayout *pPlayer;
    void              *pVehicle;
    void              *pPickup;
    void              *pObject;
    void              *pGangZone;
    void              *pLabel;
    void              *pTextDraw;
} NetGamePools;

typedef struct CNetGameLayout {
    uint8_t  _pad0[0x2C];
    RakClientInterface *pRakClient;
    char     szHostAddress[257];
    char     szHostname[257];
    uint8_t  bDisableCollision;
    uint8_t  bUpdateCameraTarget;
    uint8_t  bNametagStatus;
    int      nPort;
    int      bLanMode;
    int      aMapIcons[100];
    int      nGameState;
    uint32_t lastConnectAttempt;
    NetGameSettings *pSettings;
    uint8_t  bModelsLoading;
    uint32_t modelsLoadingStart;
    NetGamePools *pPools;
} CNetGameLayout;

#pragma pack(pop)
