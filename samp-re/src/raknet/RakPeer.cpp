// RakNet 2.x RakPeer: parsing UDP datagrams (ProcessNetworkPacket, 0x1003ED00) and RakPeer's network core
// (Connect/Disconnect, Receive, the update loop, Initialize). Comments point out where SA-MP differs from RakNet 2.x.
#include <cstring>
#include <winsock2.h>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "BitStream.h"
#include "RakPeer.h"

using raknet::BanList;
using raknet::BitStream;
using raknet::BufferedCommandQueue;
using raknet::BufferedCommandStruct;
using raknet::PingAndClockDifferential;
using raknet::PluginList;
using raknet::Packet;
using raknet::PacketQueue;
using raknet::PacketSPSC;
using raknet::PlayerID;
using raknet::RakPeer;
using raknet::RemoteSystemStruct;
using raknet::RequestedConnectionQueue;
using raknet::RequestedConnectionStruct;

namespace {
constexpr uint8_t ID_INTERNAL_PING = 6;
constexpr uint8_t ID_PING = 7;
constexpr uint8_t ID_PING_OPEN_CONNECTIONS = 8;
constexpr uint8_t ID_CONNECTED_PONG = 9;
constexpr uint8_t ID_REQUEST_STATIC_DATA = 10;
constexpr uint8_t ID_CONNECTION_REQUEST = 11;
constexpr uint8_t ID_AUTH_KEY = 12;                 // SA-MP
constexpr uint8_t ID_SECURED_CONNECTION_RESPONSE = 15;
constexpr uint8_t ID_SECURED_CONNECTION_CONFIRMATION = 16;
constexpr uint8_t ID_RPC_MAPPING = 17;
constexpr uint8_t ID_RPC = 20;
constexpr uint8_t ID_RPC_REPLY = 21;
constexpr uint8_t ID_DETECT_LOST_CONNECTIONS = 23;
constexpr uint8_t ID_OPEN_CONNECTION_REQUEST = 24;
constexpr uint8_t ID_OPEN_CONNECTION_REPLY = 25;
constexpr uint8_t ID_OPEN_CONNECTION_COOKIE = 26;   // SA-MP
constexpr uint8_t ID_CONNECTION_ATTEMPT_FAILED = 29;
constexpr uint8_t ID_NEW_INCOMING_CONNECTION = 30;
constexpr uint8_t ID_NO_FREE_INCOMING_CONNECTIONS = 31;
constexpr uint8_t ID_DISCONNECTION_NOTIFICATION = 32;
constexpr uint8_t ID_CONNECTION_LOST = 33;
constexpr uint8_t ID_CONNECTION_REQUEST_ACCEPTED = 34;
constexpr uint8_t ID_RSA_PUBLIC_KEY_MISMATCH = 35;
constexpr uint8_t ID_CONNECTION_BANNED = 36;
constexpr uint8_t ID_INVALID_PASSWORD = 37;
constexpr uint8_t ID_MODIFIED_PACKET = 38;
constexpr uint8_t ID_PONG = 39;
constexpr uint8_t ID_TIMESTAMP = 40;
constexpr uint8_t ID_RECEIVED_STATIC_DATA = 41;
constexpr uint8_t ID_ADVERTISE_SYSTEM = 55;
constexpr int kMaxOfflineDataLength = 400;          // MAX_OFFLINE_DATA_LENGTH
constexpr int kActionConnect = 1;                   // RequestedConnectionStruct::CONNECT
constexpr int kMaximumMtuSize = 1492;               // MAXIMUM_MTU_SIZE
constexpr unsigned kSha1Size = 0xB4;                // sizeof(CSHA1)
constexpr unsigned kMessagesOnResendQueueOffset = 0x9C;   // RakNetStatisticsStruct::messagesOnResendQueue

const PlayerID& Unassigned() { return samp::Var<const PlayerID>(0x100FE7CC); }   // UNASSIGNED_PLAYER_ID
uint16_t& OpenConnectionCookie() { return samp::Var<uint16_t>(0x10118CF8); }   // SA-MP: the cookie from ID_OPEN_CONNECTION_COOKIE
unsigned CookieXorKey() { return samp::Var<const unsigned>(0x100FE7C8); }       // SA-MP: 0x6969

int BitsToBytes(int bits) { return (bits + 7) >> 3; }   // BITS_TO_BYTES
int64_t GetTimeNS() { return samp::Cdecl<int64_t>(0x1002E110); }           // RakNet::GetTimeNS
unsigned RandomMT() { return samp::Cdecl<unsigned>(0x100434C0); }          // randomMT
unsigned InetAddr(const char* cp) { return samp::Stdcall<unsigned>(samp::Var<uintptr_t>(0x100E5440), cp); }   // inet_addr (samp.dll's import)

void LockMutex(void* m) { samp::Thiscall<void>(0x100530C0, m); }     // SimpleMutex::Lock
void UnlockMutex(void* m) { samp::Thiscall<void>(0x100530D0, m); }   // SimpleMutex::Unlock

void RakSleep(unsigned ms) { samp::Cdecl<void>(0x10043360, ms); }
void ResetReliabilityLayer(void* rl, bool resetVariables) { samp::Thiscall<void>(0x10049BB0, rl, resetVariables); }   // ReliabilityLayer::Reset

void* SocketLayerInstance() { return reinterpret_cast<void*>(samp::VA(0x10121911)); }   // SocketLayer::I
int SendToAddress(uintptr_t s, const char* data, int length, unsigned binaryAddress, uint16_t port) {
    return samp::Thiscall<int>(0x10053370, SocketLayerInstance(), s, data, length, binaryAddress, port);   // SocketLayer::SendTo(binaryAddress)
}
const char* DomainNameToIP(const char* domainName) {
    return samp::Thiscall<const char*>(0x10053280, SocketLayerInstance(), domainName);   // SocketLayer::DomainNameToIP
}
int RecvFrom(uintptr_t s, RakPeer* rakPeer, int* errorCode) {
    return samp::Thiscall<int>(0x100532C0, SocketLayerInstance(), s, rakPeer, errorCode);   // SocketLayer::RecvFrom
}
uintptr_t CreateBoundSocket(uint16_t port, bool blockingSocket, const char* forceHostAddress) {
    return samp::Thiscall<uintptr_t>(0x10053170, SocketLayerInstance(), port, blockingSocket, forceHostAddress);   // SocketLayer::CreateBoundSocket
}
uint16_t GetLocalPort(uintptr_t s) { return samp::Thiscall<uint16_t>(0x100534B0, SocketLayerInstance(), s); }   // SocketLayer::GetLocalPort
void GetMyIP(char ipList[10][16]) { samp::Thiscall<void>(0x10053430, SocketLayerInstance(), ipList); }       // SocketLayer::GetMyIP
int SendTo(uintptr_t s, const char* data, int length, const char* ip, uint16_t port) {
    return samp::Thiscall<int>(0x10053400, SocketLayerInstance(), s, data, length, ip, port);   // SocketLayer::SendTo(ip)
}

// ReliabilityLayer (0x702 bytes inside RemoteSystemStruct).
void* ReliabilityLayerStatistics(void* rl, bool b) { return samp::Thiscall<void*>(0x10047290, rl, b); }   // GetStatistics
unsigned GetTimeoutTime(void* rl) { return samp::Thiscall<unsigned>(0x100435B0, rl); }
void ReliabilityLayerUpdate(void* rl, uintptr_t s, PlayerID playerId, int MTUSize, int64_t time, void* messageHandlerList) {
    samp::Thiscall<void>(0x100493A0, rl, s, playerId, MTUSize, time, messageHandlerList);   // ReliabilityLayer::Update
}
bool IsDeadConnection(void* rl) { return samp::Thiscall<bool>(0x10043910, rl); }
bool IsDataWaiting(void* rl) { return samp::Thiscall<bool>(0x10046570, rl); }
bool AreAcksWaiting(void* rl) { return samp::Thiscall<bool>(0x10046610, rl); }
bool IsCheater(void* rl) { return samp::Thiscall<bool>(0x10043900, rl); }
int ReliabilityLayerReceive(void* rl, uint8_t** data) { return samp::Thiscall<int>(0x10044D70, rl, data); }   // ReliabilityLayer::Receive
void SetPing(void* rl, uint16_t ping) { samp::Thiscall<void>(0x100454C0, rl, ping); }
void RLApplyNetworkSimulator(void* rl, double maxSendBPS, uint16_t minExtraPing, uint16_t extraPingVariance) {
    samp::Thiscall<void>(0x100436E0, rl, maxSendBPS, minExtraPing, extraPingVariance);   // ReliabilityLayer::ApplyNetworkSimulator
}
void DecodeArray(void* tree, uint8_t* input, unsigned sizeInBits, BitStream* output) {
    samp::Thiscall<void>(0x10026090, tree, input, sizeInBits, output);   // HuffmanEncodingTree::DecodeArray
}

void SetEncryptionKey(void* rl, const uint8_t* key) { samp::Thiscall<void>(0x10043560, rl, key); }   // ReliabilityLayer::SetEncryptionKey
bool HandleSocketReceiveFromConnectedPlayer(void* rl, const char* buffer, int length, PlayerID playerId, void* messageHandlerList,
                                            int MTUSize, bool* shouldBanPeer) {
    return samp::Thiscall<bool>(0x10048B10, rl, buffer, length, playerId, messageHandlerList, MTUSize, shouldBanPeer);
}

// Calls through RakPeer's vtable (RakClient may override them).
const char* PlayerIDToDottedIP(RakPeer* rakPeer, PlayerID playerId) { return rakPeer->VCall<const char*, 0xB8>(playerId); }

// PluginInterface::OnDirectSocketSend (+0x1C) / OnDirectSocketReceive (+0x20) for all plugins.
void OnDirectSocketSend(RakPeer* rakPeer, const char* data, unsigned bitsUsed, PlayerID playerId) {
    for (unsigned i = 0; i < rakPeer->messageHandlerList.Size(); i++)
        RakPeer::VirtualCall<void, 0x1C>(rakPeer->messageHandlerList[i], data, bitsUsed, playerId);
}
void OnDirectSocketReceive(RakPeer* rakPeer, const char* data, unsigned bitsUsed, PlayerID playerId) {
    for (unsigned i = 0; i < rakPeer->messageHandlerList.Size(); i++)
        RakPeer::VirtualCall<void, 0x20>(rakPeer->messageHandlerList[i], data, bitsUsed, playerId);
}
} // namespace

