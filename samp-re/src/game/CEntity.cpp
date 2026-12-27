// CEntity: SA-MP's wrapper around a GTA entity (gta_sa.exe's CEntity/CPhysical, pointer at this+0x40).
// Many methods in the original use inline assembly (mov edx, GTA address; call edx). Here they are
// plain calls to gta_sa.exe functions by absolute address.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CNetGame.h"
#include "../net/CLocalPlayer.h"
#include "../net/Pools.h"
#include <cmath>
#include <cstring>

namespace {
constexpr uintptr_t kPlaceableVtbl = 0x863C40;   // the CPlaceable vtable means the entity is already destroyed
constexpr float kFarAway = 100000.0f;            // 0x100EC4F4

inline uint8_t* Gta(const CEntity* e) { return *reinterpret_cast<uint8_t* const*>(reinterpret_cast<const uint8_t*>(e) + 0x40); }
inline bool Valid(const uint8_t* g) { return g && *reinterpret_cast<const uintptr_t*>(g) != kPlaceableVtbl; }
template <typename T> inline T& F(uint8_t* p, size_t off) { return *reinterpret_cast<T*>(p + off); }
inline float* GtaMatrix(uint8_t* g) { return F<float*>(g, 0x14); }   // CMatrix (RwMatrix + flags)
inline void*& GtaRwObject(uint8_t* g) { return F<void*>(g, 0x18); }
inline uint32_t& GtaFlags(uint8_t* g) { return F<uint32_t>(g, 0x1C); }
inline uint16_t& GtaModel(uint8_t* g) { return F<uint16_t>(g, 0x22); }
inline uint32_t& GtaPhysFlags(uint8_t* g) { return F<uint32_t>(g, 0x40); }
inline VECTOR& GtaMoveSpeed(uint8_t* g) { return F<VECTOR>(g, 0x44); }
inline VECTOR& GtaTurnSpeed(uint8_t* g) { return F<VECTOR>(g, 0x50); }
inline void* GtaInWorld(uint8_t* g) { return F<void*>(g, 0xB4); }
inline const VECTOR& LocalPedPos() { return *reinterpret_cast<const VECTOR*>(0x00B6F9CC); }
inline float TimeStep() { return *reinterpret_cast<const float*>(0x00B7CB5C); }   // CTimer::ms_fTimeStep
template <typename R = void, size_t Off, typename... A> R GtaVCall(uint8_t* g, A... a) {
    auto vt = *reinterpret_cast<void***>(g);
    return reinterpret_cast<R(__thiscall*)(void*, A...)>(vt[Off / 4])(g, a...);
}

// gta_sa.exe functions and samp.dll wrappers.
inline void WorldAdd(void* g)    { samp::Stdcall<void>(0x100B3290, g); }   // CWorld::Add
inline void WorldRemove(void* g) { samp::Stdcall<void>(0x100B32B0, g); }   // CWorld::Remove
inline void* GetModelInfoChecked(int model) { return samp::Stdcall<void*>(0x100B3D10, model); }
inline int Unk_100B0B80(void* mi) { return samp::Cdecl<int>(0x100B0B80, mi); }
inline float GetModelColRadius(int model) { return samp::Cdecl<float>(0x100B5AD0, model); }
inline bool ProcessLineOfSight1(void* a, void* b, void* g) { return samp::Stdcall<bool>(0x100B5CA0, a, b, g); }
inline bool ProcessLineOfSight2(void* a, void* b, void* g) { return samp::Stdcall<bool>(0x100B5CC0, a, b, g); }
inline void MatrixComponentToAngle(float* m, int i, float* out) { samp::Cdecl<void>(0x100B4FA0, m, i, out); }

void SetMoveSpeedRaw(uint8_t* g, const VECTOR& v) { GtaMoveSpeed(g) = v; }
}

