#pragma once
#include "../core/Base.h"

// CNetStats: the "Client Network Stats" window (F5). Singleton samp::pNetStats() (0x1026E8B4), ctor 0x100605C0, size 0x18.
#pragma pack(push, 1)
class CNetStats {
public:
    uint32_t m_lastBytesSent;   // +0x00 [v] bytes sent at the last measurement
    uint32_t m_lastBytesRecv;   // +0x04 [v]
    uint32_t m_lastUpdate;      // +0x08 [v] GetTickCount
    uint32_t m_sendRate;        // +0x0C [v] bytes/s
    uint32_t m_recvRate;        // +0x10 [v]
    void*    m_pDevice;         // +0x14 [v]

    CNetStats* Construct(void* device) { return samp::Thiscall<CNetStats*>(0x100605C0, this, device); }
    void Draw() { samp::Thiscall<void>(0x100605F0, this); }

    // Implementations of the methods above that are called through their original addresses.
    CNetStats* ConstructImpl(void* device);
    void DrawImpl();
};

// CSrvNetStats: server statistics (RPC 102 writes to buffer 0x1012E6B8). Singleton 0x1026E8B8, ctor 0x10070B30.
// In R3-1 Draw (0x10070B70) is an empty ret, so it needs no hook.
class CSrvNetStats {
public:
    uint32_t m_lastBytesSent;   // +0x00 [v]
    uint32_t m_lastBytesRecv;   // +0x04 [v]
    uint32_t m_lastUpdate;      // +0x08 [v]
    uint32_t m_sendRate;        // +0x0C [v]
    uint32_t m_recvRate;        // +0x10 [v]
    void*    m_pDevice;         // +0x14 [v]

    CSrvNetStats* Construct(void* device) { return samp::Thiscall<CSrvNetStats*>(0x10070B30, this, device); }
    void Draw() { samp::Thiscall<void>(0x10070B70, this); }   // empty in R3-1

    // Implementations of the methods above that are called through their original addresses.
    CSrvNetStats* ConstructImpl(void* device);
};
#pragma pack(pop)
VALIDATE_SIZE(CNetStats, 0x18);
VALIDATE_SIZE(CSrvNetStats, 0x18);
