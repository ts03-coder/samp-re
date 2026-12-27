// RakNet ReliabilityLayer: the containers behind ReliabilityLayer's fields:
// RangeList<MessageNumberType> acknowlegements (+0x1C) with its OrderedList/List<RangeNode>, OrderedList splitPacketChannelList
// (+0xA4), SplitPacketChannel with its OrderedList<SplitPacketIndexType, InternalPacket*>, comparators, CircularLinkedList/
// LinkedList for orderingList, and IsDataWaiting/AreAcksWaiting/GetResendListDataSize.
// Dead code, not rebuilt: 0x10044180 RangeNode(min, max), 0x100442D0, 0x10044370, 0x10044380, 0x10044500,
// 0x10044610, 0x10044790, 0x10044B50–0x10044B80, 0x10045520, 0x10045590, 0x100463A0, 0x100467A0.
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "BitStream.h"
#include "ReliabilityLayer.h"

using raknet::InternalPacket;
using raknet::RangeList;
using raknet::RangeNode;
using raknet::RangeNodeList;
using raknet::RangeOrderedList;
using raknet::SplitPacketChannel;
using raknet::SplitPacketChannelList;
using raknet::SplitPacketIndexList;

namespace {
// new RangeNode[count] / delete[]: a cookie with the count before the array, `eh vector constructor/destructor iterator`.
RangeNode* NewRangeNodeArray(unsigned count) {
    auto* block = static_cast<unsigned*>(samp::crt::New(count * sizeof(RangeNode) + sizeof(unsigned)));
    if (!block) return nullptr;
    *block = count;
    samp::Stdcall<void>(0x100C890F, block + 1, sizeof(RangeNode), count, samp::VA(0x10044160), samp::VA(0x10044170));
    return reinterpret_cast<RangeNode*>(block + 1);
}
void DeleteRangeNodeArray(RangeNode* array) {
    if (!array) return;
    unsigned* block = reinterpret_cast<unsigned*>(array) - 1;
    samp::Stdcall<void>(0x100C88AF, array, sizeof(RangeNode), *block, samp::VA(0x10044170));
    samp::crt::Delete(block);
}
// The List<RangeNode> array grows to 16, then doubles.
void GrowRangeNodeList(RangeNodeList* list) {
    if (list->allocation_size == 0) list->allocation_size = 16;
    else list->allocation_size *= 2;
    RangeNode* new_array = NewRangeNodeArray(list->allocation_size);
    memcpy(new_array, list->listArray, list->list_size * sizeof(RangeNode));
    DeleteRangeNodeArray(list->listArray);
    list->listArray = new_array;
}
} // namespace

// ---------------- comparators ----------------
// 0x10043530
int __cdecl raknet::SplitPacketIndexComp(const unsigned& key, InternalPacket* const& data) {
    if (key < data->splitPacketIndex) return -1;
    return key != data->splitPacketIndex ? 1 : 0;
}
// 0x10044390
int __cdecl raknet::RangeNodeComp(const uint16_t& a, const RangeNode& b) {
    if (a < b.minIndex) return -1;
    return a != b.minIndex ? 1 : 0;
}
// 0x10044D20: the channel key comes from the first piece of the packet.
int __cdecl raknet::SplitPacketChannelComp(const uint16_t& key, SplitPacketChannel* const& data) {
    raknet::SplitPacketList& parts = data->splitPacketList.orderedList;
    if (key < parts.At(0)->splitPacketId) return -1;
    return key != parts.At(0)->splitPacketId ? 1 : 0;
}

