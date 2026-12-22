// Differential test of ttmath UInt<100>, STL/ttmath exceptions, AuthKey and GPCI against the original samp.dll
// (32-bit, vcvarsall x86; R = samp-re\src; the array g_gta covers gta_sa.exe's address 0x4D3AA0):
//   cl /nologo /std:c++latest /EHsc /O2 /utf-8 /I samp-re\src tools\difftest\ttmath_test.cpp R\raknet\TTMath.cpp R\raknet\AuthKey.cpp
//      R\core\Msvc71String.cpp /link /BASE:0x400000 /FIXED
// The image's CRT is replaced with the test's, which keeps track of blocks; the game and the archive become stubs that log calls.
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include "core/Base.h"
#include "core/Hook.h"
#include "game/CGame.h"
#include "raknet/AuthKey.h"
#include "raknet/TTMath.h"

size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }

static int g_side = 1;
static long g_live[2];
static void* __cdecl TNew(size_t n) { auto* h = (int*)malloc(n + 8); memset(h, 0xCD, n + 8); h[0] = g_side; g_live[g_side]++; return h + 2; }
static void __cdecl TDelete(void* p) { if (!p) return; int* h = (int*)p - 2; g_live[h[0]]--; free(h); }
static void Patch(uintptr_t ea, void* fn) {
    uint8_t* p = reinterpret_cast<uint8_t*>(samp::VA(ea)); DWORD old;
    VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old);
    p[0] = 0xE9; *reinterpret_cast<int32_t*>(p + 1) = (int32_t)((uintptr_t)fn - (uintptr_t)p - 5);
}
template <class R, class... A> R O(uintptr_t ea, A... a) { g_side = 0; struct S { ~S() { g_side = 1; } } s; return samp::Thiscall<R>(ea, a...); }
template <class R, class... A> R OC(uintptr_t ea, A... a) { g_side = 0; struct S { ~S() { g_side = 1; } } s; return samp::Cdecl<R>(ea, a...); }

static int g_fails = 0;
#define CHECK(c, ...) do { if (!(c)) { if (g_fails++ < 15) { printf("FAIL %d %s | ", __LINE__, #c); printf(__VA_ARGS__); puts(""); } } } while (0)
static std::mt19937 rng(7);
static std::string g_log;
template <class T> static void L(T v) { g_log.append((const char*)&v, sizeof v); }

// _CxxThrowException: logs the contents of the exception, then throws the test's own.
struct Thrown {};
static void __stdcall FThrow(ttmath::RuntimeError* e, void* info) {
    L('t'); L(e->base.vtbl); L(e->file); L(e->line); L(info); g_log += e->base.text.c_str(); L(e->base.text.size); L(e->base.text.capacity);
    e->DestructError();
    throw Thrown{};
}
template <class F> static std::string Catch(F f) { g_log.clear(); try { f(); } catch (Thrown&) { g_log += "thrown"; } return g_log; }

static uint32_t Word() { switch (rng() % 5) { case 0: return 0; case 1: return 0xFFFFFFFF; case 2: return rng() % 3; default: return rng(); } }
static void Fill(uint32_t* p, unsigned n) {
    const unsigned mode = rng() % 5;
    for (unsigned i = 0; i < n; ++i) p[i] = mode == 0 ? 0xFFFFFFFF : mode == 1 ? rng() | 0x80000000 : Word();
    if (rng() % 3 == 0) for (unsigned i = rng() % (n + 1); i < n; ++i) p[i] = 0;
    if (rng() % 3 == 0) for (unsigned i = rng() % (n + 1); i-- > 0;) p[i] = 0;
}
static bool Eq(const void* a, const void* b, size_t n) { return memcmp(a, b, n) == 0; }

