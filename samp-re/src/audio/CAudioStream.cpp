// CAudioStream (samp.dll 0x10065D10–0x10066340): internet radio through BASS on its own thread, ICY/OGG metadata, volume
// that depends on the distance to a point (PlayAudioStreamForPlayer with a position), and a "track - station" line on the screen.
#include "CAudioStream.h"
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/CConfig.h"
#include "../gui/CChat.h"
#include "../gui/CFonts.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uint32_t& Stream() { return G<uint32_t>(0x1012E68C); }       // HSTREAM
inline uint8_t& Playing() { return G<uint8_t>(0x1012E690); }        // the playback thread is running
inline uint8_t& StopFlag() { return G<uint8_t>(0x101027BA); }       // asked to stop
inline char* Url() { return &G<char>(0x1012E378); }
inline char* Title() { return &G<char>(0x1012E480); }               // "artist - title"
inline char* IcyName() { return &G<char>(0x1012E270); }
inline char* IcyUrl() { return &G<char>(0x1012E588); }
inline CGame* Game() { return G<CGame*>(0x1026E8F4); }
inline float RadioVolume() { return samp::Thiscall<float>(0x100A1B50, Game()->m_pAudio); }
// BASS through samp.dll's import thunks (stdcall).
namespace bass {
inline int Init(int dev, int freq, int flags, void* win, void* clsid) { return samp::Stdcall<int>(0x100C6AB0, dev, freq, flags, win, clsid); }
inline int Free() { return samp::Stdcall<int>(0x100C6AB6); }
inline int SetConfig(int opt, int v) { return samp::Stdcall<int>(0x100C6AA4, opt, v); }
inline int SetConfigPtr(int opt, const void* v) { return samp::Stdcall<int>(0x100C6AAA, opt, v); }
inline int SetEAXParameters(int env, float vol, float decay, float damp) { return samp::Stdcall<int>(0x100C6A9E, env, vol, decay, damp); }
inline int StreamFree(uint32_t h) { return samp::Stdcall<int>(0x100C6ABC, h); }
inline const char* GetTags(uint32_t h, int tags) { return samp::Stdcall<const char*>(0x100C6AC2, h, tags); }
inline uint64_t GetFilePosition(uint32_t h, int mode) { return samp::Stdcall<uint64_t>(0x100C6AC8, h, mode); }
inline uint32_t SetSync(uint32_t h, int type, void* proc) { return samp::Stdcall<uint32_t>(0x100C6ACE, h, type, 0, 0, proc, nullptr); }
inline int Play(uint32_t h, int restart) { return samp::Stdcall<int>(0x100C6AD4, h, restart); }
inline uint32_t StreamCreateURL(const char* url, int off, int flags) { return samp::Stdcall<uint32_t>(0x100C6ADA, url, off, flags, nullptr, nullptr); }
inline int Stop(uint32_t h) { return samp::Stdcall<int>(0x100C6AE0, h); }
}
}

