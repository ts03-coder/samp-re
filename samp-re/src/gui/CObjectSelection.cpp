// CObjectSelection (SelectObject) and CTextDrawSelection (SelectTextDraw): picking things with the mouse.
#include "CObjectSelection.h"
#include "CChat.h"
#include "CInput.h"
#include "CObjectEdit.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "../raknet/BitStream.h"
#include "../raknet/RakClient.h"
#include "../game/CGame.h"
#include "../game/GameObjects.h"
#include <cstdio>

using raknet::BitStream;

namespace {
int g_rpcSelectObject = 27;     // 0x100E5E9C
int g_rpcClickTextDraw = 83;    // 0x100E6268

inline HWND GameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }
inline int GameCursorShown(CGame* g) { return *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(g) + 0x61); }
inline int& GameUnk65(CGame* g)      { return *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(g) + 0x65); }
inline void GameUnk_1009FEC0(CGame* g) { samp::Thiscall<void>(0x1009FEC0, g); }
// 0x10073850: a ray from the camera through the cursor, dist long.
inline void GetCursorRay(float dist, VECTOR* from, VECTOR* to) { samp::Cdecl<void>(0x10073850, dist, from, to); }
inline CObjectEdit* ObjectEdit() { return samp::Var<CObjectEdit*>(samp::addr::pObjEditA); }

constexpr float kMaxDistance = 150.0f;

CObject* FindObject(uint16_t id) {
    CObjectPool* op = samp::pNetGame()->m_pPools->m_pObject;
    if (id > MAX_OBJECTS - 1 || !op->m_bNotEmpty[id]) return nullptr;
    return op->m_pObject[id];
}
inline bool InRange(CEntity* e) { return !(e->GetDistanceFromLocalPlayerPed() > kMaxDistance); }

// CTextDraw: "selectable" flag, screen rectangle, hover highlight.
inline uint8_t TdSelectable(CTextDraw* t) { return reinterpret_cast<uint8_t*>(t)[0x9A7]; }
inline uint8_t TdHasRect(CTextDraw* t)    { return reinterpret_cast<uint8_t*>(t)[0x9BF]; }
inline RECT* TdRect(CTextDraw* t)         { return reinterpret_cast<RECT*>(reinterpret_cast<uint8_t*>(t) + 0x9C1); }
inline void TdSetHover(CTextDraw* t, uint8_t on, uint32_t color) {
    reinterpret_cast<uint8_t*>(t)[0x9D1] = on;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(t) + 0x9D2) = color;
}
}

// ---- CObjectSelection ----

// 0x1006D290
CObjectSelection* CObjectSelection::Construct() {
    m_bEnabled = 0;
    m_nHoveredId = 0xFFFF;
    return this;
}

// 0x1006D2A0
uint16_t CObjectSelection::GetObjectUnderCursor() {
    if (!samp::pNetGame()) return 0xFFFF;
    VECTOR from, to;
    GetCursorRay(kMaxDistance, &from, &to);
    return samp::pNetGame()->m_pPools->m_pObject->FindAlongRay(kMaxDistance, &from, &to);
}

// 0x1006D2F0: axes and the "[id, type] Distance" label over the hovered object.
void CObjectSelection::DrawHovered() {
    if (!samp::pNetGame()) return;
    CObject* o = FindObject(m_nHoveredId);
    if (!o || !InRange(o)) return;
    MATRIX4X4 m;
    o->GetMatrix(&m);
    VECTOR pos = m.pos;
    ObjectEdit()->DrawAxes(&m, 1.0f);
    char text[0x100];
    std::sprintf(text, "[id: %d, type: %d]\nDistance: %.2fm\n", m_nHoveredId, o->GetModelIndex(), o->GetDistanceFromLocalPlayerPed());
    samp::pLabelRenderer()->Begin();
    samp::pLabelRenderer()->Draw(&pos, text, 0xFFD47B75, 1, 0);
    samp::pLabelRenderer()->End();
}

