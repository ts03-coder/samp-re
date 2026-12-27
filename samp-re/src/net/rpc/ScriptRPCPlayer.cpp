// Script RPC handlers (registered in 0x1001D9E0): mostly the player: position, health, weapons, money, spawn, menus, sounds.
#include "RpcCommon.h"
#include "../../audio/CAudioStream.h"
#include "../CDownloader.h"

using namespace raknet;
using namespace rpc;

namespace {
CLocalPlayer* LocalPlayer() { return Pools()->m_pPlayer->m_pLocalPlayer; }
CPlayerPed*   LocalPed()    { return LocalPlayer()->m_pPed; }
// An object from the object pool: id <= 1000, m_bNotEmpty (+4) and the pointer (+0xFA4).
void* ObjectAt(void* objPool, uint16_t id) {
    auto* p = reinterpret_cast<uint8_t*>(objPool);
    if (id >= 0x3E9 || !reinterpret_cast<int*>(p + 4)[id]) return nullptr;
    return reinterpret_cast<void**>(p + 0xFA4)[id];
}
inline constexpr uintptr_t kCmd_CreateExplosion = 0x100E620C; // SCRIPT_COMMAND "H\tfffii"
} // namespace

namespace rpc {

// 11 SetPlayerName
void __cdecl SetPlayerName(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    char name[0x20];
    uint16_t pid;
    uint8_t len, success;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&len, 8);
    if (len >= 25) return;
    bs.Read(name, len);
    bs.ReadBits(&success, 8);
    name[len] = '\0';
    if (success == 1 && pid < 0x3ED && pool->m_pObject[pid])
        reinterpret_cast<msvc71::string*>(reinterpret_cast<uint8_t*>(pool->m_pObject[pid]) + 8)->assign(name, std::strlen(name));
    if (pool->m_localPlayerId == pid)
        pool->m_localPlayerName.assign(name, std::strlen(name));
}

// 12 SetPlayerPos
void __cdecl SetPlayerPos(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (!pool) return;
    CLocalPlayer* lp = pool->m_pLocalPlayer;
    if (!lp) return;
    float x, y, z;
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    lp->m_nSurfingMode = 0;
    lp->SetUnk2DA(0, 0);
    lp->m_pPed->Unk_1009E930(x, y, z);
}

// 13 SetPlayerPosFindZ
void __cdecl SetPlayerPosFindZ(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CLocalPlayer* lp = LocalPlayer();
    float x, y, z;
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    z = static_cast<float>(samp::Thiscall<double>(0x1009FCF0, samp::pGame(), x, y, z) + 1.5);  // FindGroundZ + 1.5
    lp->m_nSurfingMode = 0;
    lp->SetUnk2DA(0, 0);
    lp->m_pPed->Unk_1009E930(x, y, z);
}

// 14 SetPlayerHealth / 66 SetPlayerArmour
void __cdecl SetPlayerHealth(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    float v;
    bs.ReadBits(&v, 32);
    LocalPed()->SetHealth(v);
}
void __cdecl SetPlayerArmour(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    float v;
    bs.ReadBits(&v, 32);
    samp::Thiscall<void>(0x100AB520, LocalPed(), v);       // SetArmour
}

// 15 TogglePlayerControllable
void __cdecl TogglePlayerControllable(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t v;
    bs.ReadBits(&v, 8);
    samp::pGame()->FindPlayerPed()->Unk_100ABF00(v);
}

// 16 PlaySound
void __cdecl PlaySound(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int sound;
    float x, y, z;
    bs.ReadBits(&sound, 32);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    samp::pGame()->m_pAudio->PlaySound(sound, x, y, z);
}

// 17 SetPlayerWorldBounds
void __cdecl SetPlayerWorldBounds(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    for (int i = 0; i < 4; ++i) bs.ReadBits(&Settings()->m_fWorldBounds[i], 32);
}

// 18 GivePlayerMoney / 20 ResetPlayerMoney
void __cdecl GivePlayerMoney(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int amount;
    bs.ReadBits(&amount, 32);
    samp::Thiscall<void>(0x100A0840, samp::pGame(), amount);
}
void __cdecl ResetPlayerMoney(RPCParameters*) { samp::pGame()->Unk_100A1990(); }

// 19 SetPlayerFacingAngle
void __cdecl SetPlayerFacingAngle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    float a;
    bs.ReadBits(&a, 32);
    samp::pGame()->FindPlayerPed()->SetRotation(a);
}

