// RakNet 2.x RakPeer (0x10039FE0–0x1003C660, except RSA): ban list, Ping/AdvertiseSystem to an address we aren't
// connected to, plugins, parsing incoming RPCs, Send/SendBuffered/SendImmediate, command queues, finding a remote system
// by PlayerID and the OrderedList remoteSystemLookup. Comments point out where SA-MP differs from RakNet 2.x.
// Dead code (never called, not in a live vtable): 0x1003A970.
#include <cstring>
#include <malloc.h>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "BitStream.h"
#include "RakPeer.h"

using raknet::BanStruct;
using raknet::BitStream;
using raknet::BufferedCommandStruct;
using raknet::NetworkID;
using raknet::Packet;
using raknet::PacketPriority;
using raknet::PacketReliability;
using raknet::PlayerID;
using raknet::PlayerIDAndIndex;
using raknet::RakPeer;
using raknet::RemoteSystemStruct;
using raknet::RequestedConnectionStruct;

namespace {
constexpr uint8_t ID_PING = 7;
constexpr uint8_t ID_PING_OPEN_CONNECTIONS = 8;
constexpr uint8_t ID_TIMESTAMP = 40;
constexpr uint8_t ID_ADVERTISE_SYSTEM = 55;
constexpr uint8_t UNDEFINED_RPC_INDEX = 0xFF;
constexpr unsigned kMaxAllocaStackAllocation = 0x100000;   // MAX_ALLOCA_STACK_ALLOCATION
constexpr unsigned kMaxUnsignedLong = 0xFFFFFFFF;

const PlayerID& Unassigned() { return samp::Var<const PlayerID>(0x100FE7CC); }   // UNASSIGNED_PLAYER_ID (TU RakPeer)

void LockMutex(void* m) { samp::Thiscall<void>(0x100530C0, m); }     // SimpleMutex::Lock
void UnlockMutex(void* m) { samp::Thiscall<void>(0x100530D0, m); }   // SimpleMutex::Unlock

void* SocketLayerInstance() { return reinterpret_cast<void*>(samp::VA(0x10121911)); }   // SocketLayer::I
const char* DomainNameToIP(const char* domainName) {
    return samp::Thiscall<const char*>(0x10053280, SocketLayerInstance(), domainName);   // SocketLayer::DomainNameToIP
}
int SendTo(uintptr_t s, const char* data, int length, const char* ip, uint16_t port) {
    return samp::Thiscall<int>(0x10053400, SocketLayerInstance(), s, data, length, ip, port);   // SocketLayer::SendTo
}

uint8_t GetIndexFromFunctionName(void* rpcMap, uint8_t uniqueIdentifier) {
    return samp::Thiscall<uint8_t>(0x10050F60, rpcMap, uniqueIdentifier);   // RPCMap::GetIndexFromFunctionName
}
uint8_t* GetNodeFromIndex(void* rpcMap, uint8_t index) {
    return samp::Thiscall<uint8_t*>(0x10050F40, rpcMap, index);              // RPCMap::GetNodeFromIndex
}
bool ReliabilityLayerSend(void* rl, char* data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability,
                          char orderingChannel, bool makeDataCopy, int MTUSize, int64_t currentTime) {
    return samp::Thiscall<bool>(0x100463C0, rl, data, numberOfBitsToSend, priority, reliability, orderingChannel,   // ReliabilityLayer::Send
                                makeDataCopy, MTUSize, currentTime);
}
void EncodeArray(void* tree, uint8_t* input, unsigned sizeInBytes, BitStream* output) {
    samp::Thiscall<void>(0x100266C0, tree, input, sizeInBytes, output);      // HuffmanEncodingTree::EncodeArray
}
void DestroyHuffmanTree(void* tree) {
    samp::Thiscall<void>(0x10026860, tree);                                  // HuffmanEncodingTree::~HuffmanEncodingTree
    samp::crt::Delete(tree);
}

int BitsToBytes(int bits) { return (bits + 7) >> 3; }   // BITS_TO_BYTES

// SA-MP's RPC handler parameters (packing 1: recipient comes right after sender).
#pragma pack(push, 1)
struct RPCParametersPacked {
    uint8_t* input;
    unsigned numberOfBitsOfData;
    PlayerID sender;
    RakPeer* recipient;
    BitStream* replyToSender;   // the original doesn't set it
};
#pragma pack(pop)
using RPCFunction = void(__cdecl*)(RPCParametersPacked*);
} // namespace

