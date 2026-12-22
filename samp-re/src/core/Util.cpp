// Leftover functions from core/Util and net (samp.dll) that are still in use:
//   CGame::FindPlayerPed 0x10001010 (creates the local player's ped on first use), CGame::GetCamera 0x10002D10,
//   ScmEvent 0x10001A50 (paint job/tuning/car color, entering a mod shop together with the driver),
//   WordWrap 0x10016FB0 (line breaks in chat bubbles), StrUpper 0x10017250, PedGetAttachedObject 0x10013330,
//   ReadObjectMaterials 0x1001A980 (object materials from CreateObject), CSnapshot ctor 0x1006C550.
// RPC 125 (0x100179F0) and CSrvNetStats::Draw (0x10070B70) are a single ret byte: a hook won't fit there and isn't needed.
#include "../game/CGame.h"
#include "../game/GameObjects.h"
#include "../Globals.h"
#include "Hook.h"
#include "../net/CLocalPlayer.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "../raknet/BitStream.h"
#include "../gui/CChat.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
}

// CGame: +4 CCamera*, +8 CPlayerPed* of the local player.
struct CGameUtil {
    // 0x10001010: the local player's ped, created on first access (CPlayerPed is 0x32D bytes, ctor 0x100AB1E0).
    CPlayerPed* FindPlayerPed() {
        if (!F<CPlayerPed*>(this, 8)) {
            void* mem = samp::crt::New(0x32D);
            F<CPlayerPed*>(this, 8) = mem ? samp::Thiscall<CPlayerPed*>(0x100AB1E0, mem) : nullptr;   // CPlayerPed::CPlayerPed
        }
        return F<CPlayerPed*>(this, 8);
    }
    // 0x10002D10
    void* GetCamera() { return F<void*>(this, 4); }
};

namespace util {
// 0x10001A50: SCM event from the server (RPC ScmEvent): 1 paint job, 2 component, 3 car colors,
// 4 entering/leaving a mod shop: a passenger in the same car as the driver playerId is moved along with them.
void __cdecl ScmEvent(int playerId, int event, int p1, int p2, int p3) {
    CNetGame* ng = samp::pNetGame();
    if (!ng || G<int>(0x100FE0A0)) return;   // bSkipSpawnReset
    CVehiclePool* vp = ng->m_pPools->m_pVehicle;
    CPlayerPool* pp = ng->m_pPools->m_pPlayer;
    if (!pp || !vp) return;
    switch (event) {
    case 1:
        if (CVehicle* v = vp->GetAt(static_cast<uint16_t>(p1))) v->SetPaintjob(static_cast<uint8_t>(p2));
        return;
    case 2:
        if (CVehicle* v = vp->GetAt(static_cast<uint16_t>(p1))) v->AddComponent(static_cast<uint16_t>(p2));
        return;
    case 3:
        if (CVehicle* v = vp->GetAt(static_cast<uint16_t>(p1))) v->SetColor(p2, p3);
        return;
    case 4: {
        if (static_cast<uint16_t>(playerId) > MAX_PLAYERS) return;
        CRemotePlayer* rp = pp->GetAt(static_cast<uint16_t>(playerId));
        CLocalPlayer* lp = pp->m_pLocalPlayer;
        CVehicle* veh = vp->GetAt(static_cast<uint16_t>(p1));
        if (!veh || !rp || !lp) return;
        CPlayerPed* local = lp->m_pPed;
        CPlayerPed* remote = rp->m_pPed;
        if (!local || !remote) return;
        if (!remote->Unk_100AB5E0() || !local->Unk_100AB5E0()) return;
        if (remote->IsAPassenger() || !local->IsAPassenger()) return;
        if (remote->GetVehicleRef() != local->GetVehicleRef()) return;
        CVehicle* rv = rp->m_pVehicle;
        if (p2) {
            if (rv) rv->LinkToInterior(p3);
            local->Unk_100ACAB0(p3, 0);
            local->Unk_100ABF00(0);
        } else {
            if (rv) rv->LinkToInterior(0);
            local->Unk_100ACAB0(0, 0);
            local->Unk_100ABF00(1);
        }
        return;
    }
    default: return;
    }
}

// 0x10016FB0: wraps a string at lineLen characters: breaks at the last space if it is within tolerance of the limit,
// otherwise inserts a hard '\n'. Returns the number of lines (−1 if the string is longer than 512).
int __cdecl WordWrap(char* s, int lineLen, int tolerance) {
    int remain = static_cast<int>(std::strlen(s));
    char tail[0x201] = {};
    int lines = 1;
    if (std::strlen(s) > 0x200) return -1;
    int pos = 0, limit = lineLen;
    while (remain > lineLen) {
        int back = lineLen;
        if (s[pos + lineLen] != ' ') {
            while (back != 0) {
                --back;
                if (s[pos + back] == ' ') break;
            }
        }
        if (limit - pos - back > tolerance) {
            std::strcpy(tail, s + limit);
            s[limit + 1] = 0;
            s[limit] = '\n';
            std::strcat(s, tail);
            remain -= lineLen;
            pos = limit + 1;
            limit = pos + lineLen;
        } else {
            pos += back;
            remain -= back;
            s[pos] = '\n';
            limit = pos + lineLen;
        }
        ++lines;
    }
    return lines;
}
// 0x10017250: uppercases Latin letters in place.
void __cdecl StrUpper(char* s) {
    for (; *s; ++s)
        if (*s > 0x60 && *s < 0x7B) *s = static_cast<char>(*s - 0x20);
}

// 0x1001A980: object materials from the CreateObject stream: count entries of type 1 (texture) or 2 (text).
// The color and the string length aren't reset between entries (same as in the original).
void __cdecl ReadObjectMaterials(uint8_t count, CObject* obj, raknet::BitStream* bs) {
    uint32_t color = 0;
    uint8_t len = 0, type = 0, index = 0;
    for (int n = count; n; --n) {
        char txd[0x101] = {}, texture[0x101] = {}, font[0x101] = {}, text[0x801] = {};
        bs->ReadBits(&type, 8);
        if (type == 1) {
            uint16_t model = 0;
            bs->ReadBits(&index, 8);
            bs->ReadBits(&model, 16);
            bs->ReadBits(&len, 8);
            bs->Read(txd, len);
            bs->ReadBits(&len, 8);
            bs->Read(texture, len);
            bs->ReadBits(&color, 32);
            if (std::strlen(txd) >= 0x20 || std::strlen(texture) >= 0x20) continue;
            int m = model;
            if (m == 0xFFFF || m > 20000) m = -1;
            if (obj) obj->SetMaterial(m, index, txd, texture, color);
        } else if (type == 2) {
            uint32_t size = 0, fontSize = 0, bold = 0, align = 0, fontColor = 0, backColor = 0;
            bs->ReadBits(&index, 8);
            bs->ReadBits(&size, 8);
            bs->ReadBits(&len, 8);
            bs->Read(font, len);
            bs->ReadBits(&fontSize, 8);
            bs->ReadBits(&bold, 8);
            bs->ReadBits(&fontColor, 32);
            bs->ReadBits(&backColor, 32);
            bs->ReadBits(&align, 8);
            samp::Thiscall<bool>(0x10053B90, samp::Cdecl<void*>(0x100534F0), text, 0x800, bs, 0);   // StringCompressor::DecodeString
            if (std::strlen(font) >= 0x20 || !std::strlen(text) || !obj) continue;
            obj->SetMaterialText(index, text, static_cast<uint8_t>(size), font, static_cast<uint8_t>(fontSize),
                                 static_cast<uint8_t>(bold), fontColor, backColor, static_cast<uint8_t>(align));
        }
    }
}
} // namespace util

