// Simple pools: gang zones, 3D text labels, actors, menus, pickups, objects, textdraws.
// CNetGame calls the constructors and destructors (InitPools/Reset*Pool) by the addresses in PoolDesc,
// so they are hooked as Construct/Destruct.
#include "../Pools.h"
#include "../CNetGame.h"
#include "../CDownloader.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../core/OrigCrt.h"
#include "../../raknet/BitStream.h"
#include "../../raknet/RakClient.h"
#include "../../game/CGame.h"
#include "../../game/GameObjects.h"
#include "../../gui/CChat.h"
#include <cstring>

using raknet::BitStream;

namespace {
// IDs of RPCs the pools send to the server (static ints in .rdata in the original).
int g_rpcMenuSelect     = 132;  // 0x100E5954
int g_rpcMenuQuit       = 140;  // 0x100E5950
int g_rpcPickedUpPickup = 131;  // 0x100E60E0
int g_rpcPickedUpWeapon = 97;   // 0x100E60E4

inline constexpr uintptr_t kCmd_DestroyPickup        = 0x100E60CC; // SCRIPT_COMMAND { 0x0215, "i" }
inline constexpr uintptr_t kCmd_HasPickupBeenCollected = 0x100E60B8; // SCRIPT_COMMAND { 0x0214, "i" }

// Gang zone flashing: one shared flag and the time it last flipped (every 500 ms).
inline uint8_t&  GangZoneFlashState() { return samp::Var<uint8_t>(0x10118860); }
inline uint32_t& GangZoneFlashTick()  { return samp::Var<uint32_t>(0x10118864); }
// Time of the previous CObjectPool::Process.
inline uint32_t& ObjectPoolLastTick() { return samp::Var<uint32_t>(0x10118A34); }

// Menu row table: GXT keys "000".."011" (column 0) and "100".."111" (column 1), 0x20 bytes each.
inline const char* MenuRowKey(int column, int row) {
    return reinterpret_cast<const char*>(samp::VA(0x100FE0CC + row * 0x40 + column * 0x20));
}

raknet::RakClientInterface* Rak() { return samp::pNetGame()->m_pRakClient; }
}

// ============================================================================
// CGangZonePool
// ============================================================================

// 0x10002100
CGangZonePool* CGangZonePool::Construct() {
    for (int i = 0; i < MAX_GANG_ZONES; ++i) {
        m_pObject[i] = nullptr;
        m_bNotEmpty[i] = 0;
    }
    return this;
}

// 0x10002130: zones are allocated with malloc but freed with operator delete (both use the same CRT heap).
void CGangZonePool::Destruct() {
    for (int i = 0; i < MAX_GANG_ZONES; ++i) {
        if (m_pObject[i]) {
            samp::crt::Delete(m_pObject[i]);
            m_pObject[i] = nullptr;
        }
    }
}

// 0x10002160. Doesn't check the range of id (same as in the original).
void CGangZonePool::NewImpl(uint16_t id, float minX, float minY, float maxX, float maxY, uint32_t color) {
    if (m_pObject[id]) {
        samp::crt::Delete(m_pObject[id]);
        m_pObject[id] = nullptr;
        m_bNotEmpty[id] = 0;
    }
    auto* zone = static_cast<GANGZONE*>(samp::crt::Malloc(sizeof(GANGZONE)));
    if (!zone) return;
    zone->fMinX = minX;
    zone->fMaxY = maxY;
    zone->fMaxX = maxX;
    zone->fMinY = minY;
    zone->dwColor = color;
    zone->dwAltColor = color;
    m_pObject[id] = zone;
    m_bNotEmpty[id] = 1;
}

// 0x100021E0
void CGangZonePool::FlashImpl(uint16_t id, uint32_t color) {
    if (m_pObject[id]) m_pObject[id]->dwAltColor = color;
}

// 0x10002200
void CGangZonePool::StopFlashImpl(uint16_t id) {
    if (m_pObject[id]) m_pObject[id]->dwAltColor = m_pObject[id]->dwColor;
}

// 0x10002220
void CGangZonePool::DeleteImpl(uint16_t id) {
    if (m_pObject[id]) {
        samp::crt::Delete(m_pObject[id]);
        m_pObject[id] = nullptr;
        m_bNotEmpty[id] = 0;
    }
}

// 0x10002250: called from the radar drawing hook. The flash flag is read again after every zone.
void CGangZonePool::DrawImpl() {
    uint32_t now = GetTickCount();
    if (static_cast<int>(now - GangZoneFlashTick()) >= 500) {
        GangZoneFlashState() = ~GangZoneFlashState();
        GangZoneFlashTick() = now;
    }
    for (int i = 0; i < MAX_GANG_ZONES; ++i) {
        if (!m_bNotEmpty[i]) continue;
        GANGZONE* zone = m_pObject[i];
        uint32_t color = GangZoneFlashState() ? zone->dwAltColor : zone->dwColor;
        samp::pGame()->DrawGangZone(&zone->fMinX, color);
    }
}

// ============================================================================
// CLabelPool
// ============================================================================

namespace {
void ClearLabel(TEXT_LABEL& l) { std::memset(&l, 0, sizeof(l)); }
}

