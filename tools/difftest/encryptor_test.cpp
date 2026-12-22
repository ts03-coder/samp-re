// Differential test of DataBlockEncryptor against the original samp.dll (32-bit, vcvarsall x86; R = samp-re\src\raknet):
//   cl /nologo /std:c++latest /EHsc /O2 /utf-8 /I samp-re\src tools\difftest\encryptor_test.cpp R\DataBlockEncryptor.cpp R\CheckSum.cpp R\Rand.cpp
// Both versions take random numbers from the same randomMT state, which is restored before the second call.
#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <random>
#include "core/Base.h"
#include "core/Hook.h"
#include "raknet/CheckSum.h"
#include "raknet/DataBlockEncryptor.h"

namespace raknet { void __cdecl seedMT(uint32_t); uint32_t __cdecl randomMT(); }
size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }

static uint8_t g_state[0x9C8]; static int g_left;
static void Save() { memcpy(g_state, (void*)samp::VA(0x10118DB0), sizeof g_state); g_left = samp::Var<int>(0x100FE7EC); }
static void Load() { memcpy((void*)samp::VA(0x10118DB0), g_state, sizeof g_state); samp::Var<int>(0x100FE7EC) = g_left; }

static int g_fails = 0;
#define CHECK(c, ...) do { if (!(c)) { if (g_fails++ < 15) { printf("FAIL %d %s | ", __LINE__, #c); printf(__VA_ARGS__); puts(""); } } } while (0)

struct Buffers { uint8_t in[2100], out[2100]; int length; };   // the tail catches writes out of bounds