// 21 ResetPlayerWeapons / 22 GivePlayerWeapon
void __cdecl ResetPlayerWeapons(RPCParameters*) { LocalPed()->Unk_100AB780(); }
void __cdecl GivePlayerWeapon(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int weapon, ammo;
    bs.ReadBits(&weapon, 32);
    bs.ReadBits(&ammo, 32);
    LocalPed()->GiveWeapon(weapon, ammo);
}

// 33 SetPlayerShopName
void __cdecl SetPlayerShopName(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    char name[0x21] = {};
    bs.Read(name, 0x20);
    if (CPlayerPed* ped = samp::pGame()->FindPlayerPed()) {
        const char* arg;
        if (std::strlen(name) == 0) {
            samp::Thiscall<void>(0x100ADAF0, ped, static_cast<const char*>(nullptr));
            arg = "";
        } else {
            samp::Thiscall<void>(0x100ADAF0, ped, static_cast<const char*>(name));
            arg = name;
        }
        ped->Unk_100ADA70(arg);
    }
}

// 35 SetPlayerDrunkLevel
void __cdecl SetPlayerDrunkLevel(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int level;
    bs.ReadBits(&level, 32);
    if (CPlayerPed* ped = samp::pGame()->FindPlayerPed()) ped->Unk_100AD720(level);
}

// 41 PlayAudioStream / 42 StopAudioStream
void __cdecl PlayAudioStream(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    char url[257] = {};
    uint8_t len = 0;
    float x = 0, y = 0, z = 0, radius = 0;
    uint32_t usePos = 0;
    bs.ReadBits(&len, 8);
    bs.Read(url, len);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    bs.ReadBits(&radius, 32);
    bs.ReadBits(&usePos, 8);
    if (CAudioStream* as = samp::pAudioStream())
        samp::Thiscall<void>(0x100661F0, as, url, x, y, z, radius, usePos);    // CAudioStream::Play
}
void __cdecl StopAudioStream(RPCParameters*) {
    if (CAudioStream* as = samp::pAudioStream()) as->Stop(false);
}

// 43 RemoveBuildingForPlayer
void __cdecl RemoveBuildingForPlayer(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int model = 0;
    float x = 0, y = 0, z = 0, radius = 0;
    bs.ReadBits(&model, 32);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    bs.ReadBits(&radius, 32);
    samp::Cdecl<void>(0x1009CCC0, model, x, y, z, radius);
}

// 45 SetObjectPos / 46 SetObjectRot / 47 DestroyObject
void __cdecl SetObjectPos(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    float x, y, z, rot;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    bs.ReadBits(&rot, 32);
    if (void* obj = ObjectAt(Pools()->m_pObject, id))
        samp::Thiscall<void>(0x1009E930, obj, x, y, z);     // CEntity::Teleport
}
void __cdecl SetObjectRot(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    VECTOR rot;
    bs.ReadBits(&id, 16);
    bs.ReadBits(&rot.X, 32);
    bs.ReadBits(&rot.Y, 32);
    bs.ReadBits(&rot.Z, 32);
    void* pool = Pools()->m_pObject;
    if (pool) {
        if (void* obj = ObjectAt(pool, id)) samp::Thiscall<void>(0x100A7810, obj, &rot);   // CObject::SetRotation
    }
}
void __cdecl DestroyObject(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t id = 0;
    bs.ReadBits(&id, 16);
    void* pool = Pools()->m_pObject;
    CLocalPlayer* lp = Pools()->m_pPlayer->m_pLocalPlayer;
    if (void* obj = ObjectAt(pool, static_cast<uint16_t>(id))) {
        if (lp && lp->m_nUnk2DA == static_cast<int>(reinterpret_cast<uintptr_t>(obj))) {
            lp->m_nUnk2DA = 0;
            lp->m_nSurfingMode = 0;
        }
        samp::Thiscall<void>(0x10012500, pool, id);         // CObjectPool::Delete
    }
}

// 48 [~]: model downloader counter
void __cdecl Unk48(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int v = 0;
    bs.ReadBits(&v, 32);
    CDownloader* dl = samp::pDownloader();
    if (dl && dl->m_nUnk217 != v) {
        dl->m_nUnk217 = v;
        reinterpret_cast<uint8_t*>(dl)[0x221] = 0;
        reinterpret_cast<uint8_t*>(dl)[0x220] = 0;
    }
}

