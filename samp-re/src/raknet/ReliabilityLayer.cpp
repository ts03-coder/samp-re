// RakNet ReliabilityLayer: constructor/destructor, sending and receiving: Send, GenerateDatagram, Update
// (bandwidth control based on a loss histogram), HandleSocketReceiveFromConnectedPlayer, splitting and reassembling
// large packets, acknowledgements.
#include <malloc.h>
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "BitStream.h"
#include "ReliabilityLayer.h"

using raknet::DataAndTime;
using raknet::InternalPacket;
using raknet::OrderingStream;
using raknet::PlayerID;
using raknet::PluginList;
using raknet::ReliabilityLayer;
using raknet::SplitPacketChannel;

namespace {
constexpr int kUdpHeaderSize = 28;                   // UDP_HEADER_SIZE
constexpr int kEncryptionOverhead = 8;               // encryption adds up to 8 bytes
constexpr unsigned kMaximumMtuSize = 1492;           // MAXIMUM_MTU_SIZE
constexpr unsigned kNumberOfOrderedStreams = 32;     // NUMBER_OF_ORDERED_STREAMS
constexpr int kNumberOfPriorities = 4;               // NUMBER_OF_PRIORITIES
constexpr unsigned kMaxAllocaStackAllocation = 0x100000;
constexpr uint8_t kIdDownloadProgress = 0x5C;        // ID_DOWNLOAD_PROGRESS
constexpr int64_t kSplitPacketTimeout = 10000000;    // microseconds: an incomplete unreliable packet is dropped after this
constexpr int64_t kHistogramLength = 250000;         // microseconds
constexpr double kMinimumBandwidth = 144400.0;       // bits/s: lower bound for histogramPlateau

uint32_t GetTime() { return samp::Cdecl<uint32_t>(0x1002E0B0); }    // RakNet::GetTime
int64_t GetTimeNS() { return samp::Cdecl<int64_t>(0x1002E110); }    // RakNet::GetTimeNS

// DataBlockEncryptor (+0x463).
bool IsKeySet(void* encryptor) { return samp::Thiscall<bool>(0x10056250, encryptor); }
bool Decrypt(void* encryptor, const char* input, int inputLength, const char* output, int* outputLength) {
    return samp::Thiscall<bool>(0x100566A0, encryptor, input, inputLength, output, outputLength);
}

// InternalPacketPool (+0x6F2) and Queue<InternalPacket*> (InternalPacketPool.cpp).
InternalPacket* GetPointer(void* pool) { return samp::Thiscall<InternalPacket*>(0x10044CC0, pool); }
void ReleasePointer(void* pool, InternalPacket* p) { samp::Thiscall<void>(0x1002E430, pool, p); }
void Push(raknet::InternalPacketQueueT* queue, InternalPacket* const& input) { samp::Thiscall<void>(0x1002E200, queue, &input); }
void ClearAndForceAllocation(raknet::InternalPacketQueueT* queue, int size) { samp::Thiscall<void>(0x1002E310, queue, size); }
void ConstructQueue(raknet::InternalPacketQueueT* queue) { samp::Thiscall<void*>(0x1002E1B0, queue); }
void DestructQueue(raknet::InternalPacketQueueT* queue) { samp::Thiscall<void>(0x1002E1E0, queue); }

bool IsSequenced(int reliability) {
    return reliability == raknet::UNRELIABLE_SEQUENCED || reliability == raknet::RELIABLE_SEQUENCED;
}
bool IsOrderedOrSequenced(int reliability) { return IsSequenced(reliability) || reliability == raknet::RELIABLE_ORDERED; }
bool IsReliable(int reliability) {
    return reliability == raknet::RELIABLE || reliability == raknet::RELIABLE_SEQUENCED || reliability == raknet::RELIABLE_ORDERED;
}
bool IsUnreliable(int reliability) { return reliability == raknet::UNRELIABLE || reliability == raknet::UNRELIABLE_SEQUENCED; }
unsigned BitsToBytes(unsigned bits) { return (bits + 7) >> 3; }

// PluginInterface::OnInternalPacket (vtable +0x24).
void OnInternalPacket(raknet::PluginInterface* plugin, InternalPacket* p, unsigned frameNumber, PlayerID playerId, unsigned time, bool isSend) {
    const uintptr_t* vtable = *reinterpret_cast<const uintptr_t* const*>(plugin);
    reinterpret_cast<void(__thiscall*)(void*, InternalPacket*, unsigned, PlayerID, unsigned, bool)>(vtable[0x24 / 4])(
        plugin, p, frameNumber, playerId, time, isSend);
}
void NotifyPlugins(PluginList* list, InternalPacket* p, unsigned frameNumber, PlayerID playerId, int64_t time, bool isSend) {
    for (unsigned i = 0; i < list->list_size; i++)
        OnInternalPacket(list->listArray[i], p, frameNumber, playerId, static_cast<unsigned>(time / 1000), isSend);
}

// Pieces of the split packet being collected in channel index.
raknet::SplitPacketIndexList& ChannelParts(raknet::SplitPacketChannelList& list, unsigned index) {
    return list.At(index)->splitPacketList;
}
InternalPacket* PartAt(raknet::SplitPacketChannelList& list, unsigned index, unsigned part) {
    raknet::SplitPacketList& parts = ChannelParts(list, index).orderedList;
    return parts.At(part);
}
unsigned PartCount(raknet::SplitPacketChannelList& list, unsigned index) {
    raknet::SplitPacketList& parts = ChannelParts(list, index).orderedList;
    return parts.Size();
}
// Frees all pieces of a channel and the channel itself (its list entry stays).
void DeleteChannel(raknet::SplitPacketChannelList& list, unsigned index, void* pool) {
    for (unsigned i = 0; i < PartCount(list, index); i++) {
        samp::crt::Delete(PartAt(list, index, i)->data);
        ReleasePointer(pool, PartAt(list, index, i));
    }
    SplitPacketChannel* channel = list.At(index);
    if (channel) {
        channel->Destruct();
        samp::crt::Delete(channel);
    }
}
} // namespace