// 0x1003ED00: handles a datagram from the receive thread (SocketLayer::RecvFrom).
void __stdcall raknet::ProcessNetworkPacket(unsigned binaryAddress, uint16_t port, const char* data, int length, RakPeer* rakPeer) {
    PlayerID playerId;
    playerId.binaryAddress = binaryAddress;
    playerId.port = port;
    bool shouldBanPeer = false;
    uint8_t c[2];

    if (rakPeer->VCall<bool, 0x70>(PlayerIDToDottedIP(rakPeer, playerId))) {   // IsBanned
        OnDirectSocketReceive(rakPeer, data, length * 8, playerId);
        c[0] = ID_CONNECTION_BANNED;
        c[1] = 0;
        OnDirectSocketSend(rakPeer, reinterpret_cast<const char*>(c), 16, playerId);
        SendToAddress(rakPeer->connectionSocket, reinterpret_cast<const char*>(c), 2, playerId.binaryAddress, playerId.port);
        return;
    }

    const uint8_t id = static_cast<uint8_t>(data[0]);
    if (id == ID_OPEN_CONNECTION_REPLY && length <= 2) {
        OnDirectSocketReceive(rakPeer, data, length * 8, playerId);
        RequestedConnectionStruct* rcsFirst = rakPeer->requestedConnectionQueue.ReadLock();
        RequestedConnectionStruct* rcs = rcsFirst;
        while (rcs) {
            if (rcs->playerId == playerId) {
                // Can also arrive when we are already connected (both sides connecting to each other).
                RemoteSystemStruct* remoteSystem = rakPeer->GetRemoteSystemFromPlayerID(playerId, true, true);
                if (remoteSystem == nullptr)
                    remoteSystem = rakPeer->AssignPlayerIDToRemoteSystemList(playerId, RemoteSystemStruct::UNVERIFIED_SENDER);
                if (remoteSystem) {
                    const int64_t time = samp::Cdecl<int64_t>(0x1002E110);   // RakNet::GetTimeNS
                    remoteSystem->connectMode = RemoteSystemStruct::REQUESTED_CONNECTION;
                    remoteSystem->weInitiatedTheConnection = true;
                    BitStream temp;
                    temp.Write(ID_CONNECTION_REQUEST);
                    if (rcs->outgoingPasswordLength > 0) temp.Write(rcs->outgoingPassword, rcs->outgoingPasswordLength);
                    rakPeer->SendImmediate(reinterpret_cast<char*>(temp.GetData()), temp.GetNumberOfBitsUsed(), SYSTEM_PRIORITY, RELIABLE,
                                           0, playerId, false, false, time);
                }
                if (rcs == rcsFirst) {
                    // It is the head of the queue, so pop it.
                    rakPeer->requestedConnectionQueue.ReadUnlock();
                    rcsFirst = rakPeer->requestedConnectionQueue.ReadLock();
                    rcs = rcsFirst;
                    continue;
                }
                rcs->playerId = Unassigned();   // not next in line, so blank out the entry
            }
            rcs = rakPeer->requestedConnectionQueue.ReadLock();
        }
        if (rcsFirst) rakPeer->requestedConnectionQueue.CancelReadLock(rcsFirst);
        return;
    }
    if ((id == ID_CONNECTION_ATTEMPT_FAILED || id == ID_NO_FREE_INCOMING_CONNECTIONS || id == ID_CONNECTION_BANNED) && length <= 2) {
        // Remove the connection attempt from the request queue.
        RequestedConnectionStruct* rcsFirst = rakPeer->requestedConnectionQueue.ReadLock();
        RequestedConnectionStruct* rcs = rcsFirst;
        bool connectionAttemptCancelled = false;
        while (rcs) {
            if (rcs->actionToTake == kActionConnect && rcs->playerId == playerId) {
                connectionAttemptCancelled = true;
                if (rcs == rcsFirst) {
                    rakPeer->requestedConnectionQueue.ReadUnlock();
                    rcsFirst = rakPeer->requestedConnectionQueue.ReadLock();
                    rcs = rcsFirst;
                    continue;
                }
                rcs->playerId = Unassigned();
            }
            rcs = rakPeer->requestedConnectionQueue.ReadLock();
        }
        if (rcsFirst) rakPeer->requestedConnectionQueue.CancelReadLock(rcsFirst);
        if (connectionAttemptCancelled) {
            // Tell the user with the same ID (SA-MP has no separate ID_CONNECTION_ATTEMPT_FAILED here).
            Packet* packet = AllocPacket(1);
            packet->data[0] = static_cast<uint8_t>(data[0]);
            packet->bitSize = 8;
            packet->playerId = playerId;
            packet->playerIndex = 65535;
            *rakPeer->packetSingleProducerConsumer.WriteLock() = packet;   // AddPacketToProducer, inlined
            rakPeer->packetSingleProducerConsumer.WriteUnlock();
        }
    } else if (id == ID_OPEN_CONNECTION_REQUEST && length == 3) {
        // SA-MP: plugins aren't notified.
        RemoteSystemStruct* rss = rakPeer->GetRemoteSystemFromPlayerID(playerId, true, true);
        if (rss == nullptr || rss->weInitiatedTheConnection == true) {
            if (rss == nullptr) rss = rakPeer->AssignPlayerIDToRemoteSystemList(playerId, RemoteSystemStruct::UNVERIFIED_SENDER);
            if (rss) c[0] = ID_OPEN_CONNECTION_REPLY;
            else c[0] = ID_NO_FREE_INCOMING_CONNECTIONS;
            c[1] = 0;   // some routers drop one-byte packets
            SendToAddress(rakPeer->connectionSocket, reinterpret_cast<const char*>(c), 2, playerId.binaryAddress, playerId.port);
            return;
        }
        if (rss->connectMode == RemoteSystemStruct::CONNECTED || rss->connectMode == RemoteSystemStruct::DISCONNECT_ASAP ||
            rss->connectMode == RemoteSystemStruct::DISCONNECT_ASAP_SILENTLY) {
            c[0] = ID_CONNECTION_ATTEMPT_FAILED;
            c[1] = 0;
            SendToAddress(rakPeer->connectionSocket, reinterpret_cast<const char*>(c), 2, playerId.binaryAddress, playerId.port);
        }
    }

    // Is the datagram from a connected system?
    RemoteSystemStruct* remoteSystem = rakPeer->GetRemoteSystemFromPlayerID(playerId, true, true);
    if (remoteSystem) {
        if (remoteSystem->connectMode == RemoteSystemStruct::SET_ENCRYPTION_ON_MULTIPLE_16_BYTE_PACKET && length >= 8 && (length % 8) == 0)
            SetEncryptionKey(remoteSystem->ReliabilityLayer(), remoteSystem->AESKey);
        if (HandleSocketReceiveFromConnectedPlayer(remoteSystem->ReliabilityLayer(), data, length, playerId, &rakPeer->messageHandlerList,
                                                   rakPeer->MTUSize, &shouldBanPeer) == false) {
            // Duplicates of internal packets could be mistaken for tampering; everything else really is tampering.
            if (!((id == ID_OPEN_CONNECTION_REQUEST && length <= 3) || (id == ID_OPEN_CONNECTION_COOKIE && length <= 3) ||
                  (id == ID_OPEN_CONNECTION_REPLY && length <= 2) || (id == ID_CONNECTION_ATTEMPT_FAILED && length <= 2) ||
                  ((id == ID_PING_OPEN_CONNECTIONS || id == ID_PING || id == ID_PONG) &&
                   static_cast<unsigned>(length) >= sizeof(uint8_t) + sizeof(unsigned)) ||
                  (id == ID_ADVERTISE_SYSTEM && length < kMaxOfflineDataLength))) {
                Packet* packet = AllocPacket(1);
                packet->data[0] = ID_MODIFIED_PACKET;
                packet->bitSize = 8;
                packet->playerId = playerId;
                packet->playerIndex = static_cast<uint16_t>(rakPeer->GetIndexFromPlayerIDThreaded(playerId, true));
                rakPeer->AddPacketToProducer(packet);
            }
        } else if (shouldBanPeer) {
            rakPeer->VCall<void, 0x64>(PlayerIDToDottedIP(rakPeer, playerId), 60000u);   // AddToBanList
        }
        return;
    }

    OnDirectSocketReceive(rakPeer, data, length * 8, playerId);
    if (length > 512) {
        // SA-MP: a datagram that is too long from an address we aren't connected to gets a 10 s ban.
        rakPeer->VCall<void, 0x64>(PlayerIDToDottedIP(rakPeer, playerId), 10000u);   // AddToBanList
        return;
    }
    if ((id == ID_PING_OPEN_CONNECTIONS || id == ID_PING) && length == sizeof(uint8_t) + sizeof(unsigned)) {
        if (id == ID_PING || rakPeer->AllowIncomingConnections()) {
            BitStream inBitStream(data, length, false);
            inBitStream.IgnoreBits(8);
            unsigned sendPingTime;
            inBitStream.Read(sendPingTime);
            BitStream outBitStream;
            outBitStream.Write(ID_PONG);
            outBitStream.Write(sendPingTime);
            BitStream* offlinePingResponse = reinterpret_cast<BitStream*>(rakPeer->offlinePingResponse);
            LockMutex(rakPeer->rakPeerMutexes);   // offlinePingResponse_Mutex
            outBitStream.Write(reinterpret_cast<const char*>(offlinePingResponse->GetData()),
                               (offlinePingResponse->GetNumberOfBitsUsed() + 7) >> 3);
            UnlockMutex(rakPeer->rakPeerMutexes);
            // SA-MP: plugins get the size in bytes.
            OnDirectSocketSend(rakPeer, reinterpret_cast<const char*>(outBitStream.GetData()),
                               (outBitStream.GetNumberOfBitsUsed() + 7) >> 3, playerId);
            SendTo(rakPeer->connectionSocket, reinterpret_cast<const char*>(outBitStream.GetData()),
                   (outBitStream.GetNumberOfBitsUsed() + 7) >> 3, PlayerIDToDottedIP(rakPeer, playerId), playerId.port);
        }
    } else if (id == ID_PONG && static_cast<unsigned>(length) >= sizeof(uint8_t) + sizeof(unsigned) &&
               static_cast<unsigned>(length) < sizeof(uint8_t) + sizeof(unsigned) + kMaxOfflineDataLength) {
        Packet* packet = AllocPacket(length);
        memcpy(packet->data, data, length);
        packet->bitSize = length * 8;
        packet->playerId = playerId;
        packet->playerIndex = static_cast<uint16_t>(rakPeer->GetIndexFromPlayerIDThreaded(playerId, true));
        rakPeer->AddPacketToProducer(packet);
    } else if (id == ID_ADVERTISE_SYSTEM && length >= 2 && length < kMaxOfflineDataLength + 2) {
        Packet* packet = AllocPacket(length);
        memcpy(packet->data, data, length);
        packet->bitSize = length * 8;
        packet->playerId = playerId;
        packet->playerIndex = static_cast<uint16_t>(rakPeer->GetIndexFromPlayerIDThreaded(playerId, true));
        rakPeer->AddPacketToProducer(packet);
    } else if (id == ID_OPEN_CONNECTION_COOKIE && length == 3) {
        OpenConnectionCookie() = *reinterpret_cast<const uint16_t*>(data + 1);
    }
}

