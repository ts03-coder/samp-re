#pragma once
#include "../core/Base.h"

namespace dxut {
struct CDXUTDialog;
struct CDXUTEditBox;
}

using CMDPROC = void(__cdecl*)(const char* params);

// CInput: the chat input and client commands. Singleton samp::pInput() (0x1026E8CC), ctor 0x10068C60, size 0x1AFC.
inline constexpr int MAX_CLIENT_CMDS = 144;
inline constexpr int MAX_CMD_INPUT = 128;
inline constexpr int MAX_CMD_HISTORY = 10;
#pragma pack(push, 1)
class CInput {
public:
    void*    m_pDevice;                               // +0x0000 [v] IDirect3DDevice9
    dxut::CDXUTDialog*  m_pDialog;                    // +0x0004 [v]
    dxut::CDXUTEditBox* m_pEditBox;                   // +0x0008 [v] with IME support
    CMDPROC  m_commandProcs[MAX_CLIENT_CMDS];         // +0x000C [v]
    char     m_commandNames[MAX_CLIENT_CMDS][0x21];   // +0x024C [v]
    int      m_nCommandCount;                         // +0x14DC [v]
    int      m_bEnabled;                              // +0x14E0 [v] the input is open (Shift doesn't spawn)
    char     m_szInput[MAX_CMD_INPUT + 1];            // +0x14E4 [v]
    char     m_history[MAX_CMD_HISTORY][MAX_CMD_INPUT + 1]; // +0x1565 [v] [0] is the last line
    char     m_szCurrentBuffer[MAX_CMD_INPUT + 1];    // +0x1A6F [v] what was typed before browsing the history
    int      m_nHistoryPos;                           // +0x1AF0 [v] -1 means not browsing
    int      m_nHistoryCount;                         // +0x1AF4 [v]
    CMDPROC  m_defaultCommand;                        // +0x1AF8 [v] text without "/" (chat)

    CInput* Construct(void* device) { return samp::Thiscall<CInput*>(0x10068C60, this, device); }
    void     Open();                                  // 0x10068D10
    void     Close();                                 // 0x10068E10
    void     AddToHistory(const char* text);          // 0x10068E60
    void     HistoryUp();                             // 0x10068EC0
    void     HistoryDown();                           // 0x10068F30
    void Unk_10068F80() { samp::Thiscall<void>(0x10068F80, this); }
    CMDPROC  GetCommandHandler(const char* name);     // 0x10068FA0
    void     SetDefaultCommand(CMDPROC proc);         // 0x10068FF0
    void     AddCommand(const char* name, CMDPROC proc); // 0x10069000
    bool     Unk_100690A0();                          // 0x100690A0 [~] the input takes the keys
    RECT* GetRect(RECT* r) { return samp::Thiscall<RECT*>(0x10068CD0, this, r); }
    int MsgProc(UINT msg, WPARAM wp, LPARAM lp) { return samp::Thiscall<int>(0x10069060, this, msg, wp, lp); }
    void CreateEditBox(dxut::CDXUTDialog* dialog) { samp::Thiscall<void>(0x100690D0, this, dialog); }
    void     SendServerCommand(const char* text);     // 0x10069190 RPC 50
    void     ProcessInput();                          // 0x10069260 (Enter in the input)

    // Implementations of the methods above that are called through their original addresses.
    CInput* ConstructImpl(void* device);
    RECT* GetRectImpl(RECT* r);
    void Unk_10068F80Impl();
    int MsgProcImpl(UINT msg, WPARAM wp, LPARAM lp);
    void CreateEditBoxImpl(dxut::CDXUTDialog* dialog);
};
#pragma pack(pop)
VALIDATE_OFFSET(CInput, m_commandNames, 0x24C);
VALIDATE_OFFSET(CInput, m_nCommandCount, 0x14DC);
VALIDATE_OFFSET(CInput, m_bEnabled, 0x14E0);
VALIDATE_OFFSET(CInput, m_history, 0x1565);
VALIDATE_OFFSET(CInput, m_szCurrentBuffer, 0x1A6F);
VALIDATE_OFFSET(CInput, m_defaultCommand, 0x1AF8);
VALIDATE_SIZE(CInput, 0x1AFC);

// 0x100689A0: a free function that registers the standard commands.
void __cdecl RegisterCommands();
void InjectInputHooks();

namespace samp::addr {
// When this global flag is set, the debug commands are registered too (vsel, v, vehicle, ...).
// It looks like the debug mode/offline launch flag. [~]
inline constexpr uintptr_t bDebugCommands = 0x1026DD30;
}

// The original's command handlers (addresses from 0x100689A0).
namespace cmd::orig {
inline constexpr uintptr_t default_ = 0x10067D60;
inline constexpr uintptr_t quit = 0x10068270, save = 0x10068290, rs = 0x10068410, rcon = 0x100688C0,
    mem = 0x10068140, fpslimit = 0x10068160, pagesize = 0x10067E80, fontsize = 0x10067F00,
    nametagstatus = 0x10067FB0, timestamp = 0x10067FC0, headmove = 0x100681F0, hudscalefix = 0x10068100,
    testdw = 0x10067D90, vsel = 0x10068740, vehicle = 0x10068600, player_skin = 0x10068590,
    set_weather = 0x10068760, set_time = 0x100687B0, interior = 0x10068860, togobjlight = 0x10068890,
    cmpstat = 0x10068280, dl = 0x100688B0, ctd = 0x10067E70, audiomsg = 0x10068020, logurls = 0x10068090;
}
