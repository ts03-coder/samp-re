// CCamera: SA-MP's wrapper around TheCamera: matrix, attaching to an entity, camera script opcodes.
#include "CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include <cmath>

namespace {
// The original's SCRIPT_COMMAND (opcode, argument format).
constexpr uintptr_t kCmd_016A = 0x100EC2C0;   // "ii"
constexpr uintptr_t kCmd_RestoreCameraJumpcut = 0x100EC324;   // 0x0925 ""
constexpr uintptr_t kCmd_LockCameraPosition = 0x100EC374;     // 0x0930 "i"
constexpr uintptr_t kCmd_MoveCameraPosition = 0x100EC338;     // 0x0936 "ffffffii"
constexpr uintptr_t kCmd_LockCameraTarget = 0x100EC360;       // 0x092F "i"
constexpr uintptr_t kCmd_PointCameraTransverse = 0x100EC34C;  // 0x0920 "ffffffii"
constexpr uintptr_t kCmd_RestoreCamera = 0x100EC2D4;          // 0x0373 ""
constexpr uintptr_t kCmd_CameraBehindPlayer = 0x100EC2FC;     // 0x02EB ""
constexpr uintptr_t kCmd_SetCameraPosition = 0x100EC310;      // 0x015F "ffffff"
constexpr uintptr_t kCmd_PointCameraAt = 0x100EC2E8;          // 0x0160 "fffi"
inline bool IsValidPosition(VECTOR* v) { return samp::Cdecl<bool>(0x100B42C0, v); }
inline const VECTOR& LocalPedPos() { return *reinterpret_cast<const VECTOR*>(0x00B6F9CC); }
using game::orig::ScriptCommand;
inline double D(float f) { return static_cast<double>(f); }
}

// 0x1009F850
CCamera* CCamera::Construct() {
    m_pMatrix = reinterpret_cast<float*>(0x00B6F99C);
    m_pAttachedTo = nullptr;
    return this;
}

// 0x1009CD30
void CCamera::Unk_1009CD30(int v) { ScriptCommand(kCmd_016A, 500, v); }

// 0x1009CD50
void CCamera::GetMatrix(MATRIX4X4* m) {
    const float* src = m_pMatrix;
    m->right = {src[0], src[1], src[2]};
    m->up = {src[4], src[5], src[6]};
    m->at = {src[8], src[9], src[10]};
    m->pos = {src[12], src[13], src[14]};
}

// 0x1009CDD0
void CCamera::SetMatrix(MATRIX4X4 m) {
    float* dst = m_pMatrix;
    dst[0] = m.right.X; dst[1] = m.right.Y; dst[2] = m.right.Z;
    dst[4] = m.up.X;    dst[5] = m.up.Y;    dst[6] = m.up.Z;
    dst[8] = m.at.X;    dst[9] = m.at.Y;    dst[10] = m.at.Z;
    dst[12] = m.pos.X;  dst[13] = m.pos.Y;  dst[14] = m.pos.Z;
}

// 0x1009CE50
void CCamera::Unk_1009CE50(uint8_t v) { *reinterpret_cast<uint8_t*>(samp::VA(0x1014FADC)) = v; }

// 0x1009CE60: a TheCamera method (0x50C7C0) with 1 as the last argument.
void CCamera::Unk_1009CE60(float x, float y, float z) {
    samp::Thiscall<void>(0x50C7C0, reinterpret_cast<void*>(0x00B6F028), x, y, z, 1);
}

// 0x1009CE80
void CCamera::InterpolatePosition(VECTOR* from, VECTOR* to, int time, uint8_t mode) {
    ScriptCommand(kCmd_RestoreCameraJumpcut);
    ScriptCommand(kCmd_LockCameraPosition, 1);
    ScriptCommand(kCmd_MoveCameraPosition, D(from->X), D(from->Y), D(from->Z), D(to->X), D(to->Y), D(to->Z), time,
                  static_cast<int>(mode));
}

// 0x1009CEF0
void CCamera::InterpolateLookAt(VECTOR* from, VECTOR* to, int time, uint8_t mode) {
    ScriptCommand(kCmd_LockCameraTarget, 1);
    ScriptCommand(kCmd_PointCameraTransverse, D(from->X), D(from->Y), D(from->Z), D(to->X), D(to->Y), D(to->Z), time,
                  static_cast<int>(mode));
}

