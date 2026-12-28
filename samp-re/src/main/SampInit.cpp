// samp.dll's main module: InitSamp (0x100C5020) creates all client subsystems on the first frame and CNetGame on the
// second; DllMain (0x100C5950). Objects use samp.dll's crt::New, same as in the original (samp deletes them).
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/CConfig.h"
#include "../gui/CChat.h"
#include "../gui/CDialog.h"
#include "../gui/CInput.h"
#include "../gui/CObjectSelection.h"
#include "../gui/CScoreboard.h"
#include "../dxut/DXUT.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "../net/CLocalPlayer.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline void* New(size_t n) { return samp::Cdecl<void*>(0x100C6B0A, n); }   // crt::New samp.dll
inline void* Device() { return G<void*>(0x1026E888); }
// new T(device) with the constructor given by address; the result goes to a samp global.
inline void NewWithDevice(uintptr_t slot, size_t size, uintptr_t ctor) {
    void* m = New(size);
    G<void*>(slot) = m ? samp::Thiscall<void*>(ctor, m, Device()) : nullptr;
}
inline void NewPlain(uintptr_t slot, size_t size, uintptr_t ctor) {
    void* m = New(size);
    G<void*>(slot) = m ? samp::Thiscall<void*>(ctor, m) : nullptr;
}
}

