// CVehiclePool: vehicles: creating them (with a queue for models that aren't loaded yet), deleting, per-frame processing.
#include "../Pools.h"
#include "../CNetGame.h"
#include "../CLocalPlayer.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../raknet/BitStream.h"
#include "../../raknet/RakClient.h"
#include "../../game/CGame.h"
#include "../../game/GameObjects.h"
#include "../../gui/CChat.h"

using raknet::BitStream;

namespace {
int g_rpcVehicleDestroyed = 136;   // 0x100E648C

// Object with the license plate textures (0x1026E8E8) [~]: +0x20 is the loaded texture "XYZSR998".
inline uint8_t*& LicensePlateHolder() { return samp::Var<uint8_t*>(0x1026E8E8); }
inline int LoadTexture(uint8_t* holder, const char* name) { return samp::Thiscall<int>(0x1006D110, holder, name); } // [~]
}

// 0x1001E2C0. GetTickCount is called for every slot.
CVehiclePool* CVehiclePool::Construct() {
    for (int i = 0; i < MAX_VEHICLES; ++i) {
        m_bNotEmpty[i] = 0;
        m_pObject[i] = nullptr;
        m_pGameObject[i] = nullptr;
        m_lastUndrivenTick[i] = GetTickCount();
    }
    for (int i = 0; i < 100; ++i) m_bIsWaiting[i] = 0;
    m_nLastIndex = 0;
    m_bNeedsToInitLicensePlates = 1;
    return this;
}

// 0x1001E910
void CVehiclePool::Destruct() {
    for (uint16_t i = 0; i < MAX_VEHICLES; ++i) Delete(i);
}

// 0x1001E260
void CVehiclePool::UpdateLastIndex() {
    int last = 0;
    for (int i = 0; i < MAX_VEHICLES; ++i)
        if (m_bNotEmpty[i]) last = i;
    m_nLastIndex = last;
}

// 0x1001E930. A slot counts as used if m_pObject is set; m_bNotEmpty isn't checked.
int CVehiclePool::New(NEW_VEHICLE* d) {
    if (m_pObject[d->wVehicleID]) {
        samp::pChat()->AddInfoMessage("Warning: vehicle %u was not deleted", static_cast<unsigned>(d->wVehicleID));
        Delete(d->wVehicleID);
    }
    m_pObject[d->wVehicleID] = samp::pGame()->NewVehicle(d->iModel, d->vecPos.X, d->vecPos.Y, d->vecPos.Z,
                                                         d->fRotation, d->byteSiren);
    if (!m_pObject[d->wVehicleID]) return 0;
    if (d->byteColor1 != -1 || d->byteColor2 != -1)
        m_pObject[d->wVehicleID]->SetColor(d->byteColor1, d->byteColor2);
    m_pObject[d->wVehicleID]->SetHealth(d->fHealth);
    m_pGameObject[d->wVehicleID] = m_pObject[d->wVehicleID]->m_pVehicle;
    m_bNotEmpty[d->wVehicleID] = 1;
    m_spawnedAt[d->wVehicleID].X = d->vecPos.X;
    m_spawnedAt[d->wVehicleID].Y = d->vecPos.Y;
    m_spawnedAt[d->wVehicleID].Z = d->vecPos.Z;
    if (d->byteInterior > 0 && m_bNotEmpty[d->wVehicleID])
        m_pObject[d->wVehicleID]->LinkToInterior(d->byteInterior);
    if (d->dwPanelDamage || d->dwDoorDamage || d->byteLightDamage)
        m_pObject[d->wVehicleID]->UpdateDamageStatus(d->dwPanelDamage, d->dwDoorDamage, d->byteLightDamage);
    m_pObject[d->wVehicleID]->SetTireDamageStatus(d->byteTireDamage);
    m_bIsActive[d->wVehicleID] = 1;
    m_bIsDestroyed[d->wVehicleID] = 0;
    m_tickWhenDestroyed[d->wVehicleID] = 0;
    UpdateLastIndex();
    return 1;
}

// 0x1001E330
int CVehiclePool::Delete(uint16_t id) {
    if (id >= MAX_VEHICLES || !m_bNotEmpty[id] || !m_pObject[id]) return 0;
    m_pObject[id]->Unk_100B7950();
    CVehicle* veh = m_pObject[id];
    m_bNotEmpty[id] = 0;
    if (veh) {
        auto vtbl = *reinterpret_cast<void(__thiscall***)(CVehicle*, int)>(veh);
        vtbl[0](veh, 1);                                // scalar deleting dtor
    }
    m_pObject[id] = nullptr;
    m_pGameObject[id] = nullptr;
    UpdateLastIndex();
    return 1;
}

