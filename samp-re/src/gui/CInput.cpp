// CInput: the chat input (a DXUT edit box with IME), a history of 10 lines, client commands.
#include "CInput.h"
#include "CChat.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/CConfig.h"
#include "../net/CNetGame.h"
#include "../raknet/BitStream.h"
#include "../raknet/RakClient.h"
#include "../game/CGame.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

using raknet::BitStream;

namespace {
CMDPROC Orig(uintptr_t a) { return reinterpret_cast<CMDPROC>(samp::VA(a)); }

// the original's CDXUTEditBox / CDXUTDialog
namespace eb {
inline int* Field(void* e, size_t off) { return reinterpret_cast<int*>(static_cast<uint8_t*>(e) + off); }
inline void SetEnabled(void* e, bool v) { dx::VCall<void, 0x38>(e, v); }
inline void SetVisible(void* e, bool v) { dx::VCall<void, 0x40>(e, v); }
inline void UpdateRects(void* e)        { dx::VCall<void, 0x4C>(e); }
inline void OnFocusIn(void* e)          { dx::VCall<void, 0x20>(e); }   // [~]
inline void OnFocusOut(void* e)         { dx::VCall<void, 0x24>(e); }   // [~]
inline void SetTextColor(void* e, uint32_t c) { dx::VCall<void, 0x48>(e, c); }
inline const char* GetText(void* e)     { return samp::Thiscall<const char*>(0x10084F40, e); }
inline void SetText(void* e, const char* t, bool selected) { samp::Thiscall<void>(0x10084E70, e, t, selected); }
inline bool Unk_10085CD0(void* e)       { return samp::Thiscall<bool>(0x10085CD0, e); }
}
namespace dialog {
inline void* GetFont(void* d, int index) { return samp::Thiscall<void*>(0x100869B0, d, index); }
inline void  RequestFocus(void* d, void* control) { samp::Thiscall<void>(0x10084320, d, control); }
inline long  AddEditBox(void* d, int id, const char* text, int x, int y, int w, int h, int isDefault, void** out) {
    return samp::Thiscall<long>(0x100909A0, d, id, text, x, y, w, h, isDefault, out);
}
}
inline void EnableImeSystem(int v) { samp::Cdecl<void>(0x100857B0, v); }
inline void ImeStaticInit()        { samp::Cdecl<void>(0x100852D0); }
inline HWND GameWindow()           { return *reinterpret_cast<HWND*>(0x00C97C1C); }
int g_rpcServerCommand = 50;       // 0x100EA290
}

// 0x10068C60
CInput* CInput::Construct(void* device) {
    m_pDevice = device;
    m_bEnabled = 0;
    m_nCommandCount = 0;
    m_nHistoryCount = 0;
    m_pEditBox = nullptr;
    m_nHistoryPos = -1;
    std::memset(m_history, 0, sizeof(m_history));
    std::memset(m_szInput, 0, sizeof(m_szInput));
    std::memset(m_szCurrentBuffer, 0, sizeof(m_szCurrentBuffer));
    return this;
}

// 0x10068D10: opens the input below the chat (60% of the window's width, at most 800).
void CInput::Open() {
    if (m_bEnabled) return;
    if (m_pEditBox) {
        RECT r;
        GetClientRect(GameWindow(), &r);
        int width = static_cast<int>(static_cast<double>(r.right) * 0.6f);
        if (width > 800) width = 800;
        eb::SetEnabled(m_pEditBox, true);
        eb::SetVisible(m_pEditBox, true);
        int chatBottom = samp::pChat()->m_nWindowBottom;
        *eb::Field(m_pEditBox, 0x8) = 40;
        *eb::Field(m_pEditBox, 0xC) = chatBottom;
        eb::UpdateRects(m_pEditBox);
        uint8_t* font = static_cast<uint8_t*>(dialog::GetFont(m_pDialog, 0));
        int h = static_cast<int>(static_cast<double>(*reinterpret_cast<int*>(font + 0x108)) * -1.5f);
        *eb::Field(m_pEditBox, 0x10) = width;
        *eb::Field(m_pEditBox, 0x14) = 14 - h;
        eb::UpdateRects(m_pEditBox);
        dialog::RequestFocus(m_pDialog, m_pEditBox);
        eb::OnFocusIn(m_pEditBox);
        int bottom = samp::pChat()->m_nWindowBottom;
        *reinterpret_cast<int*>(static_cast<uint8_t*>(m_pDialog) + 0x11E) = width + 100;
        *reinterpret_cast<int*>(static_cast<uint8_t*>(m_pDialog) + 0x122) = bottom + 50;
    }
    m_bEnabled = 1;
}

