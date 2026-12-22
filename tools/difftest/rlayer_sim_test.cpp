// Differential test of the whole ReliabilityLayer: two pairs of "node A - node B", one running samp.dll's code and one ours, get the same
// commands (Send, Update, lost/duplicated/reordered/damaged datagrams, the network simulator, encryption). Compared: datagrams,
// plugin calls, received data and the object's state (all fields except pointers). 32-bit, samp-re files are separate translation units (R = samp-re\src\raknet):
//   cl /nologo /std:c++latest /EHsc /O2 /utf-8 /I samp-re\src tools\difftest\rlayer_sim_test.cpp R\BitStream.cpp R\Rand.cpp
//      R\ReliabilityLayerBasics.cpp R\ReliabilityLayerLists.cpp R\ReliabilityLayerBPlusTree.cpp R\ReliabilityLayer.cpp
// Arguments: <seed> <number of runs>; independent parts can run in parallel.
#include <windows.h>
#include <cstddef>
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
#include "raknet/ReliabilityLayer.h"

using raknet::InternalPacket;
using raknet::PlayerID;
using raknet::PluginList;
using raknet::ReliabilityLayer;

size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }

// Memory is tracked separately for each version: O() sets g_side = 0 while the original is called.
static int g_side = 1;
static long g_live[2];
static void* __cdecl TNew(size_t n) {
    auto* h = static_cast<int*>(calloc(1, n + 8));
    h[0] = g_side; h[1] = static_cast<int>(n);
    g_live[g_side]++;
    return h + 2;
}
static void __cdecl TDelete(void* p) {
    if (!p) return;
    int* h = static_cast<int*>(p) - 2;
    g_live[h[0]]--;
    free(h);
}
static void* __cdecl TRealloc(void* p, size_t n) {
    void* q = TNew(n);
    if (p) { const size_t old = static_cast<int*>(p)[-1]; memcpy(q, p, old < n ? old : n); TDelete(p); }
    return q;
}
static int64_t g_now = 1000000;
static uint32_t __cdecl TGetTime() { return (uint32_t)(g_now / 1000); }
static int64_t __cdecl TGetTimeNS() { return g_now; }
using Bytes = std::vector<uint8_t>;
static std::vector<Bytes>* g_wire;
static int __fastcall TSendTo(void*, void*, unsigned, const char* data, int length, unsigned, unsigned) {
    g_wire->emplace_back((const uint8_t*)data, (const uint8_t*)data + length);
    return 0;
}
static void Patch(uintptr_t ea, void* fn) {
    uint8_t* p = reinterpret_cast<uint8_t*>(samp::VA(ea));
    DWORD old;
    VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old);
    p[0] = 0xE9;
    *reinterpret_cast<int32_t*>(p + 1) = (int32_t)((uintptr_t)fn - (uintptr_t)p - 5);
}
struct OriginalSide { OriginalSide() { g_side = 0; } ~OriginalSide() { g_side = 1; } };
template <class R, class... A> R O(uintptr_t ea, A... a) { OriginalSide side; return samp::Thiscall<R>(ea, a...); }

static int g_fails = 0;
#define CHECK(c, ...) do { if (!(c)) { if (g_fails++ < 20) { printf("FAIL %d %s | ", __LINE__, #c); printf(__VA_ARGS__); puts(""); } } } while (0)

// Plugin: records the arguments of OnInternalPacket.
static std::vector<uint32_t>* g_calls;
static void __fastcall TOnInternalPacket(void*, void*, InternalPacket* p, unsigned frame, PlayerID id, unsigned time, bool isSend) {
    for (uint32_t v : {(uint32_t)p->messageNumber, (uint32_t)p->reliability, p->dataBitLength, p->splitPacketIndex * (p->splitPacketCount != 0),
                       frame, id.binaryAddress, (uint32_t)id.port, time, (uint32_t)isSend}) g_calls->push_back(v);
}
static uintptr_t g_vtable[16];
static struct { uintptr_t* vt; } g_plugin{g_vtable};

struct Rand { uint8_t state[0x9C8]; int left; };
static Rand g_saved;
static void SaveRand() { memcpy(g_saved.state, (void*)samp::VA(0x10118DB0), sizeof g_saved.state); g_saved.left = *(int*)samp::VA(0x100FE7EC); }
static void LoadRand() { memcpy((void*)samp::VA(0x10118DB0), g_saved.state, sizeof g_saved.state); *(int*)samp::VA(0x100FE7EC) = g_saved.left; }

