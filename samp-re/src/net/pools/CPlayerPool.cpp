// CPlayerPool and CPlayerInfo: players on the server: slots, nicks, creating CRemotePlayer.
#include "../../core/SehFilter.h"
#include "../Pools.h"
#include "../CNetGame.h"
#include "../CLocalPlayer.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../core/OrigCrt.h"
#include "../../game/CGame.h"
#include "../../game/GameObjects.h"
#include <cstring>

namespace {
// The original's __except filter (0x10060270): prints "Warning(tag): Exception ..." to the chat and lets
// execution continue the first 10 times.
int ExceptionFilter(DWORD code, EXCEPTION_POINTERS* ep, const char* tag) {
    return samp::SehFilter(code, ep, tag);
}
inline int& PlayerPoolProcessCounter() { return samp::Var<int>(0x10118A44); }

// CPlayerPed: +0x4C int[10] slot is used, +0x27C CObject*[10] attached objects.
// In the original this is an inlined CPlayerPed::GetAttachedObject (0x10013330).
inline int*      AttachedUsed(CPlayerPed* ped)    { return reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(ped) + 0x4C); }
inline CObject** AttachedObjects(CPlayerPed* ped) { return reinterpret_cast<CObject**>(reinterpret_cast<uint8_t*>(ped) + 0x27C); }

// Looks through the objects attached to a ped for the one with this GTA entity.
bool FindAttached(CPlayerPed* ped, void* gtaEntity, CObject** out) {
    for (int i = 0; i < 10; ++i) {
        if (i >= 0 && i < 10 && AttachedUsed(ped)[i] && AttachedObjects(ped)[i] &&
            AttachedObjects(ped)[i]->GtaEntity() == gtaEntity) {
            *out = AttachedUsed(ped)[i] ? AttachedObjects(ped)[i] : nullptr;
            return true;
        }
    }
    return false;
}

// GetAt as inlined in the original, without bounds checks: info ? info->m_pPlayer : nullptr.
inline CRemotePlayer* PlayerOf(CPlayerInfo* info) { return info ? info->m_pPlayer : nullptr; }
}

// 0x10001080
int CRemotePlayer::IsActive() {
    return m_pPed && m_byteUnk10A ? 1 : 0;
}

// ============================================================================
// CPlayerInfo
// ============================================================================

// 0x10013DE0
CPlayerInfo* CPlayerInfo::Construct(const char* name, int isNPC) {
    m_szNick.init();
    m_bIsNPC = isNPC;
    m_nPing = 0;
    m_nScore = 0;
    m_szNick.assign(name, std::strlen(name));
    void* mem = samp::crt::New(CRemotePlayer::kSize);
    m_pPlayer = mem ? static_cast<CRemotePlayer*>(mem)->Construct() : nullptr;
    return this;
}

// 0x10013B60
void CPlayerInfo::Destruct() {
    if (CRemotePlayer* rp = m_pPlayer) {
        rp->Destruct();
        samp::crt::Delete(rp);
        m_pPlayer = nullptr;
    }
    m_szNick.tidy();
}

// ============================================================================
// CPlayerPool
// ============================================================================

// 0x10013BE0
CPlayerPool* CPlayerPool::Construct() {
    m_localPlayerName.init();
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        m_pObject[i] = nullptr;
        m_bNotEmpty[i] = 0;
    }
    void* mem = samp::crt::New(sizeof(CLocalPlayer));   // 0x324
    m_pLocalPlayer = mem ? static_cast<CLocalPlayer*>(mem)->Construct() : nullptr;
    m_nLocalScore = 0;
    m_nLocalPing = 0;
    m_localPlayerId = 0;
    m_nLastIndex = 0;
    return this;
}

// 0x10013D40. CLocalPlayer is freed without a destructor (it is trivial).
void CPlayerPool::Destruct() {
    if (m_pLocalPlayer) samp::crt::Delete(m_pLocalPlayer);
    m_pLocalPlayer = nullptr;
    for (uint16_t i = 0; i < MAX_PLAYERS; ++i) Delete(i, 0);
    m_localPlayerName.tidy();
}

// 0x10013400
void CPlayerPool::UpdateLastIndex() {
    int last = 0;
    for (int i = 0; i < MAX_PLAYERS; ++i)
        if (m_bNotEmpty[i]) last = i;
    m_nLastIndex = last;
}

// 0x10013470. An exception in CRemotePlayer::Process is caught and the player is reset (Unk_10016E70).
int CPlayerPool::Process() {
    ++PlayerPoolProcessCounter();
    for (uint16_t i = 0; i < MAX_PLAYERS; ++i) {
        if (m_bNotEmpty[i] != 1) continue;
        __try {
            samp::Thiscall<void>(0x10016110, GetAt(i));      // CRemotePlayer::Process, no nullptr check
        } __except (ExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s001")) {
            if (GetAt(i)) GetAt(i)->Unk_10016E70();
        }
    }
    __try {
        if (m_pLocalPlayer) m_pLocalPlayer->Process();
    } __except (ExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s002")) {
    }
    return 1;
}

