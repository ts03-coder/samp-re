// Script RPC handlers: gang zones, spectating, vehicles, camera, interior, actors.
#include "RpcCommon.h"

using namespace raknet;
using namespace rpc;

namespace {
CLocalPlayer* LocalPlayer() { return Pools()->m_pPlayer->m_pLocalPlayer; }
void* ObjectAt(void* objPool, uint16_t id) {                         // object pool: +4 flags, +0xFA4 pointers
    auto* p = reinterpret_cast<uint8_t*>(objPool);
    if (id >= 0x3E9 || !reinterpret_cast<int*>(p + 4)[id]) return nullptr;
    return reinterpret_cast<void**>(p + 0xFA4)[id];
}
void* ActorAt(void* actorPool, uint16_t id) {                        // actor pool: +4 pointers, +0xFA4 flags
    auto* p = reinterpret_cast<uint8_t*>(actorPool);
    if (!actorPool || id >= 1000 || !reinterpret_cast<int*>(p + 0xFA4)[id]) return nullptr;
    return reinterpret_cast<void**>(p + 4)[id];
}
CVehicle* VehicleAt(CVehiclePool* vp, uint16_t id) {
    return (vp && id < MAX_VEHICLES && vp->m_bNotEmpty[id]) ? vp->m_pObject[id] : nullptr;
}
inline constexpr uintptr_t kCmd_Unk92  = 0x100E6220;
inline constexpr uintptr_t kCmd_Unk150 = 0x100E6234;
inline constexpr uintptr_t kCmd_Widescreen = 0x100E61E4;
} // namespace

namespace rpc {

// 85 / 108 / 120 / 121: gang zones
void __cdecl GangZoneStopFlash(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    void* gz = Pools()->m_pGangZone;
    if (!gz) return;
    uint32_t id = 0;
    bs.ReadBits(&id, 16);
    samp::Thiscall<void>(0x10002200, gz, id);
}
void __cdecl GangZoneCreate(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    void* gz = Pools()->m_pGangZone;
    if (!gz) return;
    uint32_t id = 0, color;
    float minX, minY, maxX, maxY;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&minX, 32);
    bs.ReadBits(&minY, 32);
    bs.ReadBits(&maxX, 32);
    bs.ReadBits(&maxY, 32);
    bs.ReadBits(&color, 32);
    samp::Thiscall<void>(0x10002160, gz, id, minX, minY, maxX, maxY, color);   // CGangZonePool::New
}
void __cdecl GangZoneDestroy(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    void* gz = Pools()->m_pGangZone;
    if (!gz) return;
    uint32_t id = 0;
    bs.ReadBits(&id, 16);
    samp::Thiscall<void>(0x10002220, gz, id);
}
void __cdecl GangZoneFlash(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    void* gz = Pools()->m_pGangZone;
    if (!gz) return;
    uint32_t id = 0, color;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&color, 32);
    samp::Thiscall<void>(0x100021E0, gz, id, color);
}

// 88 SetPlayerSpecialAction
void __cdecl SetPlayerSpecialAction(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t action;
    bs.ReadBits(&action, 8);
    if (CPlayerPool* pool = Pools()->m_pPlayer) pool->m_pLocalPlayer->Unk_100030C0(action);
}

// 89 SetPlayerFightingStyle
void __cdecl SetPlayerFightingStyle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t pid;
    uint32_t style = 0;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&style, 8);
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (!pool) return;
    CPlayerPed** pedSlot;                                   // the first field of CLocalPlayer/CRemotePlayer is the ped
    if (pid == pool->m_localPlayerId) {
        pedSlot = &pool->m_pLocalPlayer->m_pPed;
    } else {
        if (pid >= MAX_PLAYERS || !pool->m_bNotEmpty[pid]) return;
        CPlayerInfo* info = pool->m_pObject[pid];
        pedSlot = reinterpret_cast<CPlayerPed**>(info ? info->m_pPlayer : nullptr);   // no check, same as in the original
    }
    if (*pedSlot) samp::Thiscall<void>(0x100AD840, *pedSlot, style);
}

// 92 / 150 [~]: SCM commands for the local ped
void __cdecl Unk92(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int v;
    bs.ReadBits(&v, 32);
    if (samp::pGame()->FindPlayerPed()) game::orig::ScriptCommand(kCmd_Unk92, 0, v);
}
void __cdecl Unk150(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int v;
    bs.ReadBits(&v, 32);
    if (samp::pGame()->FindPlayerPed()) game::orig::ScriptCommand(kCmd_Unk150, 0, v);
}

