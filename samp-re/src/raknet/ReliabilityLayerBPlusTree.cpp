// RakNet ReliabilityLayer: BPlusTree<MessageNumberType, InternalPacket*, 32> resendList (+0x3C),
// the MemoryPool for its pages, Queue<Page*>/List<Page*> and RangeList::Deserialize.
// Quirks of this build, kept as they are:
//  - MemoryPool::Release puts a page on the free list, and then its first 4 bytes (isLeaf and part of size) are zeroed;
//  - ShiftNodeLeft on a leaf shifts size elements of data instead of size - 1, so for a full leaf it reads the next field.
// Dead code, not rebuilt: 0x10044A50 Queue<Page*>::Pop, 0x10044A80 Queue<Page*>::Size, 0x10044AD0 List<Page*>::operator[].
#include "../core/Base.h"
#include "../core/Hook.h"
#include "BitStream.h"
#include "ReliabilityLayer.h"

using raknet::InternalPacket;
using raknet::PageList;
using raknet::PagePool;
using raknet::PageQueue;
using raknet::RangeNode;
using raknet::ResendPage;
using raknet::ResendReturnAction;

namespace {
constexpr int kOrder = ResendPage::kOrder;

// memset(page, 0, sizeof(page)) after the page went back to the pool: 4 bytes, the size of a pointer.
void ClearPageHeader(ResendPage* page) { *reinterpret_cast<uint32_t*>(page) = 0; }
} // namespace

// ---------------- MemoryPool<Page> ----------------
// 0x10045900
PagePool* raknet::PagePool::Construct() {
    PageList& list = availablePages;
    list.Construct();
    return this;
}
// 0x10045910
void raknet::PagePool::Destruct() {
    PageList& list = availablePages;
    for (unsigned i = 0; i < list.Size(); i++) samp::crt::Delete(list[i]);
    list.Destruct();
}
// 0x10045980
void raknet::PagePool::Preallocate(unsigned countNeeded) {
    PageList& list = availablePages;
    if (list.Size() >= countNeeded) return;
    for (unsigned i = countNeeded - list.Size(); i != 0; i--)
        list.Insert(static_cast<ResendPage*>(samp::crt::New(sizeof(ResendPage))));
}
// 0x100459C0
ResendPage* raknet::PagePool::Allocate() {
    PageList& list = availablePages;
    if (list.Size() == 0) return static_cast<ResendPage*>(samp::crt::New(sizeof(ResendPage)));
    ResendPage* page = list[list.Size() - 1];
    list.Del(1);
    return page;
}
// 0x100459E0
void raknet::PagePool::Release(ResendPage* page) {
    PageList& list = availablePages;
    list.Insert(page);
}

// ---------------- BPlusTree ----------------
// 0x10046A00
raknet::ResendTree* raknet::ResendTree::Construct() {
    PagePool& pool = pagePool;
    pool.Construct();
    root = nullptr;
    leftmostLeaf = nullptr;
    return this;
}
// 0x10048680
void raknet::ResendTree::Destruct() {
    PagePool& pool = pagePool;
    Clear();
    pool.Destruct();
}
// 0x10046A20
void raknet::ResendTree::Preallocate(unsigned countNeeded) {
    PagePool& pool = pagePool;
    pool.Preallocate(countNeeded);
}
// 0x10043C20
bool raknet::ResendTree::IsEmpty() { return root == nullptr; }
// 0x100443C0
ResendPage* raknet::ResendTree::GetListHead() { return leftmostLeaf; }
// 0x10045670: total size of all leaves.
unsigned raknet::ResendTree::Size() {
    unsigned count = 0;
    for (ResendPage* cur = GetListHead(); cur; cur = cur->next) count += cur->size;
    return count;
}
// 0x100478A0
void raknet::ResendTree::Clear() {
    if (root) {
        FreePages();
        leftmostLeaf = nullptr;
        root = nullptr;
    }
}
// 0x10046B40: walks the tree breadth-first and returns every page to the pool.
void raknet::ResendTree::FreePages() {
    PagePool& pool = pagePool;
    PageQueue queue;
    queue.Construct();
    queue.Push(root);
    while (queue.Size()) {
        ResendPage* ptr = queue.Pop();
        if (!ptr->isLeaf)
            for (int i = 0; i < ptr->size + 1; i++) queue.Push(ptr->children[i]);
        pool.Release(ptr);
        ClearPageHeader(ptr);
    }
    queue.Destruct();
}

