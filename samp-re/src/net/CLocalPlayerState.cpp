// CLocalPlayer: resetting state, special actions, surfing on vehicles, world bounds, spectating,
// camera target, enter/exit and damage notifications, unoccupied sync.
#include "CLocalPlayer.h"
#include "CNetGame.h"
#include "Pools.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../raknet/BitStream.h"
#include "../raknet/RakClient.h"
#include "../game/CGame.h"
#include "../game/GameObjects.h"
#include <cstdio>
#include <cstring>

using raknet::BitStream;

namespace {
int g_rpcCameraTarget    = 168;  // 0x100E5840
int g_rpcSetInterior     = 118;  // 0x100E58E8
int g_rpcChat            = 101;  // 0x100E58EC
int g_rpcEnterVehicle    = 26;   // 0x100E58F0
int g_rpcExitVehicle     = 154;  // 0x100E58F4
int g_rpcVehicleDamaged  = 106;  // 0x100E58F8
int g_rpcGiveTakeDamage  = 115;  // 0x100E58FC
int g_rpcGiveActorDamage = 177;  // 0x100E5904

inline constexpr uintptr_t kCmd_CameraOnVehicle = 0x100E57D0; // SCRIPT_COMMAND { 0x0158, "iii" }
inline constexpr uintptr_t kCmd_CameraOnPed     = 0x100E57E4; // SCRIPT_COMMAND { 0x0159, "iii" }
inline constexpr uint8_t   ID_SPECTATOR_SYNC    = 212;

raknet::RakClientInterface* Rak() { return samp::pNetGame()->m_pRakClient; }
NetGamePools* Pools() { return samp::pNetGame()->m_pPools; }
inline void     SetPlayerColor(uint16_t id, uint32_t color) { samp::Stdcall<void>(0x100A6AD0, static_cast<uint32_t>(id), color); }
inline uint32_t GetPlayerColor(uint16_t id)                 { return samp::Stdcall<uint32_t>(0x100A6AF0, static_cast<uint32_t>(id)); }

// Surfing statics (0x10118868..0x10118970); the original's code reads them too.
inline MATRIX4X4& SurfMatrix()   { return samp::Var<MATRIX4X4>(0x10118918); }
inline MATRIX4X4& PedMatrix()    { return samp::Var<MATRIX4X4>(0x10118878); }
inline MATRIX4X4& SurfInverse()  { return samp::Var<MATRIX4X4>(0x101188C8); }
inline VECTOR&    SurfMoveSpeed(){ return samp::Var<VECTOR>(0x101188B8); }
inline VECTOR&    SurfTurnSpeed(){ return samp::Var<VECTOR>(0x10118964); }
inline VECTOR&    PedMoveSpeed() { return samp::Var<VECTOR>(0x10118908); }
inline VECTOR&    PedTurnSpeed() { return samp::Var<VECTOR>(0x10118868); }
inline uint8_t    DebugCameraTargets() { return samp::Var<uint8_t>(0x10118988); }
inline uint32_t&  CameraRestoreTick()  { return samp::Var<uint32_t>(samp::addr::dwCameraRestoreTick); }

inline int  EntityToInt(void* e) { return static_cast<int>(reinterpret_cast<uintptr_t>(e)); }
inline CEntity* IntToEntity(int v) { return reinterpret_cast<CEntity*>(static_cast<uintptr_t>(v)); }
}

// 0x10002E70
void CLocalPlayer::ResetAllSyncAttributes() {
    m_bHasSpawnInfo = 0;
    m_bClassSelectionRequested = 0;
    m_bWaitingForSpawnReply = 0;
    m_iSelectedClass = 0;
    m_byteCurrentInterior = 0;
    m_nLastVehicle = 0xFFFF;
    m_bInRCMode = 0;
    m_damageVehicleId = 0xFFFF;
    m_cameraTarget[0] = m_cameraTarget[1] = m_cameraTarget[2] = 0xFFFF;
    m_vecFollowOffset = {0.0f, 0.0f, 0.0f};
    std::memset(&m_aimData, 0, sizeof(m_aimData));
    std::memset(&m_trailerData, 0, sizeof(m_trailerData));
    std::memset(&m_onfootData, 0, sizeof(m_onfootData));
    std::memset(&m_incarData, 0, sizeof(m_incarData));
    std::memset(&m_passengerData, 0, sizeof(m_passengerData));
    m_dwAnimation = 0;
    m_bUnk104 = 0;
    m_lastTargetPlayer = 0xFFFF;
    m_lastTargetActor = 0xFFFF;
    m_lastWeaponsUpdate = GetTickCount();
    m_lastWeapon = 0;
    uint32_t now = GetTickCount();
    m_nUnk2DA = 0;
    m_nUnk2DE = 0;
    m_lastCameraTargetTick = now;
}

