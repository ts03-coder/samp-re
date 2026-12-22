// Paul E. Jones' SHA1 class (sha1.cpp) as compiled into samp.dll: 0x10063360–0x10063BB0.
// Layout, 0x68 bytes: +0 vtable 0x100E993C, +4 H[5], +18 Length_Low, +1C Length_High, +20 Message_Block[64],
// +60 Message_Block_Index, +64 Computed, +65 Corrupted.
#include "../core/Base.h"
#include "../core/Hook.h"

struct SHA1 {
    uintptr_t vtbl;
    uint32_t H[5];
    uint32_t Length_Low;
    uint32_t Length_High;
    uint8_t Message_Block[64];
    int Message_Block_Index;
    bool Computed;
    bool Corrupted;

    SHA1* Construct();
    void Destruct();
    SHA1* ScalarDelete(uint8_t flags);
    void Reset();
    bool Result(uint32_t* message_digest_array);
    void Input(const uint8_t* message_array, unsigned length);
    void InputChars(const char* message_array, unsigned length);
    void ProcessMessageBlock();
    void PadMessage();
    uint32_t CircularShift(int bits, uint32_t word);
};
VALIDATE_SIZE(SHA1, 0x68);

namespace {
inline uint32_t Rol(int bits, uint32_t word) { return (word << bits) | (word >> (32 - bits)); }
}

