// RakNet SocketLayer (WinSock sockets) and SimpleMutex. Imports are called through samp.dll's IAT.
// Not rebuilt: the constructor 0x100530E0 (WSAStartup in static initialization, which runs before our hooks are in place) and
// the destructor 0x10053110 (WSACleanup in atexit). Dead: Connect 0x10053130 and AssociateSocketWithCompletionPort 0x100532B0.
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "SocketLayer.h"
#include "RakClient.h"
#include "../net/Functions.h"

namespace {
constexpr unsigned kInvalidSocket = 0xFFFFFFFF;
constexpr int kSocketError = -1;
constexpr int kMaximumMtuSize = 1492;
constexpr int kMaxLocalAddresses = 10;
constexpr int kAfInet = 2, kSockDgram = 2;
constexpr int kSolSocket = 0xFFFF;
constexpr int kSoReuseAddr = 0x0004, kSoBroadcast = 0x0020, kSoSndBuf = 0x1001, kSoRcvBuf = 0x1002;
constexpr long kFionbio = static_cast<long>(0x8004667E);

struct SockAddrIn {
    uint16_t sin_family;
    uint16_t sin_port;
    uint32_t sin_addr;
    char sin_zero[8];
};
struct HostEnt {
    char* h_name;
    char** h_aliases;
    short h_addrtype;
    short h_length;
    uint32_t** h_addr_list;
};

template <typename Ret, typename... Args>
Ret Import(uintptr_t iat, Args... args) { return samp::Stdcall<Ret>(samp::Var<uintptr_t>(iat), args...); }

int GetSockName(unsigned s, SockAddrIn* name, int* length) { return Import<int>(0x100E541C, s, name, length); }
int GetHostName(char* name, int length) { return Import<int>(0x100E5420, name, length); }
int SendTo_(unsigned s, const void* data, int length, const SockAddrIn* to) {
    return Import<int>(0x100E5424, s, data, length, 0, to, static_cast<int>(sizeof(SockAddrIn)));
}
int WSAGetLastError_() { return Import<int>(0x100E5428); }
int RecvFrom_(unsigned s, void* data, int length, SockAddrIn* from, int* fromLength) {
    return Import<int>(0x100E542C, s, data, length, 0, from, fromLength);
}
uint16_t NetToHostShort(uint16_t v) { return Import<uint16_t>(0x100E5430, v); }
int SetSockOpt(unsigned s, int option, const int* value) {
    return Import<int>(0x100E5434, s, kSolSocket, option, value, static_cast<int>(sizeof(int)));
}
int IoctlSocket(unsigned s, long command, unsigned long* argument) { return Import<int>(0x100E5438, s, command, argument); }
int Bind(unsigned s, const SockAddrIn* name) { return Import<int>(0x100E543C, s, name, static_cast<int>(sizeof(SockAddrIn))); }
uint32_t InetAddr(const char* ip) { return Import<uint32_t>(0x100E5440, ip); }
const char* InetNtoa(uint32_t address) { return Import<const char*>(0x100E5444, address); }
HostEnt* GetHostByName(const char* name) { return Import<HostEnt*>(0x100E5448, name); }
uint16_t HostToNetShort(uint16_t v) { return Import<uint16_t>(0x100E544C, v); }
unsigned Socket(int family, int type, int protocol) { return Import<unsigned>(0x100E5450, family, type, protocol); }
} // namespace

// ---------------- SimpleMutex ----------------
// 0x100530A0
raknet::SimpleMutex* raknet::SimpleMutex::ConstructImpl() {
    Import<void>(0x100E5264, hMutex);   // InitializeCriticalSection
    return this;
}
// 0x100530B0
void raknet::SimpleMutex::DestructImpl() { Import<void>(0x100E5268, hMutex); }   // DeleteCriticalSection
// 0x100530C0
void raknet::SimpleMutex::LockImpl() { Import<void>(0x100E526C, hMutex); }       // EnterCriticalSection
// 0x100530D0
void raknet::SimpleMutex::UnlockImpl() { Import<void>(0x100E5270, hMutex); }     // LeaveCriticalSection

// ---------------- SocketLayer ----------------
// 0x10053170: the socket is always non-blocking and blockingSocket is ignored. If bind/ioctlsocket fails, the socket is not closed.
unsigned raknet::SocketLayer::CreateBoundSocketImpl(uint16_t port, bool, const char* forceHostAddress) {
    const unsigned listenSocket = Socket(kAfInet, kSockDgram, 0);
    if (listenSocket == kInvalidSocket) return kInvalidSocket;

    int sock_opt = 1;
    SetSockOpt(listenSocket, kSoReuseAddr, &sock_opt);
    sock_opt = 1024 * 256;
    SetSockOpt(listenSocket, kSoRcvBuf, &sock_opt);
    sock_opt = 1024 * 16;
    SetSockOpt(listenSocket, kSoSndBuf, &sock_opt);
    unsigned long nonblocking = 1;
    if (IoctlSocket(listenSocket, kFionbio, &nonblocking) != 0) return kInvalidSocket;
    SetSockOpt(listenSocket, kSoBroadcast, &sock_opt);   // the value is left over from SO_SNDBUF, so it is non-zero

    SockAddrIn listenerSocketAddress;
    listenerSocketAddress.sin_port = HostToNetShort(port);
    listenerSocketAddress.sin_family = kAfInet;
    if (forceHostAddress && forceHostAddress[0]) listenerSocketAddress.sin_addr = InetAddr(forceHostAddress);
    else listenerSocketAddress.sin_addr = 0;   // INADDR_ANY
    if (Bind(listenSocket, &listenerSocketAddress) == kSocketError) return kInvalidSocket;
    return listenSocket;
}

