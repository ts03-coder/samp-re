// RakNet 2.x RakPeer with samp.dll's layout (packing 1, 0xDDE bytes). The fields come from how RakPeer's code
// uses them (0x10037–0x10042); unknown parts are padding. The methods are in raknet/RakPeer*.cpp.
#pragma once
#include "../core/Base.h"
#include <cstring>
#include "DataStructures.h"
#include "RSACrypt.h"
#include "RakClient.h"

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
    uint8_t rpcMap[0x400];                  // +0x862 RPCMap
    int connectMode;                        // +0xC62
    uint8_t _unkC66[3];

    RemoteSystemStruct* Construct();        // 0x10037C00
    void Destruct();                        // 0x10037C60
    void* ReliabilityLayer() { return reliabilityLayer; }
};

class RakPeer {
public:
    // ---- RakPeerSettings.cpp ----
    void DisableSecurity();                                                     // 0x10037CC0
    void SetMaximumIncomingConnections(uint16_t numberAllowed);                 // 0x10037CD0
    uint16_t GetMaximumIncomingConnections() const;                             // 0x10037CE0
    void SetIncomingPassword(const char* passwordData, int passwordDataLength); // 0x10037CF0
    void GetIncomingPassword(char* passwordData, int* passwordDataLength);      // 0x10037D40
    bool GetConnectionList(PlayerID* remoteSystems, uint16_t* numberOfSystems) const;   // 0x10037D90
    void DeallocatePacket(Packet* packet);                                      // 0x10037E70
    uint16_t GetMaximumNumberOfPeers() const;                                   // 0x10037EA0
    void RegisterAsRemoteProcedureCall(int* uniqueID, void* functionPointer);   // 0x10037EB0
    void RegisterClassMemberRPC(int* uniqueID, void* functionPointer);          // 0x10037EE0
    void UnregisterAsRemoteProcedureCall(int* uniqueID);                        // 0x10037F10
    PlayerID GetPlayerIDFromIndex(int index);                                   // 0x10037F20
    void SetOccasionalPing(bool doPing);                                        // 0x10037FE0
    void SetOfflinePingResponse(const char* data, unsigned length);             // 0x10037FF0
    PlayerID GetInternalID() const;                                             // 0x10038040
    PlayerID GetExternalID(PlayerID target) const;                              // 0x10038060
    bool SetMTUSize(int size);                                                  // 0x10038120
    int GetMTUSize() const;                                                     // 0x10038170
    unsigned GetNumberOfAddresses();                                            // 0x10038180
    const char* PlayerIDToDottedIP(PlayerID playerId) const;                    // 0x100381D0
    const char* GetLocalIP(unsigned index);                                     // 0x100381E0
    void AllowConnectionResponseIPMigration(bool allow);                        // 0x10038220
    void SetSplitMessageProgressInterval(int interval);                         // 0x10038230
    void SetUnreliableTimeout(unsigned timeoutMS);                              // 0x10038280
    void SetCompileFrequencyTable(bool doCompile);                              // 0x100382D0
    bool GetOutgoingFrequencyTable(unsigned* outputFrequencyTable);             // 0x100382E0
    bool GenerateCompressionLayer(unsigned* inputFrequencyTable, bool inputLayer);      // 0x10038320
    float GetCompressionRatio() const;                                          // 0x10038410
    float GetDecompressionRatio() const;                                        // 0x10038450
    void SetRouterInterface(void* routerInterface);                             // 0x10038490
    void RemoveRouterInterface(void* routerInterface);                          // 0x100384A0
    void ApplyNetworkSimulator(double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance);   // 0x100384C0
    bool IsNetworkSimulatorActive();                                            // 0x10038540
    void IPToPlayerID(const char* host, uint16_t remotePort, PlayerID* playerID);       // 0x10038570
    uint16_t GetNumberOfRemoteInitiatedConnections() const;                     // 0x100385A0

    // ---- RakPeerInternals.cpp ----
    bool CheckAuthKeyPacket(const char* data, int length, PlayerID playerId);  // 0x10038690
    void HandleRPCReplyPacket(const char* data, int length, PlayerID playerId); // 0x100386C0
    void GenerateSYNCookieRandomNumber();                                       // 0x10038730
    bool AllowIncomingConnections();                                            // 0x10038790
    bool ValidSendTarget(PlayerID playerId, bool broadcast);                    // 0x100387B0

