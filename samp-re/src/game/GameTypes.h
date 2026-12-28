// Basic math types and helpers of samp.dll's game layer.
#pragma once
#include "../core/Base.h"

#pragma pack(push, 1)
struct VECTOR { float X, Y, Z; };
VALIDATE_SIZE(VECTOR, 12);

struct QUATERNION { float W, X, Y, Z; };
VALIDATE_SIZE(QUATERNION, 16);

// RwMatrix: right/up/at/pos, each vector followed by 4 extra bytes.
struct MATRIX4X4 {
    VECTOR right; uint32_t flags;
    VECTOR up;    float pad_u;
    VECTOR at;    float pad_a;
    VECTOR pos;   float pad_p;
};
VALIDATE_SIZE(MATRIX4X4, 0x40);
VALIDATE_OFFSET(MATRIX4X4, pos, 0x30);

// An object attached to a player (SetPlayerAttachedObject).
struct AttachedObjectInfo {
    int    m_nModel;     // +0x00
    int    m_nBone;      // +0x04 [v]
    VECTOR m_offset;     // +0x08 [v]
    VECTOR m_rotation;   // +0x14 [v]
    VECTOR m_scale;      // +0x20 [v]
    uint32_t m_color1, m_color2; // +0x2C
};
VALIDATE_SIZE(AttachedObjectInfo, 0x34);

// RemoveBuildingForPlayer.
struct RemovedBuilding {
    int    model;    // +0x00
    VECTOR pos;      // +0x04
    float  radius;   // +0x10
};
VALIDATE_SIZE(RemovedBuilding, 0x14);

// Bullet hit data that samp.dll's shot hook fills in and passes to SendBulletData.
struct CEntityGta;
struct BULLET_HIT_INFO {
    uint32_t    _unk0;
    VECTOR      vecOrigin;      // +0x04
    VECTOR      vecHitPos;      // +0x10
    VECTOR      vecOffsets;     // +0x1C
    CEntityGta* pHitEntity;     // +0x28
};
VALIDATE_SIZE(BULLET_HIT_INFO, 0x2C);
#pragma pack(pop)

namespace game::orig {
// 0x100B4A20 / 0x100B4C70: matrix -> quaternion, normalize (cdecl)
inline void MatrixToQuaternion(MATRIX4X4* m, QUATERNION* q) { samp::Cdecl<void>(0x100B4A20, m, q); }
inline void NormalizeQuaternion(QUATERNION* q)              { samp::Cdecl<void>(0x100B4C70, q); }
// 0x100B4020: |a-b|, result in ST0 (double keeps the x87 precision)
inline double FloatDifference(float a, float b)             { return samp::Cdecl<double>(0x100B4020, a, b); }
// 0x100B4480: out = m * in (a point in world coordinates)
inline void ProjectPoint(VECTOR* out, void* rwMatrix, VECTOR* in) { samp::Cdecl<void>(0x100B4480, out, rwMatrix, in); }

// The local player's camera.
inline uint8_t GetLocalCameraMode()               { return samp::Cdecl<uint8_t>(0x1009C1B0); }
inline uint8_t GetPlayerCameraMode(uint8_t num)   { return samp::Stdcall<uint8_t>(0x1009C1A0, static_cast<uint32_t>(num)); }
inline double  GetAspectRatioMinusOne()           { return samp::Cdecl<double>(0x1009C110); }  // *aspect - 1.0
inline double  GetCameraZoomNormalized()          { return samp::Cdecl<double>(0x1009C120); }  // (fov - 35) / 35
}

inline constexpr float kQuatEpsilon = 1e-5f; // [v] 0x100E58D4
