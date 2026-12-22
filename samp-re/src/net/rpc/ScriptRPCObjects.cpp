// The rest of the RPC handlers: objects, animations, textdraws, speed, skin, ClientCheck.
// For calls with long argument lists, the order was checked against the stack in the disassembly.
#include "RpcCommon.h"
#include "../../gui/CObjectEdit.h"
#include "../../game/GameObjects.h"

using namespace raknet;
using namespace rpc;

namespace {
void* ObjectAt(void* objPool, uint16_t id) {
    auto* p = reinterpret_cast<uint8_t*>(objPool);
    if (id >= 0x3E9 || !reinterpret_cast<int*>(p + 4)[id]) return nullptr;
    return reinterpret_cast<void**>(p + 0xFA4)[id];
}
// A player's ped by ID, local or remote. Returns the address of the m_pPed field (the first field of
// CLocalPlayer/CRemotePlayer), or nullptr if the player isn't found by the caller's rules.
CPlayerPed** PedSlotFor(CPlayerPool* pool, uint16_t pid, bool* found) {
    *found = true;
    if (pid == pool->m_localPlayerId) return &pool->m_pLocalPlayer->m_pPed;
    if (pid >= MAX_PLAYERS || !pool->m_bNotEmpty[pid]) { *found = false; return nullptr; }
    CPlayerInfo* info = pool->m_pObject[pid];
    return reinterpret_cast<CPlayerPed**>(info ? info->m_pPlayer : nullptr);
}
inline constexpr uintptr_t kCmd_AttachObjectToChar = 0x100E61F8;
uint8_t Checksum(uintptr_t ptr, uint32_t len) { return samp::Cdecl<uint8_t>(0x1000E740, ptr, len); }
} // namespace