struct Peer {
    alignas(8) uint8_t mem[2][0x702];   // [0] is the original, [1] is ours
    ReliabilityLayer* rl(int i) { return reinterpret_cast<ReliabilityLayer*>(mem[i]); }
};
static int g_op;
static std::string Dump(ReliabilityLayer* r) {   // simple fields and the contents of the queues
    std::string s;
    auto raw = [&](const void* p, size_t n) { s.append((const char*)p, n); };
    auto val = [&](auto v) { raw(&v, sizeof v); };
    auto pkt = [&](InternalPacket* p) {
        InternalPacket c = *p;
        // ID_DOWNLOAD_PROGRESS notifications don't set reliability: it holds whatever was left in the pool, and after a header
        // that couldn't be read, the original puts an uninitialized stack byte there (0x10044F73).
        if (c.data && c.data[0] == 0x5C) c.reliability = 0;
        raw(&c, 0x2F); val(c.histogramMarker); val(c.data != nullptr);
    };
    auto queue = [&](raknet::InternalPacketQueueT& q) {
        val(q.head); val(q.tail); val(q.allocation_size);
        for (unsigned i = 0; i < q.Size(); i++) pkt(q[i]);
    };
    queue(r->outputQueue); queue(r->resendQueue);
    for (auto& q : r->sendPacketSet) queue(q);
    auto& a = r->acknowlegements.ranges.orderedList; val(a.list_size); raw(a.listArray, a.list_size * 4);
    val(r->orderingList.list_size);
    for (unsigned i = 0; i < r->orderingList.list_size; i++) {
        auto* l = r->orderingList.listArray[i]; val(l != nullptr);
        if (l) { val(l->list_size); auto* n = l->root; for (unsigned k = 0; k < l->list_size; k++, n = n->next) { val(n == l->position); pkt(n->item); } }
    }
    auto& c = r->splitPacketChannelList.orderedList; val(c.list_size);
    for (unsigned i = 0; i < c.list_size; i++) {
        val(c.listArray[i]->lastUpdateTime); auto& l = c.listArray[i]->splitPacketList.orderedList;
        val(l.list_size); for (unsigned k = 0; k < l.list_size; k++) pkt(l.listArray[k]);
    }
    val(r->resendList.pagePool.availablePages.list_size);
    for (auto* p = r->resendList.leftmostLeaf; p; p = p->next) { val(p->size); raw(p->keys, p->size * 2); for (int i = 0; i < p->size; i++) pkt(p->data[i]); }
    auto& h = r->hasReceivedPacketQueue; val(h.head); val(h.tail); val(h.allocation_size); for (unsigned i = 0; i < h.Size(); i++) val(h[i]);
    val(r->delayList.list_size);
    for (unsigned i = 0; i < r->delayList.list_size; i++) { val(r->delayList.listArray[i]->sendTime); raw(r->delayList.listArray[i]->data, r->delayList.listArray[i]->length); }
    raw((uint8_t*)r + 0x28, 0x3C - 0x28);
    raw((uint8_t*)r + 0xB0, 0xBA - 0xB0);
    raw((uint8_t*)r + 0x1CB, 0x407 - 0x1CB);
    raw((uint8_t*)r + 0x417, 0x463 - 0x417);
    raw((uint8_t*)r + 0x6C5, 0x6D6 - 0x6C5);
    raw((uint8_t*)r + 0x6E2, 0x6F2 - 0x6E2);
    return s;
}
static void Same(Peer& p, const char* what) {
    const std::string a = Dump(p.rl(0)), b = Dump(p.rl(1));
    if (a != b) {
        size_t i = 0; while (i < a.size() && i < b.size() && a[i] == b[i]) i++;
        CHECK(false, "state after %s op=%d size %zu/%zu diff at %zu (fixed part starts %zu)", what, g_op, a.size(), b.size(), i, a.size() - 0x2B7);
        for (unsigned o = 0; o < 0x702; o++) if (o >= 0x1CB && o < 0x407 && p.mem[0][o] != p.mem[1][o]) { printf("  raw +0x%X\n", o); break; }
        for (unsigned o = 0x417; o < 0x463; o++) if (p.mem[0][o] != p.mem[1][o]) { printf("  raw +0x%X\n", o); break; }
    }
}
struct Totals { long long datagrams, received, splits, dead, bytes, bad, over; } g_tot{};