// ---- Connecting, disconnecting, receiving ----

// 0x1003FE10
bool raknet::RakPeer::Connect(const char* host, uint16_t remotePort, const char* passwordData, int passwordDataLength) {
    if (host == nullptr || endThreads || connectionSocket == static_cast<uintptr_t>(-1)) return false;
    if (passwordDataLength > 255) passwordDataLength = 255;
    if (passwordData == nullptr) passwordDataLength = 0;
    // Doesn't start with a digit 0–2, so it is most likely a domain name.
    if (host[0] < '0' || host[0] > '2') {
        host = DomainNameToIP(host);
        if (host == nullptr) return false;
    }
    // Connecting to ourselves in the same process.
    if ((strcmp(host, "127.0.0.1") == 0 || strcmp(host, "0.0.0.0") == 0) && remotePort == myPlayerId.port) return false;
    return SendConnectionRequest(host, remotePort, passwordData, passwordDataLength);
}
// 0x1003FEE0
void raknet::RakPeer::Disconnect(unsigned blockDuration, uint8_t orderingChannel) {
    const uint16_t systemListSize = maximumNumberOfPeers;   // before zeroing
    if (blockDuration > 0) {
        for (unsigned i = 0; i < systemListSize; i++)
            NotifyAndFlagForDisconnect(remoteSystemList[i].playerId, false, orderingChannel);
        unsigned time = orig::GetTime();
        const unsigned startWaitingTime = time;
        while (time - startWaitingTime < blockDuration) {
            bool anyActive = false;
            for (unsigned j = 0; j < systemListSize; j++) {
                if (remoteSystemList[j].isActive) {
                    anyActive = true;
                    break;
                }
            }
            if (anyActive == false) break;
            RakSleep(15);
            time = orig::GetTime();
        }
    }
    for (unsigned i = 0; i < messageHandlerList.Size(); i++)
        VirtualCall<void, 0x14>(messageHandlerList[i], this);   // PluginInterface::OnDisconnect
    if (endThreads == false) endThreads = true;
    while (isMainLoopThreadActive) RakSleep(15);

    for (unsigned i = 0; i < systemListSize; i++) {
        remoteSystemList[i].isActive = false;
        ResetReliabilityLayer(remoteSystemList[i].ReliabilityLayer(), false);
    }
    remoteSystemLookup.Clear();
    maximumNumberOfPeers = 0;

    Packet** packet;
    while ((packet = packetSingleProducerConsumer.ReadLock()) != nullptr) {
        VCall<void, 0x3C>(*packet);   // DeallocatePacket
        packetSingleProducerConsumer.ReadUnlock();
    }
    packetSingleProducerConsumer.Clear();
    for (unsigned i = 0; i < packetPool.Size(); i++) VCall<void, 0x3C>(packetPool[i]);   // DeallocatePacket
    packetPool.PacketQueue::Clear();

    blockOnRPCReply = false;
    if (connectionSocket != static_cast<uintptr_t>(-1)) {
        closesocket(connectionSocket);
        connectionSocket = static_cast<uintptr_t>(-1);
    }
    ClearBufferedCommands();
    bytesReceivedPerSecond = bytesSentPerSecond = 0;
    ClearRequestedConnectionList();

    // delete[] remoteSystemList (the element count is stored before the array).
    RemoteSystemStruct* temp = remoteSystemList;
    remoteSystemList = nullptr;
    if (temp) {
        unsigned* block = reinterpret_cast<unsigned*>(temp) - 1;
        samp::Stdcall<void>(0x100C88AF, temp, sizeof(RemoteSystemStruct), *block, samp::VA(0x10037C60));   // `eh vector destructor iterator'
        samp::crt::Delete(block);
    }
}
// 0x10040150: SA-MP: takes the next packet from the thread's queue before pushing the previous one.
Packet* raknet::RakPeer::ReceiveIgnoreRPC() {
    if (!IsActive()) return nullptr;
    for (unsigned i = 0; i < messageHandlerList.Size(); i++)
        VirtualCall<void, 0x0C>(messageHandlerList[i], this);   // PluginInterface::Update
    Packet* packet;
    for (;;) {
        Packet** threadPacket = packetSingleProducerConsumer.ReadLock();
        while (threadPacket) {
            packet = *threadPacket;
            packetSingleProducerConsumer.ReadUnlock();
            threadPacket = packetSingleProducerConsumer.ReadLock();
            packetPool.PacketQueue::Push(packet);
        }
        if (packetPool.Size() == 0) return nullptr;
        packet = packetPool.PacketQueue::Pop();
        if (packet->length >= sizeof(uint8_t) + sizeof(unsigned) && packet->data[0] == ID_TIMESTAMP)
            ShiftIncomingTimestamp(packet->data + 1, packet->playerId);
        if (packet->data[0] == ID_RPC_REPLY) {
            HandleRPCReplyPacket(reinterpret_cast<const char*>(packet->data), static_cast<int>(packet->length), packet->playerId);
            VCall<void, 0x3C>(packet);   // DeallocatePacket
            continue;
        }
        bool again = false;
        for (unsigned i = 0; i < messageHandlerList.Size(); i++) {
            const int pluginResult = VirtualCall<int, 0x10>(messageHandlerList[i], this, packet);   // PluginInterface::OnReceive
            if (pluginResult == 0) {          // RR_STOP_PROCESSING_AND_DEALLOCATE
                VCall<void, 0x3C>(packet);    // DeallocatePacket
                again = true;
                break;
            }
            if (pluginResult == 2) {          // RR_STOP_PROCESSING
                again = true;
                break;
            }
        }
        if (!again) return packet;
    }
}
// 0x100402C0
void raknet::RakPeer::CloseConnection(PlayerID target, bool sendDisconnectionNotification, uint8_t orderingChannel) {
    CloseConnectionInternal(target, sendDisconnectionNotification, false, orderingChannel);
}
// 0x100402F0
void raknet::RakPeer::PingTarget(PlayerID target) { PingInternal(target, false); }
// 0x10040310
void raknet::RakPeer::SendStaticData(PlayerID target) { SendStaticDataInternal(target, false); }
// 0x10040330
void raknet::RakPeer::ParseConnectionRequestPacket(RemoteSystemStruct* remoteSystem, PlayerID playerId, const char* data, int byteSize) {
    if (!AllowIncomingConnections()) {
        // No free slots, so tell the sender.
        uint8_t c = ID_NO_FREE_INCOMING_CONNECTIONS;
        SendImmediate(reinterpret_cast<char*>(&c), 8, SYSTEM_PRIORITY, RELIABLE, 0, playerId, false, false, orig::GetTime());
        remoteSystem->connectMode = RemoteSystemStruct::DISCONNECT_ASAP_SILENTLY;
        return;
    }
    const char* password = data + sizeof(uint8_t);
    const int passwordLength = byteSize - static_cast<int>(sizeof(uint8_t));
    if (incomingPasswordLength == passwordLength && memcmp(password, incomingPassword, incomingPasswordLength) == 0) {
        remoteSystem->connectMode = RemoteSystemStruct::HANDLING_CONNECTION_REQUEST;
        if (usingSecurity == false) OnConnectionRequest(remoteSystem, nullptr, false);
        else SecuredConnectionResponse(playerId);
    } else {
        uint8_t c = ID_INVALID_PASSWORD;   // once, and it doesn't matter if it arrives
        SendImmediate(reinterpret_cast<char*>(&c), 8, SYSTEM_PRIORITY, RELIABLE, 0, playerId, false, false, orig::GetTime());
        remoteSystem->connectMode = RemoteSystemStruct::DISCONNECT_ASAP_SILENTLY;
    }
}