namespace game {
// 0x100C5020: first call: config, D3D device, fonts, chat, input, GUI (in game mode), helper objects, commands,
// RwRenderStateSet hook, settings from sa-mp.cfg. Next call (game mode): CNetGame.
void __cdecl InitSamp() {
    if (G<int>(0x1026E8F8)) {
        if (G<int>(0x1026E8FC) || !G<int>(0x1026DD34)) return;
        void* m = New(0x3E2);
        G<void*>(0x1026E8DC) = m ? samp::Thiscall<void*>(0x1000B5F0, m, &G<char>(0x1026DE3D),   // CNetGame(host, port, nick, pass)
                                                         std::atoi(&G<char>(0x1026DF3E)), &G<char>(0x1026E03F),
                                                         &G<char>(0x1026DD3C))
                                 : nullptr;
        G<int>(0x1026E8FC) = 1;
        return;
    }
    samp::Cdecl<void>(0x100C44F0);   // InitUserFilesDir
    char* userDir = &G<char>(0x1026E660);
    std::sprintf(&G<char>(0x1026E350), "%s\\sa-mp.cfg", userDir);
    std::sprintf(&G<char>(0x1026E558), "%s\\chatlog.txt", userDir);
    void* m = New(0x8309);
    samp::pConfig() = m ? samp::Thiscall<CConfig*>(0x10065C70, m, &G<char>(0x1026E350)) : nullptr;
    timeBeginPeriod(1);
    samp::Cdecl<void>(0x1009D640);   // SetFlag1014FAF4
    samp::Cdecl<void>(0x10061780);
    G<void*>(0x1026DD28) = *reinterpret_cast<void**>(0xC97C28);
    G<void*>(0x1026E888) = reinterpret_cast<void*>(static_cast<uintptr_t>(Game()->Unk_100A0C40()));   // IDirect3DDevice9
    void* stub = New(4);
    if (stub) *static_cast<uintptr_t*>(stub) = samp::VA(0x100ED8C8);   // vtable
    *reinterpret_cast<void**>(0xC97C28) = stub;
    (*reinterpret_cast<long(__stdcall***)(void*, int)>(Device()))[0x30 / 4](Device(), 0);   // ShowCursor(FALSE)
    NewWithDevice(0x1026E8E4, 0x28, 0x1006B380);   // CFonts
    m = New(0x63EA);
    G<void*>(0x1026E8C8) = m ? samp::Thiscall<void*>(0x10067C00, m, Device(), G<void*>(0x1026E8E4), &G<char>(0x1026E558))
                             : nullptr;   // CChat(device, fonts, chatlog)
    NewWithDevice(0x1026E8CC, 0x1AFC, 0x10068C60);   // CInput
    G<void*>(0x1014083C) = samp::Cdecl<void*>(0x100C71BA, 1, 0x186A1);   // crt::Calloc
    G<void*>(0x10140840) = samp::Cdecl<void*>(0x100C71BA, 1, 0x186A1);
    CConfig* cfg = samp::pConfig();
    if (cfg->GetIntValue("timestamp")) {
        CChat* chat = samp::pChat();
        chat->m_bTimestamps = 1;
        chat->m_bRedraw = 1;
    }
    if (samp::pConfig()->GetIntValue("pagesize"))
        samp::Thiscall<void>(0x10066B20, G<void*>(0x1026E8C8), samp::pConfig()->GetIntValue("pagesize"));   // CChat::SetPageSize
    if (samp::pConfig()->GetIntValue("nohudscalefix") == 1) G<uint8_t>(0x10117478) = 0;
    samp::Cdecl<void>(0x100C5C30);   // CreateDialogResourceManager
    if (G<int>(0x1026DD34)) {
        NewWithDevice(0x1026E8D0, 0x157, 0x10069EE0);   // CDeathWindow
        NewWithDevice(0x1026E8D8, 0x20, 0x10070800);    // CSampLogo
        NewWithDevice(0x1026E890, 0xC, 0x1006C580);
        NewWithDevice(0x1026E894, 0x44, 0x1006E2C0);    // CScoreboard
        NewWithDevice(0x1026E898, 0x29D, 0x1006ED30);   // CDialog
        NewWithDevice(0x1026E89C, 0x28, 0x10070F70);
        NewWithDevice(0x1026E8A0, 0x260, 0x1006A860);   // CDownloadWindow
        NewWithDevice(0x1026E8B4, 0x18, 0x100605C0);    // CNetStats
        NewWithDevice(0x1026E8B8, 0x18, 0x10070B30);    // CSrvNetStats
        NewWithDevice(0x1026E8BC, 4, 0x1006B3B0);
        NewPlain(0x1026E8C0, 0x44A20, 0x10066670);      // CChatBubble
    }
    NewWithDevice(0x1026E8A4, 8, 0x1006B440);           // CLabelRenderer
    NewWithDevice(0x1026E8A8, 0x117, 0x10071470);       // CObjectEdit
    NewPlain(0x1026E8AC, 6, 0x1006D290);                // CObjectSelection
    m = New(sizeof(CTextDrawSelection));
    if (m) {
        CTextDrawSelection* selection = static_cast<CTextDrawSelection*>(m);
        selection->m_bEnabled = 0;
        selection->m_nHoveredId = 0xFFFF;
        selection->m_hoverColor = 0xFFFFFFFF;
    }
    G<void*>(0x1026E8B0) = m;
    NewWithDevice(0x1026E8E8, 0x24, 0x1006D240);        // holds the license plate textures
    NewWithDevice(0x1026E8EC, 0xC, 0x10070190);
    NewPlain(0x1026E8F0, 0x1C, 0x1006C550);
    samp::Cdecl<void>(0x100C5EB0);
    samp::Cdecl<void>(0x100689A0);                      // RegisterCommands
    // RwRenderStateSet goes through hook 0x100C4600 (remembers the state and overrides the fog).
    RwGlobals* engine = *reinterpret_cast<RwGlobals**>(0xC97B24);
    G<uintptr_t>(0x1026E908) = engine->renderStateSet;
    engine->renderStateSet = samp::VA(0x100C4600);
    Game()->Unk_100A04D0();
    Game()->SetClockFrozen(0);
    if (G<int>(0x1026DD30)) {   // debug mode
        CCamera* cam = Game()->m_pCamera;
        cam->Unk_1009D120();
        cam->Unk_1009D030();
        Game()->Unk_100A1680(1);
        Game()->Unk_100A0D30(0);
        if (std::strlen(&G<char>(0x1026E140))) samp::Cdecl<void>(0x1009E2A0, &G<char>(0x1026E140));   // LoadDebugScript
    }
    int fps = samp::pConfig()->GetIntValue("fpslimit");
    if (!fps) {
        samp::pConfig()->SetIntValue("fpslimit", 0x30, 0);
        Game()->Unk_100A04A0(0x30);
    } else if (fps >= 20 && fps <= 90) {
        Game()->Unk_100A04A0(fps);
    }
    if (!samp::Thiscall<uint8_t>(0x100655C0, samp::pConfig(), "multicore")) samp::pConfig()->SetIntValue("multicore", 1, 0);
    if (!samp::pConfig()->GetIntValue("multicore")) SetProcessAffinityMask(GetCurrentProcess(), 1);
    m = New(1);
    if (m) *static_cast<uint8_t*>(m) = 0;
    G<void*>(0x1026E8D4) = m;   // CAudioStream
    samp::Thiscall<void>(0x10065D10, m);
    Game()->m_bHeadMove = samp::pConfig()->GetIntValue("disableheadmove") ? 0 : 1;
    G<int>(0x1026E8F8) = 1;
}

// 0x100C5950: DllMain. On load (game or debug mode): exception filter, render hook, the samp.saa archive from the
// current folder (a path next to the DLL is built but never used), fonts, file function hooks,
// CGame and thread 0x100C4300. On unload, the file hooks are removed.
// bin/samp.dll has three of these calls NOPed out (0x100C5A4F Open, 0x100C5A6C and 0x100C5AD0 file hooks). They were
// restored from the real samp.dll of a 0.3.7-R3-1 install; all other bytes are the same.
// In .asi mode the hook is installed after samp.dll has loaded, so only THREAD/PROCESS_DETACH gets here.
BOOL __stdcall DllMain(HINSTANCE inst, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_DETACH) {
        if (G<int>(0x1026DD30) || G<int>(0x1026DD34)) samp::Cdecl<void>(0x10062620);   // remove the file hooks
        return TRUE;
    }
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    G<HINSTANCE>(0x1026E880) = inst;
    samp::Cdecl<void>(0x100C4E40);   // ParseCommandLine
    if (!G<int>(0x1026DD30) && !G<int>(0x1026DD34)) return TRUE;
    SetUnhandledExceptionFilter(reinterpret_cast<LPTOP_LEVEL_EXCEPTION_FILTER>(samp::VA(0x10060230)));
    G<uintptr_t>(0x1026E884) = samp::VA(0x100C5880);   // MainLoopHook
    char path[0x104];
    GetModuleFileNameA(G<HINSTANCE>(0x1026E880), path, 0x104);
    size_t i = std::strlen(path);
    while (path[i] != '\\') --i;
    std::memcpy(path + i + 1, "samp.saa", 9);
    void* m = New(0x935);
    G<void*>(0x1026E88C) = m ? samp::Thiscall<void*>(0x10064BE0, m) : nullptr;   // CArchiveFS
    void* arc = G<void*>(0x1026E88C);
    if (!reinterpret_cast<uint8_t(__thiscall*)(void*, const char*)>((*reinterpret_cast<uintptr_t**>(arc))[1])(arc, "samp.saa")) __debugbreak();   // Open
    AddFontResourceA("gtaweap3.ttf");
    AddFontResourceA("sampaux3.ttf");
    samp::Cdecl<void>(0x10062530);   // hook the file functions
    samp::Cdecl<void>(0x10062200);
    m = New(0x142);
    G<void*>(0x1026E8F4) = m ? samp::Thiscall<void*>(0x1009F870, m) : nullptr;   // CGame
    samp::Cdecl<uintptr_t>(0x100C83CE, samp::VA(0x100C4300), 0, nullptr);       // _beginthread CRT samp.dll
    return TRUE;
}