// 0x10039FE0: RPC(BitStream) -> virtual RPC(data) (slot 0x54).
bool raknet::RakPeer::RPCBitStream(int* uniqueID, const BitStream* bitStream, PacketPriority priority, PacketReliability reliability,
                                   char orderingChannel, PlayerID playerId, bool broadcast, bool shiftTimestamp, NetworkID networkID,
                                   BitStream* replyFromTarget) {
    if (bitStream)
        return VCall<bool, 0x54>(uniqueID, reinterpret_cast<const char*>(bitStream->GetData()),
                                 static_cast<unsigned>(bitStream->GetNumberOfBitsUsed()), priority, reliability, orderingChannel,
                                 playerId, broadcast, shiftTimestamp, networkID, replyFromTarget);
    return VCall<bool, 0x54>(uniqueID, static_cast<const char*>(nullptr), 0u, priority, reliability, orderingChannel,
                             playerId, broadcast, shiftTimestamp, networkID, replyFromTarget);
}

// ---- Ban list ----

// 0x1003A090. SA-MP: 127.0.0.1 can't be banned; the strcmp comes before the null check of IP (same as in the original).
void raknet::RakPeer::AddToBanList(const char* IP, unsigned milliseconds) {
    const unsigned time = orig::GetTime();
    if (strcmp(IP, "127.0.0.1") == 0) return;
    if (IP == nullptr || IP[0] == 0 || strlen(IP) > 15) return;

    unsigned index = 0;
    LockMutex(banListMutex);
    for (; index < banList.Size(); index++) {
        BanStruct* ban = reinterpret_cast<BanStruct*>(banList[index]);
        if (strcmp(IP, ban->IP) == 0) {
            // Already in the list, so only the expiry time is updated.
            if (milliseconds == 0) ban->timeout = 0;
            else ban->timeout = time + milliseconds;
            UnlockMutex(banListMutex);
            return;
        }
    }
    UnlockMutex(banListMutex);

    auto* banStruct = static_cast<BanStruct*>(samp::crt::New(sizeof(BanStruct)));
    banStruct->IP = static_cast<char*>(samp::crt::New(16));
    if (milliseconds == 0) banStruct->timeout = 0;
    else banStruct->timeout = time + milliseconds;
    strcpy(banStruct->IP, IP);
    LockMutex(banListMutex);
    banList.Insert(reinterpret_cast<char*>(banStruct));
    UnlockMutex(banListMutex);
}
// 0x1003A220
void raknet::RakPeer::ClearBanList() {
    unsigned index = 0;
    LockMutex(banListMutex);
    for (; index < banList.Size(); index++) {
        samp::crt::Delete(reinterpret_cast<BanStruct*>(banList[index])->IP);
        samp::crt::Delete(banList[index]);
    }
    banList.Clear(false);
    UnlockMutex(banListMutex);
}
// 0x1003BD90
void raknet::RakPeer::RemoveFromBanList(const char* IP) {
    if (IP == nullptr || IP[0] == 0 || strlen(IP) > 15) return;
    unsigned index = 0;
    BanStruct* temp = nullptr;
    LockMutex(banListMutex);
    for (; index < banList.Size(); index++) {
        if (strcmp(IP, reinterpret_cast<BanStruct*>(banList[index])->IP) == 0) {
            temp = reinterpret_cast<BanStruct*>(banList[index]);
            banList[index] = banList[banList.Size() - 1];
            banList.RemoveAtIndex(banList.Size() - 1);
            break;
        }
    }
    UnlockMutex(banListMutex);
    if (temp) {
        samp::crt::Delete(temp->IP);
        samp::crt::Delete(temp);
    }
}
// 0x1003BEA0: '*' in a ban list entry matches any end of the address.
bool raknet::RakPeer::IsBanned(const char* IP) {
    if (IP == nullptr || IP[0] == 0 || strlen(IP) > 15) return false;
    unsigned banListIndex = 0;
    if (banList.Size() == 0) return false;   // no mutex if the list is empty

    const unsigned time = orig::GetTime();
    LockMutex(banListMutex);
    while (banListIndex < banList.Size()) {
        BanStruct* ban = reinterpret_cast<BanStruct*>(banList[banListIndex]);
        if (ban->timeout > 0 && ban->timeout < time) {
            // An expired ban is deleted, so the index doesn't advance.
            BanStruct* temp = ban;
            banList[banListIndex] = banList[banList.Size() - 1];
            banList.RemoveAtIndex(banList.Size() - 1);
            samp::crt::Delete(temp->IP);
            samp::crt::Delete(temp);
        } else {
            unsigned characterIndex = 0;
            for (;;) {
                if (ban->IP[characterIndex] == IP[characterIndex]) {
                    if (IP[characterIndex] == 0) {
                        UnlockMutex(banListMutex);
                        return true;
                    }
                    characterIndex++;
                } else {
                    if (ban->IP[characterIndex] == 0 || IP[characterIndex] == 0) break;
                    if (ban->IP[characterIndex] == '*') {
                        UnlockMutex(banListMutex);
                        return true;
                    }
                    break;
                }
            }
            banListIndex++;
        }
    }
    UnlockMutex(banListMutex);
    return false;
}

