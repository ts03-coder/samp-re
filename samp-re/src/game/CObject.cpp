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
constexpr uintptr_t kPlaceableVtbl = 0x863C40;
constexpr float kDegToRad = 0.0174532924f;   // 0x100EC4F8
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uint8_t* Gta(CObject* o) { return F<uint8_t*>(o, 0x40); }
inline bool Valid(const uint8_t* g) { return g && *reinterpret_cast<const uintptr_t*>(g) != kPlaceableVtbl; }
inline double D(float f) { return static_cast<double>(f); }
template <size_t Off, typename... A> inline void GtaVCall(void* g, A... a) {
    auto vt = *reinterpret_cast<void***>(g);
    reinterpret_cast<void(__thiscall*)(void*, A...)>(vt[Off / 4])(g, a...);
}

// Models and RenderWare (samp.dll functions).
inline void* GetModelInfo(int model)        { return samp::Stdcall<void*>(0x100A71B0, model); }
inline int   IsValidModel(int model)        { return samp::Stdcall<int>(0x100B3CE0, model); }
inline uint8_t GetModelFlags(int model)     { return samp::Stdcall<uint8_t>(0x100B5C10, model); }
inline int   ModelHasDrawDist(void* mi)     { return samp::Stdcall<int>(0x100B3C50, mi); }
inline void  SetModelDrawDist(void* mi, float d) { samp::Stdcall<void>(0x100B3CC0, mi, d); }
inline float GetModelDrawDist(void* mi)     { return samp::Stdcall<float>(0x100B3CD0, mi); }
inline void* GetObjectFromHandle(int h)     { return samp::Stdcall<void*>(0x100B33A0, h); }
inline float GetModelColRadius(int model)   { return samp::Cdecl<float>(0x100B5AD0, model); }
inline int   GetModelBoundCenter(int model, VECTOR* out) { return samp::Cdecl<int>(0x100B5B80, model, out); }
inline void  RotateMatrixAxis(MATRIX4X4* m, int axis, float angle) { samp::Cdecl<void>(0x100B4F00, m, axis, angle); }
inline void  TextureDestroy(void* t)        { samp::Cdecl<void>(0x100B30D0, t); }
inline void* TextureRead(const char* txd, const char* name) { return samp::Cdecl<void*>(0x100B23D0, txd, name); }
inline void  TextureLoadTxd(const char* a, const char* b, int c) { samp::Cdecl<void>(0x100B2300, a, b, c); }
inline uint16_t GetModelRefCount(int model) { return samp::Stdcall<uint16_t>(0x100B3E70, model); }
inline void* RasterCreate(int w, int h, int d, int f) { return samp::Cdecl<void*>(0x100B0E40, w, h, d, f); }
inline void* TextureCreate(void* raster)    { return samp::Cdecl<void*>(0x100B0E90, raster); }
inline void* RasterToD3DTexture(void* r)    { return samp::Stdcall<void*>(0x100B0CA0, r); }
inline void  ClumpForAllAtomics(void* clump, uintptr_t cb, void* data) { samp::Cdecl<void>(0x100B0C30, clump, samp::VA(cb), data); }

inline float NormalizeAngle(float a) { return samp::Cdecl<float>(0x100B4050, a); }
constexpr int kMaxMaterials = 16;
// Material arrays (16 elements each).
inline void*& MatOrigTexture(CObject* o, int i) { return F<void*>(o, 0x1D7 + i * 4); }
inline void*& MatTexture(CObject* o, int i)     { return F<void*>(o, 0x217 + i * 4); }
inline uint32_t& MatColor(CObject* o, int i)    { return F<uint32_t>(o, 0x257 + i * 4); }
inline uint32_t& MatOrigColor(CObject* o, int i){ return F<uint32_t>(o, 0x297 + i * 4); }
inline int& MatType(CObject* o, int i)          { return F<int>(o, 0x2DB + i * 4); }
inline int& MatUnk31B(CObject* o, int i)        { return F<int>(o, 0x31B + i * 4); }
inline char*& MatText(CObject* o, int i)        { return F<char*>(o, 0x10CB + i * 4); }
inline void*& MatD3DTexture(CObject* o, int i)  { return F<void*>(o, 0x110B + i * 4); }
inline void*& MatTextTexture(CObject* o, int i) { return F<void*>(o, 0x114B + i * 4); }
inline uint8_t* MatTextEntry(CObject* o, int i) { return reinterpret_cast<uint8_t*>(o) + 0x35B + i * 0xD7; }
}