// 0x10068E10
void CInput::Close() {
    if (!m_bEnabled) return;
    if (m_pEditBox) {
        eb::OnFocusOut(m_pEditBox);
        eb::SetEnabled(m_pEditBox, false);
        eb::SetVisible(m_pEditBox, false);
    }
    samp::pGame()->Unk_1009FFE0(0, 1);
    m_bEnabled = 0;
}

// 0x10068E60
void CInput::AddToHistory(const char* text) {
    for (int i = MAX_CMD_HISTORY - 2; i >= 0; --i) std::strcpy(m_history[i + 1], m_history[i]);
    std::strcpy(m_history[0], text);
    if (m_nHistoryCount < MAX_CMD_HISTORY) ++m_nHistoryCount;
}

// 0x10068EC0: up arrow: the first press remembers what was typed so far.
void CInput::HistoryUp() {
    if (m_nHistoryPos >= m_nHistoryCount - 1) return;
    if (m_nHistoryPos == -1) {
        std::strncpy(m_szCurrentBuffer, eb::GetText(m_pEditBox), MAX_CMD_INPUT);
        m_szCurrentBuffer[MAX_CMD_INPUT] = 0;
    }
    ++m_nHistoryPos;
    eb::SetText(m_pEditBox, m_history[m_nHistoryPos], false);
}

// 0x10068F30
void CInput::HistoryDown() {
    --m_nHistoryPos;
    if (m_nHistoryPos >= 0) {
        eb::SetText(m_pEditBox, m_history[m_nHistoryPos], false);
        return;
    }
    if (m_nHistoryPos == -1) eb::SetText(m_pEditBox, m_szCurrentBuffer, false);
    m_nHistoryPos = -1;
}

// 0x10068F80
void CInput::Unk_10068F80() {
    if (m_bEnabled) samp::pGame()->Unk_1009FFE0(2, 0);
}

// 0x10068FA0: case-insensitive.
CMDPROC CInput::GetCommandHandler(const char* name) {
    for (int i = 0; i < m_nCommandCount; ++i)
        if (!_stricmp(name, m_commandNames[i])) return m_commandProcs[i];
    return nullptr;
}

// 0x10068FF0
void CInput::SetDefaultCommand(CMDPROC proc) { m_defaultCommand = proc; }

// 0x10069000: at most 144 commands, names shorter than 32 characters.
void CInput::AddCommand(const char* name, CMDPROC proc) {
    if (m_nCommandCount >= MAX_CLIENT_CMDS || std::strlen(name) >= 0x20) return;
    m_commandProcs[m_nCommandCount] = proc;
    std::strcpy(m_commandNames[m_nCommandCount], name);
    ++m_nCommandCount;
}

// 0x100690A0
bool CInput::Unk_100690A0() {
    if (!m_pEditBox) return false;
    return eb::Unk_10085CD0(m_pEditBox);
}

