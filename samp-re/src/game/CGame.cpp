// CGame (first block, 0x1009F850–0x1009FEB6): constructor, ped slots, creating peds/vehicles/objects,
// FPS limiter, ground height, DirectInput mouse, turning pad control off.
#include "CGame.h"
#include "GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../raknet/RakClient.h"
#include <cstring>

namespace {
inline int* PedSlots() { return reinterpret_cast<int*>(samp::VA(0x10150090)); }   // 210 GTA ped slots, 1 means used
constexpr int kPedSlotFirst = 2;
constexpr int kPedSlotEnd = 0xD2;
inline void ScalarDelete(void* obj) {
    auto vt = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void*(__thiscall*)(void*, int)>(vt[0])(obj, 1);
}
inline void** MouseDevice() { return reinterpret_cast<void**>(0x00C8CFA4); }    // GTA's IDirectInputDevice8 for the mouse
inline void*& SavedMouseDevice() { return *reinterpret_cast<void**>(samp::VA(0x101503F0)); }
inline HWND& SavedWindow() { return *reinterpret_cast<HWND*>(samp::VA(0x10150088)); }
inline HWND GameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }
// The original does call + ret. Without this MSVC makes a tail jmp.
inline void NoTailCall() { volatile int keep = 0; (void)keep; }
template <typename R, size_t Off, typename... A> R ComCall(void* obj, A... a) {
    auto vt = *reinterpret_cast<void***>(obj);
    return reinterpret_cast<R(__stdcall*)(void*, A...)>(vt[Off / 4])(obj, a...);
}
}

// 0x1009F860
CAudio* CAudio::Construct() {
    m_nState = 0;
    m_bPlaying = 0;
    return this;
}

// 0x1009F870
CGame* CGame::ConstructImpl() {
    void* audio = samp::crt::New(5);
    if (audio) static_cast<CAudio*>(audio)->Construct();
    m_pAudio = static_cast<CAudio*>(audio);
    void* camera = samp::crt::New(8);
    if (camera) static_cast<CCamera*>(camera)->Construct();
    m_pCamera = static_cast<CCamera*>(camera);
    m_pPlayerPed = nullptr;
    m_bCheckpointEnabled = 0;
    m_bRaceCheckpointEnabled = 0;
    m_nRaceCheckpoint = 0;
    m_nCursorMode = 0;
    m_nControlDelay = 0;
    m_bClockFrozen = 0;
    m_byteUnk6D = 0;
    std::memset(PedSlots(), 0, kPedSlotEnd * sizeof(int));
    std::memset(m_bVehicleModelLoaded, 0, sizeof(m_bVehicleModelLoaded));
    m_nUnk55 = 0;
    m_bHeadMove = 1;
    m_nFpsLimit = 90;
    return this;
}

namespace {
// 0x1009F900: a 0..4 counter, one step every 30 ms, written to GTA's byte 0xB7356E.
void __cdecl CycleUnkCounter() {
    auto& last = *reinterpret_cast<uint32_t*>(samp::VA(0x101503DC));
    auto& counter = *reinterpret_cast<uint8_t*>(samp::VA(0x101503D8));
    uint32_t now = raknet::orig::GetTime();
    if (!last) {
        last = now;
        return;
    }
    if (static_cast<int>(now - last) > 30) {
        if (++counter == 5) counter = 0;
        last = now;
    }
    *reinterpret_cast<uint8_t*>(0x00B7356E) = counter;
}
}

// 0x1009F950
void CGame::Unk_1009F950(float timeStep) {
    uint32_t bits;
    std::memcpy(&bits, &timeStep, 4);
    *reinterpret_cast<uint32_t*>(0x00B7CB5C) = bits;   // CTimer::ms_fTimeStep
    *reinterpret_cast<uint32_t*>(0x00B7CB58) = bits;   // CTimer::ms_fTimeStepNonClipped
    *reinterpret_cast<float*>(samp::VA(0x10116700)) = static_cast<float>(static_cast<double>(timeStep) * 3.0f);
}

// 0x1009F980
void CGame::LimitFps(int elapsed, int fps) {
    if (!elapsed || !fps) return;
    int frame = 1000 / fps;
    if (elapsed < frame) Sleep(frame - elapsed - 1);
}

// 0x1009F9B0
uint8_t CGame::FindFreePedSlot() {
    for (int i = kPedSlotFirst; i < kPedSlotEnd; ++i)
        if (PedSlots()[i] != 1) return static_cast<uint8_t>(i);
    return 0;
}