// ---- Systems we aren't connected to ----

// 0x1003A290: Ping(host, port, onlyReplyOnAcceptingConnections); SA-MP doesn't check IsActive.
void raknet::RakPeer::PingHost(const char* host, uint16_t remotePort, bool onlyReplyOnAcceptingConnections) {
    if (host == nullptr) return;
    if (host[0] < '0' || host[0] > '2') host = DomainNameToIP(host);

    PlayerID playerId;
    VCall<void, 0xBC>(host, remotePort, &playerId);   // IPToPlayerID

    BitStream bitStream(static_cast<int>(sizeof(uint8_t) + sizeof(unsigned)));
    if (onlyReplyOnAcceptingConnections) bitStream.Write<uint8_t>(ID_PING_OPEN_CONNECTIONS);
    else bitStream.Write<uint8_t>(ID_PING);
    bitStream.Write<unsigned>(orig::GetTime());

    for (unsigned i = 0; i < messageHandlerList.Size(); i++)
        VirtualCall<void, 0x1C>(messageHandlerList[i], reinterpret_cast<const char*>(bitStream.GetData()),   // OnDirectSocketSend
                                static_cast<unsigned>(bitStream.GetNumberOfBitsUsed()), playerId);
    SendTo(connectionSocket, reinterpret_cast<const char*>(bitStream.GetData()), BitsToBytes(bitStream.GetNumberOfBitsUsed()),
           host, remotePort);
}
// 0x1003A3F0
void raknet::RakPeer::AdvertiseSystem(const char* host, uint16_t remotePort, const char* data, int dataLength) {
    if (IsActive() == false) return;
    if (host == nullptr) return;
    if (host[0] < '0' || host[0] > '2') host = DomainNameToIP(host);

    PlayerID playerId;
    VCall<void, 0xBC>(host, remotePort, &playerId);   // IPToPlayerID

    BitStream bitStream;
    bitStream.Write<uint8_t>(ID_ADVERTISE_SYSTEM);
    if (dataLength > 0) bitStream.Write(data, dataLength);
    else bitStream.Write<uint8_t>(0);

    for (unsigned i = 0; i < messageHandlerList.Size(); i++)
        VirtualCall<void, 0x1C>(messageHandlerList[i], reinterpret_cast<const char*>(bitStream.GetData()),   // OnDirectSocketSend
                                static_cast<unsigned>(bitStream.GetNumberOfBitsUsed()), playerId);
    SendTo(connectionSocket, reinterpret_cast<const char*>(bitStream.GetData()), BitsToBytes(bitStream.GetNumberOfBitsUsed()),
           host, remotePort);
}

// ---- Compression, plugins, packet queues ----