// 0x100C4300: startup thread: checks the GTA version, waits for the menu to be ready (state 7) and starts the game without showing it.
void __cdecl StartupThread(void*) {
    if (Game()) samp::Thiscall<void>(0x100A0180, Game());
    while (*reinterpret_cast<volatile int*>(0xC8D4C0) != 7) Sleep(5);
    samp::Cdecl<void>(0x1009D640);   // SetFlag1014FAF4
    samp::Thiscall<void>(0x100A01D0, Game());
    ExitThread(0);
}

// Body of 0x100C4600: frame is [return address, state, value] of the RwRenderStateSet call. Remembers them. For
// rwRENDERSTATEFOGENABLE (0xE), turns our own fog on or off and clears the low byte of value
// (GTA's fog stays off). Returns the original RwRenderStateSet.
uintptr_t __cdecl RenderStateSetBody(uint32_t* frame) {
    G<uint32_t>(0x1026E90C) = frame[0];
    G<uint32_t>(0x1026E910) = frame[1];
    G<uint32_t>(0x1026E914) = frame[2];
    if (G<uint32_t>(0x1026E910) == 0xE) {
        if (G<uint32_t>(0x1026E914)) {
            samp::Cdecl<void>(0x100C45B0, 1);   // game::SetFogEnabled
            G<int>(0x1026E924) = 1;
        } else {
            samp::Cdecl<void>(0x100C45B0, 0);   // game::SetFogEnabled
            G<int>(0x1026E924) = 0;
        }
        *reinterpret_cast<uint8_t*>(&frame[2]) = 0;
    }
    return G<uintptr_t>(0x1026E908);
}
// 0x100C4600: hook for RwRenderStateSet (RW engine slot +0x20), jmps to the original.
__declspec(naked) void RenderStateSetHook() {
    __asm {
        mov eax, esp
        push eax
        call RenderStateSetBody
        add esp, 4
        jmp eax
    }
}