// 0x100A7520 — vtable[1]
void CObject::AddToWorldV() {
    uint8_t* g = Gta(this);
    if (Valid(g)) samp::Stdcall<void>(0x100B3290, g);   // CWorld::Add
}

// 0x100A7540
int CObject::Unk_100A7540() {
    uint8_t* g = Gta(this);
    return Valid(g) && F<void*>(g, 0x18) && F<uint8_t>(this, 0x48) ? 1 : 0;
}

// 0x100A7570 — vtable[2]
void CObject::RemoveFromWorldV() {
    uint8_t* g = Gta(this);
    if (Valid(g)) samp::Stdcall<void>(0x100B32B0, g);   // CWorld::Remove
}

// 0x100A7590: matrix axes at the moment of attaching, turned by the attachment angles; the speeds are cleared.
void CObject::Unk_100A7590() {
    if (F<uint16_t>(this, 0xC0) == 0xFFFF || F<uint8_t>(this, 0xDA)) return;
    auto& m = G<MATRIX4X4>(0x101A2308);
    GetMatrix(&m);
    m.right = F<VECTOR>(this, 0x11B);
    m.up = F<VECTOR>(this, 0x12B);
    m.at = F<VECTOR>(this, 0x13B);
    RotateMatrixAxis(&m, 0, F<float>(this, 0xCE));
    RotateMatrixAxis(&m, 1, F<float>(this, 0xD2));
    RotateMatrixAxis(&m, 2, F<float>(this, 0xD6));
    SetMatrix(m);
    SetTurnSpeedVector(G<VECTOR>(0x101A2354));
    SetMoveSpeedVector(G<VECTOR>(0x101A2354));
}

// 0x100A76C0: the object is visible from hour 0x119A to hour 0x119B (the range may cross midnight).
bool CObject::IsInTimeWindow() {
    uint8_t hour = 0, minute = 0;
    if (!F<uint8_t>(this, 0x1199)) return false;
    if (CGame* game = samp::pGame()) game->GetWorldTime(&hour, &minute);
    uint8_t from = F<uint8_t>(this, 0x119A);
    uint8_t to = F<uint8_t>(this, 0x119B);
    if (to > from) return hour >= from && hour < to;
    if (to == from) return false;
    return hour >= from || hour < to;
}

// 0x100A7730: distance from the matrix position to the movement target (+0x10B).
double CObject::GetDistanceToTarget(MATRIX4X4* m) {
    double dz = D(m->pos.Z) - F<float>(this, 0x113);
    double dy = D(m->pos.Y) - F<float>(this, 0x10F);
    double dx = D(m->pos.X) - F<float>(this, 0x10B);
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
    F<uint8_t>(this, 0x1AF) &= 0xFE;
}

// 0x100A7810
void CObject::SetRotation(VECTOR* rot) {
    if (!Gta(this) || !GetObjectFromHandle(GtaHandle())) return;
    ScriptCommand(0x100ECCAC, GtaHandle(), D(rot->X), D(rot->Y), D(rot->Z));   // 0x0453 set_object_rotation
    F<VECTOR>(this, 0xAD) = *rot;
}