// 0x10002F80: the ped's head follows the camera ("FollowPedSA" task).
void CLocalPlayer::ProcessHeadTracking() {
    if (!m_pPed) return;
    if (CGame* g = samp::pGame(); g && !*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(g) + 0x59)) return;
    if (m_pPed->GetStuffType()) return;
    if (uint8_t* edit = samp::Var<uint8_t*>(samp::addr::pObjEditA); edit && *reinterpret_cast<int*>(edit + 0x80)) return;
    MATRIX4X4 m;
    m_pPed->GetMatrix(&m);
    uint32_t now = GetTickCount();
    if (now - m_dwUnk137 > 1000) {
        float* front = game::orig::GetLocalCameraAim();
        double ax = static_cast<double>(front[0]) * 20.0f + m.pos.X;
        double ay = static_cast<double>(front[1]) * 20.0f + m.pos.Y;
        float az = static_cast<float>(static_cast<double>(front[2]) * 20.0f + m.pos.Z);
        m_dwUnk137 = now;
        m_vecFollowOffset.X = static_cast<float>(ax - m.pos.X);
        m_vecFollowOffset.Y = static_cast<float>(ay - m.pos.Y);
        m_vecFollowOffset.Z = static_cast<float>(static_cast<double>(az) - m.pos.Z);
    }
    if (now - m_dwUnk13B > 200) {
        VECTOR target{m.pos.X + m_vecFollowOffset.X, m.pos.Y + m_vecFollowOffset.Y, m.pos.Z + m_vecFollowOffset.Z};
        m_pPed->TaskFollow("FollowPedSA", 0, 2000, -1, &target, 0, 0.1f, 500, 3, 0);
        m_dwUnk13B = now;
    }
}

// 0x100030C0: RPC SetPlayerSpecialAction and Spawn.
void CLocalPlayer::ApplySpecialAction(uint8_t action) {
    CPlayerPed* ped = m_pPed;
    switch (action) {
    case 0:
        if (ped->IsDancing()) ped->StopDancing();
        if (ped->IsUsingCellphone()) ped->Unk_100AD7E0(0);
        if (ped->IsPissing()) ped->StopPissing();
        if (ped->GetStuffType()) ped->Unk_100AD370();
        if (ped->IsUsingJetpack()) ped->StopJetpack();
        if (ped->IsCuffed()) ped->Unk_100AC670(0);
        if (ped->IsCarrying()) ped->SetCarrying(0);
        break;
    case 2:  if (!ped->IsUsingJetpack()) ped->StartJetpack(); break;
    case 5:  ped->StartDancing(0); break;
    case 6:  ped->StartDancing(1); break;
    case 7:  ped->StartDancing(2); break;
    case 8:  ped->StartDancing(3); break;
    case 10: ped->HandsUp(); break;
    case 11: if (!ped->Unk_100AB5E0()) ped->Unk_100AD7E0(1); break;
    case 13: if (ped->IsUsingCellphone()) ped->Unk_100AD7E0(0); break;
    case 20: if (!ped->Unk_100AB5E0()) ped->GiveStuff(1); break;
    case 21: if (!ped->Unk_100AB5E0()) ped->GiveStuff(4); break;
    case 22: if (!ped->Unk_100AB5E0()) ped->GiveStuff(2); break;
    case 23: if (!ped->Unk_100AB5E0()) ped->GiveStuff(3); break;
    case 24: if (!ped->IsCuffed()) ped->Unk_100AC670(1); break;
    case 25: if (!ped->IsCarrying()) ped->SetCarrying(1); break;
    case 68: if (!ped->Unk_100AB5E0()) ped->StartPissing(); break;
    default: break;
    }
}

// 0x10003460: while standing on a vehicle/object with no keys pressed, the ped is moved along with it;
// otherwise the ped's offset from what it stands on is updated.
void CLocalPlayer::UpdateSurfing() {
    CEntity* surf = IntToEntity(m_nUnk2DA);
    if (!surf) return;
    surf->GetMatrix(&SurfMatrix());
    m_pPed->GetMatrix(&PedMatrix());
    surf->GetMoveSpeedVector(&SurfMoveSpeed());
    surf->GetTurnSpeedVector(&SurfTurnSpeed());
    uint16_t lr, ud;
    m_pPed->GetKeys(&lr, &ud);
    game::orig::GetPadState();
    if (m_nUnk2DE && lr == 0 && ud == 0 && !m_pPed->Unk_100AC380()) {
        game::orig::ProjectPoint(&PedMatrix().pos, &SurfMatrix(), &m_vecSurfOffset);
        m_pPed->Unk_1009F5F0(PedMatrix());
        m_pPed->GetMoveSpeedVector(&PedMoveSpeed());
        PedMoveSpeed().X = SurfMoveSpeed().X;
        PedMoveSpeed().Y = SurfMoveSpeed().Y;
        m_pPed->SetMoveSpeedVector(PedMoveSpeed());
        m_pPed->GetTurnSpeedVector(&PedTurnSpeed());
        PedTurnSpeed().Z = SurfTurnSpeed().Z;
        m_pPed->SetTurnSpeedVector(PedTurnSpeed());
        return;
    }
    game::orig::InvertMatrix(&SurfInverse(), &SurfMatrix());
    game::orig::ProjectPoint(&m_vecSurfOffset, &SurfInverse(), &PedMatrix().pos);
}

