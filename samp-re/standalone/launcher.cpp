// Starts gta_sa.exe with the given samp.dll without touching the game folder (samp.exe always takes samp.dll from its own folder).
//   samp-launch.exe <samp.dll> <game folder> <nick> <host> <port>   waits for the game to exit and returns its exit code
//   samp-launch.exe --probe <samp.dll>                              just loads and unloads the DLL
#include <Windows.h>
#include <cstdio>
#include <cstring>
#include <string>

int main(int argc, char** argv) {
    if (argc == 3 && !std::strcmp(argv[1], "--probe")) {
        const HMODULE m = LoadLibraryA(argv[2]);
        std::printf("%s: %p, error %lu\n", argv[2], static_cast<void*>(m), m ? 0 : GetLastError());
        return m && FreeLibrary(m) ? 0 : 1;
    }
    if (argc != 6) {
        std::puts("samp-launch <samp.dll> <game folder> <nick> <host> <port>");
        return 2;
    }
    char dll[MAX_PATH];
    GetFullPathNameA(argv[1], MAX_PATH, dll, nullptr);
    const std::string folder = argv[2], exe = folder + "\\gta_sa.exe";
    std::string line = "\"" + exe + "\" -c -n " + argv[3] + " -h " + argv[4] + " -p " + argv[5];
    STARTUPINFOA si{sizeof si};
    PROCESS_INFORMATION pi{};
    if (!CreateProcessA(exe.c_str(), line.data(), nullptr, nullptr, FALSE, CREATE_SUSPENDED, nullptr, folder.c_str(), &si, &pi)) {
        std::printf("cannot start %s: %lu\n", exe.c_str(), GetLastError());
        return 1;
    }
    DWORD loaded = 0;
    void* remote = VirtualAllocEx(pi.hProcess, nullptr, sizeof dll, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (remote && WriteProcessMemory(pi.hProcess, remote, dll, sizeof dll, nullptr)) {
        const auto load = reinterpret_cast<LPTHREAD_START_ROUTINE>(GetProcAddress(GetModuleHandleA("kernel32.dll"), "LoadLibraryA"));
        if (const HANDLE t = CreateRemoteThread(pi.hProcess, nullptr, 0, load, remote, 0, nullptr)) {
            WaitForSingleObject(t, 30000);
            GetExitCodeThread(t, &loaded);
            CloseHandle(t);
        }
    }
    std::printf("gta_sa.exe pid %lu, samp.dll at 0x%08lX\n", pi.dwProcessId, loaded);
    std::fflush(stdout);
    if (!loaded || loaded == STILL_ACTIVE) {
        TerminateProcess(pi.hProcess, 1);
        return 1;
    }
    ResumeThread(pi.hThread);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    std::printf("exit code 0x%08lX\n", code);
    return static_cast<int>(code);
}
