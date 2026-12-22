// RakNet HuffmanEncodingTree (HuffmanEncodingTree.cpp) + the DataStructures::Queue<Node*> and LinkedList<Node*>
// instances that only the tree uses in samp.dll. StringCompressor uses it for the chat and names.
// RakNet is built with packing 1: a node is 0x11 bytes, an encoding table entry 6 bytes. Memory comes from samp.dll's CRT.
#include "BitStream.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"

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
    HuffmanEncodingTree* Construct();
    void Destruct();
    unsigned DecodeArrayToBuffer(BitStream* input, unsigned sizeInBits, unsigned maxCharsToWrite, uint8_t* output);
    void DecodeArrayToStream(uint8_t* input, unsigned sizeInBits, BitStream* output);
    void FreeMemory();
    void EncodeArray(uint8_t* input, unsigned sizeInBytes, BitStream* output);
    void InsertNodeIntoSortedList(HuffmanEncodingTreeNode* node, HuffmanNodeList* list) const;
    void GenerateFromFrequencyTable(unsigned* frequencyTable);

private:
    HuffmanEncodingTreeNode* root;            // +0x000
    CharacterEncoding encodingTable[256];     // +0x004
};
VALIDATE_SIZE(HuffmanEncodingTree, 0x604);
} // namespace raknet

using raknet::HuffmanEncodingTreeNode;
using raknet::HuffmanNodeList;
using raknet::HuffmanNodeQueue;

// ---------------------------------------------------------------- Queue<Node*>

// 0x10026160
raknet::HuffmanNodeQueue* raknet::HuffmanNodeQueue::Construct() {
    allocation_size = 16;
    array = static_cast<HuffmanEncodingTreeNode**>(samp::crt::New(16 * sizeof(HuffmanEncodingTreeNode*)));
    head = 0;
    tail = 0;
    return this;
}
// 0x10026190
void raknet::HuffmanNodeQueue::Destruct() {
    if (allocation_size > 0) samp::crt::Delete(array);
}
// 0x100261B0
void raknet::HuffmanNodeQueue::Push(HuffmanEncodingTreeNode* const& input) {
    if (allocation_size == 0) {
        array = static_cast<HuffmanEncodingTreeNode**>(samp::crt::New(16 * sizeof(HuffmanEncodingTreeNode*)));
        head = 0;
        tail = 1;
        array[0] = input;
        allocation_size = 16;
        return;
    }
    array[tail++] = input;
    if (tail == allocation_size) tail = 0;
    if (tail == head) {
        auto** new_array = static_cast<HuffmanEncodingTreeNode**>(samp::crt::New(allocation_size * 2 * sizeof(HuffmanEncodingTreeNode*)));
        for (unsigned counter = 0; counter < allocation_size; ++counter)
            new_array[counter] = array[(head + counter) % allocation_size];
        head = 0;
        tail = allocation_size;
        allocation_size *= 2;
        samp::crt::Delete(array);
        array = new_array;
    }
}

// ---------------------------------------------------------------- LinkedList<Node*>

