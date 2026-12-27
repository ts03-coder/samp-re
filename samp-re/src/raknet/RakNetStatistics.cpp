// RakNetStatisticsStruct::operator+= 0x10037920 and StatisticsToString 0x10035ED0.
// The tree of network objects, AVLBalancedBinarySearchTree<NetworkIDNode> (0x10032230–0x10032CC0, global object 0x10118A7C), is not
// rebuilt: static initialization creates it before our hooks are in place, only NetworkIDGenerator adds nodes, samp has no such
// objects, and atexit just clears an empty tree.
#include "../core/Hook.h"
#include "RakNetStatistics.h"

namespace {
uint32_t GetTime() { return samp::Cdecl<uint32_t>(0x1002E0B0); }   // RakNet::GetTime
constexpr uint64_t BitsToBytes(uint64_t bits) { return (bits + 7) >> 3; }
constexpr uint32_t BytesLow(uint64_t bits) { return static_cast<uint32_t>(BitsToBytes(bits)); }
uint32_t Sum(const uint32_t (&v)[4]) { return v[0] + v[1] + v[2] + v[3]; }
// sprintf from samp's CRT; a 64-bit integer is pushed as two words, same as in the original.
template <class... A> void PrintStats(char* out, uintptr_t format, A... args) {
    samp::Cdecl<int>(0x100C7B93, out, reinterpret_cast<const char*>(samp::VA(format)), args...);
}
// State from the previous call with verbosity 1.
uint32_t& LastTime() { return samp::Var<uint32_t>(0x10118AB8); }
uint64_t& LastBitsSent() { return samp::Var<uint64_t>(0x10118AC0); }
uint64_t& LastBitsReceived() { return samp::Var<uint64_t>(0x10118AC8); }
} // namespace

// 0x10037920: acknowlegementsSent is increased by packetsContainingOnlyAcknowlegements. A RakNet bug, kept as is.
void raknet::RakNetStatisticsStruct::AddAssign(const RakNetStatisticsStruct* other) {
    for (int i = 0; i < 4; ++i) {
        messageSendBuffer[i] += other->messageSendBuffer[i];
        messagesSent[i] += other->messagesSent[i];
        messageDataBitsSent[i] += other->messageDataBitsSent[i];
        messageTotalBitsSent[i] += other->messageTotalBitsSent[i];
    }
    packetsContainingOnlyAcknowlegements += other->packetsContainingOnlyAcknowlegements;
    acknowlegementsSent += other->packetsContainingOnlyAcknowlegements;
    acknowlegementsPending += other->acknowlegementsPending;
    acknowlegementBitsSent += other->acknowlegementBitsSent;
    packetsContainingOnlyAcknowlegementsAndResends += other->packetsContainingOnlyAcknowlegementsAndResends;
    messageResends += other->messageResends;
    messageDataBitsResent += other->messageDataBitsResent;
    messagesTotalBitsResent += other->messagesTotalBitsResent;
    messagesOnResendQueue += other->messagesOnResendQueue;
    numberOfUnsplitMessages += other->numberOfUnsplitMessages;
    numberOfSplitMessages += other->numberOfSplitMessages;
    totalSplits += other->totalSplits;
    packetsSent += other->packetsSent;
    encryptionBitsSent += other->encryptionBitsSent;
    totalBitsSent += other->totalBitsSent;
    sequencedMessagesOutOfOrder += other->sequencedMessagesOutOfOrder;
    sequencedMessagesInOrder += other->sequencedMessagesInOrder;
    orderedMessagesOutOfOrder += other->orderedMessagesOutOfOrder;
    orderedMessagesInOrder += other->orderedMessagesInOrder;
    packetsReceived += other->packetsReceived;
    packetsWithBadCRCReceived += other->packetsWithBadCRCReceived;
    bitsReceived += other->bitsReceived;
    bitsWithBadCRCReceived += other->bitsWithBadCRCReceived;
    acknowlegementsReceived += other->acknowlegementsReceived;
    duplicateAcknowlegementsReceived += other->duplicateAcknowlegementsReceived;
    messagesReceived += other->messagesReceived;
    invalidMessagesReceived += other->invalidMessagesReceived;
    duplicateMessagesReceived += other->duplicateMessagesReceived;
    messagesWaitingForReassembly += other->messagesWaitingForReassembly;
    internalOutputQueueSize += other->internalOutputQueueSize;
}

