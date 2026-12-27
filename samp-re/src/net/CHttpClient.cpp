// samp.dll's CHttpClient (0x100022C0–0x10002C5C): a simple HTTP/1.0 client on sockets: GET/POST/HEAD, reading the
// response, parsing headers. Used by the crash report (crash::SendReport) and samp's checks.
// Also here: helpers 0x10017190 (case-insensitive strstr) and 0x100174B0 (base64), and CLocalPlayer::GetPlayerPed.
#define _WINSOCK_DEPRECATED_NO_WARNINGS   // gethostbyname, same as in the original
#include "../core/Base.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include <winsock2.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(lib, "ws2_32.lib")

namespace util {
namespace {
inline char Up(char c) { return c > 0x60 && c < 0x7B ? static_cast<char>(c - 0x20) : c; }
}

// 0x10017190: strstr that ignores the case of Latin letters. Same as in the original: if the first character of needle isn't
// found, it still tries the position of the terminator and reads the byte after it.
char* __cdecl StrStrI(const char* hay, const char* needle) {
    const char* p = hay;
    char c = *p;
    if (!c) return nullptr;
    for (;;) {
        while (Up(c) != Up(needle[0])) {
            c = *++p;
            if (!c) break;
        }
        const char* n = needle;
        char d = *n;
        while (Up(p[n - needle]) == Up(d)) {
            d = *++n;
            if (!d) return const_cast<char*>(p);
        }
        c = *++p;
        if (!c) return nullptr;
    }
}

// 0x100174B0: base64 of the null-terminated string in into out; the alphabet is the pointer at 0x100FE4B4, "=" is index 64.
void __cdecl Base64Encode(const char* in, char* out) {
    const uint8_t* s = reinterpret_cast<const uint8_t*>(in);
    if (!*s) {
        *out = 0;
        return;
    }
    do {
        const uint32_t i0 = s[0] >> 2;
        uint32_t i1 = (s[0] & 3) << 4, i2, i3;
        ++s;
        if (*s) {
            i1 |= *s >> 4;
            i2 = (*s & 0xF) << 2;
            ++s;
            if (*s) {
                i2 |= *s >> 6;
                i3 = *s & 0x3F;
                ++s;
            } else {
                i3 = 0x40;
            }
        } else {
            i2 = 0x40;
            i3 = 0x40;
        }
        const char* tbl = *reinterpret_cast<const char**>(samp::VA(0x100FE4B4));
        out[0] = tbl[i0];
        out[1] = tbl[i1];
        out[2] = tbl[i2];
        out[3] = tbl[i3];
        out += 4;
    } while (*s);
    *out = 0;
}
} // namespace util

#pragma pack(push, 1)
class CHttpClient {
public:
    SOCKET   m_socket;        // +0x00
    uint16_t m_port;          // +0x04
    int      m_type;          // +0x06 1 GET, 2 POST, 3 HEAD
    char*    m_host;          // +0x0A
    char*    m_path;          // +0x0E
    char*    m_postData;      // +0x12 only for POST
    char*    m_referer;       // +0x16
    char*    m_header;        // +0x1A response headers
    char*    m_body;          // +0x1E response body
    int      m_headerLen;     // +0x22
    int      m_bodyLen;       // +0x26
    int      m_responseCode;  // +0x2A
    int      m_contentType;   // +0x2E 2 text/html, 1 text/plain, 0 anything else
    int      m_error;         // +0x32 1 DNS, 2 socket, 3 connect, 4 send, 5 body too large, 6 not HTTP

    CHttpClient* Construct();                                                       // 0x100022C0
    void         Destruct();                                                        // 0x10002320
    bool         GetHeaderValue(const char* name, char* out, int maxLen);           // 0x10002390
    int          CloseConnection();                                                 // 0x10002420
    bool         Send(const char* data);                                            // 0x10002430
    int          Recv(char* buf, int len);                                          // 0x10002470
    void         InitRequest(int type, const char* url, const char* post, const char* referer);   // 0x10002490
    void         Process();                                                         // 0x10002660
    bool         Connect(const char* host, int port);                               // 0x10002980
    void         Request();                                                         // 0x10002A40
    int          ProcessURL(int type, const char* url, const char* post, const char* referer);    // 0x10002C20
};
#pragma pack(pop)
static_assert(sizeof(CHttpClient) == 0x36);

