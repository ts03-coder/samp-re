// RakNet ReliabilityLayer: the simple methods (timeouts, ping, network simulator, sending a BitStream, ordering,
// init/reset) and the DataStructures templates instantiated for ReliabilityLayer's fields.
// Dead code, not rebuilt: 0x10043920 KillConnection, 0x10043A70/0x10043AA0/0x10043AB0/0x10043AC0,
// 0x10043B20, 0x10043BD0, 0x10043D60–0x10043E00, 0x10043F30, 0x10043FB0, 0x10043FC0 (operator[]/Peek/Size/Del
// instances that the original inlines).
#include <cstddef>
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "BitStream.h"
#include "ReliabilityLayer.h"

using raknet::InternalPacket;
using raknet::OrderingStream;
using raknet::ReliabilityLayer;

static_assert(offsetof(ReliabilityLayer, unreliableTimeout) == 0x34);
static_assert(offsetof(ReliabilityLayer, lastAckTime) == 0xB2);
static_assert(offsetof(ReliabilityLayer, deadConnection) == 0x2CB);
static_assert(offsetof(ReliabilityLayer, timeoutTime) == 0x2D3);
static_assert(offsetof(ReliabilityLayer, hasReceivedPacketQueue) == 0x407);
static_assert(offsetof(ReliabilityLayer, currentBandwidth) == 0x452);
static_assert(offsetof(ReliabilityLayer, encryptor) == 0x463);
static_assert(offsetof(ReliabilityLayer, ackTimeIncrement) == 0x6CD);
static_assert(offsetof(ReliabilityLayer, maxSendBPS) == 0x6E2);
static_assert(offsetof(ReliabilityLayer, internalPacketPool) == 0x6F2);

namespace {
constexpr unsigned kNumberOfOrderedStreams = 32;   // NUMBER_OF_ORDERED_STREAMS
constexpr unsigned kMinimumAckTime = 30;           // milliseconds: lower bound for ackTimeIncrement and ping
constexpr unsigned kMaxPingAfterTimeout = 500;

void* SocketLayerInstance() { return reinterpret_cast<void*>(samp::VA(0x10121911)); }
uint32_t GetTime() { return samp::Cdecl<uint32_t>(0x1002E0B0); }      // RakNet::GetTime
uint64_t GetTimeNS() { return samp::Cdecl<uint64_t>(0x1002E110); }    // RakNet::GetTimeNS

// DataBlockEncryptor (+0x463).
bool IsKeySet(void* encryptor) { return samp::Thiscall<bool>(0x10056250, encryptor); }
void SetKey(void* encryptor, const uint8_t* key) { samp::Thiscall<void>(0x10056260, encryptor, key); }
void UnsetKey(void* encryptor) { samp::Thiscall<void>(0x10056270, encryptor); }
void Encrypt(void* encryptor, uint8_t* input, int inputLength, uint8_t* output, int* outputLength) {
    samp::Thiscall<void>(0x10056590, encryptor, input, inputLength, output, outputLength);
}
// InternalPacketPool (+0x6F2) and Queue<InternalPacket*>::Push (InternalPacketPool.cpp).
InternalPacket* GetPointer(void* pool) { return samp::Thiscall<InternalPacket*>(0x10044CC0, pool); }
void Push(raknet::InternalPacketQueueT* queue, InternalPacket* const& input) { samp::Thiscall<void>(0x1002E200, queue, &input); }
} // namespace

// 0x10043560
void raknet::ReliabilityLayer::SetEncryptionKey(const uint8_t* key) {
    if (key) SetKey(encryptor, key);
    else UnsetKey(encryptor);
}

// 0x100435A0
void raknet::ReliabilityLayer::SetTimeoutTime(unsigned time) { timeoutTime = time; }

// 0x100435B0
unsigned raknet::ReliabilityLayer::GetTimeoutTime() { return timeoutTime; }