// 55 DeathMessage: a line in the kill list.
void __cdecl DeathMessage(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    uint16_t killer, victim;
    uint32_t reason = 0;
    bs.ReadBits(&killer, 16);
    bs.ReadBits(&victim, 16);
    bs.ReadBits(&reason, 8);
    if (victim == 0xFFFF) return;

    const char* killerName = nullptr;
    uint32_t killerColor = 0;
    if (killer != 0xFFFF) {
        if (pool->m_localPlayerId == killer) {
            killerName = pool->m_localPlayerName.c_str();
            killerColor = samp::Thiscall<uint32_t>(0x10003DA0, pool->m_pLocalPlayer);
        } else if (killer < MAX_PLAYERS && pool->m_bNotEmpty[killer]) {
            killerName = samp::Thiscall<const char*>(0x10016F00, pool, static_cast<uint32_t>(killer));   // GetPlayerName
            void* rp = samp::Thiscall<void*>(0x100010F0, pool, static_cast<uint32_t>(killer));         // GetAt
            killerColor = samp::Thiscall<uint32_t>(0x10015C10, rp);                                     // CRemotePlayer::GetColor
        }
    }
    const char* victimName = nullptr;
    uint32_t victimColor = 0;
    if (pool->m_localPlayerId == victim) {
        victimName = pool->m_localPlayerName.c_str();
        victimColor = samp::Thiscall<uint32_t>(0x10003DA0, pool->m_pLocalPlayer);
    } else if (victim < MAX_PLAYERS && pool->m_bNotEmpty[victim]) {
        victimName = samp::Thiscall<const char*>(0x10016F00, pool, static_cast<uint32_t>(victim));
        CPlayerInfo* info = pool->m_pObject[victim];
        victimColor = samp::Thiscall<uint32_t>(0x10015C10, info ? info->m_pPlayer : nullptr);
    }
    if (void* dw = samp::pDeathWindow())
        samp::Thiscall<void>(0x10069F40, dw, killerName, victimName, killerColor, victimColor, reason); // CDeathWindow::AddMessage
}

// 56 SetPlayerMapIcon / 144 RemovePlayerMapIcon (in ScriptRPCWorld.cpp)
void __cdecl SetPlayerMapIcon(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t id, type, style;
    float x, y, z;
    int color;
    bs.ReadBits(&id, 8);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    bs.ReadBits(&type, 8);
    bs.ReadBits(&color, 32);
    bs.ReadBits(&style, 8);
    samp::pNetGame()->SetMapIcon(id, x, y, z, type, color, style);
}

// 57 RemoveVehicleComponent
void __cdecl RemoveVehicleComponent(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CVehiclePool* vp = Pools()->m_pVehicle;
    if (!vp) return;
    uint16_t vid;
    uint32_t component = 0;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&component, 16);
    if (vid < MAX_VEHICLES && vp->m_bNotEmpty[vid])
        samp::Thiscall<void>(0x100B7810, vp->m_pObject[vid], component);   // CVehicle::RemoveComponent
}

// 64 [~]: reads 16 bits and does nothing
void __cdecl Unk64(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t v;
    bs.ReadBits(&v, 16);
}

// 65 LinkVehicleToInterior
void __cdecl LinkVehicleToInterior(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint32_t vid = 0, interior = 0;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&interior, 8);
    samp::Thiscall<void>(0x1001E3B0, Pools()->m_pVehicle, vid, interior);
}

// 67 SetPlayerArmedWeapon
void __cdecl SetPlayerArmedWeapon(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    int weapon;
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    if (ped && (bs.ReadBits(&weapon, 32), weapon >= 0) && weapon < 47)
        samp::Thiscall<void>(0x100AB7D0, ped, weapon, 0);
}

// 68 SetSpawnInfo
void __cdecl SetSpawnInfo(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    PLAYER_SPAWN_INFO info;
    CPlayerPool* pool = Pools()->m_pPlayer;
    bs.Read(reinterpret_cast<char*>(&info), sizeof(info));
    pool->m_pLocalPlayer->SetSpawnInfo(&info);
}

// 69 SetPlayerTeam
void __cdecl SetPlayerTeam(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    uint16_t pid;
    uint8_t team;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&team, 8);
    if (pid == pool->m_localPlayerId) {
        pool->m_pLocalPlayer->m_byteUnk10C = team;
    } else if (pid < 0x3ED && pool->m_pObject[pid] && pool->m_pObject[pid]->m_pPlayer) {
        pool->m_pObject[pid]->m_pPlayer->m_nUnk109 = team;
    }
}

