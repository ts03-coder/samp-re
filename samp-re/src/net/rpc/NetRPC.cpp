// Core RPC handlers (registered in 0x10012100).
#include "RpcCommon.h"
#include "../../core/Functions.h"
#include "../../gui/CObjectSelection.h"
#include "../../gui/CScoreboard.h"

using namespace raknet;
using namespace rpc;

namespace {
// Turns a vehicle parameter on or off: 0 -> setter(0), 1 -> setter(1), anything else (-1) leaves it alone.
template <typename T> void SetVehicleParam01(CVehicle* veh, uint8_t v, void (CVehicle::*setter)(T)) {
    if (v == 0) (veh->*setter)(0);
    else if (v == 1) (veh->*setter)(1);
}
// Doors/hood/trunk: 0x100B79B0(component, node, open ? 1.0f : 0.0f)
void SetVehicleDoor(CVehicle* veh, uint8_t v, int component, int node) {
    if (v == 0) veh->Unk_100B79B0(component, node, 0.0f);
    else if (v == 1) veh->Unk_100B79B0(component, node, 1.0f);
}
// Windows: 0 -> 0x100B7AD0(window) (close), 1 -> 0x100B7B00(window) (open)
void SetVehicleWindow(CVehicle* veh, uint8_t v, int window) {
    if (v == 0) veh->Unk_100B7AD0(static_cast<uint8_t>(window));
    else if (v == 1) veh->Unk_100B7B00(static_cast<uint8_t>(window));
}
CRemotePlayer* RemoteChecked(CPlayerPool* pool, uint16_t id) {    // id < 0x3ED, info, info->m_pPlayer
    if (id >= 0x3ED) return nullptr;
    CPlayerInfo* info = reinterpret_cast<CPlayerInfo**>(pool->m_pObject)[id];
    return info ? info->m_pPlayer : nullptr;
}
} // namespace

namespace rpc {

// 24 SetVehicleParamsEx: 16 bytes of parameters (-1 = don't change).
void __cdecl SetVehicleParamsEx(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (!vp) return;
    uint16_t vid;
    uint8_t v[16];
    bs.ReadBits(&vid, 16);
    bs.Read(reinterpret_cast<char*>(v), 16);
    if (vid >= MAX_VEHICLES || !vp->m_bNotEmpty[vid]) return;
    CVehicle* veh = vp->m_pObject[vid];
    if (!veh) return;

    SetVehicleParam01(veh, v[0], &CVehicle::SetEngineParam);
    SetVehicleParam01(veh, v[1], &CVehicle::SetLightsParam);
    SetVehicleParam01(veh, v[3], &CVehicle::SetDoorsLocked);
    if (v[6] == 0) reinterpret_cast<uint8_t*>(veh)[100] = 0;  // objective marker
    else if (v[6] == 1) reinterpret_cast<uint8_t*>(veh)[100] = 1;
    SetVehicleDoor(veh, v[5], 1, 0x11);                       // trunk
    SetVehicleDoor(veh, v[4], 0, 0x10);                       // hood
    if (v[2] == 0) {                                          // alarm
        veh->SetSirenOn(0);
        veh->SetField45C(0);
    } else if (v[2] == 1) {
        veh->SetSirenOn(1);
        veh->SetField45C(20000);
    }
    SetVehicleParam01(veh, v[7], &CVehicle::SetSirenOn);
    SetVehicleDoor(veh, v[8], 2, 10);                         // doors: driver, passenger, rear ones
    SetVehicleDoor(veh, v[9], 3, 8);
    SetVehicleDoor(veh, v[10], 4, 0xB);
    SetVehicleDoor(veh, v[11], 5, 9);
    SetVehicleWindow(veh, v[12], 10);                         // windows
    SetVehicleWindow(veh, v[13], 8);
    SetVehicleWindow(veh, v[14], 0xB);
    SetVehicleWindow(veh, v[15], 9);
}

// 26 EnterVehicle: another player is getting into a vehicle (if within 200 m).
void __cdecl EnterVehicle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t pid;
    uint32_t vid = 0;
    uint8_t passenger = 0;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&passenger, 8);
    const bool isPassenger = passenger != 0;
    if (CRemotePlayer* rp = RemoteChecked(Pools()->m_pPlayer, pid)) {
        if (rp->GetDistanceFromCamera() < 200.0)
            rp->PutInVehicle(static_cast<uint16_t>(vid), static_cast<uint32_t>(isPassenger));
    }
}

// 154 ExitVehicle
void __cdecl ExitVehicle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t pid;
    uint32_t vid = 0;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&vid, 16);
    if (CRemotePlayer* rp = RemoteChecked(Pools()->m_pPlayer, pid)) {
        if (rp->GetDistanceFromCamera() < 200.0)
            rp->RemoveFromVehicle();
    }
}

