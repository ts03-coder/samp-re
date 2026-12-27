// RakNet GetTime.cpp: a timer on QueryPerformanceCounter. The frequency is cached in samp.dll (0x10118A64, flag 0x10118A6C).
#include "../core/Base.h"
#include "../core/Hook.h"
#include <windows.h>

namespace raknet {
uint32_t __cdecl GetTimeMs();
int64_t __cdecl GetTimeNS();
}

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline LARGE_INTEGER& Frequency() { return G<LARGE_INTEGER>(0x10118A64); }
inline void InitFrequency() {
    if (!G<bool>(0x10118A6C)) {
        QueryPerformanceFrequency(&Frequency());
        G<bool>(0x10118A6C) = true;
    }
}
}

// 0x1002E0B0: RakNet::GetTime, ms.
uint32_t __cdecl raknet::GetTimeMs() {
    InitFrequency();
    LARGE_INTEGER perfVal;
    QueryPerformanceCounter(&perfVal);
    return static_cast<uint32_t>(perfVal.QuadPart * 1000 / Frequency().QuadPart);
}

// 0x1002E110: RakNet::GetTimeNS, microseconds (the whole part and the remainder are calculated separately to avoid overflow).
int64_t __cdecl raknet::GetTimeNS() {
    InitFrequency();
    LARGE_INTEGER perfVal;
    QueryPerformanceCounter(&perfVal);
    const int64_t quotient = perfVal.QuadPart * 1000 / Frequency().QuadPart;
    const int64_t remainder = perfVal.QuadPart * 1000 % Frequency().QuadPart;
    return quotient * 1000 + remainder * 1000 / Frequency().QuadPart;
}

void InjectGetTimeHooks() {
    RH_FN("RakNet::GetTime", 0x1002E0B0, &raknet::GetTimeMs);
    RH_FN("RakNet::GetTimeNS", 0x1002E110, &raknet::GetTimeNS);
}
