// Differential test of RSACrypt.cpp against the original samp.dll (32-bit; built like difftest/bigtypes_test.cpp, vcvarsall x86):
//   cl /nologo /std:c++latest /EHsc /O2 /I D:\samp.dll\samp-re\src tools\difftest\rsacrypt_test.cpp
#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <random>
#include "D:/samp.dll/samp-re/src/raknet/BigTypes.cpp"
#include "D:/samp.dll/samp-re/src/raknet/RSACrypt.cpp"

size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }
using W = uint32_t;
std::mt19937 rng(7);
void rnd(W* a, int n) { for (int i = 0; i < n; i++) { int k = rng() % 6; a[i] = k == 0 ? 0 : k == 1 ? 0xFFFFFFFF : rng(); } }
void rndNz(W* a, int n) { do rnd(a, n); while ([&] { for (int i = 0; i < n; i++) if (a[i]) return false; return true; }()); }
int fails = 0;
bool g_trace = false;
void st(const char* n, int it) { if (g_trace) printf("%d %s\n", it, n); }
#define CHK(cond, name) do { if (!(cond)) { if (fails++ < 30) printf("FAIL %s it=%d\n", name, it); } } while (0)

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    g_trace = __argc > 2;
    const int kIters = __argc > 1 ? atoi(__argv[1]) : 20000;   // the second argument turns on step tracing
    HMODULE h = LoadLibraryExA("D:/samp.dll/bin/samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { printf("load fail %lu\n", GetLastError()); return 1; }
    samp::g_base = reinterpret_cast<uintptr_t>(h);
    const uintptr_t b = (uintptr_t)h - 0x10000000;
    auto O = [&](uintptr_t a) { return (void*)(a + b); };
    auto seed = [&](unsigned s) { ((void(__cdecl*)(unsigned))O(0x10043370))(s); };   // seedMT
    typedef void(__cdecl* Div)(const W*, const W*, W*, W*);
    typedef void(__cdecl* Mod)(const W*, const W*, W*);
    typedef void(__cdecl* Mul2)(W*, const W*);
    typedef void(__cdecl* Un)(W*);
    typedef void(__cdecl* Un2)(const W*, W*);
    typedef void(__cdecl* Smm)(const W*, const W*, const W*, const W*, W*);
    struct { uintptr_t a; int n; Div f; const char* name; } divs[] = {{0x1003AD40,16,big::UDivide512,"udiv512"},{0x1003B6B0,8,big::UDivide256,"udiv256"},{0x1003B3F0,4,big::UDivide128,"udiv128"}};
    struct { uintptr_t a; int n, nb, nm; Mod f; const char* name; } mods[] = {{0x1003AEC0,16,16,16,big::UModulo512,"umod512"},{0x1003B010,8,8,8,big::UModulo256,"umod256"},{0x1003B840,4,4,4,big::UModulo128,"umod128"},
        {0x1003AC80,4,4,8,big::UMultiply128,"umul128"},{0x1003B2A0,16,16,16,big::UMultiply512,"umul512"},{0x1003BAE0,8,8,8,big::UMultiply256,"umul256"},{0x1003B330,8,8,8,big::GCD256,"gcd256"}};
    for (int it = 0; it < kIters; it++) {
        if (it % 500 == 0) printf("it %d fails %d\n", it, fails);
        W x[32], y[32], r1[32], r2[32], q1[32], q2[32];
        st("divs", it);
        for (auto& d : divs) {
            rnd(x, d.n); rndNz(y, d.n);
            if (it & 1) for (int i = d.n / 2; i < d.n; i++) y[i] = 0;
            if (!y[0] && !y[1] && !y[2] && !y[3]) y[0] = 1 + rng() % 7;
            st(d.name, it);
            ((Div)O(d.a))(x, y, q1, r1); st("ours", it); d.f(x, y, q2, r2);
            CHK(!memcmp(q1, q2, d.n * 4) && !memcmp(r1, r2, d.n * 4), d.name);
            // r is the same as a (as in udivide(a, b, q, a))
            memcpy(r1, x, d.n * 4); memcpy(r2, x, d.n * 4);
            st("alias-orig", it); ((Div)O(d.a))(r1, y, q1, r1); st("alias-ours", it); d.f(r2, y, q2, r2);
            CHK(!memcmp(q1, q2, d.n * 4) && !memcmp(r1, r2, d.n * 4), d.name);
        }
        st("mods", it);
        for (auto& m : mods) {
            rnd(x, m.n); rndNz(y, m.nb);
            memset(r1, 0, 128); memset(r2, 0, 128);
            ((Mod)O(m.a))(x, y, r1); m.f(x, y, r2);
            CHK(!memcmp(r1, r2, m.nm * 4), m.name);
            if (m.n == m.nm) {   // the output is the same as the first argument
                memcpy(r1, x, m.n * 4); memcpy(r2, x, m.n * 4);
                ((Mod)O(m.a))(r1, y, r1); m.f(r2, y, r2);
                CHK(!memcmp(r1, r2, m.nm * 4), m.name);
            }
        }
        { rnd(x, 8); rnd(y, 8); memcpy(r1, x, 32); memcpy(r2, x, 32); ((Mul2)O(0x1003B160))(r1, y); big::UMultiplyAssign256(r2, y); CHK(!memcmp(r1, r2, 32), "umulA256"); }
        { rnd(x, 16); memcpy(r1, x, 64); memcpy(r2, x, 64); ((Un)O(0x1003B1F0))(r1); big::USquare512(r2); CHK(!memcmp(r1, r2, 64), "usq512"); }
        { rndNz(x, 8); memset(r1, 0, 64); memset(r2, 0, 64); ((Un2)O(0x1003C660))(x, r1); big::RModN256(x, r2); CHK(!memcmp(r1, r2, 32), "rmodn256"); }
        { rndNz(x, 4); memset(r1, 0, 64); memset(r2, 0, 64); ((Un2)O(0x1003CC50))(x, r1); big::RModN128(x, r2); CHK(!memcmp(r1, r2, 16), "rmodn128"); }
        st("smm", it);
        for (int n : {4, 8}) {
            W a[8], bb[8], c[8], nn[8];
            rnd(a, n); rnd(bb, n); rndNz(nn, n); rnd(c, n);
            if (n == 4) big::UModulo128(c, nn, c); else big::UModulo256(c, nn, c);
            uintptr_t addr = n == 4 ? 0x1003B590 : 0x1003B9B0;
            ((Smm)O(addr))(a, bb, c, nn, r1); (n == 4 ? big::SubMulMod128 : big::SubMulMod256)(a, bb, c, nn, r2);
            CHK(!memcmp(r1, r2, n * 4), n == 4 ? "smm128" : "smm256");
        }
        // Odd modulus: computeRinverse / computeNRinverse / simpleModExp
        if (it % 4 == 0) {
            W n8[8], n4[4];
            rnd(n8, 8); n8[0] |= 1; n8[7] |= 0x80000000u >> (rng() % 8);
            rnd(n4, 4); n4[0] |= 1; n4[3] |= 0x80000000u >> (rng() % 8);
            st("rinv256", it); ((Un2)O(0x1003CCF0))(n8, r1); big::ComputeRinverse256(n8, r2); CHK(!memcmp(r1, r2, 32), "rinv256");
            st("rinv128", it); ((Un2)O(0x1003D440))(n4, r1); big::ComputeRinverse128(n4, r2); CHK(!memcmp(r1, r2, 16), "rinv128");
            st("nrinv256", it); ((Un2)O(0x1003F6B0))(n8, r1); big::ComputeNRinverse256(n8, r2); CHK(!memcmp(r1, r2, 32), "nrinv256");
            st("nrinv128", it); ((Un2)O(0x1003FAC0))(n4, r1); big::ComputeNRinverse128(n4, r2); CHK(!memcmp(r1, r2, 16), "nrinv128");
            typedef void(__cdecl* Exp)(const W*, const W*, const W*, W*);
            W xx[8], yy[8];
            rnd(xx, 8); rnd(yy, 8); if (it & 8) for (int i = 1; i < 8; i++) yy[i] = 0;
            st("sme", it); ((Exp)O(0x1003C730))(xx, yy, n8, r1); big::SimpleModExp256(xx, yy, n8, r2); CHK(!memcmp(r1, r2, 32), "sme256");
            ((Exp)O(0x1003CFF0))(xx, yy, n4, r1); big::SimpleModExp128(xx, yy, n4, r2); CHK(!memcmp(r1, r2, 16), "sme128");
            typedef bool(__cdecl* Rm)(const W*, unsigned);
            st("rabin", it); seed(it); bool o = ((Rm)O(0x1003FB80))(n4, 3); seed(it); bool m = big::RabinMillerPrimalityTest128(n4, 3); CHK(o == m, "rabin");
        }
    }
    // The full RSA cycle: keys, setPrivateKey, setPublicKey (inlined in the callers), encrypt/decrypt.
    for (int it = 0; it < 30; it++) {
        printf("rsa %d fails %d\n", it, fails);
        big::RSACrypt256 k1, k2;
        memset(&k1, 0xCC, sizeof(k1)); memset(&k2, 0xCC, sizeof(k2));
        seed(1000 + it); ((void(__thiscall*)(void*))O(0x10042000))(&k1);
        seed(1000 + it); k2.GenerateKeys();
        CHK(!memcmp(&k1, &k2, sizeof(k1)), "generateKeys");
        W M[8], c1[8], c2[8], d1[8], d2[8];
        rnd(M, 8); M[7] = 0; M[6] = 0; M[5] = 0;
        ((void(__thiscall*)(void*, const W*, W*))O(0x100404B0))(&k1, M, c1); k2.Encrypt(M, c2); CHK(!memcmp(c1, c2, 32), "encrypt(crt)");
        ((void(__thiscall*)(void*, const W*, W*))O(0x10040520))(&k1, c1, d1); k2.Decrypt(c2, d2); CHK(!memcmp(d1, d2, 32), "decrypt");
        CHK(!memcmp(d1, M, 20), "roundtrip");
        // Only the public key: encrypt through simpleModExp.
        big::RSACrypt256 p1 = k1, p2 = k1;
        ((void(__thiscall*)(void*))O(0x1003A990))(&p1); p2.Reset(); CHK(!memcmp(&p1, &p2, sizeof(p1)), "reset");
        ((void(__thiscall*)(void*, const W*, W*))O(0x100404B0))(&p1, M, c1); p2.Encrypt(M, c2); CHK(!memcmp(c1, c2, 32), "encrypt(pub)");
        // setPrivateKey with the factors swapped.
        W p[4], q[4];
        memcpy(p, k1.q, 16); memcpy(q, k1.p, 16);
        big::RSACrypt256 s1, s2;
        memset(&s1, 0, sizeof(s1)); memset(&s2, 0, sizeof(s2));
        ((void(__thiscall*)(void*, const W*, const W*))O(0x10040580))(&s1, p, q); s2.SetPrivateKey(p, q);
        CHK(!memcmp(&s1, &s2, sizeof(s1)), "setPrivateKey");
        // computeModularInverse<u256>/computePublicExponent directly.
        W e1[8], e2[8];
        ((void(__cdecl*)(const W*, W*))O(0x1003C8D0))(k1.phi, e1); big::ComputePublicExponent256(k1.phi, e2); CHK(!memcmp(e1, e2, 32), "pubexp");
        ((void(__cdecl*)(const W*, const W*, W*))O(0x1003FAB0))(e1, k1.phi, d1); big::ComputePrivateExponent256(e1, k1.phi, d2); CHK(!memcmp(d1, d2, 32), "privexp");
        ((void(__cdecl*)(const W*, const W*, W*))O(0x1003C9B0))(k1.p, k1.q, d1); big::ComputeModularInverse128(k1.p, k1.q, d2); CHK(!memcmp(d1, d2, 16), "modinv128");
        W g1[4], g2[4];
        seed(it); ((void(__cdecl*)(W*))O(0x10040710))(g1); seed(it); big::GenerateStrongPseudoPrime128(g2); CHK(!memcmp(g1, g2, 16), "genprime");
    }
    printf("fails: %d\n", fails);
    return fails != 0;
}
