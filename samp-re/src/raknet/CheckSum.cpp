// RakNet CheckSum (CheckSum.cpp). samp.dll builds RakNet with packing 1, so sum is at +6.
#include "../core/Base.h"
#include "../core/Hook.h"

#include "CheckSum.h"

// 0x1001FAA0 — Add(unsigned char).
void raknet::CheckSum::AddByte(uint8_t value) {
    const uint8_t cipher = static_cast<uint8_t>(value ^ (r >> 8));
    r = static_cast<uint16_t>((cipher + r) * c1 + c2);
    sum += cipher;
}

// 0x1001FAE0 — Add(unsigned char*, unsigned).
void raknet::CheckSum::AddBuffer(const uint8_t* b, unsigned length) {
    for (unsigned i = 0; i < length; ++i) AddByte(b[i]);
}

void InjectCheckSumHooks() {
    RH_METHOD("CheckSum::AddByte", 0x1001FAA0, &raknet::CheckSum::AddByte);
    RH_METHOD("CheckSum::AddBuffer", 0x1001FAE0, &raknet::CheckSum::AddBuffer);
}