// ---------------- List<RangeNode> ----------------
// 0x10044780
RangeNodeList* raknet::RangeNodeList::Construct() {
    allocation_size = 0;
    listArray = nullptr;
    list_size = 0;
    return this;
}
// 0x10045A30
void raknet::RangeNodeList::Destruct() {
    if (allocation_size > 0) DeleteRangeNodeArray(listArray);
}
// 0x10045640
RangeNode& raknet::RangeNodeList::At(unsigned position) { return listArray[position]; }
// 0x10045650
unsigned raknet::RangeNodeList::Size() { return list_size; }
// 0x10045A60
void raknet::RangeNodeList::Insert(RangeNode input) {
    if (list_size == allocation_size) GrowRangeNodeList(this);
    listArray[list_size] = input;
    list_size++;
}
// 0x10045B50
void raknet::RangeNodeList::InsertAt(RangeNode input, unsigned position) {
    if (list_size == allocation_size) GrowRangeNodeList(this);
    memmove(listArray + position + 1, listArray + position, (list_size - position) * sizeof(RangeNode));
    listArray[position] = input;
    list_size++;
}
// 0x10045C50
void raknet::RangeNodeList::RemoveAtIndex(unsigned position) {
    if (position < list_size) {
        memmove(listArray + position, listArray + position + 1, (list_size - 1 - position) * sizeof(RangeNode));
        list_size--;
    }
}
// 0x10045C90
void raknet::RangeNodeList::Clear(bool doNotDeallocate) {
    if (allocation_size == 0) return;
    if (allocation_size > 512 && doNotDeallocate == false) {
        DeleteRangeNodeArray(listArray);
        allocation_size = 0;
        listArray = nullptr;
    }
    list_size = 0;
}
// 0x100458F0
void raknet::RangeNodeList::Del(unsigned num) { list_size -= num; }

// ---------------- OrderedList<uint16_t, RangeNode, RangeNodeComp> ----------------
// 0x10046A90
RangeOrderedList* raknet::RangeOrderedList::Construct() {
    RangeNodeList& list = orderedList;
    list.Construct();
    return this;
}
// 0x100478C0
void raknet::RangeOrderedList::Destruct() {
    RangeNodeList& list = orderedList;
    Clear();
    list.Destruct();
}
// 0x10045860: binary search. If the key is missing, returns the position to insert at.
unsigned raknet::RangeOrderedList::GetIndexFromKey(const uint16_t& key, bool* objectExists) {
    RangeNodeList& list = orderedList;
    if (list.Size() == 0) {
        *objectExists = false;
        return 0;
    }
    int upperBound = static_cast<int>(list.Size()) - 1;
    int lowerBound = 0;
    int index = static_cast<int>(list.Size()) / 2;
    while (true) {
        const int res = raknet::RangeNodeComp(key, list.listArray[index]);
        if (res == 0) {
            *objectExists = true;
            return index;
        }
        if (res < 0) upperBound = index - 1;
        else lowerBound = index + 1;
        index = lowerBound + (upperBound - lowerBound) / 2;
        if (lowerBound > upperBound) {
            *objectExists = false;
            return lowerBound;
        }
    }
}
// 0x10046AA0
unsigned raknet::RangeOrderedList::Insert(const uint16_t& key, const RangeNode& data) {
    RangeNodeList& list = orderedList;
    bool objectExists;
    const unsigned index = GetIndexFromKey(key, &objectExists);
    if (objectExists) return 0xFFFFFFFF;
    if (index >= list.list_size) {
        list.Insert(data);
        return list.list_size - 1;
    }
    list.InsertAt(data, index);
    return index;
}
// 0x10046B00
void raknet::RangeOrderedList::RemoveAtIndex(unsigned index) {
    RangeNodeList& list = orderedList;
    list.RemoveAtIndex(index);
}
// 0x10046B10
void raknet::RangeOrderedList::InsertAtIndex(const RangeNode& data, unsigned index) {
    RangeNodeList& list = orderedList;
    list.InsertAt(data, index);
}
// 0x10046B20
void raknet::RangeOrderedList::InsertAtEnd(const RangeNode& data) {
    RangeNodeList& list = orderedList;
    list.Insert(data);
}
// 0x10046B30
void raknet::RangeOrderedList::Clear() {
    RangeNodeList& list = orderedList;
    list.Clear(false);
}
// 0x10045660
unsigned raknet::RangeOrderedList::Size() {
    RangeNodeList& list = orderedList;
    return list.Size();
}

