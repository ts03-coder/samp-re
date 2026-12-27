// samp.dll's main module (0x100C4CB0–0x100C5CC0): the watchdog, command line parsing, the main loop
// (GTA render hook), font sizes/weight from sa-mp.cfg, DXUT GUI resources.
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/CConfig.h"
#include "../core/Log.h"
#include "../net/CNetGame.h"
#include <cstring>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline void Exit0() { samp::Cdecl<void>(0x100C7FE4, 0); }   // crt::Exit samp.dll
inline int ScreenWidth() { return *reinterpret_cast<int*>(0xC17044); }
}

namespace watchdog {
// 0x100C4CB0: seconds since the last call (QueryPerformanceCounter, or timeGetTime if it isn't available).
double __cdecl Tick() {
    if (!G<int>(0x1026E964)) {
        G<int>(0x1026E964) = 1;
        LARGE_INTEGER f;
        G<BOOL>(0x1026E960) = QueryPerformanceFrequency(&f);
        if (G<BOOL>(0x1026E960)) G<int64_t>(0x1026E958) = f.QuadPart;
    }
    if (G<BOOL>(0x1026E960)) {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        int64_t last = (G<uint32_t>(0x1026E950) & 1) ? G<int64_t>(0x1026E948) : now.QuadPart;
        G<uint32_t>(0x1026E950) |= 1;
        G<int64_t>(0x1026E948) = now.QuadPart;
        return static_cast<double>(now.QuadPart - last) / static_cast<double>(G<int64_t>(0x1026E958));
    }
    double t = static_cast<double>(timeGetTime()) * 0.001;
    double prev = (G<uint32_t>(0x1026E950) & 2) ? G<double>(0x1026E940) : t;
    G<uint32_t>(0x1026E950) |= 2;
    G<double>(0x1026E940) = t;
    return t - prev;
}
// 0x100C4DC0: "response to tampering" (stdcall, 7 arguments): if a network game is running, breaks GTA on purpose
// (NOPs at 0x541DF5, CGame's patches again, ret at 0x6194A0) and counts how often it ran. Always returns 0x45, so
// the callers never reach the branches that exit the game.
int __stdcall Reapply(int tag, int, int, int, int, int, int) {
    samp::log::Write("watchdog::Reapply tag 0x%X (count %d)", tag, G<int>(0x1026E918));   // diagnostics
    if (G<void*>(0x1026E8DC) && Game()) {
        samp::Cdecl<BOOL>(0x100A9C30, 0x541DF5, 5);   // UnprotectMemory
        std::memset(reinterpret_cast<void*>(0x541DF5), 0x90, 5);
        Game()->Unk_1009FE70();
        Game()->Unk_1009FDA0();
        Game()->Unk_1009FDC0();
        samp::Cdecl<BOOL>(0x100A9C30, 0x6194A0, 1);
        *reinterpret_cast<uint8_t*>(0x6194A0) = 0xC3;
        ++G<int>(0x1026E918);
    }
    return 0x45;
}
// 0x100C4F40: loop counter. Checks the pool integrity counter 0x1014FAE8 (it must keep growing) and the number of
// tamper responses (no more than 5). Returns the new counter value.
int __cdecl Counter(int check) {
    if (G<int>(0x10117480) == 0x45) {
        G<uint32_t>(0x1026E934) = G<uint32_t>(0x1014FAE8);
        G<uint32_t>(0x1026E930) = G<uint32_t>(0x1014FAE8);
        G<int>(0x10117480) = 0x46;
        return ++G<int>(0x1026E938);
    }
    if (static_cast<uint8_t>(check)) {
        if (G<uint32_t>(0x1014FAE8) <= G<uint32_t>(0x1026E934) && Reapply(0x3B, 1, 6, 0xC, 0x11, 2, 0x32) != 0x45) Exit0();
        if (G<uint32_t>(0x1026E930) >= G<uint32_t>(0x1014FAE8) && Reapply(0x3C, 1, 6, 0xC, 0x11, 2, 0x32) != 0x45) Exit0();
        G<uint32_t>(0x1026E930) = G<uint32_t>(0x1014FAE8);
    }
    if (G<uint32_t>(0x1026E918) > 5 && Reapply(0x41, 1, 6, 0xC, 0x11, 2, 0x32) != 0x45) Exit0();
    return ++G<int>(0x1026E938);
}
} // namespace watchdog