// 0x10044460: binary search for a key in a page. If it is missing, *out is where to insert it.
bool raknet::ResendTree::GetIndexOf(uint16_t key, ResendPage* page, int* out) {
    int index = page->size / 2;
    int upperBound = page->size - 1;
    int lowerBound = 0;
    while (true) {
        if (key == page->keys[index]) {
            *out = index;
            return true;
        }
        if (key < page->keys[index]) upperBound = index - 1;
        else lowerBound = index + 1;
        index = lowerBound + (upperBound - lowerBound) / 2;
        if (lowerBound > upperBound) {
            *out = lowerBound;
            return false;
        }
    }
}
// 0x100443D0
void raknet::ResendTree::DeleteFromPageAtIndex(int index, ResendPage* cur) {
    for (int i = index; i < cur->size - 1; i++) cur->keys[i] = cur->keys[i + 1];
    if (cur->isLeaf) {
        for (int i = index; i < cur->size - 1; i++) cur->data[i] = cur->data[i + 1];
    } else {
        for (int i = index; i < cur->size - 1; i++) cur->children[i + 1] = cur->children[i + 2];
    }
    cur->size--;
}
// 0x100447A0
bool raknet::ResendTree::CanRotateLeft(ResendPage* cur, int childIndex) {
    return childIndex > 0 && cur->children[childIndex - 1]->size < kOrder;
}
// 0x100447D0
bool raknet::ResendTree::CanRotateRight(ResendPage* cur, int childIndex) {
    return childIndex < cur->size && cur->children[childIndex + 1]->size < kOrder;
}
// 0x10044800: moves the last element of leaf childIndex to the front of its right neighbor.
void raknet::ResendTree::RotateRight(ResendPage* cur, int childIndex, ResendReturnAction* returnAction) {
    ResendPage* dest = cur->children[childIndex + 1];
    ResendPage* source = cur->children[childIndex];
    returnAction->key1 = dest->keys[0];
    for (int i = dest->size; i > 0; i--) {
        dest->keys[i] = dest->keys[i - 1];
        dest->data[i] = dest->data[i - 1];
    }
    dest->keys[0] = source->keys[source->size - 1];
    dest->data[0] = source->data[source->size - 1];
    dest->size++;
    source->size--;
    cur->keys[childIndex] = dest->keys[0];
    returnAction->key2 = dest->keys[0];
}
// 0x100448A0: moves the first element of leaf childIndex to the end of its left neighbor.
void raknet::ResendTree::RotateLeft(ResendPage* cur, int childIndex, ResendReturnAction* returnAction) {
    ResendPage* dest = cur->children[childIndex - 1];
    ResendPage* source = cur->children[childIndex];
    returnAction->key1 = source->keys[0];
    dest->keys[dest->size] = source->keys[0];
    dest->data[dest->size] = source->data[0];
    dest->size++;
    for (int i = 0; i < source->size - 1; i++) {
        source->keys[i] = source->keys[i + 1];
        source->data[i] = source->data[i + 1];
    }
    source->size--;
    cur->keys[childIndex - 1] = source->keys[0];
    returnAction->key2 = source->keys[0];
}
// 0x10044BD0
void raknet::ResendTree::ShiftNodeLeft(ResendPage* cur) {
    for (int i = 0; i < cur->size - 1; i++) cur->keys[i] = cur->keys[i + 1];
    if (cur->isLeaf) {
        InternalPacket** data = cur->data;   // the last step reads data[size]
        for (int i = 0; i < cur->size; i++) data[i] = data[i + 1];
    } else {
        for (int i = 0; i < cur->size; i++) cur->children[i] = cur->children[i + 1];
    }
    cur->size--;
}
// 0x10044C50
void raknet::ResendTree::ShiftNodeRight(ResendPage* cur) {
    for (int i = cur->size; i > 0; i--) cur->keys[i] = cur->keys[i - 1];
    if (cur->isLeaf) {
        for (int i = cur->size; i > 0; i--) cur->data[i] = cur->data[i - 1];
    } else {
        for (int i = cur->size + 1; i > 0; i--) cur->children[i] = cur->children[i - 1];
    }
    cur->size++;
}