// 0x1003A560
bool raknet::RakPeer::DeleteCompressionLayer(bool inputLayer) {
    if (IsActive()) return false;
    if (inputLayer) {
        if (inputTree) {
            DestroyHuffmanTree(inputTree);
            inputTree = nullptr;
        }
    } else {
        if (outputTree) {
            DestroyHuffmanTree(outputTree);
            outputTree = nullptr;
        }
    }
    return true;
}
// 0x1003A5E0
void raknet::RakPeer::AttachPlugin(PluginInterface* plugin) {
    if (messageHandlerList.GetIndexOf(plugin) == kMaxUnsignedLong) {
        messageHandlerList.Insert(plugin);
        VirtualCall<void, 0x00>(plugin, this);   // OnAttach
    }
}
// 0x1003A620
void raknet::RakPeer::DetachPlugin(PluginInterface* plugin) {
    if (plugin == nullptr) return;
    const unsigned index = messageHandlerList.GetIndexOf(plugin);
    if (index != kMaxUnsignedLong) {
        VirtualCall<void, 0x04>(messageHandlerList[index], this);   // OnDetach
        // The order doesn't matter: the last one takes the place of the removed one.
        messageHandlerList[index] = messageHandlerList[messageHandlerList.Size() - 1];
        messageHandlerList.Del(1);
    }
}
// 0x1003A670: returned packets go to packetPool (+0xDCE), which Receive reads.
void raknet::RakPeer::PushBackPacket(Packet* packet, bool pushAtHead) {
    if (pushAtHead) packetPool.PushAtHead(packet, 0);
    else packetPool.Push(packet);
}
// 0x1003A950
void raknet::RakPeer::AddPacketToProducer(Packet* p) {
    *packetSingleProducerConsumer.WriteLock() = p;
    packetSingleProducerConsumer.WriteUnlock();
}

// ---- RPC ----

// 0x1003A6A0: SA-MP: no playerIndex and no reply to the sender; a handler is void __cdecl(RPCParameters*).
bool raknet::RakPeer::HandleRPCPacket(const char* data, int length, PlayerID playerId) {
    BitStream incomingBitStream(data, static_cast<uint32_t>(length), false);
    RPCParametersPacked rpcParms;
    rpcParms.sender = playerId;
    rpcParms.recipient = this;

    incomingBitStream.IgnoreBits(8);
    if (data[0] == ID_TIMESTAMP) incomingBitStream.IgnoreBits(8 * (sizeof(uint8_t) + sizeof(unsigned)));

    uint8_t uniqueIdentifier;
    incomingBitStream.Read<uint8_t>(uniqueIdentifier);
    const uint8_t rpcIndex = GetIndexFromFunctionName(rpcMap, uniqueIdentifier);

    if (incomingBitStream.ReadCompressed(reinterpret_cast<uint8_t*>(&rpcParms.numberOfBitsOfData), 32, true) == false ||
        rpcIndex == UNDEFINED_RPC_INDEX)
        return false;
    uint8_t* node = GetNodeFromIndex(rpcMap, rpcIndex);   // RPCNode: uniqueIdentifier, functionPointer (+1)
    if (node == nullptr) return false;
    const RPCFunction functionPointer = *reinterpret_cast<RPCFunction*>(node + 1);

    if (rpcParms.numberOfBitsOfData == 0) {
        rpcParms.input = nullptr;
        functionPointer(&rpcParms);
        return true;
    }

    const int unreadBits = incomingBitStream.GetNumberOfBitsUsed() - incomingBitStream.GetReadOffset();
    if (unreadBits == 0) return false;
    const int byteCount = BitsToBytes(unreadBits);
    bool usedAlloca = false;
    if (byteCount < static_cast<int>(kMaxAllocaStackAllocation)) {
        rpcParms.input = static_cast<uint8_t*>(_alloca(byteCount));
        usedAlloca = true;
    } else {
        rpcParms.input = static_cast<uint8_t*>(samp::crt::New(byteCount));
    }
    // Same as in the original: if reading fails, the allocated memory isn't freed.
    if (incomingBitStream.ReadBits(rpcParms.input, static_cast<int>(rpcParms.numberOfBitsOfData), false) == false) return false;
    functionPointer(&rpcParms);
    if (usedAlloca == false && rpcParms.input) samp::crt::Delete(rpcParms.input);
    return true;
}

// ---- Sending ----

