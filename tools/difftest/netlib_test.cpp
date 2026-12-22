// Differential test of RPCMap, CSHA1, SimpleMutex/SocketLayer, StringCompressor/StringTable against the original samp.dll
// (32-bit, vcvarsall x86; R = samp-re\src\raknet):
//   cl /nologo /std:c++latest /EHsc /O2 /utf-8 /I samp-re\src tools\difftest\netlib_test.cpp R\RPCMap.cpp R\CSHA1.cpp R\SocketLayer.cpp
//      R\StringCompressor.cpp R\BitStream.cpp
// The image's CRT is replaced with the test's (which keeps track of blocks); WinSock and critical sections in the IAT become stubs that log calls.
#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <random>
#include <string>
#include <vector>
#include "core/Base.h"
#include "core/Hook.h"
#include "raknet/BitStream.h"
#include "raknet/RPCMap.h"
#include "raknet/CSHA1.h"
#include "raknet/SocketLayer.h"
#include "raknet/StringCompressor.h"

size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }

static int g_side = 1;
static long g_live[2];
static void* __cdecl TNew(size_t n) { auto* h = (int*)malloc(n + 8); memset(h, 0xCD, n + 8); h[0] = g_side; h[1] = (int)n; g_live[g_side]++; return h + 2; }
static void __cdecl TDelete(void* p) { if (!p) return; int* h = (int*)p - 2; g_live[h[0]]--; free(h); }
static void* __cdecl TRealloc(void* p, size_t n) {
    void* q = TNew(n);
    if (p) { const size_t old = ((int*)p)[-1]; memcpy(q, p, old < n ? old : n); TDelete(p); }
    return q;
}
static void Patch(uintptr_t ea, void* fn) {
    uint8_t* p = reinterpret_cast<uint8_t*>(samp::VA(ea)); DWORD old;
    VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old);
    p[0] = 0xE9; *reinterpret_cast<int32_t*>(p + 1) = (int32_t)((uintptr_t)fn - (uintptr_t)p - 5);
}
static void PatchImport(uintptr_t iat, void* fn) {
    auto* p = reinterpret_cast<void**>(samp::VA(iat)); DWORD old;
    VirtualProtect(p, 4, PAGE_READWRITE, &old); *p = fn;
}
struct Side { Side() { g_side = 0; } ~Side() { g_side = 1; } };
template <class R, class... A> R O(uintptr_t ea, A... a) { Side s; return samp::Thiscall<R>(ea, a...); }
template <class R, class... A> R OC(uintptr_t ea, A... a) { Side s; return samp::Cdecl<R>(ea, a...); }

static int g_fails = 0;
#define CHECK(c, ...) do { if (!(c)) { if (g_fails++ < 15) { printf("FAIL %d %s | ", __LINE__, #c); printf(__VA_ARGS__); puts(""); } } } while (0)
static std::mt19937 rng(5);

