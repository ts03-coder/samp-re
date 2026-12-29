// samp.dll's main module: InitSamp (0x100C5020) creates all client subsystems on the first frame and CNetGame on the
// second; DllMain (0x100C5950). Objects use samp.dll's crt::New, same as in the original (samp deletes them).
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/CConfig.h"
#include "../core/D3DX.h"
#include "../gui/CChat.h"
#include "../gui/CDialog.h"
#include "../gui/CInput.h"
#include "../gui/CObjectSelection.h"
#include "../gui/CScoreboard.h"
#include "../gui/CDownloadWindow.h"
#include "../gui/CObjectEditPanel.h"
#include "../gui/Functions.h"
#include "../dxut/DXUT.h"
#include "../game/GameObjects.h"
#include "../gui/CChatBubble.h"
#include "../gui/CDeathWindow.h"
#include "../gui/CFonts.h"
#include "../gui/CKeyHelp.h"
#include "../gui/CLicensePlate.h"
#include "../gui/CMaterialTextGenerator.h"
#include "../gui/CNetStats.h"
#include "../gui/CObjectEdit.h"
#include "../gui/CPlayerTags.h"
#include "../gui/CSampLogo.h"
#include "../gui/CSnapshot.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "../net/CLocalPlayer.h"
#include "../archive/FileHooks.h"
#include "../audio/CAudioStream.h"
#include "Functions.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline void* Device() { return G<void*>(0x1026E888); }
// new T(device); the result goes to a samp global.
template <typename T> inline void NewWithDevice(uintptr_t slot, size_t size) {
    void* m = samp::crt::New(size);
    G<T*>(slot) = m ? static_cast<T*>(m)->Construct(Device()) : nullptr;
}
template <typename T> inline void NewPlain(uintptr_t slot, size_t size) {
    void* m = samp::crt::New(size);
    G<T*>(slot) = m ? static_cast<T*>(m)->Construct() : nullptr;
}
}