// 0x1003BB80: Send(data, length in bytes). SA-MP: connectionMode = NO_ACTION.
bool raknet::RakPeer::SendData(const char* data, int length, PacketPriority priority, PacketReliability reliability,
                               char orderingChannel, PlayerID playerId, bool broadcast) {
    if (data == nullptr || length < 0) return false;
    if (remoteSystemList == nullptr || endThreads == true) return false;
    if (broadcast == false && playerId == Unassigned()) return false;
    if (broadcast == false && router && VCall<int, 0x5C>(playerId) == -1)   // GetIndexFromPlayerID
        return VirtualCall<bool, 0x00>(router, data, length * 8, priority, reliability, orderingChannel, playerId);   // RouterInterface::Send
    SendBuffered(data, length * 8, priority, reliability, orderingChannel, playerId, broadcast, RemoteSystemStruct::NO_ACTION);
    return true;
}
// 0x1003BC90 — Send(BitStream).
bool raknet::RakPeer::SendBitStream(const BitStream* bitStream, PacketPriority priority, PacketReliability reliability,
                                    char orderingChannel, PlayerID playerId, bool broadcast) {
    if (BitsToBytes(bitStream->GetNumberOfBitsUsed()) == 0) return false;
    if (remoteSystemList == nullptr || endThreads == true) return false;
    if (broadcast == false && playerId == Unassigned()) return false;
    if (broadcast == false && router && VCall<int, 0x5C>(playerId) == -1)   // GetIndexFromPlayerID
        return VirtualCall<bool, 0x00>(router, reinterpret_cast<const char*>(bitStream->GetData()), bitStream->GetNumberOfBitsUsed(),
                                       priority, reliability, orderingChannel, playerId);   // RouterInterface::Send
    SendBuffered(reinterpret_cast<const char*>(bitStream->GetData()), bitStream->GetNumberOfBitsUsed(), priority, reliability,
                 orderingChannel, playerId, broadcast, RemoteSystemStruct::NO_ACTION);
    return true;
}
// 0x1003A840: copies the data into the update thread's command queue. SA-MP doesn't set networkID/blockingCommand.
void raknet::RakPeer::SendBuffered(const char* data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability,
                                   char orderingChannel, PlayerID playerId, bool broadcast, int connectionMode) {
    BufferedCommandStruct* bcs = bufferedCommands.WriteLock();
    bcs->data = static_cast<char*>(samp::crt::New(BitsToBytes(numberOfBitsToSend)));
    memcpy(bcs->data, data, BitsToBytes(numberOfBitsToSend));
    bcs->numberOfBitsToSend = numberOfBitsToSend;
    bcs->priority = priority;
    bcs->reliability = reliability;
    bcs->orderingChannel = orderingChannel;
    bcs->playerId = playerId;
    bcs->broadcast = broadcast;
    bcs->connectionMode = connectionMode;
    bcs->command = 0;   // BCS_SEND
    bufferedCommands.WriteUnlock();
}
// 0x1003A8D0
void raknet::RakPeer::ClearBufferedCommands() {
    BufferedCommandStruct* bcs;
    while ((bcs = bufferedCommands.ReadLock()) != nullptr) {
        if (bcs->data) samp::crt::Delete(bcs->data);
        bufferedCommands.ReadUnlock();
    }
    bufferedCommands.Clear();
}
// 0x1003A910
void raknet::RakPeer::ClearRequestedConnectionList() {
    RequestedConnectionStruct* rcs;
    while ((rcs = requestedConnectionQueue.ReadLock()) != nullptr) {
        if (rcs->data) samp::crt::Delete(rcs->data);
        requestedConnectionQueue.ReadUnlock();
    }
    requestedConnectionQueue.Clear();
}
// 0x1003C210: sends from the update thread. Returns true if the reliability layer took the caller's buffer.
bool raknet::RakPeer::SendImmediate(char* data, int numberOfBitsToSend, PacketPriority priority, PacketReliability reliability,
                                    char orderingChannel, PlayerID playerId, bool broadcast, bool useCallerDataAllocation,
                                    int64_t currentTime) {
    unsigned* sendList;
    unsigned sendListSize;
    unsigned remoteSystemIndex, sendListIndex;
    const unsigned numberOfBytesUsed = static_cast<unsigned>(BitsToBytes(numberOfBitsToSend));
    bool callerDataAllocationUsed = false;
    sendListSize = 0;

    if (broadcast == false) {
        sendList = static_cast<unsigned*>(_alloca(sizeof(unsigned)));
        remoteSystemIndex = static_cast<unsigned>(GetIndexFromPlayerIDThreaded(playerId, true));
        if (remoteSystemIndex == static_cast<unsigned>(-1)) return false;
        const int connectMode = remoteSystemList[remoteSystemIndex].connectMode;
        if (connectMode == RemoteSystemStruct::DISCONNECT_ASAP || connectMode == RemoteSystemStruct::DISCONNECT_ASAP_SILENTLY ||
            connectMode == RemoteSystemStruct::DISCONNECT_ON_NO_ACK)
            return false;
        sendList[0] = remoteSystemIndex;
        sendListSize = 1;
    } else {
        sendList = static_cast<unsigned*>(_alloca(sizeof(unsigned) * maximumNumberOfPeers));
        for (remoteSystemIndex = 0; remoteSystemIndex < maximumNumberOfPeers; remoteSystemIndex++) {
            const RemoteSystemStruct& rs = remoteSystemList[remoteSystemIndex];
            if (rs.isActive && rs.playerId != playerId && rs.playerId != Unassigned()) sendList[sendListSize++] = remoteSystemIndex;
        }
        if (sendListSize == 0) return false;
    }

    for (sendListIndex = 0; sendListIndex < sendListSize; sendListIndex++) {
        if (trackFrequencyTable) {
            for (unsigned i = 0; i < numberOfBytesUsed; i++) frequencyTable[static_cast<uint8_t>(data[i])]++;
            rawBytesSent += numberOfBytesUsed;
        }
        RemoteSystemStruct& rs = remoteSystemList[sendList[sendListIndex]];
        if (outputTree) {
            BitStream bitStreamCopy(static_cast<int>(numberOfBytesUsed));
            EncodeArray(outputTree, reinterpret_cast<uint8_t*>(data), numberOfBytesUsed, &bitStreamCopy);
            compressedBytesSent += BitsToBytes(bitStreamCopy.GetNumberOfBitsUsed());
            ReliabilityLayerSend(rs.ReliabilityLayer(), reinterpret_cast<char*>(bitStreamCopy.GetData()), bitStreamCopy.GetNumberOfBitsUsed(),
                                 priority, reliability, orderingChannel, true, MTUSize, currentTime);
        } else {
            // Send may split the packet and free data, so only the last recipient gets the caller's own buffer.
            const bool useData = useCallerDataAllocation && callerDataAllocationUsed == false && sendListIndex + 1 == sendListSize;
            ReliabilityLayerSend(rs.ReliabilityLayer(), data, numberOfBitsToSend, priority, reliability, orderingChannel,
                                 useData == false, MTUSize, currentTime);
            if (useData) callerDataAllocationUsed = true;
        }
        if (reliability == RELIABLE || reliability == RELIABLE_ORDERED || reliability == RELIABLE_SEQUENCED)
            rs.lastReliableSend = static_cast<unsigned>(currentTime / 1000);
    }
    return callerDataAllocationUsed;
}

