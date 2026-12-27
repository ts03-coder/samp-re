// DXUT core (DXUTmisc): the timer, the texture/effect/font cache and searching for files in the SDK folders.
// Not rebuilt because nothing calls them: the timer's Reset/Start/Stop/Advance/GetTime/GetElapsedTime 0x10092E80–0x10092F90, 0x10093020,
// DXUTSetMediaSearchPath 0x10093110, creating resources through the cache and the rest of DXUTmisc. In samp the cache is always empty.
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "State.h"

using namespace dxut::core;

namespace {
constexpr int kMaxPath = MAX_PATH;
inline uint32_t& TimerGuard() { return samp::Var<uint32_t>(0x10143AB0); }
inline dxut::CDXUTTimer& Timer() { return samp::Var<dxut::CDXUTTimer>(0x10143A8C); }
inline uint32_t& CacheGuard() { return samp::Var<uint32_t>(0x10143AD8); }
inline dxut::CDXUTResourceCache& Cache() { return samp::Var<dxut::CDXUTResourceCache>(0x10143AB4); }
inline int AtExit(uintptr_t ea) { return samp::Cdecl<int>(0x100C9345, samp::VA(ea)); }         // atexit from the original CRT

bool Exists(const char* path) { return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES; }
void Release(void*& object) {
    if (!object) return;
    dxut::ComCall<unsigned long, 0x08>(object);
    object = nullptr;
}
} // namespace

// ---- timer ----

dxut::CDXUTTimer* dxut::CDXUTTimer::Construct() {
    m_bTimerStopped = true;
    m_llStopTime = 0;
    m_llLastElapsedTime = 0;
    m_llBaseTime = 0;
    LARGE_INTEGER ticks{};
    m_bUsingQPF = QueryPerformanceFrequency(&ticks) != 0;
    m_llQPFTicksPerSec = ticks.QuadPart;
    return this;
}

double dxut::CDXUTTimer::GetAbsoluteTime() {
    if (!m_bUsingQPF) return -1.0;
    LARGE_INTEGER now;
    if (m_llStopTime) now.QuadPart = m_llStopTime;
    else QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart) / static_cast<double>(m_llQPFTicksPerSec);
}

dxut::CDXUTTimer* __cdecl dxut::core::DXUTGetGlobalTimer() {
    if (!(TimerGuard() & 1)) {
        TimerGuard() |= 1;
        Timer().CDXUTTimer::Construct();
    }
    return &Timer();
}

// ---- resource cache ----

long dxut::CDXUTResourceCache::OnLostDevice() {
    for (int i = 0; i < m_EffectCache.m_nSize; ++i) ComCall<long, 0x114>(m_EffectCache.m_pData[i].pEffect);
    for (int i = 0; i < m_FontCache.m_nSize; ++i) ComCall<long, 0x40>(m_FontCache.m_pData[i].pFont);
    for (int i = m_TextureCache.m_nSize - 1; i >= 0; --i) {
        if (m_TextureCache.m_pData[i].Pool) continue;   // not D3DPOOL_DEFAULT, so it survives a device reset
        Release(m_TextureCache.m_pData[i].pTexture);
        m_TextureCache.CacheTextureArray::Remove(i);
    }
    return S_OK;
}

long dxut::CDXUTResourceCache::OnDestroyDevice() {
    for (int i = m_EffectCache.m_nSize - 1; i >= 0; --i) {
        Release(m_EffectCache.m_pData[i].pEffect);
        m_EffectCache.CacheEffectArray::Remove(i);
    }
    for (int i = m_FontCache.m_nSize - 1; i >= 0; --i) {
        Release(m_FontCache.m_pData[i].pFont);
        m_FontCache.CacheFontArray::Remove(i);
    }
    for (int i = m_TextureCache.m_nSize - 1; i >= 0; --i) {
        Release(m_TextureCache.m_pData[i].pTexture);
        m_TextureCache.CacheTextureArray::Remove(i);
    }
    return S_OK;
}

