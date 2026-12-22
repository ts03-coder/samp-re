#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <random>
#include "D:/samp.dll/samp-re/src/raknet/BigTypes.cpp"

size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }
using W = uint32_t;
std::mt19937 rng(1);
void rnd(W* a, int n) { for (int i = 0; i < n; i++) { int k = rng() % 4; a[i] = k == 0 ? 0 : k == 1 ? 0xFFFFFFFF : rng(); } }
int fails = 0;
#define CHK(cond, name) if (!(cond)) { if (fails++ < 20) printf("FAIL %s\n", name); }
int main() {
    HMODULE h = LoadLibraryExA("D:/samp.dll/bin/samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { printf("load fail %lu\n", GetLastError()); return 1; }
    uintptr_t b = (uintptr_t)h - 0x10000000;
    printf("base %p\n", h);
    auto O = [&](uintptr_t a) { return (void*)(a + b); };
    typedef bool(__cdecl* Cmp)(const W*, const W*); typedef void(__cdecl* Un)(W*); typedef void(__cdecl* Bin)(W*, const W*); typedef void(__cdecl* Sh)(W*, unsigned);
    struct { uintptr_t a; int n; Cmp f; const char* name; } cmps[] = {{0x100393B0,4,big::Greater128,"G128"},{0x100397E0,8,big::Greater256,"G256"},{0x100399D0,16,big::Greater512,"G512"}};
    struct { uintptr_t a; int n; Un f; const char* name; } uns[] = {{0x10039410,4,big::Decrement128,"D128"},{0x10039550,8,big::Decrement256,"D256"},{0x10039460,16,big::Decrement512,"D512"},
        {0x100398C0,4,big::ShiftRight1_128,"R1_128"},{0x10039BD0,8,big::ShiftRight1_256,"R1_256"},{0x10039AD0,16,big::ShiftRight1_512,"R1_512"},
        {0x10039E00,4,big::ShiftLeft1_128,"L1_128"},{0x10039B60,8,big::ShiftLeft1_256,"L1_256"},{0x10039AA0,16,big::ShiftLeft1_512,"L1_512"},{0x10039C50,8,big::Square256,"Sq256"}};
    struct { uintptr_t a; int n, m; Bin f; const char* name; } bins[] = {{0x100395F0,4,4,big::Add128,"A128"},{0x10039650,8,8,big::Add256,"A256"},{0x10039CF0,16,16,big::Add512,"A512"},
        {0x10039590,4,4,big::Subtract128,"S128"},{0x10039940,8,8,big::Subtract256,"S256"},{0x10039B00,16,16,big::Subtract512,"S512"},
        {0x10039E40,8,4,big::Multiply256x128,"M256x128"},{0x10039ED0,16,8,big::Multiply512x256,"M512x256"}};
    struct { uintptr_t a; int n; Sh f; const char* name; } shs[] = {{0x10039D70,4,big::ShiftLeft128,"SL128"},{0x10039700,8,big::ShiftLeft256,"SL256"},{0x10039A10,16,big::ShiftLeft512,"SL512"}};
    for (int it = 0; it < 20000; it++) {
        W x[32], y[32], x2[32], r1[32], r2[32];
        for (auto& c : cmps) { rnd(x, c.n); rnd(y, c.n); if (it & 1) memcpy(y, x, c.n * 4), y[rng() % c.n] ^= rng() & 1; CHK(((Cmp)O(c.a))(x, y) == c.f(x, y), c.name); }
        for (auto& u : uns) { rnd(x, u.n); memcpy(r1, x, 128); memcpy(r2, x, 128); ((Un)O(u.a))(r1); u.f(r2); CHK(!memcmp(r1, r2, u.n * 4), u.name); }
        for (auto& q : bins) { rnd(x, q.n); rnd(y, q.m); memcpy(r1, x, 128); memcpy(r2, x, 128); ((Bin)O(q.a))(r1, y); q.f(r2, y); CHK(!memcmp(r1, r2, q.n * 4), q.name); }
        for (auto& s : shs) { rnd(x, s.n); unsigned bits = rng() % (s.n * 32); memset(r1, 0, 128); memset(r2, 0, 128); memcpy(r1, x, s.n*4); memcpy(r2, x, s.n*4); ((Sh)O(s.a))(r1, bits); s.f(r2, bits); CHK(!memcmp(r1, r2, s.n * 4), s.name); }
    }
    printf("fails: %d\n", fails);
    return fails != 0;
}
