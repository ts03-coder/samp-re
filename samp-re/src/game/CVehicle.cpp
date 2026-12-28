// CVehicle (samp.dll) (0x100B6030–0x100B6C10): helpers that come before the class (camera "up" vector,
// distance to the player, quaternions), loading 2DFX for a custom model, the first vehicle methods.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cmath>
#include <cstring>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline CVehicleGta* GetVehicleFromRef(int h) { return samp::Stdcall<CVehicleGta*>(0x100B3340, h); }
inline CPedGta* FindPlayerPedGta() { return samp::Cdecl<CPedGta*>(0x100B33D0); }
// samp.dll's CRT: samp itself frees the 2DFX array, so it has to come from the same heap.
inline void* SampNew(size_t n) { return samp::Cdecl<void*>(0x100C6B0A, n); }
inline void SampDelete(void* p) { samp::Cdecl<void>(0x100C6CC3, p); }
inline void* SampCalloc(size_t n, size_t s) { return samp::Cdecl<void*>(0x100C71BA, n, s); }
inline void SampFree(void* p) { samp::Cdecl<void>(0x100C7275, p); }
// Memory reader (see CMemReader in TxdAndPools.cpp): +0 buffer, +4 position, +8 size, +0xC end, +0xD owns the buffer.
#pragma pack(push, 1)
struct MemReader {
    uint8_t* buf;
    uint32_t pos, size;
    uint8_t eof, owns;
    uint32_t unkE, unk12;
    uint8_t unk16;
    void Read(void* dst, int n) { samp::Thiscall<void>(0x100BB050, this, dst, n); }
    void Skip(uint32_t n) {
        uint32_t p = pos + n;
        if (p < size) {
            pos = p;
        } else {
            pos = size;
            eof = 1;
        }
    }
    void Release() {
        if (owns && buf) {
            SampFree(buf);
            buf = nullptr;
        }
        SampDelete(this);
    }
};
#pragma pack(pop)
static_assert(sizeof(MemReader) == 0x17);

// GTA's C2dEffect: a light (type 0) and type 10. The array in a model's info has 0x40 bytes for each.
struct EffectLight {
    VECTOR   pos;                  // +0x00
    uint32_t type;                 // +0x0C
    uint32_t color;                // +0x10
    float    coronaFarClip;        // +0x14
    float    pointLightRange;      // +0x18
    float    coronaSize;           // +0x1C
    float    shadowSize;           // +0x20
    uint16_t flags;                // +0x24
    uint8_t  coronaFlashType;      // +0x26
    uint8_t  coronaReflection;     // +0x27
    uint8_t  coronaFlareType;      // +0x28
    uint8_t  shadowMultiplier;     // +0x29
    uint8_t  shadowZDistance;      // +0x2A
    uint8_t  offset[3];            // +0x2B
    void*    coronaTexture;        // +0x30
    void*    shadowTexture;        // +0x34
};
VALIDATE_SIZE(EffectLight, 0x38);
struct EffectType10 {
    VECTOR   pos;                  // +0x00
    uint32_t type;                 // +0x0C
    VECTOR   vectors[3];           // +0x10
    uint8_t  direction;            // +0x34
};
constexpr size_t kEffectSize = 0x40;
template <typename T> void ReadValue(MemReader* r, T& out) {
    T v = {};
    r->Read(&v, sizeof(T));
    out = v;
}
}