// ---- Finding a remote system ----

// 0x1003BFF0: GetIndexFromPlayerID(playerId, calledFromNetworkThread): on the network thread it uses remoteSystemLookup.
int raknet::RakPeer::GetIndexFromPlayerIDThreaded(PlayerID playerId, bool calledFromNetworkThread) {
    if (playerId == Unassigned()) return -1;
    if (calledFromNetworkThread) {
        bool objectExists;
        const unsigned index = remoteSystemLookup.GetIndexFromKey(playerId, &objectExists);
        if (objectExists) return static_cast<int>(remoteSystemLookup.At(index).index);
        return -1;
    }
    for (unsigned i = 0; i < maximumNumberOfPeers; i++)
        if (remoteSystemList[i].isActive && remoteSystemList[i].playerId == playerId) return static_cast<int>(i);
    return -1;
}
// 0x1003C0A0
RemoteSystemStruct* raknet::RakPeer::GetRemoteSystemFromPlayerID(PlayerID playerID, bool calledFromNetworkThread, bool onlyActive) {
    if (playerID == Unassigned()) return nullptr;
    if (calledFromNetworkThread) {
        bool objectExists;
        const unsigned index = remoteSystemLookup.GetIndexFromKey(playerID, &objectExists);
        if (objectExists) return remoteSystemList + remoteSystemLookup.At(index).index;
        return nullptr;
    }
    int deadConnectionIndex = -1;
    for (unsigned i = 0; i < maximumNumberOfPeers; i++) {
        if (remoteSystemList[i].playerId == playerID) {
            if (remoteSystemList[i].isActive) return remoteSystemList + i;
            if (deadConnectionIndex == -1) deadConnectionIndex = static_cast<int>(i);
        }
    }
    if (deadConnectionIndex != -1 && onlyActive == false) return remoteSystemList + deadConnectionIndex;
    return nullptr;
}
// 0x1003C1A0: clock difference, from the measurement with the lowest ping.
unsigned raknet::RakPeer::GetBestClockDifferential(PlayerID playerId) {
    RemoteSystemStruct* remoteSystem = GetRemoteSystemFromPlayerID(playerId, true, true);
    if (remoteSystem == nullptr) return 0;
    unsigned clockDifferential = 0;
    int lowestPingSoFar = 65535;
    for (int counter = 0; counter < RemoteSystemStruct::kPingTimesArraySize; counter++) {
        const PingAndClockDifferential& pc = remoteSystem->pingAndClockDifferential[counter];
        if (pc.pingTime == 65535) break;
        if (pc.pingTime < lowestPingSoFar) {
            clockDifferential = pc.clockDifferential;
            lowestPingSoFar = pc.pingTime;
        }
    }
    return clockDifferential;
}