// 70 PutPlayerInVehicle / 71 RemovePlayerFromVehicle
void __cdecl PutPlayerInVehicle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t vid;
    uint8_t seat;
    bs.ReadBits(&vid, 16);
    bs.ReadBits(&seat, 8);
    void* gtaVeh = samp::Thiscall<void*>(0x1001E470, Pools()->m_pVehicle, static_cast<uint32_t>(vid)); // GetGtaVehicle
    CVehiclePool* vp = Pools()->m_pVehicle;
    CVehicle* veh = (vid < MAX_VEHICLES && vp->m_bNotEmpty[vid]) ? vp->m_pObject[vid] : nullptr;
    if (gtaVeh && veh)
        samp::Thiscall<void>(0x100ABA00, samp::pGame()->FindPlayerPed(), gtaVeh, static_cast<uint32_t>(seat));
}
void __cdecl RemovePlayerFromVehicle(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    samp::Thiscall<void>(0x100ABC50, LocalPed());
}

// 72 SetPlayerColor
void __cdecl SetPlayerColor(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    CPlayerPool* pool = Pools()->m_pPlayer;
    uint16_t pid;
    uint32_t color;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&color, 32);
    if (pid == pool->m_localPlayerId) {
        samp::Thiscall<void>(0x10003D50, pool->m_pLocalPlayer, color);          // CLocalPlayer::SetColor
    } else if (pid < 0x3ED && pool->m_pObject[pid] && pool->m_pObject[pid]->m_pPlayer) {
        samp::Thiscall<void>(0x10015BE0, pool->m_pObject[pid]->m_pPlayer, color); // CRemotePlayer::SetColor
    }
}

// 73 DisplayGameText
void __cdecl DisplayGameText(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    char text[0x100] = {};
    int style, time, len;
    bs.ReadBits(&style, 32);
    bs.ReadBits(&time, 32);
    bs.ReadBits(&len, 32);
    if (len > 0 && len < 201) {
        bs.Read(text, len);
        text[len] = '\0';
        samp::Thiscall<void>(0x100A05D0, samp::pGame(), text, time, style);
    }
}

// 74 ForceClassSelection
void __cdecl ForceClassSelection(RPCParameters*) { LocalPlayer()->m_bClassSelectionRequested = 1; }

// 76 InitMenu
void __cdecl InitMenu(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    if (!samp::pNetGame()) return;
    CMenuPool* menus = Pools()->m_pMenu;
    uint8_t menuId;
    uint32_t twoColumns;
    char text[0x20];
    float x, y, col1Width, col2Width = 0;
    struct { int bMenu; int bRow[12]; } interaction;
    bs.ReadBits(&menuId, 8);
    bs.ReadBits(&twoColumns, 32);
    bs.Read(text, 0x20);
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&col1Width, 32);
    if (twoColumns) bs.ReadBits(&col2Width, 32);
    bs.ReadBits(&interaction.bMenu, 32);
    for (int i = 0; i < 12; ++i) bs.ReadBits(&interaction.bRow[i], 32);

    if (menuId < 0x81 && reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(menus) + 0x200)[menuId])
        samp::Thiscall<void>(0x10007C00, menus, static_cast<uint32_t>(menuId));         // CMenuPool::Delete
    void* menu = samp::Thiscall<void*>(0x10007B30, menus, static_cast<uint32_t>(menuId), text, x, y,
                                       static_cast<uint32_t>(static_cast<uint8_t>(twoColumns + 1)), col1Width, col2Width, &interaction);
    if (!menu) return;
    for (uint32_t column = 0; column < (twoColumns ? 2u : 1u); ++column) {
        bs.Read(text, 0x20);
        samp::Thiscall<void>(0x100A6DB0, menu, column, text);                           // SetColumnTitle
        uint8_t count;
        bs.ReadBits(&count, 8);
        for (uint8_t row = 0; row < count; ++row) {
            bs.Read(text, 0x20);
            samp::Thiscall<void>(0x100A6D80, menu, column, static_cast<uint32_t>(row), text); // AddMenuItem
        }
    }
}

// 77 ShowMenu / 78 HideMenu
void __cdecl ShowMenu(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    if (!samp::pNetGame()) return;
    uint32_t id = 0;
    bs.ReadBits(&id, 8);
    samp::Thiscall<void>(0x10007C50, Pools()->m_pMenu, id);
}
void __cdecl HideMenu(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    if (!samp::pNetGame()) return;
    uint32_t id = 0;
    bs.ReadBits(&id, 8);
    samp::Thiscall<void>(0x10007CB0, Pools()->m_pMenu, id);
}

