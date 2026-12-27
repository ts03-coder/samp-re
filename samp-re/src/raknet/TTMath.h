// ttmath 0.9 (ttmathuint.h, ttmathuint_x86.h): big-number arithmetic on UInt<100> (3200 bits). samp.dll only needs it for GPCI:
// FromString -> MulInt -> ToString. Also the exceptions involved: ttmath::RuntimeError and std::logic_error/runtime_error from STL 7.1.
// ss is the size in 32-bit words, lowest word first.
#pragma once
#include <cstdint>
#include "../core/Base.h"
#include "../core/Msvc71String.h"

namespace msvc71 {
// std::logic_error (vtable 0x100F0228) and std::runtime_error (0x100E9380): exception, 0xC bytes, plus a string.
struct logic_error {
    uintptr_t vtbl;
    uint8_t exception_data[8];
    string text;

    logic_error* Construct(const string* message);             // 0x10057EA0
    logic_error* ConstructCopy(const logic_error* other);      // 0x10059FA0
    void Destruct();                                           // 0x10057D60
    logic_error* ScalarDelete(uint8_t flags);                  // 0x10057DB0
    const char* What();                                        // 0x10057DA0
};
struct runtime_error {
    uintptr_t vtbl;
    uint8_t exception_data[8];
    string text;

    runtime_error* Construct(const string* message);           // 0x10057F00
    void Destruct();                                           // 0x10057DD0
    runtime_error* ScalarDelete(uint8_t flags);                // 0x10057E20
    const char* What();                                        // 0x10057E10
};
VALIDATE_SIZE(logic_error, 0x28);
VALIDATE_SIZE(runtime_error, 0x28);
} // namespace msvc71

namespace ttmath {
// The TTMATH_ASSERT exception, vtable 0x100E93A0.
struct RuntimeError {
    msvc71::runtime_error base;
    const char* file;
    int line;