namespace game {
// Functions of this file that are called through their original addresses.
namespace orig {
inline void CreateGuiDialogs() { samp::Cdecl<void>(0x100C5EB0); }
}

// 0x100C5020: first call: config, D3D device, fonts, chat, input, GUI (in game mode), helper objects, commands,
// RwRenderStateSet hook, settings from sa-mp.cfg. Next call (game mode): CNetGame.
void __cdecl InitSamp() {
    if (G<int>(0x1026E8F8)) {
        if (G<int>(0x1026E8FC) || !G<int>(0x1026DD34)) return;
        void* m = samp::crt::New(0x3E2);
        G<void*>(0x1026E8DC) = m ? static_cast<CNetGame*>(m)->Construct(&G<char>(0x1026DE3D),
                                                         std::atoi(&G<char>(0x1026DF3E)), &G<char>(0x1026E03F), &G<char>(0x1026DD3C))
                                 : nullptr;
        G<int>(0x1026E8FC) = 1;
        return;
    }
    orig::InitUserFilesDir();
    char* userDir = &G<char>(0x1026E660);
    std::sprintf(&G<char>(0x1026E350), "%s\\sa-mp.cfg", userDir);
    std::sprintf(&G<char>(0x1026E558), "%s\\chatlog.txt", userDir);
    void* m = samp::crt::New(0x8309);
    samp::pConfig() = m ? static_cast<CConfig*>(m)->Construct(&G<char>(0x1026E350)) : nullptr;
    timeBeginPeriod(1);
    orig::SetFlag1014FAF4();
    wnd::orig::SetupGameWindow();
    G<void*>(0x1026DD28) = *reinterpret_cast<void**>(0xC97C28);
    G<void*>(0x1026E888) = reinterpret_cast<void*>(static_cast<uintptr_t>(Game()->Unk_100A0C40()));   // IDirect3DDevice9
    void* stub = samp::crt::New(4);
    if (stub) *static_cast<uintptr_t*>(stub) = samp::VA(0x100ED8C8);   // vtable
    *reinterpret_cast<void**>(0xC97C28) = stub;
    (*reinterpret_cast<long(__stdcall***)(void*, int)>(Device()))[0x30 / 4](Device(), 0);   // ShowCursor(FALSE)
    NewWithDevice<CFonts>(0x1026E8E4, 0x28);
    m = samp::crt::New(0x63EA);
    G<void*>(0x1026E8C8) = m ? static_cast<CChat*>(m)->Construct(Device(), G<CFonts*>(0x1026E8E4), &G<char>(0x1026E558))
                             : nullptr;   // CChat(device, fonts, chatlog)
    NewWithDevice<CInput>(0x1026E8CC, 0x1AFC);
    G<void*>(0x1014083C) = samp::crt::Calloc(1, 0x186A1);
    G<void*>(0x10140840) = samp::crt::Calloc(1, 0x186A1);
    CConfig* cfg = samp::pConfig();
    if (cfg->GetIntValue("timestamp")) {
        CChat* chat = samp::pChat();
        chat->m_bTimestamps = 1;
        chat->m_bRedraw = 1;
    }
    if (samp::pConfig()->GetIntValue("pagesize"))
        G<CChat*>(0x1026E8C8)->SetPageSize(samp::pConfig()->GetIntValue("pagesize"));
    if (samp::pConfig()->GetIntValue("nohudscalefix") == 1) G<uint8_t>(0x10117478) = 0;
    orig::CreateDialogResourceManager();
    if (G<int>(0x1026DD34)) {
        NewWithDevice<CDeathWindow>(0x1026E8D0, 0x157);
        NewWithDevice<CSampLogo>(0x1026E8D8, 0x20);
        NewWithDevice<CPlayerTags>(0x1026E890, 0xC);
        NewWithDevice<CScoreboard>(0x1026E894, 0x44);
        NewWithDevice<CDialog>(0x1026E898, 0x29D);
        NewWithDevice<CObjectEditPanel>(0x1026E89C, 0x28);
        NewWithDevice<CDownloadWindow>(0x1026E8A0, 0x260);
        NewWithDevice<CNetStats>(0x1026E8B4, 0x18);
        NewWithDevice<CSrvNetStats>(0x1026E8B8, 0x18);
        NewWithDevice<CKeyHelp>(0x1026E8BC, 4);
        NewPlain<CChatBubble>(0x1026E8C0, 0x44A20);
    }
    NewWithDevice<CLabelRenderer>(0x1026E8A4, 8);
    NewWithDevice<CObjectEdit>(0x1026E8A8, 0x117);
    NewPlain<CObjectSelection>(0x1026E8AC, 6);
    m = samp::crt::New(sizeof(CTextDrawSelection));
    if (m) {
        CTextDrawSelection* selection = static_cast<CTextDrawSelection*>(m);
        selection->m_bEnabled = 0;
        selection->m_nHoveredId = 0xFFFF;
        selection->m_hoverColor = 0xFFFFFFFF;
    }
    G<void*>(0x1026E8B0) = m;
    NewWithDevice<CLicensePlate>(0x1026E8E8, 0x24);
    NewWithDevice<CMaterialTextGenerator>(0x1026E8EC, 0xC);
    NewPlain<CSnapshot>(0x1026E8F0, 0x1C);
    orig::CreateGuiDialogs();
    cmd::orig::RegisterCommands();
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
        if (std::strlen(&G<char>(0x1026E140))) orig::LoadDebugScript(&G<char>(0x1026E140));
    }
    int fps = samp::pConfig()->GetIntValue("fpslimit");
    if (!fps) {
        samp::pConfig()->SetIntValue("fpslimit", 0x30, 0);
        Game()->Unk_100A04A0(0x30);
    } else if (fps >= 20 && fps <= 90) {
        Game()->Unk_100A04A0(fps);
    }
    if (!samp::pConfig()->IsValueSet("multicore")) samp::pConfig()->SetIntValue("multicore", 1, 0);
    if (!samp::pConfig()->GetIntValue("multicore")) SetProcessAffinityMask(GetCurrentProcess(), 1);
    m = samp::crt::New(1);
    if (m) *static_cast<uint8_t*>(m) = 0;
    G<void*>(0x1026E8D4) = m;   // CAudioStream
    static_cast<CAudioStream*>(m)->Initialize();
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
        if (G<int>(0x1026DD30) || G<int>(0x1026DD34)) filehooks::orig::Uninstall();
        return TRUE;
    }
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    G<HINSTANCE>(0x1026E880) = inst;
    orig::ParseCommandLine();
    if (!G<int>(0x1026DD30) && !G<int>(0x1026DD34)) return TRUE;
    SetUnhandledExceptionFilter(reinterpret_cast<LPTOP_LEVEL_EXCEPTION_FILTER>(samp::VA(0x10060230)));
    G<uintptr_t>(0x1026E884) = samp::VA(0x100C5880);   // MainLoopHook
    char path[0x104];
    GetModuleFileNameA(G<HINSTANCE>(0x1026E880), path, 0x104);
    size_t i = std::strlen(path);
    while (path[i] != '\\') --i;
    std::memcpy(path + i + 1, "samp.saa", 9);
    void* m = samp::crt::New(0x935);
    G<void*>(0x1026E88C) = m ? filehooks::orig::ConstructArchiveFS(m) : nullptr;
    void* arc = G<void*>(0x1026E88C);
    if (!reinterpret_cast<uint8_t(__thiscall*)(void*, const char*)>((*reinterpret_cast<uintptr_t**>(arc))[1])(arc, "samp.saa")) __debugbreak();   // Open
    AddFontResourceA("gtaweap3.ttf");
    AddFontResourceA("sampaux3.ttf");
    filehooks::orig::Install();
    filehooks::orig::InstallShowCursorHook();
    m = samp::crt::New(0x142);
    G<void*>(0x1026E8F4) = m ? static_cast<CGame*>(m)->Construct() : nullptr;
    samp::crt::BeginThread(samp::VA(0x100C4300), 0, nullptr);
    return TRUE;
}

