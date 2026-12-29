// RakNet 2.x RakClient (RakClient.cpp, 0x10033910–0x10034AC6): the client wrapper around RakPeer.
// The object is 0x3247 bytes (packing 1): RakPeer at +0, RakClientInterface (vtable 0x100E75C8) at +0xDDE.
// Methods that sit in the interface's vtable directly get this = the interface (RakClientIface);
// the rest go through a `sub ecx, 0xDDE` thunk with this = the object (RakClient).
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "BitStream.h"
#include "RakClient.h"
#include "RakPeer.h"

namespace raknet {
constexpr uintptr_t kIfaceOffset = 0xDDE;

#pragma pack(push, 1)
struct RemoteSystemPrefix {   // RakPeer::RemoteSystemStruct, only the beginning
    bool isActive;
    PlayerID playerId;
};
struct OtherSystemStruct {
    PlayerID playerId;               // +0x00
    int16_t ping;                    // +0x06
    uint8_t staticData[0x111];       // +0x08 BitStream (without tail padding)
    bool isActive;                   // +0x119

    BitStream* StaticData() { return reinterpret_cast<BitStream*>(staticData); }
    OtherSystemStruct* Construct();  // 0x10033940
    void Destruct();                 // 0x10033950
};
VALIDATE_SIZE(OtherSystemStruct, 0x11A);

class RakClient {
public:
    RakPeer* Peer() const { return reinterpret_cast<RakPeer*>(const_cast<RakClient*>(this)); }   // the base class, at +0

    RakClient* Construct();                                         // 0x10034460
    void Destruct();                                                // 0x10033960
    RakClient* ScalarDelete(unsigned flags);                        // 0x10034510
    Packet* Receive();                                              // 0x10034530
    int GetOtherClientIndexByPlayerID(PlayerID playerId);           // 0x10034280
    int GetFreeOtherClientIndex();                                  // 0x100342C0

    // Direct RakPeer wrappers (tail jmps in the original).
    void Disconnect(unsigned blockDuration, uint8_t orderingChannel);
    void DeallocatePacket(Packet* packet);
    bool GenerateCompressionLayer(unsigned* inputFrequencyTable, bool inputLayer);
    bool DeleteCompressionLayer(bool inputLayer);
    void RegisterAsRemoteProcedureCall(int* uniqueID, void* functionPointer);
    void RegisterClassMemberRPC(int* uniqueID, void* functionPointer);
    void UnregisterAsRemoteProcedureCall(int* uniqueID);
    float GetCompressionRatio() const;
    float GetDecompressionRatio() const;
    void AttachPlugin(void* plugin);
    void DetachPlugin(void* plugin);
    PlayerID GetInternalID() const;
    const char* PlayerIDToDottedIP(PlayerID playerId) const;
    void PushBackPacket(Packet* packet, bool pushAtHead);
    void SetRouterInterface(void* routerInterface);
    void RemoveRouterInterface(void* routerInterface);
    bool SetMTUSize(int size);
    int GetMTUSize() const;
    void AllowConnectionResponseIPMigration(bool allow);
    void AdvertiseSystem(const char* host, uint16_t remotePort, const char* data, int dataLength);
    void ApplyNetworkSimulator(double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance);
    bool IsNetworkSimulatorActive();

    void* vtbl;                              // +0x00 RakPeer vtable 0x100E76A8
    uint8_t peer0[0x330];
    RemoteSystemPrefix* remoteSystemList;    // +0x334
    uint8_t peer1[0xDDE - 0x338];
    void* ifaceVtbl;                         // +0xDDE
    uint8_t password[0x111];                 // +0xDE2 BitStream
    OtherSystemStruct otherClients[32];      // +0xEF3
    unsigned seed;                           // +0x3233
    unsigned nextSeed;                       // +0x3237
    unsigned nextSeedUpdate;                 // +0x323B
    uint16_t localPlayerIndex;               // +0x323F
    PlayerID externalPlayerID;               // +0x3241

    BitStream* Password() { return reinterpret_cast<BitStream*>(password); }
    BitStream* LocalStaticData() { return reinterpret_cast<BitStream*>(reinterpret_cast<uint8_t*>(this) + 0xB); }  // RakPeer::localStaticData
};
#pragma pack(pop)
VALIDATE_OFFSET(RakClient, remoteSystemList, 0x334);
VALIDATE_OFFSET(RakClient, ifaceVtbl, 0xDDE);
VALIDATE_OFFSET(RakClient, otherClients, 0xEF3);
VALIDATE_OFFSET(RakClient, localPlayerIndex, 0x323F);
VALIDATE_SIZE(RakClient, 0x3247);

// RakClientInterface inside RakClient: this = object + 0xDDE.
class RakClientIface {
public:
    RakClient* Self() { return reinterpret_cast<RakClient*>(reinterpret_cast<uint8_t*>(this) - kIfaceOffset); }
    const RakClient* Self() const { return reinterpret_cast<const RakClient*>(reinterpret_cast<const uint8_t*>(this) - kIfaceOffset); }

    // The base RakClientInterface (vtable 0x100E74E8).
    RakClientIface* BaseConstruct();                                // 0x10033930
    RakClientIface* BaseScalarDelete(unsigned flags);               // 0x10033910

