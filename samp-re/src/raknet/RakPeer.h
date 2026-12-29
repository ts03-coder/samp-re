// RakNet 2.x RakPeer with samp.dll's layout (packing 1, 0xDDE bytes). The fields come from how RakPeer's code
// uses them (0x10037–0x10042); unknown parts are padding. The methods are in raknet/RakPeer*.cpp.
#pragma once
#include "../core/Base.h"
#include <cstring>
#include "DataStructures.h"
#include "RSACrypt.h"
#include "RakClient.h"
#include "RPCMap.h"
#include "SocketLayer.h"

namespace raknet {
class BitStream;

#pragma pack(push, 1)
// RakPeer::RequestedConnectionStruct, 0x116 bytes.
struct RequestedConnectionStruct {
    PlayerID playerId;
    unsigned nextRequestTime;
    uint8_t requestsMade;
    char* data;
    uint16_t dataLength;
    char outgoingPassword[256];
    uint8_t outgoingPasswordLength;
    int actionToTake;   // CONNECT=1, PING=2, PING_OPEN_CONNECTIONS=4, ADVERTISE_SYSTEM=8
};
// RakPeer::BufferedCommandStruct, 0x29 bytes (SendBuffered 0x1003A840).
struct BufferedCommandStruct {
    int numberOfBitsToSend;     // +0x00
    int priority;               // +0x04
    int reliability;            // +0x08
    char orderingChannel;       // +0x0C
    PlayerID playerId;          // +0x0D
    bool broadcast;             // +0x13
    int connectionMode;         // +0x14 RemoteSystemStruct::ConnectMode
    NetworkID networkID;        // +0x18 (SendBuffered doesn't set it)
    bool blockingCommand;       // +0x20 (SendBuffered doesn't set it)
    char* data;                 // +0x21
    int command;                // +0x25 BCS_SEND=0, BCS_CLOSE_CONNECTION=1, BCS_DO_NOTHING=2
};
// RakPeer::BanStruct (elements of banList; the list is stored as List<char*>).
struct BanStruct {
    char* IP;
    unsigned timeout;           // 0 means forever
};
// RemoteSystemStruct::PingAndClockDifferential.
struct PingAndClockDifferential {
    uint16_t pingTime;
    unsigned clockDifferential;
};
// An element of OrderedList<PlayerID, PlayerIDAndIndex> remoteSystemLookup.
struct PlayerIDAndIndex {
    PlayerID playerId;
    unsigned index;
};
#pragma pack(pop)
static_assert(sizeof(PlayerIDAndIndex) == 10);
static_assert(sizeof(RequestedConnectionStruct) == 0x116);
static_assert(sizeof(BufferedCommandStruct) == 0x29);
static_assert(sizeof(PingAndClockDifferential) == 6);

using RequestedConnectionQueue = SingleProducerConsumer<RequestedConnectionStruct>;
using BufferedCommandQueue = SingleProducerConsumer<BufferedCommandStruct>;
using PacketSPSC = SingleProducerConsumer<Packet*>;
using PacketQueue = Queue<Packet*>;
using BanList = List<char*>;
using RemoteSystemLookupList = List<PlayerIDAndIndex>;
struct PluginInterface;
class ReliabilityLayer;
class HuffmanEncodingTree;
using PluginList = List<PluginInterface*>;

int __cdecl PlayerIDAndIndexComp(const PlayerID& key, const PlayerID& data);   // 0x10037B60 (RakPeerSettings.cpp)
Packet* __cdecl AllocPacket(unsigned dataSize);                                 // 0x10037B90 (RakPeerSettings.cpp)
Packet* __cdecl AllocPacketWithData(unsigned dataSize, uint8_t* data);          // 0x10037BB0 (RakPeerSettings.cpp)
class RakPeer;
void __stdcall ProcessNetworkPacket(unsigned binaryAddress, uint16_t port, const char* data, int length,
                                    RakPeer* rakPeer);                          // 0x1003ED00 (RakPeer.cpp)
unsigned __stdcall UpdateNetworkLoop(void* arguments);                          // 0x10041FC0 (RakPeer.cpp)

// DataStructures::OrderedList<PlayerID, PlayerIDAndIndex, PlayerIDAndIndexComp> remoteSystemLookup.
struct RemoteSystemLookup {
    RemoteSystemLookupList orderedList;