// 0x100486D0
ReliabilityLayer* raknet::ReliabilityLayer::Construct() {
    raknet::OrderingList& ordering = orderingList;
    raknet::RangeList& acks = acknowlegements;
    raknet::ResendTree& tree = resendList;
    raknet::SplitPacketChannelList& channels = splitPacketChannelList;
    raknet::HasReceivedPacketQueue& received = hasReceivedPacketQueue;
    raknet::DelayList& delayed = delayList;
    ordering.Construct();
    ConstructQueue(&outputQueue);
    acks.Construct();
    tree.Construct();
    ConstructQueue(&resendQueue);
    for (int i = 0; i < kNumberOfPriorities; i++) ConstructQueue(&sendPacketSet[i]);
    channels.Construct();
    reinterpret_cast<raknet::BitStream*>(updateBitStream)->ConstructSized(0x240);
    received.Construct();
    samp::Thiscall<void*>(0x10056210, encryptor);             // DataBlockEncryptor
    delayed.Construct();
    samp::Thiscall<void*>(0x1002E350, internalPacketPool);    // InternalPacketPool
    freeThreadedMemoryOnNextUpdate = false;
    maxSendBPS = 0.0;
    timeoutTime = 10000;
    extraPingVariance = 0;
    minExtraPing = 0;
    InitializeVariables();
    return this;
}

// 0x10049AB0
void raknet::ReliabilityLayer::Destruct() {
    raknet::OrderingList& ordering = orderingList;
    raknet::RangeList& acks = acknowlegements;
    raknet::ResendTree& tree = resendList;
    raknet::SplitPacketChannelList& channels = splitPacketChannelList;
    raknet::HasReceivedPacketQueue& received = hasReceivedPacketQueue;
    raknet::DelayList& delayed = delayList;
    FreeMemory(true);
    samp::Thiscall<void>(0x1002E450, internalPacketPool);     // ~InternalPacketPool
    delayed.Destruct();
    samp::Thiscall<void>(0x10056240, encryptor);              // ~DataBlockEncryptor
    received.Destruct();
    reinterpret_cast<raknet::BitStream*>(updateBitStream)->Destruct();
    channels.Destruct();
    for (int i = kNumberOfPriorities - 1; i >= 0; i--) DestructQueue(&sendPacketSet[i]);
    DestructQueue(&resendQueue);
    tree.Destruct();
    acks.Destruct();
    DestructQueue(&outputQueue);
    ordering.Destruct();
}

// 0x100487E0: frees all packets and queues.
void raknet::ReliabilityLayer::FreeThreadSafeMemory() {
    raknet::OrderingList& ordering = orderingList;
    raknet::RangeList& acks = acknowlegements;
    raknet::ResendTree& tree = resendList;
    raknet::SplitPacketChannelList& channels = splitPacketChannelList;
    raknet::DelayList& delayed = delayList;

    for (unsigned i = 0; i < channels.Size(); i++) DeleteChannel(channels, i, internalPacketPool);
    channels.Clear();

    while (outputQueue.Size() > 0) {
        InternalPacket* p = outputQueue.Pop();
        samp::crt::Delete(p->data);
        ReleasePointer(internalPacketPool, p);
    }
    ClearAndForceAllocation(&outputQueue, 32);

    for (unsigned i = 0; i < ordering.list_size; i++) {
        OrderingStream* theList = ordering.listArray[i];
        if (!theList) continue;
        while (theList->list_size) {
            InternalPacket* p = static_cast<raknet::InternalPacketList*>(ordering.listArray[i])->Pop();
            samp::crt::Delete(p->data);
            ReleasePointer(internalPacketPool, p);
        }
        theList->Destruct();
        samp::crt::Delete(theList);
    }
    ordering.Clear(false);

    tree.Clear();
    while (resendQueue.Size()) {
        InternalPacket* p = resendQueue.Pop();
        if (!p) continue;
        samp::crt::Delete(p->data);
        ReleasePointer(internalPacketPool, p);
    }
    ClearAndForceAllocation(&resendQueue, 512);

    for (int i = 0; i < kNumberOfPriorities; i++) {
        for (unsigned j = 0; j < sendPacketSet[i].Size(); j++) {
            samp::crt::Delete(sendPacketSet[i][j]->data);
            ReleasePointer(internalPacketPool, sendPacketSet[i][j]);
        }
        ClearAndForceAllocation(&sendPacketSet[i], 32);
    }

    for (unsigned i = 0; i < delayed.list_size; i++) samp::crt::Delete(delayed.listArray[i]);
    delayed.Clear(false);
    samp::Thiscall<void>(0x1002E3C0, internalPacketPool);     // InternalPacketPool::ClearPool
    acks.Clear();
}

// 0x10044D70: takes a finished packet. Returns its length in bits (0 if the queue is empty); the caller frees *data.
int raknet::ReliabilityLayer::Receive(uint8_t** data) {
    if (freeThreadedMemoryOnNextUpdate) return 0;
    if (outputQueue.Size() == 0) return 0;
    InternalPacket* p = outputQueue.Pop();
    *data = p->data;
    const int bitLength = static_cast<int>(p->dataBitLength);
    ReleasePointer(internalPacketPool, p);
    return bitLength;
}

