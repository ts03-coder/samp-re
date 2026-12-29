// CNetGame: the core of the client's networking. The address of the original function is given above
// each one.
#include "../core/SehFilter.h"
#include "CNetGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../core/CConfig.h"
#include "../core/Watchdog.h"
#include "../raknet/BitStream.h"
#include "../gui/CChat.h"
#include "../gui/CDownloadWindow.h"
#include "../audio/CAudioStream.h"
#include "../game/CGame.h"
#include "CDownloader.h"
#include <bit>
#include <cstring>

using namespace raknet;
using samp::pChat;
using samp::pGame;

namespace {
inline float F(uint32_t bits) { return std::bit_cast<float>(bits); } // exact constants from the original

// The frame counters of UpdatePlayers live in the original's .data.
int& VehiclePoolTick() { return samp::Var<int>(0x101189EC); }
int& PickupPoolTick()  { return samp::Var<int>(0x101189F0); }
uint32_t& LastScoresRequest() { return samp::Var<uint32_t>(0x101189F8); }

// __try/__except around the pools' Process: filter 0x10060270(code, EXCEPTION_POINTERS*, tag)
// prints "Warning(%s): Exception 0x%X at 0x%X" and returns what to do next.
int ExceptionFilter(DWORD code, EXCEPTION_POINTERS* ep, const char* tag) {
    return samp::SehFilter(code, ep, tag);
}
template <typename Pool> void GuardedProcess(Pool* pool, const char* tag) {
    __try {
        pool->Process();
    } __except (ExceptionFilter(GetExceptionCode(), GetExceptionInformation(), tag)) {
    }
}
} // namespace

void CNetGame::InjectHooks() {
    RH_METHOD("CNetGame::CNetGame",               0x1000B5F0, &CNetGame::ConstructImpl);
    RH_METHOD("CNetGame::~CNetGame",              0x10009510, &CNetGame::Destruct);
    RH_METHOD("CNetGame::InitPools",              0x100081D0, &CNetGame::InitPools);
    RH_METHOD("CNetGame::Process",                0x1000B270, &CNetGame::Process);
    RH_METHOD("CNetGame::UpdateNetwork",          0x1000AF20, &CNetGame::UpdateNetwork);
    RH_METHOD("CNetGame::UpdateConnecting",       0x100085D0, &CNetGame::UpdateConnecting);
    RH_METHOD("CNetGame::UpdatePlayers",          0x100087B0, &CNetGame::UpdatePlayers);
    RH_METHOD("CNetGame::ProcessConnectingScene", 0x10008640, &CNetGame::ProcessConnectingScene);
    RH_METHOD("CNetGame::ProcessModelsLoading",   0x100086F0, &CNetGame::ProcessModelsLoading);
    RH_METHOD("CNetGame::Packet_AuthKey",         0x10009D90, &CNetGame::Packet_AuthKey);
    RH_METHOD("CNetGame::Packet_DisconnectionNotification", 0x10008A70, &CNetGame::Packet_DisconnectionNotification);
    RH_METHOD("CNetGame::Packet_ConnectionLost",  0x1000A990, &CNetGame::Packet_ConnectionLost);
    RH_METHOD("CNetGame::Packet_ConnectionSucceeded", 0x1000AA20, &CNetGame::Packet_ConnectionSucceeded);
    RH_METHOD("CNetGame::ShutdownForRestart",     0x1000A1E0, &CNetGame::ShutdownForRestart);
    RH_METHOD("CNetGame::ResetPools",             0x1000A190, &CNetGame::ResetPools);
    RH_METHOD("CNetGame::ResetVehiclePool",       0x10008D10, &CNetGame::ResetVehiclePool);
    RH_METHOD("CNetGame::ResetActorPool",         0x10009120, &CNetGame::ResetActorPool);
    RH_METHOD("CNetGame::ResetTextDrawPool",      0x10008DB0, &CNetGame::ResetTextDrawPool);
    RH_METHOD("CNetGame::ResetGangZonePool",      0x10008EF0, &CNetGame::ResetGangZonePool);
    RH_METHOD("CNetGame::ResetLabelPool",         0x10009080, &CNetGame::ResetLabelPool);
    RH_METHOD("CNetGame::ResetPickupPool",        0x10008F90, &CNetGame::ResetPickupPool);
    RH_METHOD("CNetGame::ResetObjectPool",        0x10008E50, &CNetGame::ResetObjectPool);
    RH_METHOD("CNetGame::ResetMenuPool",          0x10008FF0, &CNetGame::ResetMenuPool);
    RH_METHOD("CNetGame::ResetPlayerPool",        0x10008C70, &CNetGame::ResetPlayerPool);
    RH_METHOD("CNetGame::ResetMapIcons",          0x10009F50, &CNetGame::ResetMapIcons);
    RH_METHOD("CNetGame::SetMapIcon",             0x10009F90, &CNetGame::SetMapIcon);
    RH_METHOD("CNetGame::DisableMapIcon",         0x10008C40, &CNetGame::DisableMapIcon);
    RH_METHOD("CNetGame::ResetWorldBounds",       0x10008580, &CNetGame::ResetWorldBounds);
    RH_METHOD("CNetGame::SwitchNametagStatus",    0x10008B20, &CNetGame::SwitchNametagStatus);
    RH_METHOD("CNetGame::RequestScoresAndPings",  0x10008BA0, &CNetGame::RequestScoresAndPings);
    RH_METHOD("CNetGame::GetMenuPool",            0x10008180, &CNetGame::GetMenuPoolImpl);
}