// 0x100435D0: encrypts (if a key is set), updates the statistics and sends. With the simulator on, a packet is
// dropped with a probability of currentBandwidth / maxSendBPS.
void raknet::ReliabilityLayer::SendBitStream(unsigned s, PlayerID playerId, BitStream* bitStream) {
    int oldLength, length;
    if (maxSendBPS > 0.0) {
        const double chanceToLosePacket = currentBandwidth / maxSendBPS;
        if (raknet::frandomMT() < static_cast<float>(chanceToLosePacket)) return;
    }
    if (IsKeySet(encryptor)) {
        length = (bitStream->GetNumberOfBitsUsed() + 7) >> 3;
        oldLength = length;
        Encrypt(encryptor, bitStream->GetData(), length, bitStream->GetData(), &length);
        Stat<uint64_t>(kStatEncryptionBitsSent) += static_cast<int64_t>((length - oldLength) * 8);
    } else {
        length = (bitStream->GetNumberOfBitsUsed() + 7) >> 3;
    }
    Stat<unsigned>(kStatPacketsSent)++;
    Stat<uint64_t>(kStatTotalBitsSent) += static_cast<int64_t>(length * 8);
    samp::Thiscall<int>(0x10053370, SocketLayerInstance(), s, reinterpret_cast<char*>(bitStream->GetData()), length,
                        playerId.binaryAddress, playerId.port);   // SocketLayer::SendTo
}

// 0x100436E0
void raknet::ReliabilityLayer::ApplyNetworkSimulator(double _maxSendBPS, unsigned _minExtraPing, unsigned _extraPingVariance) {
    maxSendBPS = _maxSendBPS;
    minExtraPing = _minExtraPing;
    extraPingVariance = _extraPingVariance;
    if (ping < (minExtraPing + extraPingVariance) * 2) ping = (minExtraPing + extraPingVariance) * 2;
}

// 0x10043720
void raknet::ReliabilityLayer::SetSplitMessageProgressInterval(int interval) { splitMessageProgressInterval = interval; }

// 0x10043730
void raknet::ReliabilityLayer::SetUnreliableTimeout(unsigned timeoutMS) {
    unreliableTimeout = static_cast<uint64_t>(timeoutMS) * 1000;
}

// 0x10043780: message header length in bits.
int raknet::ReliabilityLayer::GetBitStreamHeaderLength(const InternalPacket* internalPacket) {
    int bitLength = reliabilityWriteBits + 32;
    if (internalPacket->reliability == raknet::UNRELIABLE_SEQUENCED ||
        internalPacket->reliability == raknet::RELIABLE_SEQUENCED ||
        internalPacket->reliability == raknet::RELIABLE_ORDERED)
        bitLength += 21;   // channel (5) + ordering index (16)
    bitLength += 1;        // split flag
    if (internalPacket->splitPacketCount > 0) bitLength += 96;
    else bitLength += 16;
    return bitLength;
}

// 0x100438C0: handles the 16-bit index wrapping around.
bool raknet::ReliabilityLayer::IsOlderOrderedPacket(uint16_t newPacketOrderingIndex, uint16_t waitingForPacketOrderingIndex) {
    if (waitingForPacketOrderingIndex > 0x7FFF) {
        if (static_cast<int>(newPacketOrderingIndex) >= static_cast<int>(waitingForPacketOrderingIndex) - 0x7FFE &&
            newPacketOrderingIndex < waitingForPacketOrderingIndex)
            return true;
    } else if (newPacketOrderingIndex >= static_cast<uint16_t>(waitingForPacketOrderingIndex + 0x8000) ||
               newPacketOrderingIndex < waitingForPacketOrderingIndex) {
        return true;
    }
    return false;
}

// 0x10043900
bool raknet::ReliabilityLayer::IsCheater() { return cheater; }

// 0x10043910
bool raknet::ReliabilityLayer::IsDeadConnection() { return deadConnection; }

