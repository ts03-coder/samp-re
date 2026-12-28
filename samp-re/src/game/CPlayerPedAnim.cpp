// CPlayerPed: horn, voice, weapon skills, bone positions, animation sync,
// RpHAnim bone matrices, attached objects, debug labels for bones.
#include "CGame.h"
#include "GameObjects.h"
#include "GameTypes.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cstdio>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline CPedGta* GetPedFromRef(int h) { return samp::Stdcall<CPedGta*>(0x100B32E0, h); }
inline bool IsPedRefValid(CPlayerPed* p) { return GetPedFromRef(p->GtaHandle()) != nullptr; }
inline int GetTaskType(void* task) { return samp::Cdecl<int>(0x100B3810, task); }
inline void* GetSubTask(void* task) { return samp::Cdecl<void*>(0x100B37C0, task); }

// The GTA ped is alive (not the "empty" vtable 0x863C40) and has an RwObject.
inline void* PedClump(CPlayerPed* p) {
    CPedGta* g = p->m_pPed;
    if (!g || g->vtable == kPlaceableVtable) return nullptr;
    return g->rwObject;
}
inline bool PedAlive(CPlayerPed* p) {
    CPedGta* g = p->m_pPed;
    return g && g->vtable != kPlaceableVtable;
}
inline RpHAnimHierarchy* GetAnimHierarchy(void* clump) { return samp::Cdecl<RpHAnimHierarchy*>(0x734A40, clump); }   // GetAnimHierarchyFromSkinClump
inline int HAnimIDGetIndex(RpHAnimHierarchy* h, int node) {
    return samp::Cdecl<int>(G<int>(0x1026E870) == 1 ? 0x7C51A0 : 0x7C51E0, h, node);   // RpHAnimIDGetIndex (US/EU)
}
// Data of frame i in the hierarchy.
inline RpHAnimFrame* HAnimFrameData(RpHAnimHierarchy* h, int i) {
    RtAnimInterpolator* interpolator = h->interpolator;
    return reinterpret_cast<RpHAnimFrame*>(&interpolator->frames[interpolator->frameSize * i]);
}
inline void NoTailCall() { volatile int keep = 0; (void)keep; }
inline void GtaUpdateRpHAnim(CPedGta* g) { samp::Thiscall<void>(0x532B20, g); }   // CPed::UpdateRpHAnim

template <typename R, size_t Off, typename... A> R VCall(void* obj, A... a) {
    using Fn = R(__thiscall*)(void*, A...);
    return (*reinterpret_cast<Fn**>(obj))[Off / 4](obj, a...);
}

// 0x10117140: hand pose: {frame, quaternion} × 12.
struct HandBone { int node; float q[4]; };
}

// 0x100AD9E0: driver: the vehicle's horn flag follows the pad button.
void CPlayerPed::Unk_100AD9E0() {
    if (!m_pPed || !IsPedRefValid(this)) return;
    CPadGta* pad = m_bytePlayerNumber ? samp::Cdecl<CPadGta*>(0x100A6C90, static_cast<int>(m_bytePlayerNumber))
                                   : game::orig::GetPadState();
    CPedGta* g = m_pPed;
    CVehicleGta* veh = g->vehicle;
    if (veh && (g->pedFlags & 0x100) && veh->driver == g)
        veh->horn = pad->now.leftStickButton != 0;
}

// 0x100ADA50
const char* CPlayerPed::Unk_100ADA50() {
    if (!m_pPed) return nullptr;
    return IsPedRefValid(this) ? reinterpret_cast<const char*>(0xA9A7D8) : nullptr;
}

// 0x100ADA70: string of up to 8 characters passed to GTA's 0x49BBE0 (this isn't used).
void CPlayerPed::Unk_100ADA70(const char* s) {
    if (std::strlen(s) <= 8) samp::Cdecl<void>(0x49BBE0, s);
}

// 0x100ADAA0: unk78C of the GTA ped.
int CPlayerPed::Unk_100ADAA0() {
    if (!m_pPed || !IsPedRefValid(this)) return 0;
    return reinterpret_cast<int>(m_pPed->unk78C);
}

