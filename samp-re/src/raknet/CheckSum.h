// RakNet CheckSum (CheckSum.h). RakNet in samp.dll is built with 1-byte packing, so sum is at +6.
#pragma once
#include "../core/Base.h"

namespace raknet {
#pragma pack(push, 1)
class CheckSum {
public:
    CheckSum() : r(55665), c1(52845), c2(22719), sum(0) {}   // Clear(), inlined in the original
    void AddByte(uint8_t value);                             // 0x1001FAA0
    void AddBuffer(const uint8_t* b, unsigned length);       // 0x1001FAE0
    uint32_t Get() const { return sum; }

private:
    uint16_t r;    // +0
    uint16_t c1;   // +2
    uint16_t c2;   // +4
    uint32_t sum;  // +6
};
#pragma pack(pop)
VALIDATE_SIZE(CheckSum, 0x0A);
} // namespace raknet
