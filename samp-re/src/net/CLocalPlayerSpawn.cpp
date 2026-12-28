// CLocalPlayer: spawn, death, class selection.
#include "CLocalPlayer.h"
#include "CNetGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../raknet/BitStream.h"
#include "../game/CGame.h"
#include "../gui/CDialog.h"
#include "../gui/CInput.h"
#include "../dxut/DXUT.h"
#include <cstring>

using namespace raknet;

namespace {
RakClientInterface* Rak() { return samp::pNetGame()->m_pRakClient; }

// Outgoing RPCs: the ID is passed by pointer (RakNet 2.x).
int g_rpcSpawn        = 52;   // [v] 0x100E5810
int g_rpcDeath        = 53;   // [v] 0x100E58E0
int g_rpcRequestClass = 128;  // [v] 0x100E58E4
int g_rpcRequestSpawn = 129;  // [v] 0x100E580C

inline constexpr int kSoundClassNext = 0x41C; // [v]
inline constexpr int kSoundClassPrev = 0x41D; // [v]

dxut::CDXUTDialog* ClassDialog() { return samp::Var<dxut::CDXUTDialog*>(samp::addr::pClassSelectionDialog); }
} // namespace

void InjectLocalPlayerSpawnHooks() {
    RH_METHOD("CLocalPlayer::CLocalPlayer",               0x10004A80, &CLocalPlayer::Construct);
    RH_METHOD("CLocalPlayer::Spawn",                      0x10003AD0, &CLocalPlayer::Spawn);
    RH_METHOD("CLocalPlayer::SetSpawnInfo",               0x10003AA0, &CLocalPlayer::SetSpawnInfo);
    RH_METHOD("CLocalPlayer::SetUnk2DA",                  0x100035E0, &CLocalPlayer::SetUnk2DA);
    RH_METHOD("CLocalPlayer::SetSpectating",              0x10004010, &CLocalPlayer::SetSpectating);
    RH_METHOD("CLocalPlayer::ReturnToClassSelection",     0x10003EF0, &CLocalPlayer::ReturnToClassSelection);
    RH_METHOD("CLocalPlayer::HandleClassSelectionOutcome",0x10003F40, &CLocalPlayer::HandleClassSelectionOutcome);
    RH_METHOD("CLocalPlayer::RequestClass",               0x100056E0, &CLocalPlayer::RequestClass);
    RH_METHOD("CLocalPlayer::RequestSpawn",               0x10003A20, &CLocalPlayer::RequestSpawn);
    RH_METHOD("CLocalPlayer::SendRequestSpawn",           0x10003ED0, &CLocalPlayer::SendRequestSpawn);
    RH_METHOD("CLocalPlayer::SendWastedNotification",     0x10005620, &CLocalPlayer::SendWastedNotification);
    RH_METHOD("CLocalPlayer::NextClass",                  0x10005DF0, &CLocalPlayer::NextClass);
    RH_METHOD("CLocalPlayer::PrevClass",                  0x10005E80, &CLocalPlayer::PrevClass);
    RH_METHOD("CLocalPlayer::ProcessClassSelection",      0x10005F00, &CLocalPlayer::ProcessClassSelection);
}

// 0x10004A80: CLocalPlayer::CLocalPlayer. CPlayerPool::CPlayerPool allocates the memory.
CLocalPlayer* CLocalPlayer::Construct() {
    m_lastClassArrowTick = GetTickCount();
    m_dwUnk137 = GetTickCount();
    m_dwUnk13B = GetTickCount();
    m_bInRCMode = 0;
    m_nSurfingMode = 0;
    m_dwUnk2D6 = GetTickCount();
    m_nUnk2F6 = 0;
    m_pPed = samp::pGame()->FindPlayerPed();
    m_bIsActive = 0;
    m_bIsWasted = 0;
    m_wUnk10D = 0;
    m_nZoneNamesTick = 0;
    m_lastUpdateTick = GetTickCount();
    m_lastSpectatorSync = GetTickCount();
    m_lastSendTick = GetTickCount();
    m_lastAimSync = m_lastUpdateTick;
    m_lastStatsUpdate = m_lastUpdateTick;
    m_bIsSpectating = 0;
    m_byteSpectateType = 0;
    m_nSpectateID = 0xFFFFFFFF;
    m_bClassSelectionActive = 0;
    Unk_10002E70();
    for (int i = 0; i < 13; ++i) {
        m_lastSlotWeapon[i] = 0;
        m_lastSlotAmmo[i] = 0;
    }
    m_byteTeam = 0xFF;
    return this;
}

