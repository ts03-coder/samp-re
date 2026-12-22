// samp.dll's crash report (0x1005FA20–0x1006026D): the unhandled exception filter shows dialog 0x65 with the report text
// (registers, stack dump, game state, GTA version, loaded modules). Button 0x3EA sends it to team.sa-mp.com
// with samp's HTTP client (0x100022C0–0x10002C20), 0x3E9 closes the dialog.
// The report buffer is at 0x10121930, the exception context at 0x10121928.
#include "../game/CGame.h"
#include "../Globals.h"
#include "Hook.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include <windows.h>
#include <tlhelp32.h>
#include <cstdio>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline char* Report() { return &G<char>(0x10121930); }
inline uint8_t* Context() { return G<uint8_t*>(0x10121928); }   // CONTEXT x86
inline HWND GtaWindow() { return *reinterpret_cast<HWND*>(0xC97C1C); }
}

namespace crash {
// 0x1005FA20: game state: the ped context number and, for every used player slot, "P<i> (<+0x10A>,<+0xA>)"
// taken from CRemotePlayer, 4 per line.
void __cdecl AppendGameState(char* out) {
    CPlayerPool* pool = samp::pNetGame()->m_pPools->m_pPlayer;
    out[0] = 0;
    std::sprintf(out, "\r\nState Information: Ped Context: %u\r\n", *G<uint8_t*>(0x10113960));
    char line[0x4000];
    for (int i = 0; i < 0x3EC; ++i) {
        if (!pool->m_bNotEmpty[i]) continue;
        uint8_t* player = pool->m_pObject[i] ? reinterpret_cast<uint8_t*>(pool->m_pObject[i]->m_pPlayer) : nullptr;
        std::sprintf(line, "P%u (%u,%u) ", i, F<uint8_t>(player, 0x10A), F<uint16_t>(player, 0xA));
        std::strcat(out, line);
        if (i > 0 && (i + 1) % 4 == 0) std::strcat(out, "\r\n");
    }
}

// 0x1005FB50: appends a hex dump of size bytes at p to out. With dwords set, 4 dwords per line, otherwise 16 bytes.
void __cdecl AppendHexDump(const uint8_t* p, int size, char* out, int dwords) {
    char line[0x4000];
    if (dwords) {
        for (int off = 0; off < size; off += 0x10) {
            const uint32_t* d = reinterpret_cast<const uint32_t*>(p + off);
            std::sprintf(line, "+%04X: 0x%08X   0x%08X   0x%08X   0x%08X\r\n", off, d[0], d[1], d[2], d[3]);
            std::strcat(out, line);
        }
        return;
    }
    for (int off = 0; off < size; off += 0x10) {
        const uint8_t* b = p + off;
        std::sprintf(line,
                     "+%04X: %02X %02X %02X %02X   %02X %02X %02X %02X   %02X %02X %02X %02X   %02X %02X %02X %02X\r\n",
                     off, b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8], b[9], b[10], b[11], b[12], b[13], b[14],
                     b[15]);
        std::strcat(out, line);
    }
}

// 0x1005FCE0: list of loaded modules (Toolhelp through samp's import thunks), skipping names like "f", "?l" and "??a".
void __cdecl AppendModules(char* out) {
    const HANDLE snap = samp::Stdcall<HANDLE>(0x100C68A0, 8, GetCurrentProcessId());   // CreateToolhelp32Snapshot
    std::strcpy(out, "\r\nLoaded Modules:\r\n");
    if (snap == INVALID_HANDLE_VALUE) {
        std::strcat(out, "-FailedCreate-\r\n");
        return;
    }
    char line[0x4000];
    tagMODULEENTRY32 me;   // the ANSI structure (with UNICODE defined, MODULEENTRY32 is the W one), 0x224 bytes
    me.dwSize = 0x224;
    if (!samp::Stdcall<BOOL>(0x100C689A, snap, &me)) {   // Module32First
        std::strcat(out, "-FailedFirst-");
        CloseHandle(snap);
        return;
    }
    do {
        if (me.szModule[0] != 'f' && me.szModule[1] != 'l' && me.szModule[2] != 'a') {
            std::sprintf(line, "%s\tB: 0x%08X\tS: 0x%08X\t(%s)\r\n", me.szModule,
                         reinterpret_cast<uint32_t>(me.modBaseAddr), me.modBaseSize, me.szExePath);
            std::strcat(out, line);
        }
    } while (samp::Stdcall<BOOL>(0x100C6894, snap, &me));   // Module32Next
    CloseHandle(snap);
}

