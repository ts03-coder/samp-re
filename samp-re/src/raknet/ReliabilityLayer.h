// RakNet ReliabilityLayer as built into samp.dll (0x702 bytes, pack 1; lives at RemoteSystemStruct +0xD).
// The RakNet version is somewhere between 2.x and 3.0: resendList is a BPlusTree<MessageNumberType, InternalPacket*, 32>,
// orderingList is a List<CircularLinkedList<InternalPacket*>*>, hasReceivedPacketQueue is a Queue<RakNetTimeNS>.
// We don't know yet what the fields prefixed with _unk are for. RakNetTimeNS values are microseconds and are compared as signed.
#pragma once
#include <cstdint>
#include "../core/Base.h"
#include "DataStructures.h"
#include "DataBlockEncryptor.h"
#include "InternalPacketPool.h"
#include "RakClient.h"

namespace raknet {
class BitStream;

// Rand.cpp (Mersenne Twister, Shawn Cokus).
void __cdecl RakSleep(unsigned ms);   // 0x10043360
void __cdecl seedMT(uint32_t seed);   // 0x10043370
uint32_t __cdecl reloadMT();          // 0x100433A0
uint32_t __cdecl randomMT();          // 0x100434C0
float __cdecl frandomMT();            // 0x10043510

#pragma pack(push, 1)
// InternalPacket, 0x37 bytes.
struct InternalPacket {
    uint16_t messageNumber;       // +0x00
    unsigned sendPacketNumber;    // +0x02 number of the datagram this packet was last sent in
    int priority;                 // +0x06 PacketPriority: index into sendPacketSet
    int reliability;              // +0x0A PacketReliability
    uint8_t orderingChannel;      // +0x0E
    uint16_t orderingIndex;       // +0x0F
    uint16_t splitPacketId;       // +0x11
    unsigned splitPacketIndex;    // +0x13
    unsigned splitPacketCount;    // +0x17
    int64_t creationTime;         // +0x1B
    int64_t nextActionTime;       // +0x23 when to resend; 0 means acknowledged
    unsigned dataBitLength;       // +0x2B
    uint8_t* data;                // +0x2F CRT samp.dll
    unsigned histogramMarker;     // +0x33 number of the histogram during which the packet was sent
};

// RangeNode<MessageNumberType>: a range of acknowledged numbers.
struct RangeNode {
    uint16_t minIndex;
    uint16_t maxIndex;
    RangeNode* Construct() { return this; }   // 0x10044160 (empty constructor for the eh vector iterator)
    void Destruct() {}                        // 0x10044170
};

// DataAndTime: a packet held back by the network simulator (MAXIMUM_MTU_SIZE 1492).
struct DataAndTime {
    char data[1492];
    unsigned length;              // +0x5D4
    int64_t sendTime;             // +0x5D8
};
#pragma pack(pop)
static_assert(sizeof(InternalPacket) == 0x37);
static_assert(sizeof(RangeNode) == 4);
static_assert(sizeof(DataAndTime) == 0x5E0);

// Ordering stream. It has its own type so that List<...*> gets the mangled name of an ordinary template argument.
struct OrderingStream : LinkedList<InternalPacket*> {
    void Destruct();   // 0x100457F0 ~LinkedList<InternalPacket*>
};
using InternalPacketList = CircularLinkedList<InternalPacket*>;
using InternalPacketLinkedList = LinkedList<InternalPacket*>;
using OrderingList = List<OrderingStream*>;
using SplitPacketList = List<InternalPacket*>;
using InternalPacketQueueT = Queue<InternalPacket*>;
// samp.dll has these methods of Queue<InternalPacket*> as separate functions (InternalPacketPool.cpp).
template <> inline InternalPacketQueueT* InternalPacketQueueT::Construct() { return samp::Thiscall<InternalPacketQueueT*>(0x1002E1B0, this); }
template <> inline void InternalPacketQueueT::Destruct() { samp::Thiscall<void>(0x1002E1E0, this); }
template <> inline void InternalPacketQueueT::Push(InternalPacket* const& input) { samp::Thiscall<void>(0x1002E200, this, &input); }
template <> inline void InternalPacketQueueT::ClearAndForceAllocation(int size) { samp::Thiscall<void>(0x1002E310, this, size); }
using HasReceivedPacketQueue = Queue<uint64_t>;
using DelayList = List<DataAndTime*>;
struct PluginInterface;
using PluginList = List<PluginInterface*>;
struct SplitPacketChannel;
using SplitPacketChannelPtrList = List<SplitPacketChannel*>;

int __cdecl SplitPacketIndexComp(const unsigned& key, InternalPacket* const& data);         // 0x10043530
int __cdecl RangeNodeComp(const uint16_t& a, const RangeNode& b);                           // 0x10044390
int __cdecl SplitPacketChannelComp(const uint16_t& key, SplitPacketChannel* const& data);   // 0x10044D20

// List<RangeNode<uint16_t>>: the array is made with new[] and has a cookie (RangeNode has a constructor/destructor).
struct RangeNodeList {
    RangeNode* listArray;
    unsigned list_size;
    unsigned allocation_size;

