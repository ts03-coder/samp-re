// CNetStats: the client's network statistics window: download/upload rate, vehicles and models, sync send rate,
// streaming and process memory, then RakNet's StatisticsToString. The text is built in the original's
// global buffers and printed line by line.
#include "CNetStats.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CNetGame.h"
#include "../net/CLocalPlayer.h"
#include "../net/Pools.h"
#include "../raknet/RakClient.h"
#include "../game/CGame.h"
#include <cstdio>
#include <cstring>

namespace {
inline int ScreenW() { return *reinterpret_cast<int*>(0x00C17044); }
// The original's global buffers.
inline char* StatsText() { return reinterpret_cast<char*>(samp::VA(0x10129D38)); }   // all of the window's text
inline char* StatsPart() { return reinterpret_cast<char*>(samp::VA(0x10125D38)); }   // the next block
inline char* StatsLine() { return reinterpret_cast<char*>(samp::VA(0x10125938)); }   // a line being printed
inline uint32_t SystemMemMB() { return *reinterpret_cast<uint32_t*>(samp::VA(0x1026B128)); }
inline int ShotCompMode() { return *reinterpret_cast<int*>(samp::VA(0x10118970)); }

void* Fonts() { return samp::Var<void*>(samp::addr::pFonts); }
SIZE* MeasureCaption(SIZE* out, const char* text, uint32_t format) { return samp::Thiscall<SIZE*>(0x1006AA90, Fonts(), out, text, format); }
void DrawCaption(const char* text, RECT r, uint32_t color) {
    samp::Thiscall<void>(0x1006ABF0, Fonts(), static_cast<void*>(nullptr), text, r, color, 1);
}

// Engine counters (CGame methods that don't use this).
inline uint32_t LoadedVehicleModels(CGame* g) { return samp::Thiscall<uint32_t>(0x100A0EC0, g); }
inline uint32_t RwObjectCount(CGame* g)       { return samp::Thiscall<uint32_t>(0x100A1050, g); }
inline uint32_t StreamingMemUsed(CGame* g)    { return samp::Thiscall<uint32_t>(0x100A0EA0, g); }   // *0x8E4CB4
inline uint32_t StreamingMemTotal(CGame* g)   { return samp::Thiscall<uint32_t>(0x100A0EB0, g); }   // *0x8A5A80
inline uint32_t FreeIdeSlots()                { return samp::Cdecl<uint32_t>(0x100B3570); }
inline void StatisticsToString(void* stats, char* out, int verbosity) { samp::Cdecl<void>(0x10035ED0, stats, out, verbosity); }
inline int GetProcessMemoryInfoThunk(HANDLE p, void* pmc, uint32_t cb) { return samp::Stdcall<int>(0x100C6A98, p, pmc, cb); }

#pragma pack(push, 1)
struct ProcessMemoryCounters {   // PROCESS_MEMORY_COUNTERS
    uint32_t cb, pageFaultCount, peakWorkingSetSize, workingSetSize, quotaPeakPagedPoolUsage,
             quotaPagedPoolUsage, quotaPeakNonPagedPoolUsage, quotaNonPagedPoolUsage, pagefileUsage, peakPagefileUsage;
};
#pragma pack(pop)
static_assert(sizeof(ProcessMemoryCounters) == 0x28);

inline uint64_t U64(const void* stats, size_t off) { return *reinterpret_cast<const uint64_t*>(static_cast<const uint8_t*>(stats) + off); }
}

// 0x100605C0
CNetStats* CNetStats::Construct(void* device) {
    m_lastUpdate = GetTickCount();
    m_lastBytesRecv = 0;
    m_lastBytesSent = 0;
    m_recvRate = 0;
    m_sendRate = 0;
    m_pDevice = device;
    return this;
}