namespace rpc {

// 44 CreateObject
void __cdecl CreateObject(RPCParameters* p) {
    uint32_t id = 0xFFFF, attObj = 0xFFFF, attVeh = 0xFFFF, matCount = 0, sync = 0;
    int model = -1;
    VECTOR pos{0, 0, 0}, rot{0, 0, 0}, attOff{0, 0, 0}, attRot{0, 0, 0};
    float drawDist = 0;
    uint8_t noCamCol = 0;
    BitStream bs(p->input, RpcLength(p), false);
    bs.ReadBits(&id, 16);
    bs.ReadBits(&model, 32);
    bs.ReadBits(&pos.X, 32); bs.ReadBits(&pos.Y, 32); bs.ReadBits(&pos.Z, 32);
    bs.ReadBits(&rot.X, 32); bs.ReadBits(&rot.Y, 32); bs.ReadBits(&rot.Z, 32);
    bs.ReadBits(&drawDist, 32);
    bs.ReadBits(&noCamCol, 8);
    bs.ReadBits(&attObj, 16);
    bs.ReadBits(&attVeh, 16);
    if (static_cast<int16_t>(attObj) != -1 || static_cast<int16_t>(attVeh) != -1) {
        bs.ReadBits(&attOff.X, 32); bs.ReadBits(&attOff.Y, 32); bs.ReadBits(&attOff.Z, 32);
        bs.ReadBits(&attRot.X, 32); bs.ReadBits(&attRot.Y, 32); bs.ReadBits(&attRot.Z, 32);
        bs.ReadBits(&sync, 8);
    }
    bs.ReadBits(&matCount, 8);
    void* pool = Pools()->m_pObject;
    samp::Thiscall<void>(0x10012580, pool, id, model, pos, rot, drawDist);          // CObjectPool::New (vectors by value)
    void* obj = ObjectAt(pool, static_cast<uint16_t>(id));
    if (static_cast<uint16_t>(attObj) != 0xFFFF) {
        if (obj) samp::Thiscall<void>(0x100A7880, obj, attObj, &attOff, &attRot);  // AttachToObject
    } else if (static_cast<uint16_t>(attVeh) != 0xFFFF && obj) {
        samp::Thiscall<void>(0x100A7910, obj, attVeh, &attOff, &attRot, sync);     // AttachToVehicle
    }
    if (static_cast<uint8_t>(matCount) > 0)
        samp::Cdecl<void>(0x1001A980, matCount, obj, &bs);                        // materials from the same stream
    if (obj && noCamCol) reinterpret_cast<uint8_t*>(obj)[0x53] = 1;
}

// 75 AttachObjectToPlayer
void __cdecl AttachObjectToPlayer(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t objectId, pid;
    float f[6];                              // offset and rotation in protocol order
    bs.ReadBits(&objectId, 16);
    bs.ReadBits(&pid, 16);
    for (float& v : f) bs.ReadBits(&v, 32);
    void* pool = Pools()->m_pObject;
    auto* pp = reinterpret_cast<uint8_t*>(pool);
    if (objectId > 1000 || !reinterpret_cast<int*>(pp + 4)[objectId]) return;
    auto* obj = reinterpret_cast<uint8_t*>(reinterpret_cast<void**>(pp + 0xFA4)[objectId]);
    if (!obj) return;
    CPlayerPool* players = Pools()->m_pPlayer;
    uint8_t* holder;                         // CLocalPlayer* or CRemotePlayer*, the first field is the ped
    if (pid == players->m_localPlayerId) {
        holder = reinterpret_cast<uint8_t*>(players->m_pLocalPlayer);
    } else {
        if (pid > 0x3EC) return;             // 1004 passes the check, same as in the original
        CPlayerInfo* info = reinterpret_cast<CPlayerInfo**>(players->m_pObject)[pid];
        if (!info || !info->m_pPlayer) return;
        holder = reinterpret_cast<uint8_t*>(info->m_pPlayer);
    }
    auto* ped = *reinterpret_cast<uint8_t**>(holder);
    game::orig::ScriptCommand(kCmd_AttachObjectToChar,
                              *reinterpret_cast<int*>(obj + 0x44), *reinterpret_cast<int*>(ped + 0x44),
                              static_cast<double>(f[0]), static_cast<double>(f[1]), static_cast<double>(f[2]),
                              static_cast<double>(f[3]), static_cast<double>(f[4]), static_cast<double>(f[5]));
}

// 84 SetObjectMaterial
void __cdecl SetObjectMaterial(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    void* pool = Pools()->m_pObject;
    uint16_t id;
    bs.ReadBits(&id, 16);
    void* obj = ObjectAt(pool, id);
    char txd[257] = {}, texture[257] = {}, font[257] = {}, text[0x801] = {};
    uint8_t len = 0, type;
    uint32_t color = 0;
    bs.ReadBits(&type, 8);
    if (type == 1) {
        uint32_t index = 0;
        uint16_t model;
        bs.ReadBits(&index, 8);
        bs.ReadBits(&model, 16);
        bs.ReadBits(&len, 8); bs.Read(txd, len);
        bs.ReadBits(&len, 8); bs.Read(texture, len);
        bs.ReadBits(&color, 32);
        if (std::strlen(txd) < 0x20 && std::strlen(texture) < 0x20) {
            const uint32_t m = model == 0xFFFF ? 0xFFFFFFFFu : model;
            if (obj) samp::Thiscall<void>(0x100A7CA0, obj, m, index, txd, texture, color);   // SetMaterial
        }
    } else if (type == 2) {
        uint32_t index = 0, size = 0, fontSize = 0, bold = 0, align = 0, fontColor, backColor;
        bs.ReadBits(&index, 8);
        bs.ReadBits(&size, 8);
        bs.ReadBits(&len, 8); bs.Read(font, len);
        bs.ReadBits(&fontSize, 8);
        bs.ReadBits(&bold, 8);
        bs.ReadBits(&fontColor, 32);
        bs.ReadBits(&backColor, 32);
        bs.ReadBits(&align, 8);
        DecodeString(text, 0x800, &bs);
        if (std::strlen(font) < 0x20 && std::strlen(text) != 0 && obj)
            samp::Thiscall<void>(0x100A7E20, obj, index, text, size, font, fontSize, bold, fontColor, backColor, align); // SetMaterialText
    }
}

// 86 ApplyAnimation / 173 ApplyActorAnimation
namespace {
struct AnimParams {
    char lib[0x100] = {}, name[0x100] = {};
    uint16_t id = 0;
    float delta = 0;
    uint8_t loop = 0, lockX = 0, lockY = 0, freeze = 0;
    int time = 0;
    void Read(BitStream& bs) {
        uint8_t libLen, nameLen;
        bs.ReadBits(&id, 16);
        bs.ReadBits(&libLen, 8);  bs.Read(lib, libLen);
        bs.ReadBits(&nameLen, 8); bs.Read(name, nameLen);
        bs.ReadBits(&delta, 32);
        bs.ReadBit(&loop);
        bs.ReadBit(&lockX);
        bs.ReadBit(&lockY);
        bs.ReadBit(&freeze);
        bs.ReadBits(&time, 32);
        lib[libLen] = '\0';
        name[nameLen] = '\0';
    }
};
} // namespace

void __cdecl ApplyAnimation(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    AnimParams a;
    a.Read(bs);
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (!pool) return;
    CPlayerPed** slot;
    if (a.id == pool->m_localPlayerId) {
        slot = &pool->m_pLocalPlayer->m_pPed;
    } else {
        if (a.id >= MAX_PLAYERS || !pool->m_bNotEmpty[a.id] || !pool->m_pObject[a.id] || !pool->m_pObject[a.id]->m_pPlayer) return;
        CRemotePlayer* rp = pool->m_pObject[a.id]->m_pPlayer;
        *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(rp) + 0x1CD) = 1;   // the animation was set by the server
        slot = &rp->m_pPed;
    }
    if (*slot)
        samp::Thiscall<void>(0x100AC9A0, *slot, a.name, a.lib, a.delta, static_cast<uint32_t>(a.loop),
                             static_cast<uint32_t>(a.lockX), static_cast<uint32_t>(a.lockY),
                             static_cast<uint32_t>(a.freeze), a.time);
}

