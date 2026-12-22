// RSACrypt.h from RakNet 2.x + the division/multiplication templates of BigTypes.h (big::), RSA_BIT_SIZE = u256.
// In samp.dll every template instance is a separate cdecl function, 0x1003AC80–0x10042000; the basic operations are in BigTypes.cpp.
// Numbers are arrays of 32-bit words, lowest word first (u128 = 4, u256 = 8, u512 = 16 words).
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "RSACrypt.h"

namespace {
using big::Word;
using GreaterFn = bool(__cdecl*)(const Word*, const Word*);
using ShiftFn = void(__cdecl*)(Word*, unsigned);
using UnaryFn = void(__cdecl*)(Word*);
using BinaryFn = void(__cdecl*)(Word*, const Word*);
using ModuloFn = void(__cdecl*)(const Word*, const Word*, Word*);
using DivideFn = void(__cdecl*)(const Word*, const Word*, Word*, Word*);
using SubMulModFn = void(__cdecl*)(const Word*, const Word*, const Word*, const Word*, Word*);

template <int N> bool IsZero(const Word* n) {
    for (int ii = 0; ii < N; ++ii)
        if (n[ii]) return false;
    return true;
}
template <int N> bool Equal(const Word* a, const Word* b) { return memcmp(a, b, N * sizeof(Word)) == 0; }
template <int N> void SetW(Word* a, Word w) {   // usetw
    a[0] = w;
    memset(a + 1, 0, (N - 1) * sizeof(Word));
}
// usetlow: a(N) = b(M), the upper words are zero.
template <int N, int M> void SetLow(Word* a, const Word* b) {
    memcpy(a, b, M * sizeof(Word));
    memset(a + M, 0, (N - M) * sizeof(Word));
}

// Shift-and-add multiplication loop (umultiply/usquare): m += a << (bit number) for every bit set in b.
// a is shifted lazily, by the number of bits collected so far.
template <int N, int M>
void MultiplyLoop(Word* m, Word* a, const Word* b, ShiftFn Shift, BinaryFn Add) {
    unsigned shifts = 0;
    for (unsigned ii = 0; ii < M; ++ii) {
        Word w_i = b[ii];
        uint16_t ctr = 32;
        while (w_i) {
            if (w_i & 1) {
                if (shifts) {
                    Shift(a, shifts);
                    shifts = 0;
                }
                Add(m, a);
            }
            w_i >>= 1;
            ++shifts;
            --ctr;
        }
        shifts += ctr;
    }
}

// Start of udivide/umodulo: shifts b left until it is greater than r, then back by one. Returns the number of steps.
template <int N>
unsigned AlignDivisor(Word* b, const Word* r, GreaterFn Greater, ShiftFn ShiftLeft, UnaryFn ShiftLeft1, UnaryFn ShiftRight1) {
    unsigned shifts = 1;
    if (!(b[N - 1] & 0x80000000) && Greater(r, b)) {
        int ii, jj;
        // By whole words if possible.
        for (ii = N - 1; ii >= 0; --ii)
            if (r[ii]) break;
        for (jj = ii; jj >= 0; --jj)
            if (b[jj]) break;
        if (ii != jj) {
            shifts = (ii - jj) * 32;
            ShiftLeft(b, shifts);
            ++shifts;
        }
        while (!(b[N - 1] & 0x80000000) && Greater(r, b)) {
            ShiftLeft1(b);
            ++shifts;
        }
        while (Greater(b, r)) {
            ShiftRight1(b);
            --shifts;
        }
    } else if (Greater(b, r)) {
        ShiftRight1(b);
        --shifts;
    }
    return shifts;
}
// {q, r} = a / b0 (&q != &r).
template <int N>
void Divide(const Word* a, const Word* b0, Word* q, Word* r, GreaterFn Greater, ShiftFn ShiftLeft, UnaryFn ShiftLeft1,
            UnaryFn ShiftRight1, BinaryFn Subtract) {
    Word b[N];
    memcpy(b, b0, sizeof(b));
    memmove(r, a, sizeof(b));
    memset(q, 0, sizeof(b));
    unsigned shifts = AlignDivisor<N>(b, r, Greater, ShiftLeft, ShiftLeft1, ShiftRight1);
    unsigned qshifts = 0;
    while (shifts--) {
        ++qshifts;
        if (!Greater(b, r)) {
            Subtract(r, b);
            ShiftLeft(q, qshifts);
            qshifts = 0;
            q[0] |= 1;
        }
        ShiftRight1(b);
    }
    ShiftLeft(q, qshifts);
}
// r = a mod b0.
template <int N>
void Modulo(const Word* a, const Word* b0, Word* r, GreaterFn Greater, ShiftFn ShiftLeft, UnaryFn ShiftLeft1, UnaryFn ShiftRight1,
            BinaryFn Subtract) {
    Word b[N];
    memcpy(b, b0, sizeof(b));
    memmove(r, a, sizeof(b));
    unsigned shifts = AlignDivisor<N>(b, r, Greater, ShiftLeft, ShiftLeft1, ShiftRight1);
    while (shifts--) {
        if (!Greater(b, r)) Subtract(r, b);
        ShiftRight1(b);
    }
}
// x = c - a * b (mod n) > 0, c < n. N is the size of T; the double-width product is taken modulo n.
template <int N>
void SubMulModT(const Word* a, const Word* b, const Word* c, const Word* n, Word* x, BinaryFn MultiplyDouble, ModuloFn ModuloDouble,
                GreaterFn Greater, BinaryFn Subtract, BinaryFn Add) {
    Word da[N * 2], dn[N * 2], y[N];
    // y = a b (mod n)
    SetLow<N * 2, N>(da, a);
    MultiplyDouble(da, b);
    SetLow<N * 2, N>(dn, n);
    ModuloDouble(da, dn, da);
    memcpy(y, da, sizeof(y));
    // x = (c - y) (mod n) > 0
    memcpy(x, c, sizeof(y));
    if (Greater(c, y)) {
        Subtract(x, y);
    } else {
        Subtract(x, y);
        Add(x, n);
    }
}
// Rn = 2^k (mod n), n < 2^k.
template <int N>
void RModNT(const Word* n, Word* Rn, ModuloFn ModuloDouble) {
    Word dR[N * 2], dn[N * 2], dRn[N * 2];
    memset(dR, 0, sizeof(dR));   // sethigh(dR, one)
    dR[N] = 1;
    SetLow<N * 2, N>(dn, n);
    ModuloDouble(dR, dn, dRn);
    memcpy(Rn, dRn, N * sizeof(Word));
}
// r0 = x0^y0 mod n0 (fast for small y).
template <int N>
void SimpleModExpT(const Word* x0, const Word* y0, const Word* n0, Word* r0, ModuloFn ModuloDouble, UnaryFn SquareDouble,
                   ModuloFn MultiplyDouble) {
    Word x[N * 2], y[N * 2], n[N * 2], r[N * 2];
    SetLow<N * 2, N>(x, x0);
    SetLow<N * 2, N>(y, y0);
    SetLow<N * 2, N>(n, n0);
    SetW<N * 2>(r, 1);
    ModuloDouble(x, n, x);
    unsigned squares = 0;
    for (unsigned ii = 0; ii < N; ++ii) {
        Word y_i = y[ii];
        unsigned ctr = 32;
        while (y_i) {
            if (y_i & 1) {
                if (squares) {
                    do {
                        SquareDouble(x);
                        ModuloDouble(x, n, x);
                    } while (--squares);
                }
                MultiplyDouble(r, x, r);
                ModuloDouble(r, n, r);
            }
            y_i >>= 1;
            ++squares;
            --ctr;
        }
        squares += ctr;
    }
    memcpy(r0, r, N * sizeof(Word));
}
// ap: a' a = 1 (mod b0), extended Euclidean algorithm without negative numbers.
template <int N>
void ComputeModularInverseT(const Word* a0, const Word* b0, Word* ap, DivideFn Divide, BinaryFn Subtract, SubMulModFn SubMulMod) {
    Word x0[N], x1[N], x2[N], a[N], b[N], q[N];
    SetW<N>(x2, 1);
    Divide(b0, a0, q, b);
    memcpy(x0, b0, sizeof(x0));
    Subtract(x0, q);
    memcpy(a, a0, sizeof(a));
    while (true) {
        Divide(a, b, q, a);
        if (IsZero<N>(a)) { memcpy(ap, x0, sizeof(x0)); return; }
        SubMulMod(x0, q, x2, b0, x1);
        Divide(b, a, q, b);
        if (IsZero<N>(b)) { memcpy(ap, x1, sizeof(x1)); return; }
        SubMulMod(x1, q, x0, b0, x2);
        Divide(a, b, q, a);
        if (IsZero<N>(a)) { memcpy(ap, x2, sizeof(x2)); return; }
        SubMulMod(x2, q, x1, b0, x0);
        Divide(b, a, q, b);
        if (IsZero<N>(b)) { memcpy(ap, x0, sizeof(x0)); return; }
        SubMulMod(x0, q, x2, b0, x1);
        Divide(a, b, q, a);
        if (IsZero<N>(a)) { memcpy(ap, x1, sizeof(x1)); return; }
        SubMulMod(x1, q, x0, b0, x2);
        Divide(b, a, q, b);
        if (IsZero<N>(b)) { memcpy(ap, x2, sizeof(x2)); return; }
        SubMulMod(x2, q, x1, b0, x0);
    }
}
// rp: rp 2^k - n' n0 = 1 (a = 2^k, b = n0).
template <int N>
void ComputeRinverseT(const Word* n0, Word* rp, void(__cdecl* RModN)(const Word*, Word*), DivideFn Divide, BinaryFn Subtract, SubMulModFn SubMulMod) {
    Word x0[N], x1[N], x2[N], a[N], b[N], q[N];
    SetW<N>(x0, 1);
    RModN(n0, a);                 // a = 2^k (mod b0)
    Divide(n0, a, q, b);          // {q, b} = b0 / a
    if (IsZero<N>(b)) { memcpy(rp, x0, sizeof(x0)); return; }
    memcpy(x1, n0, sizeof(x1));   // x[1] = b0 - q
    Subtract(x1, q);
    Divide(a, b, q, a);
    if (IsZero<N>(a)) { memcpy(rp, x1, sizeof(x1)); return; }
    while (true) {
        SubMulMod(q, x1, x0, n0, x2);
        Divide(b, a, q, b);
        if (IsZero<N>(b)) { memcpy(rp, x2, sizeof(x2)); return; }
        SubMulMod(q, x2, x1, n0, x0);
        Divide(a, b, q, a);
        if (IsZero<N>(a)) { memcpy(rp, x0, sizeof(x0)); return; }
        SubMulMod(q, x0, x2, n0, x1);
        Divide(b, a, q, b);
        if (IsZero<N>(b)) { memcpy(rp, x1, sizeof(x1)); return; }
        SubMulMod(q, x1, x0, n0, x2);
        Divide(a, b, q, a);
        if (IsZero<N>(a)) { memcpy(rp, x2, sizeof(x2)); return; }
        SubMulMod(q, x2, x1, n0, x0);
        Divide(b, a, q, b);
        if (IsZero<N>(b)) { memcpy(rp, x0, sizeof(x0)); return; }
        SubMulMod(q, x0, x2, n0, x1);
        Divide(a, b, q, a);
        if (IsZero<N>(a)) { memcpy(rp, x1, sizeof(x1)); return; }
    }
}
// np = (2^k rp - 1) / n0.
template <int N>
void ComputeNRinverseT(const Word* n0, Word* np, void(__cdecl* ComputeRinverse)(const Word*, Word*), UnaryFn DecrementDouble,
                       DivideFn DivideDouble) {
    Word r[N * 2], n[N * 2];
    ComputeRinverse(n0, np);
    memset(r, 0, N * sizeof(Word));   // sethigh(r, np): the special case r = 2^k
    memcpy(r + N, np, N * sizeof(Word));
    DecrementDouble(r);
    SetLow<N * 2, N>(n, n0);
    DivideDouble(r, n, n, r);
    memcpy(np, n, N * sizeof(Word));
}

const uint16_t* PrimeTable() { return &samp::Var<const uint16_t>(0x100E8AC8); }   // PRIME_TABLE[256]
unsigned RandomMT() { return samp::Cdecl<unsigned>(0x100434C0); }               // randomMT
} // namespace