// 0x1006D410
void CObjectSelection::Enable(int enable) {
    if (m_bEnabled && !enable) {
        samp::pGame()->Unk_1009FFE0(0, 1);
        if (samp::pInput()->m_bEnabled) {
            samp::pInput()->Close();
            samp::pInput()->Open();
        }
    }
    if (!m_bEnabled && enable) {
        samp::pGame()->Unk_1009FFE0(0, 1);
        GameUnk65(samp::pGame()) = 0;
        GameUnk_1009FEC0(samp::pGame());
    }
    m_bEnabled = enable;
}

// 0x1006D490: cursor (hidden while Space is held) and the search for an object under it.
void CObjectSelection::Render() {
    if (!m_bEnabled) return;
    uint16_t lr, ud;
    uint16_t keys = samp::pGame()->FindPlayerPed()->GetKeys(&lr, &ud);
    if (keys & 8) {
        samp::pGame()->Unk_1009FFE0(0, 1);
    } else {
        dx::ComCall<int, 0x30>(samp::Var<void*>(samp::addr::pD3DDevice), 1);   // IDirect3DDevice9::ShowCursor
        samp::pGame()->Unk_1009FFE0(3, 0);
    }
    m_nHoveredId = 0xFFFF;
    if (!GameCursorShown(samp::pGame())) return;
    uint16_t id = GetObjectUnderCursor();
    if (id == 0xFFFF || id > MAX_OBJECTS - 1) return;
    CObjectPool* op = samp::pNetGame()->m_pPools->m_pObject;
    if (!op->m_bNotEmpty[id]) return;
    CObject* o = op->GetAt(id);
    if (!o || !InRange(o)) return;
    m_nHoveredId = id;
    DrawHovered();
}