// 0x10043930
void raknet::ReliabilityLayer::UpdateNextActionTime() {
    if (ping * 3 < kMinimumAckTime) ackTimeIncrement = static_cast<uint64_t>(kMinimumAckTime) * 1000;
    else ackTimeIncrement = static_cast<uint64_t>(ping * 3) * 1000;
}

// 0x10043970: FreeThreadedMemory is empty in this build, so all that's left is clearing the flag.
void raknet::ReliabilityLayer::UpdateThreadedMemory() {
    if (freeThreadedMemoryOnNextUpdate) freeThreadedMemoryOnNextUpdate = false;
}

// 0x10045410
OrderingStream* raknet::ReliabilityLayer::GetOrderingListAtOrderingStream(uint8_t orderingChannel) {
    if (orderingChannel >= orderingList.Size()) return nullptr;
    return orderingList[orderingChannel];
}

// 0x10045430
void raknet::ReliabilityLayer::InsertPacketIntoResendList(InternalPacket* internalPacket, uint64_t time,
                                                  bool makeCopyOfInternalPacket, bool firstResend) {
    raknet::ResendTree& tree = resendList;
    if (firstResend && (lastAckTime == 0 || tree.IsEmpty())) lastAckTime = time;
    if (makeCopyOfInternalPacket) {
        InternalPacket* pool = GetPointer(internalPacketPool);
        memcpy(pool, internalPacket, sizeof(InternalPacket));
        Push(&resendQueue, pool);
    } else {
        Push(&resendQueue, internalPacket);
    }
}

// 0x100454C0
void raknet::ReliabilityLayer::SetPing(unsigned i) {
    if (i > timeoutTime) ping = kMaxPingAfterTimeout;
    else ping = i;
    if (ping < kMinimumAckTime) ping = kMinimumAckTime;
    if (ping < (minExtraPing + extraPingVariance) * 2) ping = (minExtraPing + extraPingVariance) * 2;
    UpdateNextActionTime();
}

// 0x10047040
void raknet::ReliabilityLayer::InitializeVariables() {
    memset(waitingForOrderedPacketReadIndex, 0, sizeof(waitingForOrderedPacketReadIndex));
    memset(waitingForSequencedPacketReadIndex, 0, sizeof(waitingForSequencedPacketReadIndex));
    memset(waitingForOrderedPacketWriteIndex, 0, sizeof(waitingForOrderedPacketWriteIndex));
    memset(waitingForSequencedPacketWriteIndex, 0, sizeof(waitingForSequencedPacketWriteIndex));
    memset(statistics, 0, sizeof(statistics));
    Stat<unsigned>(kStatConnectionStartTime) = GetTime();
    Stat<unsigned>(0x110) = GetTime();
    Stat<unsigned>(0x114) = 0;
    Stat<unsigned>(0x118) = 0;
    Stat<unsigned>(0x11C) = GetTime();
    availableBandwidth = 0.0;
    Stat<unsigned>(0x120) = 0;
    Stat<unsigned>(0x124) = 0;
    reliabilityWriteBits = 4;
    splitPacketId = 0;
    messageNumber = 0;
    lastUpdateTime = GetTimeNS();
    currentBandwidth = 512000.0;
    histogramPlateau = 512000.0;
    histogramCeiling = 0.0;
    histogramStartTime = lastUpdateTime + static_cast<uint64_t>(ping * 2000) + 500000;
    nextAckTime = Stat<unsigned>(kStatConnectionStartTime);   // milliseconds in a microsecond field, same as in the original
    cheater = false;
    deadConnection = false;
    lastAckTime = 0;
    histogramEndTime = histogramStartTime + 250000;
    histogramResendCount = 0;
    histogramAckCount = 0;
    bandwidthExceeded = false;
    histogramMarker = 0;
    noPacketLossIncreases = 0;
    receivedPacketsBaseIndex = 0;
    resetReceivedPackets = true;
    receivePacketCount = 0;
    sendPacketCount = 0;
    SetPing(1000);
    raknet::ResendTree& tree = resendList;
    tree.Preallocate(64);
}

