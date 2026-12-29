// CObject: destructor, streaming by distance, movement (Process/MoveTo), materials while drawing, Render.
#include "GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../net/CNetGame.h"
#include "../net/CLocalPlayer.h"
#include "../net/Pools.h"
#include "../raknet/RakClient.h"
#include "../gui/CMaterialTextGenerator.h"
#include <cstring>

namespace {
using game::orig::ScriptCommand;
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline double D(float f) { return static_cast<double>(f); }

inline void  FrameForAllObjects(RwFrame* frame, uintptr_t cb, void* data) { rw::orig::FrameForAllObjects(frame, samp::VA(cb), data); }

constexpr int kMaxMaterials = 16;
}

// 0x100A8BA0: deletes the GTA object (0x0108), releases the model and materials.
void CObject::Destruct() {
    m_vtable = samp::VA(0x100ECD1C);
    m_pGtaEntity = game::orig::GetObjectFromHandle(GtaHandle());
    if (IsGtaEntityValid() && !G<int>(0x1026E878)) {
        if (GetRwObject()) CreateRwObject();   // 0x1009F4A0: vtable+0x20 GTA (DeleteRwObject)
        ScriptCommand(0x100ECCFC, GtaHandle());   // 0x0108 destroy_object
        int model = m_nModel;
        if (model < 0 || !game::orig::GetModelRefCount(model)) samp::pGame()->ReleaseModel(m_nModel, false);
        if (m_bHasMaterials) {
            Unk_100A8640();
            for (int i = 0; i < kMaxMaterials; ++i) {
                RwTexture* t = m_pTexture[i];
                if (t && t != G<RwTexture*>(0x101A2350)) {
                    game::orig::TextureDestroy(t);
                    void* d3d = m_pD3DTexture[i];
                    m_pTexture[i] = nullptr;
                    if (d3d) m_pD3DTexture[i] = nullptr;
                }
                if (m_szText[i]) {
                    samp::crt::Free(m_szText[i]);
                    m_szText[i] = nullptr;
                }
            }
            if (G<CObject*>(0x101A234C) == this) {
                G<CObject*>(0x101A234C) = nullptr;
                G<int>(0x101A2348) = 0;
            }
        }
    }
    m_vtable = samp::VA(0x100EC28C);   // vtable of the base CEntity
}

