// Text in the world and small GUI objects (0x10066670–0x1006B6D0): CKeyHelp (the F1 window), CLabelRenderer (text at a
// world point, projected with D3DXVec3Project), CSnapshot::Init (RW camera for model previews), CChatBubble (text above
// a player's head, 1004 entries of 0x118 bytes).
#include "../game/CGame.h"
#include "../game/GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "CDialog.h"
#include "CFonts.h"
#include <cstring>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
inline int Ftol(double v) { return static_cast<int>(v); }
inline void* Sprite(CLabelRenderer* r) { return F<void*>(r, 4); }
}

// ---- CKeyHelp (0x1026E8BC): +0 device ----
class CKeyHelp {
public:
    CKeyHelp* Construct(void* device);   // 0x1006B3B0
    void Show();                         // 0x1006B3C0
};
CKeyHelp* CKeyHelp::Construct(void* device) {
    F<void*>(this, 0) = device;
    return this;
}
// 0x1006B3C0: F1: key help in a dialog (if no other dialog is open).
void CKeyHelp::Show() {
    CDialog* d = G<CDialog*>(0x1026E898);
    if (F<int>(d, 0x28)) return;
    d->Show(1, 0, "SA-MP Keys:", reinterpret_cast<const char*>(samp::VA(0x100EA418)), "OK",
            reinterpret_cast<const char*>(samp::VA(0x100E59C9)), 0);
}