// 0x100C4300: startup thread: checks the GTA version, waits for the menu to be ready (state 7) and starts the game without showing it.
void __cdecl StartupThread(void*) {
    if (Game()) Game()->Unk_100A0180();
    while (*reinterpret_cast<volatile int*>(0xC8D4C0) != 7) Sleep(5);
    orig::SetFlag1014FAF4();
    Game()->Unk_100A01D0();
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
            orig::SetFogEnabled(1);
            G<int>(0x1026E924) = 1;
        } else {
            orig::SetFogEnabled(0);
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
    void* m = samp::crt::New(sizeof(dxut::CDXUTDialog));
    dxut::CDXUTDialog* d = m ? static_cast<dxut::CDXUTDialog*>(m)->Construct() : nullptr;
    G<dxut::CDXUTDialog*>(slot) = d;
    d->Init(G<dxut::CDXUTDialogResourceManager*>(0x1026E968));
    G<dxut::CDXUTDialog*>(slot)->SetCallback(reinterpret_cast<dxut::GuiEventCallback>(samp::VA(callback)), nullptr);
    d = G<dxut::CDXUTDialog*>(slot);
    d->m_x = 0;
    d->m_y = 0;
    d->m_width = w;
    d->m_height = h;
    return d;
}
inline void SetDialogBackground(uintptr_t slot, uint32_t c) {
    G<dxut::CDXUTDialog*>(slot)->SetBackgroundColors(c, c, c, c);
}
inline void DeleteDxutDialog(uintptr_t slot) {
    if (dxut::CDXUTDialog* d = G<dxut::CDXUTDialog*>(slot)) {
        d->Destruct();
        samp::crt::Delete(d);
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
    if (CScoreboard* sb = G<CScoreboard*>(0x1026E894)) sb->Create(G<dxut::CDXUTDialog*>(0x1026E970));

    d = NewDxutDialog(0x1026E96C, 0x100C5DC0, *reinterpret_cast<int*>(0xC17044), *reinterpret_cast<int*>(0xC17048));   // input
    d->m_bMouseInput = true;
    d->m_bKeyboardInput = true;

    d = NewDxutDialog(0x1026E974, 0x100C5E30, 310, 40);   // class selection
    SetDialogBackground(0x1026E974, 0x960A0A0A);
    G<dxut::CDXUTDialog*>(0x1026E974)->m_bMouseInput = true;
    G<dxut::CDXUTDialog*>(0x1026E974)->m_bKeyboardInput = false;
    G<dxut::CDXUTDialog*>(0x1026E974)->m_bVisible = false;
    G<dxut::CDXUTDialog*>(0x1026E974)->AddButton(6, "<<", 10, 5, 90, 30, 0, false, nullptr);
    G<dxut::CDXUTDialog*>(0x1026E974)->AddButton(5, ">>", 110, 5, 90, 30, 0, false, nullptr);
    G<dxut::CDXUTDialog*>(0x1026E974)->AddButton(4, "Spawn", 210, 5, 90, 30, 0, false, nullptr);
    if (CChat* chat = G<CChat*>(0x1026E8C8)) chat->CreateScrollBar(G<dxut::CDXUTDialog*>(0x1026E96C));
    if (CInput* input = G<CInput*>(0x1026E8CC)) input->CreateEditBox(G<dxut::CDXUTDialog*>(0x1026E96C));

    d = NewDxutDialog(0x1026E978, 0x100C5D30, 600, 300);   // server dialog
    d->m_bMouseInput = true;
    G<dxut::CDXUTDialog*>(0x1026E978)->m_bKeyboardInput = true;
    SetDialogBackground(0x1026E978, 0xDC050505);
    G<dxut::CDXUTDialog*>(0x1026E978)->m_bVisible = false;
    if (CDialog* dlg = G<CDialog*>(0x1026E898)) dlg->Create(G<dxut::CDXUTDialog*>(0x1026E978));

    d = NewDxutDialog(0x1026E97C, 0x100C5E90, 500, 160);
    d->m_bMouseInput = true;
    G<dxut::CDXUTDialog*>(0x1026E97C)->m_bKeyboardInput = true;
    SetDialogBackground(0x1026E97C, 0xDC050505);
    G<dxut::CDXUTDialog*>(0x1026E97C)->m_bVisible = false;
    if (CObjectEditPanel* o = G<CObjectEditPanel*>(0x1026E89C)) o->SetDialog(G<dxut::CDXUTDialog*>(0x1026E97C));

    d = NewDxutDialog(0x1026E980, 0x100C5EA0, 500, 160);   // model download window
    d->m_bMouseInput = true;
    G<dxut::CDXUTDialog*>(0x1026E980)->m_bKeyboardInput = false;
    SetDialogBackground(0x1026E980, 0xDC050505);
    G<dxut::CDXUTDialog*>(0x1026E980)->m_bVisible = false;
    if (CDownloadWindow* dw = G<CDownloadWindow*>(0x1026E8A0)) dw->Create(G<dxut::CDXUTDialog*>(0x1026E980));

    if (!G<void*>(0x1026E984)) {   // cursor: a 32×32 A8R8G8B8 surface in system memory, loaded from mouse.png
        void* dev = Device();
        (*reinterpret_cast<long(__stdcall***)(void*, unsigned, unsigned, int, int, void**, void*)>(dev))[0x90 / 4](
            dev, 32, 32, 0x15, 2, &G<void*>(0x1026E984), nullptr);   // CreateOffscreenPlainSurface
        d3dx::LoadSurfaceFromFile(G<void*>(0x1026E984), nullptr, nullptr, "mouse.png", nullptr, 1, 0, nullptr);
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