// 98 [~]: state of a vehicle's tires
void __cdecl Unk98(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t vid;
    uint32_t v = 0;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&v, 8);
    CVehiclePool* vp = Pools()->m_pVehicle;
    CVehicle* veh = (vid < MAX_VEHICLES && vp->m_bNotEmpty[vid]) ? vp->m_pObject[vid] : nullptr; // the pool isn't checked before it is read
    if (vp && veh) samp::Thiscall<void>(0x100B70B0, veh, v);
}

// 104 EnableStuntBonus
void __cdecl EnableStuntBonus(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t v = 0;
    bs.ReadBit(&v);
    samp::Thiscall<void>(0x100A0E10, samp::pGame(), static_cast<uint32_t>(v));
}

// 111 ToggleWidescreen
void __cdecl ToggleWidescreen(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t v;
    bs.ReadBits(&v, 8);
    samp::pChat()->AddInfoMessage("Widescreen = %i", static_cast<int>(v));
    game::orig::ScriptCommand(kCmd_Widescreen, static_cast<uint32_t>(v));
}

// 122 StopObject / 169 [~]
void __cdecl StopObject(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    bs.ReadBits(&id, 16);
    if (void* obj = ObjectAt(Pools()->m_pObject, id)) samp::Thiscall<void>(0x100A77A0, obj);
}
void __cdecl Unk169(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    bs.ReadBits(&id, 16);
    if (void* obj = ObjectAt(Pools()->m_pObject, id)) reinterpret_cast<uint8_t*>(obj)[0x53] = 1;
}

// 123 SetNumberPlate
void __cdecl SetNumberPlate(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    char plate[0x24] = {};
    uint16_t vid;
    uint8_t len = 0;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&len, 8);
    if (len >= 0x21) return;
    bs.Read(plate, len);
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (vp && vid < MAX_VEHICLES && vp->m_bNotEmpty[vid])
        samp::Thiscall<void>(0x100B78B0, vp->m_pObject[vid], plate);
}

// 124 TogglePlayerSpectating
void __cdecl TogglePlayerSpectating(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    int v;
    bs.ReadBits(&v, 32);
    pool->m_pLocalPlayer->SetSpectating(v);
}

// 125 [~]: an empty handler (a single ret in the original), not hooked because a 5-byte jmp doesn't fit.

// 126 PlayerSpectatePlayer / 127 PlayerSpectateVehicle
void __cdecl PlayerSpectatePlayer(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t id = 0;
    uint8_t mode;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&mode, 8);
    mode = mode == 2 ? 15 : mode == 3 ? 14 : 4;
    LocalPlayer()->m_byteSpectateMode = mode;
    samp::Thiscall<void>(0x100040D0, LocalPlayer(), id);
}
void __cdecl PlayerSpectateVehicle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t id = 0;
    uint8_t mode;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&mode, 8);
    mode = mode == 2 ? 15 : mode == 3 ? 14 : 3;
    LocalPlayer()->m_byteSpectateMode = mode;
    samp::Thiscall<void>(0x10004080, LocalPlayer(), id);
}

// 133 SetPlayerWantedLevel
void __cdecl SetPlayerWantedLevel(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    if (!samp::pGame()) return;
    uint8_t v;
    bs.ReadBits(&v, 8);
    samp::pGame()->Unk_100A0CF0(v);
}

// 135 HideTextDraw
void __cdecl HideTextDraw(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    void* td = Pools()->m_pTextDraw;
    if (!td) return;
    uint32_t id = 0;
    bs.ReadBits(&id, 16);
    samp::Thiscall<void>(0x1001E0A0, td, id);                 // CTextDrawPool::Delete
}

// 144 RemovePlayerMapIcon
void __cdecl RemovePlayerMapIcon(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t id;
    bs.ReadBits(&id, 8);
    samp::pNetGame()->DisableMapIcon(id);
}

// 145 SetPlayerAmmo
void __cdecl SetPlayerAmmo(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t weapon = 0, ammo = 0;
    bs.ReadBits(&weapon, 8);
    bs.ReadBits(&ammo, 16);
    LocalPlayer()->m_pPed->SetWeaponAmmo(static_cast<uint8_t>(weapon), static_cast<uint16_t>(ammo));
}

// 146 SetGravity
void __cdecl SetGravity(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    float g;
    bs.ReadBits(&g, 32);
    samp::pGame()->SetGravity(g);
}