// 0x100A7880
void CObject::SetAttachedVehicle(uint16_t id, VECTOR* offset, VECTOR* rot) {
    F<uint16_t>(this, 0xBE) = id;
    if (id == 0xFFFF) {
        F<VECTOR>(this, 0xC2) = {0, 0, 0};
        F<VECTOR>(this, 0xCE) = {0, 0, 0};
        return;
    }
    F<VECTOR>(this, 0xC2) = *offset;
    F<VECTOR>(this, 0xCE) = *rot;
}

// 0x100A7910
void CObject::SetAttachedObject(uint16_t id, VECTOR* offset, VECTOR* rot, uint8_t sync) {
    F<uint16_t>(this, 0xC0) = id;
    if (id == 0xFFFF) {
        F<VECTOR>(this, 0xC2) = {0, 0, 0};
        F<VECTOR>(this, 0xCE) = {0, 0, 0};
        F<uint8_t>(this, 0xDA) = 1;
        return;
    }
    F<VECTOR>(this, 0xC2) = *offset;
    F<VECTOR>(this, 0xCE) = *rot;
    F<uint8_t>(this, 0xDA) = sync;
}

// 0x100A79B0: opcode 0x0681 attach_object_to_car (unless already attached, 0x0685).
void CObject::AttachToVehicle(CEntity* vehicle) {
    if (ScriptCommand(0x100ECCD4, GtaHandle())) return;
    const VECTOR& o = F<VECTOR>(this, 0xC2);
    const VECTOR& r = F<VECTOR>(this, 0xCE);
    ScriptCommand(0x100ECCC0, GtaHandle(), vehicle->GtaHandle(), D(o.X), D(o.Y), D(o.Z), D(r.X), D(r.Y), D(r.Z));
}

// 0x100A7A30: opcode 0x069A attach_object_to_object.
void CObject::AttachToObject(CEntity* object) {
    if (ScriptCommand(0x100ECCD4, GtaHandle())) return;
    const VECTOR& o = F<VECTOR>(this, 0xC2);
    const VECTOR& r = F<VECTOR>(this, 0xCE);
    ScriptCommand(0x100ECCE8, GtaHandle(), object->GtaHandle(), D(o.X), D(o.Y), D(o.Z), D(r.X), D(r.Y), D(r.Z));
}

// 0x100A7AB0: GTA method 0x54D570 (pos, rotation in radians).
void CObject::Unk_100A7AB0(void* a, VECTOR* pos, VECTOR* rotDeg) {
    uint8_t* g = Gta(this);
    if (!g || !a) return;
    float rx = static_cast<float>(D(rotDeg->X) * kDegToRad);
    float ry = static_cast<float>(D(rotDeg->Y) * kDegToRad);
    float rz = static_cast<float>(D(rotDeg->Z) * kDegToRad);
    samp::Thiscall<void>(0x54D570, g, a, pos->X, pos->Y, pos->Z, rx, ry, rz);
}

// 0x100A7B30: stores the angles and builds a 3×3 rotation matrix (+0xDB, rows of 0x10 bytes).
void CObject::SetRotationMatrix(float rx, float ry, float rz) {
    double a = D(rx) * kDegToRad;
    F<float>(this, 0xAD) = rx;
    F<float>(this, 0xB1) = ry;
    F<float>(this, 0xB5) = rz;
    float bf = static_cast<float>(D(ry) * kDegToRad);
    float cf = static_cast<float>(D(rz) * kDegToRad);
    float cosA = static_cast<float>(std::cos(a));
    double sinA = std::sin(a);
    double cosB = std::cos(D(bf)), sinB = std::sin(D(bf));
    double cosC = std::cos(D(cf)), sinC = std::sin(D(cf));
    float sinCf = static_cast<float>(sinC);
    double sCsA = sinC * sinA;
    float cCsAf = static_cast<float>(cosC * sinA);
    F<float>(this, 0xDB) = static_cast<float>(cosC * cosB - sCsA * sinB);
    F<float>(this, 0xDF) = static_cast<float>(cCsAf * sinB + sinCf * cosB);
    F<float>(this, 0xE3) = static_cast<float>(-(sinB * cosA));
    F<float>(this, 0xEB) = static_cast<float>(-(sinCf * cosA));
    F<float>(this, 0xEF) = static_cast<float>(cosC * cosA);
    F<float>(this, 0xF3) = static_cast<float>(sinA);
    F<float>(this, 0xFB) = static_cast<float>(sCsA * cosB + cosC * sinB);
    F<float>(this, 0xFF) = static_cast<float>(sinCf * sinB - cCsAf * cosB);
    F<float>(this, 0x103) = static_cast<float>(cosB * cosA);
}

