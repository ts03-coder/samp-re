// RakNet StringCompressor (Huffman compression for strings, one tree per language) and StringTable.
#pragma once
#include "../core/Base.h"
#include "DataStructures.h"

namespace raknet {
class BitStream;
class HuffmanEncodingTree;

int __cdecl DefaultMapKeyComparison(const int& a, const int& b);   // 0x10053500

// Map<int, HuffmanEncodingTree*>::MapNode.
struct MapNode {
    int mapNodeKey;
    HuffmanEncodingTree* mapNodeData;

    MapNode* Construct();   // 0x100535F0 (empty constructor for the vector constructor iterator)
};
VALIDATE_SIZE(MapNode, 8);

// List<MapNode>: separate from the template in DataStructures.h because its array is built with the vector constructor iterator.
struct MapNodeList {
    MapNode* listArray;
    unsigned list_size;
    unsigned allocation_size;

    MapNodeList* Construct();                         // 0x100535A0
    void Destruct();                                  // 0x100535B0
    void Clear(bool doNotDeallocate);                 // 0x10053600
    void Insert(MapNode input);                       // 0x10053730
    void InsertAt(MapNode input, unsigned position);  // 0x10053800
};

// OrderedList<int, MapNode, NodeComparisonFunc>.
struct MapNodeOrderedList {
    MapNodeList orderedList;

    MapNodeOrderedList* Construct();                                 // 0x10053660
    void Destruct();                                                 // 0x100539B0
    unsigned GetIndexFromKey(const int& key, bool* objectExists);    // 0x10053670
    MapNode& At(unsigned position);                                  // 0x10053700 operator[]
    unsigned Size();                                                 // 0x10053710
    void Clear();                                                    // 0x10053720
    unsigned Insert(const int& key, const MapNode& data);            // 0x10053A00
};

#pragma pack(push, 1)
// Map<int, HuffmanEncodingTree*>: remembers the last lookup.
struct HuffmanTreeMap {
    MapNodeOrderedList mapNodeList;    // +0x00
    unsigned lastSearchIndex;          // +0x0C
    int lastSearchKey;                 // +0x10
    bool lastSearchIndexValid;         // +0x14

    HuffmanTreeMap* Construct();                                     // 0x10053C20
    void Destruct();                                                 // 0x10053C30
    void SaveLastSearch(const int& key, unsigned index);             // 0x10053540
    bool HasSavedSearchResult(const int& key);                       // 0x10053560
    HuffmanEncodingTree*& Get(const int& key);                       // 0x100538F0
    bool Has(const int& key);                                        // 0x10053940
    HuffmanEncodingTree*& At(unsigned position);                     // 0x10053980 operator[]
    unsigned Size();                                                 // 0x10053990
    void Clear();                                                    // 0x100539A0
    void Set(const int& key, HuffmanEncodingTree* const& data);      // 0x10053C80
};

struct StringCompressor {
    HuffmanTreeMap huffmanEncodingTrees;

    static void AddReference() { samp::Cdecl<void>(0x10053F50); }
    static void RemoveReference() { samp::Cdecl<void>(0x10053FE0); }
    static StringCompressor* Instance() { return samp::Cdecl<StringCompressor*>(0x100534F0); }
    StringCompressor* Construct();                                   // 0x10053D20
    void Destruct();                                                 // 0x10053ED0
    bool DecodeString(char* output, int maxCharsToWrite, BitStream* input, int languageID) {
        return samp::Thiscall<bool>(0x10053B90, this, output, maxCharsToWrite, input, languageID);
    }

    // Implementations of the methods above that are called through their original addresses.
    static StringCompressor* __cdecl InstanceImpl();
    bool DecodeStringImpl(char* output, int maxCharsToWrite, BitStream* input, int languageID);
    static void __cdecl AddReferenceImpl();
    static void __cdecl RemoveReferenceImpl();
};
VALIDATE_SIZE(StringCompressor, 0x15);

struct StrAndBool {
    char* str;
    bool b;   // the table frees the copy of the string
};
VALIDATE_SIZE(StrAndBool, 5);
#pragma pack(pop)
using StrAndBoolList = List<StrAndBool>;

// OrderedList<char*, StrAndBool, StrAndBoolComp>.
struct StrAndBoolOrderedList {
    StrAndBoolList orderedList;

    StrAndBoolOrderedList* Construct();        // 0x10054240
    void Destruct();                           // 0x10054540
    StrAndBool& At(unsigned position);         // 0x10054370 operator[]
    unsigned Size();                           // 0x10054380
    void Clear();                              // 0x10054390
};

struct StringTable {
    StrAndBoolOrderedList orderedStringList;

    static void AddReference() { samp::Cdecl<void>(0x10054620); }
    static void RemoveReference() { samp::Cdecl<void>(0x10054680); }
    StringTable* Construct();                  // 0x10054590
    void Destruct();                           // 0x100545A0

    // Implementations of the methods above that are called through their original addresses.
    static void __cdecl AddReferenceImpl();
    static void __cdecl RemoveReferenceImpl();
};
VALIDATE_SIZE(StringTable, 0xC);
} // namespace raknet