namespace game {
// 0x100C4E40: command line from samp.exe: -c (play) / -d (debug), -h host, -p port, -n nick,
// -z password, -l a quoted string. Buffers 0x1026DD30…0x1026E240 are zeroed.
void __cdecl ParseCommandLine() {
    const char* s = GetCommandLineA();
    std::memset(&G<uint8_t>(0x1026DD30), 0, 0x511);
    if (!*s) return;
    for (; *s; ++s) {
        if (*s != '-' && *s != '/') continue;
        char opt = *++s;
        switch (opt) {
        case 'c':
            G<int>(0x1026DD34) = 1;   // same as in the original: -c sets 0x1026DD34, -d sets 0x1026DD30
            G<int>(0x1026DD30) = 0;
            break;
        case 'd':
            G<int>(0x1026DD30) = 1;
            G<int>(0x1026DD34) = 0;
            break;
        case 'h': ++s; samp::Cdecl<void>(0x100C4740, s, &G<char>(0x1026DE3D)); break;   // host
        case 'l': ++s; samp::Cdecl<void>(0x100C4790, s, &G<char>(0x1026E140)); break;   // in quotes
        case 'n': ++s; samp::Cdecl<void>(0x100C4740, s, &G<char>(0x1026E03F)); break;   // nick
        case 'p': ++s; samp::Cdecl<void>(0x100C4740, s, &G<char>(0x1026DF3E)); break;   // port
        case 'z': ++s; samp::Cdecl<void>(0x100C4740, s, &G<char>(0x1026DD3C)); break;   // password
        default: break;
        }
        if (!*s) break;
    }
}
} // namespace game