    RemoteSystemLookup* Construct();                                            // 0x1003A9F0
    void Destruct();                                                            // 0x1003C540
    unsigned GetIndexFromKey(const PlayerID& key, bool* objectExists);          // 0x1003AA00
    PlayerIDAndIndex& At(unsigned position);                                    // 0x1003AAA0 operator[]
    void Clear();                                                               // 0x1003AAB0
    unsigned Insert(const PlayerID& key, const PlayerIDAndIndex& data);         // 0x1003C590
    unsigned Remove(const PlayerID& key);                                       // 0x1003C620
};
static_assert(sizeof(RemoteSystemLookup) == 0xC);

#pragma pack(push, 1)
// RakPeer::RemoteSystemStruct, 0xC69 bytes.
struct RemoteSystemStruct {
    enum ConnectMode : int {
        NO_ACTION, DISCONNECT_ASAP, DISCONNECT_ASAP_SILENTLY, DISCONNECT_ON_NO_ACK, REQUESTED_CONNECTION,
        HANDLING_CONNECTION_REQUEST, UNVERIFIED_SENDER, SET_ENCRYPTION_ON_MULTIPLE_16_BYTE_PACKET, CONNECTED
    };
    static constexpr int kPingTimesArraySize = 5;   // PING_TIMES_ARRAY_SIZE

    bool isActive;                          // +0x000
    PlayerID playerId;                      // +0x001
    PlayerID myExternalPlayerId;            // +0x007
    uint8_t reliabilityLayer[0x702];        // +0x00D ReliabilityLayer
    bool weInitiatedTheConnection;          // +0x70F
    PingAndClockDifferential pingAndClockDifferential[kPingTimesArraySize];   // +0x710
    int pingAndClockDifferentialWriteIndex; // +0x72E
    uint16_t lowestPing;                    // +0x732
    unsigned nextPingTime;                  // +0x734
    unsigned lastReliableSend;              // +0x738
    uint8_t staticData[0x111];              // +0x73C BitStream
    unsigned connectionTime;                // +0x84D
    uint8_t AESKey[16];                     // +0x851
    bool setAESKey;                         // +0x861
    RPCMap rpcMap;                          // +0x862
    int connectMode;                        // +0xC62
    uint8_t _unkC66[3];

