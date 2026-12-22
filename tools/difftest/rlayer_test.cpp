// Differential test of ReliabilityLayer's containers (ReliabilityLayer2/3.cpp) against the original samp.dll (32-bit, vcvarsall x86):
//   cl /nologo /std:c++latest /EHsc /O2 /I D:\samp.dll\samp-re\src tools\difftest\rlayer_test.cpp
// The image is loaded without DllMain, so samp.dll's CRT isn't initialized; operator new/delete, malloc, free and realloc
// get a jmp to the test's CRT. The original's functions (through O<>) and ours (raknet::*) work on separate instances.
#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>
#include "D:/samp.dll/samp-re/src/raknet/BitStream.cpp"
#include "D:/samp.dll/samp-re/src/raknet/ReliabilityLayerLists.cpp"
#include "D:/samp.dll/samp-re/src/raknet/ReliabilityLayerBPlusTree.cpp"

size_t samp::hooks::Add(const char*, uintptr_t, void*, bool) { return 0; }

static long g_live = 0;   // blocks that weren't freed
static void* __cdecl TNew(size_t n) { g_live++; return calloc(1, n); }
static void __cdecl TDelete(void* p) { if (p) g_live--; free(p); }
static void* __cdecl TRealloc(void* p, size_t n) { if (!p) g_live++; return realloc(p, n); }
static void Patch(uintptr_t ea, void* fn) {
    uint8_t* p = reinterpret_cast<uint8_t*>(samp::VA(ea));
    DWORD old;
    VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old);
    p[0] = 0xE9;
    *reinterpret_cast<int32_t*>(p + 1) = (int32_t)((uintptr_t)fn - (uintptr_t)p - 5);
}
template <class R, class... A> R O(uintptr_t ea, A... a) { return samp::Thiscall<R>(ea, a...); }

static int g_fails = 0;
#define CHECK(c, ...) do { if (!(c)) { if (g_fails++ < 20) { printf("FAIL %s:%d %s | ", __func__, __LINE__, #c); printf(__VA_ARGS__); puts(""); } } } while (0)

// ---- tree ----
static bool SamePage(ResendPage* a, ResendPage* b, std::vector<ResendPage*>& la, std::vector<ResendPage*>& lb) {
    if (!a || !b) return a == b;
    if (a->isLeaf != b->isLeaf || a->size != b->size) return false;
    if (a->size < 0 || a->size > 32) return false;
    if (memcmp(a->keys, b->keys, a->size * 2)) return false;
    if (a->isLeaf) {
        la.push_back(a); lb.push_back(b);
        return memcmp(a->data, b->data, a->size * 4) == 0;
    }
    for (int i = 0; i <= a->size; i++) if (!SamePage(a->children[i], b->children[i], la, lb)) return false;
    return true;
}
static bool SameTree(raknet::ResendTree& a, raknet::ResendTree& b) {
    std::vector<ResendPage*> la, lb;
    if (!SamePage(a.root, b.root, la, lb)) return false;
    if (a.pagePool.availablePages.Size() != b.pagePool.availablePages.Size()) return false;
    auto chain = [](raknet::ResendTree& t, std::vector<ResendPage*>& l) {
        ResendPage* prev = nullptr; size_t i = 0;
        for (ResendPage* p = t.leftmostLeaf; p; prev = p, p = p->next, i++)
            if (i >= l.size() || l[i] != p || p->previous != prev) return false;
        return i == l.size();
    };
    return chain(a, la) == chain(b, lb);
}
static int g_depth = 0, g_maxSize = 0;
static void TestTree(std::mt19937& rng, int it) {
    raknet::ResendTree o, m;
    memset(&o, 0xCC, sizeof o); memset(&m, 0xCC, sizeof m);
    O<void*>(0x10046A00, &o); m.Construct();
    if (it & 1) { O<void>(0x10046A20, &o, 64); m.Preallocate(64); }
    const int range = it % 4 == 0 ? 65536 : it % 4 == 1 ? 3000 : it % 4 == 2 ? 200 : 40000;
    const int mode = it % 3;   // 0 random, 1 increasing (a window, as in ReliabilityLayer), 2 decreasing
    uint16_t next = (uint16_t)rng(), tail = next;
    for (int s = 0; s < 6000; s++) {
        const bool growing = (s / 1500) % 2 == 0;
        const bool ins = rng() % 100 < (growing ? 75u : 25u);
        uint16_t key;
        if (mode == 0) key = (uint16_t)(rng() % range);
        else if (ins) key = mode == 1 ? next++ : next--;
        else key = mode == 1 ? (uint16_t)(tail + rng() % ((uint16_t)(next - tail) + 1)) : (uint16_t)(next + rng() % ((uint16_t)(tail - next) + 1));
        if (ins) {
            InternalPacket* d = (InternalPacket*)(uintptr_t)(rng() | 1);
            const bool ro = O<bool>(0x100477B0, &o, (unsigned)key, &d), rm = m.Insert(key, d);
            CHECK(ro == rm, "insert it=%d s=%d key=%u", it, s, key);
        } else {
            InternalPacket *po = (InternalPacket*)1, *pm = (InternalPacket*)1;
            const bool ro = O<bool>(0x100476D0, &o, (unsigned)key, &po), rm = m.Delete(key, pm);
            CHECK(ro == rm && po == pm, "delete it=%d s=%d key=%u", it, s, key);
        }
        if (s % 7 == 0 || s > 5900) {
            CHECK(SameTree(o, m), "tree it=%d s=%d", it, s);
            if (g_fails) return;
        }
        if (s % 500 == 0) {
            const unsigned so = O<unsigned>(0x10045670, &o), sm = m.Size();
            CHECK(so == sm, "size %u %u", so, sm);
            CHECK(O<bool>(0x10043C20, &o) == m.IsEmpty(), "empty");
            if ((int)sm > g_maxSize) g_maxSize = sm;
            int depth = 0; for (ResendPage* p = m.root; p; p = p->isLeaf ? nullptr : p->children[0]) depth++;
            if (depth > g_depth) g_depth = depth;
        }
        if (s == 3000 && it % 5 == 0) { O<void>(0x100478A0, &o); m.Clear(); CHECK(SameTree(o, m), "clear"); }
    }
    O<void>(0x10048680, &o); m.Destruct();
}