// 27 SelectObject
void __cdecl SelectObject(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    if (CTextDrawSelection* sel = TextDrawSelection(); sel && sel->m_bEnabled) sel->Disable();
    if (CObjectEdit* a = ObjEditA(); a && a->m_bEnabled) a->Stop(0);
    if (CObjectSelection* b = ObjectSelection()) b->Enable(1);
}

// 28 CancelEdit
void __cdecl CancelEdit(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    if (CObjectEdit* a = ObjEditA(); a && a->m_bEnabled) a->Stop(0);
    if (CObjectSelection* b = ObjectSelection(); b && b->m_bEnabled) b->Enable(0);
}

// 116 EditAttachedObject
void __cdecl EditAttachedObject(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t index = 0;
    bs.ReadBits(&index, 32);
    if (CObjectSelection* b = ObjectSelection(); b && b->m_bEnabled) b->Enable(0);
    ObjEditA()->EditAttachedObject(index);
}

// 117 EditObject
void __cdecl EditObject(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t playerObject = 0;
    uint32_t objectId = 0xFFFF;
    bs.ReadBit(&playerObject);
    bs.ReadBits(&objectId, 16);
    if (CObjectSelection* b = ObjectSelection(); b && b->m_bEnabled) b->Enable(0);
    if (CTextDrawSelection* sel = TextDrawSelection(); sel && sel->m_bEnabled) sel->Disable();
    ObjEditA()->EditObject(static_cast<uint16_t>(objectId), playerObject ? 1u : 0u);
}

// 29 SetPlayerTime
void __cdecl SetPlayerTime(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t hour, minute;
    bs.ReadBits(&hour, 8);
    bs.ReadBits(&minute, 8);
    samp::pGame()->SetWorldTime(hour, minute);
    Settings()->m_nWorldTimeHour = hour;
    Settings()->m_nWorldTimeMinute = minute;
}

// 30 ToggleClock
void __cdecl ToggleClock(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t show;
    bs.ReadBits(&show, 8);
    samp::pGame()->Unk_100A0D30(show);
    if (show == 0) {
        Settings()->m_bHoldTime = 1;
        samp::pGame()->GetWorldTime(&Settings()->m_nWorldTimeHour, &Settings()->m_nWorldTimeMinute);
    } else {
        Settings()->m_bHoldTime = 0;
    }
}

// 94 SetWorldTime
void __cdecl SetWorldTime(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t hour;
    bs.ReadBits(&hour, 8);
    Settings()->m_nWorldTimeHour = hour;
}

// 152 SetWeather
void __cdecl SetWeather(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t weather;
    bs.ReadBits(&weather, 8);
    Settings()->m_nWeather = weather;
    samp::pGame()->Unk_100A0430(weather);   // SetWeather
}

// 32 WorldPlayerAdd: a player was streamed in.
void __cdecl WorldPlayerAdd(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    uint16_t pid;
    uint32_t team = 0, skin = 0, color = 0, fightStyle = 4;
    VECTOR pos;
    float rot = 0;
    uint16_t skills[11];
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&team, 8);
    bs.ReadBits(&skin, 32);
    bs.ReadBits(&pos.X, 32);
    bs.ReadBits(&pos.Y, 32);
    bs.ReadBits(&pos.Z, 32);
    bs.ReadBits(&rot, 32);
    bs.ReadBits(&color, 32);
    bs.ReadBits(&fightStyle, 8);
    bs.Read(reinterpret_cast<char*>(skills), sizeof(skills));

    if (!pool || pid >= MAX_PLAYERS || !pool->m_bNotEmpty[pid]) return;
    CPlayerInfo* info = pool->m_pObject[pid];
    if (!info || !info->m_pPlayer) return;
    CRemotePlayer* rp = info->m_pPlayer;
    // CRemotePlayer::Spawn(team, skin, 0, pos, rot, color, fightingStyle)
    if (!rp->Spawn(static_cast<uint8_t>(team), skin, 0, &pos, rot, color, static_cast<uint8_t>(fightStyle))) {
        if (samp::pChat()) samp::pChat()->AddInfoMessage("Warning: Couldn't spawn player(%u)", static_cast<unsigned>(pid));
        return;
    }
    if (CPlayerPed* ped = rp->m_pPed)
        for (int i = 0; i < 11; ++i) ped->SetWeaponSkill(i, skills[i]);
    if (static_cast<uint8_t>(team) != 0xFF) rp->m_byteTeam = static_cast<uint8_t>(team);
    if (pool->IsNPC(pid) && rp->m_pPed)
        rp->m_pPed->Unk_100AB470(0, 1, 1, 0, 0);
}