// 0x100ADAF0: copies a string (up to 31 characters) into the static buffer 0x1026B138 and points the GTA ped's +0x78C at it.
void CPlayerPed::Unk_100ADAF0(const char* s) {
    if (!m_pPed || !IsPedRefValid(this)) return;
    CPedGta* g = m_pPed;
    if (!s || !std::strlen(s)) {
        *reinterpret_cast<uint8_t*>(&g->unk78C) = 0;
        return;
    }
    if (std::strlen(s) > 0x1F) return;
    char* buf = reinterpret_cast<char*>(samp::VA(0x1026B138));
    std::memset(buf, 0, 0x20);
    std::strncpy(buf, s, 0x20);
    g->unk78C = buf;
}

// 0x100ADBC0: weapon skill (the local player, or a remote one by number).
void CPlayerPed::SetWeaponSkill(int skill, uint16_t level) {
    if (!m_bytePlayerNumber)
        samp::Stdcall<void>(0x1009C330, skill, static_cast<uint32_t>(level));
    else
        samp::Stdcall<void>(0x1009C300, static_cast<int>(m_bytePlayerNumber), skill, static_cast<uint32_t>(level));
}

// 0x100ADBF0 — CPed::GetBonePosition.
VECTOR* CPlayerPed::GetBonePosition(int bone, VECTOR* out) {
    if (!PedAlive(this)) return nullptr;
    return samp::Thiscall<VECTOR*>(0x5E4280, m_pPed, out, bone, 0);
}

// 0x100ADC40 — CPed::GetTransformedBonePosition.
VECTOR* CPlayerPed::GetTransformedBonePosition(int bone, VECTOR* out) {
    if (!PedAlive(this)) return nullptr;
    return samp::Thiscall<VECTOR*>(0x5E01C0, m_pPed, out, bone, 0);
}

// 0x100ADC90: clears the word at 0xB7CEDC.
void CPlayerPed::Unk_100ADC90() { G<uint16_t>(0xB7CEDC) = 0; }

// 0x100ADCA0 — 0x100B1510(clump, a, b) (→ GTA 0x4D34F0).
void* CPlayerPed::Unk_100ADCA0(int a, int b) {
    if (!m_pPed) return nullptr;
    void* rw = GetRwObject();
    if (!rw) return nullptr;
    return samp::Cdecl<void*>(0x100B1510, rw, a, b);
}

// 0x100ADCD0: CAnimManager::AddAnimation (1) / BlendAnimation (2) on the ped's clump.
void* CPlayerPed::Unk_100ADCD0(int type, int group, int anim, float delta) {
    void* clump = PedClump(this);
    if (!clump) return nullptr;
    if (type == 1) return samp::Cdecl<void*>(0x4D3AA0, clump, group, anim);
    if (type == 2) return samp::Cdecl<void*>(0x4D4610, clump, group, anim, delta);
    return nullptr;
}

// 0x100ADD40
int CPlayerPed::Unk_100ADD40() {
    if (!m_bytePlayerNumber) return 0;
    return samp::Stdcall<int>(0x100B3B40, static_cast<uint32_t>(m_bytePlayerNumber));
}

// 0x100ADD60: packs a named animation task into a sync dword:
// [0..15] animation id, [16..23] blend delta, [24] flag 2, [25] flag 0x40, [26] flag 0x80, [27] !flag 8, [28..29] sign of the time.
uint32_t CPlayerPed::EncodeAnimTask(void* task) {
    auto* t = static_cast<CTaskNamedAnimGta*>(task);
    int id = samp::Cdecl<int>(0x1009C6E0, t->library, t->animation);
    uint8_t delta = static_cast<uint8_t>(static_cast<int>(t->blendDelta));
    uint8_t flags = t->animFlags;
    uint32_t b24 = (flags & 2) ? 1 : 0;
    uint32_t b25 = (flags & 0x40) ? 1 : 0;
    uint32_t b26 = (flags & 0x80) ? 1 : 0;
    uint32_t b27 = (flags & 8) ? 0 : 1;
    int time = t->time;
    uint32_t sign = time > 0 ? 2 : (time == 0 ? 0 : 1);
    uint32_t r = ((((sign << 1 | b27) << 1 | b26) << 1 | b25) << 1 | b24);
    r = ((r << 8) | delta) << 16;
    return r | static_cast<uint32_t>(static_cast<int>(static_cast<int16_t>(id)));
}

