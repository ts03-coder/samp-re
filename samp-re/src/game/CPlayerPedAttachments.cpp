// CPlayerPed: beer/cigarettes in hand, attached objects (processing, adding, removing),
// finger poses, constructor/destructor of a remote player's ped, aim markers.
#include "CGame.h"
#include "GameObjects.h"
#include "GameTypes.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../gui/CObjectEdit.h"
#include "../net/CNetGame.h"
#include "../net/CDownloader.h"
#include <cstring>

namespace {
using game::orig::ScriptCommand;
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uint8_t*& Ped(CPlayerPed* p) { return F<uint8_t*>(p, 0x2A4); }
inline uint8_t PlayerNum(CPlayerPed* p) { return F<uint8_t>(p, 0x2B0); }
inline double D(float f) { return static_cast<double>(f); }
inline double KD(uintptr_t a) { return G<double>(a); }
inline void* GetPedFromRef(int h) { return samp::Stdcall<void*>(0x100B32E0, h); }
inline bool IsPedRefValid(CPlayerPed* p) { return GetPedFromRef(p->GtaHandle()) != nullptr; }
inline void* GetObjectFromRef(int h) { return samp::Stdcall<void*>(0x100B33A0, h); }
inline int GetModelAnimGroup(int model) { return samp::Cdecl<int>(0x100B3870, model); }
inline void* PedClump(CPlayerPed* p) {
    uint8_t* g = Ped(p);
    if (!g || *reinterpret_cast<uintptr_t*>(g) == 0x863C40) return nullptr;
    return F<void*>(g, 0x18);
}
inline uint8_t* GetAnimHierarchy(void* clump) { return samp::Cdecl<uint8_t*>(0x734A40, clump); }
inline uint8_t* HAnimFrameData(uint8_t* h, int i) {
    uint8_t* arr = F<uint8_t*>(h, 0x20);
    return arr + F<int>(arr, 0x24) * i + 0x4C;
}
inline void GtaUpdateRpHAnim(uint8_t* g) { samp::Thiscall<void>(0x532B20, g); }
inline void RotateMatrixAxis(MATRIX4X4* m, int axis, float angle) { samp::Cdecl<void>(0x100B4F00, m, axis, angle); }
inline void RotateFrame(void* fd, int axis, float angle) { samp::Cdecl<void>(0x100B4F50, fd, axis, angle, 1); }
inline void NoTailCall() { volatile int keep = 0; (void)keep; }
template <typename R, size_t Off, typename... A> R VCall(void* obj, A... a) {
    using Fn = R(__thiscall*)(void*, A...);
    return (*reinterpret_cast<Fn**>(obj))[Off / 4](obj, a...);
}
inline AttachedObjectInfo* AttachInfo(CPlayerPed* p, int slot) {
    return reinterpret_cast<AttachedObjectInfo*>(reinterpret_cast<uint8_t*>(p) + 0x74 + slot * 0x34);
}
inline int& AttachUsed(CPlayerPed* p, int slot) { return F<int>(p, 0x4C + slot * 4); }
inline CObject*& AttachObj(CPlayerPed* p, int slot) { return F<CObject*>(p, 0x27C + slot * 4); }

// 0x101172A8: finger pose: {frame, quaternion} × 9.
struct HandBone { int node; float q[4]; };

// Beer/cigarette/wine (0x070A puts an object in the ped's hand, bone 6).
void AttachStuff(CPlayerPed* p, int model, double ox, double oy, double oz, int type, int& obj, const MATRIX4X4& m) {
    ScriptCommand(0x100ECE54, model, D(m.pos.X), D(m.pos.Y), D(m.pos.Z), &obj);
    if (!GetObjectFromRef(obj)) {
        obj = 0;
        return;
    }
    const char* none = reinterpret_cast<const char*>(samp::VA(0x100ED1D0));   // "NULL"
    ScriptCommand(0x100ED0E8, p->GtaHandle(), obj, ox, oy, oz, 6, 0x10, none, none, -1);
    F<int>(p, 0x2C1) = type;
}
}