// 0x1009F9E0
uint8_t CGame::Unk_1009F9E0() {
    uint8_t n = 0;
    for (int i = kPedSlotFirst; i < kPedSlotFirst + 0xD0; ++i)
        if (PedSlots()[i] == 1) ++n;
    return n;
}

// 0x1009FA00: a ped in a free slot (2..209). The slot is marked only if GTA really created the ped.
CPlayerPed* CGame::NewPlayer(int skin, float x, float y, float z, float rot, int, int isNPC) {
    uint8_t slot = FindFreePedSlot();
    if (!slot) return nullptr;
    CPlayerPed* ped = nullptr;
    if (void* mem = samp::crt::New(0x32D))
        ped = static_cast<CPlayerPed*>(mem)->ConstructRemote(slot, skin, x, y, z, rot);
    if (ped && ped->m_pPed) {
        PedSlots()[slot] = 1;
        game::orig::SetSlotValue_B908(static_cast<int>(slot), isNPC ? 1 : 0);
    }
    return ped;
}

// 0x1009FB00
int CGame::RemovePlayer(CPlayerPed* ped) {
    if (!ped) return 0;
    uint8_t slot = ped->m_bytePlayerNumber;
    ScalarDelete(ped);
    PedSlots()[slot] = 0;
    return 1;
}

// 0x1009FB40: a vehicle; the model's flag from m_bVehicleModelLoaded goes to the constructor.
CVehicle* CGame::NewVehicle(int model, float x, float y, float z, float rot, uint8_t siren) {
    int flag = m_bVehicleModelLoaded[model - 400] ? 1 : 0;
    void* mem = samp::crt::New(0xB8);
    CVehicle* v = mem ? static_cast<CVehicle*>(mem)->Construct(model, x, y, z, rot, flag, static_cast<int>(siren)) : nullptr;
    if (!v) return nullptr;   // no check in the original (reads [0+0x4C])
    return v->m_pVehicle ? v : nullptr;
}

// 0x1009FBD0
void CGame::Unk_1009FBD0(const char* name) {
    if (!name || !*name || std::strlen(name) > 8) return;
    gamehooks::orig::SetString113950(name);
}

// 0x1009FC00
int CGame::DeleteObject(CEntity* obj) {
    if (!obj) return 0;
    ScalarDelete(obj);
    return 1;
}

// 0x1009FC20
CObject* CGame::NewObjectImpl(int model, float x, float y, float z, VECTOR rot, float drawDist, int a, int b) {
    void* mem = samp::crt::New(0x119C);
    if (!mem) return nullptr;
    return static_cast<CObject*>(mem)->Construct(model, x, y, z, rot, drawDist, 0, static_cast<uint8_t>(a), static_cast<uint8_t>(b));
}

// 0x1009FCD0
int CGame::IsKeyPressed(int key) {
    return reinterpret_cast<uint16_t*>(game::orig::GetPadState())[key] != 0;
}

// 0x1009FCF0: opcode 0x02CE get_ground_z_for_3d_coord.
float CGame::FindGroundZForCoordImpl(float x, float y, float z) {
    float out = z;
    game::orig::ScriptCommand(0x100EC604, static_cast<double>(x), static_cast<double>(y), static_cast<double>(z), &out);
    return out;
}

// 0x1009FD30
void CGame::ReleaseMouse() {
    void* dev = *MouseDevice();
    SavedMouseDevice() = dev;
    if (!dev) return;
    ComCall<unsigned long, 0x08>(dev);   // Release
    *MouseDevice() = nullptr;
}

// 0x1009FD50
void CGame::AcquireMouse() {
    void* dev = *MouseDevice();
    SavedMouseDevice() = dev;
    SavedWindow() = GameWindow();
    if (!dev || !SavedWindow()) return;
    ComCall<long, 0x20>(dev);                                                   // Unacquire
    ComCall<long, 0x34>(SavedMouseDevice(), SavedWindow(), 6u);                 // SetCooperativeLevel(NONEXCLUSIVE|FOREGROUND)
    ComCall<long, 0x1C>(SavedMouseDevice());                                    // Acquire
}

// 0x1009FDA0
void CGame::Unk_1009FDA0() {
    *reinterpret_cast<int*>(0x00B73424) = 0;
    *reinterpret_cast<int*>(0x00B73428) = 0;
    samp::Cdecl<void>(0x541BD0);
    NoTailCall();
}

// 0x1009FDC0
void CGame::Unk_1009FDC0() {
    samp::Cdecl<void>(0x541DD0);
    NoTailCall();
}