// ---------------- RangeList<uint16_t> ----------------
// 0x10048600: calling RangeNodeComp here only makes the compiler instantiate the comparator (RakNet does the same).
RangeList* raknet::RangeList::Construct() {
    RangeOrderedList& ordered = ranges;
    ordered.Construct();
    uint16_t zero = 0;
    RangeNode foo;
    samp::Cdecl<int>(0x10044390, &zero, &foo);   // RangeNodeComp(0, foo)
    return this;
}
// 0x10048630
void raknet::RangeList::Destruct() {
    RangeOrderedList& ordered = ranges;
    Clear();
    ordered.Destruct();
}
// 0x100475D0
void raknet::RangeList::Clear() {
    RangeOrderedList& ordered = ranges;
    ordered.Clear();
}

// 0x100473D0: adds a number, merging neighboring ranges.
void raknet::RangeList::Insert(uint16_t index) {
    RangeNodeList& list = ranges.orderedList;
    RangeOrderedList& ordered = ranges;
    if (list.Size() == 0) {
        const RangeNode node{index, index};
        ordered.Insert(index, node);
        return;
    }
    bool objectExists;
    const unsigned insertionIndex = ordered.GetIndexFromKey(index, &objectExists);
    if (insertionIndex == list.Size()) {
        if (index == list.At(insertionIndex - 1).maxIndex + 1) {
            list.At(insertionIndex - 1).maxIndex++;
        } else if (index > list.At(insertionIndex - 1).maxIndex + 1) {
            const RangeNode node{index, index};
            ordered.Insert(index, node);
        }
        return;
    }
    if (index < list.At(insertionIndex).minIndex - 1) {
        const RangeNode node{index, index};
        ordered.InsertAtIndex(node, insertionIndex);
        return;
    }
    if (index == list.At(insertionIndex).minIndex - 1) {
        list.At(insertionIndex).minIndex--;
        if (insertionIndex > 0 &&
            list.At(insertionIndex - 1).maxIndex + 1 == list.At(insertionIndex).minIndex) {
            list.At(insertionIndex - 1).maxIndex = list.At(insertionIndex).maxIndex;
            ordered.RemoveAtIndex(insertionIndex);
        }
        return;
    }
    if (index >= list.At(insertionIndex).minIndex && index <= list.At(insertionIndex).maxIndex)
        return;   // already there
    if (index == list.At(insertionIndex).maxIndex + 1) {
        list.At(insertionIndex).maxIndex++;
        if (insertionIndex < list.Size() - 1 &&
            list.At(insertionIndex + 1).minIndex == list.At(insertionIndex).maxIndex + 1) {
            list.At(insertionIndex + 1).minIndex = list.At(insertionIndex).minIndex;
            ordered.RemoveAtIndex(insertionIndex);
        }
    }
}

// 0x10046800: writes as many ranges as fit in maxBits and returns the number of bits written.
unsigned raknet::RangeList::Serialize(BitStream* in, int maxBits, bool clearSerialized) {
    RangeNodeList& list = ranges.orderedList;
    BitStream tempBS;
    int bitsWritten = 0;
    unsigned short countWritten = 0;
    for (unsigned i = 0; i < list.Size(); i++) {
        if (16 + bitsWritten + 32 + 1 > maxBits) break;
        if (list.At(i).minIndex == list.At(i).maxIndex) tempBS.Write1();
        else tempBS.Write0();
        tempBS.Write(list.At(i).minIndex);
        bitsWritten += 16 + 1;
        if (list.At(i).minIndex != list.At(i).maxIndex) {
            tempBS.Write(list.At(i).maxIndex);
            bitsWritten += 16;
        }
        countWritten++;
    }
    const int before = in->GetNumberOfBitsUsed();
    in->WriteCompressed(reinterpret_cast<const uint8_t*>(&countWritten), 16, true);
    bitsWritten += in->GetNumberOfBitsUsed() - before;
    in->WriteFrom(&tempBS, tempBS.GetNumberOfBitsUsed());
    if (clearSerialized && countWritten) {
        const unsigned rangeSize = list.Size();
        for (unsigned i = 0; i < rangeSize - countWritten; i++)
            list.At(i) = list.At(i + countWritten);
        list.Del(countWritten);
    }
    return bitsWritten;
}