static void Run(std::mt19937& rng, int it) {
    static Peer peers[2];
    std::vector<Bytes> wire[2][2];                      // [receiver][version]
    PluginList plugins{(raknet::PluginInterface**)TNew(4), 1, 1};
    plugins.listArray[0] = (raknet::PluginInterface*)&g_plugin;
    g_now = 1000000 + (int64_t)(rng() % 1000) * 1000000;
    raknet::seedMT(rng());
    const bool crypt = it % 3 == 2; const int loss = (it % 5) * 8, dup = it % 4 * 5; const bool sim = it % 7 == 3;
    const int mtu = it % 2 ? 576 : 1400;
    for (int k = 0; k < 2; k++) {
        memset(&peers[k], 0, sizeof(Peer));
        SaveRand(); O<void*>(0x100486D0, peers[k].rl(0)); LoadRand(); peers[k].rl(1)->Construct();
        for (int i = 0; i < 2; i++) {
            auto* r = peers[k].rl(i);
            r->SetSplitMessageProgressInterval(it % 4 == 1 ? 3 : 0);
            r->SetUnreliableTimeout(it % 6 == 1 ? 50 : 0);
            r->SetTimeoutTime(it % 11 == 5 ? 700 : 10000);
            r->SetPing(20 + it % 300);
            if (sim) r->ApplyNetworkSimulator(it % 14 == 3 ? 3000000.0 : 0.0, 30, 50);
            if (crypt) r->SetEncryptionKey((const uint8_t*)"0123456789abcdef");
        }
        Same(peers[k], "ctor");
    }
    const PlayerID id[2] = {{0x0100007F, 7777}, {0x0200007F, 1234}};
    if (it % 9 == 4) for (auto& p : peers) for (int i = 0; i < 2; i++) p.rl(i)->messageNumber = 0;
    for (g_op = 0; g_op < 700 && !g_fails; g_op++) {
        g_now += rng() % 30000;
        if (rng() % 200 == 0) g_now += 3000000;
        const int k = rng() % 2; Peer& p = peers[k];
        const bool burst = it % 5 == 1 && g_op % 100 < 30;
        for (int n = burst ? 25 : rng() % 4; n > 0; n--) {
            const int bits = rng() % 40 == 0 ? rng() % 200000 : rng() % 12 == 0 ? rng() % 20000 : rng() % 900;
            Bytes data((bits + 7) / 8 + 1); for (auto& b : data) b = (uint8_t)rng();
            const int prio = rng() % 50 == 0 ? -1 : rng() % 4, rel = rng() % 50 == 0 ? 99 : 6 + rng() % 5, ch = rng() % 20 ? rng() % 4 : rng() % 40;
            const bool ro = O<bool>(0x100463C0, p.rl(0), data.data(), bits, prio, rel, ch, 1, mtu, g_now);
            const bool rm = p.rl(1)->Send(data.data(), bits, prio, rel, (uint8_t)ch, true, mtu, g_now);
            CHECK(ro == rm, "Send");
        }
        if (it % 4 == 2 && g_op % 5 == 0) {   // a random histogram state, for the rare branches of the rate control
            const unsigned acks = rng() % 300, lost = rng() % 3 ? rng() % 8 : rng() % 80, noLoss = 7 + rng() % 4, exceeded = rng() % 4;
            const double plateau = 144400.0 + rng() % 600000, ceiling = rng() % 5 ? plateau + rng() % 160000 : 0.0;
            for (int i = 0; i < 2; i++) {
                auto* r = p.rl(i);
                r->histogramAckCount = acks; r->histogramResendCount = lost; r->noPacketLossIncreases = noLoss;
                r->histogramPlateau = plateau; r->histogramCeiling = ceiling; r->currentBandwidth = plateau + 10000.0;
                r->bandwidthExceeded = exceeded != 0; r->availableBandwidth = exceeded ? -1e9 : 1e9; r->histogramEndTime = g_now - 1;
            }
        }
        std::vector<Bytes> out[2]; std::vector<uint32_t> calls[2];
        SaveRand();
        g_wire = &out[0]; g_calls = &calls[0]; O<void>(0x100493A0, p.rl(0), 5u, id[k], mtu, g_now, &plugins);
        LoadRand();
        g_wire = &out[1]; g_calls = &calls[1]; p.rl(1)->Update(5, id[k], mtu, g_now, &plugins);
        CHECK(out[0] == out[1], "datagrams op=%d it=%d n=%zu/%zu", g_op, it, out[0].size(), out[1].size());
        CHECK(calls[0] == calls[1], "plugin calls op=%d", g_op);
        Same(p, "Update");
        if (g_fails) break;
        g_tot.datagrams += out[0].size(); for (auto& d : out[0]) g_tot.bytes += d.size();
        for (auto& d : out[0]) {
            if ((int)(rng() % 100) < loss) continue;
            Bytes x = d;
            if (rng() % 60 == 0) { if (rng() & 1) x.resize(rng() % (x.size() + 1)); else x[rng() % x.size()] ^= 1 << rng() % 8; g_tot.bad++; }
            auto& q = wire[1 - k][0];
            q.insert(q.end() - (q.empty() || rng() % 6 ? 0 : rng() % q.size()), x);
            if ((int)(rng() % 100) < dup) q.push_back(x);
        }
        Peer& r = peers[1 - k]; auto& q = wire[1 - k][0];
        for (size_t n = rng() % (q.size() + 1); n > 0; n--) {
            Bytes a = q.front(), b = a; q.erase(q.begin());
            a.resize(a.size() + 32); b.resize(b.size() + 32);
            bool bo = true, bm = true; std::vector<uint32_t> cc[2];
            const int len = (int)a.size() - 32;
            SaveRand(); g_calls = &cc[0];
            const bool ro = O<bool>(0x10048B10, r.rl(0), (const char*)a.data(), len, id[1 - k], &plugins, mtu, &bo);
            LoadRand(); g_calls = &cc[1];
            const bool rm = r.rl(1)->HandleSocketReceiveFromConnectedPlayer((const char*)b.data(), len, id[1 - k], &plugins, mtu, &bm);
            CHECK(ro == rm && bo == bm && cc[0] == cc[1], "receive op=%d %d/%d", g_op, ro, rm);
            Same(r, "Receive datagram");
            if (g_fails) break;
        }
        while (!g_fails && rng() % 8) {
            uint8_t *da = nullptr, *db = nullptr;
            const int la = O<int>(0x10044D70, r.rl(0), &da), lb = r.rl(1)->Receive(&db);
            CHECK(la == lb && (la == 0 || memcmp(da, db, (la + 7) / 8) == 0), "Receive op=%d %d/%d", g_op, la, lb);
            TDelete(da); TDelete(db);
            if (!la) break;
            g_tot.received++; if (la > mtu * 8) g_tot.splits++;
        }
        if (g_op % 10 == 0) {
            const bool skip = rng() & 1;
            O<void*>(0x10047290, p.rl(0), (int)skip); p.rl(1)->GetStatistics(skip); Same(p, "GetStatistics");
            CHECK(O<bool>(0x10046570, p.rl(0)) == p.rl(1)->IsDataWaiting(), "IsDataWaiting");
        }
        g_tot.dead += p.rl(1)->deadConnection; g_tot.over += p.rl(1)->bandwidthExceeded;
        if (it % 13 == 6 && g_op == 400) { O<void>(0x10049BB0, p.rl(0), 1); p.rl(1)->Reset(true); Same(p, "Reset"); }
    }
    if (!g_fails) for (auto& p : peers) { O<void>(0x10049AB0, p.rl(0)); p.rl(1)->Destruct(); }
    TDelete(plugins.listArray);
}

