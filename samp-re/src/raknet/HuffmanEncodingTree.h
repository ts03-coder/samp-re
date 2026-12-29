// RakNet HuffmanEncodingTree and the containers it uses.
#pragma once
#include "BitStream.h"

namespace raknet {
#pragma pack(push, 1)
struct HuffmanEncodingTreeNode {
    uint8_t value;                     // +0x00
    uint32_t weight;                   // +0x01
    HuffmanEncodingTreeNode* left;     // +0x05
    HuffmanEncodingTreeNode* right;    // +0x09
    HuffmanEncodingTreeNode* parent;   // +0x0D
};
struct CharacterEncoding {
    uint8_t* encoding;                 // +0
    uint16_t bitLength;                // +4
};
#pragma pack(pop)
VALIDATE_SIZE(HuffmanEncodingTreeNode, 0x11);
VALIDATE_SIZE(CharacterEncoding, 6);

// DataStructures::Queue<HuffmanEncodingTreeNode*>.
struct HuffmanNodeQueue {
    HuffmanEncodingTreeNode** array;
    unsigned head;
    unsigned tail;
    unsigned allocation_size;

    HuffmanNodeQueue* Construct();
    void Destruct();
    void Push(HuffmanEncodingTreeNode* const& input);
};

// DataStructures::LinkedList<HuffmanEncodingTreeNode*> (derived from CircularLinkedList).
struct HuffmanNodeList {
    struct node {
        HuffmanEncodingTreeNode* item;
        node* previous;
        node* next;
    };
    unsigned list_size;
    node* root;
    node* position;

    HuffmanNodeList* Construct();
    void Insert(HuffmanEncodingTreeNode* const& input);
    void Add(HuffmanEncodingTreeNode* const& input);
    HuffmanNodeList* Next();
    void Del();
    void Clear();
    void CircularDestruct();
    HuffmanEncodingTreeNode* Pop();
    void Destruct();
};

class HuffmanEncodingTree {
public:
    HuffmanEncodingTree* Construct() { return samp::Thiscall<HuffmanEncodingTree*>(0x10026020, this); }
    void Destruct() { samp::Thiscall<void>(0x10026860, this); }
    unsigned DecodeArrayToBuffer(BitStream* input, unsigned sizeInBits, unsigned maxCharsToWrite, uint8_t* output) {
        return samp::Thiscall<unsigned>(0x10026030, this, input, sizeInBits, maxCharsToWrite, output);
    }
    void DecodeArrayToStream(uint8_t* input, unsigned sizeInBits, BitStream* output) {
        samp::Thiscall<void>(0x10026090, this, input, sizeInBits, output);
    }
    void FreeMemory();
    void EncodeArray(uint8_t* input, unsigned sizeInBytes, BitStream* output) {
        samp::Thiscall<void>(0x100266C0, this, input, sizeInBytes, output);
    }
    void InsertNodeIntoSortedList(HuffmanEncodingTreeNode* node, HuffmanNodeList* list) const;
    void GenerateFromFrequencyTable(unsigned* frequencyTable) { samp::Thiscall<void>(0x10026880, this, frequencyTable); }

    // Implementations of the methods above that are called through their original addresses.
    HuffmanEncodingTree* ConstructImpl();
    unsigned DecodeArrayToBufferImpl(BitStream* input, unsigned sizeInBits, unsigned maxCharsToWrite, uint8_t* output);
    void DecodeArrayToStreamImpl(uint8_t* input, unsigned sizeInBits, BitStream* output);
    void EncodeArrayImpl(uint8_t* input, unsigned sizeInBytes, BitStream* output);
    void DestructImpl();
    void GenerateFromFrequencyTableImpl(unsigned* frequencyTable);
private:
    HuffmanEncodingTreeNode* root;            // +0x000
    CharacterEncoding encodingTable[256];     // +0x004
};
VALIDATE_SIZE(HuffmanEncodingTree, 0x604);
} // namespace raknet