    RangeNodeList* Construct();                         // 0x10044780
    void Destruct();                                    // 0x10045A30
    RangeNode& At(unsigned position);                   // 0x10045640 operator[]
    unsigned Size();                                    // 0x10045650
    void Insert(RangeNode input);                       // 0x10045A60
    void InsertAt(RangeNode input, unsigned position);  // 0x10045B50
    void RemoveAtIndex(unsigned position);              // 0x10045C50
    void Clear(bool doNotDeallocate);                   // 0x10045C90
    void Del(unsigned num);                             // 0x100458F0 (RemoveFromEnd)
};

// OrderedList<MessageNumberType, RangeNode, RangeNodeComp>.
struct RangeOrderedList {
    RangeNodeList orderedList;

    RangeOrderedList* Construct();                                       // 0x10046A90
    void Destruct();                                                     // 0x100478C0
    unsigned GetIndexFromKey(const uint16_t& key, bool* objectExists);   // 0x10045860
    unsigned Insert(const uint16_t& key, const RangeNode& data);         // 0x10046AA0
    void RemoveAtIndex(unsigned index);                                  // 0x10046B00
    void InsertAtIndex(const RangeNode& data, unsigned index);           // 0x10046B10
    void InsertAtEnd(const RangeNode& data);                             // 0x10046B20
    void Clear();                                                        // 0x10046B30
    unsigned Size();                                                     // 0x10045660
};

// RangeList<MessageNumberType> acknowlegements.
struct RangeList {
    RangeOrderedList ranges;

    RangeList* Construct();                                                     // 0x10048600
    void Destruct();                                                            // 0x10048630
    void Clear();                                                               // 0x100475D0
    void Insert(uint16_t index);                                                // 0x100473D0
    unsigned Serialize(BitStream* in, int maxBits, bool clearSerialized);       // 0x10046800
    bool Deserialize(BitStream* in);                                            // 0x100475E0
};

// OrderedList<SplitPacketIndexType, InternalPacket*, SplitPacketIndexComp>: the pieces of one split packet.
struct SplitPacketIndexList {
    SplitPacketList orderedList;

    SplitPacketIndexList* Construct();                                          // 0x100455D0
    void Destruct();                                                            // 0x100467B0
    unsigned GetIndexFromKey(const unsigned& key, bool* objectExists);          // 0x100442E0
    unsigned Insert(const unsigned& key, InternalPacket* const& data);          // 0x100455E0
    void Clear();                                                               // 0x10045850
};

#pragma pack(push, 1)
struct SplitPacketChannel {
    int64_t lastUpdateTime;                   // +0x00
    SplitPacketIndexList splitPacketList;     // +0x08