// ---- stub log ----
static std::string g_log;
template <class T> static void L(T v) { g_log.append((const char*)&v, sizeof v); }
static void LB(const void* p, size_t n) { L(n); g_log.append((const char*)p, n); }
struct Script { int socketRet, ioctlRet, bindRet, recvRet, sendZeros, sendRet, nameRet, hostRet, addrs; unsigned port; bool noHost; } g_s;
static int g_sendCount;
static uint32_t g_addr[12]; static uint32_t* g_addrList[13];
static struct { char* n; char** a; short t, l; uint32_t** list; } g_host;
static int __stdcall FSocket(int a, int b, int c) { L('s'); L(a); L(b); L(c); return g_s.socketRet; }
static int __stdcall FSetSockOpt(int s, int level, int opt, const int* v, int len) { L('o'); L(s); L(level); L(opt); L(*v); L(len); return 0; }
static int __stdcall FIoctl(int s, long cmd, unsigned long* v) { L('i'); L(s); L(cmd); L(*v); return g_s.ioctlRet; }
static int __stdcall FBind(int s, const void* a, int len) { L('b'); L(s); LB(a, 8); L(len); return g_s.bindRet; }
static uint32_t __stdcall FInetAddr(const char* p) { L('a'); LB(p, strlen(p)); return 0x0100007F + (uint32_t)strlen(p) * 0x01000000; }
static const char* __stdcall FInetNtoa(uint32_t a) { static char b[16]; L('n'); L(a); sprintf(b, "%u.%u.%u.%u", a & 255, a >> 8 & 255, a >> 16 & 255, a >> 24); return b; }
static void* __stdcall FGetHostByName(const char* p) { L('h'); LB(p, strlen(p)); return g_s.noHost ? nullptr : &g_host; }
static uint32_t __stdcall FSwap(uint16_t v) { L('p'); L(v); return 0xABCD0000u | (uint16_t)(v << 8 | v >> 8); }
static int __stdcall FGetSockName(int s, void* a, int* len) { L('g'); L(s); L(*len); ((uint16_t*)a)[1] = (uint16_t)g_s.port; return g_s.nameRet; }
static int __stdcall FGetHostName(char* n, int len) { L('G'); L(len); strcpy(n, "test-host"); return g_s.hostRet; }
static int __stdcall FSendTo(int s, const char* d, int len, int flags, const void* a, int alen) {
    L('S'); L(s); LB(d, len); L(flags); LB(a, 8); L(alen); return g_sendCount++ < g_s.sendZeros ? 0 : g_s.sendRet;
}
static int __stdcall FRecvFrom(int s, char* d, int len, int flags, uint8_t* a, int* alen) {
    L('R'); L(s); L(len); L(flags); L(*alen); L(*(uint16_t*)a);
    for (int i = 0; i < g_s.recvRet; i++) d[i] = (char)(i * 7 + g_s.port);
    ((uint16_t*)a)[1] = (uint16_t)g_s.port; ((uint32_t*)a)[1] = 0x12345678; return g_s.recvRet;
}
static int __stdcall FLastError() { L('E'); return 10035; }
static void __stdcall FProcess(unsigned addr, unsigned port, const char* d, int len, void* peer) { L('P'); L(addr); L((uint16_t)port); LB(d, len); L(peer); }
template <int N> static void __stdcall FCrit(void* p) { L('C'); L(N); L(p); }

static void TestRPCMap() {
    static raknet::RPCMap a, b;
    memset(&a, 0xAA, sizeof a); b = a;
    CHECK(O<void*>(0x10050EF0, &a) == &a && b.Construct() == &b && !memcmp(&a, &b, sizeof a), "ctor");
    for (int i = 0; i < 20000; i++) {
        const uint8_t id = (uint8_t)rng(); void* fn = (void*)rng(); const bool ptm = rng() & 1;
        if (rng() % 500 == 0) { O<void>(rng() & 1 ? 0x10050F10 : 0x10050FA0, &a); if (rng() & 1) b.Clear(); else b.Destruct(); }
        else if (!a.rpcSet[id]) { O<void>(0x10050F70, &a, (int)id, fn, (int)ptm); b.AddIdentifierWithFunction(id, fn, ptm); }
        auto *x = O<raknet::RPCNode*>(0x10050F40, &a, (int)id), *y = b.GetNodeFromIndex(id);
        CHECK(!x == !y && (!x || !memcmp(x, y, 6)) && O<uint8_t>(0x10050F60, &a, (int)id) == b.GetIndexFromFunctionName(id), "node");
    }
    O<void>(0x10050FA0, &a); b.Destruct();
    CHECK(!memcmp(&a, &b, sizeof a) && g_live[0] == g_live[1] && g_live[1] == 0, "rpc live %ld/%ld", g_live[0], g_live[1]);
}

