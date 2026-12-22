// Test stand for samp-mcp.asi without the game: a window with GTA's class, a real D3D9 device, samp.dll that isn't initialized, and fake samp objects.
//   mcp-host.exe <samp-mcp.asi> <samp.dll> [samp-re.asi]
// Keys and WM_CHAR that reach the window are printed to stdout. /freeze stops the main thread for 8 s, /q ends the stand.
#include <d3d9.h>
#include "Globals.h"
#include "gui/CChat.h"
#include "gui/CDialog.h"
#include "gui/CInput.h"
#include "net/CLocalPlayer.h"
#include "net/CNetGame.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <utility>

static uint8_t g_gta[0x900000];   // the image is based at 0x400000, and this array covers the gta_sa.exe variables that the server reads
static bool g_quit;
static void __cdecl OnChat(const char* t) { std::printf("chat: %s\n", t); }
static void __cdecl OnEcho(const char* t) { std::printf("echo: [%s]\n", t); }
static void __cdecl OnFreeze(const char*) { Sleep(8000); }
static void __cdecl OnQuit(const char*) { g_quit = true; }
static void __cdecl OnCrash(const char*) { *reinterpret_cast<volatile int*>(8) = 1; }
static LRESULT CALLBACK Proc(HWND w, UINT m, WPARAM a, LPARAM b) {
    if (m == WM_KEYDOWN || m == WM_KEYUP || m == WM_CHAR || m == WM_LBUTTONDOWN) std::printf("msg %04X %02X %08lX\n", m, static_cast<unsigned>(a), static_cast<unsigned long>(b));
    if (m == WM_DESTROY) g_quit = true;
    return DefWindowProcA(w, m, a, b);
}
template <class T> static T& New() { return *static_cast<T*>(std::calloc(1, sizeof(T))); }

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (argc < 3) return 2;
    for (const uintptr_t address : {0xB6F5F0u, 0xB7CB4Cu, 0xB7CE50u, 0xC97C28u})
        if (address - reinterpret_cast<uintptr_t>(g_gta) >= sizeof g_gta) { std::printf("address %X is outside of the image\n", static_cast<unsigned>(address)); return 3; }
    WNDCLASSA wc{};
    wc.lpfnWndProc = Proc;
    wc.lpszClassName = "Grand theft auto San Andreas";
    RegisterClassA(&wc);
    const HWND wnd = CreateWindowA(wc.lpszClassName, "samp-mcp test host", WS_OVERLAPPEDWINDOW, 50, 50, 816, 639, nullptr, nullptr, nullptr, nullptr);
    ShowWindow(wnd, SW_SHOWNOACTIVATE);
    IDirect3D9* d3d = Direct3DCreate9(D3D_SDK_VERSION);
    D3DPRESENT_PARAMETERS pp{};
    pp.Windowed = TRUE;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    IDirect3DDevice9* device = nullptr;
    if (!d3d || FAILED(d3d->CreateDevice(0, D3DDEVTYPE_HAL, wnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &device))) { std::puts("no device"); return 4; }
    static void* proxyVtable[119];   // samp's wrapper: nobody calls Present on it
    static void* proxy = proxyVtable;
    *reinterpret_cast<void**>(0xC97C28) = &proxy;

    const HMODULE dll = LoadLibraryExA(argv[2], nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!dll) { std::puts("no samp.dll"); return 5; }
    samp::g_base = reinterpret_cast<uintptr_t>(dll);
    auto& chat = New<CChat>();
    std::strcpy(chat.m_entries[98].m_szText, "\xCF\xF0\xE8\xE2\xB3\xF2 \"quoted\"");   // "Hello" in Russian, CP1251
    chat.m_entries[98].m_nType = CHAT_TYPE_MESSAGE;
    std::strcpy(chat.m_entries[99].m_szPrefix, "Bot:");
    std::strcpy(chat.m_entries[99].m_szText, "hello");
    chat.m_entries[99].m_nType = CHAT_TYPE_CHAT;
    auto& input = New<CInput>();
    input.m_defaultCommand = OnChat;
    const std::pair<const char*, void(__cdecl*)(const char*)> commands[] = {{"echo", OnEcho}, {"freeze", OnFreeze}, {"q", OnQuit}, {"crash", OnCrash}};
    for (auto& [name, proc] : commands) { std::strcpy(input.m_commandNames[input.m_nCommandCount], name); input.m_commandProcs[input.m_nCommandCount++] = proc; }
    auto& dialog = New<CDialog>();
    dialog.m_bIsActive = 1;
    dialog.m_nStyle = 2;
    dialog.m_nID = 77;
    dialog.m_pText = _strdup("one\ntwo");
    std::strcpy(dialog.m_szCaption, "Caption");
    auto& net = New<CNetGame>();
    auto& pools = New<NetGamePools>();
    auto* pool = static_cast<CPlayerPool*>(std::calloc(1, sizeof(CPlayerPool)));
    auto* me = static_cast<CLocalPlayer*>(std::calloc(1, sizeof(CLocalPlayer)));
    auto* other = static_cast<CPlayerInfo*>(std::calloc(1, sizeof(CPlayerInfo)));
    const auto name = [](msvc71::string& s, const char* t) { s.capacity = 15; s.size = static_cast<uint32_t>(std::strlen(t)); std::strcpy(s._bx.buf, t); };
    name(other->m_szNick, "Other");
    other->m_nPing = 42;
    name(pool->m_localPlayerName, "Tester");
    pool->m_localPlayerId = 3;
    pool->m_pObject[5] = other;
    pool->m_bNotEmpty[5] = 1;
    pool->m_pLocalPlayer = me;
    me->m_bIsActive = 1;
    me->m_nCurrentVehicle = 0xFFFF;
    pools.m_pPlayer = pool;
    net.m_pPools = &pools;
    net.m_nGameState = GAMESTATE_CONNECTED;
    net.m_nPort = 7777;
    std::strcpy(net.m_szHostAddress, "127.0.0.1");
    if (argc > 3) { std::printf("samp-re: %p\n", static_cast<void*>(LoadLibraryA(argv[3]))); Sleep(1500); }
    samp::Var<void*>(samp::addr::pD3DDevice) = device;
    samp::Var<void*>(samp::addr::pChat) = &chat;
    samp::Var<void*>(samp::addr::pInput) = &input;
    samp::Var<void*>(samp::addr::pDialog) = &dialog;
    samp::Var<void*>(samp::addr::pNetGame) = &net;
    std::printf("samp-mcp: %p\n", static_cast<void*>(LoadLibraryA(argv[1])));

    for (int frame = 0; !g_quit; ++frame) {
        MSG msg;
        while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) { DispatchMessageA(&msg); }
        ++*reinterpret_cast<uint32_t*>(0xB7CB4C);
        const D3DRECT box{100, 100, 300, 200};
        device->Clear(0, nullptr, D3DCLEAR_TARGET, 0xFF204080, 1, 0);
        device->Clear(1, &box, D3DCLEAR_TARGET, 0xFFFF8000, 1, 0);
        device->Present(nullptr, nullptr, nullptr, nullptr);
        Sleep(10);
    }
    std::puts("quit");
    TerminateProcess(GetCurrentProcess(), 0);
}