// 163 WorldPlayerRemove
void __cdecl WorldPlayerRemove(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t pid = 0;
    CPlayerPool* pool = Pools()->m_pPlayer;
    bs.ReadBits(&pid, 16);
    if (pool) {
        if (CRemotePlayer* rp = RemoteChecked(Pools()->m_pPlayer, static_cast<uint16_t>(pid)))
            rp->ResetAfterException();
    }
}

// 166 WorldPlayerDeath
void __cdecl WorldPlayerDeath(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    uint16_t pid;
    bs.ReadBits(&pid, 16);
    if (pool) {
        if (CRemotePlayer* rp = RemoteChecked(pool, pid)) rp->HandleDeath();
    }
}

// 34 SetPlayerSkillLevel
void __cdecl SetPlayerSkillLevel(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t pid;
    uint32_t skill, level = 0;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&skill, 32);
    bs.ReadBits(&level, 16);
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (!pool) return;
    CPlayerPed* ped;
    if (pid == pool->m_localPlayerId) {
        ped = samp::pGame()->FindPlayerPed();
        if (!ped) return;
    } else {
        if (pid >= MAX_PLAYERS || !pool->m_bNotEmpty[pid]) return;
        CPlayerInfo* info = pool->m_pObject[pid];
        if (!info || !info->m_pPlayer || !info->m_pPlayer->m_pPed || !info->m_pPlayer->m_byteUnk10A) return;
        ped = info->m_pPlayer->m_pPed;
    }
    ped->SetWeaponSkill(skill, static_cast<uint16_t>(level));
}

// 36 Create3DTextLabel
void __cdecl Create3DTextLabel(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CLabelPool* labels = Pools()->m_pLabel;
    if (!labels) return;
    char text[0x801] = {};
    uint32_t id = 0, color = 0, testLOS = 0, attachedPlayer = 0, attachedVehicle = 0;
    float x, y, z, drawDist;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&color, 32);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    bs.ReadBits(&drawDist, 32);
    bs.ReadBits(&testLOS, 8);
    bs.ReadBits(&attachedPlayer, 16);
    bs.ReadBits(&attachedVehicle, 16);
    DecodeString(text, 0x800, &bs);
    if (static_cast<uint16_t>(id) < 0x800)
        labels->New(static_cast<uint16_t>(id), text, color, x, y, z, drawDist, static_cast<uint8_t>(testLOS),
                    static_cast<uint16_t>(attachedPlayer), static_cast<uint16_t>(attachedVehicle));
}

// 58 Delete3DTextLabel
void __cdecl Delete3DTextLabel(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CLabelPool* labels = Pools()->m_pLabel;
    uint32_t id = 0;
    if (labels && (bs.ReadBits(&id, 16), static_cast<uint16_t>(id) < 0x800) &&
        labels->m_bNotEmpty[static_cast<uint16_t>(id)])
        labels->Delete(static_cast<uint16_t>(id));
}

// 37/39 DisableCheckpoint / DisableRaceCheckpoint
void __cdecl DisableCheckpoint(RPCParameters*)     { samp::pGame()->m_bCheckpointEnabled = 0; }
void __cdecl DisableRaceCheckpoint(RPCParameters*) { samp::pGame()->m_bRaceCheckpointEnabled = 0; }

// 107 SetCheckpoint
void __cdecl SetCheckpoint(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    float x, y, z, size;
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    bs.ReadBits(&size, 32);
    VECTOR pos{x, y, z}, extent{size, size, size};
    samp::pGame()->SetCheckpoint(&pos, &extent);
    samp::pGame()->m_bCheckpointEnabled = 1;
}

// 38 SetRaceCheckpoint
void __cdecl SetRaceCheckpoint(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t type;
    float v[3], size;
    bs.ReadBits(&type, 8);
    bs.ReadBits(&v[0], 32); bs.ReadBits(&v[1], 32); bs.ReadBits(&v[2], 32);
    VECTOR pos{v[0], v[1], v[2]};
    bs.ReadBits(&v[0], 32); bs.ReadBits(&v[1], 32); bs.ReadBits(&v[2], 32);
    VECTOR next{v[0], v[1], v[2]};
    bs.ReadBits(&size, 32);
    samp::pGame()->SetRaceCheckpoint(static_cast<uint8_t>(type), &pos, &next, size);
    samp::pGame()->m_bRaceCheckpointEnabled = 1;
}

// 40 GameModeRestart
void __cdecl GameModeRestart(RPCParameters*) { samp::pNetGame()->ShutdownForRestart(); }