// 0x100262C0
raknet::HuffmanNodeList* raknet::HuffmanNodeList::Construct() {
    list_size = 0;
    root = nullptr;
    position = nullptr;
    return this;
}
// 0x100262D0: insert: before the current position.
void raknet::HuffmanNodeList::Insert(HuffmanEncodingTreeNode* const& input) {
    if (list_size == 0) {
        root = static_cast<node*>(samp::crt::New(sizeof(node)));
        root->item = input;
        root->next = root;
        root->previous = root;
        list_size = 1;
        position = root;
    } else if (list_size == 1) {
        position = static_cast<node*>(samp::crt::New(sizeof(node)));
        root->next = position;
        root->previous = position;
        position->previous = root;
        position->next = root;
        position->item = input;
        root = position;
        list_size = 2;
    } else {
        node* new_node = static_cast<node*>(samp::crt::New(sizeof(node)));
        new_node->item = input;
        position->previous->next = new_node;
        new_node->previous = position->previous;
        position->previous = new_node;
        new_node->next = position;
        if (position == root) {
            root = new_node;
            position = root;
        }
        ++list_size;
    }
}
// 0x100263A0: add: after the current position.
void raknet::HuffmanNodeList::Add(HuffmanEncodingTreeNode* const& input) {
    if (list_size == 0) {
        root = static_cast<node*>(samp::crt::New(sizeof(node)));
        root->item = input;
        root->next = root;
        root->previous = root;
        list_size = 1;
        position = root;
    } else if (list_size == 1) {
        position = static_cast<node*>(samp::crt::New(sizeof(node)));
        root->next = position;
        root->previous = position;
        position->previous = root;
        position->next = root;
        position->item = input;
        list_size = 2;
        position = root;
    } else {
        node* new_node = static_cast<node*>(samp::crt::New(sizeof(node)));
        new_node->item = input;
        new_node->previous = position;
        new_node->next = position->next;
        position->next->previous = new_node;
        position->next = new_node;
        ++list_size;
    }
}
// 0x100264A0: LinkedList::operator++ (doesn't wrap around to root).
raknet::HuffmanNodeList* raknet::HuffmanNodeList::Next() {
    if (list_size != 0 && position->next != root) position = position->next;
    return this;
}
// 0x100264C0 — del.
void raknet::HuffmanNodeList::Del() {
    if (list_size == 0) return;
    if (list_size == 1) {
        samp::crt::Delete(root);
        root = nullptr;
        list_size = 0;
        position = nullptr;
        return;
    }
    position->previous->next = position->next;
    position->next->previous = position->previous;
    node* new_position = position->next;
    if (position == root) root = new_position;
    samp::crt::Delete(position);
    --list_size;
    position = new_position;
}
// 0x10026530 — clear.
void raknet::HuffmanNodeList::Clear() {
    if (list_size == 0) return;
    if (list_size == 1) {
        samp::crt::Delete(root);
    } else {
        node* current = root;
        do {
            node* temp = current;
            current = current->next;
            samp::crt::Delete(temp);
        } while (current != root);
    }
    list_size = 0;
    root = nullptr;
    position = nullptr;
}
// 0x100267F0: ~CircularLinkedList (jmp to clear).
void raknet::HuffmanNodeList::CircularDestruct() { Clear(); }
// 0x10026800: pop: removes and returns the element at the current position.
raknet::HuffmanEncodingTreeNode* raknet::HuffmanNodeList::Pop() {
    HuffmanEncodingTreeNode* element = position->item;
    Del();
    return element;
}
// 0x10026810: ~LinkedList: clear, then the base destructor.
void raknet::HuffmanNodeList::Destruct() {
    Clear();
    CircularDestruct();
}

// ---------------------------------------------------------------- HuffmanEncodingTree

// 0x10026020
raknet::HuffmanEncodingTree* raknet::HuffmanEncodingTree::Construct() {
    root = nullptr;
    return this;
}
// 0x10026860: destructor (jmp to FreeMemory).
void raknet::HuffmanEncodingTree::Destruct() { FreeMemory(); }

// 0x10026030: DecodeArray(BitStream*, sizeInBits, maxCharsToWrite, output): returns the number of decoded characters.
unsigned raknet::HuffmanEncodingTree::DecodeArrayToBuffer(BitStream* input, unsigned sizeInBits, unsigned maxCharsToWrite,
                                                          uint8_t* output) {
    unsigned outputWriteIndex = 0;
    HuffmanEncodingTreeNode* currentNode = root;
    for (unsigned counter = 0; counter < sizeInBits; ++counter) {
        currentNode = input->ReadBitUnchecked() ? currentNode->right : currentNode->left;
        if (currentNode->left == nullptr && currentNode->right == nullptr) {
            if (outputWriteIndex < maxCharsToWrite) output[outputWriteIndex] = currentNode->value;
            ++outputWriteIndex;
            currentNode = root;
        }
    }
    return outputWriteIndex;
}

// 0x10026090 — DecodeArray(input, sizeInBits, BitStream* output).
void raknet::HuffmanEncodingTree::DecodeArrayToStream(uint8_t* input, unsigned sizeInBits, BitStream* output) {
    if (sizeInBits == 0) return;
    BitStream bitStream(reinterpret_cast<const char*>(input), (sizeInBits + 7) >> 3, false);
    HuffmanEncodingTreeNode* currentNode = root;
    for (unsigned counter = 0; counter < sizeInBits; ++counter) {
        currentNode = bitStream.ReadBitUnchecked() ? currentNode->right : currentNode->left;
        if (currentNode->left == nullptr && currentNode->right == nullptr) {
            output->WriteBits(&currentNode->value, 8, true);
            currentNode = root;
        }
    }
}

