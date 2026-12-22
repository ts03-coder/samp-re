// RakNet 2.x DataStructures templates (DS_List.h, DS_Queue.h, DS_SingleProducerConsumer.h) with samp.dll's layout.
// Memory comes from samp.dll's CRT (the original frees arrays and nodes too). Instantiations are hooked through aliases,
// `using X = Tmpl<Arg>;`, which check_abi matches to the decorated template names.
#pragma once
#include <cstring>
#include "../core/Base.h"
#include "../core/OrigCrt.h"

namespace raknet {

template <class T>
T* NewArray(unsigned count) { return static_cast<T*>(samp::crt::New(count * sizeof(T))); }

// DataStructures::List<T> for pointer types T (grows with memcpy, same as in the original).
template <class T>
struct List {
    T* listArray;
    unsigned list_size;
    unsigned allocation_size;

    List* Construct() {
        allocation_size = 0;
        listArray = nullptr;
        list_size = 0;
        return this;
    }
    void Destruct() {
        if (allocation_size > 0) samp::crt::Delete(listArray);
    }
    void Insert(T input) {
        if (list_size == allocation_size) {
            if (allocation_size == 0) allocation_size = 16;
            else allocation_size *= 2;
            T* new_array = NewArray<T>(allocation_size);
            memcpy(new_array, listArray, list_size * sizeof(T));
            samp::crt::Delete(listArray);
            listArray = new_array;
        }
        listArray[list_size] = input;
        list_size++;
    }
    // Insert(input, position): inserts and shifts the tail (memmove).
    void InsertAt(T input, unsigned position) {
        if (list_size == allocation_size) {
            if (allocation_size == 0) allocation_size = 16;
            else allocation_size *= 2;
            T* new_array = NewArray<T>(allocation_size);
            memcpy(new_array, listArray, list_size * sizeof(T));
            samp::crt::Delete(listArray);
            listArray = new_array;
        }
        memmove(listArray + position + 1, listArray + position, (list_size - position) * sizeof(T));
        listArray[position] = input;
        list_size++;
    }
    void RemoveAtIndex(unsigned position) {
        if (position < list_size) {
            memmove(listArray + position, listArray + position + 1, (list_size - 1 - position) * sizeof(T));
            list_size--;
        }
    }
    void Clear(bool doNotDeallocate) {
        if (allocation_size == 0) return;
        if (allocation_size > 512 && doNotDeallocate == false) {
            samp::crt::Delete(listArray);
            allocation_size = 0;
            listArray = nullptr;
        }
        list_size = 0;
    }
    unsigned GetIndexOf(T input) {
        for (unsigned i = 0; i < list_size; i++)
            if (listArray[i] == input) return i;
        return 0xFFFFFFFF;   // MAX_UNSIGNED_LONG
    }
    // Replace(input, filler, position): past the end of the list, missing places are filled with filler.
    void Replace(T input, T filler, unsigned position) {
        if (list_size > 0 && position < list_size) {
            listArray[position] = input;
            return;
        }
        if (position >= allocation_size) {
            allocation_size = position + 1;
            T* new_array = NewArray<T>(allocation_size);
            memcpy(new_array, listArray, list_size * sizeof(T));
            samp::crt::Delete(listArray);
            listArray = new_array;
        }
        while (list_size < position) listArray[list_size++] = filler;
        listArray[list_size++] = input;
    }
    unsigned Size() const { return list_size; }
    T& operator[](unsigned position) { return listArray[position]; }
    T& At(unsigned position) { return listArray[position]; }   // operator[] for the hook
    void Del(unsigned num) { list_size -= num; }
};

// DataStructures::Queue<T>, starts with room for 16 elements.
template <class T>
struct Queue {
    T* array;
    unsigned head;
    unsigned tail;
    unsigned allocation_size;