CHttpClient* CHttpClient::Construct() {
    std::memset(&m_port, 0, 0x16);
    m_header = m_body = nullptr;
    m_headerLen = m_bodyLen = m_responseCode = m_contentType = 0;
    m_error = 0;
    m_socket = INVALID_SOCKET;
    WSADATA wsa;
    WSAStartup(0x202, &wsa);
    return this;
}

void CHttpClient::Destruct() {
    if (m_path) samp::crt::Free(m_path);
    if (m_host) samp::crt::Free(m_host);
    if (m_referer) samp::crt::Free(m_referer);
    if (m_type == 2 && m_postData) samp::crt::Free(m_postData);
    if (m_header) samp::crt::Free(m_header);
    if (m_body) samp::crt::Free(m_body);
    WSACleanup();
}

// Value of header name (after "name "), up to the end of the line; false if it is missing or longer than maxLen.
bool CHttpClient::GetHeaderValue(const char* name, char* out, int maxLen) {
    const int nameLen = static_cast<int>(std::strlen(name));
    const char* found = samp::Cdecl<char*>(0x10017190, m_header, name);   // util::StrStrI
    if (!found) return false;
    const char* start = found + nameLen + 1;
    const char* end = std::strchr(start, '\n');
    if (!end) end = m_header + std::strlen(m_header);
    const int len = static_cast<int>(end - start);
    if (maxLen < len) return false;
    std::memcpy(out, start, len);
    out[len] = 0;
    return true;
}

int CHttpClient::CloseConnection() { return closesocket(m_socket); }

bool CHttpClient::Send(const char* data) {
    if (send(m_socket, data, static_cast<int>(std::strlen(data)), 0) < 0) {
        m_error = 4;
        return false;
    }
    return true;
}

int CHttpClient::Recv(char* buf, int len) { return recv(m_socket, buf, len, 0); }

// Splits url ("host[:port]/path") and remembers the type, referer and POST data.
void CHttpClient::InitRequest(int type, const char* url, const char* post, const char* referer) {
    char* buf = static_cast<char*>(samp::crt::Malloc(std::strlen(url) + 0x100));
    std::strcpy(buf, url);
    m_type = type;
    m_referer = static_cast<char*>(samp::crt::Malloc(std::strlen(referer) + 1));
    std::strcpy(m_referer, referer);
    if (type == 2) {
        m_postData = static_cast<char*>(samp::crt::Malloc(std::strlen(post) + 1));
        std::strcpy(m_postData, post);
    }
    char* slash = std::strchr(buf, '/');
    if (!slash) {
        std::strcat(buf, "/");
        slash = std::strchr(buf, '/');
    }
    const size_t hostLen = slash - buf;
    m_host = static_cast<char*>(samp::crt::Malloc(hostLen + 1));
    std::memcpy(m_host, buf, hostLen);
    m_host[hostLen] = 0;
    m_path = static_cast<char*>(samp::crt::Malloc(std::strlen(buf) - hostLen + 1));
    std::strcpy(m_path, std::strchr(buf, '/'));
    char* colon = std::strchr(m_host, ':');
    if (!colon) {
        m_port = 80;
        samp::crt::Free(buf);
        return;
    }
    char* port = static_cast<char*>(samp::crt::Malloc(std::strlen(colon)));
    std::strcpy(port, colon + 1);
    *colon = 0;
    m_port = static_cast<uint16_t>(std::atoi(port));
    samp::crt::Free(port);
    samp::crt::Free(buf);
}