namespace audio {
// 0x10065E50: track name: StreamTitle='...' from META, otherwise artist=/title= from OGG tags.
void __cdecl UpdateMeta() {
    std::memset(Title(), 0, 0x101);
    if (const char* meta = bass::GetTags(Stream(), 5)) {   // BASS_TAG_META
        const char* p = std::strstr(meta, "StreamTitle='");
        if (!p) return;
        char* s = _strdup(p + 13);
        std::strchr(s, ';')[-1] = 0;   // cut the closing quote (no check, same as in the original)
        _snprintf(Title(), 0x100, "%s", s);
        std::free(s);
        return;
    }
    const char* tags = bass::GetTags(Stream(), 2);   // BASS_TAG_OGG
    if (!tags) return;
    const char* artist = nullptr;
    const char* title = nullptr;
    for (const char* s = tags; *s; s += std::strlen(s) + 1) {
        if (!_strnicmp(s, "artist=", 7)) artist = s + 7;
        if (!_strnicmp(s, "title=", 6)) title = s + 6;
    }
    if (artist) _snprintf(Title(), 0x100, "%s - %s", artist, title);
    else if (title) _snprintf(Title(), 0x100, "%s", title);
}
// 0x10065F80: SYNCPROC called when the metadata changes.
void __stdcall MetaSync(uint32_t, uint32_t, uint32_t, void*) { UpdateMeta(); }
// 0x10065F90: playback thread: opens the URL, reads the ICY tags, then updates the volume every 20 ms (0 if the game
// is paused or its window is inactive; with a position, it fades out linearly with distance).
void __cdecl StreamThread(void*) {
    Playing() = 1;
    if (Stream()) {
        bass::Stop(Stream());
        Stream() = 0;
    }
    Stream() = bass::StreamCreateURL(Url(), 0, 0x940000);
    bass::Play(Stream(), 0);
    std::memset(IcyName(), 0, 0x101);
    std::memset(IcyUrl(), 0, 0x101);
    const char* tags = bass::GetTags(Stream(), 4);   // BASS_TAG_HTTP
    if (!tags) tags = bass::GetTags(Stream(), 3);    // BASS_TAG_ICY
    if (tags) {
        for (const char* s = tags; *s; s += std::strlen(s) + 1) {
            if (!_strnicmp(s, "icy-name:", 9)) _snprintf(IcyName(), 0x100, "%s", s + 9);
            if (!_strnicmp(s, "icy-url:", 8)) _snprintf(IcyUrl(), 0x100, "%s", s + 8);
        }
    }
    UpdateMeta();
    bass::SetSync(Stream(), 4, reinterpret_cast<void*>(samp::VA(0x10065F80)));    // BASS_SYNC_META
    bass::SetSync(Stream(), 12, reinterpret_cast<void*>(samp::VA(0x10065F80)));   // BASS_SYNC_OGG_CHANGE
    while (!StopFlag()) {
        bass::GetFilePosition(Stream(), 4);
        int vol = 0;
        if (!Game()->Unk_100A0210() && GetForegroundWindow() == *reinterpret_cast<HWND*>(0xC97C1C)) {
            if (G<uint8_t>(0x1012E6A0)) {   // with a position
                int maxVol = static_cast<int>(RadioVolume() * 8000.0f);
                if (CPlayerPed* ped = Game()->FindPlayerPed()) {
                    double d = ped->GetDistanceFromPoint(G<float>(0x1012E694), G<float>(0x1012E698), G<float>(0x1012E69C));
                    float dist = G<float>(0x101027BC);
                    if (d < dist) vol = static_cast<int>((1.0f - d / dist) * maxVol);
                }
            } else {
                vol = static_cast<int>(RadioVolume() * 7000.0f);
            }
        }
        bass::SetConfig(5, vol);   // BASS_CONFIG_GVOL_STREAM
        Sleep(20);
    }
    bass::Stop(Stream());
    Stream() = 0;
    Playing() = 0;
}
} // namespace audio