// 0x10001180
CLabelPool* CLabelPool::Construct() {
    for (int i = 0; i < MAX_TEXT_LABELS; ++i) {
        ClearLabel(m_labels[i]);
        m_bNotEmpty[i] = 0;
    }
    return this;
}

// 0x100015D0
void CLabelPool::Destruct() {
    for (uint16_t i = 0; i < MAX_TEXT_LABELS; ++i)
        if (m_bNotEmpty[i]) Delete(i);
}

// 0x100011C0. The old text is freed, but m_bNotEmpty isn't cleared until the end of the function.
void CLabelPool::NewImpl(uint16_t id, char* text, uint32_t color, float x, float y, float z, float drawDist,
                     uint8_t testLOS, uint16_t attachedPlayer, uint16_t attachedVehicle) {
    if (id >= MAX_TEXT_LABELS) return;
    TEXT_LABEL& l = m_labels[id];
    if (m_bNotEmpty[id]) {
        if (l.pText) samp::crt::Free(l.pText);
        ClearLabel(l);
    }
    l.pText = static_cast<char*>(samp::crt::Calloc(1, std::strlen(text) + 1));
    std::strcpy(l.pText, text);
    if (std::strlen(l.pText) < 400) game::orig::InsertControlKeys(l.pText, 399);
    l.dwColor = (color << 24) | (color >> 8);   // RGBA → ARGB
    l.vecPos = {x, y, z};
    l.fDrawDistance = drawDist;
    l.bTestLOS = testLOS;
    l.wAttachedToPlayer = attachedPlayer;
    l.wAttachedToVehicle = attachedVehicle;
    m_bNotEmpty[id] = 1;
}

// 0x100012D0
int CLabelPool::DeleteImpl(uint16_t id) {
    if (id >= MAX_TEXT_LABELS || !m_bNotEmpty[id]) return 0;
    TEXT_LABEL& l = m_labels[id];
    if (l.pText) samp::crt::Free(l.pText);
    ClearLabel(l);
    m_bNotEmpty[id] = 0;
    return 1;
}

// 0x10001340: draws the 3D text labels. A label is visible if distance <= draw distance (NaN isn't visible).
void CLabelPool::DrawImpl() {
    CPlayerPed* localPed = samp::pGame()->FindPlayerPed();
    if (!localPed || !samp::pNetGame()) return;
    NetGamePools* pools = samp::pNetGame()->m_pPools;
    CPlayerPool* players = pools->m_pPlayer;
    CVehiclePool* vehicles = pools->m_pVehicle;
    if (samp::pLabelRenderer()) samp::pLabelRenderer()->Begin();

    for (int i = 0; i < MAX_TEXT_LABELS; ++i) {
        if (!m_bNotEmpty[i]) continue;
        TEXT_LABEL& l = m_labels[i];
        int opaque = (l.dwColor & 0xFF000000) == 0xFF000000;
        if (!l.pText || !*l.pText) continue;
        VECTOR pos;
        uint16_t playerId = l.wAttachedToPlayer;
        if (playerId != 0xFFFF) {
            if (playerId >= 0x3EC || !players->m_bNotEmpty[playerId]) continue;
            // IsActive is called on the result of GetAt without a nullptr check (same as in the original)
            if (!players->GetAt(playerId)->IsActive()) continue;
            CPlayerPed* ped = players->GetAt(playerId)->m_pPed;
            if (!ped) continue;
            if (!(ped->GetDistanceFromCamera() <= l.fDrawDistance)) continue;
            VECTOR bone;
            ped->GetBonePosition(8, &bone);
            pos.X = bone.X + l.vecPos.X;
            pos.Y = bone.Y + l.vecPos.Y;
            pos.Z = static_cast<float>(ped->GetDistanceFromLocalPlayerPed() * static_cast<double>(0.05f) + l.vecPos.Z + bone.Z);
        } else if (l.wAttachedToVehicle != 0xFFFF) {
            uint16_t vehId = l.wAttachedToVehicle;
            if (!vehicles->GetSlotState(vehId)) continue;
            CVehicle* veh = vehicles->GetAt(vehId);
            if (!veh) continue;
            if (!(veh->GetDistanceFromCamera() <= l.fDrawDistance)) continue;
            MATRIX4X4 m;
            veh->GetMatrix(&m);
            VECTOR offset = l.vecPos;
            game::orig::ProjectPoint(&pos, &m, &offset);
        } else {
            if (!(localPed->GetDistanceFromPoint(l.vecPos.X, l.vecPos.Y, l.vecPos.Z) <= l.fDrawDistance)) continue;
            pos = l.vecPos;
        }
        samp::pLabelRenderer()->Draw(&pos, l.pText, l.dwColor, opaque, l.bTestLOS);
    }

    if (samp::pLabelRenderer()) samp::pLabelRenderer()->End();
}

// ============================================================================
// CActorPool
// ============================================================================

// 0x100016B0
CActorPool* CActorPool::Construct() {
    for (int i = 0; i < MAX_ACTORS; ++i) {
        m_bNotEmpty[i] = 0;
        m_pObject[i] = nullptr;
        m_pGtaPed[i] = nullptr;
    }
    m_nLastIndex = 0;
    return this;
}

// 0x100018D0
void CActorPool::Destruct() {
    for (uint16_t i = 0; i < MAX_ACTORS; ++i) Delete(i);
}