// 0x10001110
CVehicle* CVehiclePool::GetAt(uint16_t id) {
    if (id < MAX_VEHICLES && m_bNotEmpty[id]) return m_pObject[id];
    return nullptr;
}

// 0x10001140
int CVehiclePool::GetSlotState(uint16_t id) {
    if (id >= MAX_VEHICLES) return 0;
    return m_bNotEmpty[id];
}

// 0x1001E3B0. Doesn't check the range of id or nullptr.
void CVehiclePool::LinkToInterior(uint16_t id, int interior) {
    if (m_bNotEmpty[id]) m_pObject[id]->LinkToInterior(interior);
}

// 0x1001E3E0 — RPC SetVehicleParamsForPlayer.
void CVehiclePool::SetParamsForPlayer(uint16_t id, uint8_t objective, uint8_t doorsLocked) {
    if (id >= MAX_VEHICLES || !m_bNotEmpty[id]) return;
    CVehicle* veh = m_pObject[id];
    if (!veh || !m_bIsActive[id]) return;
    if (objective) {
        veh->m_bShowMarker = 1;
        veh->m_dwMarker = 0;
    }
    veh->SetDoorsLocked(doorsLocked);
}

// 0x1001E440. The search starts at ID 1; the upper 16 bits of eax are garbage in the original.
uint16_t CVehiclePool::FindIDFromGtaPtr(void* gtaVehicle) {
    for (int i = 1; i <= m_nLastIndex; ++i)
        if (gtaVehicle == m_pGameObject[i]) return static_cast<uint16_t>(i);
    return 0xFFFF;
}

// 0x1001E470. Doesn't check the range of id.
int CVehiclePool::GetRefFromId(int id) {
    if (m_pGameObject[id]) return game::orig::GetVehicleRef(m_pGameObject[id]);
    return 0xFFFF;
}

// 0x1001E4B0: the active vehicle closest to the camera (within 10000).
uint16_t CVehiclePool::FindNearestToCamera() {
    float best = 10000.0f;
    uint16_t bestId = 0xFFFF;
    for (uint16_t i = 0; static_cast<int>(i) <= m_nLastIndex; ++i) {
        if (i >= MAX_VEHICLES || !m_bNotEmpty[i] || !m_bIsActive[i]) continue;
        double d = m_pObject[i]->GetDistanceFromCamera();
        if (d < best) {
            best = static_cast<float>(d);
            bestId = i;
        }
    }
    return bestId;
}

// 0x1001E620
void CVehiclePool::ProcessLicensePlates() {
    if (!m_bNeedsToInitLicensePlates) return;
    if (LicensePlateHolder() && !*reinterpret_cast<int*>(LicensePlateHolder() + 0x20))
        *reinterpret_cast<int*>(LicensePlateHolder() + 0x20) = LoadTexture(LicensePlateHolder(), "XYZSR998");
    for (uint16_t i = 0; static_cast<int>(i) <= m_nLastIndex; ++i)
        if (m_bNotEmpty[i]) m_pObject[i]->Unk_100B7900();
}

// 0x1001E690
void CVehiclePool::Unk_1001E690() {
    for (uint16_t i = 0; static_cast<int>(i) <= m_nLastIndex; ++i)
        if (m_bNotEmpty[i]) m_pObject[i]->Unk_100B7950();
}

// 0x1001E6D0: is there a vehicle within 300 m of the player that crosses the segment.
bool CVehiclePool::IsLineBlocked(VECTOR* from, VECTOR* to) {
    for (int i = 0; i <= m_nLastIndex; ++i) {
        if (!m_bNotEmpty[i]) continue;
        CVehicle* veh = m_pObject[i];
        if (!veh || !veh->Unk_1009ECC0()) continue;
        if (!(veh->GetDistanceFromLocalPlayerPed() < 300.0f)) continue;
        if (veh->Unk_1009F5D0()) continue;
        if (veh->Unk_1009F4F0(from, to, 1)) return true;
    }
    return false;
}