// 59 ChatBubble
void __cdecl ChatBubble(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool;
    if (!samp::pNetGame() || !(pool = Pools()->m_pPlayer)) return;
    char text[257] = {};
    uint16_t pid;
    uint32_t color, duration;
    float dist;
    uint8_t len;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&color, 32);
    bs.ReadBits(&dist, 32);
    bs.ReadBits(&duration, 32);
    bs.ReadBits(&len, 8);
    if (len < 0x91) {
        bs.Read(text, len);
        text[len] = '\0';
        if (pid < MAX_PLAYERS && pool->m_bNotEmpty[pid])
            ChatBubbleObj()->Add(pid, text, color, dist, duration);
    }
}

// 60 [~]: one 32-bit value for CGame
void __cdecl Unk60(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t v = 0;
    bs.ReadBits(&v, 32);
    samp::pGame()->Unk_100A1020(v);
}

// 61 ShowDialog
void __cdecl ShowDialog(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    char title[257] = {}, button1[257] = {}, button2[257] = {}, info[0x1001] = {};
    int16_t dialogId;
    uint8_t style, len;
    bs.ReadBits(&dialogId, 16);
    bs.ReadBits(&style, 8);
    bs.ReadBits(&len, 8); bs.Read(title, len);
    bs.ReadBits(&len, 8); bs.Read(button1, len);
    bs.ReadBits(&len, 8); bs.Read(button2, len);
    DecodeString(info, 0x1000, &bs);
    if (std::strlen(title) != 0 && std::strlen(info) != 0)
        samp::pDialog()->Show(static_cast<int>(dialogId), static_cast<uint32_t>(style), title, info, button1, button2, 1);
}

// 63 DestroyPickup
void __cdecl DestroyPickup(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t id;
    bs.ReadBits(&id, 32);
    if (CPickupPool* pp = Pools()->m_pPickup) pp->Delete(id);
}

// 95 CreatePickup
void __cdecl CreatePickup(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t id;
    PICKUP pickup;
    bs.ReadBits(&id, 32);
    bs.Read(reinterpret_cast<char*>(&pickup), sizeof(pickup));
    if (CPickupPool* pp = Pools()->m_pPickup) pp->New(&pickup, id);
}

// 151 [~]: a byte for the pickup pool
void __cdecl Unk151(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t v;
    bs.ReadBits(&v, 8);
    Pools()->m_pPickup->DeleteDroppedWeapons(v);
}

// 93 ClientMessage
void __cdecl ClientMessage(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    char text[0x100] = {};
    uint32_t color, len;
    bs.ReadBits(&color, 32);
    bs.ReadBits(&len, 32);
    if (len < 0x100) {
        bs.Read(text, static_cast<int>(len));
        text[len] = '\0';
        samp::pChat()->AddMessage(color, text);
    }
}

// 101 Chat
void __cdecl Chat(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    if (samp::pNetGame()->m_nGameState != GAMESTATE_CONNECTED) return;
    char text[0x100] = {};
    uint16_t pid;
    uint8_t len;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&len, 8);
    bs.Read(text, len);
    text[len] = '\0';
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (pid == pool->m_localPlayerId) {
        const char* name = pool->m_localPlayerName.c_str();
        const uint32_t color = pool->m_pLocalPlayer->GetColorAsARGB();   // the local player's color, ARGB
        samp::pChat()->AddChatMessage(name, color, text);
    } else if (CRemotePlayer* rp = RemoteChecked(pool, pid)) {
        rp->AddChatMessage(text);
    }
}

// 102 SrvNetStats: server statistics into a global buffer
void __cdecl SrvNetStats(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    bs.Read(reinterpret_cast<char*>(samp::VA(0x1012E6B8)), 0x128);
}

// 96 ScmEvent
void __cdecl ScmEvent(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t pid = 0, event, p1, p2, p3;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&event, 32);
    bs.ReadBits(&p1, 32);
    bs.ReadBits(&p2, 32);
    bs.ReadBits(&p3, 32);
    util::orig::ScmEvent(pid, event, p1, p2, p3);
}

// 106 DamageVehicle
void __cdecl DamageVehicle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t vid;
    uint32_t panels, doors, lights = 0, tires = 0;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&panels, 32);
    bs.ReadBits(&doors, 32);
    bs.ReadBits(&lights, 8);
    bs.ReadBits(&tires, 8);
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (vid < MAX_VEHICLES && vp->m_bNotEmpty[vid] && vp->m_pObject[vid]) {
        CVehicle* veh = vp->m_pObject[vid];
        veh->UpdateDamageStatus(panels, doors, static_cast<uint8_t>(lights));
        veh->SetTireDamageStatus(static_cast<uint8_t>(tires));
    }
}