// 0x100690D0: edit box id 1 (10, 175, 570×40); with IME if sa-mp.cfg has "ime".
void CInput::CreateEditBox(void* dlg) {
    m_pDialog = dlg;
    if (!dlg) return;
    dialog::AddEditBox(dlg, 1, "", 10, 0xAF, 0x23A, 0x28, 1, &m_pEditBox);
    if (samp::pConfig()->GetIntValue("ime")) {
        EnableImeSystem(1);
        ImeStaticInit();
    }
    uint8_t* element0 = **reinterpret_cast<uint8_t***>(static_cast<uint8_t*>(m_pEditBox) + 0x20);
    samp::Thiscall<void>(0x10085D00, element0 + 0x1C, 0xF0050505u, 0xC8808080u, 0u);   // TextureColor.Init
    eb::SetTextColor(m_pEditBox, 0xFFFFFFFF);
    *eb::Field(m_pEditBox, 0x133) = static_cast<int>(0xFF969696);
    *eb::Field(m_pEditBox, 0x12F) = static_cast<int>(0xFFB92228);
    *eb::Field(m_pEditBox, 0x12B) = static_cast<int>(0xFF0A0A0F);
    eb::SetEnabled(m_pEditBox, false);
    eb::SetVisible(m_pEditBox, false);
}

// 0x10069190: a command the client doesn't know goes to the server.
void CInput::SendServerCommand(const char* text) {
    if (!samp::pNetGame()) return;
    BitStream bs;
    int len = static_cast<int>(std::strlen(text));
    bs.Write(len);
    bs.Write(text, len);
    samp::pNetGame()->m_pRakClient->RPC(&g_rpcServerCommand, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE, 0, false);
}

// 0x10069260: Enter: text without "/" goes to the chat, "/command" to a client handler or to the server.
void CInput::ProcessInput() {
    if (!m_pEditBox) return;
    std::strncpy(m_szInput, eb::GetText(m_pEditBox), MAX_CMD_INPUT);
    m_szInput[MAX_CMD_INPUT] = 0;
    if (std::strlen(m_szInput)) {
        AddToHistory(m_szInput);
        m_nHistoryPos = -1;
        if (m_szInput[0] != '/') {
            if (m_defaultCommand) m_defaultCommand(m_szInput);
        } else {
            char* name = m_szInput + 1;
            char* p = name;
            if (*p) {
                while (*p != ' ' && p[1]) ++p;
                if (*p != ' ') ++p;   // reached the end of the line
            }
            if (!*p) {
                if (CMDPROC proc = GetCommandHandler(name)) proc("");
                else if (samp::pNetGame()) SendServerCommand(m_szInput);
                else samp::pChat()->AddInfoMessage("I don't know that command.");
            } else {
                char full[0x84];
                std::strcpy(full, m_szInput);
                *p = 0;
                if (CMDPROC proc = GetCommandHandler(name)) proc(p + 1);
                else if (samp::pNetGame()) SendServerCommand(full);
                else samp::pChat()->AddInfoMessage("I don't know that command.");
            }
        }
        m_szInput[0] = 0;
        eb::SetText(m_pEditBox, "", false);
    }
    if (m_bEnabled) {
        if (CChat* chat = samp::pChat()) chat->ScrollToBottom();
        Close();
    }
}

// ============================================================================
// Client commands (cdecl; the parameter is the text after the command name)
// ============================================================================
namespace cmd {
namespace {
CChat* Chat() { return samp::pChat(); }
CConfig* Config() { return samp::pConfig(); }
void* DeathWindow() { return samp::Var<void*>(samp::addr::pDeathWindow); }
void DeathWindowAdd(const char* killer, const char* victim, uint32_t kc, uint32_t vc, uint8_t reason) {
    samp::Thiscall<void>(0x10069F40, DeathWindow(), killer, victim, kc, vc, static_cast<uint32_t>(reason));
}
const char* UserFilesDir() { return samp::Cdecl<const char*>(0x100C4350); }
inline constexpr uintptr_t kCmd_GetCarHeading  = 0x100E9D40; // { 0x0174, "iv" }
inline constexpr uintptr_t kCmd_GetCharHeading = 0x100E9D68; // { 0x0172, "iv" }
inline constexpr uintptr_t kCmd_GetActiveInterior = 0x100E9D54; // { 0x077E, "v" }
uint8_t* GtaMatrix(void* gtaEntity) { return *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(gtaEntity) + 0x14); }
float MatrixF(uint8_t* m, size_t off) { return *reinterpret_cast<float*>(m + off); }
}