// 0x1006D560: RPC 27: type (0), id, model, position.
void CObjectSelection::SendSelection() {
    CObject* o = FindObject(m_nHoveredId);
    if (!o) return;
    MATRIX4X4 m;
    o->GetMatrix(&m);
    BitStream bs;
    uint32_t v = 0;
    bs.WriteBits(&v, 32, true);
    v = m_nHoveredId;
    bs.WriteBits(&v, 16, true);
    v = static_cast<uint32_t>(o->GetModelIndex());
    bs.WriteBits(&v, 32, true);
    bs.WriteBits(&m.pos.X, 32, true);
    bs.WriteBits(&m.pos.Y, 32, true);
    bs.WriteBits(&m.pos.Z, 32, true);
    samp::pNetGame()->m_pRakClient->RPC(&g_rpcSelectObject, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
}

// 0x1006D6D0
int CObjectSelection::OnMouseMessage(uint32_t msg, uint32_t, uint32_t) {
    if (!m_bEnabled || msg != WM_LBUTTONUP) return 0;
    SendSelection();
    return 1;
}

// ---- CTextDrawSelection ----

// 0x10070BC0
void CTextDrawSelection::ResetHover() {
    if (!samp::pNetGame()) return;
    CTextDrawPool* tp = samp::pNetGame()->m_pPools->m_pTextDraw;
    if (!tp) return;
    for (uint32_t i = 0; i < MAX_TEXT_DRAWS; ++i) {
        uint16_t id = static_cast<uint16_t>(i);
        if (tp->m_bNotEmpty[id] && tp->m_pObject[id]) TdSetHover(tp->m_pObject[id], 0, 0);
    }
}

// 0x10070C20
void CTextDrawSelection::ProcessHover() {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(GameWindow(), &pt);
    if (!samp::pNetGame()) return;
    CTextDrawPool* tp = samp::pNetGame()->m_pPools->m_pTextDraw;
    if (!tp) return;
    m_nHoveredId = 0xFFFF;
    for (uint32_t i = 0; i < MAX_TEXT_DRAWS; ++i) {
        uint16_t id = static_cast<uint16_t>(i);
        if (!tp->m_bNotEmpty[id] || !tp->m_pObject[id]) continue;
        CTextDraw* t = tp->m_pObject[id];
        TdSetHover(t, 0, 0);
        if (!TdSelectable(t) || !TdHasRect(t)) continue;
        if (PtInRect(TdRect(t), pt)) {
            m_nHoveredId = id;
            TdSetHover(t, 1, m_hoverColor);
        }
    }
}

// 0x10070D20
void CTextDrawSelection::Render() {
    if (!m_bEnabled) return;
    samp::pGame()->Unk_1009FFE0(2, 0);
    samp::pGame()->Unk_100A1680(0);
    ProcessHover();
}

// 0x10070D50: the color arrives as RGBA and is stored as ARGB.
void CTextDrawSelection::Enable(uint32_t c) {
    uint32_t hi = (c & 0xFF0000) | (c >> 16);
    uint32_t lo = (c & 0xFF00) | (c << 16);
    m_bEnabled = 1;
    m_hoverColor = (lo << 8) | (hi >> 8);
    m_nHoveredId = 0xFFFF;
}

// 0x10070D90
void CTextDrawSelection::SendClick() {
    BitStream bs;
    uint32_t v = m_nHoveredId;
    bs.WriteBits(&v, 16, true);
    samp::pNetGame()->m_pRakClient->RPC(&g_rpcClickTextDraw, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
}

// 0x10070E30
void CTextDrawSelection::Disable() {
    m_bEnabled = 0;
    samp::pGame()->Unk_1009FFE0(0, 0);
    if (samp::pInput()->m_bEnabled) {
        samp::pInput()->Close();
        samp::pInput()->Open();
    }
    m_nHoveredId = 0xFFFF;
    SendClick();
    ResetHover();
}

// 0x10070E80
int CTextDrawSelection::OnMouseMessage(uint32_t msg, uint32_t, uint32_t) {
    if (!m_bEnabled || msg != WM_LBUTTONUP) return 0;
    if (m_nHoveredId != 0xFFFF) SendClick();
    return 1;
}

void InjectObjectSelectionHooks() {
    RH_METHOD("CObjectSelection::CObjectSelection",     0x1006D290, &CObjectSelection::Construct);
    RH_METHOD("CObjectSelection::GetObjectUnderCursor", 0x1006D2A0, &CObjectSelection::GetObjectUnderCursor);
    RH_METHOD("CObjectSelection::DrawHovered",          0x1006D2F0, &CObjectSelection::DrawHovered);
    RH_METHOD("CObjectSelection::Enable",               0x1006D410, &CObjectSelection::Enable);
    RH_METHOD("CObjectSelection::Render",               0x1006D490, &CObjectSelection::Render);
    RH_METHOD("CObjectSelection::SendSelection",        0x1006D560, &CObjectSelection::SendSelection);
    RH_METHOD("CObjectSelection::OnMouseMessage",       0x1006D6D0, &CObjectSelection::OnMouseMessage);
    RH_METHOD("CTextDrawSelection::ResetHover",         0x10070BC0, &CTextDrawSelection::ResetHover);
    RH_METHOD("CTextDrawSelection::ProcessHover",       0x10070C20, &CTextDrawSelection::ProcessHover);
    RH_METHOD("CTextDrawSelection::Render",             0x10070D20, &CTextDrawSelection::Render);
    RH_METHOD("CTextDrawSelection::Enable",             0x10070D50, &CTextDrawSelection::Enable);
    RH_METHOD("CTextDrawSelection::SendClick",          0x10070D90, &CTextDrawSelection::SendClick);
    RH_METHOD("CTextDrawSelection::Disable",            0x10070E30, &CTextDrawSelection::Disable);
    RH_METHOD("CTextDrawSelection::OnMouseMessage",     0x10070E80, &CTextDrawSelection::OnMouseMessage);
}