// 128 RequestClass (reply)
void __cdecl RequestClass(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t outcome = 0;
    PLAYER_SPAWN_INFO info;
    CLocalPlayer* lp = Pools()->m_pPlayer->m_pLocalPlayer;
    bs.ReadBits(&outcome, 8);
    bs.Read(reinterpret_cast<char*>(&info), sizeof(info));
    const bool ok = outcome != 0;
    if (ok) lp->SetSpawnInfo(&info);
    lp->HandleClassSelectionOutcome(ok);
}

// 129 RequestSpawn (reply)
void __cdecl RequestSpawn(RPCParameters* p) {
    uint8_t v = 0;
    BitStream bs(p->input, RpcLength(p), false);
    bs.ReadBits(&v, 8);
    CLocalPlayer* lp = Pools()->m_pPlayer->m_pLocalPlayer;
    if (v == 2 || (v != 0 && lp->m_bWaitingForSpawnReply)) lp->Spawn();
    else lp->m_bWaitingForSpawnReply = 0;
}

// 130 ConnectionRejected
void __cdecl ConnectionRejected(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t reason;
    bs.ReadBits(&reason, 8);
    CChat* chat = samp::pChat();
    switch (reason) {
    case 1: chat->AddDebugMessage("CONNECTION REJECTED: Incorrect Version."); break;
    case 2:
        chat->AddDebugMessage("CONNECTION REJECTED: Unacceptable NickName");
        chat->AddDebugMessage("Please choose another nick between and 3-20 characters");
        chat->AddDebugMessage("Please use only a-z, A-Z, 0-9");
        chat->AddDebugMessage("Use /quit to exit or press ESC and select Quit Game");
        break;
    case 3: chat->AddDebugMessage("CONNECTION REJECTED: Bad mod version."); break;
    case 4: chat->AddDebugMessage("CONNECTION REJECTED: Unable to allocate a player slot."); break;
    default: break;
    }
    samp::pNetGame()->m_pRakClient->Disconnect(500, 0);
}

// 137 ServerJoin
void __cdecl ServerJoin(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    char name[0x100] = {};
    uint16_t pid;
    uint32_t color, npcDefault = 0;
    uint8_t isNPC = 0, len = 0;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&color, 32);
    bs.ReadBits(&isNPC, 8);
    bs.ReadBits(&len, 8);
    bs.Read(name, len);
    name[len] = '\0';
    if (std::strlen(name) < 25) {
        pool->New(pid, name, isNPC ? 1u : npcDefault);
        if (color != 0 && pid < MAX_PLAYERS && pool->m_bNotEmpty[pid]) {
            CPlayerInfo* info = pool->m_pObject[pid];
            (info ? info->m_pPlayer : nullptr)->SetColor(color);
        }
    }
}

// 138 ServerQuit
void __cdecl ServerQuit(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t pid;
    uint8_t reason;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&reason, 8);
    Pools()->m_pPlayer->Delete(pid, reason);
}