template <unsigned N> static void TestAddTwo(uintptr_t ea) {
    for (int k = 0; k < 20000; ++k) {
        ttmath::UInt<N> a, b; Fill(a.table, N); b = a;
        const uint32_t x2 = Word(), x1 = Word(); const unsigned i = rng() % (N - 1);
        const uint32_t ra = O<uint32_t>(ea, &a, x2, x1, i), rb = b.AddTwoInts(x2, x1, i);
        CHECK(ra == rb && Eq(&a, &b, sizeof a), "AddTwo %u i=%u", N, i);
    }
    ttmath::UInt<N> u = {};
    CHECK(Catch([&] { O<uint32_t>(ea, &u, 1u, 1u, N - 1); }) == Catch([&] { u.AddTwoInts(1, 1, N - 1); }), "assert %u", N);
}
template <unsigned ss> static void TestMul(uintptr_t big3, uintptr_t big2, uintptr_t mul3, int n) {
    for (int k = 0; k < n; ++k) {
        uint32_t x[ss], y[ss]; Fill(x, ss); Fill(y, ss);
        ttmath::UInt<ss * 2> a, b; memset(&a, 1, sizeof a); memset(&b, 1, sizeof b);
        ttmath::Karatsuba<ss> m;
        if (big3) {
            const unsigned s1 = rng() % (ss + 1), e1 = rng() % (ss + 1), s2 = rng() % (ss + 1), e2 = rng() % (ss + 1);
            O<void>(big3, &m, x, y, &a, s1, e1, s2, e2); m.Mul2Big3(x, y, &b, s1, e1, s2, e2);
            CHECK(Eq(&a, &b, sizeof a), "Mul2Big3 %u", ss);
        }
        if (big2) { O<void>(big2, &m, x, y, &a); m.Mul2Big2(x, y, &b); CHECK(Eq(&a, &b, sizeof a), "Mul2Big2 %u", ss); }
        O<void>(mul3, &m, x, y, a.table); m.Mul3Big2(x, y, b.table);
        CHECK(Eq(&a, &b, sizeof a), "Mul3Big2 %u", ss);
    }
}
template <unsigned ss, unsigned ss2> static void TestStep(uintptr_t ea, int n) {
    constexpr unsigned size3 = (ss + ss2) * 2;
    ttmath::KaratsubaStep<ss, ss2, size3> m;
    for (int k = 0; k < n; ++k) {
        uint32_t x0[ss], y0[ss], x1[ss2], y1[ss2], a[size3], b[size3];
        Fill(x0, ss); Fill(y0, ss); Fill(x1, ss2); Fill(y1, ss2);
        O<void>(ea, &m, x1, x0, y1, y0, a); m.Mul3Big3(x1, x0, y1, y0, b);
        CHECK(Eq(a, b, sizeof a), "Step %u %u", ss, ss2);
    }
}
using U = ttmath::UInt100;
static void TestVectors() {
    for (int k = 0; k < 60000; ++k) {
        uint32_t a = Word(), b = Word(), ra[2], rb[2];
        OC<void>(0x100572B0, a, b, ra, ra + 1); ttmath::MulTwoWords(a, b, rb, rb + 1);
        CHECK(Eq(ra, rb, 8), "MulTwoWords");
        uint32_t c = rng() >> rng() % 31; if (!c) c = 1; a %= c;
        OC<void>(0x10058420, a, b, c, ra, ra + 1); ttmath::DivTwoWords(a, b, c, rb, rb + 1);
        CHECK(Eq(ra, rb, 8), "DivTwoWords");
        const unsigned n = 1 + rng() % 30, n2 = 1 + rng() % n;
        uint32_t v[30], w[30], x[30], y[30]; Fill(v, n); Fill(w, n2);
        if (rng() % 4 == 0) memcpy(w, v, n2 * 4);
        const bool sub = rng() & 1, alias = rng() & 1; const uintptr_t ea = sub ? 0x10058580 : 0x10058500; auto fn = sub ? ttmath::SubVector : ttmath::AddVector;
        memcpy(x, v, sizeof x); memcpy(y, v, sizeof y);
        const uint32_t r1 = OC<uint32_t>(ea, alias ? (const uint32_t*)x : v, (const uint32_t*)w, n, n2, x), r2 = fn(alias ? y : v, w, n, n2, y);
        CHECK(r1 == r2 && Eq(x, y, n * 4), "vector sub=%d %u %u", sub, n, n2);
    }
    uint32_t z[4] = {}, r;
    CHECK(Catch([&] { OC<void>(0x10058420, 0u, 1u, 0u, &r, &r); }) == Catch([&] { ttmath::DivTwoWords(0, 1, 0, &r, &r); }), "div assert");
    CHECK(g_log.size() > 20, "assert not logged");
    CHECK(Catch([&] { OC<uint32_t>(0x10058500, z, z, 1u, 2u, z); }) == Catch([&] { ttmath::AddVector(z, z, 1, 2, z); }), "add assert");
    CHECK(Catch([&] { OC<uint32_t>(0x10058580, z, z, 1u, 2u, z); }) == Catch([&] { ttmath::SubVector(z, z, 1, 2, z); }), "sub assert");
}
static void TestUInt() {
    U u = {};
    CHECK(Catch([&] { O<uint32_t>(0x10058290, &u, 1u, 100u); }) == Catch([&] { u.AddInt(1, 100); }), "AddInt assert");
    for (int k = 0; k < 20000; ++k) {
        U a, b, s; Fill(a.table, 100); b = a; Fill(s.table, 100);
        uint32_t v = Word(), ra = 0, rb = 0, r1, r2; const unsigned i = rng() % 100;
        r1 = O<uint32_t>(0x10058290, &a, v, i); r2 = b.AddInt(v, i);
        CHECK(r1 == r2 && Eq(&a, &b, sizeof a), "AddInt");
        v = rng() % 3; r1 = O<uint32_t>(0x10057430, &a, &s, v); r2 = b.Add(&s, v);
        CHECK(r1 == r2 && Eq(&a, &b, sizeof a), "Add");
        v = Word(); r1 = O<uint32_t>(0x10059180, &a, v); r2 = b.MulInt(v);
        CHECK(r1 == r2 && Eq(&a, &b, sizeof a), "MulInt");
        Fill(a.table, 100); b = a; v = Word(); const bool noRest = rng() % 4 == 0;
        r1 = O<uint32_t>(0x10059240, &a, v, noRest ? nullptr : &ra); r2 = b.DivInt(v, noRest ? nullptr : &rb);
        CHECK(r1 == r2 && ra == rb && Eq(&a, &b, sizeof a), "DivInt %x", v);
        if (k % 5) continue;
        ttmath::UInt200 x, y;
        O<void>(0x1005F550, &a, &s, &x); b.MulFastestBig(&s, &y);
        CHECK(Eq(&x, &y, sizeof x), "MulFastestBig");
        r1 = O<uint32_t>(0x1005F680, &a, &s); r2 = b.MulFastest(&s);
        CHECK(r1 == r2 && Eq(&a, &b, sizeof a), "MulFastest");
    }
}
static std::string Text(const msvc71::string& s) { return std::string(s.c_str(), s.size) + "|" + std::to_string(s.capacity); }
static void TestStrings() {
    int overflows = 0;
    for (int k = 0; k < 1500; ++k) {
        static const char kAlphabet[] = "0123456789abcdefABCDEFgzGZ -\n\t\r\xE9";
        std::string s; const unsigned b = k % 7 == 0 ? rng() % 20 : 2 + rng() % 15;
        for (int i = rng() % 4; i > 0; --i) s += " \t\r\n"[rng() % 4];
        const int len = k % 11 == 0 ? 1000 : rng() % 90;   // 1000 digits in a large base overflow 3200 bits
        for (int i = 0; i < len; ++i) s += len == 1000 || rng() % 200 ? kAlphabet[rng() % (b >= 2 && b <= 10 ? b : b <= 16 ? 16 : 10)] : kAlphabet[rng() % 32];
        U a, c; memset(&a, 5, sizeof a); c = a; const char *p1 = nullptr, *p2 = nullptr; bool v1 = true, v2 = true; const bool out = rng() % 4;
        const uint32_t r1 = O<uint32_t>(0x1005F730, &a, s.c_str(), b, out ? &p1 : nullptr, out ? &v1 : nullptr);
        const uint32_t r2 = c.FromString(s.c_str(), b, out ? &p2 : nullptr, out ? &v2 : nullptr);
        overflows += r1 && b >= 2 && b <= 16; CHECK(r1 == r2 && p1 == p2 && v1 == v2 && Eq(&a, &c, sizeof a), "FromString b=%u %u/%u", b, r1, r2);
        if (k % 2) { Fill(a.table, 100); if (k % 4 == 1) for (int i = rng() % 5; i < 100; ++i) a.table[i] = 0; c = a; }
        msvc71::string x, y;
        O<void*>(0x1005A710, &a, &x, b); CHECK(c.ToStringValue(&y, b) == &y, "ret");
        CHECK(Text(x) == Text(y), "ToStringValue b=%u", b);
        const unsigned b2 = rng() % 19;
        O<void>(0x10059E20, &a, &x, b2); c.ToString(&y, b2);
        CHECK(Text(x) == Text(y), "ToString b=%u", b2);
        const unsigned n = x.size, i = rng() % (n + 1), j = i + rng() % (n - i + 1); char *q1, *q2;
        O<void*>(0x10057B90, &x, &q1, x._Myptr() + i, x._Myptr() + j); CHECK(y.erase_range(&q2, y._Myptr() + i, y._Myptr() + j) == &q2, "ret");
        CHECK(q1 - x._Myptr() == q2 - y._Myptr() && Text(x) == Text(y), "erase");
        O<void*>(0x10057B90, &x, &q1, (char*)nullptr, (char*)nullptr); y.erase_range(&q2, nullptr, nullptr);
        CHECK(q1 - x._Myptr() == q2 - y._Myptr() && Text(x) == Text(y), "erase null");
        g_side = 0; x.tidy(); g_side = 1; y.tidy();
        O<void*>(0x10057F60, &x, s.c_str()); CHECK(y.construct_sz(s.c_str()) == &y, "ret");
        CHECK(Text(x) == Text(y), "construct_sz");
        x.tidy(); y.tidy();
    }
    CHECK(overflows > 5, "overflows %d", overflows);
}
template <class E> static std::string Dump(E& e) { std::string s((char*)&e, 12); return s + Text(e.text); }
static void TestExceptions() {
    for (const char* t : {"short", "a much longer message that needs heap memory"}) {
        msvc71::string s; s.construct_sz(t);
        alignas(4) uint8_t m1[0x30], m2[0x30], m3[0x30], m4[0x30];
        for (auto* m : {m1, m2, m3, m4}) memset(m, 0xAB, 0x30);
        auto &a = *(msvc71::logic_error*)m1, &b = *(msvc71::logic_error*)m2, &a2 = *(msvc71::logic_error*)m3, &b2 = *(msvc71::logic_error*)m4;
        O<void*>(0x10057EA0, &a, &s); CHECK(b.Construct(&s) == &b, "ret"); CHECK(Dump(a) == Dump(b), "logic ctor");
        O<void*>(0x10059FA0, &a2, &a); b2.ConstructCopy(&b); CHECK(Dump(a2) == Dump(b2), "logic copy");
        CHECK(!strcmp(O<const char*>(0x10057DA0, &a), b.What()) && !strcmp(b.What(), t), "what");
        O<void>(0x10057D60, &a); b.Destruct(); CHECK(Dump(a) == Dump(b), "logic dtor");
        O<void*>(0x10057DB0, &a2, 0); CHECK(b2.ScalarDelete(0) == &b2, "ret"); CHECK(Dump(a2) == Dump(b2), "logic sdd");
        auto &c = *(msvc71::runtime_error*)m1, &d = *(msvc71::runtime_error*)m2;
        O<void*>(0x10057F00, &c, &s); CHECK(d.Construct(&s) == &d, "ret"); CHECK(Dump(c) == Dump(d), "runtime ctor");
        CHECK(!strcmp(O<const char*>(0x10057E10, &c), d.What()) && !strcmp(d.What(), t), "what");
        O<void>(0x10057DD0, &c); d.Destruct(); CHECK(Dump(c) == Dump(d), "runtime dtor");
        g_side = 0; void* h1 = TNew(0x30); g_side = 1; void* h2 = TNew(0x30); void* h3 = TNew(0x30);
        O<void*>(0x10057F00, h1, &s); O<void*>(0x10057E20, h1, 1);
        ((msvc71::runtime_error*)h2)->Construct(&s); ((msvc71::runtime_error*)h2)->ScalarDelete(1);
        ((msvc71::logic_error*)h3)->Construct(&s); ((msvc71::logic_error*)h3)->ScalarDelete(1);
        auto &e = *(ttmath::RuntimeError*)m1, &f = *(ttmath::RuntimeError*)m2;
        for (int k = 0; k < 2; ++k) {
            O<void*>(0x10058090, &e, t, 77); CHECK(f.ConstructError(t, 77) == &f, "ret");
            CHECK(Dump(e.base) == Dump(f.base) && e.file == f.file && e.line == f.line, "error ctor");
            if (k) { O<void>(0x10058140, &e); f.DestructError(); } else { O<void*>(0x10058120, &e, 0); f.ScalarDeleteError(0); }
            CHECK(Dump(e.base) == Dump(f.base), "error dtor");
        }
        s.tidy();
    }
}
// ---- AuthKey / GPCI ----
static bool g_ped, g_file; static uint8_t g_data[100];
static void* __cdecl FGtaPed() { L('p'); return g_ped ? &g_ped : nullptr; }
static void __fastcall FSetPos(void* c, int, float a, float b, float d, float e, float f, float g) { L('S'); L(c); L(a); L(b); L(d); L(e); L(f); L(g); }
static void __fastcall FLookAt(void* c, int, float a, float b, float d, int s) { L('A'); L(c); L(a); L(b); L(d); L(s); }
void CCamera::SetPosition(float a, float b, float d, float e, float f, float g) { FSetPos(this, 0, a, b, d, e, f, g); }
void CCamera::LookAt(float a, float b, float d, int s) { FLookAt(this, 0, a, b, d, s); }
static void* __fastcall FFindPed(void* g, int) { L('F'); L(g); return &g_file; }
static double __fastcall FDistance(void* p, int) { L('D'); L(p); return 1.5; }
static void __cdecl FUnprotect(uintptr_t a, size_t n) { L('U'); L(a); L(n); }
static int __fastcall FIndex(void* a, int, uint32_t h) { L('I'); L(a); L(h); return g_file ? 42 : -1; }
static uint8_t* __fastcall FData(void* a, int, int i) { L('G'); L(a); L(i); return g_data; }
static void TestAuth() {
    struct { void* p[4]; } game = {{nullptr, &g_ped, nullptr, nullptr}}; void* vt[8] = {}; vt[5] = (void*)FData; vt[7] = (void*)FIndex; void** arc = vt;
    for (int n = -64; n < 512; ++n) {
        CHECK(OC<int>(0x10056F60, n) == raknet::NibbleToHex(n), "nibble %d", n);
    }
    uint8_t* code = (uint8_t*)0x4D3AA0; int written = 0;
    for (int k = 0; k < 3000; ++k) {
        char key[260]; const int len = rng() % 250; for (int i = 0; i < len; ++i) key[i] = 1 + rng() % 255; key[len] = 0;
        for (auto& c : g_data) c = rng(); for (int i = 0; i < 20; ++i) code[i] = rng();
        g_ped = rng() % 5; g_file = rng() % 4;
        samp::Var<void*>(0x1026E8F4) = rng() % 8 ? &game : nullptr; samp::Var<void*>(0x1026E88C) = &arc;
        char a[1200], b[1200]; memset(a, 'x', sizeof a); memset(b, 'x', sizeof b);
        g_log.clear(); OC<void>(0x10056FB0, a, (const char*)key); const std::string l1 = g_log;
        g_log.clear(); raknet::GenerateAuthKeyResponse(b, key);
        CHECK(l1 == g_log && Eq(a, b, sizeof a), "auth ped=%d file=%d", g_ped, g_file);
        written += a[0] != 'x';
        samp::Var<void*>(0x1026E8DC) = rng() % 3 ? &game : nullptr;
        const uint32_t mult = k % 3 ? 1001 : Word();
        OC<void>(0x1005F860, a, (const char*)key, mult); raknet::GenerateGPCI(b, key, mult);
        CHECK(Eq(a, b, sizeof a), "gpci %.60s / %.60s", a, b);
        uint8_t dig[20]; for (auto& d : dig) d = rng();
        OC<void>(0x10056F70, a, (const uint8_t*)dig); raknet::DigestToHex(b, dig); CHECK(Eq(a, b, sizeof a), "hex");
    }
    CHECK(written > 1500, "written %d", written);
}
static uint8_t g_gta[0x200000];
int main() {
    if ((uintptr_t)g_gta > 0x4D3AA0 || (uintptr_t)g_gta + sizeof g_gta < 0x4D3AB4) { puts("g_gta does not cover 0x4D3AA0"); return 2; }
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h;
    Patch(0x100C6B0A, (void*)&TNew); Patch(0x100C73F4, (void*)&TNew); Patch(0x100C6CC3, (void*)&TDelete); Patch(0x100C7275, (void*)&TDelete); Patch(0x100C7E05, (void*)&FThrow);
    Patch(0x100B33D0, (void*)&FGtaPed); Patch(0x1009D070, (void*)&FSetPos); Patch(0x1009D0D0, (void*)&FLookAt); Patch(0x10001010, (void*)&FFindPed); Patch(0x1009EA80, (void*)&FDistance); Patch(0x100A9C30, (void*)&FUnprotect);
    TestVectors(); printf("vectors %d\n", g_fails);
    TestAddTwo<6>(0x10058C10); TestAddTwo<8>(0x10058B90); TestAddTwo<100>(0x10058300); TestAddTwo<200>(0x10058480);
    TestUInt(); printf("uint %d\n", g_fails);
    TestMul<3>(0x10059C50, 0x1005A650, 0x1005B850, 20000); TestMul<4>(0x10059BB0, 0x1005A5D0, 0x1005C140, 20000);
    TestMul<6>(0, 0, 0x1005CAF0, 20000); TestMul<7>(0, 0, 0x1005CAD0, 20000); TestMul<12>(0, 0, 0x1005D960, 8000);
    TestMul<13>(0, 0, 0x1005D940, 8000); TestMul<25>(0, 0, 0x1005E410, 4000); TestMul<50>(0, 0, 0x1005F030, 2000);
    TestMul<100>(0x100593C0, 0, 0x1005F500, 2000);
    TestStep<3, 3>(0x1005BF20, 20000); TestStep<4, 3>(0x1005C610, 20000); TestStep<6, 6>(0x1005D6F0, 8000); TestStep<7, 6>(0x1005CFC0, 8000);
    TestStep<13, 12>(0x1005DEA0, 4000); TestStep<25, 25>(0x1005ED30, 2000); TestStep<50, 50>(0x1005F2C0, 1000);
    printf("mul %d\n", g_fails);
    TestExceptions(); printf("exceptions %d\n", g_fails);
    TestStrings(); printf("strings %d\n", g_fails);
    TestAuth();
    CHECK(g_live[0] == 0 && g_live[1] == 0, "live %ld/%ld", g_live[0], g_live[1]);
    printf("fails: %d, live %ld/%ld\n", g_fails, g_live[0], g_live[1]);
    return g_fails != 0;
}