void __cdecl ApplyActorAnimation(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    auto* pool = reinterpret_cast<uint8_t*>(Pools()->m_pActor);
    if (!pool) return;
    AnimParams a;
    a.Read(bs);
    if (a.id < 1000 && reinterpret_cast<int*>(pool + 0xFA4)[a.id] && reinterpret_cast<void**>(pool + 4)[a.id])
        samp::Thiscall<void>(0x1009BD50, reinterpret_cast<void**>(pool + 4)[a.id], a.name, a.lib, a.delta,
                             static_cast<uint32_t>(a.loop), static_cast<uint32_t>(a.lockX),
                             static_cast<uint32_t>(a.lockY), static_cast<uint32_t>(a.freeze), a.time);
}

// 87 ClearAnimations: the ped is placed where it already stands, which resets the animation.
void __cdecl ClearAnimations(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t pid;
    bs.ReadBits(&pid, 16);
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (!pool) return;
    CPlayerPed* ped;
    if (pid == pool->m_localPlayerId) {
        ped = pool->m_pLocalPlayer->m_pPed;
    } else {
        if (pid >= MAX_PLAYERS || !pool->m_bNotEmpty[pid] || !pool->m_pObject[pid] || !pool->m_pObject[pid]->m_pPlayer) return;
        CRemotePlayer* rp = pool->m_pObject[pid]->m_pPlayer;
        *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(rp) + 0x1CD) = 0;
        ped = rp->m_pPed;
    }
    if (!ped) return;
    MATRIX4X4 mat;
    ped->GetMatrix(&mat);
    ped->Unk_1009E930(mat.pos.X, mat.pos.Y, mat.pos.Z);
}