static void TestSHA1() {
    static raknet::CSHA1 a, b;
    static uint8_t data[4000]; for (auto& d : data) d = (uint8_t)rng();
    memset(&a, 0x55, sizeof a); b = a;
    CHECK(O<void*>(0x10053060, &a) == &a && b.Construct() == &b && !memcmp(&a, &b, sizeof a), "ctor");
    b.Update((const uint8_t*)"abc", 3); b.Final();
    CHECK(!memcmp(b.GetHash(), "\xA9\x99\x3E\x36\x47\x06\x81\x6A\xBA\x3E\x25\x71\x78\x50\xC2\x6C\x9C\xD0\xD8\x9D", 20), "abc");
    b = a;
    for (int i = 0; i < 6000; i++) {
        O<void>(0x10050FB0, &a); b.Reset();
        if (i % 7 == 0) { a.count[0] = b.count[0] = 0xFFFFFFFF & ~(uint32_t)(rng() % 2000 * 8 + 7); a.count[1] = b.count[1] = rng(); }   // line break
        for (int k = rng() % 5; k >= 0; k--) {
            const unsigned n = rng() % 3 ? rng() % 200 : rng() % 1500, off = rng() % 2000;
            O<void>(0x10052C00, &a, data + off, n); b.Update(data + off, n);
            CHECK(!memcmp(&a, &b, sizeof a), "Update n=%u", n);
        }
        O<void>(0x10052DB0, &a); b.Final();
        CHECK(!memcmp(&a, &b, sizeof a) && O<uint8_t*>(0x10053050, &a) == a.digest && b.GetHash() == b.digest, "Final");
        uint32_t s[2][5]; for (int k = 0; k < 5; k++) s[0][k] = s[1][k] = rng();
        O<void>(0x10050FE0, &a, s[0], data + i % 3000); b.Transform(s[1], data + i % 3000);
        CHECK(!memcmp(s[0], s[1], 20) && !memcmp(&a, &b, sizeof a), "Transform");
    }
    O<void>(0x10053070, &a); b.Destruct(); CHECK(!memcmp(&a, &b, sizeof a), "dtor");
    auto* h0 = O<void*>(0x10053080, (Side(), g_side = 0, TNew(sizeof a)), 1); g_side = 1;
    auto* h1 = ((raknet::CSHA1*)TNew(sizeof a))->ScalarDeletingDestructor(1);
    CHECK(h0 && h1 && g_live[0] == 0 && g_live[1] == 0, "deleting dtor %ld/%ld", g_live[0], g_live[1]);
    CHECK(O<void*>(0x10053080, &a, 0) == &a && b.ScalarDeletingDestructor(0) == &b && !memcmp(&a, &b, sizeof a), "deleting dtor 0");
}

template <class F, class G> static void Same(const char* what, F f, G g) {
    g_log.clear(); g_sendCount = 0; const auto r0 = f(); const std::string l0 = g_log;
    g_log.clear(); g_sendCount = 0; const auto r1 = g();
    CHECK(r0 == r1 && l0 == g_log, "%s log %zu/%zu", what, l0.size(), g_log.size());
}
static void TestSocketLayer() {
    void* self = (void*)samp::VA(0x10121911);
    auto* mine = (raknet::SocketLayer*)self;
    static char data[1500]; for (auto& d : data) d = (char)rng();
    raknet::SimpleMutex m;
    Same("mutex", [&] { const bool r = O<void*>(0x100530A0, &m) == &m; O<void>(0x100530C0, &m); O<void>(0x100530D0, &m); O<void>(0x100530B0, &m); return r; },
         [&] { const bool r = m.Construct() == &m; m.Lock(); m.Unlock(); m.Destruct(); return r; });
    CHECK(g_log.size() > 20, "mutex log");
    for (int i = 0; i < 20000; i++) {
        g_s = {rng() % 5 ? (int)(rng() % 5000) : -1, rng() % 5 ? 0 : -1, rng() % 5 ? 0 : -1, rng() % 4 ? (int)(rng() % 1493) : (rng() & 1 ? -1 : 0),
               (int)(rng() % 3), rng() % 4 ? (int)(rng() % 1000 + 1) : -1, rng() % 4 ? 0 : -1, rng() % 4 ? 0 : -1, 0, rng() & 0xFFFF, rng() % 5 == 0};
        const int count = rng() % 13;
        for (int k = 0; k < 13; k++) { if (k < 12) g_addr[k] = rng(); g_addrList[k] = k < count ? &g_addr[k] : nullptr; }
        g_host.list = g_addrList;
        const unsigned s = rng() % 8 ? rng() % 9999 : ~0u; const uint16_t port = (uint16_t)rng();
        const char* force[] = {nullptr, "", "127.0.0.1", "10.0.0.25"}; const char* f = force[rng() % 4]; const bool block = rng() & 1;
        Same("CreateBoundSocket", [&] { return O<unsigned>(0x10053170, self, (int)port, (int)block, f); }, [&] { return mine->CreateBoundSocket(port, block, f); });
        auto str = [](const char* p) { return p ? std::string(p) : "<null>"; };
        Same("DomainNameToIP", [&] { return str(O<const char*>(0x10053280, self, "example")); }, [&] { return str(mine->DomainNameToIP("example")); });
        int e0 = -9, e1 = -9;
        Same("RecvFrom", [&] { return O<int>(0x100532C0, self, s, (void*)&g_s, &e0); }, [&] { return mine->RecvFrom(s, &g_s, &e1); });
        CHECK(e0 == e1, "errorCode %d/%d", e0, e1);
        const int len = rng() % 1400;
        Same("SendTo(address)", [&] { return O<int>(0x10053370, self, s, data, len, 0x11223344u, (int)port); }, [&] { return mine->SendToAddress(s, data, len, 0x11223344u, port); });
        Same("SendTo(ip)", [&] { return O<int>(0x10053400, self, s, data, len, "1.2.3.4", (int)port); }, [&] { return mine->SendTo(s, data, len, "1.2.3.4", port); });
        Same("GetLocalPort", [&] { return O<uint16_t>(0x100534B0, self, s); }, [&] { return mine->GetLocalPort(s); });
        char ip[2][13][16]; memset(ip, 0x33, sizeof ip);
        Same("GetMyIP", [&] { O<void>(0x10053430, self, ip[0]); return 0; }, [&] { mine->GetMyIP(ip[1]); return 0; });
        CHECK(!memcmp(ip[0], ip[1], sizeof ip[0]), "ipList");
    }
}