// 0x100ADE10: the default animation (from globals 0x101513A8..B0) with flag 0x80000000.
uint32_t CPlayerPed::EncodeDefaultAnim() {
    int a = samp::Stdcall<int>(0x100B3BA0, G<int>(0x101513A8), G<int>(0x101513AC));
    int id = samp::Cdecl<int>(0x1009C8C0, a);
    uint8_t delta = static_cast<uint8_t>(static_cast<int>(G<float>(0x101513B0)));
    return ((static_cast<uint32_t>(delta) | 0xFFFF8000u) << 16) | static_cast<uint32_t>(static_cast<int>(static_cast<int16_t>(id)));
}

// 0x100ADE50: finds a named animation task (0x191 / 0x3A6) in the chain of subtasks.
void* CPlayerPed::FindNamedAnimTask() {
    void* t = m_pPed->intelligence->tasks[TASK_PRIMARY];
    while (t) {
        if (GetTaskType(t) == 0x191 || GetTaskType(t) == 0x3A6) return t;
        t = GetSubTask(t);
    }
    return nullptr;
}

// 0x100ADF00
uint32_t CPlayerPed::GetAnimation() {
    if (!PedClump(this)) return 0;
    if (void* t = FindNamedAnimTask()) return EncodeAnimTask(t);
    return EncodeDefaultAnim();
}

// 0x100ADF40: plays an animation from a sync dword ("LIB:ANIM").
void CPlayerPed::PlayAnimationById(uint32_t anim) {
    if (!PedClump(this)) return;
    uint32_t hi = anim >> 16;
    float delta = static_cast<float>(hi & 0xFF);
    hi >>= 8;
    int loop = hi & 1;
    int lockX = (hi >> 1) & 1;
    int lockY = (hi >> 2) & 1;
    int freeze = (hi >> 3) & 1;
    int time = 0;
    switch ((hi >> 4) & 3) {
        case 2: time = 1; break;
        case 1: time = -1; break;
        default: break;
    }
    const char* name = samp::Cdecl<const char*>(0x1009C7C0, anim);
    char lib[0x20] = {};
    char animName[0x20] = {};
    if (name) {
        if (const char* sep = std::strchr(name, ':')) {
            std::strncpy(lib, name, static_cast<size_t>(sep - name));
            std::strcpy(animName, sep + 1);
            ApplyAnimation(animName, lib, delta, loop, lockX, lockY, freeze, time);
        }
    }
    if (!std::memcmp(lib, "PARACHUTE", 10)) ProcessParachuteAnim(animName);
}

// 0x100AE0D0: RpHAnim node id of a ped bone.
int CPlayerPed::GetBoneNodeId(int bone) { return m_pPed->bones[bone]->nodeId; }

// 0x100AE100 / 0x100AE150 / 0x100AE1A0: fields of the clump's RpHAnim hierarchy.
int CPlayerPed::Unk_100AE100() {
    void* c = PedClump(this);
    return c ? GetAnimHierarchy(c)->flags : 0;
}
int CPlayerPed::Unk_100AE150() {
    void* c = PedClump(this);
    return c ? GetAnimHierarchy(c)->nodeCount : 0;
}
int CPlayerPed::Unk_100AE1A0() {
    void* c = PedClump(this);
    return c ? reinterpret_cast<int>(GetAnimHierarchy(c)->matrices) : 0;
}

// 0x100AE1F0: matrix of an RpHAnim node.
void CPlayerPed::GetNodeMatrix(MATRIX4X4* out, int node) {
    void* c = PedClump(this);
    if (!c) return;
    RpHAnimHierarchy* h = GetAnimHierarchy(c);
    int idx = HAnimIDGetIndex(h, node);
    std::memcpy(out, &h->matrices[idx], sizeof(MATRIX4X4));
}