// 0x10026580: walks the tree breadth-first deleting the nodes, then frees the encoding table.
void raknet::HuffmanEncodingTree::FreeMemory() {
    if (root == nullptr) return;
    HuffmanNodeQueue nodeQueue;
    nodeQueue.Construct();
    nodeQueue.Push(root);
    for (;;) {
        // Queue::Size / Queue::Pop (inlined in the original).
        const unsigned size = nodeQueue.head <= nodeQueue.tail ? nodeQueue.tail - nodeQueue.head
                                                               : nodeQueue.allocation_size - nodeQueue.head + nodeQueue.tail;
        if (size == 0) break;
        if (++nodeQueue.head == nodeQueue.allocation_size) nodeQueue.head = 0;
        HuffmanEncodingTreeNode* node = nodeQueue.head == 0 ? nodeQueue.array[nodeQueue.allocation_size - 1]
                                                            : nodeQueue.array[nodeQueue.head - 1];
        if (node->left) nodeQueue.Push(node->left);
        if (node->right) nodeQueue.Push(node->right);
        samp::crt::Delete(node);
    }
    for (int i = 0; i < 256; ++i) samp::crt::Delete(encodingTable[i].encoding);
    root = nullptr;
    nodeQueue.Destruct();
}

// 0x100266C0: writes the character codes, then pads to a byte boundary with the start of a longer code.
void raknet::HuffmanEncodingTree::EncodeArray(uint8_t* input, unsigned sizeInBytes, BitStream* output) {
    for (unsigned counter = 0; counter < sizeInBytes; ++counter)
        output->WriteBits(encodingTable[input[counter]].encoding, encodingTable[input[counter]].bitLength, false);
    if (output->GetNumberOfBitsUsed() % 8 != 0) {
        const uint8_t remainingBits = static_cast<uint8_t>(8 - (output->GetNumberOfBitsUsed() % 8));
        for (unsigned counter = 0; counter < 256; ++counter) {
            if (encodingTable[counter].bitLength > remainingBits) {
                output->WriteBits(encodingTable[counter].encoding, remainingBits, false);
                break;
            }
        }
    }
}

// 0x10026760: inserts keeping the list sorted by weight (linear search).
void raknet::HuffmanEncodingTree::InsertNodeIntoSortedList(HuffmanEncodingTreeNode* node, HuffmanNodeList* list) const {
    if (list->list_size == 0) {
        list->Insert(node);
        return;
    }
    if (list->root) list->position = list->root;   // beginning()
    unsigned counter = 0;
    for (;;) {
        if (list->position->item->weight < node->weight) {
            list->Next();
        } else {
            list->Insert(node);
            break;
        }
        if (++counter == list->list_size) {
            if (list->root) list->position = list->root->previous;   // end()
            list->Add(node);
            break;
        }
    }
}

// 0x10026880
void raknet::HuffmanEncodingTree::GenerateFromFrequencyTable(unsigned* frequencyTable) {
    HuffmanEncodingTreeNode* leafList[256];
    HuffmanNodeList huffmanEncodingTreeNodeList;
    huffmanEncodingTreeNodeList.Construct();
    FreeMemory();
    HuffmanEncodingTreeNode* node;
    for (int counter = 0; counter < 256; ++counter) {
        node = static_cast<HuffmanEncodingTreeNode*>(samp::crt::New(sizeof(HuffmanEncodingTreeNode)));
        node->left = nullptr;
        node->right = nullptr;
        node->value = static_cast<uint8_t>(counter);
        node->weight = frequencyTable[counter];
        if (node->weight == 0) node->weight = 1;   // zero weight isn't allowed
        leafList[counter] = node;
        InsertNodeIntoSortedList(node, &huffmanEncodingTreeNodeList);
    }
    for (;;) {
        if (huffmanEncodingTreeNodeList.root) huffmanEncodingTreeNodeList.position = huffmanEncodingTreeNodeList.root;
        HuffmanEncodingTreeNode* lesser = huffmanEncodingTreeNodeList.Pop();
        HuffmanEncodingTreeNode* greater = huffmanEncodingTreeNodeList.Pop();
        node = static_cast<HuffmanEncodingTreeNode*>(samp::crt::New(sizeof(HuffmanEncodingTreeNode)));
        node->left = lesser;
        node->right = greater;
        node->weight = lesser->weight + greater->weight;
        lesser->parent = node;
        greater->parent = node;
        if (huffmanEncodingTreeNodeList.list_size == 0) {
            root = node;
            root->parent = nullptr;
            break;
        }
        InsertNodeIntoSortedList(node, &huffmanEncodingTreeNodeList);
    }
    bool tempPath[256];
    BitStream bitStream;
    for (int counter = 0; counter < 256; ++counter) {
        uint16_t tempPathLength = 0;
        HuffmanEncodingTreeNode* currentNode = leafList[counter];
        do {
            tempPath[tempPathLength++] = currentNode->parent->left != currentNode;   // the path is stored from leaf to root
            currentNode = currentNode->parent;
        } while (currentNode != root);
        while (tempPathLength-- > 0) {
            if (tempPath[tempPathLength])
                bitStream.Write1();
            else
                bitStream.Write0();
        }
        encodingTable[counter].bitLength = static_cast<uint8_t>(bitStream.CopyData(&encodingTable[counter].encoding));
        bitStream.Reset();
    }
    huffmanEncodingTreeNodeList.Destruct();
}

