// Game layer helpers (0x100B4FA0–0x100B5FF0): RwMatrix wrappers, degrees <-> GTA heading, {RRGGBB} color
// codes, dumping rasters to BMP, model collision, visibility checks, ped bone matrix.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <sys/stat.h>
#include <cmath>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline uintptr_t V(uintptr_t us, uintptr_t d) { return G<int>(0x1026E870) == 1 ? us : us + d; }
inline uint8_t* GetModelInfo(int model) { return samp::Stdcall<uint8_t*>(0x100A71B0, model); }
inline void* Chat() { return G<void*>(0x1026E8C8); }
inline uint8_t* ModelCol(int model) {
    if (!GetModelInfo(model)) return nullptr;
    return F<uint8_t*>(GetModelInfo(model), 0x14);
}
constexpr float kPi = 3.14159274f, kInv180 = 0.00555555569f;
// Rasters for 0x100B5490 (0x1026DD00 / 0x1026DD04) and the size of the current raster.
inline void*& Raster1() { return G<void*>(0x1026DD00); }
inline void*& Raster2() { return G<void*>(0x1026DD04); }
inline void LoadRasterDims(uint8_t* r) {
    G<uint32_t>(0x1026BC50) = F<uint32_t>(r, 0x14);   // depth
    G<uint32_t>(0x1026B8F8) = F<uint32_t>(r, 0x10);   // height
    G<uint32_t>(0x1026BC54) = F<uint32_t>(r, 0xC);    // width
}
}

