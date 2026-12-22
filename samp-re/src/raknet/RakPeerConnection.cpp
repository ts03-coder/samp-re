// RakNet 2.x RakPeer (0x1003D710–0x1003ED00): constructor, RPC(data), pings and static data of remote
// systems, statistics, connection request, disconnecting, taking a remoteSystemList slot, the secured
// connection response, sending static data, ping, closing a connection.
// Dead code (only called from the dead 0x100428E0): 0x1003E570 (RPC without a router), 0x1003E6F0.
#include <cstring>
#include <malloc.h>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "BitStream.h"
#include "RakPeer.h"

using raknet::BitStream;
using raknet::BufferedCommandStruct;
using raknet::BanList;
using raknet::BufferedCommandQueue;
using raknet::PacketQueue;
using raknet::PacketSPSC;
using raknet::PluginList;
using raknet::RequestedConnectionQueue;
using raknet::NetworkID;
using raknet::PacketPriority;
using raknet::PacketReliability;
using raknet::PlayerID;
using raknet::PlayerIDAndIndex;
using raknet::RakPeer;
using raknet::RemoteSystemStruct;
using raknet::RequestedConnectionStruct;

namespace {
constexpr uint8_t ID_CONNECTED_PING = 6;
constexpr uint8_t ID_SECURED_CONNECTION_RESPONSE = 15;
constexpr uint8_t ID_RPC = 20;
constexpr uint8_t ID_DISCONNECTION_NOTIFICATION = 32;
constexpr uint8_t ID_CONNECTION_REQUEST_ACCEPTED = 34;
constexpr uint8_t ID_TIMESTAMP = 40;
constexpr uint8_t ID_RECEIVED_STATIC_DATA = 41;
constexpr unsigned kSha1Size = 0xB4;                // sizeof(CSHA1)
constexpr int kDefaultMTUSize = 0x240;              // DEFAULT_MTU_SIZE (SA-MP)
constexpr int kStatisticsDwords = 0x4A;             // sizeof(RakNetStatisticsStruct) / 4

const PlayerID& Unassigned() { return samp::Var<const PlayerID>(0x100FE7CC); }   // UNASSIGNED_PLAYER_ID

void ConstructMutex(void* m) { samp::Thiscall<void>(0x100530A0, m); }   // SimpleMutex::SimpleMutex

// ReliabilityLayer (0x702 bytes inside RemoteSystemStruct).
void RLSetSplitMessageProgressInterval(void* rl, int interval) { samp::Thiscall<void>(0x10043720, rl, interval); }
void RLSetUnreliableTimeout(void* rl, unsigned timeoutMS) { samp::Thiscall<void>(0x10043730, rl, timeoutMS); }
void SetEncryptionKey(void* rl, const uint8_t* key) { samp::Thiscall<void>(0x10043560, rl, key); }
void SetTimeoutTimeRL(void* rl, unsigned timeMS) { samp::Thiscall<void>(0x100435A0, rl, timeMS); }   // ReliabilityLayer::SetTimeoutTime
void ResetReliabilityLayer(void* rl, bool resetVariables) { samp::Thiscall<void>(0x10049BB0, rl, resetVariables); }
void* ReliabilityLayerStatistics(void* rl) { return samp::Thiscall<void*>(0x10047290, rl, true); }   // ReliabilityLayer::GetStatistics
void AddStatistics(void* dst, const void* src) { samp::Thiscall<void>(0x10037920, dst, src); }      // RakNetStatisticsStruct::operator+=
void* StaticStatistics() { return reinterpret_cast<void*>(samp::VA(0x10118BD0)); }  // static sendStats in RakPeer::GetStatistics

int BitsToBytes(int bits) { return (bits + 7) >> 3; }   // BITS_TO_BYTES

void ClearRPCMap(void* rpcMap) { samp::Thiscall<void>(0x10050F10, rpcMap); }        // RPCMap::Clear
} // namespace