// 0x100A7C30
int CObject::Unk_100A7C30() {
    uint16_t objId = F<uint16_t>(this, 0xC0);
    if (objId != 0xFFFF) {
        CNetGame* ng = samp::pNetGame();
        if (!ng || !ng->m_pPools->m_pObject || objId > MAX_OBJECTS) return 0;
        CObjectPool* op = ng->m_pPools->m_pObject;
        if (!op->m_bNotEmpty[objId] || !op->m_pObject[objId]) return 0;
        return F<uint8_t>(op->m_pObject[objId], 0x1AF) & 1 ? 1 : 0;
    }
    if (F<uint16_t>(this, 0xBE) != 0xFFFF) return 1;
    return F<uint8_t>(this, 0x1AF) & 1;
}

// 0x100A7CA0: a material: texture txd/texture of the given model (0 is the empty "blanktex") and a color.
void CObject::SetMaterial(int model, int index, const char* txd, const char* texture, uint32_t color) {
    if (index > kMaxMaterials) return;
    if (model > 0 && !IsValidModel(model)) return;
    if (MatTexture(this, index)) {
        TextureDestroy(MatTexture(this, index));
        void* d3d = MatD3DTexture(this, index);
        MatTexture(this, index) = nullptr;
        if (d3d) MatD3DTexture(this, index) = nullptr;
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
        MatTexture(this, index) = loaded ? TextureRead(txd, texture) : nullptr;
        if (!GetModelRefCount(model) && samp::pGame()->IsModelLoaded(model)) samp::pGame()->ReleaseModel(model, false);
    } else if (model == 0) {
        void*& blank = G<void*>(0x101A2350);
        if (!blank) {
            TextureLoadTxd("blanktex", "blanktex", 1);
            blank = TextureRead("blanktex", "blanktex");
        }
        MatTexture(this, index) = blank;
    }
    MatColor(this, index) = color;
    MatType(this, index) = 1;
    F<int>(this, 0x118B) = 1;
}

// 0x100A7E20: text on a material: a 2×2 texture to draw into, font settings in a 0xD7-byte entry.
void CObject::SetMaterialText(int index, const char* text, uint8_t size, const char* font, uint8_t fontSize,
                              uint8_t bold, uint32_t fontColor, uint32_t backColor, uint8_t align) {
    if (index > kMaxMaterials) return;
    if (MatTexture(this, index)) {
        TextureDestroy(MatTexture(this, index));
        void* d3d = MatD3DTexture(this, index);
        MatTexture(this, index) = nullptr;
        if (d3d) MatD3DTexture(this, index) = nullptr;
    }
    if (void* t = MatTextTexture(this, index)) {
        auto vt = *reinterpret_cast<void***>(t);
        reinterpret_cast<unsigned long(__stdcall*)(void*)>(vt[2])(t);   // Release
        MatTextTexture(this, index) = nullptr;
        MatUnk31B(this, index) = 0;
    }
    if (MatText(this, index)) {
        samp::crt::Free(MatText(this, index));
        MatText(this, index) = nullptr;
    }
    void* tex = TextureCreate(RasterCreate(2, 2, 0, 0));
    MatTexture(this, index) = tex;
    if (!tex) return;
    ++F<int>(tex, 0x50);   // refCount
    char* copy = static_cast<char*>(samp::crt::Calloc(1, std::strlen(text) + 1));
    MatText(this, index) = copy;
    std::strcpy(copy, text);
    uint8_t* e = reinterpret_cast<uint8_t*>(this) + index * 0xD7;
    reinterpret_cast<uint8_t*>(this)[(index + 4) * 0xD7] = static_cast<uint8_t>(index);
    e[0x3E5] = size;
    std::strcpy(reinterpret_cast<char*>(e + 0x3E6), font);
    e[0x427] = fontSize;
    e[0x428] = bold != 0;
    *reinterpret_cast<uint32_t*>(e + 0x429) = fontColor;
    *reinterpret_cast<uint32_t*>(e + 0x42D) = backColor;
    e[0x431] = align;
    MatColor(this, index) = 0;
    MatType(this, index) = 2;
    if (void* raster = *static_cast<void**>(MatTexture(this, index))) MatD3DTexture(this, index) = RasterToD3DTexture(raster);
    F<int>(this, 0x118B) = 1;
}