// 0x10045CF0: inserts a key (with leaf data or a child page) into cur, splitting the page if it is full.
// Returns the new right page or nullptr.
ResendPage* raknet::ResendTree::InsertIntoNode(uint16_t key, InternalPacket* const& leafData, int insertionIndex,
                                               ResendPage* nodeData, ResendPage* cur, ResendReturnAction* returnAction) {
    if (cur->size < kOrder) {
        for (int i = cur->size; i > insertionIndex; i--) cur->keys[i] = cur->keys[i - 1];
        if (cur->isLeaf) {
            for (int i = cur->size; i > insertionIndex; i--) cur->data[i] = cur->data[i - 1];
        } else {
            for (int i = cur->size + 1; i > insertionIndex + 1; i--) cur->children[i] = cur->children[i - 1];
        }
        cur->keys[insertionIndex] = key;
        if (cur->isLeaf) cur->data[insertionIndex] = leafData;
        else cur->children[insertionIndex + 1] = nodeData;
        cur->size++;
        return nullptr;
    }

    PagePool& pool = pagePool;
    ResendPage* newPage = pool.Allocate();
    newPage->isLeaf = cur->isLeaf;
    if (cur->isLeaf) {
        newPage->next = cur->next;
        if (cur->next) cur->next->previous = newPage;
        newPage->previous = cur;
        cur->next = newPage;
    }

    if (insertionIndex >= kOrder / 2) {
        int destIndex = 0;
        int sourceIndex = kOrder / 2;
        for (; sourceIndex < insertionIndex; sourceIndex++, destIndex++) newPage->keys[destIndex] = cur->keys[sourceIndex];
        newPage->keys[destIndex++] = key;
        for (; sourceIndex < kOrder; sourceIndex++, destIndex++) newPage->keys[destIndex] = cur->keys[sourceIndex];

        destIndex = 0;
        sourceIndex = kOrder / 2;
        if (cur->isLeaf) {
            for (; sourceIndex < insertionIndex; sourceIndex++, destIndex++) newPage->data[destIndex] = cur->data[sourceIndex];
            newPage->data[destIndex++] = leafData;
            for (; sourceIndex < kOrder; sourceIndex++, destIndex++) newPage->data[destIndex] = cur->data[sourceIndex];
        } else {
            for (; sourceIndex < insertionIndex; sourceIndex++, destIndex++)
                newPage->children[destIndex] = cur->children[sourceIndex + 1];
            newPage->children[destIndex++] = nodeData;
            // sourceIndex + 1: there is one more child page than there are keys
            for (sourceIndex++; sourceIndex < cur->size + 1; sourceIndex++, destIndex++)
                newPage->children[destIndex] = cur->children[sourceIndex];
            // the first key of the new inner page moves up to the parent
            returnAction->action = ResendReturnAction::PUSH_KEY_TO_PARENT;
            returnAction->key1 = newPage->keys[0];
            for (int i = 0; i < destIndex - 1; i++) newPage->keys[i] = newPage->keys[i + 1];
        }
        cur->size = kOrder / 2;
        newPage->size = destIndex;
    } else {
        constexpr int kMoved = (kOrder + 1) / 2 + 1;   // 17
        for (int i = 0; i < kMoved; i++) newPage->keys[i] = cur->keys[i + (kOrder + 1) / 2 - 1];
        if (cur->isLeaf) {
            for (int i = 0; i < kMoved; i++) newPage->data[i] = cur->data[i + (kOrder + 1) / 2 - 1];
        } else {
            for (int i = 0; i < kMoved; i++) newPage->children[i] = cur->children[i + (kOrder + 1) / 2];
            returnAction->action = ResendReturnAction::PUSH_KEY_TO_PARENT;
            returnAction->key1 = newPage->keys[0];
            for (int i = 0; i < kMoved - 1; i++) newPage->keys[i] = newPage->keys[i + 1];
        }
        cur->size = (kOrder + 1) / 2 - 1;
        GetIndexOf(key, cur, &insertionIndex);
        InsertIntoNode(key, leafData, insertionIndex, nodeData, cur, returnAction);
        newPage->size = kMoved;
    }
    return newPage;
}

