// CObject: a SA-MP object: constructor, attaching to a vehicle/object, rotation, materials and text
// on objects, RenderWare callbacks, visibility by game hour, bounds.
#include "GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include <cmath>
#include <cstring>

namespace {
using game::orig::ScriptCommand;
constexpr float kDegToRad = 0.0174532924f;   // 0x100EC4F8
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline double D(float f) { return static_cast<double>(f); }
template <size_t Off, typename... A> inline void GtaVCall(void* g, A... a) {
    auto vt = *reinterpret_cast<void***>(g);
    reinterpret_cast<void(__thiscall*)(void*, A...)>(vt[Off / 4])(g, a...);
}

// Models and RenderWare (samp.dll functions).
inline CModelInfoGta* GetModelInfo(int model) { return samp::Stdcall<CModelInfoGta*>(0x100A71B0, model); }
inline int   IsValidModel(int model)        { return samp::Stdcall<int>(0x100B3CE0, model); }
inline uint8_t GetModelFlags(int model)     { return samp::Stdcall<uint8_t>(0x100B5C10, model); }
inline int   ModelHasDrawDist(CModelInfoGta* mi)     { return samp::Stdcall<int>(0x100B3C50, mi); }
inline void  SetModelDrawDist(CModelInfoGta* mi, float d) { samp::Stdcall<void>(0x100B3CC0, mi, d); }
inline float GetModelDrawDist(CModelInfoGta* mi) { return samp::Stdcall<float>(0x100B3CD0, mi); }
inline CPhysicalGta* GetObjectFromHandle(int h) { return samp::Stdcall<CPhysicalGta*>(0x100B33A0, h); }
inline float GetModelColRadius(int model)   { return samp::Cdecl<float>(0x100B5AD0, model); }
inline int   GetModelBoundCenter(int model, VECTOR* out) { return samp::Cdecl<int>(0x100B5B80, model, out); }
inline void  RotateMatrixAxis(MATRIX4X4* m, int axis, float angle) { samp::Cdecl<void>(0x100B4F00, m, axis, angle); }
inline void  TextureDestroy(RwTexture* t)    { samp::Cdecl<void>(0x100B30D0, t); }
inline RwTexture* TextureRead(const char* txd, const char* name) { return samp::Cdecl<RwTexture*>(0x100B23D0, txd, name); }
inline void  TextureLoadTxd(const char* a, const char* b, int c) { samp::Cdecl<void>(0x100B2300, a, b, c); }
inline uint16_t GetModelRefCount(int model) { return samp::Stdcall<uint16_t>(0x100B3E70, model); }
inline RwRaster* RasterCreate(int w, int h, int d, int f) { return samp::Cdecl<RwRaster*>(0x100B0E40, w, h, d, f); }
inline RwTexture* TextureCreate(RwRaster* raster) { return samp::Cdecl<RwTexture*>(0x100B0E90, raster); }
inline void* RasterToD3DTexture(RwRaster* r)    { return samp::Stdcall<void*>(0x100B0CA0, r); }
inline void  FrameForAllObjects(RwFrame* frame, uintptr_t cb, void* data) { samp::Cdecl<void>(0x100B0C30, frame, samp::VA(cb), data); }

inline float NormalizeAngle(float a) { return samp::Cdecl<float>(0x100B4050, a); }
constexpr int kMaxMaterials = 16;
// Material arrays (16 elements each).
}

// 0x100A7520 — vtable[1]
void CObject::AddToWorldV() {
    CPhysicalGta* g = m_pGtaEntity;
    if (IsGtaEntityValid()) samp::Stdcall<void>(0x100B3290, g);   // CWorld::Add
}

// 0x100A7540
int CObject::Unk_100A7540() {
    CPhysicalGta* g = m_pGtaEntity;
    return IsGtaEntityValid() && g->rwObject && m_bCreated ? 1 : 0;
}

// 0x100A7570 — vtable[2]
void CObject::RemoveFromWorldV() {
    CPhysicalGta* g = m_pGtaEntity;
    if (IsGtaEntityValid()) samp::Stdcall<void>(0x100B32B0, g);   // CWorld::Remove
}