namespace game {
// ---- main loop ----
// 0x100C5800: one SA-MP frame: init (InitSamp), fog, CNetGame::Process, audio stream, GTA sound.
void __cdecl MainLoop() {
    samp::Cdecl<void>(0x100C5020);   // InitSamp
    int fog = G<int>(0x1026E928) ? 0 : 1;
    if (void* dev = G<void*>(0x1026E888)) {
        (*reinterpret_cast<long(__stdcall***)(void*, int, int)>(dev))[0xE4 / 4](dev, 0x1C, fog);   // D3DRS_FOGENABLE
        dev = G<void*>(0x1026E888);
        (*reinterpret_cast<long(__stdcall***)(void*, int, int)>(dev))[0xE4 / 4](dev, 0x23, 0);     // FOGTABLEMODE
        dev = G<void*>(0x1026E888);
        (*reinterpret_cast<long(__stdcall***)(void*, int, int)>(dev))[0xE4 / 4](dev, 0x8C, 3);     // FOGVERTEXMODE
    }
    if (CNetGame* ng = samp::pNetGame()) ng->Process();
    if (void* as = G<void*>(0x1026E8D4)) samp::Thiscall<void>(0x10066310, as);   // CAudioStream
    if (Game()) Game()->m_pAudio->Unk_100A1AA0();
}
// The part of the hook after MainLoop: GTA's original 0x53E230, textdraws, exit on /quit.
static void __cdecl MainLoopHookBody() {
    int& skip = G<int>(0x1026E920);
    if (!skip) samp::Cdecl<void>(0x53E230);
    if (skip) skip = 0;
    CGame* game = Game();
    if (game && !game->Unk_100A0210()) {
        CNetGame* ng = samp::pNetGame();
        if (ng) {
            void* td = F<void*>(ng->m_pPools, 0x20);
            if (td) samp::Thiscall<void>(0x1001E0E0, td);   // CTextDrawPool::Draw
        }
    }
    if (G<int>(0x1026E878)) {
        if (GetTickCount() - G<uint32_t>(0x1026E87C) <= 1000) return;
        if (CNetGame* ng = samp::pNetGame()) {
            ng->Destruct();
            samp::Cdecl<void>(0x100C6CC3, ng);   // crt::Delete
            samp::pNetGame() = nullptr;
        }
        samp::log::Write("MainLoopHook: /quit -> ExitProcess");
        ExitProcess(0);
    }
    if (Game()) Game()->Unk_1009FEC0();
    if (G<uint32_t>(0x1026E918) > 10) G<int>(0x1026E91C) = 1;
}
// 0x100C5880: GTA render hook. All of the caller's registers are preserved.
__declspec(naked) void MainLoopHook() {
    __asm {
        push ebx
        push esi
        push edi
        pushad
        call MainLoop
        popad
        pushad
        call MainLoopHookBody
        popad
        pop edi
        pop esi
        pop ebx
        ret
    }
}

// ---- fonts (sa-mp.cfg: fontsize, fontweight, fontface) ----
// 0x100C5B20: titles: 14/16/18/20 by screen width (<1024, <1400, <1600, wider) + 2·fontsize.
int __cdecl GetCaptionFontSize() {
    int w = ScreenWidth(), base;
    if (w < 1024) base = 14;
    else if (w < 1400) base = 16;
    else base = w >= 1600 ? 20 : 18;
    return base + samp::pConfig()->GetIntValue("fontsize") * 2;
}
// 0x100C5B70: main font: 12 (narrow screen) or 14, + 2·fontsize, but not below the base size.
int __cdecl GetFontSize() {
    int base = ScreenWidth() >= 1024 ? 14 : 12;
    int v = base + samp::pConfig()->GetIntValue("fontsize") * 2;
    return v < base ? base : v;
}
// 0x100C5BB0
int __cdecl GetLargeFontSize() { return samp::pConfig()->GetIntValue("fontsize") * 2 + 20; }
// 0x100C5BD0: fontweight: 1 is FW_NORMAL (400), anything else is FW_BOLD (700).
int __cdecl GetFontWeight() {
    int v = samp::pConfig()->GetIntValue("fontweight");
    if (!v) return 700;
    return v == 1 ? 400 : 700;
}
// 0x100C5C00: fontface or "Arial".
const char* __cdecl GetFontFace() {
    CConfig* cfg = samp::pConfig();
    if (cfg && samp::Thiscall<const char*>(0x100656D0, cfg, "fontface"))
        return samp::Thiscall<const char*>(0x100656D0, samp::pConfig(), "fontface");
    return reinterpret_cast<const char*>(samp::VA(0x10117494));
}

// ---- DXUT GUI ----
// 0x100C5C30: DXUT dialog resource manager (0x24 bytes): creates it and attaches it to the D3D device.
void __cdecl CreateDialogResourceManager() {
    void* mem = samp::Cdecl<void*>(0x100C6B0A, 0x24);   // crt::New
    void* mgr = mem ? samp::Thiscall<void*>(0x1008C5F0, mem) : nullptr;
    G<void*>(0x1026E968) = mgr;
    samp::Thiscall<void>(0x1008C6D0, mgr, G<void*>(0x1026E888));
    samp::Thiscall<void>(0x10086870, G<void*>(0x1026E968));
}
// 0x100C5CC0: lays out the DXUT dialogs (after a font or resolution change) and the download window again.
void __cdecl RecalcDialogs() {
    for (uintptr_t a : {0x1026E970u, 0x1026E96Cu, 0x1026E974u, 0x1026E978u, 0x1026E97Cu, 0x1026E980u})
        if (void* d = G<void*>(a)) samp::Thiscall<void>(0x1008D030, d);
    if (void* dw = G<void*>(0x1026E8A0)) samp::Thiscall<void>(0x10069FF0, dw);   // CDownloadWindow::Recalc
}
} // namespace game

void InjectSampMainHooks() {
    RH_FN("watchdog::Tick",                  0x100C4CB0, &watchdog::Tick);
    RH_FN("watchdog::Reapply",               0x100C4DC0, &watchdog::Reapply);
    RH_FN("game::ParseCommandLine",          0x100C4E40, &game::ParseCommandLine);
    RH_FN("watchdog::Counter",               0x100C4F40, &watchdog::Counter);
    RH_FN("game::MainLoop",                  0x100C5800, &game::MainLoop);
    RH_FN("game::MainLoopHook",              0x100C5880, &game::MainLoopHook);
    RH_FN("game::GetCaptionFontSize",        0x100C5B20, &game::GetCaptionFontSize);
    RH_FN("game::GetFontSize",               0x100C5B70, &game::GetFontSize);
    RH_FN("game::GetLargeFontSize",          0x100C5BB0, &game::GetLargeFontSize);
    RH_FN("game::GetFontWeight",             0x100C5BD0, &game::GetFontWeight);
    RH_FN("game::GetFontFace",               0x100C5C00, &game::GetFontFace);
    RH_FN("game::CreateDialogResourceManager", 0x100C5C30, &game::CreateDialogResourceManager);
    RH_FN("game::RecalcDialogs",             0x100C5CC0, &game::RecalcDialogs);
}