// 0x10013570. Reads the remote player's m_pPed without checking CPlayerInfo for nullptr.
uint16_t CPlayerPool::FindRemotePlayerIDFromGtaPtr(void* gtaPed) {
    for (uint16_t i = 0; static_cast<int>(i) <= m_nLastIndex; ++i) {
        if (i >= MAX_PLAYERS || m_bNotEmpty[i] != 1) continue;
        CPlayerPed* ped = PlayerOf(m_pObject[i])->m_pPed;
        if (ped && ped->m_pPed && gtaPed == ped->m_pPed) return PlayerOf(m_pObject[i])->m_nID;
    }
    return 0xFFFF;
}

// 0x100135F0
void CPlayerPool::Unk_100135F0() {
    if (m_pLocalPlayer && m_pLocalPlayer->m_pPed) {
        m_pLocalPlayer->m_pPed->ProcessHandPoses();
        m_pLocalPlayer->m_pPed->ProcessAttachedObjects();
    }
    int last = m_nLastIndex;
    for (uint16_t i = 0; static_cast<int>(i) <= last; ++i) {
        if (i >= MAX_PLAYERS || m_bNotEmpty[i] != 1) continue;
        CRemotePlayer* rp = PlayerOf(m_pObject[i]);
        if (!rp->m_pPed) continue;
        rp->m_pPed->ProcessHandPoses();
        rp->m_pPed->ProcessAttachedObjects();
    }
}

// 0x10013670: number of players; includeNPC == 0 leaves out bots.
int CPlayerPool::GetCount(int includeNPC) {
    int n = 0;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        uint16_t id = static_cast<uint16_t>(i);
        if (id >= MAX_PLAYERS || m_bNotEmpty[id] != 1) continue;
        if (includeNPC || !m_pObject[id]->m_bIsNPC) ++n;
    }
    return n;
}

// 0x10013790: before a restart: resets the local player's sent data and the state of remote players.
void CPlayerPool::Unk_10013790() {
    *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(m_pLocalPlayer) + 0xF4) = 0;
    *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(m_pLocalPlayer) + 0x2FE) = 0;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (m_bNotEmpty[i] != 1) continue;
        CRemotePlayer* rp = PlayerOf(m_pObject[i]);
        rp->m_byteUnk10A = 0;
        rp->m_nUnk10 = 1;
    }
}

// 0x100137F0: finds an object attached to the local or a remote player by its GTA entity.
CObject* CPlayerPool::FindAttachedObject(void* gtaEntity) {
    CObject* found;
    if (m_pLocalPlayer && m_pLocalPlayer->m_pPed && FindAttached(m_pLocalPlayer->m_pPed, gtaEntity, &found))
        return found;
    for (uint16_t i = 0; static_cast<int>(i) <= m_nLastIndex; ++i) {
        if (i >= MAX_PLAYERS || m_bNotEmpty[i] != 1) continue;
        CPlayerPed* ped = PlayerOf(m_pObject[i])->m_pPed;
        if (ped && FindAttached(ped, gtaEntity, &found)) return found;
    }
    return nullptr;
}

// 0x100138C0: remembers the flag (Unk_1009EF50) of peds that aren't in a vehicle and sets it to 1.
void CPlayerPool::Unk_100138C0() {
    int last = m_nLastIndex;
    for (uint16_t i = 0; static_cast<int>(i) <= last; ++i) {
        if (i >= MAX_PLAYERS || m_bNotEmpty[i] != 1) continue;
        CPlayerPed* ped = PlayerOf(m_pObject[i])->m_pPed;
        if (!ped || ped->Unk_100AB5E0()) continue;
        m_bSavedFlag[i] = ped->Unk_1009EF50();
        ped->Unk_1009EF20(1);
    }
}

// 0x10013930: restores the flag saved by Unk_100138C0.
void CPlayerPool::Unk_10013930() {
    int last = m_nLastIndex;
    for (uint16_t i = 0; static_cast<int>(i) <= last; ++i) {
        if (i >= MAX_PLAYERS || m_bNotEmpty[i] != 1) continue;
        CPlayerPed* ped = PlayerOf(m_pObject[i])->m_pPed;
        if (!ped || ped->Unk_100AB5E0()) continue;
        ped->Unk_1009EF20(m_bSavedFlag[i] != 0);
    }
}

// 0x100139A0: like CActorPool::FindAlongRay, but for the peds of remote players.
uint16_t CPlayerPool::FindAlongRay(float maxDist, VECTOR* from, VECTOR* to, int unused) {
    struct { VECTOR v; int w; } a{*from, unused}, b{*to, unused};
    float best = 100000.0f;
    uint16_t bestId = 0xFFFF;
    for (int i = 0; i <= m_nLastIndex; ++i) {
        if (!m_bNotEmpty[i]) continue;
        uint16_t id = static_cast<uint16_t>(i);
        CRemotePlayer* rp = (id <= MAX_PLAYERS && m_pObject[id]) ? m_pObject[id]->m_pPlayer : nullptr;
        CPlayerPed* ped = rp->m_pPed;                    // rp isn't checked (same as in the original)
        if (!ped || !ped->Unk_1009ECC0()) continue;
        if (!(ped->GetDistanceFromLocalPlayerPed() < maxDist)) continue;
        VECTOR pt;
        ped->Unk_1009E7E0(&pt);
        if (!game::orig::IsLineOfSightClear(&a.v, &b.v, ped->GtaEntity(), &pt, 1.5f, 1)) continue;
        double d = ped->GetDistanceFromPoint(from->X, from->Y, from->Z);
        if (d < best) {
            best = static_cast<float>(d);
            bestId = static_cast<uint16_t>(i);
        }
    }
    return bestId;
}