// ============================================================================
// Startup and shutdown
// ============================================================================

// 0x1000B5F0: CNetGame::CNetGame(host, port, nick, pass). InitSamp allocates the memory: operator new(0x3E2).
CNetGame* CNetGame::ConstructImpl(const char* host, int port, const char* nick, const char* pass) {
    m_pSettings = static_cast<NetGameSettings*>(samp::crt::Calloc(1, sizeof(NetGameSettings)));
    std::memset(m_szHostname, 0, 256);
    std::memset(m_szHostAddress, 0, 256);
    std::memcpy(m_szHostname, "SA-MP", 6);
    std::strncpy(m_szHostAddress, host, sizeof(m_szHostAddress));
    m_nPort = port;
    m_pRakClient = orig::GetRakClientInterface();
    InitPools();
    m_pPools->m_pPlayer->m_localPlayerName.assign(nick, std::strlen(nick));
    orig::InitEncryption(static_cast<uint16_t>(port));
    orig::RegisterCoreRPCs(m_pRakClient);
    orig::RegisterScriptRPCs(m_pRakClient);
    m_pRakClient->SetPassword(pass);
    std::memset(m_aMapIcons, 0, sizeof(m_aMapIcons));
    pGame()->Unk_100A0D30(0);
    pGame()->Unk_100A0DF0(0);

    NetGameSettings* s = m_pSettings;
    s->m_nDeadDropMoney        = 0;
    s->m_iClassesAvailable     = 0;
    s->m_bNoNametagsBehindWalls = 1;
    s->m_bHoldTime             = 1;
    s->m_bUseCJWalk            = 0;
    s->m_bDisableEnterExits    = 0;
    s->m_bZoneNames            = 0;
    s->m_bInstagib             = 0;
    s->m_fNameTagsDrawDist     = F(0x42700000); // 60.0
    s->m_bFriendlyFire         = 1;
    s->m_nWorldTimeHour        = 12;
    s->m_nWorldTimeMinute      = 0;
    s->m_nWeather              = 1;
    s->m_fGravity              = F(0x3C03126F); // 0.008

    m_bNametagStatus = 1;
    if (samp::pConfig() && samp::pConfig()->GetIntValue("nonametagstatus"))
        m_bNametagStatus = 0;
    m_bDisableCollision   = 0;
    m_bUpdateCameraTarget = 0;
    m_lastConnectAttempt  = GetTickCount();
    m_nGameState          = GAMESTATE_WAIT_CONNECT;
    m_bLanMode            = 0;
    m_bModelsLoading      = 0;
    if (pChat()) pChat()->AddInfoMessage("{FFFFFF}SA-MP {B9C9BF}0.3.7-R3 {FFFFFF}Started");
    return this;
}

