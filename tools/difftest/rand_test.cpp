// Differential test of Rand.cpp (MT19937) against the original samp.dll (32-bit; built like difftest/bigtypes_test.cpp, vcvarsall x86):
//   cl /nologo /std:c++latest /EHsc /O2 /I D:\samp.dll\samp-re\src tools\difftest\rand_test.cpp
// Both versions use the same generator state in the loaded samp.dll image.
#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <random>
#include "D:/samp.dll/samp-re/src/raknet/Rand.cpp"

size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }

int main() {
    HMODULE h = LoadLibraryExA("D:/samp.dll/bin/samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { printf("load fail %lu\n", GetLastError()); return 1; }
    samp::g_base = reinterpret_cast<uintptr_t>(h);
    const uintptr_t b = (uintptr_t)h - 0x10000000;
    auto O = [&](uintptr_t a) { return (void*)(a + b); };
    auto oSeed = (void(__cdecl*)(uint32_t))O(0x10043370);
    auto oRandom = (uint32_t(__cdecl*)())O(0x100434C0);
    auto oFrandom = (float(__cdecl*)())O(0x10043510);
    int& left = *(int*)O(0x100FE7EC);
    std::mt19937 rng(3);
    int fails = 0;
    constexpr int kCount = 2000;   // more than 624, so the state is refilled several times
    static uint32_t a[kCount], c[kCount];
    static float fa[kCount], fc[kCount];
    for (int it = 0; it < 300; it++) {
        const uint32_t s = it < 4 ? it * 0x7FFFFFFF : rng();
        const bool unseeded = it % 10 == 0;   // left < -1: reloadMT seeds itself with 4357
        if (unseeded) left = -2; else oSeed(s);
        for (int i = 0; i < kCount; i++) a[i] = oRandom();
        for (int i = 0; i < kCount; i++) fa[i] = oFrandom();
        if (unseeded) left = -2; else raknet::seedMT(s);
        for (int i = 0; i < kCount; i++) c[i] = raknet::randomMT();
        for (int i = 0; i < kCount; i++) fc[i] = raknet::frandomMT();
        if (memcmp(a, c, sizeof(a)) || memcmp(fa, fc, sizeof(fa))) { if (fails++ < 10) printf("FAIL it=%d seed=%08X\n", it, s); }
    }
    printf("fails: %d\n", fails);
    return fails != 0;
}