// 0x10001650: highest ID in use (0 if the pool is empty).
void CActorPool::UpdateLastIndex() {
    int last = 0;
    for (int i = 0; i < MAX_ACTORS; ++i)
        if (m_bNotEmpty[i]) last = i;
    m_nLastIndex = last;
}

// 0x100016E0
int CActorPool::DeleteImpl(uint16_t id) {
    if (id >= MAX_ACTORS || !m_bNotEmpty[id] || !m_pObject[id]) return 0;
    m_bNotEmpty[id] = 0;
    CActorPed* actor = m_pObject[id];
    auto vtbl = *reinterpret_cast<void(__thiscall***)(CActorPed*, int)>(actor);
    vtbl[0](actor, 1);                                  // scalar deleting dtor
    m_pObject[id] = nullptr;
    m_pGtaPed[id] = nullptr;
    UpdateLastIndex();
    return 1;
}

// 0x100018F0
int CActorPool::NewImpl(ACTOR_ADD* data) {
    if (m_pObject[data->wActorID]) {
        samp::pChat()->AddInfoMessage("Warning: actor %u was not deleted", static_cast<unsigned>(data->wActorID));
        Delete(data->wActorID);
    }
    void* mem = samp::crt::New(CActorPed::kSize);
    m_pObject[data->wActorID] = mem ? static_cast<CActorPed*>(mem)->Construct(data->iModel, data->vecPos.X, data->vecPos.Y,
                                                              data->vecPos.Z, data->fRotation)
                                    : nullptr;
    CActorPed* actor = m_pObject[data->wActorID];
    if (!actor) return 0;
    m_pGtaPed[data->wActorID] = actor->m_pPed;
    m_bNotEmpty[data->wActorID] = 1;
    m_pObject[data->wActorID]->SetHealth(data->fHealth);
    m_pObject[data->wActorID]->SetInvulnerable(data->bInvulnerable != 0);
    m_nUnk2EE4[data->wActorID] = 1;
    m_nUnk3E84[data->wActorID] = 0;
    UpdateLastIndex();
    return 1;
}

// 0x100018A0. The upper 16 bits of eax in the original are left over from the counter; callers use ax.
uint16_t CActorPool::FindIDFromGtaPtrImpl(void* gtaPed) {
    int i = 0;
    for (; i <= m_nLastIndex; ++i)
        if (gtaPed == m_pGtaPed[i]) return static_cast<uint16_t>(i);
    return 0xFFFF;
}

// 0x10001760: the actor closest to from that is visible on the segment from->to and closer than maxDist to the local player.
// The original copies the vectors to 16-byte locals; the fourth word is the value of the last argument.
uint16_t CActorPool::FindAlongRay(float maxDist, VECTOR* from, VECTOR* to, int unused) {
    struct { VECTOR v; int w; } a{*from, unused}, b{*to, unused};
    float best = 100000.0f;
    uint16_t bestId = 0xFFFF;
    for (int i = 0; i <= m_nLastIndex; ++i) {
        if (!m_bNotEmpty[i] || static_cast<uint16_t>(i) >= MAX_ACTORS) continue;
        uint16_t id = static_cast<uint16_t>(i);
        if (!m_bNotEmpty[id]) continue;
        CActorPed* actor = m_pObject[id];
        if (!actor || !actor->Unk_1009ECC0()) continue;
        if (!(actor->GetDistanceFromLocalPlayerPed() < maxDist)) continue;
        VECTOR pt;
        actor->Unk_1009E7E0(&pt);
        if (!game::orig::IsLineOfSightClear(&a.v, &b.v, actor->m_pGtaEntity, &pt, 1.5f, 1)) continue;
        double d = actor->GetDistanceFromPoint(from->X, from->Y, from->Z);
        if (d < best) {
            best = static_cast<float>(d);
            bestId = static_cast<uint16_t>(i);
        }
    }
    return bestId;
}

// ============================================================================
// CMenuPool
// ============================================================================

// 0x10007AE0. m_bExited isn't initialized.
CMenuPool* CMenuPool::Construct() {
    for (int i = 0; i < MAX_MENUS; ++i) {
        m_bNotEmpty[i] = 0;
        m_pObject[i] = nullptr;
    }
    m_nCurrent = 0x80;
    return this;
}

// 0x10007E50
void CMenuPool::Destruct() {
    if (m_nCurrent != 0x80) m_pObject[m_nCurrent]->Hide();
    for (int i = 0; i < MAX_MENUS; ++i) {
        if (m_pObject[i]) {
            samp::crt::Delete(m_pObject[i]);
            m_pObject[i] = nullptr;
        }
    }
}

// 0x10007B30
CMenu* CMenuPool::NewImpl(uint8_t id, char* title, float x, float y, uint32_t columns, float w1, float w2, void* interaction) {
    if (m_pObject[id]) {
        samp::crt::Delete(m_pObject[id]);
        m_pObject[id] = nullptr;
    }
    m_bNotEmpty[id] = 0;
    void* mem = samp::crt::New(CMenu::kSize);
    if (!mem) return nullptr;
    CMenu* menu = static_cast<CMenu*>(mem)->Construct(title, x, y, columns, w1, w2, interaction);
    if (!menu) return nullptr;
    m_bNotEmpty[id] = 1;
    m_pObject[id] = menu;
    return menu;
}