// 0x1009CF50
void CCamera::AttachToEntity(CEntity* e) {
    m_pAttachedTo = e;
    if (!e) return;
    MATRIX4X4 m;
    e->GetMatrix(&m);
    if (IsValidPosition(&m.pos)) InterpolatePosition(&m.pos, &m.pos, 100, 1);
}

// 0x1009CFA0
void CCamera::UpdateAttached() {
    CEntity* e = m_pAttachedTo;
    if (!e || !e->m_pGtaEntity) return;
    MATRIX4X4 m;
    e->GetMatrix(&m);
    if (IsValidPosition(&m.pos)) InterpolatePosition(&m.pos, &m.pos, 100, 1);
}

// 0x1009CFF0
double CCamera::GetDistanceToLocalPed(VECTOR* p) {
    const VECTOR& l = LocalPedPos();
    double dz = D(p->Z) - l.Z;
    double dy = D(p->Y) - l.Y;
    double dx = D(p->X) - l.X;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x1009D030
void CCamera::Unk_1009D030() {
    ScriptCommand(kCmd_LockCameraPosition, 0);
    ScriptCommand(kCmd_RestoreCameraJumpcut);
    m_pAttachedTo = nullptr;
    ScriptCommand(kCmd_RestoreCamera);
    ScriptCommand(kCmd_CameraBehindPlayer);
}

// 0x1009D070
void CCamera::SetPosition(float x, float y, float z, float rx, float ry, float rz) {
    ScriptCommand(kCmd_RestoreCameraJumpcut);
    m_pAttachedTo = nullptr;
    ScriptCommand(kCmd_SetCameraPosition, D(x), D(y), D(z), D(rx), D(ry), D(rz));
}

// 0x1009D0D0
void CCamera::LookAt(float x, float y, float z, int style) {
    ScriptCommand(kCmd_RestoreCameraJumpcut);
    m_pAttachedTo = nullptr;
    ScriptCommand(kCmd_PointCameraAt, D(x), D(y), D(z), style);
}

// 0x1009D120
void CCamera::Unk_1009D120() {
    m_pAttachedTo = nullptr;
    ScriptCommand(kCmd_CameraBehindPlayer);
}

void InjectCameraHooks() {
    RH_METHOD("CCamera::CCamera",              0x1009F850, &CCamera::Construct);
    RH_METHOD("CCamera::Unk_1009CD30",         0x1009CD30, &CCamera::Unk_1009CD30);
    RH_METHOD("CCamera::GetMatrix",            0x1009CD50, &CCamera::GetMatrix);
    RH_METHOD("CCamera::SetMatrix",            0x1009CDD0, &CCamera::SetMatrix);
    RH_METHOD("CCamera::Unk_1009CE50",         0x1009CE50, &CCamera::Unk_1009CE50);
    RH_METHOD("CCamera::Unk_1009CE60",         0x1009CE60, &CCamera::Unk_1009CE60);
    RH_METHOD("CCamera::InterpolatePosition",  0x1009CE80, &CCamera::InterpolatePosition);
    RH_METHOD("CCamera::InterpolateLookAt",    0x1009CEF0, &CCamera::InterpolateLookAt);
    RH_METHOD("CCamera::AttachToEntity",       0x1009CF50, &CCamera::AttachToEntity);
    RH_METHOD("CCamera::UpdateAttached",       0x1009CFA0, &CCamera::UpdateAttached);
    RH_METHOD("CCamera::GetDistanceToLocalPed",0x1009CFF0, &CCamera::GetDistanceToLocalPed);
    RH_METHOD("CCamera::Unk_1009D030",         0x1009D030, &CCamera::Unk_1009D030);
    RH_METHOD("CCamera::SetPosition",          0x1009D070, &CCamera::SetPosition);
    RH_METHOD("CCamera::LookAt",               0x1009D0D0, &CCamera::LookAt);
    RH_METHOD("CCamera::Unk_1009D120",         0x1009D120, &CCamera::Unk_1009D120);
}
