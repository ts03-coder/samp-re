// samp.dll's crash report (0x1005FA20–0x1006026D): the unhandled exception filter shows dialog 0x65 with the report text
// (registers, stack dump, game state, GTA version, loaded modules). Button 0x3EA sends it to team.sa-mp.com
// with samp's HTTP client (0x100022C0–0x10002C20), 0x3E9 closes the dialog.
// The report buffer is at 0x10121930, the exception context at 0x10121928.
#include "../game/CGame.h"
#include "../Globals.h"
#include "Hook.h"
#include "Functions.h"
#include "../net/CHttpClient.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include <windows.h>
#include <tlhelp32.h>
#include <cstdio>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline char* Report() { return &G<char>(0x10121930); }
inline CONTEXT* Context() { return G<CONTEXT*>(0x10121928); }
inline HWND GtaWindow() { return *reinterpret_cast<HWND*>(0xC97C1C); }
}

namespace crash {
// Functions of this file that are called through their original addresses.
namespace orig {
inline void AppendGameState(char* out) { samp::Cdecl<void>(0x1005FA20, out); }
inline void AppendHexDump(const uint8_t* p, int size, char* out, int dwords) { samp::Cdecl<void>(0x1005FB50, p, size, out, dwords); }
inline void AppendModules(char* out) { samp::Cdecl<void>(0x1005FCE0, out); }
inline void BuildReport(int withModules) { samp::Cdecl<void>(0x1005FE70, withModules); }
inline void SendReport() { samp::Cdecl<void>(0x10060060); }
// samp.dll's import thunks.
inline HANDLE CreateSnapshot(DWORD flags, DWORD pid) { return samp::Stdcall<HANDLE>(0x100C68A0, flags, pid); }
inline BOOL FirstModule(HANDLE snap, tagMODULEENTRY32* me) { return samp::Stdcall<BOOL>(0x100C689A, snap, me); }
inline BOOL NextModule(HANDLE snap, tagMODULEENTRY32* me) { return samp::Stdcall<BOOL>(0x100C6894, snap, me); }
}

// 0x1005FA20: game state: the ped context number and, for every used player slot, "P<i> (<m_byteUnk10A>,<vehicle id>)"
// taken from CRemotePlayer, 4 per line.
void __cdecl AppendGameState(char* out) {
    CPlayerPool* pool = samp::pNetGame()->m_pPools->m_pPlayer;
    out[0] = 0;
    std::sprintf(out, "\r\nState Information: Ped Context: %u\r\n", *G<uint8_t*>(0x10113960));
    char line[0x4000];
    for (int i = 0; i < 0x3EC; ++i) {
        if (!pool->m_bNotEmpty[i]) continue;
        CRemotePlayer* player = pool->m_pObject[i] ? pool->m_pObject[i]->m_pPlayer : nullptr;
        std::sprintf(line, "P%u (%u,%u) ", i, player->m_byteUnk10A, player->m_VehicleID);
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
    const HANDLE snap = orig::CreateSnapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    std::strcpy(out, "\r\nLoaded Modules:\r\n");
    if (snap == INVALID_HANDLE_VALUE) {
        std::strcat(out, "-FailedCreate-\r\n");
        return;
    }
    char line[0x4000];
    tagMODULEENTRY32 me;   // the ANSI structure (with UNICODE defined, MODULEENTRY32 is the W one), 0x224 bytes
    me.dwSize = 0x224;
    if (!orig::FirstModule(snap, &me)) {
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
    } while (orig::NextModule(snap, &me));
    CloseHandle(snap);
}

// 0x1005FE70: builds the report at 0x10121930: registers, 0x280 bytes of stack, SCM, GTA version, game state, modules.
void __cdecl BuildReport(int withModules) {
    CONTEXT* c = Context();
    std::sprintf(Report(),
                 "SA-MP %s\r\nException At Address: 0x%08X\r\nBase: 0x%08X\r\n\r\nRegisters:\r\n"
                 "EAX: 0x%08X\tEBX: 0x%08X\tECX: 0x%08X\tEDX: 0x%08X\r\n"
                 "ESI: 0x%08X\tEDI: 0x%08X\tEBP: 0x%08X\tESP: 0x%08X\r\nEFLAGS: 0x%08X\r\n\r\nStack:\r\n",
                 "0.3.7-R3", c->Eip, G<uint32_t>(0x1026E880), c->Eax, c->Ebx,
                 c->Ecx, c->Edx, c->Esi, c->Edi,
                 c->Ebp, c->Esp, c->EFlags);
    orig::AppendHexDump(reinterpret_cast<const uint8_t*>(Context()->Esp), 0x280, Report(), 1);
    char buf[0x4000];
    std::sprintf(buf, "\r\nSCM Op: 0x%X, lDbg: %d LastRendObj: %u\r\n", G<uint32_t>(0x1026B2AC), G<int>(0x1026B2B0),
                 G<uint16_t>(0x1015143C));
    std::strcat(Report(), buf);
    const char* ver = G<int>(0x1026E870) == 1 ? "US 1.0" : G<int>(0x1026E870) == 2 ? "EU 1.0" : "UNKNOWN";
    std::sprintf(buf, "\r\nGame Version: %s\r\n", ver);
    std::strcat(Report(), buf);
    if (samp::pNetGame()) {
        orig::AppendGameState(buf);
        std::strcat(Report(), buf);
    }
    if (withModules) {
        orig::AppendModules(buf);
        std::strcat(Report(), buf);
    }
}

// 0x10060060: sends the report (with the modules): POST "data=<encoded report>" to www.sa-mp.com.
void __cdecl SendReport() {
    CHttpClient http;
    http.Construct();
    orig::BuildReport(1);
    char path[0x100];
    char post[0x4000];
    std::memcpy(post, "data=", 6);
    util::orig::Base64Encode(Report(), post + 5);   // encodes the report for the POST
    std::sprintf(path, "team.sa-mp.com/report_037.php?addr=0x%X&gta=sa", Context()->Eip);
    http.ProcessURL(2, path, post, "www.sa-mp.com");   // POST request
    http.Destruct();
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
        orig::BuildReport(0);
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
            orig::SendReport();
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
