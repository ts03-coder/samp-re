// RakNet 2.x RakPeer (0x10038690–0x10039020): RakPeer's internal methods and the DataStructures
// instances it uses (ban list, plugins, queues of connections/commands/packets).
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "BitStream.h"
#include "RakPeer.h"

using raknet::PlayerID;
using raknet::RakPeer;

namespace {
constexpr unsigned kSynCookieOldRandomNumberDuration = 5000;   // SYN_COOKIE_OLD_RANDOM_NUMBER_DURATION
const PlayerID& Unassigned() { return samp::Var<const PlayerID>(0x100FE7CC); }
unsigned RandomMT() { return samp::Cdecl<unsigned>(0x100434C0); }   // Rand.cpp randomMT
}

// 0x10038690: checks packet 0x0C (ID_AUTH_KEY) in SA-MP's update loop: only that there is data and a sender.
bool raknet::RakPeer::CheckAuthKeyPacket(const char* data, int length, PlayerID playerId) {
    if (data == nullptr || length == 0) return false;
    if (playerId == Unassigned()) return false;
    return true;
}
// 0x100386C0
void raknet::RakPeer::HandleRPCReplyPacket(const char* data, int length, PlayerID playerId) {
    if (!blockOnRPCReply) return;
    if ((playerId == replyFromTargetPlayer && replyFromTargetBroadcast == false) ||
        (playerId != replyFromTargetPlayer && replyFromTargetBroadcast == true)) {
        replyFromTargetBS->Write(data + 1, length - 1);
        blockOnRPCReply = false;
    }
}
// 0x10038730
void raknet::RakPeer::GenerateSYNCookieRandomNumber() {
    memcpy(oldRandomNumber, newRandomNumber, sizeof(newRandomNumber));
    for (unsigned i = 0; i < sizeof(newRandomNumber); i += sizeof(unsigned)) {
        unsigned number = RandomMT();
        memcpy(newRandomNumber + i, &number, sizeof(number));
    }
    randomNumberExpirationTime = orig::GetTime() + kSynCookieOldRandomNumberDuration;
}
// 0x10038790
bool raknet::RakPeer::AllowIncomingConnections() {
    const uint16_t maximum = VCall<uint16_t, 0x14>();   // GetMaximumIncomingConnections
    return GetNumberOfRemoteInitiatedConnections() < maximum;
}
// 0x100387B0
bool raknet::RakPeer::ValidSendTarget(PlayerID playerId, bool broadcast) {
    for (unsigned remoteSystemIndex = 0; remoteSystemIndex < maximumNumberOfPeers; remoteSystemIndex++) {
        const RemoteSystemStruct& rs = remoteSystemList[remoteSystemIndex];
        if (rs.isActive && rs.connectMode == RemoteSystemStruct::CONNECTED &&
            ((broadcast == false && rs.playerId == playerId) || (broadcast == true && rs.playerId != playerId)))
            return true;
    }
    return false;
}