// 0x10067D60: text without "/" is sent to the chat.
void __cdecl Default(const char* text) {
    if (CNetGame* ng = samp::pNetGame()) ng->m_pPools->m_pPlayer->m_pLocalPlayer->SendCommand(text);
}

// 0x10068270
void __cdecl Quit(const char*) { samp::Cdecl<void>(0x100C4700); }   // [~] exit the game

// 0x10067D90: tests the kill list.
void __cdecl TestDeathWindow(const char*) {
    if (!DeathWindow()) return;
    DeathWindowAdd("Pooper", "Pooper333", 0xFFFFFFFF, 0xFFFFFFFF, 1);
    DeathWindowAdd("Pooper", "Pooper", 0xFFFFFFFF, 0xFFFFFFFF, 5);
    DeathWindowAdd("Pooper", "Pooper", 0xFFFFFFFF, 0xFFFFFFFF, 15);
    DeathWindowAdd("Pooper", "Pooper", 0xFFFFFFFF, 0xFFFFFFFF, 14);
    DeathWindowAdd("Pooper", "Pooper", 0xFFFFFFFF, 0xFFFFFFFF, 2);
    DeathWindowAdd(nullptr, "PooperPooperPooper0001", 0xFFFFFFFF, 0xFFFFFFFF, 5);
    DeathWindowAdd(nullptr, "Pooper", 0xFFFFFFFF, 0xFFFFFFFF, 0xFF);
    DeathWindowAdd("Pooper", "PooperPooperPooper0001", 0xFFFFFFFF, 0xFFFFFFFF, 0);
}

// 0x10067E70: labels for camera targets.
void __cdecl ToggleCameraTargetDebug(const char*) {
    uint8_t& f = samp::Var<uint8_t>(0x10118988);
    f = f == 0;
}

// 0x10067E80: unlike SetPageSize (10..100), the command only allows 10..20.
void __cdecl PageSize(const char* params) {
    long n;
    if (!*params || (n = std::atol(params)) < 10 || n > 20) {
        if (Chat()) Chat()->AddInfoMessage("pagesize [10-20] (lines)");
        return;
    }
    if (Chat()) Chat()->SetPageSize(n);
    if (!Config()) return;
    Config()->SetIntValue("pagesize", n, 0);
}

// 0x10067F00
void __cdecl FontSize(const char* params) {
    if (*params) {
        long n = std::atol(params);
        if (n > -4 && n < 6) {
            if (Config()) Config()->SetIntValue("fontsize", n, 0);
            if (void* fonts = samp::Var<void*>(samp::addr::pFonts)) samp::Thiscall<void>(0x1006B170, fonts);
            if (Chat()) {
                Chat()->OnResetDevice();
                Chat()->UpdateScrollBar();
            }
            if (DeathWindow()) samp::Thiscall<void>(0x100699E0, DeathWindow());
            samp::Cdecl<void>(0x100C5CC0);   // [~] recreate the rest of the GUI
            return;
        }
    }
    if (Chat()) Chat()->AddInfoMessage("Valid fontsize: -3 to 5");
}

// 0x10067FB0
void __cdecl NametagStatus(const char*) {
    if (CNetGame* ng = samp::pNetGame()) ng->SwitchNametagStatus();
}

// 0x10067FC0
void __cdecl Timestamp(const char*) {
    CChat* chat = Chat();
    if (!chat) return;
    if (!chat->m_bTimestamps) {
        chat->m_bTimestamps = 1;
        chat->m_bRedraw = 1;
        if (Config()) Config()->SetIntValue("timestamp", 1, 0);
    } else {
        chat->m_bTimestamps = 0;
        chat->m_bRedraw = 1;
        if (Config()) Config()->SetIntValue("timestamp", 0, 0);
    }
}