int main() {
    HMODULE h = LoadLibraryExA("D:/samp.dll/bin/samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { printf("load fail %lu\n", GetLastError()); return 1; }
    samp::g_base = reinterpret_cast<uintptr_t>(h);
    std::mt19937 rng(11);
    raknet::seedMT(12345);
    static raknet::DataBlockEncryptor e[2];
    static Buffers a, b;
    auto fill = [&](void* p, size_t n) { for (size_t i = 0; i < n; i++) ((uint8_t*)p)[i] = (uint8_t)rng(); };
    int accepted = 0, rejected = 0, skipped = 0, negative = 0;
    for (int it = 0; it < 200000; it++) {
        if (it % 1000 == 0) {
            fill(&e[0], sizeof e[0]); e[1] = e[0];
            CHECK(samp::Thiscall<void*>(0x10056210, &e[0]) == &e[0] && e[1].Construct() == &e[1], "ctor return");
            CHECK(memcmp(&e[0], &e[1], sizeof e[0]) == 0 && e[1].delta == 0x9E3779B9, "ctor");
            samp::Thiscall<void>(0x10056260, &e[0], a.in); e[1].SetKey(a.in);
            CHECK(memcmp(&e[0], &e[1], sizeof e[0]) == 0 && samp::Thiscall<bool>(0x10056250, &e[0]) && e[1].IsKeySet(), "SetKey");
            samp::Thiscall<void>(0x10056270, &e[0]); e[1].UnsetKey();
            CHECK(memcmp(&e[0], &e[1], sizeof e[0]) == 0 && !e[1].IsKeySet(), "UnsetKey");
            e[0].keySet = true; samp::Thiscall<void*>(0x10024E80, &e[0]); e[1].keySet = true;
            static_cast<raknet::DataBlockEncryptorBase&>(e[1]).Construct();
            CHECK(memcmp(&e[0], &e[1], sizeof e[0]) == 0, "base ctor");
        }
        uint32_t v[2][2]; fill(v[0], 8); memcpy(v[1], v[0], 8);
        const uint32_t v0 = v[0][0], v1 = v[0][1];
        samp::Thiscall<void>(0x10056280, &e[0], &v[0][0], &v[0][1]); e[1].EncryptBlock(&v[1][0], &v[1][1]);
        CHECK(memcmp(v[0], v[1], 8) == 0, "EncryptBlock");
        samp::Thiscall<void>(0x10056400, &e[0], &v[0][0], &v[0][1]); e[1].DecryptBlock(&v[1][0], &v[1][1]);
        CHECK(memcmp(v[0], v[1], 8) == 0 && v[1][0] == v0 && v[1][1] == v1, "DecryptBlock");

        // Encrypt: in place or into another buffer
        const int len = it % 50 == 0 ? rng() % 1400 : rng() % 60;
        const bool inPlace = rng() & 1;
        fill(a.in, 1500); fill(a.out, 1500); a.length = -1; b = a;
        uint8_t plain[1500]; memcpy(plain, a.in, len);
        Save(); samp::Thiscall<void>(0x10056590, &e[0], a.in, len, inPlace ? a.in : a.out, &a.length); const uint32_t next = raknet::randomMT();
        Load(); e[1].Encrypt(b.in, len, inPlace ? b.in : b.out, &b.length);
        CHECK(raknet::randomMT() == next, "randomMT count");
        CHECK(memcmp(&a, &b, sizeof a) == 0, "Encrypt len=%d %d/%d", len, a.length, b.length);

        // Decrypt: real, damaged or random ciphertext; output is sometimes separate
        uint8_t* cipher = inPlace ? a.in : a.out;
        int size = a.length;
        const int kind = rng() % 4;
        if (kind == 1) cipher[rng() % size] ^= 1 << rng() % 8;
        if (kind == 2) { size = rng() % 5 * 8; fill(cipher, size + 8); }
        if (kind == 3) size = (int)(rng() % 80) - 8;
        static uint8_t c[2][2100], d[2][2100];
        memcpy(c[0], cipher, sizeof c[0]); fill(d[0], 1500);
        const bool alias = rng() % 4 != 0;
        if (size >= 8 && size % 8 == 0) {   // predict data that would be accepted with a negative length: the original corrupts memory then
            static uint8_t t[2100]; memcpy(t, c[0], sizeof t);
            for (int i = 0; i < size; i += 8) e[1].DecryptBlock((uint32_t*)(t + i), (uint32_t*)(t + i + 4));
            if (!alias && rng() % 2) { raknet::CheckSum s; s.AddBuffer(t + 1, size - 1); d[0][0] = (uint8_t)(s.Get() ^ s.Get() << 4); }
            const uint8_t* head = alias ? t : d[0];
            raknet::CheckSum s; s.AddBuffer(t + 1, size - 1);
            if (size - 2 - (head[1] & 15) < 0) {
                if ((uint8_t)(s.Get() ^ s.Get() << 4) == head[0]) { skipped++; continue; }
                negative++;
            }
        }
        memcpy(c[1], c[0], sizeof c[0]); memcpy(d[1], d[0], sizeof d[0]);
        int la = -77, lb = -77;
        const bool ra = samp::Thiscall<bool>(0x100566A0, &e[0], c[0], size, alias ? c[0] : d[0], &la);
        const bool rb = e[1].Decrypt(c[1], size, alias ? c[1] : d[1], &lb);
        CHECK(ra == rb && la == lb, "Decrypt size=%d %d/%d len %d/%d", size, ra, rb, la, lb);
        CHECK(memcmp(c[0], c[1], sizeof c[0]) == 0 && memcmp(d[0], d[1], sizeof d[0]) == 0, "Decrypt data size=%d", size);
        if (kind == 0 && alias) CHECK(rb && lb == len && memcmp(c[1], plain, len) == 0, "round trip len=%d", len);
        (rb ? accepted : rejected)++;
    }
    int x = -77, y = -77;
    CHECK(!samp::Thiscall<bool>(0x100566A0, &e[0], (void*)nullptr, 8, a.out, &x) && !e[1].Decrypt(nullptr, 8, a.out, &y) && x == y, "null");
    printf("fails %d | accepted %d rejected %d negative-length rejected %d skipped %d\n", g_fails, accepted, rejected, negative, skipped);
    return g_fails != 0;
}
