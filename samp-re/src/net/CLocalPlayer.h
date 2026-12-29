// CLocalPlayer: the local player: collecting and sending sync data.
// Layout: the last sent packets are stored one after another (+0x04..+0xF4), followed by timers and caches.
#pragma once
#include "../core/Base.h"
#include "SyncData.h"
#include "../game/GtaTypes.h"

class CPlayerPed;
class CVehicle;

#pragma pack(push, 1)
class CLocalPlayer {
public:
    CPlayerPed*          m_pPed;                 // +0x000 [v]
    INCAR_SYNC_DATA      m_incarData;            // +0x004 [v] last sent 200
    AIM_SYNC_DATA        m_aimData;              // +0x043 [v] last sent 203
    TRAILER_SYNC_DATA    m_trailerData;          // +0x062 [v] last sent 210
    ONFOOT_SYNC_DATA     m_onfootData;           // +0x098 [v] last sent 207
    PASSENGER_SYNC_DATA  m_passengerData;        // +0x0DC [v] last sent 211
    int                  m_bIsActive;            // +0x0F4 [v] the player is spawned
    int                  m_bIsWasted;            // +0x0F8 [v] = 1 after death until respawn
    uint16_t             m_nCurrentVehicle;      // +0x0FC [v] 0xFFFF means on foot
    uint16_t             m_nLastVehicle;         // +0x0FE [v]
    uint32_t             m_dwAnimation;          // +0x100 [v] goes to ONFOOT_SYNC_DATA::dwAnimation
    int                  m_bUnk104;              // +0x104 [v] = 1 every time onfoot data is built
    int                  m_bIsSpectating;        // +0x108 [v]
    uint8_t              m_byteTeam;             // +0x10C [v] = 0xFF in the ctor
    uint16_t             m_wUnk10D;              // +0x10D [v] = 0 in the ctor
    uint32_t             m_lastUpdateTick;       // +0x10F [v] last time Process sent onfoot/incar/passenger
    uint32_t             m_lastSpectatorSync;    // +0x113 [v]
    uint32_t             m_lastAimSync;          // +0x117 [v]
    uint32_t             m_lastStatsUpdate;      // +0x11B [v]
    uint16_t             m_cameraTarget[4];      // +0x11F [v] object, vehicle, player, actor the camera is aimed at (0xFFFF means none)
    uint32_t             m_lastCameraTargetTick; // +0x127 [v]
    VECTOR               m_vecFollowOffset;      // +0x12B [v] ProcessHeadTracking
    uint32_t             m_dwUnk137;             // +0x137 [v] when m_vecFollowOffset was last updated
    uint32_t             m_dwUnk13B;             // +0x13B [v] when the FollowPedSA task was given
    uint32_t             m_lastSendTick;         // +0x13F [v] shared timer of ShouldSendSync
    int                  m_bClassAccepted;       // +0x143 [v] the server accepted the chosen class (RequestClass)
    uint32_t             m_lastClassArrowTick;   // +0x147 [v] arrows work at most every 250 ms
    uint32_t             m_classSelectionStart;  // +0x14B [v] keys start working 2 s after entering
    PLAYER_SPAWN_INFO    m_spawnInfo;            // +0x14F [v]
    int                  m_bHasSpawnInfo;        // +0x17D [v] set by SetSpawnInfo
    uint32_t             m_lastWeaponsUpdate;    // +0x181 [v]
    uint16_t             m_lastTargetPlayer;     // +0x185 [v]
    uint16_t             m_lastTargetActor;      // +0x187 [v]
    uint8_t              m_lastWeapon;           // +0x189 [v]
    uint8_t              m_lastSlotWeapon[13];   // +0x18A [v]
    int                  m_lastSlotAmmo[13];     // +0x197 [v]
    int                  m_bPassengerDriveBy;    // +0x1CB [v] bit 6 of PASSENGER_SYNC_DATA::byteSeatFlags
    uint8_t              m_byteCurrentInterior;  // +0x1CF [v] [~] compared with CGame::Unk_100A07B0()
    int                  m_bInRCMode;            // +0x1D0 [v] [~] the ped is hidden while we drive an RC vehicle
    PAD(_pad1d4, 0x2D4 - 0x1D4);
    uint16_t             m_surfVehicleId;        // +0x2D4 [v]
    uint32_t             m_dwUnk2D6;             // +0x2D6 [v] GetTickCount() in the ctor
    int                  m_nUnk2DA;              // +0x2DA [v] the pair is set by 0x100035E0 from RPC SetPlayerPos*,
    int                  m_nUnk2DE;              // +0x2DE [v] cleared in Spawn
    int                  m_nSurfingMode;         // +0x2E2 [v] != 0: standing on a vehicle
    VECTOR               m_vecSurfOffset;        // +0x2E6 [v]
    PAD(_pad2f2, 0x2F6 - 0x2F2);
    int                  m_nUnk2F6;              // +0x2F6 [v] = 0 in the ctor
    int                  m_bClassSelectionRequested; // +0x2FA [v] F4: class selection after the next death
    int                  m_iSelectedClass;       // +0x2FE [v]
    int                  m_bWaitingForSpawnReply;// +0x302 [v] RequestSpawn was sent
    int                  m_bClassSelectionActive;// +0x306 [v] the class selection screen is shown
    int                  m_nZoneNamesTick;       // +0x30A [v] signed comparison with GetTickCount()
    uint8_t              m_byteSpectateMode;     // +0x30E [v] PlayerSpectate* camera mode (4/3, 14, 15)
    uint8_t              m_byteSpectateType;     // +0x30F [v]
    uint32_t             m_nSpectateID;          // +0x310 [v]
    int                  m_bSpectateProcessed;   // +0x314 [v]
    uint16_t             m_damageVehicleId;      // +0x318 [v] the vehicle whose damage is being tracked
    uint32_t             m_dwLastPanels;         // +0x31A [v]
    uint32_t             m_dwLastDoors;          // +0x31E [v]
    uint8_t              m_byteLastLights;       // +0x322 [v]
    uint8_t              m_byteLastTires;        // +0x323 [v]