// 0x10003AA0 — RPC SetSpawnInfo.
void CLocalPlayer::SetSpawnInfo(PLAYER_SPAWN_INFO* info) {
    std::memcpy(&m_spawnInfo, info, sizeof(PLAYER_SPAWN_INFO));
    m_bHasSpawnInfo = 1;
}

// 0x100035E0
void CLocalPlayer::SetUnk2DA(int a, int b) {
    m_nUnk2DA = a;
    m_nUnk2DE = b;
}

// 0x10003AD0: spawns the player using m_spawnInfo and tells the server (RPC 52).
int CLocalPlayer::Spawn() {
    if (!m_bHasSpawnInfo) return 0;
    CGame* game = samp::pGame();

    if (m_bClassSelectionActive == 1) {
        m_bClassSelectionActive = 0;
        if (dxut::CDXUTDialog* dlg = ClassDialog()) dlg->m_bVisible = false;
        game->Unk_1009FFE0(0, 0);
    }
    CCamera* cam = game->m_pCamera;
    cam->Unk_1009D120();
    cam->Unk_1009D030();
    game->Unk_100A1680(1);
    m_pPed->Unk_100ABF00(1);

    int& skipReset = samp::Var<int>(samp::addr::bSkipSpawnReset);
    if (skipReset == 0) m_pPed->Unk_100AB340();
    else skipReset = 0;

    game->Unk_100A0510(m_spawnInfo.vecPos.X, m_spawnInfo.vecPos.Y);
    if (m_pPed->IsCuffed()) m_pPed->Unk_100AC670(0);
    m_pPed->SetInitialState(&m_spawnInfo.vecPos, m_spawnInfo.fRotation);
    m_pPed->SetModelIndex(m_spawnInfo.iSkin);
    m_pPed->Unk_100AB780();
    m_pPed->Unk_100ACFF0();
    Unk_100030C0(0);

    m_nSurfingMode = 0;
    m_vecSurfOffset = {0, 0, 0};
    m_surfVehicleId = 0xFFFF;
    m_nUnk2DA = 0;
    m_nUnk2DE = 0;

    for (int i = 2; i >= 0; --i)                          // weapons are given from last to first, same as in the original
        if (m_spawnInfo.iSpawnWeapons[i] != -1)
            m_pPed->GiveWeapon(m_spawnInfo.iSpawnWeapons[i], m_spawnInfo.iSpawnWeaponsAmmo[i]);

    game->Unk_100A0500();

    // Patches gta_sa.exe: 0x50AC20 = ret 8 (C2 08 00).
    game::orig::UnprotectMemory(0x50AC20, 3);
    auto* patch = reinterpret_cast<volatile uint8_t*>(0x50AC20);
    patch[0] = 0xC2;
    patch[1] = 0x08;
    patch[2] = 0x00;

    m_pPed->Unk_1009E930(m_spawnInfo.vecPos.X, m_spawnInfo.vecPos.Y, m_spawnInfo.vecPos.Z + 0.5f);
    m_pPed->SetRotation(m_spawnInfo.fRotation);
    m_bIsWasted = 0;
    m_bIsActive = 1;
    m_bWaitingForSpawnReply = 0;

    BitStream bs;
    Rak()->RPC(&g_rpcSpawn, &bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
    m_nZoneNamesTick = static_cast<int>(GetTickCount() + 1000);
    return 1;
}

// 0x10004010: RPC TogglePlayerSpectating; leaving spectator mode respawns the player.
void CLocalPlayer::SetSpectating(int spectating) {
    if (m_bIsSpectating && !m_bClassSelectionRequested) {
        if (!spectating) Spawn();
    } else if (m_bClassSelectionRequested && !spectating) {
        m_bIsActive = 0;
        m_bHasSpawnInfo = 0;
    }
    m_bIsSpectating = spectating;
    m_byteSpectateType = 0;
    m_bSpectateProcessed = 0;
    m_nSpectateID = 0xFFFFFFFF;
}

// 0x10003EF0: after a death without an accepted class: back to the selection screen.
void CLocalPlayer::ReturnToClassSelection() {
    m_bClassAccepted = 0;
    if (m_pPed) {
        m_pPed->Unk_100AB340();
        m_pPed->SetHealth(100.0f);
        m_pPed->Unk_100ABF00(0);
    }
    m_classSelectionStart = GetTickCount();
    m_lastClassArrowTick = GetTickCount();
}

// 0x10003F40: the server's reply to RequestClass (RPC 128).
void CLocalPlayer::HandleClassSelectionOutcome(int accepted) {
    if (accepted) {
        if (m_pPed) {
            m_pPed->Unk_100AB780();
            m_pPed->SetModelIndex(m_spawnInfo.iSkin);
        }
        m_bClassAccepted = 1;
    }
}

// 0x100056E0 — RPC RequestClass (128).
void CLocalPlayer::RequestClass(int classId) {
    BitStream bs;
    bs.Write(classId);
    Rak()->RPC(&g_rpcRequestClass, &bs, HIGH_PRIORITY, RELIABLE, 0, false);
}

// 0x10003A20 — RPC RequestSpawn (129).
void CLocalPlayer::RequestSpawn() {
    BitStream bs;
    Rak()->RPC(&g_rpcRequestSpawn, &bs, HIGH_PRIORITY, RELIABLE, 0, false);
}

// 0x10003ED0
void CLocalPlayer::SendRequestSpawn() {
    if (m_bClassSelectionActive) {
        RequestSpawn();
        m_bWaitingForSpawnReply = 1;
    }
}

// 0x10005620: RPC Death (53): reason and killer.
void CLocalPlayer::SendWastedNotification() {
    BitStream bs;
    uint16_t killerId = 0;
    const uint8_t reason = m_pPed->GetDeathInfo(&killerId);
    bs.Write(reason);
    bs.Write(killerId);
    Rak()->RPC(&g_rpcDeath, &bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x10005DF0: right arrow on the class selection screen.
void CLocalPlayer::NextClass() {
    if (!m_bClassSelectionActive) return;
    m_bClassAccepted = 0;
    MATRIX4X4 mat;
    m_pPed->GetMatrix(&mat);
    if (m_iSelectedClass == samp::pNetGame()->m_pSettings->m_iClassesAvailable - 1) m_iSelectedClass = 0;
    else ++m_iSelectedClass;
    samp::pGame()->m_pAudio->PlaySound(kSoundClassNext, mat.pos.X, mat.pos.Y, mat.pos.Z);
    RequestClass(m_iSelectedClass);
}

// 0x10005E80: left arrow.
void CLocalPlayer::PrevClass() {
    if (!m_bClassSelectionActive) return;
    m_bClassAccepted = 0;
    MATRIX4X4 mat;
    m_pPed->GetMatrix(&mat);
    int cls = m_iSelectedClass;
    if (cls == 0) cls = samp::pNetGame()->m_pSettings->m_iClassesAvailable;
    m_iSelectedClass = cls - 1;
    samp::pGame()->m_pAudio->PlaySound(kSoundClassPrev, mat.pos.X, mat.pos.Y, mat.pos.Z);
    RequestClass(m_iSelectedClass);
}

// 0x10005F00: class selection screen: shows the panel, arrows, Shift to spawn.
void CLocalPlayer::ProcessClassSelection() {
    CGame* game = samp::pGame();
    if (!game->Unk_100A0210()) {
        game->Unk_100A1680(0);
        game->Unk_1009FFE0(2, 0);
    }
    CDialog* dialog = samp::pDialog();
    if (dialog && dialog->m_bIsActive) return;

    if (!m_bClassSelectionActive) {
        dxut::CDXUTDialog* dlg = ClassDialog();          // no null check, same as in the original
        dlg->m_bVisible = true;
        RECT rc;
        GetClientRect(game::orig::GetGameWindow(), &rc);
        dlg->m_y = rc.bottom - dlg->m_height - 50;
        dlg->m_x = rc.right / 2 - dlg->m_width / 2;
        m_bClassSelectionActive = 1;
        RequestClass(m_iSelectedClass);
        return;
    }

    if (GetTickCount() - m_classSelectionStart < 2000) return;
    if (!m_bWaitingForSpawnReply) {
        if (!m_bClassAccepted) return;
        if (GetAsyncKeyState(VK_SHIFT) < 0 && !samp::pInput()->m_bEnabled) {
            SendRequestSpawn();
            return;
        }
    }
    if (m_bClassAccepted) {
        const uint32_t sinceArrow = GetTickCount() - m_lastClassArrowTick;
        if (GetAsyncKeyState(VK_LEFT) < 0 && sinceArrow > 250) {
            m_lastClassArrowTick = GetTickCount();
            PrevClass();
            return;
        }
        if (GetAsyncKeyState(VK_RIGHT) < 0 && sinceArrow > 250) {
            m_lastClassArrowTick = GetTickCount();
            NextClass();
        }
    }
}
