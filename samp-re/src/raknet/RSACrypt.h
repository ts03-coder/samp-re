// RSACrypt.h from RakNet 2.x: big::RSACrypt<u256> (RSA_BIT_SIZE = 256 bits) with samp.dll's layout (packing 1, 0x131 bytes).
// Numbers are arrays of 32-bit words, lowest word first (u128 = 4, u256 = 8, u512 = 16 words).
#pragma once
#include <cstring>
#include "../core/Base.h"

namespace big {
using Word = uint32_t;

// BigTypes.cpp: basic long arithmetic.

bool __cdecl Greater128(const Word* a, const Word* b);       // 0x100393B0
void __cdecl Decrement128(Word* n);                          // 0x10039410
void __cdecl Decrement512(Word* n);                          // 0x10039460
void __cdecl Decrement256(Word* n);                          // 0x10039550
void __cdecl Subtract128(Word* a, const Word* b);            // 0x10039590
void __cdecl Add128(Word* a, const Word* b);                 // 0x100395F0
void __cdecl Add256(Word* a, const Word* b);                 // 0x10039650
void __cdecl ShiftLeft256(Word* n, unsigned bits);           // 0x10039700
bool __cdecl Greater256(const Word* a, const Word* b);       // 0x100397E0
void __cdecl ShiftRight1_128(Word* n);                       // 0x100398C0
void __cdecl Subtract256(Word* a, const Word* b);            // 0x10039940
bool __cdecl Greater512(const Word* a, const Word* b);       // 0x100399D0
void __cdecl ShiftLeft512(Word* n, unsigned bits);           // 0x10039A10
void __cdecl ShiftLeft1_512(Word* n);                        // 0x10039AA0
void __cdecl ShiftRight1_512(Word* n);                       // 0x10039AD0
void __cdecl Subtract512(Word* a, const Word* b);            // 0x10039B00
void __cdecl ShiftLeft1_256(Word* n);                        // 0x10039B60
void __cdecl ShiftRight1_256(Word* n);                       // 0x10039BD0
void __cdecl Square256(Word* a);                             // 0x10039C50
void __cdecl Add512(Word* a, const Word* b);                 // 0x10039CF0
void __cdecl ShiftLeft128(Word* n, unsigned bits);           // 0x10039D70
void __cdecl ShiftLeft1_128(Word* n);                        // 0x10039E00
void __cdecl Multiply256x128(Word* a, const Word* b);        // 0x10039E40
void __cdecl Multiply512x256(Word* a, const Word* b);        // 0x10039ED0

// RSACrypt.cpp: BigTypes.h / RSACrypt.h templates, expanded into separate cdecl functions in samp.dll.
void __cdecl UMultiply128(const Word* a0, const Word* b0, Word* m);               // 0x1003AC80 umultiply<u128,u256>(a, b, m)
void __cdecl UDivide512(const Word* a, const Word* b0, Word* q, Word* r);         // 0x1003AD40 udivide<u512>
void __cdecl UModulo512(const Word* a, const Word* b0, Word* r);                  // 0x1003AEC0 umodulo<u512>
void __cdecl UModulo256(const Word* a, const Word* b0, Word* r);                  // 0x1003B010 umodulo<u256>
void __cdecl UMultiplyAssign256(Word* a0, const Word* b0);                        // 0x1003B160 umultiply<u256,u256>(a *= b)
void __cdecl USquare512(Word* a);                                                 // 0x1003B1F0 usquare<u512>
void __cdecl UMultiply512(const Word* a0, const Word* b0, Word* m);               // 0x1003B2A0 umultiply<u512,u512>(a, b, m)
void __cdecl GCD256(const Word* a0, const Word* b0, Word* c);                     // 0x1003B330 GCD<u256>
void __cdecl UDivide128(const Word* a, const Word* b0, Word* q, Word* r);         // 0x1003B3F0 udivide<u128>
void __cdecl SubMulMod128(const Word* a, const Word* b, const Word* c, const Word* n, Word* x);   // 0x1003B590
void __cdecl UDivide256(const Word* a, const Word* b0, Word* q, Word* r);         // 0x1003B6B0 udivide<u256>
void __cdecl UModulo128(const Word* a, const Word* b0, Word* r);                  // 0x1003B840 umodulo<u128>
void __cdecl SubMulMod256(const Word* a, const Word* b, const Word* c, const Word* n, Word* x);   // 0x1003B9B0
void __cdecl UMultiply256(const Word* a0, const Word* b0, Word* m);               // 0x1003BAE0 umultiply<u256,u256>(a, b, m)
void __cdecl RModN256(const Word* n, Word* Rn);                                   // 0x1003C660 rModn<u256>
void __cdecl SimpleModExp256(const Word* x0, const Word* y0, const Word* n0, Word* r0);   // 0x1003C730
void __cdecl ComputePublicExponent256(const Word* phi, Word* e);                  // 0x1003C8D0
void __cdecl ComputeModularInverse128(const Word* a0, const Word* b0, Word* ap);  // 0x1003C9B0
void __cdecl RModN128(const Word* n, Word* Rn);                                   // 0x1003CC50 rModn<u128>
void __cdecl ComputeRinverse256(const Word* n0, Word* rp);                        // 0x1003CCF0
void __cdecl SimpleModExp128(const Word* x0, const Word* y0, const Word* n0, Word* r0);   // 0x1003CFF0
void __cdecl ComputeModularInverse256(const Word* a0, const Word* b0, Word* ap);  // 0x1003D190
void __cdecl ComputeRinverse128(const Word* n0, Word* rp);                        // 0x1003D440
void __cdecl ComputeNRinverse256(const Word* n0, Word* np);                       // 0x1003F6B0
void __cdecl CRTModExp(Word* x, const Word* C, const Word* d, const Word* p, const Word* q, const Word* pInverse,
                       const Word* pnp, const Word* pxp, const Word* qnp, const Word* qxp);   // 0x1003F780 CRTModExp<u256,u128>
void __cdecl ComputePrivateExponent256(const Word* e, const Word* phi, Word* d);  // 0x1003FAB0
void __cdecl ComputeNRinverse128(const Word* n0, Word* np);                       // 0x1003FAC0
bool __cdecl RabinMillerPrimalityTest128(const Word* n, unsigned insurance);      // 0x1003FB80
void __cdecl GenerateStrongPseudoPrime128(Word* n);                               // 0x10040710

#pragma pack(push, 1)
struct RSACrypt256 {
    uint32_t e[8];              // +0x000 public exponent
    uint32_t n[8];              // +0x020 modulus
    uint32_t np[8];             // +0x040 n'
    uint32_t xp[8];             // +0x060 r mod n
    bool factorsAvailable;      // +0x080
    uint32_t d[8];              // +0x081 private exponent
    uint32_t phi[8];            // +0x0A1
    uint32_t p[4];              // +0x0C1
    uint32_t pnp[4];            // +0x0D1
    uint32_t pxp[4];            // +0x0E1
    uint32_t q[4];              // +0x0F1
    uint32_t qnp[4];            // +0x101
    uint32_t qxp[4];            // +0x111
    uint32_t pInverse[4];       // +0x121