// 0x10009510: CNetGame::~CNetGame. The caller frees the object itself (operator delete).
void CNetGame::Destruct() {
    m_pRakClient->Disconnect(0, 0);
    orig::UnregisterCoreRPCs(m_pRakClient);
    orig::UnregisterScriptRPCs(m_pRakClient);
    orig::DestroyRakClientInterface(m_pRakClient);

    // Same order as in the original.
    for (const PoolDesc* d : {&pooldesc::Player, &pooldesc::Vehicle, &pooldesc::Actor, &pooldesc::TextDraw,
                              &pooldesc::GangZone, &pooldesc::Label, &pooldesc::Pickup, &pooldesc::Object,
                              &pooldesc::Menu})
        DestroyPool(*d);

    if (m_pPools)    { samp::crt::Free(m_pPools);    m_pPools = nullptr; }
    if (m_pSettings) { samp::crt::Free(m_pSettings); m_pSettings = nullptr; }
}

void CNetGame::DestroyPool(const PoolDesc& d) {
    auto& slot = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(m_pPools) + d.offset);
    if (slot) {
        samp::Thiscall<void>(d.dtor, slot);
        samp::crt::Free(slot);
        slot = nullptr;
    }
}

void CNetGame::RecreatePool(const PoolDesc& d, bool destroyOld) {
    auto& slot = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(m_pPools) + d.offset);
    if (destroyOld && slot) {
        samp::Thiscall<void>(d.dtor, slot);
        samp::crt::Delete(slot);
    }
    void* mem = samp::crt::New(d.size);
    slot = mem ? samp::Thiscall<void*>(d.ctor, mem) : nullptr;
}

// 0x100081D0
void CNetGame::InitPools() {
    m_pPools = static_cast<NetGamePools*>(samp::crt::Calloc(1, sizeof(NetGamePools)));
    // Created in the same order as in the original (the constructors may have side effects).
    for (const PoolDesc* d : {&pooldesc::Object, &pooldesc::Menu, &pooldesc::Label, &pooldesc::TextDraw,
                              &pooldesc::GangZone, &pooldesc::Player, &pooldesc::Vehicle, &pooldesc::Pickup,
                              &pooldesc::Actor})
        RecreatePool(*d, false);
}

// ============================================================================
// Game loop
// ============================================================================

// 0x1000B270
void CNetGame::Process() {
    samp::watchdog::Tick();
    const int tick0 = samp::watchdog::Counter(true);

    UpdateNetwork();

    if (m_pSettings->m_bHoldTime)
        pGame()->SetWorldTime(m_pSettings->m_nWorldTimeHour, m_pSettings->m_nWorldTimeMinute);
    pGame()->Unk_100A1170();

    if (m_nGameState == GAMESTATE_CONNECTED) {
        CDownloader* dl = samp::pDownloader();
        if (dl && !dl->m_bFinished) {
            dl->Process();
            ProcessModelsLoading();
        } else {
            CDownloadWindow* dw = samp::pDownloadWindow();
            if (dw && dw->m_bEnabled) dw->Hide();
            UpdatePlayers();
        }
    } else {
        ProcessConnectingScene();
    }

    if (m_nGameState == GAMESTATE_WAIT_CONNECT)
        UpdateConnecting();

    // Watchdog: Reapply() always returns 0x45, so _exit is never reached (see core/Watchdog.h).
    if (samp::watchdog::Counter(false) - tick0 < 1 && samp::watchdog::Reapply(0x45) != 0x45)
        samp::crt::Exit(0);
    if (samp::watchdog::FirstRunFlag() == 0x45 && samp::watchdog::Reapply(0x4D) != 0x45)
        samp::crt::Exit(0);
}

// 0x100085D0: tries to connect again every 3 s.
void CNetGame::UpdateConnecting() {
    if (GetTickCount() - m_lastConnectAttempt > 3000) {
        if (pChat()) pChat()->AddInfoMessage("Connecting to %s:%d...", m_szHostAddress, m_nPort);
        m_pRakClient->Connect(m_szHostAddress, static_cast<uint16_t>(m_nPort), 0, 0, 2);
        m_lastConnectAttempt = GetTickCount();
        m_nGameState = GAMESTATE_CONNECTING;
    }
}