    RemoteSystemStruct* Construct();        // 0x10037C00
    void Destruct();                        // 0x10037C60
    raknet::ReliabilityLayer* ReliabilityLayer() { return reinterpret_cast<raknet::ReliabilityLayer*>(reliabilityLayer); }
};

class RakPeer {
public:
    // ---- RakPeerSettings.cpp ----
    void DisableSecurity();                                                     // 0x10037CC0
    void SetMaximumIncomingConnections(uint16_t numberAllowed);                 // 0x10037CD0
    uint16_t GetMaximumIncomingConnections() const;                             // 0x10037CE0
    void SetIncomingPassword(const char* passwordData, int passwordDataLength); // 0x10037CF0
    void GetIncomingPassword(char* passwordData, int* passwordDataLength);      // 0x10037D40
    bool GetConnectionList(PlayerID* remoteSystems, uint16_t* numberOfSystems) const {
        return samp::Thiscall<bool>(0x10037D90, this, remoteSystems, numberOfSystems);
    }
    void DeallocatePacket(Packet* packet) { samp::Thiscall<void>(0x10037E70, this, packet); }
    uint16_t GetMaximumNumberOfPeers() const;                                   // 0x10037EA0
    void RegisterAsRemoteProcedureCall(int* uniqueID, void* functionPointer) {
        samp::Thiscall<void>(0x10037EB0, this, uniqueID, functionPointer);
    }
    void RegisterClassMemberRPC(int* uniqueID, void* functionPointer) {
        samp::Thiscall<void>(0x10037EE0, this, uniqueID, functionPointer);
    }
    void UnregisterAsRemoteProcedureCall(int* uniqueID) { samp::Thiscall<void>(0x10037F10, this, uniqueID); }
    PlayerID GetPlayerIDFromIndex(int index);                                   // 0x10037F20
    void SetOccasionalPing(bool doPing) { samp::Thiscall<void>(0x10037FE0, this, doPing); }
    void SetOfflinePingResponse(const char* data, unsigned length);             // 0x10037FF0
    PlayerID GetInternalID() const { return samp::Thiscall<PlayerID>(0x10038040, this); }
    PlayerID GetExternalID(PlayerID target) const { return samp::Thiscall<PlayerID>(0x10038060, this, target); }
    bool SetMTUSize(int size) { return samp::Thiscall<bool>(0x10038120, this, size); }
    int GetMTUSize() const { return samp::Thiscall<int>(0x10038170, this); }
    unsigned GetNumberOfAddresses();                                            // 0x10038180
    const char* PlayerIDToDottedIP(PlayerID playerId) const { return samp::Thiscall<const char*>(0x100381D0, this, playerId); }
    const char* GetLocalIP(unsigned index);                                     // 0x100381E0
    void AllowConnectionResponseIPMigration(bool allow) { samp::Thiscall<void>(0x10038220, this, allow); }
    void SetSplitMessageProgressInterval(int interval);                         // 0x10038230
    void SetUnreliableTimeout(unsigned timeoutMS);                              // 0x10038280
    void SetCompileFrequencyTable(bool doCompile) { samp::Thiscall<void>(0x100382D0, this, doCompile); }
    bool GetOutgoingFrequencyTable(unsigned* outputFrequencyTable) {
        return samp::Thiscall<bool>(0x100382E0, this, outputFrequencyTable);
    }
    bool GenerateCompressionLayer(unsigned* inputFrequencyTable, bool inputLayer) {
        return samp::Thiscall<bool>(0x10038320, this, inputFrequencyTable, inputLayer);
    }
    float GetCompressionRatio() const { return samp::Thiscall<float>(0x10038410, this); }
    float GetDecompressionRatio() const { return samp::Thiscall<float>(0x10038450, this); }
    void SetRouterInterface(void* routerInterface) { samp::Thiscall<void>(0x10038490, this, routerInterface); }
    void RemoveRouterInterface(void* routerInterface) { samp::Thiscall<void>(0x100384A0, this, routerInterface); }
    void ApplyNetworkSimulator(double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance) {
        samp::Thiscall<void>(0x100384C0, this, maxSendBPS, minExtraPing, extraPingVariance);
    }
    bool IsNetworkSimulatorActive() { return samp::Thiscall<bool>(0x10038540, this); }
    void IPToPlayerID(const char* host, uint16_t remotePort, PlayerID* playerID);       // 0x10038570
    uint16_t GetNumberOfRemoteInitiatedConnections() const;                     // 0x100385A0

    // ---- RakPeerInternals.cpp ----
    bool CheckAuthKeyPacket(const char* data, int length, PlayerID playerId);  // 0x10038690
    void HandleRPCReplyPacket(const char* data, int length, PlayerID playerId); // 0x100386C0
    void GenerateSYNCookieRandomNumber();                                       // 0x10038730
    bool AllowIncomingConnections();                                            // 0x10038790
    bool ValidSendTarget(PlayerID playerId, bool broadcast);                    // 0x100387B0