// 0x100463C0: queues a message for sending.
bool raknet::ReliabilityLayer::Send(const uint8_t* data, int bitLength, int priority, int reliability, uint8_t orderingChannel,
                                    bool makeDataCopy, int MTUSize, int64_t currentTime) {
    if (reliability > raknet::RELIABLE_SEQUENCED || reliability < 0) reliability = raknet::RELIABLE;
    if (priority > kNumberOfPriorities || priority < 0) priority = 1;   // HIGH_PRIORITY; the original lets 4 through
    if (orderingChannel >= kNumberOfOrderedStreams) orderingChannel = 0;
    const int numberOfBytesToSend = (bitLength + 7) >> 3;
    if (bitLength == 0) return false;

    InternalPacket* p = GetPointer(internalPacketPool);
    p->creationTime = currentTime;
    if (makeDataCopy) {
        p->data = static_cast<uint8_t*>(samp::crt::New(numberOfBytesToSend));
        memcpy(p->data, data, numberOfBytesToSend);
    } else {
        p->data = const_cast<uint8_t*>(data);
    }
    p->dataBitLength = bitLength;
    p->nextActionTime = 0;
    p->messageNumber = messageNumber;
    p->priority = priority;
    p->reliability = reliability;
    p->splitPacketCount = 0;

    int maxDataSize = MTUSize - ((GetBitStreamHeaderLength(p) + 7) >> 3) - kUdpHeaderSize;
    if (IsKeySet(encryptor)) maxDataSize -= kEncryptionOverhead;
    const bool splitPacket = numberOfBytesToSend > maxDataSize;
    if (splitPacket) Stat<unsigned>(kStatMessagesSplit)++;
    else Stat<unsigned>(kStatMessagesUnsplit)++;
    messageNumber++;

    if (IsSequenced(p->reliability)) {
        p->orderingChannel = orderingChannel;
        p->orderingIndex = waitingForSequencedPacketWriteIndex[orderingChannel]++;
    } else if (p->reliability == raknet::RELIABLE_ORDERED) {
        p->orderingChannel = orderingChannel;
        p->orderingIndex = waitingForOrderedPacketWriteIndex[orderingChannel]++;
    }

    if (splitPacket) {
        SplitPacket(p, MTUSize);
        return true;
    }
    Push(sendPacketSet + p->priority, p);
    return true;
}

// 0x10047290
void* raknet::ReliabilityLayer::GetStatistics(bool skipResendList) {
    raknet::RangeOrderedList& acks = acknowlegements.ranges;
    raknet::SplitPacketChannelList& channels = splitPacketChannelList;
    for (int i = 0; i < kNumberOfPriorities; i++) Stat<unsigned>(kStatMessageSendBuffer + i * 4) = sendPacketSet[i].Size();
    Stat<unsigned>(kStatAcksPending) = acks.Size();
    Stat<unsigned>(kStatMessagesWaitingReassembly) = 0;
    for (unsigned i = 0; i < channels.Size(); i++) Stat<unsigned>(kStatMessagesWaitingReassembly) += PartCount(channels, i);
    Stat<unsigned>(kStatOutputQueueSize) = outputQueue.Size();
    Stat<double>(kStatBitsPerSecond) = currentBandwidth;
    Stat<unsigned>(kStatMessagesOnResendQueue) = skipResendList ? 0 : GetResendListDataSize();
    return statistics;
}

// 0x10044DF0: returns the number of bits written.
int raknet::ReliabilityLayer::WriteToBitStreamFromInternalPacket(BitStream* bitStream, const InternalPacket* p) {
    const int start = bitStream->GetNumberOfBitsUsed();
    bitStream->WriteBits(&p->messageNumber, 16, true);
    const uint8_t reliability = static_cast<uint8_t>(p->reliability);
    bitStream->WriteBits(&reliability, reliabilityWriteBits, true);
    if (IsOrderedOrSequenced(p->reliability)) {
        bitStream->WriteBits(&p->orderingChannel, 5, true);
        bitStream->WriteBits(&p->orderingIndex, 16, true);
    }
    if (p->splitPacketCount > 0) {
        bitStream->Write1();
        bitStream->WriteBits(&p->splitPacketId, 16, true);
        bitStream->WriteCompressed(reinterpret_cast<const uint8_t*>(&p->splitPacketIndex), 32, true);
        bitStream->WriteCompressed(reinterpret_cast<const uint8_t*>(&p->splitPacketCount), 32, true);
    } else {
        bitStream->Write0();
    }
    const uint16_t length = static_cast<uint16_t>(p->dataBitLength);
    bitStream->WriteCompressed(reinterpret_cast<const uint8_t*>(&length), 16, true);
    bitStream->WriteAlignedBytes(p->data, BitsToBytes(p->dataBitLength));
    return bitStream->GetNumberOfBitsUsed() - start;
}

// 0x10044F10: nullptr if there are no more messages or the header is broken.
InternalPacket* raknet::ReliabilityLayer::CreateInternalPacketFromBitStream(BitStream* bitStream, int64_t time) {
    if (bitStream->GetNumberOfBitsUsed() - bitStream->GetReadOffset() < 16) return nullptr;
    InternalPacket* p = GetPointer(internalPacketPool);
    p->creationTime = time;

    auto readHeader = [&]() -> bool {
        if (!bitStream->ReadBits(&p->messageNumber, 16, true)) return false;
        uint8_t reliability = 0;   // uninitialized in the original: after a failed read this is whatever was on the stack
        const bool readSuccess = bitStream->ReadBits(&reliability, reliabilityWriteBits, true);
        p->reliability = reliability;
        if (reliability < raknet::UNRELIABLE || !readSuccess) return false;
        if (IsOrderedOrSequenced(p->reliability)) {
            if (!bitStream->ReadBits(&p->orderingChannel, 5, true)) return false;
            if (!bitStream->ReadBits(&p->orderingIndex, 16, true)) return false;
        }
        uint8_t isSplitPacket = 0;
        if (!bitStream->ReadBit(&isSplitPacket)) return false;
        if (isSplitPacket) {
            if (!bitStream->ReadBits(&p->splitPacketId, 16, true)) return false;
            if (!bitStream->ReadCompressed(reinterpret_cast<uint8_t*>(&p->splitPacketIndex), 32, true)) return false;
            if (!bitStream->ReadCompressed(reinterpret_cast<uint8_t*>(&p->splitPacketCount), 32, true)) return false;
        } else {
            p->splitPacketIndex = 0;
            p->splitPacketCount = 0;
        }
        uint16_t length;
        if (!bitStream->ReadCompressed(reinterpret_cast<uint8_t*>(&length), 16, true)) return false;
        p->dataBitLength = length;
        return p->dataBitLength > 0 && BitsToBytes(p->dataBitLength) < kMaximumMtuSize;
    };
    if (!readHeader()) {
        ReleasePointer(internalPacketPool, p);
        return nullptr;
    }

    p->data = static_cast<uint8_t*>(samp::crt::New(BitsToBytes(p->dataBitLength)));
    p->data[BitsToBytes(p->dataBitLength) - 1] = 0;   // leftover bits of the last byte
    if (!bitStream->ReadAlignedBytes(p->data, BitsToBytes(p->dataBitLength))) {
        samp::crt::Delete(p->data);
        ReleasePointer(internalPacketPool, p);
        return nullptr;
    }
    return p;
}