// 0x1000AF20: receives packets and dispatches them (jump table 0x1000B0D4/0x1000B088).
void CNetGame::UpdateNetwork() {
    while (Packet* pkt = m_pRakClient->Receive()) {
        uint8_t id = pkt->data[0];
        if (id == ID_TIMESTAMP) id = pkt->data[5]; // 1 byte of ID + 4 bytes of time

        switch (id) {
        case ID_PLAYER_SYNC:     Packet_PlayerSync(pkt); break;
        case ID_VEHICLE_SYNC:    Packet_VehicleSync(pkt); break;
        case ID_PASSENGER_SYNC:  Packet_PassengerSync(pkt); break;
        case ID_BULLET_SYNC:     Packet_BulletSync(pkt); break;
        case ID_AIM_SYNC:        Packet_AimSync(pkt); break;
        case ID_TRAILER_SYNC:    Packet_TrailerSync(pkt); break;
        case ID_UNOCCUPIED_SYNC: Packet_UnoccupiedSync(pkt); break;
        case ID_MARKERS_SYNC:    Packet_MarkersSync(pkt); break;
        case ID_AUTH_KEY:        Packet_AuthKey(pkt); break;
        case ID_CONNECTION_BANNED:
            pChat()->AddInfoMessage("You are banned from this server.");
            break;
        case ID_FAILED_INITIALIZE_ENCRIPTION:
            pChat()->AddInfoMessage("Failed to initialize encryption.");
            break;
        case ID_NO_FREE_INCOMING_CONNECTIONS:
            pChat()->AddInfoMessage("The server is full. Retrying...");
            m_nGameState = GAMESTATE_WAIT_CONNECT;
            break;
        case ID_DISCONNECTION_NOTIFICATION:  Packet_DisconnectionNotification(pkt); break;
        case ID_CONNECTION_LOST:             Packet_ConnectionLost(pkt); break;
        case ID_INVALID_PASSWORD:
            pChat()->AddInfoMessage("Wrong server password.");
            m_pRakClient->Disconnect(0, 0);
            break;
        case ID_CONNECTION_ATTEMPT_FAILED:
            pChat()->AddInfoMessage("The server didn't respond. Retrying..");
            m_nGameState = GAMESTATE_WAIT_CONNECT;
            break;
        case ID_CONNECTION_REQUEST_ACCEPTED: Packet_ConnectionSucceeded(pkt); break;
        default: break;
        }
        m_pRakClient->DeallocatePacket(pkt);
    }
}

// 0x100087B0: processes the pools while connected.
void CNetGame::UpdatePlayers() {
    if (m_bModelsLoading) {
        if (orig::GetTime() - m_modelsLoadingStart <= 1000) return;
        m_bModelsLoading = 0;
        if (m_pPools->m_pPlayer->m_pLocalPlayer->m_bIsActive) {
            pGame()->FindPlayerPed()->Unk_100ABF00(1);
            pGame()->FindPlayerPed()->Unk_1009EF20(1);
            pGame()->FindPlayerPed()->Unk_1009EF70(1);
        }
    }

    if (m_pSettings->m_bDisableEnterExits) {
        if (CPlayerPed* ped = pGame()->FindPlayerPed(); ped && !ped->Unk_100ADAA0()) {
            if (ped->Unk_100ADA50()[0] != '\0') ped->Unk_100ADA70("");
        }
    }

    if (m_pPools->m_pPlayer) m_pPools->m_pPlayer->Process();

    if (m_pPools->m_pVehicle && VehiclePoolTick() > 2) {
        GuardedProcess(m_pPools->m_pVehicle, "s004");
        VehiclePoolTick() = 0;
    } else {
        ++VehiclePoolTick();
    }

    if (m_pPools->m_pPickup && PickupPoolTick() > 5) {
        GuardedProcess(m_pPools->m_pPickup, "s005");
        PickupPoolTick() = 0;
    } else {
        ++PickupPoolTick();
    }

    if (m_pPools->m_pMenu)
        GuardedProcess(m_pPools->m_pMenu, "s006");
}