    // ---- RakPeerSend.cpp ----
    bool RPCBitStream(int* uniqueID, const BitStream* bitStream, PacketPriority priority,
                      PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp,
                      NetworkID networkID, BitStream* replyFromTarget) {
        return samp::Thiscall<bool>(0x10039FE0, this, uniqueID, bitStream, priority, reliability, orderingChannel, playerId, broadcast,
                                    shiftTimestamp, networkID, replyFromTarget);
    }
    void AddToBanList(const char* IP, unsigned milliseconds);                                   // 0x1003A090
    void ClearBanList();                                                                        // 0x1003A220
    void PingHost(const char* host, uint16_t remotePort, bool onlyReplyOnAcceptingConnections) {
        samp::Thiscall<void>(0x1003A290, this, host, remotePort, onlyReplyOnAcceptingConnections);
    }
    void AdvertiseSystem(const char* host, uint16_t remotePort, const char* data, int dataLength) {
        samp::Thiscall<void>(0x1003A3F0, this, host, remotePort, data, dataLength);
    }
    bool DeleteCompressionLayer(bool inputLayer) { return samp::Thiscall<bool>(0x1003A560, this, inputLayer); }
    void AttachPlugin(PluginInterface* plugin) { samp::Thiscall<void>(0x1003A5E0, this, plugin); }
    void DetachPlugin(PluginInterface* plugin) { samp::Thiscall<void>(0x1003A620, this, plugin); }
    void PushBackPacket(Packet* packet, bool pushAtHead) { samp::Thiscall<void>(0x1003A670, this, packet, pushAtHead); }
    bool HandleRPCPacket(const char* data, int length, PlayerID playerId);                      // 0x1003A6A0
    void SendBuffered(const char* data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability,
                      char orderingChannel, PlayerID playerId, bool broadcast, int connectionMode);   // 0x1003A840
    void ClearBufferedCommands();                                                               // 0x1003A8D0
    void ClearRequestedConnectionList();                                                        // 0x1003A910
    void AddPacketToProducer(Packet* p);                                                        // 0x1003A950
    bool SendData(const char* data, int length, PacketPriority priority, PacketReliability reliability,
                  char orderingChannel, PlayerID playerId, bool broadcast) {
        return samp::Thiscall<bool>(0x1003BB80, this, data, length, priority, reliability, orderingChannel, playerId, broadcast);
    }
    bool SendBitStream(const BitStream* bitStream, PacketPriority priority, PacketReliability reliability,
                       char orderingChannel, PlayerID playerId, bool broadcast) {
        return samp::Thiscall<bool>(0x1003BC90, this, bitStream, priority, reliability, orderingChannel, playerId, broadcast);
    }
    void RemoveFromBanList(const char* IP);                                                     // 0x1003BD90
    bool IsBanned(const char* IP);                                                              // 0x1003BEA0
    int GetIndexFromPlayerIDThreaded(PlayerID playerId, bool calledFromNetworkThread);          // 0x1003BFF0
    RemoteSystemStruct* GetRemoteSystemFromPlayerID(PlayerID playerID, bool calledFromNetworkThread, bool onlyActive);  // 0x1003C0A0
    unsigned GetBestClockDifferential(PlayerID playerId);                                       // 0x1003C1A0
    bool SendImmediate(char* data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability,
                       char orderingChannel, PlayerID playerId, bool broadcast, bool useCallerDataAllocation,
                       int64_t currentTime);                                                    // 0x1003C210

    // ---- RakPeerConnection.cpp ----
    RakPeer* Construct() { return samp::Thiscall<RakPeer*>(0x1003D710, this); }
    bool IsActiveImpl();                                                                        // 0x1003D900 IsActive
    // RPC(data)
    bool RPCData(int* uniqueID, const char* data, unsigned bitLength, PacketPriority priority,
                 PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp,
                 NetworkID networkID, BitStream* replyFromTarget) {
        return samp::Thiscall<bool>(0x1003D910, this, uniqueID, data, bitLength, priority, reliability, orderingChannel, playerId, broadcast,
                                    shiftTimestamp, networkID, replyFromTarget);
    }
    int GetIndexFromPlayerID(PlayerID playerId);                                                // 0x1003DBF0
    int GetAveragePing(PlayerID playerId) { return samp::Thiscall<int>(0x1003DC10, this, playerId); }
    int GetLastPing(PlayerID playerId) { return samp::Thiscall<int>(0x1003DC70, this, playerId); }
    int GetLowestPing(PlayerID playerId) { return samp::Thiscall<int>(0x1003DCC0, this, playerId); }
    BitStream* GetRemoteStaticData(PlayerID playerId) { return samp::Thiscall<BitStream*>(0x1003DD00, this, playerId); }
    void SetRemoteStaticData(PlayerID playerId, const char* data, int length) {
        samp::Thiscall<void>(0x1003DD50, this, playerId, data, length);
    }
    void SetTimeoutTime(unsigned timeMS, PlayerID target) { samp::Thiscall<void>(0x1003DDE0, this, timeMS, target); }
    void* GetRPCMap(PlayerID playerId);                                                         // 0x1003DE20 RPCMap*
    void* GetStatistics(PlayerID playerId) { return samp::Thiscall<void*>(0x1003DE80, this, playerId); }   // RakNetStatisticsStruct*
    bool SendConnectionRequest(const char* host, uint16_t remotePort, const char* passwordData, int passwordDataLength);  // 0x1003DF60
    void OnConnectionRequest(RemoteSystemStruct* remoteSystem, const uint8_t* AESKey, bool setAESKey);   // 0x1003E030
    void NotifyAndFlagForDisconnect(PlayerID playerId, bool performImmediate, uint8_t orderingChannel);  // 0x1003E1B0
    RemoteSystemStruct* AssignPlayerIDToRemoteSystemList(PlayerID playerId, int connectionMode);       // 0x1003E310
    void ShiftIncomingTimestamp(uint8_t* data, PlayerID playerId);                              // 0x1003E470
    unsigned RemoteToLocalTime(PlayerID playerId, unsigned time);                               // 0x1003E540 (SA-MP)
    void SecuredConnectionResponse(PlayerID playerId);                                          // 0x1003E7A0
    void SendStaticDataInternal(PlayerID target, bool performImmediate);                        // 0x1003E8F0
    void PingInternal(PlayerID target, bool performImmediate);                                  // 0x1003EA60
    void CloseConnectionInternal(PlayerID target, bool sendDisconnectionNotification, bool performImmediate,
                                 uint8_t orderingChannel);                                      // 0x1003EB80