    SplitPacketChannel* Construct();                          // 0x100471F0
    void Destruct();                                          // 0x100471E0
    SplitPacketChannel* ScalarDeletingDestructor(unsigned flags);   // 0x10047910
};
#pragma pack(pop)
static_assert(sizeof(SplitPacketChannel) == 0x14);

// OrderedList<SplitPacketIdType, SplitPacketChannel*, SplitPacketChannelComp> splitPacketChannelList.
struct SplitPacketChannelList {
    SplitPacketChannelPtrList orderedList;

    SplitPacketChannelList* Construct();                                        // 0x100456A0
    void Destruct();                                                            // 0x10046A30
    unsigned GetIndexFromKey(const uint16_t& key, bool* objectExists);          // 0x100456B0
    unsigned Insert(const uint16_t& key, SplitPacketChannel* const& data);      // 0x10045740
    SplitPacketChannel*& At(unsigned index);                                    // 0x100457A0 operator[]
    void Clear();                                                               // 0x100457B0
    unsigned Size();                                                            // 0x100457C0
    void RemoveAtIndex(unsigned index);                                         // 0x10046A80
};

#pragma pack(push, 1)
// BPlusTree<MessageNumberType, InternalPacket*, 32>::Page.
struct ResendPage {
    static constexpr int kOrder = 32;

    bool isLeaf;                          // +0x00
    int size;                             // +0x01 number of keys
    uint16_t keys[kOrder];                // +0x05
    InternalPacket* data[kOrder];         // +0x45 for a leaf
    ResendPage* next;                     // +0xC5 doubly linked list of leaves
    ResendPage* previous;                 // +0xC9
    ResendPage* children[kOrder + 1];     // +0xCD for an inner page
};
#pragma pack(pop)
static_assert(sizeof(ResendPage) == 0x151);

// BPlusTree::ReturnAction: what the parent page has to do after an insert or a delete.
struct ResendReturnAction {
    enum Action : int { NO_ACTION = 0, REPLACE_KEY1_WITH_KEY2 = 1, PUSH_KEY_TO_PARENT = 2, SET_BRANCH_KEY = 3 };
    uint16_t key1;
    uint16_t key2;
    Action action;
};
static_assert(sizeof(ResendReturnAction) == 8);

using PageQueue = Queue<ResendPage*>;
using PageList = List<ResendPage*>;

// MemoryPool<Page>: a list of free pages.
struct PagePool {
    unsigned _unk00;                // +0x00 never initialized
    PageList availablePages;        // +0x04

    PagePool* Construct();                      // 0x10045900
    void Destruct();                            // 0x10045910
    void Preallocate(unsigned countNeeded);     // 0x10045980
    ResendPage* Allocate();                     // 0x100459C0
    void Release(ResendPage* page);             // 0x100459E0
};

// BPlusTree<MessageNumberType, InternalPacket*, 32> (ReliabilityLayerBPlusTree.cpp).
struct ResendTree {
    PagePool pagePool;              // +0x00
    ResendPage* root;               // +0x10
    ResendPage* leftmostLeaf;       // +0x14

    ResendTree* Construct();                                                    // 0x10046A00
    void Destruct();                                                            // 0x10048680
    void Preallocate(unsigned countNeeded);                                     // 0x10046A20
    bool IsEmpty();                                                             // 0x10043C20
    ResendPage* GetListHead();                                                  // 0x100443C0
    unsigned Size();                                                            // 0x10045670
    void Clear();                                                               // 0x100478A0
    bool Insert(uint16_t key, InternalPacket* const& data);                     // 0x100477B0
    bool Delete(uint16_t key, InternalPacket*& out);                            // 0x100476D0

