// CVehicle (samp.dll) (0x100B6030–0x100B6C10): helpers that come before the class (camera "up" vector,
// distance to the player, quaternions), loading 2DFX for a custom model, the first vehicle methods.
// Fields: +0x40 GTA entity, +0x44 script handle, +0x4C GTA's CVehicle, +0x58 invulnerability, +0x71 [~],
// +0x79/+0x7A colors, +0x7B colors are set.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cmath>
#include <cstring>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline void* GetVehicleFromRef(int h) { return samp::Stdcall<void*>(0x100B3340, h); }
inline void* FindPlayerPedGta() { return samp::Cdecl<void*>(0x100B33D0); }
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
    uint8_t pad[9];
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
int __stdcall IsNearPlayer(uint8_t* e) {
    uint8_t* pm = F<uint8_t*>(*reinterpret_cast<void**>(0xB7CD98), 0x14);
    uint8_t* em = F<uint8_t*>(e, 0x14);
    G<uint8_t*>(0x1026BC58) = pm;
    G<uint8_t*>(0x1026BC5C) = em;
    if (!pm || !em) return 0;
    double dx = static_cast<double>(F<float>(pm, 0x30)) - F<float>(em, 0x30);
    double dy = static_cast<double>(F<float>(pm, 0x34)) - F<float>(em, 0x34);
    double d = dy * dy + dx * dx;
    G<float>(0x1026B904) = static_cast<float>(d);
    if (!(d <= 40000.0f)) return 0;
    return samp::Cdecl<uint8_t>(0x410CE0, em + 0x30, 0) ? 1 : 0;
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
void __cdecl Load2dEffects(uint8_t* data, uint32_t dataSize, uint8_t* mi) {
    auto* r = static_cast<MemReader*>(SampNew(sizeof(MemReader)));
    if (r) {
        r->buf = data;
        r->size = dataSize;
        r->pos = 0;
        r->eof = 0;
        r->owns = 0;
        F<uint8_t>(r, 0x16) = 0;
        F<uint32_t>(r, 0x12) = 0;
        F<uint32_t>(r, 0xE) = 0;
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
    auto* arr = static_cast<uint32_t*>(SampCalloc(1, wanted * 0x40 + 4));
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
            uint8_t L[0x38] = {};   // C2dEffectLight
            std::memcpy(L, pos, 12);
            F<uint32_t>(L, 0xC) = 0;
            uint32_t v = 0;
            for (size_t off : {0x10, 0x14, 0x18, 0x1C, 0x20}) {   // color, corona distance, radius, corona size, shadows
                v = 0;
                r->Read(&v, 4);
                F<uint32_t>(L, off) = v;
            }
            uint8_t b = 0;
            for (size_t off : {0x26, 0x27, 0x28, 0x29}) {   // flicker, reflection, flare, shadow multiplier
                b = 0;
                r->Read(&b, 1);
                L[off] = b;
            }
            uint8_t flagsLo = 0;
            r->Read(&flagsLo, 1);
            char corona[0x41] = {}, shadow[0x41] = {};
            r->Read(corona, 0x18);
            r->Read(shadow, 0x18);
            b = 0;
            r->Read(&b, 1);
            L[0x2A] = b;   // shadow Z distance
            b = 0;
            r->Read(&b, 1);
            F<uint16_t>(L, 0x24) = static_cast<uint16_t>((b << 8) + flagsLo);
            uint8_t pad = 0;
            if (size == 0x50) {
                for (size_t off : {0x2B, 0x2C, 0x2D}) {   // offset
                    r->Read(&pad, 1);
                    L[off] = pad;
                    pad = 0;
                }
                r->Read(&pad, 1);
                pad = 0;
            } else {
                L[0x2B] = 0;
                L[0x2C] = 0;
                L[0x2D] = 0x64;
            }
            r->Read(&pad, 1);
            if (std::strlen(corona)) F<void*>(L, 0x30) = samp::Cdecl<void*>(0x100B23D0, "particle", corona);
            if (std::strlen(shadow)) F<void*>(L, 0x34) = samp::Cdecl<void*>(0x100B23D0, "particle", shadow);
            std::memcpy(out, L, 0x38);
        } else if (type == 10 && size == 0x28) {
            uint8_t E[0x35] = {};   // type 10: three vectors and a direction byte
            std::memcpy(E, pos, 12);
            F<uint32_t>(E, 0xC) = 10;
            r->Read(E + 0x10, 12);
            r->Read(E + 0x1C, 12);
            r->Read(E + 0x28, 12);
            uint32_t dir = 0;
            r->Read(&dir, 4);
            E[0x34] = static_cast<uint8_t>(dir);
            std::memcpy(out, E, 0x35);
        } else {
            r->Skip(size);
            continue;
        }
        ++filled;
        out += 0x40;
        if (filled == wanted) break;
    }
    if (filled) {
        arr[0] = filled;
        F<void*>(mi, 0x78) = arr;
    } else {
        SampFree(arr);
    }
    r->Release();
}
} // namespace game

// ---- CVehicle ----
namespace {
inline int Handle(CVehicle* v) { return F<int>(v, 0x44); }
inline uint8_t*& Gta(CVehicle* v) { return F<uint8_t*>(v, 0x4C); }
}