namespace {
// 0x100A8240: RpClumpForAllAtomics callback: saves the original textures and material colors.
uint8_t* __cdecl SaveAtomicMaterials(uint8_t* atomic, CObject* o) {
    if (atomic[0] != 1) return atomic;
    uint8_t* geom = F<uint8_t*>(atomic, 0x18);
    if (!geom || !o) return atomic;
    int n = F<int>(geom, 0x24);
    if (n > kMaxMaterials) n = kMaxMaterials;
    F<uint32_t>(o, 0x2D7) = F<uint32_t>(geom, 8);
    for (int i = 0; i < n; ++i) {
        uint32_t* mat = F<uint32_t**>(geom, 0x20)[i];
        if (!mat) continue;
        MatOrigTexture(o, i) = reinterpret_cast<void*>(mat[0]);
        MatOrigColor(o, i) = mat[1];
    }
    F<int>(o, 0x1C7) = 1;
    return atomic;
}

// 0x100A82C0: callback: puts the original textures and colors back.
uint8_t* __cdecl RestoreAtomicMaterials(uint8_t* atomic, CObject* o) {
    if (atomic[0] != 1) return atomic;
    uint8_t* geom = F<uint8_t*>(atomic, 0x18);
    if (!geom || !o) return atomic;
    int n = F<int>(geom, 0x24);
    if (n > kMaxMaterials) n = kMaxMaterials;
    for (int i = 0; i < n; ++i) {
        uint32_t* mat = F<uint32_t**>(geom, 0x20)[i];
        if (!mat) continue;
        if (MatTexture(o, i) && mat[0] != reinterpret_cast<uint32_t>(MatOrigTexture(o, i)))
            mat[0] = reinterpret_cast<uint32_t>(MatOrigTexture(o, i));
        if (F<int>(o, 0x1CF) && MatColor(o, i)) mat[1] = MatOrigColor(o, i);
    }
    F<uint32_t>(geom, 8) = F<uint32_t>(o, 0x2D7);
    F<int>(o, 0x1CF) = 0;
    F<int>(o, 0x1CB) = 0;
    return atomic;
}

// 0x100A8680: an empty callback.
void* __cdecl NopAtomicCallback(void* atomic) { return atomic; }
}

// 0x100A8370: if the RW object has changed, saves its original materials; otherwise applies ours (callback 0x100A7FB0).
void CObject::ProcessMaterials() {
    if (!F<int>(this, 0x118B)) return;
    uint8_t* rw = static_cast<uint8_t*>(GetRwObject());
    if (!rw) return;
    if (F<uint8_t*>(this, 0x1D3) != rw) {
        F<int>(this, 0x1C7) = 0;
        void* clump = F<void*>(rw, 4);
        if (!clump) return;
        ClumpForAllAtomics(clump, 0x100A8240, this);
        F<uint8_t*>(this, 0x1D3) = rw;
        F<int>(this, 0x118F) = 0;
        return;
    }
    G<int>(0x101A2348) = 1;
    G<CObject*>(0x101A234C) = this;
    if (void* clump = F<void*>(rw, 4)) ClumpForAllAtomics(clump, 0x100A7FB0, this);
}