// 0x10035ED0: verbosity is 1, 2 or 4; any other value leaves out untouched.
void __cdecl raknet::StatisticsToString(const RakNetStatisticsStruct* s, char* out, int verbosity) {
    if (!s) {
        PrintStats(out, 0x100E88A8);   // "stats is a NULL pointer in statsToString\n"
        return;
    }
    const double packetLoss = static_cast<double>(s->messagesTotalBitsResent) * 100.0 / static_cast<double>(s->totalBitsSent);
    const uint32_t messagesTotal = s->messagesReceived + s->invalidMessagesReceived + s->duplicateMessagesReceived;
    if (verbosity == 1) {
        const uint32_t now = GetTime();
        if (LastTime() == 0) LastTime() = s->connectionStartTime;
        const double perSecond = 1.0 / (static_cast<int32_t>(now - LastTime()) * 0.001);
        // only the low 32 bits are used for the differences
        const double sentRate = static_cast<uint32_t>(s->totalBitsSent - LastBitsSent()) * perSecond;
        const double receivedRate = static_cast<uint32_t>(s->bitsReceived - LastBitsReceived()) * perSecond;
        LastBitsSent() = s->totalBitsSent;
        LastBitsReceived() = s->bitsReceived;
        LastTime() = GetTime();
        PrintStats(out, 0x100E8720, Sum(s->messageSendBuffer), Sum(s->messagesSent), BytesLow(s->totalBitsSent), s->acknowlegementsSent,
              s->acknowlegementsPending, s->messagesOnResendQueue, s->messageResends, BytesLow(s->messagesTotalBitsResent), packetLoss,
              messagesTotal, BytesLow(s->bitsReceived + s->bitsWithBadCRCReceived), s->acknowlegementsReceived,
              s->duplicateAcknowlegementsReceived, s->bitsPerSecond * 0.001, sentRate * 0.001, receivedRate * 0.001);
    } else if (verbosity == 2) {
        // Bug in the original: 64-bit arguments are printed with %u, so every line after the first one is shifted.
        const double elapsed = (GetTime() - s->connectionStartTime) * static_cast<double>(0.001f);
        const double perSecond = 1.0 / elapsed;
        const uint64_t(&data)[4] = s->messageDataBitsSent;
        const uint64_t(&total)[4] = s->messageTotalBitsSent;
        const uint32_t(&buffer)[4] = s->messageSendBuffer;
        const uint32_t(&sent)[4] = s->messagesSent;
        PrintStats(out, 0x100E8220, BitsToBytes(s->totalBitsSent), buffer[0], buffer[1], buffer[2], buffer[3], sent[0], sent[1], sent[2], sent[3],
              BitsToBytes(data[0]), BitsToBytes(data[1]), BitsToBytes(data[2]), BitsToBytes(data[3]),
              BitsToBytes(total[0] - data[0]), BitsToBytes(total[1] - data[1]), BitsToBytes(total[2] - data[2]), BitsToBytes(total[3] - data[3]),
              BitsToBytes(total[0]), BitsToBytes(total[1]), BitsToBytes(total[2]), BitsToBytes(total[3]),
              BitsToBytes(s->bitsReceived + s->bitsWithBadCRCReceived), BitsToBytes(s->bitsReceived), BitsToBytes(s->bitsWithBadCRCReceived),
              s->packetsReceived + s->packetsWithBadCRCReceived, s->packetsReceived, s->packetsWithBadCRCReceived,
              s->acknowlegementsReceived + s->duplicateAcknowlegementsReceived, s->acknowlegementsReceived, s->duplicateAcknowlegementsReceived,
              messagesTotal, s->messagesReceived, s->invalidMessagesReceived, s->duplicateMessagesReceived, packetLoss, s->packetsSent,
              s->acknowlegementsSent, s->acknowlegementsPending, s->messagesOnResendQueue, BitsToBytes(s->acknowlegementBitsSent),
              s->packetsContainingOnlyAcknowlegements, s->packetsContainingOnlyAcknowlegementsAndResends, s->messageResends,
              BitsToBytes(s->messageDataBitsResent), BitsToBytes(s->messagesTotalBitsResent - s->messageDataBitsResent),
              BitsToBytes(s->messagesTotalBitsResent), s->numberOfSplitMessages, s->numberOfUnsplitMessages, s->totalSplits,
              BitsToBytes(s->encryptionBitsSent), s->sequencedMessagesOutOfOrder, s->sequencedMessagesInOrder, s->orderedMessagesOutOfOrder,
              s->orderedMessagesInOrder, s->messagesWaitingForReassembly, s->internalOutputQueueSize, s->bitsPerSecond * 0.001, elapsed,
              static_cast<double>(s->totalBitsSent) * perSecond * 0.001, static_cast<double>(s->bitsReceived) * perSecond * 0.001);
    } else if (verbosity == 4) {
        PrintStats(out, 0x100E8110, Sum(s->messageSendBuffer), Sum(s->messagesSent), BytesLow(s->totalBitsSent), s->acknowlegementsSent,
              s->acknowlegementsPending, s->messagesOnResendQueue, s->messageResends, BytesLow(s->messagesTotalBitsResent), packetLoss,
              messagesTotal, BytesLow(s->bitsReceived + s->bitsWithBadCRCReceived), s->acknowlegementsReceived,
              s->duplicateAcknowlegementsReceived);
    }
}

void InjectRakNetStatisticsHooks() {
    RH_FN("RakNet::StatisticsToString", 0x10035ED0, &raknet::StatisticsToString);
    RH_METHOD("RakNetStatisticsStruct::operator+=", 0x10037920, &raknet::RakNetStatisticsStruct::AddAssign);
}