// 0x10068020
void __cdecl AudioMsg(const char*) {
    if (Config()->GetIntValue("audiomsgoff") == 1) {
        Config()->SetIntValue("audiomsgoff", 0, 0);
        if (Chat()) Chat()->AddDebugMessage("Audio messages: On");
    } else {
        Config()->SetIntValue("audiomsgoff", 1, 0);
        if (Chat()) Chat()->AddDebugMessage("Audio messages: Off");
    }
}

// 0x10068090
void __cdecl LogUrls(const char*) {
    if (Config()->GetIntValue("logurls") == 1) {
        Config()->SetIntValue("logurls", 0, 0);
        if (Chat()) Chat()->AddDebugMessage("URL messages: Off");
    } else {
        Config()->SetIntValue("logurls", 1, 0);
        if (Chat()) Chat()->AddDebugMessage("URL messages: On");
    }
}

// 0x10068100
void __cdecl HudScaleFix(const char*) {
    uint8_t& fix = samp::Var<uint8_t>(0x10117478);
    if (fix) {
        fix = 0;
        Config()->SetIntValue("nohudscalefix", 1, 0);
    } else {
        fix = 1;
        Config()->SetIntValue("nohudscalefix", 0, 0);
    }
}

// 0x10068140: GTA streaming memory.
void __cdecl Mem(const char*) {
    Chat()->AddInfoMessage("Memory: %u", *reinterpret_cast<uint32_t*>(0x008A5A80));
}

// 0x10068160
void __cdecl FpsLimit(const char* params) {
    if (!*params) return;
    uint32_t n = static_cast<uint32_t>(std::atol(params));
    if (n > 19 && n < 91) {
        samp::Thiscall<void>(0x100A04A0, samp::pGame(), n);   // CGame::SetFrameLimit [~]
        if (Config()) Config()->SetIntValue("fpslimit", static_cast<int>(n), 0);
        Chat()->AddDebugMessage("-> Frame Limiter: %u", n);
        return;
    }
    Chat()->AddDebugMessage("-> Frame Limiter: valid amounts are 20-90", n);
}

// 0x100681F0
void __cdecl HeadMove(const char*) {
    CGame* g = samp::pGame();
    if (!g) return;
    int& enabled = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(g) + 0x59);
    if (enabled) {
        enabled = 0;
        if (Config()) Config()->SetIntValue("disableheadmove", 1, 0);
        Chat()->AddDebugMessage("-> Head movements disabled");
        return;
    }
    enabled = 1;
    if (Config()) Config()->SetIntValue("disableheadmove", 0, 0);
    Chat()->AddDebugMessage("-> Head movements enabled");
}

// 0x10068280
void __cdecl CmpStat(const char*) {}

// 0x10068290: /save [comment]: writes an AddStaticVehicle/AddPlayerClass line to savedpositions.txt.
void __cdecl Save(const char* comment) {
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    char path[0x104];
    std::sprintf(path, "%s\\savedpositions.txt", UserFilesDir());
    FILE* f = std::fopen(path, "a");
    if (!f) {
        Chat()->AddInfoMessage("I can't open the savepositions.txt file for append.");
        return;
    }
    float heading;
    if (ped->Unk_100AB5E0()) {
        uint8_t* veh = static_cast<uint8_t*>(ped->GetGtaVehicle());
        game::orig::ScriptCommand(kCmd_GetCarHeading, game::orig::GetVehicleRef(veh), &heading);
        uint8_t* m = GtaMatrix(veh);
        std::fprintf(f, "AddStaticVehicle(%u,%.4f,%.4f,%.4f,%.4f,%u,%u); // %s\n",
                     static_cast<unsigned>(*reinterpret_cast<uint16_t*>(veh + 0x22)), MatrixF(m, 0x30), MatrixF(m, 0x34),
                     MatrixF(m, 0x38), heading, static_cast<unsigned>(veh[0x434]), static_cast<unsigned>(veh[0x435]), comment);
        std::fclose(f);
        Chat()->AddDebugMessage("-> InCar position saved");
        return;
    }
    void* gtaPed = ped->m_pPed;
    game::orig::ScriptCommand(kCmd_GetCharHeading, ped->GtaHandle(), &heading);
    uint8_t* m = GtaMatrix(gtaPed);
    std::fprintf(f, "AddPlayerClass(%u,%.4f,%.4f,%.4f,%.4f,0,0,0,0,0,0); // %s\n",
                 static_cast<unsigned>(ped->GetModelIndex()), MatrixF(m, 0x30), MatrixF(m, 0x34), MatrixF(m, 0x38), heading, comment);
    std::fclose(f);
    Chat()->AddDebugMessage("-> OnFoot position saved");
}