// ---- Destructor, receiving with RPCs, secured connection ----

// 0x10040750 — RakPeer::~RakPeer.
void raknet::RakPeer::Destruct() {
    vtbl = reinterpret_cast<void*>(samp::VA(0x100E8DF0));
    ClearBanList();
    Disconnect(0, 0);
    samp::Cdecl<void>(0x10053FE0);                          // StringCompressor::RemoveReference
    samp::Cdecl<void>(0x10054680);                          // StringTable::RemoveReference
    packetPool.PacketQueue::Destruct();
    packetSingleProducerConsumer.PacketSPSC::Destruct();
    samp::Thiscall<void>(0x1003A990, &rsacrypt);            // RSACrypt<u256>::~RSACrypt → reset()
    samp::Thiscall<void>(0x10050FA0, rpcMap);               // RPCMap::~RPCMap
    bufferedCommands.BufferedCommandQueue::Destruct();
    requestedConnectionQueue.RequestedConnectionQueue::Destruct();
    messageHandlerList.PluginList::Destruct();
    banList.BanList::Destruct();
    samp::Thiscall<void>(0x100530B0, banListMutex);         // SimpleMutex::~SimpleMutex
    samp::Thiscall<void>(0x100530B0, incomingQueueMutex);
    samp::Stdcall<void>(0x100C88AF, rakPeerMutexes, 0x18, 1, samp::VA(0x100530B0));   // `eh vector destructor iterator'
    remoteSystemLookup.Destruct();
    reinterpret_cast<BitStream*>(offlinePingResponse)->Destruct();
    reinterpret_cast<BitStream*>(localStaticData)->Destruct();
    vtbl = reinterpret_cast<void*>(samp::VA(0x100E8CC8));  // ~RakPeerInterface
}
// 0x10040890: SA-MP's Receive: RPCs (including those after ID_TIMESTAMP) are handled here and never reach the game.
Packet* raknet::RakPeer::ReceiveImpl() {
    Packet* packet = ReceiveIgnoreRPC();
    while (packet && (packet->data[0] == ID_RPC || (packet->length > 5 && packet->data[0] == ID_TIMESTAMP && packet->data[5] == ID_RPC))) {
        if (packet->playerId != Unassigned())
            HandleRPCPacket(reinterpret_cast<const char*>(packet->data), static_cast<int>(packet->length), packet->playerId);
        VCall<void, 0x3C>(packet);   // DeallocatePacket
        packet = ReceiveIgnoreRPC();
    }
    return packet;
}
// 0x10040910: reply to ID_SECURED_CONNECTION_RESPONSE: a random number encrypted with the server's public key.
void raknet::RakPeer::SecuredConnectionConfirmation(RemoteSystemStruct* remoteSystem, const char* data) {
    big::RSACrypt256 privKeyPncrypt;
    privKeyPncrypt.ResetInline();   // RSACrypt::RSACrypt
    if (remoteSystem->connectMode != RemoteSystemStruct::REQUESTED_CONNECTION) return;

    uint32_t e;
    uint32_t n[8];
    memcpy(&e, data + 1 + 20, sizeof(e));
    memcpy(n, data + 1 + 20 + sizeof(e), sizeof(n));
    // The key doesn't match the one set in advance, so tell the user.
    if (usingSecurity == true && keysLocallyGenerated == false) {
        if (memcmp(&e, &publicKeyE, sizeof(e)) != 0 || memcmp(n, publicKeyN, sizeof(n)) != 0) {
            Packet* packet = AllocPacket(1);
            packet->data[0] = ID_RSA_PUBLIC_KEY_MISMATCH;
            packet->bitSize = 8;
            packet->playerId = remoteSystem->playerId;
            packet->playerIndex = static_cast<uint16_t>(GetIndexFromPlayerIDThreaded(packet->playerId, true));
            *packetSingleProducerConsumer.WriteLock() = packet;   // AddPacketToProducer, inlined
            packetSingleProducerConsumer.WriteUnlock();
            remoteSystem->connectMode = RemoteSystemStruct::DISCONNECT_ASAP_SILENTLY;
            return;
        }
    }

    uint8_t randomNumber[20];
    for (int i = 0; i < static_cast<int>(sizeof(randomNumber)); i += static_cast<int>(sizeof(unsigned))) {
        const unsigned number = RandomMT();
        memcpy(randomNumber + i, &number, sizeof(number));
    }
    uint32_t message[8];
    memset(message, 0, sizeof(message));
    memcpy(message, randomNumber, sizeof(randomNumber));
    // privKeyPncrypt.setPublicKey(e, n), inlined.
    privKeyPncrypt.ResetInline();
    memset(privKeyPncrypt.e, 0, sizeof(privKeyPncrypt.e));
    privKeyPncrypt.e[0] = e;
    memcpy(privKeyPncrypt.n, n, sizeof(n));
    samp::Cdecl<void>(0x1003F6B0, privKeyPncrypt.n, privKeyPncrypt.np);   // computeNRinverse<u256>
    samp::Cdecl<void>(0x1003C660, privKeyPncrypt.n, privKeyPncrypt.xp);   // rModn<u256>
    uint32_t encryptedMessage[8];
    samp::Thiscall<void>(0x100404B0, &privKeyPncrypt, message, encryptedMessage);   // RSACrypt<u256>::encrypt

    // AES key: the remote system's key XOR our random number.
    for (int j = 0; j < 16; j++) remoteSystem->AESKey[j] = static_cast<uint8_t>(data[1 + j] ^ randomNumber[j]);
    remoteSystem->setAESKey = true;

    char reply[1 + 20 + sizeof(encryptedMessage)];
    reply[0] = ID_SECURED_CONNECTION_CONFIRMATION;
    memcpy(reply + 1, data + 1, 20);   // SYN-cookie
    memcpy(reply + 1 + 20, encryptedMessage, sizeof(encryptedMessage));
    SendImmediate(reply, sizeof(reply) * 8, SYSTEM_PRIORITY, UNRELIABLE, 0, remoteSystem->playerId, false, false, orig::GetTime());
}