// 0x10007C00. Doesn't check the range of id.
int CMenuPool::DeleteImpl(uint8_t id) {
    if (!m_bNotEmpty[id] || !m_pObject[id]) return 0;
    CMenu* menu = m_pObject[id];
    m_bNotEmpty[id] = 0;
    samp::crt::Delete(menu);
    m_pObject[id] = nullptr;
    return 1;
}

// 0x10007C50
void CMenuPool::ShowMenuImpl(uint8_t id) {
    if (id >= MAX_MENUS || !m_bNotEmpty[id] || !m_pObject[id]) return;
    if (m_nCurrent != 0x80) m_pObject[m_nCurrent]->Hide();
    m_pObject[id]->Show();
    m_nCurrent = id;
    m_bExited = 0;
}

// 0x10007CB0
void CMenuPool::HideMenuImpl(uint8_t id) {
    if (id >= MAX_MENUS || m_nCurrent == 0x80 || !m_bNotEmpty[id] || !m_pObject[id]) return;
    m_pObject[id]->Hide();
    m_nCurrent = 0x80;
}

// 0x10007CF0: text for a GXT key that GTA asks for while drawing a menu.
// "HED" is the title, "RW1"/"RW2" are column headers, "000".."111" are rows.
char* CMenuPool::GetTextPointerImpl(const char* gxtKey) {
    if (m_nCurrent == 0x80) return nullptr;
    CMenu* menu = m_pObject[m_nCurrent];
    if (!menu) return nullptr;
    if (!std::memcmp(gxtKey, "HED", 4)) return menu->GetTitle();          // 0x100E594C
    if (!std::memcmp(gxtKey, "RW1", 4)) return menu->GetColumnTitle(0);   // 0x100E5948
    if (!std::memcmp(gxtKey, "RW2", 4)) return menu->GetColumnTitle(1);   // 0x100E5944
    for (uint8_t row = 0; row < 12; ++row) {
        if (!std::strcmp(gxtKey, MenuRowKey(0, row))) return menu->GetItem(0, row);
        if (!std::strcmp(gxtKey, MenuRowKey(1, row))) return menu->GetItem(1, row);
    }
    return nullptr;
}

// 0x10007E90: picking a row (key +0x20) or leaving (+0x1E). Reacts to the moment the key goes down.
void CMenuPool::ProcessImpl() {
    if (m_nCurrent == 0x80) return;
    CPadGta* pad = game::orig::GetPadState();
    raknet::RakClientInterface* rak = Rak();
    if (pad->now.cross && !pad->previous.cross) {
        uint8_t row = m_pObject[m_nCurrent]->GetSelectedRow();
        if (row == 0xFF) return;
        m_bExited = 1;
        BitStream bs;
        bs.Write(row);
        rak->RPC(&g_rpcMenuSelect, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE, 0, false);
        return;
    }
    if (pad->now.triangle && !pad->previous.triangle) {
        m_bExited = 1;
        rak->RPC(&g_rpcMenuQuit, nullptr, raknet::HIGH_PRIORITY, raknet::RELIABLE, 0, false);
        return;
    }
    if (m_bExited) {
        HideMenu(m_nCurrent);
        m_bExited = 0;
    }
}

// ============================================================================
// CPickupPool
// ============================================================================

// 0x10008130. m_droppedWeapon isn't cleared.
CPickupPool* CPickupPool::Construct() {
    std::memset(m_pickups, 0, sizeof(m_pickups));
    m_nCount = 0;
    for (int i = 0; i < MAX_PICKUPS; ++i) {
        m_hPickup[i] = 0;
        m_nTimer[i] = 0;
        m_nGtaId[i] = -1;
    }
    return this;
}

// 0x100130C0
void CPickupPool::Destruct() {
    for (int i = 0; i < MAX_PICKUPS; ++i)
        if (m_hPickup[i]) game::orig::ScriptCommand(kCmd_DestroyPickup, m_hPickup[i]);
}

// 0x10012F20. If the slot is taken, the old pickup is deleted, but the counter still goes up.
void CPickupPool::NewImpl(PICKUP* pickup, int id) {
    if (m_nCount >= MAX_PICKUPS || id < 0 || id >= MAX_PICKUPS) return;
    if (m_hPickup[id]) game::orig::ScriptCommand(kCmd_DestroyPickup, m_hPickup[id]);
    m_pickups[id] = *pickup;
    m_droppedWeapon[id].bDroppedWeapon = 0;
    int gtaId;
    m_hPickup[id] = samp::pGame()->CreatePickup(pickup->iModel, pickup->iType, pickup->fX, pickup->fY, pickup->fZ, &gtaId);
    m_nGtaId[id] = gtaId;
    ++m_nCount;
}

// 0x10012FD0
void CPickupPool::DeleteImpl(int id) {
    if (m_nCount <= 0 || id < 0 || id >= MAX_PICKUPS || !m_hPickup[id]) return;
    game::orig::ScriptCommand(kCmd_DestroyPickup, m_hPickup[id]);
    m_hPickup[id] = 0;
    m_nTimer[id] = 0;
    m_nGtaId[id] = -1;
    --m_nCount;
}