namespace game {
// 0x100B6070: camera "up" vector for the direction front (its horizontal part turned by −90°).
void __stdcall CalcCameraUp(const VECTOR* f, VECTOR* up) {
    double a = std::atan2(static_cast<double>(f->X), static_cast<double>(f->Y)) - 1.5707963705062866;
    double s = std::sin(a), c = std::cos(a);
    up->X = static_cast<float>(f->Y * 0.0f - c * f->Z);
    up->Y = static_cast<float>(s * f->Z - f->X * 0.0f);
    up->Z = static_cast<float>(c * f->X - s * f->Y);
}
// 0x100B60C0: the GTA entity is within 200 m of the player horizontally and its position passes 0x410CE0.
int __stdcall IsNearPlayer(CEntityGta* e) {
    MATRIX4X4* pm = (*reinterpret_cast<CPedGta**>(0xB7CD98))->matrix;
    MATRIX4X4* em = e->matrix;
    G<MATRIX4X4*>(0x1026BC58) = pm;
    G<MATRIX4X4*>(0x1026BC5C) = em;
    if (!pm || !em) return 0;
    double dx = static_cast<double>(pm->pos.X) - em->pos.X;
    double dy = static_cast<double>(pm->pos.Y) - em->pos.Y;
    double d = dy * dy + dx * dx;
    G<float>(0x1026B904) = static_cast<float>(d);
    if (!(d <= 40000.0f)) return 0;
    return samp::Cdecl<uint8_t>(0x410CE0, &em->pos, 0) ? 1 : 0;
}
// 0x100B6160: quaternion that turns a into b (half angle through (1 + a·b) / 2), then normalized.
void __cdecl QuaternionFromVectorsHalf(QUATERNION* out, const VECTOR* a, const VECTOR* b) {
    double cx = static_cast<double>(b->Z) * a->Y - static_cast<double>(b->Y) * a->Z;
    double cy = static_cast<double>(b->X) * a->Z - static_cast<double>(b->Z) * a->X;
    float cz = static_cast<float>(static_cast<double>(b->Y) * a->X - static_cast<double>(b->X) * a->Y);
    float d = static_cast<float>(static_cast<double>(a->X) * b->X + static_cast<double>(b->Z) * a->Z + static_cast<double>(b->Y) * a->Y);
    out->X = static_cast<float>(cx * 0.5f);
    out->Y = static_cast<float>(cy * 0.5f);
    out->Z = cz * 0.5f;
    out->W = static_cast<float>((static_cast<double>(d) + 1.0f) * 0.5f);
    samp::Cdecl<void>(0x100B4C70, out);
}
// 0x100B61F0: RwMatrix from a quaternion (0x100B4680).
void __cdecl QuaternionToMatrix(const QUATERNION* q, MATRIX4X4* m) {
    samp::Cdecl<void>(0x100B4680, q->W, q->X, q->Y, q->Z, &m->right.X, &m->right.Y, &m->right.Z, &m->up.X, &m->up.Y,
                      &m->up.Z, &m->at.X, &m->at.Y, &m->at.Z);
}
// 0x100B6240: 2DFX of a custom model: lights (type 0, 0x4C/0x50 bytes) and type 10 (0x28 bytes) go into the array
// {count; entries of 0x40} at +0x78 of the model info. If there are no suitable entries, the reader is
// never freed (a leak in the original).
void __cdecl Load2dEffects(uint8_t* data, uint32_t dataSize, CModelInfoGta* mi) {
    auto* r = static_cast<MemReader*>(SampNew(sizeof(MemReader)));
    if (r) {
        r->buf = data;
        r->size = dataSize;
        r->pos = 0;
        r->eof = 0;
        r->owns = 0;
        r->unk16 = 0;
        r->unk12 = 0;
        r->unkE = 0;
    }
    uint32_t count = 0;
    r->Read(&count, 4);
    if (!count || count > 0x80) {
        if (r) r->Release();
        return;
    }
    uint32_t wanted = 0;
    float pos[3];
    uint32_t type, size;
    for (uint32_t i = count; i && !r->eof; --i) {
        r->Read(pos, 12);
        type = 0;
        r->Read(&type, 4);
        size = 0;
        r->Read(&size, 4);
        if (type == 0 ? (size == 0x50 || size == 0x4C) : (type == 10 && size == 0x28)) ++wanted;
        r->Skip(size);
    }
    if (!wanted) return;
    auto* arr = static_cast<uint32_t*>(SampCalloc(1, wanted * kEffectSize + 4));
    arr[0] = wanted;
    uint32_t tmp = 0;
    r->pos = 0;
    r->eof = 0;
    r->Read(&tmp, 4);
    uint8_t* out = reinterpret_cast<uint8_t*>(arr + 1);
    uint32_t filled = 0;
    while (!r->eof) {
        r->Read(pos, 12);
        type = 0;
        r->Read(&type, 4);
        size = 0;
        r->Read(&size, 4);
        if (type == 0 && (size == 0x50 || size == 0x4C)) {
            EffectLight light = {};
            std::memcpy(&light.pos, pos, 12);
            light.type = 0;
            ReadValue(r, light.color);
            ReadValue(r, light.coronaFarClip);
            ReadValue(r, light.pointLightRange);
            ReadValue(r, light.coronaSize);
            ReadValue(r, light.shadowSize);
            ReadValue(r, light.coronaFlashType);
            ReadValue(r, light.coronaReflection);
            ReadValue(r, light.coronaFlareType);
            ReadValue(r, light.shadowMultiplier);
            uint8_t flagsLo = 0;
            r->Read(&flagsLo, 1);
            char corona[0x41] = {}, shadow[0x41] = {};
            r->Read(corona, 0x18);
            r->Read(shadow, 0x18);
            ReadValue(r, light.shadowZDistance);
            uint8_t flagsHi = 0;
            r->Read(&flagsHi, 1);
            light.flags = static_cast<uint16_t>((flagsHi << 8) + flagsLo);
            uint8_t pad = 0;
            if (size == 0x50) {
                for (uint8_t& offset : light.offset) {
                    r->Read(&pad, 1);
                    offset = pad;
                    pad = 0;
                }
                r->Read(&pad, 1);
                pad = 0;
            } else {
                light.offset[0] = 0;
                light.offset[1] = 0;
                light.offset[2] = 100;
            }
            r->Read(&pad, 1);
            if (std::strlen(corona)) light.coronaTexture = samp::Cdecl<void*>(0x100B23D0, "particle", corona);
            if (std::strlen(shadow)) light.shadowTexture = samp::Cdecl<void*>(0x100B23D0, "particle", shadow);
            std::memcpy(out, &light, sizeof(light));
        } else if (type == 10 && size == 0x28) {
            EffectType10 effect = {};
            std::memcpy(&effect.pos, pos, 12);
            effect.type = 10;
            for (VECTOR& v : effect.vectors) r->Read(&v, sizeof(VECTOR));
            uint32_t dir = 0;
            r->Read(&dir, 4);
            effect.direction = static_cast<uint8_t>(dir);
            std::memcpy(out, &effect, 0x35);
        } else {
            r->Skip(size);
            continue;
        }
        ++filled;
        out += kEffectSize;
        if (filled == wanted) break;
    }
    if (filled) {
        arr[0] = filled;
        mi->effects2d = arr;
    } else {
        SampFree(arr);
    }
    r->Release();
}
} // namespace game

