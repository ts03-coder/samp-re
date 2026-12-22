// samp-mcp.asi: an MCP server inside the game. It lets Claude see SA-MP's state, read the chat, answer dialogs, press keys
// and take screenshots. For testing only; see README.md.
#include "Game.h"
#include "Server.h"

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        const LPTHREAD_START_ROUTINE threads[] = {[](LPVOID) -> DWORD { game_link::KeepMessageHook(); return 0; }, [](LPVOID) -> DWORD { RunServer(); return 0; }};
        for (const auto run : threads)
            if (const HANDLE t = CreateThread(nullptr, 0, run, nullptr, 0, nullptr)) CloseHandle(t);
    }
    return TRUE;
}