// ---- CLabelRenderer (0x1026E8A4) ----
// 0x1006B440: ctor(device): D3DX sprite.
CLabelRenderer* CLabelRenderer::Construct(void* device) {
    F<void*>(this, 0) = device;
    samp::Stdcall<long>(0x100C6504, device, &F<void*>(this, 4));   // D3DXCreateSprite
    return this;
}
// 0x1006B4A0: the line from the camera to the point is clear (opcode 0x06BD is_line_of_sight_clear: buildings, no vehicles…).
int CLabelRenderer::IsPosVisible(float x, float y, float z) {
    const float* aim = samp::Cdecl<const float*>(0x1009C270);   // GetLocalCameraAim: +0xC is the camera position
    if (!aim) return 0;
    return ScriptCommand(0x100EA5C0, static_cast<double>(x), static_cast<double>(y), static_cast<double>(z),
                         static_cast<double>(aim[3]), static_cast<double>(aim[4]), static_cast<double>(aim[5]),
                         1, 0, 0, 1, 0) ? 1 : 0;
}
// 0x1006B500 / 0x1006B510 — ID3DXSprite::Begin(D3DXSPRITE_ALPHABLEND) / End.
void CLabelRenderer::Begin() {
    if (void* s = Sprite(this)) (*reinterpret_cast<long(__stdcall***)(void*, unsigned)>(s))[0x20 / 4](s, 0x10);
}
void CLabelRenderer::End() {
    if (void* s = Sprite(this)) (*reinterpret_cast<long(__stdcall***)(void*)>(s))[0x2C / 4](s);
}
// 0x1006B520: projects a point (with the projection/view matrices samp saved at 0x10140B00/0x10140AC0) and draws small
// centered text there (DT_CENTER | DT_NOCLIP). Points behind the camera (z > 1) aren't drawn.
void CLabelRenderer::Draw(VECTOR* pos, char* text, uint32_t color, int shadow, int testLOS) {
    void* dev = F<void*>(this, 0);
    if (!dev) return;
    if (static_cast<uint8_t>(testLOS) && !IsPosVisible(pos->X, pos->Y, pos->Z)) return;
    uint8_t vp[0x18];   // D3DVIEWPORT9
    (*reinterpret_cast<long(__stdcall***)(void*, void*)>(dev))[0xC0 / 4](dev, vp);   // GetViewport
    float world[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    float out[3];
    samp::Stdcall<void*>(0x100C6510, out, pos, vp, &G<float>(0x10140B00), &G<float>(0x10140AC0), world);   // D3DXVec3Project
    if (out[2] > 1.0f) return;
    int x = Ftol(out[0]), y = Ftol(out[1]);
    RECT r{x, y, x + 1, y + 1};
    G<CFonts*>(0x1026E8E4)->RenderSmallText(Sprite(this), text, r, 0x101, color, shadow);
}

// ---- CSnapshot (0x1026E8F0): +0 RwCamera, +4 RwFrame, +8 RpLight, +0xC texture, +0x10 raster, +0x14 z-raster ----
class CSnapshot {
public:
    bool Init();   // 0x1006B6D0
};
// 0x1006B6D0: light, 256×256 rasters, a camera 50 m above the origin turned by 90°.
bool CSnapshot::Init() {
    void* light = samp::Cdecl<void*>(0x100B1270, 2);   // RpLightCreate(rpLIGHTAMBIENT)
    F<void*>(this, 8) = light;
    if (!light) return false;
    float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    samp::Cdecl<void*>(0x100B12E0, light, white);                                 // RpLightSetColor
    F<void*>(this, 0x10) = samp::Cdecl<void*>(0x100B0E40, 0x100, 0x100, 0, 0x505);   // RasterCreate: color
    F<void*>(this, 0x14) = samp::Cdecl<void*>(0x100B0E40, 0x100, 0x100, 0, 1);       // z-buffer
    F<void*>(this, 0) = samp::Cdecl<void*>(0x100B0FA0);                           // RwCameraCreate
    F<void*>(this, 4) = samp::Cdecl<void*>(0x100B0F00);                           // RwFrameCreate
    float up[3] = {0.0f, 0.0f, 50.0f};
    samp::Cdecl<void*>(0x100B1460, F<void*>(this, 4), up, 1);                     // RwFrameTranslate
    samp::Cdecl<void*>(0x100B1490, F<void*>(this, 4), 0, 90.0f);                  // rotate the frame
    if (!F<void*>(this, 0) || !F<void*>(this, 4) || !F<void*>(this, 0x10) || !F<void*>(this, 0x14)) return false;
    samp::Cdecl<void*>(0x100B1120, F<void*>(this, 0), F<void*>(this, 0x10), F<void*>(this, 0x14));   // camera rasters
    samp::Cdecl<void*>(0x100B10F0, F<void*>(this, 0), F<void*>(this, 4));         // camera frame
    samp::Cdecl<void*>(0x100B11F0, F<void*>(this, 0), 300.0f, 0.01f);             // far/near plane
    float window[2] = {0.5f, 0.5f};
    samp::Cdecl<void*>(0x100B1240, F<void*>(this, 0), window);                    // view window
    samp::Cdecl<void*>(0x100B1430, F<void*>(this, 0), 1);                         // perspective
    samp::Cdecl<void*>(0x100B1020, F<void*>(this, 0));                            // add the camera to the world
    F<void*>(this, 0xC) = samp::Cdecl<void*>(0x100B0E90, F<void*>(this, 0x10));   // RwTextureCreate
    return true;
}

// ---- CChatBubble (0x1026E8C0) ----
// Entry: +0 active, +4 text (up to 0x90 characters, wrapped at 0x24), +0x104 time shown, +0x108 duration,
// +0x10C ARGB color, +0x110 distance, +0x114 number of lines.
class CChatBubble {
public:
    CChatBubble* Construct();                                                    // 0x10066670
    void Add(uint16_t player, const char* text, uint32_t rgba, float dist, int duration);   // 0x100666A0
    void Draw();                                                                 // 0x10066760
};
CChatBubble* CChatBubble::Construct() {
    std::memset(this, 0, 0x44A20);
    return this;
}
void CChatBubble::Add(uint16_t player, const char* text, uint32_t rgba, float dist, int duration) {
    if (player >= 1004) return;
    uint8_t* e = reinterpret_cast<uint8_t*>(this) + player * 0x118;
    std::memset(e, 0, 0x118);
    if (std::strlen(text) > 0x90) return;
    std::strcpy(reinterpret_cast<char*>(e + 4), text);
    F<int>(e, 0x114) = samp::Cdecl<int>(0x10016FB0, e + 4, 0x24, 0xC);   // wrap the lines and count them
    F<uint32_t>(e, 0x10C) = (rgba >> 8) | 0xFF000000;
    F<float>(e, 0x110) = dist;
    F<int>(e, 0x108) = duration;
    F<uint32_t>(e, 0x104) = GetTickCount();
    F<int>(e, 0) = 1;
}
// 0x10066760: above the head (bone 8) of streamed-in players; the farther the camera and the more lines, the higher.
void CChatBubble::Draw() {
    if (!G<CGame*>(0x1026E8F4)->FindPlayerPed() || !G<void*>(0x1026E8DC)) return;
    uint8_t* pp = F<uint8_t*>(F<uint8_t*>(G<uint8_t*>(0x1026E8DC), 0x3DE), 8);
    uint32_t now = GetTickCount();
    CLabelRenderer* lr = G<CLabelRenderer*>(0x1026E8A4);
    if (lr) lr->Begin();
    for (int i = 0; i < 1004; ++i) {
        uint8_t* e = reinterpret_cast<uint8_t*>(this) + i * 0x118;
        if (!F<int>(e, 0)) continue;
        if (now > F<uint32_t>(e, 0x108) + F<uint32_t>(e, 0x104)) {
            F<int>(e, 0) = 0;
            continue;
        }
        if (!F<int>(pp, 0xFB4 + i * 4)) continue;
        uint8_t** slot = F<uint8_t**>(pp, 4 + i * 4);
        uint8_t* rp = slot ? *slot : nullptr;
        if (!F<void*>(rp, 0) || !F<uint8_t>(rp, 0x10A)) continue;
        CPlayerPed* ped = F<CPlayerPed*>(slot ? *slot : nullptr, 0);
        if (!ped) continue;
        if (!(ped->GetDistanceFromCamera() <= F<float>(e, 0x110))) continue;
        VECTOR head;
        ped->GetBonePosition(8, &head);
        VECTOR p = head;
        double n = F<int>(e, 0x114) - 1;
        float a = static_cast<float>(0.02f * n);
        float b = static_cast<float>(n * 0.0125f);
        double d = ped->GetDistanceFromLocalPlayerPed();
        p.Z = static_cast<float>((static_cast<double>(b) + 0.065f) * d + a + p.Z + 0.2f);
        G<CLabelRenderer*>(0x1026E8A4)->Draw(&p, reinterpret_cast<char*>(e + 4), F<uint32_t>(e, 0x10C), 1, 0);
    }
    if (G<CLabelRenderer*>(0x1026E8A4)) G<CLabelRenderer*>(0x1026E8A4)->End();
}

void InjectLabelsHooks() {
    RH_METHOD("CKeyHelp::Construct",       0x1006B3B0, &CKeyHelp::Construct);
    RH_METHOD("CKeyHelp::Show",            0x1006B3C0, &CKeyHelp::Show);
    RH_METHOD("CLabelRenderer::Construct", 0x1006B440, &CLabelRenderer::Construct);
    RH_METHOD("CLabelRenderer::IsPosVisible", 0x1006B4A0, &CLabelRenderer::IsPosVisible);
    RH_METHOD("CLabelRenderer::Begin",     0x1006B500, &CLabelRenderer::Begin);
    RH_METHOD("CLabelRenderer::End",       0x1006B510, &CLabelRenderer::End);
    RH_METHOD("CLabelRenderer::Draw",      0x1006B520, &CLabelRenderer::Draw);
    RH_METHOD("CSnapshot::Init",           0x1006B6D0, &CSnapshot::Init);
    RH_METHOD("CChatBubble::CChatBubble",  0x10066670, &CChatBubble::Construct);
    RH_METHOD("CChatBubble::Add",          0x100666A0, &CChatBubble::Add);
    RH_METHOD("CChatBubble::Draw",         0x10066760, &CChatBubble::Draw);
}
