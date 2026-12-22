// Game layer helpers (0x100B4020–0x100B4F50): vector math, quaternions (W, X, Y, Z),
// RwMatrix matrices, RenderWare wrappers for rotations.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include <cmath>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline uintptr_t V(uintptr_t us, uintptr_t d) { return G<int>(0x1026E870) == 1 ? us : us + d; }
// D3DX through samp.dll's import thunks (D3DXQUATERNION = x, y, z, w).
struct DxQuat { float x, y, z, w; };
inline void DxSlerp(DxQuat* out, const DxQuat* a, const DxQuat* b, float t) { samp::Stdcall<void*>(0x100C65FA, out, a, b, t); }
inline void DxNormalize(DxQuat* out, const DxQuat* in) { samp::Stdcall<void*>(0x100C6600, out, in); }
inline float Clamp0(double v) { return static_cast<float>(v < 0.0 ? 0.0 : v); }
inline double Sq(double v) { return v * v; }
}

namespace game {
// 0x100B4020 — |a - b|.
double __cdecl FloatDifference(float a, float b) { return a < b ? static_cast<double>(b) - a : static_cast<double>(a) - b; }
// 0x100B4050: brings an angle into -180..180 (one correction by 360 each way).
float __cdecl NormalizeAngle(float a) {
    double v = a;
    if (v > 180.0) v -= 360.0;
    if (v < -180.0) v += 360.0;
    return static_cast<float>(v);
}
// 0x100B4080 / 0x100B40B0: squared distance / distance in 2D.
float __stdcall Distance2DSq(float x1, float y1, float x2, float y2) {
    double dx = static_cast<double>(x1) - x2, dy = static_cast<double>(y1) - y2;
    return static_cast<float>(dy * dy + dx * dx);
}
float __stdcall Distance2D(float x1, float y1, float x2, float y2) {
    double dx = static_cast<double>(x1) - x2, dy = static_cast<double>(y1) - y2;
    return static_cast<float>(std::sqrt(dy * dy + dx * dx));
}
// 0x100B40E0 / 0x100B4120: distance / squared distance in 3D.
float __stdcall Distance3D(float x1, float y1, float z1, float x2, float y2, float z2) {
    double dx = static_cast<double>(x1) - x2, dy = static_cast<double>(y1) - y2, dz = static_cast<double>(z1) - z2;
    return static_cast<float>(std::sqrt(dz * dz + dy * dy + dx * dx));
}
float __stdcall Distance3DSq(float x1, float y1, float z1, float x2, float y2, float z2) {
    double dx = static_cast<double>(x1) - x2, dy = static_cast<double>(y1) - y2, dz = static_cast<double>(z1) - z2;
    return static_cast<float>(dz * dz + dy * dy + dx * dx);
}
// 0x100B4160: squared distance between two vectors.
float __stdcall VecDistanceSq(const VECTOR* a, const VECTOR* b) {
    double dx = static_cast<double>(a->X) - b->X, dy = static_cast<double>(a->Y) - b->Y, dz = static_cast<double>(a->Z) - b->Z;
    return static_cast<float>(dx * dx + dy * dy + dz * dz);
}
// 0x100B41A0 — CVector::Normalise (0x59C910).
void __cdecl VecNormaliseGta(VECTOR* v) { samp::Thiscall<void>(0x59C910, v); }
// 0x100B41B0 / 0x100B4400: squared length of a vector.
float __cdecl VecLengthSq(const VECTOR* v) { return static_cast<float>(Sq(v->X) + Sq(v->Y) + Sq(v->Z)); }
float __cdecl VecLengthSq2(const VECTOR* v) { return static_cast<float>(Sq(v->X) + Sq(v->Y) + Sq(v->Z)); }
// 0x100B41E0: all components are within -1..1.
bool __cdecl IsValidNormal(const VECTOR* v) {
    for (float c : {v->X, v->Y, v->Z})
        if (!(c <= 1.0f) || c < -1.0f) return false;
    return true;
}
// 0x100B4250: all components are strictly within (-100, 100).
bool __cdecl IsValidSpeed(const VECTOR* v) {
    for (float c : {v->X, v->Y, v->Z})
        if (!(c < 100.0f) || c <= -100.0f) return false;
    return true;
}
// 0x100B42C0: X/Y within (-20000, 20000), Z within (-10000, 100000).
bool __cdecl IsValidPosition(const VECTOR* v) {
    if (!(v->X < 20000.0f) || v->X <= -20000.0f) return false;
    if (!(v->Y < 20000.0f) || v->Y <= -20000.0f) return false;
    if (!(v->Z < 100000.0f) || v->Z <= -10000.0f) return false;
    return true;
}
// 0x100B4330 / 0x100B4350 / 0x100B4370: GTA vector functions (0x59C730 cdecl, 0x59C790 stdcall, 0x59C810 cdecl).
void* __cdecl Unk_100B4330(void* a, void* b, void* c) { return samp::Cdecl<void*>(0x59C730, a, b, c); }
void* __cdecl Unk_100B4350(void* a, void* b, void* c) { return samp::Stdcall<void*>(0x59C790, a, b, c); }
void* __cdecl Unk_100B4370(void* a, void* b, void* c) { return samp::Cdecl<void*>(0x59C810, a, b, c); }
// 0x100B4390 — out = a × b.
void __cdecl CrossProduct(VECTOR* out, const VECTOR* a, const VECTOR* b) {
    out->X = static_cast<float>(static_cast<double>(b->Z) * a->Y - static_cast<double>(b->Y) * a->Z);
    out->Y = static_cast<float>(static_cast<double>(b->X) * a->Z - static_cast<double>(b->Z) * a->X);
    out->Z = static_cast<float>(static_cast<double>(b->Y) * a->X - static_cast<double>(b->X) * a->Y);
}
// 0x100B43D0: length of a vector.
float __cdecl VecLength(const VECTOR* v) { return static_cast<float>(std::sqrt(Sq(v->X) + Sq(v->Y) + Sq(v->Z))); }
// 0x100B4430 — out = in / |in|.
void __cdecl VecNormalize(VECTOR* out, const VECTOR* in) {
    double inv = 1.0 / std::sqrt(Sq(in->X) + Sq(in->Y) + Sq(in->Z));
    out->X = static_cast<float>(inv * in->X);
    out->Y = static_cast<float>(inv * in->Y);
    out->Z = static_cast<float>(inv * in->Z);
}
// 0x100B4480: out = m * in (a point in world coordinates).
void __cdecl ProjectPoint(VECTOR* out, const MATRIX4X4* m, const VECTOR* in) {
    out->X = static_cast<float>(static_cast<double>(m->at.X) * in->Z + static_cast<double>(m->up.X) * in->Y + static_cast<double>(m->right.X) * in->X + m->pos.X);
    out->Y = static_cast<float>(static_cast<double>(m->at.Y) * in->Z + static_cast<double>(m->up.Y) * in->Y + static_cast<double>(m->right.Y) * in->X + m->pos.Y);
    out->Z = static_cast<float>(static_cast<double>(m->at.Z) * in->Z + static_cast<double>(m->up.Z) * in->Y + static_cast<double>(m->right.Z) * in->X + m->pos.Z);
}
// 0x100B44E0: quaternion from the parts of a 3×3 rotation (r = right, u = up, a = at); X/Y/Z get their signs from _copysign.
void __cdecl MatrixToQuaternionRaw(float rx, float ry, float rz, float ux, float uy, float uz, float ax, float ay,
                                   float az, float* w, float* x, float* y, float* z) {
    float qw = static_cast<float>(std::sqrt(Clamp0(static_cast<double>(rx) + uy + az + 1.0)) * 0.5);
    double qx = std::sqrt(Clamp0(static_cast<double>(rx) + 1.0 - uy - az)) * 0.5;
    float qy = static_cast<float>(std::sqrt(Clamp0(1.0 - rx + uy - az)) * 0.5);
    float qz = static_cast<float>(std::sqrt(Clamp0(1.0 - rx - uy + az)) * 0.5);
    if (qw < 0.0f) qw = 0.0f;
    if (qx < 0.0) qx = 0.0;
    if (qy < 0.0f) qy = 0.0f;
    if (qz < 0.0f) qz = 0.0f;
    float rX = static_cast<float>(std::copysign(qx, static_cast<double>(ay) - uz));
    float rY = static_cast<float>(std::copysign(static_cast<double>(qy), static_cast<double>(rz) - ax));
    float rZ = static_cast<float>(std::copysign(static_cast<double>(qz), static_cast<double>(ux) - ry));
    *w = qw;
    *x = rX;
    *y = rY;
    *z = rZ;
}
// 0x100B4680: 3×3 matrix from quaternion parts (w, x, y, z).
void __cdecl QuaternionToMatrixRaw(float w, float x, float y, float z, float* m00, float* m01, float* m02, float* m10,
                                   float* m11, float* m12, float* m20, float* m21, float* m22) {
    double ww = static_cast<double>(w) * w, xx = static_cast<double>(x) * x, yy = static_cast<double>(y) * y,
           zz = static_cast<double>(z) * z;
    *m00 = static_cast<float>(xx - yy - zz + ww);
    *m11 = static_cast<float>(yy - xx - zz + ww);
    *m22 = static_cast<float>(zz - (yy + xx) + ww);
    double xy = static_cast<double>(x) * y, wz = static_cast<double>(w) * z;
    *m10 = static_cast<float>((wz + xy) * 2.0);
    *m01 = static_cast<float>((xy - wz) * 2.0);
    double xz = static_cast<double>(x) * z, wy = static_cast<double>(w) * y;
    *m20 = static_cast<float>((xz - wy) * 2.0);
    *m02 = static_cast<float>((wy + xz) * 2.0);
    double yz = static_cast<double>(y) * z, wx = static_cast<double>(w) * x;
    *m21 = static_cast<float>((wx + yz) * 2.0);
    *m12 = static_cast<float>((yz - wx) * 2.0);
}
// 0x100B4750 — a² + b² + c².
float __cdecl SumOfSquares(float a, float b, float c) { return static_cast<float>(Sq(a) + Sq(b) + Sq(c)); }
// 0x100B4770: dot product.
float __cdecl DotProduct(const VECTOR* a, const VECTOR* b) {
    return static_cast<float>(static_cast<double>(a->Z) * b->Z + static_cast<double>(a->Y) * b->Y + static_cast<double>(a->X) * b->X);
}
// 0x100B4790: quaternion that turns a into b (for opposite vectors the axis is (-a.z, a.y, a.x), W = 0).
void __cdecl QuaternionFromVectors(QUATERNION* out, const VECTOR* a, const VECTOR* b) {
    float ax = a->X, ay = a->Y, az = a->Z, bx = b->X, by = b->Y, bz = b->Z;
    double cx = static_cast<double>(bz) * ay - static_cast<double>(by) * az;
    float cy = static_cast<float>(static_cast<double>(bx) * az - static_cast<double>(bz) * ax);
    float cz = static_cast<float>(static_cast<double>(by) * ax - static_cast<double>(bx) * ay);
    double s = std::sqrt((Sq(bz) + Sq(by) + Sq(bx)) * (Sq(az) + Sq(ay) + Sq(ax)));
    float w = static_cast<float>(s + (static_cast<double>(bz) * az + static_cast<double>(by) * ay + static_cast<double>(bx) * ax));
    if (w < 0.0001f) {
        cx = -static_cast<double>(az);
        cy = ay;
        cz = ax;
        w = 0.0f;
    }
    double len = std::sqrt(Sq(w) + Sq(cz) + Sq(cy) + cx * cx);
    float inv = static_cast<float>(1.0 / len);
    out->X = static_cast<float>(inv * cx);
    out->Y = static_cast<float>(static_cast<double>(inv) * cy);
    out->Z = static_cast<float>(static_cast<double>(inv) * cz);
    out->W = static_cast<float>(static_cast<double>(inv) * w);
}
// 0x100B48F0: squared norm of a quaternion.
float __cdecl QuaternionLengthSq(const QUATERNION* q) { return static_cast<float>(Sq(q->X) + Sq(q->Y) + Sq(q->Z) + Sq(q->W)); }
// 0x100B4920 — out = in * s.
void __cdecl VecScale(VECTOR* out, const VECTOR* in, float s) {
    out->X = s * in->X;
    out->Y = s * in->Y;
    out->Z = s * in->Z;
}
// 0x100B4950 — RtQuatConvertMatrix GTA (0x7EB5C0).
void* __cdecl Unk_100B4950(void* a, void* b) { return samp::Cdecl<void*>(V(0x7EB5C0, 0x40), a, b); }
// 0x100B4980: quaternion from an RwMatrix through RtQuat (imag, real) -> (W, X, Y, Z).
void __cdecl MatrixToQuaternion2(MATRIX4X4* m, QUATERNION* q) {
    float rq[4];   // x, y, z, w
    samp::Cdecl<void>(V(0x7EB5C0, 0x40), rq, m);
    q->W = rq[3];
    q->X = rq[0];
    q->Y = rq[1];
    q->Z = rq[2];
}
// 0x100B49D0 / 0x100B4A20: quaternion from an RwMatrix.
static void MatToQuat(const MATRIX4X4* m, QUATERNION* q) {
    MatrixToQuaternionRaw(m->right.X, m->right.Y, m->right.Z, m->up.X, m->up.Y, m->up.Z, m->at.X, m->at.Y, m->at.Z,
                          &q->W, &q->X, &q->Y, &q->Z);
}
void __cdecl MatrixToQuaternion3(MATRIX4X4* m, QUATERNION* q) { MatToQuat(m, q); }
void __cdecl MatrixToQuaternion(MATRIX4X4* m, QUATERNION* q) { MatToQuat(m, q); }
// 0x100B4A70: RwMatrix from a quaternion, normalizing it (s = 2/|q|²).
void __cdecl QuaternionToMatrixN(const QUATERNION* q, MATRIX4X4* m) {
    float w = q->W;
    float s = static_cast<float>(2.0 / (Sq(q->X) + Sq(q->Y) + Sq(q->Z) + Sq(w)));
    double xs = static_cast<double>(s) * q->X;
    float ys = s * q->Y;
    double zs = static_cast<double>(s) * q->Z;
    float wx = static_cast<float>(w * xs), wy = w * ys, wz = static_cast<float>(w * zs);
    float xx = static_cast<float>(xs * q->X), yy = ys * q->Y, zz = static_cast<float>(zs * q->Z);
    float yz = static_cast<float>(zs * q->Y);
    double xz = xs * q->Z, xy = static_cast<double>(ys) * q->X;
    m->right.X = static_cast<float>(1.0 - (static_cast<double>(zz) + yy));
    m->right.Y = static_cast<float>(wz + xy);
    m->right.Z = static_cast<float>(xz - wy);
    m->up.X = static_cast<float>(xy - wz);
    m->up.Y = static_cast<float>(1.0 - (static_cast<double>(zz) + xx));
    m->up.Z = static_cast<float>(static_cast<double>(wx) + yz);
    m->at.X = static_cast<float>(wy + xz);
    m->at.Y = static_cast<float>(static_cast<double>(yz) - wx);
    m->at.Z = static_cast<float>(1.0 - (static_cast<double>(yy) + xx));
}
// 0x100B4B90: RwMatrix from a quaternion without normalizing.
void __cdecl QuaternionToMatrix3(const QUATERNION* q, MATRIX4X4* m) {
    QuaternionToMatrixRaw(q->W, q->X, q->Y, q->Z, &m->right.X, &m->right.Y, &m->right.Z, &m->up.X, &m->up.Y, &m->up.Z,
                          &m->at.X, &m->at.Y, &m->at.Z);
}
// 0x100B4BE0: jumps to 0x100B4A70.
void __cdecl QuaternionToMatrix2(const QUATERNION* q, MATRIX4X4* m) { QuaternionToMatrixN(q, m); }
// 0x100B4BF0 — D3DXQuaternionSlerp(a, b, t).
void __cdecl Slerp(QUATERNION* out, const QUATERNION* a, const QUATERNION* b, float t) {
    DxQuat qa{a->X, a->Y, a->Z, a->W}, qb{b->X, b->Y, b->Z, b->W}, r;
    DxSlerp(&r, &qa, &qb, t);
    out->W = r.w;
    out->X = r.x;
    out->Y = r.y;
    out->Z = r.z;
}
// 0x100B4C70: D3DXQuaternionNormalize in place.
void __cdecl NormalizeQuaternion(QUATERNION* q) {
    DxQuat in{q->X, q->Y, q->Z, q->W}, r;
    DxNormalize(&r, &in);
    q->W = r.w;
    q->X = r.x;
    q->Y = r.y;
    q->Z = r.z;
}
// 0x100B4CD0: quaternion from Euler angles (radians).
void __cdecl EulerToQuaternion(const VECTOR* a, QUATERNION* q) {
    double hz = a->Z * 0.5f, hy = a->Y * 0.5f, hx = a->X * 0.5f;
    double cz = std::cos(hz);
    float cy = static_cast<float>(std::cos(hy)), cx = static_cast<float>(std::cos(hx));
    float sz = static_cast<float>(std::sin(hz)), sy = static_cast<float>(std::sin(hy));
    double sx = std::sin(hx);
    float sysx = static_cast<float>(sy * sx);
    q->W = static_cast<float>(static_cast<double>(cx) * cy * cz + static_cast<double>(sysx) * sz);
    q->X = static_cast<float>(cy * sx * cz - static_cast<double>(sy) * sz * cx);
    q->Y = static_cast<float>(sx * sz * cy + static_cast<double>(sy) * cx * cz);
    q->Z = static_cast<float>(static_cast<double>(sz) * cx * cy - sysx * cz);
}
// 0x100B4D90: Euler angles from a quaternion.
void __cdecl QuaternionToEuler(const QUATERNION* q, VECTOR* out) {
    float ww = q->W * q->W, xx = q->X * q->X, yy = q->Y * q->Y, zz = q->Z * q->Z;
    double y1 = (static_cast<double>(q->Y) * q->X + static_cast<double>(q->Z) * q->W) * 2.0;
    out->X = static_cast<float>(std::atan2(y1, static_cast<double>(xx) - yy - zz + ww));
    out->Y = static_cast<float>(std::asin((static_cast<double>(q->Z) * q->X - static_cast<double>(q->Y) * q->W) * -2.0f));
    double y3 = (static_cast<double>(q->Z) * q->Y + static_cast<double>(q->X) * q->W) * 2.0;
    out->Z = static_cast<float>(std::atan2(y3, zz - (static_cast<double>(yy) + xx) + ww));
}
// 0x100B4E40 — 0x7EDDC0(a, b, c).
void* __cdecl Unk_100B4E40(void* a, void* b, void* c) { return samp::Cdecl<void*>(0x7EDDC0, a, b, c); }
// 0x100B4E60: RwV3dTransformPoints(out, in, 1, m); for version 2 the address in 0x101173E4 is changed to 0x7EDDD0.
void* __cdecl TransformPoint(void* out, void* in, void* m) {
    if (G<int>(0x1026E870) == 2) G<uintptr_t>(0x101173E4) = 0x7EDDD0;
    return samp::Cdecl<void*>(G<uintptr_t>(0x101173E4), out, in, 1, m);
}
// 0x100B4E90: repeats the saved call (0x1026DCD8)(0x1026DCD4, 0x1026DCD0).
void __cdecl RepeatMatrixCall() {
    samp::Cdecl<void*>(G<uintptr_t>(0x1026DCD8), G<void*>(0x1026DCD4), G<void*>(0x1026DCD0));
}
// 0x100B4EB0: RwMatrixInvert(out, in); the call is saved for 0x100B4E90.
void __cdecl InvertMatrix(MATRIX4X4* out, MATRIX4X4* in) {
    G<uintptr_t>(0x1026DCD8) = V(0x7F2070, 0x40);
    G<void*>(0x1026DCD0) = in;
    G<void*>(0x1026DCD4) = out;
    RepeatMatrixCall();
}
// 0x100B4F00: RwMatrixRotate(m, axes[axis], angle, rwCOMBINEPOSTCONCAT); the axes are at 0x101173E8.
void __cdecl RotateMatrixAxis(MATRIX4X4* m, int axis, float angle) {
    G<uintptr_t>(0x1011740C) = V(0x7F1FD0, 0x40);
    samp::Cdecl<void*>(G<uintptr_t>(0x1011740C), m, &G<VECTOR>(0x101173E8 + axis * 12), angle, 1);
}
// 0x100B4F50: RwFrameRotate(frame, axes[axis], angle, combine).
void* __cdecl RotateFrame(void* frame, int axis, float angle, int combine) {
    return samp::Cdecl<void*>(V(0x7EB7C0, 0x40), frame, &G<VECTOR>(0x101173E8 + axis * 12), angle, combine);
}
} // namespace game