// 0x1001E760: the vehicle hit by the ray from->to (CWorld::ProcessLineOfSight, vehicles only).
uint16_t CVehiclePool::FindIDByLineOfSight(int, VECTOR* from, VECTOR* to) {
    uint8_t colPoint[0x2C];
    void* entity = nullptr;
    game::orig::ProcessLineOfSight(from, to, colPoint, &entity, 0, 1, 0, 0, 0, 0, 0, 0);
    if (!entity) return 0xFFFF;
    for (int i = 1; i <= m_nLastIndex; ++i)
        if (entity == m_pGameObject[i]) return static_cast<uint16_t>(i);
    return 0xFFFF;
}

// 0x1001E7E0: like CActorPool::FindAlongRay, but skips vehicles with Unk_100B6B90 and uses radius 1.0.
uint16_t CVehiclePool::FindAlongRay(float maxDist, VECTOR* from, VECTOR* to, int unused) {
    struct { VECTOR v; int w; } a{*from, unused}, b{*to, unused};
    float best = 100000.0f;
    uint16_t bestId = 0xFFFF;
    for (int i = 0; i <= m_nLastIndex; ++i) {
        if (!m_bNotEmpty[i]) continue;
        CVehicle* veh = m_pObject[i];
        if (!veh || !veh->Unk_1009ECC0()) continue;
        if (!(veh->GetDistanceFromLocalPlayerPed() < maxDist)) continue;
        if (veh->Unk_100B6B90()) continue;
        VECTOR pt;
        veh->Unk_1009E7E0(&pt);
        if (!game::orig::IsLineOfSightClear(&a.v, &b.v, veh->GtaEntity(), &pt, 1.0f, 1)) continue;
        double d = veh->GetDistanceFromPoint(from->X, from->Y, from->Z);
        if (d < best) {
            best = static_cast<float>(d);
            bestId = static_cast<uint16_t>(i);
        }
    }
    return bestId;
}

// 0x1001EAE0: RPC VehicleDestroyed is only sent by whoever was in the vehicle last.
void CVehiclePool::SendVehicleDestroyed(uint16_t id) {
    CLocalPlayer* lp = samp::pNetGame()->m_pPools->m_pPlayer->m_pLocalPlayer;
    if (lp->m_nLastVehicle != id) return;
    BitStream bs;
    bs.Write(id);
    samp::pNetGame()->m_pRakClient->RPC(&g_rpcVehicleDestroyed, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_SEQUENCED, 0, false);
    samp::pNetGame()->m_pPools->m_pPlayer->m_pLocalPlayer->m_nLastVehicle = 0xFFFF;
}

// 0x1001EBC0: creates vehicles whose models have finished loading. Trains (537, 538) pull three carriages with the next IDs.
void CVehiclePool::ProcessWaitingList() {
    for (int i = 0; i < 100; ++i) {
        if (!m_bIsWaiting[i]) continue;
        NEW_VEHICLE* d = &m_waitingList[i];
        if (!samp::pGame()->IsModelLoaded(d->iModel)) continue;
        New(d);
        if (d->iModel == 537) {
            ++d->wVehicleID;
            d->iModel = 569;
            New(d);
            ++d->wVehicleID;
            New(d);
            ++d->wVehicleID;
            New(d);
        }
        if (d->iModel == 538) {
            ++d->wVehicleID;
            d->iModel = 570;
            New(d);
            ++d->wVehicleID;
            New(d);
            ++d->wVehicleID;
            New(d);
        }
        m_bIsWaiting[i] = 0;
    }
}