// 0x10003600: what the ped stands on: a vehicle with a driver (or carriage 569/570) within 30 m of the camera,
// or an object you can walk on. An object id is stored as 2000 + id.
void CLocalPlayer::ProcessSurfing() {
    void* contact = m_pPed->GetContactEntity();
    CVehiclePool* vp = Pools()->m_pVehicle;
    CObjectPool* op = Pools()->m_pObject;
    uint16_t vehId = 0xFFFF, objId = 0xFFFF;
    int type = 0;
    if (contact) {
        vehId = vp->FindIDFromGtaPtr(contact);
        if (vehId == 0 || vehId == 0xFFFF) {
            objId = op->FindIDFromGtaPtr(contact);
            if (objId != 0 && objId != 0xFFFF) {
                if (CObject* obj = op->GetAt(objId); obj && obj->Unk_100A7C30()) type = 2;
            }
        } else if (vehId < MAX_VEHICLES && vp->m_bNotEmpty[vehId] && vp->m_pObject[vehId]) {
            CVehicle* v = vp->m_pObject[vehId];
            if ((v->Unk_100B6850() || v->GetModelIndex() == 569 || v->GetModelIndex() == 570) &&
                v->GetDistanceFromCamera() < 30.0f)
                type = 1;
        }
    }
    if (m_pPed->Unk_100AC400() || m_pPed->IsExitingVehicle() || m_pPed->IsEnteringVehicle()) {
        m_nUnk2F6 = 0;
        m_nUnk2DA = 0;
        m_nUnk2DE = 0;
        return;
    }
    if (type == 0) {
        if (m_nSurfingMode == 0) {
            m_nUnk2F6 = 0;
            m_nUnk2DA = 0;
            m_nUnk2DE = 0;
            return;
        }
        if (m_nSurfingMode == 1 && GetTickCount() - m_dwUnk2D6 >= 2000) {
            m_nSurfingMode = 0;
            m_vecSurfOffset = {0.0f, 0.0f, 0.0f};
            m_surfVehicleId = 0xFFFF;
            m_nUnk2DA = 0;
            m_nUnk2DE = 0;
            m_nUnk2F6 = 0;
        }
        if (m_nSurfingMode == 1 && GetTickCount() - m_dwUnk2D6 < 2000) {   // keep holding on for 2 s after stepping off
            uint16_t id = m_surfVehicleId;
            void* e = id < MAX_VEHICLES ? static_cast<void*>(vp->GetAt(id))
                                        : static_cast<void*>(op->GetAt(static_cast<uint16_t>(id - 2000)));
            if (e) {
                m_nUnk2DA = EntityToInt(e);
                m_nUnk2DE = 1;
            }
            m_nUnk2F6 = 1;
            return;
        }
        m_nUnk2F6 = -1;
        return;
    }
    if (type == 1) {
        m_surfVehicleId = vehId;
        m_dwUnk2D6 = GetTickCount();
        CVehicle* v = vp->GetAt(m_surfVehicleId);
        if (m_nSurfingMode == 0) {
            m_nUnk2DA = EntityToInt(v);
            m_nUnk2DE = 0;
            UpdateSurfing();
        }
        m_nUnk2DA = EntityToInt(v);
    } else {
        m_surfVehicleId = static_cast<uint16_t>(objId + 2000);
        m_dwUnk2D6 = GetTickCount();
        CObject* obj = op->GetAt(static_cast<uint16_t>(m_surfVehicleId - 2000));
        if (!obj) {
            m_nUnk2F6 = 2;
            return;
        }
        if (m_nSurfingMode == 0) {
            m_nUnk2DA = EntityToInt(obj);
            m_nUnk2DE = 0;
            UpdateSurfing();
        }
        m_nUnk2DA = EntityToInt(obj);
    }
    m_nSurfingMode = 1;
    m_nUnk2DE = 1;
    m_nUnk2F6 = 2;
}

// 0x100039F0
uint32_t CLocalPlayer::GetSendRate() {
    if (!m_pPed) return 1000;
    return m_pPed->Unk_100AB5E0() ? GetIncarSendRate() : GetOnfootSendRate();
}

// 0x10003D50
void CLocalPlayer::SetColor(uint32_t color) {
    SetPlayerColor(Pools()->m_pPlayer->m_localPlayerId, color);
}

// 0x10003DA0
uint32_t CLocalPlayer::GetColorAsARGB() {
    return (GetPlayerColor(Pools()->m_pPlayer->m_localPlayerId) >> 8) | 0xFF000000;
}