void InjectHuffmanHooks() {
    RH_METHOD("HuffmanEncodingTree::HuffmanEncodingTree", 0x10026020, &raknet::HuffmanEncodingTree::Construct);
    RH_METHOD("HuffmanEncodingTree::DecodeArray(buffer)", 0x10026030, &raknet::HuffmanEncodingTree::DecodeArrayToBuffer);
    RH_METHOD("HuffmanEncodingTree::DecodeArray(stream)", 0x10026090, &raknet::HuffmanEncodingTree::DecodeArrayToStream);
    RH_METHOD("HuffmanNodeQueue::HuffmanNodeQueue", 0x10026160, &raknet::HuffmanNodeQueue::Construct);
    RH_METHOD("HuffmanNodeQueue::~HuffmanNodeQueue", 0x10026190, &raknet::HuffmanNodeQueue::Destruct);
    RH_METHOD("HuffmanNodeQueue::Push", 0x100261B0, &raknet::HuffmanNodeQueue::Push);
    RH_METHOD("HuffmanNodeList::HuffmanNodeList", 0x100262C0, &raknet::HuffmanNodeList::Construct);
    RH_METHOD("HuffmanNodeList::Insert", 0x100262D0, &raknet::HuffmanNodeList::Insert);
    RH_METHOD("HuffmanNodeList::Add", 0x100263A0, &raknet::HuffmanNodeList::Add);
    RH_METHOD("HuffmanNodeList::Next", 0x100264A0, &raknet::HuffmanNodeList::Next);
    RH_METHOD("HuffmanNodeList::Del", 0x100264C0, &raknet::HuffmanNodeList::Del);
    RH_METHOD("HuffmanNodeList::Clear", 0x10026530, &raknet::HuffmanNodeList::Clear);
    RH_METHOD("HuffmanEncodingTree::FreeMemory", 0x10026580, &raknet::HuffmanEncodingTree::FreeMemory);
    RH_METHOD("HuffmanEncodingTree::EncodeArray", 0x100266C0, &raknet::HuffmanEncodingTree::EncodeArray);
    RH_METHOD("HuffmanEncodingTree::InsertNodeIntoSortedList", 0x10026760, &raknet::HuffmanEncodingTree::InsertNodeIntoSortedList);
    RH_METHOD("HuffmanNodeList::CircularDestruct", 0x100267F0, &raknet::HuffmanNodeList::CircularDestruct);
    RH_METHOD("HuffmanNodeList::Pop", 0x10026800, &raknet::HuffmanNodeList::Pop);
    RH_METHOD("HuffmanNodeList::~HuffmanNodeList", 0x10026810, &raknet::HuffmanNodeList::Destruct);
    RH_METHOD("HuffmanEncodingTree::~HuffmanEncodingTree", 0x10026860, &raknet::HuffmanEncodingTree::Destruct);
    RH_METHOD("HuffmanEncodingTree::GenerateFromFrequencyTable", 0x10026880, &raknet::HuffmanEncodingTree::GenerateFromFrequencyTable);
}