// ---- OrderedList<PlayerID, PlayerIDAndIndex, PlayerIDAndIndexComp> ----

// 0x1003A9F0
raknet::RemoteSystemLookup* raknet::RemoteSystemLookup::Construct() {
    RemoteSystemLookupList& list = orderedList;
    list.Construct();
    return this;
}
// 0x1003C540
void raknet::RemoteSystemLookup::Destruct() {
    Clear();
    RemoteSystemLookupList& list = orderedList;
    list.Destruct();
}
// 0x1003AA00: binary search; if it isn't found, returns where to insert it.
unsigned raknet::RemoteSystemLookup::GetIndexFromKey(const PlayerID& key, bool* objectExists) {
    if (orderedList.Size() == 0) {
        *objectExists = false;
        return 0;
    }
    int upperBound = static_cast<int>(orderedList.Size()) - 1;
    int lowerBound = 0;
    int index = static_cast<int>(orderedList.Size()) / 2;
    for (;;) {
        const int res = PlayerIDAndIndexComp(key, orderedList[index].playerId);
        if (res == 0) {
            *objectExists = true;
            return static_cast<unsigned>(index);
        }
        if (res < 0) upperBound = index - 1;
        else lowerBound = index + 1;
        index = lowerBound + (upperBound - lowerBound) / 2;
        if (lowerBound > upperBound) {
            *objectExists = false;
            return static_cast<unsigned>(lowerBound);
        }
    }
}
// 0x1003AAA0
PlayerIDAndIndex& raknet::RemoteSystemLookup::At(unsigned position) { return orderedList[position]; }
// 0x1003AAB0
void raknet::RemoteSystemLookup::Clear() { orderedList.Clear(false); }
// 0x1003C590
unsigned raknet::RemoteSystemLookup::Insert(const PlayerID& key, const PlayerIDAndIndex& data) {
    bool objectExists;
    const unsigned index = GetIndexFromKey(key, &objectExists);
    if (objectExists) return static_cast<unsigned>(-1);   // already there
    if (index >= orderedList.Size()) {
        orderedList.Insert(data);
        return orderedList.Size() - 1;
    }
    orderedList.InsertAt(data, index);
    return index;
}
// 0x1003C620
unsigned raknet::RemoteSystemLookup::Remove(const PlayerID& key) {
    bool objectExists;
    const unsigned index = GetIndexFromKey(key, &objectExists);
    if (objectExists == false) return 0;
    orderedList.RemoveAtIndex(index);
    return index;
}