// 0x100A7590: matrix axes at the moment of attaching, turned by the attachment angles; the speeds are cleared.
void CObject::Unk_100A7590() {
    if (m_attachedObject == 0xFFFF || m_bSyncRotation) return;
    auto& m = G<MATRIX4X4>(0x101A2308);
    GetMatrix(&m);
    m.right = m_attachMatrix.right;
    m.up = m_attachMatrix.up;
    m.at = m_attachMatrix.at;
    RotateMatrixAxis(&m, 0, m_attachRotation.X);
    RotateMatrixAxis(&m, 1, m_attachRotation.Y);
    RotateMatrixAxis(&m, 2, m_attachRotation.Z);
    SetMatrix(m);
    SetTurnSpeedVector(G<VECTOR>(0x101A2354));
    SetMoveSpeedVector(G<VECTOR>(0x101A2354));
}

// 0x100A76C0: the object is visible from m_byteHourFrom to m_byteHourTo (the range may cross midnight).
bool CObject::IsInTimeWindow() {
    uint8_t hour = 0, minute = 0;
    if (!m_bTimed) return false;
    if (CGame* game = samp::pGame()) game->GetWorldTime(&hour, &minute);
    uint8_t from = m_byteHourFrom;
    uint8_t to = m_byteHourTo;
    if (to > from) return hour >= from && hour < to;
    if (to == from) return false;
    return hour >= from || hour < to;
}