    // --- sending sync data (CLocalPlayer.cpp, CLocalPlayerProcess.cpp) ---
    void    SendOnFootFullSyncData();                     // 0x10004D40
    void    SendInCarFullSyncData();                      // 0x10006E40
    void    SendPassengerFullSyncData();                  // 0x100053B0
    void    SendAimSyncData();                            // 0x10005040
    void    SendTrailerData(uint16_t trailerId);          // 0x100051F0
    void    SendUnoccupiedData(uint16_t vehicleId, uint8_t seatId); // 0x10004B60
    void    SendBulletData(BULLET_HIT_INFO* hit);         // 0x10006990
    void    SendStatsUpdate();                            // 0x10005B10 ID_STATS_UPDATE (205)
    void    SendWeaponsUpdate();                          // 0x10006090 ID_WEAPONS_UPDATE (204)
    int     ShouldSendSync(const void* last, const void* cur, int size); // 0x10003920
    uint8_t GetSpecialAction();                           // 0x10003340
    int     Process();                                    // 0x10007270 (called from CPlayerPool::Process)
    int     HaveKeysChanged(uint16_t keys, uint16_t ud, uint16_t lr); // 0x10004150
    uint32_t GetIncarSendRate();                          // 0x10003970
    uint32_t GetOnfootSendRate();                         // 0x100039B0

    // --- spawn, death, class selection (CLocalPlayerSpawn.cpp) ---
    CLocalPlayer* Construct();                            // 0x10004A80 (ctor, from CPlayerPool::CPlayerPool)
    int     Spawn();                                      // 0x10003AD0
    void    SetSpawnInfo(PLAYER_SPAWN_INFO* info);        // 0x10003AA0 (RPC SetSpawnInfo)
    void    SetUnk2DA(int a, int b);                      // 0x100035E0
    void    SetSpectating(int spectating);                // 0x10004010 (RPC TogglePlayerSpectating)
    void    ReturnToClassSelection();                     // 0x10003EF0
    void    HandleClassSelectionOutcome(int accepted);    // 0x10003F40 (reply to RequestClass)
    void    RequestClass(int classId);                    // 0x100056E0 RPC 128
    void    RequestSpawn();                               // 0x10003A20 RPC 129
    void    SendRequestSpawn();                           // 0x10003ED0
    void    SendWastedNotification();                     // 0x10005620 RPC 53 (Death)
    void    NextClass();                                  // 0x10005DF0
    void    PrevClass();                                  // 0x10005E80
    void    ProcessClassSelection();                      // 0x10005F00

