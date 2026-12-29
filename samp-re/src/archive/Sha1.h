// Paul E. Jones' SHA1 class, see Sha1.cpp.
#pragma once
#include "../core/Base.h"

struct SHA1 {
    uintptr_t vtbl;
    uint32_t H[5];
    uint32_t Length_Low;
    uint32_t Length_High;
    uint8_t Message_Block[64];
    int Message_Block_Index;
    bool Computed;
    bool Corrupted;

    SHA1* Construct() { return samp::Thiscall<SHA1*>(0x100633D0, this); }
    void Destruct() { samp::Thiscall<void>(0x10063360, this); }
    SHA1* ScalarDelete(uint8_t flags);
    void Reset();
    bool Result(uint32_t* message_digest_array) { return samp::Thiscall<bool>(0x10063AF0, this, message_digest_array); }
    void Input(const uint8_t* message_array, unsigned length);
    void InputChars(const char* message_array, unsigned length) { samp::Thiscall<void>(0x10063BB0, this, message_array, length); }
    void ProcessMessageBlock();
    void PadMessage();
    uint32_t CircularShift(int bits, uint32_t word);

    // Implementations of the methods above that are called through their original addresses.
    void DestructImpl();
    SHA1* ConstructImpl();
    bool ResultImpl(uint32_t* message_digest_array);
    void InputCharsImpl(const char* message_array, unsigned length);
};
VALIDATE_SIZE(SHA1, 0x68);
