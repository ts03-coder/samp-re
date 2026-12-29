// CNetStats: the client's network statistics window: download/upload rate, vehicles and models, sync send rate,
// streaming and process memory, then RakNet's StatisticsToString. The text is built in the original's
// global buffers and printed line by line.
#include "CNetStats.h"
#include "CFonts.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CNetGame.h"
#include "../net/CLocalPlayer.h"
#include "../net/Pools.h"
#include "../raknet/RakClient.h"
#include "../raknet/RakNetStatistics.h"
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

CFonts* Fonts() { return samp::Var<CFonts*>(samp::addr::pFonts); }
SIZE* MeasureCaption(SIZE* out, const char* text, uint32_t format) { return Fonts()->MeasureText(out, text, format); }
void DrawCaption(const char* text, RECT r, uint32_t color) {
    Fonts()->RenderText(nullptr, text, r, color, 1);
}

// Engine counters (CGame methods that don't use this).
inline int GetProcessMemoryInfoThunk(HANDLE p, void* pmc, uint32_t cb) { return samp::Stdcall<int>(0x100C6A98, p, pmc, cb); }

#pragma pack(push, 1)
struct ProcessMemoryCounters {   // PROCESS_MEMORY_COUNTERS
    uint32_t cb, pageFaultCount, peakWorkingSetSize, workingSetSize, quotaPeakPagedPoolUsage,
             quotaPagedPoolUsage, quotaPeakNonPagedPoolUsage, quotaNonPagedPoolUsage, pagefileUsage, peakPagefileUsage;
};
#pragma pack(pop)
static_assert(sizeof(ProcessMemoryCounters) == 0x28);

}

// 0x100605C0
CNetStats* CNetStats::ConstructImpl(void* device) {
    m_lastUpdate = GetTickCount();
    m_lastBytesRecv = 0;
    m_lastBytesSent = 0;
    m_recvRate = 0;
    m_sendRate = 0;
    m_pDevice = device;
    return this;
}

// 0x100605F0
void CNetStats::DrawImpl() {
    CNetGame* ng = samp::pNetGame();
    if (!ng || !ng->m_pRakClient || !ng->m_pRakClient->IsConnected()) return;
    auto* stats = reinterpret_cast<raknet::RakNetStatisticsStruct*>(ng->m_pRakClient->GetStatistics());
    if (GetTickCount() - m_lastUpdate > 1000) {
        m_lastUpdate = GetTickCount();
        m_recvRate = static_cast<uint32_t>(stats->bitsReceived >> 3) - m_lastBytesRecv;
        m_lastBytesRecv = static_cast<uint32_t>(stats->bitsReceived >> 3);
        m_sendRate = static_cast<uint32_t>(stats->totalBitsSent >> 3) - m_lastBytesSent;
        m_lastBytesSent = static_cast<uint32_t>(stats->totalBitsSent >> 3);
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
        uint32_t loaded = samp::pGame()->GetLoadedVehicleModelCount();
        for (uint32_t i = 0; i < MAX_VEHICLES; ++i) {
            uint16_t id = static_cast<uint16_t>(i);
            if (!vp->m_bNotEmpty[id]) continue;
            ++vehicles;
            CVehicle* v = vp->m_bNotEmpty[id] ? vp->m_pObject[id] : nullptr;
            if (v->m_pVehicle) {
                uint16_t model = v->m_pVehicle->modelIndex;
                ++modelUse[model - 400];
            }
        }
        for (uint8_t n : modelUse)
            if (n) ++models;
        uint32_t freeIdes = game::orig::FreeIdeSlots();
        uint32_t pedSlots = samp::pGame()->Unk_1009F9E0();
        uint32_t rwObjects = samp::pGame()->GetRwObjectCount();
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
        uint32_t used = game->GetStreamingMemUsed();
        uint32_t total = game->GetStreamingMemTotal();
        if (used && total)
            std::sprintf(StatsPart(), "Streaming Mem: %uMB Total: %uMB System: %uMB\n", used >> 20, total >> 20, SystemMemMB());
        std::strcat(StatsText(), StatsPart());   // same as in the original: without data, the previous block is added again
    }
    ProcessMemoryCounters pmc{};
    if (GetProcessMemoryInfoThunk(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        std::sprintf(StatsPart(), "Process Mem: %uKB Working Set: %uKB\n", pmc.pagefileUsage >> 10, pmc.workingSetSize >> 10);
        std::strcat(StatsText(), StatsPart());
    }
    raknet::orig::StatisticsToString(stats, StatsPart(), 4);   // RakNet StatisticsToString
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
CSrvNetStats* CSrvNetStats::ConstructImpl(void* device) {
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
    RH_METHOD("CNetStats::CNetStats",       0x100605C0, &CNetStats::ConstructImpl);
    RH_METHOD("CNetStats::Draw",            0x100605F0, &CNetStats::DrawImpl);
    RH_METHOD("CSrvNetStats::CSrvNetStats", 0x10070B30, &CSrvNetStats::ConstructImpl);
}