// 0x10068410: /rs [comment]: raw coordinates (for a vehicle, rawvehicles.txt in the game folder).
void __cdecl RawSave(const char* comment) {
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    float heading;
    if (ped->Unk_100AB5E0()) {
        if (FILE* f = std::fopen("rawvehicles.txt", "a")) {
            uint8_t* veh = static_cast<uint8_t*>(ped->GetGtaVehicle());
            game::orig::ScriptCommand(kCmd_GetCarHeading, game::orig::GetVehicleRef(veh), &heading);
            uint8_t* m = GtaMatrix(veh);
            std::fprintf(f, "%u,%.4f,%.4f,%.4f,%.4f,%u,%u ; %s\n", static_cast<unsigned>(*reinterpret_cast<uint16_t*>(veh + 0x22)),
                         MatrixF(m, 0x30), MatrixF(m, 0x34), MatrixF(m, 0x38), heading,
                         static_cast<unsigned>(veh[0x434]), static_cast<unsigned>(veh[0x435]), comment);
            std::fclose(f);
            Chat()->AddInfoMessage("-> InCar pos saved");
            return;
        }
    } else {
        void* gtaPed = ped->m_pPed;
        game::orig::ScriptCommand(kCmd_GetCharHeading, ped->GtaHandle(), &heading);
        char path[0x104];
        std::sprintf(path, "%s\\rawpositions.txt", UserFilesDir());
        if (FILE* f = std::fopen(path, "a")) {
            uint8_t* m = GtaMatrix(gtaPed);
            std::fprintf(f, "%.4f,%.4f,%.4f,%.4f ; %s\n", MatrixF(m, 0x30), MatrixF(m, 0x34), MatrixF(m, 0x38), heading, comment);
            std::fclose(f);
            Chat()->AddInfoMessage("-> OnFoot pos saved");
            return;
        }
    }
    Chat()->AddInfoMessage("I can't open the rawvehicles.txt file for append.");
}

namespace {
bool DebugCommands() { return samp::Var<int>(samp::addr::bDebugCommands) != 0; }
}

// 0x10068590
void __cdecl PlayerSkin(const char* params) {
    if (!DebugCommands()) return;
    if (!*params) {
        Chat()->AddInfoMessage("Usage: player_skin (skin number).");
        return;
    }
    long skin = std::atol(params);
    if (samp::pGame()->Unk_100A0220()) {
        if (CPlayerPed* ped = samp::pGame()->FindPlayerPed()) ped->SetModelIndex(skin);
    }
}

// 0x10068600: a vehicle 5 m from the player.
void __cdecl Vehicle(const char* params) {
    if (!DebugCommands()) return;
    if (!*params) {
        Chat()->AddInfoMessage("Usage: /v (vehicle id).");
        return;
    }
    long model = std::atol(params);
    if (!samp::pGame()->Unk_100A0220()) {
        Chat()->AddInfoMessage("game not loaded.");
        return;
    }
    samp::Thiscall<void>(0x100A0230, samp::pGame(), model, 2);   // request the model
    samp::Thiscall<void>(0x100A0250, samp::pGame());              // load what was requested
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    if (!ped) {
        Chat()->AddInfoMessage("I couldn't find the player actor.");
        return;
    }
    MATRIX4X4 m;
    ped->GetMatrix(&m);
    char name[9] = {};
    std::sprintf(name, "TYPE_%d", static_cast<int>(model));
    CVehicle* veh = samp::pGame()->NewVehicle(model, m.pos.X - 5.0f, m.pos.Y - 5.0f, m.pos.Z + 1.0f, 0.0f, 0);
    dx::VCall<void, 0x04>(veh);   // [~] add to the world
}