// 0x1009E400: a copy of the GTA matrix (without the flags and padding fields).
void CEntity::GetMatrix(MATRIX4X4* m) {
    uint8_t* g = Gta(this);
    if (!g || !GtaMatrix(g)) return;
    const float* src = GtaMatrix(g);
    m->right = {src[0], src[1], src[2]};
    m->up = {src[4], src[5], src[6]};
    m->at = {src[8], src[9], src[10]};
    m->pos = {src[12], src[13], src[14]};
}

// 0x1009E4B0
void CEntity::SetMatrix(MATRIX4X4 m) {
    uint8_t* g = Gta(this);
    if (!g || !GtaMatrix(g)) return;
    float* dst = GtaMatrix(g);
    dst[0] = m.right.X; dst[1] = m.right.Y; dst[2] = m.right.Z;
    dst[4] = m.up.X;    dst[5] = m.up.Y;    dst[6] = m.up.Z;
    dst[8] = m.at.X;    dst[9] = m.at.Y;    dst[10] = m.at.Z;
    dst[12] = m.pos.X;  dst[13] = m.pos.Y;  dst[14] = m.pos.Z;
}

// 0x1009E570 — CMatrix::UpdateRW + CEntity::UpdateRwFrame.
void CEntity::UpdateRwFrame() {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return;
    void* rw = GtaRwObject(g);
    float* matrix = GtaMatrix(g);
    if (!rw || !matrix) return;
    uint8_t* frame = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(rw) + 4);
    samp::Thiscall<void>(0x59AD70, matrix, frame + 0x10);
    samp::Thiscall<void>(0x532B00, g);
}

// 0x1009E5D0
void CEntity::GetMoveSpeedVector(VECTOR* v) { *v = GtaMoveSpeed(Gta(this)); }
// 0x1009E600
void CEntity::SetMoveSpeedVector(VECTOR v) { GtaMoveSpeed(Gta(this)) = v; }
// 0x1009E720
void CEntity::GetTurnSpeedVector(VECTOR* v) { *v = GtaTurnSpeed(Gta(this)); }
// 0x1009E750
void CEntity::SetTurnSpeedVector(VECTOR v) { GtaTurnSpeed(Gta(this)) = v; }

// 0x1009E780
void CEntity::Unk_1009E780() {
    if (uint8_t* g = Gta(this)) samp::Thiscall<void>(0x542E20, g);
}

// 0x1009E7A0: GTA's result comes back in eax (as in the original's inline assembly).
float CEntity::Unk_1009E7A0() {
    uint8_t* g = Gta(this);
    if (!g) return 0.0f;
    uint32_t bits = samp::Thiscall<uint32_t>(0x536BE0, g);
    float f;
    std::memcpy(&f, &bits, 4);
    return f;
}

// 0x1009E7E0
void CEntity::Unk_1009E7E0(VECTOR* out) {
    if (uint8_t* g = Gta(this)) samp::Thiscall<void>(0x534250, g, out);
}

// 0x1009E810
void CEntity::Unk_1009E810(void* arg) {
    if (uint8_t* g = Gta(this)) samp::Thiscall<void>(0x534120, g, arg);
}

// 0x1009E840: changes the model, waiting up to 200 ms if it isn't loaded.
int CEntity::SetModelIndex(int model) {
    if (!Gta(this)) return 0;
    CGame* game = samp::pGame();
    int loaded = 0;
    if (!game->IsModelLoaded(model) && !GetModelInfoChecked(model)) {
        samp::Thiscall<void>(0x100A0230, game, model, 2);   // CGame::RequestModel
        samp::Thiscall<void>(0x100A0250, game);             // CGame::LoadRequestedModels
        if (!game->IsModelLoaded(model)) {
            int tries = 0;
            do {
                Sleep(1);
                if (++tries > 200) {
                    if (void* chat = samp::Var<void*>(samp::addr::pChat))
                        samp::Cdecl<void>(0x10067970, chat, "Warning: Model %u wouldn't load in time!", model);
                    return 0;
                }
            } while (!game->IsModelLoaded(model));
        }
        loaded = 1;
    }
    uint8_t* g = Gta(this);
    GtaVCall<void, 0x20>(g);                 // DeleteRwObject
    GtaModel(g) = static_cast<uint16_t>(model);
    GtaVCall<void, 0x14>(g, model);          // SetModelIndex
    return loaded;
}