// 0x100450C0: splits a packet into MTU-sized pieces and queues them. The packet itself is freed.
void raknet::ReliabilityLayer::SplitPacket(InternalPacket* internalPacket, int MTUSize) {
    internalPacket->splitPacketCount = 1;   // so that the header length accounts for the split fields
    const int headerLength = (GetBitStreamHeaderLength(internalPacket) + 7) >> 3;
    const int dataByteLength = static_cast<int>(BitsToBytes(internalPacket->dataBitLength));
    int maximumSendBlock = MTUSize - kUdpHeaderSize;
    if (IsKeySet(encryptor)) maximumSendBlock -= kEncryptionOverhead;
    maximumSendBlock -= headerLength;
    internalPacket->splitPacketCount = (dataByteLength - 1) / maximumSendBlock + 1;
    Stat<unsigned>(kStatTotalSplits) += internalPacket->splitPacketCount;

    const unsigned arraySize = internalPacket->splitPacketCount * sizeof(InternalPacket*);
    const bool usedAlloca = arraySize < kMaxAllocaStackAllocation;
    auto** parts = static_cast<InternalPacket**>(usedAlloca ? _alloca(arraySize) : samp::crt::New(arraySize));
    for (int i = 0; i < static_cast<int>(internalPacket->splitPacketCount); i++) {
        parts[i] = GetPointer(internalPacketPool);
        memcpy(parts[i], internalPacket, sizeof(InternalPacket));
    }

    int byteOffset = 0;
    int remaining = dataByteLength;
    unsigned splitPacketIndex = 0;
    do {
        const int bytesToSend = remaining > maximumSendBlock ? maximumSendBlock : remaining;
        InternalPacket* part = parts[splitPacketIndex];
        part->data = static_cast<uint8_t*>(samp::crt::New(bytesToSend));
        memcpy(part->data, internalPacket->data + byteOffset, bytesToSend);
        if (bytesToSend != maximumSendBlock)
            part->dataBitLength = internalPacket->dataBitLength - splitPacketIndex * (maximumSendBlock * 8);
        else
            part->dataBitLength = bytesToSend * 8;
        part->splitPacketIndex = splitPacketIndex;
        part->splitPacketId = splitPacketId;
        part->splitPacketCount = internalPacket->splitPacketCount;
        if (splitPacketIndex > 0) part->messageNumber = messageNumber++;   // the first piece keeps the packet's number
        byteOffset += maximumSendBlock;
        remaining -= maximumSendBlock;
    } while (++splitPacketIndex < internalPacket->splitPacketCount);
    splitPacketId++;

    for (int i = 0; i < static_cast<int>(internalPacket->splitPacketCount); i++) Push(sendPacketSet + internalPacket->priority, parts[i]);
    samp::crt::Delete(internalPacket->data);
    ReleasePointer(internalPacketPool, internalPacket);
    if (!usedAlloca) samp::crt::Delete(parts);
}

// 0x10045370
InternalPacket* raknet::ReliabilityLayer::CreateInternalPacketCopy(InternalPacket* original, int dataByteOffset, int dataByteLength,
                                                                   int64_t time) {
    InternalPacket* copy = GetPointer(internalPacketPool);
    if (dataByteLength > 0) {
        copy->data = static_cast<uint8_t*>(samp::crt::New(dataByteLength));
        memcpy(copy->data, original->data + dataByteOffset, dataByteLength);
    } else {
        copy->data = nullptr;
    }
    copy->dataBitLength = dataByteLength << 3;
    copy->nextActionTime = 0;
    copy->creationTime = time;
    copy->orderingIndex = original->orderingIndex;
    copy->orderingChannel = original->orderingChannel;
    copy->messageNumber = original->messageNumber;
    copy->priority = original->priority;
    copy->reliability = original->reliability;
    return copy;
}