// 0x100A9870 — vtable[0]
CObject* CObject::ScalarDelete(uint8_t flags) {
    Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

namespace {
// 0x100A7FB0: RpClumpForAllAtomics callback: applies the material textures and colors.
RpAtomic* __cdecl ApplyAtomicMaterials(RpAtomic* atomic, CObject* o) {
    if (atomic->type != 1) return atomic;
    RpGeometry* geom = atomic->geometry;
    if (!geom || !o) return atomic;
    int n = geom->materialCount;
    if (n > kMaxMaterials) n = kMaxMaterials;
    for (int i = 0; i < n; ++i) {
        RpMaterial* mat = atomic->geometry->materials[i];
        if (!mat) continue;
        if (RwTexture* t = o->m_pTexture[i]) {
            mat->texture = t;
            o->m_bTexturesReplaced = 1;
        }
        if (o->m_color[i]) {
            atomic->geometry->flags |= 0x40;          // rpGEOMETRYMODULATEMATERIALCOLOR
            atomic->geometry->flags &= ~8u;
            mat->ambient = 1.0f;
            mat->specular = 0.0f;
            mat->diffuse = 1.0f;
            mat->color = o->m_color[i];
            o->m_bColorsReplaced = 1;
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
    m_bVisible = 0;
    if (m_bTimed && !IsInTimeWindow()) hidden = true;
    double dist = GetDistanceFromLocalPlayerPed();
    m_fDistanceToPlayer = static_cast<float>(dist);
    if (!(dist > m_fDrawDistance) && !hidden) {
        if (!GetRwObject()) {
            int model = m_nModel;
            if (!samp::pGame()->IsModelLoaded(model)) {
                samp::pGame()->RequestModel(m_nModel, 2);
                return;
            }
            SetModelIndex(m_nModel);
        }
        if (GetRwObject()) {
            m_bVisible = 1;
            m_nFramesOutOfRange = 0;
            Unk_100A8710();
        }
        return;
    }
    if (!GetRwObject()) return;
    if (++m_nFramesOutOfRange != 1000) return;
    CreateRwObject();   // 0x1009F4A0: deletes the GTA RW object
    m_nFramesOutOfRange = 0;
    int model = m_nModel;
    if (model > 0 && !game::orig::GetModelRefCount(model)) samp::pGame()->ReleaseModel(m_nModel, false);
}

// 0x100A8DC0: streaming, attaching to a vehicle/object, moving to the target at m_fMoveSpeed
// and turning with a quaternion slerp (m_startQuat -> m_targetQuat).
void CObject::Process(float dt) {
    if (!m_bHasMaterials && !(m_fDrawDistance > 300.0f) && !m_bTimed) {
        if (!GetRwObject() && samp::pGame()->FindPlayerPed()->Unk_100AB5E0()) {
            double dist = GetDistanceFromLocalPlayerPed();
            if (D(m_fDrawDistance) - 30.0f > dist && !samp::pGame()->IsModelLoaded(m_nModel))
                samp::pGame()->RequestModel(m_nModel, 2);
        }
    } else {
        UpdateStreaming();
    }

    uint16_t vehId = m_attachedVehicle;
    if (vehId != 0xFFFF) {
        CNetGame* ng = samp::pNetGame();
        if (!ng || !ng->m_pPools->m_pVehicle || vehId >= MAX_VEHICLES) return;
        CVehiclePool* vp = ng->m_pPools->m_pVehicle;
        if (!vp->m_bNotEmpty[vehId] || !vp->m_pObject[vehId]) return;
        CVehicle* v = vp->m_pObject[vehId];
        if (v->Unk_1009ECC0()) AttachToVehicle(v);
        return;
    }
    uint16_t objId = m_attachedObject;
    if (objId != 0xFFFF) {
        CNetGame* ng = samp::pNetGame();
        if (!ng || !ng->m_pPools->m_pObject) return;
        if (CObject* o = ng->m_pPools->m_pObject->GetAt(objId)) AttachToObject(o);
        return;
    }
    if (!(m_byteMoving & 1)) return;

    VECTOR v{0, 0, 0};
    MATRIX4X4 m;
    GetMatrix(&m);
    float step = static_cast<float>(D(dt) * m_fMoveSpeed);
    float remaining = static_cast<float>(GetDistanceToTarget(&m));
    uint32_t now = raknet::orig::GetTime();
    int elapsed = static_cast<int>(now - m_dwMoveStart);
    m_dwMoveTime = now;
    VECTOR start = m.pos;
    float t = static_cast<float>(static_cast<double>(elapsed) * 0.001f * m_fMoveSpeed);
    float traveled = static_cast<float>(D(m_fMoveDistance) - remaining);
    const VECTOR& target = m_targetMatrix.pos;
    if (!(step < remaining)) {   // reached the target
        SetMoveSpeedVector(v);
        SetTurnSpeedVector(v);
        m.pos = target;
        if (m_bRotating) game::orig::QuaternionToMatrix2(&m_targetQuat, &m);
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
    double ratio = D(remaining) / m_fMoveDistance;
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
    if (m_bRotating) {
        float ex, ey, ez;
        GetEulerRotation(&ex, &ey, &ez);
        float goal = static_cast<float>(D(m_targetAngles.Z) - D(ratioF) * m_anglesLeft.Z);
        float vz = static_cast<float>(D(AngleDifference(ez, goal)) * 0.01f);
        VECTOR turn{0, 0, vz};
        if (vz > 0.001f) turn.Z = 0.001f;
        else if (vz < -0.001f) turn.Z = -0.001f;
        SetTurnSpeedVector(turn);
        GetMatrix(&m2);
        game::orig::Slerp(&m_currentQuat, &m_startQuat, &m_targetQuat, progress);
        game::orig::NormalizeQuaternion(&m_currentQuat);
        game::orig::QuaternionToMatrix2(&m_currentQuat, &m2);
    } else {
        GetMatrix(&m2);
    }
    Unk_1009F5F0(m2);
}

// 0x100A9340: starts moving to (x, y, z); also rotates if all the angles are > −999.
void CObject::MoveToImpl(float x, float y, float z, float speed, float rx, float ry, float rz) {
    MATRIX4X4 m;
    GetMatrix(&m);
    if (m_byteMoving & 1) {   // cut the current movement short at its end point
        StopMoving();
        m.pos = m_targetMatrix.pos;
        if (m_bRotating) game::orig::QuaternionToMatrix2(&m_targetQuat, &m);
        Unk_1009F5F0(m);
    }
    m_dwMoveStart = raknet::orig::GetTime();
    m_targetMatrix.pos = {x, y, z};
    m_fMoveSpeed = speed;
    m_byteMoving |= 1;
    if (rx > -999.0f && ry > -999.0f && rz > -999.0f) {
        m_bRotating = 1;
        float ex, ey, ez;
        GetEulerRotation(&ex, &ey, &ez);
        m_targetAngles.X = game::orig::NormalizeAngle(ry);   // same order as in the original: ry, rx, rz
        m_targetAngles.Y = game::orig::NormalizeAngle(rx);
        m_targetAngles.Z = game::orig::NormalizeAngle(rz);
        m_anglesLeft.X = AngleDifference(ex, m_targetAngles.X);
        m_anglesLeft.Y = AngleDifference(ey, m_targetAngles.Y);
        m_anglesLeft.Z = AngleDifference(ez, m_targetAngles.Z);
        SetRotationMatrix(rx, ry, rz);
        MATRIX4X4 cur;
        GetMatrix(&cur);
        game::orig::MatrixToQuaternion2(&cur, &m_startQuat);
        game::orig::MatrixToQuaternion2(&m_targetMatrix, &m_targetQuat);
        game::orig::NormalizeQuaternion(&m_startQuat);
        game::orig::NormalizeQuaternion(&m_targetQuat);
    } else {
        m_bRotating = 0;
    }
    const VECTOR& t = m_targetMatrix.pos;
    m_fMoveDistance = static_cast<float>(GetDistanceFromPoint(t.X, t.Y, t.Z));
    if (CNetGame* ng = samp::pNetGame())
        if (CPlayerPool* pp = ng->m_pPools->m_pPlayer) pp->m_pLocalPlayer->ProcessSurfing();
    ClearPhysicalFlag8();
}

// 0x100A95A0
void CObject::PreRenderImpl() {
    if (m_bHasMaterials && m_bRenderedOnce) {
        ProcessMaterials();
        if (m_byteUnk1193) Unk_100A87B0();
    }
    m_bRenderedOnce = 1;
}

// 0x100A95E0: puts the original materials back after drawing.
void CObject::PostRenderImpl() {
    if (!m_bHasMaterials) return;
    if (m_byteUnk1193) Unk_100A87F0();
    G<int>(0x101A2348) = 0;
    G<CObject*>(0x101A234C) = nullptr;
    if (!m_bTexturesReplaced && !m_bColorsReplaced) return;
    RwObject* rw = static_cast<RwObject*>(GetRwObject());
    if (!rw || m_pMaterialsOwner != rw) return;
    if (RwFrame* frame = rw->frame) FrameForAllObjects(frame, 0x100A82C0, this);
}

// 0x100A9650: draws the material text into textures (CMaterialTextGenerator 0x1026E8EC).
void CObject::Unk_100A9650() {
    for (int i = 0; i < kMaxMaterials; ++i) {
        if (!m_pTexture[i] || m_nMaterialType[i] != 2 || m_bTextReady[i]) continue;
        const ObjectMaterialText& e = m_materialText[i];
        int w, h;
        if (!GetMaterialSize(e.size, &w, &h)) continue;
        m_pTextTexture[i] = G<CMaterialTextGenerator*>(0x1026E8EC)->Generate(m_szText[i], e.font, static_cast<int>(e.fontSize), w,
                                                       h, e.fontColor, e.backColor, static_cast<int>(e.bold), e.align);
        m_bTextReady[i] = 1;
    }
}

// 0x100A9700: sphere culling, render states, materials, drawing (past 600 m, objects with materials are drawn without them).
void CObject::Render() {
    if (!IsGtaEntityValid() || !GetRwObject()) return;
    UpdateBoundCenter();
    VECTOR* center = &m_center;
    if (!(samp::pGame()->m_pCamera->GetDistanceToLocalPed(center) < m_fRadius) &&
        !game::orig::IsSphereVisible(center, m_fRadius))
        return;
    if (m_bTransparent)
        game::orig::RwRenderStateSet(0x1E, !G<int>(0xB72914) && !(game::orig::GetModelFlags(m_nModel) & 8) ? 100 : 0);
    game::orig::RwRenderStateSet(0x14, game::orig::GetModelFlags(m_nModel) & 0x40 ? 2 : 1);
    if (m_bHasMaterials && m_bRenderedOnce) ProcessMaterials();
    game::orig::SetFogEnabled(1);
    bool distant = !(m_fDistanceToPlayer < 600.0f);
    if (m_bHasMaterials && m_bColorsReplaced) {
        if (distant) {
            game::orig::RenderRwObject(GetRwObject());
        } else {
            Unk_100A87B0();
            game::orig::RenderRwObject(GetRwObject());
            Unk_100A87F0();
        }
    } else if (distant) {
        game::orig::RenderRwObject(GetRwObject());
    } else {
        DeleteRwObject();
    }
    if (m_bHasMaterials && m_bRenderedOnce) PostRender();
    G<uint8_t>(0x101A2360) = 0;
    m_bRenderedOnce = 1;
}

void InjectObjectProcessHooks() {
    RH_METHOD("CObject::~CObject",          0x100A8BA0, &CObject::Destruct);
    RH_METHOD("CObject::ScalarDelete",      0x100A9870, &CObject::ScalarDelete);
    RH_FN("CObject::ApplyAtomicMaterials",  0x100A7FB0, &ApplyAtomicMaterials);
    RH_METHOD("CObject::GetMaterialSize",   0x100A83F0, &CObject::GetMaterialSize);
    RH_METHOD("CObject::UpdateStreaming",   0x100A8CD0, &CObject::UpdateStreaming);
    RH_METHOD("CObject::Process",           0x100A8DC0, &CObject::Process);
    RH_METHOD("CObject::MoveTo",            0x100A9340, &CObject::MoveToImpl);
    RH_METHOD("CObject::PreRender",         0x100A95A0, &CObject::PreRenderImpl);
    RH_METHOD("CObject::PostRender",        0x100A95E0, &CObject::PostRenderImpl);
    RH_METHOD("CObject::Unk_100A9650",      0x100A9650, &CObject::Unk_100A9650);
    RH_METHOD("CObject::Render",            0x100A9700, &CObject::Render);
}