// 0x1001EC80
void CVehiclePool::Process() {
    uint32_t now = GetTickCount();
    CLocalPlayer* lp = samp::pNetGame()->m_pPools->m_pPlayer->m_pLocalPlayer;
    int sent = 0;   // unoccupied syncs per frame, at most three
    for (uint16_t i = 0; static_cast<int>(i) <= m_nLastIndex; ++i) {
        if (i >= MAX_VEHICLES || m_bNotEmpty[i] != 1) continue;
        CVehicle* veh = m_pObject[i];
        if (!m_bIsActive[i]) continue;
        if (m_bIsDestroyed[i] && static_cast<int>(now - m_tickWhenDestroyed[i]) > 15000) {
            Delete(i);
            continue;
        }
        veh->Unk_100B6900(veh->Unk_100B6B60() == 0);
        if (veh->GetHealth() == 0.0f) {
            SendVehicleDestroyed(i);
            if (!m_bIsDestroyed[i]) {
                m_bIsDestroyed[i] = 1;
                m_tickWhenDestroyed[i] = GetTickCount();
            }
            continue;
        }
        float camDist = static_cast<float>(veh->GetDistanceFromCamera());
        if (veh->GetVehicleSubtype() != 4 && camDist < 200.0f && veh->Unk_100B6B20()) {
            SendVehicleDestroyed(i);
            continue;
        }
        if (!veh->Unk_100B6BD0() && (!veh->Unk_100B74E0() || !veh->GetTractor()) && sent < 3 &&
            static_cast<int>(now - m_lastUndrivenTick[i]) > 100 && lp->ProcessUnoccupiedSync(i, veh)) {
            m_lastUndrivenTick[i] = GetTickCount();
            ++sent;
        }
        if (!samp::pNetGame()->m_pSettings->m_bManualVehEngine) {
            // engine and lights: -1 means the server didn't set them; then the engine is on when there is a driver
            if (veh->GetEngineState() == -1) veh->SetEngineState(veh->Unk_100B6850() != 0);
            else if (veh->GetEngineState() == 0) veh->SetEngineState(0);
            else if (veh->GetEngineState() == 1) veh->SetEngineState(1);
            if (veh->GetLightsState() == 0) veh->SetLightsState(0);
            else if (veh->GetLightsState() == 1) veh->SetLightsState(1);
        } else {
            veh->SetEngineState(veh->GetEngineState() > 0);
            veh->SetLightsState(veh->GetLightsState() > 0);
        }
        if (veh->m_pVehicle != m_pGameObject[i]) m_pGameObject[i] = veh->m_pVehicle;
        veh->Unk_100B6AA0();
        veh->Unk_100B6E50();
    }
}

void InjectVehiclePoolHooks() {
    RH_METHOD("CVehiclePool::CVehiclePool",        0x1001E2C0, &CVehiclePool::Construct);
    RH_METHOD("CVehiclePool::~CVehiclePool",       0x1001E910, &CVehiclePool::Destruct);
    RH_METHOD("CVehiclePool::UpdateLastIndex",     0x1001E260, &CVehiclePool::UpdateLastIndex);
    RH_METHOD("CVehiclePool::New",                 0x1001E930, &CVehiclePool::New);
    RH_METHOD("CVehiclePool::Delete",              0x1001E330, &CVehiclePool::Delete);
    RH_METHOD("CVehiclePool::GetAt",               0x10001110, &CVehiclePool::GetAt);
    RH_METHOD("CVehiclePool::GetSlotState",        0x10001140, &CVehiclePool::GetSlotState);
    RH_METHOD("CVehiclePool::LinkToInterior",      0x1001E3B0, &CVehiclePool::LinkToInterior);
    RH_METHOD("CVehiclePool::SetParamsForPlayer",  0x1001E3E0, &CVehiclePool::SetParamsForPlayer);
    RH_METHOD("CVehiclePool::FindIDFromGtaPtr",    0x1001E440, &CVehiclePool::FindIDFromGtaPtr);
    RH_METHOD("CVehiclePool::GetRefFromId",        0x1001E470, &CVehiclePool::GetRefFromId);
    RH_METHOD("CVehiclePool::FindNearestToCamera", 0x1001E4B0, &CVehiclePool::FindNearestToCamera);
    RH_METHOD("CVehiclePool::ProcessLicensePlates",0x1001E620, &CVehiclePool::ProcessLicensePlates);
    RH_METHOD("CVehiclePool::Unk_1001E690",        0x1001E690, &CVehiclePool::Unk_1001E690);
    RH_METHOD("CVehiclePool::IsLineBlocked",       0x1001E6D0, &CVehiclePool::IsLineBlocked);
    RH_METHOD("CVehiclePool::FindIDByLineOfSight", 0x1001E760, &CVehiclePool::FindIDByLineOfSight);
    RH_METHOD("CVehiclePool::FindAlongRay",        0x1001E7E0, &CVehiclePool::FindAlongRay);
    RH_METHOD("CVehiclePool::SendVehicleDestroyed",0x1001EAE0, &CVehiclePool::SendVehicleDestroyed);
    RH_METHOD("CVehiclePool::ProcessWaitingList",  0x1001EBC0, &CVehiclePool::ProcessWaitingList);
    RH_METHOD("CVehiclePool::Process",             0x1001EC80, &CVehiclePool::Process);
}