// 0x10047930: fills a datagram with acknowledgements, then resends, then new messages by priority.
unsigned raknet::ReliabilityLayer::GenerateDatagram(BitStream* output, int MTUSize, bool* reliableDataSent, int64_t time,
                                                    PlayerID playerId, PluginList* messageHandlerList) {
    raknet::RangeList& ackList = acknowlegements;
    raknet::RangeOrderedList& acks = ackList.ranges;
    raknet::ResendTree& tree = resendList;
    unsigned messagesSent = 0;
    int maxDataBitSize = MTUSize - kUdpHeaderSize;
    if (IsKeySet(encryptor)) maxDataBitSize -= kEncryptionOverhead;
    maxDataBitSize <<= 3;
    *reliableDataSent = false;

    bool writeFalseToHeader = true;   // first bit of the datagram: are there any acknowledgements
    if (time > nextAckTime) {
        if (acks.Size() > 0) {
            output->Write1();
            messagesSent = 1;
            Stat<uint64_t>(kStatAckBitsSent) += ackList.Serialize(output, (MTUSize - kUdpHeaderSize) * 8 - 1, true);
            if (acks.Size() == 0) nextAckTime = time;
            writeFalseToHeader = false;
        } else {
            nextAckTime = time;
        }
    }

    while (resendQueue.Size() > 0) {
        InternalPacket* p = resendQueue.array[resendQueue.head];
        if (p->nextActionTime == 0) {   // already acknowledged
            resendQueue.Pop();
            if (p->data) samp::crt::Delete(p->data);
            ReleasePointer(internalPacketPool, p);
            continue;
        }
        if (p->nextActionTime >= time) break;

        p = resendQueue.Pop();
        if (GetBitStreamHeaderLength(p) + static_cast<int>(p->dataBitLength) + output->GetNumberOfBitsUsed() > maxDataBitSize) {
            raknet::InternalPacketQueueT& queue = resendQueue;
            queue.PushAtHead(p, 0);
            // the datagram is full, so no new messages are added
            if (output->GetNumberOfBitsUsed() > 0) sendPacketCount++;
            return messagesSent;
        }
        NotifyPlugins(messageHandlerList, p, sendPacketCount, playerId, time, true);
        Stat<unsigned>(kStatMessageResends)++;
        Stat<uint64_t>(kStatResendDataBits) += p->dataBitLength;
        if (writeFalseToHeader) {
            output->Write0();
            writeFalseToHeader = false;
        }
        Stat<uint64_t>(kStatResendTotalBits) += static_cast<int64_t>(WriteToBitStreamFromInternalPacket(output, p));
        p->sendPacketNumber = sendPacketCount;
        *reliableDataSent = true;
        messagesSent++;
        Stat<unsigned>(kStatPacketsWithResends)++;
        p->nextActionTime = ackTimeIncrement + time;
        if (time >= histogramStartTime && p->histogramMarker == histogramMarker) histogramResendCount++;
        p->histogramMarker = histogramMarker;
        InsertPacketIntoResendList(p, time, false, false);
    }

    for (int i = 0; i < kNumberOfPriorities; i++) {
        while (sendPacketSet[i].Size()) {
            InternalPacket* p = sendPacketSet[i].Pop();
            const int bitLength = GetBitStreamHeaderLength(p) + static_cast<int>(p->dataBitLength);
            if (unreliableTimeout != 0 && IsUnreliable(p->reliability) && time > p->creationTime + unreliableTimeout) {
                if (p->data) samp::crt::Delete(p->data);
                ReleasePointer(internalPacketPool, p);
                continue;
            }
            if (output->GetNumberOfBitsUsed() + bitLength > maxDataBitSize) {
                raknet::InternalPacketQueueT& queue = sendPacketSet[i];
                queue.PushAtHead(p, 0);
                break;   // smaller messages of lower priority may still fit
            }
            const bool isReliable = IsReliable(p->reliability);
            Stat<unsigned>(kStatMessagesSent + i * 4)++;
            if (isReliable) Stat<unsigned>(kStatReliableMessagesSent + i * 4)++;
            Stat<uint64_t>(kStatMessageDataBitsSent + i * 8) += p->dataBitLength;
            NotifyPlugins(messageHandlerList, p, sendPacketCount, playerId, time, true);
            if (writeFalseToHeader) {
                output->Write0();
                writeFalseToHeader = false;
            }
            Stat<uint64_t>(kStatMessageTotalBitsSent + i * 8) += static_cast<int64_t>(WriteToBitStreamFromInternalPacket(output, p));
            p->sendPacketNumber = sendPacketCount;
            messagesSent++;
            if (isReliable) {
                p->nextActionTime = ackTimeIncrement + time;
                p->histogramMarker = histogramMarker;
                tree.Insert(p->messageNumber, p);
                InsertPacketIntoResendList(p, time, false, true);
                *reliableDataSent = true;
            } else {
                if (p->data) samp::crt::Delete(p->data);
                ReleasePointer(internalPacketPool, p);
            }
        }
    }
    if (output->GetNumberOfBitsUsed() > 0) sendPacketCount++;
    return messagesSent;
}

// 0x100493A0
void raknet::ReliabilityLayer::Update(unsigned s, PlayerID playerId, int MTUSize, int64_t time, PluginList* messageHandlerList) {
    raknet::ResendTree& tree = resendList;
    raknet::DelayList& delayed = delayList;
    auto* updateBS = reinterpret_cast<raknet::BitStream*>(updateBitStream);
    if (time <= lastUpdateTime) {
        lastUpdateTime = time;
        return;
    }
    availableBandwidth = static_cast<double>(time - lastUpdateTime) * 0.000001 * currentBandwidth + availableBandwidth;
    if (availableBandwidth > currentBandwidth) availableBandwidth = currentBandwidth;
    lastUpdateTime = time;
    UpdateThreadedMemory();

    if (tree.IsEmpty() == false && time > lastAckTime && lastAckTime != 0 &&
        time - lastAckTime > static_cast<int64_t>(static_cast<uint64_t>(timeoutTime) * 1000)) {
        deadConnection = true;   // no acknowledgement arrived within timeoutTime
        return;
    }

    double requiredBandwidth = static_cast<double>((MTUSize + kUdpHeaderSize) * 8);
    if (requiredBandwidth > currentBandwidth) requiredBandwidth = currentBandwidth;
    while (availableBandwidth > requiredBandwidth) {
        updateBS->Reset();
        bool reliableDataSent;
        GenerateDatagram(updateBS, MTUSize, &reliableDataSent, time, playerId, messageHandlerList);
        if (updateBS->GetNumberOfBitsUsed() <= 0) break;
        if (minExtraPing > 0 || extraPingVariance > 0) {
            // network simulator: the datagram waits in delayList
            auto* dataAndTime = static_cast<DataAndTime*>(samp::crt::New(sizeof(DataAndTime)));
            memcpy(dataAndTime->data, updateBS->GetData(), (updateBS->GetNumberOfBitsUsed() + 7) >> 3);
            dataAndTime->length = (updateBS->GetNumberOfBitsUsed() + 7) >> 3;
            dataAndTime->sendTime = time + static_cast<int64_t>(static_cast<uint64_t>(minExtraPing) * 1000);
            if (extraPingVariance > 0) dataAndTime->sendTime += raknet::randomMT() % extraPingVariance;
            delayed.Insert(dataAndTime);
        } else {
            SendBitStream(s, playerId, updateBS);
        }
        availableBandwidth -= static_cast<double>(updateBS->GetNumberOfBitsUsed() + kUdpHeaderSize * 8);
    }

    // The histogram after this one is marker + 1; 0xFFFFFFFF is reserved for "the packet is not in resendList".
    auto startHistogram = [&](unsigned delay) {
        histogramStartTime = time + ping * 2000 + delay;
        histogramEndTime = histogramStartTime + kHistogramLength;
        histogramResendCount = 0;
        histogramAckCount = 0;
        if (++histogramMarker == 0xFFFFFFFF) histogramMarker = 0;
    };

    const bool wasExceeded = bandwidthExceeded;
    bandwidthExceeded = availableBandwidth < requiredBandwidth;
    if (bandwidthExceeded == true && wasExceeded == false) startHistogram(0);

    if (time >= histogramEndTime) {
        // The original sometimes compares the double and sometimes the value stored as float.
        double packetloss = 0.0;
        if (histogramResendCount + histogramAckCount)
            packetloss = static_cast<double>(histogramResendCount) /
                         (static_cast<double>(histogramAckCount) + static_cast<double>(histogramResendCount));
        const float packetlossF = static_cast<float>(packetloss);

        if (bandwidthExceeded == false) {
            // the link isn't saturated but packets get lost: slow down
            if (packetloss > 0.02f) {
                histogramCeiling = currentBandwidth;
                if (packetlossF > 0.2) histogramPlateau *= 0.5;
                else histogramPlateau *= 0.9;
                if (histogramPlateau < kMinimumBandwidth) histogramPlateau = kMinimumBandwidth;
                noPacketLossIncreases = 0;
                currentBandwidth = (currentBandwidth - histogramPlateau) * 0.5 + histogramPlateau;
            }
        } else {
            if (packetloss <= 0.02f) histogramPlateau = currentBandwidth;
            else histogramCeiling = currentBandwidth;
            if (packetloss == 0.0) {
                if (++noPacketLossIncreases == 10) {
                    histogramCeiling = 0.0;   // the ceiling is out of date, look for it again
                    noPacketLossIncreases = 0;
                }
            } else {
                noPacketLossIncreases = 0;
            }

            if (histogramCeiling == 0.0) {
                currentBandwidth += currentBandwidth;
            } else {
                if (packetloss > 0.2) {
                    histogramPlateau *= 0.5;
                    if (histogramPlateau < kMinimumBandwidth) histogramPlateau = kMinimumBandwidth;
                }
                double step = (histogramCeiling - histogramPlateau) * 0.5;
                if (step < 36100.0) {   // the ceiling and the plateau have nearly met, move them apart
                    if (packetlossF == 0.0f) {
                        histogramCeiling *= 1.5;
                    } else if (packetlossF < 0.02f) {
                        histogramCeiling *= 1.05;
                    } else if (packetlossF < 0.04f) {
                        histogramPlateau *= 0.9;
                        if (histogramPlateau < kMinimumBandwidth) histogramPlateau = kMinimumBandwidth;
                    }
                    step = (histogramCeiling - histogramPlateau) * 0.5;
                }
                currentBandwidth = step + histogramPlateau;
            }
        }
        startHistogram(500000);
    }

    for (unsigned i = 0; i < delayed.list_size;) {
        if (delayed.listArray[i]->sendTime < time) {
            updateBS->Reset();
            updateBS->WriteBytes(delayed.listArray[i]->data, delayed.listArray[i]->length);
            SendBitStream(s, playerId, updateBS);
            samp::crt::Delete(delayed.listArray[i]);
            if (i != delayed.list_size - 1) delayed.listArray[i] = delayed.listArray[delayed.list_size - 1];
            delayed.list_size--;
        } else {
            i++;
        }
    }
}

