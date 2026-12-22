// CObject: destructor, streaming by distance, movement (Process/MoveTo), materials while drawing, Render.
#include "GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../net/CNetGame.h"
#include "../net/CLocalPlayer.h"
#include "../net/Pools.h"
#include "../raknet/RakClient.h"
#include <cstring>

namespace {
using game::orig::ScriptCommand;
constexpr uintptr_t kPlaceableVtbl = 0x863C40;
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uint8_t* Gta(CObject* o) { return F<uint8_t*>(o, 0x40); }
inline bool Valid(const uint8_t* g) { return g && *reinterpret_cast<const uintptr_t*>(g) != kPlaceableVtbl; }
inline double D(float f) { return static_cast<double>(f); }

inline void* GetObjectFromHandle(int h)     { return samp::Stdcall<void*>(0x100B33A0, h); }
inline uint16_t GetModelRefCount(int model) { return samp::Stdcall<uint16_t>(0x100B3E70, model); }
inline uint8_t GetModelFlags(int model)     { return samp::Stdcall<uint8_t>(0x100B5C10, model); }
inline void  TextureDestroy(void* t)        { samp::Cdecl<void>(0x100B30D0, t); }
inline void  ClumpForAllAtomics(void* clump, uintptr_t cb, void* data) { samp::Cdecl<void>(0x100B0C30, clump, samp::VA(cb), data); }
inline int   IsSphereVisible(VECTOR* c, float r) { return samp::Stdcall<int>(0x100B39B0, c, r); }
inline void  RwRenderStateSet(int state, int value) { samp::Cdecl<void>(0x100C46A0, state, value); }
inline void  Unk_100C45B0(int v)            { samp::Cdecl<void>(0x100C45B0, v); }
inline void  RenderRwObject(void* rw)       { samp::Stdcall<void>(0x100B5AA0, rw); }
inline float NormalizeAngle(float a)        { return samp::Cdecl<float>(0x100B4050, a); }

constexpr int kMaxMaterials = 16;
inline void*& MatTexture(CObject* o, int i)     { return F<void*>(o, 0x217 + i * 4); }
inline uint32_t& MatColor(CObject* o, int i)    { return F<uint32_t>(o, 0x257 + i * 4); }
inline int& MatType(CObject* o, int i)          { return F<int>(o, 0x2DB + i * 4); }
inline int& MatTextReady(CObject* o, int i)     { return F<int>(o, 0x31B + i * 4); }
inline char*& MatText(CObject* o, int i)        { return F<char*>(o, 0x10CB + i * 4); }
inline void*& MatD3DTexture(CObject* o, int i)  { return F<void*>(o, 0x110B + i * 4); }
inline void*& MatTextTexture(CObject* o, int i) { return F<void*>(o, 0x114B + i * 4); }
inline QUATERNION& Quat(CObject* o, size_t off) { return F<QUATERNION>(o, off); }
}

// 0x100A8BA0: deletes the GTA object (0x0108), releases the model and materials.
void CObject::Destruct() {
    F<uintptr_t>(this, 0) = samp::VA(0x100ECD1C);
    uint8_t* g = static_cast<uint8_t*>(GetObjectFromHandle(GtaHandle()));
    F<uint8_t*>(this, 0x40) = g;
    if (Valid(g) && !G<int>(0x1026E878)) {
        if (GetRwObject()) CreateRwObject();   // 0x1009F4A0: vtable+0x20 GTA (DeleteRwObject)
        ScriptCommand(0x100ECCFC, GtaHandle());   // 0x0108 destroy_object
        int model = F<int>(this, 0x4E);
        if (model < 0 || !GetModelRefCount(model)) samp::pGame()->ReleaseModel(F<int>(this, 0x4E), false);
        if (F<int>(this, 0x118B)) {
            Unk_100A8640();
            for (int i = 0; i < kMaxMaterials; ++i) {
                void* t = MatTexture(this, i);
                if (t && t != G<void*>(0x101A2350)) {
                    TextureDestroy(t);
                    void* d3d = MatD3DTexture(this, i);
                    MatTexture(this, i) = nullptr;
                    if (d3d) MatD3DTexture(this, i) = nullptr;
                }
                if (MatText(this, i)) {
                    samp::crt::Free(MatText(this, i));
                    MatText(this, i) = nullptr;
                }
            }
            if (G<CObject*>(0x101A234C) == this) {
                G<CObject*>(0x101A234C) = nullptr;
                G<int>(0x101A2348) = 0;
            }
        }
    }
    F<uintptr_t>(this, 0) = samp::VA(0x100EC28C);   // vtable of the base CEntity
}