// 139 InitGame: server settings, the local player's ID, switch to GAMESTATE_CONNECTED.
void __cdecl InitGame(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CNetGame* ng = samp::pNetGame();
    CPlayerPool* pool = ng->m_pPools->m_pPlayer;
    NetGameSettings* s = ng->m_pSettings;
    uint32_t lagComp = 0;
    uint8_t stuntBonus, lanMode, hostLen;
    uint16_t localId;
    uint8_t vehicleModels[0xD4];

    bs.ReadBit(&s->m_bZoneNames);
    bs.ReadBit(&s->m_bUseCJWalk);
    bs.ReadBit(&s->m_bAllowWeapons);
    bs.ReadBit(&s->m_bLimitChatRadius);
    bs.ReadBits(&s->m_fChatRadius, 32);
    bs.ReadBit(&stuntBonus);
    bs.ReadBits(&s->m_fNameTagsDrawDist, 32);
    bs.ReadBit(&s->m_bDisableEnterExits);
    bs.ReadBit(&s->m_bNoNametagsBehindWalls);
    s->m_bNoNametagsBehindWalls = 1;
    bs.ReadBit(&s->m_bManualVehEngine);
    bs.ReadBits(&s->m_iClassesAvailable, 32);
    bs.ReadBits(&localId, 16);
    bs.ReadBit(&s->m_bNameTags);
    bs.ReadBits(&s->m_nPlayerMarkersMode, 32);
    bs.ReadBits(&s->m_nWorldTimeHour, 8);
    bs.ReadBits(&s->m_nWeather, 8);
    bs.ReadBits(&s->m_fGravity, 32);
    bs.ReadBit(&lanMode);
    bs.ReadBits(&s->m_nDeadDropMoney, 32);
    bs.ReadBit(&s->m_bInstagib);
    bs.ReadBits(&samp::Var<uint32_t>(samp::addr::nOnfootSendRate), 32);
    bs.ReadBits(&samp::Var<uint32_t>(samp::addr::nIncarSendRate), 32);
    bs.ReadBits(&samp::Var<uint32_t>(samp::addr::nFiringSendRate), 32);
    bs.ReadBits(&samp::Var<uint32_t>(samp::addr::nSendMultiplier), 32);
    bs.ReadBits(&lagComp, 32);
    int& mode = samp::Var<int>(samp::addr::nUnk10118970);
    if (lagComp == 1 || lagComp == 2) {
        mode = lagComp == 1 ? 0 : 1;
        game::orig::InstallGtaCallPatches();
        if (samp::pGame()) samp::pGame()->Unk_100A14A0();
    } else {
        mode = 2;
    }
    bs.ReadBits(&hostLen, 8);
    if (hostLen) {
        std::memset(ng->m_szHostname, 0, 257);
        bs.Read(ng->m_szHostname, hostLen);
    }
    ng->m_szHostname[hostLen] = '\0';
    bs.Read(reinterpret_cast<char*>(vehicleModels), sizeof(vehicleModels));
    samp::pGame()->PreloadVehicleModels(vehicleModels);
    bs.ReadBits(&s->m_bVehicleFriendlyFire, 32);
    pool->m_localPlayerId = localId;
    samp::pGame()->Unk_100A0E10(static_cast<uint32_t>(stuntBonus));   // EnableStuntBonus
    if (lanMode) ng->m_bLanMode = 1;
    ng->ResetWorldBounds();
    samp::pGame()->SetGravity(s->m_fGravity);
    if (s->m_bDisableEnterExits) samp::pGame()->Unk_100A0E30();
    if (s->m_bVehicleFriendlyFire) game::orig::InstallVehicleFriendlyFirePatch();
    samp::pGame()->Unk_100A0430(s->m_nWeather);
    samp::pChat()->AddInfoMessage("Connected to {B9C9BF}%.64s", ng->m_szHostname);
    ng->m_nGameState = GAMESTATE_CONNECTED;
    pool->m_pLocalPlayer->ReturnToClassSelection();
}

// 155 UpdateScoresPingsIPs: 10-byte entries: id 16, score 32, ping 32.
void __cdecl UpdateScoresPingsIPs(RPCParameters* p) {
    const uint32_t bytes = static_cast<uint32_t>(static_cast<int>(p->numberOfBitsOfData) / 8);
    BitStream bs(p->input, bytes + 1, false);
    if (bytes == 0) return;
    CPlayerPool* pool = Pools()->m_pPlayer;
    for (uint32_t i = 0; (i & 0xFFFF) < bytes / 10; ++i) {
        uint16_t pid;
        int score, ping;
        bs.ReadBits(&pid, 16);
        bs.ReadBits(&score, 32);
        bs.ReadBits(&ping, 32);
        if (pid >= MAX_PLAYERS) continue;
        if (pid == pool->m_localPlayerId) pool->m_nLocalScore = score;
        else if (CPlayerInfo* info = pool->m_pObject[pid]) info->m_nScore = score;
        if (pid == pool->m_localPlayerId) pool->m_nLocalPing = ping;
        else if (pid < 0x3ED) {
            if (CPlayerInfo* info = pool->m_pObject[pid]) info->m_nPing = ping;
        }
    }
    if (CScoreboard* sb = samp::pScoreboard()) sb->UpdateList();
}

// 164 WorldVehicleAdd: a vehicle was streamed in (+3 carriages for trains).
void __cdecl WorldVehicleAdd(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (!vp) return;
    NEW_VEHICLE nv{};
#pragma pack(push, 1)
    struct { uint8_t mods[14]; uint8_t paintjob; int bodyColor1; int bodyColor2; } extra{};
#pragma pack(pop)
    static_assert(sizeof(NEW_VEHICLE) == 0x28 && sizeof(extra) == 0x17);
    bs.Read(reinterpret_cast<char*>(&nv), sizeof(nv));
    bs.Read(reinterpret_cast<char*>(&extra), sizeof(extra));
    raknet::orig::GetTimeNS();
    if (nv.iModel < 400 || nv.iModel > 611) return;
    vp->New(&nv);
    const uint16_t vid = nv.wVehicleID;
    if (vid >= MAX_VEHICLES || !vp->m_bNotEmpty[vid]) return;
    CVehicle* veh = vp->m_pObject[vid];
    if (!veh) return;
    if (nv.iModel == 537 || nv.iModel == 538) {                              // train: three carriages
        nv.iModel = nv.iModel == 537 ? 569 : 570;
        for (int i = 0; i < 3; ++i) {
            ++nv.wVehicleID;
            vp->New(&nv);
        }
    }
    if (veh->GetVehicleSubtype() == 1) {
        for (int i = 0; i < 14; ++i)
            if (extra.mods[i]) veh->AddComponent(static_cast<uint16_t>(extra.mods[i] + 999));
        if (extra.paintjob) veh->SetPaintjob(static_cast<uint8_t>(extra.paintjob - 1));
    }
    if (extra.bodyColor1 != -1 || extra.bodyColor2 != -1)
        veh->SetColor(extra.bodyColor1, extra.bodyColor2);
    raknet::orig::GetTimeNS();
}