// 0x10046C40: goes down to a leaf and inserts. Before splitting a full leaf, tries to hand an element to its neighbor.
ResendPage* raknet::ResendTree::InsertBranchDown(uint16_t key, InternalPacket* const& data, ResendPage* cur,
                                                 ResendReturnAction* returnAction, bool* success) {
    int insertionIndex;
    const bool found = GetIndexOf(key, cur, &insertionIndex);
    const int branchIndex = found ? insertionIndex + 1 : insertionIndex;

    if (cur->isLeaf) {
        if (branchIndex == insertionIndex + 1) {
            *success = false;   // the key is already there
            return nullptr;
        }
        return InsertIntoNode(key, data, branchIndex, nullptr, cur, returnAction);
    }

    if (cur->children[branchIndex]->isLeaf == true && cur->children[branchIndex]->size == kOrder) {
        if (branchIndex == insertionIndex + 1) {
            *success = false;
            return nullptr;
        }
        if (CanRotateLeft(cur, branchIndex)) {
            returnAction->action = ResendReturnAction::REPLACE_KEY1_WITH_KEY2;
            if (key > cur->children[branchIndex]->keys[0]) {
                RotateLeft(cur, branchIndex, returnAction);
                int leafIndex;
                GetIndexOf(key, cur->children[branchIndex], &leafIndex);
                InsertIntoNode(key, data, leafIndex, nullptr, cur->children[branchIndex], nullptr);
            } else {
                // the new key becomes the first in the leaf and the old first one goes left
                ResendPage* source = cur->children[branchIndex];
                ResendPage* dest = cur->children[branchIndex - 1];
                returnAction->key1 = source->keys[0];
                returnAction->key2 = key;
                dest->keys[dest->size] = source->keys[0];
                dest->data[dest->size] = source->data[0];
                dest->size++;
                source->keys[0] = key;
                source->data[0] = data;
            }
            cur->keys[branchIndex - 1] = cur->children[branchIndex]->keys[0];
            return nullptr;
        }
        if (CanRotateRight(cur, branchIndex)) {
            returnAction->action = ResendReturnAction::REPLACE_KEY1_WITH_KEY2;
            if (key < cur->children[branchIndex]->keys[cur->children[branchIndex]->size - 1]) {
                RotateRight(cur, branchIndex, returnAction);
                int leafIndex;
                GetIndexOf(key, cur->children[branchIndex], &leafIndex);
                InsertIntoNode(key, data, leafIndex, nullptr, cur->children[branchIndex], nullptr);
            } else {
                returnAction->key1 = cur->children[branchIndex + 1]->keys[0];
                InsertIntoNode(key, data, 0, nullptr, cur->children[branchIndex + 1], nullptr);
                returnAction->key2 = key;
            }
            cur->keys[branchIndex] = cur->children[branchIndex + 1]->keys[0];
            return nullptr;
        }
    }

    ResendPage* newPage = InsertBranchDown(key, data, cur->children[branchIndex], returnAction, success);
    if (returnAction->action == ResendReturnAction::REPLACE_KEY1_WITH_KEY2 && branchIndex > 0 &&
        cur->keys[branchIndex - 1] == returnAction->key1)
        cur->keys[branchIndex - 1] = returnAction->key2;
    if (!newPage) return nullptr;
    if (newPage->isLeaf == false) {
        newPage->size--;
        return InsertIntoNode(returnAction->key1, data, branchIndex, newPage, cur, returnAction);
    }
    return InsertIntoNode(newPage->keys[0], data, branchIndex, newPage, cur, returnAction);
}