// 147 SetVehicleHealth / 160 SetVehicleZAngle / 159 SetVehiclePos / 161 SetVehicleParamsForPlayer
void __cdecl SetVehicleHealth(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t vid;
    float health;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&health, 32);
    if (CVehicle* veh = VehicleAt(Pools()->m_pVehicle, vid)) samp::Thiscall<void>(0x100B6A30, veh, health);
}
void __cdecl SetVehicleZAngle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t vid;
    float angle;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&angle, 32);
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (vp && vid < MAX_VEHICLES && vp->m_bNotEmpty[vid]) samp::Thiscall<void>(0x100B78D0, vp->m_pObject[vid], angle);
}
void __cdecl SetVehiclePos(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t vid;
    float x, y, z;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    CVehiclePool* vp;
    if (samp::pNetGame() && (vp = Pools()->m_pVehicle) && vid < MAX_VEHICLES && vp->m_bNotEmpty[vid])
        samp::Thiscall<void>(0x1009E930, vp->m_pObject[vid], x, y, z);       // CEntity::Teleport
}
void __cdecl SetVehicleParamsForPlayer(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t vid = 0, objective = 0, locked = 0;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&objective, 8);
    bs.ReadBits(&locked, 8);
    if (CVehiclePool* vp = Pools()->m_pVehicle) samp::Thiscall<void>(0x1001E3E0, vp, vid, objective, locked);
}

// 148 AttachTrailerToVehicle / 149 DetachTrailerFromVehicle
void __cdecl AttachTrailerToVehicle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    if (!Pools()->m_pVehicle) return;
    uint16_t trailerId, vehicleId;
    bs.ReadBits(&trailerId, 16);
    bs.ReadBits(&vehicleId, 16);
    CVehiclePool* vp = Pools()->m_pVehicle;
    CVehicle* trailer = VehicleAt(vp, trailerId);
    CVehicle* vehicle = VehicleAt(vp, vehicleId);
    if (trailer && vehicle) {
        vehicle->SetTrailer(trailer);
        samp::Thiscall<void>(0x100B7380, vehicle);             // attach
    }
}
void __cdecl DetachTrailerFromVehicle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (!vp) return;
    uint16_t vid;
    bs.ReadBits(&vid, 16);
    if (vid < MAX_VEHICLES && vp->m_bNotEmpty[vid] && vp->m_pObject[vid]) {
        CVehicle* veh = vp->m_pObject[vid];
        samp::Thiscall<void>(0x100B73A0, veh);                 // detach
        veh->SetTrailer(nullptr);
    }
}

// 156 SetPlayerInterior
void __cdecl SetPlayerInterior(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t interior;
    bs.ReadBits(&interior, 8);
    samp::pGame()->FindPlayerPed()->Unk_100ACAB0(interior, 1);
}

// 157 SetCameraPos / 158 SetCameraLookAt / 162 SetCameraBehindPlayer
void __cdecl SetCameraPos(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    float x, y, z;
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    samp::pGame()->m_pCamera->SetPosition(x, y, z, 0.0f, 0.0f, 0.0f);
}
void __cdecl SetCameraLookAt(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    float x, y, z;
    uint8_t cut = 0;
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    bs.ReadBits(&cut, 8);
    if (cut == 0 || cut > 2) cut = 2;
    samp::pGame()->m_pCamera->LookAt(x, y, z, cut);
}
void __cdecl SetCameraBehindPlayer(RPCParameters*) { samp::pGame()->m_pCamera->Unk_1009D030(); }

// 167 DisableVehicleCollisions
void __cdecl DisableVehicleCollisions(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t v = 0;
    bs.ReadBit(&v);
    if (samp::pNetGame()) samp::pNetGame()->m_bDisableCollision = v;
}

// 174 / 175 / 176 / 178: actors
void __cdecl ClearActorAnimation(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    bs.ReadBits(&id, 16);
    if (void* a = ActorAt(Pools()->m_pActor, id)) samp::Thiscall<void>(0x1009BE40, a);
}
void __cdecl SetActorFacingAngle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    float angle;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&angle, 32);
    if (void* a = ActorAt(Pools()->m_pActor, id)) samp::Thiscall<void>(0x1009BE60, a, angle);
}
void __cdecl SetActorPos(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    float x, y, z;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    if (void* a = ActorAt(Pools()->m_pActor, id)) samp::Thiscall<void>(0x1009E930, a, x, y, z);
}
void __cdecl SetActorHealth(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    float health;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&health, 32);
    if (void* a = ActorAt(Pools()->m_pActor, id)) samp::Thiscall<void>(0x1009BEC0, a, health);
}

} // namespace rpc