// 0x10013330: CPlayerPed: attached object in slot 0..9 (+0x4C is used, +0x27C CObject*).
struct PedAttach {
    void* GetAttachedObject(int slot) {
        if (slot < 0 || slot >= 10 || !F<int>(this, 0x4C + slot * 4)) return nullptr;
        return F<void*>(this, 0x27C + slot * 4);
    }
};
// 0x1006C550: CSnapshot ctor: clears the fields and sets up the RW camera (CSnapshot::Init 0x1006B6D0).
struct CSnapshotCtor {
    CSnapshotCtor* Construct() {
        F<int>(this, 0) = 0;
        F<int>(this, 4) = 0;
        F<int>(this, 0xC) = 0;
        F<int>(this, 0x18) = 0;
        F<int>(this, 8) = 0;
        samp::Thiscall<bool>(0x1006B6D0, this);   // CSnapshot::Init
        return this;
    }
};


namespace core {
// 0x10060270: samp's __except filter (stdcall): prints "Warning(tag): Exception code at EIP" to the chat (for the "opcode" tag,
// also the current SCM opcode 0x1026B2AC). The first 10 exceptions are handled, after that it returns EXCEPTION_CONTINUE_SEARCH.
int __stdcall ExceptionFilter(unsigned code, EXCEPTION_POINTERS* ep, const char* tag) {
    if (CChat* chat = samp::pChat()) {
        uint32_t eip = ep->ContextRecord->Eip;
        if (!std::memcmp(tag, "opcode", 7))
            chat->AddInfoMessage(reinterpret_cast<const char*>(samp::VA(0x100E96D4)), G<int>(0x1026B2AC), code, eip);
        else
            chat->AddInfoMessage(reinterpret_cast<const char*>(samp::VA(0x100E96B0)), tag, code, eip);
    }
    int& count = G<int>(0x10125930);
    if (count >= 10) return 0;
    ++count;
    return 1;
}
}

void InjectUtilHooks() {
    RH_FN("core::ExceptionFilter",          0x10060270, &core::ExceptionFilter);
    RH_METHOD("CGame::FindPlayerPed",       0x10001010, &CGameUtil::FindPlayerPed);
    RH_METHOD("CGame::GetCamera",           0x10002D10, &CGameUtil::GetCamera);
    RH_FN("util::ScmEvent",                 0x10001A50, &util::ScmEvent);
    RH_FN("util::WordWrap",                 0x10016FB0, &util::WordWrap);
    RH_FN("util::StrUpper",                 0x10017250, &util::StrUpper);
    RH_FN("util::ReadObjectMaterials",      0x1001A980, &util::ReadObjectMaterials);
    RH_METHOD("CPlayerPed::GetAttachedObject", 0x10013330, &PedAttach::GetAttachedObject);
    RH_METHOD("CSnapshot::CSnapshot",       0x1006C550, &CSnapshotCtor::Construct);
}