// ---- Update loop ----

// 0x10040D10: one pass of the network thread: receives datagrams, runs queued commands and connection requests,
// updates every remote system and parses its packets.
bool raknet::RakPeer::RunUpdateCycle() {
    int errorCode;
    int gotData;
    do {
        gotData = RecvFrom(connectionSocket, this, &errorCode);
        if (gotData == -1) {   // SOCKET_ERROR
            if (errorCode == WSAECONNRESET) {
                gotData = 0;
            } else if (errorCode != 0 && endThreads == false) {
                // Fatal socket error.
                endThreads = true;
                VCall<void, 0x24>(0u, static_cast<uint8_t>(0));   // Disconnect
                return false;
            }
        }
        if (endThreads) return false;
    } while (gotData > 0);

    int64_t timeNS = 0;
    unsigned timeMS = 0;

    // Send and CloseConnection calls queued by the user's thread.
    BufferedCommandStruct* bcs;
    while ((bcs = bufferedCommands.ReadLock()) != nullptr) {
        if (bcs->command == 0) {   // BCS_SEND
            if (timeNS == 0) timeNS = GetTimeNS();
            const bool callerDataAllocationUsed =
                SendImmediate(bcs->data, bcs->numberOfBitsToSend, static_cast<PacketPriority>(bcs->priority),
                              static_cast<PacketReliability>(bcs->reliability), bcs->orderingChannel, bcs->playerId, bcs->broadcast, true, timeNS);
            if (callerDataAllocationUsed == false) samp::crt::Delete(bcs->data);
            // The state changes after SendImmediate, because nothing is sent any more while disconnecting.
            if (bcs->connectionMode != RemoteSystemStruct::NO_ACTION && bcs->playerId != Unassigned()) {
                RemoteSystemStruct* remoteSystem = GetRemoteSystemFromPlayerID(bcs->playerId, true, true);
                if (remoteSystem) remoteSystem->connectMode = bcs->connectionMode;
            }
        } else {   // BCS_CLOSE_CONNECTION
            CloseConnectionInternal(bcs->playerId, false, true, static_cast<uint8_t>(bcs->orderingChannel));
        }
        bufferedCommands.ReadUnlock();
    }

    // Connection attempts.
    RequestedConnectionStruct* rcsFirst = requestedConnectionQueue.ReadLock();
    RequestedConnectionStruct* rcs = rcsFirst;
    while (rcs) {
        if (timeNS == 0) {
            timeNS = GetTimeNS();
            timeMS = static_cast<unsigned>(timeNS / 1000);
        }
        if (rcs->nextRequestTime < timeMS) {
            const bool condition1 = rcs->requestsMade == 6;
            const bool condition2 = (rcs->playerId == Unassigned()) == 1;
            // Too many attempts or a hole in the queue: remove it if possible, otherwise blank it out.
            if (condition1 || condition2) {
                if (rcs->data) {
                    samp::crt::Delete(rcs->data);
                    rcs->data = nullptr;
                }
                if (condition1 && !condition2 && rcs->actionToTake == kActionConnect) {
                    Packet* packet = AllocPacket(1);
                    packet->data[0] = ID_CONNECTION_ATTEMPT_FAILED;
                    packet->bitSize = 8;
                    packet->playerId = rcs->playerId;
                    packet->playerIndex = 65535;
                    *packetSingleProducerConsumer.WriteLock() = packet;   // AddPacketToProducer, inlined
                    packetSingleProducerConsumer.WriteUnlock();
                }
                if (rcs == rcsFirst) {
                    requestedConnectionQueue.ReadUnlock();
                    rcsFirst = requestedConnectionQueue.ReadLock();
                    rcs = rcsFirst;
                } else {
                    rcs->playerId = Unassigned();   // a hole in the middle
                    rcs = requestedConnectionQueue.ReadLock();
                }
                continue;
            }
            rcs->requestsMade++;
            rcs->nextRequestTime = timeMS + 1000;
            // SA-MP: ID_OPEN_CONNECTION_REQUEST carries the server's cookie XOR 0x6969; plugins aren't notified.
            uint8_t c[3];
            c[0] = ID_OPEN_CONNECTION_REQUEST;
            const uint16_t cookie = static_cast<uint16_t>(OpenConnectionCookie() ^ CookieXorKey());
            memcpy(c + 1, &cookie, sizeof(cookie));
            SendToAddress(connectionSocket, reinterpret_cast<const char*>(c), 3, rcs->playerId.binaryAddress, rcs->playerId.port);
        }
        rcs = requestedConnectionQueue.ReadLock();
    }
    if (rcsFirst) requestedConnectionQueue.CancelReadLock(rcsFirst);

    // Remote systems (network thread).
    for (unsigned remoteSystemIndex = 0; remoteSystemIndex < maximumNumberOfPeers; ++remoteSystemIndex) {
        RemoteSystemStruct* remoteSystem = remoteSystemList + remoteSystemIndex;
        if (!remoteSystem->isActive) continue;
        const PlayerID playerId = remoteSystem->playerId;
        void* rl = remoteSystem->ReliabilityLayer();
        if (timeNS == 0) {
            timeNS = GetTimeNS();
            timeMS = static_cast<unsigned>(timeNS / 1000);
        }

        if (timeMS > remoteSystem->lastReliableSend && timeMS - remoteSystem->lastReliableSend > 5000 &&
            remoteSystem->connectMode == RemoteSystemStruct::CONNECTED) {
            // Nothing is waiting for an ack, so send one reliable byte to notice a lost connection.
            const uint8_t* rnss = static_cast<const uint8_t*>(ReliabilityLayerStatistics(rl, false));
            if (*reinterpret_cast<const unsigned*>(rnss + kMessagesOnResendQueueOffset) == 0) {
                uint8_t keepAlive = ID_DETECT_LOST_CONNECTIONS;
                SendImmediate(reinterpret_cast<char*>(&keepAlive), 8, LOW_PRIORITY, RELIABLE, 0, remoteSystem->playerId, false, false, timeNS);
                remoteSystem->lastReliableSend = timeMS + GetTimeoutTime(rl);
            }
        }

        ReliabilityLayerUpdate(rl, connectionSocket, playerId, MTUSize, timeNS, &messageHandlerList);

        // Reasons to drop the connection.
        if (IsDeadConnection(rl) ||
            ((remoteSystem->connectMode == RemoteSystemStruct::DISCONNECT_ASAP ||
              remoteSystem->connectMode == RemoteSystemStruct::DISCONNECT_ASAP_SILENTLY) && IsDataWaiting(rl) == false) ||
            (remoteSystem->connectMode == RemoteSystemStruct::DISCONNECT_ON_NO_ACK && AreAcksWaiting(rl) == false) ||
            ((remoteSystem->connectMode == RemoteSystemStruct::REQUESTED_CONNECTION ||
              remoteSystem->connectMode == RemoteSystemStruct::HANDLING_CONNECTION_REQUEST ||
              remoteSystem->connectMode == RemoteSystemStruct::UNVERIFIED_SENDER ||
              remoteSystem->connectMode == RemoteSystemStruct::SET_ENCRYPTION_ON_MULTIPLE_16_BYTE_PACKET) &&
             timeMS > remoteSystem->connectionTime && timeMS - remoteSystem->connectionTime > 10000)) {
            if (remoteSystem->connectMode == RemoteSystemStruct::CONNECTED ||
                remoteSystem->connectMode == RemoteSystemStruct::REQUESTED_CONNECTION ||
                remoteSystem->connectMode == RemoteSystemStruct::DISCONNECT_ASAP ||
                remoteSystem->connectMode == RemoteSystemStruct::DISCONNECT_ON_NO_ACK) {
                Packet* packet = AllocPacket(1);
                if (remoteSystem->connectMode == RemoteSystemStruct::REQUESTED_CONNECTION)
                    packet->data[0] = ID_CONNECTION_ATTEMPT_FAILED;
                else if (remoteSystem->connectMode == RemoteSystemStruct::CONNECTED)
                    packet->data[0] = ID_CONNECTION_LOST;
                else
                    packet->data[0] = ID_DISCONNECTION_NOTIFICATION;
                packet->bitSize = 8;
                packet->playerId = playerId;
                packet->playerIndex = static_cast<uint16_t>(remoteSystemIndex);
                *packetSingleProducerConsumer.WriteLock() = packet;   // AddPacketToProducer, inlined
                packetSingleProducerConsumer.WriteUnlock();
            }
            CloseConnectionInternal(playerId, false, true, 0);
            continue;
        }

        // The reliability layer noticed a tampered packet.
        if (IsCheater(rl)) {
            Packet* packet = AllocPacket(1);
            packet->bitSize = 8;
            packet->data[0] = ID_MODIFIED_PACKET;
            packet->playerId = playerId;
            packet->playerIndex = static_cast<uint16_t>(remoteSystemIndex);
            *packetSingleProducerConsumer.WriteLock() = packet;   // AddPacketToProducer, inlined
            packetSingleProducerConsumer.WriteUnlock();
            continue;
        }

        // Scheduled ping.
        if (remoteSystem->connectMode == RemoteSystemStruct::CONNECTED && timeMS > remoteSystem->nextPingTime &&
            (occasionalPing || remoteSystem->lowestPing == static_cast<uint16_t>(-1))) {
            remoteSystem->nextPingTime = timeMS + 5000;
            PingInternal(playerId, true);
        }

        uint8_t* data;
        int bitSize = ReliabilityLayerReceive(rl, &data);
        while (bitSize > 0) {
            int byteSize;
            // Unpacks incoming data if a Huffman tree is set.
            if (inputTree) {
                BitStream dataBitStream(kMaximumMtuSize);
                dataBitStream.Reset();
                dataBitStream.WriteAlignedBytes(data, BitsToBytes(bitSize));
                rawBytesReceived += BitsToBytes(dataBitStream.GetNumberOfBitsUsed());
                const unsigned numberOfBitsUsed = static_cast<unsigned>(dataBitStream.GetNumberOfBitsUsed());
                if (numberOfBitsUsed > 0) {
                    uint8_t* dataCopy = static_cast<uint8_t*>(samp::crt::New(BitsToBytes(dataBitStream.GetNumberOfBitsUsed())));
                    memcpy(dataCopy, dataBitStream.GetData(), BitsToBytes(dataBitStream.GetNumberOfBitsUsed()));
                    dataBitStream.Reset();
                    DecodeArray(inputTree, dataCopy, numberOfBitsUsed, &dataBitStream);
                    compressedBytesReceived += BitsToBytes(dataBitStream.GetNumberOfBitsUsed());
                    samp::crt::Delete(dataCopy);
                    byteSize = BitsToBytes(dataBitStream.GetNumberOfBitsUsed());
                    if (byteSize > BitsToBytes(bitSize)) {   // this is what we unpacked it for
                        if (data) samp::crt::Delete(data);
                        data = static_cast<uint8_t*>(samp::crt::New(byteSize));
                    }
                    memcpy(data, dataBitStream.GetData(), byteSize);
                } else {
                    byteSize = 0;
                }
            } else {
                byteSize = BitsToBytes(bitSize);
            }

            const uint8_t id = data[0];
            if (remoteSystem->connectMode == RemoteSystemStruct::UNVERIFIED_SENDER) {
                // From a sender we haven't verified, only a connection request and (SA-MP) ID_AUTH_KEY are accepted.
                if (id == ID_CONNECTION_REQUEST) {
                    ParseConnectionRequestPacket(remoteSystem, playerId, reinterpret_cast<const char*>(data), byteSize);
                } else if (id != ID_AUTH_KEY || !CheckAuthKeyPacket(reinterpret_cast<const char*>(data), byteSize, playerId)) {
                    CloseConnectionInternal(playerId, false, true, 0);
                    const unsigned timeout = GetTimeoutTime(rl);
                    VCall<void, 0x64>(VCall<const char*, 0xB8>(playerId), timeout);   // AddToBanList(PlayerIDToDottedIP)
                }
                if (data) samp::crt::Delete(data);
            } else if (id == ID_CONNECTION_REQUEST) {
                // When both sides connect to each other, a request from a connected system is accepted too.
                if (remoteSystem->connectMode != RemoteSystemStruct::CONNECTED)
                    ParseConnectionRequestPacket(remoteSystem, playerId, reinterpret_cast<const char*>(data), byteSize);
                if (data) samp::crt::Delete(data);
            } else if (id == ID_AUTH_KEY) {
                // SA-MP: the auth key is passed on to the game.
                Packet* packet = AllocPacketWithData(byteSize, data);
                packet->bitSize = byteSize * 8;
                packet->playerId = playerId;
                packet->playerIndex = static_cast<uint16_t>(GetIndexFromPlayerIDThreaded(playerId, true));
                AddPacketToProducer(packet);
            } else if (id == ID_NEW_INCOMING_CONNECTION && byteSize == sizeof(uint8_t) + sizeof(unsigned) + sizeof(uint16_t)) {
                if (remoteSystem->connectMode == RemoteSystemStruct::HANDLING_CONNECTION_REQUEST ||
                    remoteSystem->connectMode == RemoteSystemStruct::SET_ENCRYPTION_ON_MULTIPLE_16_BYTE_PACKET ||
                    playerId == myPlayerId) {   // connecting to ourselves
                    remoteSystem->connectMode = RemoteSystemStruct::CONNECTED;
                    PingInternal(playerId, true);
                    SendStaticDataInternal(playerId, true);
                    BitStream inBitStream(reinterpret_cast<const char*>(data), byteSize, false);
                    PlayerID bsPlayerId;
                    inBitStream.IgnoreBits(8);
                    inBitStream.Read(bsPlayerId.binaryAddress);
                    inBitStream.Read(bsPlayerId.port);
                    remoteSystem->myExternalPlayerId = bsPlayerId;
                    Packet* packet = AllocPacketWithData(byteSize, data);
                    packet->bitSize = bitSize;
                    packet->playerId = playerId;
                    packet->playerIndex = static_cast<uint16_t>(remoteSystemIndex);
                    AddPacketToProducer(packet);
                } else if (data) {
                    samp::crt::Delete(data);
                }
            } else if (id == ID_CONNECTED_PONG && byteSize == sizeof(uint8_t) + sizeof(unsigned) * 2) {
                unsigned sendPingTime, sendPongTime;
                BitStream inBitStream(reinterpret_cast<const char*>(data), byteSize, false);
                inBitStream.IgnoreBits(8);
                inBitStream.Read(sendPingTime);
                inBitStream.Read(sendPongTime);
                timeNS = GetTimeNS();   // exact time
                timeMS = static_cast<unsigned>(timeNS / 1000);
                unsigned ping;
                if (timeMS > sendPingTime) ping = timeMS - sendPingTime;
                else ping = 0;
                PingAndClockDifferential& slot = remoteSystem->pingAndClockDifferential[remoteSystem->pingAndClockDifferentialWriteIndex];
                const unsigned lastPing = slot.pingTime;
                // Skip big outliers.
                if (lastPing <= 0 || (ping < lastPing * 3 && ping < 1200)) {
                    slot.pingTime = static_cast<uint16_t>(ping);
                    slot.clockDifferential = sendPongTime - (timeMS + sendPingTime) / 2;
                    if (remoteSystem->lowestPing == static_cast<uint16_t>(-1) || remoteSystem->lowestPing > static_cast<int>(ping))
                        remoteSystem->lowestPing = static_cast<uint16_t>(ping);
                    SetPing(rl, static_cast<uint16_t>(ping));
                    if (++remoteSystem->pingAndClockDifferentialWriteIndex == RemoteSystemStruct::kPingTimesArraySize)
                        remoteSystem->pingAndClockDifferentialWriteIndex = 0;
                }
                if (data) samp::crt::Delete(data);
            } else if (id == ID_INTERNAL_PING && byteSize == sizeof(uint8_t) + sizeof(unsigned)) {
                BitStream inBitStream(reinterpret_cast<const char*>(data), byteSize, false);
                inBitStream.IgnoreBits(8);
                unsigned sendPingTime;
                inBitStream.Read(sendPingTime);
                BitStream outBitStream;
                outBitStream.Write(ID_CONNECTED_PONG);
                outBitStream.Write(sendPingTime);
                timeMS = orig::GetTime();
                timeNS = GetTimeNS();
                outBitStream.Write(timeMS);
                SendImmediate(reinterpret_cast<char*>(outBitStream.GetData()), outBitStream.GetNumberOfBitsUsed(), SYSTEM_PRIORITY, UNRELIABLE, 0,
                              playerId, false, false, timeMS);
                if (data) samp::crt::Delete(data);
            } else if (id == ID_DISCONNECTION_NOTIFICATION) {
                // Don't close right away: the notification still has to be acknowledged.
                remoteSystem->connectMode = RemoteSystemStruct::DISCONNECT_ON_NO_ACK;
                if (data) samp::crt::Delete(data);
            } else if (id == ID_RPC_MAPPING) {
                samp::crt::Delete(data);   // SA-MP: RPC mapping isn't used
            } else if (id == ID_REQUEST_STATIC_DATA) {
                SendStaticDataInternal(playerId, true);
                if (data) samp::crt::Delete(data);
            } else if (id == ID_RECEIVED_STATIC_DATA) {
                BitStream* staticData = reinterpret_cast<BitStream*>(remoteSystem->staticData);
                staticData->Reset();
                staticData->Write(reinterpret_cast<const char*>(data) + 1, byteSize - 1);
                // Tell the game about the static data we received.
                Packet* packet = AllocPacketWithData(byteSize, data);
                packet->bitSize = bitSize;
                packet->playerId = playerId;
                packet->playerIndex = static_cast<uint16_t>(remoteSystemIndex);
                AddPacketToProducer(packet);
            } else if (id == ID_SECURED_CONNECTION_RESPONSE && byteSize == 1 + 4 + 32 + 20) {
                SecuredConnectionConfirmation(remoteSystem, reinterpret_cast<const char*>(data));
                if (data) samp::crt::Delete(data);
            } else if (id == ID_SECURED_CONNECTION_CONFIRMATION && byteSize == 1 + 20 + 32) {
                alignas(4) uint8_t sha1[kSha1Size];
                samp::Thiscall<void>(0x10053060, sha1);   // CSHA1::CSHA1
                bool confirmedHash = false;
                // SYN cookie = SHA1(address + port + current random number); if it doesn't match, try the previous number.
                PlayerID hashedId = playerId;
                samp::Thiscall<void>(0x10050FB0, sha1);   // CSHA1::Reset
                samp::Thiscall<void>(0x10052C00, sha1, &hashedId.binaryAddress, sizeof(hashedId.binaryAddress));   // CSHA1::Update
                samp::Thiscall<void>(0x10052C00, sha1, &hashedId.port, sizeof(hashedId.port));
                samp::Thiscall<void>(0x10052C00, sha1, newRandomNumber, 20);
                samp::Thiscall<void>(0x10052DB0, sha1);   // CSHA1::Final
                if (memcmp(samp::Thiscall<const uint8_t*>(0x10053050, sha1), data + 1, 20) == 0) {   // CSHA1::GetHash
                    confirmedHash = true;
                } else {
                    samp::Thiscall<void>(0x10050FB0, sha1);
                    samp::Thiscall<void>(0x10052C00, sha1, &hashedId.binaryAddress, sizeof(hashedId.binaryAddress));
                    samp::Thiscall<void>(0x10052C00, sha1, &hashedId.port, sizeof(hashedId.port));
                    samp::Thiscall<void>(0x10052C00, sha1, oldRandomNumber, 20);
                    samp::Thiscall<void>(0x10052DB0, sha1);
                    if (memcmp(samp::Thiscall<const uint8_t*>(0x10053050, sha1), data + 1, 20) == 0) confirmedHash = true;
                }
                if (confirmedHash) {
                    // AES key = RSA_Decrypt(random number) XOR SYN cookie.
                    uint32_t encryptedMessage[8], message[8];
                    uint8_t AESKey[16];
                    memcpy(encryptedMessage, data + 1 + 20, sizeof(encryptedMessage));
                    samp::Thiscall<void>(0x10040520, &rsacrypt, encryptedMessage, message);   // RSACrypt<u256>::decrypt
                    for (int i = 0; i < 16; i++) AESKey[i] = static_cast<uint8_t>(data[1 + i] ^ reinterpret_cast<uint8_t*>(message)[i]);
                    OnConnectionRequest(remoteSystem, AESKey, true);
                }
                samp::crt::Delete(data);
                samp::Thiscall<void>(0x10053070, sha1);   // CSHA1::~CSHA1
            } else if (id == ID_DETECT_LOST_CONNECTIONS && byteSize == sizeof(uint8_t)) {
                samp::crt::Delete(data);   // do nothing
            } else if (id == ID_CONNECTION_REQUEST_ACCEPTED &&
                       byteSize == sizeof(uint8_t) + sizeof(unsigned) + sizeof(uint16_t) + sizeof(uint16_t) + sizeof(unsigned)) {
                // Accept only if we are the ones who asked to connect.
                bool allowConnection;
                if (remoteSystem->connectMode == RemoteSystemStruct::HANDLING_CONNECTION_REQUEST ||
                    remoteSystem->connectMode == RemoteSystemStruct::REQUESTED_CONNECTION || allowConnectionResponseIPMigration)
                    allowConnection = true;
                else
                    allowConnection = false;
                const bool alreadyConnected = remoteSystem->connectMode == RemoteSystemStruct::HANDLING_CONNECTION_REQUEST;
                if (allowConnection) {
                    PlayerID externalID;
                    uint16_t playerIndex;
                    BitStream inBitStream(reinterpret_cast<const char*>(data), byteSize, false);
                    inBitStream.IgnoreBits(8);   // ID_CONNECTION_REQUEST_ACCEPTED
                    inBitStream.Read(externalID.binaryAddress);
                    inBitStream.Read(externalID.port);
                    inBitStream.Read(playerIndex);   // SA-MP: the last 4 bytes aren't read
                    // The remote system told us our external address.
                    remoteSystem->myExternalPlayerId = externalID;
                    remoteSystem->connectMode = RemoteSystemStruct::CONNECTED;
                    if (alreadyConnected == false) {
                        if (remoteSystem->setAESKey) SetEncryptionKey(rl, remoteSystem->AESKey);
                        else SetEncryptionKey(rl, nullptr);
                    }
                    // Tell the game that the connection is ready.
                    Packet* packet = AllocPacketWithData(byteSize, data);
                    packet->bitSize = byteSize * 8;
                    packet->playerId = playerId;
                    packet->playerIndex = static_cast<uint16_t>(GetIndexFromPlayerIDThreaded(playerId, true));
                    AddPacketToProducer(packet);

                    BitStream outBitStream(static_cast<int>(sizeof(uint8_t) + sizeof(unsigned) + sizeof(uint16_t)));
                    outBitStream.Write(ID_NEW_INCOMING_CONNECTION);
                    outBitStream.Write(playerId.binaryAddress);
                    outBitStream.Write(playerId.port);
                    SendImmediate(reinterpret_cast<char*>(outBitStream.GetData()), outBitStream.GetNumberOfBitsUsed(), SYSTEM_PRIORITY, RELIABLE, 0,
                                  playerId, false, false, orig::GetTime());
                    if (alreadyConnected == false) {
                        PingInternal(playerId, true);
                        SendStaticDataInternal(playerId, true);
                    }
                } else {
                    // Confirmation of a connection we didn't ask for.
                    NotifyAndFlagForDisconnect(playerId, true, 0);
                    if (data) samp::crt::Delete(data);
                }
            } else if (id >= ID_RPC) {
                Packet* packet = AllocPacketWithData(byteSize, data);
                packet->bitSize = bitSize;
                packet->playerId = playerId;
                packet->playerIndex = static_cast<uint16_t>(remoteSystemIndex);
                AddPacketToProducer(packet);
            } else {
                samp::crt::Delete(data);
            }
            bitSize = ReliabilityLayerReceive(rl, &data);
        }
    }
    return true;
}
// 0x10041FC0: RakPeer's thread: runs the update loop until endThreads.
unsigned __stdcall raknet::UpdateNetworkLoop(void* arguments) {
    RakPeer* rakPeer = static_cast<RakPeer*>(arguments);
    rakPeer->isMainLoopThreadActive = true;
    while (rakPeer->endThreads == false) {
        rakPeer->RunUpdateCycle();
        if (rakPeer->threadSleepTimer >= 0) RakSleep(rakPeer->threadSleepTimer);
    }
    rakPeer->isMainLoopThreadActive = false;
    return 0;
}
// 0x10042040
RakPeer* raknet::RakPeer::ScalarDelete(unsigned flags) {
    Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}