// ---- CVehicle ----
// 0x100B6800: opcode 0x0840 link_car_to_interior.
void CVehicle::LinkToInterior(int interior) {
    if (GetVehicleFromRef(m_nGtaHandle)) ScriptCommand(0x100ED660, m_nGtaHandle, interior);
}
// 0x100B6830
void CVehicle::RefreshGtaVehicle() {
    if (!m_pVehicle) return;
    CVehicleGta* v = GetVehicleFromRef(m_nGtaHandle);
    m_pVehicle = v;
    m_pGtaEntity = v;
}
// 0x100B6850: has a driver who is a human player's ped (flag 0x100, type 0).
int CVehicle::Unk_100B6850() {
    if (!m_pVehicle || !GetVehicleFromRef(m_nGtaHandle) || !m_pVehicle) return 0;
    CPedGta* d = m_pVehicle->driver;
    return d && (d->pedFlags & 0x100) && !d->pedType ? 1 : 0;
}
// 0x100B68A0: the driver or any of the 7 passengers.
int CVehicle::HasOccupants() {
    CVehicleGta* v = m_pVehicle;
    if (!v) return 0;
    if (v->driver) return 1;
    for (int i = 0; i < 7; ++i)
        if (v->passengers[i]) return 1;
    return 0;
}
// 0x100B6900: invulnerability: 0x02AC set_car_immunities and 0x053F set_car_tires_vulnerable.
void CVehicle::Unk_100B6900(int v) {
    if (!m_pVehicle || !GetVehicleFromRef(m_nGtaHandle)) return;
    if (m_pVehicle->vtable == kPlaceableVtable) return;
    if (v) {
        ScriptCommand(0x100ED55C, m_nGtaHandle, 1, 1, 1, 1, 1);
        ScriptCommand(0x100ED64C, m_nGtaHandle, 0);
        m_bInvulnerable = 1;
    } else {
        ScriptCommand(0x100ED55C, m_nGtaHandle, 0, 0, 0, 0, 0);
        ScriptCommand(0x100ED64C, m_nGtaHandle, 1);
        m_bInvulnerable = 0;
    }
}
// 0x100B69A0: opcode 0x0519 lock_car_position.
void CVehicle::SetPositionLocked(int v) {
    if (m_pVehicle) ScriptCommand(0x100ED5C0, m_nGtaHandle, v ? 1 : 0);
}
// 0x100B69E0: bit 0x20 of the GTA vehicle's flags.
void CVehicle::SetFlag428_20(int v) {
    if (!m_pVehicle) return;
    uint8_t& f = m_pVehicle->flags1;
    f = v ? (f | 0x20) : (f & 0xDF);
}
// 0x100B6A10 / 0x100B6A30
float CVehicle::GetHealth() { return m_pVehicle ? m_pVehicle->health : 0.0f; }
void CVehicle::SetHealth(float h) {
    if (m_pVehicle) m_pVehicle->health = h;
}
// 0x100B6A50: colors: set on the GTA vehicle right away (+0x434/+0x435) and kept in +0x79/+0x7A to apply again later.
void CVehicle::SetColor(int c1, int c2) {
    if (m_pVehicle && GetVehicleFromRef(m_nGtaHandle)) {
        m_pVehicle->primaryColor = static_cast<uint8_t>(c1);
        m_pVehicle->secondaryColor = static_cast<uint8_t>(c2);
    }
    m_byteColor2 = static_cast<uint8_t>(c2);
    m_byteColor1 = static_cast<uint8_t>(c1);
    m_bColorChanged = 1;
}
// 0x100B6AA0: restores our colors if the GTA vehicle has changed them.
void CVehicle::Unk_100B6AA0() {
    if (!m_pVehicle || !GetVehicleFromRef(m_nGtaHandle) || !m_bColorChanged || m_bInModShop) return;
    uint8_t c1 = m_byteColor1;
    if (c1 == m_pVehicle->primaryColor && m_byteColor2 == m_pVehicle->secondaryColor) return;
    m_pVehicle->primaryColor = c1;
    m_pVehicle->secondaryColor = m_byteColor2;
}
// 0x100B6B00
int CVehicle::GetVehicleSubtype() { return m_pVehicle ? samp::Cdecl<int>(0x100B5950, m_pVehicle) : 0; }
// 0x100B6B20 / 0x100B6B40: opcodes 0x02BF is_car_sunk / 0x0119 is_car_wrecked.
int CVehicle::Unk_100B6B20() { return m_pVehicle ? ScriptCommand(0x100ED534, m_nGtaHandle) : 0; }
int CVehicle::IsWrecked() { return m_pVehicle ? ScriptCommand(0x100ED548, m_nGtaHandle) : 0; }
// 0x100B6B60: the local player is driving.
int CVehicle::Unk_100B6B60() {
    if (!m_pVehicle) return 0;
    CPedGta* p = FindPlayerPedGta();
    return m_pVehicle->driver == p ? 1 : 0;
}
// 0x100B6B90: the local player is in this vehicle.
int CVehicle::Unk_100B6B90() {
    if (!m_pVehicle) return 0;
    CPedGta* p = FindPlayerPedGta();
    return p && (p->pedFlags & 0x100) && m_pVehicle == p->vehicle ? 1 : 0;
}
// 0x100B6BD0: a train or a tram (538, 570, 537, 569, 449).
int CVehicle::Unk_100B6BD0() {
    if (!m_pVehicle) return 0;
    int m = m_pVehicle->modelIndex;
    return m == 538 || m == 570 || m == 537 || m == 569 || m == 449;
}
// 0x100B6C10: a vehicle with a turret (Rhino 432, RC Tiger 564, Firetruck 407, SWAT 601).
int CVehicle::Unk_100B6C10() {
    int m = GetModelIndex();
    return m == 432 || m == 564 || m == 407 || m == 601;
}