void InjectScriptRpcWorldHooks() {
    RH_FN("RPC::GangZoneStopFlash",          0x1001CBB0, &rpc::GangZoneStopFlash);
    RH_FN("RPC::GangZoneCreate",             0x1001C920, &rpc::GangZoneCreate);
    RH_FN("RPC::GangZoneDestroy",            0x1001CA40, &rpc::GangZoneDestroy);
    RH_FN("RPC::GangZoneFlash",              0x1001CAF0, &rpc::GangZoneFlash);
    RH_FN("RPC::SetPlayerSpecialAction",     0x10017FC0, &rpc::SetPlayerSpecialAction);
    RH_FN("RPC::SetPlayerFightingStyle",     0x10018070, &rpc::SetPlayerFightingStyle);
    RH_FN("RPC::Unk92",                      0x10018570, &rpc::Unk92);
    RH_FN("RPC::Unk150",                     0x10018620, &rpc::Unk150);
    RH_FN("RPC::Unk98",                      0x10018490, &rpc::Unk98);
    RH_FN("RPC::EnableStuntBonus",           0x10017670, &rpc::EnableStuntBonus);
    RH_FN("RPC::ToggleWidescreen",           0x100183E0, &rpc::ToggleWidescreen);
    RH_FN("RPC::StopObject",                 0x1001B9C0, &rpc::StopObject);
    RH_FN("RPC::Unk169",                     0x1001BA80, &rpc::Unk169);
    RH_FN("RPC::SetNumberPlate",             0x1001BB40, &rpc::SetNumberPlate);
    RH_FN("RPC::TogglePlayerSpectating",     0x1001BC60, &rpc::TogglePlayerSpectating);
    RH_FN("RPC::PlayerSpectatePlayer",       0x1001BD10, &rpc::PlayerSpectatePlayer);
    RH_FN("RPC::PlayerSpectateVehicle",      0x1001BDF0, &rpc::PlayerSpectateVehicle);
    RH_FN("RPC::SetPlayerWantedLevel",       0x1001C590, &rpc::SetPlayerWantedLevel);
    RH_FN("RPC::HideTextDraw",               0x1001C760, &rpc::HideTextDraw);
    RH_FN("RPC::RemovePlayerMapIcon",        0x1001A1C0, &rpc::RemovePlayerMapIcon);
    RH_FN("RPC::SetPlayerAmmo",              0x1001A520, &rpc::SetPlayerAmmo);
    RH_FN("RPC::SetGravity",                 0x1001A5E0, &rpc::SetGravity);
    RH_FN("RPC::SetVehicleHealth",           0x1001A680, &rpc::SetVehicleHealth);
    RH_FN("RPC::SetVehicleZAngle",           0x10019690, &rpc::SetVehicleZAngle);
    RH_FN("RPC::SetVehiclePos",              0x10019580, &rpc::SetVehiclePos);
    RH_FN("RPC::SetVehicleParamsForPlayer",  0x10019770, &rpc::SetVehicleParamsForPlayer);
    RH_FN("RPC::AttachTrailerToVehicle",     0x1001A760, &rpc::AttachTrailerToVehicle);
    RH_FN("RPC::DetachTrailerFromVehicle",   0x1001A8A0, &rpc::DetachTrailerFromVehicle);
    RH_FN("RPC::SetPlayerInterior",          0x10019310, &rpc::SetPlayerInterior);
    RH_FN("RPC::SetCameraPos",               0x100193B0, &rpc::SetCameraPos);
    RH_FN("RPC::SetCameraLookAt",            0x10019480, &rpc::SetCameraLookAt);
    RH_FN("RPC::SetCameraBehindPlayer",      0x100179B0, &rpc::SetCameraBehindPlayer);
    RH_FN("RPC::DisableVehicleCollisions",   0x10017700, &rpc::DisableVehicleCollisions);
    RH_FN("RPC::ClearActorAnimation",        0x1001D1D0, &rpc::ClearActorAnimation);
    RH_FN("RPC::SetActorFacingAngle",        0x1001D290, &rpc::SetActorFacingAngle);
    RH_FN("RPC::SetActorPos",                0x1001D370, &rpc::SetActorPos);
    RH_FN("RPC::SetActorHealth",             0x1001D480, &rpc::SetActorHealth);
}