void dxut::CDXUTResourceCache::Destruct() {
    CDXUTResourceCache::OnDestroyDevice();
    m_TextureCache.CacheTextureArray::SetSize(0);
    m_EffectCache.CacheEffectArray::SetSize(0);
    m_FontCache.CacheFontArray::SetSize(0);   // the array destructors do the same again on arrays that are already empty
}

namespace dxut::core {
void __cdecl DestroyResourceCache() { Cache().CDXUTResourceCache::Destruct(); }   // called by atexit
}

dxut::CDXUTResourceCache* __cdecl dxut::core::DXUTGetGlobalResourceCache() {
    if (!(CacheGuard() & 1)) {
        CacheGuard() |= 1;
        Cache() = {};
        AtExit(0x100E4C80);   // DestroyResourceCache
    }
    return &Cache();
}

// ---- file search ----

char* __cdecl dxut::core::DXUTMediaSearchPath() { return &samp::Var<char>(0x10143988); }   // [MAX_PATH], always empty in samp

bool __cdecl dxut::core::DXUTFindMediaSearchTypicalDirs(char* out, int cch, const char* leaf, const char* exePath, const char* exeName) {
    const size_t size = static_cast<size_t>(cch);
    dxut::StringCchCopyA_(out, size, leaf);
    if (Exists(out)) return true;
    for (const char* format : {"..\\%s", "..\\..\\%s", "..\\..\\%s"}) {   // the original repeats this too
        dxut::StringCchPrintfA_(out, size, format, leaf);
        if (Exists(out)) return true;
    }
    for (const char* format : {"%s\\%s", "%s\\..\\%s", "%s\\..\\..\\%s"}) {
        dxut::StringCchPrintfA_(out, size, format, exePath, leaf);
        if (Exists(out)) return true;
    }
    for (const char* format : {"%s\\..\\%s\\%s", "%s\\..\\..\\%s\\%s"}) {
        dxut::StringCchPrintfA_(out, size, format, exePath, exeName, leaf);
        if (Exists(out)) return true;
    }
    const char* media = DXUTMediaSearchPath();
    if (!media[0]) return false;
    dxut::StringCchPrintfA_(out, size, "%s%s", media, leaf);
    return Exists(out);
}

// Looks for the file leaf in startAt or in any folder above it.
bool __cdecl dxut::core::DXUTFindMediaSearchParentDirs(char* out, int cch, const char* startAt, const char* leaf) {
    char full[kMaxPath]{}, search[kMaxPath]{}, parent[kMaxPath]{};
    char* filePart = nullptr;
    GetFullPathNameA(startAt, kMaxPath, full, &filePart);
    while (filePart && *filePart) {
        dxut::StringCchPrintfA_(search, kMaxPath, "%s\\%s", full, leaf);
        if (Exists(search)) {
            dxut::StringCchCopyA_(out, static_cast<size_t>(cch), search);
            return true;
        }
        dxut::StringCchPrintfA_(parent, kMaxPath, "%s\\..", full);
        GetFullPathNameA(parent, kMaxPath, full, &filePart);
    }
    return false;
}

