// Differential test of RakNetStatistics.cpp and RakClient's static data against the original samp.dll (32-bit, vcvarsall x86; R = samp-re\src\raknet):
//   cl /nologo /std:c++latest /EHsc /O2 /utf-8 /I samp-re\src tools\difftest\rakstats_test.cpp R\RakNetStatistics.cpp R\RakNetTypes.cpp R\BitStream.cpp
// The image's sprintf is replaced with a stub that compares the raw argument words; GetTime returns the values we set.
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#define private public   // BitStream::data is needed
#include "raknet/RakNetStatistics.h"
#include "raknet/RakClient.cpp"

size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }
static void Patch(uintptr_t ea, void* fn) {
    uint8_t* p = reinterpret_cast<uint8_t*>(samp::VA(ea)); DWORD old;
    VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old);
    p[0] = 0xE9; *reinterpret_cast<int32_t*>(p + 1) = (int32_t)((uintptr_t)fn - (uintptr_t)p - 5);
}
static int g_fails = 0;
#define CHECK(c, ...) do { if (!(c)) { if (g_fails++ < 15) { printf("FAIL %d %s | ", __LINE__, #c); printf(__VA_ARGS__); puts(""); } } } while (0)
static std::mt19937 rng(9);
static std::string g_log; static uint32_t g_time, g_step;
static uint32_t __cdecl FTime() { return g_time += g_step; }
// The number of argument words comes from the original's add esp after the call (without out and format).
static int __cdecl FPrintf(char* out, const char* format, ...) {
    const uintptr_t f = (uintptr_t)format - samp::g_base + 0x10000000;
    const int words = f == 0x100E88A8 ? 0 : f == 0x100E8720 ? 20 : f == 0x100E8220 ? 86 : f == 0x100E8110 ? 14 : -1;
    CHECK(words >= 0, "format %x", (unsigned)f);
    g_log.append((char*)&out, 4); g_log.append((char*)&f, 4); g_log.append((char*)(&format + 1), words * 4);
    return 0;
}
struct Remote { void* self; raknet::PlayerID id; const char* data; int length; int calls; } g_remote;
static void __fastcall FSetRemote(void* self, int, raknet::PlayerID id, const char* data, int length) { g_remote = {self, id, data, length, g_remote.calls + 1}; }