// 0x1003D710 — RakPeer::RakPeer.
RakPeer* raknet::RakPeer::Construct() {
    vtbl = reinterpret_cast<void*>(samp::VA(0x100E8DF0));
    reinterpret_cast<BitStream*>(localStaticData)->Construct();
    reinterpret_cast<BitStream*>(offlinePingResponse)->Construct();
    remoteSystemLookup.Construct();
    samp::Stdcall<void>(0x100C890F, rakPeerMutexes, 0x18, 1, samp::VA(0x100530A0), samp::VA(0x100530B0));   // `eh vector constructor iterator'
    ConstructMutex(incomingQueueMutex);
    ConstructMutex(banListMutex);
    banList.BanList::Construct();
    messageHandlerList.PluginList::Construct();
    requestedConnectionQueue.RequestedConnectionQueue::Construct();
    bufferedCommands.BufferedCommandQueue::Construct();
    samp::Thiscall<void*>(0x10050EF0, rpcMap);              // RPCMap::RPCMap
    samp::Thiscall<void>(0x1003A990, &rsacrypt);            // RSACrypt<u256>::RSACrypt → reset()
    packetSingleProducerConsumer.PacketSPSC::Construct();
    packetPool.PacketQueue::Construct();
    samp::Cdecl<void>(0x10053F50);                          // StringCompressor::AddReference
    samp::Cdecl<void>(0x10054620);                          // StringTable::AddReference

    usingSecurity = false;
    memset(frequencyTable, 0, sizeof(frequencyTable));
    rawBytesSent = rawBytesReceived = compressedBytesSent = compressedBytesReceived = 0;
    outputTree = inputTree = nullptr;
    MTUSize = kDefaultMTUSize;
    trackFrequencyTable = false;
    endThreads = true;
    maximumIncomingConnections = 0;
    maximumNumberOfPeers = 0;
    remoteSystemList = nullptr;
    bytesSentPerSecond = bytesReceivedPerSecond = 0;
    isMainLoopThreadActive = false;
    occasionalPing = false;
    connectionSocket = static_cast<uintptr_t>(-1);   // INVALID_SOCKET
    myPlayerId = Unassigned();
    _maxSendBPS = 0.0;
    allowConnectionResponseIPMigration = false;
    blockOnRPCReply = false;
    incomingPasswordLength = 0;
    router = nullptr;
    splitMessageProgressInterval = 0;
    unreliableTimeout = 0;
    _minExtraPing = _extraPingVariance = 0;
    return this;
}
// 0x1003D900
bool raknet::RakPeer::IsActiveImpl() { return endThreads == false; }

// 0x1003D910: RPC(data). If the recipient isn't found but a router is set, goes through RouterInterface::Send.
bool raknet::RakPeer::RPCData(int* uniqueID, const char* data, unsigned bitLength, PacketPriority priority,
                              PacketReliability reliability, char orderingChannel, PlayerID playerId, bool broadcast,
                              bool shiftTimestamp, NetworkID, BitStream*) {
    if (uniqueID == nullptr) return false;
    unsigned* sendList;
    unsigned sendListSize = 0;
    bool routeSend = false;
    if (broadcast == false) {
        sendList = static_cast<unsigned*>(_alloca(sizeof(unsigned)));
        const unsigned remoteSystemIndex = static_cast<unsigned>(GetIndexFromPlayerIDThreaded(playerId, false));
        if (remoteSystemIndex != static_cast<unsigned>(-1) &&
            remoteSystemList[remoteSystemIndex].connectMode != RemoteSystemStruct::DISCONNECT_ASAP &&
            remoteSystemList[remoteSystemIndex].connectMode != RemoteSystemStruct::DISCONNECT_ASAP_SILENTLY &&
            remoteSystemList[remoteSystemIndex].connectMode != RemoteSystemStruct::DISCONNECT_ON_NO_ACK) {
            sendList[0] = remoteSystemIndex;
        } else if (router) {
            routeSend = true;
        } else {
            return false;
        }
        sendListSize = 1;
    } else {
        sendList = static_cast<unsigned*>(_alloca(sizeof(unsigned) * maximumNumberOfPeers));
        for (unsigned remoteSystemIndex = 0; remoteSystemIndex < maximumNumberOfPeers; remoteSystemIndex++)
            if (remoteSystemList[remoteSystemIndex].isActive && remoteSystemList[remoteSystemIndex].playerId != playerId)
                sendList[sendListSize++] = remoteSystemIndex;
        if (sendListSize == 0) return false;
    }

    BitStream outgoingBitStream;
    for (unsigned sendListIndex = 0; sendListIndex < sendListSize; sendListIndex++) {
        outgoingBitStream.ResetWritePointer();
        if (shiftTimestamp) {
            outgoingBitStream.Write(ID_TIMESTAMP);
            outgoingBitStream.Write(orig::GetTime());
        }
        outgoingBitStream.Write(ID_RPC);
        outgoingBitStream.Write(reinterpret_cast<const char*>(uniqueID), 1);
        outgoingBitStream.WriteCompressed(reinterpret_cast<const uint8_t*>(&bitLength), 32, true);
        if (bitLength > 0) {
            outgoingBitStream.WriteBits(data, static_cast<int>(bitLength), false);
        } else {
            unsigned zero = 0;
            outgoingBitStream.WriteCompressed(reinterpret_cast<const uint8_t*>(&zero), 32, true);
        }
        if (routeSend)
            VirtualCall<bool, 0x00>(router, reinterpret_cast<const char*>(outgoingBitStream.GetData()),   // RouterInterface::Send
                                    static_cast<unsigned>(outgoingBitStream.GetNumberOfBitsUsed()), priority, reliability,
                                    orderingChannel, playerId);
        else
            VCall<bool, 0x30>(&outgoingBitStream, priority, reliability, orderingChannel,   // Send(BitStream)
                              remoteSystemList[sendList[sendListIndex]].playerId, false);
    }
    return true;
}
// 0x1003DBF0
int raknet::RakPeer::GetIndexFromPlayerID(PlayerID playerId) { return GetIndexFromPlayerIDThreaded(playerId, false); }