int main(int argc, char** argv) {
    const int seed = argc > 1 ? atoi(argv[1]) : 1, runs = argc > 2 ? atoi(argv[2]) : 60;
    HMODULE h = LoadLibraryExA("D:/samp.dll/bin/samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { printf("load fail %lu\n", GetLastError()); return 1; }
    samp::g_base = reinterpret_cast<uintptr_t>(h);
    Patch(0x100C6B0A, (void*)&TNew);  Patch(0x100C73F4, (void*)&TNew);
    Patch(0x100C6CC3, (void*)&TDelete); Patch(0x100C7275, (void*)&TDelete); Patch(0x100C79E6, (void*)&TRealloc);
    Patch(0x1002E0B0, (void*)&TGetTime); Patch(0x1002E110, (void*)&TGetTimeNS); Patch(0x10053370, (void*)&TSendTo);
    g_vtable[0x24 / 4] = (uintptr_t)&TOnInternalPacket;
    std::mt19937 rng(seed);
    int it = 0;
    for (; it < runs && !g_fails; it++) Run(rng, it + seed * 1000);
    printf("seed %d runs %d fails %d live %ld/%ld | datagrams %lld bytes %lld received %lld (>MTU %lld) damaged %lld dead %lld exceeded %lld\n", seed, it, g_fails,
           g_live[0], g_live[1], g_tot.datagrams, g_tot.bytes, g_tot.received, g_tot.splits, g_tot.bad, g_tot.dead, g_tot.over);
    return g_fails != 0 || g_live[0] != g_live[1];   // the original loses some packets too (duplicate parts)
}