// 0x10003DD0: outside interiors the ped can't leave the world bounds (SetWorldBounds).
void CLocalPlayer::CheckWorldBounds() {
    if (samp::pGame()->Unk_100A07B0()) return;
    float* b = samp::pNetGame()->m_pSettings->m_fWorldBounds;
    if (m_pPed->EnforceWorldBoundries(b[0], b[1], b[2], b[3])) {
        m_pPed->SetArmedWeapon(0, 0);
        samp::pGame()->DisplayGameText("Stay within the ~r~world boundries", 1000, 5);
    }
}

// 0x10003E30
void CLocalPlayer::CheckWorldBoundsInCar() {
    CVehiclePool* vp = Pools()->m_pVehicle;
    uint16_t id = vp->FindIDFromGtaPtr(m_pPed->GetGtaVehicle());
    uint8_t interior = samp::pGame()->Unk_100A07B0();
    if (interior || id == 0xFFFF || id >= MAX_VEHICLES || !vp->m_bNotEmpty[id] || !vp->m_pObject[id]) return;
    float* b = samp::pNetGame()->m_pSettings->m_fWorldBounds;
    if (vp->m_pObject[id]->EnforceWorldBoundries(b[0], b[1], b[2], b[3]))
        samp::pGame()->DisplayGameText("Stay within the ~r~world boundries", 1000, 5);
}

// 0x10004080 — RPC PlayerSpectateVehicle.
void CLocalPlayer::SpectateVehicle(uint16_t id) {
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (!vp || id >= MAX_VEHICLES || !vp->m_bNotEmpty[id]) return;
    m_byteSpectateType = 2;
    m_nSpectateID = id;
    m_bSpectateProcessed = 0;
}

// 0x100040D0: RPC PlayerSpectatePlayer: only for a player who is in the world and alive.
void CLocalPlayer::SpectatePlayer(uint16_t id) {
    CPlayerPool* pp = Pools()->m_pPlayer;
    if (!pp || id >= MAX_PLAYERS || !pp->m_bNotEmpty[id]) return;
    CPlayerInfo* info = pp->m_pObject[id];
    CRemotePlayer* rp = info ? info->m_pPlayer : nullptr;   // no nullptr check (same as in the original)
    if (!rp->m_byteUnk10A) return;
    if (rp->m_byteUnk10A == 0x20) return;
    m_byteSpectateType = 1;
    m_nSpectateID = id;
    m_bSpectateProcessed = 0;
}

// 0x10004290: what the camera is aimed at within 70 m: object (40 m), vehicle (40 m), player and actor (20 m).
// The ray is cut at the first obstacle found by CWorld::ProcessLineOfSight.
bool CLocalPlayer::GetCameraTargets(uint16_t* out) {
    float* aim = game::orig::GetLocalCameraAim();   // front[3], source[3]
    void* hitEntity = nullptr;
    VECTOR from{aim[0] + aim[3], aim[1] + aim[4], aim[2] + aim[5]};
    uint8_t colPoint[0x2C];
    out[0] = out[1] = out[2] = out[3] = 0xFFFF;
    auto rayEnd = [&] {
        return VECTOR{static_cast<float>(static_cast<double>(aim[0]) * 70.0f + aim[3]),
                      static_cast<float>(static_cast<double>(aim[1]) * 70.0f + aim[4]),
                      static_cast<float>(static_cast<double>(aim[2]) * 70.0f + aim[5])};
    };
    auto clip = [&](VECTOR& end) {
        if (hitEntity) end = *reinterpret_cast<VECTOR*>(colPoint);   // CColPoint::m_vecPoint
    };
    VECTOR to = rayEnd();
    game::orig::ProcessLineOfSight(&from, &to, colPoint, &hitEntity, 1, 0, 0, 0, 0, 0, 0, 0);
    clip(to);
    uint16_t id = Pools()->m_pObject->FindAlongRay(40.0f, &from, &to);
    if (id != 0xFFFF) out[0] = id;

    to = rayEnd();
    game::orig::ProcessLineOfSight(&from, &to, colPoint, &hitEntity, 1, 0, 0, 1, 0, 0, 0, 0);
    clip(to);
    id = Pools()->m_pVehicle->FindAlongRay(40.0f, &from, &to, 0x3F800000);
    if (id != 0xFFFF) out[1] = id;

    to = rayEnd();
    game::orig::ProcessLineOfSight(&from, &to, colPoint, &hitEntity, 1, 1, 0, 1, 0, 0, 0, 0);
    clip(to);
    id = Pools()->m_pPlayer->FindAlongRay(20.0f, &from, &to, 0x3F400000);
    if (id != 0xFFFF) out[2] = id;
    id = Pools()->m_pActor->FindAlongRay(20.0f, &from, &to, 0x3F400000);
    if (id != 0xFFFF) out[3] = id;
    return true;
}