// 0x100AFA40: put in hand: 1 beer (1543), 2 wine (1486), 3 cigarette (1546), 4 sprunk (1484).
void CPlayerPed::GiveStuff(int type) {
    int& obj = F<int>(this, 0x2C5);
    if (obj) Unk_100AD370();
    MATRIX4X4 m;
    GetMatrix(&m);
    switch (type) {
        case 4: AttachStuff(this, 0x5CD, KD(0x100E8DD8), KD(0x100E8DD8), KD(0x100E8DD8), 4, obj, m); break;
        case 1: AttachStuff(this, 0x607, KD(0x100ED258), KD(0x100ED260), KD(0x100ED268), 1, obj, m); break;
        case 2: AttachStuff(this, 0x5CE, KD(0x100ED258), KD(0x100ED260), KD(0x100ED250), 2, obj, m); break;
        case 3: AttachStuff(this, 0x60A, KD(0x100ED240), KD(0x100EA908), KD(0x100ED248), 3, obj, m); break;
        default: break;
    }
}

// 0x100AFCF0: attached objects follow the ped's bones (offset, rotation, scale).
void CPlayerPed::ProcessAttachedObjects() {
    bool animUpdated = false;
    for (int i = 0; i < 10; ++i) {
        if (AttachUsed(this, i) != 1) continue;
        CObject* obj = AttachObj(this, i);
        if (!obj || !F<void*>(obj, 0x40)) continue;
        if (!Unk_1009ECC0()) {
            obj->Teleport(0.0f, 0.0f, 0.0f);
            continue;
        }
        if (!animUpdated) {
            if (Ped(this)) GtaUpdateRpHAnim(Ped(this));
            animUpdated = true;
        }
        void* ent = F<void*>(obj, 0x40);
        VCall<void, 0xC>(ent);   // take it out of the world
        AttachedObjectInfo* info = AttachInfo(this, i);
        MATRIX4X4 m;
        GetNodeMatrix(&m, GetBoneNodeId(info->m_nBone));
        VECTOR pos;
        game::orig::ProjectPoint(&pos, &m, &info->m_offset);
        m.pos = pos;
        if (info->m_rotation.X != 0.0f) RotateMatrixAxis(&m, 0, info->m_rotation.X);
        if (info->m_rotation.Y != 0.0f) RotateMatrixAxis(&m, 1, info->m_rotation.Y);
        if (info->m_rotation.Z != 0.0f) RotateMatrixAxis(&m, 2, info->m_rotation.Z);
        samp::Cdecl<void>(0x100B50B0, &m, &info->m_scale);   // scale the matrix axes
        AttachObj(this, i)->SetMatrix(m);
        AttachObj(this, i)->UpdateRwFrame();
        VCall<void, 8>(ent);     // put it back into the world
    }
}

// 0x100AFED0: finger pose (table 0x101172A8) and bending the hands with the tilt of the hierarchy root.
void CPlayerPed::Unk_100AFED0() {
    for (const HandBone* e = reinterpret_cast<const HandBone*>(samp::VA(0x101172A8));
         reinterpret_cast<uintptr_t>(e) + 4 < samp::VA(0x10117360); ++e) {
        void* c = PedClump(this);
        if (!c) continue;
        uint8_t* fd = HAnimFrameData(GetAnimHierarchy(c), e->node);
        if (fd) std::memcpy(fd, e->q, 0x10);
    }
    float tilt = 0.0f;
    void* c = PedClump(this);
    uint8_t* fd0 = c ? F<uint8_t*>(GetAnimHierarchy(c), 0x20) + 0x4C : nullptr;
    if (fd0) {
        VECTOR v = {0.0f, 0.0f, 0.0f};
        tilt = 0.0f;
        samp::Cdecl<void>(0x100B5010, fd0, &v, &tilt);
        tilt = static_cast<float>(G<float>(0x100E5B2C) - static_cast<double>(v.Z));
    }
    bool female = (Ped(this) && GetModelAnimGroup(F<uint16_t>(Ped(this), 0x22)) == 5) ||
                  (Ped(this) && GetModelAnimGroup(F<uint16_t>(Ped(this), 0x22)) == 22);
    if (female) {
        if (void* cl = PedClump(this)) {
            if (uint8_t* f9 = HAnimFrameData(GetAnimHierarchy(cl), 9)) {
                RotateFrame(f9, 1, -6.25f);
                RotateFrame(f9, 0, 12.5f);
            }
        }
        if (void* cl = PedClump(this)) {
            if (uint8_t* f15 = HAnimFrameData(GetAnimHierarchy(cl), 15)) {
                RotateFrame(f15, 1, 6.25f);
                RotateFrame(f15, 0, -12.5f);
            }
        }
    } else if (Ped(this) && samp::Cdecl<int>(0x100B38F0, static_cast<int>(F<uint16_t>(Ped(this), 0x22))) == 0x7C) {
        if (void* f9 = GetFrameData(9)) {
            RotateFrame(f9, 1, 10.0f);
            RotateFrame(f9, 0, 25.0f);
        }
        if (void* f15 = GetFrameData(15)) {
            RotateFrame(f15, 1, -10.0f);
            RotateFrame(f15, 0, -25.0f);
        }
    } else {
        tilt = static_cast<float>(static_cast<double>(tilt) + G<float>(0x100EC2BC));
        if (void* f9 = GetFrameData(9)) {
            RotateFrame(f9, 1, static_cast<float>(static_cast<double>(tilt) * G<float>(0x100ED278)));
            RotateFrame(f9, 0, static_cast<float>(static_cast<double>(tilt) * G<float>(0x100ED274)));
        }
        if (void* f15 = GetFrameData(15)) {
            RotateFrame(f15, 1, static_cast<float>(static_cast<double>(tilt) * G<float>(0x100EA114)));
            RotateFrame(f15, 0, static_cast<float>(static_cast<double>(tilt) * G<float>(0x100ED270)));
        }
    }
    if (Ped(this)) GtaUpdateRpHAnim(Ped(this));
}

