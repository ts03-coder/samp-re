// CGame (middle part, 0x1009FEC0–0x100A1B50) and CAudio: control and cursor modes, models, time and weather,
// game text, markers and checkpoints, pickups, gta_sa.exe patches, sound and radio.
// Most functions wrap a GTA SCM opcode (ScriptCommand; floats are passed as doubles).
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CDownloader.h"
#include <cstring>

namespace {
using game::orig::ScriptCommand;
using game::orig::UnprotectMemory;
inline double D(float f) { return static_cast<double>(f); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline void NoTailCall() { volatile int keep = 0; (void)keep; }
inline void DeviceShowCursor(int show) {
    void* dev = samp::Var<void*>(samp::addr::pD3DDevice);
    auto vt = *reinterpret_cast<void***>(dev);
    reinterpret_cast<int(__stdcall*)(void*, int)>(vt[0x30 / 4])(dev, show);   // IDirect3DDevice9::ShowCursor
}
inline void ResetPadAndCamera() {   // clears the pad's mouse input and updates CPad/camera (0x541BD0, 0x541DD0)
    G<int>(0x00B73424) = 0;
    G<int>(0x00B73428) = 0;
    samp::Cdecl<void>(0x541BD0);
}
inline void PatchByte(uintptr_t addr, uint8_t v) {
    UnprotectMemory(addr, 1);
    G<uint8_t>(addr) = v;
}
inline void Nop5(uintptr_t addr) {
    UnprotectMemory(addr, 5);
    std::memset(reinterpret_cast<void*>(addr), 0x90, 5);
}
inline int GameVersion() { return G<int>(0x1026E870); }   // 1 — US, 2 — EU

// SCM opcodes
constexpr uintptr_t kRequestModel = 0x100EC514;          // 0x0247 "i"
constexpr uintptr_t kLoadRequestedModels = 0x100EC528;   // 0x038B ""
constexpr uintptr_t kHasModelLoaded = 0x100EC550;        // 0x0248 "i"
constexpr uintptr_t kMarkModelNotNeeded = 0x100EC654;    // 0x0249 "i"
constexpr uintptr_t kSetTimeOfDay = 0x100EC53C;          // 0x00C0 "ii"
constexpr uintptr_t kDisableMarker = 0x100EC564;         // 0x0164 "i"
constexpr uintptr_t kSetMarkerColor = 0x100EC578;        // 0x0165 "ii"
constexpr uintptr_t kSetMarkerSize = 0x100EC5A0;         // 0x0168 "ii"
constexpr uintptr_t kCreateMarker = 0x100EC58C;          // 0x04CE "fffiv"
constexpr uintptr_t kDeleteCheckpoint = 0x100EC62C;      // 0x06D6 "i"
constexpr uintptr_t kCreateCheckpoint = 0x100EC618;      // 0x06D5 "ifffffffv"
constexpr uintptr_t kGetActiveInterior = 0x100EC668;     // 0x077E "v"
constexpr uintptr_t kAddScore = 0x100EC5F0;              // 0x0109 "ii"
}

// ---- control modes ----

// 0x1009FEC0: puts back the GTA code that Unk_1009FFE0 removed, after m_65 frames.
void CGame::Unk_1009FEC0() {
    if (F<int>(this, 0x61)) return;
    int& delay = F<int>(this, 0x65);
    if (delay) {
        if (delay > 0) --delay;
        return;
    }
    UnprotectMemory(0x541DF5, 5);
    std::memcpy(reinterpret_cast<void*>(0x541DF5), reinterpret_cast<void*>(samp::VA(0x10113918)), 5);
    UnprotectMemory(0x53F417, 5);
    if (GameVersion() == 1) std::memcpy(reinterpret_cast<void*>(0x53F417), reinterpret_cast<void*>(samp::VA(0x10113928)), 5);
    else std::memcpy(reinterpret_cast<void*>(0x53F417), reinterpret_cast<void*>(samp::VA(0x10113920)), 5);
    EnablePadInput();
    UnprotectMemory(0x53F421, 4);   // same as in the original: the address is 2 more than the one being written
    G<uint8_t>(0x53F41F) = 0x85;
    G<uint8_t>(0x53F420) = 0xC0;
    G<uint8_t>(0x53F421) = 0x0F;
    G<uint8_t>(0x53F422) = 0x8C;
    ResetPadAndCamera();
    samp::Cdecl<void>(0x541DD0);
    ResetPadAndCamera();
    PatchByte(0x6194A0, 0xE9);
    DeviceShowCursor(0);
    --delay;
}

// 0x1009FFE0: 0: give control back (after b ? 0 : 10 frames), 1: camera mouse only, 2/3: cursor, 4: pad off.
void CGame::Unk_1009FFE0(int mode, int b) {
    int& cur = F<int>(this, 0x61);
    switch (mode) {
    case 2:
        Nop5(0x541DF5);
        Unk_1009FE70();
        ResetPadAndCamera();
        samp::Cdecl<void>(0x541DD0);
        PatchByte(0x6194A0, 0xC3);
        DeviceShowCursor(1);
        cur = 2;
        break;
    case 1:
        if (cur == 1) return;
        Nop5(0x541DF5);
        cur = 1;
        break;
    case 3:
        if (cur == 3) return;
        Unk_1009FE70();
        ResetPadAndCamera();
        samp::Cdecl<void>(0x541DD0);
        PatchByte(0x6194A0, 0xC3);
        DeviceShowCursor(1);
        cur = 3;
        break;
    case 4:
        if (cur == 4) return;
        DisablePadInput();
        ResetPadAndCamera();
        samp::Cdecl<void>(0x541DD0);
        PatchByte(0x6194A0, 0xC3);
        cur = 4;
        break;
    case 0:
        if (!cur) return;
        F<int>(this, 0x65) = b ? 0 : 10;
        DeviceShowCursor(0);
        cur = 0;
        break;
    }
}

// 0x100A0180: allocates the game text buffer and checks the gta_sa.exe version.
void CGame::Unk_100A0180() {
    G<void*>(0x10150084) = samp::Cdecl<void*>(0x100C71BA, 1, 0x201);   // crt::Calloc
    samp::Cdecl<void>(0x100A6B60);
    samp::Cdecl<void>(0x1009C1C0);
    samp::Cdecl<void>(0x100A6B40);
    if (!samp::Cdecl<int>(0x100A9E80)) {
        MessageBoxA(nullptr, "I can't determine your GTA version.\r\nSA-MP only supports GTA:SA v1.0 USA/EU", "Version Error", MB_ICONEXCLAMATION);
        ExitProcess(1);
    }
}

// 0x100A01D0
void CGame::Unk_100A01D0() {
    samp::Cdecl<void>(0x100AA620);
    samp::Cdecl<void>(0x100A5BC0);
    samp::Cdecl<void>(0x100B1CC0);
    samp::Cdecl<void>(0x1009C7F0);
    G<int>(0x00C8D4C0) = 8;
    G<uint8_t>(0x00BA6831) = 1;
    G<uint8_t>(0x00BA67A4) = 0;
    G<uint8_t>(0x00BA677B) = 0;
}

// 0x100A0210
int CGame::Unk_100A0210() { return G<int>(0x00BA67A4) != 0; }
// 0x100A0220
int CGame::Unk_100A0220() { return G<uint8_t>(0x00BA6831) == 0; }

// ---- models ----

// 0x100A0230
void CGame::RequestModel(int model, int) { ScriptCommand(kRequestModel, model); }
// 0x100A0250
void CGame::LoadRequestedModels() { ScriptCommand(kLoadRequestedModels); }

// 0x100A0260: a model outside 0..20000 counts as loaded.
int CGame::IsModelLoaded(int model) {
    if (model > 20000 || model < 0) return 1;
    return ScriptCommand(kHasModelLoaded, model);
}

// 0x100A0290: negative ids are CDownloader models.
void CGame::ReleaseModel(int model, bool deletable) {
    if (model < 0) {
        auto* dl = samp::Var<void*>(samp::addr::pDownloader);
        if (dl && samp::Thiscall<bool>(0x1000CE10, dl, model) && !samp::Cdecl<bool>(0x100B34A0, model))
            samp::Thiscall<void>(0x1000CE90, samp::Var<void*>(samp::addr::pDownloader), model);
        return;
    }
    if (model >= 20000) return;
    if (deletable) {
        if (ScriptCommand(kHasModelLoaded, model)) samp::Cdecl<void>(0x4089A0, model);   // CStreaming::SetModelIsDeletable
        return;
    }
    if (ScriptCommand(kHasModelLoaded, model)) ScriptCommand(kMarkModelNotNeeded, model);
}

// 0x100A0320: loads right away (CStreaming::RequestModel + LoadAllRequestedModels).
int CGame::LoadModelNow(int model) {
    if (model > 20000 || model < 0 || ScriptCommand(kHasModelLoaded, model)) return 1;
    samp::Cdecl<void>(0x4087E0, model, 2);
    samp::Cdecl<void>(0x40EA10, 0);
    const uint8_t* info = reinterpret_cast<const uint8_t*>(0x8E4CC0 + model * 0x14);   // CStreaming::ms_aInfoForModel
    if (info[0x10] != 1) return 0;
    if (info[6] & 2) {
        samp::Cdecl<void>(0x409C10, model);
        samp::Cdecl<void>(0x409C70, model);
    }
    return 1;
}

// ---- time, weather ----

// 0x100A03A0
void CGame::SetWorldTime(int hour, int minute) {
    G<uint8_t>(0x00B70152) = static_cast<uint8_t>(minute);
    G<uint8_t>(0x00B70153) = static_cast<uint8_t>(hour);
    ScriptCommand(kSetTimeOfDay, hour, minute);
}

// 0x100A03D0
void CGame::GetWorldTime(uint8_t* hour, uint8_t* minute) {
    *minute = G<uint8_t>(0x00B70152);
    *hour = G<uint8_t>(0x00B70153);
}

// 0x100A03F0: byte at 0x52CF10: 0x56 makes the clock run, ret stops it.
void CGame::SetClockFrozen(int running) {
    UnprotectMemory(0x52CF10, 1);
    if (static_cast<uint8_t>(running)) {
        G<uint8_t>(0x52CF10) = 0x56;
        F<int>(this, 0x69) = 1;
    } else {
        G<uint8_t>(0x52CF10) = 0xC3;
        F<int>(this, 0x69) = 0;
    }
}

// 0x100A0430
void CGame::Unk_100A0430(int weather) {
    G<int>(0x00C81318) = weather;
    if (!F<int>(this, 0x69)) {
        G<int>(0x00C8131C) = weather;
        G<int>(0x00C81320) = weather;
    }
}
// 0x100A0450
int CGame::GetWeather() { return G<int>(0x00C81318); }
// 0x100A0460
uint8_t CGame::Unk_100A0460() { return G<uint8_t>(0x00BA6769); }
// 0x100A0480
int CGame::Unk_100A0480() { return G<uint8_t>(0x00BA6794) != 0; }
// 0x100A0490
void CGame::Unk_100A0490() { G<uint8_t>(0x00BA6794) = 1; }

// 0x100A04A0
void CGame::Unk_100A04A0(int v) {
    F<int>(this, 0x5D) = v;
    UnprotectMemory(0xC1704C, 4);
    G<int>(0x00C1704C) = 200;
}

// 0x100A04D0
void CGame::Unk_100A04D0() {
    samp::Cdecl<void>(0x4399D0);
    samp::Cdecl<void>(0x439940);
    PatchByte(0x55A070, 0xC3);
}

// 0x100A0500
void CGame::Unk_100A0500() { ScriptCommand(0x100EC640, 0); }                       // 0x06D7
// 0x100A0510
void CGame::Unk_100A0510(float x, float y) { ScriptCommand(0x100EC67C, D(x), D(y)); }   // 0x04E4
// 0x100A0540
void CGame::Unk_100A0540(const char* v) { ScriptCommand(0x100EC690, v); }          // 0x04ED
// 0x100A0560
int CGame::Unk_100A0560(const char* v) { return ScriptCommand(0x100EC6A4, v); }   // 0x04EE
// 0x100A0580
void CGame::Unk_100A0580(const char* v) {
    if (ScriptCommand(0x100EC6A4, v)) ScriptCommand(0x100EC6B8, v);                // 0x04EF
}
// 0x100A05B0
void CGame::Unk_100A05B0(int v) { G<uint8_t>(0x00BAA3FB) = v == 0; }

// 0x100A05D0: CMessages::AddBigMessage (styles below 200).
void CGame::DisplayGameText(const char* text, int time, int style) {
    if (style > 200) return;
    ScriptCommand(0x100EC6CC);   // 0x00BE clear_prints
    char* buf = G<char*>(0x10150084);
    *reinterpret_cast<int*>(buf) = 0;
    samp::Cdecl<void>(0x100C8030, G<char*>(0x10150084), text, 0x200);   // strncpy
    samp::Cdecl<void>(0x69F2B0, G<char*>(0x10150084), time, style);
}

// 0x100A0630
void CGame::Unk_100A0630() {
    int& cp = F<int>(this, 0x31);
    if (cp) {
        ScriptCommand(kDeleteCheckpoint, cp);
        cp = 0;
    }
    F<int>(this, 0x29) = 0;
}

// ---- markers ----

// 0x100A0660: radar marker (styles 0–3). Only a marker that isn't attached to anything has a color and size.
int CGame::CreateRadarMarkerIcon(int type, float x, float y, float z, int color, int style) {
    int handle = 0;
    uintptr_t cmd = kCreateMarker;
    if (style == 1) cmd = 0x100EC5C8;        // 0x02A8
    else if (style == 2) cmd = 0x100EC708;   // 0x0570
    else if (style == 3) cmd = 0x100EC5B4;   // 0x02A7
    ScriptCommand(cmd, D(x), D(y), D(z), type, &handle);
    if (!type) {
        ScriptCommand(kSetMarkerColor, handle, color);
        ScriptCommand(kSetMarkerSize, handle, color < 1004 ? 2 : 3);
    }
    return handle;
}

// 0x100A0790
void CGame::DisableMarker(int handle) { ScriptCommand(kDisableMarker, handle); }

// 0x100A07B0
uint8_t CGame::Unk_100A07B0() {
    int interior = 0;   // uninitialized in the original
    ScriptCommand(kGetActiveInterior, &interior);
    return static_cast<uint8_t>(interior);
}

// 0x100A07D0: draw distance (0x1011396C): 1250; 400 in an interior; otherwise 1250 − 2·z, but at least 700.
void CGame::Unk_100A07D0() {
    uint8_t* ped = samp::Cdecl<uint8_t*>(0x100B33D0);
    float& dist = G<float>(0x1011396C);
    if (!ped) {
        dist = 1250.0f;
        return;
    }
    int interior;
    ScriptCommand(kGetActiveInterior, &interior);
    if (static_cast<uint8_t>(interior)) {
        dist = 400.0f;
        return;
    }
    double z = F<float>(F<uint8_t*>(ped, 0x14), 0x38);
    double v = 1250.0f - (z + z);
    dist = static_cast<float>(v);
    if (v < 700.0f) dist = 700.0f;
}

// 0x100A0840
void CGame::Unk_100A0840(int v) { ScriptCommand(kAddScore, 0, v); }
// 0x100A0860
int CGame::GetLocalMoney() { return G<int>(0x00B7CE50); }

// ---- pickups ----

// 0x100A0AC0: a pickup (0x0213). An unknown model is replaced with 18631. *gtaId is the index in GTA's pickup pool.
int CGame::CreatePickup(int model, int type, float x, float y, float z, int* gtaId) {
    bool load = true;
    if (!samp::Stdcall<int>(0x100B3CE0, model)) model = 18631;
    else if (model > 20000 || model < 0) load = false;
    if (load && !ScriptCommand(kHasModelLoaded, model)) {
        ScriptCommand(kRequestModel, model);
        ScriptCommand(kLoadRequestedModels);
        while (model <= 20000 && !ScriptCommand(kHasModelLoaded, model)) Sleep(1);
    }
    int handle;
    ScriptCommand(0x100EC6E0, model, type, D(x), D(y), D(z), &handle);
    if (gtaId) *gtaId = (handle & 0xFFFF) * 32 / 32;
    return handle;
}

// 0x100A0BA0: a weapon pickup with ammo (0x032B, type 4).
int CGame::CreateWeaponPickup(int model, int ammo, float x, float y, float z) {
    if (model <= 20000 && model >= 0 && !ScriptCommand(kHasModelLoaded, model)) {
        ScriptCommand(kRequestModel, model);
        ScriptCommand(kLoadRequestedModels);
        while (!ScriptCommand(kHasModelLoaded, model)) Sleep(5);
    }
    int handle;
    ScriptCommand(0x100EC6F4, model, 4, ammo, D(x), D(y), D(z), &handle);
    return handle;
}

// 0x100A0C40: GTA function, depends on the exe version.
int CGame::Unk_100A0C40() {
    if (GameVersion() == 1) return samp::Cdecl<int>(0x7F9D50);
    if (GameVersion() == 2) return samp::Cdecl<int>(0x7F9D90);
    return 0;
}

// 0x100A0C80
void CGame::Unk_100A0C80() {
    G<uint8_t>(0x00BA67A5) = 1;
    G<uint8_t>(0x00BA67A6) = 1;
    samp::Cdecl<void>(0x53C550);
    samp::Cdecl<void>(0x561AA0);
    samp::Cdecl<void>(0x53C680);
    G<uint8_t>(0x00BA6831) = 1;
}

// 0x100A0CB0
int CGame::Unk_100A0CB0(int a, int b) { return samp::Cdecl<int>(0x743C60, a, b); }

// 0x100A0CD0
void CGame::SetGravity(float g) {
    UnprotectMemory(0x863984, 4);
    G<float>(0x863984) = g;
}
// 0x100A0CF0
void CGame::Unk_100A0CF0(int v) { G<uint8_t>(0x58DB60) = static_cast<uint8_t>(v); }
// 0x100A0D00
void CGame::Unk_100A0D00(int v) { G<uint16_t>(0xA44B68) = static_cast<uint16_t>(v); }

// 0x100A0D10
void CGame::DrawGangZone(float* zone, uint32_t color) {
    samp::Cdecl<void>(0x5853D0, zone, &color, static_cast<uint32_t>(G<uint8_t>(0x00BA67A4)));
}

// 0x100A0D30: "%02d:%02d" clock in the HUD (the format is written to 0x859A6C).
void CGame::Unk_100A0D30(int show) {
    const char fmt[10] = {'%', '0', '2', 'd', ':', '%', '0', '2', 'd', 0};
    UnprotectMemory(0x859A6C, 10);
    UnprotectMemory(0x52CF10, 1);
    if (static_cast<uint8_t>(show)) {
        G<uint8_t>(0x52CF10) = 0x56;
        F<int>(this, 0x69) = 1;
        std::memcpy(reinterpret_cast<void*>(0x859A6C), fmt, 10);
    } else {
        G<uint8_t>(0x52CF10) = 0xC3;
        F<int>(this, 0x69) = 0;
        std::memset(reinterpret_cast<void*>(0x859A6C), 0, 10);
    }
}

// 0x100A0DF0
void CGame::Unk_100A0DF0(int v) { ScriptCommand(0x100EC71C, static_cast<int>(static_cast<uint8_t>(v))); }   // 0x09BA

// 0x100A0E10
void CGame::Unk_100A0E10(int v) {
    UnprotectMemory(0xA4A474, 4);
    G<int>(0xA4A474) = static_cast<uint8_t>(v);
}

// 0x100A0E30: clears the word at +0x30 in every entry of GTA's pool 0x96A7D8 (stride 0x3C).
void CGame::Unk_100A0E30() {
    uint8_t* pool = G<uint8_t*>(0x96A7D8);
    uint8_t* base = *reinterpret_cast<uint8_t**>(pool);
    int n = F<int>(pool, 8);
    for (int i = 0; i < n; ++i) F<uint16_t>(base + i * 0x3C, 0x30) = 0;
}

// 0x100A0E80
void CGame::Unk_100A0E80(int v) { samp::Cdecl<void>(0x5B8700, v); }
// 0x100A0EA0
uint32_t CGame::GetStreamingMemUsed() { return G<uint32_t>(0x8E4CB4); }
// 0x100A0EB0
uint32_t CGame::GetStreamingMemTotal() { return G<uint32_t>(0x8A5A80); }

// 0x100A0EC0: loaded vehicle models (table 0x8E6C10, stride 0x14).
uint32_t CGame::GetLoadedVehicleModelCount() {
    uint32_t n = 0;
    for (uintptr_t p = 0x8E6C10; p != 0x8E7C8C; p += 0x14)
        if (G<int>(p)) ++n;
    return n;
}

// 0x100A1020
void CGame::Unk_100A1020(int v) {
    if (F<int>(this, 0x69)) return;
    G<int>(0x00B7CB84) = v & 0x3FFFFFFF;
    G<uint8_t>(0x101503F4) = 1;
}
// 0x100A1040
int CGame::Unk_100A1040() { return G<int>(0x00B7CB84); }
// 0x100A1050
int CGame::GetRwObjectCount() { return G<int>(0x00B71804); }
// 0x100A1450
void CGame::Unk_100A1450(int v) { samp::Cdecl<void>(0x5B4E60, v, 0); }
// 0x100A1470
void CGame::Unk_100A1470(int v) { samp::Cdecl<void>(0x5B4B40, v); }
// 0x100A1490
int CGame::Unk_100A1490() { return G<uint8_t>(0x00BA6818) != 0; }

// 0x100A14A0: writes "ret" at 0x60DC50 and "ret 8" at 0x60E530.
void CGame::Unk_100A14A0() {
    UnprotectMemory(0x60DC50, 1);
    UnprotectMemory(0x60E530, 3);
    G<uint8_t>(0x60DC50) = 0xC3;
    G<uint8_t>(0x60E530) = 0xC2;
    G<uint8_t>(0x60E531) = 0x08;
    G<uint8_t>(0x60E532) = 0x00;
}

// 0x100A1680
void CGame::Unk_100A1680(int v) {
    if (v) {
        G<uint8_t>(0x00BA6769) = 1;
        G<uint8_t>(0x00BAA3FB) = 0;
    } else {
        G<uint8_t>(0x00BA6769) = 0;
        G<uint8_t>(0x00BAA3FB) = 1;
    }
}

namespace {
// Recreates the checkpoint marker on the radar (size 3, color 1005).
void RecreateCheckpointMarker(int& marker, VECTOR& pos) {
    ScriptCommand(kDisableMarker, marker);
    marker = 0;
    int handle = 0;
    ScriptCommand(kCreateMarker, D(pos.X), D(pos.Y), D(pos.Z), 0, &handle);
    ScriptCommand(kSetMarkerColor, handle, 1005);
    ScriptCommand(kSetMarkerSize, handle, 3);
    marker = handle;
}
}

// 0x100A16B0: race checkpoint: position +0x35, next one +0x41, marker +0x51.
void CGame::SetRaceCheckpointMarker(VECTOR* pos, VECTOR* next) {
    F<VECTOR>(this, 0x35) = *pos;
    F<VECTOR>(this, 0x41) = *next;
    int& marker = F<int>(this, 0x51);
    if (marker) RecreateCheckpointMarker(marker, F<VECTOR>(this, 0x35));
}

// 0x100A1770: opcode 0x06D5: type +0x28, position +0x0C, next one +0x18, size +0x24, handle +0x31.
void CGame::CreateCheckpoint() {
    int& cp = F<int>(this, 0x31);
    if (cp) {
        ScriptCommand(kDeleteCheckpoint, cp);
        cp = 0;
    }
    F<int>(this, 0x29) = 0;
    const VECTOR& p = F<VECTOR>(this, 0x0C);
    const VECTOR& n = F<VECTOR>(this, 0x18);
    ScriptCommand(kCreateCheckpoint, static_cast<int>(F<uint8_t>(this, 0x28)), D(p.X), D(p.Y), D(p.Z), D(n.X), D(n.Y), D(n.Z),
                  D(F<float>(this, 0x24)), &cp);
    F<int>(this, 0x29) = 1;
}

// 0x100A1990: sets money to zero (0x0109 with −money).
void CGame::Unk_100A1990() {
    int money = G<int>(0x00B7CE50);
    if (money) ScriptCommand(kAddScore, 0, -money);
}

// 0x100A19D0
void CGame::SetCheckpoint(uint8_t type, VECTOR* pos, VECTOR* next, float size) {
    F<VECTOR>(this, 0x0C) = *pos;
    F<VECTOR>(this, 0x18) = *next;
    F<float>(this, 0x24) = size;
    F<uint8_t>(this, 0x28) = type;
    int& marker = F<int>(this, 0x2D);
    if (marker) RecreateCheckpointMarker(marker, F<VECTOR>(this, 0x0C));
    CreateCheckpoint();
}

// 0x100A1AE0: current radio station (0..12) or −1.
int CGame::GetRadioStation() {
    int v = G<uint8_t>(0x8CB6F8 + 0xE9);
    if (v < 0 || v > 12) return -1;
    return v;
}

// 0x100A1B10 / 0x100A1B30 — AudioEngine (0xB6BC90).
void CGame::Unk_100A1B10(int v) {
    samp::Thiscall<void>(0x507DC0, reinterpret_cast<void*>(0xB6BC90), v, 0);
    NoTailCall();
}
void CGame::Unk_100A1B30() {
    samp::Thiscall<void>(0x506F70, reinterpret_cast<void*>(0xB6BC90), 0, 0);
    NoTailCall();
}
// 0x100A1B50
float CGame::Unk_100A1B50() { return G<float>(0xB5FCC8); }

// ---- CAudio (+0 mission sound state, +4 flag) ----

// 0x100A1AA0: once the mission sound is loaded (0x03D0), play it (0x03D1).
void CAudio::Unk_100A1AA0() {
    int& state = F<int>(this, 0);
    if (state != 1) return;
    if (ScriptCommand(0x100EC9C8, state)) {
        ScriptCommand(0x100EC9DC, 1);
        state = 2;
    }
}

// 0x100A1B60 / 0x100A1B70 — AERadioTrackManager (0x8AC15C).
void CAudio::StopRadio() {
    samp::Thiscall<void>(0x4D6D60, reinterpret_cast<void*>(0x8AC15C));
    NoTailCall();
}
void CAudio::PlayRadioEvent(int v) {
    samp::Thiscall<void>(0x4D6D50, reinterpret_cast<void*>(0x8AC15C), v);
    NoTailCall();
}

// 0x100A1B90: 0: stop, 1: flag, <1000: radio event, <2000: sound at a point (0x018C), otherwise a mission sound (0x03CF/0x03D7).
void CAudio::PlaySound(int sound, float x, float y, float z) {
    int& state = F<int>(this, 0);
    if (!sound) {
        if (state) {
            ScriptCommand(0x100EC9F0, 1);
            state = 0;
        }
        StopRadio();
        F<uint8_t>(this, 4) = 0;
        return;
    }
    if (sound == 1) {
        F<uint8_t>(this, 4) = 1;
        return;
    }
    if (sound < 1000) {
        PlayRadioEvent(sound);
        return;
    }
    if (sound < 2000) {
        ScriptCommand(0x100EC9A0, D(x), D(y), D(z), sound);
        return;
    }
    ScriptCommand(0x100EC9F0, 1);
    ScriptCommand(0x100EC9B4, 1, sound);
    ScriptCommand(0x100ECA04, 1, D(x), D(y), D(z));
    state = 1;
}

// 0x100A1C70
uint8_t CAudio::Unk_100A1C70() { return F<uint8_t>(this, 4); }

void InjectGameWorldHooks() {
    RH_METHOD("CGame::Unk_1009FEC0",             0x1009FEC0, &CGame::Unk_1009FEC0);
    RH_METHOD("CGame::Unk_1009FFE0",             0x1009FFE0, &CGame::Unk_1009FFE0);
    RH_METHOD("CGame::Unk_100A0180",             0x100A0180, &CGame::Unk_100A0180);
    RH_METHOD("CGame::Unk_100A01D0",             0x100A01D0, &CGame::Unk_100A01D0);
    RH_METHOD("CGame::Unk_100A0210",             0x100A0210, &CGame::Unk_100A0210);
    RH_METHOD("CGame::Unk_100A0220",             0x100A0220, &CGame::Unk_100A0220);
    RH_METHOD("CGame::RequestModel",             0x100A0230, &CGame::RequestModel);
    RH_METHOD("CGame::LoadRequestedModels",      0x100A0250, &CGame::LoadRequestedModels);
    RH_METHOD("CGame::IsModelLoaded",            0x100A0260, &CGame::IsModelLoaded);
    RH_METHOD("CGame::ReleaseModel",             0x100A0290, &CGame::ReleaseModel);
    RH_METHOD("CGame::LoadModelNow",             0x100A0320, &CGame::LoadModelNow);
    RH_METHOD("CGame::SetWorldTime",             0x100A03A0, &CGame::SetWorldTime);
    RH_METHOD("CGame::GetWorldTime",             0x100A03D0, &CGame::GetWorldTime);
    RH_METHOD("CGame::SetClockFrozen",           0x100A03F0, &CGame::SetClockFrozen);
    RH_METHOD("CGame::Unk_100A0430",             0x100A0430, &CGame::Unk_100A0430);
    RH_METHOD("CGame::GetWeather",               0x100A0450, &CGame::GetWeather);
    RH_METHOD("CGame::Unk_100A0460",             0x100A0460, &CGame::Unk_100A0460);
    RH_METHOD("CGame::Unk_100A0480",             0x100A0480, &CGame::Unk_100A0480);
    RH_METHOD("CGame::Unk_100A0490",             0x100A0490, &CGame::Unk_100A0490);
    RH_METHOD("CGame::Unk_100A04A0",             0x100A04A0, &CGame::Unk_100A04A0);
    RH_METHOD("CGame::Unk_100A04D0",             0x100A04D0, &CGame::Unk_100A04D0);
    RH_METHOD("CGame::Unk_100A0500",             0x100A0500, &CGame::Unk_100A0500);
    RH_METHOD("CGame::Unk_100A0510",             0x100A0510, &CGame::Unk_100A0510);
    RH_METHOD("CGame::Unk_100A0540",             0x100A0540, &CGame::Unk_100A0540);
    RH_METHOD("CGame::Unk_100A0560",             0x100A0560, &CGame::Unk_100A0560);
    RH_METHOD("CGame::Unk_100A0580",             0x100A0580, &CGame::Unk_100A0580);
    RH_METHOD("CGame::Unk_100A05B0",             0x100A05B0, &CGame::Unk_100A05B0);
    RH_METHOD("CGame::DisplayGameText",          0x100A05D0, &CGame::DisplayGameText);
    RH_METHOD("CGame::Unk_100A0630",             0x100A0630, &CGame::Unk_100A0630);
    RH_METHOD("CGame::CreateRadarMarkerIcon",    0x100A0660, &CGame::CreateRadarMarkerIcon);
    RH_METHOD("CGame::DisableMarker",            0x100A0790, &CGame::DisableMarker);
    RH_METHOD("CGame::Unk_100A07B0",             0x100A07B0, &CGame::Unk_100A07B0);
    RH_METHOD("CGame::Unk_100A07D0",             0x100A07D0, &CGame::Unk_100A07D0);
    RH_METHOD("CGame::Unk_100A0840",             0x100A0840, &CGame::Unk_100A0840);
    RH_METHOD("CGame::GetLocalMoney",            0x100A0860, &CGame::GetLocalMoney);
    RH_METHOD("CGame::CreatePickup",             0x100A0AC0, &CGame::CreatePickup);
    RH_METHOD("CGame::CreateWeaponPickup",       0x100A0BA0, &CGame::CreateWeaponPickup);
    RH_METHOD("CGame::Unk_100A0C40",             0x100A0C40, &CGame::Unk_100A0C40);
    RH_METHOD("CGame::Unk_100A0C80",             0x100A0C80, &CGame::Unk_100A0C80);
    RH_METHOD("CGame::Unk_100A0CB0",             0x100A0CB0, &CGame::Unk_100A0CB0);
    RH_METHOD("CGame::SetGravity",               0x100A0CD0, &CGame::SetGravity);
    RH_METHOD("CGame::Unk_100A0CF0",             0x100A0CF0, &CGame::Unk_100A0CF0);
    RH_METHOD("CGame::Unk_100A0D00",             0x100A0D00, &CGame::Unk_100A0D00);
    RH_METHOD("CGame::DrawGangZone",             0x100A0D10, &CGame::DrawGangZone);
    RH_METHOD("CGame::Unk_100A0D30",             0x100A0D30, &CGame::Unk_100A0D30);
    RH_METHOD("CGame::Unk_100A0DF0",             0x100A0DF0, &CGame::Unk_100A0DF0);
    RH_METHOD("CGame::Unk_100A0E10",             0x100A0E10, &CGame::Unk_100A0E10);
    RH_METHOD("CGame::Unk_100A0E30",             0x100A0E30, &CGame::Unk_100A0E30);
    RH_METHOD("CGame::Unk_100A0E80",             0x100A0E80, &CGame::Unk_100A0E80);
    RH_METHOD("CGame::GetStreamingMemUsed",      0x100A0EA0, &CGame::GetStreamingMemUsed);
    RH_METHOD("CGame::GetStreamingMemTotal",     0x100A0EB0, &CGame::GetStreamingMemTotal);
    RH_METHOD("CGame::GetLoadedVehicleModelCount", 0x100A0EC0, &CGame::GetLoadedVehicleModelCount);
    RH_METHOD("CGame::Unk_100A1020",             0x100A1020, &CGame::Unk_100A1020);
    RH_METHOD("CGame::Unk_100A1040",             0x100A1040, &CGame::Unk_100A1040);
    RH_METHOD("CGame::GetRwObjectCount",         0x100A1050, &CGame::GetRwObjectCount);
    RH_METHOD("CGame::Unk_100A1450",             0x100A1450, &CGame::Unk_100A1450);
    RH_METHOD("CGame::Unk_100A1470",             0x100A1470, &CGame::Unk_100A1470);
    RH_METHOD("CGame::Unk_100A1490",             0x100A1490, &CGame::Unk_100A1490);
    RH_METHOD("CGame::Unk_100A14A0",             0x100A14A0, &CGame::Unk_100A14A0);
    RH_METHOD("CGame::Unk_100A1680",             0x100A1680, &CGame::Unk_100A1680);
    RH_METHOD("CGame::SetRaceCheckpointMarker",  0x100A16B0, &CGame::SetRaceCheckpointMarker);
    RH_METHOD("CGame::CreateCheckpoint",         0x100A1770, &CGame::CreateCheckpoint);
    RH_METHOD("CGame::Unk_100A1990",             0x100A1990, &CGame::Unk_100A1990);
    RH_METHOD("CGame::SetCheckpoint",            0x100A19D0, &CGame::SetCheckpoint);
    RH_METHOD("CGame::GetRadioStation",          0x100A1AE0, &CGame::GetRadioStation);
    RH_METHOD("CGame::Unk_100A1B10",             0x100A1B10, &CGame::Unk_100A1B10);
    RH_METHOD("CGame::Unk_100A1B30",             0x100A1B30, &CGame::Unk_100A1B30);
    RH_METHOD("CGame::Unk_100A1B50",             0x100A1B50, &CGame::Unk_100A1B50);
    RH_METHOD("CAudio::Unk_100A1AA0",            0x100A1AA0, &CAudio::Unk_100A1AA0);
    RH_METHOD("CAudio::StopRadio",               0x100A1B60, &CAudio::StopRadio);
    RH_METHOD("CAudio::PlayRadioEvent",          0x100A1B70, &CAudio::PlayRadioEvent);
    RH_METHOD("CAudio::PlaySound",               0x100A1B90, &CAudio::PlaySound);
    RH_METHOD("CAudio::Unk_100A1C70",            0x100A1C70, &CAudio::Unk_100A1C70);
}