// 0x100B6800: opcode 0x0840 link_car_to_interior.
void CVehicle::LinkToInterior(int interior) {
    if (GetVehicleFromRef(Handle(this))) ScriptCommand(0x100ED660, Handle(this), interior);
}
// 0x100B6830
void CVehicle::RefreshGtaVehicle() {
    if (!Gta(this)) return;
    void* v = GetVehicleFromRef(Handle(this));
    F<void*>(this, 0x4C) = v;
    F<void*>(this, 0x40) = v;
}
// 0x100B6850: has a driver who is a human player's ped (flag 0x100) and +0x598 == 0.
int CVehicle::Unk_100B6850() {
    if (!Gta(this) || !GetVehicleFromRef(Handle(this)) || !Gta(this)) return 0;
    uint8_t* d = F<uint8_t*>(Gta(this), 0x460);
    return d && (F<uint32_t>(d, 0x46C) & 0x100) && !F<int>(d, 0x598) ? 1 : 0;
}
// 0x100B68A0: the driver or any of the 7 passengers.
int CVehicle::HasOccupants() {
    uint8_t* v = Gta(this);
    if (!v) return 0;
    for (size_t off = 0x460; off <= 0x47C; off += 4)
        if (F<void*>(v, off)) return 1;
    return 0;
}
// 0x100B6900: invulnerability: 0x02AC set_car_immunities and 0x053F set_car_tires_vulnerable.
void CVehicle::Unk_100B6900(int v) {
    if (!Gta(this) || !GetVehicleFromRef(Handle(this))) return;
    if (*reinterpret_cast<uintptr_t*>(Gta(this)) == 0x863C40) return;
    if (v) {
        ScriptCommand(0x100ED55C, Handle(this), 1, 1, 1, 1, 1);
        ScriptCommand(0x100ED64C, Handle(this), 0);
        F<int>(this, 0x58) = 1;
    } else {
        ScriptCommand(0x100ED55C, Handle(this), 0, 0, 0, 0, 0);
        ScriptCommand(0x100ED64C, Handle(this), 1);
        F<int>(this, 0x58) = 0;
    }
}
// 0x100B69A0: opcode 0x0519 lock_car_position.
void CVehicle::SetPositionLocked(int v) {
    if (Gta(this)) ScriptCommand(0x100ED5C0, Handle(this), v ? 1 : 0);
}
// 0x100B69E0: bit 0x20 of the GTA vehicle's flags at +0x428.
void CVehicle::SetFlag428_20(int v) {
    if (!Gta(this)) return;
    uint8_t& f = F<uint8_t>(Gta(this), 0x428);
    f = v ? (f | 0x20) : (f & 0xDF);
}
// 0x100B6A10 / 0x100B6A30
float CVehicle::GetHealth() { return Gta(this) ? F<float>(Gta(this), 0x4C0) : 0.0f; }
void CVehicle::SetHealth(float h) {
    if (Gta(this)) F<float>(Gta(this), 0x4C0) = h;
}
// 0x100B6A50: colors: set on the GTA vehicle right away (+0x434/+0x435) and kept in +0x79/+0x7A to apply again later.
void CVehicle::SetColor(int c1, int c2) {
    if (Gta(this) && GetVehicleFromRef(Handle(this))) {
        F<uint8_t>(Gta(this), 0x434) = static_cast<uint8_t>(c1);
        F<uint8_t>(Gta(this), 0x435) = static_cast<uint8_t>(c2);
    }
    F<uint8_t>(this, 0x7A) = static_cast<uint8_t>(c2);
    F<uint8_t>(this, 0x79) = static_cast<uint8_t>(c1);
    F<int>(this, 0x7B) = 1;
}
// 0x100B6AA0: restores our colors if the GTA vehicle has changed them.
void CVehicle::Unk_100B6AA0() {
    if (!Gta(this) || !GetVehicleFromRef(Handle(this)) || !F<int>(this, 0x7B) || F<int>(this, 0x71)) return;
    uint8_t c1 = F<uint8_t>(this, 0x79);
    if (c1 == F<uint8_t>(Gta(this), 0x434) && F<uint8_t>(this, 0x7A) == F<uint8_t>(Gta(this), 0x435)) return;
    F<uint8_t>(Gta(this), 0x434) = c1;
    F<uint8_t>(Gta(this), 0x435) = F<uint8_t>(this, 0x7A);
}
// 0x100B6B00
int CVehicle::GetVehicleSubtype() { return Gta(this) ? samp::Cdecl<int>(0x100B5950, Gta(this)) : 0; }
// 0x100B6B20 / 0x100B6B40: opcodes 0x02BF is_car_sunk / 0x0119 is_car_wrecked.
int CVehicle::Unk_100B6B20() { return Gta(this) ? ScriptCommand(0x100ED534, Handle(this)) : 0; }
int CVehicle::IsWrecked() { return Gta(this) ? ScriptCommand(0x100ED548, Handle(this)) : 0; }
// 0x100B6B60: the local player is driving.
int CVehicle::Unk_100B6B60() {
    if (!Gta(this)) return 0;
    void* p = FindPlayerPedGta();
    return F<void*>(Gta(this), 0x460) == p ? 1 : 0;
}
// 0x100B6B90: the local player is in this vehicle.
int CVehicle::Unk_100B6B90() {
    if (!Gta(this)) return 0;
    uint8_t* p = static_cast<uint8_t*>(FindPlayerPedGta());
    return p && (F<uint32_t>(p, 0x46C) & 0x100) && Gta(this) == F<uint8_t*>(p, 0x58C) ? 1 : 0;
}
// 0x100B6BD0: a train or a tram (538, 570, 537, 569, 449).
int CVehicle::Unk_100B6BD0() {
    if (!Gta(this)) return 0;
    int m = F<uint16_t>(Gta(this), 0x22);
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