// Reads the response: headers up to "\r\n\r\n"/"\n\n", then the body up to CONTENT-LENGTH or until the connection closes.
void CHttpClient::Process() {
    char* chunk = static_cast<char*>(samp::crt::Malloc(0x1000));
    char* data = static_cast<char*>(samp::crt::Malloc(1));
    bool headerDone = false, hasLength = false;
    int headerLen = 0, contentLength = 0, total = 0;
    char* header = nullptr;   // set once headerDone is true
    char contentType[0x100];
    int n = recv(m_socket, chunk, 0x1000, 0);
    if (n > 0) {
        for (;;) {
            total += n;
            data = static_cast<char*>(samp::crt::Realloc(data, total + 1));
            std::memcpy(data + total - n, chunk, n);
            bool more = true;
            if (!headerDone) {
                char* sep = std::strstr(data, "\r\n\r\n");
                if (!sep) sep = std::strstr(data, "\n\n");
                if (sep) {
                    headerLen = static_cast<int>(sep - data);
                    headerDone = true;
                    header = static_cast<char*>(samp::crt::Malloc(headerLen + 1));
                    std::memcpy(header, data, headerLen);
                    header[headerLen] = 0;
                    const int skip = data[headerLen] == '\n' ? 2 : 4;
                    total = total - headerLen - skip;
                    std::memmove(data, data + headerLen + skip, total);
                    char* cl = samp::Cdecl<char*>(0x10017190, header, "CONTENT-LENGTH:");   // util::StrStrI
                    if (cl) {
                        const char* digits = cl + 0x10;
                        hasLength = true;
                        int len = 0;
                        for (const char* q = digits; *q != '\n' && *q; ++q) ++len;
                        char* num = static_cast<char*>(samp::crt::Malloc(len + 1));
                        std::memcpy(num, digits, len);
                        if (num[len - 1] == '\r') num[len - 1] = 0;
                        else num[len] = 0;
                        contentLength = std::atoi(num);
                        samp::crt::Free(num);
                        if (contentLength > 500000) {
                            closesocket(m_socket);
                            m_error = 5;
                            return;
                        }
                        if (total >= contentLength) more = false;
                    }
                }
            } else if (hasLength && total >= contentLength) {
                more = false;
            }
            if (!more) break;
            n = recv(m_socket, chunk, 0x1000, 0);
            if (n <= 0) break;
        }
    }
    closesocket(m_socket);
    samp::crt::Free(chunk);
    data[total] = 0;
    if (!headerDone || *reinterpret_cast<uint32_t*>(header) != 0x50545448) {   // «HTTP»
        m_error = 6;
        return;
    }
    const char code[4] = {header[9], header[10], header[11], 0};
    m_bodyLen = total;
    m_headerLen = headerLen;
    m_responseCode = std::atoi(code);
    m_header = header;
    m_body = data;
    m_contentType = 2;
    if (samp::Thiscall<bool>(0x10002390, this, "CONTENT-TYPE:", contentType, 0x100) != true)   // GetHeaderValue
        return;
    if (std::strstr(contentType, "text/html")) {
        m_contentType = 2;
        return;
    }
    m_contentType = std::strstr(contentType, "text/plain") ? 1 : 0;
}