// 0x10008640: until we connect: player and camera above Los Santos.
void CNetGame::ProcessConnectingScene() {
    if (pGame()->FindPlayerPed()->Unk_100AB5E0())
        pGame()->FindPlayerPed()->Unk_100ABCE0(F(0x4488ACCD), F(0xC4FE9000), F(0x42A56BD4)); // 1093.4, -2036.5, 82.7
    else
        pGame()->FindPlayerPed()->Unk_1009E930(F(0x448DA19D), F(0xC4FECCE9), F(0x428A3333)); // 1133.05, -2038.4, 69.1
    pGame()->m_pCamera->SetPosition(F(0x4488A000), F(0xC4FE8000), F(0x42B40000), 0.0f, 0.0f, 0.0f); // 1093, -2036, 90
    pGame()->m_pCamera->LookAt(F(0x43C00000), F(0xC4C2A000), F(0x41A00000), 2);                   // 384, -1557, 20
    pGame()->Unk_100A0430(1);
    pGame()->Unk_100A1680(0);
}

// 0x100086F0: while models are downloading: freezes the player (UpdatePlayers unfreezes them after 1 s).
void CNetGame::ProcessModelsLoading() {
    CDownloader* dl = samp::pDownloader();
    if (dl && !m_bModelsLoading && m_pPools->m_pPlayer->m_pLocalPlayer->m_bIsActive && dl->m_nUnk217) {
        if (dl->Unk_1000CB00() > 0) {
            m_bModelsLoading = 1;
            pGame()->FindPlayerPed()->Unk_100ABF00(0);
            pGame()->FindPlayerPed()->Unk_1009EF20(0);
            pGame()->FindPlayerPed()->Unk_1009EF70(0);
            pGame()->m_pCamera->Unk_1009D030();
        }
    }
    pGame()->Unk_100A1680(0);
    if (m_bModelsLoading) m_modelsLoadingStart = orig::GetTime();
}

// ============================================================================
// Packet handlers
// ============================================================================

// 0x10009D90: ID_AUTH_KEY: challenge/response with the client key.
void CNetGame::Packet_AuthKey(Packet* pkt) {
    BitStream bsIn(pkt->data, pkt->length, false);
    if (m_nGameState < 1 || m_nGameState > 6) return;

    uint8_t packetId = 0, keyLen = 0;
    bsIn.ReadBits(&packetId, 8);
    bsIn.ReadBits(&keyLen, 8);
    char key[260];
    bsIn.Read(key, keyLen);
    key[keyLen] = '\0';

    char response[256];
    orig::GenerateAuthKeyResponse(response, key);
    const uint8_t respLen = static_cast<uint8_t>(std::strlen(response));

    BitStream bsOut;
    const uint8_t outId = ID_AUTH_KEY;
    bsOut.Write(outId);
    bsOut.Write(respLen);
    bsOut.Write(response, respLen);
    m_pRakClient->Send(&bsOut, SYSTEM_PRIORITY, RELIABLE, 0);
}

// 0x10008A70 — ID_DISCONNECTION_NOTIFICATION
void CNetGame::Packet_DisconnectionNotification(Packet*) {
    pChat()->AddInfoMessage("Server closed the connection.");
    if (samp::pAudioStream()) samp::pAudioStream()->Stop(true);
    m_pRakClient->Disconnect(2000, 0);
}

// 0x1000A990 — ID_CONNECTION_LOST
void CNetGame::Packet_ConnectionLost(Packet*) {
    if (m_pRakClient) m_pRakClient->Disconnect(0, 0);
    pChat()->AddInfoMessage("Lost connection to the server. Reconnecting..");
    ShutdownForRestart();
    if (m_pPools->m_pPlayer) {
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            CPlayerPool* pool = m_pPools->m_pPlayer;
            if (pool->m_bNotEmpty[i]) pool->Delete(static_cast<uint16_t>(i), 0);
        }
    }
    if (samp::pAudioStream()) samp::pAudioStream()->Stop(true);
    m_nGameState = GAMESTATE_WAIT_CONNECT;
}