// 165 WorldVehicleRemove
void __cdecl WorldVehicleRemove(RPCParameters* p) {
    CVehiclePool* vp = Pools()->m_pVehicle;
    BitStream bs(p->input, RpcLength(p), false);
    if (!vp) return;
    uint16_t vid;
    bs.ReadBits(&vid, 16);
    CVehicle* veh = (vid < MAX_VEHICLES && vp->m_bNotEmpty[vid]) ? vp->m_pObject[vid] : nullptr;
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (!veh || !pool) return;
    CLocalPlayer* lp = pool->m_pLocalPlayer;
    CGame* game = samp::pGame();
    if (game->FindPlayerPed()->Unk_100AB5E0() &&
        vp->FindIDFromGtaPtr(game->FindPlayerPed()->GetGtaVehicle()) == vid) {
        MATRIX4X4 mat;
        game->FindPlayerPed()->GetMatrix(&mat);
        game->FindPlayerPed()->Unk_100ABCE0(mat.pos.X, mat.pos.Y, mat.pos.Z);   // take the player out on the spot
        samp::Var<int>(0x1026E920) = 1;
    }
    if (lp && lp->m_nUnk2DA == static_cast<int>(reinterpret_cast<uintptr_t>(vp->GetAt(vid))))
        lp->ResetSurfing();
    for (uint16_t i = 0; i < MAX_PLAYERS; ++i) {
        if (!pool->m_bNotEmpty[i]) continue;
        CPlayerInfo* info = pool->m_pObject[i];
        CRemotePlayer* rp = info ? info->m_pPlayer : nullptr;   // no null check, same as in the original
        if (rp->m_pPed && rp->m_byteUnk10A && rp->m_pVehicle == veh)
            rp->ExitVehicleNow();   // take the remote player out
    }
    for (uint16_t i = 1; i < MAX_VEHICLES; ++i) {
        if (!vp->m_bNotEmpty[i] || i == vid) continue;
        CVehicle* other = vp->m_pObject[i];
        if (other->m_pTrailer == veh) { // the trailer is the vehicle being removed
            other->Unk_100B73A0();
            other->SetTrailer(nullptr);
        }
    }
    CVehicle* same = (vid < MAX_VEHICLES && vp->m_bNotEmpty[vid]) ? vp->m_pObject[vid] : nullptr;
    const int model = same->GetModelIndex();
    vp->Delete(vid);
    if (model == 537 || model == 538) {
        vp->Delete(static_cast<uint32_t>(vid) + 1);
        vp->Delete(static_cast<uint32_t>(vid) + 2);
        vp->Delete(static_cast<uint32_t>(vid) + 3);
    }
}

// 170 ToggleCameraTargetNotify
void __cdecl ToggleCameraTargetNotify(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t v = 0;
    bs.ReadBit(&v);
    if (samp::pNetGame()) samp::pNetGame()->m_bUpdateCameraTarget = v;
}

// 171 WorldActorAdd
void __cdecl WorldActorAdd(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CActorPool* actors = Pools()->m_pActor;
    if (!actors) return;
    ACTOR_ADD a{};
    static_assert(sizeof(a) == 0x1B);
    bs.Read(reinterpret_cast<char*>(&a), sizeof(a));
    if (game::orig::IsPedModel(a.iModel))
        actors->New(&a);
}

// 172 WorldActorRemove
void __cdecl WorldActorRemove(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CActorPool* actors = Pools()->m_pActor;
    if (!actors) return;
    uint32_t id = 0;
    bs.ReadBits(&id, 16);
    actors->Delete(static_cast<uint16_t>(id));
}

} // namespace rpc