bool CHttpClient::Connect(const char* host, int port) {
    hostent* he = gethostbyname(host);
    if (!he) {
        m_error = 1;
        return false;
    }
    sockaddr_in addr = {};
    std::memcpy(&addr.sin_addr, he->h_addr_list[0], he->h_length);
    addr.sin_family = he->h_addrtype;
    addr.sin_port = htons(static_cast<u_short>(port));
    m_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (static_cast<int>(m_socket) < 0) {
        m_error = 2;
        return false;
    }
    if (connect(m_socket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        closesocket(m_socket);
        m_error = 3;
        return false;
    }
    return true;
}

// Connects, sends the request for m_type and reads the response.
void CHttpClient::Request() {
    if (!samp::Thiscall<bool>(0x10002980, this, m_host, static_cast<int>(m_port))) return;   // Connect
    char* req;   // uninitialized in the original for an unknown type
    switch (m_type) {
    case 1:
        req = static_cast<char*>(
            samp::crt::Malloc(std::strlen(m_referer) + std::strlen(m_host) + std::strlen(m_path) + 0x51));
        std::sprintf(req, "GET %s HTTP/1.0\r\nAccept: */*\r\nUser-Agent: %s\r\nReferer: http://%s\r\nHost: %s\r\n\r\n",
                     m_path, "SAMP/0.2.0", m_referer, m_host);
        break;
    case 2:
        req = static_cast<char*>(samp::crt::Malloc(std::strlen(m_referer) + std::strlen(m_host) + std::strlen(m_path) +
                                                   std::strlen(m_postData) + 0xA1));
        std::sprintf(req,
                     "POST %s HTTP/1.0\r\nAccept: */*\r\nUser-Agent: %s\r\nReferer: http://%s\r\nHost: %s\r\n"
                     "Content-type: application/x-www-form-urlencoded\r\nContent-length: %u\r\n\r\n%s",
                     m_path, "SAMP/0.2.0", m_referer, m_host, static_cast<unsigned>(std::strlen(m_postData)),
                     m_postData);
        break;
    case 3:
        req = static_cast<char*>(
            samp::crt::Malloc(std::strlen(m_referer) + std::strlen(m_host) + std::strlen(m_path) + 0x52));
        std::sprintf(req, "HEAD %s HTTP/1.0\r\nAccept: */*\r\nUser-Agent: %s\r\nReferer: http://%s\r\nHost: %s\r\n\r\n",
                     m_path, "SAMP/0.2.0", m_referer, m_host);
        break;
    default:
        req = nullptr;
        break;
    }
    if (send(m_socket, req, static_cast<int>(std::strlen(req)), 0) < 0) {
        m_error = 4;
        samp::crt::Free(req);
        return;
    }
    samp::crt::Free(req);
    samp::Thiscall<void>(0x10002660, this);   // CHttpClient::Process
}

int CHttpClient::ProcessURL(int type, const char* url, const char* post, const char* referer) {
    std::printf("CHttpClient::ProcessURL %s\n", url);
    samp::Thiscall<void>(0x10002490, this, type, url, post, referer);   // CHttpClient::InitRequest
    samp::Thiscall<void>(0x10002A40, this);                             // CHttpClient::Request
    return m_error;
}

struct LocalPlayerPed {
    void* m_pPed;
    void* GetPlayerPed();   // 0x10002D50
};
void* LocalPlayerPed::GetPlayerPed() { return m_pPed; }

void InjectHttpClientHooks() {
    RH_METHOD("CHttpClient::CHttpClient", 0x100022C0, &CHttpClient::Construct);
    RH_METHOD("CHttpClient::~CHttpClient", 0x10002320, &CHttpClient::Destruct);
    RH_METHOD("CHttpClient::GetHeaderValue", 0x10002390, &CHttpClient::GetHeaderValue);
    RH_METHOD("CHttpClient::CloseConnection", 0x10002420, &CHttpClient::CloseConnection);
    RH_METHOD("CHttpClient::Send", 0x10002430, &CHttpClient::Send);
    RH_METHOD("CHttpClient::Recv", 0x10002470, &CHttpClient::Recv);
    RH_METHOD("CHttpClient::InitRequest", 0x10002490, &CHttpClient::InitRequest);
    RH_METHOD("CHttpClient::Process", 0x10002660, &CHttpClient::Process);
    RH_METHOD("CHttpClient::Connect", 0x10002980, &CHttpClient::Connect);
    RH_METHOD("CHttpClient::Request", 0x10002A40, &CHttpClient::Request);
    RH_METHOD("CHttpClient::ProcessURL", 0x10002C20, &CHttpClient::ProcessURL);
    RH_FN("util::StrStrI", 0x10017190, &util::StrStrI);
    RH_FN("util::Base64Encode", 0x100174B0, &util::Base64Encode);
    RH_METHOD("CLocalPlayer::GetPlayerPed", 0x10002D50, &LocalPlayerPed::GetPlayerPed);
}