    // --- everything else (CLocalPlayerState.cpp) ---
    void    ResetAllSyncAttributes();                     // 0x10002E70
    void    ProcessHeadTracking();                        // 0x10002F80
    void    ApplySpecialAction(uint8_t action);           // 0x100030C0
    void UpdateSurfing() { samp::Thiscall<void>(0x10003460, this); }
    void    ProcessSurfing();                             // 0x10003600
    uint32_t GetSendRate();                               // 0x100039F0
    void SetColor(uint32_t color) { samp::Thiscall<void>(0x10003D50, this, color); }
    uint32_t GetColorAsARGB() { return samp::Thiscall<uint32_t>(0x10003DA0, this); }
    void    CheckWorldBounds();                           // 0x10003DD0
    void    CheckWorldBoundsInCar();                      // 0x10003E30
    void SpectateVehicle(uint16_t id) { samp::Thiscall<void>(0x10004080, this, id); }
    void SpectatePlayer(uint16_t id) { samp::Thiscall<void>(0x100040D0, this, id); }
    bool    GetCameraTargets(uint16_t* out);              // 0x10004290 object, vehicle, player, actor
    void    ProcessCameraTarget();                        // 0x10004550 RPC 168
    void    DrawCameraTargetLabels();                     // 0x100046A0 (debug)
    void    SetInterior(uint8_t interior);                // 0x10005780 RPC 118
    void    SendCommand(const char* cmd);                 // 0x10005820 RPC 50
    void SendEnterVehicleNotification(uint16_t vehId, int passenger) { samp::Thiscall<void>(0x100058E0, this, vehId, passenger); }   // RPC 26
    void SendExitVehicleNotification(uint16_t vehId) { samp::Thiscall<void>(0x10005A00, this, vehId); }   // RPC 154
    void    UpdateVehicleDamage(uint16_t vehId);          // 0x10005BE0 RPC 106
    void    ProcessSpectating();                          // 0x10006320 ID_SPECTATOR_SYNC
    // RPC 115
    void SendTakeDamage(uint16_t playerId, float damage, int weapon, int bodyPart) {
        samp::Thiscall<void>(0x10006670, this, playerId, damage, weapon, bodyPart);
    }
    // RPC 115
    void SendGiveDamage(uint16_t playerId, float damage, int weapon, int bodyPart) {
        samp::Thiscall<void>(0x10006780, this, playerId, damage, weapon, bodyPart);
    }
    // RPC 177
    void SendGiveActorDamage(uint16_t actorId, float damage, int weapon, int bodyPart) {
        samp::Thiscall<void>(0x10006890, this, actorId, damage, weapon, bodyPart);
    }
    bool    ProcessUnoccupiedSync(uint16_t vehId, CVehicle* veh); // 0x10006BD0
    void    ProcessEnterNearestVehicle();                 // 0x10006DA0
    void ResetSurfing() { samp::Thiscall<void>(0x1000E0E0, this); }

    // old names that the code still uses
    void Unk_10002E70()        { ResetAllSyncAttributes(); }
    void Unk_100030C0(int v)   { ApplySpecialAction(static_cast<uint8_t>(v)); }
    void Unk_100046A0()        { DrawCameraTargetLabels(); }
    void Unk_10005780(uint8_t v){ SetInterior(v); }
    void Unk_10004550()        { ProcessCameraTarget(); }
    void Unk_10002F80()        { ProcessHeadTracking(); }
    void Unk_10003E30()        { CheckWorldBoundsInCar(); }
    void Unk_10005BE0(uint16_t vid){ UpdateVehicleDamage(vid); }
    void Unk_10003600()        { ProcessSurfing(); }
    void Unk_10006DA0()        { ProcessEnterNearestVehicle(); }
    void Unk_10003DD0()        { CheckWorldBounds(); }

    static void InjectHooks();
    static void InjectMiscHooks();
    CPlayerPed* GetPlayerPed() { return samp::Thiscall<CPlayerPed*>(0x10002D50, this); }