// ---------------- OrderedList<SplitPacketIndexType, InternalPacket*> ----------------
// 0x100455D0
SplitPacketIndexList* raknet::SplitPacketIndexList::Construct() {
    raknet::SplitPacketList& list = orderedList;
    list.Construct();
    return this;
}
// 0x100467B0
void raknet::SplitPacketIndexList::Destruct() {
    raknet::SplitPacketList& list = orderedList;
    Clear();
    list.Destruct();
}
// 0x100442E0
unsigned raknet::SplitPacketIndexList::GetIndexFromKey(const unsigned& key, bool* objectExists) {
    raknet::SplitPacketList& list = orderedList;
    if (list.Size() == 0) {
        *objectExists = false;
        return 0;
    }
    int upperBound = static_cast<int>(list.Size()) - 1;
    int lowerBound = 0;
    int index = static_cast<int>(list.Size()) / 2;
    while (true) {
        const int res = raknet::SplitPacketIndexComp(key, list.listArray[index]);
        if (res == 0) {
            *objectExists = true;
            return index;
        }
        if (res < 0) upperBound = index - 1;
        else lowerBound = index + 1;
        index = lowerBound + (upperBound - lowerBound) / 2;
        if (lowerBound > upperBound) {
            *objectExists = false;
            return lowerBound;
        }
    }
}
// 0x100455E0
unsigned raknet::SplitPacketIndexList::Insert(const unsigned& key, InternalPacket* const& data) {
    raknet::SplitPacketList& list = orderedList;
    bool objectExists;
    const unsigned index = GetIndexFromKey(key, &objectExists);
    if (objectExists) return 0xFFFFFFFF;
    if (index >= list.list_size) {
        list.Insert(data);
        return list.list_size - 1;
    }
    list.InsertAt(data, index);
    return index;
}
// 0x10045850
void raknet::SplitPacketIndexList::Clear() {
    raknet::SplitPacketList& list = orderedList;
    list.Clear(false);
}