    // ---- RakPeer.cpp ----
    bool Connect(const char* host, uint16_t remotePort, const char* passwordData, int passwordDataLength) {
        return samp::Thiscall<bool>(0x1003FE10, this, host, remotePort, passwordData, passwordDataLength);
    }
    void Disconnect(unsigned blockDuration, uint8_t orderingChannel) {
        samp::Thiscall<void>(0x1003FEE0, this, blockDuration, orderingChannel);
    }
    Packet* ReceiveIgnoreRPC();                                                                 // 0x10040150
    void CloseConnection(PlayerID target, bool sendDisconnectionNotification, uint8_t orderingChannel);   // 0x100402C0
    void PingTarget(PlayerID target) { samp::Thiscall<void>(0x100402F0, this, target); }   // Ping(PlayerID)
    void SendStaticData(PlayerID target) { samp::Thiscall<void>(0x10040310, this, target); }
    void ParseConnectionRequestPacket(RemoteSystemStruct* remoteSystem, PlayerID playerId, const char* data, int byteSize);  // 0x10040330
    void Destruct() { samp::Thiscall<void>(0x10040750, this); }   // ~RakPeer
    Packet* Receive() { return samp::Thiscall<Packet*>(0x10040890, this); }   // Receive (RPCs are handled here)
    Packet* ReceiveImpl();                                                                      // 0x10040890 Receive (RPCs are handled here)
    void SecuredConnectionConfirmation(RemoteSystemStruct* remoteSystem, const char* data);     // 0x10040910
    bool RunUpdateCycle();                                                                      // 0x10040D10
    RakPeer* ScalarDelete(unsigned flags);                                                      // 0x10042040
    bool Initialize(uint16_t maxConnections, uint16_t localPort, int sleepTimer, const char* forceHostAddress) {
        return samp::Thiscall<bool>(0x10042060, this, maxConnections, localPort, sleepTimer, forceHostAddress);
    }
    void InitializeSecurity(const char* pubKeyE, const char* pubKeyN, const char* privKeyP, const char* privKeyQ) {
        samp::Thiscall<void>(0x10042300, this, pubKeyE, pubKeyN, privKeyP, privKeyQ);
    }

    // Calls a virtual method of another object (plugin, router) by slot offset.
    template <typename Ret, size_t Off, typename... Args>
    static Ret VirtualCall(void* obj, Args... a) {
        return reinterpret_cast<Ret(__thiscall*)(void*, Args...)>((*reinterpret_cast<uintptr_t**>(obj))[Off / 4])(obj, a...);
    }

    // Virtual calls through RakPeer's vtable slots (its subclass RakClient may override them).
    template <typename Ret, size_t Off, typename... Args>
    Ret VCall(Args... a) {
        return reinterpret_cast<Ret(__thiscall*)(RakPeer*, Args...)>((*reinterpret_cast<uintptr_t**>(this))[Off / 4])(this, a...);
    }
    bool IsActive() { return VCall<bool, 0x28>(); }

