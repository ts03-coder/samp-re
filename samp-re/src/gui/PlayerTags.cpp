// Nicks and health bars above players, screenshots and the GUI frame (samp.dll):
//   CPlayerTags (0x1026E890, 0x1006C580–0x1006D035): nick text, status icon (SAMPAUX3) and HP/armour bars
//   drawn with DrawPrimitiveUP; loops over players 0x10073B20 / 0x10074C30; mouse capture around the menu 0x10073D80;
//   F8 screenshot 0x10074EB0; the D3D proxy device's Present 0x10075020, which draws the whole GUI every frame.
#include "../game/CGame.h"
#include "../game/GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/Msvc71String.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "../raknet/BitStream.h"
#include "../raknet/RakClient.h"
#include "../audio/CAudioStream.h"
#include "CChat.h"
#include "CDeathWindow.h"
#include "CFonts.h"
#include "CScoreboard.h"
#include <cstdio>

using game::orig::ScriptCommand;

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
inline int Ftol(double v) { return static_cast<int>(v); }
// Calls a COM method by its vtable offset (stdcall, this goes first).
template <typename R = long, typename... A> inline R VCall(void* obj, size_t off, A... a) {
    return (*reinterpret_cast<R(__stdcall***)(void*, A...)>(obj))[off / 4](obj, a...);
}
inline CGame* Game() { return samp::pGame(); }
inline void* Device() { return G<void*>(0x1026E888); }
// Vertex: D3DFVF_XYZRHW | D3DFVF_DIFFUSE (0x44).
struct TagVertex { float x, y, z, rhw; uint32_t color; };
// The bar's 12 vertices in samp's data (0x10102878): border (black, its colors never change), background, fill.
inline TagVertex* BarVerts() { return &G<TagVertex>(0x10102878); }
int g_rpcClickMap = 119;   // 0x100E9B44 RPC_ClickMap
}

// CPlayerTags: +0 IDirect3DDevice9*, +4 IDirect3DStateBlock9* (bars), +8 ID3DXSprite* (text).
class CPlayerTags {
public:
    void* m_pDevice;
    void* m_pStates;
    void* m_pSprite;