// 0x10047F70: returns the packet's histogramMarker, or 0xFFFFFFFF if it is gone.
unsigned raknet::ReliabilityLayer::RemovePacketFromResendList(uint16_t _messageNumber, int64_t) {
    raknet::ResendTree& tree = resendList;
    InternalPacket* p;
    if (tree.Delete(_messageNumber, p)) {
        p->nextActionTime = 0;   // GenerateDatagram frees the packet itself when it reaches it in resendQueue
        return p->histogramMarker;
    }
    Stat<unsigned>(kStatDuplicateAcks)++;
    return 0xFFFFFFFF;
}

// 0x10047FC0
void raknet::ReliabilityLayer::SendAcknowledgementPacket(uint16_t _messageNumber, int64_t) {
    raknet::RangeList& acks = acknowlegements;
    Stat<unsigned>(kStatAcksSent)++;
    acks.Insert(_messageNumber);
}

// 0x10047FE0: adds a piece to its channel. Every splitMessageProgressInterval pieces, sends ID_DOWNLOAD_PROGRESS.
void raknet::ReliabilityLayer::InsertIntoSplitPacketList(InternalPacket* internalPacket, int64_t time) {
    raknet::SplitPacketChannelList& channels = splitPacketChannelList;
    bool objectExists;
    unsigned index = channels.GetIndexFromKey(internalPacket->splitPacketId, &objectExists);
    if (!objectExists) {
        auto* memory = static_cast<SplitPacketChannel*>(samp::crt::New(sizeof(SplitPacketChannel)));
        SplitPacketChannel* newChannel = memory ? memory->Construct() : nullptr;
        index = channels.Insert(internalPacket->splitPacketId, newChannel);
    }
    ChannelParts(channels, index).Insert(internalPacket->splitPacketIndex, internalPacket);
    channels.At(index)->lastUpdateTime = time;

    if (splitMessageProgressInterval && PartAt(channels, index, 0)->splitPacketIndex == 0 &&
        PartCount(channels, index) != PartAt(channels, index, 0)->splitPacketCount &&
        PartCount(channels, index) % static_cast<unsigned>(splitMessageProgressInterval) == 0) {
        InternalPacket* progress = GetPointer(internalPacketPool);
        InternalPacket* first = PartAt(channels, index, 0);
        const unsigned firstLength = BitsToBytes(first->dataBitLength);
        const unsigned length = firstLength + 1 + 3 * sizeof(unsigned);
        progress->data = static_cast<uint8_t*>(samp::crt::New(length));
        progress->dataBitLength = length * 8;
        const unsigned header[3] = {PartCount(channels, index), first->splitPacketCount, firstLength};
        progress->data[0] = kIdDownloadProgress;
        memcpy(progress->data + 1, header, sizeof(header));
        memcpy(progress->data + 1 + sizeof(header), first->data, firstLength);
        Push(&outputQueue, progress);
    }
}