// 0x10047200
void raknet::ReliabilityLayer::AddToOrderingList(InternalPacket* internalPacket) {
    if (internalPacket->orderingChannel >= kNumberOfOrderedStreams) return;
    OrderingStream* theList;
    if (internalPacket->orderingChannel >= orderingList.Size() || orderingList[internalPacket->orderingChannel] == nullptr) {
        auto* memory = static_cast<OrderingStream*>(samp::crt::New(sizeof(OrderingStream)));
        OrderingStream* newList =
            memory ? static_cast<OrderingStream*>(static_cast<raknet::InternalPacketList*>(memory)->Construct()) : nullptr;
        orderingList.Replace(newList, nullptr, internalPacket->orderingChannel);
        theList = orderingList[internalPacket->orderingChannel];
    } else if (orderingList[internalPacket->orderingChannel]->list_size == 0) {
        theList = orderingList[internalPacket->orderingChannel];
    } else {
        theList = GetOrderingListAtOrderingStream(internalPacket->orderingChannel);
    }
    theList->End();
    theList->Add(internalPacket);
}

// 0x10049A80
void raknet::ReliabilityLayer::FreeMemory(bool freeAllImmediately) {
    if (freeAllImmediately) {
        FreeThreadSafeMemory();
    } else {
        FreeThreadSafeMemory();
        freeThreadedMemoryOnNextUpdate = true;
    }
}

// 0x10049BB0
void raknet::ReliabilityLayer::Reset(bool resetVariables) {
    FreeMemory(true);
    if (resetVariables) InitializeVariables();
}