void InjectRakPeerInternalsHooks() {
    RH_METHOD("RakPeer::CheckAuthKeyPacket", 0x10038690, &raknet::RakPeer::CheckAuthKeyPacket);
    RH_METHOD("RakPeer::HandleRPCReplyPacket", 0x100386C0, &raknet::RakPeer::HandleRPCReplyPacket);
    RH_METHOD("RakPeer::GenerateSYNCookieRandomNumber", 0x10038730, &raknet::RakPeer::GenerateSYNCookieRandomNumber);
    RH_METHOD("RakPeer::AllowIncomingConnections", 0x10038790, &raknet::RakPeer::AllowIncomingConnections);
    RH_METHOD("RakPeer::ValidSendTarget", 0x100387B0, &raknet::RakPeer::ValidSendTarget);
    // List<char*> banList
    RH_METHOD("List<char*>::List", 0x10038840, &raknet::BanList::Construct);
    RH_METHOD("List<char*>::~List", 0x10038850, &raknet::BanList::Destruct);
    RH_METHOD("List<char*>::Insert", 0x10038880, &raknet::BanList::Insert);
    RH_METHOD("List<char*>::Clear", 0x10038900, &raknet::BanList::Clear);
    // List<PluginInterface*> messageHandlerList
    RH_METHOD("List<PluginInterface*>::List", 0x10038940, &raknet::PluginList::Construct);
    RH_METHOD("List<PluginInterface*>::~List", 0x10038950, &raknet::PluginList::Destruct);
    RH_METHOD("List<PluginInterface*>::Insert", 0x10038980, &raknet::PluginList::Insert);
    RH_METHOD("List<PluginInterface*>::GetIndexOf", 0x10038A00, &raknet::PluginList::GetIndexOf);
    // SingleProducerConsumer<RequestedConnectionStruct> requestedConnectionQueue
    RH_METHOD("SingleProducerConsumer<RequestedConnectionStruct>::SingleProducerConsumer", 0x10038A40, &raknet::RequestedConnectionQueue::Construct);
    RH_METHOD("SingleProducerConsumer<RequestedConnectionStruct>::~SingleProducerConsumer", 0x10038AC0, &raknet::RequestedConnectionQueue::Destruct);
    RH_METHOD("SingleProducerConsumer<RequestedConnectionStruct>::WriteLock", 0x10038B10, &raknet::RequestedConnectionQueue::WriteLock);
    RH_METHOD("SingleProducerConsumer<RequestedConnectionStruct>::WriteUnlock", 0x10038B70, &raknet::RequestedConnectionQueue::WriteUnlock);
    RH_METHOD("SingleProducerConsumer<RequestedConnectionStruct>::ReadLock", 0x10038B90, &raknet::RequestedConnectionQueue::ReadLock);
    RH_METHOD("SingleProducerConsumer<RequestedConnectionStruct>::CancelReadLock", 0x10038BB0, &raknet::RequestedConnectionQueue::CancelReadLock);
    RH_METHOD("SingleProducerConsumer<RequestedConnectionStruct>::ReadUnlock", 0x10038BC0, &raknet::RequestedConnectionQueue::ReadUnlock);
    RH_METHOD("SingleProducerConsumer<RequestedConnectionStruct>::Clear", 0x10038BE0, &raknet::RequestedConnectionQueue::Clear);
    // SingleProducerConsumer<BufferedCommandStruct> bufferedCommands
    RH_METHOD("SingleProducerConsumer<BufferedCommandStruct>::SingleProducerConsumer", 0x10038C50, &raknet::BufferedCommandQueue::Construct);
    RH_METHOD("SingleProducerConsumer<BufferedCommandStruct>::~SingleProducerConsumer", 0x10038CC0, &raknet::BufferedCommandQueue::Destruct);
    RH_METHOD("SingleProducerConsumer<BufferedCommandStruct>::WriteLock", 0x10038D00, &raknet::BufferedCommandQueue::WriteLock);
    RH_METHOD("SingleProducerConsumer<BufferedCommandStruct>::WriteUnlock", 0x10038D40, &raknet::BufferedCommandQueue::WriteUnlock);
    RH_METHOD("SingleProducerConsumer<BufferedCommandStruct>::ReadLock", 0x10038D60, &raknet::BufferedCommandQueue::ReadLock);
    RH_METHOD("SingleProducerConsumer<BufferedCommandStruct>::ReadUnlock", 0x10038D80, &raknet::BufferedCommandQueue::ReadUnlock);
    RH_METHOD("SingleProducerConsumer<BufferedCommandStruct>::Clear", 0x10038DA0, &raknet::BufferedCommandQueue::Clear);
    // SingleProducerConsumer<Packet*> packetSingleProducerConsumer
    RH_METHOD("SingleProducerConsumer<Packet*>::SingleProducerConsumer", 0x10038E10, &raknet::PacketSPSC::Construct);
    RH_METHOD("SingleProducerConsumer<Packet*>::~SingleProducerConsumer", 0x10038E80, &raknet::PacketSPSC::Destruct);
    RH_METHOD("SingleProducerConsumer<Packet*>::WriteLock", 0x10038EC0, &raknet::PacketSPSC::WriteLock);
    RH_METHOD("SingleProducerConsumer<Packet*>::WriteUnlock", 0x10038F00, &raknet::PacketSPSC::WriteUnlock);
    RH_METHOD("SingleProducerConsumer<Packet*>::ReadLock", 0x10038F20, &raknet::PacketSPSC::ReadLock);
    RH_METHOD("SingleProducerConsumer<Packet*>::ReadUnlock", 0x10038F40, &raknet::PacketSPSC::ReadUnlock);
    RH_METHOD("SingleProducerConsumer<Packet*>::Clear", 0x10038F60, &raknet::PacketSPSC::Clear);
    // List<PlayerIDAndIndex> inside the OrderedList remoteSystemLookup
    RH_METHOD("List<PlayerIDAndIndex>::List", 0x10039310, &raknet::RemoteSystemLookupList::Construct);
    RH_METHOD("List<PlayerIDAndIndex>::~List", 0x10039320, &raknet::RemoteSystemLookupList::Destruct);
    RH_METHOD("List<PlayerIDAndIndex>::Clear", 0x10039360, &raknet::RemoteSystemLookupList::Clear);
    // Queue<Packet*> packetPool
    RH_METHOD("Queue<Packet*>::Queue", 0x10038FD0, &raknet::PacketQueue::Construct);
    RH_METHOD("Queue<Packet*>::~Queue", 0x10039000, &raknet::PacketQueue::Destruct);
    RH_METHOD("Queue<Packet*>::Push", 0x10039020, &raknet::PacketQueue::Push);
}
