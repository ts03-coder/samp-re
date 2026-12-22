// BigTypes.h from RakNet 2.x (the big library, used by RSA): long numbers made of 32-bit words, lowest word first.
// u128 = 4 words, u256 = 8, u512 = 16. In samp.dll the templates are expanded into separate cdecl functions,
// 0x100393B0–0x10039F51. The original adds and subtracts with inline assembly (adc/sbb); here it is done in 64 bits.
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"

#include "RSACrypt.h"

namespace {
using big::Word;

// a > b, comparing from the highest word.
template <int N>
bool GreaterN(const Word* a, const Word* b) {
    for (int i = N - 1; i >= 0; --i) {
        if (a[i] > b[i]) return true;
        if (a[i] < b[i]) return false;
    }
    return false;
}
// --n: the borrow carries on while the word was zero.
template <int N>
void DecrementN(Word* n) {
    for (int i = 0; i < N; ++i)
        if (n[i]-- != 0) break;
}
template <int N>
void AddN(Word* a, const Word* b) {
    uint64_t carry = 0;
    for (int i = 0; i < N; ++i) {
        const uint64_t s = static_cast<uint64_t>(a[i]) + b[i] + carry;
        a[i] = static_cast<Word>(s);
        carry = s >> 32;
    }
}
template <int N>
void SubtractN(Word* a, const Word* b) {
    uint64_t borrow = 0;
    for (int i = 0; i < N; ++i) {
        const uint64_t d = static_cast<uint64_t>(a[i]) - b[i] - borrow;
        a[i] = static_cast<Word>(d);
        borrow = (d >> 32) & 1;
    }
}
// n <<= bits: whole words first (the low ones become zero), then the remaining bits.
template <int N>
void ShiftLeftN(Word* n, unsigned bits) {
    const unsigned words = bits >> 5;
    bits &= 31;
    if (words) {
        for (int i = N - 1 - static_cast<int>(words); i >= 0; --i) n[i + words] = n[i];
        memset(n, 0, words * sizeof(Word));   // same as in the original, not limited by N
    }
    if (bits) {
        Word carry = 0;
        for (int i = 0; i < N; ++i) {
            const Word w = n[i];
            n[i] = (w << bits) | carry;
            carry = w >> (32 - bits);
        }
    }
}
template <int N>
void ShiftLeft1N(Word* n) {
    Word carry = 0;
    for (int i = 0; i < N; ++i) {
        const Word w = n[i];
        n[i] = (w << 1) | carry;
        carry = w >> 31;
    }
}
template <int N>
void ShiftRight1N(Word* n) {
    Word carry = 0;
    for (int i = N - 1; i >= 0; --i) {
        const Word w = n[i];
        n[i] = (w >> 1) | carry;
        carry = w << 31;
    }
}
// a = a * b by shifting and adding: a is shifted lazily, by the number of bits collected so far.
template <int N, int M>
void MultiplyN(Word* a, const Word* b, void(__cdecl* Shift)(Word*, unsigned), void(__cdecl* Add)(Word*, const Word*)) {
    Word addend[N];
    memcpy(addend, a, sizeof(addend));
    memset(a, 0, sizeof(addend));
    unsigned shift = 0;
    for (int ii = 0; ii < M; ++ii) {
        Word word = b[ii];
        uint16_t left = 32;
        while (word) {
            if (word & 1) {
                if (shift) {
                    Shift(addend, shift);
                    shift = 0;
                }
                Add(a, addend);
            }
            word >>= 1;
            ++shift;
            --left;
        }
        shift += left;
    }
}
} // namespace