    void FreePages();                                                           // 0x10046B40
    bool GetIndexOf(uint16_t key, ResendPage* page, int* out);                  // 0x10044460
    void DeleteFromPageAtIndex(int index, ResendPage* cur);                     // 0x100443D0
    bool CanRotateLeft(ResendPage* cur, int childIndex);                        // 0x100447A0
    bool CanRotateRight(ResendPage* cur, int childIndex);                       // 0x100447D0
    void RotateRight(ResendPage* cur, int childIndex, ResendReturnAction* returnAction);   // 0x10044800
    void RotateLeft(ResendPage* cur, int childIndex, ResendReturnAction* returnAction);    // 0x100448A0
    void ShiftNodeLeft(ResendPage* cur);                                        // 0x10044BD0
    void ShiftNodeRight(ResendPage* cur);                                       // 0x10044C50
    ResendPage* InsertIntoNode(uint16_t key, InternalPacket* const& leafData, int insertionIndex, ResendPage* nodeData,
                               ResendPage* cur, ResendReturnAction* returnAction);         // 0x10045CF0
    ResendPage* InsertBranchDown(uint16_t key, InternalPacket* const& data, ResendPage* cur,
                                 ResendReturnAction* returnAction, bool* success);         // 0x10046C40
    bool FixUnderflow(int branchIndex, ResendPage* cur, uint16_t rightRootKey, ResendReturnAction* returnAction);   // 0x100460E0
    bool FindDeleteRebalance(uint16_t key, ResendPage* cur, bool* underflow, uint16_t rightRootKey,
                             ResendReturnAction* returnAction, InternalPacket*& out);      // 0x10046EC0
};
static_assert(sizeof(ResendTree) == 0x18);

#pragma pack(push, 1)
class ReliabilityLayer {
public:
    // ---- ReliabilityLayerBasics.cpp ----
    void SetEncryptionKey(const uint8_t* key) { samp::Thiscall<void>(0x10043560, this, key); }
    void SetTimeoutTime(unsigned time) { samp::Thiscall<void>(0x100435A0, this, time); }
    unsigned GetTimeoutTime() { return samp::Thiscall<unsigned>(0x100435B0, this); }
    void SendBitStream(unsigned s, PlayerID playerId, BitStream* bitStream);    // 0x100435D0
    void ApplyNetworkSimulator(double maxBPS, unsigned minPing, unsigned pingVariance) {
        samp::Thiscall<void>(0x100436E0, this, maxBPS, minPing, pingVariance);
    }
    void SetSplitMessageProgressInterval(int interval) { samp::Thiscall<void>(0x10043720, this, interval); }
    void SetUnreliableTimeout(unsigned timeoutMS) { samp::Thiscall<void>(0x10043730, this, timeoutMS); }
    int GetBitStreamHeaderLength(const InternalPacket* internalPacket);         // 0x10043780
    bool IsOlderOrderedPacket(uint16_t newPacketOrderingIndex, uint16_t waitingForPacketOrderingIndex);   // 0x100438C0
    bool IsCheater() { return samp::Thiscall<bool>(0x10043900, this); }
    bool IsDeadConnection() { return samp::Thiscall<bool>(0x10043910, this); }
    void UpdateNextActionTime();                                                // 0x10043930
    void UpdateThreadedMemory();                                                // 0x10043970
    OrderingStream* GetOrderingListAtOrderingStream(uint8_t orderingChannel);   // 0x10045410
    void InsertPacketIntoResendList(InternalPacket* internalPacket, uint64_t time, bool makeCopyOfInternalPacket,
                                    bool firstResend);                          // 0x10045430
    void SetPing(unsigned i) { samp::Thiscall<void>(0x100454C0, this, i); }
    void InitializeVariables();                                                 // 0x10047040
    void AddToOrderingList(InternalPacket* internalPacket);                     // 0x10047200
    bool IsDataWaiting() { return samp::Thiscall<bool>(0x10046570, this); }
    bool AreAcksWaiting() { return samp::Thiscall<bool>(0x10046610, this); }
    unsigned GetResendListDataSize();                                           // 0x10046790
    void FreeMemory(bool freeAllImmediately);                                   // 0x10049A80
    void Reset(bool resetVariables) { samp::Thiscall<void>(0x10049BB0, this, resetVariables); }

