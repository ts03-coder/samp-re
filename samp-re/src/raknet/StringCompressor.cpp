// RakNet StringCompressor and StringTable, with the Map/OrderedList/List templates they need.
// Dead code, not rebuilt: StringCompressor::EncodeString 0x10053A60, GenerateTreeFromStrings 0x10053DD0; in StringTable:
// Instance 0x10054070, AddString 0x100543A0, EncodeString 0x10054420, DecodeString 0x100544A0 and all of the list search/insert code
// (0x10054020, 0x100540D0–0x100541E0, 0x10054250–0x10054360). The table is created empty and destroyed empty.
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "BitStream.h"
#include "StringCompressor.h"

using raknet::HuffmanEncodingTree;
using raknet::MapNode;
using raknet::MapNodeList;

namespace {
constexpr unsigned kHuffmanTreeSize = 0x604;

raknet::StringCompressor*& CompressorInstance() { return samp::Var<raknet::StringCompressor*>(0x10121914); }
int& CompressorReferenceCount() { return samp::Var<int>(0x10121918); }
raknet::StringTable*& TableInstance() { return samp::Var<raknet::StringTable*>(0x1012191C); }
int& TableReferenceCount() { return samp::Var<int>(0x10121920); }

// HuffmanEncodingTree (HuffmanEncodingTree.cpp).
HuffmanEncodingTree* NewHuffmanTree() {
    void* memory = samp::crt::New(kHuffmanTreeSize);
    return memory ? samp::Thiscall<HuffmanEncodingTree*>(0x10026020, memory) : nullptr;
}
void DeleteHuffmanTree(HuffmanEncodingTree* tree) {
    samp::Thiscall<void>(0x10026860, tree);
    samp::crt::Delete(tree);
}
void GenerateFromFrequencyTable(HuffmanEncodingTree* tree, const unsigned* table) {
    samp::Thiscall<void>(0x10026880, tree, table);
}
int DecodeArray(HuffmanEncodingTree* tree, raknet::BitStream* input, unsigned sizeInBits, unsigned maxChars, char* output) {
    return samp::Thiscall<int>(0x10026030, tree, input, sizeInBits, maxChars, output);
}

// The List<MapNode> array grows to 16, then doubles.
void GrowMapNodeList(MapNodeList* list) {
    if (list->allocation_size == 0) list->allocation_size = 16;
    else list->allocation_size *= 2;
    const unsigned count = list->allocation_size;
    auto* new_array = static_cast<MapNode*>(samp::crt::New(count * sizeof(MapNode)));
    if (new_array) samp::Stdcall<void>(0x1002C6A0, new_array, sizeof(MapNode), count, samp::VA(0x100535F0));
    memcpy(new_array, list->listArray, list->list_size * sizeof(MapNode));
    samp::crt::Delete(list->listArray);
    list->listArray = new_array;
}
} // namespace

// 0x10053500
int __cdecl raknet::DefaultMapKeyComparison(const int& a, const int& b) {
    if (a < b) return -1;
    return a != b ? 1 : 0;
}

// ---------------- List<MapNode> ----------------
// 0x100535F0
MapNode* raknet::MapNode::Construct() { return this; }
// 0x100535A0
MapNodeList* raknet::MapNodeList::Construct() {
    allocation_size = 0;
    listArray = nullptr;
    list_size = 0;
    return this;
}
// 0x100535B0
void raknet::MapNodeList::Destruct() {
    if (allocation_size > 0) samp::crt::Delete(listArray);
}
// 0x10053600
void raknet::MapNodeList::Clear(bool doNotDeallocate) {
    if (allocation_size == 0) return;
    if (allocation_size > 512 && doNotDeallocate == false) {
        samp::crt::Delete(listArray);
        allocation_size = 0;
        listArray = nullptr;
    }
    list_size = 0;
}
// 0x10053730
void raknet::MapNodeList::Insert(MapNode input) {
    if (list_size == allocation_size) GrowMapNodeList(this);
    listArray[list_size] = input;
    list_size++;
}
// 0x10053800
void raknet::MapNodeList::InsertAt(MapNode input, unsigned position) {
    if (list_size == allocation_size) GrowMapNodeList(this);
    memmove(listArray + position + 1, listArray + position, (list_size - position) * sizeof(MapNode));
    listArray[position] = input;
    list_size++;
}

