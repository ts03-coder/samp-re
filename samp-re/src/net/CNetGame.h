#pragma once
#include "../core/Base.h"
#include "../raknet/RakClient.h"
#include "Pools.h"

enum eGameState : int {
    GAMESTATE_WAIT_CONNECT = 1,   // [v] ctor, "Retrying..", ConnectionLost
    GAMESTATE_CONNECTING   = 2,   // [v] UpdateConnecting
    GAMESTATE_CONNECTED    = 5,   // [v] Process: normal game loop
    GAMESTATE_AWAIT_JOIN   = 6,   // [v] ConnectionSucceeded: ClientJoin was sent
    GAMESTATE_RESTARTING   = 11,  // [v] ShutdownForRestart
};

#pragma pack(push, 1)
// Settings that come from the server (InitGame and others). calloc(1, 0x3A) in the ctor.
// The offsets are confirmed by code [v]; the names are guesses from usage and default values [~].
struct NetGameSettings {
    uint8_t  m_bUseCJWalk;            // +0x00 = 0
    int      m_nDeadDropMoney;        // +0x01 = 0
    float    m_fWorldBounds[4];       // +0x05 = {20000, -20000, 20000, -20000} in ResetWorldBounds
    uint8_t  m_bAllowWeapons;         // +0x15
    float    m_fGravity;              // +0x16 = 0.008  [v] passed to CGame::SetGravity
    uint8_t  m_bDisableEnterExits;    // +0x1A = 0
    int      m_bVehicleFriendlyFire;  // +0x1B
    uint8_t  m_bHoldTime;             // +0x1F = 1      [v] Process: holds the time at 0x2C:0x2D
    uint8_t  m_bInstagib;             // +0x20 = 0
    uint8_t  m_bZoneNames;            // +0x21 = 0
    uint8_t  m_bFriendlyFire;         // +0x22 = 1
    int      m_iClassesAvailable;     // +0x23 = 0  [v] number of classes (class selection arrows)
    float    m_fNameTagsDrawDist;     // +0x27 = 60.0
    uint8_t  m_bManualVehEngine;      // +0x2B          [~] if != 0, ResetWorldBounds calls 0x100AA350
    uint8_t  m_nWorldTimeHour;        // +0x2C = 12     [v]
    uint8_t  m_nWorldTimeMinute;      // +0x2D = 0      [v]
    uint8_t  m_nWeather;              // +0x2E = 1
    uint8_t  m_bNoNametagsBehindWalls;// +0x2F = 1
    int      m_nPlayerMarkersMode;    // +0x30
    float    m_fChatRadius;           // +0x34
    uint8_t  m_bNameTags;             // +0x38
    uint8_t  m_bLimitChatRadius;      // +0x39
};
VALIDATE_SIZE(NetGameSettings, 0x3A);
VALIDATE_OFFSET(NetGameSettings, m_fGravity, 0x16);
VALIDATE_OFFSET(NetGameSettings, m_fNameTagsDrawDist, 0x27);
VALIDATE_OFFSET(NetGameSettings, m_nWorldTimeHour, 0x2C);

class CNetGame {
public:
    PAD(_pad0, 0x2C);                            // +0x000 the ctor doesn't touch it
    raknet::RakClientInterface* m_pRakClient;   // +0x02C [v]
    char       m_szHostAddress[257];            // +0x030 [v]
    char       m_szHostname[257];               // +0x131 [v] "SA-MP" until InitGame
    uint8_t    m_bDisableCollision;             // +0x232 [v] = 0 in the ctor
    uint8_t    m_bUpdateCameraTarget;           // +0x233 [v] = 0 in the ctor
    uint8_t    m_bNametagStatus;                // +0x234 [v] /nametagstatus, "nonametagstatus" in sa-mp.cfg
    int        m_nPort;                         // +0x235 [v]
    int        m_bLanMode;                      // +0x239 [v] = 0 in the ctor
    int        m_aMapIcons[100];                // +0x23D [v] handles of GTA radar icons
    int        m_nGameState;                    // +0x3CD [v] eGameState
    uint32_t   m_lastConnectAttempt;            // +0x3D1 [v]
    NetGameSettings* m_pSettings;               // +0x3D5 [v]
    uint8_t    m_bModelsLoading;                // +0x3D9 [v] the player is frozen while models load
    uint32_t   m_modelsLoadingStart;            // +0x3DA [v] RakNet::GetTime() when the freeze started
    NetGamePools* m_pPools;                     // +0x3DE [v]

    // --- startup and shutdown ---
    // (ctor)
    CNetGame* Construct(const char* host, int port, const char* nick, const char* pass) {
        return samp::Thiscall<CNetGame*>(0x1000B5F0, this, host, port, nick, pass);
    }
    void      Destruct();                                                                // 0x10009510 (dtor)
    void InitPools();                    // 0x100081D0