// 0x100477B0
bool raknet::ResendTree::Insert(uint16_t key, InternalPacket* const& data) {
    PagePool& pool = pagePool;
    if (root == nullptr) {
        root = pool.Allocate();
        root->isLeaf = true;
        leftmostLeaf = root;
        root->size = 1;
        root->keys[0] = key;
        root->data[0] = data;
        root->next = nullptr;
        root->previous = nullptr;
        return true;
    }
    bool success = true;
    ResendReturnAction returnAction;
    returnAction.action = ResendReturnAction::NO_ACTION;
    ResendPage* newPage = InsertBranchDown(key, data, root, &returnAction, &success);
    if (success == false) return false;
    if (newPage) {
        uint16_t newKey;
        if (newPage->isLeaf == false) {
            newKey = returnAction.key1;
            newPage->size--;
        } else {
            newKey = newPage->keys[0];
        }
        ResendPage* newRoot = pool.Allocate();
        newRoot->keys[0] = newKey;
        newRoot->isLeaf = false;
        newRoot->size = 1;
        newRoot->children[0] = root;
        newRoot->children[1] = newPage;
        root = newRoot;
    }
    return true;
}

// 0x100460E0: the child page at branchIndex is less than half full, so borrow from a neighbor or merge with it.
// Returns true if cur itself is now underfull.
bool raknet::ResendTree::FixUnderflow(int branchIndex, ResendPage* cur, uint16_t rightRootKey, ResendReturnAction* returnAction) {
    if (branchIndex > 0 && cur->children[branchIndex - 1]->size > kOrder / 2) {
        ResendPage* source = cur->children[branchIndex - 1];
        ResendPage* dest = cur->children[branchIndex];
        ShiftNodeRight(dest);
        if (dest->isLeaf) {
            dest->keys[0] = source->keys[source->size - 1];
            dest->data[0] = source->data[source->size - 1];
        } else {
            dest->children[0] = source->children[source->size];
            dest->keys[0] = cur->keys[branchIndex - 1];
        }
        cur->keys[branchIndex - 1] = source->keys[source->size - 1];
        source->size--;
        return false;
    }
    if (branchIndex < cur->size && cur->children[branchIndex + 1]->size > kOrder / 2) {
        ResendPage* source = cur->children[branchIndex + 1];
        ResendPage* dest = cur->children[branchIndex];
        if (dest->isLeaf) {
            dest->keys[dest->size] = source->keys[0];
            dest->data[dest->size] = source->data[0];
            cur->keys[branchIndex] = source->keys[1];
        } else {
            if (returnAction->action == ResendReturnAction::NO_ACTION) {
                returnAction->action = ResendReturnAction::SET_BRANCH_KEY;
                returnAction->key1 = dest->keys[0];
            }
            dest->keys[dest->size] = rightRootKey;
            dest->children[dest->size + 1] = source->children[0];
            cur->keys[branchIndex] = source->keys[0];
        }
        dest->size++;
        ShiftNodeLeft(source);
        return false;
    }

    // merge the right page into the left one
    ResendPage* left;
    ResendPage* right;
    if (branchIndex < cur->size) {
        left = cur->children[branchIndex];
        right = cur->children[branchIndex + 1];
    } else {
        left = cur->children[branchIndex - 1];
        right = cur->children[branchIndex];
    }
    if (left->isLeaf) {
        for (int i = 0; i < right->size; i++) {
            left->keys[left->size] = right->keys[i];
            left->data[left->size] = right->data[i];
            left->size++;
        }
    } else {
        left->keys[left->size] = rightRootKey;
        left->children[left->size + 1] = right->children[0];
        left->size++;
        for (int i = 0; i < right->size; i++) {
            left->keys[left->size] = right->keys[i];
            left->children[left->size + 1] = right->children[i + 1];
            left->size++;
        }
    }
    if (branchIndex < cur->size) DeleteFromPageAtIndex(branchIndex, cur);
    else if (branchIndex > 0) DeleteFromPageAtIndex(branchIndex - 1, cur);
    if (branchIndex == 0 && left->isLeaf) {
        returnAction->action = ResendReturnAction::SET_BRANCH_KEY;
        returnAction->key1 = left->keys[0];
    }
    if (right == leftmostLeaf) leftmostLeaf = right->next;
    if (right->isLeaf) {
        if (right->previous) right->previous->next = right->next;
        if (right->next) right->next->previous = right->previous;
    }
    PagePool& pool = pagePool;
    pool.Release(right);
    ClearPageHeader(right);
    return cur->size < kOrder / 2;
}