// 0x100AE280: writes an RpHAnim node's matrix (clears flags 0x20003).
void CPlayerPed::SetNodeMatrix(MATRIX4X4* in, int node) {
    void* c = PedClump(this);
    if (!c) return;
    RpHAnimHierarchy* h = GetAnimHierarchy(c);
    int idx = HAnimIDGetIndex(h, node);
    MATRIX4X4* m = &h->matrices[idx];
    std::memcpy(m, in, sizeof(MATRIX4X4));
    m->flags &= 0xFFFDFFFC;
}

// 0x100AE320
void* CPlayerPed::GetFrameData(int i) {
    void* c = PedClump(this);
    if (!c) return nullptr;
    return HAnimFrameData(GetAnimHierarchy(c), i);
}

// 0x100AE380 / 0x100AE3C0: matrix of a ped bone.
void CPlayerPed::GetBoneMatrix(MATRIX4X4* out, int bone) { GetNodeMatrix(out, GetBoneNodeId(bone)); }
void CPlayerPed::SetBoneMatrix(MATRIX4X4* in, int bone) { SetNodeMatrix(in, GetBoneNodeId(bone)); }

// 0x100AE400
void CPlayerPed::UpdateRpHAnim() {
    if (m_pPed) GtaUpdateRpHAnim(m_pPed);
}

// 0x100AE420: applies the hand pose from table 0x10117140.
void CPlayerPed::ApplyHandPose() {
    for (const HandBone* e = reinterpret_cast<const HandBone*>(samp::VA(0x10117140));
         reinterpret_cast<uintptr_t>(e) + 4 < samp::VA(0x10117234); ++e) {
        void* c = PedClump(this);
        if (!c) continue;
        RpHAnimFrame* fd = HAnimFrameData(GetAnimHierarchy(c), e->node);
        if (fd) std::memcpy(fd, e->q, 0x10);
    }
    if (m_pPed) GtaUpdateRpHAnim(m_pPed);
}

// 0x100AE4D0: debug: a line between bones 5 and 6.
void CPlayerPed::Unk_100AE4D0() {
    MATRIX4X4 m5 = {}, m6 = {};
    GetNodeMatrix(&m5, GetBoneNodeId(5));
    GetNodeMatrix(&m6, GetBoneNodeId(6));
    samp::Stdcall<void>(0x100B40E0, m5.pos.X, m5.pos.Y, m5.pos.Z, m6.pos.X, m6.pos.Y, m6.pos.Z);
}

// 0x100AE5A0: has at least one attached object.
int CPlayerPed::Unk_100AE5A0() {
    for (int i = 0; i < 10; ++i)
        if (m_bAttachedObjectUsed[i] == 1) return 1;
    return 0;
}

// 0x100AE5C0: deletes the attached object in a slot.
void CPlayerPed::RemoveAttachedObject(int slot) {
    if (slot < 0 || slot >= 10 || m_bAttachedObjectUsed[slot] != 1) return;
    CObject*& obj = m_pAttachedObject[slot];
    if (obj) {
        VCall<void*, 0>(obj, 1);
        obj = nullptr;
    }
    std::memset(&m_attachedObjectInfo[slot], 0, sizeof(AttachedObjectInfo));
    m_bAttachedObjectUsed[slot] = 0;
}

// 0x100AE620
int CPlayerPed::IsAttachedSlotUsed(int slot) {
    if (slot < 0 || slot >= 10) return 0;
    return m_bAttachedObjectUsed[slot] == 1;
}

// 0x100AE650: matrix of bone 2, moved along the camera direction (×0.04) and up by 0.08.
void CPlayerPed::Unk_100AE650(MATRIX4X4* out) {
    GetNodeMatrix(out, GetBoneNodeId(2));
    float* aim = game::orig::GetLocalCameraAim();
    out->pos.X = static_cast<float>(static_cast<double>(aim[0]) * G<float>(0x100E928C) + out->pos.X);
    out->pos.Y = static_cast<float>(static_cast<double>(aim[1]) * G<float>(0x100E928C) + out->pos.Y);
    out->pos.Z = static_cast<float>(static_cast<double>(out->pos.Z) + G<float>(0x100ED234));
}

// 0x100AE6D0
void* CPlayerPed::GetTargetedEntity() {
    if (!PedClump(this)) return nullptr;
    return m_pPed->targetedEntity;
}