// 0x10004550: RPC CameraTarget, at most every 100 ms and only on a change (if the server turned it on).
void CLocalPlayer::ProcessCameraTarget() {
    if (!samp::pNetGame()->m_bUpdateCameraTarget) {
        m_cameraTarget[0] = m_cameraTarget[1] = m_cameraTarget[2] = m_cameraTarget[3] = 0xFFFF;
        return;
    }
    if (GetTickCount() - m_lastCameraTargetTick <= 100) return;
    uint16_t t[4];
    GetCameraTargets(t);
    if (t[0] != m_cameraTarget[0] || t[1] != m_cameraTarget[1] || t[2] != m_cameraTarget[2] || t[3] != m_cameraTarget[3]) {
        BitStream bs;
        bs.Write(reinterpret_cast<const char*>(t), 8);
        Rak()->RPC(&g_rpcCameraTarget, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
        std::memcpy(m_cameraTarget, t, sizeof(t));
    }
    m_lastCameraTargetTick = GetTickCount();
}

// 0x100046A0: debug labels over camera targets (flag 0x10118988).
void CLocalPlayer::DrawCameraTargetLabels() {
    if (!DebugCameraTargets()) return;
    char text[257] = {};
    CLabelRenderer* r = samp::pLabelRenderer();
    r->Begin();
    auto drawAt = [&](CEntity* e) {
        MATRIX4X4 m;
        e->GetMatrix(&m);
        if (void* edit = samp::Var<void*>(samp::addr::pObjEditA)) samp::Thiscall<void>(0x10071630, edit, &m, 1.0f);
        VECTOR pos = m.pos;
        samp::pLabelRenderer()->Draw(&pos, text, 0xFFD47B75, 1, 0);
    };
    NetGamePools* pools = Pools();
    if (m_cameraTarget[0] != 0xFFFF) {
        std::sprintf(text, "CAMERA_TARGET_TYPE_OBJECT: ID(%u)", static_cast<unsigned>(m_cameraTarget[0]));
        CObjectPool* op = pools->m_pObject;
        uint16_t id = m_cameraTarget[0];
        if (id <= 1000 && op->m_bNotEmpty[id] && op->m_pObject[id]) drawAt(op->m_pObject[id]);
    }
    if (m_cameraTarget[1] != 0xFFFF) {
        std::sprintf(text, "CAMERA_TARGET_TYPE_VEHICLE: ID(%u)", static_cast<unsigned>(m_cameraTarget[1]));
        CVehiclePool* vp = pools->m_pVehicle;
        uint16_t id = m_cameraTarget[1];
        if (id < MAX_VEHICLES && vp->m_bNotEmpty[id] && vp->m_pObject[id]) drawAt(vp->m_pObject[id]);
    }
    if (m_cameraTarget[2] != 0xFFFF) {
        std::sprintf(text, "CAMERA_TARGET_TYPE_PLAYER: ID(%u)", static_cast<unsigned>(m_cameraTarget[2]));
        uint16_t id = m_cameraTarget[2];
        if (id <= MAX_PLAYERS) {
            CPlayerInfo* info = pools->m_pPlayer->m_pObject[id];
            if (info && info->m_pPlayer && info->m_pPlayer->m_pPed) drawAt(info->m_pPlayer->m_pPed);
        }
    }
    if (m_cameraTarget[3] != 0xFFFF) {
        std::sprintf(text, "CAMERA_TARGET_TYPE_ACTOR: ID(%u)", static_cast<unsigned>(m_cameraTarget[3]));
        CActorPool* ap = pools->m_pActor;
        uint16_t id = m_cameraTarget[3];
        if (id < MAX_ACTORS && ap->m_bNotEmpty[id] && ap->m_pObject[id]) drawAt(ap->m_pObject[id]);
    }
    samp::pLabelRenderer()->End();
}

// 0x10005780
void CLocalPlayer::SetInterior(uint8_t interior) {
    m_byteCurrentInterior = interior;
    BitStream bs;
    bs.Write(interior);
    Rak()->RPC(&g_rpcSetInterior, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE, 0, false);
}

// 0x10005820: RPC Chat (8-bit length). Nothing in samp.dll calls it.
void CLocalPlayer::SendCommand(const char* cmd) {
    size_t len = std::strlen(cmd);
    BitStream bs;
    uint8_t len8 = static_cast<uint8_t>(len);
    bs.Write(len8);
    bs.Write(cmd, static_cast<int>(len & 0xFF));
    Rak()->RPC(&g_rpcChat, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE, 0, false);
}

// 0x100058E0
void CLocalPlayer::SendEnterVehicleNotification(uint16_t vehId, int passenger) {
    BitStream bs;
    bs.Write(vehId);
    uint8_t p = passenger != 0;
    bs.Write(p);
    Rak()->RPC(&g_rpcEnterVehicle, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_SEQUENCED, 0, false);
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (vehId < MAX_VEHICLES && vp->m_bNotEmpty[vehId]) {
        CVehicle* veh = vp->m_pObject[vehId];
        if (veh && veh->Unk_100B6BD0()) {
            game::orig::ScriptCommand(kCmd_CameraOnVehicle, veh->GtaHandle(), 3, 2);
            CameraRestoreTick() = GetTickCount();
        }
    }
}

// 0x10005A00
void CLocalPlayer::SendExitVehicleNotification(uint16_t vehId) {
    BitStream bs;
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (vehId < MAX_VEHICLES && vp->m_bNotEmpty[vehId] && vp->m_pObject[vehId]) {
        CVehicle* veh = vp->m_pObject[vehId];
        if (!m_pPed->IsAPassenger()) m_nLastVehicle = vehId;
        if (veh->Unk_100B6BD0()) samp::pGame()->m_pCamera->Unk_1009D030();
        if (!veh->Unk_100B7570()) {
            bs.Write(vehId);
            Rak()->RPC(&g_rpcExitVehicle, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_SEQUENCED, 0, false);
        }
    }
}

// 0x10005BE0: RPC VehicleDamaged when the damage status of our vehicle changes.
void CLocalPlayer::UpdateVehicleDamage(uint16_t vehId) {
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (vehId >= MAX_VEHICLES || !vp->m_bNotEmpty[vehId] || !vp->m_pObject[vehId]) return;
    CVehicle* veh = vp->m_pObject[vehId];
    if (vehId != m_damageVehicleId) {
        m_dwLastPanels = veh->GetPanelDamageStatus();
        m_dwLastDoors = veh->GetDoorDamageStatus();
        m_byteLastLights = veh->GetLightDamageStatus();
        m_byteLastTires = veh->GetTireDamageStatus();
        m_damageVehicleId = vehId;
        return;
    }
    if (m_dwLastPanels == veh->GetPanelDamageStatus() && m_dwLastDoors == veh->GetDoorDamageStatus() &&
        m_byteLastLights == veh->GetLightDamageStatus() && m_byteLastTires == veh->GetTireDamageStatus())
        return;
    m_dwLastPanels = veh->GetPanelDamageStatus();
    m_dwLastDoors = veh->GetDoorDamageStatus();
    m_byteLastLights = veh->GetLightDamageStatus();
    m_byteLastTires = veh->GetTireDamageStatus();
    BitStream bs;
    bs.Write(m_damageVehicleId);
    bs.Write(m_dwLastPanels);
    bs.Write(m_dwLastDoors);
    bs.Write(m_byteLastLights);
    bs.Write(m_byteLastTires);
    Rak()->RPC(&g_rpcVehicleDamaged, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE, 0, false);
}

// 0x10006320: spectator mode: ID_SPECTATOR_SYNC (keys and camera position), camera on the target.
void CLocalPlayer::ProcessSpectating() {
    BitStream bs;
    uint16_t lr, ud;
    uint16_t keys = m_pPed->GetKeys(&lr, &ud);
    MATRIX4X4 cam;
    samp::pGame()->m_pCamera->GetMatrix(&cam);
    CPlayerPool* pp = Pools()->m_pPlayer;
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (!pp || !vp) return;
#pragma pack(push, 1)
    struct { uint16_t lr, ud, keys; VECTOR pos; } spec{lr, ud, keys, cam.pos};
#pragma pack(pop)
    static_assert(sizeof(spec) == 0x12);
    if (GetTickCount() - m_lastSpectatorSync > GetOnfootSendRate()) {
        m_lastSpectatorSync = GetTickCount();
        uint8_t id = ID_SPECTATOR_SYNC;
        bs.Write(id);
        bs.Write(reinterpret_cast<const char*>(&spec), sizeof(spec));
        Rak()->Send(&bs, raknet::HIGH_PRIORITY, raknet::UNRELIABLE, 1);
        if (GetTickCount() - m_lastAimSync > GetOnfootSendRate() * 2) {
            m_lastAimSync = GetTickCount();
            SendAimSyncData();
        }
    }
    samp::pGame()->Unk_100A1680(0);
    m_pPed->SetHealth(100.0f);
    m_pPed->Teleport(spec.pos.X, spec.pos.Y, spec.pos.Z + 20.0f);   // the ped hangs above the camera

    if (m_byteSpectateType == 1) {
        uint16_t id = static_cast<uint16_t>(m_nSpectateID);
        if (id >= MAX_PLAYERS || !pp->m_bNotEmpty[id]) {
            m_byteSpectateType = 0;
            m_bSpectateProcessed = 0;
        }
        if (m_byteSpectateType == 1) {
            id = static_cast<uint16_t>(m_nSpectateID);
            if (id < MAX_PLAYERS && pp->m_bNotEmpty[id]) {
                CRemotePlayer* rp = pp->GetAt(id);
                if (!rp->m_pPed || !rp->m_byteUnk10A || pp->GetAt(id)->m_byteUnk10A == 0x20) {
                    m_byteSpectateType = 0;
                    m_bSpectateProcessed = 0;
                }
            }
        }
    }
    if (m_bSpectateProcessed) return;
    if (m_byteSpectateType == 0) {
        m_pPed->Unk_100ABCE0(0.0f, 0.0f, 10.0f);
        samp::pGame()->m_pCamera->SetPosition(50.0f, 50.0f, 50.0f, 0.0f, 0.0f, 0.0f);
        samp::pGame()->m_pCamera->LookAt(60.0f, 60.0f, 50.0f, 2);
    } else if (m_byteSpectateType == 1) {
        uint16_t id = static_cast<uint16_t>(m_nSpectateID);
        if (!pp->GetSlotState(id)) return;
        CPlayerPed* ped = pp->GetAt(id)->m_pPed;
        if (!ped) return;
        game::orig::ScriptCommand(kCmd_CameraOnPed, ped->GtaHandle(), static_cast<uint32_t>(m_byteSpectateMode), 2);
    } else if (m_byteSpectateType == 2) {
        uint16_t id = static_cast<uint16_t>(m_nSpectateID);
        if (!vp->GetSlotState(id)) return;
        CVehicle* veh = vp->GetAt(id);
        if (!veh) return;
        game::orig::ScriptCommand(kCmd_CameraOnVehicle, veh->GtaHandle(), static_cast<uint32_t>(m_byteSpectateMode), 2);
    } else {
        return;
    }
    m_bSpectateProcessed = 1;
}

namespace {
void SendDamage(int* rpcId, bool bit, uint16_t id, float damage, int weapon, int bodyPart) {
    BitStream bs;
    if (bit) bs.Write1(); else bs.Write0();
    bs.Write(id);
    bs.Write(damage);
    bs.Write(weapon);
    bs.Write(bodyPart);
    Rak()->RPC(rpcId, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
}
}

// 0x10006670: damage the local player took from playerId (bit 1; OnPlayerTakeDamage in open.mp).
// Called from OnPedDamage when the victim is the local ped. The damage is multiplied by 0.33.
void CLocalPlayer::SendTakeDamage(uint16_t playerId, float damage, int weapon, int bodyPart) {
    float d = static_cast<float>(static_cast<double>(damage) * 0.33f);
    SendDamage(&g_rpcGiveTakeDamage, true, playerId, d, weapon, bodyPart);
}

// 0x10006780: damage the local player dealt to playerId (bit 0; OnPlayerGiveDamage in open.mp).
void CLocalPlayer::SendGiveDamage(uint16_t playerId, float damage, int weapon, int bodyPart) {
    float d = static_cast<float>(static_cast<double>(damage) * 0.33f);
    SendDamage(&g_rpcGiveTakeDamage, false, playerId, d, weapon, bodyPart);
}

// 0x10006890: damage to an actor (no multiplier).
void CLocalPlayer::SendGiveActorDamage(uint16_t actorId, float damage, int weapon, int bodyPart) {
    SendDamage(&g_rpcGiveActorDamage, false, actorId, damage, weapon, bodyPart);
}

// 0x10006BD0: who sends unoccupied sync for a vehicle without a driver: a passenger (seats 1..8), or,
// if there are none, the player closest to the vehicle (if that is us and we are within 90 m).
bool CLocalPlayer::ProcessUnoccupiedSync(uint16_t vehId, CVehicle* veh) {
    GetTickCount();
    uint8_t* gtaVeh = static_cast<uint8_t*>(veh->m_pVehicle);
    CPlayerPool* pp = Pools()->m_pPlayer;
    if (!gtaVeh || !m_pPed || veh->Unk_100B6BD0()) return false;
    uint8_t* trailerOf = *reinterpret_cast<uint8_t**>(gtaVeh + 0x460);
    if ((trailerOf && (*reinterpret_cast<uint32_t*>(trailerOf + 0x46C) & 0x100)) ||
        veh->GetDistanceFromCamera() > 90.0f || veh->Unk_1009F6D0() || veh->GetTractor()) {
        veh->m_bUnk7F = 0;
        *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(veh) + 0x83) = 0;
        return false;
    }
    uint8_t** passengers = reinterpret_cast<uint8_t**>(gtaVeh + 0x464);   // CVehicle::m_apPassengers[8]
    for (int i = 0; i <= 7; ++i) {
        uint8_t* p = passengers[i];
        if (p && *reinterpret_cast<int*>(p + 0x598) == 0) {
            if (p != reinterpret_cast<uint8_t*>(m_pPed->m_pPed)) return false;
            SendUnoccupiedData(vehId, static_cast<uint8_t>(i + 1));
            return true;
        }
    }
    int nearest = 0;
    float best = 100000.0f;
    int last = pp->m_nLastIndex;
    if (last < pp->m_localPlayerId) last = pp->m_localPlayerId;
    for (int i = 0; i <= last; ++i) {
        CPlayerPed* ped;
        if (i == pp->m_localPlayerId) {
            ped = m_pPed;
        } else {
            uint16_t id = static_cast<uint16_t>(i);
            if (id > MAX_PLAYERS || !pp->m_pObject[id] || !pp->m_pObject[id]->m_pPlayer) continue;
            ped = pp->m_pObject[id]->m_pPlayer->m_pPed;
        }
        if (!ped || !ped->Unk_1009ECC0()) continue;
        double d = ped->GetDistanceToVehicle(veh);
        if (i == 0) {
            best = static_cast<float>(d);
        } else if (d < best) {
            best = static_cast<float>(d);
            nearest = i;
        }
    }
    if (nearest == pp->m_localPlayerId && best <= 90.0f) {
        SendUnoccupiedData(vehId, 0);
        return true;
    }
    return false;
}

// 0x10006DA0: a key (pad +0x10) puts us as a passenger into the vehicle closest to the camera, within 8 m.
void CLocalPlayer::ProcessEnterNearestVehicle() {
    game::orig::PadState* pad = game::orig::GetPadState();
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (!pad->f10 || pad->f40) return;
    uint16_t id = vp->FindNearestToCamera();
    if (id >= MAX_VEHICLES || !vp->m_bNotEmpty[id]) return;
    CVehicle* veh = vp->GetAt(id);
    if (!(veh->GetDistanceFromCamera() < 8.0f)) return;
    if (m_pPed->GetCurrentWeapon() == 46) m_pPed->SetArmedWeapon(0, 0);   // parachute
    m_pPed->PutDirectlyInVehicle(veh->GtaHandle(), 1);
    SendEnterVehicleNotification(id, 1);
}

void CLocalPlayer::InjectMiscHooks() {
    RH_METHOD("CLocalPlayer::ResetAllSyncAttributes",       0x10002E70, &CLocalPlayer::ResetAllSyncAttributes);
    RH_METHOD("CLocalPlayer::ProcessHeadTracking",          0x10002F80, &CLocalPlayer::ProcessHeadTracking);
    RH_METHOD("CLocalPlayer::ApplySpecialAction",           0x100030C0, &CLocalPlayer::ApplySpecialAction);
    RH_METHOD("CLocalPlayer::UpdateSurfing",                0x10003460, &CLocalPlayer::UpdateSurfing);
    RH_METHOD("CLocalPlayer::ProcessSurfing",               0x10003600, &CLocalPlayer::ProcessSurfing);
    RH_METHOD("CLocalPlayer::GetSendRate",                  0x100039F0, &CLocalPlayer::GetSendRate);
    RH_METHOD("CLocalPlayer::SetColor",                     0x10003D50, &CLocalPlayer::SetColor);
    RH_METHOD("CLocalPlayer::GetColorAsARGB",               0x10003DA0, &CLocalPlayer::GetColorAsARGB);
    RH_METHOD("CLocalPlayer::CheckWorldBounds",             0x10003DD0, &CLocalPlayer::CheckWorldBounds);
    RH_METHOD("CLocalPlayer::CheckWorldBoundsInCar",        0x10003E30, &CLocalPlayer::CheckWorldBoundsInCar);
    RH_METHOD("CLocalPlayer::SpectateVehicle",              0x10004080, &CLocalPlayer::SpectateVehicle);
    RH_METHOD("CLocalPlayer::SpectatePlayer",               0x100040D0, &CLocalPlayer::SpectatePlayer);
    RH_METHOD("CLocalPlayer::GetCameraTargets",             0x10004290, &CLocalPlayer::GetCameraTargets);
    RH_METHOD("CLocalPlayer::ProcessCameraTarget",          0x10004550, &CLocalPlayer::ProcessCameraTarget);
    RH_METHOD("CLocalPlayer::DrawCameraTargetLabels",       0x100046A0, &CLocalPlayer::DrawCameraTargetLabels);
    RH_METHOD("CLocalPlayer::SetInterior",                  0x10005780, &CLocalPlayer::SetInterior);
    RH_METHOD("CLocalPlayer::SendCommand",                  0x10005820, &CLocalPlayer::SendCommand);
    RH_METHOD("CLocalPlayer::SendEnterVehicleNotification", 0x100058E0, &CLocalPlayer::SendEnterVehicleNotification);
    RH_METHOD("CLocalPlayer::SendExitVehicleNotification",  0x10005A00, &CLocalPlayer::SendExitVehicleNotification);
    RH_METHOD("CLocalPlayer::UpdateVehicleDamage",          0x10005BE0, &CLocalPlayer::UpdateVehicleDamage);
    RH_METHOD("CLocalPlayer::ProcessSpectating",            0x10006320, &CLocalPlayer::ProcessSpectating);
    RH_METHOD("CLocalPlayer::SendTakeDamage",               0x10006670, &CLocalPlayer::SendTakeDamage);
    RH_METHOD("CLocalPlayer::SendGiveDamage",               0x10006780, &CLocalPlayer::SendGiveDamage);
    RH_METHOD("CLocalPlayer::SendGiveActorDamage",          0x10006890, &CLocalPlayer::SendGiveActorDamage);
    RH_METHOD("CLocalPlayer::ProcessUnoccupiedSync",        0x10006BD0, &CLocalPlayer::ProcessUnoccupiedSync);
    RH_METHOD("CLocalPlayer::ProcessEnterNearestVehicle",   0x10006DA0, &CLocalPlayer::ProcessEnterNearestVehicle);
}