// 0x100A7730: distance from the matrix position to the movement target (m_targetMatrix.pos).
double CObject::GetDistanceToTarget(MATRIX4X4* m) {
    double dz = D(m->pos.Z) - m_targetMatrix.pos.Z;
    double dy = D(m->pos.Y) - m_targetMatrix.pos.Y;
    double dx = D(m->pos.X) - m_targetMatrix.pos.X;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x100A7770
float CObject::AngleDifference(float a, float b) {
    float d = static_cast<float>(D(NormalizeAngle(b)) - a);
    return NormalizeAngle(d);
}

// 0x100A77A0
void CObject::StopMoving() {
    VECTOR zero{0, 0, 0};
    SetMoveSpeedVector(zero);
    SetTurnSpeedVector(zero);
    m_byteMoving &= 0xFE;
}

// 0x100A7810
void CObject::SetRotation(VECTOR* rot) {
    if (!m_pGtaEntity || !GetObjectFromHandle(GtaHandle())) return;
    ScriptCommand(0x100ECCAC, GtaHandle(), D(rot->X), D(rot->Y), D(rot->Z));   // 0x0453 set_object_rotation
    m_rotation = *rot;
}

// 0x100A7880
void CObject::SetAttachedVehicle(uint16_t id, VECTOR* offset, VECTOR* rot) {
    m_attachedVehicle = id;
    if (id == 0xFFFF) {
        m_attachOffset = {0, 0, 0};
        m_attachRotation = {0, 0, 0};
        return;
    }
    m_attachOffset = *offset;
    m_attachRotation = *rot;
}

// 0x100A7910
void CObject::SetAttachedObject(uint16_t id, VECTOR* offset, VECTOR* rot, uint8_t sync) {
    m_attachedObject = id;
    if (id == 0xFFFF) {
        m_attachOffset = {0, 0, 0};
        m_attachRotation = {0, 0, 0};
        m_bSyncRotation = 1;
        return;
    }
    m_attachOffset = *offset;
    m_attachRotation = *rot;
    m_bSyncRotation = sync;
}

// 0x100A79B0: opcode 0x0681 attach_object_to_car (unless already attached, 0x0685).
void CObject::AttachToVehicle(CEntity* vehicle) {
    if (ScriptCommand(0x100ECCD4, GtaHandle())) return;
    const VECTOR& o = m_attachOffset;
    const VECTOR& r = m_attachRotation;
    ScriptCommand(0x100ECCC0, GtaHandle(), vehicle->GtaHandle(), D(o.X), D(o.Y), D(o.Z), D(r.X), D(r.Y), D(r.Z));
}

// 0x100A7A30: opcode 0x069A attach_object_to_object.
void CObject::AttachToObject(CEntity* object) {
    if (ScriptCommand(0x100ECCD4, GtaHandle())) return;
    const VECTOR& o = m_attachOffset;
    const VECTOR& r = m_attachRotation;
    ScriptCommand(0x100ECCE8, GtaHandle(), object->GtaHandle(), D(o.X), D(o.Y), D(o.Z), D(r.X), D(r.Y), D(r.Z));
}

// 0x100A7AB0: GTA method 0x54D570 (pos, rotation in radians).
void CObject::Unk_100A7AB0(void* a, VECTOR* pos, VECTOR* rotDeg) {
    CPhysicalGta* g = m_pGtaEntity;
    if (!g || !a) return;
    float rx = static_cast<float>(D(rotDeg->X) * kDegToRad);
    float ry = static_cast<float>(D(rotDeg->Y) * kDegToRad);
    float rz = static_cast<float>(D(rotDeg->Z) * kDegToRad);
    samp::Thiscall<void>(0x54D570, g, a, pos->X, pos->Y, pos->Z, rx, ry, rz);
}

// 0x100A7B30: stores the angles and builds a 3×3 rotation matrix.
void CObject::SetRotationMatrix(float rx, float ry, float rz) {
    double a = D(rx) * kDegToRad;
    m_rotation.X = rx;
    m_rotation.Y = ry;
    m_rotation.Z = rz;
    float bf = static_cast<float>(D(ry) * kDegToRad);
    float cf = static_cast<float>(D(rz) * kDegToRad);
    float cosA = static_cast<float>(std::cos(a));
    double sinA = std::sin(a);
    double cosB = std::cos(D(bf)), sinB = std::sin(D(bf));
    double cosC = std::cos(D(cf)), sinC = std::sin(D(cf));
    float sinCf = static_cast<float>(sinC);
    double sCsA = sinC * sinA;
    float cCsAf = static_cast<float>(cosC * sinA);
    m_targetMatrix.right.X = static_cast<float>(cosC * cosB - sCsA * sinB);
    m_targetMatrix.right.Y = static_cast<float>(cCsAf * sinB + sinCf * cosB);
    m_targetMatrix.right.Z = static_cast<float>(-(sinB * cosA));
    m_targetMatrix.up.X = static_cast<float>(-(sinCf * cosA));
    m_targetMatrix.up.Y = static_cast<float>(cosC * cosA);
    m_targetMatrix.up.Z = static_cast<float>(sinA);
    m_targetMatrix.at.X = static_cast<float>(sCsA * cosB + cosC * sinB);
    m_targetMatrix.at.Y = static_cast<float>(sinCf * sinB - cCsAf * cosB);
    m_targetMatrix.at.Z = static_cast<float>(cosB * cosA);
}

// 0x100A7C30
int CObject::Unk_100A7C30() {
    uint16_t objId = m_attachedObject;
    if (objId != 0xFFFF) {
        CNetGame* ng = samp::pNetGame();
        if (!ng || !ng->m_pPools->m_pObject || objId > MAX_OBJECTS) return 0;
        CObjectPool* op = ng->m_pPools->m_pObject;
        if (!op->m_bNotEmpty[objId] || !op->m_pObject[objId]) return 0;
        return op->m_pObject[objId]->m_byteMoving & 1 ? 1 : 0;
    }
    if (m_attachedVehicle != 0xFFFF) return 1;
    return m_byteMoving & 1;
}

// 0x100A7CA0: a material: texture txd/texture of the given model (0 is the empty "blanktex") and a color.
void CObject::SetMaterial(int model, int index, const char* txd, const char* texture, uint32_t color) {
    if (index > kMaxMaterials) return;
    if (model > 0 && !IsValidModel(model)) return;
    if (m_pTexture[index]) {
        TextureDestroy(m_pTexture[index]);
        void* d3d = m_pD3DTexture[index];
        m_pTexture[index] = nullptr;
        if (d3d) m_pD3DTexture[index] = nullptr;
    }
    CGame* game = samp::pGame();
    if (model > 0) {
        bool loaded = true;
        if (!game->IsModelLoaded(model)) {
            game->RequestModel(model, 2);
            game->LoadRequestedModels();
            if (!game->IsModelLoaded(model)) {
                int tries = 0;
                for (;;) {
                    if (++tries > 250) {
                        loaded = false;
                        break;
                    }
                    Sleep(2);
                    if (samp::pGame()->IsModelLoaded(model)) break;
                }
            }
        }
        m_pTexture[index] = loaded ? TextureRead(txd, texture) : nullptr;
        if (!GetModelRefCount(model) && samp::pGame()->IsModelLoaded(model)) samp::pGame()->ReleaseModel(model, false);
    } else if (model == 0) {
        RwTexture*& blank = G<RwTexture*>(0x101A2350);
        if (!blank) {
            TextureLoadTxd("blanktex", "blanktex", 1);
            blank = TextureRead("blanktex", "blanktex");
        }
        m_pTexture[index] = blank;
    }
    m_color[index] = color;
    m_nMaterialType[index] = 1;
    m_bHasMaterials = 1;
}

// 0x100A7E20: text on a material: a 2×2 texture to draw into, font settings in a 0xD7-byte entry.
void CObject::SetMaterialText(int index, const char* text, uint8_t size, const char* font, uint8_t fontSize,
                              uint8_t bold, uint32_t fontColor, uint32_t backColor, uint8_t align) {
    if (index > kMaxMaterials) return;
    if (m_pTexture[index]) {
        TextureDestroy(m_pTexture[index]);
        void* d3d = m_pD3DTexture[index];
        m_pTexture[index] = nullptr;
        if (d3d) m_pD3DTexture[index] = nullptr;
    }
    if (void* t = m_pTextTexture[index]) {
        auto vt = *reinterpret_cast<void***>(t);
        reinterpret_cast<unsigned long(__stdcall*)(void*)>(vt[2])(t);   // Release
        m_pTextTexture[index] = nullptr;
        m_bTextReady[index] = 0;
    }
    if (m_szText[index]) {
        samp::crt::Free(m_szText[index]);
        m_szText[index] = nullptr;
    }
    RwTexture* tex = TextureCreate(RasterCreate(2, 2, 0, 0));
    m_pTexture[index] = tex;
    if (!tex) return;
    ++tex->filterAddressing;
    char* copy = static_cast<char*>(samp::crt::Calloc(1, std::strlen(text) + 1));
    m_szText[index] = copy;
    std::strcpy(copy, text);
    ObjectMaterialText& e = m_materialText[index];
    e.index = static_cast<uint8_t>(index);
    e.size = size;
    std::strcpy(e.font, font);
    e.fontSize = fontSize;
    e.bold = bold != 0;
    e.fontColor = fontColor;
    e.backColor = backColor;
    e.align = align;
    m_color[index] = 0;
    m_nMaterialType[index] = 2;
    if (RwRaster* raster = m_pTexture[index]->raster) m_pD3DTexture[index] = RasterToD3DTexture(raster);
    m_bHasMaterials = 1;
}

namespace {
// 0x100A8240: RpClumpForAllAtomics callback: saves the original textures and material colors.
RpAtomic* __cdecl SaveAtomicMaterials(RpAtomic* atomic, CObject* o) {
    if (atomic->type != 1) return atomic;
    RpGeometry* geom = atomic->geometry;
    if (!geom || !o) return atomic;
    int n = geom->materialCount;
    if (n > kMaxMaterials) n = kMaxMaterials;
    o->m_originalGeometryFlags = geom->flags;
    for (int i = 0; i < n; ++i) {
        RpMaterial* mat = geom->materials[i];
        if (!mat) continue;
        o->m_pOriginalTexture[i] = mat->texture;
        o->m_originalColor[i] = mat->color;
    }
    o->m_bOriginalMaterialsSaved = 1;
    return atomic;
}

// 0x100A82C0: callback: puts the original textures and colors back.
RpAtomic* __cdecl RestoreAtomicMaterials(RpAtomic* atomic, CObject* o) {
    if (atomic->type != 1) return atomic;
    RpGeometry* geom = atomic->geometry;
    if (!geom || !o) return atomic;
    int n = geom->materialCount;
    if (n > kMaxMaterials) n = kMaxMaterials;
    for (int i = 0; i < n; ++i) {
        RpMaterial* mat = geom->materials[i];
        if (!mat) continue;
        if (o->m_pTexture[i] && mat->texture != o->m_pOriginalTexture[i]) mat->texture = o->m_pOriginalTexture[i];
        if (o->m_bColorsReplaced && o->m_color[i]) mat->color = o->m_originalColor[i];
    }
    geom->flags = o->m_originalGeometryFlags;
    o->m_bColorsReplaced = 0;
    o->m_bTexturesReplaced = 0;
    return atomic;
}

// 0x100A8680: an empty callback.
void* __cdecl NopAtomicCallback(void* atomic) { return atomic; }
}

// 0x100A8370: if the RW object has changed, saves its original materials; otherwise applies ours (callback 0x100A7FB0).
void CObject::ProcessMaterials() {
    if (!m_bHasMaterials) return;
    RwObject* rw = static_cast<RwObject*>(GetRwObject());
    if (!rw) return;
    if (m_pMaterialsOwner != rw) {
        m_bOriginalMaterialsSaved = 0;
        RwFrame* frame = rw->frame;
        if (!frame) return;
        FrameForAllObjects(frame, 0x100A8240, this);
        m_pMaterialsOwner = rw;
        m_bRenderedOnce = 0;
        return;
    }
    G<int>(0x101A2348) = 1;
    G<CObject*>(0x101A234C) = this;
    if (RwFrame* frame = rw->frame) FrameForAllObjects(frame, 0x100A7FB0, this);
}

// 0x100A8640
void CObject::Unk_100A8640() {
    for (int i = 0; i < kMaxMaterials; ++i) {
        void* t = m_pTextTexture[i];
        if (!t) continue;
        auto vt = *reinterpret_cast<void***>(t);
        reinterpret_cast<unsigned long(__stdcall*)(void*)>(vt[2])(t);   // Release
        m_pTextTexture[i] = nullptr;
        m_bTextReady[i] = 0;
    }
}

// 0x100A8690
void CObject::Unk_100A8690() {
    RwObject* rw = static_cast<RwObject*>(GetRwObject());
    if (!rw || m_nUnk1C3) return;
    RwFrame* frame = rw->frame;
    if (!frame) return;
    FrameForAllObjects(frame, 0x100A8680, this);
    m_nUnk1C3 = 1;
}

// 0x100A86D0
void CObject::DeleteRwObject() {
    CPhysicalGta* g = m_pGtaEntity;
    if (!IsGtaEntityValid()) return;
    GtaVCall<0x44>(g);
    samp::Cdecl<void>(0x553260, g);
}

// 0x100A8710: clears flag 1 of the model.
void CObject::Unk_100A8710() {
    if (!IsGtaEntityValid()) return;
    if (CModelInfoGta* mi = GetModelInfo(m_nModel)) *reinterpret_cast<uint32_t*>(&mi->flags) &= ~1u;
}

// 0x100A8740: center of the model's bounds in world coordinates.
void CObject::UpdateBoundCenter() {
    if (!IsGtaEntityValid()) return;
    MATRIX4X4 m;
    GetMatrix(&m);
    VECTOR c;
    if (GetModelBoundCenter(m_nModel, &c)) {
        game::orig::ProjectPoint(&m_center, &m, &c);
        return;
    }
    m_center = m.pos;
}

// 0x100A87B0
void CObject::Unk_100A87B0() {
    CPhysicalGta* g = m_pGtaEntity;
    if (!IsGtaEntityValid()) return;
    g->flags |= 0x10000000;
    GtaVCall<0x4C>(m_pGtaEntity);
    m_byteUnk1194 = 1;
}

// 0x100A87F0
void CObject::Unk_100A87F0() {
    CPhysicalGta* g = m_pGtaEntity;
    if (!IsGtaEntityValid() || !m_byteUnk1194) return;
    GtaVCall<0x50>(g, 1);
    m_byteUnk1194 = 0;
}

// 0x100A8840: the RW object's geometry has flag 8.
bool CObject::Unk_100A8840() {
    if (!IsGtaEntityValid()) return false;
    RwObject* rw = static_cast<RwObject*>(GetRwObject());
    if (!rw) return false;
    auto* atomic = reinterpret_cast<RpAtomic*>(rw->frame);   // the original treats the frame as an atomic
    if (!atomic || atomic->type != 1) return false;
    RpGeometry* geom = atomic->geometry;
    return geom && (geom->flags & 8);
}

// 0x100A8880: creates a GTA object (opcode 0x0107), visible between the hours from..to.
CObject* CObject::Construct(int model, float x, float y, float z, VECTOR rot, float drawDist, uint8_t a, uint8_t from, uint8_t to) {
    std::memset(reinterpret_cast<uint8_t*>(this) + 4, 0, 0x3C);
    m_attachedVehicle = 0xFFFF;
    m_attachedObject = 0xFFFF;
    m_byteUnk1193 = a;
    m_vtable = samp::VA(0x100ECD1C);   // vtable CObject
    m_pGtaEntity = nullptr;
    m_nGtaHandle = 0;
    m_attachOffset = {0, 0, 0};
    m_attachRotation = {0, 0, 0};
    m_bSyncRotation = 1;
    m_byteUnk1B4 = 0;
    m_byteUnk1194 = 0;
    m_byteUnkB9 = 0;
    m_nUnkBA = 0;
    m_byteUnk53 = 0;
    m_bTimed = 0;
    m_byteHourFrom = 0;
    m_byteHourTo = 0;
    if (from || to) {
        m_bTimed = 1;
        m_byteHourFrom = from;
        m_byteHourTo = to;
    }
    if (!IsValidModel(model)) model = 18631;
    CModelInfoGta* mi = GetModelInfo(model);
    m_bTransparent = (GetModelFlags(model) >> 1) & 1;
    if (drawDist != 0.0f && mi && ModelHasDrawDist(mi)) SetModelDrawDist(mi, drawDist);
    if (model < 0) {
        game::orig::UnprotectMemory(0x46977F, 1);
        G<uint8_t>(0x46977F) = 0x75;
    }
    int handle = 0;
    ScriptCommand(0x100ECC98, model, D(x), D(y), D(z), &handle);   // 0x0107 create_object
    if (model < 0) G<uint8_t>(0x46977F) = 0x7D;
    if (handle && GetObjectFromHandle(handle)) {
        m_pGtaEntity = GetObjectFromHandle(handle);
        m_nGtaHandle = handle;
        m_bCreated = 1;
        m_byteMoving = 0;
        m_fMoveSpeed = 0.0f;
        m_byteUnk1B6 = 0;
        m_dwMoveTime = 0;
        m_nModel = model;
        if (ModelHasDrawDist(mi)) {
            m_bModelHasDrawDistance = 1;
            m_fDrawDistance = GetModelDrawDist(mi);
        } else {
            m_bModelHasDrawDistance = 0;
            m_fDrawDistance = drawDist;
        }
        MATRIX4X4& m = m_attachMatrix;
        GetMatrix(&m);
        m.pos = {x, y, z};
        SetMatrix(m);
        SetRotation(&rot);
        SetFlag80000000();
        m_bVisible = 0;
        m_nFramesOutOfRange = 0;
        m_fRadius = GetModelColRadius(model);
        UpdateBoundCenter();
    }
    m_bRenderedOnce = 0;
    m_nUnk1C3 = 0;
    m_bHasMaterials = 0;
    m_bOriginalMaterialsSaved = 0;
    m_pMaterialsOwner = nullptr;
    m_bTexturesReplaced = 0;
    m_bColorsReplaced = 0;
    m_originalGeometryFlags = 0;
    m_nUnk1195 = 0;
    for (int i = 0; i < kMaxMaterials; ++i) {
        m_pOriginalTexture[i] = nullptr;
        m_pTexture[i] = nullptr;
        m_color[i] = 0;
        m_originalColor[i] = 0;
        m_nMaterialType[i] = 0;
        m_bTextReady[i] = 0;
        std::memset(&m_materialText[i], 0, sizeof(ObjectMaterialText));
        m_szText[i] = nullptr;
        m_pD3DTexture[i] = nullptr;
        m_pTextTexture[i] = nullptr;
    }
    return this;
}

void InjectObjectHooks() {
    RH_METHOD("CObject::CObject",              0x100A8880, &CObject::Construct);
    RH_METHOD("CObject::AddToWorldV",          0x100A7520, &CObject::AddToWorldV);
    RH_METHOD("CObject::Unk_100A7540",         0x100A7540, &CObject::Unk_100A7540);
    RH_METHOD("CObject::RemoveFromWorldV",     0x100A7570, &CObject::RemoveFromWorldV);
    RH_METHOD("CObject::Unk_100A7590",         0x100A7590, &CObject::Unk_100A7590);
    RH_METHOD("CObject::IsInTimeWindow",       0x100A76C0, &CObject::IsInTimeWindow);
    RH_METHOD("CObject::GetDistanceToTarget",  0x100A7730, &CObject::GetDistanceToTarget);
    RH_METHOD("CObject::AngleDifference",      0x100A7770, &CObject::AngleDifference);
    RH_METHOD("CObject::StopMoving",           0x100A77A0, &CObject::StopMoving);
    RH_METHOD("CObject::SetRotation",          0x100A7810, &CObject::SetRotation);
    RH_METHOD("CObject::SetAttachedVehicle",   0x100A7880, &CObject::SetAttachedVehicle);
    RH_METHOD("CObject::SetAttachedObject",    0x100A7910, &CObject::SetAttachedObject);
    RH_METHOD("CObject::AttachToVehicle",      0x100A79B0, &CObject::AttachToVehicle);
    RH_METHOD("CObject::AttachToObject",       0x100A7A30, &CObject::AttachToObject);
    RH_METHOD("CObject::Unk_100A7AB0",         0x100A7AB0, &CObject::Unk_100A7AB0);
    RH_METHOD("CObject::SetRotationMatrix",    0x100A7B30, &CObject::SetRotationMatrix);
    RH_METHOD("CObject::Unk_100A7C30",         0x100A7C30, &CObject::Unk_100A7C30);
    RH_METHOD("CObject::SetMaterial",          0x100A7CA0, &CObject::SetMaterial);
    RH_METHOD("CObject::SetMaterialText",      0x100A7E20, &CObject::SetMaterialText);
    RH_FN("CObject::SaveAtomicMaterials",      0x100A8240, &SaveAtomicMaterials);
    RH_FN("CObject::RestoreAtomicMaterials",   0x100A82C0, &RestoreAtomicMaterials);
    RH_METHOD("CObject::ProcessMaterials",     0x100A8370, &CObject::ProcessMaterials);
    RH_METHOD("CObject::Unk_100A8640",         0x100A8640, &CObject::Unk_100A8640);
    RH_FN("CObject::NopAtomicCallback",        0x100A8680, &NopAtomicCallback);
    RH_METHOD("CObject::Unk_100A8690",         0x100A8690, &CObject::Unk_100A8690);
    RH_METHOD("CObject::DeleteRwObject",       0x100A86D0, &CObject::DeleteRwObject);
    RH_METHOD("CObject::Unk_100A8710",         0x100A8710, &CObject::Unk_100A8710);
    RH_METHOD("CObject::UpdateBoundCenter",    0x100A8740, &CObject::UpdateBoundCenter);
    RH_METHOD("CObject::Unk_100A87B0",         0x100A87B0, &CObject::Unk_100A87B0);
    RH_METHOD("CObject::Unk_100A87F0",         0x100A87F0, &CObject::Unk_100A87F0);
    RH_METHOD("CObject::Unk_100A8840",         0x100A8840, &CObject::Unk_100A8840);
}