// 0x1009E920
int CEntity::GetModelIndex() { return GtaModel(Gta(this)); }

// 0x1009E930: trains and trams are moved with opcode 0x07C7.
void CEntity::Teleport(float x, float y, float z) {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return;
    uint16_t model = GtaModel(g);
    if (model == 538 || model == 537 || model == 449) {
        game::orig::ScriptCommand(0x100EC4B4, GtaHandle(), static_cast<double>(x), static_cast<double>(y), static_cast<double>(z));
        return;
    }
    GtaVCall<void, 0x38>(g, x, y, z, 0);     // CPlaceable::SetPosn / Teleport
}

namespace {
// The "viewer" matrix: the camera if the local player is in a vehicle or spectating, otherwise the player's ped.
void GetViewerMatrix(CPlayerPed* ped, MATRIX4X4* out) {
    if (CNetGame* ng = samp::pNetGame()) {
        uint8_t* lp = reinterpret_cast<uint8_t*>(ng->m_pPools->m_pPlayer->m_pLocalPlayer);
        if (lp && (*reinterpret_cast<int*>(lp + 0x108) || *reinterpret_cast<int*>(lp + 0x1D0))) {
            samp::pGame()->m_pCamera->GetMatrix(out);
            return;
        }
    }
    ped->GetMatrix(out);
}
}

