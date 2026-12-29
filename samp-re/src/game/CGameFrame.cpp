// CGame (last block): preloading, frame limiter, checkpoints, hooks in GTA code
// (naked stubs with pushad/popad around the GTA call) and functions guarded by SEH.
#include "../core/SehFilter.h"
#include "CGame.h"
#include "../gui/CChat.h"
#include "../Globals.h"
#include "../gui/CChat.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "../net/CDownloader.h"
#include "../raknet/RakClient.h"
#include <cstring>

namespace {
using game::orig::ScriptCommand;
using game::orig::UnprotectMemory;
inline double D(float f) { return static_cast<double>(f); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }

constexpr uintptr_t kRequestModel = 0x100EC514;     // 0x0247
constexpr uintptr_t kLoadRequested = 0x100EC528;    // 0x038B
constexpr uintptr_t kHasModelLoaded = 0x100EC550;   // 0x0248
constexpr uintptr_t kMarkNotNeeded = 0x100EC654;    // 0x0249
constexpr uintptr_t kRequestAnim = 0x100EC690;      // 0x04ED
constexpr uintptr_t kHasAnimLoaded = 0x100EC6A4;    // 0x04EE
constexpr uintptr_t kDisableMarker = 0x100EC564;    // 0x0164
constexpr uintptr_t kSetMarkerColor = 0x100EC578;   // 0x0165
constexpr uintptr_t kSetMarkerSize = 0x100EC5A0;    // 0x0168
constexpr uintptr_t kCreateMarker = 0x100EC58C;     // 0x04CE
constexpr uintptr_t kDeleteCheckpoint = 0x100EC62C; // 0x06D6
constexpr uintptr_t kDrawCheckpoint = 0x100EC5DC;   // 0x00FE "iffffffi"

inline int ExceptionFilter(unsigned long code, EXCEPTION_POINTERS* ep, const char* where) {
    return samp::SehFilter(code, ep, where);
}
int CreateCheckpointMarker(const VECTOR& p) {
    int h = 0;
    ScriptCommand(kCreateMarker, D(p.X), D(p.Y), D(p.Z), 0, &h);
    ScriptCommand(kSetMarkerColor, h, 1005);
    ScriptCommand(kSetMarkerSize, h, 3);
    return h;
}
}

// 0x100A0EE0: unloads the vehicles, sorts the models by usage and loads the top 80.
void CGame::PreloadVehicleModelsImpl(uint8_t* usage) {
    std::memset(m_bVehicleModelLoaded, 0, sizeof(m_bVehicleModelLoaded));
    for (int model = 400; model < 612; ++model) {
        if (model < 0) {
            CDownloader* dl = samp::Var<CDownloader*>(samp::addr::pDownloader);
            if (dl && dl->IsCustomModel(model) && !game::orig::IsObjectModelUsed(model))
                samp::Var<CDownloader*>(samp::addr::pDownloader)->Unk_1000CE90(model);
        } else if (model < 20000 && ScriptCommand(kHasModelLoaded, model)) {
            ScriptCommand(kMarkNotNeeded, model);
        }
    }
    int ids[212];
    for (int i = 0; i < 212; ++i) ids[i] = 400 + i;
    for (int n = 211; n > 0; --n) {
        for (int j = 0; j < n; ++j) {
            if (usage[j + 1] > usage[j]) {
                uint8_t u = usage[j]; usage[j] = usage[j + 1]; usage[j + 1] = u;
                int t = ids[j]; ids[j] = ids[j + 1]; ids[j + 1] = t;
            }
        }
    }
    for (int i = 0; i < 80; ++i) {
        if (!usage[i]) continue;
        int model = ids[i];
        ScriptCommand(kRequestModel, model);
        ScriptCommand(kLoadRequested);
        m_bVehicleModelLoaded[model - 400] = 1;
    }
}