// ---- Pings ----

// 0x1003DC10
int raknet::RakPeer::GetAveragePing(PlayerID playerId) {
    RemoteSystemStruct* remoteSystem = GetRemoteSystemFromPlayerID(playerId, false, false);
    if (remoteSystem == nullptr) return -1;
    int sum = 0, quantity;
    for (quantity = 0; quantity < RemoteSystemStruct::kPingTimesArraySize; quantity++) {
        if (remoteSystem->pingAndClockDifferential[quantity].pingTime == 65535) break;
        sum += remoteSystem->pingAndClockDifferential[quantity].pingTime;
    }
    if (quantity > 0) return sum / quantity;
    return -1;
}
// 0x1003DC70
int raknet::RakPeer::GetLastPing(PlayerID playerId) {
    RemoteSystemStruct* remoteSystem = GetRemoteSystemFromPlayerID(playerId, false, false);
    if (remoteSystem == nullptr) return -1;
    if (remoteSystem->pingAndClockDifferentialWriteIndex == 0)
        return remoteSystem->pingAndClockDifferential[RemoteSystemStruct::kPingTimesArraySize - 1].pingTime;
    return remoteSystem->pingAndClockDifferential[remoteSystem->pingAndClockDifferentialWriteIndex - 1].pingTime;
}
// 0x1003DCC0
int raknet::RakPeer::GetLowestPing(PlayerID playerId) {
    RemoteSystemStruct* remoteSystem = GetRemoteSystemFromPlayerID(playerId, false, false);
    if (remoteSystem == nullptr) return -1;
    return remoteSystem->lowestPing;
}

// ---- Static data, timeout, RPCMap, statistics ----