// 0x10065D10: sets up BASS: default device at 44.1 kHz, agent "SA-MP/0.3", radio volume, playlists,
// 10 s timeout. audioproxyoff=1 turns the proxy off.
int CAudioStream::Initialize() {
    Stream() = 0;
    bass::Free();
    if (!bass::Init(-1, 44100, 0, nullptr, nullptr)) return 0;
    bass::SetConfigPtr(16, reinterpret_cast<const void*>(samp::VA(0x101027B0)));   // BASS_CONFIG_NET_AGENT
    bass::SetConfig(5, static_cast<int>(RadioVolume() * 7000.0f));
    bass::SetConfig(0x15, 1);       // BASS_CONFIG_NET_PLAYLIST
    bass::SetConfig(0xB, 10000);    // BASS_CONFIG_NET_TIMEOUT
    char key[] = "audioproxyoff";
    if (!samp::pConfig()->IsValueSet(key)) samp::pConfig()->SetIntValue("audioproxyoff", 0, 0);
    if (samp::pConfig()->GetIntValue("audioproxyoff")) bass::SetConfigPtr(0x11, nullptr);   // BASS_CONFIG_NET_PROXY
    bass::SetEAXParameters(-1, 0.0f, -1.0f, -1.0f);
    *reinterpret_cast<uint8_t*>(this) = 1;
    return 1;
}
// 0x10065DF0: stops the stream (if wait is set, waits for the playback thread to finish).
int CAudioStream::Stop(uint8_t wait) {
    if (!*reinterpret_cast<uint8_t*>(this) || !Playing()) return 0;
    StopFlag() = 1;
    if (wait)
        while (Playing()) Sleep(2);
    bass::StreamFree(Stream());
    Stream() = 0;
    return 1;
}
// 0x100661F0: plays a URL (the radio volume in the settings must be above 0).
int CAudioStream::Play(const char* url, float x, float y, float z, float dist, uint8_t usePos) {
    if (!*reinterpret_cast<uint8_t*>(this)) return 0;
    Stop(1);
    if (Stream()) {
        bass::Stop(Stream());
        Stream() = 0;
    }
    if (!(RadioVolume() > 0.0f)) return 0;
    std::memset(Url(), 0, 0x101);
    std::strncpy(Url(), url, 0x100);
    std::memset(Title(), 0, 0x101);
    std::memset(IcyName(), 0, 0x101);
    std::memset(IcyUrl(), 0, 0x101);
    G<float>(0x1012E694) = x;
    G<float>(0x1012E698) = y;
    G<float>(0x1012E69C) = z;
    G<float>(0x101027BC) = dist;
    G<uint8_t>(0x1012E6A0) = usePos;
    if (!samp::pConfig()->GetIntValue("audiomsgoff")) samp::pChat()->AddDebugMessage("Audio stream: %s", Url());
    StopFlag() = 0;
    samp::Cdecl<uintptr_t>(0x100C83CE, samp::VA(0x10065F90), 0, nullptr);   // _beginthread CRT samp
    return 1;
}
// 0x10066310: keeps GTA's radio off while a stream is playing.
void CAudioStream::Process() {
    if (!*reinterpret_cast<uint8_t*>(this) || !Playing()) return;
    samp::Thiscall<void>(0x100A1B10, Game()->m_pAudio, -1);
    samp::Thiscall<void>(0x100A1B30, Game()->m_pAudio);
}
// 0x10066340: "track - station" in the bottom left corner.
void CAudioStream::DrawInfo() {
    if (!*reinterpret_cast<uint8_t*>(this) || !Playing()) return;
    char buf[0x101] = {};
    if (!std::strlen(Title()) || !std::strlen(IcyName())) return;
    _snprintf(buf, 0x100, "%s - %s", Title(), IcyName());
    int w = *reinterpret_cast<int*>(0xC17044), h = *reinterpret_cast<int*>(0xC17048);
    RECT r{15, h - 20, w, h + 10};
    G<CFonts*>(0x1026E8E4)->RenderSmallText(nullptr, buf, r, 0x100, 0x99FFFFFF, 0);
}

void InjectAudioStreamHooks() {
    RH_METHOD("CAudioStream::Initialize", 0x10065D10, &CAudioStream::Initialize);
    RH_METHOD("CAudioStream::Stop",       0x10065DF0, &CAudioStream::Stop);
    RH_FN("audio::UpdateMeta",            0x10065E50, &audio::UpdateMeta);
    RH_FN("audio::MetaSync",              0x10065F80, &audio::MetaSync);
    RH_FN("audio::StreamThread",          0x10065F90, &audio::StreamThread);
    RH_METHOD("CAudioStream::Play",       0x100661F0, &CAudioStream::Play);
    RH_METHOD("CAudioStream::Process",    0x10066310, &CAudioStream::Process);
    RH_METHOD("CAudioStream::DrawInfo",   0x10066340, &CAudioStream::DrawInfo);
}