// 0x10013CB0. reason is unused.
int CPlayerPool::Delete(uint16_t id, uint8_t) {
    if (id >= MAX_PLAYERS || !m_bNotEmpty[id] || !m_pObject[id]) return 0;
    CLocalPlayer* lp = m_pLocalPlayer;
    if (lp && lp->m_bIsSpectating && lp->m_nSpectateID == id) lp->SetSpectating(0);
    CPlayerInfo* info = m_pObject[id];
    m_bNotEmpty[id] = 0;
    if (info) {
        info->Destruct();
        samp::crt::Delete(info);
    }
    m_pObject[id] = nullptr;
    UpdateLastIndex();
    return 1;
}

// 0x10013E80. The limit is id <= 1004 (one more than the array holds, same as in the original);
// with a bad id the created CPlayerInfo leaks.
int CPlayerPool::New(uint16_t id, const char* name, int isNPC) {
    void* mem = samp::crt::New(sizeof(CPlayerInfo));
    CPlayerInfo* info = mem ? static_cast<CPlayerInfo*>(mem)->Construct(name, isNPC) : nullptr;
    if (id > MAX_PLAYERS) return 0;
    m_pObject[id] = info;
    if (!info) return 0;
    info->m_pPlayer->m_nID = id;
    if (isNPC) PlayerOf(m_pObject[id])->m_bIsNPC = 1;
    m_bNotEmpty[id] = 1;
    UpdateLastIndex();
    return 1;
}

// 0x100010B0
int CPlayerPool::GetSlotState(uint16_t id) {
    if (id >= MAX_PLAYERS) return 0;
    return m_bNotEmpty[id];
}

// 0x100010F0. The limit is id <= 1004.
CRemotePlayer* CPlayerPool::GetAt(uint16_t id) {
    if (id <= MAX_PLAYERS && m_pObject[id]) return m_pObject[id]->m_pPlayer;
    return nullptr;
}

// 0x10001A30
CLocalPlayer* CPlayerPool::GetLocalPlayer() { return m_pLocalPlayer; }

void InjectPlayerPoolHooks() {
    RH_METHOD("CRemotePlayer::IsActive",                   0x10001080, &CRemotePlayer::IsActive);
    RH_METHOD("CPlayerInfo::CPlayerInfo",                  0x10013DE0, &CPlayerInfo::Construct);
    RH_METHOD("CPlayerInfo::~CPlayerInfo",                 0x10013B60, &CPlayerInfo::Destruct);
    RH_METHOD("CPlayerPool::CPlayerPool",                  0x10013BE0, &CPlayerPool::Construct);
    RH_METHOD("CPlayerPool::~CPlayerPool",                 0x10013D40, &CPlayerPool::Destruct);
    RH_METHOD("CPlayerPool::UpdateLastIndex",              0x10013400, &CPlayerPool::UpdateLastIndex);
    RH_METHOD("CPlayerPool::Process",                      0x10013470, &CPlayerPool::Process);
    RH_METHOD("CPlayerPool::FindRemotePlayerIDFromGtaPtr", 0x10013570, &CPlayerPool::FindRemotePlayerIDFromGtaPtr);
    RH_METHOD("CPlayerPool::Unk_100135F0",                 0x100135F0, &CPlayerPool::Unk_100135F0);
    RH_METHOD("CPlayerPool::GetCount",                     0x10013670, &CPlayerPool::GetCount);
    RH_METHOD("CPlayerPool::Unk_10013790",                 0x10013790, &CPlayerPool::Unk_10013790);
    RH_METHOD("CPlayerPool::FindAttachedObject",           0x100137F0, &CPlayerPool::FindAttachedObject);
    RH_METHOD("CPlayerPool::Unk_100138C0",                 0x100138C0, &CPlayerPool::Unk_100138C0);
    RH_METHOD("CPlayerPool::Unk_10013930",                 0x10013930, &CPlayerPool::Unk_10013930);
    RH_METHOD("CPlayerPool::FindAlongRay",                 0x100139A0, &CPlayerPool::FindAlongRay);
    RH_METHOD("CPlayerPool::Delete",                       0x10013CB0, &CPlayerPool::Delete);
    RH_METHOD("CPlayerPool::New",                          0x10013E80, &CPlayerPool::New);
    RH_METHOD("CPlayerPool::GetSlotState",                 0x100010B0, &CPlayerPool::GetSlotState);
    RH_METHOD("CPlayerPool::GetAt",                        0x100010F0, &CPlayerPool::GetAt);
    RH_METHOD("CPlayerPool::GetLocalPlayer",               0x10001A30, &CPlayerPool::GetLocalPlayer);
}