namespace game {
// 0x100B4FA0: RwMatrixQueryRotate(m, axes[axis]) -> angle; the axis, center and angle go to samp's globals.
void __cdecl MatrixComponentToAngle(void* m, int axis, float* out) {
    const float* a = &G<float>(0x101173E8 + axis * 12);
    G<float>(0x1026DCEC) = a[0];
    G<float>(0x1026DCF0) = a[1];
    G<float>(0x1026DCF4) = a[2];
    samp::Cdecl<void*>(V(0x7F2720, 0x40), m, &G<float>(0x1026DCEC), &G<float>(0x1026CCCC), &G<float>(0x1026DCE0));
    *out = G<float>(0x1026CCCC);
}
// 0x100B5010 / 0x100B5040 / 0x100B5080 / 0x100B50B0: RW 0x7EBA80(a, b, c), RwMatrixRotate(m, axis, angle, 1),
// 0x7F1920(a, b) which looks like RwMatrixTranslate, RwMatrixScale(m, scale, 1).
void* __cdecl Unk_100B5010(void* a, void* b, void* c) { return samp::Cdecl<void*>(V(0x7EBA80, 0x40), a, b, c); }
void* __cdecl MatrixRotate(void* m, void* axis, float angle) { return samp::Cdecl<void*>(V(0x7F1FD0, 0x40), m, axis, angle, 1); }
void* __cdecl Unk_100B5080(void* a, void* b) { return samp::Cdecl<void*>(V(0x7F1920, 0x40), a, b); }
void* __cdecl MatrixScale(void* m, void* scale) { return samp::Cdecl<void*>(V(0x7F22C0, 0x40), m, scale, 1); }
// 0x100B50E0: degrees 0..360 -> GTA heading in radians (-π..π); 0 if out of range.
float __cdecl DegToHeading(float deg) {
    if (deg > 360.0f || deg < 0.0f) return 0.0f;
    if (!(deg > 180.0f)) return static_cast<float>(static_cast<double>(deg) * kPi * kInv180);
    return static_cast<float>(-(kPi - (static_cast<double>(deg) - 180.0f) * kPi * kInv180));
}
// 0x100B5150: same, with the sign flipped.
float __cdecl DegToHeadingNeg(float deg) {
    if (deg > 360.0f || deg < 0.0f) return 0.0f;
    if (!(deg > 180.0f)) return static_cast<float>(static_cast<double>(deg) * kPi * kInv180 * -1.0f);
    return static_cast<float>(-(kPi - (static_cast<double>(deg) - 180.0f) * kPi * kInv180) * -1.0f);
}
// 0x100B51D0: fast square root: x · rsqrt(x) (magic constant 0x5F3759D5, one Newton step).
float __cdecl FastSqrt(float x) {
    int32_t i;
    std::memcpy(&i, &x, 4);
    i = 0x5F3759D5 - (i >> 1);
    float y;
    std::memcpy(&y, &i, 4);
    return static_cast<float>((1.5f - static_cast<double>(x) * 0.5f * y * y) * y * x);
}
// 0x100B5210: the string has only digits (an empty one counts too).
bool __cdecl IsNumeric(const char* s) {
    for (; *s; ++s)
        if (*s < '0' || *s > '9') return false;
    return true;
}
// 0x100B5240: GTA's camera raster (0xC402D8) -> 0x7F37C0; the result goes to 0xB4E690/0xB4E68C/0xB4E47C/0xB4E3EC.
void* __cdecl Unk_100B5240() {
    G<void*>(0x1026DCF8) = Abs<void*>(0xC402D8);
    G<void*>(0x1026DCFC) = samp::Cdecl<void*>(0x7F37C0, G<void*>(0x1026DCF8));
    if (!G<void*>(0x1026DCFC)) samp::Cdecl<void>(0x10067970, Chat(), "No texture!");
    Abs<void*>(0xB4E690) = G<void*>(0x1026DCFC);
    Abs<void*>(0xB4E68C) = G<void*>(0x1026DCFC);
    Abs<void*>(0xB4E47C) = G<void*>(0x1026DCFC);
    Abs<void*>(0xB4E3EC) = G<void*>(0x1026DCFC);
    Abs<uint32_t>(0x8A7780) = 0x40000000;   // 2.0f
    return G<void*>(0x1026DCFC);
}
// 0x100B52C0: saves a raster as BMP: RwImageCreate / AllocatePixels / SetFromRaster / RtBMPImageWrite / Destroy.
void* __cdecl SaveRasterBmp(void* raster, const char* name) {
    G<void*>(0x1026CCC8) = samp::Cdecl<void*>(0x8026E0, G<uint32_t>(0x1026BC54), G<uint32_t>(0x1026B8F8), G<uint32_t>(0x1026BC50));
    samp::Cdecl<void*>(0x8027A0, G<void*>(0x1026CCC8));
    samp::Cdecl<void*>(0x804250, G<void*>(0x1026CCC8), raster);
    samp::Cdecl<void*>(0x7CE990, G<void*>(0x1026CCC8), name);
    return samp::Cdecl<void*>(0x802740, G<void*>(0x1026CCC8));
}
// 0x100B5330: debug: writes the camera raster and Raster1 to Raster1.bmp / Raster2.bmp and prints their sizes to the chat.
void __cdecl DumpRasters() {
    G<void*>(0x1026DCF8) = Abs<void*>(0xC402D8);
    LoadRasterDims(G<uint8_t*>(0x1026DCF8));
    if (G<void*>(0x1026DCF8)) {
        SaveRasterBmp(G<void*>(0x1026DCF8), "Raster1.bmp");
        samp::Cdecl<void>(0x10067970, Chat(), "Width %u Height: %u Depth: %u", G<uint32_t>(0x1026BC54),
                          G<uint32_t>(0x1026B8F8), G<uint32_t>(0x1026BC50));
    }
    if (!Raster1()) return;
    LoadRasterDims(static_cast<uint8_t*>(Raster1()));
    if (!Raster1()) return;
    SaveRasterBmp(Raster1(), "Raster2.bmp");
    samp::Cdecl<void>(0x10067970, Chat(), "Width %u Height: %u Depth: %u", G<uint32_t>(0x1026BC54),
                      G<uint32_t>(0x1026B8F8), G<uint32_t>(0x1026BC50));
}
// 0x100B5400: creates two 2048×1024 rasters (type 5 camera, type 1 z-buffer) with the depth of the camera raster.
void __cdecl CreateRasters() {
    if (Raster1() || Raster2()) return;
    G<void*>(0x1026DCF8) = Abs<void*>(0xC402D8);
    LoadRasterDims(G<uint8_t*>(0x1026DCF8));
    Raster1() = samp::Cdecl<void*>(0x7FB230, 0x800, 0x400, G<uint32_t>(0x1026BC50), 5);
    Raster2() = samp::Cdecl<void*>(0x7FB230, 0x800, 0x400, G<uint32_t>(0x1026BC50), 1);
}
// 0x100B5490: renders the GTA world into our rasters: swaps the camera's rasters (+0x60/+0x64) and calls the renderer.
void __cdecl RenderToRasters() {
    CreateRasters();
    uint8_t* cam = *G<uint8_t**>(0x10117410);
    Abs<void*>(0xC9BCC0) = cam;
    G<void*>(0x1026DD08) = F<void*>(cam, 0x60);
    G<void*>(0x1026DD0C) = F<void*>(cam, 0x64);
    F<void*>(cam, 0x60) = Raster1();
    F<void*>(cam, 0x64) = Raster2();
    samp::Cdecl<void>(0x734650);
    samp::Cdecl<void>(0x53DF40);
    samp::Cdecl<void>(0x732F30);
    F<void*>(cam, 0x60) = G<void*>(0x1026DD08);
    F<void*>(cam, 0x64) = G<void*>(0x1026DD0C);
}
// 0x100B5510: thiscall 0x541A70(a, b) on the object 0x53FB70(0).
void* __cdecl Unk_100B5510(void* a, void* b) {
    void* o = samp::Cdecl<void*>(0x53FB70, 0);
    return samp::Thiscall<void*>(0x541A70, o, a, b);
}
// 0x100B5530: the file exists (_stat).
int __cdecl FileExists(const char* path) {
    struct _stat32 st;
    return _stat32(path, &st) == 0;
}
// 0x100B5550: replaces characters outside 0x20..0x7F with spaces.
void __cdecl SanitizeText(char* s) {
    for (; *s; ++s) {
        uint8_t c = static_cast<uint8_t>(*s);
        if (c > 0x7F || c < 0x20) *s = ' ';
    }
}
// 0x100B5580 / 0x100B55B0: hex digit (char / wchar_t).
int __cdecl IsHexChar(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f');
}
int __cdecl IsHexWChar(wchar_t c) {
    return (c >= L'0' && c <= L'9') || (c >= L'A' && c <= L'F') || (c >= L'a' && c <= L'f');
}
// 0x100B55F0: "{RRGGBB}" at the start of a string -> 0xRRGGBB, otherwise -1.
int __cdecl ParseColorCode(const char* s) {
    if (s[0] != '{') return -1;
    for (int i = 1; i <= 6; ++i)
        if (!s[i] || !IsHexChar(s[i])) return -1;
    if (s[7] != '}') return -1;
    char buf[17] = {};
    std::strncpy(buf, s + 1, 6);
    return static_cast<int>(std::strtoul(buf, nullptr, 16));
}
// 0x100B5700: same for wchar_t.
int __cdecl ParseColorCodeW(const wchar_t* s) {
    if (s[0] != L'{') return -1;
    for (int i = 1; i <= 6; ++i)
        if (!s[i] || !IsHexWChar(s[i])) return -1;
    if (s[7] != L'}') return -1;
    wchar_t buf[15] = {};
    std::wcsncpy(buf, s + 1, 6);
    return static_cast<int>(std::wcstoul(buf, nullptr, 16));
}
// 0x100B5830: strips all {RRGGBB} color codes.
void __cdecl StripColorCodes(char* s) {
    while (*s) {
        if (ParseColorCode(s) != -1) {
            char* d = s;
            const char* p = s + 8;
            while ((*d++ = *p++) != 0) {}
        } else {
            ++s;
        }
    }
    *s = 0;
}
// 0x100B5870: puts key names into "~k~" codes (CMessages 0x69E160) if the result fits in maxLen.
int __cdecl InsertControlKeys(char* text, int maxLen) {
    char buf[0x801] = {};
    if (!text || std::strlen(text) >= 0x190 || !std::strstr(text, "~k~")) return 0;
    std::strcpy(buf, text);
    samp::Cdecl<void>(0x69E160, buf);
    if (static_cast<int>(std::strlen(buf)) > maxLen) return 0;
    std::strcpy(text, buf);
    return static_cast<int>(std::strlen(buf));
}
// 0x100B5940
void* __cdecl Unk_100B5940(void* a) { return samp::Cdecl<void*>(0x745C70, a); }
// 0x100B5950: vehicle type by vtable (1 car, 2 boat, 3 train, 4 helicopter, 5 plane, 6 bicycle, 7 0x872370).
int __cdecl GetVehicleType(void* veh) {
    if (!veh) return 0;
    switch (*static_cast<uintptr_t*>(veh)) {
    case 0x871120: return 1;
    case 0x8721A0: return 4;
    case 0x871360: return 2;
    case 0x871948: return 5;
    case 0x871680: return 3;
    case 0x871528: return 6;
    case 0x872370: return 7;
    default:       return 0;
    }
}
// 0x100B59C0: a model method (vtable +0x2C), if CGame exists.
int __cdecl Unk_100B59C0(int model) {
    if (!G<void*>(0x1026E8F4) || !GetModelInfo(model)) return 0;
    uint8_t* mi = GetModelInfo(model);
    if (!mi) return 0;
    return (*reinterpret_cast<int(__thiscall***)(void*)>(mi))[0x2C / 4](mi);
}
// 0x100B5A20: destroys an RwObject: an atomic (with its frame) or a clump.
void __cdecl DestroyRwObject(uint8_t* o) {
    if (!o) return;
    if (o[0] == 1) {
        void* frame = F<void*>(o, 4);
        samp::Cdecl<void>(0x100B0F70, o);
        if (frame) samp::Cdecl<void>(0x100B0F40, frame);
    } else if (o[0] == 2) {
        samp::Cdecl<void>(0x100B13F0, o);
    }
}
// 0x100B5A60: draws an atomic through its render callback.
int __stdcall RenderAtomic(uint8_t* o) {
    if (!o || o[0] != 1) return 0;
    using RenderFn = void(__cdecl*)(void*);
    RenderFn render = samp::Cdecl<RenderFn>(0x100B0BA0, o);
    render(o);
    return 1;
}
// 0x100B5AA0: draws an atomic or a clump.
int __stdcall RenderRwObject(uint8_t* o) {
    if (!o) return 0;
    if (o[0] == 1) return RenderAtomic(o);
    if (o[0] == 2) return samp::Cdecl<int>(0x100B1140, o);
    return 0;
}
// 0x100B5AD0 / 0x100B5B20: radius of the model's collision sphere (+0x24): get / set.
float __cdecl GetModelColRadius(int model) {
    uint8_t* col = ModelCol(model);
    return col ? F<float>(col, 0x24) : 0.0f;
}
float __cdecl SetModelColRadius(int model, float r) {
    uint8_t* col = ModelCol(model);
    if (!col) return 0.0f;
    F<float>(col, 0x24) = r;
    return r;
}
// 0x100B5B80: center of the model's collision sphere (+0x18).
int __cdecl GetModelBoundCenter(int model, VECTOR* out) {
    uint8_t* col = ModelCol(model);
    if (!col) return 0;
    *out = F<VECTOR>(col, 0x18);
    return 1;
}
// 0x100B5BE0: same as in the original, reads the stack word 0x12 bytes above its argument (a bug in their source).
uint16_t __cdecl Unk_100B5BE0(void* p) {
    if (!p) return 0;
    volatile uint8_t* a = reinterpret_cast<volatile uint8_t*>(&p);
    return *reinterpret_cast<volatile uint16_t*>(a + 0x12);
}
// 0x100B5C10 / 0x100B5C30: model flags (+0x12) as a byte / a word.
uint8_t __stdcall GetModelFlags(int model) {
    uint8_t* mi = GetModelInfo(model);
    return mi ? mi[0x12] : 0;
}
uint16_t __stdcall GetModelFlags16(int model) {
    uint8_t* mi = GetModelInfo(model);
    return mi ? F<uint16_t>(mi, 0x12) : 0;
}
// 0x100B5C50: CWeapon 0x73FB10 (this + 8 arguments).
int __stdcall WeaponFire(void* weapon, void* a1, void* a2, void* a3, void* a4, int a5, int a6, int a7, int a8) {
    return samp::Thiscall<int>(0x73FB10, weapon, a1, a2, a3, a4, a5, a6, a7, a8);
}
// 0x100B5C80 — CWeapon 0x73AAC0(a, 0, 0).
int __stdcall WeaponUnk_100B5C80(void* weapon, void* a) { return samp::Thiscall<int>(0x73AAC0, weapon, a, 0, 0); }
// 0x100B5CA0: line test (pointer 0x10117414, GTA's 0x419F00).
bool __stdcall ProcessLineOfSight1(void* a, void* b, void* c) {
    return samp::Cdecl<bool>(G<uintptr_t>(0x10117414), a, b, c);
}
// 0x100B5CC0: same, but the pointer at the address from 0x10117418 (GTA's 0x9655CC) is swapped for 0x1026CCD0.
bool __stdcall ProcessLineOfSight2(void* a, void* b, void* c) {
    uintptr_t* p = G<uintptr_t*>(0x10117418);
    G<uintptr_t>(0x1026DD14) = *p;
    *p = samp::VA(0x1026CCD0);
    G<uint8_t>(0x1026DD18) = samp::Cdecl<uint8_t>(G<uintptr_t>(0x10117414), a, b, c);
    *G<uintptr_t*>(0x10117418) = G<uintptr_t>(0x1026DD14);
    return G<uint8_t>(0x1026DD18);
}
// 0x100B5D10
void* __cdecl Unk_100B5D10(void* a, void* b) { return samp::Cdecl<void*>(0x411E70, a, b); }
// 0x100B5D40: the segment from->to misses the entity's collision sphere (radius limited to 0.75…, × radius);
// with flag set, first checks that the entity is in the camera's view.
bool __stdcall IsLineOfSightClear(const VECTOR* from, const VECTOR* to, uint8_t* ent, const VECTOR* point, float radius,
                                  uint8_t flag) {
    if (!ent || !F<void*>(ent, 0x14)) return false;
    float line[8] = {};   // CColLine: start, pad, end, pad
    uint8_t* col = F<uint8_t*>(GetModelInfo(F<uint16_t>(ent, 0x22)), 0x14);
    if (!col) return false;
    if (flag) {
        float sphere[4] = {point->X, point->Y, point->Z, F<float>(col, 0x24)};
        if (!samp::Cdecl<void*>(0x100B3960, sphere)) return false;
    }
    float sph[4] = {0.0f, 0.0f, 0.0f, 0.0f};   // CColSphere centered at point
    line[0] = from->X - point->X;
    line[1] = from->Y - point->Y;
    line[2] = from->Z - point->Z;
    line[4] = to->X - point->X;
    line[5] = to->Y - point->Y;
    line[6] = to->Z - point->Z;
    double r = F<float>(col, 0x24);
    if (r < 0.5f) r = 0.5f * 1.5f;
    else if (r < 1.0f) r *= 1.5f;
    sph[3] = static_cast<float>(r * radius);
    G<uint8_t>(0x1026DD10) = samp::Cdecl<uint8_t>(0x417470, line, sph);
    return G<uint8_t>(0x1026DD10);
}
// 0x100B5E90: position and heading (degrees 0..360) of an entity; without a matrix they come from CPlacement.
void __cdecl GetEntityPosHeading(uint8_t* e, VECTOR* pos, float* heading) {
    uint8_t* m = F<uint8_t*>(e, 0x14);
    if (!m) {
        *pos = F<VECTOR>(e, 4);
        *heading = F<float>(e, 0x10);
        return;
    }
    *pos = F<VECTOR>(m, 0x30);
    double h = std::atan2(-static_cast<double>(F<float>(m, 0x10)), static_cast<double>(F<float>(m, 0x14))) * 57.2957764f;
    if (h < 0.0) h += 360.0f;
    else if (!(h < 360.0f)) h -= 360.0f;
    *heading = static_cast<float>(h);
}
// 0x100B5F20: matrix of a ped's bone (RpHAnimHierarchy +8, 0x40 bytes each).
int __cdecl GetBoneMatrix(uint8_t* e, MATRIX4X4* out, int bone) {
    if (!e || *reinterpret_cast<uintptr_t*>(e) == 0x863C40 || !F<void*>(e, 0x18)) return 0;
    void* hier = samp::Cdecl<void*>(0x734A40, F<void*>(e, 0x18));
    int idx = samp::Cdecl<int>(G<int>(0x1026E870) == 1 ? 0x7C51A0 : 0x7C51E0, hier, bone);
    std::memcpy(out, F<uint8_t*>(hier, 8) + (idx << 6), 0x40);
    return 1;
}
// 0x100B5FC0: a new GTA object of 0x30 bytes (0x40FC30) built with constructor 0x40FB60.
void* __cdecl Unk_100B5FC0() {
    void* p = samp::Cdecl<void*>(0x40FC30, 0x30);
    samp::Thiscall<void>(0x40FB60, p);
    return p;
}
// 0x100B5FF0: if field +4 isn't above limit, calls 0x537CE0(p + 0x20, field − 0x18, a, 0) and returns 1.
int __cdecl Unk_100B5FF0(uint8_t* p, uint32_t limit, void* a) {
    uint32_t v = F<uint32_t>(p, 4);
    if (v > limit) return 0;
    samp::Cdecl<void*>(0x537CE0, p + 0x20, v - 0x18, a, 0);
    return 1;
}
} // namespace game