static std::string DumpMap(const raknet::HuffmanTreeMap& m) {
    std::string s((const char*)&m.mapNodeList.orderedList.list_size, 8);
    s.append((const char*)&m.lastSearchIndex, 9);
    s.append((const char*)m.mapNodeList.orderedList.listArray, m.mapNodeList.orderedList.list_size * 8);
    return s;
}
static void TestMap() {
    static raknet::HuffmanTreeMap a, b;
    for (int run = 0; run < 60; run++) {
        const long l0 = g_live[0], l1 = g_live[1];
        memset(&a, 0x77, sizeof a); memset(&b, 0x77, sizeof b);
        CHECK(O<void*>(0x10053C20, &a) == &a && b.Construct() == &b && !memcmp(&a, &b, sizeof a), "map ctor");
        const int range = run % 3 ? 1200 : 30;
        for (int i = 0; i < 3000; i++) {
            const int key = (int)(rng() % range) - range / 3; auto* tree = (raknet::HuffmanEncodingTree*)rng();
            switch (rng() % 6) {
            case 0: case 1: case 2: O<void>(0x10053C80, &a, &key, &tree); b.Set(key, tree); break;
            case 3: CHECK(O<bool>(0x10053940, &a, &key) == b.Has(key), "Has"); break;
            case 4: {
                const auto off = (char*)O<void*>(0x100538F0, &a, &key) - (char*)a.mapNodeList.orderedList.listArray;
                CHECK(off == (char*)&b.Get(key) - (char*)b.mapNodeList.orderedList.listArray, "Get");
                bool f; const unsigned idx = b.mapNodeList.GetIndexFromKey(key, &f);
                if (!f) { a.lastSearchIndexValid = b.lastSearchIndexValid = false; }   // past this the original would write outside the array
                (void)idx; break; }
            case 5:
                if (rng() % 400 == 0) { O<void>(0x100539A0, &a); b.Clear(); }
                CHECK(O<unsigned>(0x10053990, &a) == b.Size(), "Size");
                if (b.Size()) { const unsigned k = rng() % b.Size(); CHECK(*O<void**>(0x10053980, &a, k) == (void*)b.At(k), "At"); }
                { const raknet::MapNode n{key, tree}; bool fa, fb;
                  CHECK(O<unsigned>(0x10053670, &a, &key, &fa) == b.mapNodeList.GetIndexFromKey(key, &fb) && fa == fb, "GetIndexFromKey");
                  if (rng() % 3 == 0) { CHECK(O<unsigned>(0x10053A00, &a, &key, &n) == b.mapNodeList.Insert(key, n), "Insert"); a.lastSearchIndexValid = b.lastSearchIndexValid = false; } }
            }
            if (i % 16 == 0) CHECK(DumpMap(a) == DumpMap(b), "map state run=%d i=%d", run, i);
        }
        O<void>(0x10053C30, &a); b.Destruct();
        CHECK(!memcmp((char*)&a + 4, (char*)&b + 4, sizeof a - 4) && g_live[0] == l0 && g_live[1] == l1, "map dtor");
    }
}

