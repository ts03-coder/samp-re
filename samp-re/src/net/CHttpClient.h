// A simple HTTP/1.0 client on sockets, used by the crash report and samp's checks.
#pragma once
#include "../core/Base.h"
#include <winsock2.h>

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

    CHttpClient* Construct() { return samp::Thiscall<CHttpClient*>(0x100022C0, this); }
    void Destruct() { samp::Thiscall<void>(0x10002320, this); }
    bool GetHeaderValue(const char* name, char* out, int maxLen) {
        return samp::Thiscall<bool>(0x10002390, this, name, out, maxLen);
    }
    int          CloseConnection();                                                 // 0x10002420
    bool         Send(const char* data);                                            // 0x10002430
    int          Recv(char* buf, int len);                                          // 0x10002470
    void InitRequest(int type, const char* url, const char* post, const char* referer) {
        samp::Thiscall<void>(0x10002490, this, type, url, post, referer);
    }
    void Process() { samp::Thiscall<void>(0x10002660, this); }
    bool Connect(const char* host, int port) { return samp::Thiscall<bool>(0x10002980, this, host, port); }
    void Request() { samp::Thiscall<void>(0x10002A40, this); }
    int ProcessURL(int type, const char* url, const char* post, const char* referer) {
        return samp::Thiscall<int>(0x10002C20, this, type, url, post, referer);
    }

    // Implementations of the methods above that are called through their original addresses.
    CHttpClient* ConstructImpl();
    void DestructImpl();
    bool GetHeaderValueImpl(const char* name, char* out, int maxLen);
    void InitRequestImpl(int type, const char* url, const char* post, const char* referer);
    void ProcessImpl();
    bool ConnectImpl(const char* host, int port);
    void RequestImpl();
    int ProcessURLImpl(int type, const char* url, const char* post, const char* referer);
};
#pragma pack(pop)