// 0x10048200: once all pieces are in, joins the packet and removes the channel; otherwise returns nullptr.
InternalPacket* raknet::ReliabilityLayer::BuildPacketFromSplitPacketList(uint16_t _splitPacketId, int64_t time) {
    raknet::SplitPacketChannelList& channels = splitPacketChannelList;
    bool objectExists;
    const unsigned index = channels.GetIndexFromKey(_splitPacketId, &objectExists);
    if (PartCount(channels, index) != PartAt(channels, index, 0)->splitPacketCount) return nullptr;

    InternalPacket* p = CreateInternalPacketCopy(PartAt(channels, index, 0), 0, 0, time);
    p->dataBitLength = 0;
    unsigned byteLength = 0;
    for (unsigned i = 0; i < PartCount(channels, index); i++) {
        p->dataBitLength += PartAt(channels, index, i)->dataBitLength;
        byteLength += BitsToBytes(PartAt(channels, index, i)->dataBitLength);
    }
    p->data = static_cast<uint8_t*>(samp::crt::New(byteLength));
    unsigned offset = 0;
    for (unsigned i = 0; i < PartCount(channels, index); i++) {
        InternalPacket* part = PartAt(channels, index, i);
        memcpy(p->data + offset, part->data, BitsToBytes(part->dataBitLength));
        offset += BitsToBytes(part->dataBitLength);
    }
    DeleteChannel(channels, index, internalPacketPool);
    channels.RemoveAtIndex(index);
    return p;
}

// 0x100484B0
void raknet::ReliabilityLayer::DeleteOldUnreliableSplitPackets(int64_t time) {
    raknet::SplitPacketChannelList& channels = splitPacketChannelList;
    for (unsigned i = 0; i < channels.Size();) {
        if (time > channels.At(i)->lastUpdateTime + kSplitPacketTimeout && IsUnreliable(PartAt(channels, i, 0)->reliability)) {
            DeleteChannel(channels, i, internalPacketPool);
            channels.RemoveAtIndex(i);
        } else {
            i++;
        }
    }
}

// 0x10048B10: parses a datagram: acknowledgements first, then messages, dropping duplicates and restoring order.
// *shouldBanPeer is only ever cleared. Returns false for a broken datagram.
bool raknet::ReliabilityLayer::HandleSocketReceiveFromConnectedPlayer(const char* buffer, int length, PlayerID playerId,
                                                                      PluginList* messageHandlerList, int, bool* shouldBanPeer) {
    raknet::ResendTree& tree = resendList;
    raknet::HasReceivedPacketQueue& received = hasReceivedPacketQueue;
    *shouldBanPeer = false;
    if (length <= 1 || buffer == nullptr) return true;

    uint8_t hasAcks = 0;
    const unsigned timeMS = GetTime();
    UpdateThreadedMemory();
    if (IsKeySet(encryptor) && !Decrypt(encryptor, buffer, length, buffer, &length)) {
        Stat<unsigned>(kStatPacketsWithBadCRC)++;
        Stat<uint64_t>(kStatBitsWithBadCRC) += static_cast<int64_t>(length * 8);
        return false;
    }
    Stat<uint64_t>(kStatBitsReceived) += static_cast<int64_t>(length * 8);
    Stat<unsigned>(kStatPacketsReceived)++;

    raknet::BitStream socketData(buffer, length, false);
    const int64_t time = GetTimeNS();

    raknet::RangeList incomingAcks;
    incomingAcks.Construct();
    raknet::RangeNodeList& ackRanges = incomingAcks.ranges.orderedList;
    socketData.ReadBit(&hasAcks);
    if (hasAcks) {
        if (!incomingAcks.Deserialize(&socketData)) {
            incomingAcks.Destruct();
            return false;
        }
        for (unsigned i = 0; i < ackRanges.Size(); i++) {
            if (ackRanges.At(i).minIndex > ackRanges.At(i).maxIndex) {
                incomingAcks.Destruct();
                return false;
            }
            Stat<unsigned>(kStatAcksReceived) += ackRanges.At(i).maxIndex - ackRanges.At(i).minIndex;
            // the first condition stops the loop after the number wraps around
            for (uint16_t number = ackRanges.At(i).minIndex; number >= ackRanges.At(i).minIndex && number <= ackRanges.At(i).maxIndex;
                 number++) {
                Stat<unsigned>(kStatAckedMessages)++;
                hasAcks = 1;
                const unsigned marker = RemovePacketFromResendList(number, time);
                if (time >= histogramStartTime && marker != 0xFFFFFFFF && marker == histogramMarker) histogramAckCount++;
                if (tree.IsEmpty()) lastAckTime = 0;
                else lastAckTime = time;
            }
        }
    }

    InternalPacket* p = CreateInternalPacketFromBitStream(&socketData, time);
    if (!p) {
        incomingAcks.Destruct();
        return hasAcks != 0;   // a datagram with nothing but acknowledgements
    }

    // true: the packet was taken (into a queue or a list); false: free it.
    auto processPacket = [&]() -> bool {
        if (resetReceivedPackets) {
            received.ClearAndForceAllocation(512);
            receivedPacketsBaseIndex = 0;
            resetReceivedPackets = false;
        }
        // hasReceivedPacketQueue[i] == 0 means message receivedPacketsBaseIndex + i has arrived; otherwise it is the time to wait for it until
        const uint16_t holeCount = static_cast<uint16_t>(p->messageNumber - receivedPacketsBaseIndex);
        if (holeCount == 0) {
            if (received.Size()) received.Pop();
            receivedPacketsBaseIndex++;
        } else if (holeCount > 0x8000) {
            Stat<unsigned>(kStatDuplicateMessages)++;
            return false;
        } else if (holeCount < received.Size()) {
            if (received[holeCount] == 0) {
                Stat<unsigned>(kStatDuplicateMessages)++;
                return false;
            }
            received[holeCount] = 0;
        } else {
            while (holeCount > received.Size()) received.Push(time + static_cast<uint64_t>(timeoutTime) * 1000);
            received.Push(0);
        }
        while (received.Size() > 0 && static_cast<int64_t>(received[0]) < time) {
            received.Pop();
            receivedPacketsBaseIndex++;
        }

        Stat<unsigned>(kStatMessagesReceived)++;
        Stat<unsigned>(kStatReceivedThisSecond)++;
        if (timeMS - Stat<unsigned>(kStatReceiveWindowStart) > 1000) {
            Stat<unsigned>(kStatReceiveWindowStart) = timeMS;
            Stat<unsigned>(kStatReceivedLastSecond) = Stat<unsigned>(kStatReceivedThisSecond);
            Stat<unsigned>(kStatReceivedThisSecond) = 0;
        }
        if (received.allocation_size > 512 && received.allocation_size > received.Size() * 3) received.Compress();

        if (p->splitPacketCount > 0) DeleteOldUnreliableSplitPackets(time);

        if (IsSequenced(p->reliability)) {
            if (p->orderingChannel >= kNumberOfOrderedStreams) return false;
            if (IsOlderOrderedPacket(p->orderingIndex, waitingForSequencedPacketReadIndex[p->orderingChannel])) {
                Stat<unsigned>(kStatSequencedOutOfOrder)++;
                return false;
            }
            Stat<unsigned>(kStatSequencedInOrder)++;
            if (p->splitPacketCount > 0) {
                InsertIntoSplitPacketList(p, time);
                p = BuildPacketFromSplitPacketList(p->splitPacketId, time);
                if (!p) return true;
            }
            waitingForSequencedPacketReadIndex[p->orderingChannel] = p->orderingIndex + 1;
            Push(&outputQueue, p);
            return true;
        }

        if (p->splitPacketCount > 0) {
            if (p->reliability != raknet::RELIABLE_ORDERED) p->orderingChannel = 255;
            InsertIntoSplitPacketList(p, time);
            p = BuildPacketFromSplitPacketList(p->splitPacketId, time);
            if (!p) return true;
        }
        if (p->reliability != raknet::RELIABLE_ORDERED) {
            Push(&outputQueue, p);
            return true;
        }

        if (p->orderingChannel >= kNumberOfOrderedStreams) return false;
        if (waitingForOrderedPacketReadIndex[p->orderingChannel] != p->orderingIndex) {
            Stat<unsigned>(kStatOrderedOutOfOrder)++;
            AddToOrderingList(p);
            return true;
        }
        const uint8_t orderingChannel = p->orderingChannel;
        Stat<unsigned>(kStatOrderedInOrder)++;
        Push(&outputQueue, p);
        waitingForOrderedPacketReadIndex[orderingChannel]++;
        // hand over the packets that were waiting for this one
        raknet::InternalPacketLinkedList* theList = GetOrderingListAtOrderingStream(orderingChannel);
        if (!theList) return true;
        while (theList->list_size > 0) {
            if (theList->root) theList->position = theList->root;   // Beginning
            bool pushed = false;
            for (int remaining = static_cast<int>(theList->list_size); remaining > 0; remaining--) {
                if (theList->position->item->orderingIndex == waitingForOrderedPacketReadIndex[orderingChannel]) {
                    InternalPacket* next = static_cast<raknet::InternalPacketList*>(theList)->Pop();
                    Push(&outputQueue, next);
                    waitingForOrderedPacketReadIndex[orderingChannel]++;
                    pushed = true;
                } else {
                    theList->PostIncrement(0);
                }
            }
            if (!pushed) break;
        }
        return true;
    };

    while (p) {
        NotifyPlugins(messageHandlerList, p, receivePacketCount, playerId, time, false);
        if (IsReliable(p->reliability)) SendAcknowledgementPacket(p->messageNumber, time);
        if (!processPacket()) {
            samp::crt::Delete(p->data);
            ReleasePointer(internalPacketPool, p);
        }
        p = CreateInternalPacketFromBitStream(&socketData, time);
    }
    receivePacketCount++;
    incomingAcks.Destruct();
    return true;
}