// 90 SetPlayerVelocity
void __cdecl SetPlayerVelocity(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    VECTOR v;
    bs.ReadBits(&v.X, 32);
    bs.ReadBits(&v.Y, 32);
    bs.ReadBits(&v.Z, 32);
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    if (!ped) return;
    if (samp::Thiscall<int>(0x100ACFD0, ped)) {
        const uint32_t s = samp::Thiscall<uint32_t>(0x100AB540, ped);
        samp::Thiscall<void>(0x100AB560, ped, s ^ 3);
    }
    samp::Thiscall<void>(0x1009E600, ped, v);              // CEntity::SetMoveSpeed (vector by value)
}

// 91 SetVehicleVelocity
void __cdecl SetVehicleVelocity(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t turn;
    VECTOR v;
    bs.ReadBits(&turn, 8);
    bs.ReadBits(&v.X, 32);
    bs.ReadBits(&v.Y, 32);
    bs.ReadBits(&v.Z, 32);
    CVehiclePool* vp = Pools()->m_pVehicle;
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    if (!ped || !ped->Unk_100AB5E0()) return;
    const uint16_t vid = vp->FindIDFromGtaPtr(ped->GetGtaVehicle());
    if (vid == 0xFFFF || vid >= MAX_VEHICLES || !vp->m_bNotEmpty[vid] || !vp->m_pObject[vid]) return;
    CVehicle* veh = vp->m_pObject[vid];
    if (turn == 0) samp::Thiscall<void>(0x1009E600, veh, v);          // SetMoveSpeed
    else if (turn == 1) samp::Thiscall<void>(0x1009E750, veh, v);     // SetTurnSpeed
}

// 99 MoveObject
void __cdecl MoveObject(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    float cur[3], to[3], speed, rot[3];
    bs.ReadBits(&id, 16);
    for (float& v : cur) bs.ReadBits(&v, 32);               // current position: read but unused
    for (float& v : to) bs.ReadBits(&v, 32);
    bs.ReadBits(&speed, 32);
    for (float& v : rot) bs.ReadBits(&v, 32);
    uint8_t* edit = ObjEditA();
    if (edit && *reinterpret_cast<int*>(edit + 0x80) && *reinterpret_cast<uint16_t*>(edit + 0x88) == id)
        return;                                              // the object is being edited right now
    if (void* obj = ObjectAt(Pools()->m_pObject, id))
        samp::Thiscall<void>(0x100A9340, obj, to[0], to[1], to[2], speed, rot[0], rot[1], rot[2]);
}

// 105 TextDrawSetString / 134 ShowTextDraw
void __cdecl TextDrawSetString(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t len = 0;
    auto* pool = reinterpret_cast<uint8_t*>(Pools()->m_pTextDraw);
    if (!pool) return;
    uint16_t id;
    char text[0x321];
    bs.ReadBits(&id, 16);
    bs.ReadBits(&len, 16);
    if (static_cast<uint16_t>(len) >= 0x321) return;
    bs.Read(text, static_cast<uint16_t>(len));
    text[static_cast<uint16_t>(len)] = '\0';
    if (id < 0x900 && reinterpret_cast<int*>(pool)[id] && reinterpret_cast<void**>(pool + 0x2400)[id])
        reinterpret_cast<CTextDraw**>(pool + 0x2400)[id]->SetText(text);
}
void __cdecl ShowTextDraw(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t len = 0;
    void* pool = Pools()->m_pTextDraw;
    if (!pool) return;
    uint32_t id = 0;
    uint8_t transmit[0x3F];
    char text[0x320];
    bs.ReadBits(&id, 16);
    bs.Read(reinterpret_cast<char*>(transmit), sizeof(transmit));
    bs.ReadBits(&len, 16);
    if (static_cast<uint16_t>(len) < 800) {
        bs.Read(text, static_cast<uint16_t>(len));
        text[static_cast<uint16_t>(len)] = '\0';
        samp::Thiscall<void>(0x1001E1C0, pool, id, transmit, text);                         // CTextDrawPool::New
    } else if (samp::pChat()) {
        samp::pChat()->AddDebugMessage("Warning: ignoring large TextDraw size=%u", static_cast<unsigned>(static_cast<uint16_t>(len)));
    }
}