// 0x100A1060: takes out the code at 0x4E7529 (39 bytes), makes a temporary vehicle with the given model and color, calls GTA's 0x4E71E0.
void CGame::Unk_100A1060Impl(int crime, VECTOR* pos, int inVehicle, int model, int color) {
    std::memset(reinterpret_cast<void*>(samp::VA(0x10150A50)), 0, 0x1E8 * 4);
    UnprotectMemory(0x4E7529, 0x27);
    std::memset(reinterpret_cast<void*>(0x4E7529), 0x90, 0x27);
    CPedGta* ped = game::orig::FindPlayerPedGta();
    CVehicle* veh = nullptr;
    if (inVehicle && model >= 400 && model < 612) {
        if (void* mem = samp::crt::New(0xB8)) veh = static_cast<CVehicle*>(mem)->Construct(model, 0, 0, 0, 0, 0, 0);
        veh->SetColor(color, -1);
        auto vt = *reinterpret_cast<void***>(veh);
        reinterpret_cast<void(__thiscall*)(void*)>(vt[2])(veh);
        G<void*>(0x10150FDC) = veh->m_pVehicle;
        G<uint32_t>(0x10150EBC) |= 0x100;
    }
    if (ped) {
        samp::Thiscall<void>(0x4E71E0, &ped->playerData->wanted->policeScannerAudio, 0xA4, crime, pos);
    }
    if (veh) {
        auto vt = *reinterpret_cast<void***>(veh);
        reinterpret_cast<void*(__thiscall*)(void*, int)>(vt[0])(veh, 1);
    }
}

// 0x100A1170: animation blocks and models the client needs.
void CGame::Unk_100A1170() {
    static const char* const anims[] = {"PARACHUTE", "BAR", "GANGS", "PAULNMAC", "VENDING", "FIGHT_B", "FIGHT_C", "FIGHT_D", "FIGHT_E"};
    for (const char* a : anims)
        if (!ScriptCommand(kHasAnimLoaded, a)) ScriptCommand(kRequestAnim, a);
    static const int models[] = {3131, 1485, 1486, 1543, 1546, 343, 342, 344, 330};
    for (int m : models)
        if (!ScriptCommand(kHasModelLoaded, m)) ScriptCommand(kRequestModel, m);
}

// 0x100A14E0: time step from the average frame rate (every 250 ms) and the frame delay.
void CGame::ProcessFrameLimiter() {
    auto& frames = G<int>(0x101503E0);
    auto& lastAvg = G<uint32_t>(0x101503E4);
    auto& lastFrame = G<uint32_t>(0x101503E8);
    uint32_t now = raknet::orig::GetTime();
    if (!lastAvg) {
        G<float>(0x00B7CB5C) = 1.0f;
        G<float>(0x00B7CB58) = 1.0f;
        G<float>(0x10116700) = 3.0f;
        uint32_t t = raknet::orig::GetTime();
        lastAvg = t;
        lastFrame = t;
        return;
    }
    game::orig::CycleUnkCounter();
    ++frames;
    if (static_cast<int>(now - lastAvg) > 250) {
        int v = frames * 4 - 4;
        double step = v > 16 ? 50.0f / static_cast<double>(v) : 3.0f;
        G<float>(0x101503EC) = static_cast<float>(step);
        G<float>(0x00B7CB5C) = static_cast<float>(step);
        G<float>(0x00B7CB58) = static_cast<float>(step);
        G<float>(0x10116700) = static_cast<float>(step * 3.0f);
        lastAvg = raknet::orig::GetTime();
        frames = 0;
    }
    bool limit = G<uint8_t>(0x00BA6794) != 0;
    int elapsed = static_cast<int>(now - lastFrame);
    if (FindPlayerPed() && FindPlayerPed()->Unk_100AC440()) {
        uint32_t fps = static_cast<uint32_t>(m_nFpsLimit);
        if (limit && fps <= 45) {
            LimitFps(elapsed, static_cast<int>(fps));
        } else if (elapsed && elapsed < 22) {
            Sleep(21 - elapsed);
        }
    } else if (limit) {
        int fps = m_nFpsLimit;
        if (elapsed && fps) {
            int frame = 1000 / fps;
            if (elapsed < frame) Sleep(frame - elapsed - 1);
        }
    } else if (elapsed && elapsed < 11) {
        Sleep(10 - elapsed);
    }
    lastFrame = raknet::orig::GetTime();
}

// 0x100A17F0: radar markers of the regular and race checkpoints.
void CGame::Unk_100A17F0() {
    int& marker = m_nCheckpointMarker;
    if (m_bCheckpointEnabled) {
        if (CPlayerPed* ped = FindPlayerPed()) {
            const VECTOR& p = m_checkpointPos;
            const VECTOR& s = m_checkpointSize;
            ScriptCommand(kDrawCheckpoint, ped->GtaHandle(), D(p.X), D(p.Y), D(p.Z), D(s.X), D(s.Y), D(s.Z), 1);
            if (!marker) marker = CreateCheckpointMarker(m_checkpointPos);
        }
    } else if (marker) {
        ScriptCommand(kDisableMarker, marker);
        marker = 0;
    }
    int& raceMarker = m_nRaceCheckpointMarker;
    if (m_bRaceCheckpointEnabled) {
        if (FindPlayerPed() && !raceMarker) raceMarker = CreateCheckpointMarker(m_raceCheckpointPos);
    } else if (raceMarker) {
        ScriptCommand(kDisableMarker, raceMarker);
        int& cp = m_nRaceCheckpoint;
        if (cp) {
            ScriptCommand(kDeleteCheckpoint, cp);
            cp = 0;
        }
        m_bRaceCheckpointEnabled = 0;
        raceMarker = 0;
    }
}