void InjectReliabilityLayerHooks() {
    RH_METHOD("ReliabilityLayer::ReliabilityLayer", 0x100486D0, &raknet::ReliabilityLayer::Construct);
    RH_METHOD("ReliabilityLayer::~ReliabilityLayer", 0x10049AB0, &raknet::ReliabilityLayer::Destruct);
    RH_METHOD("ReliabilityLayer::FreeThreadSafeMemory", 0x100487E0, &raknet::ReliabilityLayer::FreeThreadSafeMemory);
    RH_METHOD("ReliabilityLayer::Receive", 0x10044D70, &raknet::ReliabilityLayer::Receive);
    RH_METHOD("ReliabilityLayer::Send", 0x100463C0, &raknet::ReliabilityLayer::Send);
    RH_METHOD("ReliabilityLayer::GetStatistics", 0x10047290, &raknet::ReliabilityLayer::GetStatistics);
    RH_METHOD("ReliabilityLayer::Update", 0x100493A0, &raknet::ReliabilityLayer::Update);
    RH_METHOD("ReliabilityLayer::HandleSocketReceiveFromConnectedPlayer", 0x10048B10, &raknet::ReliabilityLayer::HandleSocketReceiveFromConnectedPlayer);
    RH_METHOD("ReliabilityLayer::GenerateDatagram", 0x10047930, &raknet::ReliabilityLayer::GenerateDatagram);
    RH_METHOD("ReliabilityLayer::WriteToBitStreamFromInternalPacket", 0x10044DF0, &raknet::ReliabilityLayer::WriteToBitStreamFromInternalPacket);
    RH_METHOD("ReliabilityLayer::CreateInternalPacketFromBitStream", 0x10044F10, &raknet::ReliabilityLayer::CreateInternalPacketFromBitStream);
    RH_METHOD("ReliabilityLayer::SplitPacket", 0x100450C0, &raknet::ReliabilityLayer::SplitPacket);
    RH_METHOD("ReliabilityLayer::CreateInternalPacketCopy", 0x10045370, &raknet::ReliabilityLayer::CreateInternalPacketCopy);
    RH_METHOD("ReliabilityLayer::RemovePacketFromResendList", 0x10047F70, &raknet::ReliabilityLayer::RemovePacketFromResendList);
    RH_METHOD("ReliabilityLayer::SendAcknowledgementPacket", 0x10047FC0, &raknet::ReliabilityLayer::SendAcknowledgementPacket);
    RH_METHOD("ReliabilityLayer::InsertIntoSplitPacketList", 0x10047FE0, &raknet::ReliabilityLayer::InsertIntoSplitPacketList);
    RH_METHOD("ReliabilityLayer::BuildPacketFromSplitPacketList", 0x10048200, &raknet::ReliabilityLayer::BuildPacketFromSplitPacketList);
    RH_METHOD("ReliabilityLayer::DeleteOldUnreliableSplitPackets", 0x100484B0, &raknet::ReliabilityLayer::DeleteOldUnreliableSplitPackets);
}