// 112 PlayCrimeReport
void __cdecl PlayCrimeReport(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t suspect;
    int inVehicle = 0, vehModel = 0, vehColor = 0, crime = 0;
    VECTOR pos;
    bs.ReadBits(&suspect, 16);
    bs.ReadBits(&inVehicle, 32);
    bs.ReadBits(&vehModel, 32);
    bs.ReadBits(&vehColor, 32);
    bs.ReadBits(&crime, 32);
    bs.ReadBits(&pos.X, 32);
    bs.ReadBits(&pos.Y, 32);
    bs.ReadBits(&pos.Z, 32);
    samp::Thiscall<void>(0x100A1060, samp::pGame(), crime, &pos, inVehicle, vehModel, vehColor);
}

// 113 SetPlayerAttachedObject
void __cdecl SetPlayerAttachedObject(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t data[0x34] = {};
    uint16_t pid;
    int slot;
    uint8_t create;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&slot, 32);
    bs.ReadBit(&create);
    if (create) bs.Read(reinterpret_cast<char*>(data), sizeof(data));
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (!pool) return;
    bool found;
    CPlayerPed** pedSlot = PedSlotFor(pool, pid, &found);
    if (!found || !*pedSlot) return;
    if (!create) (*pedSlot)->RemoveAttachedObject(slot);
    else         (*pedSlot)->SetAttachedObject(slot, reinterpret_cast<AttachedObjectInfo*>(data));
}

// 153 SetPlayerSkin
void __cdecl SetPlayerSkin(RPCParameters* p) {
    uint32_t skin = 0;
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (!pool) return;
    uint32_t pid;
    bs.ReadBits(&pid, 32);
    bs.ReadBits(&skin, 32);
    if (!samp::Stdcall<int>(0x100B3540, skin)) {                              // IsValidPedModel
        if (samp::pChat()) samp::pChat()->AddDebugMessage("Warning: SetPlayerSkin %d isn't a valid ped model.", skin);
        return;
    }
    CPlayerPed* ped;
    if (pid == pool->m_localPlayerId) {                                       // compared as a dword, same as in the original
        ped = pool->m_pLocalPlayer->m_pPed;                                   // no null check
    } else {
        const uint16_t id = static_cast<uint16_t>(pid);
        if (id >= MAX_PLAYERS || !pool->m_bNotEmpty[id]) return;
        auto* rp = samp::Thiscall<CRemotePlayer*>(0x100010F0, pool, pid);     // GetAt
        if (!rp->m_pPed || !rp->m_byteUnk10A) return;
        ped = samp::Thiscall<CRemotePlayer*>(0x100010F0, pool, pid)->m_pPed;
        if (!ped) return;
    }
    ped->SetModelIndex(static_cast<int>(skin));
}