    Queue* Construct() {
        allocation_size = 16;
        array = NewArray<T>(allocation_size);
        head = 0;
        tail = 0;
        return this;
    }
    void Destruct() {
        if (allocation_size > 0) samp::crt::Delete(array);
    }
    void Push(const T& input) {
        if (allocation_size == 0) {
            array = NewArray<T>(16);
            head = 0;
            tail = 1;
            array[0] = input;
            allocation_size = 16;
            return;
        }
        array[tail++] = input;
        if (tail == allocation_size) tail = 0;
        if (tail == head) {
            T* new_array = NewArray<T>(allocation_size * 2);
            for (unsigned counter = 0; counter < allocation_size; ++counter)
                new_array[counter] = array[(head + counter) % allocation_size];
            head = 0;
            tail = allocation_size;
            allocation_size *= 2;
            samp::crt::Delete(array);
            array = new_array;
        }
    }
    // Inserts at position index from the head: the elements before it move to the new head (without wrapping the index,
    // same as in the original).
    void PushAtHead(const T& input, unsigned index) {
        if (allocation_size == 0) {
            array = NewArray<T>(16);
            head = 0;
            tail = 1;
            array[0] = input;
            allocation_size = 16;
            return;
        }
        if (head == 0) head = allocation_size - 1;
        else --head;
        unsigned count = 0;
        for (; count < index; ++count) array[head + count] = array[head + count + 1];
        array[head + count] = input;
        if (tail == head) {
            T* new_array = NewArray<T>(allocation_size * 2);
            for (unsigned counter = 0; counter < allocation_size; ++counter)
                new_array[counter] = array[(head + counter) % allocation_size];
            tail = allocation_size;
            head = 0;
            allocation_size *= 2;
            samp::crt::Delete(array);
            array = new_array;
        }
    }
    unsigned Size() const { return head <= tail ? tail - head : allocation_size - head + tail; }
    T Pop() {
        if (++head == allocation_size) head = 0;
        if (head == 0) return array[allocation_size - 1];
        return array[head - 1];
    }
    T& operator[](unsigned position) {
        if (head + position >= allocation_size) return array[head + position - allocation_size];
        return array[head + position];
    }
    // Shrinks the array to the nearest power of two above the number of elements.
    void Compress() {
        if (allocation_size == 0) return;
        unsigned newAllocationSize = 1;
        while (newAllocationSize <= Size()) newAllocationSize <<= 1;
        T* new_array = NewArray<T>(newAllocationSize);
        for (unsigned counter = 0; counter < Size(); ++counter)
            new_array[counter] = array[(head + counter) % allocation_size];
        tail = Size();
        allocation_size = newAllocationSize;
        head = 0;
        samp::crt::Delete(array);
        array = new_array;
    }
    void ClearAndForceAllocation(int size) {
        samp::crt::Delete(array);
        array = NewArray<T>(size);
        allocation_size = size;
        head = 0;
        tail = 0;
    }
    void Clear() {
        if (allocation_size == 0) return;
        if (allocation_size > 32) {
            samp::crt::Delete(array);
            allocation_size = 0;
        }
        head = 0;
        tail = 0;
    }
};

// DataStructures::CircularLinkedList<T>: a circular doubly linked list with a current position.
template <class T>
struct CircularLinkedList {
    struct node {
        T item;
        node* previous;
        node* next;
    };
    unsigned list_size;
    node* root;
    node* position;