void InjectGameUtilsHooks() {
    RH_FN("game::MatrixComponentToAngle",  0x100B4FA0, &game::MatrixComponentToAngle);
    RH_FN("game::Unk_100B5010",            0x100B5010, &game::Unk_100B5010);
    RH_FN("game::MatrixRotate",            0x100B5040, &game::MatrixRotate);
    RH_FN("game::Unk_100B5080",            0x100B5080, &game::Unk_100B5080);
    RH_FN("game::MatrixScale",             0x100B50B0, &game::MatrixScale);
    RH_FN("game::DegToHeading",            0x100B50E0, &game::DegToHeading);
    RH_FN("game::DegToHeadingNeg",         0x100B5150, &game::DegToHeadingNeg);
    RH_FN("game::FastSqrt",                0x100B51D0, &game::FastSqrt);
    RH_FN("game::IsNumeric",               0x100B5210, &game::IsNumeric);
    RH_FN("game::Unk_100B5240",            0x100B5240, &game::Unk_100B5240);
    RH_FN("game::SaveRasterBmp",           0x100B52C0, &game::SaveRasterBmp);
    RH_FN("game::DumpRasters",             0x100B5330, &game::DumpRasters);
    RH_FN("game::CreateRasters",           0x100B5400, &game::CreateRasters);
    RH_FN("game::RenderToRasters",         0x100B5490, &game::RenderToRasters);
    RH_FN("game::Unk_100B5510",            0x100B5510, &game::Unk_100B5510);
    RH_FN("game::FileExists",              0x100B5530, &game::FileExists);
    RH_FN("game::SanitizeText",            0x100B5550, &game::SanitizeText);
    RH_FN("game::IsHexChar",               0x100B5580, &game::IsHexChar);
    RH_FN("game::IsHexWChar",              0x100B55B0, &game::IsHexWChar);
    RH_FN("game::ParseColorCode",          0x100B55F0, &game::ParseColorCode);
    RH_FN("game::ParseColorCodeW",         0x100B5700, &game::ParseColorCodeW);
    RH_FN("game::StripColorCodes",         0x100B5830, &game::StripColorCodes);
    RH_FN("game::InsertControlKeys",       0x100B5870, &game::InsertControlKeys);
    RH_FN("game::Unk_100B5940",            0x100B5940, &game::Unk_100B5940);
    RH_FN("game::GetVehicleType",          0x100B5950, &game::GetVehicleType);
    RH_FN("game::Unk_100B59C0",            0x100B59C0, &game::Unk_100B59C0);
    RH_FN("game::DestroyRwObject",         0x100B5A20, &game::DestroyRwObject);
    RH_FN("game::RenderAtomic",            0x100B5A60, &game::RenderAtomic);
    RH_FN("game::RenderRwObject",          0x100B5AA0, &game::RenderRwObject);
    RH_FN("game::GetModelColRadius",       0x100B5AD0, &game::GetModelColRadius);
    RH_FN("game::SetModelColRadius",       0x100B5B20, &game::SetModelColRadius);
    RH_FN("game::GetModelBoundCenter",     0x100B5B80, &game::GetModelBoundCenter);
    RH_FN("game::Unk_100B5BE0",            0x100B5BE0, &game::Unk_100B5BE0);
    RH_FN("game::GetModelFlags",           0x100B5C10, &game::GetModelFlags);
    RH_FN("game::GetModelFlags16",         0x100B5C30, &game::GetModelFlags16);
    RH_FN("game::WeaponFire",              0x100B5C50, &game::WeaponFire);
    RH_FN("game::WeaponUnk_100B5C80",      0x100B5C80, &game::WeaponUnk_100B5C80);
    RH_FN("game::ProcessLineOfSight1",     0x100B5CA0, &game::ProcessLineOfSight1);
    RH_FN("game::ProcessLineOfSight2",     0x100B5CC0, &game::ProcessLineOfSight2);
    RH_FN("game::Unk_100B5D10",            0x100B5D10, &game::Unk_100B5D10);
    RH_FN("game::IsLineOfSightClear",      0x100B5D40, &game::IsLineOfSightClear);
    RH_FN("game::GetEntityPosHeading",     0x100B5E90, &game::GetEntityPosHeading);
    RH_FN("game::GetBoneMatrix",           0x100B5F20, &game::GetBoneMatrix);
    RH_FN("game::Unk_100B5FC0",            0x100B5FC0, &game::Unk_100B5FC0);
    RH_FN("game::Unk_100B5FF0",            0x100B5FF0, &game::Unk_100B5FF0);
}