// 0x1003A990: reset() (body of RSACrypt's constructor and destructor).
void big::RSACrypt256::Reset() {
    memset(d, 0, sizeof(d));
    memset(p, 0, sizeof(p));
    memset(q, 0, sizeof(q));
    memset(pInverse, 0, sizeof(pInverse));
    factorsAvailable = false;
}
// 0x1003AC80 — m(u256) = a0(u128) * b0(u128).
void __cdecl big::UMultiply128(const Word* a0, const Word* b0, Word* m) {
    Word a[8];
    SetLow<8, 4>(a, a0);
    memset(m, 0, 8 * sizeof(Word));
    MultiplyLoop<8, 4>(m, a, b0, &big::ShiftLeft256, &big::Add256);
}
// 0x1003AD40
void __cdecl big::UDivide512(const Word* a, const Word* b0, Word* q, Word* r) {
    Divide<16>(a, b0, q, r, &big::Greater512, &big::ShiftLeft512, &big::ShiftLeft1_512, &big::ShiftRight1_512, &big::Subtract512);
}
// 0x1003AEC0
void __cdecl big::UModulo512(const Word* a, const Word* b0, Word* r) {
    Modulo<16>(a, b0, r, &big::Greater512, &big::ShiftLeft512, &big::ShiftLeft1_512, &big::ShiftRight1_512, &big::Subtract512);
}
// 0x1003B010
void __cdecl big::UModulo256(const Word* a, const Word* b0, Word* r) {
    Modulo<8>(a, b0, r, &big::Greater256, &big::ShiftLeft256, &big::ShiftLeft1_256, &big::ShiftRight1_256, &big::Subtract256);
}
// 0x1003B160 — a0 *= b0 (u256).
void __cdecl big::UMultiplyAssign256(Word* a0, const Word* b0) {
    Word a[8];
    memcpy(a, a0, sizeof(a));
    memset(a0, 0, sizeof(a));
    MultiplyLoop<8, 8>(a0, a, b0, &big::ShiftLeft256, &big::Add256);
}
// 0x1003B1F0 — a *= a (u512).
void __cdecl big::USquare512(Word* a) {
    Word a0[16], a1[16];
    memcpy(a0, a, sizeof(a0));
    memcpy(a1, a, sizeof(a1));
    memset(a, 0, sizeof(a0));
    MultiplyLoop<16, 16>(a, a1, a0, &big::ShiftLeft512, &big::Add512);
}
// 0x1003B2A0: m = a0 * b0 (u512, m may be the same as a0).
void __cdecl big::UMultiply512(const Word* a0, const Word* b0, Word* m) {
    Word a[16];
    memcpy(a, a0, sizeof(a));
    memset(m, 0, sizeof(a));
    MultiplyLoop<16, 16>(m, a, b0, &big::ShiftLeft512, &big::Add512);
}
// 0x1003B330 — c = GCD(a0, b0).
void __cdecl big::GCD256(const Word* a0, const Word* b0, Word* c) {
    Word a[8];
    UModulo256(a0, b0, c);
    if (IsZero<8>(c)) {
        memcpy(c, b0, sizeof(a));
        return;
    }
    UModulo256(b0, c, a);
    if (IsZero<8>(a)) return;
    while (true) {
        UModulo256(c, a, c);
        if (IsZero<8>(c)) {
            memcpy(c, a, sizeof(a));
            return;
        }
        UModulo256(a, c, a);
        if (IsZero<8>(a)) return;
    }
}
// 0x1003B3F0
void __cdecl big::UDivide128(const Word* a, const Word* b0, Word* q, Word* r) {
    Divide<4>(a, b0, q, r, &big::Greater128, &big::ShiftLeft128, &big::ShiftLeft1_128, &big::ShiftRight1_128, &big::Subtract128);
}
// 0x1003B590
void __cdecl big::SubMulMod128(const Word* a, const Word* b, const Word* c, const Word* n, Word* x) {
    SubMulModT<4>(a, b, c, n, x, &big::Multiply256x128, &big::UModulo256, &big::Greater128, &big::Subtract128, &big::Add128);
}
// 0x1003B6B0
void __cdecl big::UDivide256(const Word* a, const Word* b0, Word* q, Word* r) {
    Divide<8>(a, b0, q, r, &big::Greater256, &big::ShiftLeft256, &big::ShiftLeft1_256, &big::ShiftRight1_256, &big::Subtract256);
}
// 0x1003B840
void __cdecl big::UModulo128(const Word* a, const Word* b0, Word* r) {
    Modulo<4>(a, b0, r, &big::Greater128, &big::ShiftLeft128, &big::ShiftLeft1_128, &big::ShiftRight1_128, &big::Subtract128);
}
// 0x1003B9B0
void __cdecl big::SubMulMod256(const Word* a, const Word* b, const Word* c, const Word* n, Word* x) {
    SubMulModT<8>(a, b, c, n, x, &big::Multiply512x256, &big::UModulo512, &big::Greater256, &big::Subtract256, &big::Add256);
}
// 0x1003BAE0: m = a0 * b0 (u256, m may be the same as a0).
void __cdecl big::UMultiply256(const Word* a0, const Word* b0, Word* m) {
    Word a[8];
    memcpy(a, a0, sizeof(a));
    memset(m, 0, sizeof(a));
    MultiplyLoop<8, 8>(m, a, b0, &big::ShiftLeft256, &big::Add256);
}
// 0x1003C660
void __cdecl big::RModN256(const Word* n, Word* Rn) { RModNT<8>(n, Rn, &big::UModulo512); }
// 0x1003C730
void __cdecl big::SimpleModExp256(const Word* x0, const Word* y0, const Word* n0, Word* r0) {
    SimpleModExpT<8>(x0, y0, n0, r0, &big::UModulo512, &big::USquare512, &big::UMultiply512);
}
// 0x1003C8D0: the smallest odd e >= 65537 (or >= 5 if phi is small) that is coprime with phi.
void __cdecl big::ComputePublicExponent256(const Word* phi, Word* e) {
    Word r[8], one[8], two[8];
    SetW<8>(one, 1);
    SetW<8>(two, 2);
    SetW<8>(e, 65537 - 2);
    if (Greater256(e, phi)) SetW<8>(e, 5 - 2);
    do {
        Add256(e, two);
        GCD256(phi, e, r);
    } while (!Equal<8>(r, one));
}
// 0x1003C9B0
void __cdecl big::ComputeModularInverse128(const Word* a0, const Word* b0, Word* ap) {
    ComputeModularInverseT<4>(a0, b0, ap, &big::UDivide128, &big::Subtract128, &big::SubMulMod128);
}
// 0x1003CC50
void __cdecl big::RModN128(const Word* n, Word* Rn) { RModNT<4>(n, Rn, &big::UModulo256); }
// 0x1003CCF0
void __cdecl big::ComputeRinverse256(const Word* n0, Word* rp) {
    ComputeRinverseT<8>(n0, rp, &big::RModN256, &big::UDivide256, &big::Subtract256, &big::SubMulMod256);
}
// 0x1003CFF0
void __cdecl big::SimpleModExp128(const Word* x0, const Word* y0, const Word* n0, Word* r0) {
    SimpleModExpT<4>(x0, y0, n0, r0, &big::UModulo256, &big::Square256, &big::UMultiply256);
}
// 0x1003D190 (only reached by a jump from 0x1003FAB0)
void __cdecl big::ComputeModularInverse256(const Word* a0, const Word* b0, Word* ap) {
    ComputeModularInverseT<8>(a0, b0, ap, &big::UDivide256, &big::Subtract256, &big::SubMulMod256);
}
// 0x1003D440
void __cdecl big::ComputeRinverse128(const Word* n0, Word* rp) {
    ComputeRinverseT<4>(n0, rp, &big::RModN128, &big::UDivide128, &big::Subtract128, &big::SubMulMod128);
}
// 0x1003F6B0
void __cdecl big::ComputeNRinverse256(const Word* n0, Word* np) {
    ComputeNRinverseT<8>(n0, np, &big::ComputeRinverse256, &big::Decrement512, &big::UDivide512);
}
// 0x1003F780: x = C^d mod pq using the Chinese remainder theorem (Bigger = u256, T = u128).
void __cdecl big::CRTModExp(Word* x, const Word* C, const Word* d, const Word* p, const Word* q, const Word* pInverse,
                            const Word*, const Word*, const Word*, const Word*) {
    Word dd1[8], d1[4];
    SetLow<8, 4>(dd1, p);
    Decrement256(dd1);
    UModulo256(d, dd1, dd1);
    memcpy(d1, dd1, sizeof(d1));

    Word dp[8], dC1[8], M1[4], C1[4];
    SetLow<8, 4>(dp, p);
    UModulo256(C, dp, dC1);
    memcpy(C1, dC1, sizeof(C1));
    SimpleModExp128(C1, d1, p, M1);

    Word dd2[8], d2[4];
    SetLow<8, 4>(dd2, q);
    Decrement256(dd2);
    UModulo256(d, dd2, dd2);
    memcpy(d2, dd2, sizeof(d2));

    Word dq[8], dC2[8], M2[4], C2[4];
    SetLow<8, 4>(dq, q);
    UModulo256(C, dq, dC2);
    memcpy(C2, dC2, sizeof(C2));
    SimpleModExp128(C2, d2, q, M2);

    if (Greater128(M2, M1)) {
        Subtract128(M2, M1);
    } else {
        Subtract128(M2, M1);
        Add128(M2, q);
    }
    UMultiply128(M2, pInverse, x);
    UModulo256(x, dq, x);
    UMultiplyAssign256(x, dp);
    Word dM1[8];
    SetLow<8, 4>(dM1, M1);
    Add256(x, dM1);
}
// 0x1003FAB0: computePrivateExponent<u256>: jmp to computeModularInverse<u256>.
void __cdecl big::ComputePrivateExponent256(const Word* e, const Word* phi, Word* d) { ComputeModularInverse256(e, phi, d); }
// 0x1003FAC0
void __cdecl big::ComputeNRinverse128(const Word* n0, Word* np) {
    ComputeNRinverseT<4>(n0, np, &big::ComputeRinverse128, &big::Decrement256, &big::UDivide256);
}
// 0x1003FB80: modified Rabin-Miller test (first divides by small primes, every other one from the table).
bool __cdecl big::RabinMillerPrimalityTest128(const Word* n, unsigned insurance) {
    Word temp[4];
    for (unsigned ii = 0; ii < 256; ++ii) {
        SetW<4>(temp, PrimeTable()[ii++]);
        UModulo128(n, temp, temp);
        if (IsZero<4>(temp)) return false;
    }
    Word n1[4];
    memcpy(n1, n, sizeof(n1));
    Decrement128(n1);
    Word r[4];
    unsigned s = 0;
    memcpy(r, n1, sizeof(r));
    while (!(r[0] & 1)) {
        ShiftRight1_128(r);
        ++s;
    }
    Word one[4];
    SetW<4>(one, 1);
    Word dy[8], dn[8];
    SetLow<8, 4>(dn, n);
    while (insurance--) {
        Word a[4];
        for (int index = 0; index < 4; index++) a[index] = RandomMT();
        UModulo128(a, n1, a);
        Word y[4];
        SimpleModExp128(a, r, n, y);
        if (!Equal<4>(y, one) && !Equal<4>(y, n1)) {
            unsigned j = s;
            while ((j-- > 1) && !Equal<4>(y, n1)) {
                UMultiply128(y, y, dy);
                UModulo256(dy, dn, dy);
                memcpy(y, dy, sizeof(y));
                if (Equal<4>(y, one)) return false;
            }
            if (!Equal<4>(y, n1)) return false;
        }
    }
    return true;
}
// 0x100404B0
void big::RSACrypt256::Encrypt(const Word* M, Word* x) {
    if (factorsAvailable)
        CRTModExp(x, M, e, p, q, pInverse, pnp, pxp, qnp, qxp);
    else
        SimpleModExp256(M, e, n, x);
}
// 0x10040520
void big::RSACrypt256::Decrypt(const Word* C, Word* x) {
    if (factorsAvailable) CRTModExp(x, C, d, p, q, pInverse, pnp, pxp, qnp, qxp);
}
// 0x10040580
void big::RSACrypt256::SetPrivateKey(const Word* c_p, const Word* c_q) {
    factorsAvailable = true;
    if (Greater128(c_p, c_q)) {
        memcpy(q, c_p, sizeof(q));
        memcpy(p, c_q, sizeof(p));
    } else {
        memcpy(p, c_p, sizeof(p));
        memcpy(q, c_q, sizeof(q));
    }
    Word p1[4], q1[4];
    memcpy(p1, p, sizeof(p1));
    Decrement128(p1);
    memcpy(q1, q, sizeof(q1));
    Decrement128(q1);
    UMultiply128(p1, q1, phi);
    ComputePublicExponent256(phi, e);
    ComputePrivateExponent256(e, phi, d);
    ComputeModularInverse128(p, q, pInverse);
    UMultiply128(p, q, n);
    ComputeNRinverse256(n, np);
    RModN256(n, xp);
    ComputeNRinverse128(p, pnp);
    RModN128(p, pxp);
    ComputeNRinverse128(q, qnp);
    RModN128(q, qxp);
}
// 0x10040710: tries random odd numbers with the top bit set until one passes the primality test.
void __cdecl big::GenerateStrongPseudoPrime128(Word* n) {
    do {
        for (int index = 0; index < 4; index++) n[index] = RandomMT();
        n[3] |= 0x80000000;
        n[0] |= 1;
    } while (!RabinMillerPrimalityTest128(n, 5));
}
// 0x10042000
void big::RSACrypt256::GenerateKeys() {
    Word p0[4], q0[4];
    GenerateStrongPseudoPrime128(p0);
    GenerateStrongPseudoPrime128(q0);
    RSACrypt256::SetPrivateKey(p0, q0);
}

