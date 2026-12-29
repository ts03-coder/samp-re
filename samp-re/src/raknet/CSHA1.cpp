// CSHA1. Dead code, not rebuilt: HashFile 0x10052CD0, ReportHash 0x10052EB0, GetHash(copy) 0x10053020.
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "CSHA1.h"

namespace {
constexpr uint32_t Rol(uint32_t value, int bits) { return (value << bits) | (value >> (32 - bits)); }
constexpr uint32_t ByteSwap(uint32_t v) { return (Rol(v, 24) & 0xFF00FF00) | (Rol(v, 8) & 0x00FF00FF); }
} // namespace

// 0x10053060
raknet::CSHA1* raknet::CSHA1::ConstructImpl() {
    vtbl = samp::VA(0x100E9358);
    Reset();
    return this;
}
// 0x10053070
void raknet::CSHA1::DestructImpl() {
    vtbl = samp::VA(0x100E9358);
    Reset();
}
// 0x10053080
raknet::CSHA1* raknet::CSHA1::ScalarDeletingDestructor(unsigned flags) {
    Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}
// 0x10050FB0
void raknet::CSHA1::ResetImpl() {
    state[0] = 0x67452301;
    state[1] = 0xEFCDAB89;
    state[2] = 0x98BADCFE;
    state[3] = 0x10325476;
    state[4] = 0xC3D2E1F0;
    count[0] = 0;
    count[1] = 0;
}
// 0x10050FE0: one block. The original has all 80 rounds unrolled.
void raknet::CSHA1::Transform(uint32_t* pState, const uint8_t* pBuffer) {
    memcpy(block, pBuffer, sizeof(block));
    uint32_t a = pState[0], b = pState[1], c = pState[2], d = pState[3], e = pState[4];
    for (int i = 0; i < 80; i++) {
        uint32_t& w = block[i & 15];
        if (i < 16) w = ByteSwap(w);
        else w = Rol(block[(i + 13) & 15] ^ block[(i + 8) & 15] ^ block[(i + 2) & 15] ^ w, 1);
        uint32_t f;
        if (i < 20) f = ((b & (c ^ d)) ^ d) + 0x5A827999;
        else if (i < 40) f = (b ^ c ^ d) + 0x6ED9EBA1;
        else if (i < 60) f = (((b | c) & d) | (b & c)) + 0x8F1BBCDC;
        else f = (b ^ c ^ d) + 0xCA62C1D6;
        const uint32_t next = f + w + Rol(a, 5) + e;
        e = d;
        d = c;
        c = Rol(b, 30);
        b = a;
        a = next;
    }
    pState[0] += a;
    pState[1] += b;
    pState[2] += c;
    pState[3] += d;
    pState[4] += e;
}
// 0x10052C00
void raknet::CSHA1::UpdateImpl(const uint8_t* data, unsigned length) {
    unsigned j = (count[0] >> 3) & 63;
    count[0] += length << 3;
    if (count[0] < length << 3) count[1]++;
    count[1] += length >> 29;
    unsigned i = 0;
    if (j + length > 63) {
        i = 64 - j;
        memcpy(&buffer[j], data, i);
        Transform(state, buffer);
        for (; i + 63 < length; i += 64) Transform(state, &data[i]);
        j = 0;
    }
    memcpy(&buffer[j], &data[i], length - i);
}
// 0x10052DB0
void raknet::CSHA1::FinalImpl() {
    uint8_t finalcount[8];
    for (unsigned i = 0; i < 8; i++) finalcount[i] = static_cast<uint8_t>(count[i >= 4 ? 0 : 1] >> ((3 - (i & 3)) * 8));
    Update(reinterpret_cast<const uint8_t*>("\200"), 1);
    while ((count[0] & 504) != 448) Update(reinterpret_cast<const uint8_t*>("\0"), 1);
    Update(finalcount, 8);
    for (unsigned i = 0; i < 20; i++) digest[i] = static_cast<uint8_t>(state[i >> 2] >> ((3 - (i & 3)) * 8));

    // Wipe the temporary data (SHA1_WIPE_VARIABLES).
    memset(buffer, 0, sizeof(buffer));
    memset(state, 0, sizeof(state));
    memset(count, 0, sizeof(count));
    Transform(state, buffer);
}
// 0x10053050
uint8_t* raknet::CSHA1::GetHashImpl() { return digest; }

void InjectCSHA1Hooks() {
    RH_METHOD("CSHA1::CSHA1", 0x10053060, &raknet::CSHA1::ConstructImpl);
    RH_METHOD("CSHA1::~CSHA1", 0x10053070, &raknet::CSHA1::DestructImpl);
    RH_METHOD("CSHA1::ScalarDeletingDestructor", 0x10053080, &raknet::CSHA1::ScalarDeletingDestructor);
    RH_METHOD("CSHA1::Reset", 0x10050FB0, &raknet::CSHA1::ResetImpl);
    RH_METHOD("CSHA1::Transform", 0x10050FE0, &raknet::CSHA1::Transform);
    RH_METHOD("CSHA1::Update", 0x10052C00, &raknet::CSHA1::UpdateImpl);
    RH_METHOD("CSHA1::Final", 0x10052DB0, &raknet::CSHA1::FinalImpl);
    RH_METHOD("CSHA1::GetHash", 0x10053050, &raknet::CSHA1::GetHashImpl);
}