// 0x100C5B00: DLL entry point, a jmp to DllMain.
uintptr_t g_pDllMain;
__declspec(naked) void DllEntryThunk() {
    __asm jmp dword ptr [g_pDllMain]
}
} // namespace game

void InjectSampInitHooks() {
    game::g_pDllMain = samp::VA(0x100C5950);
    RH_FN("game::RenderStateSetHook", 0x100C4600, &game::RenderStateSetHook);
    RH_FN("game::DllEntryThunk", 0x100C5B00, &game::DllEntryThunk);
    RH_FN("game::InitSamp", 0x100C5020, &game::InitSamp);
    RH_FN("game::DllMain",  0x100C5950, &game::DllMain);
    RH_FN("game::StartupThread", 0x100C4300, &game::StartupThread);
}

// ---- 0x100C5EB0: DXUT GUI dialogs ----
namespace {
// A new CDXUTDialog (0x1EA bytes): ctor, resource manager, callback, rectangle, background.
dxut::CDXUTDialog* NewDxutDialog(uintptr_t slot, uintptr_t callback, int w, int h) {
    void* m = New(sizeof(dxut::CDXUTDialog));
    dxut::CDXUTDialog* d = m ? samp::Thiscall<dxut::CDXUTDialog*>(0x1008C450, m) : nullptr;
    G<dxut::CDXUTDialog*>(slot) = d;
    samp::Thiscall<void>(0x100901B0, d, G<void*>(0x1026E968));      // Init(resource manager)
    samp::Thiscall<void>(0x100842B0, G<void*>(slot), samp::VA(callback), nullptr);   // SetCallback
    d = G<dxut::CDXUTDialog*>(slot);
    d->m_x = 0;
    d->m_y = 0;
    d->m_width = w;
    d->m_height = h;
    return d;
}
inline void SetDialogBackground(uintptr_t slot, uint32_t c) {
    samp::Thiscall<void>(0x10084690, G<void*>(slot), c, c, c, c);   // SetBackgroundColors
}
inline void DeleteDxutDialog(uintptr_t slot) {
    if (void* d = G<void*>(slot)) {
        samp::Thiscall<void>(0x1008C520, d);    // ~CDXUTDialog
        samp::Cdecl<void>(0x100C6CC3, d);       // crt::Delete
        G<void*>(slot) = nullptr;
    }
}
}

