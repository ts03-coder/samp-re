// CLocalPlayer::Process (0x10007270, 2137 bytes): the local player's logic for every frame: death and respawn, special actions,
// choosing a branch (spectator / driver / on foot / passenger) and deciding when to send sync data.
#include "CLocalPlayer.h"
#include "CNetGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../gui/CChat.h"
#include "../dxut/DXUT.h"
#include "../game/CGame.h"

namespace {
inline constexpr uint8_t PEDSTATE_IDLE    = 1;
inline constexpr uint8_t PEDSTATE_12      = 12;   // [~] the second "on foot" state
inline constexpr uint8_t PEDSTATE_DRIVING = 50;
inline constexpr uint8_t PEDSTATE_DIE     = 54;
inline constexpr uint8_t PEDSTATE_DEAD    = 55;

void* SampLogo() { return samp::Var<void*>(samp::addr::pSampLogo); }

// Leave RC mode: make the ped visible again.
void LeaveRCMode(CLocalPlayer* lp) {
    if (lp->m_bInRCMode) {
        lp->m_bInRCMode = 0;
        lp->m_pPed->VFunc04();
    }
}
} // namespace

void InjectLocalPlayerProcessHooks() {
    RH_METHOD("CLocalPlayer::Process",           0x10007270, &CLocalPlayer::Process);
    RH_METHOD("CLocalPlayer::HaveKeysChanged",   0x10004150, &CLocalPlayer::HaveKeysChanged);
    RH_METHOD("CLocalPlayer::GetIncarSendRate",  0x10003970, &CLocalPlayer::GetIncarSendRate);
    RH_METHOD("CLocalPlayer::GetOnfootSendRate", 0x100039B0, &CLocalPlayer::GetOnfootSendRate);
}

// 0x10004150: did the keys/analog values change since the last ONFOOT packet.
int CLocalPlayer::HaveKeysChanged(uint16_t keys, uint16_t ud, uint16_t lr) {
    if (keys == m_onfootData.wKeys && ud == m_onfootData.udAnalog && lr == m_onfootData.lrAnalog)
        return 0;
    return 1;
}

// 0x10003970 / 0x100039B0: send interval, ms.
uint32_t CLocalPlayer::GetIncarSendRate() {
    if (!m_pPed) return 1000;
    if (samp::pNetGame()->m_bLanMode) return 15;
    return samp::pGame()->Unk_1009F9E0() + samp::Var<uint32_t>(samp::addr::nIncarSendRate);
}
uint32_t CLocalPlayer::GetOnfootSendRate() {
    if (!m_pPed) return 1000;
    if (samp::pNetGame()->m_bLanMode) return 15;
    return samp::pGame()->Unk_1009F9E0() + samp::Var<uint32_t>(samp::addr::nOnfootSendRate);
}

