// RakNet InternalPacketPool: reuses the InternalPacket structures of the reliability layer.
#pragma once
#include "../core/Base.h"

namespace raknet {
struct InternalPacket;
constexpr size_t kInternalPacketSize = 0x37;

// DataStructures::Queue<InternalPacket*>.
struct InternalPacketQueue {
    InternalPacket** array;
    unsigned head;
    unsigned tail;
    unsigned allocation_size;

    InternalPacketQueue* Construct() { return samp::Thiscall<InternalPacketQueue*>(0x1002E1B0, this); }
    void Destruct() { samp::Thiscall<void>(0x1002E1E0, this); }
    void Push(InternalPacket* const& input) { samp::Thiscall<void>(0x1002E200, this, &input); }
    void ClearAndForceAllocation(int size) { samp::Thiscall<void>(0x1002E310, this, size); }
    unsigned Size() const { return head <= tail ? tail - head : allocation_size - head + tail; }
    InternalPacket* Pop() {
        if (++head == allocation_size) head = 0;
        return head == 0 ? array[allocation_size - 1] : array[head - 1];
    }

    // Implementations of the methods above that are called through their original addresses.
    InternalPacketQueue* ConstructImpl();
    void DestructImpl();
    void PushImpl(InternalPacket* const& input);
    void ClearAndForceAllocationImpl(int size);
};

class InternalPacketPool {
public:
    InternalPacketPool* Construct() { return samp::Thiscall<InternalPacketPool*>(0x1002E350, this); }
    void Destruct() { samp::Thiscall<void>(0x1002E450, this); }
    void ReleasePointer(InternalPacket* p) { samp::Thiscall<void>(0x1002E430, this, p); }
    void ClearPool() { samp::Thiscall<void>(0x1002E3C0, this); }
    InternalPacket* GetPointer() { return samp::Thiscall<InternalPacket*>(0x10044CC0, this); }

    // Implementations of the methods above that are called through their original addresses.
    InternalPacketPool* ConstructImpl();
    void ClearPoolImpl();
    void ReleasePointerImpl(InternalPacket* p);
    void DestructImpl();
    InternalPacket* GetPointerImpl();
private:
    InternalPacketQueue pool;
};
VALIDATE_SIZE(InternalPacketPool, 0x10);
} // namespace raknet