// 79 CreateExplosion
void __cdecl CreateExplosion(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    float x, y, z, radius;
    int type;
    bs.ReadBits(&x, 32);
    bs.ReadBits(&y, 32);
    bs.ReadBits(&z, 32);
    bs.ReadBits(&type, 32);
    bs.ReadBits(&radius, 32);
    game::orig::ScriptCommand(kCmd_CreateExplosion, static_cast<double>(x), static_cast<double>(y),
                              static_cast<double>(z), type, static_cast<double>(radius));
}

// 80 ShowPlayerNameTagForPlayer
void __cdecl ShowPlayerNameTagForPlayer(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t pid;
    uint8_t show;
    bs.ReadBits(&pid, 16);
    bs.ReadBits(&show, 8);
    CPlayerPool* pool = Pools()->m_pPlayer;
    if (pid < MAX_PLAYERS && pool->m_bNotEmpty[pid]) {
        CPlayerInfo* info = pool->m_pObject[pid];
        auto* rp = reinterpret_cast<uint8_t*>(info ? info->m_pPlayer : nullptr);   // no check, same as in the original
        *reinterpret_cast<uint32_t*>(rp + 0x10) = show != 0;
    }
}

// 81 AttachCameraToObject
void __cdecl AttachCameraToObject(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint16_t id;
    bs.ReadBits(&id, 16);
    void* objPool = Pools()->m_pObject;
    if (id < 0x3E9 && reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(objPool) + 4)[id]) {
        LocalPlayer()->m_bSpectateProcessed = 1;
        void* obj = ObjectAt(Pools()->m_pObject, id);
        samp::Thiscall<void>(0x1009CF50, samp::pGame()->m_pCamera, obj);      // CCamera::AttachToEntity
    }
}

// 82 InterpolateCamera
void __cdecl InterpolateCamera(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t setPos = 1;
    VECTOR from, to;
    int time;
    uint32_t cut;
    bs.ReadBit(&setPos);
    bs.ReadBits(&from.X, 32); bs.ReadBits(&from.Y, 32); bs.ReadBits(&from.Z, 32);
    bs.ReadBits(&to.X, 32);   bs.ReadBits(&to.Y, 32);   bs.ReadBits(&to.Z, 32);
    bs.ReadBits(&time, 32);
    bs.ReadBits(&cut, 8);
    if (static_cast<uint8_t>(cut) < 1 || static_cast<uint8_t>(cut) > 2)
        cut = (cut & 0xFFFFFF00u) | 2;
    if (time > 0) {
        LocalPlayer()->m_bSpectateProcessed = 1;
        if (setPos) samp::Thiscall<void>(0x1009CE80, samp::pGame()->m_pCamera, &from, &to, time, cut); // InterpolatePosition
        else        samp::Thiscall<void>(0x1009CEF0, samp::pGame()->m_pCamera, &from, &to, time, cut); // InterpolateLookAt
    }
}

// 83 SelectTextDraw
void __cdecl SelectTextDraw(RPCParameters* p) {
    BitStream bs(p->input, RpcLength(p), false);
    uint8_t enable = 0;
    uint32_t hoverColor = 0;
    bs.ReadBit(&enable);
    bs.ReadBits(&hoverColor, 32);
    if (int* b = ObjectSelection(); b && *b) samp::Thiscall<void>(0x1006D410, b, 0);
    if (uint8_t* a = ObjEditA(); a && *reinterpret_cast<int*>(a + 0x80)) samp::Thiscall<void>(0x100724D0, a, 0);
    if (!enable) {
        if (int* sel = TextDrawSelection()) samp::Thiscall<void>(0x10070E30, sel);
    } else if (int* sel = TextDrawSelection()) {
        samp::Thiscall<void>(0x10070D50, sel, hoverColor);
    }
}

} // namespace rpc