// 0x10068740
void __cdecl VehicleSelect(const char*) {
    if (DebugCommands()) samp::Cdecl<void>(0x1009D990, 0, 0, 10);
}

// 0x10068760
void __cdecl SetWeather(const char* params) {
    if (!*params) {
        Chat()->AddInfoMessage("Usage: set_weather (weather number)");
        return;
    }
    samp::pGame()->Unk_100A0430(std::atol(params));
}

// 0x100687B0
void __cdecl SetTime(const char* params) {
    if (!*params) {
        Chat()->AddInfoMessage("Usage: set_time (hour) (minute)");
        return;
    }
    int hour = 0, minute = 0;
    std::sscanf(params, "%d%d", &hour, &minute);
    if (hour >= 0 && hour < 24 && minute >= 0 && minute < 60) {
        samp::pGame()->SetWorldTime(hour, minute);
        return;
    }
    Chat()->AddInfoMessage("Invalid Time. Use /set_time (hour 0-23) (minute 0-59)");
}

// 0x10068860
void __cdecl Interior(const char*) {
    uint32_t interior;
    game::orig::ScriptCommand(kCmd_GetActiveInterior, &interior);
    Chat()->AddInfoMessage("Current Interior: %u", interior);
}

// 0x10068890
void __cdecl ToggleObjectLight(const char*) {
    int& v = samp::Var<int>(0x101166A8);
    v = v == 0;
}

// 0x100688B0
void __cdecl ToggleDl(const char*) {
    uint8_t& v = samp::Var<uint8_t>(0x1026E900);
    v = v == 0;
}

// 0x100688C0 — ID_RCON_COMMAND (201).
void __cdecl Rcon(const char* params) {
    if (!params || !samp::pNetGame()) return;
    BitStream bs;
    uint8_t id = 201;
    bs.Write(id);
    int len = static_cast<int>(std::strlen(params));
    bs.Write(len);
    bs.Write(params, len);
    samp::pNetGame()->m_pRakClient->Send(&bs, raknet::HIGH_PRIORITY, raknet::RELIABLE, 0);
}
} // namespace cmd