// 0x1009FDD0: makes GTA's pad reading code read zeros from 0x10150080.
void CGame::DisablePadInput() {
    auto* pad = reinterpret_cast<int*>(0x00B7340C);
    pad[0] = 0;
    pad[1] = 0;
    pad[2] = 0;
    game::orig::UnprotectMemory(0x53F47A, 4);
    game::orig::UnprotectMemory(0x53F49A, 4);
    game::orig::UnprotectMemory(0x53F4B3, 4);
    *reinterpret_cast<uint32_t*>(0x53F47A) = samp::VA(0x10150080);
    *reinterpret_cast<uint32_t*>(0x53F49A) = samp::VA(0x10150080);
    *reinterpret_cast<uint32_t*>(0x53F4B3) = samp::VA(0x10150080);
}

// 0x1009FE20
void CGame::EnablePadInput() {
    game::orig::UnprotectMemory(0x53F47A, 4);
    game::orig::UnprotectMemory(0x53F49A, 4);
    game::orig::UnprotectMemory(0x53F4B3, 4);
    *reinterpret_cast<uint32_t*>(0x53F47A) = 0xB73410;
    *reinterpret_cast<uint32_t*>(0x53F49A) = 0xB73414;
    *reinterpret_cast<uint32_t*>(0x53F4B3) = 0xB7340C;
}

// 0x1009FE70: five NOPs at 0x53F417, then "xor eax, eax; jz" at 0x53F41F.
void CGame::Unk_1009FE70() {
    game::orig::UnprotectMemory(0x53F417, 5);
    std::memset(reinterpret_cast<void*>(0x53F417), 0x90, 5);
    game::orig::UnprotectMemory(0x53F41F, 4);
    auto* p = reinterpret_cast<uint8_t*>(0x53F41F);
    p[0] = 0x33;
    p[1] = 0xC0;
    p[2] = 0x0F;
    p[3] = 0x84;
}

void InjectGameHooks() {
    RH_METHOD("CAudio::CAudio",            0x1009F860, &CAudio::Construct);
    RH_METHOD("CGame::CGame",              0x1009F870, &CGame::ConstructImpl);
    RH_FN("game::CycleUnkCounter",         0x1009F900, &CycleUnkCounter);
    RH_METHOD("CGame::Unk_1009F950",       0x1009F950, &CGame::Unk_1009F950);
    RH_METHOD("CGame::LimitFps",           0x1009F980, &CGame::LimitFps);
    RH_METHOD("CGame::FindFreePedSlot",    0x1009F9B0, &CGame::FindFreePedSlot);
    RH_METHOD("CGame::Unk_1009F9E0",       0x1009F9E0, &CGame::Unk_1009F9E0);
    RH_METHOD("CGame::NewPlayer",          0x1009FA00, &CGame::NewPlayer);
    RH_METHOD("CGame::RemovePlayer",       0x1009FB00, &CGame::RemovePlayer);
    RH_METHOD("CGame::NewVehicle",         0x1009FB40, &CGame::NewVehicle);
    RH_METHOD("CGame::Unk_1009FBD0",       0x1009FBD0, &CGame::Unk_1009FBD0);
    RH_METHOD("CGame::DeleteObject",       0x1009FC00, &CGame::DeleteObject);
    RH_METHOD("CGame::NewObject",          0x1009FC20, &CGame::NewObjectImpl);
    RH_METHOD("CGame::IsKeyPressed",       0x1009FCD0, &CGame::IsKeyPressed);
    RH_METHOD("CGame::FindGroundZForCoord",0x1009FCF0, &CGame::FindGroundZForCoordImpl);
    RH_METHOD("CGame::ReleaseMouse",       0x1009FD30, &CGame::ReleaseMouse);
    RH_METHOD("CGame::AcquireMouse",       0x1009FD50, &CGame::AcquireMouse);
    RH_METHOD("CGame::Unk_1009FDA0",       0x1009FDA0, &CGame::Unk_1009FDA0);
    RH_METHOD("CGame::Unk_1009FDC0",       0x1009FDC0, &CGame::Unk_1009FDC0);
    RH_METHOD("CGame::DisablePadInput",    0x1009FDD0, &CGame::DisablePadInput);
    RH_METHOD("CGame::EnablePadInput",     0x1009FE20, &CGame::EnablePadInput);
    RH_METHOD("CGame::Unk_1009FE70",       0x1009FE70, &CGame::Unk_1009FE70);
}