    RakClient* ScalarDeleteThunk(unsigned flags);                   // 0x100342F0
    bool Connect(const char* host, uint16_t serverPort, uint16_t clientPort, unsigned depreciated, int threadSleepTimer);
    void DisconnectThunk(unsigned blockDuration, uint8_t orderingChannel);
    void InitializeSecurity(const char* privKeyP, const char* privKeyQ);
    void SetPassword(const char* password);
    bool HasPassword() const;
    bool SendBitStream(BitStream* bitStream, int priority, int reliability, char orderingChannel);
    bool SendData(const char* data, int length, int priority, int reliability, char orderingChannel);
    Packet* ReceiveThunk();
    void DeallocatePacketThunk(Packet* packet);
    void PingServerAddr(const char* host, uint16_t serverPort, uint16_t clientPort, bool onlyReplyOnAcceptingConnections);
    void PingServer();
    int GetAveragePing();
    int GetLastPing();
    int GetLowestPing();
    int GetPlayerPing(PlayerID playerId);
    void StartOccasionalPing();
    void StopOccasionalPing();
    bool IsConnected() const;
    unsigned GetSynchronizedRandomInteger() const;
    bool GenerateCompressionLayerThunk(unsigned* inputFrequencyTable, bool inputLayer);
    bool DeleteCompressionLayerThunk(bool inputLayer);
    void RegisterAsRemoteProcedureCallThunk(int* uniqueID, void* functionPointer);
    void RegisterClassMemberRPCThunk(int* uniqueID, void* functionPointer);
    void UnregisterAsRemoteProcedureCallThunk(int* uniqueID);
    bool RPC(int* uniqueID, BitStream* parameters, int priority, int reliability, char orderingChannel, bool shiftTimestamp);
    bool RPCNetworkID(int* uniqueID, BitStream* parameters, int priority, int reliability, char orderingChannel,
                      bool shiftTimestamp, NetworkID networkID, BitStream* replyFromTarget);
    bool RPCData(int* uniqueID, const char* data, unsigned bitLength, int priority, int reliability, char orderingChannel,
                 bool shiftTimestamp, NetworkID networkID, BitStream* replyFromTarget);
    void SetTrackFrequencyTable(bool b);
    bool GetSendFrequencyTable(unsigned* outputFrequencyTable);
    float GetCompressionRatioThunk() const;
    float GetDecompressionRatioThunk() const;
    void AttachPluginThunk(void* plugin);
    void DetachPluginThunk(void* plugin);
    BitStream* GetStaticServerData();
    void SetStaticServerData(const char* data, int length);
    BitStream* GetStaticClientData(PlayerID playerId);
    void SetStaticClientData(PlayerID playerId, const char* data, int length);
    void SendStaticClientDataToServer();
    PlayerID GetServerID() const;
    PlayerID GetPlayerID() const;
    PlayerID GetInternalIDThunk() const;
    const char* PlayerIDToDottedIPThunk(PlayerID playerId) const;
    void PushBackPacketThunk(Packet* packet, bool pushAtHead);
    void SetRouterInterfaceThunk(void* routerInterface);
    void RemoveRouterInterfaceThunk(void* routerInterface);
    void SetTimeoutTime(unsigned timeMS);
    bool SetMTUSizeThunk(int size);
    int GetMTUSizeThunk() const;
    void AllowConnectionResponseIPMigrationThunk(bool allow);
    void AdvertiseSystemThunk(const char* host, uint16_t remotePort, const char* data, int dataLength);
    void* GetStatistics();
    void ApplyNetworkSimulatorThunk(double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance);
    bool IsNetworkSimulatorActiveThunk();
    uint16_t GetPlayerIndex();
};
} // namespace raknet

using raknet::BitStream;
using raknet::NetworkID;
using raknet::Packet;
using raknet::PlayerID;
using raknet::RakClient;
using raknet::RakClientIface;

namespace {
constexpr int kOtherClients = 32;
constexpr unsigned kSeedUpdateInterval = 9000;   // the seeds are updated every 9 s

int BitsToBytes(int bits) { return (bits + 7) >> 3; }

const PlayerID& ServerID(const RakClient* c) { return c->remoteSystemList->playerId; }   // remoteSystemList[0].playerId

// RakPeer methods.
namespace peer {
void Disconnect(const RakClient* c, unsigned blockDuration, uint8_t channel) { c->Peer()->Disconnect(blockDuration, channel); }
bool Initialize(const RakClient* c, uint16_t maxConnections, uint16_t localPort, int threadSleepTimer, const char* forceHostAddress) {
    return c->Peer()->Initialize(maxConnections, localPort, threadSleepTimer, forceHostAddress);
}
bool Connect(const RakClient* c, const char* host, uint16_t remotePort, const char* passwordData, int passwordDataLength) {
    return c->Peer()->Connect(host, remotePort, passwordData, passwordDataLength);
}
}
} // namespace

// ---- RakClientInterface (base, abstract) ----