// ---- RangeList ----
static bool SameRanges(raknet::RangeList& a, raknet::RangeList& b) {
    auto &x = a.ranges.orderedList, &y = b.ranges.orderedList;
    return x.list_size == y.list_size && x.allocation_size == y.allocation_size &&
           (x.list_size == 0 || memcmp(x.listArray, y.listArray, x.list_size * 4) == 0);
}
static bool SameBits(raknet::BitStream& a, raknet::BitStream& b) {
    const int bits = a.GetNumberOfBitsUsed();
    if (bits != b.GetNumberOfBitsUsed() || a.GetReadOffset() != b.GetReadOffset()) return false;
    for (int i = 0; i < bits; i++) if (((a.GetData()[i >> 3] ^ b.GetData()[i >> 3]) >> (7 - i % 8)) & 1) return false;
    return true;
}
static void TestRanges(std::mt19937& rng, int it) {
    raknet::RangeList o, m, od, md;
    O<void*>(0x10048600, &o); m.Construct(); O<void*>(0x10048600, &od); md.Construct();
    const int n = rng() % 3000, range = it % 3 == 0 ? 65536 : it % 3 == 1 ? 300 : 4000;
    const uint16_t start = it % 2 ? (uint16_t)rng() : 0;
    for (int i = 0; i < n; i++) {
        const uint16_t v = (uint16_t)(start + rng() % range);
        O<void>(0x100473D0, &o, (unsigned)v); m.Insert(v);
        CHECK(SameRanges(o, m), "insert it=%d i=%d v=%u", it, i, v);
        if (i % 400 == 399) {
            const int maxBits = rng() % 4000; const bool clear = rng() & 1;
            raknet::BitStream bo, bm;
            const unsigned ro = O<unsigned>(0x10046800, &o, &bo, maxBits, (int)clear), rm = m.Serialize(&bm, maxBits, clear);
            CHECK(ro == rm && SameBits(bo, bm) && SameRanges(o, m), "serialize it=%d max=%d", it, maxBits);
            if (rng() % 4 == 0) {   // truncated or damaged stream
                const int w = rng() % (bo.GetNumberOfBitsUsed() + 1);
                bo.SetWriteOffset(w); bm.SetWriteOffset(w);
            } else if (rng() % 4 == 0) {
                const int k = rng() % (bo.GetNumberOfBitsUsed() / 8 + 1);
                bo.GetData()[k] ^= 0x5A; bm.GetData()[k] ^= 0x5A;
            }
            const bool dOrig = O<bool>(0x100475E0, &od, &bo), dm = md.Deserialize(&bm);
            CHECK(dOrig == dm && SameRanges(od, md) && bo.GetReadOffset() == bm.GetReadOffset(), "deserialize it=%d", it);
        }
    }
    O<void>(0x10048630, &o); m.Destruct(); O<void>(0x10048630, &od); md.Destruct();
}