// 0x10042060
bool raknet::RakPeer::Initialize(uint16_t maxConnections, uint16_t localPort, int _threadSleepTimer, const char* forceHostAddress) {
    if (IsActive()) return false;
    if (maxConnections <= 0) return false;
    if (connectionSocket == static_cast<uintptr_t>(-1)) {
        connectionSocket = CreateBoundSocket(localPort, true, forceHostAddress);
        if (connectionSocket == static_cast<uintptr_t>(-1)) return false;
        const uint16_t localPort2 = GetLocalPort(connectionSocket);
        if (localPort2 != 0) localPort = localPort2;
    }
    if (maximumNumberOfPeers == 0) {
        // No more incoming connections than slots.
        if (maximumIncomingConnections > maxConnections) maximumIncomingConnections = maxConnections;
        maximumNumberOfPeers = maxConnections;
        // new RemoteSystemStruct[maximumNumberOfPeers] (the element count is stored before the array).
        const unsigned count = maximumNumberOfPeers;
        unsigned* block = static_cast<unsigned*>(samp::crt::New(count * sizeof(RemoteSystemStruct) + 4));
        RemoteSystemStruct* list = nullptr;
        if (block) {
            block[0] = count;
            list = reinterpret_cast<RemoteSystemStruct*>(block + 1);
            samp::Stdcall<void>(0x100C890F, list, sizeof(RemoteSystemStruct), count, samp::VA(0x10037C00),
                                samp::VA(0x10037C60));   // `eh vector constructor iterator'
        }
        remoteSystemList = list;
        for (unsigned i = 0; i < maximumNumberOfPeers; i++) {
            remoteSystemList[i].isActive = false;
            RLApplyNetworkSimulator(remoteSystemList[i].ReliabilityLayer(), _maxSendBPS, _minExtraPing, _extraPingVariance);
        }
        remoteSystemLookup.Clear();
    }
    if (endThreads) {
        memset(frequencyTable, 0, sizeof(frequencyTable));
        compressedBytesReceived = compressedBytesSent = rawBytesReceived = rawBytesSent = 0;
        updateCycleIsRunning = false;
        endThreads = false;
        threadSleepTimer = _threadSleepTimer;
        ClearBufferedCommands();

        char ipList[10][16];
        GetMyIP(ipList);
        myPlayerId.port = localPort;
        if (forceHostAddress == nullptr || forceHostAddress[0] == 0) myPlayerId.binaryAddress = InetAddr(ipList[0]);
        else myPlayerId.binaryAddress = InetAddr(forceHostAddress);

        if (isMainLoopThreadActive == false) {
            unsigned ProcessPacketsThreadID = 0;
            processPacketsThreadHandle = reinterpret_cast<void*>(samp::Cdecl<uintptr_t>(0x100C9628, nullptr, 0x200000u,   // _beginthreadex
                                                                 samp::VA(0x10041FC0), this, 0u, &ProcessPacketsThreadID));   // UpdateNetworkLoop
            if (processPacketsThreadHandle == nullptr) {
                VCall<void, 0x24>(0u, static_cast<uint8_t>(0));   // Disconnect
                return false;
            }
            samp::Stdcall<BOOL>(samp::Var<uintptr_t>(0x100E5260), processPacketsThreadHandle);   // CloseHandle (samp.dll's import)
            processPacketsThreadHandle = nullptr;
            // Wait for the thread to start.
            while (isMainLoopThreadActive == false) RakSleep(10);
        }
    }
    for (unsigned i = 0; i < messageHandlerList.Size(); i++)
        VirtualCall<void, 0x08>(messageHandlerList[i], this);   // PluginInterface::OnInitialize
    return true;
}
// 0x10042300
void raknet::RakPeer::InitializeSecurity(const char* pubKeyE, const char* pubKeyN, const char* privKeyP, const char* privKeyQ) {
    if (endThreads == false) return;
    samp::Cdecl<void>(0x10043370, orig::GetTime());   // seedMT
    GenerateSYNCookieRandomNumber();
    usingSecurity = true;
    if (privKeyP == nullptr && privKeyQ == nullptr && pubKeyE == nullptr && pubKeyN == nullptr) {
        keysLocallyGenerated = true;
        samp::Thiscall<void>(0x10042000, &rsacrypt);   // RSACrypt<u256>::generateKeys
        return;
    }
    if (pubKeyE && pubKeyN) {
        // Keep the public key.
        memcpy(&publicKeyE, pubKeyE, sizeof(publicKeyE));
        memcpy(publicKeyN, pubKeyN, sizeof(publicKeyN));
    }
    if (privKeyP && privKeyQ) {
        uint32_t p[4], q[4];
        memcpy(p, privKeyP, sizeof(p));
        memcpy(q, privKeyQ, sizeof(q));
        samp::Thiscall<void>(0x10040580, &rsacrypt, p, q);   // RSACrypt<u256>::setPrivateKey
    }
    keysLocallyGenerated = false;
}

