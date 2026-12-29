// RakNet 2.x RakPeer (0x10037170–0x100385EF): the RakNetworkFactory factory, packets,
// RemoteSystemStruct and simple RakPeer methods (settings, password, addresses, compression, network simulator).
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "BitStream.h"
#include "RakPeer.h"
#include "HuffmanEncodingTree.h"
#include "ReliabilityLayer.h"

using raknet::BitStream;
using raknet::Packet;
using raknet::PlayerID;
using raknet::RakPeer;
using raknet::RemoteSystemStruct;

namespace raknet {
// RakNetworkFactory
RakClientInterface* __cdecl GetRakClientInterface();                // 0x10037170
void __cdecl DestroyRakClientInterface(RakClientInterface* i);      // 0x10037680
// Free functions from RakPeer.cpp
int __cdecl PlayerIDAndIndexComp(const PlayerID& key, const PlayerID& data);   // 0x10037B60
Packet* __cdecl AllocPacket(unsigned dataSize);                     // 0x10037B90
Packet* __cdecl AllocPacketWithData(unsigned dataSize, uint8_t* data);         // 0x10037BB0
// The base RakPeerInterface (vtable 0x100E8CC8, all methods are pure virtual).
struct RakPeerInterface {
    RakPeerInterface* Construct();                                  // 0x10037BF0
    void Destruct();                                                // 0x100378E0
    RakPeerInterface* ScalarDelete(unsigned flags);                 // 0x100378F0
};
}

namespace {
constexpr uintptr_t kRakClientSize = 0x3247;
constexpr uintptr_t kRakClientIfaceOffset = 0xDDE;
constexpr int kMinMTU = 512;
constexpr int kMaxMTU = 1492;          // MAXIMUM_MTU_SIZE
constexpr int kMaxIncomingPassword = 255;
constexpr unsigned kMaxLocalIPs = 10;

// UNASSIGNED_PLAYER_ID: RakPeer.cpp has its own copy.
const PlayerID& Unassigned() { return samp::Var<const PlayerID>(0x100FE7CC); }
raknet::SocketLayer* SocketLayerInstance() { return reinterpret_cast<raknet::SocketLayer*>(samp::VA(0x10121911)); }   // SocketLayer::I
using IpList = char[kMaxLocalIPs][16];
void GetMyIP(IpList ipList) { SocketLayerInstance()->GetMyIP(ipList); }

raknet::SimpleMutex* OfflinePingMutex(RakPeer* p) { return p->rakPeerMutexes; }

BitStream* AsBitStream(uint8_t* p) { return reinterpret_cast<BitStream*>(p); }

float RatioOf(unsigned part, unsigned whole) {
    if (whole > 0) return static_cast<float>(part) / static_cast<float>(whole);
    return 0.0f;
}
} // namespace

// ---- RakNetworkFactory ----

// 0x10037170
raknet::RakClientInterface* __cdecl raknet::GetRakClientInterface() {
    void* mem = samp::crt::New(kRakClientSize);
    void* client = mem ? raknet::orig::ConstructRakClient(mem) : nullptr;
    if (!client) return nullptr;
    return reinterpret_cast<RakClientInterface*>(static_cast<uint8_t*>(client) + kRakClientIfaceOffset);
}
// 0x10037680
void __cdecl raknet::DestroyRakClientInterface(RakClientInterface* i) {
    if (!i) return;
    auto* client = reinterpret_cast<uint8_t*>(i) - kRakClientIfaceOffset;
    if (!client) return;
    auto dtor = reinterpret_cast<void*(__thiscall*)(void*, unsigned)>(**reinterpret_cast<uintptr_t**>(client));
    dtor(client, 1);   // delete (RakClient*)i: the virtual `scalar deleting destructor'
}

// ---- RakPeerInterface ----