// 0x100B0220: deletes all attached objects.
void CPlayerPed::Unk_100B0220() {
    for (int i = 0; i < 10; ++i) {
        if (AttachUsed(this, i) != 1) continue;
        if (CObject*& obj = AttachObj(this, i)) {
            VCall<void*, 0>(obj, 1);
            obj = nullptr;
        }
        std::memset(AttachInfo(this, i), 0, 0x34);
        AttachUsed(this, i) = 0;
    }
}

// 0x100B0280: attaches an object to a bone (SetPlayerAttachedObject).
void CPlayerPed::SetAttachedObject(int slot, AttachedObjectInfo* info) {
    if (!PedClump(this) || slot < 0 || slot >= 10 || info->m_nBone <= 0 || info->m_nBone > 0x12) return;
    if (IsAttachedSlotUsed(slot)) RemoveAttachedObject(slot);
    MATRIX4X4 m;
    GetMatrix(&m);
    AttachedObjectInfo* dst = AttachInfo(this, slot);
    std::memcpy(dst, info, 0x34);
    if (dst->m_nModel < 0) {
        auto* dl = samp::Var<CDownloader*>(samp::addr::pDownloader);
        if (dl && dl->IsCustomModel(dst->m_nModel) && !dl->Unk_1000CE50(dst->m_nModel) &&
            !samp::Var<CDownloader*>(samp::addr::pDownloader)->Unk_1000CFE0(dst->m_nModel))
            dst->m_nModel = 0x48C7;
    }
    CObject* obj = nullptr;
    if (void* mem = samp::crt::New(0x119C))
        obj = static_cast<CObject*>(mem)->Construct(dst->m_nModel, m.pos.X, m.pos.Y, m.pos.Z, dst->m_rotation, 200.0f, 1, 0, 0);
    AttachObj(this, slot) = obj;
    if (info->m_color1) obj->SetMaterial(-1, 0, nullptr, nullptr, info->m_color1);
    if (info->m_color2) AttachObj(this, slot)->SetMaterial(-1, 1, nullptr, nullptr, info->m_color2);
    AttachObj(this, slot)->SetUsesCollision(0);
    AttachUsed(this, slot) = 1;
}