void InjectVectorMathHooks() {
    RH_FN("game::FloatDifference",        0x100B4020, &game::FloatDifference);
    RH_FN("game::NormalizeAngle",         0x100B4050, &game::NormalizeAngle);
    RH_FN("game::Distance2DSq",           0x100B4080, &game::Distance2DSq);
    RH_FN("game::Distance2D",             0x100B40B0, &game::Distance2D);
    RH_FN("game::Distance3D",             0x100B40E0, &game::Distance3D);
    RH_FN("game::Distance3DSq",           0x100B4120, &game::Distance3DSq);
    RH_FN("game::VecDistanceSq",          0x100B4160, &game::VecDistanceSq);
    RH_FN("game::VecNormaliseGta",        0x100B41A0, &game::VecNormaliseGta);
    RH_FN("game::VecLengthSq",            0x100B41B0, &game::VecLengthSq);
    RH_FN("game::IsValidNormal",          0x100B41E0, &game::IsValidNormal);
    RH_FN("game::IsValidSpeed",           0x100B4250, &game::IsValidSpeed);
    RH_FN("game::IsValidPosition",        0x100B42C0, &game::IsValidPosition);
    RH_FN("game::Unk_100B4330",           0x100B4330, &game::Unk_100B4330);
    RH_FN("game::Unk_100B4350",           0x100B4350, &game::Unk_100B4350);
    RH_FN("game::Unk_100B4370",           0x100B4370, &game::Unk_100B4370);
    RH_FN("game::CrossProduct",           0x100B4390, &game::CrossProduct);
    RH_FN("game::VecLength",              0x100B43D0, &game::VecLength);
    RH_FN("game::VecLengthSq2",           0x100B4400, &game::VecLengthSq2);
    RH_FN("game::VecNormalize",           0x100B4430, &game::VecNormalize);
    RH_FN("game::ProjectPoint",           0x100B4480, &game::ProjectPoint);
    RH_FN("game::MatrixToQuaternionRaw",  0x100B44E0, &game::MatrixToQuaternionRaw);
    RH_FN("game::QuaternionToMatrixRaw",  0x100B4680, &game::QuaternionToMatrixRaw);
    RH_FN("game::SumOfSquares",           0x100B4750, &game::SumOfSquares);
    RH_FN("game::DotProduct",             0x100B4770, &game::DotProduct);
    RH_FN("game::QuaternionFromVectors",  0x100B4790, &game::QuaternionFromVectors);
    RH_FN("game::QuaternionLengthSq",     0x100B48F0, &game::QuaternionLengthSq);
    RH_FN("game::VecScale",               0x100B4920, &game::VecScale);
    RH_FN("game::Unk_100B4950",           0x100B4950, &game::Unk_100B4950);
    RH_FN("game::MatrixToQuaternion2",    0x100B4980, &game::MatrixToQuaternion2);
    RH_FN("game::MatrixToQuaternion3",    0x100B49D0, &game::MatrixToQuaternion3);
    RH_FN("game::MatrixToQuaternion",     0x100B4A20, &game::MatrixToQuaternion);
    RH_FN("game::QuaternionToMatrixN",    0x100B4A70, &game::QuaternionToMatrixN);
    RH_FN("game::QuaternionToMatrix3",    0x100B4B90, &game::QuaternionToMatrix3);
    RH_FN("game::QuaternionToMatrix2",    0x100B4BE0, &game::QuaternionToMatrix2);
    RH_FN("game::Slerp",                  0x100B4BF0, &game::Slerp);
    RH_FN("game::NormalizeQuaternion",    0x100B4C70, &game::NormalizeQuaternion);
    RH_FN("game::EulerToQuaternion",      0x100B4CD0, &game::EulerToQuaternion);
    RH_FN("game::QuaternionToEuler",      0x100B4D90, &game::QuaternionToEuler);
    RH_FN("game::Unk_100B4E40",           0x100B4E40, &game::Unk_100B4E40);
    RH_FN("game::TransformPoint",         0x100B4E60, &game::TransformPoint);
    RH_FN("game::RepeatMatrixCall",       0x100B4E90, &game::RepeatMatrixCall);
    RH_FN("game::InvertMatrix",           0x100B4EB0, &game::InvertMatrix);
    RH_FN("game::RotateMatrixAxis",       0x100B4F00, &game::RotateMatrixAxis);
    RH_FN("game::RotateFrame",            0x100B4F50, &game::RotateFrame);
}