// 0x10053280
const char* raknet::SocketLayer::DomainNameToIPImpl(const char* domainName) {
    const HostEnt* phe = GetHostByName(domainName);
    if (phe == nullptr || phe->h_addr_list[0] == nullptr) return nullptr;
    return InetNtoa(*phe->h_addr_list[0]);
}

// 0x100532C0: receives one datagram. 0: nothing to read, 1: handled, -1: no socket.
int raknet::SocketLayer::RecvFromImpl(unsigned s, RakPeer* rakPeer, int* errorCode) {
    char data[kMaximumMtuSize];
    SockAddrIn sa;
    int length = sizeof(sa);
    sa.sin_family = kAfInet;
    if (s == kInvalidSocket) {
        *errorCode = kSocketError;
        return kSocketError;
    }
    const int received = RecvFrom_(s, data, sizeof(data), &sa, &length);
    if (received == kSocketError) {
        *errorCode = 0;
        return 0;
    }
    const uint16_t portnum = NetToHostShort(sa.sin_port);
    if (received > 0) raknet::orig::ProcessNetworkPacket(sa.sin_addr, portnum, data, received, rakPeer);
    return 1;
}

// 0x10053370: encrypts the datagram into the shared buffer 0x10119910. Returns 0 or WSAGetLastError.
int raknet::SocketLayer::SendToAddressImpl(unsigned s, const char* data, int length, unsigned binaryAddress, uint16_t port) {
    if (s == kInvalidSocket) return -1;
    SockAddrIn sa;
    sa.sin_port = HostToNetShort(port);
    sa.sin_addr = binaryAddress;
    sa.sin_family = kAfInet;
    char* encrypted = reinterpret_cast<char*>(samp::VA(0x10119910));
    net::orig::EncryptPacket(encrypted, data, &length);   // length + 1
    int result;
    do {
        result = SendTo_(s, encrypted, length, &sa);
    } while (result == 0);
    if (result != kSocketError) return 0;
    return WSAGetLastError_();
}

// 0x10053400
int raknet::SocketLayer::SendToImpl(unsigned s, const char* data, int length, const char* ip, uint16_t port) {
    const unsigned binaryAddress = InetAddr(ip);
    return SendToAddress(s, data, length, binaryAddress, port);
}

// 0x10053430: up to 10 addresses of the local machine.
void raknet::SocketLayer::GetMyIPImpl(char (*ipList)[16]) {
    char name[80];
    if (GetHostName(name, sizeof(name)) == kSocketError) return;
    const HostEnt* phe = GetHostByName(name);
    if (phe == nullptr) return;
    for (int i = 0; phe->h_addr_list[i] != nullptr && i < kMaxLocalAddresses; i++)
        strcpy(ipList[i], InetNtoa(*phe->h_addr_list[i]));
}

// 0x100534B0
uint16_t raknet::SocketLayer::GetLocalPortImpl(unsigned s) {
    SockAddrIn sa;
    int length = sizeof(sa);
    if (GetSockName(s, &sa, &length) != 0) return 0;
    return NetToHostShort(sa.sin_port);
}

void InjectSocketLayerHooks() {
    RH_METHOD("SimpleMutex::SimpleMutex", 0x100530A0, &raknet::SimpleMutex::ConstructImpl);
    RH_METHOD("SimpleMutex::~SimpleMutex", 0x100530B0, &raknet::SimpleMutex::DestructImpl);
    RH_METHOD("SimpleMutex::Lock", 0x100530C0, &raknet::SimpleMutex::LockImpl);
    RH_METHOD("SimpleMutex::Unlock", 0x100530D0, &raknet::SimpleMutex::UnlockImpl);
    RH_METHOD("SocketLayer::CreateBoundSocket", 0x10053170, &raknet::SocketLayer::CreateBoundSocketImpl);
    RH_METHOD("SocketLayer::DomainNameToIP", 0x10053280, &raknet::SocketLayer::DomainNameToIPImpl);
    RH_METHOD("SocketLayer::RecvFrom", 0x100532C0, &raknet::SocketLayer::RecvFromImpl);
    RH_METHOD("SocketLayer::SendTo(address)", 0x10053370, &raknet::SocketLayer::SendToAddressImpl);
    RH_METHOD("SocketLayer::SendTo(ip)", 0x10053400, &raknet::SocketLayer::SendToImpl);
    RH_METHOD("SocketLayer::GetMyIP", 0x10053430, &raknet::SocketLayer::GetMyIPImpl);
    RH_METHOD("SocketLayer::GetLocalPort", 0x100534B0, &raknet::SocketLayer::GetLocalPortImpl);
}