    // ---- RakPeerSend.cpp ----
    bool RPCBitStream(int* uniqueID, const BitStream* bitStream, PacketPriority priority, PacketReliability reliability,
                      char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID,
                      BitStream* replyFromTarget);                                              // 0x10039FE0
    void AddToBanList(const char* IP, unsigned milliseconds);                                   // 0x1003A090
    void ClearBanList();                                                                        // 0x1003A220
    void PingHost(const char* host, uint16_t remotePort, bool onlyReplyOnAcceptingConnections); // 0x1003A290
    void AdvertiseSystem(const char* host, uint16_t remotePort, const char* data, int dataLength);   // 0x1003A3F0
    bool DeleteCompressionLayer(bool inputLayer);                                               // 0x1003A560
    void AttachPlugin(PluginInterface* plugin);                                                 // 0x1003A5E0
    void DetachPlugin(PluginInterface* plugin);                                                 // 0x1003A620
    void PushBackPacket(Packet* packet, bool pushAtHead);                                       // 0x1003A670
    bool HandleRPCPacket(const char* data, int length, PlayerID playerId);                      // 0x1003A6A0
    void SendBuffered(const char* data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability,
                      char orderingChannel, PlayerID playerId, bool broadcast, int connectionMode);   // 0x1003A840
    void ClearBufferedCommands();                                                               // 0x1003A8D0
    void ClearRequestedConnectionList();                                                        // 0x1003A910
    void AddPacketToProducer(Packet* p);                                                        // 0x1003A950
    bool SendData(const char* data, int length, PacketPriority priority, PacketReliability reliability,
                  char orderingChannel, PlayerID playerId, bool broadcast);                     // 0x1003BB80
    bool SendBitStream(const BitStream* bitStream, PacketPriority priority, PacketReliability reliability,
                       char orderingChannel, PlayerID playerId, bool broadcast);                // 0x1003BC90
    void RemoveFromBanList(const char* IP);                                                     // 0x1003BD90
    bool IsBanned(const char* IP);                                                              // 0x1003BEA0
    int GetIndexFromPlayerIDThreaded(PlayerID playerId, bool calledFromNetworkThread);          // 0x1003BFF0
    RemoteSystemStruct* GetRemoteSystemFromPlayerID(PlayerID playerID, bool calledFromNetworkThread, bool onlyActive);  // 0x1003C0A0
    unsigned GetBestClockDifferential(PlayerID playerId);                                       // 0x1003C1A0
    bool SendImmediate(char* data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability,
                       char orderingChannel, PlayerID playerId, bool broadcast, bool useCallerDataAllocation,
                       int64_t currentTime);                                                    // 0x1003C210

    // ---- RakPeerConnection.cpp ----
    RakPeer* Construct();                                                                       // 0x1003D710
    bool IsActiveImpl();                                                                        // 0x1003D900 IsActive
    bool RPCData(int* uniqueID, const char* data, unsigned bitLength, PacketPriority priority, PacketReliability reliability,
                 char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID,
                 BitStream* replyFromTarget);                                                   // 0x1003D910 RPC(data)
    int GetIndexFromPlayerID(PlayerID playerId);                                                // 0x1003DBF0
    int GetAveragePing(PlayerID playerId);                                                      // 0x1003DC10
    int GetLastPing(PlayerID playerId);                                                         // 0x1003DC70
    int GetLowestPing(PlayerID playerId);                                                       // 0x1003DCC0
    BitStream* GetRemoteStaticData(PlayerID playerId);                                          // 0x1003DD00
    void SetRemoteStaticData(PlayerID playerId, const char* data, int length);                  // 0x1003DD50
    void SetTimeoutTime(unsigned timeMS, PlayerID target);                                      // 0x1003DDE0
    void* GetRPCMap(PlayerID playerId);                                                         // 0x1003DE20 RPCMap*
    void* GetStatistics(PlayerID playerId);                                                     // 0x1003DE80 RakNetStatisticsStruct*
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
    bool Connect(const char* host, uint16_t remotePort, const char* passwordData, int passwordDataLength);   // 0x1003FE10
    void Disconnect(unsigned blockDuration, uint8_t orderingChannel);                           // 0x1003FEE0
    Packet* ReceiveIgnoreRPC();                                                                 // 0x10040150
    void CloseConnection(PlayerID target, bool sendDisconnectionNotification, uint8_t orderingChannel);   // 0x100402C0
    void PingTarget(PlayerID target);                                                           // 0x100402F0 Ping(PlayerID)
    void SendStaticData(PlayerID target);                                                       // 0x10040310
    void ParseConnectionRequestPacket(RemoteSystemStruct* remoteSystem, PlayerID playerId, const char* data, int byteSize);  // 0x10040330
    void Destruct();                                                                            // 0x10040750 ~RakPeer
    Packet* ReceiveImpl();                                                                      // 0x10040890 Receive (RPCs are handled here)
    void SecuredConnectionConfirmation(RemoteSystemStruct* remoteSystem, const char* data);     // 0x10040910
    bool RunUpdateCycle();                                                                      // 0x10040D10
    RakPeer* ScalarDelete(unsigned flags);                                                      // 0x10042040
    bool Initialize(uint16_t maxConnections, uint16_t localPort, int threadSleepTimer, const char* forceHostAddress);  // 0x10042060
    void InitializeSecurity(const char* pubKeyE, const char* pubKeyN, const char* privKeyP, const char* privKeyQ);   // 0x10042300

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
    uint8_t rakPeerMutexes[0x18];                 // +0x344 SimpleMutex[1] (offlinePingResponse_Mutex)
    bool updateCycleIsRunning;                    // +0x35C
    unsigned bytesSentPerSecond;                  // +0x35D
    unsigned bytesReceivedPerSecond;              // +0x361
    unsigned validationInteger;                   // +0x365
    void* processPacketsThreadHandle;             // +0x369 HANDLE
    void* recvfromThreadHandle;                   // +0x36D HANDLE
    uint8_t incomingQueueMutex[0x18];             // +0x371 SimpleMutex
    uint8_t banListMutex[0x18];                   // +0x389 SimpleMutex
    BanList banList;                              // +0x3A1 List<BanStruct*>
    PluginList messageHandlerList;                // +0x3AD
    RequestedConnectionQueue requestedConnectionQueue;   // +0x3B9
    unsigned frequencyTable[256];                 // +0x3D1
    void* inputTree;                              // +0x7D1 HuffmanEncodingTree*
    void* outputTree;                             // +0x7D5
    unsigned rawBytesSent;                        // +0x7D9
    unsigned rawBytesReceived;                    // +0x7DD
    unsigned compressedBytesSent;                 // +0x7E1
    unsigned compressedBytesReceived;             // +0x7E5
    BufferedCommandQueue bufferedCommands;        // +0x7E9
    uint8_t rpcMap[0x400];                        // +0x801 RPCMap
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