// 0x1003DD00
BitStream* raknet::RakPeer::GetRemoteStaticData(PlayerID playerId) {
    if (playerId == myPlayerId) return reinterpret_cast<BitStream*>(localStaticData);
    RemoteSystemStruct* remoteSystem = GetRemoteSystemFromPlayerID(playerId, false, false);
    if (remoteSystem) return reinterpret_cast<BitStream*>(remoteSystem->staticData);
    return nullptr;
}
// 0x1003DD50: our own data is only written if data && length > 0, other systems' data without a check (same as in the original).
void raknet::RakPeer::SetRemoteStaticData(PlayerID playerId, const char* data, int length) {
    if (playerId == myPlayerId) {
        BitStream* bs = reinterpret_cast<BitStream*>(localStaticData);
        bs->Reset();
        if (data && length > 0) bs->Write(data, length);
    } else {
        RemoteSystemStruct* remoteSystem = GetRemoteSystemFromPlayerID(playerId, false, true);
        if (remoteSystem == nullptr) return;
        BitStream* bs = reinterpret_cast<BitStream*>(remoteSystem->staticData);
        bs->Reset();
        bs->Write(data, length);
    }
}
// 0x1003DDE0
void raknet::RakPeer::SetTimeoutTime(unsigned timeMS, PlayerID target) {
    RemoteSystemStruct* remoteSystem = GetRemoteSystemFromPlayerID(target, false, true);
    if (remoteSystem) SetTimeoutTimeRL(remoteSystem->ReliabilityLayer(), timeMS);
}
// 0x1003DE20
void* raknet::RakPeer::GetRPCMap(PlayerID playerId) {
    if (playerId == Unassigned()) return rpcMap;
    RemoteSystemStruct* rss = GetRemoteSystemFromPlayerID(playerId, false, true);
    if (rss) return rss->rpcMap;
    return nullptr;
}
// 0x1003DE80: UNASSIGNED_PLAYER_ID: the sum of all active systems' statistics, in a static buffer.
void* raknet::RakPeer::GetStatistics(PlayerID playerId) {
    if (playerId == Unassigned()) {
        bool firstWrite = true;
        void* sendStats = StaticStatistics();
        for (uint16_t i = 0; i < maximumNumberOfPeers; i++) {
            if (remoteSystemList[i].isActive) {
                void* systemStats = ReliabilityLayerStatistics(remoteSystemList[i].ReliabilityLayer());
                if (firstWrite) {
                    memcpy(sendStats, systemStats, kStatisticsDwords * 4);
                    firstWrite = false;
                } else {
                    AddStatistics(sendStats, systemStats);
                }
            }
        }
        return sendStats;
    }
    RemoteSystemStruct* rss = GetRemoteSystemFromPlayerID(playerId, false, false);
    if (rss && endThreads == false) return ReliabilityLayerStatistics(rss->ReliabilityLayer());
    return nullptr;
}

// ---- Connecting and disconnecting ----