// 0x10007270
int CLocalPlayer::Process() {
    CNetGame* netGame = samp::pNetGame();
    CGame* game = samp::pGame();

    if (m_bIsActive) {
        if (m_pPed) {
            CPlayerPed* ped = m_pPed;
            samp::Thiscall<void>(0x100704A0, SampLogo(), 0);   // CSampLogo::SetText(nullptr)

            // ---------------- dead ----------------
            if ((!m_bIsWasted && ped->GetPedState() == PEDSTATE_DIE) || ped->Unk_100AB580()) {
                bool deactivate;
                if (m_bIsSpectating) {
                    if (!m_bClassSelectionRequested) { Spawn(); deactivate = false; }
                    else deactivate = true;
                } else {
                    deactivate = m_bClassSelectionRequested != 0;
                }
                if (deactivate) {
                    m_bIsActive = 0;
                    m_bHasSpawnInfo = 0;
                }
                m_bIsSpectating = 0;
                m_byteSpectateType = 0;
                m_nSpectateID = 0xFFFFFFFF;
                m_bSpectateProcessed = 0;

                if (ped->IsDancing())        ped->StopDancing();
                if (ped->IsUsingCellphone()) ped->Unk_100AD7E0(0);
                if (ped->IsPissing())        ped->StopPissing();
                if (ped->GetStuffType())     ped->Unk_100AD370();
                ped->Unk_100AD720(0);
                ped->Unk_100ABF00(1);
                LeaveRCMode(this);

                if (ped->Unk_100AB5E0() && !ped->IsAPassenger()) {
                    SendInCarFullSyncData();
                    CVehiclePool* vp = netGame->m_pPools->m_pVehicle;
                    m_nLastVehicle = vp->FindIDFromGtaPtr(m_pPed->GetGtaVehicle());
                }
                m_pPed->Unk_100AC860();
                SendWastedNotification();
                m_bIsActive = 0;
                m_bIsWasted = 1;
                game->Unk_100A0DF0(0);
                return 1;
            }

            // ---------------- alive ----------------
            uint16_t lr, ud;
            const uint16_t keys = ped->GetKeys(&lr, &ud);
            Unk_100046A0();

            if (ped->IsDancing()) {
                game->Unk_100A1680(0);
                ped->Unk_100AF820();
                if (game::orig::GetPadState()->now.triangle) ped->StopDancing();
            }
            if (ped->IsCuffed())   ped->Unk_100AC690();
            if (ped->IsCarrying()) ped->Unk_100AC600();
            if (ped->HasHandsUp() && game::orig::GetPadState()->now.triangle) ped->Unk_100ABF00(1);
            if ((ped->IsPissing() && game::orig::GetPadState()->now.triangle) || (ped->IsPissing() && ped->Unk_100AB5E0()))
                ped->StopPissing();
            if (ped->GetStuffType()) {
                if (!game::orig::GetPadState()->now.triangle && !ped->Unk_100AB5E0()) ped->Unk_100AD410();
                else ped->Unk_100AD370();
            }
            ped->Unk_100AD560();
            if (ped->Unk_100AB5E0() && ped->IsDancing()) ped->StopDancing();
            ped->Unk_100ADC90();

            if (const uint32_t anim = ped->GetAnimation()) {
                m_dwAnimation = anim;
                m_bUnk104 = 0;
            } else if (m_dwAnimation && m_bUnk104) {
                m_dwAnimation = 0;
            }

            const uint32_t now = GetTickCount();
            uint32_t& camRestore = samp::Var<uint32_t>(samp::addr::dwCameraRestoreTick);
            if (camRestore != 0xFFFFFFFF && now - camRestore > 5000 && !ped->Unk_100AB5E0()) {
                game->m_pCamera->Unk_1009D030();
                camRestore = 0xFFFFFFFF;
            }
            if (static_cast<int>(now) >= m_nZoneNamesTick)
                game->Unk_100A0DF0(netGame->m_pSettings->m_bZoneNames);
            game->Unk_100A17F0();

            if (now - m_lastStatsUpdate > 1000) {
                SendStatsUpdate();
                m_lastStatsUpdate = now;
            }
            SendWeaponsUpdate();

            const uint8_t interior = game->Unk_100A07B0();
            if (interior != m_byteCurrentInterior) Unk_10005780(interior);
            Unk_10004550();

            if (m_bIsSpectating) {
                // ---------------- spectator ----------------
                ProcessSpectating();
                m_bPassengerDriveBy = 0;
            } else if (m_pPed->GetPedState() == PEDSTATE_DRIVING && !m_pPed->IsAPassenger()) {
                // ---------------- driver ----------------
                m_pPed->Unk_100AB880();
                Unk_10002F80();
                Unk_10003E30();
                if (now - m_lastAimSync > 1000) {
                    m_lastAimSync = now;
                    SendAimSyncData();
                }
                CVehiclePool* vp = netGame->m_pPools->m_pVehicle;
                if (vp) m_nCurrentVehicle = vp->FindIDFromGtaPtr(m_pPed->GetGtaVehicle());
                const uint16_t vid = m_nCurrentVehicle;
                // vp can be nullptr; the original calls GetAt anyway.
                CVehicle* veh = samp::Thiscall<CVehicle*>(0x10001110, vp, static_cast<uint32_t>(vid));
                Unk_10005BE0(vid);

                bool checkRC = true;
                if (veh && !m_bInRCMode) {
                    if (veh->Unk_100B7570()) {
                        m_pPed->VFunc08();
                        m_bInRCMode = 1;
                    }
                    checkRC = m_bInRCMode != 0;
                } else if (!veh) {
                    checkRC = m_bInRCMode != 0;
                }
                if (checkRC) {
                    if (!veh) {
                        m_pPed->SetHealth(0.0f);
                        m_pPed->Unk_100AF740();
                    }
                    if (m_bInRCMode && veh && veh->GetHealth() == 0.0f) {
                        m_pPed->SetHealth(0.0f);
                        m_pPed->Unk_100AF740();
                    }
                }

                if (now - m_lastUpdateTick > GetIncarSendRate()) {
                    m_lastUpdateTick = GetTickCount();
                    SendInCarFullSyncData();
                }
                m_bPassengerDriveBy = 0;
            } else if (m_pPed->GetPedState() == PEDSTATE_IDLE || m_pPed->GetPedState() == PEDSTATE_12) {
                // ---------------- on foot ----------------
                Unk_10003600();
                Unk_10002F80();
                LeaveRCMode(this);
                Unk_10006DA0();
                Unk_10003DD0();
                if (m_nCurrentVehicle != 0xFFFF) {
                    m_nLastVehicle = m_nCurrentVehicle;
                    m_nCurrentVehicle = 0xFFFF;
                }
                if (HaveKeysChanged(keys, ud, lr) || now - m_lastUpdateTick > GetOnfootSendRate()) {
                    m_lastUpdateTick = GetTickCount();
                    SendOnFootFullSyncData();
                }

                const uint32_t sinceAim = now - m_lastAimSync;
                bool sendAim;
                if (!(keys & 0x84))                                         // neither shooting nor aiming
                    sendAim = sinceAim > 1000;
                else if (samp::Var<int>(samp::addr::nUnk10118970) == 2)
                    sendAim = sinceAim > samp::Var<uint32_t>(samp::addr::nFiringSendRate);
                else
                    sendAim = sinceAim > 100;
                if (sendAim) {
                    m_lastAimSync = now;
                    SendAimSyncData();
                }
                m_bPassengerDriveBy = 0;
            } else if (m_pPed->GetPedState() == PEDSTATE_DRIVING && m_pPed->IsAPassenger()) {
                // ---------------- passenger ----------------
                Unk_10002F80();
                LeaveRCMode(this);
                CPadGta* pad = game::orig::GetPadState();
                m_pPed->GetCurrentWeapon();                                   // the result is unused (same as in the original)
                if (!m_bPassengerDriveBy) {
                    if (pad->now.leftStickButton && m_pPed->Unk_100AC700()) m_bPassengerDriveBy = 1;
                } else if ((m_pPed->GetCurrentWeapon() == 0 || !m_pPed->Unk_100AB8D0()) && m_bPassengerDriveBy) {
                    m_pPed->Unk_100AC7F0();
                    m_bPassengerDriveBy = 0;
                }
                if (now - m_lastUpdateTick > GetIncarSendRate()) {
                    m_lastUpdateTick = GetTickCount();
                    SendPassengerFullSyncData();
                }
            }
        }
        if (m_bIsActive) goto afterDrunk;
    }

    // Not spawned: remove drunkenness.
    if (m_pPed && m_pPed->GetDrunkLevel() > 0) {
        m_pPed->Unk_100AD720(0);
        m_pPed->Unk_100AD560();
    }

afterDrunk:
    if (m_bIsSpectating && !m_bIsActive) {
        if (m_bClassSelectionActive == 1) {
            m_bClassSelectionActive = 0;
            if (auto* dialog = samp::Var<dxut::CDXUTDialog*>(samp::addr::pClassSelectionDialog)) dialog->m_bVisible = false;
            game->Unk_1009FFE0(0, 0);
        }
        ProcessSpectating();
        return 1;
    }

    if (!m_bClassSelectionRequested && GetAsyncKeyState(VK_F4)) {
        m_bClassSelectionRequested = 1;
        samp::pChat()->AddDebugMessage("Returning to class selection after next death");
    }

    if (m_bIsWasted && m_pPed->GetPedState() != PEDSTATE_DEAD && m_pPed->GetPedState() != PEDSTATE_DIE) {
        // ---------------- after death: respawn ----------------
        if (m_pPed->Unk_100AE5A0()) m_pPed->Unk_100B0220();
        if (m_pPed->IsCuffed()) m_pPed->Unk_100AC670(0);
        if (!m_bClassAccepted || m_bClassSelectionRequested || netGame->m_nGameState != GAMESTATE_CONNECTED) {
            m_bIsWasted = 0;
            ReturnToClassSelection();
            m_bClassSelectionRequested = 0;
            return 1;
        }
        if (m_pPed->GetHealth() > 0.0) Spawn();
        return 1;
    }

    if (m_pPed->GetPedState() != PEDSTATE_DEAD && m_pPed->GetPedState() != PEDSTATE_DIE &&
        netGame->m_nGameState == GAMESTATE_CONNECTED && !m_bIsActive && !m_bIsSpectating)
        ProcessClassSelection();
    return 1;
}