    // ---- ReliabilityLayer.cpp ----
    ReliabilityLayer* Construct() { return samp::Thiscall<ReliabilityLayer*>(0x100486D0, this); }
    void Destruct() { samp::Thiscall<void>(0x10049AB0, this); }
    void FreeThreadSafeMemory();                                                // 0x100487E0
    int Receive(uint8_t** data) { return samp::Thiscall<int>(0x10044D70, this, data); }
    bool Send(const uint8_t* data, int bitLength, int priority, int reliability, uint8_t orderingChannel,
              bool makeDataCopy, int MTUSize, int64_t currentTime) {
        return samp::Thiscall<bool>(0x100463C0, this, data, bitLength, priority, reliability, orderingChannel, makeDataCopy, MTUSize, currentTime);
    }
    RakNetStatisticsStruct* GetStatistics(bool skipResendList) {
        return samp::Thiscall<RakNetStatisticsStruct*>(0x10047290, this, skipResendList);
    }
    void Update(unsigned s, PlayerID playerId, int MTUSize, int64_t time, PluginList* messageHandlerList) {
        samp::Thiscall<void>(0x100493A0, this, s, playerId, MTUSize, time, messageHandlerList);
    }
    bool HandleSocketReceiveFromConnectedPlayer(const char* buffer, int length, PlayerID playerId,
                                                PluginList* messageHandlerList, int MTUSize, bool* shouldBanPeer) {
        return samp::Thiscall<bool>(0x10048B10, this, buffer, length, playerId, messageHandlerList, MTUSize, shouldBanPeer);
    }
    unsigned GenerateDatagram(BitStream* output, int MTUSize, bool* reliableDataSent, int64_t time, PlayerID playerId,
                              PluginList* messageHandlerList);                  // 0x10047930
    int WriteToBitStreamFromInternalPacket(BitStream* bitStream, const InternalPacket* internalPacket);      // 0x10044DF0
    InternalPacket* CreateInternalPacketFromBitStream(BitStream* bitStream, int64_t time);                   // 0x10044F10
    void SplitPacket(InternalPacket* internalPacket, int MTUSize);              // 0x100450C0
    InternalPacket* CreateInternalPacketCopy(InternalPacket* original, int dataByteOffset, int dataByteLength, int64_t time);   // 0x10045370
    unsigned RemovePacketFromResendList(uint16_t messageNumber, int64_t time);  // 0x10047F70
    void SendAcknowledgementPacket(uint16_t messageNumber, int64_t time);       // 0x10047FC0
    void InsertIntoSplitPacketList(InternalPacket* internalPacket, int64_t time);                            // 0x10047FE0
    InternalPacket* BuildPacketFromSplitPacketList(uint16_t splitPacketId, int64_t time);                    // 0x10048200
    void DeleteOldUnreliableSplitPackets(int64_t time);                         // 0x100484B0