// 0x100A8640
void CObject::Unk_100A8640() {
    for (int i = 0; i < kMaxMaterials; ++i) {
        void* t = MatTextTexture(this, i);
        if (!t) continue;
        auto vt = *reinterpret_cast<void***>(t);
        reinterpret_cast<unsigned long(__stdcall*)(void*)>(vt[2])(t);   // Release
        MatTextTexture(this, i) = nullptr;
        MatUnk31B(this, i) = 0;
    }
}

// 0x100A8690
void CObject::Unk_100A8690() {
    uint8_t* rw = static_cast<uint8_t*>(GetRwObject());
    if (!rw || F<int>(this, 0x1C3)) return;
    void* clump = F<void*>(rw, 4);
    if (!clump) return;
    ClumpForAllAtomics(clump, 0x100A8680, this);
    F<int>(this, 0x1C3) = 1;
}

// 0x100A86D0
void CObject::DeleteRwObject() {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return;
    GtaVCall<0x44>(g);
    samp::Cdecl<void>(0x553260, g);
}

// 0x100A8710: clears flag 1 of the model (CBaseModelInfo +0x12).
void CObject::Unk_100A8710() {
    if (!Valid(Gta(this))) return;
    if (uint8_t* mi = static_cast<uint8_t*>(GetModelInfo(F<int>(this, 0x4E)))) F<uint32_t>(mi, 0x12) &= ~1u;
}

// 0x100A8740: center of the model's bounds in world coordinates (+0x5C).
void CObject::UpdateBoundCenter() {
    if (!Valid(Gta(this))) return;
    MATRIX4X4 m;
    GetMatrix(&m);
    VECTOR c;
    if (GetModelBoundCenter(F<int>(this, 0x4E), &c)) {
        game::orig::ProjectPoint(&F<VECTOR>(this, 0x5C), &m, &c);
        return;
    }
    F<VECTOR>(this, 0x5C) = m.pos;
}

// 0x100A87B0
void CObject::Unk_100A87B0() {
    uint8_t* g = Gta(this);
    if (!Valid(g)) return;
    F<uint32_t>(g, 0x1C) |= 0x10000000;
    GtaVCall<0x4C>(Gta(this));
    F<uint8_t>(this, 0x1194) = 1;
}

// 0x100A87F0
void CObject::Unk_100A87F0() {
    uint8_t* g = Gta(this);
    if (!Valid(g) || !F<uint8_t>(this, 0x1194)) return;
    GtaVCall<0x50>(g, 1);
    F<uint8_t>(this, 0x1194) = 0;
}

// 0x100A8840: the RW object's geometry has flag 8.
bool CObject::Unk_100A8840() {
    if (!Valid(Gta(this))) return false;
    uint8_t* rw = static_cast<uint8_t*>(GetRwObject());
    if (!rw) return false;
    uint8_t* clump = F<uint8_t*>(rw, 4);
    if (!clump || clump[0] != 1) return false;
    uint8_t* geom = F<uint8_t*>(clump, 0x18);
    return geom && (F<uint8_t>(geom, 8) & 8);
}