// 103 ClientCheck: reply to a server request (checksum of a model/memory and so on).
void __cdecl ClientCheck(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t type = 0, result = 0;
    uint32_t arg = 0, offset = 0, len = 0;
    bs.ReadBits(&type, 8);
    bs.ReadBits(&arg, 32);
    bs.ReadBits(&offset, 16);
    bs.ReadBits(&len, 16);
    if (static_cast<uint16_t>(offset) > 0x100 || static_cast<uint16_t>(len) > 0x100 || static_cast<uint16_t>(len) < 2) return;
    const uint32_t off = static_cast<uint16_t>(offset);
    auto respond = [](int t, uint32_t a, uint32_t r) { samp::Cdecl<void>(0x10011640, t, a, r); };

    switch (type) {
    case 'F':                                                                  // model info
        if (samp::Stdcall<int>(0x100B3520, arg)) {
            if (uintptr_t mi = samp::Stdcall<uintptr_t>(0x100A71B0, arg)) result = Checksum(off + mi, len);
        }
        respond(0x46, arg, result);
        break;
    case 2: {                                                                  // flags of the player's ped/vehicle
        CGame* game = samp::pGame();
        if (game->FindPlayerPed()) {
            if (game->FindPlayerPed()->Unk_100AB5E0() && !game->FindPlayerPed()->IsAPassenger()) {
                auto* gveh = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(game->FindPlayerPed()->m_pPed) + 0x58C);
                if (gveh) { arg = *reinterpret_cast<uint32_t*>(gveh + 0x40); result = 2; }
            } else if (auto* gped = reinterpret_cast<uint8_t*>(game->FindPlayerPed()->m_pPed)) {
                arg = *reinterpret_cast<uint32_t*>(gped + 0x40);
                result = 1;
            }
        }
        respond(2, arg, result);
        break;
    }
    case 'G':                                                                  // model collision (loads the model if needed)
        if (samp::Stdcall<int>(0x100B3520, arg)) {
            CGame* game = samp::pGame();
            int tries = 0;
            if (!samp::Thiscall<int>(0x100A0260, game, arg)) {                 // IsModelLoaded
                samp::Thiscall<void>(0x100A0230, game, arg, 2);                // RequestModel
                samp::Thiscall<void>(0x100A0250, game);                        // LoadRequestedModels
                while (!samp::Thiscall<int>(0x100A0260, game, arg) && ++tries < 1001) Sleep(1);
            }
            if (samp::Thiscall<int>(0x100A0260, game, arg)) {
                if (uintptr_t col = samp::Stdcall<uintptr_t>(0x100B3E40, arg)) result = Checksum(off + col, len);
                if (samp::Stdcall<int16_t>(0x100B3E70, arg) == 0)
                    samp::Thiscall<void>(0x100A0290, game, arg, 0);            // unload the model
            }
        }
        respond(0x47, arg, result);
        break;
    case 5:                                                                    // gta_sa.exe memory
        if (arg < 0x400000 || arg > 0x856E00) return;
        if (arg) result = Checksum(off + arg, len);
        respond(5, arg, result);
        break;
    case 'E': {                                                                // samp.dll memory
        if (arg > 800000) return;
        const uintptr_t sampBase = samp::Var<uintptr_t>(0x1026E880);
        if (sampBase + arg) result = Checksum(off + sampBase + arg, len);
        respond(0x45, arg, result);
        break;
    }
    case 'H':                                                                  // time
        respond(0x48, (raknet::orig::GetTime() & 0x0FFFFFFF) | 0x30000000, 0);
        break;
    default:
        break;
    }
}

} // namespace rpc

void InjectScriptRpcObjectsHooks() {
    RH_FN("RPC::CreateObject",             0x1001AC50, &rpc::CreateObject);
    RH_FN("RPC::AttachObjectToPlayer",     0x1001BFB0, &rpc::AttachObjectToPlayer);
    RH_FN("RPC::SetObjectMaterial",        0x1001AFB0, &rpc::SetObjectMaterial);
    RH_FN("RPC::ApplyAnimation",           0x1001A260, &rpc::ApplyAnimation);
    RH_FN("RPC::ApplyActorAnimation",      0x1001CFF0, &rpc::ApplyActorAnimation);
    RH_FN("RPC::ClearAnimations",          0x10017EB0, &rpc::ClearAnimations);
    RH_FN("RPC::SetPlayerVelocity",        0x10018170, &rpc::SetPlayerVelocity);
    RH_FN("RPC::SetVehicleVelocity",       0x10018270, &rpc::SetVehicleVelocity);
    RH_FN("RPC::MoveObject",               0x1001B810, &rpc::MoveObject);
    RH_FN("RPC::TextDrawSetString",        0x1001C810, &rpc::TextDrawSetString);
    RH_FN("RPC::ShowTextDraw",             0x1001C630, &rpc::ShowTextDraw);
    RH_FN("RPC::PlayCrimeReport",          0x10018960, &rpc::PlayCrimeReport);
    RH_FN("RPC::SetPlayerAttachedObject",  0x10018820, &rpc::SetPlayerAttachedObject);
    RH_FN("RPC::SetPlayerSkin",            0x10018AA0, &rpc::SetPlayerSkin);
    RH_FN("RPC::ClientCheck",              0x10011710, &rpc::ClientCheck);
}