    RuntimeError* ConstructError(const char* fileName, int lineNumber);   // 0x10058090
    void DestructError();                                                 // 0x10058140
    RuntimeError* ScalarDeleteError(uint8_t flags);                       // 0x10058120
};
VALIDATE_SIZE(RuntimeError, 0x30);

constexpr uintptr_t kUIntFile = 0x100E93B8;      // "...\\ttmathuint.h"
constexpr uintptr_t kUIntX86File = 0x100E93DC;   // "...\\ttmathuint_x86.h"
constexpr unsigned kKaratsubaFromSize = 5;       // TTMATH_USE_KARATSUBA_MULTIPLICATION_FROM_SIZE

void ThrowRuntimeError(uintptr_t fileName, int line);
inline void Assert(bool ok, uintptr_t fileName, int line) {
    if (!ok) ThrowRuntimeError(fileName, line);
}

void __cdecl MulTwoWords(uint32_t a, uint32_t b, uint32_t* resultHigh, uint32_t* resultLow);                          // 0x100572B0
void __cdecl DivTwoWords(uint32_t high, uint32_t low, uint32_t divisor, uint32_t* quotient, uint32_t* rest);          // 0x10058420
uint32_t __cdecl AddVector(const uint32_t* ss1, const uint32_t* ss2, unsigned size1, unsigned size2, uint32_t* result);   // 0x10058500
uint32_t __cdecl SubVector(const uint32_t* ss1, const uint32_t* ss2, unsigned size1, unsigned size2, uint32_t* result);   // 0x10058580

// Add with carry; the arrays may be the same.
uint32_t AddCarry(uint32_t* table, unsigned index, unsigned size, uint32_t carry);

inline int CharToDigit(char c, unsigned b) {
    unsigned digit = static_cast<unsigned>(static_cast<int>(c));
    if (digit >= '0' && digit <= '9') digit -= '0';
    else if (digit >= 'a' && digit <= 'z') digit -= 'a' - 10;
    else if (digit >= 'A' && digit <= 'Z') digit -= 'A' - 10;
    else return -1;
    return digit < b ? static_cast<int>(digit) : -1;
}

template <unsigned N> struct UInt;
template <unsigned ss, unsigned ss2, unsigned size3> struct KaratsubaStep;

// Multiplies vectors of ss words. In the library these are template methods of UInt<100>, but they don't use the object.
template <unsigned ss> struct Karatsuba {
    void Mul2Big3(const uint32_t* a, const uint32_t* b, UInt<ss * 2>* result, unsigned x1start, unsigned x1size,
                  unsigned x2start, unsigned x2size) {
        for (uint32_t& word : result->table) word = 0;
        if (x1size == 0 || x2size == 0) return;
        for (unsigned x1 = x1start; x1 < x1size; ++x1)
            for (unsigned x2 = x2start; x2 < x2size; ++x2) {
                uint32_t high, low;
                MulTwoWords(a[x1], b[x2], &high, &low);
                result->AddTwoInts(high, low, x2 + x1);
            }
    }
    void Mul2Big2(const uint32_t* a, const uint32_t* b, UInt<ss * 2>* result) {
        unsigned x1size = ss, x2size = ss, x1start = 0, x2start = 0;
        for (; x1size > 0 && a[x1size - 1] == 0; --x1size) {}
        for (; x2size > 0 && b[x2size - 1] == 0; --x2size) {}
        for (; x1start < x1size && a[x1start] == 0; ++x1start) {}
        for (; x2start < x2size && b[x2start] == 0; ++x2start) {}
        Mul2Big3(a, b, result, x1start, x1size, x2start, x2size);
    }
    void Mul3Big2(const uint32_t* a, const uint32_t* b, uint32_t* result) {
        if constexpr (ss < kKaratsubaFromSize) {
            UInt<ss * 2> res;
            Mul2Big2(a, b, &res);
            for (unsigned i = 0; i < ss * 2; ++i) result[i] = res.table[i];
        } else {
            constexpr unsigned kLow = (ss + 1) / 2;   // odd size: the upper half is one word shorter
            reinterpret_cast<KaratsubaStep<kLow, ss / 2, ss * 2>*>(this)->Mul3Big3(a + kLow, a, b + kLow, b, result);
        }
    }
};

// A Karatsuba step: x = x1*B + x0 (x0 has ss words, x1 has ss2), the result has size3 words.
template <unsigned ss, unsigned ss2, unsigned size3> struct KaratsubaStep {
    void Mul3Big3(const uint32_t* x1, const uint32_t* x0, const uint32_t* y1, const uint32_t* y0, uint32_t* result) {
        uint32_t temp[ss], temp2[ss], z1[ss * 3];
        auto* full = reinterpret_cast<Karatsuba<ss>*>(this);
        full->Mul3Big2(x0, y0, result);                                                    // z0 = x0 * y0
        reinterpret_cast<Karatsuba<ss2>*>(this)->Mul3Big2(x1, y1, result + ss * 2);        // z2 = x1 * y1
        const uint32_t xc = AddVector(x0, x1, ss, ss2, temp);
        const uint32_t yc = AddVector(y0, y1, ss, ss2, temp2);
        full->Mul3Big2(temp, temp2, z1);                                                   // z1 = (x0 + x1) * (y0 + y1)
        for (unsigned i = ss * 2; i < ss * 3; ++i) z1[i] = 0;
        if (xc) Assert(AddVector(z1 + ss, temp2, ss * 2, ss, z1 + ss) == 0, kUIntFile, 0x533);
        if (yc) Assert(AddVector(z1 + ss, temp, ss * 2, ss, z1 + ss) == 0, kUIntFile, 0x539);
        if (xc && yc)
            for (unsigned i = ss * 2; i < ss * 3; ++i)
                if (++z1[i] != 0) break;
        Assert(SubVector(z1, result + ss * 2, ss * 3, ss2 * 2, z1) == 0, kUIntFile, 0x546);   // z1 -= z2
        Assert(SubVector(z1, result, ss * 3, ss * 2, z1) == 0, kUIntFile, 0x54A);             // z1 -= z0
        if constexpr (ss > ss2) {
            constexpr unsigned kLast = size3 - ss;
            for (unsigned i = kLast; i < ss * 3; ++i) Assert(z1[i] == 0, kUIntFile, 0x555);
            Assert(AddVector(result + ss, z1, kLast, kLast, result + ss) == 0, kUIntFile, 0x559);
        } else {
            Assert(AddVector(result + ss, z1, size3 - ss, ss * 3, result + ss) == 0, kUIntFile, 0x55E);
        }
    }
};

template <unsigned N> struct UInt {
    uint32_t table[N];

    uint32_t AddInt(uint32_t value, unsigned index) {
        Assert(index < N, kUIntX86File, 0xE8);
        return AddCarry(table, index, N, value);
    }
    uint32_t AddTwoInts(uint32_t x2, uint32_t x1, unsigned index) {
        Assert(index < N - 1, kUIntX86File, 0x159);
        const uint32_t low = table[index] + x1;
        const uint32_t carry = low < x1;
        table[index] = low;
        const uint64_t high = static_cast<uint64_t>(table[index + 1]) + x2 + carry;
        table[index + 1] = static_cast<uint32_t>(high);
        return high >> 32 ? AddCarry(table, index + 2, N, 1) : 0;
    }
    uint32_t Add(const UInt* ss2, uint32_t c) {
        uint32_t carry = c != 0;
        for (unsigned i = 0; i < N; ++i) {
            const uint64_t sum = static_cast<uint64_t>(table[i]) + ss2->table[i] + carry;
            table[i] = static_cast<uint32_t>(sum);
            carry = static_cast<uint32_t>(sum >> 32);
        }
        return carry;
    }
    uint32_t MulInt(uint32_t ss2) {
        const UInt u = *this;
        for (uint32_t& word : table) word = 0;
        if (ss2 == 0) return 0;
        uint32_t c = 0, high, low;
        for (unsigned x1 = 0; x1 < N - 1; ++x1) {
            MulTwoWords(u.table[x1], ss2, &high, &low);
            c += AddTwoInts(high, low, x1);
        }
        MulTwoWords(u.table[N - 1], ss2, &high, &low);
        c += high != 0;
        c += AddInt(low, N - 1);
        return c != 0;
    }
    uint32_t DivInt(uint32_t divisor, uint32_t* remainder) {
        if (divisor < 2) {
            if (remainder) *remainder = 0;
            return divisor == 0;
        }
        const UInt u = *this;
        for (uint32_t& word : table) word = 0;
        uint32_t rest = 0;
        int i = N - 1;
        for (; i > 0 && u.table[i] == 0; --i) {}
        for (; i >= 0; --i) DivTwoWords(rest, u.table[i], divisor, &table[i], &rest);
        if (remainder) *remainder = rest;
        return 0;
    }
    bool IsZero() const {
        for (uint32_t word : table)
            if (word != 0) return false;
        return true;
    }
    void MulFastestBig(const UInt* ss2, UInt<N * 2>* result) {
        unsigned x1size = N, x2size = N, x1start = 0, x2start = 0;
        for (; x1size > 0 && table[x1size - 1] == 0; --x1size) {}
        for (; x2size > 0 && ss2->table[x2size - 1] == 0; --x2size) {}
        if (x1size == 0 || x2size == 0) {
            for (uint32_t& word : result->table) word = 0;
            return;
        }
        for (; x1start < x1size && table[x1start] == 0; ++x1start) {}
        for (; x2start < x2size && ss2->table[x2start] == 0; ++x2start) {}
        auto* mul = reinterpret_cast<Karatsuba<N>*>(this);
        if (x1size - x1start < 3 || x2size - x2start < 3)
            mul->Mul2Big3(table, ss2->table, result, x1start, x1size, x2start, x2size);
        else
            mul->Mul3Big2(table, ss2->table, result->table);
    }
    uint32_t MulFastest(const UInt* ss2) {
        UInt<N * 2> result;
        MulFastestBig(ss2, &result);
        for (unsigned i = 0; i < N; ++i) table[i] = result.table[i];
        for (unsigned i = N; i < N * 2; ++i)
            if (result.table[i] != 0) return 1;
        return 0;
    }
    // 0x1005F730; 1 means overflow or a base outside 2..16.
    uint32_t FromString(const char* s, unsigned b, const char** afterSource, bool* valueRead) {
        UInt base = {}, temp = {};
        base.table[0] = b;
        for (uint32_t& word : table) word = 0;
        while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') ++s;
        if (afterSource) *afterSource = s;
        if (valueRead) *valueRead = false;
        if (b < 2 || b > 16) return 1;
        uint32_t c = 0;
        for (int z; (z = CharToDigit(*s, b)) != -1; ++s) {
            if (valueRead) *valueRead = true;
            if (c == 0) {   // after an overflow the remaining digits are just skipped
                temp.table[0] = static_cast<uint32_t>(z);
                c += MulFastest(&base);
                c += Add(&temp, 0);
            }
        }
        if (afterSource) *afterSource = s;
        return c != 0;
    }
    // 0x10059E20
    void ToString(msvc71::string* result, unsigned b) {
        UInt temp = *this;
        char* position;
        result->erase_range(&position, result->_Myptr(), result->_Myptr() + result->size);
        if (b < 2 || b > 16) return;
        do {
            uint32_t digit;
            temp.DivInt(b, &digit);
            result->insert(0, 1, static_cast<char>(digit < 10 ? digit + '0' : digit + 'A' - 10));
        } while (!temp.IsZero());
    }
    // 0x1005A710
    msvc71::string* ToStringValue(msvc71::string* result, unsigned b) {
        msvc71::string text;
        text.init();
        ToString(&text, b);
        result->construct_copy(&text);
        text.tidy();
        return result;
    }
};

using UInt6 = UInt<6>;
using UInt8 = UInt<8>;
using UInt100 = UInt<100>;
using UInt200 = UInt<200>;
using Karatsuba3 = Karatsuba<3>;
using Karatsuba4 = Karatsuba<4>;
using Karatsuba6 = Karatsuba<6>;
using Karatsuba7 = Karatsuba<7>;
using Karatsuba12 = Karatsuba<12>;
using Karatsuba13 = Karatsuba<13>;
using Karatsuba25 = Karatsuba<25>;
using Karatsuba50 = Karatsuba<50>;
using Karatsuba100 = Karatsuba<100>;
using Step3x3 = KaratsubaStep<3, 3, 12>;
using Step4x3 = KaratsubaStep<4, 3, 14>;
using Step6x6 = KaratsubaStep<6, 6, 24>;
using Step7x6 = KaratsubaStep<7, 6, 26>;
using Step13x12 = KaratsubaStep<13, 12, 50>;
using Step25x25 = KaratsubaStep<25, 25, 100>;
using Step50x50 = KaratsubaStep<50, 50, 200>;
} // namespace ttmath