    OrderingList orderingList;                          // +0x000
    InternalPacketQueueT outputQueue;                   // +0x00C
    RangeList acknowlegements;                          // +0x01C
    int64_t nextAckTime;                                // +0x028 acknowledgements are sent once time > nextAckTime
    int splitMessageProgressInterval;                   // +0x030
    int64_t unreliableTimeout;                          // +0x034 microseconds
    ResendTree resendList;                              // +0x03C BPlusTree<uint16_t, InternalPacket*, 32>
    InternalPacketQueueT resendQueue;                   // +0x054
    InternalPacketQueueT sendPacketSet[4];              // +0x064 by PacketPriority
    SplitPacketChannelList splitPacketChannelList;      // +0x0A4
    uint16_t messageNumber;                             // +0x0B0
    int64_t lastAckTime;                                // +0x0B2
    uint8_t updateBitStream[0x111];                     // +0x0BA BitStream
    uint16_t waitingForOrderedPacketWriteIndex[32];     // +0x1CB
    uint16_t waitingForSequencedPacketWriteIndex[32];   // +0x20B
    uint16_t waitingForOrderedPacketReadIndex[32];      // +0x24B
    uint16_t waitingForSequencedPacketReadIndex[32];    // +0x28B
    bool deadConnection;                                // +0x2CB
    bool cheater;                                       // +0x2CC
    unsigned ping;                                      // +0x2CD
    uint16_t splitPacketId;                             // +0x2D1
    unsigned timeoutTime;                               // +0x2D3
    unsigned _unk2D7;                                   // +0x2D7
    uint8_t statistics[0x128];                          // +0x2DB RakNetStatisticsStruct
    int reliabilityWriteBits;                           // +0x403 width of the reliability field (4)
    HasReceivedPacketQueue hasReceivedPacketQueue;      // +0x407
    uint16_t receivedPacketsBaseIndex;                  // +0x417
    bool resetReceivedPackets;                          // +0x419
    int64_t lastUpdateTime;                             // +0x41A microseconds
    int64_t histogramEndTime;                           // +0x422
    int64_t histogramStartTime;                         // +0x42A
    unsigned histogramMarker;                           // +0x432 number of the current histogram (0xFFFFFFFF is skipped)
    unsigned noPacketLossIncreases;                     // +0x436 how many histograms in a row had no losses
    unsigned histogramResendCount;                      // +0x43A packets lost (resent) during this histogram
    unsigned histogramAckCount;                         // +0x43E packets acknowledged during this histogram
    double histogramPlateau;                            // +0x442 the rate at which nothing was lost
    double histogramCeiling;                            // +0x44A the rate at which losses began; 0 if unknown
    double currentBandwidth;                            // +0x452
    double availableBandwidth;                           // +0x45A
    bool bandwidthExceeded;                             // +0x462
    DataBlockEncryptor encryptor;                       // +0x463
    unsigned sendPacketCount;                           // +0x6C5
    unsigned receivePacketCount;                        // +0x6C9
    int64_t ackTimeIncrement;                           // +0x6CD microseconds
    bool freeThreadedMemoryOnNextUpdate;                // +0x6D5
    DelayList delayList;                                // +0x6D6
    double maxSendBPS;                                  // +0x6E2
    unsigned minExtraPing;                              // +0x6EA
    unsigned extraPingVariance;                         // +0x6EE
    InternalPacketPool internalPacketPool;              // +0x6F2

