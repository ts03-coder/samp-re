// CObjectEdit: the object editor (EditObject / EditAttachedObject).
// Three axes (ID3DXLine) with buttons at their ends are drawn over the object, next to buttons for the modes and saving.
// Grabbing an axis button hides the cursor; mouse movement becomes a shift, rotation or scale along the axis, and
// the cursor returns to the center of the window. Changes go to the server in RPC 117 / 116.
#include "CObjectEdit.h"
#include "CChat.h"
#include "CInput.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "../raknet/BitStream.h"
#include "../raknet/RakClient.h"
#include "../game/CGame.h"
#include "../game/GameObjects.h"
#include <cmath>

using raknet::BitStream;

namespace {
int g_rpcEditAttachedObject = 116;   // 0x100E5EA4
int g_rpcEditObject = 117;           // 0x100E5EA0

inline HWND GameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }
inline int (__stdcall* GameShowCursor())(int) { return *reinterpret_cast<int(__stdcall**)(int)>(samp::VA(0x1012E228)); }
inline int GameCursorShown(CGame* g) { return *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(g) + 0x61); }
inline int& GameUnk65(CGame* g)      { return *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(g) + 0x65); }
inline void GameUnk_1009FEC0(CGame* g) { samp::Thiscall<void>(0x1009FEC0, g); }   // [~] switches the control/cursor mode

inline float NormalizeAngle(float a) { return samp::Cdecl<float>(0x100B4050, a); }   // into the range 0..360
inline long CreateLine(void* dev, void** out) { return samp::Stdcall<long>(0x100C6528, dev, out); }   // D3DXCreateLine
inline void* Vec3Project(VECTOR* out, const VECTOR* v, const void* viewport, const void* proj, const void* view, const void* world) {
    return samp::Stdcall<void*>(0x100C6510, out, v, viewport, proj, view, world);   // D3DXVec3Project
}
inline const void* GameProjMatrix() { return reinterpret_cast<const void*>(samp::VA(0x10140B00)); }
inline const void* GameViewMatrix() { return reinterpret_cast<const void*>(samp::VA(0x10140AC0)); }

// ID3DXLine
inline void LineBegin(void* l) { dx::ComCall<long, 0x10>(l); }
inline void LineDraw(void* l, const float* pts, uint32_t n, uint32_t color) { dx::ComCall<long, 0x14>(l, pts, n, color); }
inline void LineSetAntialias(void* l, int v) { dx::ComCall<long, 0x34>(l, v); }
inline void LineEnd(void* l) { dx::ComCall<long, 0x44>(l); }

// Game methods of an object/ped.
inline void ObjectGetRotation3(CObject* o, float* a, float* b, float* c) { samp::Thiscall<void>(0x1009F1E0, o, a, b, c); }
inline void ObjectUnk_1009F070(CObject* o) { samp::Thiscall<void>(0x1009F070, o); }
inline void ObjectMoveTo(CObject* o, float x, float y, float z, float speed, float rx, float ry, float rz) {
    samp::Thiscall<void>(0x100A9340, o, x, y, z, speed, rx, ry, rz);
}
inline void ObjectSetRotation(CObject* o, VECTOR* r) { samp::Thiscall<void>(0x100A7810, o, r); }
inline CEntity* PedGetAttachedObject(CPlayerPed* p, int slot) { return samp::Thiscall<CEntity*>(0x10013330, p, slot); }
inline void PedGetBoneMatrix(CPlayerPed* p, MATRIX4X4* out, int bone) { samp::Thiscall<void>(0x100AE380, p, out, bone); }

CObject* FindObject(uint16_t id) {
    CObjectPool* op = samp::pNetGame()->m_pPools->m_pObject;
    if (id > MAX_OBJECTS - 1 || !op->m_bNotEmpty[id]) return nullptr;
    return op->m_pObject[id];
}
// 0x10072B10: a jmp thunk to DrawGizmo; Render calls this one, not the function itself.
inline int DrawGizmoThunk(CObjectEdit* e, MATRIX4X4* m, float size) { return samp::Thiscall<int>(0x10072B10, e, m, size); }
inline bool OnScreen(float z) { return !(z > 1.0f); }
}