// 0x100B0450: CPlayerPed::CPlayerPed: ped of player num (0x0053 create_player + 0x01F5 get_player_char).
CPlayerPed* CPlayerPed::ConstructRemote(uint8_t num, int skin, float x, float y, float z, float rot) {
    std::memset(reinterpret_cast<uint8_t*>(this) + 4, 0, 0x3C);
    F<uintptr_t>(this, 0) = samp::VA(0x100ED0FC);
    int player = num;
    int handle = 0;
    Ped(this) = nullptr;
    F<int>(this, 0x44) = 0;
    ScriptCommand(0x100ECD50, &player, D(x), D(y), D(z), &handle);
    ScriptCommand(0x100ECD64, &player, &handle);
    F<int>(this, 0x44) = handle;
    uint8_t* g = static_cast<uint8_t*>(GetPedFromRef(handle));
    Ped(this) = g;
    F<uint8_t*>(this, 0x40) = g;
    F<uint8_t>(this, 0x2B0) = num;
    samp::Stdcall<void>(0x100B3A90, static_cast<uint32_t>(num), g);
    ScriptCommand(0x100ECF80, GtaHandle(), 1);
    ScriptCommand(0x100ECE2C, GtaHandle(), 0, 0, 1, 0, 0);
    ScriptCommand(0x100ECE40, GtaHandle(), 0);
    if (CNetGame* ng = samp::pNetGame()) {
        int money = ng->m_pSettings->m_nDeadDropMoney;
        ScriptCommand(0x100ECF94, GtaHandle(), 0);
        ScriptCommand(0x100ECF94, GtaHandle(), money);
    }
    F<int>(this, 0x2A8) = 1;
    F<int>(this, 0x2AC) = 1;
    F<int>(this, 0x2CD) = 0;
    F<int>(this, 0x2B9) = 0;
    F<int>(this, 0x48) = 0;
    F<int>(this, 0x2E6) = 0;
    F<int>(this, 0x2D2) = 0;
    F<int>(this, 0x2F2) = 0;
    F<int>(this, 0x2DE) = 0;
    F<int>(this, 0x2E2) = 0;
    SetModelIndex(skin);
    if (Ped(this) && IsPedRefValid(this)) {
        F<float>(Ped(this), 0x55C) = samp::Cdecl<float>(0x100B50E0, rot);   // DegToHeading
        F<float>(Ped(this), 0x558) = samp::Cdecl<float>(0x100B50E0, rot);
    }
    samp::Cdecl<void>(0x100A6CA0, static_cast<int>(PlayerNum(this)));
    F<int>(this, 0x2C1) = 0;
    F<int>(this, 0x2C5) = 0;
    F<int>(this, 0x2C9) = 0;
    F<uint8_t>(this, 0x2F6) = 0;
    F<uint8_t>(this, 0x2F7) = 0;
    F<uint8_t>(this, 0x2F8) = 0;
    F<int>(this, 0x329) = 0;
    std::memset(reinterpret_cast<uint8_t*>(this) + 0x2FD, 0, 0x2C);
    MATRIX4X4 m;
    GetMatrix(&m);
    m.pos.X = x;
    m.pos.Y = y;
    m.pos.Z = static_cast<float>(static_cast<double>(z) + G<float>(0x100ED238));
    SetMatrix(m);
    for (int i = 0; i < 10; ++i) {
        AttachUsed(this, i) = 0;
        AttachObj(this, i) = nullptr;
        std::memset(AttachInfo(this, i), 0, 0x34);
    }
    F<int>(this, 0x2F9) = 0;
    F<int>(this, 0x329) = 0;
    std::memset(reinterpret_cast<uint8_t*>(this) + 0x2FD, 0, 0x2C);
    return this;
}

// 0x100B0710: deletes the GTA ped of a remote player (parachute, objects, vehicle, then the ped).
void CPlayerPed::Destroy() {
    uint8_t* g = Ped(this);
    samp::Cdecl<void>(0x100A6CA0, static_cast<int>(PlayerNum(this)));
    samp::Stdcall<void>(0x100B3A90, static_cast<uint32_t>(PlayerNum(this)), nullptr);
    if (!Ped(this) || !IsPedRefValid(this) || *reinterpret_cast<uintptr_t*>(Ped(this)) == 0x863C40) {
        Ped(this) = nullptr;
        F<void*>(this, 0x40) = nullptr;
        F<int>(this, 0x44) = 0;
        return;
    }
    if (int& para = F<int>(this, 0x2B9)) {
        ScriptCommand(0x100ED00C, para, 0.0, 0.0, 0.0, 0);   // 0x0682 detach
        ScriptCommand(0x100ECFF8, F<int>(this, 0x2B9));
        F<int>(this, 0x2B9) = 0;
    }
    if (Unk_100AE5A0()) Unk_100B0220();
    if (F<int>(this, 0x2C1)) Unk_100AD370();
    if (F<uint32_t>(Ped(this), 0x46C) & 0x100) Unk_100ABCE0(100.0f, 100.0f, 10.0f);
    F<int>(F<uint8_t*>(g, 0x480), 0x4C) = 0;
    VCall<void, 0>(g, 1);
    Ped(this) = nullptr;
    F<void*>(this, 0x40) = nullptr;
}

// 0x100B0850: what the crosshair points at (camera modes 0x35/0x37/0x41): the entity under the ray and the point.
void* CPlayerPed::GetAimEntity(VECTOR* out) {
    void* entity = nullptr;
    if (!Ped(this)) return nullptr;
    uint8_t mode = PlayerNum(this) ? game::orig::GetPlayerCameraMode(PlayerNum(this)) : game::orig::GetLocalCameraMode();
    if (mode != 0x35 && mode != 0x37 && mode != 0x41) return nullptr;
    VECTOR target, fire;
    GetAimTarget(&fire, &target);
    uint8_t colPoint[0x30];
    samp::Cdecl<bool>(0x100B3280, &fire, &target, colPoint, &entity, 0, 1, 1, 1, 0, 0, 0, 0);
    if (entity) *out = *reinterpret_cast<VECTOR*>(colPoint);
    return entity;
}