    // RSACrypt.h, inlined into the callers (SecuredConnectionConfirmation and others).
    void ResetInline() {
        memset(d, 0, sizeof(d));
        memset(p, 0, sizeof(p));
        memset(q, 0, sizeof(q));
        memset(pInverse, 0, sizeof(pInverse));
        factorsAvailable = false;
    }

    void Reset() { samp::Thiscall<void>(0x1003A990, this); }   // reset() (= ~RSACrypt)
    void Encrypt(const Word* M, Word* x) { samp::Thiscall<void>(0x100404B0, this, M, x); }
    void Decrypt(const Word* C, Word* x) { samp::Thiscall<void>(0x10040520, this, C, x); }
    void SetPrivateKey(const Word* c_p, const Word* c_q) { samp::Thiscall<void>(0x10040580, this, c_p, c_q); }
    void GenerateKeys() { samp::Thiscall<void>(0x10042000, this); }

    // Implementations of the methods above that are called through their original addresses.
    void ResetImpl();
    void EncryptImpl(const Word* M, Word* x);
    void DecryptImpl(const Word* C, Word* x);
    void SetPrivateKeyImpl(const Word* c_p, const Word* c_q);
    void GenerateKeysImpl();
};
#pragma pack(pop)
static_assert(sizeof(RSACrypt256) == 0x131);

// Called through their original addresses.
namespace orig {
inline void RModN256(const Word* n, Word* Rn) { samp::Cdecl<void>(0x1003C660, n, Rn); }
inline void ComputeNRinverse256(const Word* n0, Word* np) { samp::Cdecl<void>(0x1003F6B0, n0, np); }
}
} // namespace big