void InjectInputHooks() {
    RH_FN("RegisterCommands", 0x100689A0, &RegisterCommands);
    RH_METHOD("CInput::CInput",             0x10068C60, &CInput::Construct);
    RH_METHOD("CInput::Open",               0x10068D10, &CInput::Open);
    RH_METHOD("CInput::Close",              0x10068E10, &CInput::Close);
    RH_METHOD("CInput::AddToHistory",       0x10068E60, &CInput::AddToHistory);
    RH_METHOD("CInput::HistoryUp",          0x10068EC0, &CInput::HistoryUp);
    RH_METHOD("CInput::HistoryDown",        0x10068F30, &CInput::HistoryDown);
    RH_METHOD("CInput::Unk_10068F80",       0x10068F80, &CInput::Unk_10068F80);
    RH_METHOD("CInput::GetCommandHandler",  0x10068FA0, &CInput::GetCommandHandler);
    RH_METHOD("CInput::SetDefaultCommand",  0x10068FF0, &CInput::SetDefaultCommand);
    RH_METHOD("CInput::AddCommand",         0x10069000, &CInput::AddCommand);
    RH_METHOD("CInput::Unk_100690A0",       0x100690A0, &CInput::Unk_100690A0);
    RH_METHOD("CInput::CreateEditBox",      0x100690D0, &CInput::CreateEditBox);
    RH_METHOD("CInput::SendServerCommand",  0x10069190, &CInput::SendServerCommand);
    RH_METHOD("CInput::ProcessInput",       0x10069260, &CInput::ProcessInput);

    RH_FN("Cmd::default",       0x10067D60, &cmd::Default);
    RH_FN("Cmd::quit",          0x10068270, &cmd::Quit);
    RH_FN("Cmd::testdw",        0x10067D90, &cmd::TestDeathWindow);
    RH_FN("Cmd::ctd",           0x10067E70, &cmd::ToggleCameraTargetDebug);
    RH_FN("Cmd::pagesize",      0x10067E80, &cmd::PageSize);
    RH_FN("Cmd::fontsize",      0x10067F00, &cmd::FontSize);
    RH_FN("Cmd::nametagstatus", 0x10067FB0, &cmd::NametagStatus);
    RH_FN("Cmd::timestamp",     0x10067FC0, &cmd::Timestamp);
    RH_FN("Cmd::audiomsg",      0x10068020, &cmd::AudioMsg);
    RH_FN("Cmd::logurls",       0x10068090, &cmd::LogUrls);
    RH_FN("Cmd::hudscalefix",   0x10068100, &cmd::HudScaleFix);
    RH_FN("Cmd::mem",           0x10068140, &cmd::Mem);
    RH_FN("Cmd::fpslimit",      0x10068160, &cmd::FpsLimit);
    RH_FN("Cmd::headmove",      0x100681F0, &cmd::HeadMove);
    RH_FN("Cmd::cmpstat",       0x10068280, &cmd::CmpStat);
    RH_FN("Cmd::save",          0x10068290, &cmd::Save);
    RH_FN("Cmd::rs",            0x10068410, &cmd::RawSave);
    RH_FN("Cmd::player_skin",   0x10068590, &cmd::PlayerSkin);
    RH_FN("Cmd::vehicle",       0x10068600, &cmd::Vehicle);
    RH_FN("Cmd::vsel",          0x10068740, &cmd::VehicleSelect);
    RH_FN("Cmd::set_weather",   0x10068760, &cmd::SetWeather);
    RH_FN("Cmd::set_time",      0x100687B0, &cmd::SetTime);
    RH_FN("Cmd::interior",      0x10068860, &cmd::Interior);
    RH_FN("Cmd::togobjlight",   0x10068890, &cmd::ToggleObjectLight);
    RH_FN("Cmd::dl",            0x100688B0, &cmd::ToggleDl);
    RH_FN("Cmd::rcon",          0x100688C0, &cmd::Rcon);
}

// 0x100689A0
void __cdecl RegisterCommands() {
    using namespace cmd::orig;
    CInput* in = samp::pInput();
    auto add = [&](const char* name, uintptr_t proc) { samp::pInput()->AddCommand(name, Orig(proc)); };

    in->SetDefaultCommand(Orig(default_));
    add("quit", quit);
    add("q", quit);
    add("save", save);
    add("rs", rs);
    add("rcon", rcon);
    add("mem", mem);
    add("fpslimit", fpslimit);
    add("pagesize", pagesize);
    add("fontsize", fontsize);
    add("nametagstatus", nametagstatus);
    add("timestamp", timestamp);
    add("headmove", headmove);
    add("hudscalefix", hudscalefix);
    add("testdw", testdw);
    if (samp::Var<int>(samp::addr::bDebugCommands)) {
        add("vsel", vsel);
        add("v", vehicle);
        add("vehicle", vehicle);
        add("player_skin", player_skin);
        add("set_weather", set_weather);
        add("set_time", set_time);
    }
    add("interior", interior);
    add("togobjlight", togobjlight);
    add("cmpstat", cmpstat);
    add("dl", dl);
    add("ctd", ctd);
    add("audiomsg", audiomsg);
    add("logurls", logurls);
}