// 0x10046EC0
bool raknet::ResendTree::FindDeleteRebalance(uint16_t key, ResendPage* cur, bool* underflow, uint16_t rightRootKey,
                                             ResendReturnAction* returnAction, InternalPacket*& out) {
    int branchIndex;
    const bool found = GetIndexOf(key, cur, &branchIndex);
    const int childIndex = found ? branchIndex + 1 : branchIndex;

    if (cur->children[childIndex]->isLeaf) {
        int index;
        if (GetIndexOf(key, cur->children[childIndex], &index) == false) return false;
        out = cur->children[childIndex]->data[index];
        DeleteFromPageAtIndex(index, cur->children[childIndex]);
        if (index == 0) {
            if (childIndex > 0) cur->keys[childIndex - 1] = cur->children[childIndex]->keys[0];
            if (childIndex == 0) {
                returnAction->action = ResendReturnAction::SET_BRANCH_KEY;
                returnAction->key1 = cur->children[0]->keys[0];
            }
        }
        if (cur->children[childIndex]->size < kOrder / 2) {
            *underflow = true;
            *underflow = FixUnderflow(childIndex, cur, rightRootKey, returnAction);
        } else {
            *underflow = false;
        }
        return true;
    }

    uint16_t newRightRootKey = childIndex < cur->size ? cur->keys[childIndex] : cur->keys[childIndex - 1];
    if (FindDeleteRebalance(key, cur->children[childIndex], underflow, newRightRootKey, returnAction, out) == false) return false;
    newRightRootKey = childIndex < cur->size ? cur->keys[childIndex] : cur->keys[childIndex - 1];
    if (returnAction->action == ResendReturnAction::SET_BRANCH_KEY && childIndex != branchIndex) {
        returnAction->action = ResendReturnAction::NO_ACTION;
        cur->keys[branchIndex] = returnAction->key1;
        newRightRootKey = childIndex < cur->size ? cur->keys[childIndex] : cur->keys[childIndex - 1];
    }
    if (*underflow) *underflow = FixUnderflow(childIndex, cur, newRightRootKey, returnAction);
    return true;
}

// 0x100476D0
bool raknet::ResendTree::Delete(uint16_t key, InternalPacket*& out) {
    PagePool& pool = pagePool;
    if (root == nullptr) return false;
    ResendReturnAction returnAction;
    returnAction.action = ResendReturnAction::NO_ACTION;
    bool underflow = false;
    if (root == leftmostLeaf) {
        int index;
        if (GetIndexOf(key, root, &index) == false) return false;
        out = root->data[index];
        DeleteFromPageAtIndex(index, root);
        if (root->size == 0) {
            pool.Release(root);
            ClearPageHeader(root);
            root = nullptr;
            leftmostLeaf = nullptr;
        }
        return true;
    }
    if (FindDeleteRebalance(key, root, &underflow, root->keys[0], &returnAction, out) == false) return false;
    if (underflow && root->size == 0) {
        ResendPage* oldRoot = root;
        root = root->children[0];
        pool.Release(oldRoot);
        ClearPageHeader(oldRoot);
    }
    return true;
}

// ---------------- RangeList<uint16_t> ----------------
// 0x100475E0
bool raknet::RangeList::Deserialize(BitStream* in) {
    RangeOrderedList& ordered = ranges;
    ordered.Clear();
    unsigned short count;
    in->ReadCompressed(reinterpret_cast<uint8_t*>(&count), 16, true);
    uint8_t maxEqualToMin = 0;
    for (unsigned short i = 0; i < count; i++) {
        in->ReadBit(&maxEqualToMin);
        uint16_t min, max;
        if (in->ReadBits(&min, 16, true) == false) return false;
        if (maxEqualToMin == 0) {
            if (in->ReadBits(&max, 16, true) == false) return false;
            if (max < min) return false;
        } else {
            max = min;
        }
        const RangeNode node{min, max};
        ordered.InsertAtEnd(node);
    }
    return true;
}