// 0x1009E9B0
double CEntity::GetDistanceFromCamera() {
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    if (!ped) return kFarAway;
    MATRIX4X4 a, b;
    GetMatrix(&a);
    GetViewerMatrix(ped, &b);
    double dz = static_cast<double>(a.pos.Z) - b.pos.Z;
    double dy = static_cast<double>(a.pos.Y) - b.pos.Y;
    double dx = static_cast<double>(a.pos.X) - b.pos.X;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x1009EA80
double CEntity::GetDistanceFromLocalPlayerPed() {
    if (!Valid(Gta(this))) return kFarAway;
    MATRIX4X4 m;
    GetMatrix(&m);
    const VECTOR& p = LocalPedPos();
    double dz = static_cast<double>(m.pos.Z) - p.Z;
    double dy = static_cast<double>(m.pos.Y) - p.Y;
    double dx = static_cast<double>(m.pos.X) - p.X;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x1009EAE0
double CEntity::GetDistance2DFromCamera() {
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    if (!ped) return kFarAway;
    MATRIX4X4 a, b;
    GetMatrix(&a);
    GetViewerMatrix(ped, &b);
    double dy = static_cast<double>(a.pos.Y) - b.pos.Y;
    double dx = static_cast<double>(a.pos.X) - b.pos.X;
    return std::sqrt(dx * dx + dy * dy);
}

// 0x1009EBA0
double CEntity::GetDistanceFromPoint(float x, float y, float z) {
    MATRIX4X4 m;
    GetMatrix(&m);
    double dz = static_cast<double>(m.pos.Z) - z;
    double dy = static_cast<double>(m.pos.Y) - y;
    double dx = static_cast<double>(m.pos.X) - x;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x1009EBF0: adds the entity to the world with zero speed and puts it back in its place.
void CEntity::AddToWorld() {
    uint8_t* g = Gta(this);
    if (!Valid(g) || GtaInWorld(g)) return;
    GtaMoveSpeed(Gta(this)) = {0, 0, 0};
    GtaTurnSpeed(Gta(this)) = {0, 0, 0};
    WorldAdd(Gta(this));
    MATRIX4X4 m;
    GetMatrix(&m);
    Teleport(m.pos.X, m.pos.Y, m.pos.Z);
}

// 0x1009ECC0
int CEntity::Unk_1009ECC0() {
    uint8_t* g = Gta(this);
    return Valid(g) && GtaInWorld(g) ? 1 : 0;
}

// 0x1009ECF0
void CEntity::RemoveFromWorld() {
    uint8_t* g = Gta(this);
    if (Valid(g) && GtaInWorld(g)) WorldRemove(g);
}

// 0x1009ED10: outside the world bounds: push it back in (speed ±0.2, up 0.1) and lift it by 0.04.
int CEntity::EnforceWorldBoundries(float maxX, float minX, float maxY, float minY) {
    uint8_t* g = Gta(this);
    if (!g) return 0;
    MATRIX4X4 m;
    GetMatrix(&m);
    VECTOR v = GtaMoveSpeed(Gta(this));
    if (m.pos.X > maxX) {
        if (v.X != 0.0f) { v.X = -0.2f; v.Z = 0.1f; }
        SetMoveSpeedRaw(Gta(this), v);
    } else if (m.pos.X < minX) {
        if (v.X != 0.0f) { v.X = 0.2f; v.Z = 0.1f; }
        SetMoveSpeedRaw(Gta(this), v);
    } else if (m.pos.Y > maxY) {
        if (v.Y != 0.0f) { v.Y = -0.2f; v.Z = 0.1f; }
        SetMoveSpeedRaw(Gta(this), v);
    } else if (m.pos.Y < minY) {
        if (v.Y != 0.0f) { v.Y = 0.2f; v.Z = 0.1f; }
        SetMoveSpeedVector(v);
    } else {
        return 0;
    }
    m.pos.Z = static_cast<float>(static_cast<double>(m.pos.Z) + 0.04f);
    SetMatrix(m);
    return 1;
}

// 0x1009EEB0
int CEntity::IsOutsideBounds(float maxX, float minX, float maxY, float minY) {
    if (!Gta(this)) return 0;
    MATRIX4X4 m;
    GetMatrix(&m);
    if (m.pos.X > maxX || m.pos.X < minX || m.pos.Y > maxY || m.pos.Y < minY) return 1;
    return 0;
}

// 0x1009EF20 — bUsesCollision.
void CEntity::SetUsesCollision(int v) {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return;
    if (v) GtaFlags(g) |= 1;
    else GtaFlags(g) &= ~1u;
}

// 0x1009EF50
int CEntity::Unk_1009EF50() {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return 1;
    return GtaFlags(g) & 1;
}

// 0x1009EF70
void CEntity::SetVisible(int v) {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return;
    if (v) GtaFlags(g) &= 0x7FFFFFFD;
    else GtaFlags(g) |= 0x80000002;
}

// 0x1009EFB0
void CEntity::SetFlag40000(int v) {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return;
    if (v) {
        GtaFlags(g) |= 0x40000;
    } else {
        GtaFlags(g) &= ~0x40000u;
        auto vt = *reinterpret_cast<void***>(this);
        reinterpret_cast<void(__thiscall*)(CEntity*)>(vt[1])(this);
    }
}

// 0x1009EFF0
void CEntity::SetFlags80400() {
    uint8_t* g = Gta(this);
    if (Valid(g)) GtaFlags(g) |= 0x80400;
}

// 0x1009F010
void CEntity::SetFlag80000000() {
    uint8_t* g = Gta(this);
    if (Valid(g)) GtaFlags(g) |= 0x80000000;
}

// 0x1009F030
void CEntity::SetPhysicalFlag2000(int clear) {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return;
    if (!clear) GtaPhysFlags(g) |= 0x2000;
    else GtaPhysFlags(g) &= ~0x2000u;
}

// 0x1009F070
void CEntity::ClearPhysicalFlag8() {
    if (uint8_t* g = Gta(this)) GtaPhysFlags(g) &= ~8u;
}

// 0x1009F080
void CEntity::Unk_1009F080(int v) {
    uint8_t* g = Gta(this);
    if (!g || !GtaRwObject(g) || !Valid(g)) return;
    samp::Cdecl<void>(0x732B00, GtaRwObject(g), v);
}

// 0x1009F0C0
int CEntity::Unk_1009F0C0() {
    uint8_t* g = Gta(this);
    if (!g || !GtaRwObject(g) || !Valid(g)) return 0;
    return *reinterpret_cast<int*>(static_cast<uint8_t*>(GtaRwObject(g)) + 0x38);
}

// 0x1009F1E0: Euler angles of the GTA matrix in degrees (sign flipped).
void CEntity::GetEulerRotation(float* x, float* y, float* z) {
    uint8_t* g = Gta(this);
    if (!g) return;
    if (float* matrix = GtaMatrix(g)) samp::Thiscall<void>(0x59A840, matrix, x, y, z, 0x15);   // CMatrix::ConvertToEulerAngles
    *x = static_cast<float>(static_cast<double>(*x) * 57.2957763671875f * -1.0f);
    *y = static_cast<float>(static_cast<double>(*y) * 57.2957763671875f * -1.0f);
    *z = static_cast<float>(static_cast<double>(*z) * 57.2957763671875f * -1.0f);
}

// 0x1009F250
void CEntity::Unk_1009F250(float* a, float* b, float* c) {
    uint8_t* g = Gta(this);
    if (!g) return;
    float* matrix = GtaMatrix(g);
    if (!matrix) return;
    float t = 0.0f;
    MatrixComponentToAngle(matrix, 0, &t);
    *a = t;
    MatrixComponentToAngle(matrix, 1, &t);
    *b = t;
    MatrixComponentToAngle(matrix, 2, &t);
    *c = t;
}

// 0x1009F2C0
void CEntity::Unk_1009F2C0(int a, int b, int c, int d, int e, int f) {
    if (uint8_t* g = Gta(this)) samp::Thiscall<void>(0x542A50, g, a, b, c, d, e, f);
}

// 0x1009F2F0
void CEntity::Unk_1009F2F0(int v) {
    if (uint8_t* g = Gta(this)) samp::Thiscall<void>(0x4F6420, g + 0x138, v, 0);
}

// 0x1009F320
int CEntity::Unk_1009F320() {
    uint8_t* g = Gta(this);
    if (!g) return -1;
    void* mi = GetModelInfoChecked(GtaModel(g));
    if (!mi) return -1;
    return Unk_100B0B80(mi);
}

// 0x1009F350
void* CEntity::GetRwObject() {
    uint8_t* g = Gta(this);
    return g ? GtaRwObject(g) : nullptr;
}

// 0x1009F410
void CEntity::DestroyRwObject() {
    uint8_t* g = Gta(this);
    void* rw = g ? GtaRwObject(g) : nullptr;
    uint16_t model = GtaModel(g);
    if (model >= 400 && model <= 611 && rw) samp::Cdecl<void>(0x733160, rw);
    GtaVCall<void, 0x44>(g);
    if (rw) samp::Cdecl<void>(0x553260, g);
}

// 0x1009F4A0
void CEntity::CreateRwObject() {
    uint8_t* g = Gta(this);
    if (g && GtaRwObject(g)) GtaVCall<void, 0x20>(g);
}

// 0x1009F4D0
void CEntity::Unk_1009F4D0() { GtaVCall<void, 0x28>(Gta(this)); }

// 0x1009F4F0: a line segment through the original's global CColLine (0x1014FD04).
bool CEntity::Unk_1009F4F0(VECTOR* from, VECTOR* to, int v) {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return false;
    if (GetModelColRadius(GtaModel(g)) <= 0.0f) return false;
    auto* lineStart = reinterpret_cast<uint8_t*>(samp::VA(0x1014FD18));
    auto* lineEnd = reinterpret_cast<uint8_t*>(samp::VA(0x1014FD04));
    std::memcpy(lineStart, from, 0x14);
    std::memcpy(lineEnd, to, 0x14);
    *reinterpret_cast<void**>(samp::VA(0x1014FD34)) = Gta(this);
    uint8_t check = static_cast<uint8_t>(v);
    if (check) return ProcessLineOfSight1(lineStart, lineEnd, Gta(this));
    return ProcessLineOfSight2(lineStart, lineEnd, Gta(this));
}

// 0x1009F5D0
bool CEntity::Unk_1009F5D0() {
    uint8_t* g = Gta(this);
    return g && g == *reinterpret_cast<uint8_t**>(0x00B7CD68);
}

// 0x1009F5F0 — Remove, SetMatrix, UpdateRwFrame, Add.
void CEntity::Unk_1009F5F0(MATRIX4X4 m) {
    uint8_t* g = Gta(this);
    if (!g || !GtaMatrix(g)) return;
    GtaVCall<void, 0x0C>(g);
    SetMatrix(m);
    UpdateRwFrame();
    GtaVCall<void, 0x08>(g);
}

// 0x1009F650: moves the entity by one frame's worth of speed.
void CEntity::ApplyMoveSpeed() {
    uint8_t* g = Gta(this);
    if (!g) return;
    double step = TimeStep();
    MATRIX4X4 m;
    GetMatrix(&m);
    const VECTOR& v = GtaMoveSpeed(Gta(this));
    m.pos.X = static_cast<float>(step * v.X + m.pos.X);
    m.pos.Y = static_cast<float>(step * v.Y + m.pos.Y);
    m.pos.Z = static_cast<float>(step * v.Z + m.pos.Z);
    Unk_1009F5F0(m);
}

// 0x1009F6D0
int CEntity::Unk_1009F6D0() {
    uint8_t* g = Gta(this);
    if (!Valid(g) || !GtaInWorld(g)) return 0;
    const VECTOR& v = GtaMoveSpeed(g);
    return v.X == 0.0f && v.Y == 0.0f && v.Z == 0.0f ? 1 : 0;
}

void InjectEntityHooks() {
    RH_METHOD("CEntity::GetMatrix",                    0x1009E400, &CEntity::GetMatrix);
    RH_METHOD("CEntity::SetMatrix",                    0x1009E4B0, &CEntity::SetMatrix);
    RH_METHOD("CEntity::UpdateRwFrame",                0x1009E570, &CEntity::UpdateRwFrame);
    RH_METHOD("CEntity::GetMoveSpeedVector",           0x1009E5D0, &CEntity::GetMoveSpeedVector);
    RH_METHOD("CEntity::SetMoveSpeedVector",           0x1009E600, &CEntity::SetMoveSpeedVector);
    RH_METHOD("CEntity::GetTurnSpeedVector",           0x1009E720, &CEntity::GetTurnSpeedVector);
    RH_METHOD("CEntity::SetTurnSpeedVector",           0x1009E750, &CEntity::SetTurnSpeedVector);
    RH_METHOD("CEntity::Unk_1009E780",                 0x1009E780, &CEntity::Unk_1009E780);
    RH_METHOD("CEntity::Unk_1009E7A0",                 0x1009E7A0, &CEntity::Unk_1009E7A0);
    RH_METHOD("CEntity::Unk_1009E7E0",                 0x1009E7E0, &CEntity::Unk_1009E7E0);
    RH_METHOD("CEntity::Unk_1009E810",                 0x1009E810, &CEntity::Unk_1009E810);
    RH_METHOD("CEntity::SetModelIndex",                0x1009E840, &CEntity::SetModelIndex);
    RH_METHOD("CEntity::GetModelIndex",                0x1009E920, &CEntity::GetModelIndex);
    RH_METHOD("CEntity::Teleport",                     0x1009E930, &CEntity::Teleport);
    RH_METHOD("CEntity::GetDistanceFromCamera",        0x1009E9B0, &CEntity::GetDistanceFromCamera);
    RH_METHOD("CEntity::GetDistanceFromLocalPlayerPed",0x1009EA80, &CEntity::GetDistanceFromLocalPlayerPed);
    RH_METHOD("CEntity::GetDistance2DFromCamera",      0x1009EAE0, &CEntity::GetDistance2DFromCamera);
    RH_METHOD("CEntity::GetDistanceFromPoint",         0x1009EBA0, &CEntity::GetDistanceFromPoint);
    RH_METHOD("CEntity::AddToWorld",                   0x1009EBF0, &CEntity::AddToWorld);
    RH_METHOD("CEntity::Unk_1009ECC0",                 0x1009ECC0, &CEntity::Unk_1009ECC0);
    RH_METHOD("CEntity::RemoveFromWorld",              0x1009ECF0, &CEntity::RemoveFromWorld);
    RH_METHOD("CEntity::EnforceWorldBoundries",        0x1009ED10, &CEntity::EnforceWorldBoundries);
    RH_METHOD("CEntity::IsOutsideBounds",              0x1009EEB0, &CEntity::IsOutsideBounds);
    RH_METHOD("CEntity::SetUsesCollision",             0x1009EF20, &CEntity::SetUsesCollision);
    RH_METHOD("CEntity::Unk_1009EF50",                 0x1009EF50, &CEntity::Unk_1009EF50);
    RH_METHOD("CEntity::SetVisible",                   0x1009EF70, &CEntity::SetVisible);
    RH_METHOD("CEntity::SetFlag40000",                 0x1009EFB0, &CEntity::SetFlag40000);
    RH_METHOD("CEntity::SetFlags80400",                0x1009EFF0, &CEntity::SetFlags80400);
    RH_METHOD("CEntity::SetFlag80000000",              0x1009F010, &CEntity::SetFlag80000000);
    RH_METHOD("CEntity::SetPhysicalFlag2000",          0x1009F030, &CEntity::SetPhysicalFlag2000);
    RH_METHOD("CEntity::ClearPhysicalFlag8",           0x1009F070, &CEntity::ClearPhysicalFlag8);
    RH_METHOD("CEntity::Unk_1009F080",                 0x1009F080, &CEntity::Unk_1009F080);
    RH_METHOD("CEntity::Unk_1009F0C0",                 0x1009F0C0, &CEntity::Unk_1009F0C0);
    RH_METHOD("CEntity::GetEulerRotation",             0x1009F1E0, &CEntity::GetEulerRotation);
    RH_METHOD("CEntity::Unk_1009F250",                 0x1009F250, &CEntity::Unk_1009F250);
    RH_METHOD("CEntity::Unk_1009F2C0",                 0x1009F2C0, &CEntity::Unk_1009F2C0);
    RH_METHOD("CEntity::Unk_1009F2F0",                 0x1009F2F0, &CEntity::Unk_1009F2F0);
    RH_METHOD("CEntity::Unk_1009F320",                 0x1009F320, &CEntity::Unk_1009F320);
    RH_METHOD("CEntity::GetRwObject",                  0x1009F350, &CEntity::GetRwObject);
    RH_METHOD("CEntity::DestroyRwObject",              0x1009F410, &CEntity::DestroyRwObject);
    RH_METHOD("CEntity::CreateRwObject",               0x1009F4A0, &CEntity::CreateRwObject);
    RH_METHOD("CEntity::Unk_1009F4D0",                 0x1009F4D0, &CEntity::Unk_1009F4D0);
    RH_METHOD("CEntity::Unk_1009F4F0",                 0x1009F4F0, &CEntity::Unk_1009F4F0);
    RH_METHOD("CEntity::Unk_1009F5D0",                 0x1009F5D0, &CEntity::Unk_1009F5D0);
    RH_METHOD("CEntity::Unk_1009F5F0",                 0x1009F5F0, &CEntity::Unk_1009F5F0);
    RH_METHOD("CEntity::ApplyMoveSpeed",               0x1009F650, &CEntity::ApplyMoveSpeed);
    RH_METHOD("CEntity::Unk_1009F6D0",                 0x1009F6D0, &CEntity::Unk_1009F6D0);
}