// 0x100AE700: debug: RpHAnim node numbers 0..63.
void CPlayerPed::DrawNodeIds() {
    CLabelRenderer* lr = samp::pLabelRenderer();
    if (!lr) return;
    lr->Begin();
    for (int i = 0; i < 0x40; ++i) {
        MATRIX4X4 m;
        GetNodeMatrix(&m, i);
        VECTOR pos = m.pos;
        char buf[0x100];
        std::sprintf(buf, "%d", i);
        samp::pLabelRenderer()->Draw(&pos, buf, 0xFFFFFFFF, 1, 0);
    }
    samp::pLabelRenderer()->End();
}

// 0x100AE790: debug: ped bone numbers 1..18.
void CPlayerPed::DrawBoneIds() {
    CLabelRenderer* lr = samp::pLabelRenderer();
    if (!lr) return;
    lr->Begin();
    for (int i = 1; i <= 0x12; ++i) {
        MATRIX4X4 m;
        GetNodeMatrix(&m, GetBoneNodeId(i));
        VECTOR pos = m.pos;
        char buf[0x100];
        std::sprintf(buf, "%d", i);
        samp::pLabelRenderer()->Draw(&pos, buf, 0xFFFFFFFF, 1, 0);
    }
    samp::pLabelRenderer()->End();
}

// 0x100AE860: debug: frame numbers 0..29 in world coordinates.
void CPlayerPed::DrawFrameIds() {
    if (!samp::pLabelRenderer()) return;
    MATRIX4X4 mat;
    GetMatrix(&mat);
    samp::pLabelRenderer()->Begin();
    for (int i = 0; i < 0x1E; ++i) {
        void* c = PedClump(this);
        if (!c) continue;
        RpHAnimFrame* fd = HAnimFrameData(GetAnimHierarchy(c), i);
        if (!fd) continue;
        VECTOR out;
        game::orig::ProjectPoint(&out, &mat, &fd->translation);
        VECTOR pos = out;
        char buf[0x100];
        std::sprintf(buf, "%d", i);
        samp::pLabelRenderer()->Draw(&pos, buf, 0xFFFFFFFF, 1, 0);
    }
    samp::pLabelRenderer()->End();
}

// 0x100AE960
void CPlayerPed::Unk_100AE960() {
    if (m_pPed) GtaUpdateRpHAnim(m_pPed);
    DrawNodeIds();
    NoTailCall();
}

// 0x100AE990: 1.0 − z (0x100B5010 on frame 0); 0 if there is no frame.
float CPlayerPed::Unk_100AE990() {
    void* fd = GetFrameData(0);
    if (!fd) return G<float>(0x100E5940);
    float f = 0.0f;
    VECTOR v = {0.0f, 0.0f, 0.0f};
    samp::Cdecl<void>(0x100B5010, fd, &v, &f);
    return static_cast<float>(G<float>(0x100E5B2C) - static_cast<double>(v.Z));
}