// ---- aspect ratio correction (widescreen) ----
namespace {
// Functions of this file that are called through their original addresses.
namespace orig {
// ---- Main loop ----
inline void AspectFixBegin() { samp::Cdecl<void>(0x100A1CD0); }
}

inline float* FovA() { return G<float*>(0x10113A70); }   // 0x866B74
inline float* FovB() { return G<float*>(0x10113A74); }   // 0x866B78

// 0x100A1CD0
void __cdecl AspectFixBegin() {
    if (!G<uint8_t>(0x10117478)) return;
    G<uint32_t>(0x101513BC) = G<uint32_t>(0x859520);
    G<uint32_t>(0x101513C0) = G<uint32_t>(0x859524);
    G<float>(0x101513C4) = static_cast<float>(G<int>(0xC17044));
    G<float>(0x101513C8) = static_cast<float>(G<int>(0xC17048));
    if (G<int>(0xC17044) <= 0 || G<int>(0xC17048) <= 0) return;
    double ratio = static_cast<double>(G<float>(0x101513C4)) / G<float>(0x101513C8);
    if (ratio < 1.6f) {
        *FovA() = 76.0f;
        *FovB() = 94.0f;
        return;
    }
    *FovA() = 82.0f;
    *FovB() = 96.0f;
    G<uint32_t>(0x859524) = 0x3B1E98DD;
    G<float>(0x859520) = static_cast<float>(0.00222f / ratio);
    G<uint8_t>(0x101513CC) = 1;
}

// 0x100A1D90
void __cdecl AspectFixEnd() {
    if (G<uint8_t>(0x101513CC) != 1) return;
    G<uint32_t>(0x859520) = G<uint32_t>(0x101513BC);
    G<uint32_t>(0x859524) = G<uint32_t>(0x101513C0);
    *FovA() = 76.0f;
    *FovB() = 94.0f;
    G<uint8_t>(0x101513CC) = 0;
}

void __cdecl CameraAspectBefore() {
    G<uint8_t>(0x101513CD) = 0;
    CGame* game = samp::pGame();
    if (!game || !game->FindPlayerPed()) return;
    uint8_t num = game->FindPlayerPed()->m_bytePlayerNumber;
    uint8_t mode = num ? game::orig::GetPlayerCameraMode(num) : game::orig::GetLocalCameraMode();
    if (mode == 0x35) {
        orig::AspectFixBegin();
        G<uint8_t>(0x101513CD) = 1;
    }
}
void __cdecl CameraAspectAfter() {
    if (!G<uint8_t>(0x101513CD)) return;
    AspectFixEnd();
    G<uint8_t>(0x101513CD) = 0;
}
void __cdecl UpdatePlayerPoolAfterGta() {
    if (CNetGame* ng = samp::pNetGame())
        if (CPlayerPool* pp = ng->m_pPools->m_pPlayer) pp->Unk_100135F0();
}
void __cdecl UpdateAttachedCamera() {
    if (CGame* game = samp::pGame()) game->GetCamera()->UpdateAttached();
}
void __cdecl SleepOne() { Sleep(1); }

// 0x100A1CB0: Sleep(1) before GTA's 0x561A80.
__declspec(naked) void HookSleepBefore561A80() {
    __asm {
        call SleepOne
        mov edx, 0x561A80
        jmp edx
    }
}
// 0x100A1DD0: the radar (0x58A330) with the aspect ratio corrected.
__declspec(naked) void HookAspect58A330() {
    __asm {
        pushad
        call AspectFixBegin
        popad
        mov edx, 0x58A330
        call edx
        pushad
        call AspectFixEnd
        popad
        ret
    }
}
// 0x100A1E20: 0x58E020 with the correction when the camera is in mode 0x35 (sniper scope/photo camera).
__declspec(naked) void HookAspect58E020() {
    __asm {
        pushad
        call CameraAspectBefore
        popad
        mov edx, 0x58E020
        call edx
        pushad
        call CameraAspectAfter
        popad
        ret
    }
}
// 0x100A1ED0: processes the player pool after 0x563430.
__declspec(naked) void HookAfter563430() {
    __asm {
        mov edx, 0x563430
        call edx
        pushad
        call UpdatePlayerPoolAfterGta
        popad
        ret
    }
}
// 0x100A1F00: updates the attached camera before 0x52B730.
__declspec(naked) void HookBefore52B730() {
    __asm {
        pushad
        call UpdateAttachedCamera
        popad
        mov eax, 0x52B730
        jmp eax
    }
}

// 0x100A1F30: processes the pools and the chat within a GTA frame, each step under SEH.
void __cdecl ProcessFrameGuarded() {
    if (CGame* game = samp::pGame()) game->ProcessFrameLimiter();
    CNetGame* ng = samp::pNetGame();
    if (ng && ng->m_pPools->m_pObject) {
        CObjectPool* op = ng->m_pPools->m_pObject;
        __try { op->Process(); }
        __except (ExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s003")) {}
    }
    if (auto* extra = G<CObjectPool*>(0x1014FCFC)) {
        __try { extra->Process(); }
        __except (ExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s003d")) {}
    }
    if (samp::pNetGame() && samp::pNetGame()->m_pPools->m_pVehicle) samp::pNetGame()->m_pPools->m_pVehicle->ProcessLicensePlates();
    if (samp::pNetGame() && samp::pNetGame()->m_pPools->m_pObject) samp::pNetGame()->m_pPools->m_pObject->Unk_100127C0();
    if (CChat* chat = samp::Var<CChat*>(samp::addr::pChat)) chat->RenderToSurface();
    __try { samp::Cdecl<void>(0x53BEE0); }
    __except (ExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s007")) {}
    if (samp::pNetGame() && samp::pNetGame()->m_pPools->m_pTextDraw) samp::pNetGame()->m_pPools->m_pTextDraw->Unk_1001E120();
}

// 0x100A2090: processes a GTA ped under SEH. If it crashes, the remote player who owns that ped is reset.
void __cdecl ProcessPedGuarded() {
    __try {
        samp::Thiscall<void>(0x60EA90, G<void*>(0x10151368));
    }
    __except (ExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "playerped")) {
        if (!*G<uint8_t*>(0x10113960) || !samp::pNetGame()) return;
        CPlayerPool* pp = samp::pNetGame()->m_pPools->m_pPlayer;
        G<CPlayerPool*>(0x10151230) = pp;
        if (!pp) return;
        uint16_t id = pp->FindRemotePlayerIDFromGtaPtr(G<void*>(0x10151368));
        G<uint16_t>(0x10113970) = id;
        if (id == 0xFFFF) return;
        CRemotePlayer* rp = G<CPlayerPool*>(0x10151230)->GetAt(id);
        G<CRemotePlayer*>(0x101506DC) = rp;
        if (rp) {
            rp->ResetAfterException();
            id = G<uint16_t>(0x10113970);
        }
        if (CChat* chat = samp::pChat())
            chat->AddInfoMessage("Removed player %u due to error.", static_cast<uint32_t>(id));
    }
}
}

void InjectGameFrameHooks() {
    RH_METHOD("CGame::PreloadVehicleModels",  0x100A0EE0, &CGame::PreloadVehicleModelsImpl);
    RH_METHOD("CGame::Unk_100A1060",          0x100A1060, &CGame::Unk_100A1060Impl);
    RH_METHOD("CGame::Unk_100A1170",          0x100A1170, &CGame::Unk_100A1170);
    RH_METHOD("CGame::ProcessFrameLimiter",   0x100A14E0, &CGame::ProcessFrameLimiter);
    RH_METHOD("CGame::Unk_100A17F0",          0x100A17F0, &CGame::Unk_100A17F0);
    RH_FN("game::HookSleepBefore561A80",      0x100A1CB0, &HookSleepBefore561A80);
    RH_FN("game::AspectFixBegin",             0x100A1CD0, &AspectFixBegin);
    RH_FN("game::AspectFixEnd",               0x100A1D90, &AspectFixEnd);
    RH_FN("game::HookAspect58A330",           0x100A1DD0, &HookAspect58A330);
    RH_FN("game::HookAspect58E020",           0x100A1E20, &HookAspect58E020);
    RH_FN("game::HookAfter563430",            0x100A1ED0, &HookAfter563430);
    RH_FN("game::HookBefore52B730",           0x100A1F00, &HookBefore52B730);
    RH_FN("game::ProcessFrameGuarded",        0x100A1F30, &ProcessFrameGuarded);
    RH_FN("game::ProcessPedGuarded",          0x100A2090, &ProcessPedGuarded);
}