namespace {
// Marker object (+0x2F9) at the aim point. Created on the first hit, deleted when there is no target.
void UpdateAimMarker(CPlayerPed* p, bool hit, const VECTOR& at, int model) {
    CObject*& marker = F<CObject*>(p, 0x2F9);
    if (!hit) {
        if (marker) {
            VCall<void*, 0>(marker, 1);
            marker = nullptr;
        }
        return;
    }
    if (!marker) {
        VECTOR rot = {0.0f, 0.0f, 0.0f};
        samp::Cdecl<void>(0x100CB8A9, samp::Cdecl<uint32_t>(0x100CAB0B, 0));   // srand(time(0)) from the original CRT
        marker = samp::pGame()->NewObject(model, 0.0f, 0.0f, 0.0f, rot, 200.0f, 0, 0);
        marker->SetUsesCollision(0);
        VCall<void, 4>(marker);
    }
    marker->Teleport(at.X, at.Y, at.Z);
}
}

// 0x100B0900: sniper scope marker (model 19282).
void CPlayerPed::Unk_100B0900() {
    VECTOR at;
    bool hit = GetSniperTarget(&at) != nullptr;
    UpdateAimMarker(this, hit, at, 0x4B52);
    NoTailCall();
}

// 0x100B09E0: hand poses for this frame.
void CPlayerPed::ProcessHandPoses() {
    if (F<int>(this, 0x2DE)) Unk_100AFED0();
    if (F<int>(this, 0x2E2)) ApplyHandPose();
}

// 0x100B0A10: destructor.
void CPlayerPed::Destruct() {
    F<uintptr_t>(this, 0) = samp::VA(0x100ED0FC);
    Destroy();
    F<uintptr_t>(this, 0) = samp::VA(0x100EC28C);
}

// 0x100B0B40: scalar deleting destructor (vtable slot 0).
CPlayerPed* CPlayerPed::ScalarDelete(uint8_t flags) {
    Destruct();
    if (flags & 1) samp::crt::Delete(this);
    return this;
}

// 0x100B0A60: aim marker (model 3065).
void CPlayerPed::Unk_100B0A60() {
    VECTOR at;
    bool hit = GetAimEntity(&at) != nullptr;
    UpdateAimMarker(this, hit, at, 0xBF9);
    NoTailCall();
}

void InjectPlayerPedAttachmentsHooks() {
    RH_METHOD("CPlayerPed::GiveStuff",              0x100AFA40, &CPlayerPed::GiveStuff);
    RH_METHOD("CPlayerPed::ProcessAttachedObjects", 0x100AFCF0, &CPlayerPed::ProcessAttachedObjects);
    RH_METHOD("CPlayerPed::Unk_100AFED0",           0x100AFED0, &CPlayerPed::Unk_100AFED0);
    RH_METHOD("CPlayerPed::Unk_100B0220",           0x100B0220, &CPlayerPed::Unk_100B0220);
    RH_METHOD("CPlayerPed::SetAttachedObject",      0x100B0280, &CPlayerPed::SetAttachedObject);
    RH_METHOD("CPlayerPed::ConstructRemote",        0x100B0450, &CPlayerPed::ConstructRemote);
    RH_METHOD("CPlayerPed::Destroy",                0x100B0710, &CPlayerPed::Destroy);
    RH_METHOD("CPlayerPed::GetAimEntity",           0x100B0850, &CPlayerPed::GetAimEntity);
    RH_METHOD("CPlayerPed::Unk_100B0900",           0x100B0900, &CPlayerPed::Unk_100B0900);
    RH_METHOD("CPlayerPed::ProcessHandPoses",       0x100B09E0, &CPlayerPed::ProcessHandPoses);
    RH_METHOD("CPlayerPed::Destruct",               0x100B0A10, &CPlayerPed::Destruct);
    RH_METHOD("CPlayerPed::Unk_100B0A60",           0x100B0A60, &CPlayerPed::Unk_100B0A60);
    RH_METHOD("CPlayerPed::ScalarDelete",           0x100B0B40, &CPlayerPed::ScalarDelete);
}