void InjectReliabilityLayerBasicsHooks() {
    RH_METHOD("ReliabilityLayer::SetEncryptionKey", 0x10043560, &raknet::ReliabilityLayer::SetEncryptionKey);
    RH_METHOD("ReliabilityLayer::SetTimeoutTime", 0x100435A0, &raknet::ReliabilityLayer::SetTimeoutTime);
    RH_METHOD("ReliabilityLayer::GetTimeoutTime", 0x100435B0, &raknet::ReliabilityLayer::GetTimeoutTime);
    RH_METHOD("ReliabilityLayer::SendBitStream", 0x100435D0, &raknet::ReliabilityLayer::SendBitStream);
    RH_METHOD("ReliabilityLayer::ApplyNetworkSimulator", 0x100436E0, &raknet::ReliabilityLayer::ApplyNetworkSimulator);
    RH_METHOD("ReliabilityLayer::SetSplitMessageProgressInterval", 0x10043720, &raknet::ReliabilityLayer::SetSplitMessageProgressInterval);
    RH_METHOD("ReliabilityLayer::SetUnreliableTimeout", 0x10043730, &raknet::ReliabilityLayer::SetUnreliableTimeout);
    RH_METHOD("ReliabilityLayer::GetBitStreamHeaderLength", 0x10043780, &raknet::ReliabilityLayer::GetBitStreamHeaderLength);
    RH_METHOD("ReliabilityLayer::IsOlderOrderedPacket", 0x100438C0, &raknet::ReliabilityLayer::IsOlderOrderedPacket);
    RH_METHOD("ReliabilityLayer::IsCheater", 0x10043900, &raknet::ReliabilityLayer::IsCheater);
    RH_METHOD("ReliabilityLayer::IsDeadConnection", 0x10043910, &raknet::ReliabilityLayer::IsDeadConnection);
    RH_METHOD("ReliabilityLayer::UpdateNextActionTime", 0x10043930, &raknet::ReliabilityLayer::UpdateNextActionTime);
    RH_METHOD("ReliabilityLayer::UpdateThreadedMemory", 0x10043970, &raknet::ReliabilityLayer::UpdateThreadedMemory);
    RH_METHOD("ReliabilityLayer::GetOrderingListAtOrderingStream", 0x10045410, &raknet::ReliabilityLayer::GetOrderingListAtOrderingStream);
    RH_METHOD("ReliabilityLayer::InsertPacketIntoResendList", 0x10045430, &raknet::ReliabilityLayer::InsertPacketIntoResendList);
    RH_METHOD("ReliabilityLayer::SetPing", 0x100454C0, &raknet::ReliabilityLayer::SetPing);
    RH_METHOD("ReliabilityLayer::InitializeVariables", 0x10047040, &raknet::ReliabilityLayer::InitializeVariables);
    RH_METHOD("ReliabilityLayer::AddToOrderingList", 0x10047200, &raknet::ReliabilityLayer::AddToOrderingList);
    RH_METHOD("ReliabilityLayer::FreeMemory", 0x10049A80, &raknet::ReliabilityLayer::FreeMemory);
    RH_METHOD("ReliabilityLayer::Reset", 0x10049BB0, &raknet::ReliabilityLayer::Reset);

    // Queue<InternalPacket*> (outputQueue/resendQueue/sendPacketSet)
    RH_METHOD("Queue<InternalPacket*>::PushAtHead", 0x10043990, &raknet::InternalPacketQueueT::PushAtHead);
    // List<InternalPacket*> (SplitPacketChannel::splitPacketList)
    RH_METHOD("List<InternalPacket*>::operator[]", 0x10043AD0, &raknet::SplitPacketList::At);
    RH_METHOD("List<InternalPacket*>::Size", 0x10043AE0, &raknet::SplitPacketList::Size);
    // List<CircularLinkedList<InternalPacket*>*> orderingList
    RH_METHOD("OrderingList::List", 0x10043AF0, &raknet::OrderingList::Construct);
    RH_METHOD("OrderingList::~List", 0x10043B00, &raknet::OrderingList::Destruct);
    RH_METHOD("OrderingList::Replace", 0x10043B30, &raknet::OrderingList::Replace);
    RH_METHOD("OrderingList::Clear", 0x10043BE0, &raknet::OrderingList::Clear);
    // Queue<RakNetTimeNS> hasReceivedPacketQueue
    RH_METHOD("Queue<RakNetTimeNS>::Queue", 0x10043C30, &raknet::HasReceivedPacketQueue::Construct);
    RH_METHOD("Queue<RakNetTimeNS>::~Queue", 0x10043C60, &raknet::HasReceivedPacketQueue::Destruct);
    RH_METHOD("Queue<RakNetTimeNS>::Push", 0x10043C80, &raknet::HasReceivedPacketQueue::Push);
    RH_METHOD("Queue<RakNetTimeNS>::Compress", 0x10043E10, &raknet::HasReceivedPacketQueue::Compress);
    RH_METHOD("Queue<RakNetTimeNS>::ClearAndForceAllocation", 0x10043EC0, &raknet::HasReceivedPacketQueue::ClearAndForceAllocation);
    // List<DataAndTime*> delayList
    RH_METHOD("List<DataAndTime*>::List", 0x10043F00, &raknet::DelayList::Construct);
    RH_METHOD("List<DataAndTime*>::~List", 0x10043F10, &raknet::DelayList::Destruct);
    RH_METHOD("List<DataAndTime*>::Insert", 0x10043F40, &raknet::DelayList::Insert);
    RH_METHOD("List<DataAndTime*>::Clear", 0x10043FD0, &raknet::DelayList::Clear);
    // CircularLinkedList<InternalPacket*>
    RH_METHOD("CircularLinkedList<InternalPacket*>::CircularLinkedList", 0x10044010, &raknet::InternalPacketList::Construct);
    RH_METHOD("CircularLinkedList<InternalPacket*>::Add", 0x10044020, &raknet::InternalPacketList::Add);
}