// 0x10071440
AttachedObjectInfo* __fastcall GetAttachedObjectInfo(CPlayerPed* ped, void*, int slot) {
    auto* p = reinterpret_cast<uint8_t*>(ped);
    if (slot < 0 || slot >= 10 || !*reinterpret_cast<int*>(p + 0x4C + slot * 4)) return nullptr;
    return reinterpret_cast<AttachedObjectInfo*>(p + 0x74 + slot * 0x34);
}

// 0x10071470
CObjectEdit* CObjectEdit::Construct(void* device) {
    m_pDevice = device;
    m_nMode = 0;
    m_nHoveredButton = -1;
    m_bEnabled = 0;
    m_bGizmoVisible = 0;
    m_nEditType = 0;
    m_bDragging = 0;
    m_axisReversed[0] = m_axisReversed[1] = m_axisReversed[2] = 0;
    m_bCanScale = 0;
    m_nObjectId = 0xFFFF;
    m_lastSendTick = GetTickCount();
    CreateLine(device, &m_pLine);
    dx::CreateD3DXFont(device, 0x16, 0, 400, 1, 0, 2, 0, 0, 0, "SAMPAUX3", &m_pIconFont);
    dx::CreateD3DXFont(device, 0x1C, 0, 400, 1, 0, 2, 0, 0, 0, "SAMPAUX3", &m_pButtonFont);
    return this;
}