void InjectPlayerPedAnimHooks() {
    RH_METHOD("CPlayerPed::Unk_100AD9E0",               0x100AD9E0, &CPlayerPed::Unk_100AD9E0);
    RH_METHOD("CPlayerPed::Unk_100ADA50",               0x100ADA50, &CPlayerPed::Unk_100ADA50);
    RH_METHOD("CPlayerPed::Unk_100ADA70",               0x100ADA70, &CPlayerPed::Unk_100ADA70);
    RH_METHOD("CPlayerPed::Unk_100ADAA0",               0x100ADAA0, &CPlayerPed::Unk_100ADAA0);
    RH_METHOD("CPlayerPed::Unk_100ADAF0",               0x100ADAF0, &CPlayerPed::Unk_100ADAF0);
    RH_METHOD("CPlayerPed::SetWeaponSkill",             0x100ADBC0, &CPlayerPed::SetWeaponSkill);
    RH_METHOD("CPlayerPed::GetBonePosition",            0x100ADBF0, &CPlayerPed::GetBonePosition);
    RH_METHOD("CPlayerPed::GetTransformedBonePosition", 0x100ADC40, &CPlayerPed::GetTransformedBonePosition);
    RH_METHOD("CPlayerPed::Unk_100ADC90",               0x100ADC90, &CPlayerPed::Unk_100ADC90);
    RH_METHOD("CPlayerPed::Unk_100ADCA0",               0x100ADCA0, &CPlayerPed::Unk_100ADCA0);
    RH_METHOD("CPlayerPed::Unk_100ADCD0",               0x100ADCD0, &CPlayerPed::Unk_100ADCD0);
    RH_METHOD("CPlayerPed::Unk_100ADD40",               0x100ADD40, &CPlayerPed::Unk_100ADD40);
    RH_METHOD("CPlayerPed::EncodeAnimTask",             0x100ADD60, &CPlayerPed::EncodeAnimTask);
    RH_METHOD("CPlayerPed::EncodeDefaultAnim",          0x100ADE10, &CPlayerPed::EncodeDefaultAnim);
    RH_METHOD("CPlayerPed::FindNamedAnimTask",          0x100ADE50, &CPlayerPed::FindNamedAnimTask);
    RH_METHOD("CPlayerPed::GetAnimation",               0x100ADF00, &CPlayerPed::GetAnimation);
    RH_METHOD("CPlayerPed::PlayAnimationById",          0x100ADF40, &CPlayerPed::PlayAnimationById);
    RH_METHOD("CPlayerPed::GetBoneNodeId",              0x100AE0D0, &CPlayerPed::GetBoneNodeId);
    RH_METHOD("CPlayerPed::Unk_100AE100",               0x100AE100, &CPlayerPed::Unk_100AE100);
    RH_METHOD("CPlayerPed::Unk_100AE150",               0x100AE150, &CPlayerPed::Unk_100AE150);
    RH_METHOD("CPlayerPed::Unk_100AE1A0",               0x100AE1A0, &CPlayerPed::Unk_100AE1A0);
    RH_METHOD("CPlayerPed::GetNodeMatrix",              0x100AE1F0, &CPlayerPed::GetNodeMatrix);
    RH_METHOD("CPlayerPed::SetNodeMatrix",              0x100AE280, &CPlayerPed::SetNodeMatrix);
    RH_METHOD("CPlayerPed::GetFrameData",               0x100AE320, &CPlayerPed::GetFrameData);
    RH_METHOD("CPlayerPed::GetBoneMatrix",              0x100AE380, &CPlayerPed::GetBoneMatrix);
    RH_METHOD("CPlayerPed::SetBoneMatrix",              0x100AE3C0, &CPlayerPed::SetBoneMatrix);
    RH_METHOD("CPlayerPed::UpdateRpHAnim",              0x100AE400, &CPlayerPed::UpdateRpHAnim);
    RH_METHOD("CPlayerPed::ApplyHandPose",              0x100AE420, &CPlayerPed::ApplyHandPose);
    RH_METHOD("CPlayerPed::Unk_100AE4D0",               0x100AE4D0, &CPlayerPed::Unk_100AE4D0);
    RH_METHOD("CPlayerPed::Unk_100AE5A0",               0x100AE5A0, &CPlayerPed::Unk_100AE5A0);
    RH_METHOD("CPlayerPed::RemoveAttachedObject",       0x100AE5C0, &CPlayerPed::RemoveAttachedObject);
    RH_METHOD("CPlayerPed::IsAttachedSlotUsed",         0x100AE620, &CPlayerPed::IsAttachedSlotUsed);
    RH_METHOD("CPlayerPed::Unk_100AE650",               0x100AE650, &CPlayerPed::Unk_100AE650);
    RH_METHOD("CPlayerPed::GetTargetedEntity",          0x100AE6D0, &CPlayerPed::GetTargetedEntity);
    RH_METHOD("CPlayerPed::DrawNodeIds",                0x100AE700, &CPlayerPed::DrawNodeIds);
    RH_METHOD("CPlayerPed::DrawBoneIds",                0x100AE790, &CPlayerPed::DrawBoneIds);
    RH_METHOD("CPlayerPed::DrawFrameIds",               0x100AE860, &CPlayerPed::DrawFrameIds);
    RH_METHOD("CPlayerPed::Unk_100AE960",               0x100AE960, &CPlayerPed::Unk_100AE960);
    RH_METHOD("CPlayerPed::Unk_100AE990",               0x100AE990, &CPlayerPed::Unk_100AE990);
}