// 0x100633D0
SHA1* SHA1::Construct() {
    vtbl = samp::VA(0x100E993C);
    Reset();
    return this;
}
// 0x10063360
void SHA1::Destruct() { vtbl = samp::VA(0x100E993C); }
// 0x100633E0
SHA1* SHA1::ScalarDelete(uint8_t flags) {
    SHA1::Destruct();
    if (flags & 1) samp::Cdecl<void>(0x100C6CC3, this);   // crt::Delete samp.dll
    return this;
}
// 0x10063370
void SHA1::Reset() {
    Length_Low = 0;
    Length_High = 0;
    Message_Block_Index = 0;
    H[0] = 0x67452301;
    H[1] = 0xEFCDAB89;
    H[2] = 0x98BADCFE;
    H[3] = 0x10325476;
    H[4] = 0xC3D2E1F0;
    Computed = false;
    Corrupted = false;
}
// 0x10063AF0
bool SHA1::Result(uint32_t* message_digest_array) {
    if (Corrupted) return false;
    if (!Computed) {
        PadMessage();
        Computed = true;
    }
    for (int i = 0; i < 5; ++i) message_digest_array[i] = H[i];
    return true;
}
// 0x10063B40
void SHA1::Input(const uint8_t* message_array, unsigned length) {
    if (!length) return;
    if (Computed || Corrupted) {
        Corrupted = true;
        return;
    }
    while (length-- && !Corrupted) {
        Message_Block[Message_Block_Index++] = *message_array;
        Length_Low += 8;
        if (Length_Low == 0) {
            ++Length_High;
            if (Length_High == 0) Corrupted = true;
        }
        if (Message_Block_Index == 64) ProcessMessageBlock();
        ++message_array;
    }
}
// 0x10063BB0: Input(const char*, unsigned), a jmp to the unsigned char version.
void SHA1::InputChars(const char* message_array, unsigned length) {
    Input(reinterpret_cast<const uint8_t*>(message_array), length);
}
// 0x10063400
void SHA1::ProcessMessageBlock() {
    const uint32_t K[] = {0x5A827999, 0x6ED9EBA1, 0x8F1BBCDC, 0xCA62C1D6};
    uint32_t W[80];
    for (int t = 0; t < 16; ++t) {
        W[t] = static_cast<uint32_t>(Message_Block[t * 4]) << 24;
        W[t] |= static_cast<uint32_t>(Message_Block[t * 4 + 1]) << 16;
        W[t] |= static_cast<uint32_t>(Message_Block[t * 4 + 2]) << 8;
        W[t] |= static_cast<uint32_t>(Message_Block[t * 4 + 3]);
    }
    for (int t = 16; t < 80; ++t) W[t] = Rol(1, W[t - 3] ^ W[t - 8] ^ W[t - 14] ^ W[t - 16]);
    uint32_t A = H[0], B = H[1], C = H[2], D = H[3], E = H[4], temp;
    for (int t = 0; t < 20; ++t) {
        temp = Rol(5, A) + ((B & C) | ((~B) & D)) + E + W[t] + K[0];
        E = D; D = C; C = Rol(30, B); B = A; A = temp;
    }
    for (int t = 20; t < 40; ++t) {
        temp = Rol(5, A) + (B ^ C ^ D) + E + W[t] + K[1];
        E = D; D = C; C = Rol(30, B); B = A; A = temp;
    }
    for (int t = 40; t < 60; ++t) {
        temp = Rol(5, A) + ((B & C) | (B & D) | (C & D)) + E + W[t] + K[2];
        E = D; D = C; C = Rol(30, B); B = A; A = temp;
    }
    for (int t = 60; t < 80; ++t) {
        temp = Rol(5, A) + (B ^ C ^ D) + E + W[t] + K[3];
        E = D; D = C; C = Rol(30, B); B = A; A = temp;
    }
    H[0] += A;
    H[1] += B;
    H[2] += C;
    H[3] += D;
    H[4] += E;
    Message_Block_Index = 0;
}
// 0x10063A30
void SHA1::PadMessage() {
    if (Message_Block_Index > 55) {
        Message_Block[Message_Block_Index++] = 0x80;
        while (Message_Block_Index < 64) Message_Block[Message_Block_Index++] = 0;
        ProcessMessageBlock();
        while (Message_Block_Index < 56) Message_Block[Message_Block_Index++] = 0;
    } else {
        Message_Block[Message_Block_Index++] = 0x80;
        while (Message_Block_Index < 56) Message_Block[Message_Block_Index++] = 0;
    }
    Message_Block[56] = static_cast<uint8_t>(Length_High >> 24);
    Message_Block[57] = static_cast<uint8_t>(Length_High >> 16);
    Message_Block[58] = static_cast<uint8_t>(Length_High >> 8);
    Message_Block[59] = static_cast<uint8_t>(Length_High);
    Message_Block[60] = static_cast<uint8_t>(Length_Low >> 24);
    Message_Block[61] = static_cast<uint8_t>(Length_Low >> 16);
    Message_Block[62] = static_cast<uint8_t>(Length_Low >> 8);
    Message_Block[63] = static_cast<uint8_t>(Length_Low);
    ProcessMessageBlock();
}
// 0x100633B0: never called (ProcessMessageBlock has it inlined).
uint32_t SHA1::CircularShift(int bits, uint32_t word) { return Rol(bits, word); }

void InjectSha1Hooks() {
    RH_METHOD("SHA1::~SHA1", 0x10063360, &SHA1::Destruct);
    RH_METHOD("SHA1::Reset", 0x10063370, &SHA1::Reset);
    RH_METHOD("SHA1::CircularShift", 0x100633B0, &SHA1::CircularShift);
    RH_METHOD("SHA1::SHA1", 0x100633D0, &SHA1::Construct);
    RH_METHOD("SHA1::ScalarDelete", 0x100633E0, &SHA1::ScalarDelete);
    RH_METHOD("SHA1::ProcessMessageBlock", 0x10063400, &SHA1::ProcessMessageBlock);
    RH_METHOD("SHA1::PadMessage", 0x10063A30, &SHA1::PadMessage);
    RH_METHOD("SHA1::Result", 0x10063AF0, &SHA1::Result);
    RH_METHOD("SHA1::Input", 0x10063B40, &SHA1::Input);
    RH_METHOD("SHA1::Input(char)", 0x10063BB0, &SHA1::InputChars);
}