// 0x1003DF60: SA-MP: no password length check and no dataLength field.
bool raknet::RakPeer::SendConnectionRequest(const char* host, uint16_t remotePort, const char* passwordData, int passwordDataLength) {
    PlayerID playerId;
    VCall<void, 0xBC>(host, remotePort, &playerId);   // IPToPlayerID
    if (GetRemoteSystemFromPlayerID(playerId, false, true)) return false;
    RequestedConnectionStruct* rcs = requestedConnectionQueue.WriteLock();
    rcs->playerId = playerId;
    rcs->nextRequestTime = orig::GetTime();
    rcs->requestsMade = 0;
    rcs->data = nullptr;
    rcs->actionToTake = 1;   // CONNECT
    memcpy(rcs->outgoingPassword, passwordData, passwordDataLength);
    rcs->outgoingPasswordLength = static_cast<uint8_t>(passwordDataLength);
    requestedConnectionQueue.WriteUnlock();
    return true;
}
// 0x1003E030: SA-MP: doesn't check AllowIncomingConnections; 32 zero bits follow the index.
void raknet::RakPeer::OnConnectionRequest(RemoteSystemStruct* remoteSystem, const uint8_t* AESKey, bool setAESKey) {
    BitStream bitStream(15);
    bitStream.Write(ID_CONNECTION_REQUEST_ACCEPTED);
    bitStream.Write(remoteSystem->playerId.binaryAddress);
    bitStream.Write(remoteSystem->playerId.port);
    const uint16_t index = static_cast<uint16_t>(GetIndexFromPlayerIDThreaded(remoteSystem->playerId, true));
    bitStream.Write(index);
    const unsigned zero = 0;
    bitStream.Write(zero);
    SendImmediate(reinterpret_cast<char*>(bitStream.GetData()), bitStream.GetNumberOfBitsUsed(), SYSTEM_PRIORITY, RELIABLE, 0,
                  remoteSystem->playerId, false, false, orig::GetTime());
    remoteSystem->setAESKey = setAESKey;
    if (setAESKey) {
        memcpy(remoteSystem->AESKey, AESKey, 16);
        remoteSystem->connectMode = RemoteSystemStruct::SET_ENCRYPTION_ON_MULTIPLE_16_BYTE_PACKET;
    }
}
// 0x1003E1B0: SA-MP: HIGH_PRIORITY/UNRELIABLE; looks for the remote system first (without one, nothing is sent).
void raknet::RakPeer::NotifyAndFlagForDisconnect(PlayerID playerId, bool performImmediate, uint8_t orderingChannel) {
    if (playerId == Unassigned()) return;
    BitStream temp(1);
    temp.Write(ID_DISCONNECTION_NOTIFICATION);
    if (performImmediate) {
        RemoteSystemStruct* rss = GetRemoteSystemFromPlayerID(playerId, false, true);
        if (rss) {
            SendImmediate(reinterpret_cast<char*>(temp.GetData()), temp.GetNumberOfBitsUsed(), HIGH_PRIORITY, UNRELIABLE,
                          static_cast<char>(orderingChannel), playerId, false, false, orig::GetTime());
            rss->connectMode = RemoteSystemStruct::DISCONNECT_ASAP;
        }
    } else {
        SendBuffered(reinterpret_cast<const char*>(temp.GetData()), temp.GetNumberOfBitsUsed(), HIGH_PRIORITY, UNRELIABLE,
                     static_cast<char>(orderingChannel), playerId, false, RemoteSystemStruct::DISCONNECT_ASAP);
    }
}
// 0x1003E310: SA-MP also zeroes the three bytes at +0xC66.
RemoteSystemStruct* raknet::RakPeer::AssignPlayerIDToRemoteSystemList(PlayerID playerId, int connectionMode) {
    const unsigned time = orig::GetTime();
    for (unsigned i = 0; i < maximumNumberOfPeers; i++) {
        if (remoteSystemList[i].isActive == false) {
            RemoteSystemStruct* remoteSystem = remoteSystemList + i;
            ClearRPCMap(remoteSystem->rpcMap);
            remoteSystem->playerId = playerId;
            remoteSystem->isActive = true;
            RLSetSplitMessageProgressInterval(remoteSystem->ReliabilityLayer(), splitMessageProgressInterval);
            RLSetUnreliableTimeout(remoteSystem->ReliabilityLayer(), unreliableTimeout);
            SetEncryptionKey(remoteSystem->ReliabilityLayer(), nullptr);
            for (int j = 0; j < RemoteSystemStruct::kPingTimesArraySize; j++) {
                remoteSystem->pingAndClockDifferential[j].pingTime = 65535;
                remoteSystem->pingAndClockDifferential[j].clockDifferential = 0;
            }
            remoteSystem->connectMode = connectionMode;
            remoteSystem->pingAndClockDifferentialWriteIndex = 0;
            remoteSystem->lowestPing = 65535;
            remoteSystem->nextPingTime = 0;
            remoteSystem->weInitiatedTheConnection = false;
            reinterpret_cast<BitStream*>(remoteSystem->staticData)->Reset();
            remoteSystem->connectionTime = time;
            remoteSystem->myExternalPlayerId = Unassigned();
            remoteSystem->setAESKey = false;
            remoteSystem->lastReliableSend = time;
            remoteSystem->_unkC66[0] = 0;
            remoteSystem->_unkC66[1] = 0;
            remoteSystem->_unkC66[2] = 0;
            ResetReliabilityLayer(remoteSystem->ReliabilityLayer(), true);

            PlayerIDAndIndex playerIDAndIndex;
            playerIDAndIndex.playerId = playerId;
            playerIDAndIndex.index = i;
            remoteSystemLookup.Insert(playerId, playerIDAndIndex);
            return remoteSystem;
        }
    }
    return nullptr;
}

// ---- Time ----

// 0x1003E470
void raknet::RakPeer::ShiftIncomingTimestamp(uint8_t* data, PlayerID playerId) {
    BitStream timeBS(reinterpret_cast<const char*>(data), 4, false);
    unsigned encodedTimestamp;
    timeBS.Read(encodedTimestamp);
    encodedTimestamp = encodedTimestamp - GetBestClockDifferential(playerId);
    timeBS.SetWriteOffset(0);
    timeBS.Write(encodedTimestamp);
}
// 0x1003E540: SA-MP (vtable slot 0x108): remote time -> local time.
unsigned raknet::RakPeer::RemoteToLocalTime(PlayerID playerId, unsigned time) { return time - GetBestClockDifferential(playerId); }

// ---- Connection replies, ping, closing a connection ----