void InjectNetRpcHooks() {
    RH_FN("RPC::SetVehicleParamsEx",      0x10010FA0, &rpc::SetVehicleParamsEx);
    RH_FN("RPC::EnterVehicle",            0x10011280, &rpc::EnterVehicle);
    RH_FN("RPC::ExitVehicle",             0x100113A0, &rpc::ExitVehicle);
    RH_FN("RPC::SelectObject",            0x1000E570, &rpc::SelectObject);
    RH_FN("RPC::CancelEdit",              0x1000E630, &rpc::CancelEdit);
    RH_FN("RPC::EditAttachedObject",      0x10011490, &rpc::EditAttachedObject);
    RH_FN("RPC::EditObject",              0x10011550, &rpc::EditObject);
    RH_FN("RPC::SetPlayerTime",           0x1000F0E0, &rpc::SetPlayerTime);
    RH_FN("RPC::ToggleClock",             0x1000F1C0, &rpc::ToggleClock);
    RH_FN("RPC::SetWorldTime",            0x1000EBB0, &rpc::SetWorldTime);
    RH_FN("RPC::SetWeather",              0x1000F030, &rpc::SetWeather);
    RH_FN("RPC::WorldPlayerAdd",          0x100107D0, &rpc::WorldPlayerAdd);
    RH_FN("RPC::WorldPlayerRemove",       0x10010AC0, &rpc::WorldPlayerRemove);
    RH_FN("RPC::WorldPlayerDeath",        0x10010A00, &rpc::WorldPlayerDeath);
    RH_FN("RPC::SetPlayerSkillLevel",     0x1000F2A0, &rpc::SetPlayerSkillLevel);
    RH_FN("RPC::Create3DTextLabel",       0x1000F3D0, &rpc::Create3DTextLabel);
    RH_FN("RPC::Delete3DTextLabel",       0x1000F580, &rpc::Delete3DTextLabel);
    RH_FN("RPC::DisableCheckpoint",       0x1000E260, &rpc::DisableCheckpoint);
    RH_FN("RPC::DisableRaceCheckpoint",   0x1000E270, &rpc::DisableRaceCheckpoint);
    RH_FN("RPC::SetCheckpoint",           0x1000FE20, &rpc::SetCheckpoint);
    RH_FN("RPC::SetRaceCheckpoint",       0x1000FF30, &rpc::SetRaceCheckpoint);
    RH_FN("RPC::GameModeRestart",         0x1000E310, &rpc::GameModeRestart);
    RH_FN("RPC::ChatBubble",              0x1000F640, &rpc::ChatBubble);
    RH_FN("RPC::Unk60",                   0x1000FBE0, &rpc::Unk60);
    RH_FN("RPC::ShowDialog",              0x1000F7B0, &rpc::ShowDialog);
    RH_FN("RPC::DestroyPickup",           0x1000EE00, &rpc::DestroyPickup);
    RH_FN("RPC::CreatePickup",            0x1000ED40, &rpc::CreatePickup);
    RH_FN("RPC::Unk151",                  0x1000EEA0, &rpc::Unk151);
    RH_FN("RPC::ClientMessage",           0x1000EC50, &rpc::ClientMessage);
    RH_FN("RPC::Chat",                    0x10011FA0, &rpc::Chat);
    RH_FN("RPC::SrvNetStats",             0x1000E280, &rpc::SrvNetStats);
    RH_FN("RPC::ScmEvent",                0x1000EF40, &rpc::ScmEvent);
    RH_FN("RPC::DamageVehicle",           0x10010E70, &rpc::DamageVehicle);
    RH_FN("RPC::RequestClass",            0x1000FC80, &rpc::RequestClass);
    RH_FN("RPC::RequestSpawn",            0x1000FD50, &rpc::RequestSpawn);
    RH_FN("RPC::ConnectionRejected",      0x10010200, &rpc::ConnectionRejected);
    RH_FN("RPC::ServerJoin",              0x1000F9A0, &rpc::ServerJoin);
    RH_FN("RPC::ServerQuit",              0x1000FB20, &rpc::ServerQuit);
    RH_FN("RPC::InitGame",                0x10010320, &rpc::InitGame);
    RH_FN("RPC::UpdateScoresPingsIPs",    0x10010090, &rpc::UpdateScoresPingsIPs);
    RH_FN("RPC::WorldVehicleAdd",         0x1000E330, &rpc::WorldVehicleAdd);
    RH_FN("RPC::WorldVehicleRemove",      0x10010B90, &rpc::WorldVehicleRemove);
    RH_FN("RPC::ToggleCameraTargetNotify",0x1000E6E0, &rpc::ToggleCameraTargetNotify);
    RH_FN("RPC::WorldActorAdd",           0x1000E770, &rpc::WorldActorAdd);
    RH_FN("RPC::WorldActorRemove",        0x10011AB0, &rpc::WorldActorRemove);
}