    // --- game loop ---
    void Process();                      // 0x1000B270
    void UpdateNetwork();                // 0x1000AF20
    void UpdateConnecting();             // 0x100085D0
    void UpdatePlayers();                // 0x100087B0
    void ProcessConnectingScene();       // 0x10008640 camera above LS until we connect
    void ProcessModelsLoading();         // 0x100086F0

    // --- packet handlers ---
    void Packet_AuthKey(raknet::Packet* p);              // 0x10009D90  ID 12
    void Packet_DisconnectionNotification(raknet::Packet* p); // 0x10008A70  ID 32
    void Packet_ConnectionLost(raknet::Packet* p);       // 0x1000A990  ID 33
    void Packet_ConnectionSucceeded(raknet::Packet* p);  // 0x1000AA20  ID 34 → RPC ClientJoin

    // --- restart and pools ---
    void ShutdownForRestart();           // 0x1000A1E0
    void ResetPools();                   // 0x1000A190
    void ResetVehiclePool();             // 0x10008D10
    void ResetActorPool();               // 0x10009120
    void ResetTextDrawPool();            // 0x10008DB0
    void ResetGangZonePool();            // 0x10008EF0
    void ResetLabelPool();               // 0x10009080
    void ResetPickupPool();              // 0x10008F90
    void ResetObjectPool();              // 0x10008E50
    void ResetMenuPool();                // 0x10008FF0
    void ResetPlayerPool();              // 0x10008C70

    // --- map icons ---
    void ResetMapIcons();                // 0x10009F50
    void SetMapIcon(uint8_t id, float x, float y, float z, uint8_t type, int color, int style); // 0x10009F90
    void DisableMapIcon(uint8_t id);     // 0x10008C40

    // --- misc ---
    void ResetWorldBounds();             // 0x10008580
    void SwitchNametagStatus();          // 0x10008B20 (/nametagstatus)
    void RequestScoresAndPings();        // 0x10008BA0 RPC 155 at most every 3 s

    CMenuPool* GetMenuPool() { return samp::Thiscall<CMenuPool*>(0x10008180, this); }

    // --- sync handlers (CNetGameSync.cpp) ---
    void Packet_PlayerSync(raknet::Packet* p);      // 0x1000A3E0  ID 207
    void Packet_VehicleSync(raknet::Packet* p);     // 0x1000A6B0  ID 200
    void Packet_PassengerSync(raknet::Packet* p);   // 0x100099C0  ID 211
    void Packet_BulletSync(raknet::Packet* p);      // 0x100097D0  ID 206
    void Packet_AimSync(raknet::Packet* p);         // 0x100098D0  ID 203
    void Packet_TrailerSync(raknet::Packet* p);     // 0x10009AB0  ID 210
    void Packet_UnoccupiedSync(raknet::Packet* p);  // 0x100096D0  ID 209
    void Packet_MarkersSync(raknet::Packet* p);     // 0x10009BA0  ID 208

    static void InjectHooks();
    static void InjectSyncHooks();

    CPlayerPool* GetPlayerPool() { return samp::Thiscall<CPlayerPool*>(0x10001160, this); }
    CVehiclePool* GetVehiclePool() { return samp::Thiscall<CVehiclePool*>(0x10001170, this); }
    CObjectPool* GetObjectPool() { return samp::Thiscall<CObjectPool*>(0x10002DF0, this); }

    // Implementations of the methods above that are called through their original addresses.
    CMenuPool* GetMenuPoolImpl();
    CNetGame* ConstructImpl(const char* host, int port, const char* nick, const char* pass);
    int GetTime() { return samp::Thiscall<int>(0x10008570, this); }   // RakNet::GetTime
private:
    void RecreatePool(const PoolDesc& d, bool destroyOld);
    void DestroyPool(const PoolDesc& d);
};
#pragma pack(pop)

VALIDATE_OFFSET(CNetGame, m_pRakClient, 0x2C);
VALIDATE_OFFSET(CNetGame, m_szHostAddress, 0x30);
VALIDATE_OFFSET(CNetGame, m_szHostname, 0x131);
VALIDATE_OFFSET(CNetGame, m_bNametagStatus, 0x234);
VALIDATE_OFFSET(CNetGame, m_nPort, 0x235);
VALIDATE_OFFSET(CNetGame, m_bLanMode, 0x239);
VALIDATE_OFFSET(CNetGame, m_aMapIcons, 0x23D);
VALIDATE_OFFSET(CNetGame, m_nGameState, 0x3CD);
VALIDATE_OFFSET(CNetGame, m_lastConnectAttempt, 0x3D1);
VALIDATE_OFFSET(CNetGame, m_pSettings, 0x3D5);
VALIDATE_OFFSET(CNetGame, m_bModelsLoading, 0x3D9);
VALIDATE_OFFSET(CNetGame, m_pPools, 0x3DE);
VALIDATE_SIZE(CNetGame, 0x3E2); // [v] InitSamp: operator new(0x3E2)