// ---- OrderedList of packet parts and channels ----
template <class L> static bool SameList(L& a, L& b) {
    return a.list_size == b.list_size && a.allocation_size == b.allocation_size &&
           (a.list_size == 0 || memcmp(a.listArray, b.listArray, a.list_size * 4) == 0);
}
static void TestSplit(std::mt19937& rng, int it) {
    static InternalPacket packets[1500];
    raknet::SplitPacketIndexList o, m;
    O<void*>(0x100455D0, &o); m.Construct();
    for (auto& p : packets) {
        p.splitPacketIndex = it % 2 ? rng() : rng() % 1200;
        InternalPacket* d = &p; const unsigned key = p.splitPacketIndex;
        CHECK(O<unsigned>(0x100455E0, &o, &key, &d) == m.Insert(key, d), "split insert");
        CHECK(SameList(o.orderedList, m.orderedList), "split list");
    }
    O<void>(0x10045850, &o); m.Clear(); CHECK(SameList(o.orderedList, m.orderedList), "split clear");
    O<void>(0x100467B0, &o); m.Destruct();

    static InternalPacket first[900]; static SplitPacketChannel ch[900];
    raknet::SplitPacketChannelList co, cm;
    O<void*>(0x100456A0, &co); cm.Construct();
    for (int i = 0; i < 900; i++) {
        first[i].splitPacketId = (uint16_t)(it % 2 ? rng() : rng() % 700);
        ch[i].Construct(); InternalPacket* f = &first[i]; ch[i].splitPacketList.Insert(0, f);
        SplitPacketChannel* c = &ch[i]; const uint16_t key = first[i].splitPacketId;
        CHECK(O<unsigned>(0x10045740, &co, &key, &c) == cm.Insert(key, c), "channel insert");
        if (i % 3 == 0) { const unsigned at = rng() % (cm.Size() + 2); O<void>(0x10046A80, &co, at); cm.RemoveAtIndex(at); }
        CHECK(SameList(co.orderedList, cm.orderedList), "channel list");
    }
    O<void>(0x10046A30, &co); cm.Destruct();
    for (auto& c : ch) c.Destruct();
}

// ---- CircularLinkedList / LinkedList ----
static void TestLinked(std::mt19937& rng) {
    raknet::OrderingStream o, m;
    o.Construct(); m.Construct();
    for (int s = 0; s < 4000; s++) {
        const unsigned op = rng() % 100;
        if (op < 45) {
            InternalPacket* d = (InternalPacket*)(uintptr_t)rng();
            O<void>(0x10044020, &o, &d); static_cast<raknet::InternalPacketList&>(m).Add(d);
        } else if (op < 60) { O<void>(0x10044660, &o); m.Del(); }
        else if (op < 65 && m.list_size) { CHECK(O<InternalPacket*>(0x100457E0, &o) == m.Pop(), "pop"); }
        else if (op < 98) { O<void*>(0x10044720, &o); m.Increment(); }
        else if (op == 99 && s % 5 == 0) { O<void>(0x100446D0, &o); m.Clear(); }
        CHECK(o.list_size == m.list_size && !o.root == !m.root && !o.position == !m.position, "linked state");
        if (m.root) {
            auto *a = o.root, *b = m.root;
            for (unsigned i = 0; i <= m.list_size; i++, a = a->next, b = b->next)
                CHECK(a->item == b->item && a->previous->item == b->previous->item && (a == o.position) == (b == m.position), "linked node");
        }
        if (g_fails) return;
    }
    O<void>(0x100457F0, &o); m.Destruct();
}