    // The RakNetStatisticsStruct fields this code uses.
    template <class T>
    T& Stat(unsigned offset) { return *reinterpret_cast<T*>(statistics + offset); }
    static constexpr unsigned kStatMessageSendBuffer = 0x00;      // unsigned[4]
    static constexpr unsigned kStatMessagesSent = 0x10;           // unsigned[4]
    static constexpr unsigned kStatReliableMessagesSent = 0x20;   // unsigned[4]
    static constexpr unsigned kStatMessageDataBitsSent = 0x30;    // uint64[4]
    static constexpr unsigned kStatMessageTotalBitsSent = 0x50;   // uint64[4]
    static constexpr unsigned kStatAcksSent = 0x74;               // unsigned
    static constexpr unsigned kStatAcksPending = 0x78;            // unsigned
    static constexpr unsigned kStatAckBitsSent = 0x7C;            // uint64
    static constexpr unsigned kStatPacketsWithResends = 0x84;     // unsigned
    static constexpr unsigned kStatMessageResends = 0x88;         // unsigned
    static constexpr unsigned kStatResendDataBits = 0x8C;         // uint64
    static constexpr unsigned kStatResendTotalBits = 0x94;        // uint64
    static constexpr unsigned kStatMessagesOnResendQueue = 0x9C;  // unsigned
    static constexpr unsigned kStatMessagesUnsplit = 0xA0;        // unsigned
    static constexpr unsigned kStatMessagesSplit = 0xA4;          // unsigned
    static constexpr unsigned kStatTotalSplits = 0xA8;            // unsigned
    static constexpr unsigned kStatPacketsSent = 0xAC;            // unsigned
    static constexpr unsigned kStatEncryptionBitsSent = 0xB0;     // uint64
    static constexpr unsigned kStatTotalBitsSent = 0xB8;          // uint64
    static constexpr unsigned kStatSequencedOutOfOrder = 0xC0;    // unsigned
    static constexpr unsigned kStatSequencedInOrder = 0xC4;       // unsigned
    static constexpr unsigned kStatOrderedOutOfOrder = 0xC8;      // unsigned
    static constexpr unsigned kStatOrderedInOrder = 0xCC;         // unsigned
    static constexpr unsigned kStatPacketsReceived = 0xD0;        // unsigned
    static constexpr unsigned kStatPacketsWithBadCRC = 0xD4;      // unsigned
    static constexpr unsigned kStatBitsReceived = 0xD8;           // uint64
    static constexpr unsigned kStatBitsWithBadCRC = 0xE0;         // uint64
    static constexpr unsigned kStatAcksReceived = 0xE8;           // unsigned
    static constexpr unsigned kStatDuplicateAcks = 0xEC;          // unsigned
    static constexpr unsigned kStatMessagesReceived = 0xF0;       // unsigned
    static constexpr unsigned kStatDuplicateMessages = 0xF8;      // unsigned
    static constexpr unsigned kStatMessagesWaitingReassembly = 0xFC;   // unsigned
    static constexpr unsigned kStatOutputQueueSize = 0x100;       // unsigned
    static constexpr unsigned kStatBitsPerSecond = 0x104;         // double
    static constexpr unsigned kStatConnectionStartTime = 0x10C;   // unsigned
    static constexpr unsigned kStatReceiveWindowStart = 0x110;    // unsigned, milliseconds
    static constexpr unsigned kStatReceivedThisSecond = 0x114;    // unsigned
    static constexpr unsigned kStatReceivedLastSecond = 0x118;    // unsigned
    static constexpr unsigned kStatAckedMessages = 0x120;         // unsigned

    // Implementations of the methods above that are called through their original addresses.
    void SetEncryptionKeyImpl(const uint8_t* key);
    void SetTimeoutTimeImpl(unsigned time);
    unsigned GetTimeoutTimeImpl();
    void ApplyNetworkSimulatorImpl(double maxBPS, unsigned minPing, unsigned pingVariance);
    void SetSplitMessageProgressIntervalImpl(int interval);
    void SetUnreliableTimeoutImpl(unsigned timeoutMS);
    bool IsCheaterImpl();
    bool IsDeadConnectionImpl();
    int ReceiveImpl(uint8_t** data);
    void SetPingImpl(unsigned i);
    bool SendImpl(const uint8_t* data, int bitLength, int priority, int reliability, uint8_t orderingChannel, bool makeDataCopy,
                  int MTUSize, int64_t currentTime);
    bool IsDataWaitingImpl();
    bool AreAcksWaitingImpl();
    void* GetStatisticsImpl(bool skipResendList);
    ReliabilityLayer* ConstructImpl();
    bool HandleSocketReceiveFromConnectedPlayerImpl(const char* buffer, int length, PlayerID playerId,
                                                    PluginList* messageHandlerList, int MTUSize, bool* shouldBanPeer);
    void UpdateImpl(unsigned s, PlayerID playerId, int MTUSize, int64_t time, PluginList* messageHandlerList);
    void DestructImpl();
    void ResetImpl(bool resetVariables);
};
#pragma pack(pop)
static_assert(sizeof(ReliabilityLayer) == 0x702);
namespace orig {
inline int RangeNodeComp(const uint16_t& a, const RangeNode& b) { return samp::Cdecl<int>(0x10044390, &a, &b); }
}
} // namespace raknet