void InjectScriptRpcPlayerHooks() {
    RH_FN("RPC::SetPlayerName",              0x1001D880, &rpc::SetPlayerName);
    RH_FN("RPC::SetPlayerPos",               0x10018C30, &rpc::SetPlayerPos);
    RH_FN("RPC::SetPlayerPosFindZ",          0x10018D50, &rpc::SetPlayerPosFindZ);
    RH_FN("RPC::SetPlayerHealth",            0x10018E60, &rpc::SetPlayerHealth);
    RH_FN("RPC::SetPlayerArmour",            0x1001A470, &rpc::SetPlayerArmour);
    RH_FN("RPC::TogglePlayerControllable",   0x10019BA0, &rpc::TogglePlayerControllable);
    RH_FN("RPC::PlaySound",                  0x10019C40, &rpc::PlaySound);
    RH_FN("RPC::SetPlayerWorldBounds",       0x10019D20, &rpc::SetPlayerWorldBounds);
    RH_FN("RPC::GivePlayerMoney",            0x10019E10, &rpc::GivePlayerMoney);
    RH_FN("RPC::ResetPlayerMoney",           0x100179C0, &rpc::ResetPlayerMoney);
    RH_FN("RPC::SetPlayerFacingAngle",       0x10019EB0, &rpc::SetPlayerFacingAngle);
    RH_FN("RPC::ResetPlayerWeapons",         0x100179D0, &rpc::ResetPlayerWeapons);
    RH_FN("RPC::GivePlayerWeapon",           0x10019F50, &rpc::GivePlayerWeapon);
    RH_FN("RPC::SetPlayerShopName",          0x10017770, &rpc::SetPlayerShopName);
    RH_FN("RPC::SetPlayerDrunkLevel",        0x100186D0, &rpc::SetPlayerDrunkLevel);
    RH_FN("RPC::PlayAudioStream",            0x1001CC60, &rpc::PlayAudioStream);
    RH_FN("RPC::StopAudioStream",            0x10017A20, &rpc::StopAudioStream);
    RH_FN("RPC::RemoveBuildingForPlayer",    0x1001CDD0, &rpc::RemoveBuildingForPlayer);
    RH_FN("RPC::SetObjectPos",               0x1001B320, &rpc::SetObjectPos);
    RH_FN("RPC::SetObjectRot",               0x1001B430, &rpc::SetObjectRot);
    RH_FN("RPC::DestroyObject",              0x1001B530, &rpc::DestroyObject);
    RH_FN("RPC::Unk48",                      0x1001D560, &rpc::Unk48);
    RH_FN("RPC::DeathMessage",               0x1001D610, &rpc::DeathMessage);
    RH_FN("RPC::SetPlayerMapIcon",           0x1001A0A0, &rpc::SetPlayerMapIcon);
    RH_FN("RPC::RemoveVehicleComponent",     0x1001BED0, &rpc::RemoveVehicleComponent);
    RH_FN("RPC::Unk64",                      0x1001A010, &rpc::Unk64);
    RH_FN("RPC::LinkVehicleToInterior",      0x10019840, &rpc::LinkVehicleToInterior);
    RH_FN("RPC::SetPlayerArmedWeapon",       0x10018770, &rpc::SetPlayerArmedWeapon);
    RH_FN("RPC::SetSpawnInfo",               0x10017870, &rpc::SetSpawnInfo);
    RH_FN("RPC::SetPlayerTeam",              0x10019020, &rpc::SetPlayerTeam);
    RH_FN("RPC::PutPlayerInVehicle",         0x10018F10, &rpc::PutPlayerInVehicle);
    RH_FN("RPC::RemovePlayerFromVehicle",    0x10017920, &rpc::RemovePlayerFromVehicle);
    RH_FN("RPC::SetPlayerColor",             0x10019110, &rpc::SetPlayerColor);
    RH_FN("RPC::DisplayGameText",            0x10019200, &rpc::DisplayGameText);
    RH_FN("RPC::ForceClassSelection",        0x10017A00, &rpc::ForceClassSelection);
    RH_FN("RPC::InitMenu",                   0x1001C170, &rpc::InitMenu);
    RH_FN("RPC::ShowMenu",                   0x1001C430, &rpc::ShowMenu);
    RH_FN("RPC::HideMenu",                   0x1001C4E0, &rpc::HideMenu);
    RH_FN("RPC::CreateExplosion",            0x1001B620, &rpc::CreateExplosion);
    RH_FN("RPC::ShowPlayerNameTagForPlayer", 0x1001B730, &rpc::ShowPlayerNameTagForPlayer);
    RH_FN("RPC::AttachCameraToObject",       0x10019900, &rpc::AttachCameraToObject);
    RH_FN("RPC::InterpolateCamera",          0x10019A00, &rpc::InterpolateCamera);
    RH_FN("RPC::SelectTextDraw",             0x1001CEF0, &rpc::SelectTextDraw);
}