    void* vtbl;                                   // +0x000
    bool endThreads;                              // +0x004
    bool isMainLoopThreadActive;                  // +0x005
    bool occasionalPing;                          // +0x006
    uint16_t maximumNumberOfPeers;                // +0x007
    uint16_t maximumIncomingConnections;          // +0x009
    uint8_t localStaticData[0x111];               // +0x00B BitStream
    uint8_t offlinePingResponse[0x111];           // +0x11C BitStream
    PlayerID myPlayerId;                          // +0x22D
    char incomingPassword[256];                   // +0x233
    uint8_t incomingPasswordLength;               // +0x333
    RemoteSystemStruct* remoteSystemList;         // +0x334
    RemoteSystemLookup remoteSystemLookup;        // +0x338
    SimpleMutex rakPeerMutexes[1];                // +0x344 offlinePingResponse_Mutex
    bool updateCycleIsRunning;                    // +0x35C
    unsigned bytesSentPerSecond;                  // +0x35D
    unsigned bytesReceivedPerSecond;              // +0x361
    unsigned validationInteger;                   // +0x365
    void* processPacketsThreadHandle;             // +0x369 HANDLE
    void* recvfromThreadHandle;                   // +0x36D HANDLE
    SimpleMutex incomingQueueMutex;               // +0x371
    SimpleMutex banListMutex;                     // +0x389
    BanList banList;                              // +0x3A1 List<BanStruct*>
    PluginList messageHandlerList;                // +0x3AD
    RequestedConnectionQueue requestedConnectionQueue;   // +0x3B9
    unsigned frequencyTable[256];                 // +0x3D1
    HuffmanEncodingTree* inputTree;               // +0x7D1
    HuffmanEncodingTree* outputTree;              // +0x7D5
    unsigned rawBytesSent;                        // +0x7D9
    unsigned rawBytesReceived;                    // +0x7DD
    unsigned compressedBytesSent;                 // +0x7E1
    unsigned compressedBytesReceived;             // +0x7E5
    BufferedCommandQueue bufferedCommands;        // +0x7E9
    RPCMap rpcMap;                                // +0x801
    int MTUSize;                                  // +0xC01
    bool trackFrequencyTable;                     // +0xC05
    int threadSleepTimer;                         // +0xC06
    uintptr_t connectionSocket;                   // +0xC0A SOCKET
    BitStream* replyFromTargetBS;                 // +0xC0E
    PlayerID replyFromTargetPlayer;               // +0xC12
    bool replyFromTargetBroadcast;                // +0xC18
    bool blockOnRPCReply;                         // +0xC19
    void* router;                                 // +0xC1A RouterInterface*
    double _maxSendBPS;                           // +0xC1E
    uint16_t _minExtraPing;                       // +0xC26
    uint16_t _extraPingVariance;                  // +0xC28
    big::RSACrypt256 rsacrypt;                    // +0xC2A big::RSACrypt<RSA_BIT_SIZE>
    uint32_t publicKeyE;                          // +0xD5B
    uint32_t publicKeyN[8];                       // +0xD5F cat::RSA_BIT_SIZE (u256)
    bool keysLocallyGenerated;                    // +0xD7F
    bool usingSecurity;                           // +0xD80
    unsigned randomNumberExpirationTime;          // +0xD81
    uint8_t newRandomNumber[20];                  // +0xD85
    uint8_t oldRandomNumber[20];                  // +0xD99
    bool allowConnectionResponseIPMigration;      // +0xDAD
    int splitMessageProgressInterval;             // +0xDAE
    unsigned unreliableTimeout;                   // +0xDB2
    PacketSPSC packetSingleProducerConsumer;      // +0xDB6
    PacketQueue packetPool;                       // +0xDCE