bool __cdecl big::Greater128(const Word* a, const Word* b) { return GreaterN<4>(a, b); }
bool __cdecl big::Greater256(const Word* a, const Word* b) { return GreaterN<8>(a, b); }
bool __cdecl big::Greater512(const Word* a, const Word* b) { return GreaterN<16>(a, b); }
void __cdecl big::Decrement128(Word* n) { DecrementN<4>(n); }
void __cdecl big::Decrement256(Word* n) { DecrementN<8>(n); }
void __cdecl big::Decrement512(Word* n) { DecrementN<16>(n); }
void __cdecl big::Add128(Word* a, const Word* b) { AddN<4>(a, b); }
void __cdecl big::Add256(Word* a, const Word* b) { AddN<8>(a, b); }
void __cdecl big::Add512(Word* a, const Word* b) { AddN<16>(a, b); }
void __cdecl big::Subtract128(Word* a, const Word* b) { SubtractN<4>(a, b); }
void __cdecl big::Subtract256(Word* a, const Word* b) { SubtractN<8>(a, b); }
void __cdecl big::Subtract512(Word* a, const Word* b) { SubtractN<16>(a, b); }
void __cdecl big::ShiftLeft128(Word* n, unsigned bits) { ShiftLeftN<4>(n, bits); }
void __cdecl big::ShiftLeft256(Word* n, unsigned bits) { ShiftLeftN<8>(n, bits); }
void __cdecl big::ShiftLeft512(Word* n, unsigned bits) { ShiftLeftN<16>(n, bits); }
void __cdecl big::ShiftLeft1_128(Word* n) { ShiftLeft1N<4>(n); }
void __cdecl big::ShiftLeft1_256(Word* n) { ShiftLeft1N<8>(n); }
void __cdecl big::ShiftLeft1_512(Word* n) { ShiftLeft1N<16>(n); }
void __cdecl big::ShiftRight1_128(Word* n) { ShiftRight1N<4>(n); }
void __cdecl big::ShiftRight1_256(Word* n) { ShiftRight1N<8>(n); }
void __cdecl big::ShiftRight1_512(Word* n) { ShiftRight1N<16>(n); }

// 0x10039C50 — a = a * a.
void __cdecl big::Square256(Word* a) {
    Word bits[8];
    memcpy(bits, a, sizeof(bits));
    MultiplyN<8, 8>(a, bits, &big::ShiftLeft256, &big::Add256);
}
// 0x10039E40 — a(u256) = a * b(u128).
void __cdecl big::Multiply256x128(Word* a, const Word* b) { MultiplyN<8, 4>(a, b, &big::ShiftLeft256, &big::Add256); }
// 0x10039ED0 — a(u512) = a * b(u256).
void __cdecl big::Multiply512x256(Word* a, const Word* b) { MultiplyN<16, 8>(a, b, &big::ShiftLeft512, &big::Add512); }

void InjectBigTypesHooks() {
    RH_FN("big::Greater128", 0x100393B0, &big::Greater128);
    RH_FN("big::Decrement128", 0x10039410, &big::Decrement128);
    RH_FN("big::Decrement512", 0x10039460, &big::Decrement512);
    RH_FN("big::Decrement256", 0x10039550, &big::Decrement256);
    RH_FN("big::Subtract128", 0x10039590, &big::Subtract128);
    RH_FN("big::Add128", 0x100395F0, &big::Add128);
    RH_FN("big::Add256", 0x10039650, &big::Add256);
    RH_FN("big::ShiftLeft256", 0x10039700, &big::ShiftLeft256);
    RH_FN("big::Greater256", 0x100397E0, &big::Greater256);
    RH_FN("big::ShiftRight1_128", 0x100398C0, &big::ShiftRight1_128);
    RH_FN("big::Subtract256", 0x10039940, &big::Subtract256);
    RH_FN("big::Greater512", 0x100399D0, &big::Greater512);
    RH_FN("big::ShiftLeft512", 0x10039A10, &big::ShiftLeft512);
    RH_FN("big::ShiftLeft1_512", 0x10039AA0, &big::ShiftLeft1_512);
    RH_FN("big::ShiftRight1_512", 0x10039AD0, &big::ShiftRight1_512);
    RH_FN("big::Subtract512", 0x10039B00, &big::Subtract512);
    RH_FN("big::ShiftLeft1_256", 0x10039B60, &big::ShiftLeft1_256);
    RH_FN("big::ShiftRight1_256", 0x10039BD0, &big::ShiftRight1_256);
    RH_FN("big::Square256", 0x10039C50, &big::Square256);
    RH_FN("big::Add512", 0x10039CF0, &big::Add512);
    RH_FN("big::ShiftLeft128", 0x10039D70, &big::ShiftLeft128);
    RH_FN("big::ShiftLeft1_128", 0x10039E00, &big::ShiftLeft1_128);
    RH_FN("big::Multiply256x128", 0x10039E40, &big::Multiply256x128);
    RH_FN("big::Multiply512x256", 0x10039ED0, &big::Multiply512x256);
}