// 0x1005FE70: builds the report at 0x10121930: registers, 0x280 bytes of stack, SCM, GTA version, game state, modules.
void __cdecl BuildReport(int withModules) {
    uint8_t* c = Context();
    std::sprintf(Report(),
                 "SA-MP %s\r\nException At Address: 0x%08X\r\nBase: 0x%08X\r\n\r\nRegisters:\r\n"
                 "EAX: 0x%08X\tEBX: 0x%08X\tECX: 0x%08X\tEDX: 0x%08X\r\n"
                 "ESI: 0x%08X\tEDI: 0x%08X\tEBP: 0x%08X\tESP: 0x%08X\r\nEFLAGS: 0x%08X\r\n\r\nStack:\r\n",
                 "0.3.7-R3", F<uint32_t>(c, 0xB8), G<uint32_t>(0x1026E880), F<uint32_t>(c, 0xB0), F<uint32_t>(c, 0xA4),
                 F<uint32_t>(c, 0xAC), F<uint32_t>(c, 0xA8), F<uint32_t>(c, 0xA0), F<uint32_t>(c, 0x9C),
                 F<uint32_t>(c, 0xB4), F<uint32_t>(c, 0xC4), F<uint32_t>(c, 0xC0));
    samp::Cdecl<void>(0x1005FB50, F<uint32_t>(Context(), 0xC4), 0x280, Report(), 1);   // crash::AppendHexDump
    char buf[0x4000];
    std::sprintf(buf, "\r\nSCM Op: 0x%X, lDbg: %d LastRendObj: %u\r\n", G<uint32_t>(0x1026B2AC), G<int>(0x1026B2B0),
                 G<uint16_t>(0x1015143C));
    std::strcat(Report(), buf);
    const char* ver = G<int>(0x1026E870) == 1 ? "US 1.0" : G<int>(0x1026E870) == 2 ? "EU 1.0" : "UNKNOWN";
    std::sprintf(buf, "\r\nGame Version: %s\r\n", ver);
    std::strcat(Report(), buf);
    if (samp::pNetGame()) {
        samp::Cdecl<void>(0x1005FA20, buf);   // crash::AppendGameState
        std::strcat(Report(), buf);
    }
    if (withModules) {
        samp::Cdecl<void>(0x1005FCE0, buf);   // crash::AppendModules
        std::strcat(Report(), buf);
    }
}

// 0x10060060: sends the report (with the modules): POST "data=<encoded report>" to www.sa-mp.com.
void __cdecl SendReport() {
    alignas(4) uint8_t http[0x38];
    samp::Thiscall<void>(0x100022C0, http);   // HTTP client ctor
    samp::Cdecl<void>(0x1005FE70, 1);         // crash::BuildReport
    char path[0x100];
    char post[0x4000];
    std::memcpy(post, "data=", 6);
    samp::Cdecl<void>(0x100174B0, Report(), post + 5);   // encodes the report for the POST
    std::sprintf(path, "team.sa-mp.com/report_037.php?addr=0x%X&gta=sa", F<uint32_t>(Context(), 0xB8));
    samp::Thiscall<int>(0x10002C20, http, 2, path, post, "www.sa-mp.com");   // POST request
    samp::Thiscall<void>(0x10002320, http);   // dtor
}

// 0x10060130: dialog procedure of the crash window.
INT_PTR __stdcall CrashDialogProc(HWND dlg, UINT msg, WPARAM wParam, LPARAM) {
    switch (msg) {
    case WM_DESTROY:
        EndDialog(dlg, 1);
        ShowWindow(GtaWindow(), SW_HIDE);
        DestroyWindow(GtaWindow());
        return 0;
    case WM_INITDIALOG:
        samp::Cdecl<void>(0x1005FE70, 0);   // crash::BuildReport
        SetDlgItemTextA(dlg, 0x3E8, Report());
        SetForegroundWindow(GetDlgItem(dlg, 0x65));
        SetFocus(GetDlgItem(dlg, 0x3E9));
        SetCursor(LoadCursorA(nullptr, MAKEINTRESOURCEA(0x7F00)));   // IDC_ARROW
        ShowCursor(TRUE);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 0x3E9:
            EndDialog(dlg, 1);
            return 0;
        case 0x3EA:
            samp::Cdecl<void>(0x10060060);   // crash::SendReport
            EnableWindow(GetDlgItem(dlg, 0x3EA), FALSE);
            SetDlgItemTextA(dlg, 0x3E8, "Thanks for reporting this problem.");
            return 0;
        }
        return 0;
    }
    return 0;
}

// 0x10060230: unhandled exception filter (DllMain installs it with SetUnhandledExceptionFilter): minimizes GTA and shows the dialog.
LONG __stdcall ExceptionFilter(EXCEPTION_POINTERS* ep) {
    G<CONTEXT*>(0x10121928) = ep->ContextRecord;
    ShowWindow(GtaWindow(), SW_MINIMIZE);
    DialogBoxParamA(G<HINSTANCE>(0x1026E880), MAKEINTRESOURCEA(0x65), GtaWindow(),
                    reinterpret_cast<DLGPROC>(samp::VA(0x10060130)), 0);
    return EXCEPTION_EXECUTE_HANDLER;
}
static_assert(sizeof(tagMODULEENTRY32) == 0x224);
} // namespace crash

void InjectCrashReportHooks() {
    RH_FN("crash::AppendGameState", 0x1005FA20, &crash::AppendGameState);
    RH_FN("crash::AppendHexDump", 0x1005FB50, &crash::AppendHexDump);
    RH_FN("crash::AppendModules", 0x1005FCE0, &crash::AppendModules);
    RH_FN("crash::BuildReport", 0x1005FE70, &crash::BuildReport);
    RH_FN("crash::SendReport", 0x10060060, &crash::SendReport);
    RH_FN("crash::CrashDialogProc", 0x10060130, &crash::CrashDialogProc);
    RH_FN("crash::ExceptionFilter", 0x10060230, &crash::ExceptionFilter);
}
