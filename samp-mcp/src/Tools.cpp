// MCP tools. Everything that touches game objects runs on the main thread between frames.
#include "Game.h"
#include "Server.h"
#include "Globals.h"
#include "gui/CChat.h"
#include "gui/CDialog.h"
#include "gui/CInput.h"
#include "net/CLocalPlayer.h"
#include "net/CNetGame.h"
#include <algorithm>
#include <cstring>
#include <fstream>
#include <map>

using namespace game_link;

namespace {
// ---- arguments ----

const std::string* Text(const Json& a, const char* key) {
    const Json* v = a.Find(key);
    if (v && v->type != Json::Null && v->type != Json::String) throw ToolError(std::string(key) + " must be a string");
    return v && v->type == Json::String ? &v->text : nullptr;
}
const std::string& NeedText(const Json& a, const char* key) {
    const std::string* v = Text(a, key);
    if (!v) throw ToolError(std::string(key) + " is required");
    return *v;
}
int Int(const Json& a, const char* key, int fallback, int low, int high) {
    const Json* v = a.Find(key);
    if (!v || v->type == Json::Null) return fallback;
    if (v->type != Json::Number) throw ToolError(std::string(key) + " must be a number");
    return static_cast<int>(std::clamp(v->number, static_cast<double>(low), static_cast<double>(high)));
}
bool Flag(const Json& a, const char* key, bool fallback) {
    const Json* v = a.Find(key);
    if (!v || v->type == Json::Null) return fallback;
    if (v->type != Json::Bool) throw ToolError(std::string(key) + " must be a boolean");
    return v->number != 0;
}
std::string Hex(uint32_t v) { char b[16]; std::snprintf(b, sizeof b, "0x%08X", v); return b; }

// ---- state ----

const char* StateName(int s) {
    switch (s) {
    case GAMESTATE_WAIT_CONNECT: return "wait_connect";
    case GAMESTATE_CONNECTING: return "connecting";
    case GAMESTATE_CONNECTED: return "connected";
    case GAMESTATE_AWAIT_JOIN: return "await_join";
    case GAMESTATE_RESTARTING: return "restarting";
    }
    return "unknown";
}
CPlayerPool* Players() {
    CNetGame* net = samp::pNetGame();
    return net && net->m_pPools ? net->m_pPools->m_pPlayer : nullptr;
}
CLocalPlayer* LocalPlayer() {
    CPlayerPool* pool = Players();
    return pool ? pool->m_pLocalPlayer : nullptr;
}
Json DialogJson(bool withText) {
    CDialog* d = samp::pDialog();
    if (!d || !d->m_bIsActive) return {};
    static const char* const styles[] = {"msgbox", "input", "list", "password", "tablist", "tablist_headers"};
    Json j = Json::MakeObject({{"id", d->m_nID}, {"style", d->m_nStyle >= 0 && d->m_nStyle < 6 ? styles[d->m_nStyle] : "unknown"},
                               {"caption", ToUtf8(d->m_szCaption, sizeof d->m_szCaption)}, {"serverside", d->m_bServerside != 0}});
    if (withText && d->m_pText) j.Set("text", ToUtf8(d->m_pText, 4096));
    return j;
}

Json PlayerJson() {   // GTA ped: gta_sa.exe 1.0 US addresses
    const auto ped = Peek<uintptr_t>(0xB6F5F0);
    if (!ped) return {};
    const auto matrix = Peek<uintptr_t>(ped + 0x14);
    struct { float x, y, z; } pos{};
    if (!Read(matrix ? matrix + 0x30 : ped + 4, &pos, sizeof pos)) return {};
    Json position = Json::MakeArray();
    for (const float v : {pos.x, pos.y, pos.z}) position.Push(std::round(v * 1000.0) / 1000.0);
    return Json::MakeObject({{"position", position}, {"health", Peek<float>(ped + 0x540)}, {"armour", Peek<float>(ped + 0x548)}, {"money", Peek<int>(0xB7CE50)}});
}

Json Status() {
    const HWND wnd = Window();
    Json j = Json::MakeObject({{"pid", static_cast<uint32_t>(GetCurrentProcessId())}, {"folder", ToUtf8(GameFolder().c_str())}, {"window", wnd != nullptr},
                               {"foreground", wnd && GetForegroundWindow() == wnd}, {"minimized", wnd && IsIconic(wnd)},
                               {"samp_loaded", GetModuleHandleA("samp.dll") != nullptr}, {"samp_r3", SampReady()},
                               {"samp_re_loaded", GetModuleHandleA("samp-re.asi") != nullptr}});
    if (samp::g_base) j.Set("samp_base", Hex(samp::g_base));
    if (!wnd) return j;
    uint32_t frame = 0;
    const ULONGLONG start = GetTickCount64();
    try {
        OnMainThread([&] {
            frame = Peek<uint32_t>(0xB7CB4C);   // CTimer::m_FrameCounter
            j.Set("player", PlayerJson());
            if (!SampReady()) return;
            CNetGame* net = samp::pNetGame();
            if (!net) { j.Set("network", Json()); return; }
            j.Set("network", Json::MakeObject({{"state", StateName(net->m_nGameState)}, {"address", ToUtf8(net->m_szHostAddress, sizeof net->m_szHostAddress) + ":" + std::to_string(net->m_nPort)},
                                               {"hostname", ToUtf8(net->m_szHostname, sizeof net->m_szHostname)}}));
            if (CPlayerPool* pool = Players()) {
                int count = 1;
                for (const int used : pool->m_bNotEmpty) count += used == 1;
                j.Set("local_id", static_cast<int>(pool->m_localPlayerId)).Set("name", ToUtf8(pool->m_localPlayerName.c_str(), 64)).Set("players", count);
            }
            if (const CLocalPlayer* me = LocalPlayer())
                j.Set("spawned", me->m_bIsActive != 0).Set("wasted", me->m_bIsWasted != 0).Set("class_selection", me->m_bClassSelectionActive != 0).Set("vehicle", me->m_nCurrentVehicle == 0xFFFF ? Json() : Json(static_cast<int>(me->m_nCurrentVehicle)));
            j.Set("dialog", DialogJson(false)).Set("chat_input_open", samp::pInput() && samp::pInput()->m_bEnabled);
        });
        Sleep(300);
        uint32_t now = 0;
        OnMainThread([&] { now = Peek<uint32_t>(0xB7CB4C); });
        j.Set("frame", now).Set("fps", std::round((now - frame) * 1000.0 / static_cast<double>(std::max<ULONGLONG>(1, GetTickCount64() - start))));
        j.Set("main_thread", "ok");
    } catch (const ToolError& e) {
        j.Set("main_thread", e.what());
    }
    return j;
}

// ---- chat ----

Json ChatJson(int limit, const std::string& filter) {
    RequireSamp();
    Json lines = Json::MakeArray();
    OnMainThread([&] {
        const CChat* chat = samp::pChat();
        if (!chat) throw ToolError("the chat does not exist yet");
        std::vector<Json> found;
        for (int i = MAX_CHAT_MESSAGES - 1; i >= 0 && static_cast<int>(found.size()) < limit; --i) {
            const ChatEntry& e = chat->m_entries[i];
            if (e.m_nType == CHAT_TYPE_NONE) continue;
            const std::string prefix = ToUtf8(e.m_szPrefix, sizeof e.m_szPrefix), text = ToUtf8(e.m_szText, sizeof e.m_szText);
            if (!filter.empty() && (prefix + " " + text).find(filter) == std::string::npos) continue;
            const __time32_t stamp = e.m_time;
            char time[16]{};
            if (const tm* t = _localtime32(&stamp)) std::strftime(time, sizeof time, "%H:%M:%S", t);
            Json line = Json::MakeObject({{"time", time}, {"text", text}, {"color", Hex(e.m_textColor)}});
            if (!prefix.empty()) line.Set("from", prefix);
            found.push_back(std::move(line));
        }
        for (auto it = found.rbegin(); it != found.rend(); ++it) lines.Push(std::move(*it));
    });
    return lines;
}

// Like CInput::ProcessInput, but without the input box: a client command, a server command or a chat message.
void SendChat(const std::string& utf8) {
    RequireSamp();
    const std::string text = FromUtf8(utf8);
    if (text.empty() || text.size() > MAX_CMD_INPUT) throw ToolError("text must be 1..128 characters");
    if (text.find_first_of("\r\n") != std::string::npos) throw ToolError("text must be a single line");
    OnMainThread([&text] {
        CInput* input = samp::pInput();
        if (!input) throw ToolError("the chat input does not exist yet");
        char buffer[MAX_CMD_INPUT + 1]{};
        std::memcpy(buffer, text.data(), text.size());
        if (buffer[0] != '/') {
            if (!input->m_defaultCommand) throw ToolError("no chat handler");
            return input->m_defaultCommand(buffer);
        }
        const size_t space = text.find(' ');
        const std::string name = text.substr(1, space == std::string::npos ? space : space - 1);
        for (int i = 0; i < std::min(input->m_nCommandCount, MAX_CLIENT_CMDS); ++i)
            if (!_stricmp(name.c_str(), input->m_commandNames[i])) return input->m_commandProcs[i](space == std::string::npos ? buffer + text.size() : buffer + space + 1);
        if (!samp::pNetGame()) throw ToolError("not connected and no such client command");
        samp::Thiscall<void>(0x10069190, input, static_cast<const char*>(buffer));   // CInput::SendServerCommand
    });
}

Json Respond(const Json& a) {
    RequireSamp();
    const bool accept = Flag(a, "accept", true);
    const int item = Int(a, "item", -1, -1, 100000);
    const std::string* input = Text(a, "input");
    const std::string text = input ? FromUtf8(*input) : std::string();
    Json closed;
    OnMainThread([&] {
        CDialog* d = samp::pDialog();
        if (!d || !d->m_bIsActive) throw ToolError("no dialog is open");
        closed = DialogJson(false);
        const bool list = d->m_nStyle == 2 || d->m_nStyle == 4 || d->m_nStyle == 5, edit = d->m_nStyle == 1 || d->m_nStyle == 3;
        if (item >= 0 && !list) throw ToolError("this dialog has no list");
        if (input && !edit) throw ToolError("this dialog has no input field");
        if (item >= 0) {
            samp::Thiscall<void>(0x1008A2E0, d->m_pListBox, item);   // CDXUTListBox::SelectItem
            if (samp::Thiscall<int>(0x10088760, d->m_pListBox, -1) != item) throw ToolError("no such list item");
        }
        if (input) samp::Thiscall<void>(0x10084E70, d->m_pEditBox, text.c_str(), false);   // CDXUTEditBox::SetText
        samp::Thiscall<void>(0x1006FF40, d, static_cast<uint8_t>(accept));   // CDialog::Close
    });
    return Json::MakeObject({{"answered", closed}, {"accept", accept}});
}

Json PlayersJson() {
    RequireSamp();
    Json list = Json::MakeArray();
    OnMainThread([&] {
        CPlayerPool* pool = Players();
        if (!pool) throw ToolError("not connected");
        list.Push(Json::MakeObject({{"id", static_cast<int>(pool->m_localPlayerId)}, {"name", ToUtf8(pool->m_localPlayerName.c_str(), 64)}, {"score", pool->m_nLocalScore}, {"ping", pool->m_nLocalPing}, {"local", true}}));
        for (int i = 0; i < static_cast<int>(std::size(pool->m_pObject)); ++i) {
            const CPlayerInfo* p = pool->m_bNotEmpty[i] == 1 ? pool->m_pObject[i] : nullptr;
            if (p) list.Push(Json::MakeObject({{"id", i}, {"name", ToUtf8(p->m_szNick.c_str(), 64)}, {"score", p->m_nScore}, {"ping", p->m_nPing}, {"npc", p->m_bIsNPC != 0}}));
        }
    });
    return list;
}

// ---- input: messages go only to the game window, other programs aren't touched ----

HWND NeedWindow() {
    const HWND wnd = Window();
    if (!wnd) throw ToolError("the game window does not exist yet");
    return wnd;
}
UINT KeyCode(std::string key) {
    std::ranges::transform(key, key.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    static const std::map<std::string, UINT> names = {
        {"ENTER", VK_RETURN}, {"ESC", VK_ESCAPE}, {"TAB", VK_TAB}, {"SPACE", VK_SPACE}, {"SHIFT", VK_SHIFT}, {"CTRL", VK_CONTROL}, {"BACKSPACE", VK_BACK}, {"DELETE", VK_DELETE},
        {"UP", VK_UP}, {"DOWN", VK_DOWN}, {"LEFT", VK_LEFT}, {"RIGHT", VK_RIGHT}, {"PAGEUP", VK_PRIOR}, {"PAGEDOWN", VK_NEXT}, {"HOME", VK_HOME}, {"END", VK_END}, {"INSERT", VK_INSERT}};
    if (key.size() == 1 && std::isalnum(static_cast<unsigned char>(key[0]))) return static_cast<UINT>(key[0]);
    if (const auto it = names.find(key); it != names.end()) return it->second;
    int n = 0;
    if (key.size() > 1 && key[0] == 'F' && std::from_chars(key.data() + 1, key.data() + key.size(), n).ptr == key.data() + key.size() && n >= 1 && n <= 12) return static_cast<UINT>(VK_F1 + n - 1);
    throw ToolError("unknown key " + key + "; use A-Z, 0-9, F1-F12, ENTER, ESC, TAB, SPACE, SHIFT, CTRL, BACKSPACE, DELETE, INSERT, arrows, PAGEUP, PAGEDOWN, HOME, END");
}
void PressKey(const Json& a) {
    const UINT key = KeyCode(NeedText(a, "key"));
    const int hold = Int(a, "hold_ms", 60, 10, 10000), count = Int(a, "count", 1, 1, 50);
    const HWND wnd = NeedWindow();
    const bool extended = (key >= VK_PRIOR && key <= VK_DOWN) || key == VK_INSERT || key == VK_DELETE;
    if (Flag(a, "physical", false)) {   // a real key press: GetAsyncKeyState and GTA's controls see it, so the game window has to be in front
        const auto send = [&](DWORD flags) {
            INPUT in{};
            in.type = INPUT_KEYBOARD;
            in.ki.wVk = static_cast<WORD>(key);
            in.ki.wScan = static_cast<WORD>(MapVirtualKeyA(key, MAPVK_VK_TO_VSC));
            in.ki.dwFlags = flags | (extended ? KEYEVENTF_EXTENDEDKEY : 0);
            return SendInput(1, &in, sizeof in) == 1;
        };
        for (int i = 0; i < count; ++i) {
            if (GetForegroundWindow() != wnd) throw ToolError("the game window is not in the foreground, a physical key would go to another program");
            if (!send(0)) throw ToolError("SendInput failed");
            for (int t = 0; t < hold && GetForegroundWindow() == wnd; t += 10) Sleep(10);
            send(KEYEVENTF_KEYUP);
            Sleep(40);
        }
        return;
    }
    const LPARAM down = 1 | static_cast<LPARAM>(MapVirtualKeyA(key, MAPVK_VK_TO_VSC)) << 16 | static_cast<LPARAM>(extended) << 24;
    for (int i = 0; i < count; ++i) {
        PostMessageA(wnd, WM_KEYDOWN, key, down);
        Sleep(static_cast<DWORD>(hold));
        PostMessageA(wnd, WM_KEYUP, key, down | static_cast<LPARAM>(0xC0000000));
        Sleep(40);
    }
}
void TypeText(const Json& a) {
    const HWND wnd = NeedWindow();
    for (const char c : FromUtf8(NeedText(a, "text"))) {
        PostMessageA(wnd, WM_CHAR, static_cast<unsigned char>(c), 1);
        Sleep(5);
    }
}
void Click(const Json& a) {
    const HWND wnd = NeedWindow();
    if (!a.Find("x") || !a.Find("y")) throw ToolError("x and y are required");
    RECT r{};
    GetClientRect(wnd, &r);
    const int x = Int(a, "x", 0, -100000, 100000), y = Int(a, "y", 0, -100000, 100000);
    if (x < 0 || y < 0 || x >= r.right || y >= r.bottom) throw ToolError("the point is outside of the " + std::to_string(r.right) + "x" + std::to_string(r.bottom) + " client area");
    const bool right = Flag(a, "right", false);
    const LPARAM at = MAKELPARAM(x, y);
    PostMessageA(wnd, WM_MOUSEMOVE, 0, at);
    Sleep(60);
    PostMessageA(wnd, right ? WM_RBUTTONDOWN : WM_LBUTTONDOWN, right ? MK_RBUTTON : MK_LBUTTON, at);
    Sleep(60);
    PostMessageA(wnd, right ? WM_RBUTTONUP : WM_LBUTTONUP, 0, at);
}

// ---- waiting ----

Json WaitFor(const Json& a) {
    const std::string condition = NeedText(a, "condition");
    const std::string* text = Text(a, "text");
    const int timeout = Int(a, "timeout_ms", 30000, 0, 120000);
    static const char* const known[] = {"samp", "connected", "class_selection", "spawned", "dialog", "chat"};
    if (std::ranges::find(known, condition) == std::end(known)) throw ToolError("condition must be samp, connected, class_selection, spawned, dialog or chat");
    if (condition == "chat" && (!text || text->empty())) throw ToolError("text is required for condition chat");
    // For the chat, only lines that appeared after the call count.
    const auto matches = [&] {
        int n = 0;
        for (auto& line : ChatJson(MAX_CHAT_MESSAGES, *text).items) n += line.type == Json::Object;
        return n;
    };
    int before = -1;
    std::string last = "not reached";
    const ULONGLONG start = GetTickCount64();
    for (;;) {
        bool ok = false;
        try {
            if (condition == "samp") ok = SampReady();
            else if (condition == "chat") {
                const int n = matches();
                if (before < 0) before = Flag(a, "include_old", false) ? 0 : n;
                ok = n > before;
            } else if (SampReady()) {
                OnMainThread([&] {
                    const CLocalPlayer* me = LocalPlayer();
                    const CDialog* d = samp::pDialog();
                    if (condition == "connected") ok = samp::pNetGame() && samp::pNetGame()->m_nGameState == GAMESTATE_CONNECTED;
                    else if (condition == "spawned") ok = me && me->m_bIsActive;
                    else if (condition == "class_selection") ok = me && me->m_bClassSelectionActive;
                    else ok = d && d->m_bIsActive && (!text || ToUtf8(d->m_szCaption, sizeof d->m_szCaption).find(*text) != std::string::npos);
                }, 2000);
            }
            last = "not reached";
        } catch (const ToolError& e) {   // the main thread may be silent while the game loads
            last = e.what();
        }
        const int elapsed = static_cast<int>(GetTickCount64() - start);
        if (ok) return Json::MakeObject({{"reached", true}, {"elapsed_ms", elapsed}});
        if (elapsed >= timeout) return Json::MakeObject({{"reached", false}, {"elapsed_ms", elapsed}, {"reason", last}});
        Sleep(100);
    }
}

// ---- memory, logs ----

Json ReadMemory(const Json& a) {
    uint32_t address = 0;
    const auto parse = [](const std::string& s) {
        const size_t skip = s.starts_with("0x") || s.starts_with("0X") ? 2 : 0;
        uint32_t v = 0;
        if (s.size() == skip || std::from_chars(s.data() + skip, s.data() + s.size(), v, 16).ptr != s.data() + s.size()) throw ToolError("bad hex number " + s);
        return v;
    };
    address = parse(NeedText(a, "address"));
    if (address - samp::kOrigImageBase < samp::kOrigImageSize && !Flag(a, "raw", false)) {   // an address from Ghidra
        RequireSamp();
        address = static_cast<uint32_t>(samp::VA(address));
    }
    if (const Json* offsets = a.Find("offsets"))
        for (auto& o : offsets->items) {
            if (o.type != Json::String) throw ToolError("offsets must be hex strings");
            uint32_t next = 0;
            if (!Read(address, &next, 4)) throw ToolError("cannot read a pointer at " + Hex(address));
            address = next + parse(o.text);
        }
    std::string data(static_cast<size_t>(Int(a, "size", 64, 1, 4096)), 0);
    if (!Read(address, data.data(), data.size())) throw ToolError("cannot read " + std::to_string(data.size()) + " bytes at " + Hex(address));
    std::string hex, dwords;
    char b[16];
    for (const char c : data) { std::snprintf(b, sizeof b, "%02X ", static_cast<unsigned char>(c)); hex += b; }
    Json j = Json::MakeObject({{"address", Hex(address)}, {"hex", hex}, {"text", ToUtf8(data.data(), data.size())}});
    Json floats = Json::MakeArray(), words = Json::MakeArray();
    for (size_t i = 0; i + 4 <= std::min<size_t>(data.size(), 256); i += 4) {
        uint32_t w;
        float f;
        std::memcpy(&w, &data[i], 4);
        std::memcpy(&f, &data[i], 4);
        words.Push(Hex(w));
        floats.Push(static_cast<double>(f));
    }
    return j.Set("dwords", words).Set("floats", floats);
}

Json LogTail(const Json& a) {
    const std::string* which = Text(a, "file");
    const std::string name = which ? *which : "samp-re";
    std::string path;
    if (name == "samp-re" || name == "samp-mcp") path = GameFolder() + name + ".log";
    else if (name == "chatlog") {
        RequireSamp();
        OnMainThread([&] { if (const CChat* chat = samp::pChat()) path.assign(chat->m_szLogPath, strnlen(chat->m_szLogPath, sizeof chat->m_szLogPath)); });
    } else throw ToolError("file must be samp-re, samp-mcp or chatlog");
    std::ifstream file(path, std::ios::binary);
    if (!file) throw ToolError("cannot open " + ToUtf8(path.c_str()));
    file.seekg(0, std::ios::end);
    const auto size = static_cast<std::streamoff>(file.tellg());
    file.seekg(std::max<std::streamoff>(0, size - 65536));
    std::string data((std::istreambuf_iterator<char>(file)), {});
    size_t from = data.size();
    for (int lines = Int(a, "lines", 40, 1, 500) + 1; from > 0; --from)
        if (data[from - 1] == '\n' && from != data.size() && --lines == 0) break;
    data.erase(0, from);
    return Json::MakeObject({{"path", ToUtf8(path.c_str())}, {"text", name == "chatlog" ? ToUtf8(data.c_str()) : data}});
}

// ---- registry ----

std::string Base64(const std::string& s) {
    static const char abc[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    for (size_t i = 0; i < s.size(); i += 3) {
        uint32_t v = 0;
        for (size_t k = 0; k < 3; ++k) v = v << 8 | (i + k < s.size() ? static_cast<unsigned char>(s[i + k]) : 0);
        for (size_t k = 0; k < 4; ++k) out += i + k > s.size() ? '=' : abc[v >> (18 - 6 * k) & 63];
    }
    return out;
}
Json TextContent(std::string text) { return Json::MakeObject({{"type", "text"}, {"text", std::move(text)}}); }
Json Result(Json content, bool error = false) {
    Json list = Json::MakeArray();
    list.Push(std::move(content));
    return Json::MakeObject({{"content", list}, {"isError", error}});
}
Json Screenshot(const Json& a) {
    const std::string* path = Text(a, "path");
    const std::string* format = Text(a, "format");
    const bool png = format && *format == "png";
    int width = 0, height = 0;
    const std::string image = CaptureFrame(Int(a, "max_width", 1024, 64, 8192), png, width, height);
    const std::string size = std::to_string(width) + "x" + std::to_string(height);
    if (path) {
        if (GetFileAttributesA(FromUtf8(*path).c_str()) != INVALID_FILE_ATTRIBUTES) throw ToolError("the file already exists: " + *path);
        std::ofstream file(FromUtf8(*path), std::ios::binary);
        if (!file.write(image.data(), static_cast<std::streamsize>(image.size()))) throw ToolError("cannot write " + *path);
        return Result(TextContent(size + " saved to " + *path));
    }
    Json r = Result(Json::MakeObject({{"type", "image"}, {"data", Base64(image)}, {"mimeType", png ? "image/png" : "image/jpeg"}}));
    return r;
}

struct Tool {
    const char* name;
    const char* description;
    const char* schema;   // properties JSON Schema
    const char* required;
    bool readOnly;
    Json (*run)(const Json&);
};
Json Ok(const char* text) { return Json(text); }

const Tool kTools[] = {
    {"game_status", "State of the game: samp version, connection, local player, position, health, open dialog, fps, and whether the main thread responds.", "{}", "[]", true, [](const Json&) { return Status(); }},
    {"wait_for", "Wait until a condition holds: samp (dll loaded), connected, class_selection, spawned, dialog (text filters the caption) or chat (a new line containing text).",
     R"({"condition":{"type":"string","enum":["samp","connected","class_selection","spawned","dialog","chat"]},"text":{"type":"string"},"include_old":{"type":"boolean","description":"chat: also accept lines already present"},"timeout_ms":{"type":"integer","default":30000,"maximum":120000}})", R"(["condition"])", true, WaitFor},
    {"chat_read", "Last lines of the chat window, oldest first.", R"({"limit":{"type":"integer","default":20,"maximum":100},"filter":{"type":"string","description":"only lines containing this text"}})", "[]", true,
     [](const Json& a) { const std::string* f = Text(a, "filter"); return ChatJson(Int(a, "limit", 20, 1, MAX_CHAT_MESSAGES), f ? *f : ""); }},
    {"chat_send", "Send a chat message, or a client or server command when the text starts with '/'. Other players see messages. \"/q\" quits the game.", R"({"text":{"type":"string","maxLength":128}})", R"(["text"])", false,
     [](const Json& a) { SendChat(NeedText(a, "text")); return Ok("sent"); }},
    {"dialog_read", "The open SA-MP dialog with its full text, or null.", "{}", "[]", true, [](const Json&) { RequireSamp(); Json j; OnMainThread([&] { j = DialogJson(true); }); return j; }},
    {"dialog_respond", "Answer the open SA-MP dialog: accept is the first button, item selects a list row (from 0), input fills the text field.", R"({"accept":{"type":"boolean","default":true},"item":{"type":"integer"},"input":{"type":"string"}})", "[]", false, Respond},
    {"players", "Players on the server with id, name, score and ping.", "{}", "[]", true, [](const Json&) { return PlayersJson(); }},
    {"spawn", "Request spawn with the selected class, like Shift on the class selection screen.", "{}", "[]", false, [](const Json&) {
         RequireSamp();
         OnMainThread([] {
             CLocalPlayer* me = LocalPlayer();
             if (!me || !me->m_bClassSelectionActive) throw ToolError("the class selection screen is not open");
             samp::Thiscall<void>(0x10003ED0, me);   // CLocalPlayer::SendRequestSpawn
         });
         return Ok("requested");
     }},
    {"press_key", "Press a key in the game window (keyboard messages, does not touch other programs). F1, F5, F10 and GTA controls are polled: they need physical=true, which works only while the game is in the foreground.",
     R"({"key":{"type":"string","description":"A-Z, 0-9, F1-F12, ENTER, ESC, TAB, SPACE, SHIFT, CTRL, UP, DOWN, LEFT, RIGHT, PAGEUP, PAGEDOWN, HOME, END, BACKSPACE, DELETE, INSERT"},"hold_ms":{"type":"integer","default":60,"maximum":10000},"count":{"type":"integer","default":1,"maximum":50},"physical":{"type":"boolean","default":false}})", R"(["key"])", false,
     [](const Json& a) { PressKey(a); return Ok("pressed"); }},
    {"type_text", "Type text into the focused SA-MP input field.", R"({"text":{"type":"string"}})", R"(["text"])", false, [](const Json& a) { TypeText(a); return Ok("typed"); }},
    {"mouse_click", "Click a point of the game client area (dialogs, scoreboard). Coordinates are window pixels, not pixels of a scaled screenshot.", R"({"x":{"type":"integer"},"y":{"type":"integer"},"right":{"type":"boolean","default":false}})", R"(["x","y"])", false,
     [](const Json& a) { Click(a); return Ok("clicked"); }},
    {"screenshot", "The next frame with the SA-MP interface, as an image or saved to a new file.", R"({"max_width":{"type":"integer","default":1024},"format":{"type":"string","enum":["jpeg","png"],"default":"jpeg"},"path":{"type":"string","description":"absolute path; the file must not exist"}})", "[]", true, nullptr},
    {"read_memory", "Read process memory. Ghidra addresses 0x10000000-0x1027DFFF are translated to the loaded samp.dll unless raw is set; offsets follow a pointer chain.",
     R"({"address":{"type":"string","description":"hex"},"offsets":{"type":"array","items":{"type":"string"},"description":"hex; each step reads a pointer and adds the offset"},"size":{"type":"integer","default":64,"maximum":4096},"raw":{"type":"boolean","default":false}})", R"(["address"])", true, ReadMemory},
    {"log_tail", "End of samp-re.log, samp-mcp.log or chatlog.txt.", R"({"file":{"type":"string","enum":["samp-re","samp-mcp","chatlog"],"default":"samp-re"},"lines":{"type":"integer","default":40,"maximum":500}})", "[]", true, LogTail},
};
} // namespace

Json ListTools() {
    Json list = Json::MakeArray();
    for (const Tool& t : kTools)
        list.Push(Json::MakeObject({{"name", t.name}, {"description", t.description},
                                    {"inputSchema", Json::MakeObject({{"type", "object"}, {"properties", Json::Parse(t.schema)}, {"required", Json::Parse(t.required)}})},
                                    {"annotations", Json::MakeObject({{"readOnlyHint", t.readOnly}})}}));
    return list;
}

Json CallTool(const std::string& name, const Json& arguments) {
    for (const Tool& t : kTools) {
        if (name != t.name) continue;
        try {
            return t.run ? Result(TextContent(t.run(arguments).Dump())) : Screenshot(arguments);
        } catch (const std::exception& e) {
            return Result(TextContent(e.what()), true);
        }
    }
    return Result(TextContent("unknown tool " + name), true);
}