    CPlayerTags* Construct(void* device);                                      // 0x1006C580
    void Destruct();                                                           // 0x1006C5B0
    void EndHealthBar();                                                       // 0x1006C5E0
    void BeginLabel();                                                         // 0x1006C610
    void EndLabel();                                                           // 0x1006C620
    void DrawLabel(VECTOR* pos, const char* text, uint32_t color, float distToCam,
                   uint8_t drawStatus, int status);                            // 0x1006C630
    void DrawHealthBar(VECTOR* pos, float health, float armour, float distToCam);   // 0x1006C930
    void OnLostDevice();                                                       // 0x1006CEE0
    void OnResetDevice();                                                      // 0x1006CF10
    void BeginHealthBar();                                                     // 0x1006CF40
};
namespace {
inline CPlayerTags* Tags() { return G<CPlayerTags*>(0x1026E890); }
// Projects a point above the head: z += dist * 0.0475 + 0.2 (with the projection/view matrices samp saved).
bool ProjectTag(void* dev, const VECTOR* pos, float distToCam, float out[3]) {
    VECTOR in{pos->X, pos->Y, distToCam * 0.0475f + pos->Z + 0.2f};
    uint8_t vp[0x18];   // D3DVIEWPORT9
    VCall(dev, 0xC0, static_cast<void*>(vp));   // GetViewport
    float world[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    samp::Stdcall<void*>(0x100C6510, out, &in, vp, &G<float>(0x10140B00), &G<float>(0x10140AC0), world);   // D3DXVec3Project
    return !(out[2] > 1.0f);
}
}

// 0x1006C580: ctor(device): D3DX sprite; the state block is created later.
CPlayerTags* CPlayerTags::Construct(void* device) {
    m_pDevice = device;
    m_pStates = nullptr;
    m_pSprite = nullptr;
    samp::Stdcall<long>(0x100C6504, device, &m_pSprite);   // D3DXCreateSprite
    return this;
}
// 0x1006C5B0: dtor: Release for the state block, but the original frees the sprite with operator delete (kept as is).
void CPlayerTags::Destruct() {
    if (m_pStates) VCall(m_pStates, 0x08);
    if (m_pSprite) {
        samp::crt::Delete(m_pSprite);
        m_pSprite = nullptr;
    }
}
// 0x1006C5E0: end of the bars: ID3DXSprite::End, restore the saved device state.
void CPlayerTags::EndHealthBar() {
    if (m_pSprite) VCall(m_pSprite, 0x2C);
    if (m_pStates) VCall(m_pStates, 0x14);   // Apply
}
// 0x1006C610 / 0x1006C620 — ID3DXSprite::Begin(D3DXSPRITE_ALPHABLEND) / End.
void CPlayerTags::BeginLabel() {
    if (m_pSprite) VCall(m_pSprite, 0x20, 0x10u);
}
void CPlayerTags::EndLabel() {
    if (m_pSprite) VCall(m_pSprite, 0x2C);
}
// 0x1006C630: nick centered above the point (the bottom of the text is 0x11 below the projection). drawStatus draws the status icon
// on the left of the nick in the kill list's SAMPAUX3 font: "C" (background) and "E" (icon), only when status == 2 (AFK).
void CPlayerTags::DrawLabel(VECTOR* pos, const char* text, uint32_t color, float distToCam, uint8_t drawStatus,
                            int status) {
    float out[3];
    if (!ProjectTag(m_pDevice, pos, distToCam, out)) return;
    int x = Ftol(out[0]), y = Ftol(out[1]);
    CFonts* fonts = G<CFonts*>(0x1026E8E4);
    SIZE sz;
    fonts->MeasureSmallText(&sz, text, 0);
    RECT r{x - sz.cx / 2, y + (0x11 - sz.cy), x + sz.cx / 2, y};
    G<CFonts*>(0x1026E8E4)->RenderSmallText(m_pSprite, text, r, 0x100, color, 1);
    if (!drawStatus) return;
    CDeathWindow* dw = samp::pDeathWindow();
    if (!dw) return;
    if (!dw->m_bAuxFontInited) {
        dw->CreateAuxFonts();
        dw = samp::pDeathWindow();
    }
    void* icon = dw->m_pAuxFont1;
    void* back = dw->m_pAuxFont2;
    if (!icon || !back) return;
    const char* sBack = reinterpret_cast<const char*>(samp::VA(0x100E62F8));   // "C"
    const char* sIcon = reinterpret_cast<const char*>(samp::VA(0x100E62E0));   // "E"
    RECT calc{0, 0, 0, 0};
    VCall<int>(back, 0x38, static_cast<void*>(nullptr), sBack, 1, &calc, 0x505u, 0u);   // DrawTextA(DT_CALCRECT…)
    RECT box;
    box.top = y + (calc.bottom - calc.top) / 2 + 0x11;
    box.bottom = box.top + 2;
    box.left = x + (-0x16 - (calc.right - calc.left) / 2);
    box.right = box.left + 1;
    if (status != 2) return;
    VCall<int>(back, 0x38, static_cast<void*>(nullptr), sBack, 1, &box, 0x105u, 0xFF000000u);
    box.top -= 2;
    box.left -= 1;
    VCall<int>(icon, 0x38, static_cast<void*>(nullptr), sIcon, 1, &box, 0x105u, 0xFFE3E1E3u);
}
// 0x1006C930: health bar (red) below the nick. With armour it moves down by 8 and the grey armour bar goes
// above it. Values over 100 are clamped; negative health isn't drawn.
void CPlayerTags::DrawHealthBar(VECTOR* pos, float health, float armour, float distToCam) {
    float out[3];
    if (!ProjectTag(m_pDevice, pos, distToCam, out)) return;
    if (health < 0.0f) return;
    float X = static_cast<float>(Ftol(out[0]));
    float Y = static_cast<float>(Ftol(out[1]));
    TagVertex* v = BarVerts();
    TagVertex* frame = v;
    TagVertex* under = v + 4;
    TagVertex* fill = v + 8;
    for (int i = 0; i < 4; ++i) {
        fill[i].color = 0xFFB92228;
        under[i].color = 0xFF4B0B14;
    }
    frame[0].x = X - 20.0f; frame[0].y = Y + 18.0f;
    frame[1].x = X - 20.0f; frame[1].y = Y + 24.0f;
    frame[2].x = X + 21.0f; frame[2].y = Y + 24.0f;
    frame[3].x = X + 21.0f; frame[3].y = Y + 18.0f;
    under[0].x = fill[0].x = X - 19.0f; under[0].y = fill[0].y = Y + 19.0f;
    under[1].x = fill[1].x = X - 19.0f; under[1].y = fill[1].y = Y + 23.0f;
    under[2].x = X + 19.0f;             under[2].y = fill[2].y = Y + 23.0f;
    under[3].x = X + 19.0f;             under[3].y = fill[3].y = Y + 19.0f;
    if (!(health <= 100.0f)) health = 100.0f;
    fill[2].x = fill[3].x = health * 0.38461539f - 19.0f + X;
    if (armour > 0.0f)
        for (int i = 0; i < 12; ++i) v[i].y += 8.0f;
    VCall(m_pDevice, 0x164, 0x44u);   // SetFVF
    for (int b = 0; b < 3; ++b) VCall(m_pDevice, 0x14C, 6, 2u, static_cast<void*>(v + b * 4), 0x14u);   // DrawPrimitiveUP(TRIANGLEFAN)
    if (!(armour > 0.0f)) return;
    for (int i = 0; i < 4; ++i) {
        fill[i].color = 0xFFC8C8C8;
        under[i].color = 0xFF282828;
    }
    for (int i = 0; i < 12; ++i) v[i].y -= 8.0f;
    if (!(armour <= 100.0f)) armour = 100.0f;
    fill[2].x = fill[3].x = armour * 0.38461539f - 19.0f + X;
    VCall(m_pDevice, 0x164, 0x44u);
    for (int b = 0; b < 3; ++b) VCall(m_pDevice, 0x14C, 6, 2u, static_cast<void*>(v + b * 4), 0x14u);
}
// 0x1006CEE0: device lost.
void CPlayerTags::OnLostDevice() {
    if (m_pStates) {
        VCall(m_pStates, 0x08);
        m_pStates = nullptr;
    }
    if (m_pSprite) VCall(m_pSprite, 0x30);
}
// 0x1006CF10: device restored: the sprite and a block of all states (D3DSBT_ALL).
void CPlayerTags::OnResetDevice() {
    if (m_pSprite) VCall(m_pSprite, 0x34);
    if (!m_pStates) VCall(m_pDevice, 0xEC, 1, &m_pStates);   // CreateStateBlock
}
// 0x1006CF40: start of the bars: save the state, alpha blending, vertex color without texture or shaders, no Z.
void CPlayerTags::BeginHealthBar() {
    if (!m_pStates) OnResetDevice();
    if (m_pStates) VCall(m_pStates, 0x10);   // Capture
    if (m_pSprite) VCall(m_pSprite, 0x20, 1u);   // Begin(D3DXSPRITE_DONOTSAVESTATE)
    void* d = m_pDevice;
    VCall(d, 0xE4, 0x1B, 1u);   // ALPHABLENDENABLE
    VCall(d, 0xE4, 0x13, 5u);   // SRCBLEND = SRCALPHA
    VCall(d, 0xE4, 0x14, 6u);   // DESTBLEND = INVSRCALPHA
    VCall(d, 0xE4, 0x0F, 0u);   // ALPHATESTENABLE
    VCall(d, 0x10C, 0u, 1, 3u); // COLOROP = SELECTARG2
    VCall(d, 0x10C, 0u, 3, 0u); // COLORARG2 = DIFFUSE
    VCall(d, 0x10C, 0u, 4, 2u); // ALPHAOP = SELECTARG1
    VCall(d, 0x10C, 0u, 5, 0u); // ALPHAARG1 = DIFFUSE
    VCall(d, 0x170, static_cast<void*>(nullptr));   // SetVertexShader
    VCall(d, 0x1AC, static_cast<void*>(nullptr));   // SetPixelShader
    VCall(d, 0xE4, 0x07, 0u);   // ZENABLE
}

// 0x1006C500: CSnapshot: shows the 512×512 preview texture in the corner (debug).
class CSnapshotDbg {
public:
    void DrawDebug();
};
void CSnapshotDbg::DrawDebug() {
    void* tex = F<void*>(this, 0xC);
    if (!tex) return;
    uint32_t color = 0xFFFFFFFF;
    struct { float left, bottom, right, top; } rect{0.0f, 512.0f, 512.0f, 0.0f};
    samp::Cdecl<void>(0x100B2410, tex, &rect, &color);   // DrawSprite
}
// 0x1006C570: CDeathWindow: the SAMPAUX3 fonts exist.
class CDeathWindowAux {
public:
    int IsAuxFontInited() { return F<int>(this, 0x14B); }
};

namespace tags {
// Position of a player's tag in samp's data: the head (bone 8) or, for an RC car (state 0x13), the center of the vehicle.
static bool TagPos(CRemotePlayer* rp, CPlayerPed* ped) {
    VECTOR& head = G<VECTOR>(0x10140A8C);
    if (rp->m_byteUnk10A == 0x13 && rp->m_pVehicle && rp->m_pVehicle->Unk_100B7570()) {
        MATRIX4X4& m = G<MATRIX4X4>(0x10140848);
        rp->m_pVehicle->GetMatrix(&m);
        head = m.pos;
    } else {
        if (!ped->Unk_1009ECC0()) return false;
        head = VECTOR{0, 0, 0};
        ped->GetBonePosition(8, &head);
    }
    G<VECTOR>(0x10140AB4) = head;
    return true;
}
// Nicks are hidden behind walls (if the server settings say so): opcode 0x06BD from the camera.
static bool TagVisible(const NetGameSettings* s) {
    const float* aim = game::orig::GetLocalCameraAim();
    const VECTOR& p = G<VECTOR>(0x10140AB4);
    int clear = 0;
    if (s->m_bNoNametagsBehindWalls)
        clear = ScriptCommand(0x100EA724, static_cast<double>(p.X), static_cast<double>(p.Y), static_cast<double>(p.Z),
                              static_cast<double>(aim[3]), static_cast<double>(aim[4]), static_cast<double>(aim[5]),
                              1, 0, 0, 1, 0);
    return !samp::pNetGame()->m_pSettings->m_bNoNametagsBehindWalls || clear;
}

// 0x10073B20: health/armour bars of visible remote players (not NPCs) within nick distance.
void __cdecl DrawHealthBars() {
    CNetGame* ng = samp::pNetGame();
    if (!ng || !ng->m_pSettings->m_bNameTags) return;
    CPlayerPool* pool = ng->m_pPools->m_pPlayer;
    Game()->FindPlayerPed()->GetMatrix(&G<MATRIX4X4>(0x10140A48));
    Tags()->BeginHealthBar();
    int last = pool->m_nLastIndex;
    for (int i = 0; i <= last; ++i) {
        uint16_t id = static_cast<uint16_t>(i);
        if (id >= MAX_PLAYERS || pool->m_bNotEmpty[id] != 1) continue;
        CPlayerInfo* info = pool->m_pObject[id];
        if (!info) continue;
        CRemotePlayer* rp = info->m_pPlayer;
        if (!rp) continue;
        CPlayerPed* ped = rp->m_pPed;
        if (!ped || !rp->m_byteUnk10A || !rp->m_nUnk10) continue;
        if (!(ped->GetDistanceFromLocalPlayerPed() <= samp::pNetGame()->m_pSettings->m_fNameTagsDrawDist)) continue;
        if (!TagPos(rp, ped)) continue;
        if (!TagVisible(samp::pNetGame()->m_pSettings)) continue;
        if (rp->m_bIsNPC) continue;
        float health = rp->m_fHealth, armour = rp->m_fArmour;
        Tags()->DrawHealthBar(&G<VECTOR>(0x10140AB4), health, armour,
                              static_cast<float>(ped->GetDistanceFromLocalPlayerPed()));
    }
    Tags()->EndHealthBar();
}
// 0x10074C30: "name (id)" of visible remote players (not NPCs) in the player's color; AFK icon with /nametagstatus.
void __cdecl DrawPlayerTags() {
    CNetGame* ng = samp::pNetGame();
    if (!ng || !ng->m_pSettings->m_bNameTags) return;
    Tags()->BeginLabel();
    CPlayerPool* pool = samp::pNetGame()->m_pPools->m_pPlayer;
    Game()->FindPlayerPed()->GetMatrix(&G<MATRIX4X4>(0x10140A48));
    int last = pool->m_nLastIndex;
    char* label = &G<char>(0x101409C8);
    for (int i = 0; i <= last; ++i) {
        uint16_t id = static_cast<uint16_t>(i);
        if (id >= MAX_PLAYERS || pool->m_bNotEmpty[id] != 1) continue;
        CPlayerInfo* info = pool->m_pObject[id];
        if (!info) continue;
        CRemotePlayer* rp = info->m_pPlayer;
        if (!rp) continue;
        CPlayerPed* ped = rp->m_pPed;
        if (!ped || !rp->m_byteUnk10A || !rp->m_nUnk10) continue;
        if (!(ped->GetDistanceFromLocalPlayerPed() <= samp::pNetGame()->m_pSettings->m_fNameTagsDrawDist)) continue;
        if (!TagPos(rp, ped)) continue;
        if (!TagVisible(samp::pNetGame()->m_pSettings)) continue;
        std::sprintf(label, "%s (%d)", pool->GetPlayerName(static_cast<uint16_t>(i)), i);
        if (rp->m_bIsNPC) continue;
        int status = rp->GetUnk1D1();
        uint8_t showStatus = samp::pNetGame()->m_bNametagStatus;
        float dist = static_cast<float>(ped->GetDistanceFromLocalPlayerPed());
        Tags()->DrawLabel(&G<VECTOR>(0x10140AB4), label, rp->GetColorAsARGB(), dist, showStatus, status);
    }
    Tags()->EndLabel();
}
// 0x10073D80: captures the DirectInput mouse again when the pause menu opens or closes.
void __cdecl UpdateMenuMouse() {
    CGame* game = Game();
    if (!game) return;
    uint8_t& inMenu = G<uint8_t>(0x10140AA0);
    if (game->Unk_100A0210() && !inMenu) {
        inMenu = 1;
        game->ReleaseMouse();
        return;
    }
    if (!Game()->Unk_100A0210() && inMenu) {
        inMenu = 0;
        Game()->ReleaseMouse();
    }
}
// 0x10074EB0: screenshot: copies the front buffer to A8R8G8B8 and saves the client area of the GTA window as PNG
// (My Documents\GTA San Andreas User Files\SAMP\screens\sa-mp-NNN.png). The original never releases the surface.
void __cdecl TakeScreenshot() {
    G<int>(0x1012DD3C) = 0;
    msvc71::string path;
    path.init();
    int index = samp::Cdecl<int>(0x10061B00, &path);   // next free file number
    void* dev = Device();
    void* surf = nullptr;
    int h = GetSystemMetrics(SM_CYSCREEN);
    int w = GetSystemMetrics(SM_CXSCREEN);
    VCall(dev, 0x90, w, h, 0x15, 3, &surf, static_cast<void*>(nullptr));   // CreateOffscreenPlainSurface(SCRATCH)
    if (VCall(Device(), 0x84, 0u, surf) < 0) {   // GetFrontBufferData
        samp::pChat()->AddInfoMessage(reinterpret_cast<const char*>(samp::VA(0x100EA740)));   // "Unable to save screenshot."
    } else {
        HWND wnd = Abs<HWND>(0xC97C1C);
        POINT pt{0, 0};
        ClientToScreen(wnd, &pt);
        RECT r;
        GetClientRect(Abs<HWND>(0xC97C1C), &r);
        r.left += pt.x;
        r.right += pt.x;
        r.top += pt.y;
        r.bottom += pt.y;
        samp::Stdcall<long>(0x100C653A, path.c_str(), 3, surf, static_cast<void*>(nullptr), &r);   // D3DXSaveSurfaceToFileA(PNG)
        samp::pChat()->AddDebugMessage(reinterpret_cast<const char*>(samp::VA(0x100EA75C)), index);   // "Screenshot Taken - sa-mp-%03i.png"
    }
    if (path.capacity >= 16) samp::crt::Delete(path._bx.ptr);
}

// 0x10075020: Present of the proxy device: draws all of samp's GUI before the frame is shown.
//   Outside the menu: bars/nicks, radio text, debug vehicle labels (flag 0x1026E900), then one of: the player
//   list (TAB), F5 network statistics, F10 server statistics (empty), or F1 and the usual GUI: chat bubbles,
//   3D text labels, chat, input, kill list, dialogs, DXUT panels, object/textdraw selection.
//   In the pause menu: a right click on the map sends RPC 119 ClickMap with the marker position (z is the ground + 2).
long __stdcall Present(void* /*proxy*/, const RECT* src, const RECT* dst, HWND wnd, const void* dirty) {
    if (G<int>(0x1012DD3C)) TakeScreenshot();
    UpdateMenuMouse();
    if (!Game()->Unk_100A0210()) {
        bool common = true;
        if (CNetGame* ng = samp::pNetGame()) {
            CVehiclePool* vp = ng->m_pPools->m_pVehicle;
            DrawHealthBars();
            DrawPlayerTags();
            if (CAudioStream* as = samp::pAudioStream()) as->DrawInfo();
            if (G<uint8_t>(0x1026E900)) {
                if (CLabelRenderer* lr = samp::pLabelRenderer()) lr->Begin();
                for (uint16_t i = 0; i < MAX_VEHICLES; ++i) {
                    if (vp->m_bNotEmpty[i] != 1) continue;
                    CVehicle* v = vp->m_pObject[i];
                    if (!v) continue;
                    if (!(v->GetDistanceFromCamera() <= 20.0)) continue;
                    MATRIX4X4 m;
                    v->GetMatrix(&m);
                    VECTOR pos = m.pos;
                    const VECTOR& sp = vp->m_spawnedAt[i];
                    uint8_t preloaded = *(reinterpret_cast<uint8_t*>(Game()) + v->GetModelIndex() - 0x122);
                    char text[0x200];
                    std::sprintf(text, reinterpret_cast<const char*>(samp::VA(0x100EA780)), static_cast<int>(i),
                                 v->GetModelIndex(), v->GetVehicleSubtype(), static_cast<double>(v->GetHealth()),
                                 static_cast<unsigned>(preloaded), v->GetDistanceFromCamera(),
                                 static_cast<unsigned>(v->GetField488()), static_cast<double>(m.pos.X),
                                 static_cast<double>(m.pos.Y), static_cast<double>(m.pos.Z),
                                 static_cast<double>(sp.X), static_cast<double>(sp.Y), static_cast<double>(sp.Z));
                    samp::pLabelRenderer()->Draw(&pos, text, 0xFF358BD4, 1, 0);
                }
                if (CLabelRenderer* lr = samp::pLabelRenderer()) lr->End();
            }
            if (samp::pNetGame()) {
                if (F<int>(samp::pScoreboard(), 0)) {
                    Game()->Unk_100A1680(0);
                    samp::pScoreboard()->Draw();
                    common = false;
                } else if (GetAsyncKeyState(VK_F5) && samp::pNetGame()->m_nGameState == 5) {
                    Game()->Unk_100A1680(0);
                    if (void* ns = G<void*>(0x1026E8B4)) samp::Thiscall<void>(0x100605F0, ns);   // CNetStats::Draw
                    common = false;
                } else if (GetAsyncKeyState(VK_F10)) {
                    Game()->Unk_100A1680(0);
                    if (void* ss = G<void*>(0x1026E8B8)) samp::Thiscall<void>(0x10070B70, ss);   // CSrvNetStats::Draw
                    common = false;
                } else if (samp::pNetGame() && GetAsyncKeyState(VK_F1)) {
                    if (void* kh = G<void*>(0x1026E8BC)) samp::Thiscall<void>(0x1006B3C0, kh);   // CKeyHelp::Show
                }
            }
        }
        if (common) {
            Game()->Unk_100A1680(F<int>(samp::pChat(), 8) ? 1 : 0);
            if (Game() && Game()->FindPlayerPed() && Game()->FindPlayerPed()->GetDrunkLevel() > 5000)
                Game()->Unk_100A1680(0);
            if (void* cb = G<void*>(0x1026E8C0)) samp::Thiscall<void>(0x10066760, cb);   // CChatBubble::Draw
            if (CNetGame* ng = samp::pNetGame())
                if (CLabelPool* lp = ng->m_pPools->m_pLabel) samp::Thiscall<void>(0x10001340, lp);   // CLabelPool::Draw
            if (CChat* chat = samp::pChat()) samp::Thiscall<void>(0x10067680, chat);   // CChat::Draw
            if (CInput* in = samp::pInput()) samp::Thiscall<void>(0x10068F80, in);     // CInput::Unk_10068F80
            if (CDeathWindow* dw = samp::pDeathWindow()) dw->Draw();
            if (samp::pNetGame()) {
                if (CDialog* dlg = samp::pDialog()) samp::Thiscall<void>(0x1006F140, dlg);   // CDialog::Draw
                if (samp::pNetGame()) {
                    if (void* w = G<void*>(0x1026E89C)) samp::Thiscall<void>(0x100713D0, w);
                    if (samp::pNetGame())
                        if (void* dl = samp::pDownloadWindow()) samp::Thiscall<void>(0x1006A1A0, dl);   // CDownloadWindow::Draw
                }
            }
            if (void* d = G<void*>(0x1026E96C)) samp::Thiscall<long>(0x100901D0, d, 10.0f);   // dlg::OnRender
            if (void* d = G<void*>(0x1026E974)) samp::Thiscall<long>(0x100901D0, d, 10.0f);
            if (void* oe = G<void*>(0x1026E8A8)) samp::Thiscall<void>(0x10073090, oe);   // CObjectEdit::Render
            if (void* os = G<void*>(0x1026E8AC)) samp::Thiscall<void>(0x1006D490, os);   // CObjectSelection::Render
            if (void* ts = G<void*>(0x1026E8B0)) samp::Thiscall<void>(0x10070D20, ts);   // CTextDrawSelection::Render
        }
    } else if (Game()->Unk_100A0210() && samp::pNetGame() && Abs<int>(0xBA6774) && (GetAsyncKeyState(VK_RBUTTON) & 1) &&
               !Abs<uint8_t>(0xBA8298)) {
        // The player's map marker: the last CRadar::ms_RadarTrace entry of type 0x1203.
        float x = 0.0f, y = 0.0f;   // uninitialized in the original
        for (int k = 0; k < 0xAF; ++k) {
            uintptr_t e = 0xBA873D + k * 0x28;
            if (Abs<uint16_t>(e) == 0x1203) {
                x = Abs<float>(e - 0x1D);
                y = Abs<float>(e - 0x19);
            }
        }
        raknet::BitStream bs;
        bs.WriteBits(&x, 32, true);
        bs.WriteBits(&y, 32, true);
        using GroundZFn = float(__cdecl*)(float, float);
        float z = G<GroundZFn>(0x10102BDC)(x, y) + 2.0f;   // CWorld::FindGroundZForCoord (a pointer in samp's data)
        bs.WriteBits(&z, 32, true);
        samp::pNetGame()->m_pRakClient->RPC(&g_rpcClickMap, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE, 0, false);
    }
    if (G<int>(0x1026DD30)) samp::Cdecl<void>(0x1009DD80);   // game::ProcessDebugMode
    samp::Cdecl<void>(0x1009D1A0);                            // game::CheckPoolIntegrity
    long hr = VCall(Device(), 0x44, src, dst, wnd, dirty);   // IDirect3DDevice9::Present
    samp::Cdecl<void>(0x1009D1A0);
    return hr;
}
} // namespace tags

void InjectPlayerTagsHooks() {
    RH_METHOD("CPlayerTags::CPlayerTags",     0x1006C580, &CPlayerTags::Construct);
    RH_METHOD("CPlayerTags::~CPlayerTags",    0x1006C5B0, &CPlayerTags::Destruct);
    RH_METHOD("CPlayerTags::EndHealthBar",    0x1006C5E0, &CPlayerTags::EndHealthBar);
    RH_METHOD("CPlayerTags::BeginLabel",      0x1006C610, &CPlayerTags::BeginLabel);
    RH_METHOD("CPlayerTags::EndLabel",        0x1006C620, &CPlayerTags::EndLabel);
    RH_METHOD("CPlayerTags::DrawLabel",       0x1006C630, &CPlayerTags::DrawLabel);
    RH_METHOD("CPlayerTags::DrawHealthBar",   0x1006C930, &CPlayerTags::DrawHealthBar);
    RH_METHOD("CPlayerTags::OnLostDevice",    0x1006CEE0, &CPlayerTags::OnLostDevice);
    RH_METHOD("CPlayerTags::OnResetDevice",   0x1006CF10, &CPlayerTags::OnResetDevice);
    RH_METHOD("CPlayerTags::BeginHealthBar",  0x1006CF40, &CPlayerTags::BeginHealthBar);
    RH_METHOD("CSnapshot::DrawDebug",         0x1006C500, &CSnapshotDbg::DrawDebug);
    RH_METHOD("CDeathWindow::IsAuxFontInited",0x1006C570, &CDeathWindowAux::IsAuxFontInited);
    RH_FN("tags::DrawHealthBars",             0x10073B20, &tags::DrawHealthBars);
    RH_FN("tags::UpdateMenuMouse",            0x10073D80, &tags::UpdateMenuMouse);
    RH_FN("tags::DrawPlayerTags",             0x10074C30, &tags::DrawPlayerTags);
    RH_FN("tags::TakeScreenshot",             0x10074EB0, &tags::TakeScreenshot);
    RH_FN("tags::Present",                    0x10075020, &tags::Present);
}
