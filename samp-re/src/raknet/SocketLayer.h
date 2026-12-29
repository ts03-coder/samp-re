// RakNet SocketLayer (a singleton with no fields, 0x10121911) and SimpleMutex.
#pragma once
#include "../core/Base.h"

namespace raknet {
class RakPeer;

struct SimpleMutex {
    uint8_t hMutex[0x18];   // CRITICAL_SECTION

    SimpleMutex* Construct() { return samp::Thiscall<SimpleMutex*>(0x100530A0, this); }
    void Destruct() { samp::Thiscall<void>(0x100530B0, this); }
    void Lock() { samp::Thiscall<void>(0x100530C0, this); }
    void Unlock() { samp::Thiscall<void>(0x100530D0, this); }

    // Implementations of the methods above that are called through their original addresses.
    SimpleMutex* ConstructImpl();
    void DestructImpl();
    void LockImpl();
    void UnlockImpl();
};
VALIDATE_SIZE(SimpleMutex, 0x18);

struct SocketLayer {
    unsigned CreateBoundSocket(uint16_t port, bool blockingSocket, const char* forceHostAddress) {
        return samp::Thiscall<unsigned>(0x10053170, this, port, blockingSocket, forceHostAddress);
    }
    const char* DomainNameToIP(const char* domainName) { return samp::Thiscall<const char*>(0x10053280, this, domainName); }
    int RecvFrom(unsigned s, RakPeer* rakPeer, int* errorCode) {
        return samp::Thiscall<int>(0x100532C0, this, s, rakPeer, errorCode);
    }
    int SendToAddress(unsigned s, const char* data, int length, unsigned binaryAddress, uint16_t port) {
        return samp::Thiscall<int>(0x10053370, this, s, data, length, binaryAddress, port);
    }
    int SendTo(unsigned s, const char* data, int length, const char* ip, uint16_t port) {
        return samp::Thiscall<int>(0x10053400, this, s, data, length, ip, port);
    }
    void GetMyIP(char (*ipList)[16]) { samp::Thiscall<void>(0x10053430, this, ipList); }
    uint16_t GetLocalPort(unsigned s) { return samp::Thiscall<uint16_t>(0x100534B0, this, s); }

    // Implementations of the methods above that are called through their original addresses.
    unsigned CreateBoundSocketImpl(uint16_t port, bool blockingSocket, const char* forceHostAddress);
    const char* DomainNameToIPImpl(const char* domainName);
    int RecvFromImpl(unsigned s, RakPeer* rakPeer, int* errorCode);
    int SendToAddressImpl(unsigned s, const char* data, int length, unsigned binaryAddress, uint16_t port);
    int SendToImpl(unsigned s, const char* data, int length, const char* ip, uint16_t port);
    void GetMyIPImpl(char (*ipList)[16]);
    uint16_t GetLocalPortImpl(unsigned s);
};
} // namespace raknet