// 0x1003E7A0: ID_SECURED_CONNECTION_RESPONSE: SYN cookie (SHA1 of address, port and a random number) + RSA public key.
void raknet::RakPeer::SecuredConnectionResponse(PlayerID playerId) {
    alignas(4) uint8_t sha1[kSha1Size];
    samp::Thiscall<void>(0x10053060, sha1);                         // CSHA1::CSHA1
    uint8_t connectionRequestResponse[1 + 20 + sizeof(uint32_t) + 32];
    connectionRequestResponse[0] = ID_SECURED_CONNECTION_RESPONSE;
    if (randomNumberExpirationTime < orig::GetTime()) GenerateSYNCookieRandomNumber();
    samp::Thiscall<void>(0x10050FB0, sha1);                         // CSHA1::Reset
    samp::Thiscall<void>(0x10052C00, sha1, &playerId.binaryAddress, sizeof(playerId.binaryAddress));   // CSHA1::Update
    samp::Thiscall<void>(0x10052C00, sha1, &playerId.port, sizeof(playerId.port));
    samp::Thiscall<void>(0x10052C00, sha1, newRandomNumber, 20);
    samp::Thiscall<void>(0x10052DB0, sha1);                         // CSHA1::Final
    memcpy(connectionRequestResponse + 1, samp::Thiscall<const uint8_t*>(0x10053050, sha1), 20);   // CSHA1::GetHash
    // rsacrypt.getPublicKey(e, n), inlined: e is the lowest word of the u256 e.
    memcpy(connectionRequestResponse + 1 + 20, rsacrypt.e, sizeof(uint32_t));
    memcpy(connectionRequestResponse + 1 + 20 + sizeof(uint32_t), rsacrypt.n, sizeof(rsacrypt.n));
    SendImmediate(reinterpret_cast<char*>(connectionRequestResponse), sizeof(connectionRequestResponse) * 8, SYSTEM_PRIORITY,
                  UNRELIABLE, 0, playerId, false, false, orig::GetTime());
    samp::Thiscall<void>(0x10053070, sha1);                         // CSHA1::~CSHA1
}
// 0x1003E8F0
void raknet::RakPeer::SendStaticDataInternal(PlayerID target, bool performImmediate) {
    BitStream* staticData = reinterpret_cast<BitStream*>(localStaticData);
    BitStream reply(BitsToBytes(staticData->GetNumberOfBitsUsed()) + 1);
    reply.Write(ID_RECEIVED_STATIC_DATA);
    reply.Write(reinterpret_cast<const char*>(staticData->GetData()), BitsToBytes(staticData->GetNumberOfBitsUsed()));
    if (performImmediate) {
        if (target == Unassigned())
            SendImmediate(reinterpret_cast<char*>(reply.GetData()), reply.GetNumberOfBitsUsed(), SYSTEM_PRIORITY, RELIABLE, 0,
                          target, true, false, orig::GetTime());
        else
            SendImmediate(reinterpret_cast<char*>(reply.GetData()), reply.GetNumberOfBitsUsed(), SYSTEM_PRIORITY, RELIABLE, 0,
                          target, false, false, orig::GetTime());
    } else {
        if (target == Unassigned())
            VCall<bool, 0x30>(&reply, SYSTEM_PRIORITY, RELIABLE, static_cast<char>(0), target, true);    // Send(BitStream)
        else
            VCall<bool, 0x30>(&reply, SYSTEM_PRIORITY, RELIABLE, static_cast<char>(0), target, false);
    }
}
// 0x1003EA60: SA-MP: the time for SendImmediate is taken from GetTimeNS before GetTime is written to the packet.
void raknet::RakPeer::PingInternal(PlayerID target, bool performImmediate) {
    if (IsActive() == false) return;
    BitStream bitStream(5);
    bitStream.Write(ID_CONNECTED_PING);
    const int64_t currentTime = samp::Cdecl<int64_t>(0x1002E110);   // RakNet::GetTimeNS
    bitStream.Write(orig::GetTime());
    if (performImmediate)
        SendImmediate(reinterpret_cast<char*>(bitStream.GetData()), bitStream.GetNumberOfBitsUsed(), SYSTEM_PRIORITY, UNRELIABLE, 0,
                      target, false, false, currentTime);
    else
        VCall<bool, 0x30>(&bitStream, SYSTEM_PRIORITY, UNRELIABLE, static_cast<char>(0), target, false);   // Send(BitStream)
}
// 0x1003EB80
void raknet::RakPeer::CloseConnectionInternal(PlayerID target, bool sendDisconnectionNotification, bool performImmediate,
                                              uint8_t orderingChannel) {
    if (target == Unassigned()) return;
    if (remoteSystemList == nullptr || endThreads == true) return;
    if (sendDisconnectionNotification) {
        NotifyAndFlagForDisconnect(target, performImmediate, orderingChannel);
    } else if (performImmediate) {
        for (unsigned i = 0; i < maximumNumberOfPeers; i++) {
            if (remoteSystemList[i].isActive && remoteSystemList[i].playerId == target) {
                remoteSystemList[i].isActive = false;
                for (unsigned j = 0; j < messageHandlerList.Size(); j++)
                    VirtualCall<void, 0x18>(messageHandlerList[j], this, target);   // PluginInterface::OnCloseConnection
                ResetReliabilityLayer(remoteSystemList[i].ReliabilityLayer(), false);
                remoteSystemLookup.Remove(target);
                return;
            }
        }
    } else {
        BufferedCommandStruct* bcs = bufferedCommands.WriteLock();
        bcs->command = 1;   // BCS_CLOSE_CONNECTION
        bcs->playerId = target;
        bcs->data = nullptr;
        bcs->orderingChannel = static_cast<char>(orderingChannel);
        bufferedCommands.WriteUnlock();
    }
}