// 0x10013030: removes a weapon dropped by a player. m_nGtaId isn't reset (same as in the original).
void CPickupPool::DeleteDroppedWeaponsImpl(uint16_t fromPlayer) {
    for (int i = 0; i < MAX_PICKUPS; ++i) {
        if (m_hPickup[i] && m_droppedWeapon[i].bDroppedWeapon && m_droppedWeapon[i].wFromPlayer == fromPlayer) {
            game::orig::ScriptCommand(kCmd_DestroyPickup, m_hPickup[i]);
            m_hPickup[i] = 0;
            m_nTimer[i] = 0;
            --m_nCount;
        }
    }
}

// 0x10013090
int CPickupPool::GetIdFromGtaId(int gtaId) {
    for (int i = 0; i < MAX_PICKUPS; ++i)
        if (m_nGtaId[i] == gtaId) return i;
    return -1;
}

// 0x100130F0: GTA says a pickup was picked up (called from a game hook).
void CPickupPool::PickedUpImpl(int gtaId) {
    int id = GetIdFromGtaId(gtaId);
    if (id == -1 || !m_hPickup[id] || m_nTimer[id] || m_droppedWeapon[id].bDroppedWeapon) return;
    BitStream bs;
    bs.Write(id);
    Rak()->RPC(&g_rpcPickedUpPickup, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
    m_nTimer[id] = 15;
}

// 0x100131D0: normal pickups count down their timer; dropped weapons and type 14 are checked with opcode 0x0214.
void CPickupPool::ProcessImpl() {
    for (int i = 0; i < MAX_PICKUPS; ++i) {
        if (!m_hPickup[i]) continue;
        if (!m_droppedWeapon[i].bDroppedWeapon && m_pickups[i].iType != 14) {
            if (m_nTimer[i]) --m_nTimer[i];
            continue;
        }
        if (!game::orig::ScriptCommand(kCmd_HasPickupBeenCollected, m_hPickup[i])) continue;
        BitStream bs;
        if (!m_droppedWeapon[i].bDroppedWeapon) {
            int id = i;
            bs.Write(id);
            Rak()->RPC(&g_rpcPickedUpPickup, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_SEQUENCED, 0, false);
        } else {
            uint16_t from = m_droppedWeapon[i].wFromPlayer;
            bs.Write(from);
            Rak()->RPC(&g_rpcPickedUpWeapon, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_SEQUENCED, 0, false);
        }
    }
}

// ============================================================================
// CObjectPool
// ============================================================================

// 0x100124B0
CObjectPool* CObjectPool::Construct() {
    for (int i = 0; i < MAX_OBJECTS; ++i) {
        m_bNotEmpty[i] = 0;
        m_pObject[i] = nullptr;
    }
    m_nLastIndex = 0;
    return this;
}

// 0x10012E10
void CObjectPool::Destruct() {
    for (int i = 0; i < MAX_OBJECTS; ++i) Delete(static_cast<uint16_t>(i));
}

// 0x10012450
void CObjectPool::UpdateLastIndex() {
    int last = 0;
    for (int i = 0; i < MAX_OBJECTS; ++i)
        if (m_bNotEmpty[i]) last = i;
    m_nLastIndex = last;
}

// 0x100124E0
int CObjectPool::GetCount() {
    int n = 0;
    for (int i = 0; i < MAX_OBJECTS; ++i)
        if (m_bNotEmpty[i]) ++n;
    return n;
}

// 0x10012500. The limit is 1001, not 1000 (same as in the original).
int CObjectPool::DeleteImpl(uint16_t id) {
    if (id >= 0x3E9 || !m_bNotEmpty[id] || !m_pObject[id]) return 0;
    CCamera* cam = samp::pGame()->m_pCamera;
    if (cam->m_pAttachedTo == m_pObject[id]) cam->AttachToEntity(nullptr);
    CObject* obj = m_pObject[id];
    m_bNotEmpty[id] = 0;
    if (obj) {
        auto vtbl = *reinterpret_cast<void(__thiscall***)(CObject*, int)>(obj);
        vtbl[0](obj, 1);                                // scalar deleting dtor
    }
    m_pObject[id] = nullptr;
    UpdateLastIndex();
    return 1;
}

// 0x10012580. A negative model is a custom one (CDownloader); if it isn't ready, 18631 is used.
int CObjectPool::NewImpl(uint16_t id, int model, VECTOR pos, VECTOR rot, float drawDist) {
    if (m_pObject[id]) Delete(id);
    uint8_t a = 0, b = 0;
    CDownloader* dl = samp::pDownloader();
    if (model < 0 && dl && dl->IsCustomModel(model)) {
        a = samp::pDownloader()->Unk_1000D050(model);
        b = samp::pDownloader()->Unk_1000D090(model);
        if (!samp::pDownloader()->Unk_1000CE50(model) && !samp::pDownloader()->Unk_1000CFE0(model))
            model = 18631;
    }
    m_pObject[id] = NewObject(model, pos.X, pos.Y, pos.Z, rot, drawDist, a, b);
    if (!m_pObject[id]) return 0;
    m_bNotEmpty[id] = 1;
    UpdateLastIndex();
    return 1;
}

// 0x10002DC0. The limit is id <= 1000.
CObject* CObjectPool::GetAt(uint16_t id) {
    if (id < 0x3E9 && m_bNotEmpty[id]) return m_pObject[id];
    return nullptr;
}

// 0x10012680. The search starts at ID 1 (same as in the original).
CObject* CObjectPool::GetObjectFromGtaPtrImpl(void* gtaEntity) {
    for (int i = 1; i <= m_nLastIndex; ++i)
        if (m_pObject[i] && gtaEntity == m_pObject[i]->m_pGtaEntity) return m_pObject[i];
    return nullptr;
}

// 0x100126C0. The search starts at ID 1.
uint16_t CObjectPool::FindIDFromGtaPtr(void* gtaEntity) {
    for (int i = 1; i <= m_nLastIndex; ++i)
        if (m_pObject[i] && gtaEntity == m_pObject[i]->m_pGtaEntity) return static_cast<uint16_t>(i);
    return 0xFFFF;
}

// 0x10012700
void CObjectPool::Process() {
    if (!ObjectPoolLastTick()) ObjectPoolLastTick() = raknet::orig::GetTime();
    uint32_t now = raknet::orig::GetTime();
    float dt = static_cast<float>(static_cast<int>(now - ObjectPoolLastTick())) * 0.001f;
    for (int i = 0; i <= m_nLastIndex; ++i)
        if (m_bNotEmpty[i]) m_pObject[i]->Process(dt);
    ObjectPoolLastTick() = now;
}

// 0x10012780
void CObjectPool::Unk_10012780() {
    for (int i = 0; i <= m_nLastIndex; ++i)
        if (m_bNotEmpty[i]) m_pObject[i]->Unk_100A7590();
}

// 0x100127C0
void CObjectPool::Unk_100127C0() {
    for (int i = 0; i <= m_nLastIndex; ++i)
        if (m_bNotEmpty[i] && m_pObject[i]->m_bHasMaterials) m_pObject[i]->Unk_100A9650();
}

// 0x10012800
void CObjectPool::Unk_10012800() {
    for (int i = 0; i <= m_nLastIndex; ++i)
        if (m_bNotEmpty[i] && m_pObject[i]->m_bHasMaterials) m_pObject[i]->Unk_100A8640();
}

// 0x10012840: visible objects that aren't transparent, in any order.
void CObjectPool::RenderUnsortedImpl() {
    for (int i = 0; i <= m_nLastIndex; ++i)
        if (m_bNotEmpty[i] && m_pObject[i]->m_bVisible && !m_pObject[i]->m_bTransparent) m_pObject[i]->Render();
}

// 0x10012880: visible transparent objects, drawn from far to near (bubble sort).
void CObjectPool::RenderSortedImpl() {
    float dist[MAX_OBJECTS] = {};
    CObject* list[MAX_OBJECTS] = {};
    int count = 0;
    for (int i = 0; i <= m_nLastIndex; ++i) {
        if (!m_bNotEmpty[i] || count >= MAX_OBJECTS) continue;
        CObject* obj = m_pObject[i];
        if (!obj->m_bVisible || !obj->m_bTransparent) continue;
        list[count] = obj;
        dist[count] = static_cast<float>(obj->GetDistanceFromLocalPlayerPed());
        ++count;
    }
    for (int n = count - 1; n > 0; --n) {
        for (int j = 0; j < n; ++j) {
            if (dist[j] < dist[j + 1]) {
                float d = dist[j + 1]; dist[j + 1] = dist[j]; dist[j] = d;
                CObject* o = list[j]; list[j] = list[j + 1]; list[j + 1] = o;
            }
        }
    }
    for (int i = 0; i < count; ++i)
        if (list[i]) list[i]->Render();
}

// 0x10012A90: is there an object within 200 m of the player that crosses the segment.
bool CObjectPool::IsLineBlocked(VECTOR* from, VECTOR* to) {
    for (int i = 0; i <= m_nLastIndex; ++i) {
        if (!m_bNotEmpty[i]) continue;
        CObject* obj = m_pObject[i];
        if (!obj || !obj->Unk_100A7540() || obj->m_byteUnk53) continue;
        if (!(obj->GetDistanceFromLocalPlayerPed() < 200.0f)) continue;
        if (obj->Unk_1009F5D0()) continue;
        if (obj->Unk_1009F4F0(from, to, 1)) return true;
    }
    return false;
}

// 0x10012B20: the object closest to from on the segment from->to. The segment is copied to the statics
// 0x10118A08/0x10118A1C (vector, radius 0.25 and an uninitialized word); the distance is
// calculated before the object is checked for nullptr (same as in the original).
uint16_t CObjectPool::FindAlongRay(float maxDist, VECTOR* from, VECTOR* to) {
    struct Seg { VECTOR v; float radius; int junk; };
    Seg a{*from, 0.25f, 0}, b{*to, 0.25f, 0};
    samp::Var<Seg>(0x10118A1C) = a;
    samp::Var<Seg>(0x10118A08) = b;
    uint16_t bestId = 0xFFFF;
    for (int i = 0; i <= m_nLastIndex; ++i) {
        if (!m_bNotEmpty[i]) continue;
        CObject* obj = m_pObject[i];
        float d = static_cast<float>(obj->GetDistanceFromPoint(from->X, from->Y, from->Z));
        if (!obj || !obj->Unk_100A7540() || obj->GetModelIndex() == 19300) continue;
        if (!(d < maxDist)) continue;
        CColModelGta* col = game::orig::GetModelColInfo(obj->GetModelIndex());
        if (!col) continue;
        bool hit;
        if (obj->Unk_1009EF50() && col->collisionData) {
            hit = obj->Unk_1009F4F0(&a.v, &b.v, 0);
        } else {
            VECTOR pt;
            obj->Unk_1009E7E0(&pt);
            hit = game::orig::IsLineOfSightClear(&a.v, &b.v, obj->m_pGtaEntity, &pt, 1.0f, 1);
        }
        if (hit) {
            maxDist = d;
            bestId = static_cast<uint16_t>(i);
        }
    }
    return bestId;
}

// ============================================================================
// CTextDrawPool
// ============================================================================

// 0x1001E050
CTextDrawPool* CTextDrawPool::Construct() {
    for (int i = 0; i < MAX_TEXT_DRAWS; ++i) {
        m_pObject[i] = nullptr;
        m_bNotEmpty[i] = 0;
    }
    game::orig::InitTextDrawFonts();
    return this;
}

// 0x1001E180
void CTextDrawPool::Destruct() {
    for (int i = 0; i < MAX_TEXT_DRAWS; ++i) {
        if (CTextDraw* td = m_pObject[i]) {
            td->Destruct();
            samp::crt::Delete(td);
            m_pObject[i] = nullptr;
            m_bNotEmpty[i] = 0;
        }
    }
}

// 0x1001E1C0
CTextDraw* CTextDrawPool::NewImpl(uint16_t id, TEXTDRAW_TRANSMIT* transmit, char* text) {
    if (m_pObject[id]) Delete(id);
    void* mem = samp::crt::New(CTextDraw::kSize);
    if (!mem) return nullptr;
    CTextDraw* td = static_cast<CTextDraw*>(mem)->Construct(transmit, text);
    if (!td) return nullptr;
    m_pObject[id] = td;
    m_bNotEmpty[id] = 1;
    return td;
}

// 0x1001E0A0. Doesn't check the range of id.
void CTextDrawPool::DeleteImpl(uint16_t id) {
    if (CTextDraw* td = m_pObject[id]) {
        td->Destruct();
        samp::crt::Delete(td);
        m_pObject[id] = nullptr;
        m_bNotEmpty[id] = 0;
    }
}

// 0x1001E0E0: not drawn while the scoreboard is open (CScoreboard+0 != 0).
void CTextDrawPool::DrawImpl() {
    CScoreboard* sb = samp::pScoreboard();
    if (sb && *reinterpret_cast<int*>(sb)) return;
    for (int i = 0; i < MAX_TEXT_DRAWS; ++i)
        if (m_bNotEmpty[i]) m_pObject[i]->Draw();
}

// 0x1001E120
void CTextDrawPool::Unk_1001E120() {
    for (int i = 0; i < MAX_TEXT_DRAWS; ++i)
        if (m_bNotEmpty[i]) m_pObject[i]->Unk_100B2C10();
}

// 0x1001E150
void CTextDrawPool::Unk_1001E150() {
    for (int i = 0; i < MAX_TEXT_DRAWS; ++i)
        if (m_bNotEmpty[i]) m_pObject[i]->Unk_100B2E20();
}

// ============================================================================

void InjectSimplePoolHooks() {
    RH_METHOD("CGangZonePool::CGangZonePool",  0x10002100, &CGangZonePool::Construct);
    RH_METHOD("CGangZonePool::~CGangZonePool", 0x10002130, &CGangZonePool::Destruct);
    RH_METHOD("CGangZonePool::New",            0x10002160, &CGangZonePool::NewImpl);
    RH_METHOD("CGangZonePool::Flash",          0x100021E0, &CGangZonePool::FlashImpl);
    RH_METHOD("CGangZonePool::StopFlash",      0x10002200, &CGangZonePool::StopFlashImpl);
    RH_METHOD("CGangZonePool::Delete",         0x10002220, &CGangZonePool::DeleteImpl);
    RH_METHOD("CGangZonePool::Draw",           0x10002250, &CGangZonePool::DrawImpl);

    RH_METHOD("CLabelPool::CLabelPool",        0x10001180, &CLabelPool::Construct);
    RH_METHOD("CLabelPool::~CLabelPool",       0x100015D0, &CLabelPool::Destruct);
    RH_METHOD("CLabelPool::New",               0x100011C0, &CLabelPool::NewImpl);
    RH_METHOD("CLabelPool::Delete",            0x100012D0, &CLabelPool::DeleteImpl);
    RH_METHOD("CLabelPool::Draw",              0x10001340, &CLabelPool::DrawImpl);

    RH_METHOD("CActorPool::CActorPool",        0x100016B0, &CActorPool::Construct);
    RH_METHOD("CActorPool::~CActorPool",       0x100018D0, &CActorPool::Destruct);
    RH_METHOD("CActorPool::UpdateLastIndex",   0x10001650, &CActorPool::UpdateLastIndex);
    RH_METHOD("CActorPool::Delete",            0x100016E0, &CActorPool::DeleteImpl);
    RH_METHOD("CActorPool::New",               0x100018F0, &CActorPool::NewImpl);
    RH_METHOD("CActorPool::FindIDFromGtaPtr",  0x100018A0, &CActorPool::FindIDFromGtaPtrImpl);
    RH_METHOD("CActorPool::FindAlongRay",      0x10001760, &CActorPool::FindAlongRay);

    RH_METHOD("CMenuPool::CMenuPool",          0x10007AE0, &CMenuPool::Construct);
    RH_METHOD("CMenuPool::~CMenuPool",         0x10007E50, &CMenuPool::Destruct);
    RH_METHOD("CMenuPool::New",                0x10007B30, &CMenuPool::NewImpl);
    RH_METHOD("CMenuPool::Delete",             0x10007C00, &CMenuPool::DeleteImpl);
    RH_METHOD("CMenuPool::ShowMenu",           0x10007C50, &CMenuPool::ShowMenuImpl);
    RH_METHOD("CMenuPool::HideMenu",           0x10007CB0, &CMenuPool::HideMenuImpl);
    RH_METHOD("CMenuPool::GetTextPointer",     0x10007CF0, &CMenuPool::GetTextPointerImpl);
    RH_METHOD("CMenuPool::Process",            0x10007E90, &CMenuPool::ProcessImpl);

    RH_METHOD("CPickupPool::CPickupPool",      0x10008130, &CPickupPool::Construct);
    RH_METHOD("CPickupPool::~CPickupPool",     0x100130C0, &CPickupPool::Destruct);
    RH_METHOD("CPickupPool::New",              0x10012F20, &CPickupPool::NewImpl);
    RH_METHOD("CPickupPool::Delete",           0x10012FD0, &CPickupPool::DeleteImpl);
    RH_METHOD("CPickupPool::DeleteDroppedWeapons", 0x10013030, &CPickupPool::DeleteDroppedWeaponsImpl);
    RH_METHOD("CPickupPool::GetIdFromGtaId",   0x10013090, &CPickupPool::GetIdFromGtaId);
    RH_METHOD("CPickupPool::PickedUp",         0x100130F0, &CPickupPool::PickedUpImpl);
    RH_METHOD("CPickupPool::Process",          0x100131D0, &CPickupPool::ProcessImpl);

    RH_METHOD("CObjectPool::CObjectPool",      0x100124B0, &CObjectPool::Construct);
    RH_METHOD("CObjectPool::~CObjectPool",     0x10012E10, &CObjectPool::Destruct);
    RH_METHOD("CObjectPool::UpdateLastIndex",  0x10012450, &CObjectPool::UpdateLastIndex);
    RH_METHOD("CObjectPool::GetCount",         0x100124E0, &CObjectPool::GetCount);
    RH_METHOD("CObjectPool::Delete",           0x10012500, &CObjectPool::DeleteImpl);
    RH_METHOD("CObjectPool::New",              0x10012580, &CObjectPool::NewImpl);
    RH_METHOD("CObjectPool::GetObjectFromGtaPtr", 0x10012680, &CObjectPool::GetObjectFromGtaPtrImpl);
    RH_METHOD("CObjectPool::GetAt",            0x10002DC0, &CObjectPool::GetAt);
    RH_METHOD("CObjectPool::FindIDFromGtaPtr", 0x100126C0, &CObjectPool::FindIDFromGtaPtr);
    RH_METHOD("CObjectPool::Process",          0x10012700, &CObjectPool::Process);
    RH_METHOD("CObjectPool::Unk_10012780",     0x10012780, &CObjectPool::Unk_10012780);
    RH_METHOD("CObjectPool::Unk_100127C0",     0x100127C0, &CObjectPool::Unk_100127C0);
    RH_METHOD("CObjectPool::Unk_10012800",     0x10012800, &CObjectPool::Unk_10012800);
    RH_METHOD("CObjectPool::RenderUnsorted",   0x10012840, &CObjectPool::RenderUnsortedImpl);
    RH_METHOD("CObjectPool::RenderSorted",     0x10012880, &CObjectPool::RenderSortedImpl);
    RH_METHOD("CObjectPool::IsLineBlocked",    0x10012A90, &CObjectPool::IsLineBlocked);
    RH_METHOD("CObjectPool::FindAlongRay",     0x10012B20, &CObjectPool::FindAlongRay);

    RH_METHOD("CTextDrawPool::CTextDrawPool",  0x1001E050, &CTextDrawPool::Construct);
    RH_METHOD("CTextDrawPool::~CTextDrawPool", 0x1001E180, &CTextDrawPool::Destruct);
    RH_METHOD("CTextDrawPool::New",            0x1001E1C0, &CTextDrawPool::NewImpl);
    RH_METHOD("CTextDrawPool::Delete",         0x1001E0A0, &CTextDrawPool::DeleteImpl);
    RH_METHOD("CTextDrawPool::Draw",           0x1001E0E0, &CTextDrawPool::DrawImpl);
    RH_METHOD("CTextDrawPool::Unk_1001E120",   0x1001E120, &CTextDrawPool::Unk_1001E120);
    RH_METHOD("CTextDrawPool::Unk_1001E150",   0x1001E150, &CTextDrawPool::Unk_1001E150);
}