long __cdecl dxut::core::DXUTFindDXSDKMediaFileCch(char* out, int cch, const char* filename) {
    if (!filename || !filename[0] || !out || cch < 10) return E_INVALIDARG;
    char exePath[kMaxPath]{}, exeName[kMaxPath]{}, leaf[kMaxPath]{};
    GetModuleFileNameA(nullptr, exePath, kMaxPath);
    if (char* slash = std::strrchr(exePath, '\\')) {
        dxut::StringCchCopyA_(exeName, kMaxPath, slash + 1);
        *slash = 0;
        if (char* dot = std::strrchr(exeName, '.')) *dot = 0;
    }
    if (DXUTFindMediaSearchTypicalDirs(out, cch, filename, exePath, exeName)) return S_OK;
    dxut::StringCchPrintfA_(leaf, kMaxPath, "media\\%s", filename);
    if (DXUTFindMediaSearchTypicalDirs(out, cch, leaf, exePath, exeName)) return S_OK;

    dxut::StringCchCopyA_(leaf, kMaxPath, filename);
    if (DXUTFindMediaSearchParentDirs(out, cch, ".", leaf) || DXUTFindMediaSearchParentDirs(out, cch, exePath, leaf)) return S_OK;
    dxut::StringCchPrintfA_(leaf, kMaxPath, "media\\%s", filename);
    if (DXUTFindMediaSearchParentDirs(out, cch, ".", leaf) || DXUTFindMediaSearchParentDirs(out, cch, exePath, leaf)) return S_OK;
    dxut::StringCchCopyA_(out, static_cast<size_t>(cch), filename);
    return static_cast<long>(0x80040903);   // DXUTERR_MEDIANOTFOUND
}

void InjectDxutTimerAndCacheHooks() {
    RH_METHOD("CDXUTTimer::CDXUTTimer", 0x10092E30, &dxut::CDXUTTimer::Construct);
    RH_METHOD("CDXUTTimer::GetAbsoluteTime", 0x10092FC0, &dxut::CDXUTTimer::GetAbsoluteTime);
    RH_FN("DXUTGetGlobalTimer", 0x10095CA0, &dxut::core::DXUTGetGlobalTimer);
    RH_METHOD("CacheTextureArray::Remove", 0x100958D0, &dxut::CacheTextureArray::Remove);
    RH_METHOD("CacheTextureArray::SetSizeInternal", 0x10095A10, &dxut::CacheTextureArray::SetSizeInternal);
    RH_METHOD("CacheTextureArray::SetSize", 0x10096F20, &dxut::CacheTextureArray::SetSize);
    RH_METHOD("CacheEffectArray::Remove", 0x10095930, &dxut::CacheEffectArray::Remove);
    RH_METHOD("CacheEffectArray::SetSizeInternal", 0x10095AA0, &dxut::CacheEffectArray::SetSizeInternal);
    RH_METHOD("CacheEffectArray::SetSize", 0x10096F70, &dxut::CacheEffectArray::SetSize);
    RH_METHOD("CacheFontArray::Remove", 0x10095990, &dxut::CacheFontArray::Remove);
    RH_METHOD("CacheFontArray::SetSizeInternal", 0x10095B30, &dxut::CacheFontArray::SetSizeInternal);
    RH_METHOD("CacheFontArray::SetSize", 0x10096FC0, &dxut::CacheFontArray::SetSize);
    RH_METHOD("CDXUTResourceCache::OnLostDevice", 0x100984A0, &dxut::CDXUTResourceCache::OnLostDevice);
    RH_METHOD("CDXUTResourceCache::OnDestroyDevice", 0x10098560, &dxut::CDXUTResourceCache::OnDestroyDevice);
    RH_METHOD("CDXUTResourceCache::~CDXUTResourceCache", 0x10098FC0, &dxut::CDXUTResourceCache::Destruct);
    RH_FN("DestroyResourceCache", 0x100E4C80, &dxut::core::DestroyResourceCache);
    RH_FN("DXUTGetGlobalResourceCache", 0x100990D0, &dxut::core::DXUTGetGlobalResourceCache);
    RH_FN("DXUTMediaSearchPath", 0x10093100, &dxut::core::DXUTMediaSearchPath);
    RH_FN("DXUTFindMediaSearchTypicalDirs", 0x10096030, &dxut::core::DXUTFindMediaSearchTypicalDirs);
    RH_FN("DXUTFindMediaSearchParentDirs", 0x10096190, &dxut::core::DXUTFindMediaSearchParentDirs);
    RH_FN("DXUTFindDXSDKMediaFileCch", 0x10097120, &dxut::core::DXUTFindDXSDKMediaFileCch);
}