// ---- Queue / List from part 1 and the page queue ----
template <class Q> static bool SameQueue(Q& a, Q& b) {
    if (a.head != b.head || a.tail != b.tail || a.allocation_size != b.allocation_size) return false;
    const unsigned n = a.allocation_size ? a.Size() : 0;
    for (unsigned i = 0; i < n; i++) if (a[i] != b[i]) return false;
    return true;
}
static void TestQueues(std::mt19937& rng) {
    raknet::HasReceivedPacketQueue o, m;
    O<void*>(0x10043C30, &o); m.Construct();
    raknet::PageQueue po, pm;
    O<void*>(0x10044940, &po); pm.Construct();
    raknet::InternalPacketQueueT io, im;
    io.Construct(); im.Construct();
    raknet::OrderingList lo, lm;
    O<void*>(0x10043AF0, &lo); lm.Construct();
    for (int s = 0; s < 3000; s++) {
        const uint64_t v = (uint64_t)rng() << 32 | rng();
        const unsigned op = rng() % 100;
        if (op < 55) {
            O<void>(0x10043C80, &o, &v); m.Push(v);
            ResendPage* p = (ResendPage*)(uintptr_t)v; O<void>(0x10044990, &po, &p); pm.Push(p);
        } else if (op < 90) {
            if (m.Size()) { o.Pop(); m.Pop(); }
            if (pm.Size()) { po.Pop(); pm.Pop(); }
        } else if (op < 93) { O<void>(0x10043E10, &o); m.Compress(); }
        else if (op == 93 && s % 4 == 0) { const int n = 1 + rng() % 600; O<void>(0x10043EC0, &o, n); m.ClearAndForceAllocation(n); }
        CHECK(SameQueue(o, m), "u64 queue s=%d op=%u", s, op);
        CHECK(SameQueue(po, pm), "page queue s=%d", s);
        InternalPacket* ip = (InternalPacket*)(uintptr_t)(uint32_t)v;
        if (io.head > 0 && io.Size() > 0 && op < 60) {   // PushAtHead doesn't wrap its indices, so only cases that don't cross the edge
            const unsigned room = io.head <= io.tail ? io.Size() : 0, at = room ? rng() % room : 0;
            O<void>(0x10043990, &io, &ip, at); im.PushAtHead(ip, at);
        } else if (op < 85) { io.Push(ip); im.Push(ip); }
        else if (io.Size()) { io.Pop(); im.Pop(); }
        CHECK(SameQueue(io, im), "PushAtHead s=%d", s);
        if (s % 50 == 0) {
            const unsigned at = rng() % 80; raknet::OrderingStream* x = (raknet::OrderingStream*)(uintptr_t)(uint32_t)v;
            O<void>(0x10043B30, &lo, x, (raknet::OrderingStream*)nullptr, at); lm.Replace(x, nullptr, at);
            CHECK(SameList(lo, lm), "Replace s=%d", s);
        }
        if (g_fails) return;
    }
    O<void>(0x10043C60, &o); m.Destruct(); O<void>(0x10044970, &po); pm.Destruct();
    io.Destruct(); im.Destruct(); O<void>(0x10043B00, &lo); lm.Destruct();
}

int main() {
    HMODULE h = LoadLibraryExA("D:/samp.dll/bin/samp.dll", nullptr, DONT_RESOLVE_DLL_REFERENCES);
    if (!h) { printf("load fail %lu\n", GetLastError()); return 1; }
    samp::g_base = reinterpret_cast<uintptr_t>(h);
    Patch(0x100C6B0A, (void*)&TNew);  Patch(0x100C73F4, (void*)&TNew);
    Patch(0x100C6CC3, (void*)&TDelete); Patch(0x100C7275, (void*)&TDelete);
    Patch(0x100C79E6, (void*)&TRealloc);
    std::mt19937 rng(7);
    for (int i = 0; i < 120 && !g_fails; i++) TestTree(rng, i);
    printf("tree: max size %d, depth %d, fails %d, live %ld\n", g_maxSize, g_depth, g_fails, g_live);
    for (int i = 0; i < 150; i++) TestRanges(rng, i);
    printf("ranges: fails %d, live %ld\n", g_fails, g_live);
    for (int i = 0; i < 20; i++) TestSplit(rng, i);
    printf("split: fails %d, live %ld\n", g_fails, g_live);
    for (int i = 0; i < 50 && !g_fails; i++) TestLinked(rng);
    for (int i = 0; i < 50 && !g_fails; i++) TestQueues(rng);
    printf("fails: %d, live blocks: %ld\n", g_fails, g_live);
    return g_fails != 0 || g_live != 0;
}