    // Implementations of the methods above that are called through their original addresses.
    void UpdateSurfingImpl();
    void SetColorImpl(uint32_t color);
    uint32_t GetColorAsARGBImpl();
    void SpectateVehicleImpl(uint16_t id);
    void SpectatePlayerImpl(uint16_t id);
    void SendEnterVehicleNotificationImpl(uint16_t vehId, int passenger);
    void SendExitVehicleNotificationImpl(uint16_t vehId);
    void SendTakeDamageImpl(uint16_t playerId, float damage, int weapon, int bodyPart);
    void SendGiveDamageImpl(uint16_t playerId, float damage, int weapon, int bodyPart);
    void SendGiveActorDamageImpl(uint16_t actorId, float damage, int weapon, int bodyPart);
    void ResetSurfingImpl();
};
#pragma pack(pop)
VALIDATE_OFFSET(CLocalPlayer, m_incarData, 0x004);
VALIDATE_OFFSET(CLocalPlayer, m_aimData, 0x043);
VALIDATE_OFFSET(CLocalPlayer, m_trailerData, 0x062);
VALIDATE_OFFSET(CLocalPlayer, m_onfootData, 0x098);
VALIDATE_OFFSET(CLocalPlayer, m_passengerData, 0x0DC);
VALIDATE_OFFSET(CLocalPlayer, m_bIsActive, 0x0F4);
VALIDATE_OFFSET(CLocalPlayer, m_nCurrentVehicle, 0x0FC);
VALIDATE_OFFSET(CLocalPlayer, m_bIsSpectating, 0x108);
VALIDATE_OFFSET(CLocalPlayer, m_cameraTarget, 0x11F);
VALIDATE_OFFSET(CLocalPlayer, m_vecFollowOffset, 0x12B);
VALIDATE_OFFSET(CLocalPlayer, m_damageVehicleId, 0x318);
VALIDATE_SIZE(CLocalPlayer, 0x324);
VALIDATE_OFFSET(CLocalPlayer, m_lastUpdateTick, 0x10F);
VALIDATE_OFFSET(CLocalPlayer, m_lastStatsUpdate, 0x11B);
VALIDATE_OFFSET(CLocalPlayer, m_byteTeam, 0x10C);
VALIDATE_OFFSET(CLocalPlayer, m_dwUnk137, 0x137);
VALIDATE_OFFSET(CLocalPlayer, m_bClassAccepted, 0x143);
VALIDATE_OFFSET(CLocalPlayer, m_spawnInfo, 0x14F);
VALIDATE_OFFSET(CLocalPlayer, m_bHasSpawnInfo, 0x17D);
VALIDATE_OFFSET(CLocalPlayer, m_nUnk2DA, 0x2DA);
VALIDATE_OFFSET(CLocalPlayer, m_nUnk2F6, 0x2F6);
VALIDATE_OFFSET(CLocalPlayer, m_iSelectedClass, 0x2FE);
VALIDATE_OFFSET(CLocalPlayer, m_bClassSelectionActive, 0x306);
VALIDATE_OFFSET(CLocalPlayer, m_byteCurrentInterior, 0x1CF);
VALIDATE_OFFSET(CLocalPlayer, m_bInRCMode, 0x1D0);
VALIDATE_OFFSET(CLocalPlayer, m_bClassSelectionRequested, 0x2FA);
VALIDATE_OFFSET(CLocalPlayer, m_nZoneNamesTick, 0x30A);
VALIDATE_OFFSET(CLocalPlayer, m_byteSpectateType, 0x30F);
VALIDATE_OFFSET(CLocalPlayer, m_bSpectateProcessed, 0x314);
VALIDATE_OFFSET(CLocalPlayer, m_dwAnimation, 0x100);
VALIDATE_OFFSET(CLocalPlayer, m_lastAimSync, 0x117);
VALIDATE_OFFSET(CLocalPlayer, m_lastSendTick, 0x13F);
VALIDATE_OFFSET(CLocalPlayer, m_lastWeaponsUpdate, 0x181);
VALIDATE_OFFSET(CLocalPlayer, m_lastSlotAmmo, 0x197);
VALIDATE_OFFSET(CLocalPlayer, m_bPassengerDriveBy, 0x1CB);
VALIDATE_OFFSET(CLocalPlayer, m_surfVehicleId, 0x2D4);
VALIDATE_OFFSET(CLocalPlayer, m_nSurfingMode, 0x2E2);
VALIDATE_OFFSET(CLocalPlayer, m_vecSurfOffset, 0x2E6);