// ---------------- SplitPacketChannel ----------------
// 0x100471F0
SplitPacketChannel* raknet::SplitPacketChannel::Construct() {
    SplitPacketIndexList& list = splitPacketList;
    list.Construct();
    return this;
}
// 0x100471E0
void raknet::SplitPacketChannel::Destruct() {
    SplitPacketIndexList& list = splitPacketList;
    list.Destruct();
}
// 0x10047910
SplitPacketChannel* raknet::SplitPacketChannel::ScalarDeletingDestructor(unsigned flags) {
    Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

// ---------------- OrderedList<SplitPacketIdType, SplitPacketChannel*> ----------------
// 0x100456A0
SplitPacketChannelList* raknet::SplitPacketChannelList::Construct() {
    raknet::SplitPacketChannelPtrList& list = orderedList;
    list.Construct();
    return this;
}
// 0x10046A30
void raknet::SplitPacketChannelList::Destruct() {
    raknet::SplitPacketChannelPtrList& list = orderedList;
    Clear();
    list.Destruct();
}
// 0x100456B0
unsigned raknet::SplitPacketChannelList::GetIndexFromKey(const uint16_t& key, bool* objectExists) {
    raknet::SplitPacketChannelPtrList& list = orderedList;
    if (list.Size() == 0) {
        *objectExists = false;
        return 0;
    }
    int upperBound = static_cast<int>(list.Size()) - 1;
    int lowerBound = 0;
    int index = static_cast<int>(list.Size()) / 2;
    while (true) {
        const int res = raknet::SplitPacketChannelComp(key, list.listArray[index]);
        if (res == 0) {
            *objectExists = true;
            return index;
        }
        if (res < 0) upperBound = index - 1;
        else lowerBound = index + 1;
        index = lowerBound + (upperBound - lowerBound) / 2;
        if (lowerBound > upperBound) {
            *objectExists = false;
            return lowerBound;
        }
    }
}
// 0x10045740
unsigned raknet::SplitPacketChannelList::Insert(const uint16_t& key, SplitPacketChannel* const& data) {
    raknet::SplitPacketChannelPtrList& list = orderedList;
    bool objectExists;
    const unsigned index = GetIndexFromKey(key, &objectExists);
    if (objectExists) return 0xFFFFFFFF;
    if (index >= list.list_size) {
        list.Insert(data);
        return list.list_size - 1;
    }
    list.InsertAt(data, index);
    return index;
}
// 0x100457A0
SplitPacketChannel*& SplitPacketChannelList::At(unsigned index) { return orderedList.listArray[index]; }
// 0x100457B0
void raknet::SplitPacketChannelList::Clear() {
    raknet::SplitPacketChannelPtrList& list = orderedList;
    list.Clear(false);
}
// 0x100457C0
unsigned raknet::SplitPacketChannelList::Size() {
    raknet::SplitPacketChannelPtrList& list = orderedList;
    return list.list_size;
}
// 0x10046A80
void raknet::SplitPacketChannelList::RemoveAtIndex(unsigned index) {
    raknet::SplitPacketChannelPtrList& list = orderedList;
    list.RemoveAtIndex(index);
}

// ---------------- LinkedList<InternalPacket*> ----------------
// 0x100457F0 is ~LinkedList: Clear, then ~CircularLinkedList (which calls Clear as well).
void raknet::OrderingStream::Destruct() {
    raknet::InternalPacketList& base = *this;
    base.Clear();
    base.Destruct();
}

// ---------------- ReliabilityLayer ----------------
// 0x10046570
bool raknet::ReliabilityLayer::IsDataWaiting() {
    for (unsigned i = 0; i < 4; i++)
        if (sendPacketSet[i].Size() > 0) return true;
    raknet::ResendTree& tree = resendList;
    return acknowlegements.ranges.Size() > 0 || tree.IsEmpty() == false || outputQueue.Size() > 0 ||
           orderingList.Size() > 0 || splitPacketChannelList.Size() > 0;
}
// 0x10046610
bool raknet::ReliabilityLayer::AreAcksWaiting() { return acknowlegements.ranges.Size() > 0; }
// 0x10046790
unsigned raknet::ReliabilityLayer::GetResendListDataSize() {
    raknet::ResendTree& tree = resendList;
    return tree.Size();
}

void InjectReliabilityLayerListsHooks() {
    RH_FN("SplitPacketIndexComp", 0x10043530, &raknet::SplitPacketIndexComp);
    RH_FN("RangeNodeComp", 0x10044390, &raknet::RangeNodeComp);
    RH_FN("SplitPacketChannelComp", 0x10044D20, &raknet::SplitPacketChannelComp);

    RH_METHOD("RangeNode::RangeNode", 0x10044160, &raknet::RangeNode::Construct);
    RH_METHOD("RangeNode::~RangeNode", 0x10044170, &raknet::RangeNode::Destruct);
    RH_METHOD("List<RangeNode>::List", 0x10044780, &raknet::RangeNodeList::Construct);
    RH_METHOD("List<RangeNode>::~List", 0x10045A30, &raknet::RangeNodeList::Destruct);
    RH_METHOD("List<RangeNode>::operator[]", 0x10045640, &raknet::RangeNodeList::At);
    RH_METHOD("List<RangeNode>::Size", 0x10045650, &raknet::RangeNodeList::Size);
    RH_METHOD("List<RangeNode>::Insert", 0x10045A60, &raknet::RangeNodeList::Insert);
    RH_METHOD("List<RangeNode>::Insert(position)", 0x10045B50, &raknet::RangeNodeList::InsertAt);
    RH_METHOD("List<RangeNode>::RemoveAtIndex", 0x10045C50, &raknet::RangeNodeList::RemoveAtIndex);
    RH_METHOD("List<RangeNode>::Clear", 0x10045C90, &raknet::RangeNodeList::Clear);
    RH_METHOD("List<RangeNode>::Del", 0x100458F0, &raknet::RangeNodeList::Del);

    RH_METHOD("OrderedList<RangeNode>::OrderedList", 0x10046A90, &raknet::RangeOrderedList::Construct);
    RH_METHOD("OrderedList<RangeNode>::~OrderedList", 0x100478C0, &raknet::RangeOrderedList::Destruct);
    RH_METHOD("OrderedList<RangeNode>::GetIndexFromKey", 0x10045860, &raknet::RangeOrderedList::GetIndexFromKey);
    RH_METHOD("OrderedList<RangeNode>::Insert", 0x10046AA0, &raknet::RangeOrderedList::Insert);
    RH_METHOD("OrderedList<RangeNode>::RemoveAtIndex", 0x10046B00, &raknet::RangeOrderedList::RemoveAtIndex);
    RH_METHOD("OrderedList<RangeNode>::InsertAtIndex", 0x10046B10, &raknet::RangeOrderedList::InsertAtIndex);
    RH_METHOD("OrderedList<RangeNode>::InsertAtEnd", 0x10046B20, &raknet::RangeOrderedList::InsertAtEnd);
    RH_METHOD("OrderedList<RangeNode>::Clear", 0x10046B30, &raknet::RangeOrderedList::Clear);
    RH_METHOD("OrderedList<RangeNode>::Size", 0x10045660, &raknet::RangeOrderedList::Size);

    RH_METHOD("RangeList::RangeList", 0x10048600, &raknet::RangeList::Construct);
    RH_METHOD("RangeList::~RangeList", 0x10048630, &raknet::RangeList::Destruct);
    RH_METHOD("RangeList::Clear", 0x100475D0, &raknet::RangeList::Clear);
    RH_METHOD("RangeList::Insert", 0x100473D0, &raknet::RangeList::Insert);
    RH_METHOD("RangeList::Serialize", 0x10046800, &raknet::RangeList::Serialize);

    RH_METHOD("List<InternalPacket*>::List", 0x100441A0, &raknet::SplitPacketList::Construct);
    RH_METHOD("List<InternalPacket*>::~List", 0x100441B0, &raknet::SplitPacketList::Destruct);
    RH_METHOD("List<InternalPacket*>::Insert", 0x100441D0, &raknet::SplitPacketList::Insert);
    RH_METHOD("List<InternalPacket*>::Insert(position)", 0x10044240, &raknet::SplitPacketList::InsertAt);
    RH_METHOD("List<InternalPacket*>::Clear", 0x10044740, &raknet::SplitPacketList::Clear);
    RH_METHOD("OrderedList<InternalPacket*>::OrderedList", 0x100455D0, &raknet::SplitPacketIndexList::Construct);
    RH_METHOD("OrderedList<InternalPacket*>::~OrderedList", 0x100467B0, &raknet::SplitPacketIndexList::Destruct);
    RH_METHOD("OrderedList<InternalPacket*>::GetIndexFromKey", 0x100442E0, &raknet::SplitPacketIndexList::GetIndexFromKey);
    RH_METHOD("OrderedList<InternalPacket*>::Insert", 0x100455E0, &raknet::SplitPacketIndexList::Insert);
    RH_METHOD("OrderedList<InternalPacket*>::Clear", 0x10045850, &raknet::SplitPacketIndexList::Clear);
    RH_METHOD("SplitPacketChannel::SplitPacketChannel", 0x100471F0, &raknet::SplitPacketChannel::Construct);
    RH_METHOD("SplitPacketChannel::~SplitPacketChannel", 0x100471E0, &raknet::SplitPacketChannel::Destruct);
    RH_METHOD("SplitPacketChannel::`scalar deleting destructor'", 0x10047910, &raknet::SplitPacketChannel::ScalarDeletingDestructor);

    RH_METHOD("List<SplitPacketChannel*>::List", 0x100444D0, &raknet::SplitPacketChannelPtrList::Construct);
    RH_METHOD("List<SplitPacketChannel*>::~List", 0x100444E0, &raknet::SplitPacketChannelPtrList::Destruct);
    RH_METHOD("List<SplitPacketChannel*>::Insert", 0x10044510, &raknet::SplitPacketChannelPtrList::Insert);
    RH_METHOD("List<SplitPacketChannel*>::Insert(position)", 0x10044580, &raknet::SplitPacketChannelPtrList::InsertAt);
    RH_METHOD("List<SplitPacketChannel*>::Clear", 0x10044620, &raknet::SplitPacketChannelPtrList::Clear);
    RH_METHOD("List<SplitPacketChannel*>::RemoveAtIndex", 0x100459F0, &raknet::SplitPacketChannelPtrList::RemoveAtIndex);
    RH_METHOD("OrderedList<SplitPacketChannel*>::OrderedList", 0x100456A0, &raknet::SplitPacketChannelList::Construct);
    RH_METHOD("OrderedList<SplitPacketChannel*>::~OrderedList", 0x10046A30, &raknet::SplitPacketChannelList::Destruct);
    RH_METHOD("OrderedList<SplitPacketChannel*>::GetIndexFromKey", 0x100456B0, &raknet::SplitPacketChannelList::GetIndexFromKey);
    RH_METHOD("OrderedList<SplitPacketChannel*>::Insert", 0x10045740, &raknet::SplitPacketChannelList::Insert);
    RH_METHOD("OrderedList<SplitPacketChannel*>::operator[]", 0x100457A0, &raknet::SplitPacketChannelList::At);
    RH_METHOD("OrderedList<SplitPacketChannel*>::Clear", 0x100457B0, &raknet::SplitPacketChannelList::Clear);
    RH_METHOD("OrderedList<SplitPacketChannel*>::Size", 0x100457C0, &raknet::SplitPacketChannelList::Size);
    RH_METHOD("OrderedList<SplitPacketChannel*>::RemoveAtIndex", 0x10046A80, &raknet::SplitPacketChannelList::RemoveAtIndex);

    RH_METHOD("CircularLinkedList<InternalPacket*>::Del", 0x10044660, &raknet::InternalPacketList::Del);
    RH_METHOD("CircularLinkedList<InternalPacket*>::Clear", 0x100446D0, &raknet::InternalPacketList::Clear);
    RH_METHOD("CircularLinkedList<InternalPacket*>::~CircularLinkedList", 0x100457D0, &raknet::InternalPacketList::Destruct);
    RH_METHOD("CircularLinkedList<InternalPacket*>::Pop", 0x100457E0, &raknet::InternalPacketList::Pop);
    RH_METHOD("LinkedList<InternalPacket*>::operator++", 0x10044720, &raknet::InternalPacketLinkedList::Increment);
    RH_METHOD("LinkedList<InternalPacket*>::operator++(int)", 0x10045840, &raknet::InternalPacketLinkedList::PostIncrement);
    RH_METHOD("LinkedList<InternalPacket*>::~LinkedList", 0x100457F0, &raknet::OrderingStream::Destruct);

    RH_METHOD("ReliabilityLayer::IsDataWaiting", 0x10046570, &raknet::ReliabilityLayer::IsDataWaiting);
    RH_METHOD("ReliabilityLayer::AreAcksWaiting", 0x10046610, &raknet::ReliabilityLayer::AreAcksWaiting);
    RH_METHOD("ReliabilityLayer::GetResendListDataSize", 0x10046790, &raknet::ReliabilityLayer::GetResendListDataSize);
}
