// RakNet SocketLayer (a singleton with no fields, 0x10121911) and SimpleMutex.
#pragma once
#include "../core/Base.h"

namespace raknet {
class RakPeer;

struct SimpleMutex {
    uint8_t hMutex[0x18];   // CRITICAL_SECTION

    SimpleMutex* Construct();   // 0x100530A0
    void Destruct();            // 0x100530B0
    void Lock();                // 0x100530C0
    void Unlock();              // 0x100530D0
};
VALIDATE_SIZE(SimpleMutex, 0x18);

struct SocketLayer {
    unsigned CreateBoundSocket(uint16_t port, bool blockingSocket, const char* forceHostAddress);   // 0x10053170
    const char* DomainNameToIP(const char* domainName);                                             // 0x10053280
    int RecvFrom(unsigned s, void* rakPeer, int* errorCode);                                        // 0x100532C0
    int SendToAddress(unsigned s, const char* data, int length, unsigned binaryAddress, uint16_t port);   // 0x10053370
    int SendTo(unsigned s, const char* data, int length, const char* ip, uint16_t port);            // 0x10053400
    void GetMyIP(char (*ipList)[16]);                                                               // 0x10053430
    uint16_t GetLocalPort(unsigned s);                                                              // 0x100534B0
};
} // namespace raknet