    // Implementations of the methods above that are called through their original addresses.
    bool GetConnectionListImpl(PlayerID* remoteSystems, uint16_t* numberOfSystems) const;
    void DeallocatePacketImpl(Packet* packet);
    void RegisterAsRemoteProcedureCallImpl(int* uniqueID, void* functionPointer);
    void RegisterClassMemberRPCImpl(int* uniqueID, void* functionPointer);
    void UnregisterAsRemoteProcedureCallImpl(int* uniqueID);
    void SetOccasionalPingImpl(bool doPing);
    PlayerID GetInternalIDImpl() const;
    PlayerID GetExternalIDImpl(PlayerID target) const;
    bool SetMTUSizeImpl(int size);
    int GetMTUSizeImpl() const;
    const char* PlayerIDToDottedIPImpl(PlayerID playerId) const;
    void AllowConnectionResponseIPMigrationImpl(bool allow);
    void SetCompileFrequencyTableImpl(bool doCompile);
    bool GetOutgoingFrequencyTableImpl(unsigned* outputFrequencyTable);
    bool GenerateCompressionLayerImpl(unsigned* inputFrequencyTable, bool inputLayer);
    float GetCompressionRatioImpl() const;
    float GetDecompressionRatioImpl() const;
    void SetRouterInterfaceImpl(void* routerInterface);
    void RemoveRouterInterfaceImpl(void* routerInterface);
    void ApplyNetworkSimulatorImpl(double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance);
    bool IsNetworkSimulatorActiveImpl();
    bool RPCBitStreamImpl(int* uniqueID, const BitStream* bitStream, PacketPriority priority, PacketReliability reliability,
                          char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID,
                          BitStream* replyFromTarget);
    void PingHostImpl(const char* host, uint16_t remotePort, bool onlyReplyOnAcceptingConnections);
    void AdvertiseSystemImpl(const char* host, uint16_t remotePort, const char* data, int dataLength);
    bool DeleteCompressionLayerImpl(bool inputLayer);
    void AttachPluginImpl(PluginInterface* plugin);
    void DetachPluginImpl(PluginInterface* plugin);
    void PushBackPacketImpl(Packet* packet, bool pushAtHead);
    bool SendDataImpl(const char* data, int length, PacketPriority priority, PacketReliability reliability, char orderingChannel,
                      PlayerID playerId, bool broadcast);
    bool SendBitStreamImpl(const BitStream* bitStream, PacketPriority priority, PacketReliability reliability,
                           char orderingChannel, PlayerID playerId, bool broadcast);
    RakPeer* ConstructImpl();
    bool RPCDataImpl(int* uniqueID, const char* data, unsigned bitLength, PacketPriority priority, PacketReliability reliability,
                     char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID,
                     BitStream* replyFromTarget);
    int GetAveragePingImpl(PlayerID playerId);
    int GetLastPingImpl(PlayerID playerId);
    int GetLowestPingImpl(PlayerID playerId);
    BitStream* GetRemoteStaticDataImpl(PlayerID playerId);
    void SetRemoteStaticDataImpl(PlayerID playerId, const char* data, int length);
    void SetTimeoutTimeImpl(unsigned timeMS, PlayerID target);
    void* GetStatisticsImpl(PlayerID playerId);
    bool ConnectImpl(const char* host, uint16_t remotePort, const char* passwordData, int passwordDataLength);
    void DisconnectImpl(unsigned blockDuration, uint8_t orderingChannel);
    void PingTargetImpl(PlayerID target);
    void SendStaticDataImpl(PlayerID target);
    void DestructImpl();
    bool InitializeImpl(uint16_t maxConnections, uint16_t localPort, int sleepTimer, const char* forceHostAddress);
    void InitializeSecurityImpl(const char* pubKeyE, const char* pubKeyN, const char* privKeyP, const char* privKeyQ);
};
#pragma pack(pop)
VALIDATE_SIZE(RemoteSystemStruct, 0xC69);
VALIDATE_OFFSET(RemoteSystemStruct, connectMode, 0xC62);
VALIDATE_OFFSET(RemoteSystemStruct, staticData, 0x73C);
VALIDATE_OFFSET(RakPeer, remoteSystemList, 0x334);
VALIDATE_OFFSET(RakPeer, frequencyTable, 0x3D1);
VALIDATE_OFFSET(RakPeer, banListMutex, 0x389);
VALIDATE_OFFSET(RakPeer, messageHandlerList, 0x3AD);
VALIDATE_OFFSET(RakPeer, connectionSocket, 0xC0A);
VALIDATE_OFFSET(RakPeer, MTUSize, 0xC01);
VALIDATE_OFFSET(RakPeer, usingSecurity, 0xD80);
VALIDATE_OFFSET(RakPeer, publicKeyE, 0xD5B);
VALIDATE_OFFSET(RakPeer, unreliableTimeout, 0xDB2);
VALIDATE_OFFSET(RakPeer, requestedConnectionQueue, 0x3B9);
VALIDATE_OFFSET(RakPeer, bufferedCommands, 0x7E9);
VALIDATE_OFFSET(RakPeer, replyFromTargetBS, 0xC0E);
VALIDATE_OFFSET(RakPeer, router, 0xC1A);
VALIDATE_OFFSET(RakPeer, newRandomNumber, 0xD85);
VALIDATE_OFFSET(RakPeer, packetPool, 0xDCE);
VALIDATE_SIZE(RakPeer, 0xDDE);

constexpr unsigned kPacketHeaderSize = 0x15;   // sizeof(Packet) in samp.dll (packing 1)

} // namespace raknet