// 0x100605F0
void CNetStats::Draw() {
    CNetGame* ng = samp::pNetGame();
    if (!ng || !ng->m_pRakClient || !ng->m_pRakClient->IsConnected()) return;
    void* stats = ng->m_pRakClient->GetStatistics();
    if (GetTickCount() - m_lastUpdate > 1000) {
        m_lastUpdate = GetTickCount();
        // RakNetStatistics: +0xB8 totalBitsSent, +0xD8 bitsReceived (uint64)
        m_recvRate = static_cast<uint32_t>(U64(stats, 0xD8) >> 3) - m_lastBytesRecv;
        m_lastBytesRecv = static_cast<uint32_t>(U64(stats, 0xD8) >> 3);
        m_sendRate = static_cast<uint32_t>(U64(stats, 0xB8) >> 3) - m_lastBytesSent;
        m_lastBytesSent = static_cast<uint32_t>(U64(stats, 0xB8) >> 3);
    }
    double down = m_recvRate ? static_cast<double>(m_recvRate) * 0.0009765625f : 0.0f;
    double up = m_sendRate ? static_cast<double>(m_sendRate) * 0.0009765625f : 0.0f;
    CLocalPlayer* lp = ng->m_pPools->m_pPlayer->m_pLocalPlayer;
    CPlayerPed* ped = lp->m_pPed;
    std::sprintf(StatsText(), "Download Rate: %.2f KB/s\nUpload Rate: %.2f KB/s\n", down, up);

    uint8_t modelUse[212] = {};   // models 400..611
    CVehiclePool* vp = ng->m_pPools->m_pVehicle;
    CObjectPool* op = ng->m_pPools->m_pObject;
    uint32_t vehicles = 0, models = 0, objects = 0;
    if (op) objects = static_cast<uint32_t>(op->GetCount());
    if (vp) {
        uint32_t loaded = LoadedVehicleModels(samp::pGame());
        for (uint32_t i = 0; i < MAX_VEHICLES; ++i) {
            uint16_t id = static_cast<uint16_t>(i);
            if (!vp->m_bNotEmpty[id]) continue;
            ++vehicles;
            CVehicle* v = vp->m_bNotEmpty[id] ? vp->m_pObject[id] : nullptr;
            if (v->m_pVehicle) {
                uint16_t model = *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(v->m_pVehicle) + 0x22);   // CEntity::m_nModelIndex
                ++modelUse[model - 400];
            }
        }
        for (uint8_t n : modelUse)
            if (n) ++models;
        uint32_t freeIdes = FreeIdeSlots();
        uint32_t pedSlots = samp::pGame()->Unk_1009F9E0();
        uint32_t rwObjects = RwObjectCount(samp::pGame());
        char buf[0x100];
        std::sprintf(buf, "Vehicles: %u\nVehicle Models: %u\nVehicle Models Loaded: %u\nRWObjects: %u\nPedSlotsUsed: %u\n"
                          "ObjectSlotsUsed: %u\nShotCompMode: %u\nFreeIDEs: %u\n",
                     vehicles, models, loaded, rwObjects, pedSlots, objects, ShotCompMode(), freeIdes);
        std::strcat(StatsText(), buf);
    }
    if (ped) {
        if (!ped->Unk_100AB5E0()) std::sprintf(StatsPart(), "OnFoot Send Rate: %u\n", lp->GetOnfootSendRate());
        else std::sprintf(StatsPart(), "InCar Send Rate: %u\n", lp->GetIncarSendRate());
        std::strcat(StatsText(), StatsPart());
    }
    if (CGame* game = samp::pGame()) {
        uint32_t used = StreamingMemUsed(game);
        uint32_t total = StreamingMemTotal(game);
        if (used && total)
            std::sprintf(StatsPart(), "Streaming Mem: %uMB Total: %uMB System: %uMB\n", used >> 20, total >> 20, SystemMemMB());
        std::strcat(StatsText(), StatsPart());   // same as in the original: without data, the previous block is added again
    }
    ProcessMemoryCounters pmc{};
    if (GetProcessMemoryInfoThunk(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        std::sprintf(StatsPart(), "Process Mem: %uKB Working Set: %uKB\n", pmc.pagefileUsage >> 10, pmc.workingSetSize >> 10);
        std::strcat(StatsText(), StatsPart());
    }
    StatisticsToString(stats, StatsPart(), 4);
    std::strcat(StatsText(), StatsPart());

    SIZE whole, line;
    MeasureCaption(&whole, StatsText(), 0);   // the result is unused
    MeasureCaption(&line, "Y", 0);
    int right = ScreenW() - 150;
    int bottom = line.cy + 10;
    DrawCaption("Client Network Stats", RECT{10, 10, right, bottom}, 0xFF8888EE);
    bottom += line.cy;
    int top = line.cy + 10;
    int n = 0;
    for (const char* p = StatsText(); *p; ++p) {
        StatsLine()[n] = *p;
        if (*p == '\n') {
            StatsLine()[n] = '\0';
            DrawCaption(StatsLine(), RECT{10, top, right, bottom}, 0xFFFFFFFF);
            top += line.cy;
            bottom += line.cy;
            n = 0;
        } else {
            ++n;
        }
    }
}

// 0x10070B30
CSrvNetStats* CSrvNetStats::Construct(void* device) {
    m_lastUpdate = GetTickCount();
    m_lastBytesRecv = 0;
    m_lastBytesSent = 0;
    m_recvRate = 0;
    m_sendRate = 0;
    m_pDevice = device;
    std::memset(reinterpret_cast<void*>(samp::VA(0x1012E6B8)), 0, 0x128);   // buffer for RPC SrvNetStats
    return this;
}

void InjectNetStatsHooks() {
    RH_METHOD("CNetStats::CNetStats",       0x100605C0, &CNetStats::Construct);
    RH_METHOD("CNetStats::Draw",            0x100605F0, &CNetStats::Draw);
    RH_METHOD("CSrvNetStats::CSrvNetStats", 0x10070B30, &CSrvNetStats::Construct);
}