void InjectRSACryptHooks() {
    RH_METHOD("big::RSACrypt<u256>::reset", 0x1003A990, &big::RSACrypt256::Reset);
    RH_FN("big::umultiply<u128,u256>", 0x1003AC80, &big::UMultiply128);
    RH_FN("big::udivide<u512>", 0x1003AD40, &big::UDivide512);
    RH_FN("big::umodulo<u512>", 0x1003AEC0, &big::UModulo512);
    RH_FN("big::umodulo<u256>", 0x1003B010, &big::UModulo256);
    RH_FN("big::umultiply<u256,u256>(a*=b)", 0x1003B160, &big::UMultiplyAssign256);
    RH_FN("big::usquare<u512>", 0x1003B1F0, &big::USquare512);
    RH_FN("big::umultiply<u512,u512>", 0x1003B2A0, &big::UMultiply512);
    RH_FN("big::GCD<u256>", 0x1003B330, &big::GCD256);
    RH_FN("big::udivide<u128>", 0x1003B3F0, &big::UDivide128);
    RH_FN("big::SubMulMod<u128>", 0x1003B590, &big::SubMulMod128);
    RH_FN("big::udivide<u256>", 0x1003B6B0, &big::UDivide256);
    RH_FN("big::umodulo<u128>", 0x1003B840, &big::UModulo128);
    RH_FN("big::SubMulMod<u256>", 0x1003B9B0, &big::SubMulMod256);
    RH_FN("big::umultiply<u256,u256>", 0x1003BAE0, &big::UMultiply256);
    RH_FN("big::rModn<u256>", 0x1003C660, &big::RModN256);
    RH_FN("big::simpleModExp<u256>", 0x1003C730, &big::SimpleModExp256);
    RH_FN("big::computePublicExponent<u256>", 0x1003C8D0, &big::ComputePublicExponent256);
    RH_FN("big::computeModularInverse<u128>", 0x1003C9B0, &big::ComputeModularInverse128);
    RH_FN("big::rModn<u128>", 0x1003CC50, &big::RModN128);
    RH_FN("big::computeRinverse<u256>", 0x1003CCF0, &big::ComputeRinverse256);
    RH_FN("big::simpleModExp<u128>", 0x1003CFF0, &big::SimpleModExp128);
    RH_FN("big::computeModularInverse<u256>", 0x1003D190, &big::ComputeModularInverse256);
    RH_FN("big::computeRinverse<u128>", 0x1003D440, &big::ComputeRinverse128);
    RH_FN("big::computeNRinverse<u256>", 0x1003F6B0, &big::ComputeNRinverse256);
    RH_FN("big::CRTModExp<u256,u128>", 0x1003F780, &big::CRTModExp);
    RH_FN("big::computePrivateExponent<u256>", 0x1003FAB0, &big::ComputePrivateExponent256);
    RH_FN("big::computeNRinverse<u128>", 0x1003FAC0, &big::ComputeNRinverse128);
    RH_FN("big::RabinMillerPrimalityTest<u128>", 0x1003FB80, &big::RabinMillerPrimalityTest128);
    RH_METHOD("big::RSACrypt<u256>::encrypt", 0x100404B0, &big::RSACrypt256::Encrypt);
    RH_METHOD("big::RSACrypt<u256>::decrypt", 0x10040520, &big::RSACrypt256::Decrypt);
    RH_METHOD("big::RSACrypt<u256>::setPrivateKey", 0x10040580, &big::RSACrypt256::SetPrivateKey);
    RH_FN("big::generateStrongPseudoPrime<u128>", 0x10040710, &big::GenerateStrongPseudoPrime128);
    RH_METHOD("big::RSACrypt<u256>::generateKeys", 0x10042000, &big::RSACrypt256::GenerateKeys);
}
