// RakNet Rand.cpp: Shawn Cokus' version of the MT19937 Mersenne Twister (seedMT/reloadMT/randomMT), plus RakSleep.
// The generator state lives in samp.dll globals: state[625] 0x10118DB0, next 0x10119774, left 0x100FE7EC (starts at -1).
#include "../core/Base.h"
#include "../core/Hook.h"
#include "ReliabilityLayer.h"

namespace {
constexpr int N = 624;               // state length
constexpr int M = 397;               // period offset
constexpr uint32_t K = 0x9908B0DFu;  // magic constant

uint32_t* State() { return &samp::Var<uint32_t>(0x10118DB0); }
uint32_t*& Next() { return samp::Var<uint32_t*>(0x10119774); }
int& Left() { return samp::Var<int>(0x100FE7EC); }

uint32_t HiBit(uint32_t u) { return u & 0x80000000u; }
uint32_t LoBit(uint32_t u) { return u & 1u; }
uint32_t LoBits(uint32_t u) { return u & 0x7FFFFFFFu; }
uint32_t MixBits(uint32_t u, uint32_t v) { return HiBit(u) | LoBits(v); }
uint32_t Temper(uint32_t y) {
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680u;
    y ^= (y << 15) & 0xEFC60000u;
    return y ^ (y >> 18);
}
} // namespace

// 0x10043360: Sleep (samp.dll's import).
void __cdecl raknet::RakSleep(unsigned ms) { samp::Stdcall<void>(samp::Var<uintptr_t>(0x100E5254), ms); }

// 0x10043370
void __cdecl raknet::seedMT(uint32_t seed) {
    uint32_t x = seed | 1u;
    uint32_t* s = State();
    Left() = 0;
    *s++ = x;
    for (int j = N; --j;) *s++ = (x *= 69069u);
}

// 0x100433A0: refills the state and returns the first number of the new block.
uint32_t __cdecl raknet::reloadMT() {
    uint32_t* state = State();
    uint32_t *p0 = state, *p2 = state + 2, *pM = state + M, s0, s1;
    int j;
    if (Left() < -1) seedMT(4357u);
    Left() = N - 1;
    Next() = state + 1;
    for (s0 = state[0], s1 = state[1], j = N - M + 1; --j; s0 = s1, s1 = *p2++)
        *p0++ = *pM++ ^ (MixBits(s0, s1) >> 1) ^ (LoBit(s1) ? K : 0u);
    for (pM = state, j = M; --j; s0 = s1, s1 = *p2++)
        *p0++ = *pM++ ^ (MixBits(s0, s1) >> 1) ^ (LoBit(s1) ? K : 0u);
    s1 = state[0];
    *p0 = *pM ^ (MixBits(s0, s1) >> 1) ^ (LoBit(s1) ? K : 0u);
    return Temper(s1);
}

// 0x100434C0
uint32_t __cdecl raknet::randomMT() {
    if (--Left() < 0) return reloadMT();
    return Temper(*Next()++);
}

// 0x10043510 — [0, 1).
float __cdecl raknet::frandomMT() { return static_cast<float>(static_cast<double>(randomMT()) / 4294967296.0); }

void InjectRandHooks() {
    RH_FN("RakSleep", 0x10043360, &raknet::RakSleep);
    RH_FN("seedMT", 0x10043370, &raknet::seedMT);
    RH_FN("reloadMT", 0x100433A0, &raknet::reloadMT);
    RH_FN("randomMT", 0x100434C0, &raknet::randomMT);
    RH_FN("frandomMT", 0x10043510, &raknet::frandomMT);
}