// 0x100A8880: creates a GTA object (opcode 0x0107), visible between the hours from..to.
CObject* CObject::Construct(int model, float x, float y, float z, VECTOR rot, float drawDist, uint8_t a, uint8_t from, uint8_t to) {
    std::memset(reinterpret_cast<uint8_t*>(this) + 4, 0, 0x3C);
    F<uint16_t>(this, 0xBE) = 0xFFFF;
    F<uint16_t>(this, 0xC0) = 0xFFFF;
    F<uint8_t>(this, 0x1193) = a;
    F<uintptr_t>(this, 0) = samp::VA(0x100ECD1C);   // vtable CObject
    F<void*>(this, 0x40) = nullptr;
    F<int>(this, 0x44) = 0;
    std::memset(reinterpret_cast<uint8_t*>(this) + 0xC2, 0, 0x18);
    F<uint8_t>(this, 0xDA) = 1;
    F<uint8_t>(this, 0x1B4) = 0;
    F<uint8_t>(this, 0x1194) = 0;
    F<uint8_t>(this, 0xB9) = 0;
    F<int>(this, 0xBA) = 0;
    F<uint8_t>(this, 0x53) = 0;
    F<uint8_t>(this, 0x1199) = 0;
    F<uint8_t>(this, 0x119A) = 0;
    F<uint8_t>(this, 0x119B) = 0;
    if (from || to) {
        F<uint8_t>(this, 0x1199) = 1;
        F<uint8_t>(this, 0x119A) = from;
        F<uint8_t>(this, 0x119B) = to;
    }
    if (!IsValidModel(model)) model = 18631;
    void* mi = GetModelInfo(model);
    F<uint8_t>(this, 0x6C) = (GetModelFlags(model) >> 1) & 1;
    if (drawDist != 0.0f && mi && ModelHasDrawDist(mi)) SetModelDrawDist(mi, drawDist);
    if (model < 0) {
        game::orig::UnprotectMemory(0x46977F, 1);
        G<uint8_t>(0x46977F) = 0x75;
    }
    int handle = 0;
    ScriptCommand(0x100ECC98, model, D(x), D(y), D(z), &handle);   // 0x0107 create_object
    if (model < 0) G<uint8_t>(0x46977F) = 0x7D;
    if (handle && GetObjectFromHandle(handle)) {
        F<void*>(this, 0x40) = GetObjectFromHandle(handle);
        F<int>(this, 0x44) = handle;
        F<uint8_t>(this, 0x48) = 1;
        F<uint8_t>(this, 0x1AF) = 0;
        F<int>(this, 0x1B0) = 0;
        F<uint8_t>(this, 0x1B6) = 0;
        F<int>(this, 0x163) = 0;
        F<int>(this, 0x4E) = model;
        if (ModelHasDrawDist(mi)) {
            F<uint8_t>(this, 0x52) = 1;
            F<float>(this, 0x54) = GetModelDrawDist(mi);
        } else {
            F<uint8_t>(this, 0x52) = 0;
            F<float>(this, 0x54) = drawDist;
        }
        MATRIX4X4& m = F<MATRIX4X4>(this, 0x11B);
        GetMatrix(&m);
        m.pos = {x, y, z};
        SetMatrix(m);
        SetRotation(&rot);
        SetFlag80000000();
        F<uint8_t>(this, 0x49) = 0;
        F<int>(this, 0x4A) = 0;
        F<float>(this, 0x58) = GetModelColRadius(model);
        UpdateBoundCenter();
    }
    F<int>(this, 0x118F) = 0;
    F<int>(this, 0x1C3) = 0;
    F<int>(this, 0x118B) = 0;
    F<int>(this, 0x1C7) = 0;
    F<int>(this, 0x1D3) = 0;
    F<int>(this, 0x1CB) = 0;
    F<int>(this, 0x1CF) = 0;
    F<int>(this, 0x2D7) = 0;
    F<int>(this, 0x1195) = 0;
    for (int i = 0; i < kMaxMaterials; ++i) {
        MatOrigTexture(this, i) = nullptr;
        MatTexture(this, i) = nullptr;
        MatColor(this, i) = 0;
        MatOrigColor(this, i) = 0;
        MatType(this, i) = 0;
        MatUnk31B(this, i) = 0;
        std::memset(MatTextEntry(this, i), 0, 0xD7);
        MatText(this, i) = nullptr;
        MatD3DTexture(this, i) = nullptr;
        MatTextTexture(this, i) = nullptr;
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