// 0x10033930
RakClientIface* raknet::RakClientIface::BaseConstruct() {
    *reinterpret_cast<uintptr_t*>(this) = samp::VA(0x100E74E8);
    return this;
}
// 0x10033910
RakClientIface* raknet::RakClientIface::BaseScalarDelete(unsigned flags) {
    *reinterpret_cast<uintptr_t*>(this) = samp::VA(0x100E74E8);
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

// ---- OtherSystemStruct ----

// 0x10033940
raknet::OtherSystemStruct* raknet::OtherSystemStruct::Construct() {
    StaticData()->Construct();
    return this;
}
// 0x10033950
void raknet::OtherSystemStruct::Destruct() { StaticData()->Destruct(); }

// ---- RakClient ----

// 0x10034460
RakClient* raknet::RakClient::Construct() {
    Peer()->Construct();
    ifaceVtbl = reinterpret_cast<void*>(samp::VA(0x100E74E8));             // RakClientInterface::RakClientInterface
    vtbl = reinterpret_cast<void*>(samp::VA(0x100E76A8));
    ifaceVtbl = reinterpret_cast<void*>(samp::VA(0x100E75C8));
    Password()->Construct();
    samp::crt::EhVectorConstructorIterator(otherClients, sizeof(OtherSystemStruct), kOtherClients, samp::VA(0x10033940),
                                           samp::VA(0x10033950));
    for (unsigned i = 0; i < kOtherClients; i++) otherClients[i].isActive = false;
    nextSeedUpdate = 0;
    return this;
}
// 0x10033960
void raknet::RakClient::Destruct() {
    vtbl = reinterpret_cast<void*>(samp::VA(0x100E76A8));
    ifaceVtbl = reinterpret_cast<void*>(samp::VA(0x100E75C8));
    samp::crt::EhVectorDestructorIterator(otherClients, sizeof(OtherSystemStruct), kOtherClients, samp::VA(0x10033950));
    Password()->Destruct();
    ifaceVtbl = reinterpret_cast<void*>(samp::VA(0x100E74E8));             // ~RakClientInterface
    Peer()->Destruct();
}
// 0x10034510
RakClient* raknet::RakClient::ScalarDelete(unsigned flags) {
    Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}
// 0x100342F0
RakClient* raknet::RakClientIface::ScalarDeleteThunk(unsigned flags) { return Self()->ScalarDelete(flags); }

// 0x10034280
int raknet::RakClient::GetOtherClientIndexByPlayerID(PlayerID playerId) {
    for (unsigned i = 0; i < kOtherClients; i++)
        if (otherClients[i].playerId == playerId) return static_cast<int>(i);
    return -1;
}
// 0x100342C0
int raknet::RakClient::GetFreeOtherClientIndex() {
    for (unsigned i = 0; i < kOtherClients; i++)
        if (!otherClients[i].isActive) return static_cast<int>(i);
    return -1;
}

// 0x10034530: handles the client's internal packets on top of RakPeer::Receive.
Packet* raknet::RakClient::Receive() {
    Packet* packet = Peer()->Receive();
    if (!packet) return packet;
    auto deallocate = [this](Packet* p) {                                    // the virtual DeallocatePacket
        reinterpret_cast<void(__thiscall*)(RakClient*, Packet*)>((*reinterpret_cast<uintptr_t**>(this))[0x3C / 4])(this, p);
    };

    BitStream bitStream(reinterpret_cast<const char*>(packet->data), packet->length, false);
    const uint8_t id = packet->data[0];
    if (id == ID_CONNECTION_REQUEST_ACCEPTED) {
        BitStream inBitStream(reinterpret_cast<const char*>(packet->data), packet->length, false);
        uint16_t playerIndex;
        inBitStream.IgnoreBits(8);    // ID_CONNECTION_REQUEST_ACCEPTED
        inBitStream.IgnoreBits(16);   // remotePort
        inBitStream.IgnoreBits(32);   // externalID.binaryAddress
        inBitStream.IgnoreBits(16);   // externalID.port
        inBitStream.Read(playerIndex);
        localPlayerIndex = playerIndex;
        packet->playerIndex = playerIndex;
    } else if (id == 0x2C || id == 0x2D || id == 0x2A || id == 0x2B) {
        // ID_REMOTE_DISCONNECTION_NOTIFICATION / _CONNECTION_LOST / _NEW_INCOMING_CONNECTION / _EXISTING_CONNECTION
        bitStream.IgnoreBits(8);
        bitStream.Read(packet->playerId.binaryAddress);
        bitStream.Read(packet->playerId.port);
        if (!bitStream.Read(packet->playerIndex)) {
            deallocate(packet);
            return nullptr;
        }
        if (packet->data[0] == 0x2A || packet->data[0] == 0x2B) {
            int i = GetOtherClientIndexByPlayerID(packet->playerId);
            if (i >= 0) otherClients[i].isActive = false;
        }
    } else if (id == 0x2E) {   // ID_REMOTE_STATIC_DATA
        bitStream.IgnoreBits(8);
        bitStream.Read(packet->playerId.binaryAddress);
        bitStream.Read(packet->playerId.port);
        bitStream.Read(packet->playerIndex);
        int i = GetOtherClientIndexByPlayerID(packet->playerId);
        if (i < 0) i = GetFreeOtherClientIndex();
        if (i >= 0) {
            otherClients[i].playerId = packet->playerId;
            otherClients[i].isActive = true;
            otherClients[i].StaticData()->Reset();
            const int readBytes = BitsToBytes(bitStream.GetReadOffset());
            otherClients[i].StaticData()->Write(reinterpret_cast<const char*>(bitStream.GetData()) + readBytes,
                                                BitsToBytes(bitStream.GetNumberOfBitsUsed()) - readBytes);
        }
    } else if (id == 0x12) {   // ID_BROADCAST_PINGS
        PlayerID playerId;
        bitStream.IgnoreBits(8);
        for (int i = 0; i < kOtherClients; i++) {
            if (!bitStream.Read(playerId.binaryAddress)) break;
            bitStream.Read(playerId.port);
            int index = GetOtherClientIndexByPlayerID(playerId);
            if (index >= 0) {
                bitStream.Read(otherClients[index].ping);
            } else {
                index = GetFreeOtherClientIndex();
                if (index >= 0) {
                    otherClients[index].isActive = true;
                    bitStream.Read(otherClients[index].ping);
                    otherClients[index].playerId = playerId;
                    otherClients[index].StaticData()->Reset();
                } else {
                    bitStream.IgnoreBits(16);
                }
            }
        }
        deallocate(packet);
        return nullptr;
    } else if (id == ID_TIMESTAMP && packet->length == 14) {
        BitStream inBitStream(reinterpret_cast<const char*>(packet->data), 14, false);
        unsigned timeStamp, in_seed, in_nextSeed;
        uint8_t typeId;
        inBitStream.IgnoreBits(8);   // ID_TIMESTAMP
        inBitStream.Read(timeStamp);
        inBitStream.Read(typeId);
        if (typeId != 0x13) return packet;   // ID_SET_RANDOM_NUMBER_SEED
        inBitStream.Read(in_seed);
        inBitStream.Read(in_nextSeed);
        seed = in_seed;
        nextSeed = in_nextSeed;
        nextSeedUpdate = timeStamp + kSeedUpdateInterval;
        deallocate(packet);
        return nullptr;
    }
    return packet;
}
// 0x10034AC0
Packet* raknet::RakClientIface::ReceiveThunk() { return Self()->Receive(); }

// ---- Connecting ----

// 0x100339F0
bool raknet::RakClientIface::Connect(const char* host, uint16_t serverPort, uint16_t clientPort, unsigned, int threadSleepTimer) {
    RakClient* c = Self();
    peer::Disconnect(c, 100, 0);
    peer::Initialize(c, 1, clientPort, threadSleepTimer, nullptr);
    if (host[0] < '0' || host[0] > '2')
        host = reinterpret_cast<raknet::SocketLayer*>(samp::VA(0x10121911))->DomainNameToIP(host);
    for (int i = 0; i < kOtherClients; i++) {
        c->otherClients[i].isActive = false;
        c->otherClients[i].playerId = UnassignedPlayerID();
        c->otherClients[i].StaticData()->Reset();
    }
    BitStream* pw = c->Password();
    return peer::Connect(c, host, serverPort, reinterpret_cast<const char*>(pw->GetData()), BitsToBytes(pw->GetNumberOfBitsUsed()));
}
// 0x10033AB0
void raknet::RakClient::Disconnect(unsigned blockDuration, uint8_t orderingChannel) { peer::Disconnect(this, blockDuration, orderingChannel); }
// 0x10034300
void raknet::RakClientIface::DisconnectThunk(unsigned blockDuration, uint8_t orderingChannel) { Self()->Disconnect(blockDuration, orderingChannel); }
// 0x10033AC0
void raknet::RakClientIface::InitializeSecurity(const char* privKeyP, const char* privKeyQ) {
    Self()->Peer()->InitializeSecurity(privKeyP, privKeyQ, nullptr, nullptr);
}
// 0x10033AE0
void raknet::RakClientIface::SetPassword(const char* password) {
    BitStream* pw = Self()->Password();
    if (password && password[0]) {
        pw->Reset();
        pw->Write(password, static_cast<int>(strlen(password)) + 1);
    } else {
        pw->Reset();
    }
}
// 0x10033B30
bool raknet::RakClientIface::HasPassword() const {
    return BitsToBytes(const_cast<RakClient*>(Self())->Password()->GetNumberOfBitsUsed()) > 0;
}

// ---- Sending ----

// 0x10033BA0
bool raknet::RakClientIface::SendBitStream(BitStream* bitStream, int priority, int reliability, char orderingChannel) {
    RakClient* c = Self();
    if (!c->remoteSystemList) return false;
    return c->Peer()->SendBitStream(bitStream, static_cast<PacketPriority>(priority), static_cast<PacketReliability>(reliability),
                   orderingChannel, ServerID(c), false);
}
// 0x10033B50
bool raknet::RakClientIface::SendData(const char* data, int length, int priority, int reliability, char orderingChannel) {
    RakClient* c = Self();
    if (!c->remoteSystemList) return false;
    return c->Peer()->SendData(data, length, static_cast<PacketPriority>(priority), static_cast<PacketReliability>(reliability),
                   orderingChannel, ServerID(c), false);
}
// 0x10033BF0
void raknet::RakClient::DeallocatePacket(Packet* packet) { Peer()->DeallocatePacket(packet); }
// 0x10034310
void raknet::RakClientIface::DeallocatePacketThunk(Packet* packet) { Self()->DeallocatePacket(packet); }

// ---- Ping ----

// 0x10033C30
void raknet::RakClientIface::PingServerAddr(const char* host, uint16_t serverPort, uint16_t clientPort, bool onlyReplyOnAcceptingConnections) {
    RakClient* c = Self();
    peer::Initialize(c, 1, clientPort, 0, nullptr);
    c->Peer()->PingHost(host, serverPort, onlyReplyOnAcceptingConnections);
}
// 0x10033C00
void raknet::RakClientIface::PingServer() {
    RakClient* c = Self();
    if (!c->remoteSystemList) return;
    c->Peer()->PingTarget(ServerID(c));
}
// 0x10033C70
int raknet::RakClientIface::GetAveragePing() {
    RakClient* c = Self();
    if (!c->remoteSystemList) return -1;
    return c->Peer()->GetAveragePing(ServerID(c));
}
// 0x10033CA0
int raknet::RakClientIface::GetLastPing() {
    RakClient* c = Self();
    if (!c->remoteSystemList) return -1;
    return c->Peer()->GetLastPing(ServerID(c));
}
// 0x10033CD0
int raknet::RakClientIface::GetLowestPing() {
    RakClient* c = Self();
    if (!c->remoteSystemList) return -1;
    return c->Peer()->GetLowestPing(ServerID(c));
}
// 0x10033D00
int raknet::RakClientIface::GetPlayerPing(PlayerID playerId) {
    RakClient* c = Self();
    for (int i = 0; i < kOtherClients; i++)
        if (c->otherClients[i].playerId == playerId) return c->otherClients[i].ping;
    return -1;
}
// 0x10033D50
void raknet::RakClientIface::StartOccasionalPing() { Self()->Peer()->SetOccasionalPing(true); }
// 0x10033D60
void raknet::RakClientIface::StopOccasionalPing() { Self()->Peer()->SetOccasionalPing(false); }
// 0x10033D70
bool raknet::RakClientIface::IsConnected() const {
    uint16_t numberOfSystems;
    Self()->Peer()->GetConnectionList(nullptr, &numberOfSystems);
    return numberOfSystems == 1;
}
// 0x10033D90
unsigned raknet::RakClientIface::GetSynchronizedRandomInteger() const {
    const RakClient* c = Self();
    if (orig::GetTime() > c->nextSeedUpdate) return c->nextSeed;
    return c->seed;
}

// ---- Compression and RPC ----

// 0x10033DB0
bool raknet::RakClient::GenerateCompressionLayer(unsigned* inputFrequencyTable, bool inputLayer) {
    return Peer()->GenerateCompressionLayer(inputFrequencyTable, inputLayer);
}
// 0x10033DC0
bool raknet::RakClient::DeleteCompressionLayer(bool inputLayer) { return Peer()->DeleteCompressionLayer(inputLayer); }
// 0x10033DD0
void raknet::RakClient::RegisterAsRemoteProcedureCall(int* uniqueID, void* functionPointer) {
    Peer()->RegisterAsRemoteProcedureCall(uniqueID, functionPointer);
}
// 0x10033DE0
void raknet::RakClient::RegisterClassMemberRPC(int* uniqueID, void* functionPointer) {
    Peer()->RegisterClassMemberRPC(uniqueID, functionPointer);
}
// 0x10033DF0
void raknet::RakClient::UnregisterAsRemoteProcedureCall(int* uniqueID) { Peer()->UnregisterAsRemoteProcedureCall(uniqueID); }
// 0x10034320
bool raknet::RakClientIface::GenerateCompressionLayerThunk(unsigned* inputFrequencyTable, bool inputLayer) {
    return Self()->GenerateCompressionLayer(inputFrequencyTable, inputLayer);
}
// 0x10034330
bool raknet::RakClientIface::DeleteCompressionLayerThunk(bool inputLayer) { return Self()->DeleteCompressionLayer(inputLayer); }
// 0x10034340
void raknet::RakClientIface::RegisterAsRemoteProcedureCallThunk(int* uniqueID, void* functionPointer) {
    Self()->RegisterAsRemoteProcedureCall(uniqueID, functionPointer);
}
// 0x10034350
void raknet::RakClientIface::RegisterClassMemberRPCThunk(int* uniqueID, void* functionPointer) {
    Self()->RegisterClassMemberRPC(uniqueID, functionPointer);
}
// 0x10034360
void raknet::RakClientIface::UnregisterAsRemoteProcedureCallThunk(int* uniqueID) { Self()->UnregisterAsRemoteProcedureCall(uniqueID); }

// 0x10033EE0
bool raknet::RakClientIface::RPC(int* uniqueID, BitStream* parameters, int priority, int reliability, char orderingChannel, bool shiftTimestamp) {
    RakClient* c = Self();
    if (!c->remoteSystemList) return false;
    return c->Peer()->RPCBitStream(uniqueID, parameters, static_cast<PacketPriority>(priority),
                   static_cast<PacketReliability>(reliability), orderingChannel, ServerID(c), false, shiftTimestamp, UnassignedNetworkID(), nullptr);
}
// 0x10033E70
bool raknet::RakClientIface::RPCNetworkID(int* uniqueID, BitStream* parameters, int priority, int reliability, char orderingChannel,
                                          bool shiftTimestamp, NetworkID networkID, BitStream* replyFromTarget) {
    RakClient* c = Self();
    if (!c->remoteSystemList) return false;
    return c->Peer()->RPCBitStream(uniqueID, parameters, static_cast<PacketPriority>(priority),
                   static_cast<PacketReliability>(reliability), orderingChannel, ServerID(c), false, shiftTimestamp, networkID, replyFromTarget);
}
// 0x10033E00
bool raknet::RakClientIface::RPCData(int* uniqueID, const char* data, unsigned bitLength, int priority, int reliability, char orderingChannel,
                                     bool shiftTimestamp, NetworkID networkID, BitStream* replyFromTarget) {
    RakClient* c = Self();
    if (!c->remoteSystemList) return false;
    return c->Peer()->RPCData(uniqueID, data, bitLength, static_cast<PacketPriority>(priority),
                   static_cast<PacketReliability>(reliability), orderingChannel, ServerID(c), false, shiftTimestamp, networkID, replyFromTarget);
}

// 0x10033F50
void raknet::RakClientIface::SetTrackFrequencyTable(bool b) { Self()->Peer()->SetCompileFrequencyTable(b); }
// 0x10033F60
bool raknet::RakClientIface::GetSendFrequencyTable(unsigned* outputFrequencyTable) {
    return Self()->Peer()->GetOutgoingFrequencyTable(outputFrequencyTable);
}
// 0x10033F70
float raknet::RakClient::GetCompressionRatio() const { return Peer()->GetCompressionRatio(); }
// 0x10033F80
float raknet::RakClient::GetDecompressionRatio() const { return Peer()->GetDecompressionRatio(); }
// 0x10033F90
void raknet::RakClient::AttachPlugin(void* plugin) { Peer()->AttachPlugin(static_cast<PluginInterface*>(plugin)); }
// 0x10033FA0
void raknet::RakClient::DetachPlugin(void* plugin) { Peer()->DetachPlugin(static_cast<PluginInterface*>(plugin)); }
// 0x10034370
float raknet::RakClientIface::GetCompressionRatioThunk() const { return Self()->GetCompressionRatio(); }
// 0x10034380
float raknet::RakClientIface::GetDecompressionRatioThunk() const { return Self()->GetDecompressionRatio(); }
// 0x10034390
void raknet::RakClientIface::AttachPluginThunk(void* plugin) { Self()->AttachPlugin(plugin); }
// 0x100343A0
void raknet::RakClientIface::DetachPluginThunk(void* plugin) { Self()->DetachPlugin(plugin); }

// ---- Static data ----

// 0x10033FB0
BitStream* raknet::RakClientIface::GetStaticServerData() {
    RakClient* c = Self();
    if (!c->remoteSystemList) return nullptr;
    return c->Peer()->GetRemoteStaticData(ServerID(c));
}
// 0x10033FE0
void raknet::RakClientIface::SetStaticServerData(const char* data, int length) {
    RakClient* c = Self();
    if (!c->remoteSystemList) return;
    c->Peer()->SetRemoteStaticData(ServerID(c), data, length);
}
// 0x100349A0
BitStream* raknet::RakClientIface::GetStaticClientData(PlayerID playerId) {
    RakClient* c = Self();
    if (playerId == UnassignedPlayerID()) return c->LocalStaticData();
    int i = c->GetOtherClientIndexByPlayerID(playerId);
    if (i >= 0) return c->otherClients[i].StaticData();
    return nullptr;
}
// 0x10034A00
void raknet::RakClientIface::SetStaticClientData(PlayerID playerId, const char* data, int length) {
    RakClient* c = Self();
    if (playerId == UnassignedPlayerID()) {
        c->LocalStaticData()->Reset();
        c->LocalStaticData()->Write(data, length);
        return;
    }
    int i = c->GetOtherClientIndexByPlayerID(playerId);
    if (i >= 0) {
        c->otherClients[i].StaticData()->Reset();
        c->otherClients[i].StaticData()->Write(data, length);
    } else {
        c->Peer()->SetRemoteStaticData(playerId, data, length);
    }
}
// 0x10034020
void raknet::RakClientIface::SendStaticClientDataToServer() {
    RakClient* c = Self();
    if (!c->remoteSystemList) return;
    c->Peer()->SendStaticData(ServerID(c));
}

// ---- Addresses ----

// 0x10034050
PlayerID raknet::RakClientIface::GetServerID() const {
    const RakClient* c = Self();
    if (!c->remoteSystemList) return UnassignedPlayerID();
    return ServerID(c);
}
// 0x10034090
PlayerID raknet::RakClientIface::GetPlayerID() const {
    const RakClient* c = Self();
    if (!c->remoteSystemList) return UnassignedPlayerID();
    // More precisely, GetExternalID: this is our external address as the server sees it.
    PlayerID myID = c->Peer()->GetExternalID(ServerID(c));
    if (myID == UnassignedPlayerID()) return c->GetInternalID();
    return myID;
}
// 0x10034130
PlayerID raknet::RakClient::GetInternalID() const { return Peer()->GetInternalID(); }
// 0x10034150
const char* raknet::RakClient::PlayerIDToDottedIP(PlayerID playerId) const {
    return Peer()->PlayerIDToDottedIP(playerId);
}
// 0x100343B0
PlayerID raknet::RakClientIface::GetInternalIDThunk() const { return Self()->GetInternalID(); }
// 0x100343C0
const char* raknet::RakClientIface::PlayerIDToDottedIPThunk(PlayerID playerId) const { return Self()->PlayerIDToDottedIP(playerId); }

// ---- Other RakPeer wrappers ----

// 0x10034170
void raknet::RakClient::PushBackPacket(Packet* packet, bool pushAtHead) { Peer()->PushBackPacket(packet, pushAtHead); }
// 0x10034180
void raknet::RakClient::SetRouterInterface(void* routerInterface) { Peer()->SetRouterInterface(routerInterface); }
// 0x10034190
void raknet::RakClient::RemoveRouterInterface(void* routerInterface) { Peer()->RemoveRouterInterface(routerInterface); }
// 0x100341E0
bool raknet::RakClient::SetMTUSize(int size) { return Peer()->SetMTUSize(size); }
// 0x100341F0
int raknet::RakClient::GetMTUSize() const { return Peer()->GetMTUSize(); }
// 0x10034200
void raknet::RakClient::AllowConnectionResponseIPMigration(bool allow) { Peer()->AllowConnectionResponseIPMigration(allow); }
// 0x10034210
void raknet::RakClient::AdvertiseSystem(const char* host, uint16_t remotePort, const char* data, int dataLength) {
    Peer()->AdvertiseSystem(host, remotePort, data, dataLength);
}
// 0x10034250
void raknet::RakClient::ApplyNetworkSimulator(double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance) {
    Peer()->ApplyNetworkSimulator(maxSendBPS, minExtraPing, extraPingVariance);
}
// 0x10034270
bool raknet::RakClient::IsNetworkSimulatorActive() { return Peer()->IsNetworkSimulatorActive(); }

// 0x100343D0
void raknet::RakClientIface::PushBackPacketThunk(Packet* packet, bool pushAtHead) { Self()->PushBackPacket(packet, pushAtHead); }
// 0x100343E0
void raknet::RakClientIface::SetRouterInterfaceThunk(void* routerInterface) { Self()->SetRouterInterface(routerInterface); }
// 0x100343F0
void raknet::RakClientIface::RemoveRouterInterfaceThunk(void* routerInterface) { Self()->RemoveRouterInterface(routerInterface); }
// 0x100341A0
void raknet::RakClientIface::SetTimeoutTime(unsigned timeMS) {
    // GetServerID is called virtually (interface slot 0x9C).
    PlayerID tmp;
    PlayerID* server = reinterpret_cast<PlayerID*(__thiscall*)(RakClientIface*, PlayerID*)>(
        (*reinterpret_cast<uintptr_t**>(this))[0x9C / 4])(this, &tmp);
    Self()->Peer()->SetTimeoutTime(timeMS, *server);
}
// 0x10034400
bool raknet::RakClientIface::SetMTUSizeThunk(int size) { return Self()->SetMTUSize(size); }
// 0x10034410
int raknet::RakClientIface::GetMTUSizeThunk() const { return Self()->GetMTUSize(); }
// 0x10034420
void raknet::RakClientIface::AllowConnectionResponseIPMigrationThunk(bool allow) { Self()->AllowConnectionResponseIPMigration(allow); }
// 0x10034430
void raknet::RakClientIface::AdvertiseSystemThunk(const char* host, uint16_t remotePort, const char* data, int dataLength) {
    Self()->AdvertiseSystem(host, remotePort, data, dataLength);
}
// 0x10034220: the original doesn't check remoteSystemList.
void* raknet::RakClientIface::GetStatistics() {
    RakClient* c = Self();
    return c->Peer()->GetStatistics(ServerID(c));
}
// 0x10034440
void raknet::RakClientIface::ApplyNetworkSimulatorThunk(double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance) {
    Self()->ApplyNetworkSimulator(maxSendBPS, minExtraPing, extraPingVariance);
}
// 0x10034450
bool raknet::RakClientIface::IsNetworkSimulatorActiveThunk() { return Self()->IsNetworkSimulatorActive(); }
// 0x100342E0
uint16_t raknet::RakClientIface::GetPlayerIndex() { return Self()->localPlayerIndex; }

void InjectRakClientHooks() {
    RH_METHOD("RakClientInterface::`scalar deleting destructor'", 0x10033910, &raknet::RakClientIface::BaseScalarDelete);
    RH_METHOD("RakClientInterface::RakClientInterface", 0x10033930, &raknet::RakClientIface::BaseConstruct);
    RH_METHOD("OtherSystemStruct::OtherSystemStruct", 0x10033940, &raknet::OtherSystemStruct::Construct);
    RH_METHOD("OtherSystemStruct::~OtherSystemStruct", 0x10033950, &raknet::OtherSystemStruct::Destruct);
    RH_METHOD("RakClient::~RakClient", 0x10033960, &raknet::RakClient::Destruct);
    RH_METHOD("RakClient::Connect", 0x100339F0, &raknet::RakClientIface::Connect);
    RH_METHOD("RakClient::Disconnect", 0x10033AB0, &raknet::RakClient::Disconnect);
    RH_METHOD("RakClient::InitializeSecurity", 0x10033AC0, &raknet::RakClientIface::InitializeSecurity);
    RH_METHOD("RakClient::SetPassword", 0x10033AE0, &raknet::RakClientIface::SetPassword);
    RH_METHOD("RakClient::HasPassword", 0x10033B30, &raknet::RakClientIface::HasPassword);
    RH_METHOD("RakClient::Send(data)", 0x10033B50, &raknet::RakClientIface::SendData);
    RH_METHOD("RakClient::Send(bitStream)", 0x10033BA0, &raknet::RakClientIface::SendBitStream);
    RH_METHOD("RakClient::DeallocatePacket", 0x10033BF0, &raknet::RakClient::DeallocatePacket);
    RH_METHOD("RakClient::PingServer", 0x10033C00, &raknet::RakClientIface::PingServer);
    RH_METHOD("RakClient::PingServer(host)", 0x10033C30, &raknet::RakClientIface::PingServerAddr);
    RH_METHOD("RakClient::GetAveragePing", 0x10033C70, &raknet::RakClientIface::GetAveragePing);
    RH_METHOD("RakClient::GetLastPing", 0x10033CA0, &raknet::RakClientIface::GetLastPing);
    RH_METHOD("RakClient::GetLowestPing", 0x10033CD0, &raknet::RakClientIface::GetLowestPing);
    RH_METHOD("RakClient::GetPlayerPing", 0x10033D00, &raknet::RakClientIface::GetPlayerPing);
    RH_METHOD("RakClient::StartOccasionalPing", 0x10033D50, &raknet::RakClientIface::StartOccasionalPing);
    RH_METHOD("RakClient::StopOccasionalPing", 0x10033D60, &raknet::RakClientIface::StopOccasionalPing);
    RH_METHOD("RakClient::IsConnected", 0x10033D70, &raknet::RakClientIface::IsConnected);
    RH_METHOD("RakClient::GetSynchronizedRandomInteger", 0x10033D90, &raknet::RakClientIface::GetSynchronizedRandomInteger);
    RH_METHOD("RakClient::GenerateCompressionLayer", 0x10033DB0, &raknet::RakClient::GenerateCompressionLayer);
    RH_METHOD("RakClient::DeleteCompressionLayer", 0x10033DC0, &raknet::RakClient::DeleteCompressionLayer);
    RH_METHOD("RakClient::RegisterAsRemoteProcedureCall", 0x10033DD0, &raknet::RakClient::RegisterAsRemoteProcedureCall);
    RH_METHOD("RakClient::RegisterClassMemberRPC", 0x10033DE0, &raknet::RakClient::RegisterClassMemberRPC);
    RH_METHOD("RakClient::UnregisterAsRemoteProcedureCall", 0x10033DF0, &raknet::RakClient::UnregisterAsRemoteProcedureCall);
    RH_METHOD("RakClient::RPC(data)", 0x10033E00, &raknet::RakClientIface::RPCData);
    RH_METHOD("RakClient::RPC(networkID)", 0x10033E70, &raknet::RakClientIface::RPCNetworkID);
    RH_METHOD("RakClient::RPC", 0x10033EE0, &raknet::RakClientIface::RPC);
    RH_METHOD("RakClient::SetTrackFrequencyTable", 0x10033F50, &raknet::RakClientIface::SetTrackFrequencyTable);
    RH_METHOD("RakClient::GetSendFrequencyTable", 0x10033F60, &raknet::RakClientIface::GetSendFrequencyTable);
    RH_METHOD("RakClient::GetCompressionRatio", 0x10033F70, &raknet::RakClient::GetCompressionRatio);
    RH_METHOD("RakClient::GetDecompressionRatio", 0x10033F80, &raknet::RakClient::GetDecompressionRatio);
    RH_METHOD("RakClient::AttachPlugin", 0x10033F90, &raknet::RakClient::AttachPlugin);
    RH_METHOD("RakClient::DetachPlugin", 0x10033FA0, &raknet::RakClient::DetachPlugin);
    RH_METHOD("RakClient::GetStaticServerData", 0x10033FB0, &raknet::RakClientIface::GetStaticServerData);
    RH_METHOD("RakClient::SetStaticServerData", 0x10033FE0, &raknet::RakClientIface::SetStaticServerData);
    RH_METHOD("RakClient::GetStaticClientData", 0x100349A0, &raknet::RakClientIface::GetStaticClientData);
    RH_METHOD("RakClient::SetStaticClientData", 0x10034A00, &raknet::RakClientIface::SetStaticClientData);
    RH_METHOD("RakClient::SendStaticClientDataToServer", 0x10034020, &raknet::RakClientIface::SendStaticClientDataToServer);
    RH_METHOD("RakClient::GetServerID", 0x10034050, &raknet::RakClientIface::GetServerID);
    RH_METHOD("RakClient::GetPlayerID", 0x10034090, &raknet::RakClientIface::GetPlayerID);
    RH_METHOD("RakClient::GetInternalID", 0x10034130, &raknet::RakClient::GetInternalID);
    RH_METHOD("RakClient::PlayerIDToDottedIP", 0x10034150, &raknet::RakClient::PlayerIDToDottedIP);
    RH_METHOD("RakClient::PushBackPacket", 0x10034170, &raknet::RakClient::PushBackPacket);
    RH_METHOD("RakClient::SetRouterInterface", 0x10034180, &raknet::RakClient::SetRouterInterface);
    RH_METHOD("RakClient::RemoveRouterInterface", 0x10034190, &raknet::RakClient::RemoveRouterInterface);
    RH_METHOD("RakClient::SetTimeoutTime", 0x100341A0, &raknet::RakClientIface::SetTimeoutTime);
    RH_METHOD("RakClient::SetMTUSize", 0x100341E0, &raknet::RakClient::SetMTUSize);
    RH_METHOD("RakClient::GetMTUSize", 0x100341F0, &raknet::RakClient::GetMTUSize);
    RH_METHOD("RakClient::AllowConnectionResponseIPMigration", 0x10034200, &raknet::RakClient::AllowConnectionResponseIPMigration);
    RH_METHOD("RakClient::AdvertiseSystem", 0x10034210, &raknet::RakClient::AdvertiseSystem);
    RH_METHOD("RakClient::GetStatistics", 0x10034220, &raknet::RakClientIface::GetStatistics);
    RH_METHOD("RakClient::ApplyNetworkSimulator", 0x10034250, &raknet::RakClient::ApplyNetworkSimulator);
    RH_METHOD("RakClient::IsNetworkSimulatorActive", 0x10034270, &raknet::RakClient::IsNetworkSimulatorActive);
    RH_METHOD("RakClient::GetOtherClientIndexByPlayerID", 0x10034280, &raknet::RakClient::GetOtherClientIndexByPlayerID);
    RH_METHOD("RakClient::GetFreeOtherClientIndex", 0x100342C0, &raknet::RakClient::GetFreeOtherClientIndex);
    RH_METHOD("RakClient::GetPlayerIndex", 0x100342E0, &raknet::RakClientIface::GetPlayerIndex);
    RH_METHOD("RakClient::`scalar deleting destructor'", 0x10034510, &raknet::RakClient::ScalarDelete);
    RH_METHOD("RakClient::Receive", 0x10034530, &raknet::RakClient::Receive);
    RH_METHOD("RakClient::RakClient", 0x10034460, &raknet::RakClient::Construct);
    // Interface thunks (sub ecx, 0xDDE; jmp).
    RH_METHOD("RakClientInterface::`scalar deleting destructor'(thunk)", 0x100342F0, &raknet::RakClientIface::ScalarDeleteThunk);
    RH_METHOD("RakClientInterface::Disconnect(thunk)", 0x10034300, &raknet::RakClientIface::DisconnectThunk);
    RH_METHOD("RakClientInterface::DeallocatePacket(thunk)", 0x10034310, &raknet::RakClientIface::DeallocatePacketThunk);
    RH_METHOD("RakClientInterface::GenerateCompressionLayer(thunk)", 0x10034320, &raknet::RakClientIface::GenerateCompressionLayerThunk);
    RH_METHOD("RakClientInterface::DeleteCompressionLayer(thunk)", 0x10034330, &raknet::RakClientIface::DeleteCompressionLayerThunk);
    RH_METHOD("RakClientInterface::RegisterAsRemoteProcedureCall(thunk)", 0x10034340, &raknet::RakClientIface::RegisterAsRemoteProcedureCallThunk);
    RH_METHOD("RakClientInterface::RegisterClassMemberRPC(thunk)", 0x10034350, &raknet::RakClientIface::RegisterClassMemberRPCThunk);
    RH_METHOD("RakClientInterface::UnregisterAsRemoteProcedureCall(thunk)", 0x10034360, &raknet::RakClientIface::UnregisterAsRemoteProcedureCallThunk);
    RH_METHOD("RakClientInterface::GetCompressionRatio(thunk)", 0x10034370, &raknet::RakClientIface::GetCompressionRatioThunk);
    RH_METHOD("RakClientInterface::GetDecompressionRatio(thunk)", 0x10034380, &raknet::RakClientIface::GetDecompressionRatioThunk);
    RH_METHOD("RakClientInterface::AttachPlugin(thunk)", 0x10034390, &raknet::RakClientIface::AttachPluginThunk);
    RH_METHOD("RakClientInterface::DetachPlugin(thunk)", 0x100343A0, &raknet::RakClientIface::DetachPluginThunk);
    RH_METHOD("RakClientInterface::GetInternalID(thunk)", 0x100343B0, &raknet::RakClientIface::GetInternalIDThunk);
    RH_METHOD("RakClientInterface::PlayerIDToDottedIP(thunk)", 0x100343C0, &raknet::RakClientIface::PlayerIDToDottedIPThunk);
    RH_METHOD("RakClientInterface::PushBackPacket(thunk)", 0x100343D0, &raknet::RakClientIface::PushBackPacketThunk);
    RH_METHOD("RakClientInterface::SetRouterInterface(thunk)", 0x100343E0, &raknet::RakClientIface::SetRouterInterfaceThunk);
    RH_METHOD("RakClientInterface::RemoveRouterInterface(thunk)", 0x100343F0, &raknet::RakClientIface::RemoveRouterInterfaceThunk);
    RH_METHOD("RakClientInterface::SetMTUSize(thunk)", 0x10034400, &raknet::RakClientIface::SetMTUSizeThunk);
    RH_METHOD("RakClientInterface::GetMTUSize(thunk)", 0x10034410, &raknet::RakClientIface::GetMTUSizeThunk);
    RH_METHOD("RakClientInterface::AllowConnectionResponseIPMigration(thunk)", 0x10034420, &raknet::RakClientIface::AllowConnectionResponseIPMigrationThunk);
    RH_METHOD("RakClientInterface::AdvertiseSystem(thunk)", 0x10034430, &raknet::RakClientIface::AdvertiseSystemThunk);
    RH_METHOD("RakClientInterface::ApplyNetworkSimulator(thunk)", 0x10034440, &raknet::RakClientIface::ApplyNetworkSimulatorThunk);
    RH_METHOD("RakClientInterface::IsNetworkSimulatorActive(thunk)", 0x10034450, &raknet::RakClientIface::IsNetworkSimulatorActiveThunk);
    RH_METHOD("RakClientInterface::Receive(thunk)", 0x10034AC0, &raknet::RakClientIface::ReceiveThunk);
}