namespace game {
// 0x100C5EB0: (re)creates the DXUT dialogs: scoreboard, input (full screen), class selection (buttons <<, >>, Spawn),
// server dialog, window 0x1026E89C and the download window; mouse cursor from mouse.png.
void __cdecl CreateGuiDialogs() {
    DeleteDxutDialog(0x1026E970);
    DeleteDxutDialog(0x1026E96C);
    if (void* cur = G<void*>(0x1026E984)) {
        (*reinterpret_cast<unsigned long(__stdcall***)(void*)>(cur))[2](cur);   // Release
        G<void*>(0x1026E984) = nullptr;
    }
    DeleteDxutDialog(0x1026E974);
    DeleteDxutDialog(0x1026E978);
    DeleteDxutDialog(0x1026E97C);
    DeleteDxutDialog(0x1026E980);

    dxut::CDXUTDialog* d = NewDxutDialog(0x1026E970, 0x100C5E00, 640, 480);   // scoreboard
    SetDialogBackground(0x1026E970, 0x960A0A0A);
    d = G<dxut::CDXUTDialog*>(0x1026E970);
    d->m_bMouseInput = true;
    d->m_bKeyboardInput = true;
    d->m_bVisible = false;
    if (void* sb = G<void*>(0x1026E894)) samp::Thiscall<void>(0x1006E340, sb, G<void*>(0x1026E970));   // CScoreboard::Create

    d = NewDxutDialog(0x1026E96C, 0x100C5DC0, *reinterpret_cast<int*>(0xC17044), *reinterpret_cast<int*>(0xC17048));   // input
    d->m_bMouseInput = true;
    d->m_bKeyboardInput = true;

    d = NewDxutDialog(0x1026E974, 0x100C5E30, 310, 40);   // class selection
    SetDialogBackground(0x1026E974, 0x960A0A0A);
    G<dxut::CDXUTDialog*>(0x1026E974)->m_bMouseInput = true;
    G<dxut::CDXUTDialog*>(0x1026E974)->m_bKeyboardInput = false;
    G<dxut::CDXUTDialog*>(0x1026E974)->m_bVisible = false;
    samp::Thiscall<long>(0x10090600, G<void*>(0x1026E974), 6, "<<", 10, 5, 90, 30, 0, 0, nullptr);      // dlg::AddButton
    samp::Thiscall<long>(0x10090600, G<void*>(0x1026E974), 5, ">>", 110, 5, 90, 30, 0, 0, nullptr);
    samp::Thiscall<long>(0x10090600, G<void*>(0x1026E974), 4, "Spawn", 210, 5, 90, 30, 0, 0, nullptr);
    if (void* chat = G<void*>(0x1026E8C8)) samp::Thiscall<void>(0x10067120, chat, G<void*>(0x1026E96C));    // CChat::CreateScrollBar
    if (void* input = G<void*>(0x1026E8CC)) samp::Thiscall<void>(0x100690D0, input, G<void*>(0x1026E96C)); // CInput::CreateEditBox

    d = NewDxutDialog(0x1026E978, 0x100C5D30, 600, 300);   // server dialog
    d->m_bMouseInput = true;
    G<dxut::CDXUTDialog*>(0x1026E978)->m_bKeyboardInput = true;
    SetDialogBackground(0x1026E978, 0xDC050505);
    G<dxut::CDXUTDialog*>(0x1026E978)->m_bVisible = false;
    if (void* dlg = G<void*>(0x1026E898)) samp::Thiscall<void>(0x1006F2D0, dlg, G<void*>(0x1026E978));     // CDialog::Create

    d = NewDxutDialog(0x1026E97C, 0x100C5E90, 500, 160);
    d->m_bMouseInput = true;
    G<dxut::CDXUTDialog*>(0x1026E97C)->m_bKeyboardInput = true;
    SetDialogBackground(0x1026E97C, 0xDC050505);
    G<dxut::CDXUTDialog*>(0x1026E97C)->m_bVisible = false;
    if (void* o = G<void*>(0x1026E89C)) samp::Thiscall<void>(0x10070FB0, o, G<void*>(0x1026E97C));

    d = NewDxutDialog(0x1026E980, 0x100C5EA0, 500, 160);   // model download window
    d->m_bMouseInput = true;
    G<dxut::CDXUTDialog*>(0x1026E980)->m_bKeyboardInput = false;
    SetDialogBackground(0x1026E980, 0xDC050505);
    G<dxut::CDXUTDialog*>(0x1026E980)->m_bVisible = false;
    if (void* dw = G<void*>(0x1026E8A0)) samp::Thiscall<void>(0x1006A350, dw, G<void*>(0x1026E980));       // CDownloadWindow::Create

    if (!G<void*>(0x1026E984)) {   // cursor: a 32×32 A8R8G8B8 surface in system memory, loaded from mouse.png
        void* dev = Device();
        (*reinterpret_cast<long(__stdcall***)(void*, unsigned, unsigned, int, int, void**, void*)>(dev))[0x90 / 4](
            dev, 32, 32, 0x15, 2, &G<void*>(0x1026E984), nullptr);   // CreateOffscreenPlainSurface
        samp::Stdcall<long>(0x100C6606, G<void*>(0x1026E984), nullptr, nullptr, "mouse.png", nullptr, 1, 0, nullptr);   // D3DXLoadSurfaceFromFileA
        if (void* cur = G<void*>(0x1026E984)) {
            dev = Device();
            (*reinterpret_cast<long(__stdcall***)(void*, unsigned, unsigned, void*)>(dev))[0x28 / 4](dev, 0, 0, cur);   // SetCursorProperties
        }
    }
}

// DXUT dialog callbacks (stdcall: event, control id, control, context).
// 0x101 is a button click, 0x601 is Enter in an edit box, 0x701 is a double click on a list row.

// 0x100C5D30: server dialog: 19 is Enter in the field (unless the chat input takes it), 20/21 are buttons
// 1/0, a double click on the list answers 1.
void __stdcall ServerDialogCallback(uint32_t event, int id, void*, void*) {
    switch (id) {
    case 0x13:
        if (event == 0x601) {
            if (samp::pDialog() && !samp::pInput()->Unk_100690A0()) samp::pDialog()->Close(1);
            return;
        }
        break;
    case 0x14:
        if (event == 0x101) {
            if (samp::pDialog()) samp::pDialog()->Close(1);
            return;
        }
        break;
    case 0x15:
        if (event == 0x101) {
            if (samp::pDialog()) samp::pDialog()->Close(0);
            return;
        }
        break;
    }
    if (event == 0x701 && samp::pDialog()) samp::pDialog()->Close(1);
}
// 0x100C5DC0: chat input: Enter in field 1.
void __stdcall InputCallback(uint32_t event, int id, void*, void*) {
    if (id == 1 && event == 0x601 && samp::pInput() && !samp::pInput()->Unk_100690A0())
        samp::pInput()->ProcessInput();
}
// 0x100C5E00: scoreboard: double click on a player.
void __stdcall ScoreboardCallback(uint32_t event, int, void*, void*) {
    if (G<void*>(0x1026E970) && event == 0x701 && samp::pScoreboard()) samp::pScoreboard()->ClickPlayer();
}
// 0x100C5E30: class selection: 4 is Spawn, 5 is >>, 6 is <<.
void __stdcall ClassSelectCallback(uint32_t event, int id, void*, void*) {
    CLocalPlayer* lp = samp::pNetGame()->m_pPools->m_pPlayer->m_pLocalPlayer;
    switch (id) {
    case 4:
        if (event == 0x101) lp->SendRequestSpawn();
        break;
    case 5:
        if (event == 0x101) lp->NextClass();
        break;
    case 6:
        if (event == 0x101) lp->PrevClass();
        break;
    }
}
// 0x100C5E90 / 0x100C5EA0: empty callbacks of window 0x1026E97C and the model download window.
void __stdcall EmptyDialogCallbackA(uint32_t, int, void*, void*) {}
void __stdcall EmptyDialogCallbackB(uint32_t, int, void*, void*) {}
} // namespace game

void InjectGuiDialogHooks() {
    RH_FN("game::ServerDialogCallback", 0x100C5D30, &game::ServerDialogCallback);
    RH_FN("game::InputCallback", 0x100C5DC0, &game::InputCallback);
    RH_FN("game::ScoreboardCallback", 0x100C5E00, &game::ScoreboardCallback);
    RH_FN("game::ClassSelectCallback", 0x100C5E30, &game::ClassSelectCallback);
    RH_FN("game::EmptyDialogCallbackA", 0x100C5E90, &game::EmptyDialogCallbackA);
    RH_FN("game::EmptyDialogCallbackB", 0x100C5EA0, &game::EmptyDialogCallbackB);
    RH_FN("game::CreateGuiDialogs", 0x100C5EB0, &game::CreateGuiDialogs);
}