// 0x1000AA20: ID_CONNECTION_REQUEST_ACCEPTED: sends RPC ClientJoin.
void CNetGame::Packet_ConnectionSucceeded(Packet* pkt) {
    BitStream bsIn(pkt->data, pkt->length, true);
    char gpci[0x200] = {};

    uint8_t  packetId = 0;
    uint32_t binaryAddress = 0, port = 0, playerId = 0, challenge = 0;
    bsIn.ReadBits(&packetId, 8);
    bsIn.ReadBits(&binaryAddress, 32);
    bsIn.ReadBits(&port, 16);
    bsIn.ReadBits(&playerId, 16);     // unused in the original: the ID comes in RPC InitGame
    bsIn.ReadBits(&challenge, 32);
    challenge ^= 0xFD9;

    if (pChat()) pChat()->AddInfoMessage("Connected. Joining the game...");
    m_nGameState = GAMESTATE_AWAIT_JOIN;

    const uint8_t nameLen = static_cast<uint8_t>(std::strlen(m_pPools->m_pPlayer->m_localPlayerName.c_str()));

    BitStream bs;
    const uint32_t netVersion = 0xFD9;            // 4057 is the protocol version of 0.3.7
    bs.Write(netVersion);
    const uint8_t modded = 1;
    bs.Write(modded);
    bs.Write(nameLen);
    bs.Write(m_pPools->m_pPlayer->m_localPlayerName.c_str(), nameLen);
    bs.Write(challenge);                          // reply to the challenge

    orig::GenerateGPCI(gpci, reinterpret_cast<const char*>(0xC9236C), 0x3E9);
    const uint8_t gpciLen = static_cast<uint8_t>(std::strlen(gpci));
    bs.Write(gpciLen);
    bs.Write(gpci, gpciLen);

    const uint8_t verLen = 8;
    bs.Write(verLen);
    bs.Write("0.3.7-R3", 8);
    bs.Write(challenge);

    static int rpcClientJoin = RPC_ClientJoin;
    m_pRakClient->RPC(&rpcClientJoin, &bs, HIGH_PRIORITY, RELIABLE, 0, false);
}

// ============================================================================
// Restart and pools
// ============================================================================

// 0x1000A1E0: GameModeRestart / connection lost.
void CNetGame::ShutdownForRestart() {
    for (uint16_t i = 0; i < MAX_PLAYERS; ++i) {
        CPlayerInfo* info = m_pPools->m_pPlayer->m_pObject[i];
        if (info && info->m_pPlayer) {
            info->m_pPlayer->m_byteTeam = 0xFF;
            info->m_pPlayer->Unk_10015A50();
        }
    }
    m_pPools->m_pPlayer->m_pLocalPlayer->Unk_10002E70();
    m_pPools->m_pPlayer->m_pLocalPlayer->SetSpectating(0);
    game::orig::MaxLocalWeaponSkills();
    m_nGameState = GAMESTATE_RESTARTING;
    m_pPools->m_pPlayer->Unk_10013790();
    m_pPools->m_pPlayer->Process();

    ResetVehiclePool();
    ResetActorPool();
    ResetTextDrawPool();
    ResetGangZonePool();
    ResetLabelPool();
    ResetMapIcons();
    ResetPickupPool();
    ResetObjectPool();
    ResetMenuPool();

    NetGameSettings* s = m_pSettings;
    s->m_bDisableEnterExits    = 0;
    s->m_fNameTagsDrawDist     = F(0x42700000);
    s->m_nWorldTimeHour        = 12;
    s->m_nWorldTimeMinute      = 0;
    s->m_nWeather              = 1;
    s->m_bHoldTime             = 1;
    s->m_bNoNametagsBehindWalls = 1;
    s->m_bUseCJWalk            = 0;
    s->m_fGravity              = F(0x3C03126F);
    s->m_nDeadDropMoney        = 0;

    pGame()->m_bCheckpointEnabled = 0;
    pGame()->m_bRaceCheckpointEnabled = 0;
    pGame()->FindPlayerPed()->Unk_100ACAB0(0, 1);
    pGame()->Unk_100A1990();
    pGame()->FindPlayerPed()->Unk_100AF740();
    pGame()->FindPlayerPed()->Unk_100AB520(0.0f);
    pGame()->Unk_100A0DF0(0);
    s->m_bZoneNames = 0;
    game::orig::ResetPlayerColors();
    pGame()->SetGravity(s->m_fGravity);
    pGame()->Unk_100A0CF0(0);
    pGame()->Unk_100A0D30(0);
    pChat()->AddDebugMessage("The server is restarting..");
}

// 0x1000A190
void CNetGame::ResetPools() {
    ResetVehiclePool();
    ResetActorPool();
    ResetTextDrawPool();
    ResetGangZonePool();
    ResetLabelPool();
    ResetMapIcons();
    ResetPickupPool();
    ResetObjectPool();
    ResetMenuPool();
}