void InjectReliabilityLayerBPlusTreeHooks() {
    RH_METHOD("Queue<ResendPage*>::Queue", 0x10044940, &raknet::PageQueue::Construct);
    RH_METHOD("Queue<ResendPage*>::~Queue", 0x10044970, &raknet::PageQueue::Destruct);
    RH_METHOD("Queue<ResendPage*>::Push", 0x10044990, &raknet::PageQueue::Push);
    RH_METHOD("List<ResendPage*>::List", 0x10044AA0, &raknet::PageList::Construct);
    RH_METHOD("List<ResendPage*>::~List", 0x10044AB0, &raknet::PageList::Destruct);
    RH_METHOD("List<ResendPage*>::Insert", 0x10044AE0, &raknet::PageList::Insert);

    RH_METHOD("MemoryPool<ResendPage>::MemoryPool", 0x10045900, &raknet::PagePool::Construct);
    RH_METHOD("MemoryPool<ResendPage>::~MemoryPool", 0x10045910, &raknet::PagePool::Destruct);
    RH_METHOD("MemoryPool<ResendPage>::Preallocate", 0x10045980, &raknet::PagePool::Preallocate);
    RH_METHOD("MemoryPool<ResendPage>::Allocate", 0x100459C0, &raknet::PagePool::Allocate);
    RH_METHOD("MemoryPool<ResendPage>::Release", 0x100459E0, &raknet::PagePool::Release);

    RH_METHOD("BPlusTree::IsEmpty", 0x10043C20, &raknet::ResendTree::IsEmpty);
    RH_METHOD("BPlusTree::GetListHead", 0x100443C0, &raknet::ResendTree::GetListHead);
    RH_METHOD("BPlusTree::DeleteFromPageAtIndex", 0x100443D0, &raknet::ResendTree::DeleteFromPageAtIndex);
    RH_METHOD("BPlusTree::GetIndexOf", 0x10044460, &raknet::ResendTree::GetIndexOf);
    RH_METHOD("BPlusTree::CanRotateLeft", 0x100447A0, &raknet::ResendTree::CanRotateLeft);
    RH_METHOD("BPlusTree::CanRotateRight", 0x100447D0, &raknet::ResendTree::CanRotateRight);
    RH_METHOD("BPlusTree::RotateRight", 0x10044800, &raknet::ResendTree::RotateRight);
    RH_METHOD("BPlusTree::RotateLeft", 0x100448A0, &raknet::ResendTree::RotateLeft);
    RH_METHOD("BPlusTree::ShiftNodeLeft", 0x10044BD0, &raknet::ResendTree::ShiftNodeLeft);
    RH_METHOD("BPlusTree::ShiftNodeRight", 0x10044C50, &raknet::ResendTree::ShiftNodeRight);
    RH_METHOD("BPlusTree::Size", 0x10045670, &raknet::ResendTree::Size);
    RH_METHOD("BPlusTree::InsertIntoNode", 0x10045CF0, &raknet::ResendTree::InsertIntoNode);
    RH_METHOD("BPlusTree::FixUnderflow", 0x100460E0, &raknet::ResendTree::FixUnderflow);
    RH_METHOD("BPlusTree::BPlusTree", 0x10046A00, &raknet::ResendTree::Construct);
    RH_METHOD("BPlusTree::Preallocate", 0x10046A20, &raknet::ResendTree::Preallocate);
    RH_METHOD("BPlusTree::FreePages", 0x10046B40, &raknet::ResendTree::FreePages);
    RH_METHOD("BPlusTree::InsertBranchDown", 0x10046C40, &raknet::ResendTree::InsertBranchDown);
    RH_METHOD("BPlusTree::FindDeleteRebalance", 0x10046EC0, &raknet::ResendTree::FindDeleteRebalance);
    RH_METHOD("BPlusTree::Delete", 0x100476D0, &raknet::ResendTree::Delete);
    RH_METHOD("BPlusTree::Insert", 0x100477B0, &raknet::ResendTree::Insert);
    RH_METHOD("BPlusTree::Clear", 0x100478A0, &raknet::ResendTree::Clear);
    RH_METHOD("BPlusTree::~BPlusTree", 0x10048680, &raknet::ResendTree::Destruct);

    RH_METHOD("RangeList::Deserialize", 0x100475E0, &raknet::RangeList::Deserialize);
}