void InjectRakPeerHooks() {
    RH_FN("ProcessNetworkPacket", 0x1003ED00, &raknet::ProcessNetworkPacket);
    RH_METHOD("RakPeer::Connect", 0x1003FE10, &raknet::RakPeer::Connect);
    RH_METHOD("RakPeer::Disconnect", 0x1003FEE0, &raknet::RakPeer::Disconnect);
    RH_METHOD("RakPeer::ReceiveIgnoreRPC", 0x10040150, &raknet::RakPeer::ReceiveIgnoreRPC);
    RH_METHOD("RakPeer::CloseConnection", 0x100402C0, &raknet::RakPeer::CloseConnection);
    RH_METHOD("RakPeer::Ping(target)", 0x100402F0, &raknet::RakPeer::PingTarget);
    RH_METHOD("RakPeer::SendStaticData", 0x10040310, &raknet::RakPeer::SendStaticData);
    RH_METHOD("RakPeer::ParseConnectionRequestPacket", 0x10040330, &raknet::RakPeer::ParseConnectionRequestPacket);
    RH_METHOD("RakPeer::~RakPeer", 0x10040750, &raknet::RakPeer::Destruct);
    RH_METHOD("RakPeer::Receive", 0x10040890, &raknet::RakPeer::ReceiveImpl);
    RH_METHOD("RakPeer::SecuredConnectionConfirmation", 0x10040910, &raknet::RakPeer::SecuredConnectionConfirmation);
    RH_METHOD("RakPeer::RunUpdateCycle", 0x10040D10, &raknet::RakPeer::RunUpdateCycle);
    RH_FN("UpdateNetworkLoop", 0x10041FC0, &raknet::UpdateNetworkLoop);
    RH_METHOD("RakPeer::`scalar deleting destructor'", 0x10042040, &raknet::RakPeer::ScalarDelete);
    RH_METHOD("RakPeer::Initialize", 0x10042060, &raknet::RakPeer::Initialize);
    RH_METHOD("RakPeer::InitializeSecurity", 0x10042300, &raknet::RakPeer::InitializeSecurity);
}
