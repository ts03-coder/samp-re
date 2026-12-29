// RakNet InternalPacketPool (InternalPacketPool.cpp) and its DataStructures::Queue<InternalPacket*>.
// samp.dll's InternalPacket (packing 1) is 0x37 bytes. Memory comes from samp.dll's CRT (the original frees packets too).
#include "../core/Base.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "InternalPacketPool.h"

// 0x1002E1B0
raknet::InternalPacketQueue* raknet::InternalPacketQueue::ConstructImpl() {
    allocation_size = 16;
    array = static_cast<InternalPacket**>(samp::crt::New(16 * sizeof(InternalPacket*)));
    head = 0;
    tail = 0;
    return this;
}
// 0x1002E1E0
void raknet::InternalPacketQueue::DestructImpl() {
    if (allocation_size > 0) samp::crt::Delete(array);
}
// 0x1002E200
void raknet::InternalPacketQueue::PushImpl(InternalPacket* const& input) {
    if (allocation_size == 0) {
        array = static_cast<InternalPacket**>(samp::crt::New(16 * sizeof(InternalPacket*)));
        head = 0;
        tail = 1;
        array[0] = input;
        allocation_size = 16;
        return;
    }
    array[tail++] = input;
    if (tail == allocation_size) tail = 0;
    if (tail == head) {
        auto** new_array = static_cast<InternalPacket**>(samp::crt::New(allocation_size * 2 * sizeof(InternalPacket*)));
        for (unsigned counter = 0; counter < allocation_size; ++counter)
            new_array[counter] = array[(head + counter) % allocation_size];
        head = 0;
        tail = allocation_size;
        allocation_size *= 2;
        samp::crt::Delete(array);
        array = new_array;
    }
}
// 0x1002E310
void raknet::InternalPacketQueue::ClearAndForceAllocationImpl(int size) {
    samp::crt::Delete(array);
    array = static_cast<InternalPacket**>(samp::crt::New(size * sizeof(InternalPacket*)));
    allocation_size = size;
    head = 0;
    tail = 0;
}

// 0x1002E350: a reserve of 64 packets.
raknet::InternalPacketPool* raknet::InternalPacketPool::ConstructImpl() {
    pool.InternalPacketQueue::Construct();
    pool.ClearAndForceAllocation(64);
    for (int i = 0; i < 64; ++i) {
        InternalPacket* p = static_cast<InternalPacket*>(samp::crt::New(kInternalPacketSize));
        pool.Push(p);
    }
    return this;
}
// 0x1002E3C0
void raknet::InternalPacketPool::ClearPoolImpl() {
    while (pool.Size()) samp::crt::Delete(pool.Pop());
}
// 0x1002E430
void raknet::InternalPacketPool::ReleasePointerImpl(InternalPacket* p) {
    if (p == nullptr) return;
    pool.Push(p);
}
// 0x10044CC0 (instantiated next to ReliabilityLayer)
raknet::InternalPacket* raknet::InternalPacketPool::GetPointerImpl() {
    if (pool.Size() == 0) return static_cast<InternalPacket*>(samp::crt::New(kInternalPacketSize));
    return pool.Pop();
}
// 0x1002E450
void raknet::InternalPacketPool::DestructImpl() {
    ClearPool();
    pool.InternalPacketQueue::Destruct();
}

void InjectInternalPacketPoolHooks() {
    RH_METHOD("InternalPacketQueue::InternalPacketQueue", 0x1002E1B0, &raknet::InternalPacketQueue::ConstructImpl);
    RH_METHOD("InternalPacketQueue::~InternalPacketQueue", 0x1002E1E0, &raknet::InternalPacketQueue::DestructImpl);
    RH_METHOD("InternalPacketQueue::Push", 0x1002E200, &raknet::InternalPacketQueue::PushImpl);
    RH_METHOD("InternalPacketQueue::ClearAndForceAllocation", 0x1002E310, &raknet::InternalPacketQueue::ClearAndForceAllocationImpl);
    RH_METHOD("InternalPacketPool::InternalPacketPool", 0x1002E350, &raknet::InternalPacketPool::ConstructImpl);
    RH_METHOD("InternalPacketPool::ClearPool", 0x1002E3C0, &raknet::InternalPacketPool::ClearPoolImpl);
    RH_METHOD("InternalPacketPool::ReleasePointer", 0x1002E430, &raknet::InternalPacketPool::ReleasePointerImpl);
    RH_METHOD("InternalPacketPool::GetPointer", 0x10044CC0, &raknet::InternalPacketPool::GetPointerImpl);
    RH_METHOD("InternalPacketPool::~InternalPacketPool", 0x1002E450, &raknet::InternalPacketPool::DestructImpl);
}