static uint32_t Word() { switch (rng() % 6) { case 0: return 0; case 1: return 0xFFFFFFFF; case 2: return rng() % 100; default: return rng() >> rng() % 32; } }
static void Fill(raknet::RakNetStatisticsStruct& s) {
    for (size_t i = 0; i < sizeof s / 4; ++i) ((uint32_t*)&s)[i] = Word();
    if (rng() % 8) s.bitsPerSecond = rng() / 7.0;
}
static void TestStatistics() {
    uint32_t* state = &samp::Var<uint32_t>(0x10118AB8); int kinds[5] = {}, denormals = 0;
    for (int k = 0; k < 400000; ++k) {
        raknet::RakNetStatisticsStruct a, b, c; Fill(a); Fill(b); c = a;
        samp::Thiscall<void>(0x10037920, &a, (const void*)&b); c.AddAssign(&b);
        CHECK(!memcmp(&a, &c, sizeof a), "operator+=");
        uint32_t before[6], after[6]; for (auto& w : before) w = Word();   // +4 between the time and the counters is unused
        memcpy(state, before, 24);
        const int verbosity = rng() % 6; const uint32_t time = Word(), step = Word(); char out[4]; const bool null = rng() % 50 == 0;
        g_time = time; g_step = step; g_log.clear();
        samp::Cdecl<void>(0x10035ED0, null ? nullptr : (const void*)&b, out, verbosity);
        const std::string log = g_log; const uint32_t end = g_time; memcpy(after, state, 24);
        memcpy(state, before, 24); g_time = time; g_log.clear();
        raknet::StatisticsToString(null ? nullptr : &b, out, verbosity);
        if (log != g_log && g_fails < 3 && log.size() == g_log.size())
            for (size_t i = 0; i < log.size() / 4; ++i) if (((uint32_t*)log.data())[i] != ((uint32_t*)g_log.data())[i])
                printf("  v%d word %zu: %08x %08x\n", verbosity, i, ((uint32_t*)log.data())[i], ((uint32_t*)g_log.data())[i]);
        // x87 rounds a denormal product twice, SSE once, so the lowest bit of numbers below 1e-307 can differ.
        const double scaled = b.bitsPerSecond * 0.001;
        const bool denormal = scaled != 0 && scaled > -2.3e-308 && scaled < 2.3e-308;
        if (denormal && log != g_log) { denormals++; continue; }
        CHECK(log == g_log, "text v=%d", verbosity); CHECK(end == g_time, "time v=%d", verbosity);
        CHECK(!memcmp(after, state, 24), "state v=%d", verbosity);
        if (!null && verbosity < 5 && !log.empty()) kinds[verbosity]++;
    }
    printf("verbosity 1/2/4: %d %d %d, denormals %d\n", kinds[1], kinds[2], kinds[4], denormals);
}
static void TestStaticData() {
    using namespace raknet;
    static uint8_t m1[0x4000], m2[0x4000]; int found = 0, local = 0, remote = 0;
    auto *c1 = (RakClient*)m1, *c2 = (RakClient*)m2; auto *i1 = (RakClientIface*)(m1 + 0xDDE), *i2 = (RakClientIface*)(m2 + 0xDDE);
    const PlayerID unassigned = samp::Var<PlayerID>(0x100FE778);
    CHECK(sizeof(RakClient) <= sizeof m1, "size");
    for (int k = 0; k < 20000; ++k) {
        for (auto* c : {c1, c2}) c->LocalStaticData()->Construct();
        const uint32_t seed = rng();
        for (auto* c : {c1, c2}) {
            std::mt19937 r(seed);
            for (auto& o : c->otherClients) { o.StaticData()->Construct(); o.playerId.binaryAddress = r() % 40; o.playerId.port = r() % 2; }
        }
        for (auto* c : {c1, c2}) {   // old contents that Reset has to clear
            c->LocalStaticData()->Write("old", 3); for (auto& o : c->otherClients) o.StaticData()->Write("old", 3);
        }
        PlayerID id = unassigned; if (rng() % 4) { id.binaryAddress = rng() % 40; id.port = rng() % 2; }
        auto* p1 = (uint8_t*)samp::Thiscall<void*>(0x100349A0, i1, id); auto* p2 = (uint8_t*)i2->GetStaticClientData(id);
        CHECK((p1 ? p1 - m1 : -1) == (p2 ? p2 - m2 : -1), "get %d", k);
        char data[200]; for (auto& d : data) d = rng(); const int length = rng() % 200;
        g_remote.calls = 0; samp::Thiscall<void>(0x10034A00, i1, id, (const char*)data, length); const Remote r1 = g_remote;
        g_remote.calls = 0; i2->SetStaticClientData(id, data, length);
        CHECK(r1.calls == g_remote.calls && (!r1.calls || (r1.self == m1 && g_remote.self == m2 && r1.data == g_remote.data && r1.length == g_remote.length &&
              r1.id == id && g_remote.id == id)), "remote");
        for (auto* c : {c1, c2}) {   // pointers to the built-in buffer differ only by the base
            auto fix = [&](BitStream* b) { b->data = (uint8_t*)(b->data - (uint8_t*)c); };
            fix(c->LocalStaticData()); for (auto& o : c->otherClients) fix(o.StaticData());
        }
        CHECK(!memcmp(m1, m2, sizeof m1), "state");
        if (g_remote.calls) remote++; else if (id == unassigned) local++; else found++;
        memset(m1, 0, sizeof m1); memset(m2, 0, sizeof m2);
    }
    printf("local %d, found %d, remote %d\n", local, found, remote);
    CHECK(local > 100 && found > 100 && remote > 100, "coverage");
}
int main() {
    HMODULE h = LoadLibraryExA("D:\\samp.dll\\bin\\samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { puts("no dll"); return 2; }
    samp::g_base = (uintptr_t)h;
    Patch(0x1002E0B0, (void*)&FTime); Patch(0x100C7B93, (void*)&FPrintf); Patch(0x1003DD50, (void*)&FSetRemote);
    // UNASSIGNED_PLAYER_ID is filled in by static initialization, which didn't run here
    samp::Var<raknet::PlayerID>(0x100FE778).binaryAddress = 0xFFFFFFFF; samp::Var<raknet::PlayerID>(0x100FE778).port = 0xFFFF;
    TestStatistics(); TestStaticData();
    printf("fails: %d\n", g_fails);
    return g_fails != 0;
}