    CircularLinkedList* Construct() {
        root = nullptr;
        position = nullptr;
        list_size = 0;
        return this;
    }
    // Add: inserts after the current position; the position and root don't change.
    void Add(const T& input) {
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
            position = root;   // root doesn't change
            list_size = 2;
        } else {
            node* new_node = static_cast<node*>(samp::crt::New(sizeof(node)));
            new_node->item = input;
            new_node->previous = position;
            new_node->next = position->next;
            position->next->previous = new_node;
            position->next = new_node;
            list_size++;
        }
    }
    void End() {
        if (root) position = root->previous;
    }
    // Del: deletes the node at the current position, which then moves to the next one.
    void Del() {
        if (list_size == 0) return;
        if (list_size == 1) {
            samp::crt::Delete(root);
            root = position = nullptr;
            list_size = 0;
            return;
        }
        position->previous->next = position->next;
        position->next->previous = position->previous;
        node* new_position = position->next;
        if (position == root) root = new_position;
        samp::crt::Delete(position);
        position = new_position;
        list_size--;
    }
    void Clear() {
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
    T Pop() {
        T element = position->item;
        Del();
        return element;
    }
    void Destruct() { Clear(); }
};

// DataStructures::LinkedList<T>: non-circular iteration on top of CircularLinkedList.
template <class T>
struct LinkedList : CircularLinkedList<T> {
    LinkedList& Increment() {   // operator++()
        if (this->list_size != 0 && this->position->next != this->root) this->position = this->position->next;
        return *this;
    }
    LinkedList& PostIncrement(int) { return Increment(); }   // operator++(int)
};

// DataStructures::SingleProducerConsumer<T>: a ring of nodes, at least 8.
template <class T>
struct SingleProducerConsumer {
#pragma pack(push, 1)
    struct DataPlusPtr {
        T object;
        volatile bool readyToRead;
        DataPlusPtr* volatile next;
    };
#pragma pack(pop)
    static constexpr int kMinimumListSize = 8;

    DataPlusPtr* volatile readAheadPointer;    // +0x00
    DataPlusPtr* volatile writeAheadPointer;   // +0x04
    DataPlusPtr* volatile readPointer;         // +0x08
    DataPlusPtr* volatile writePointer;        // +0x0C
    unsigned readCount;                        // +0x10
    unsigned writeCount;                       // +0x14

    static DataPlusPtr* NewNode() { return static_cast<DataPlusPtr*>(samp::crt::New(sizeof(DataPlusPtr))); }

    SingleProducerConsumer* Construct() {
        readPointer = NewNode();
        writePointer = readPointer;
        readPointer->next = NewNode();
        for (int listSize = 2; listSize < kMinimumListSize; listSize++) {
            readPointer = readPointer->next;
            readPointer->next = NewNode();
        }
        readPointer->next->next = writePointer;   // close the ring
        readPointer = writePointer;
        readAheadPointer = readPointer;
        writeAheadPointer = writePointer;
        readCount = writeCount = 0;
        return this;
    }
    void Destruct() {
        readPointer = writeAheadPointer->next;
        while (readPointer != writeAheadPointer) {
            DataPlusPtr* next = readPointer->next;
            samp::crt::Delete(readPointer);
            readPointer = next;
        }
        samp::crt::Delete(readPointer);
    }
    T* WriteLock() {
        if (writeAheadPointer->next == readPointer || writeAheadPointer->next->readyToRead == true) {
            DataPlusPtr* originalNext = writeAheadPointer->next;
            writeAheadPointer->next = NewNode();
            writeAheadPointer->next->next = originalNext;
        }
        DataPlusPtr* last = writeAheadPointer;
        writeAheadPointer = writeAheadPointer->next;
        return &last->object;
    }
    void WriteUnlock() {
        writeCount++;
        writePointer->readyToRead = true;
        writePointer = writePointer->next;
    }
    T* ReadLock() {
        if (readAheadPointer == writePointer || readAheadPointer->readyToRead == false) return nullptr;
        DataPlusPtr* last = readAheadPointer;
        readAheadPointer = readAheadPointer->next;
        return &last->object;
    }
    void CancelReadLock(T* cancelToLocation) { readAheadPointer = reinterpret_cast<DataPlusPtr*>(cancelToLocation); }
    void ReadUnlock() {
        readCount++;
        readPointer->readyToRead = false;
        readPointer = readPointer->next;
    }
    void Clear() {
        // Shrinks the ring to kMinimumListSize nodes.
        writePointer = readPointer->next;
        int listSize = 1;
        DataPlusPtr* next = readPointer->next;
        while (next != readPointer) {
            listSize++;
            next = next->next;
        }
        while (listSize-- > kMinimumListSize) {
            next = writePointer->next;
            samp::crt::Delete(writePointer);
            writePointer = next;
        }
        readPointer->next = writePointer;
        writePointer = readPointer;
        readAheadPointer = readPointer;
        writeAheadPointer = writePointer;
        readCount = writeCount = 0;
    }
};

} // namespace raknet
