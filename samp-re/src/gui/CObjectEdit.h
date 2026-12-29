#pragma once
#include "../core/Base.h"
#include "../game/GameTypes.h"

class CPlayerPed;

// CObjectEdit: the EditObject / EditAttachedObject editor: axis gizmo over the object, buttons for the modes
// (move / rotate / scale) and saving, dragging with the mouse, RPC 117 (EditObject) and 116 (EditAttachedObject).
// Singleton samp::pObjEditA (0x1026E8A8), ctor 0x10071470, size 0x117.
enum eObjectEditButton : int { OEB_AXIS_X = 0, OEB_AXIS_Y, OEB_AXIS_Z, OEB_MOVE, OEB_ROTATE, OEB_SCALE, OEB_SAVE = 10 };

#pragma pack(push, 1)
class CObjectEdit {
public:
    int        m_nIconWidth;        // +0x000 [v] size of "C" in the large font
    int        m_nIconHeight;       // +0x004 [v]
    RECT       m_buttons[7];        // +0x008 [v] X/Y/Z axes, modes, save
    int        m_nEditType;         // +0x078 [v] 1 is an object, 2 an attached object
    int        m_nMode;             // +0x07C [v] 0 move, 1 rotate, 2 scale
    int        m_bEnabled;          // +0x080 [v]
    int        m_bGizmoVisible;     // +0x084 [v] the gizmo was drawn this frame
    uint16_t   m_nObjectId;         // +0x088 [v]
    int        m_nAttachedSlot;     // +0x08A [v]
    int        m_bPlayerObject;     // +0x08E [v]
    VECTOR     m_rotation;          // +0x092 [v]
    uint32_t   m_lastSendTick;      // +0x09E [v] GetTickCount
    uint8_t    m_bCanScale;         // +0x0A2 [v] only for attached objects
    uint8_t    m_bDragging;         // +0x0A3 [v]
    uint8_t    m_axisReversed[3];   // +0x0A4 [v] the axis goes left/up on the screen
    POINT      m_dragOrigin;        // +0x0A7 [v] point the cursor returns to
    POINT      m_savedCursor;       // +0x0AF [v] client coordinates before the grab
    int        m_axisVertical[3];   // +0x0B7 [v]
    MATRIX4X4  m_matrix;            // +0x0C3 [v] the object's matrix at the moment of the grab
    void*      m_pDevice;           // +0x103 [v]
    void*      m_pLine;             // +0x107 [v] ID3DXLine
    void*      m_pIconFont;         // +0x10B [v] SAMPAUX3 22
    void*      m_pButtonFont;       // +0x10F [v] SAMPAUX3 28
    int        m_nHoveredButton;    // +0x113 [v] eObjectEditButton or -1

    CObjectEdit* Construct(void* device) { return samp::Thiscall<CObjectEdit*>(0x10071470, this, device); }
    float  WorldToScreen(VECTOR* world, float* screen);           // 0x10071530 returns z
    int DrawAxes(MATRIX4X4* m, float size) { return samp::Thiscall<int>(0x10071630, this, m, size); }
    const char* GetButtonBackground();                            // 0x100718A0 "C"
    const char* GetAxisIcon(int axis);                            // 0x100718B0
    void   CenterRect(RECT* out, RECT* at);                       // 0x10071950
    void   ClearRect(RECT* r);                                    // 0x10071990
    void   UpdateHover();                                         // 0x100719B0
    void   SetMode(int mode);                                     // 0x10071B00
    void   MoveAttached(int axis, float delta);                   // 0x10071B20
    void   CenterCursor();                                        // 0x10071CD0
    void EditObject(uint16_t objectId, int playerObject) { samp::Thiscall<void>(0x10071D30, this, objectId, playerObject); }
    void EditAttachedObject(int slot) { samp::Thiscall<void>(0x10071DF0, this, slot); }
    void   DrawButton(int button, RECT at);                       // 0x10071E50
    void   SendObjectEdit(int response);                          // 0x100721C0 RPC 117
    void   SendAttachedEdit(int response);                        // 0x100723D0 RPC 116
    void Stop(int save) { samp::Thiscall<void>(0x100724D0, this, save); }
    int DrawGizmo(MATRIX4X4* m, float size) { return samp::Thiscall<int>(0x10072B10, this, m, size); }
    void   MoveObject(int axis, float delta);                     // 0x10072B20
    void   Move(int axis, float delta);                           // 0x10072D70
    void   ProcessDrag();                                         // 0x10072D90
    int    OnMouseMessage(uint32_t msg, uint32_t wParam, uint32_t lParam); // 0x10072E60
    void Render() { samp::Thiscall<void>(0x10073090, this); }

    // Implementations of the methods above that are called through their original addresses.
    CObjectEdit* ConstructImpl(void* device);
    int DrawGizmoImpl(MATRIX4X4* m, float size);
    int DrawAxesImpl(MATRIX4X4* m, float size);
    void EditObjectImpl(uint16_t objectId, int playerObject);
    void EditAttachedObjectImpl(int slot);
    void StopImpl(int save);
    void RenderImpl();
};
#pragma pack(pop)
VALIDATE_OFFSET(CObjectEdit, m_nEditType, 0x78);
VALIDATE_OFFSET(CObjectEdit, m_rotation, 0x92);
VALIDATE_OFFSET(CObjectEdit, m_dragOrigin, 0xA7);
VALIDATE_OFFSET(CObjectEdit, m_matrix, 0xC3);
VALIDATE_OFFSET(CObjectEdit, m_nHoveredButton, 0x113);
VALIDATE_SIZE(CObjectEdit, 0x117);

// 0x10071440: CPlayerPed: description of the object attached in a slot (or nullptr).
AttachedObjectInfo* __fastcall GetAttachedObjectInfo(CPlayerPed* ped, void*, int slot);