void CNetGame::ResetVehiclePool()  { RecreatePool(pooldesc::Vehicle, true); }  // 0x10008D10
void CNetGame::ResetActorPool()    { RecreatePool(pooldesc::Actor, true); }    // 0x10009120
void CNetGame::ResetTextDrawPool() { RecreatePool(pooldesc::TextDraw, true); } // 0x10008DB0
void CNetGame::ResetGangZonePool() { RecreatePool(pooldesc::GangZone, true); } // 0x10008EF0
void CNetGame::ResetLabelPool()    { RecreatePool(pooldesc::Label, true); }    // 0x10009080
void CNetGame::ResetPickupPool()   { RecreatePool(pooldesc::Pickup, true); }   // 0x10008F90
void CNetGame::ResetObjectPool()   { RecreatePool(pooldesc::Object, true); }   // 0x10008E50
void CNetGame::ResetMenuPool()     { RecreatePool(pooldesc::Menu, true); }     // 0x10008FF0
void CNetGame::ResetPlayerPool()   { RecreatePool(pooldesc::Player, true); }   // 0x10008C70

// ============================================================================
// Map icons
// ============================================================================

// 0x10009F50
void CNetGame::ResetMapIcons() {
    for (uint8_t i = 0; i < 100; ++i) {
        if (m_aMapIcons[i]) {
            game::orig::ScriptCommand(game::orig::kCmd_DisableMarker, m_aMapIcons[i]);
            m_aMapIcons[i] = 0;
        }
    }
}

// 0x10009F90: from RPC SetPlayerMapIcon
void CNetGame::SetMapIcon(uint8_t id, float x, float y, float z, uint8_t type, int color, int style) {
    if (id >= 100) return;
    int& icon = m_aMapIcons[id];
    if (icon) {
        game::orig::ScriptCommand(game::orig::kCmd_DisableMarker, icon);
        icon = 0;
    }
    icon = pGame()->CreateRadarMarkerIcon(type, x, y, z, color, style);
}

// 0x10008C40: from RPC RemovePlayerMapIcon (deletes without checking for 0, same as the original)
void CNetGame::DisableMapIcon(uint8_t id) {
    if (id < 100) {
        game::orig::ScriptCommand(game::orig::kCmd_DisableMarker, m_aMapIcons[id]);
        m_aMapIcons[id] = 0;
    }
}

// ============================================================================
// Misc
// ============================================================================

// 0x10008580: from RPC InitGame
void CNetGame::ResetWorldBounds() {
    if (m_pSettings->m_bManualVehEngine) game::orig::EnableManualEngineAndLights();
    const float hi = F(0x469C4000), lo = F(0xC69C4000); // ±20000
    m_pSettings->m_fWorldBounds[0] = hi;
    m_pSettings->m_fWorldBounds[1] = lo;
    m_pSettings->m_fWorldBounds[2] = hi;
    m_pSettings->m_fWorldBounds[3] = lo;
}

// 0x10008B20: the /nametagstatus command
void CNetGame::SwitchNametagStatus() {
    if (!m_bNametagStatus) {
        pChat()->AddDebugMessage("NameTag Player Status: ON");
        if (samp::pConfig()) samp::pConfig()->SetIntValue("nonametagstatus", 0, 0);
        m_bNametagStatus = 1;
    } else {
        pChat()->AddDebugMessage("NameTag Player Status: OFF");
        if (samp::pConfig()) samp::pConfig()->SetIntValue("nonametagstatus", 1, 0);
        m_bNametagStatus = 0;
    }
}

// 0x10008BA0: called by the scoreboard (TAB), at most every 3 s.
void CNetGame::RequestScoresAndPings() {
    if (GetTickCount() - LastScoresRequest() > 3000) {
        LastScoresRequest() = GetTickCount();
        BitStream bs;
        if (m_pRakClient) {
            static int rpcScores = RPC_UpdateScoresPingsIPs;
            m_pRakClient->RPC(&rpcScores, &bs, HIGH_PRIORITY, RELIABLE, 0, false);
        }
    }
}

// 0x10008180
CMenuPool* CNetGame::GetMenuPoolImpl() {
    return m_pPools->m_pMenu;
}
