// RakNetStatisticsStruct (RakNetStatistics.h/.cpp). The offsets match the kStat* constants in ReliabilityLayer.h.
#pragma once
#include <cstdint>
#include "../core/Base.h"

namespace raknet {
#pragma pack(push, 1)
struct RakNetStatisticsStruct {
    uint32_t messageSendBuffer[4];                              // +0x00 by priority
    uint32_t messagesSent[4];                                   // +0x10
    uint32_t reliableMessagesSent[4];                           // +0x20 operator+= doesn't add these
    uint64_t messageDataBitsSent[4];                            // +0x30
    uint64_t messageTotalBitsSent[4];                           // +0x50
    uint32_t packetsContainingOnlyAcknowlegements;              // +0x70
    uint32_t acknowlegementsSent;                               // +0x74
    uint32_t acknowlegementsPending;                            // +0x78
    uint64_t acknowlegementBitsSent;                            // +0x7C
    uint32_t packetsContainingOnlyAcknowlegementsAndResends;    // +0x84
    uint32_t messageResends;                                    // +0x88
    uint64_t messageDataBitsResent;                             // +0x8C
    uint64_t messagesTotalBitsResent;                           // +0x94
    uint32_t messagesOnResendQueue;                             // +0x9C
    uint32_t numberOfUnsplitMessages;                           // +0xA0
    uint32_t numberOfSplitMessages;                             // +0xA4
    uint32_t totalSplits;                                       // +0xA8
    uint32_t packetsSent;                                       // +0xAC
    uint64_t encryptionBitsSent;                                // +0xB0
    uint64_t totalBitsSent;                                     // +0xB8
    uint32_t sequencedMessagesOutOfOrder;                       // +0xC0
    uint32_t sequencedMessagesInOrder;                          // +0xC4
    uint32_t orderedMessagesOutOfOrder;                         // +0xC8
    uint32_t orderedMessagesInOrder;                            // +0xCC
    uint32_t packetsReceived;                                   // +0xD0
    uint32_t packetsWithBadCRCReceived;                         // +0xD4
    uint64_t bitsReceived;                                      // +0xD8
    uint64_t bitsWithBadCRCReceived;                            // +0xE0
    uint32_t acknowlegementsReceived;                           // +0xE8
    uint32_t duplicateAcknowlegementsReceived;                  // +0xEC
    uint32_t messagesReceived;                                  // +0xF0
    uint32_t invalidMessagesReceived;                           // +0xF4
    uint32_t duplicateMessagesReceived;                         // +0xF8
    uint32_t messagesWaitingForReassembly;                      // +0xFC
    uint32_t internalOutputQueueSize;                           // +0x100
    double bitsPerSecond;                                       // +0x104
    uint32_t connectionStartTime;                               // +0x10C

    void AddAssign(const RakNetStatisticsStruct* other) { samp::Thiscall<void>(0x10037920, this, other); }   // operator+=

    // Implementations of the methods above that are called through their original addresses.
    void AddAssignImpl(const RakNetStatisticsStruct* other);
};
#pragma pack(pop)
VALIDATE_OFFSET(RakNetStatisticsStruct, totalBitsSent, 0xB8);
VALIDATE_OFFSET(RakNetStatisticsStruct, connectionStartTime, 0x10C);

void __cdecl StatisticsToString(const RakNetStatisticsStruct* stats, char* out, int verbosity);   // 0x10035ED0
}