static void TestStringCompressor() {
    auto*& inst = samp::Var<raknet::StringCompressor*>(0x10121914); int& refs = samp::Var<int>(0x10121918);
    auto*& tab = samp::Var<raknet::StringTable*>(0x1012191C); int& tabRefs = samp::Var<int>(0x10121920);
    CHECK(refs == 0 && !inst && tabRefs == 0 && !tab, "initial globals");
    const long b0 = g_live[0], b1 = g_live[1];
    OC<void>(0x10053F50); auto* a = inst; CHECK(refs == 1 && OC<void*>(0x100534F0) == a, "AddReference"); OC<void>(0x10053F50); CHECK(refs == 2 && inst == a, "x2");
    inst = nullptr; refs = 0;
    raknet::StringCompressor::AddReference(); auto* b = inst; CHECK(refs == 1 && raknet::StringCompressor::Instance() == b, "AddReference");
    raknet::StringCompressor::AddReference(); CHECK(refs == 2 && inst == b, "x2");
    CHECK(DumpMap(a->huffmanEncodingTrees).substr(0, 17) == DumpMap(b->huffmanEncodingTrees).substr(0, 17) && g_live[1] - b1 == g_live[0] - b0, "live %ld/%ld", g_live[0], g_live[1]);
    int ok = 0, bad = 0;
    for (int i = 0; i < 30000; i++) {
        raknet::BitStream bs;
        if (rng() % 3) {
            char text[600]; const int n = rng() % 500; for (int k = 0; k < n; k++) text[k] = (char)(rng() % 8 ? 'a' + rng() % 26 : 1 + rng() % 255); text[n] = 0;
            samp::Thiscall<void>(0x10053A60, a, text, 600, &bs, 0);
        } else {
            uint8_t junk[64]; for (auto& j : junk) j = (uint8_t)rng();
            if (rng() & 1) { junk[0] = 0xF0; }
            bs.WriteBits(junk, rng() % 500, true);
        }
        // no copy: the original's BitStream loses a copy of exactly 256 bytes (it mallocs, but allocated == the size of the stack buffer)
        raknet::BitStream c(reinterpret_cast<const char*>(bs.GetData()), (bs.GetNumberOfBitsUsed() + 7) / 8, false), d(reinterpret_cast<const char*>(bs.GetData()), (bs.GetNumberOfBitsUsed() + 7) / 8, false);
        const int max = rng() % 3 ? 600 : rng() % 100 + 1, lang = rng() % 20 ? 0 : 3;
        char x[2][700]; memset(x, 0x44, sizeof x);
        const bool ra = O<bool>(0x10053B90, a, x[0], max, &c, lang), rb = b->DecodeString(x[1], max, &d, lang);
        CHECK(ra == rb && !memcmp(x[0], x[1], 700) && c.GetReadOffset() == d.GetReadOffset(), "DecodeString %d/%d", ra, rb);
        (rb ? ok : bad)++;
    }
    CHECK(ok > 1000 && bad > 1000, "coverage");
    CHECK(DumpMap(a->huffmanEncodingTrees).substr(0, 17) == DumpMap(b->huffmanEncodingTrees).substr(0, 17), "map after decode");
    inst = a; refs = 2; OC<void>(0x10053FE0); CHECK(refs == 1 && inst == a, "Remove 1"); OC<void>(0x10053FE0); CHECK(refs == 0 && !inst, "Remove 2"); OC<void>(0x10053FE0); CHECK(refs == 0, "Remove 3");
    inst = b; refs = 2; for (int r = 1; r >= 0; r--) { raknet::StringCompressor::RemoveReference(); CHECK(refs == r && !inst == !r, "Remove"); }
    raknet::StringCompressor::RemoveReference(); CHECK(refs == 0, "Remove below 0");
    CHECK(g_live[0] == b0 && g_live[1] == b1, "live %ld/%ld", g_live[0] - b0, g_live[1] - b1);

    for (int size : {0, 1, 40, 600}) {
        raknet::StringTable* t[2];
        for (int side = 0; side < 2; side++) {
            tabRefs = 0; tab = nullptr;
            side ? raknet::StringTable::AddReference() : OC<void>(0x10054620);
            t[side] = tab; auto& l = tab->orderedStringList.orderedList;
            CHECK(tabRefs == 1 && l.list_size == 0 && l.allocation_size == 0 && !l.listArray, "table ctor");
            g_side = side;
            if (size) { l.listArray = (raknet::StrAndBool*)TNew(size * 5); l.list_size = l.allocation_size = size; }
            for (int k = 0; k < size; k++) l.listArray[k] = {k % 3 ? (char*)TNew(4) : nullptr, k % 3 != 0};
            g_side = 1;
            if (size) {
                auto& o = tab->orderedStringList;
                CHECK(side ? &o.At(size - 1) == l.listArray + size - 1 && (int)o.Size() == size
                           : O<void*>(0x10054370, &o, size - 1) == l.listArray + size - 1 && O<int>(0x10054380, &o) == size, "table list");
            }
            side ? raknet::StringTable::RemoveReference() : OC<void>(0x10054680);
            CHECK(tabRefs == 0 && !tab, "table remove");
        }
        CHECK(g_live[0] == b0 && g_live[1] == b1, "table live size=%d %ld/%ld", size, g_live[0] - b0, g_live[1] - b1);
    }
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    HMODULE h = LoadLibraryExA("D:/samp.dll/bin/samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { printf("load fail %lu\n", GetLastError()); return 1; }
    samp::g_base = reinterpret_cast<uintptr_t>(h);
    Patch(0x100C6B0A, (void*)&TNew); Patch(0x100C73F4, (void*)&TNew); Patch(0x100C6CC3, (void*)&TDelete); Patch(0x100C7275, (void*)&TDelete);
    Patch(0x100C79E6, (void*)&TRealloc); Patch(0x1003ED00, (void*)&FProcess);
    const std::pair<uintptr_t, void*> imports[] = {
        {0x100E5264, (void*)&FCrit<0>}, {0x100E5268, (void*)&FCrit<1>}, {0x100E526C, (void*)&FCrit<2>}, {0x100E5270, (void*)&FCrit<3>},
        {0x100E541C, (void*)&FGetSockName}, {0x100E5420, (void*)&FGetHostName}, {0x100E5424, (void*)&FSendTo}, {0x100E5428, (void*)&FLastError},
        {0x100E542C, (void*)&FRecvFrom}, {0x100E5430, (void*)&FSwap}, {0x100E5434, (void*)&FSetSockOpt}, {0x100E5438, (void*)&FIoctl},
        {0x100E543C, (void*)&FBind}, {0x100E5440, (void*)&FInetAddr}, {0x100E5444, (void*)&FInetNtoa}, {0x100E5448, (void*)&FGetHostByName},
        {0x100E544C, (void*)&FSwap}, {0x100E5450, (void*)&FSocket}};
    for (auto& [iat, fn] : imports) PatchImport(iat, fn);
    TestRPCMap(); printf("RPCMap %d\n", g_fails);
    TestSHA1(); printf("CSHA1 %d\n", g_fails);
    TestSocketLayer(); printf("SocketLayer %d\n", g_fails);
    TestMap(); printf("Map %d\n", g_fails);
    TestStringCompressor();
    printf("fails: %d, live %ld/%ld\n", g_fails, g_live[0], g_live[1]);
    return g_fails != 0;
}