void InjectVehicleHooks() {
    RH_FN("game::CalcCameraUp",               0x100B6070, &game::CalcCameraUp);
    RH_FN("game::IsNearPlayer",               0x100B60C0, &game::IsNearPlayer);
    RH_FN("game::QuaternionFromVectorsHalf",  0x100B6160, &game::QuaternionFromVectorsHalf);
    RH_FN("game::QuaternionToMatrix",         0x100B61F0, &game::QuaternionToMatrix);
    RH_FN("game::Load2dEffects",              0x100B6240, &game::Load2dEffects);
    RH_METHOD("CVehicle::LinkToInterior",     0x100B6800, &CVehicle::LinkToInterior);
    RH_METHOD("CVehicle::RefreshGtaVehicle",  0x100B6830, &CVehicle::RefreshGtaVehicle);
    RH_METHOD("CVehicle::Unk_100B6850",       0x100B6850, &CVehicle::Unk_100B6850);
    RH_METHOD("CVehicle::HasOccupants",       0x100B68A0, &CVehicle::HasOccupants);
    RH_METHOD("CVehicle::Unk_100B6900",       0x100B6900, &CVehicle::Unk_100B6900);
    RH_METHOD("CVehicle::SetPositionLocked",  0x100B69A0, &CVehicle::SetPositionLocked);
    RH_METHOD("CVehicle::SetFlag428_20",      0x100B69E0, &CVehicle::SetFlag428_20);
    RH_METHOD("CVehicle::GetHealth",          0x100B6A10, &CVehicle::GetHealth);
    RH_METHOD("CVehicle::SetHealth",          0x100B6A30, &CVehicle::SetHealth);
    RH_METHOD("CVehicle::SetColor",           0x100B6A50, &CVehicle::SetColor);
    RH_METHOD("CVehicle::Unk_100B6AA0",       0x100B6AA0, &CVehicle::Unk_100B6AA0);
    RH_METHOD("CVehicle::GetVehicleSubtype",  0x100B6B00, &CVehicle::GetVehicleSubtype);
    RH_METHOD("CVehicle::Unk_100B6B20",       0x100B6B20, &CVehicle::Unk_100B6B20);
    RH_METHOD("CVehicle::IsWrecked",          0x100B6B40, &CVehicle::IsWrecked);
    RH_METHOD("CVehicle::Unk_100B6B60",       0x100B6B60, &CVehicle::Unk_100B6B60);
    RH_METHOD("CVehicle::Unk_100B6B90",       0x100B6B90, &CVehicle::Unk_100B6B90);
    RH_METHOD("CVehicle::Unk_100B6BD0",       0x100B6BD0, &CVehicle::Unk_100B6BD0);
    RH_METHOD("CVehicle::Unk_100B6C10",       0x100B6C10, &CVehicle::Unk_100B6C10);
}