// 0x10071530: world point -> screen; returns the depth (> 1 is behind the camera).
float CObjectEdit::WorldToScreen(VECTOR* world, float* screen) {
    VECTOR v = *world;
    VECTOR out;
    uint32_t viewport[6];
    dx::ComCall<long, 0xC0>(m_pDevice, viewport);   // GetViewport
    float identity[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    Vec3Project(&out, &v, viewport, GameProjMatrix(), GameViewMatrix(), identity);
    screen[0] = out.X;
    screen[1] = out.Y;
    return out.Z;
}

// 0x10071630: debug axes: three segments of ±size along the matrix axes, all in one color.
int CObjectEdit::DrawAxes(MATRIX4X4* m, float size) {
    if (!m_pLine) return 0;
    LineSetAntialias(m_pLine, 1);
    float pts[2][2];
    VECTOR off, p;
    for (int axis = 0; axis < 3; ++axis) {
        off = {0, 0, 0};
        (&off.X)[axis] = size;
        game::orig::ProjectPoint(&p, m, &off);
        if (!OnScreen(WorldToScreen(&p, pts[0]))) return 0;
        (&off.X)[axis] = -size;
        game::orig::ProjectPoint(&p, m, &off);
        if (!OnScreen(WorldToScreen(&p, pts[1]))) return 0;
        LineBegin(m_pLine);
        LineDraw(m_pLine, &pts[0][0], 2, 0xFFCC9999);
        LineEnd(m_pLine);
    }
    return 1;
}

// 0x100718A0
const char* CObjectEdit::GetButtonBackground() { return "C"; }

// 0x100718B0: SAMPAUX3 character for an axis button in the current mode.
const char* CObjectEdit::GetAxisIcon(int axis) {
    static const char* const icons[3][3] = {{"6", "3", "9"}, {"7", "4", "A"}, {"8", "5", "B"}};
    if (axis >= 0 && axis < 3 && m_nMode >= 0 && m_nMode < 3) return icons[axis][m_nMode];
    return "0";
}

// 0x10071950: button rectangle the size of the icon, centered at at.
void CObjectEdit::CenterRect(RECT* out, RECT* at) {
    out->left = at->left - m_nIconWidth / 2;
    out->right = out->left + m_nIconWidth;
    out->top = at->top - m_nIconHeight / 2;
    out->bottom = out->top + m_nIconHeight;
}

// 0x10071990
void CObjectEdit::ClearRect(RECT* r) {
    r->left = 0;
    r->right = 0;
    r->top = 0;
    r->bottom = 0;
}

// 0x100719B0
void CObjectEdit::UpdateHover() {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(GameWindow(), &pt);
    if (!m_bGizmoVisible || !GameCursorShown(samp::pGame())) {
        m_nHoveredButton = -1;
        return;
    }
    static const int ids[7] = {OEB_AXIS_X, OEB_AXIS_Y, OEB_AXIS_Z, OEB_MOVE, OEB_ROTATE, OEB_SCALE, OEB_SAVE};
    for (int i = 0; i < 7; ++i) {
        if (PtInRect(&m_buttons[i], pt)) {
            m_nHoveredButton = ids[i];
            return;
        }
    }
    m_nHoveredButton = -1;
}

// 0x10071B00: scaling only works for attached objects.
void CObjectEdit::SetMode(int mode) {
    if (m_nEditType == 1 && mode == 2) mode = 0;
    m_nMode = mode;
}

// 0x10071B20
void CObjectEdit::MoveAttached(int axis, float delta) {
    CPlayerPed* ped = samp::pGame()->FindPlayerPed();
    AttachedObjectInfo* info = GetAttachedObjectInfo(ped, nullptr, m_nAttachedSlot);
    if (!info || axis < 0 || axis > 2) return;
    float& offset = (&info->m_offset.X)[axis];
    float& rot = (&info->m_rotation.X)[axis];
    float& scale = (&info->m_scale.X)[axis];
    if (m_nMode == 0) {
        offset = static_cast<float>(static_cast<double>(delta) * 0.1f + offset);
    } else if (m_nMode == 1) {
        rot = NormalizeAngle(static_cast<float>(static_cast<double>(delta) * 10.0f + rot));
    } else if (m_nMode == 2) {
        double v = static_cast<double>(delta) * 0.1f + scale;
        scale = static_cast<float>(v);
        if (v < 0.0) scale = 0.0f;
    }
}

// 0x10071CD0
void CObjectEdit::CenterCursor() {
    RECT r;
    GetClientRect(GameWindow(), &r);
    int x = (r.right - r.left) / 2;
    int y = (r.bottom - r.top) / 2;
    m_dragOrigin.x = x;
    m_dragOrigin.y = y;
    SetCursorPos(x, y);
}

// 0x10071D30
void CObjectEdit::EditObject(uint16_t objectId, int playerObject) {
    m_bEnabled = 1;
    m_nEditType = 1;
    SetMode(0);
    m_nObjectId = objectId;
    m_bPlayerObject = playerObject;
    m_bCanScale = 0;
    samp::pGame()->Unk_1009FFE0(0, 1);
    GameUnk65(samp::pGame()) = 0;
    GameUnk_1009FEC0(samp::pGame());
    if (samp::pNetGame()) {
        if (CObject* o = FindObject(objectId)) {
            const float* rot = reinterpret_cast<const float*>(reinterpret_cast<uint8_t*>(o) + 0xAD);   // CObject: rotation
            m_rotation = {rot[0], rot[1], rot[2]};
        }
    }
}

// 0x10071DF0
void CObjectEdit::EditAttachedObject(int slot) {
    m_bEnabled = 1;
    m_nEditType = 2;
    SetMode(0);
    m_nAttachedSlot = slot;
    m_nObjectId = 0xFFFF;
    m_bCanScale = 1;
    samp::pGame()->Unk_1009FFE0(0, 1);
    GameUnk65(samp::pGame()) = 0;
    GameUnk_1009FEC0(samp::pGame());
}

// 0x10071E50: "C" background and the button's character; highlighted when hovered, reddish when pressed or active.
void CObjectEdit::DrawButton(int button, RECT at) {
    uint32_t back = 0x99222222;
    const char* icon;
    uint32_t iconColor;
    int slot;
    switch (button) {
    case OEB_AXIS_X: case OEB_AXIS_Y: case OEB_AXIS_Z:
        if (m_nHoveredButton == button) back = m_bDragging ? 0xFF774444 : 0xFFAAAAAA;
        icon = GetAxisIcon(button);
        iconColor = button == 0 ? 0xFF9999CC : button == 1 ? 0xFFCC9999 : 0xFF99CC99;
        slot = button;
        break;
    case OEB_MOVE: case OEB_ROTATE: case OEB_SCALE:
        if (m_nHoveredButton == button) back = 0xFFAAAAAA;
        if (m_nMode == button - OEB_MOVE) back = 0xFF774444;
        icon = button == OEB_MOVE ? "2" : button == OEB_ROTATE ? "0" : "1";
        iconColor = 0xFF999999;
        slot = button;
        break;
    case OEB_SAVE:
        if (m_nHoveredButton == OEB_SAVE) back = 0xFFAAAAAA;
        icon = "H";
        iconColor = 0xFF999999;
        slot = 6;
        break;
    default:
        return;
    }
    constexpr uint32_t fmt = DT_CENTER | DT_VCENTER | DT_NOCLIP;
    dx::DrawText(m_pButtonFont, nullptr, "C", 1, &at, fmt, back);
    dx::DrawText(m_pIconFont, nullptr, icon, 1, &at, fmt, iconColor);
    CenterRect(&m_buttons[slot], &at);
}

// 0x100721C0: RPC 117 EditObject: playerobject, id, response (0 cancel, 1 save, 2 update), position, rotation.
void CObjectEdit::SendObjectEdit(int response) {
    CObject* o = FindObject(m_nObjectId);
    if (!o) return;
    if (response == 2 && static_cast<int>(GetTickCount() - m_lastSendTick) < 250) return;
    m_lastSendTick = GetTickCount();
    VECTOR rot = m_rotation;
    MATRIX4X4 m;
    o->GetMatrix(&m);
    BitStream bs;
    if (m_bPlayerObject) bs.Write1();
    else bs.Write0();
    uint32_t v = m_nObjectId;
    bs.WriteBits(&v, 16, true);
    v = static_cast<uint32_t>(response);
    bs.WriteBits(&v, 32, true);
    bs.WriteBits(&m.pos.X, 32, true);
    bs.WriteBits(&m.pos.Y, 32, true);
    bs.WriteBits(&m.pos.Z, 32, true);
    bs.WriteBits(&rot.X, 32, true);
    bs.WriteBits(&rot.Y, 32, true);
    bs.WriteBits(&rot.Z, 32, true);
    samp::pNetGame()->m_pRakClient->RPC(&g_rpcEditObject, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
}

// 0x100723D0: RPC 116 EditAttachedObject: response, slot, object description (0x34 bytes).
void CObjectEdit::SendAttachedEdit(int response) {
    BitStream bs;
    AttachedObjectInfo* info = GetAttachedObjectInfo(samp::pGame()->FindPlayerPed(), nullptr, m_nAttachedSlot);
    uint32_t v = static_cast<uint32_t>(response);
    bs.WriteBits(&v, 32, true);
    v = static_cast<uint32_t>(m_nAttachedSlot);
    bs.WriteBits(&v, 32, true);
    bs.Write(reinterpret_cast<const char*>(info), 0x34);
    samp::pNetGame()->m_pRakClient->RPC(&g_rpcEditAttachedObject, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
}

// 0x100724D0
void CObjectEdit::Stop(int save) {
    int response = save ? 1 : 0;
    m_bEnabled = 0;
    samp::pGame()->Unk_1009FFE0(0, 1);
    if (samp::pInput()->m_bEnabled) {
        samp::pInput()->Close();
        samp::pInput()->Open();
    }
    if (m_nEditType == 2) SendAttachedEdit(response);
    if (m_nEditType == 1) SendObjectEdit(response);
}

// 0x10072540: X/Y/Z axes (±size) with buttons at the positive ends; the save and mode buttons are at the negative
// end of Z. Remembers which way each axis points on the screen.
int CObjectEdit::DrawGizmo(MATRIX4X4* m, float size) {
    if (!m_pLine) return 0;
    RECT r{};   // uninitialized in the original if there is no font
    if (m_pButtonFont) dx::DrawText(m_pButtonFont, nullptr, GetButtonBackground(), -1, &r, 0x505, 0xFF000000);
    m_nIconWidth = r.right - r.left;
    m_nIconHeight = r.bottom - r.top;
    LineSetAntialias(m_pLine, 1);

    static const uint32_t colors[3] = {0xFF9999CC, 0xFFCC9999, 0xFF99CC99};
    float pts[2][2];
    VECTOR off, p;
    for (int axis = 0; axis < 3; ++axis) {
        off = {0, 0, 0};
        (&off.X)[axis] = size;
        game::orig::ProjectPoint(&p, m, &off);
        if (!OnScreen(WorldToScreen(&p, pts[0]))) return 0;
        (&off.X)[axis] = -size;
        game::orig::ProjectPoint(&p, m, &off);
        if (!OnScreen(WorldToScreen(&p, pts[1]))) return 0;
        LineBegin(m_pLine);
        LineDraw(m_pLine, &pts[0][0], 2, colors[axis]);
        LineEnd(m_pLine);
        if (!m_bDragging) {
            double dx = std::fabs(static_cast<double>(pts[0][0]) - pts[1][0]);
            double dy = std::fabs(static_cast<double>(pts[0][1]) - pts[1][1]);
            if (dy < dx) {
                m_axisReversed[axis] = pts[0][0] < pts[1][0];
                m_axisVertical[axis] = 0;
            } else {
                m_axisReversed[axis] = pts[0][1] < pts[1][1];
                m_axisVertical[axis] = 1;
            }
        }
        int x = static_cast<int>(pts[0][0]);
        int y = static_cast<int>(pts[0][1]);
        DrawButton(axis, RECT{x, y, x + 1, y + 1});
    }
    // pts[1] is the negative end of the Z axis
    int left = static_cast<int>(pts[1][0]);
    int top = static_cast<int>(pts[1][1]);
    int right = left + 1;
    int bottom = top + 1;
    DrawButton(OEB_SAVE, RECT{left, top, right, bottom});
    if (m_bCanScale) {
        left += -2 - m_nIconWidth;
        right += -2 - m_nIconWidth;
        DrawButton(OEB_SCALE, RECT{left, top, right, bottom});
    } else {
        ClearRect(&m_buttons[OEB_SCALE]);
    }
    left += -2 - m_nIconWidth;
    right += -2 - m_nIconWidth;
    DrawButton(OEB_ROTATE, RECT{left, top, right, bottom});
    left += -2 - m_nIconWidth;
    right += -2 - m_nIconWidth;
    DrawButton(OEB_MOVE, RECT{left, top, right, bottom});
    return 1;
}

// 0x10072B20: moves along the local axis (MoveTo at speed 1) or rotates, then sends the RPC update.
void CObjectEdit::MoveObject(int axis, float delta) {
    VECTOR offset{0, 0, 0};
    float unused[3] = {0, 0, 0};
    CObject* o = FindObject(m_nObjectId);
    if (!o) return;
    ObjectGetRotation3(o, &unused[2], &unused[1], &unused[0]);
    ObjectUnk_1009F070(o);
    MATRIX4X4 m = m_matrix;
    VECTOR pos = m.pos;
    if (axis >= 0 && axis <= 2) {
        if (m_nMode == 0) {
            (&offset.X)[axis] = delta;
            game::orig::ProjectPoint(&pos, &m, &offset);
            m.pos = pos;
            ObjectMoveTo(o, pos.X, pos.Y, pos.Z, 1.0f, -1000.0f, -1000.0f, -1000.0f);
        } else if (m_nMode == 1) {
            float& r = (&m_rotation.X)[axis];
            r = NormalizeAngle(static_cast<float>(static_cast<double>(delta) * 10.0f + r));
            ObjectSetRotation(o, &m_rotation);
        }
    }
    SendObjectEdit(2);
    m_matrix = m;
}

// 0x10072D70
void CObjectEdit::Move(int axis, float delta) {
    if (m_nEditType == 1) MoveObject(axis, delta);
    else if (m_nEditType == 2) MoveAttached(axis, delta);
}

// 0x10072D90: how far the cursor moved from its return point along the axis as seen on the screen.
void CObjectEdit::ProcessDrag() {
    POINT pt;
    GetCursorPos(&pt);
    int axis = m_nHoveredButton;
    bool reversed = false;
    int vertical = 0;
    if (axis >= 0 && axis <= 2) {
        reversed = m_axisReversed[axis] != 0;
        vertical = m_axisVertical[axis];
    }
    bool useY = m_nMode == 1 ? !vertical : vertical != 0;   // rotation goes across the axis
    int delta;
    if (useY) delta = reversed ? m_dragOrigin.y - pt.y : pt.y - m_dragOrigin.y;
    else delta = reversed ? m_dragOrigin.x - pt.x : pt.x - m_dragOrigin.x;
    if (delta) {
        Move(axis, static_cast<float>(delta * static_cast<double>(0.01f)));
        CenterCursor();
    }
}

// 0x10072E60: mouse messages from WndProc; 1 means handled.
int CObjectEdit::OnMouseMessage(uint32_t msg, uint32_t, uint32_t) {
    if (!m_bEnabled) return 0;
    if (msg == WM_LBUTTONDOWN) {
        if (m_bDragging) return 0;
        int b = m_nHoveredButton;
        if (b == -1 || (b != 0 && b != 1 && b != 2)) return 0;
        m_bDragging = 1;
        GetCursorPos(&m_dragOrigin);
        GetCursorPos(&m_savedCursor);
        ScreenToClient(GameWindow(), &m_savedCursor);
        SetCapture(GameWindow());
        GameShowCursor()(0);
        ClipCursor(nullptr);
        CObjectPool* op = samp::pNetGame()->m_pPools->m_pObject;
        if (CObject* o = op->GetAt(m_nObjectId)) o->GetMatrix(&m_matrix);
        return 1;
    }
    if (msg == WM_LBUTTONUP) {
        if (m_bDragging) {
            m_bDragging = 0;
            ReleaseCapture();
            GameShowCursor()(1);
            POINT pt;
            if (m_nHoveredButton >= 0 && m_nHoveredButton <= 2)
                pt = {m_buttons[m_nHoveredButton].left, m_buttons[m_nHoveredButton].top};
            else
                pt = m_savedCursor;
            ClientToScreen(GameWindow(), &pt);
            SetCursorPos(pt.x, pt.y);
            UpdateHover();
            return 1;
        }
        switch (m_nHoveredButton) {
        case OEB_MOVE:   SetMode(0); return 1;
        case OEB_ROTATE: SetMode(1); return 1;
        case OEB_SCALE:  SetMode(2); return 1;
        case OEB_SAVE:   Stop(1); return 1;
        default: return 0;
        }
    }
    if (msg == WM_MOUSEMOVE && m_bDragging) {
        ProcessDrag();
        return 1;
    }
    return 0;
}

// 0x10073090: cursor (hidden while Space is held), gizmo over the object, hovering.
void CObjectEdit::Render() {
    m_bGizmoVisible = 0;
    if (!m_bEnabled) return;
    uint16_t lr, ud;
    uint16_t keys = samp::pGame()->FindPlayerPed()->GetKeys(&lr, &ud);
    void* dev = samp::Var<void*>(samp::addr::pD3DDevice);
    if (m_bDragging) {
        dx::ComCall<int, 0x30>(dev, 0);   // IDirect3DDevice9::ShowCursor
    } else if (keys & 8) {
        samp::pGame()->Unk_1009FFE0(0, 1);
    } else {
        dx::ComCall<int, 0x30>(dev, 1);
        samp::pGame()->Unk_1009FFE0(3, 1);
    }
    if (!samp::pNetGame()) return;
    MATRIX4X4 m;
    if (m_nEditType == 1) {
        if (CObject* o = FindObject(m_nObjectId)) {
            o->GetMatrix(&m);
            if (DrawGizmoThunk(this, &m, static_cast<float>(o->GetDistanceFromLocalPlayerPed() * 0.125f))) m_bGizmoVisible = 1;
        }
    } else if (m_nEditType == 2) {
        CEntity* e = PedGetAttachedObject(samp::pGame()->FindPlayerPed(), m_nAttachedSlot);
        AttachedObjectInfo* info = GetAttachedObjectInfo(samp::pGame()->FindPlayerPed(), nullptr, m_nAttachedSlot);
        if (e) {
            e->GetMatrix(&m);
            float dist = static_cast<float>(e->GetDistanceFromLocalPlayerPed());
            if (m_nMode == 0) {
                // movement uses the axes of the bone the object is attached to
                MATRIX4X4 bone;
                PedGetBoneMatrix(samp::pGame()->FindPlayerPed(), &bone, info->m_nBone);
                m.right = bone.right;
                m.up = bone.up;
                m.at = bone.at;
            }
            if (DrawGizmoThunk(this, &m, static_cast<float>(static_cast<double>(dist) * 0.125f))) m_bGizmoVisible = 1;
        }
    }
    if (!m_bDragging) UpdateHover();
}

void InjectObjectEditHooks() {
    RH_FN("CPlayerPed::GetAttachedObjectInfo", 0x10071440, &GetAttachedObjectInfo);
    RH_METHOD("CObjectEdit::CObjectEdit",        0x10071470, &CObjectEdit::Construct);
    RH_METHOD("CObjectEdit::WorldToScreen",      0x10071530, &CObjectEdit::WorldToScreen);
    RH_METHOD("CObjectEdit::DrawAxes",           0x10071630, &CObjectEdit::DrawAxes);
    RH_METHOD("CObjectEdit::GetButtonBackground",0x100718A0, &CObjectEdit::GetButtonBackground);
    RH_METHOD("CObjectEdit::GetAxisIcon",        0x100718B0, &CObjectEdit::GetAxisIcon);
    RH_METHOD("CObjectEdit::CenterRect",         0x10071950, &CObjectEdit::CenterRect);
    RH_METHOD("CObjectEdit::ClearRect",          0x10071990, &CObjectEdit::ClearRect);
    RH_METHOD("CObjectEdit::UpdateHover",        0x100719B0, &CObjectEdit::UpdateHover);
    RH_METHOD("CObjectEdit::SetMode",            0x10071B00, &CObjectEdit::SetMode);
    RH_METHOD("CObjectEdit::MoveAttached",       0x10071B20, &CObjectEdit::MoveAttached);
    RH_METHOD("CObjectEdit::CenterCursor",       0x10071CD0, &CObjectEdit::CenterCursor);
    RH_METHOD("CObjectEdit::EditObject",         0x10071D30, &CObjectEdit::EditObject);
    RH_METHOD("CObjectEdit::EditAttachedObject", 0x10071DF0, &CObjectEdit::EditAttachedObject);
    RH_METHOD("CObjectEdit::DrawButton",         0x10071E50, &CObjectEdit::DrawButton);
    RH_METHOD("CObjectEdit::SendObjectEdit",     0x100721C0, &CObjectEdit::SendObjectEdit);
    RH_METHOD("CObjectEdit::SendAttachedEdit",   0x100723D0, &CObjectEdit::SendAttachedEdit);
    RH_METHOD("CObjectEdit::Stop",               0x100724D0, &CObjectEdit::Stop);
    RH_METHOD("CObjectEdit::DrawGizmo",          0x10072540, &CObjectEdit::DrawGizmo);
    RH_METHOD("CObjectEdit::MoveObject",         0x10072B20, &CObjectEdit::MoveObject);
    RH_METHOD("CObjectEdit::Move",               0x10072D70, &CObjectEdit::Move);
    RH_METHOD("CObjectEdit::ProcessDrag",        0x10072D90, &CObjectEdit::ProcessDrag);
    RH_METHOD("CObjectEdit::OnMouseMessage",     0x10072E60, &CObjectEdit::OnMouseMessage);
    RH_METHOD("CObjectEdit::Render",             0x10073090, &CObjectEdit::Render);
}