void InjectRakPeerSendHooks() {
    RH_METHOD("RakPeer::RPC(bitStream)", 0x10039FE0, &raknet::RakPeer::RPCBitStream);
    RH_METHOD("RakPeer::AddToBanList", 0x1003A090, &raknet::RakPeer::AddToBanList);
    RH_METHOD("RakPeer::ClearBanList", 0x1003A220, &raknet::RakPeer::ClearBanList);
    RH_METHOD("RakPeer::PingHost", 0x1003A290, &raknet::RakPeer::PingHost);
    RH_METHOD("RakPeer::AdvertiseSystem", 0x1003A3F0, &raknet::RakPeer::AdvertiseSystem);
    RH_METHOD("RakPeer::DeleteCompressionLayer", 0x1003A560, &raknet::RakPeer::DeleteCompressionLayer);
    RH_METHOD("RakPeer::AttachPlugin", 0x1003A5E0, &raknet::RakPeer::AttachPlugin);
    RH_METHOD("RakPeer::DetachPlugin", 0x1003A620, &raknet::RakPeer::DetachPlugin);
    RH_METHOD("RakPeer::PushBackPacket", 0x1003A670, &raknet::RakPeer::PushBackPacket);
    RH_METHOD("RakPeer::HandleRPCPacket", 0x1003A6A0, &raknet::RakPeer::HandleRPCPacket);
    RH_METHOD("RakPeer::SendBuffered", 0x1003A840, &raknet::RakPeer::SendBuffered);
    RH_METHOD("RakPeer::ClearBufferedCommands", 0x1003A8D0, &raknet::RakPeer::ClearBufferedCommands);
    RH_METHOD("RakPeer::ClearRequestedConnectionList", 0x1003A910, &raknet::RakPeer::ClearRequestedConnectionList);
    RH_METHOD("RakPeer::AddPacketToProducer", 0x1003A950, &raknet::RakPeer::AddPacketToProducer);
    RH_METHOD("RakPeer::SendData", 0x1003BB80, &raknet::RakPeer::SendData);
    RH_METHOD("RakPeer::SendBitStream", 0x1003BC90, &raknet::RakPeer::SendBitStream);
    RH_METHOD("RakPeer::RemoveFromBanList", 0x1003BD90, &raknet::RakPeer::RemoveFromBanList);
    RH_METHOD("RakPeer::IsBanned", 0x1003BEA0, &raknet::RakPeer::IsBanned);
    RH_METHOD("RakPeer::GetIndexFromPlayerIDThreaded", 0x1003BFF0, &raknet::RakPeer::GetIndexFromPlayerIDThreaded);
    RH_METHOD("RakPeer::GetRemoteSystemFromPlayerID", 0x1003C0A0, &raknet::RakPeer::GetRemoteSystemFromPlayerID);
    RH_METHOD("RakPeer::GetBestClockDifferential", 0x1003C1A0, &raknet::RakPeer::GetBestClockDifferential);
    RH_METHOD("RakPeer::SendImmediate", 0x1003C210, &raknet::RakPeer::SendImmediate);
    // OrderedList<PlayerID, PlayerIDAndIndex> remoteSystemLookup and its List
    RH_METHOD("OrderedList<PlayerID,PlayerIDAndIndex>::Construct", 0x1003A9F0, &raknet::RemoteSystemLookup::Construct);
    RH_METHOD("OrderedList<PlayerID,PlayerIDAndIndex>::Destruct", 0x1003C540, &raknet::RemoteSystemLookup::Destruct);
    RH_METHOD("OrderedList<PlayerID,PlayerIDAndIndex>::GetIndexFromKey", 0x1003AA00, &raknet::RemoteSystemLookup::GetIndexFromKey);
    RH_METHOD("OrderedList<PlayerID,PlayerIDAndIndex>::At", 0x1003AAA0, &raknet::RemoteSystemLookup::At);
    RH_METHOD("OrderedList<PlayerID,PlayerIDAndIndex>::Clear", 0x1003AAB0, &raknet::RemoteSystemLookup::Clear);
    RH_METHOD("OrderedList<PlayerID,PlayerIDAndIndex>::Insert", 0x1003C590, &raknet::RemoteSystemLookup::Insert);
    RH_METHOD("OrderedList<PlayerID,PlayerIDAndIndex>::Remove", 0x1003C620, &raknet::RemoteSystemLookup::Remove);
    RH_METHOD("List<PlayerIDAndIndex>::Insert", 0x1003AB00, &raknet::RemoteSystemLookupList::Insert);
    RH_METHOD("List<PlayerIDAndIndex>::InsertAt", 0x1003AB90, &raknet::RemoteSystemLookupList::InsertAt);
    RH_METHOD("List<PlayerIDAndIndex>::RemoveAtIndex", 0x1003AC40, &raknet::RemoteSystemLookupList::RemoveAtIndex);
    RH_METHOD("List<char*>::RemoveAtIndex", 0x1003AAC0, &raknet::BanList::RemoveAtIndex);
    RH_METHOD("Queue<Packet*>::PushAtHead", 0x100390E0, &raknet::PacketQueue::PushAtHead);
}
