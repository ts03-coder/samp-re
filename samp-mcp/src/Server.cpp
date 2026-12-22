// MCP over HTTP (Streamable HTTP without SSE): POST /mcp with JSON-RPC. Listens on 127.0.0.1 only.
// Requests from a browser are rejected: any Origin, a foreign Host, or anything but application/json.
#include <winsock2.h>
#include "Server.h"
#include "Game.h"
#include <algorithm>
#include <cctype>
#include <thread>

namespace {
constexpr int kFirstPort = 37777, kPorts = 10;   // the next port, in case the game is started twice
constexpr size_t kMaxRequest = 1 << 20;

Json Reply(const Json& id, const char* key, Json value) {
    return Json::MakeObject({{"jsonrpc", "2.0"}, {"id", id}, {key, std::move(value)}});
}
Json Error(const Json& id, int code, const std::string& message) {
    return Reply(id, "error", Json::MakeObject({{"code", code}, {"message", message}}));
}

// An empty string means a notification, which gets no response.
std::string HandleRpc(const std::string& body) {
    Json request;
    try {
        request = Json::Parse(body);
    } catch (const std::exception& e) {
        return Error({}, -32700, e.what()).Dump();
    }
    const Json* method = request.Find("method");
    const Json* id = request.Find("id");
    if (request.type != Json::Object || !method || method->type != Json::String) return Error({}, -32600, "not a JSON-RPC request").Dump();
    if (!id) return {};
    const Json none = Json::MakeObject();
    const Json* params = request.Find("params");
    if (!params) params = &none;
    try {
        if (method->text == "initialize") {
            const Json* wanted = params->Find("protocolVersion");
            const bool known = wanted && (wanted->text == "2025-03-26" || wanted->text == "2025-06-18" || wanted->text == "2025-11-25");
            return Reply(*id, "result", Json::MakeObject({
                {"protocolVersion", known ? wanted->text : std::string("2025-06-18")},
                {"capabilities", Json::MakeObject({{"tools", Json::MakeObject()}})},
                {"serverInfo", Json::MakeObject({{"name", "samp-mcp"}, {"version", "1.0.0"}})},
                {"instructions", "Controls the running GTA San Andreas / SA-MP 0.3.7-R3 client for testing samp-re. Start with game_status."},
            })).Dump();
        }
        if (method->text == "ping") return Reply(*id, "result", Json::MakeObject()).Dump();
        if (method->text == "tools/list") return Reply(*id, "result", Json::MakeObject({{"tools", ListTools()}})).Dump();
        if (method->text == "tools/call") {
            const Json* name = params->Find("name");
            const Json* arguments = params->Find("arguments");
            if (!name || name->type != Json::String) return Error(*id, -32602, "tool name is missing").Dump();
            return Reply(*id, "result", CallTool(name->text, arguments && arguments->type == Json::Object ? *arguments : none)).Dump();
        }
        return Error(*id, -32601, "unknown method " + method->text).Dump();
    } catch (const std::exception& e) {
        return Error(*id, -32603, e.what()).Dump();
    }
}

void Send(SOCKET s, const char* status, const std::string& body) {
    std::string out = std::string("HTTP/1.1 ") + status + "\r\nConnection: close\r\nContent-Length: " + std::to_string(body.size());
    if (!body.empty()) out += "\r\nContent-Type: application/json";
    out += "\r\n\r\n" + body;
    for (size_t at = 0; at < out.size();) {
        const int n = send(s, out.data() + at, static_cast<int>(out.size() - at), 0);
        if (n <= 0) return;
        at += static_cast<size_t>(n);
    }
}

std::string Lower(std::string s) {
    std::ranges::transform(s, s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}
// head is in lower case
std::string Header(const std::string& head, const std::string& name) {
    const size_t at = head.find("\r\n" + name + ":");
    if (at == std::string::npos) return {};
    size_t from = at + name.size() + 3;
    const size_t to = head.find("\r\n", from);
    while (from < to && head[from] == ' ') ++from;
    return head.substr(from, to - from);
}

void Serve(SOCKET s) {
    std::string data;
    char chunk[4096];
    size_t end;
    while ((end = data.find("\r\n\r\n")) == std::string::npos) {
        const int n = recv(s, chunk, sizeof chunk, 0);
        if (n <= 0 || data.size() > 0x4000) return;
        data.append(chunk, static_cast<size_t>(n));
    }
    const std::string head = Lower(data.substr(0, end + 2));
    std::string body = data.substr(end + 4);
    const std::string host = Header(head, "host");
    const std::string hostName = host.substr(0, host.find(':'));
    if (head.find("\r\norigin:") != std::string::npos || (hostName != "127.0.0.1" && hostName != "localhost")) return Send(s, "403 Forbidden", {});
    if (head.starts_with("delete /mcp ")) return Send(s, "200 OK", {});
    if (!head.starts_with("post /mcp ")) return Send(s, head.starts_with("get /mcp ") ? "405 Method Not Allowed" : "404 Not Found", {});
    if (!Header(head, "content-type").starts_with("application/json")) return Send(s, "415 Unsupported Media Type", {});
    const std::string lengthText = Header(head, "content-length");
    size_t length = 0;
    if (std::from_chars(lengthText.data(), lengthText.data() + lengthText.size(), length).ec != std::errc{}) return Send(s, "411 Length Required", {});
    if (length > kMaxRequest) return Send(s, "413 Content Too Large", {});
    if (Header(head, "expect") == "100-continue") send(s, "HTTP/1.1 100 Continue\r\n\r\n", 25, 0);
    while (body.size() < length) {
        const int n = recv(s, chunk, sizeof chunk, 0);
        if (n <= 0) return;
        body.append(chunk, static_cast<size_t>(n));
    }
    body.resize(length);
    const std::string reply = HandleRpc(body);
    Send(s, reply.empty() ? "202 Accepted" : "200 OK", reply);
}
} // namespace

void RunServer() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa)) return game_link::Log("WSAStartup failed");
    const SOCKET listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    const BOOL exclusive = TRUE;
    setsockopt(listener, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, reinterpret_cast<const char*>(&exclusive), sizeof exclusive);
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    int port = kFirstPort;
    for (;; ++port) {
        if (port == kFirstPort + kPorts) return game_link::Log("no free port in %d..%d", kFirstPort, port - 1);
        address.sin_port = htons(static_cast<u_short>(port));
        if (!bind(listener, reinterpret_cast<const sockaddr*>(&address), sizeof address) && !listen(listener, 8)) break;
    }
    game_link::Log("pid %lu: listening on http://127.0.0.1:%d/mcp", GetCurrentProcessId(), port);
    for (;;) {
        const SOCKET client = accept(listener, nullptr, nullptr);
        if (client == INVALID_SOCKET) { Sleep(100); continue; }
        const DWORD timeout = 10000;
        setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&timeout), sizeof timeout);
        setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&timeout), sizeof timeout);
        std::thread([client] {
            try {
                Serve(client);
            } catch (...) {
            }
            shutdown(client, SD_SEND);
            closesocket(client);
        }).detach();
    }
}