// ---------------- OrderedList<int, MapNode> ----------------
// 0x10053660
raknet::MapNodeOrderedList* raknet::MapNodeOrderedList::Construct() {
    MapNodeList& list = orderedList;
    list.Construct();
    return this;
}
// 0x100539B0
void raknet::MapNodeOrderedList::Destruct() {
    MapNodeList& list = orderedList;
    Clear();
    list.Destruct();
}
// 0x10053670: binary search. If the key is missing, returns where to insert it.
unsigned raknet::MapNodeOrderedList::GetIndexFromKey(const int& key, bool* objectExists) {
    if (orderedList.list_size == 0) {
        *objectExists = false;
        return 0;
    }
    int lowerBound = 0;
    int upperBound = static_cast<int>(orderedList.list_size) - 1;
    int index = static_cast<int>(orderedList.list_size) / 2;
    while (true) {
        const int res = raknet::DefaultMapKeyComparison(key, orderedList.listArray[index].mapNodeKey);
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
// 0x10053700
MapNode& raknet::MapNodeOrderedList::At(unsigned position) { return orderedList.listArray[position]; }
// 0x10053710
unsigned raknet::MapNodeOrderedList::Size() { return orderedList.list_size; }
// 0x10053720
void raknet::MapNodeOrderedList::Clear() {
    MapNodeList& list = orderedList;
    list.Clear(false);
}
// 0x10053A00: 0xFFFFFFFF if the key already exists.
unsigned raknet::MapNodeOrderedList::Insert(const int& key, const MapNode& data) {
    MapNodeList& list = orderedList;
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

// ---------------- Map<int, HuffmanEncodingTree*> ----------------
// 0x10053C20
raknet::HuffmanTreeMap* raknet::HuffmanTreeMap::Construct() {
    raknet::MapNodeOrderedList& list = mapNodeList;
    list.Construct();
    lastSearchIndexValid = false;
    return this;
}
// 0x10053C30
void raknet::HuffmanTreeMap::Destruct() {
    raknet::MapNodeOrderedList& list = mapNodeList;
    Clear();
    list.Destruct();
}
// 0x10053540
void raknet::HuffmanTreeMap::SaveLastSearch(const int& key, unsigned index) {
    lastSearchIndex = index;
    lastSearchKey = key;
    lastSearchIndexValid = true;
}
// 0x10053560
bool raknet::HuffmanTreeMap::HasSavedSearchResult(const int& key) {
    return lastSearchIndexValid && raknet::DefaultMapKeyComparison(key, lastSearchKey) == 0;
}
// 0x100538F0: doesn't check whether the key exists.
HuffmanEncodingTree*& raknet::HuffmanTreeMap::Get(const int& key) {
    raknet::MapNodeOrderedList& list = mapNodeList;
    if (HasSavedSearchResult(key)) return list.At(lastSearchIndex).mapNodeData;
    bool objectExists;
    const unsigned index = list.GetIndexFromKey(key, &objectExists);
    SaveLastSearch(key, index);
    return list.At(index).mapNodeData;
}
// 0x10053940
bool raknet::HuffmanTreeMap::Has(const int& key) {
    raknet::MapNodeOrderedList& list = mapNodeList;
    if (HasSavedSearchResult(key)) return true;
    bool objectExists;
    const unsigned index = list.GetIndexFromKey(key, &objectExists);
    if (objectExists) SaveLastSearch(key, index);
    return objectExists;
}
// 0x10053980
HuffmanEncodingTree*& raknet::HuffmanTreeMap::At(unsigned position) {
    raknet::MapNodeOrderedList& list = mapNodeList;
    return list.At(position).mapNodeData;
}
// 0x10053990
unsigned raknet::HuffmanTreeMap::Size() {
    raknet::MapNodeOrderedList& list = mapNodeList;
    return list.Size();
}
// 0x100539A0
void raknet::HuffmanTreeMap::Clear() {
    raknet::MapNodeOrderedList& list = mapNodeList;
    lastSearchIndexValid = false;
    list.Clear();
}
// 0x10053C80
void raknet::HuffmanTreeMap::Set(const int& key, HuffmanEncodingTree* const& data) {
    raknet::MapNodeOrderedList& list = mapNodeList;
    if (HasSavedSearchResult(key)) {
        list.At(lastSearchIndex).mapNodeData = data;
        return;
    }
    bool objectExists;
    const unsigned index = list.GetIndexFromKey(key, &objectExists);
    if (objectExists) {
        SaveLastSearch(key, index);
        list.At(index).mapNodeData = data;
    } else {
        const MapNode node{key, data};
        SaveLastSearch(key, list.Insert(key, node));
    }
}

// ---------------- StringCompressor ----------------
// 0x10053F50
void __cdecl raknet::StringCompressor::AddReference() {
    if (++CompressorReferenceCount() != 1) return;
    auto* memory = static_cast<raknet::StringCompressor*>(samp::crt::New(sizeof(raknet::StringCompressor)));
    CompressorInstance() = memory ? memory->Construct() : nullptr;
}
// 0x10053FE0
void __cdecl raknet::StringCompressor::RemoveReference() {
    if (CompressorReferenceCount() <= 0) return;
    if (--CompressorReferenceCount() != 0) return;
    raknet::StringCompressor* instance = CompressorInstance();
    if (instance) {
        instance->Destruct();
        samp::crt::Delete(instance);
    }
    CompressorInstance() = nullptr;
}
// 0x100534F0
raknet::StringCompressor* __cdecl raknet::StringCompressor::Instance() { return CompressorInstance(); }
// 0x10053D20: language 0 is a tree built from English letter frequencies (0x10101DD0).
raknet::StringCompressor* raknet::StringCompressor::Construct() {
    raknet::HuffmanTreeMap& trees = huffmanEncodingTrees;
    trees.Construct();
    const int zero = 0;
    raknet::DefaultMapKeyComparison(zero, zero);   // IMPLEMENT_DEFAULT_COMPARISON: only instantiates the function
    HuffmanEncodingTree* tree = NewHuffmanTree();
    GenerateFromFrequencyTable(tree, &samp::Var<unsigned>(0x10101DD0));
    trees.Set(0, tree);
    return this;
}
// 0x10053ED0
void raknet::StringCompressor::Destruct() {
    raknet::HuffmanTreeMap& trees = huffmanEncodingTrees;
    for (unsigned i = 0; i < trees.Size(); i++) {
        HuffmanEncodingTree* tree = trees.At(i);
        if (tree) DeleteHuffmanTree(tree);
    }
    trees.Destruct();
}
// 0x10053B90
bool raknet::StringCompressor::DecodeString(char* output, int maxCharsToWrite, BitStream* input, int languageID) {
    raknet::HuffmanTreeMap& trees = huffmanEncodingTrees;
    if (!trees.Has(languageID)) return false;
    HuffmanEncodingTree* tree = trees.Get(languageID);
    output[0] = 0;
    uint16_t stringBitLength;
    if (!input->ReadCompressed(reinterpret_cast<uint8_t*>(&stringBitLength), 16, true)) return false;
    if (input->GetNumberOfBitsUsed() - input->GetReadOffset() < stringBitLength) return false;
    const int bytesInStream = DecodeArray(tree, input, stringBitLength, maxCharsToWrite, output);
    if (bytesInStream < maxCharsToWrite) output[bytesInStream] = 0;
    else output[maxCharsToWrite - 1] = 0;
    return true;
}

// ---------------- OrderedList<char*, StrAndBool> ----------------
// 0x10054240
raknet::StrAndBoolOrderedList* raknet::StrAndBoolOrderedList::Construct() {
    raknet::StrAndBoolList& list = orderedList;
    list.Construct();
    return this;
}
// 0x10054540
void raknet::StrAndBoolOrderedList::Destruct() {
    raknet::StrAndBoolList& list = orderedList;
    Clear();
    list.Destruct();
}
// 0x10054370
raknet::StrAndBool& raknet::StrAndBoolOrderedList::At(unsigned position) { return orderedList.listArray[position]; }
// 0x10054380
unsigned raknet::StrAndBoolOrderedList::Size() { return orderedList.list_size; }
// 0x10054390
void raknet::StrAndBoolOrderedList::Clear() {
    raknet::StrAndBoolList& list = orderedList;
    list.Clear(false);
}

// ---------------- StringTable ----------------
// 0x10054620
void __cdecl raknet::StringTable::AddReference() {
    if (++TableReferenceCount() != 1) return;
    auto* memory = static_cast<raknet::StringTable*>(samp::crt::New(sizeof(raknet::StringTable)));
    TableInstance() = memory ? memory->Construct() : nullptr;
}
// 0x10054680
void __cdecl raknet::StringTable::RemoveReference() {
    if (TableReferenceCount() <= 0) return;
    if (--TableReferenceCount() != 0) return;
    raknet::StringTable* instance = TableInstance();
    if (instance) {
        instance->Destruct();
        samp::crt::Delete(instance);
    }
    TableInstance() = nullptr;
}
// 0x10054590
raknet::StringTable* raknet::StringTable::Construct() {
    raknet::StrAndBoolOrderedList& list = orderedStringList;
    list.Construct();
    return this;
}
// 0x100545A0
void raknet::StringTable::Destruct() {
    raknet::StrAndBoolOrderedList& list = orderedStringList;
    for (unsigned i = 0; i < list.Size(); i++)
        if (list.At(i).b) samp::crt::Delete(list.At(i).str);
    list.Destruct();
}

void InjectStringCompressorHooks() {
    RH_FN("DefaultMapKeyComparison<int>", 0x10053500, &raknet::DefaultMapKeyComparison);
    RH_METHOD("MapNode::MapNode", 0x100535F0, &raknet::MapNode::Construct);
    RH_METHOD("List<MapNode>::List", 0x100535A0, &raknet::MapNodeList::Construct);
    RH_METHOD("List<MapNode>::~List", 0x100535B0, &raknet::MapNodeList::Destruct);
    RH_METHOD("List<MapNode>::Clear", 0x10053600, &raknet::MapNodeList::Clear);
    RH_METHOD("List<MapNode>::Insert", 0x10053730, &raknet::MapNodeList::Insert);
    RH_METHOD("List<MapNode>::Insert(position)", 0x10053800, &raknet::MapNodeList::InsertAt);
    RH_METHOD("OrderedList<int,MapNode>::OrderedList", 0x10053660, &raknet::MapNodeOrderedList::Construct);
    RH_METHOD("OrderedList<int,MapNode>::~OrderedList", 0x100539B0, &raknet::MapNodeOrderedList::Destruct);
    RH_METHOD("OrderedList<int,MapNode>::GetIndexFromKey", 0x10053670, &raknet::MapNodeOrderedList::GetIndexFromKey);
    RH_METHOD("OrderedList<int,MapNode>::operator[]", 0x10053700, &raknet::MapNodeOrderedList::At);
    RH_METHOD("OrderedList<int,MapNode>::Size", 0x10053710, &raknet::MapNodeOrderedList::Size);
    RH_METHOD("OrderedList<int,MapNode>::Clear", 0x10053720, &raknet::MapNodeOrderedList::Clear);
    RH_METHOD("OrderedList<int,MapNode>::Insert", 0x10053A00, &raknet::MapNodeOrderedList::Insert);
    RH_METHOD("Map<int,HuffmanEncodingTree>::Map", 0x10053C20, &raknet::HuffmanTreeMap::Construct);
    RH_METHOD("Map<int,HuffmanEncodingTree>::~Map", 0x10053C30, &raknet::HuffmanTreeMap::Destruct);
    RH_METHOD("Map<int,HuffmanEncodingTree>::SaveLastSearch", 0x10053540, &raknet::HuffmanTreeMap::SaveLastSearch);
    RH_METHOD("Map<int,HuffmanEncodingTree>::HasSavedSearchResult", 0x10053560, &raknet::HuffmanTreeMap::HasSavedSearchResult);
    RH_METHOD("Map<int,HuffmanEncodingTree>::Get", 0x100538F0, &raknet::HuffmanTreeMap::Get);
    RH_METHOD("Map<int,HuffmanEncodingTree>::Has", 0x10053940, &raknet::HuffmanTreeMap::Has);
    RH_METHOD("Map<int,HuffmanEncodingTree>::operator[]", 0x10053980, &raknet::HuffmanTreeMap::At);
    RH_METHOD("Map<int,HuffmanEncodingTree>::Size", 0x10053990, &raknet::HuffmanTreeMap::Size);
    RH_METHOD("Map<int,HuffmanEncodingTree>::Clear", 0x100539A0, &raknet::HuffmanTreeMap::Clear);
    RH_METHOD("Map<int,HuffmanEncodingTree>::Set", 0x10053C80, &raknet::HuffmanTreeMap::Set);
    RH_FN("StringCompressor::AddReference", 0x10053F50, &raknet::StringCompressor::AddReference);
    RH_FN("StringCompressor::RemoveReference", 0x10053FE0, &raknet::StringCompressor::RemoveReference);
    RH_FN("StringCompressor::Instance", 0x100534F0, &raknet::StringCompressor::Instance);
    RH_METHOD("StringCompressor::StringCompressor", 0x10053D20, &raknet::StringCompressor::Construct);
    RH_METHOD("StringCompressor::~StringCompressor", 0x10053ED0, &raknet::StringCompressor::Destruct);
    RH_METHOD("StringCompressor::DecodeString", 0x10053B90, &raknet::StringCompressor::DecodeString);
    RH_METHOD("List<StrAndBool>::List", 0x10054090, &raknet::StrAndBoolList::Construct);
    RH_METHOD("List<StrAndBool>::~List", 0x100540A0, &raknet::StrAndBoolList::Destruct);
    RH_METHOD("List<StrAndBool>::Clear", 0x10054200, &raknet::StrAndBoolList::Clear);
    RH_METHOD("OrderedList<char*,StrAndBool>::OrderedList", 0x10054240, &raknet::StrAndBoolOrderedList::Construct);
    RH_METHOD("OrderedList<char*,StrAndBool>::~OrderedList", 0x10054540, &raknet::StrAndBoolOrderedList::Destruct);
    RH_METHOD("OrderedList<char*,StrAndBool>::operator[]", 0x10054370, &raknet::StrAndBoolOrderedList::At);
    RH_METHOD("OrderedList<char*,StrAndBool>::Size", 0x10054380, &raknet::StrAndBoolOrderedList::Size);
    RH_METHOD("OrderedList<char*,StrAndBool>::Clear", 0x10054390, &raknet::StrAndBoolOrderedList::Clear);
    RH_FN("StringTable::AddReference", 0x10054620, &raknet::StringTable::AddReference);
    RH_FN("StringTable::RemoveReference", 0x10054680, &raknet::StringTable::RemoveReference);
    RH_METHOD("StringTable::StringTable", 0x10054590, &raknet::StringTable::Construct);
    RH_METHOD("StringTable::~StringTable", 0x100545A0, &raknet::StringTable::Destruct);
}