// 0x10037BF0
raknet::RakPeerInterface* raknet::RakPeerInterface::Construct() {
    *reinterpret_cast<uintptr_t*>(this) = samp::VA(0x100E8CC8);
    return this;
}
// 0x100378E0
void raknet::RakPeerInterface::Destruct() { *reinterpret_cast<uintptr_t*>(this) = samp::VA(0x100E8CC8); }
// 0x100378F0
raknet::RakPeerInterface* raknet::RakPeerInterface::ScalarDelete(unsigned flags) {
    *reinterpret_cast<uintptr_t*>(this) = samp::VA(0x100E8CC8);
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

// ---- Packets ----

// 0x10037B60: comparator of OrderedList<PlayerID, PlayerIDAndIndex> (the data starts with a PlayerID).
int __cdecl raknet::PlayerIDAndIndexComp(const PlayerID& key, const PlayerID& data) {
    if (key < data) return -1;
    if (key == data) return 0;
    return 1;
}
// 0x10037B90: packet and data in one malloc block.
Packet* __cdecl raknet::AllocPacket(unsigned dataSize) {
    auto* p = static_cast<Packet*>(samp::crt::Malloc(kPacketHeaderSize + dataSize));
    p->length = dataSize;
    p->data = reinterpret_cast<uint8_t*>(p) + kPacketHeaderSize;
    p->deleteData = false;
    return p;
}
// 0x10037BB0: a packet around someone else's buffer (freed in DeallocatePacket).
Packet* __cdecl raknet::AllocPacketWithData(unsigned dataSize, uint8_t* data) {
    auto* p = static_cast<Packet*>(samp::crt::Malloc(kPacketHeaderSize));
    p->data = nullptr;
    p->length = 0;
    p->deleteData = false;
    if (dataSize && data) {
        p->data = data;
        p->length = dataSize;
        p->deleteData = true;
    }
    return p;
}

// ---- RemoteSystemStruct ----

// 0x10037C00
RemoteSystemStruct* raknet::RemoteSystemStruct::Construct() {
    ReliabilityLayer()->Construct();
    AsBitStream(staticData)->Construct();
    rpcMap.Construct();
    return this;
}
// 0x10037C60
void raknet::RemoteSystemStruct::Destruct() {
    rpcMap.Destruct();
    AsBitStream(staticData)->Destruct();
    ReliabilityLayer()->Destruct();
}

// ---- RakPeer: settings ----

// 0x10037CC0
void raknet::RakPeer::DisableSecurity() {
    if (!endThreads) return;   // only while the network is stopped
    usingSecurity = false;
}
// 0x10037CD0
void raknet::RakPeer::SetMaximumIncomingConnections(uint16_t numberAllowed) { maximumIncomingConnections = numberAllowed; }
// 0x10037CE0
uint16_t raknet::RakPeer::GetMaximumIncomingConnections() const { return maximumIncomingConnections; }
// 0x10037CF0
void raknet::RakPeer::SetIncomingPassword(const char* passwordData, int passwordDataLength) {
    if (passwordDataLength > kMaxIncomingPassword) passwordDataLength = kMaxIncomingPassword;
    if (passwordData == nullptr) passwordDataLength = 0;
    if (passwordDataLength > 0) memcpy(incomingPassword, passwordData, passwordDataLength);
    incomingPasswordLength = static_cast<uint8_t>(passwordDataLength);
}
// 0x10037D40
void raknet::RakPeer::GetIncomingPassword(char* passwordData, int* passwordDataLength) {
    if (passwordData == nullptr) {
        *passwordDataLength = incomingPasswordLength;
        return;
    }
    if (*passwordDataLength > incomingPasswordLength) *passwordDataLength = incomingPasswordLength;
    if (*passwordDataLength > 0) memcpy(passwordData, incomingPassword, *passwordDataLength);
}
// 0x10037D90: always returns false (as in RakNet 2.x).
bool raknet::RakPeer::GetConnectionListImpl(PlayerID* remoteSystems, uint16_t* numberOfSystems) const {
    if (remoteSystemList == nullptr || endThreads == true) {
        *numberOfSystems = 0;
        return false;
    }
    int count = 0;
    if (remoteSystems) {
        for (int index = 0; index < maximumNumberOfPeers; ++index) {
            const RemoteSystemStruct& rs = remoteSystemList[index];
            if (rs.isActive && rs.connectMode == RemoteSystemStruct::CONNECTED) {
                if (count < *numberOfSystems) remoteSystems[count] = rs.playerId;
                ++count;
            }
        }
    } else {
        for (int index = 0; index < maximumNumberOfPeers; ++index) {
            const RemoteSystemStruct& rs = remoteSystemList[index];
            if (rs.isActive && rs.connectMode == RemoteSystemStruct::CONNECTED) ++count;
        }
    }
    *numberOfSystems = static_cast<uint16_t>(count);
    return false;
}
// 0x10037E70
void raknet::RakPeer::DeallocatePacketImpl(Packet* packet) {
    if (packet == nullptr) return;
    if (packet->deleteData && packet->data) samp::crt::Delete(packet->data);
    samp::crt::Free(packet);
}
// 0x10037EA0
uint16_t raknet::RakPeer::GetMaximumNumberOfPeers() const { return maximumNumberOfPeers; }
// 0x10037EB0: SA-MP uses one-byte RPC IDs.
void raknet::RakPeer::RegisterAsRemoteProcedureCallImpl(int* uniqueID, void* functionPointer) {
    if (uniqueID == nullptr) return;
    const char id = *reinterpret_cast<const char*>(uniqueID);
    if (id == 0 || functionPointer == nullptr) return;
    rpcMap.AddIdentifierWithFunction(id, functionPointer, false);
}
// 0x10037EE0
void raknet::RakPeer::RegisterClassMemberRPCImpl(int* uniqueID, void* functionPointer) {
    if (uniqueID == nullptr) return;
    const char id = *reinterpret_cast<const char*>(uniqueID);
    if (id == 0 || functionPointer == nullptr) return;
    rpcMap.AddIdentifierWithFunction(id, functionPointer, true);
}
// 0x10037F10: empty in SA-MP.
void raknet::RakPeer::UnregisterAsRemoteProcedureCallImpl(int*) {}
// 0x10037F20
PlayerID raknet::RakPeer::GetPlayerIDFromIndex(int index) {
    if (index >= 0 && index < maximumNumberOfPeers)
        if (remoteSystemList[index].connectMode == RemoteSystemStruct::CONNECTED) return remoteSystemList[index].playerId;
    return Unassigned();
}
// 0x10037FE0
void raknet::RakPeer::SetOccasionalPingImpl(bool doPing) { occasionalPing = doPing; }
// 0x10037FF0
void raknet::RakPeer::SetOfflinePingResponse(const char* data, unsigned length) {
    OfflinePingMutex(this)->Lock();
    BitStream* response = AsBitStream(offlinePingResponse);
    response->Reset();
    if (data && length > 0) response->Write(data, static_cast<int>(length));
    OfflinePingMutex(this)->Unlock();
}

// ---- Addresses ----

// 0x10038040
PlayerID raknet::RakPeer::GetInternalIDImpl() const { return myPlayerId; }
// 0x10038060
PlayerID raknet::RakPeer::GetExternalIDImpl(PlayerID target) const {
    PlayerID inactiveExternalId = Unassigned();
    for (unsigned i = 0; i < maximumNumberOfPeers; i++) {
        const RemoteSystemStruct& rs = remoteSystemList[i];
        if (rs.playerId == target || target == Unassigned()) {
            if (rs.isActive) return rs.myExternalPlayerId;
            inactiveExternalId = rs.myExternalPlayerId;
        }
    }
    return inactiveExternalId;
}
// 0x10038120
bool raknet::RakPeer::SetMTUSizeImpl(int size) {
    if (IsActive()) return false;
    if (size < kMinMTU) size = kMinMTU;
    else if (size > kMaxMTU) size = kMaxMTU;
    MTUSize = size;
    return true;
}
// 0x10038170
int raknet::RakPeer::GetMTUSizeImpl() const { return MTUSize; }
// 0x10038180
unsigned raknet::RakPeer::GetNumberOfAddresses() {
    char ipList[kMaxLocalIPs][16];
    memset(ipList, 0, sizeof(ipList));
    GetMyIP(ipList);
    unsigned i = 0;
    while (ipList[i][0]) i++;
    return i;
}
// 0x100381D0
const char* raknet::RakPeer::PlayerIDToDottedIPImpl(PlayerID playerId) const {
    return samp::imports::InetNtoa(playerId.binaryAddress);
}
// 0x100381E0
const char* raknet::RakPeer::GetLocalIP(unsigned index) {
    auto* ipList = reinterpret_cast<char(*)[16]>(samp::VA(0x10118D10));   // static char ipList[10][16]
    if (index >= kMaxLocalIPs) index = kMaxLocalIPs - 1;
    memset(ipList, 0, sizeof(IpList));
    GetMyIP(ipList);
    return ipList[index];
}
// 0x10038220
void raknet::RakPeer::AllowConnectionResponseIPMigrationImpl(bool allow) { allowConnectionResponseIPMigration = allow; }
// 0x10038570
void raknet::RakPeer::IPToPlayerID(const char* host, uint16_t remotePort, PlayerID* playerID) {
    if (host == nullptr) return;
    playerID->binaryAddress = samp::imports::InetAddr(host);
    playerID->port = remotePort;
}
// 0x100385A0
uint16_t raknet::RakPeer::GetNumberOfRemoteInitiatedConnections() const {
    if (remoteSystemList == nullptr || endThreads == true) return 0;
    uint16_t numberOfIncomingConnections = 0;
    for (uint16_t i = 0; i < maximumNumberOfPeers; i++) {
        const RemoteSystemStruct& rs = remoteSystemList[i];
        if (rs.isActive && rs.weInitiatedTheConnection == false && rs.connectMode == RemoteSystemStruct::CONNECTED)
            numberOfIncomingConnections++;
    }
    return numberOfIncomingConnections;
}

// ---- Reliability layer ----

// 0x10038230
void raknet::RakPeer::SetSplitMessageProgressInterval(int interval) {
    splitMessageProgressInterval = interval;
    for (uint16_t i = 0; i < maximumNumberOfPeers; i++)
        remoteSystemList[i].ReliabilityLayer()->SetSplitMessageProgressInterval(splitMessageProgressInterval);
}
// 0x10038280
void raknet::RakPeer::SetUnreliableTimeout(unsigned timeoutMS) {
    unreliableTimeout = timeoutMS;
    for (uint16_t i = 0; i < maximumNumberOfPeers; i++)
        remoteSystemList[i].ReliabilityLayer()->SetUnreliableTimeout(unreliableTimeout);
}

// ---- Compression ----

// 0x100382D0
void raknet::RakPeer::SetCompileFrequencyTableImpl(bool doCompile) { trackFrequencyTable = doCompile; }
// 0x100382E0
bool raknet::RakPeer::GetOutgoingFrequencyTableImpl(unsigned* outputFrequencyTable) {
    if (IsActive()) return false;
    if (trackFrequencyTable == false) return false;
    memcpy(outputFrequencyTable, frequencyTable, sizeof(frequencyTable));
    return true;
}
// 0x10038320
bool raknet::RakPeer::GenerateCompressionLayerImpl(unsigned* inputFrequencyTable, bool inputLayer) {
    if (IsActive()) return false;
    VCall<bool, 0xDC>(inputLayer);   // DeleteCompressionLayer
    void* mem = samp::crt::New(0x604);
    HuffmanEncodingTree* tree = mem ? static_cast<raknet::HuffmanEncodingTree*>(mem)->Construct() : nullptr;
    if (inputLayer) inputTree = tree;
    else outputTree = tree;
    tree->GenerateFromFrequencyTable(inputFrequencyTable);
    return true;
}
// 0x10038410
float raknet::RakPeer::GetCompressionRatioImpl() const { return RatioOf(compressedBytesSent, rawBytesSent); }
// 0x10038450
float raknet::RakPeer::GetDecompressionRatioImpl() const { return RatioOf(compressedBytesReceived, rawBytesReceived); }

// ---- Router and network simulator ----

// 0x10038490
void raknet::RakPeer::SetRouterInterfaceImpl(void* routerInterface) { router = routerInterface; }
// 0x100384A0
void raknet::RakPeer::RemoveRouterInterfaceImpl(void* routerInterface) {
    if (router == routerInterface) router = nullptr;
}
// 0x100384C0
void raknet::RakPeer::ApplyNetworkSimulatorImpl(double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance) {
    if (remoteSystemList) {
        for (uint16_t i = 0; i < maximumNumberOfPeers; i++)
            remoteSystemList[i].ReliabilityLayer()->ApplyNetworkSimulator(maxSendBPS, minExtraPing, extraPingVariance);
    }
    _maxSendBPS = maxSendBPS;
    _minExtraPing = minExtraPing;
    _extraPingVariance = extraPingVariance;
}
// 0x10038540
bool raknet::RakPeer::IsNetworkSimulatorActiveImpl() { return _maxSendBPS > 0 || _minExtraPing > 0 || _extraPingVariance > 0; }

void InjectRakPeerSettingsHooks() {
    RH_FN("RakNetworkFactory::GetRakClientInterface", 0x10037170, &raknet::GetRakClientInterface);
    RH_FN("RakNetworkFactory::DestroyRakClientInterface", 0x10037680, &raknet::DestroyRakClientInterface);
    RH_METHOD("RakPeerInterface::~RakPeerInterface", 0x100378E0, &raknet::RakPeerInterface::Destruct);
    RH_METHOD("RakPeerInterface::`scalar deleting destructor'", 0x100378F0, &raknet::RakPeerInterface::ScalarDelete);
    RH_FN("RakPeer::PlayerIDAndIndexComp", 0x10037B60, &raknet::PlayerIDAndIndexComp);
    RH_FN("RakPeer::AllocPacket", 0x10037B90, &raknet::AllocPacket);
    RH_FN("RakPeer::AllocPacket(data)", 0x10037BB0, &raknet::AllocPacketWithData);
    RH_METHOD("RakPeerInterface::RakPeerInterface", 0x10037BF0, &raknet::RakPeerInterface::Construct);
    RH_METHOD("RemoteSystemStruct::RemoteSystemStruct", 0x10037C00, &raknet::RemoteSystemStruct::Construct);
    RH_METHOD("RemoteSystemStruct::~RemoteSystemStruct", 0x10037C60, &raknet::RemoteSystemStruct::Destruct);
    RH_METHOD("RakPeer::DisableSecurity", 0x10037CC0, &raknet::RakPeer::DisableSecurity);
    RH_METHOD("RakPeer::SetMaximumIncomingConnections", 0x10037CD0, &raknet::RakPeer::SetMaximumIncomingConnections);
    RH_METHOD("RakPeer::GetMaximumIncomingConnections", 0x10037CE0, &raknet::RakPeer::GetMaximumIncomingConnections);
    RH_METHOD("RakPeer::SetIncomingPassword", 0x10037CF0, &raknet::RakPeer::SetIncomingPassword);
    RH_METHOD("RakPeer::GetIncomingPassword", 0x10037D40, &raknet::RakPeer::GetIncomingPassword);
    RH_METHOD("RakPeer::GetConnectionList", 0x10037D90, &raknet::RakPeer::GetConnectionListImpl);
    RH_METHOD("RakPeer::DeallocatePacket", 0x10037E70, &raknet::RakPeer::DeallocatePacketImpl);
    RH_METHOD("RakPeer::GetMaximumNumberOfPeers", 0x10037EA0, &raknet::RakPeer::GetMaximumNumberOfPeers);
    RH_METHOD("RakPeer::RegisterAsRemoteProcedureCall", 0x10037EB0, &raknet::RakPeer::RegisterAsRemoteProcedureCallImpl);
    RH_METHOD("RakPeer::RegisterClassMemberRPC", 0x10037EE0, &raknet::RakPeer::RegisterClassMemberRPCImpl);
    RH_METHOD("RakPeer::UnregisterAsRemoteProcedureCall", 0x10037F10, &raknet::RakPeer::UnregisterAsRemoteProcedureCallImpl);
    RH_METHOD("RakPeer::GetPlayerIDFromIndex", 0x10037F20, &raknet::RakPeer::GetPlayerIDFromIndex);
    RH_METHOD("RakPeer::SetOccasionalPing", 0x10037FE0, &raknet::RakPeer::SetOccasionalPingImpl);
    RH_METHOD("RakPeer::SetOfflinePingResponse", 0x10037FF0, &raknet::RakPeer::SetOfflinePingResponse);
    RH_METHOD("RakPeer::GetInternalID", 0x10038040, &raknet::RakPeer::GetInternalIDImpl);
    RH_METHOD("RakPeer::GetExternalID", 0x10038060, &raknet::RakPeer::GetExternalIDImpl);
    RH_METHOD("RakPeer::SetMTUSize", 0x10038120, &raknet::RakPeer::SetMTUSizeImpl);
    RH_METHOD("RakPeer::GetMTUSize", 0x10038170, &raknet::RakPeer::GetMTUSizeImpl);
    RH_METHOD("RakPeer::GetNumberOfAddresses", 0x10038180, &raknet::RakPeer::GetNumberOfAddresses);
    RH_METHOD("RakPeer::PlayerIDToDottedIP", 0x100381D0, &raknet::RakPeer::PlayerIDToDottedIPImpl);
    RH_METHOD("RakPeer::GetLocalIP", 0x100381E0, &raknet::RakPeer::GetLocalIP);
    RH_METHOD("RakPeer::AllowConnectionResponseIPMigration", 0x10038220, &raknet::RakPeer::AllowConnectionResponseIPMigrationImpl);
    RH_METHOD("RakPeer::SetSplitMessageProgressInterval", 0x10038230, &raknet::RakPeer::SetSplitMessageProgressInterval);
    RH_METHOD("RakPeer::SetUnreliableTimeout", 0x10038280, &raknet::RakPeer::SetUnreliableTimeout);
    RH_METHOD("RakPeer::SetCompileFrequencyTable", 0x100382D0, &raknet::RakPeer::SetCompileFrequencyTableImpl);
    RH_METHOD("RakPeer::GetOutgoingFrequencyTable", 0x100382E0, &raknet::RakPeer::GetOutgoingFrequencyTableImpl);
    RH_METHOD("RakPeer::GenerateCompressionLayer", 0x10038320, &raknet::RakPeer::GenerateCompressionLayerImpl);
    RH_METHOD("RakPeer::GetCompressionRatio", 0x10038410, &raknet::RakPeer::GetCompressionRatioImpl);
    RH_METHOD("RakPeer::GetDecompressionRatio", 0x10038450, &raknet::RakPeer::GetDecompressionRatioImpl);
    RH_METHOD("RakPeer::SetRouterInterface", 0x10038490, &raknet::RakPeer::SetRouterInterfaceImpl);
    RH_METHOD("RakPeer::RemoveRouterInterface", 0x100384A0, &raknet::RakPeer::RemoveRouterInterfaceImpl);
    RH_METHOD("RakPeer::ApplyNetworkSimulator", 0x100384C0, &raknet::RakPeer::ApplyNetworkSimulatorImpl);
    RH_METHOD("RakPeer::IsNetworkSimulatorActive", 0x10038540, &raknet::RakPeer::IsNetworkSimulatorActiveImpl);
    RH_METHOD("RakPeer::IPToPlayerID", 0x10038570, &raknet::RakPeer::IPToPlayerID);
    RH_METHOD("RakPeer::GetNumberOfRemoteInitiatedConnections", 0x100385A0, &raknet::RakPeer::GetNumberOfRemoteInitiatedConnections);
}