void InjectRakPeerConnectionHooks() {
    RH_METHOD("RakPeer::RakPeer", 0x1003D710, &raknet::RakPeer::Construct);
    RH_METHOD("RakPeer::IsActive", 0x1003D900, &raknet::RakPeer::IsActiveImpl);
    RH_METHOD("RakPeer::RPC(data)", 0x1003D910, &raknet::RakPeer::RPCData);
    RH_METHOD("RakPeer::GetIndexFromPlayerID", 0x1003DBF0, &raknet::RakPeer::GetIndexFromPlayerID);
    RH_METHOD("RakPeer::GetAveragePing", 0x1003DC10, &raknet::RakPeer::GetAveragePing);
    RH_METHOD("RakPeer::GetLastPing", 0x1003DC70, &raknet::RakPeer::GetLastPing);
    RH_METHOD("RakPeer::GetLowestPing", 0x1003DCC0, &raknet::RakPeer::GetLowestPing);
    RH_METHOD("RakPeer::GetRemoteStaticData", 0x1003DD00, &raknet::RakPeer::GetRemoteStaticData);
    RH_METHOD("RakPeer::SetRemoteStaticData", 0x1003DD50, &raknet::RakPeer::SetRemoteStaticData);
    RH_METHOD("RakPeer::SetTimeoutTime", 0x1003DDE0, &raknet::RakPeer::SetTimeoutTime);
    RH_METHOD("RakPeer::GetRPCMap", 0x1003DE20, &raknet::RakPeer::GetRPCMap);
    RH_METHOD("RakPeer::GetStatistics", 0x1003DE80, &raknet::RakPeer::GetStatistics);
    RH_METHOD("RakPeer::SendConnectionRequest", 0x1003DF60, &raknet::RakPeer::SendConnectionRequest);
    RH_METHOD("RakPeer::OnConnectionRequest", 0x1003E030, &raknet::RakPeer::OnConnectionRequest);
    RH_METHOD("RakPeer::NotifyAndFlagForDisconnect", 0x1003E1B0, &raknet::RakPeer::NotifyAndFlagForDisconnect);
    RH_METHOD("RakPeer::AssignPlayerIDToRemoteSystemList", 0x1003E310, &raknet::RakPeer::AssignPlayerIDToRemoteSystemList);
    RH_METHOD("RakPeer::ShiftIncomingTimestamp", 0x1003E470, &raknet::RakPeer::ShiftIncomingTimestamp);
    RH_METHOD("RakPeer::RemoteToLocalTime", 0x1003E540, &raknet::RakPeer::RemoteToLocalTime);
    RH_METHOD("RakPeer::SecuredConnectionResponse", 0x1003E7A0, &raknet::RakPeer::SecuredConnectionResponse);
    RH_METHOD("RakPeer::SendStaticDataInternal", 0x1003E8F0, &raknet::RakPeer::SendStaticDataInternal);
    RH_METHOD("RakPeer::PingInternal", 0x1003EA60, &raknet::RakPeer::PingInternal);
    RH_METHOD("RakPeer::CloseConnectionInternal", 0x1003EB80, &raknet::RakPeer::CloseConnectionInternal);
}