// 0x100A9870 — vtable[0]
CObject* CObject::ScalarDelete(uint8_t flags) {
    Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

namespace {
// 0x100A7FB0: RpClumpForAllAtomics callback: applies the material textures and colors.
uint8_t* __cdecl ApplyAtomicMaterials(uint8_t* atomic, CObject* o) {
    if (atomic[0] != 1) return atomic;
    uint8_t* geom = F<uint8_t*>(atomic, 0x18);
    if (!geom || !o) return atomic;
    int n = F<int>(geom, 0x24);
    if (n > kMaxMaterials) n = kMaxMaterials;
    for (int i = 0; i < n; ++i) {
        uint32_t* mat = F<uint32_t**>(F<uint8_t*>(atomic, 0x18), 0x20)[i];
        if (!mat) continue;
        if (void* t = MatTexture(o, i)) {
            mat[0] = reinterpret_cast<uint32_t>(t);
            F<int>(o, 0x1CB) = 1;
        }
        if (MatColor(o, i)) {
            F<uint32_t>(F<uint8_t*>(atomic, 0x18), 8) |= 0x40;          // rpGEOMETRYMODULATEMATERIALCOLOR
            F<uint32_t>(F<uint8_t*>(atomic, 0x18), 8) &= ~8u;
            reinterpret_cast<float*>(mat)[3] = 1.0f;   // ambient
            reinterpret_cast<float*>(mat)[4] = 0.0f;   // specular
            reinterpret_cast<float*>(mat)[5] = 1.0f;   // diffuse
            mat[1] = MatColor(o, i);
            F<int>(o, 0x1CF) = 1;
        }
    }
    return atomic;
}
}

// 0x100A83F0 — OBJECT_MATERIAL_SIZE_*: 10 — 32×32 … 140 — 512×512.
bool CObject::GetMaterialSize(int size, int* w, int* h) {
    static const int sizes[14][2] = {{32, 32},   {64, 32},   {64, 64},   {128, 32},  {128, 64},  {128, 128}, {256, 32},
                                     {256, 64},  {256, 128}, {256, 256}, {512, 64},  {512, 128}, {512, 256}, {512, 512}};
    if (size < 10 || size > 140 || size % 10) return false;
    *w = sizes[size / 10 - 1][0];
    *h = sizes[size / 10 - 1][1];
    return true;
}

// 0x100A8CD0: within range, creates the RW object (loading the model first); out of range, deletes it after 1000 frames.
void CObject::UpdateStreaming() {
    bool hidden = false;
    F<uint8_t>(this, 0x49) = 0;
    if (F<uint8_t>(this, 0x1199) && !IsInTimeWindow()) hidden = true;
    double dist = GetDistanceFromLocalPlayerPed();
    F<float>(this, 0x68) = static_cast<float>(dist);
    if (!(dist > F<float>(this, 0x54)) && !hidden) {
        if (!GetRwObject()) {
            int model = F<int>(this, 0x4E);
            if (!samp::pGame()->IsModelLoaded(model)) {
                samp::pGame()->RequestModel(F<int>(this, 0x4E), 2);
                return;
            }
            SetModelIndex(F<int>(this, 0x4E));
        }
        if (GetRwObject()) {
            F<uint8_t>(this, 0x49) = 1;
            F<int>(this, 0x4A) = 0;
            Unk_100A8710();
        }
        return;
    }
    if (!GetRwObject()) return;
    if (++F<int>(this, 0x4A) != 1000) return;
    CreateRwObject();   // 0x1009F4A0: deletes the GTA RW object
    F<int>(this, 0x4A) = 0;
    int model = F<int>(this, 0x4E);
    if (model > 0 && !GetModelRefCount(model)) samp::pGame()->ReleaseModel(F<int>(this, 0x4E), false);
}

// 0x100A8DC0: streaming, attaching to a vehicle/object, moving to the target (+0x10B) at speed +0x1B0
// and turning with a quaternion slerp (+0x167 -> +0x187).
void CObject::Process(float dt) {
    if (!F<int>(this, 0x118B) && !(F<float>(this, 0x54) > 300.0f) && !F<uint8_t>(this, 0x1199)) {
        if (!GetRwObject() && samp::pGame()->FindPlayerPed()->Unk_100AB5E0()) {
            double dist = GetDistanceFromLocalPlayerPed();
            if (D(F<float>(this, 0x54)) - 30.0f > dist && !samp::pGame()->IsModelLoaded(F<int>(this, 0x4E)))
                samp::pGame()->RequestModel(F<int>(this, 0x4E), 2);
        }
    } else {
        UpdateStreaming();
    }

    uint16_t vehId = F<uint16_t>(this, 0xBE);
    if (vehId != 0xFFFF) {
        CNetGame* ng = samp::pNetGame();
        if (!ng || !ng->m_pPools->m_pVehicle || vehId >= MAX_VEHICLES) return;
        CVehiclePool* vp = ng->m_pPools->m_pVehicle;
        if (!vp->m_bNotEmpty[vehId] || !vp->m_pObject[vehId]) return;
        CVehicle* v = vp->m_pObject[vehId];
        if (v->Unk_1009ECC0()) AttachToVehicle(v);
        return;
    }
    uint16_t objId = F<uint16_t>(this, 0xC0);
    if (objId != 0xFFFF) {
        CNetGame* ng = samp::pNetGame();
        if (!ng || !ng->m_pPools->m_pObject) return;
        if (CObject* o = ng->m_pPools->m_pObject->GetAt(objId)) AttachToObject(o);
        return;
    }
    if (!(F<uint8_t>(this, 0x1AF) & 1)) return;

    VECTOR v{0, 0, 0};
    MATRIX4X4 m;
    GetMatrix(&m);
    float step = static_cast<float>(D(dt) * F<float>(this, 0x1B0));
    float remaining = static_cast<float>(GetDistanceToTarget(&m));
    uint32_t now = raknet::orig::GetTime();
    int elapsed = static_cast<int>(now - F<uint32_t>(this, 0x15F));
    F<uint32_t>(this, 0x163) = now;
    VECTOR start = m.pos;
    float t = static_cast<float>(static_cast<double>(elapsed) * 0.001f * F<float>(this, 0x1B0));
    float traveled = static_cast<float>(D(F<float>(this, 0x15B)) - remaining);
    const VECTOR& target = F<VECTOR>(this, 0x10B);
    if (!(step < remaining)) {   // reached the target
        SetMoveSpeedVector(v);
        SetTurnSpeedVector(v);
        m.pos = target;
        if (F<uint8_t>(this, 0x1B5)) game::orig::QuaternionToMatrix2(&Quat(this, 0x167), &m);
        Unk_1009F5F0(m);
        StopMoving();
        return;
    }
    if (!(D(dt) > 0.0)) return;
    double k = 1.0f / (D(remaining) / step);
    double dx = (D(target.X) - m.pos.X) * k;
    v.Y = static_cast<float>((D(target.Y) - m.pos.Y) * k);
    v.Z = static_cast<float>((D(target.Z) - m.pos.Z) * k);
    m.pos.X = static_cast<float>(dx + m.pos.X);
    m.pos.Y = static_cast<float>(D(v.Y) + m.pos.Y);
    m.pos.Z = static_cast<float>(D(v.Z) + m.pos.Z);
    double ratio = D(remaining) / F<float>(this, 0x15B);
    float progress = static_cast<float>(1.0f - ratio);
    float ratioF = static_cast<float>(ratio);
    double inv = 1.0f / D(dt);
    double vx = (D(m.pos.X) - start.X) * inv;
    v.Y = static_cast<float>((D(m.pos.Y) - start.Y) * inv);
    v.Z = static_cast<float>((D(m.pos.Z) - start.Z) * inv);
    v.X = static_cast<float>(vx * 0.02f);
    v.Y = static_cast<float>(D(v.Y) * 0.02f);
    v.Z = static_cast<float>(D(v.Z) * 0.02f);
    if (game::orig::FloatDifference(t, traveled) > 0.1f) {   // nudge the speed to stay on schedule (±10% per unit)
        double f = 0.0;
        bool adjust = true;
        if (t > traveled) f = (D(t) - traveled) * 0.1f + 1.0f;
        else if (traveled > t) f = 1.0f - (D(traveled) - t) * 0.1f;
        else adjust = false;
        if (adjust) {
            v.X = static_cast<float>(D(v.X) * f);
            v.Y = static_cast<float>(D(v.Y) * f);
            v.Z = static_cast<float>(f * v.Z);
        }
    }
    SetMoveSpeedVector(v);
    ApplyMoveSpeed();
    MATRIX4X4 m2;
    if (F<uint8_t>(this, 0x1B5)) {
        float ex, ey, ez;
        GetEulerRotation(&ex, &ey, &ez);
        float goal = static_cast<float>(D(F<float>(this, 0x19F)) - D(ratioF) * F<float>(this, 0x1AB));
        float vz = static_cast<float>(D(AngleDifference(ez, goal)) * 0.01f);
        VECTOR turn{0, 0, vz};
        if (vz > 0.001f) turn.Z = 0.001f;
        else if (vz < -0.001f) turn.Z = -0.001f;
        SetTurnSpeedVector(turn);
        GetMatrix(&m2);
        game::orig::Slerp(&Quat(this, 0x177), &Quat(this, 0x187), &Quat(this, 0x167), progress);
        game::orig::NormalizeQuaternion(&Quat(this, 0x177));
        game::orig::QuaternionToMatrix2(&Quat(this, 0x177), &m2);
    } else {
        GetMatrix(&m2);
    }
    Unk_1009F5F0(m2);
}

// 0x100A9340: starts moving to (x, y, z); also rotates if all the angles are > −999.
void CObject::MoveTo(float x, float y, float z, float speed, float rx, float ry, float rz) {
    MATRIX4X4 m;
    GetMatrix(&m);
    if (F<uint8_t>(this, 0x1AF) & 1) {   // cut the current movement short at its end point
        StopMoving();
        m.pos = F<VECTOR>(this, 0x10B);
        if (F<uint8_t>(this, 0x1B5)) game::orig::QuaternionToMatrix2(&Quat(this, 0x167), &m);
        Unk_1009F5F0(m);
    }
    F<uint32_t>(this, 0x15F) = raknet::orig::GetTime();
    F<VECTOR>(this, 0x10B) = {x, y, z};
    F<float>(this, 0x1B0) = speed;
    F<uint8_t>(this, 0x1AF) |= 1;
    if (rx > -999.0f && ry > -999.0f && rz > -999.0f) {
        F<uint8_t>(this, 0x1B5) = 1;
        float ex, ey, ez;
        GetEulerRotation(&ex, &ey, &ez);
        F<float>(this, 0x197) = NormalizeAngle(ry);   // same order as in the original: ry, rx, rz
        F<float>(this, 0x19B) = NormalizeAngle(rx);
        F<float>(this, 0x19F) = NormalizeAngle(rz);
        F<float>(this, 0x1A3) = AngleDifference(ex, F<float>(this, 0x197));
        F<float>(this, 0x1A7) = AngleDifference(ey, F<float>(this, 0x19B));
        F<float>(this, 0x1AB) = AngleDifference(ez, F<float>(this, 0x19F));
        SetRotationMatrix(rx, ry, rz);
        MATRIX4X4 cur;
        GetMatrix(&cur);
        game::orig::MatrixToQuaternion2(&cur, &Quat(this, 0x187));
        game::orig::MatrixToQuaternion2(reinterpret_cast<MATRIX4X4*>(reinterpret_cast<uint8_t*>(this) + 0xDB), &Quat(this, 0x167));
        game::orig::NormalizeQuaternion(&Quat(this, 0x187));
        game::orig::NormalizeQuaternion(&Quat(this, 0x167));
    } else {
        F<uint8_t>(this, 0x1B5) = 0;
    }
    const VECTOR& t = F<VECTOR>(this, 0x10B);
    F<float>(this, 0x15B) = static_cast<float>(GetDistanceFromPoint(t.X, t.Y, t.Z));
    if (CNetGame* ng = samp::pNetGame())
        if (CPlayerPool* pp = ng->m_pPools->m_pPlayer) pp->m_pLocalPlayer->ProcessSurfing();
    ClearPhysicalFlag8();
}

// 0x100A95A0
void CObject::PreRender() {
    if (F<int>(this, 0x118B) && F<int>(this, 0x118F)) {
        ProcessMaterials();
        if (F<uint8_t>(this, 0x1193)) Unk_100A87B0();
    }
    F<int>(this, 0x118F) = 1;
}

// 0x100A95E0: puts the original materials back after drawing.
void CObject::PostRender() {
    if (!F<int>(this, 0x118B)) return;
    if (F<uint8_t>(this, 0x1193)) Unk_100A87F0();
    G<int>(0x101A2348) = 0;
    G<CObject*>(0x101A234C) = nullptr;
    if (!F<int>(this, 0x1CB) && !F<int>(this, 0x1CF)) return;
    uint8_t* rw = static_cast<uint8_t*>(GetRwObject());
    if (!rw || F<uint8_t*>(this, 0x1D3) != rw) return;
    if (void* clump = F<void*>(rw, 4)) ClumpForAllAtomics(clump, 0x100A82C0, this);
}

// 0x100A9650: draws the material text into textures (CMaterialTextGenerator 0x1026E8EC).
void CObject::Unk_100A9650() {
    for (int i = 0; i < kMaxMaterials; ++i) {
        if (!MatTexture(this, i) || MatType(this, i) != 2 || MatTextReady(this, i)) continue;
        uint8_t* e = reinterpret_cast<uint8_t*>(this) + i * 0xD7;
        int w, h;
        if (!GetMaterialSize(e[0x3E5], &w, &h)) continue;
        MatTextTexture(this, i) = samp::Thiscall<void*>(0x100701C0, G<void*>(0x1026E8EC), MatText(this, i),
                                                         reinterpret_cast<char*>(e + 0x3E6), static_cast<int>(e[0x427]), w, h,
                                                         F<uint32_t>(e, 0x429), F<uint32_t>(e, 0x42D),
                                                         static_cast<int>(e[0x428]), static_cast<int>(e[0x431]));
        MatTextReady(this, i) = 1;
    }
}

// 0x100A9700: sphere culling, render states, materials, drawing (past 600 m, objects with materials are drawn without them).
void CObject::Render() {
    if (!Valid(Gta(this)) || !GetRwObject()) return;
    UpdateBoundCenter();
    VECTOR* center = &F<VECTOR>(this, 0x5C);
    if (!(samp::pGame()->m_pCamera->GetDistanceToLocalPed(center) < F<float>(this, 0x58)) &&
        !IsSphereVisible(center, F<float>(this, 0x58)))
        return;
    if (F<uint8_t>(this, 0x6C))
        RwRenderStateSet(0x1E, !G<int>(0xB72914) && !(GetModelFlags(F<int>(this, 0x4E)) & 8) ? 100 : 0);
    RwRenderStateSet(0x14, GetModelFlags(F<int>(this, 0x4E)) & 0x40 ? 2 : 1);
    if (F<int>(this, 0x118B) && F<int>(this, 0x118F)) ProcessMaterials();
    Unk_100C45B0(1);
    bool distant = !(F<float>(this, 0x68) < 600.0f);
    if (F<int>(this, 0x118B) && F<int>(this, 0x1CF)) {
        if (distant) {
            RenderRwObject(GetRwObject());
        } else {
            Unk_100A87B0();
            RenderRwObject(GetRwObject());
            Unk_100A87F0();
        }
    } else if (distant) {
        RenderRwObject(GetRwObject());
    } else {
        DeleteRwObject();
    }
    if (F<int>(this, 0x118B) && F<int>(this, 0x118F)) PostRender();
    G<uint8_t>(0x101A2360) = 0;
    F<int>(this, 0x118F) = 1;
}

void InjectObjectProcessHooks() {
    RH_METHOD("CObject::~CObject",          0x100A8BA0, &CObject::Destruct);
    RH_METHOD("CObject::ScalarDelete",      0x100A9870, &CObject::ScalarDelete);
    RH_FN("CObject::ApplyAtomicMaterials",  0x100A7FB0, &ApplyAtomicMaterials);
    RH_METHOD("CObject::GetMaterialSize",   0x100A83F0, &CObject::GetMaterialSize);
    RH_METHOD("CObject::UpdateStreaming",   0x100A8CD0, &CObject::UpdateStreaming);
    RH_METHOD("CObject::Process",           0x100A8DC0, &CObject::Process);
    RH_METHOD("CObject::MoveTo",            0x100A9340, &CObject::MoveTo);
    RH_METHOD("CObject::PreRender",         0x100A95A0, &CObject::PreRender);
    RH_METHOD("CObject::PostRender",        0x100A95E0, &CObject::PostRender);
    RH_METHOD("CObject::Unk_100A9650",      0x100A9650, &CObject::Unk_100A9650);
    RH_METHOD("CObject::Render",            0x100A9700, &CObject::Render);
}
