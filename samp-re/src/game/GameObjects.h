// Wrappers around samp.dll's game objects owned by the pools:
// actors, objects, menus, textdraws, 3D text labels.
// Constructors run on memory from samp::crt::New, same as in the original.
#pragma once
#include "../core/Base.h"
#include "CGame.h"

// Actor (samp's CActorPed, 0x56 bytes). Deleted through vtable slot 0 (scalar deleting dtor).
#pragma pack(push, 1)
class CActorPed : public CEntity {
public:
    CPedGta* m_pPed;                          // +0x48 [v]
    PAD(_pad4C, 0x9);
    uint8_t  m_bInvulnerable;                 // +0x55

    static constexpr size_t kSize = 0x56;
    // 0x1009BBA0 — ctor(model, x, y, z, angle)
    static CActorPed* Construct(void* mem, int model, float x, float y, float z, float angle) {
        return samp::Thiscall<CActorPed*>(0x1009BBA0, mem, model, x, y, z, angle);
    }
    // game/CActorPed.cpp. vtable 0x100EC298.
    CActorPed* ConstructImpl(int model, float x, float y, float z, float angle); // 0x1009BBA0
    void  DestroyPed();               // 0x1009BCF0
    void  ApplyAnimation(const char* name, const char* lib, float delta, int loop, int lockX, int lockY, int freeze, int time); // 0x1009BD50
    void  ClearAnimations();          // 0x1009BE40
    void  SetFacingAngle(float deg);  // 0x1009BE60
    float GetHealth();                // 0x1009BEA0
    void  SetHealth(float h);         // 0x1009BEC0
    float GetArmour();                // 0x1009BF00
    void  SetArmour(float a);         // 0x1009BF20
    uint32_t GetPedFlags();           // 0x1009BF40 +0x46C
    void  SetPedFlags(uint32_t f);    // 0x1009BF50
    int   IsDead();                   // 0x1009BF70
    uint8_t GetState();               // 0x1009BFA0 +0x530
    void  SetState(uint8_t s);        // 0x1009BFB0
    int   IsInVehicle();              // 0x1009BFD0
    void  SetInvulnerable(uint8_t v); // 0x1009BFF0
    void  Destruct();                 // 0x1009C040
    CActorPed* ScalarDelete(uint8_t flags); // 0x1009C090
};
VALIDATE_SIZE(CActorPed, CActorPed::kSize);

// Text on an object's material (SetObjectMaterialText).
struct ObjectMaterialText {
    uint8_t  index;                           // +0x00
    uint8_t  size;                            // +0x01 OBJECT_MATERIAL_SIZE_*
    char     font[65];                        // +0x02
    uint8_t  fontSize;                        // +0x43
    uint8_t  bold;                            // +0x44
    uint32_t fontColor;                       // +0x45
    uint32_t backColor;                       // +0x49
    uint8_t  align;                           // +0x4D
    PAD(_pad4E, 0x89);
};
VALIDATE_SIZE(ObjectMaterialText, 0xD7);

// Object (samp's CObject). Created by CGame::NewObject, deleted through vtable slot 0.
class CObject : public CEntity {
public:
    uint8_t            m_bCreated;            // +0x48
    uint8_t            m_bVisible;            // +0x49 [~] within the draw distance, drawn separately
    int                m_nFramesOutOfRange;   // +0x4A
    int                m_nModel;              // +0x4E
    uint8_t            m_bModelHasDrawDistance;  // +0x52
    uint8_t            m_byteUnk53;           // +0x53
    float              m_fDrawDistance;       // +0x54
    float              m_fRadius;             // +0x58
    VECTOR             m_center;              // +0x5C
    float              m_fDistanceToPlayer;   // +0x68
    uint8_t            m_bTransparent;        // +0x6C [~] has to be sorted by distance
    PAD(_pad6D, 0x40);
    VECTOR             m_rotation;            // +0xAD degrees
    uint8_t            m_byteUnkB9;           // +0xB9
    int                m_nUnkBA;              // +0xBA
    uint16_t           m_attachedVehicle;     // +0xBE 0xFFFF = none
    uint16_t           m_attachedObject;      // +0xC0 0xFFFF = none
    VECTOR             m_attachOffset;        // +0xC2
    VECTOR             m_attachRotation;      // +0xCE
    uint8_t            m_bSyncRotation;       // +0xDA
    MATRIX4X4          m_targetMatrix;        // +0xDB position = where the object moves to
    MATRIX4X4          m_attachMatrix;        // +0x11B
    float              m_fMoveDistance;       // +0x15B
    uint32_t           m_dwMoveStart;         // +0x15F
    uint32_t           m_dwMoveTime;          // +0x163
    QUATERNION         m_targetQuat;          // +0x167
    QUATERNION         m_currentQuat;         // +0x177
    QUATERNION         m_startQuat;           // +0x187
    VECTOR             m_targetAngles;        // +0x197
    VECTOR             m_anglesLeft;          // +0x1A3
    uint8_t            m_byteMoving;          // +0x1AF bit 0
    float              m_fMoveSpeed;          // +0x1B0
    uint8_t            m_byteUnk1B4;          // +0x1B4
    uint8_t            m_bRotating;           // +0x1B5
    uint8_t            m_byteUnk1B6;          // +0x1B6
    PAD(_pad1B7, 0xC);
    int                m_nUnk1C3;             // +0x1C3
    int                m_bOriginalMaterialsSaved;  // +0x1C7
    int                m_bTexturesReplaced;   // +0x1CB
    int                m_bColorsReplaced;     // +0x1CF
    RwObject*          m_pMaterialsOwner;     // +0x1D3 the RW object the original materials were saved from
    RwTexture*         m_pOriginalTexture[16];  // +0x1D7
    RwTexture*         m_pTexture[16];        // +0x217
    uint32_t           m_color[16];           // +0x257
    uint32_t           m_originalColor[16];   // +0x297
    uint32_t           m_originalGeometryFlags;  // +0x2D7
    int                m_nMaterialType[16];   // +0x2DB 1 = texture, 2 = text
    int                m_bTextReady[16];      // +0x31B
    ObjectMaterialText m_materialText[16];    // +0x35B
    char*              m_szText[16];          // +0x10CB
    void*              m_pD3DTexture[16];     // +0x110B
    void*              m_pTextTexture[16];    // +0x114B IDirect3DTexture9*
    int                m_bHasMaterials;       // +0x118B
    int                m_bRenderedOnce;       // +0x118F
    uint8_t            m_byteUnk1193;         // +0x1193
    uint8_t            m_byteUnk1194;         // +0x1194
    int                m_nUnk1195;            // +0x1195
    uint8_t            m_bTimed;              // +0x1199 visible only from hour m_byteHourFrom to m_byteHourTo
    uint8_t            m_byteHourFrom;        // +0x119A
    uint8_t            m_byteHourTo;          // +0x119B

    // game/CObjectProcess.cpp
    void   Destruct();                                          // 0x100A8BA0
    CObject* ScalarDelete(uint8_t flags);                       // 0x100A9870 vtable[0]
    bool   GetMaterialSize(int size, int* w, int* h);           // 0x100A83F0 codes 10..140 -> 32..512 px
    void   UpdateStreaming();                                   // 0x100A8CD0 loading/unloading by distance
    void   Process(float dt);                                   // 0x100A8DC0 movement, attachment
    void   MoveTo(float x, float y, float z, float speed, float rx, float ry, float rz);   // 0x100A9340
    void   PreRender();                                         // 0x100A95A0
    void   PostRender();                                        // 0x100A95E0
    void   Unk_100A9650();                                      // 0x100A9650 textures with material text
    void   Render();                                            // 0x100A9700

    // game/CObject.cpp (size 0x119C, vtable 0x100ECD1C)
    CObject* Construct(int model, float x, float y, float z, VECTOR rot, float drawDist, uint8_t a, uint8_t from, uint8_t to); // 0x100A8880
    void   AddToWorldV();                                       // 0x100A7520 vtable[1]
    int    Unk_100A7540();                                      // 0x100A7540 the object exists in GTA
    void   RemoveFromWorldV();                                  // 0x100A7570 vtable[2]
    void   Unk_100A7590();                                      // 0x100A7590 turn together with the object it is attached to
    bool   IsInTimeWindow();                                    // 0x100A76C0
    double GetDistanceToTarget(MATRIX4X4* m);                   // 0x100A7730
    float  AngleDifference(float a, float b);                   // 0x100A7770
    void   StopMoving();                                        // 0x100A77A0
    void   SetRotation(VECTOR* rot);                            // 0x100A7810 opcode 0x0453
    void   SetAttachedVehicle(uint16_t id, VECTOR* offset, VECTOR* rot);              // 0x100A7880
    void   SetAttachedObject(uint16_t id, VECTOR* offset, VECTOR* rot, uint8_t sync); // 0x100A7910
    void   AttachToVehicle(CEntity* vehicle);                   // 0x100A79B0 opcode 0x0681
    void   AttachToObject(CEntity* object);                     // 0x100A7A30 opcode 0x069A
    void   Unk_100A7AB0(void* a, VECTOR* pos, VECTOR* rotDeg);  // 0x100A7AB0 (unused)
    void   SetRotationMatrix(float rx, float ry, float rz);     // 0x100A7B30 degrees
    int    Unk_100A7C30();                                      // 0x100A7C30 the object isn't moving/is attached
    void   SetMaterial(int model, int index, const char* txd, const char* texture, uint32_t color); // 0x100A7CA0
    void   SetMaterialText(int index, const char* text, uint8_t size, const char* font, uint8_t fontSize,
                           uint8_t bold, uint32_t fontColor, uint32_t backColor, uint8_t align);   // 0x100A7E20
    void   ProcessMaterials();                                  // 0x100A8370
    void   Unk_100A8640();                                      // 0x100A8640 free the text textures
    void   Unk_100A8690();                                      // 0x100A8690 (unused)
    void   DeleteRwObject();                                    // 0x100A86D0
    void   Unk_100A8710();                                      // 0x100A8710
    void   UpdateBoundCenter();                                 // 0x100A8740
    void   Unk_100A87B0();                                      // 0x100A87B0
    void   Unk_100A87F0();                                      // 0x100A87F0
    bool   Unk_100A8840();                                      // 0x100A8840 (unused)
};
VALIDATE_SIZE(CObject, 0x119C);
VALIDATE_OFFSET(CObject, m_pMaterialsOwner, 0x1D3);
VALIDATE_OFFSET(CObject, m_bHasMaterials, 0x118B);

// Menu (samp's CMenu, 0x3B8 bytes, trivial dtor).
class CMenu {
public:
    PAD(_pad0, 0x1);
    char     m_szTitle[32];                   // +0x01
    char     m_szItem[12][2][32];             // +0x21 row, column
    char     m_szColumnHeader[2][32];         // +0x321
    float    m_fX;                            // +0x361
    float    m_fY;                            // +0x365
    float    m_fColumnWidth1;          // +0x369
    float    m_fColumnWidth2;          // +0x36D
    uint8_t  m_byteColumns;                   // +0x371
    int      m_bInteraction;                  // +0x372 the whole menu
    int      m_bRowInteraction[12];           // +0x376
    PAD(_pad3A6, 0xE);
    int      m_nGtaMenu;                      // +0x3B4 script handle

    static constexpr size_t kSize = 0x3B8;
    // 0x100A6CE0 — ctor(title, x, y, columns, col1Width, col2Width, interaction)
    static CMenu* Construct(void* mem, char* title, float x, float y, uint32_t columns, float w1, float w2, void* interaction) {
        return samp::Thiscall<CMenu*>(0x100A6CE0, mem, title, x, y, columns, w1, w2, interaction);
    }
    // game/FontMenuPad.cpp
    CMenu* ConstructImpl(const char* title, float x, float y, uint32_t columns, float w1, float w2, const void* interaction); // 0x100A6CE0
    void  SetItem(uint8_t column, uint8_t row, const char* text);   // 0x100A6D80
    void  SetColumnHeader(uint8_t column, const char* text);        // 0x100A6DB0
    void  Hide();                     // 0x100A6DE0 opcode 0x08DA
    const char* GetItemKey(uint8_t row, uint8_t column);            // 0x100A6E50 GXT key SAMPnnn or DUMMY
    uint8_t GetSelectedRow();         // 0x100A6E80 0xFF means none
    void  Show();                     // 0x100A6EB0
    char* GetTitleImpl();                                   // 0x100A6E20 (game/FontMenuPad.cpp)
    char* GetColumnTitleImpl(uint8_t column);               // 0x100A6E30
    char* GetItemImpl(uint8_t column, uint8_t row);         // 0x100A6E00
    char* GetTitle()                  { return samp::Thiscall<char*>(0x100A6E20, this); }
    char* GetColumnTitle(int column)  { return samp::Thiscall<char*>(0x100A6E30, this, column); }
    char* GetItem(int column, uint8_t row) { return samp::Thiscall<char*>(0x100A6E00, this, column, row); }
};
VALIDATE_SIZE(CMenu, CMenu::kSize);

// Textdraw parameters from the server.
struct TEXTDRAW_TRANSMIT {
    uint8_t  flags;                           // +0x00 1 box, 2 left, 4 right, 8 center, 0x10 proportional
    float    letterWidth;                     // +0x01
    float    letterHeight;                    // +0x05
    uint32_t letterColor;                     // +0x09
    float    lineWidth;                       // +0x0D
    float    lineHeight;                      // +0x11
    uint32_t boxColor;                        // +0x15
    uint8_t  shadow;                          // +0x19
    uint8_t  outline;                         // +0x1A
    uint32_t backgroundColor;                 // +0x1B
    uint8_t  font;                            // +0x1F
    uint8_t  selectable;                      // +0x20
    float    x;                               // +0x21
    float    y;                               // +0x25
    int16_t  previewModel;                    // +0x29
    VECTOR   previewRotation;                 // +0x2B
    float    previewZoom;                     // +0x37
    int16_t  previewColor1;                   // +0x3B
    int16_t  previewColor2;                   // +0x3D
};
VALIDATE_SIZE(TEXTDRAW_TRANSMIT, 0x3F);

// Textdraw (samp's CTextDraw, 0x9D6 bytes).
class CTextDraw {
public:
    char     m_szText[801];                   // +0x00
    char     m_szPrintBuffer[1602];           // +0x321 a copy for CFont
    float    m_fLetterWidth;                  // +0x963
    float    m_fLetterHeight;                 // +0x967
    uint32_t m_letterColor;                   // +0x96B
    uint8_t  m_byteUnk96F;                    // +0x96F
    uint8_t  m_bCenter;                       // +0x970
    uint8_t  m_bBox;                          // +0x971
    float    m_fLineWidth;                    // +0x972
    float    m_fLineHeight;                   // +0x976
    uint32_t m_boxColor;                      // +0x97A
    uint8_t  m_bProportional;                 // +0x97E
    uint32_t m_backgroundColor;               // +0x97F
    uint8_t  m_byteShadow;                    // +0x983
    uint8_t  m_byteOutline;                   // +0x984
    uint8_t  m_bLeft;                         // +0x985
    uint8_t  m_bRight;                        // +0x986
    int      m_nFont;                         // +0x987 4 = sprite, 5 = model preview
    float    m_fX;                            // +0x98B
    float    m_fY;                            // +0x98F
    PAD(_pad993, 0x8);
    int      m_nUnk99B;                       // +0x99B
    int      m_nUnk99F;                       // +0x99F
    int      m_nTextureSlot;                  // +0x9A3 -1 = none
    uint8_t  m_bSelectable;                   // +0x9A7
    int16_t  m_previewModel;                  // +0x9A8
    VECTOR   m_previewRotation;               // +0x9AA
    float    m_fPreviewZoom;                  // +0x9B6
    int16_t  m_previewColor1;                 // +0x9BA
    int16_t  m_previewColor2;                 // +0x9BC
    PAD(_pad9BE, 0x1);
    uint8_t  m_bRectValid;                    // +0x9BF the rectangle below is filled in
    uint8_t  m_bHasKeyCodes;                  // +0x9C0 ~k~ in the text
    int      m_nLeft;                         // +0x9C1 on the screen
    int      m_nTop;                          // +0x9C5
    int      m_nRight;                        // +0x9C9
    int      m_nBottom;                       // +0x9CD
    uint8_t  m_bHovered;                      // +0x9D1
    uint32_t m_hoverColor;                    // +0x9D2

    static constexpr size_t kSize = 0x9D6;
    // 0x100B2E50 — ctor(transmit, text)
    static CTextDraw* Construct(void* mem, void* transmit, char* text) {
        return samp::Thiscall<CTextDraw*>(0x100B2E50, mem, transmit, text);
    }
    // game/CTextDraw.cpp
    CTextDraw* ConstructImpl(TEXTDRAW_TRANSMIT* transmit, const char* text);   // 0x100B2E50
    void Destruct();                  // 0x100B26C0
    void LoadSprite();                // 0x100B2440 "lib:tex" texture (font 4)
    void SetText(const char* s);      // 0x100B26D0
    void DrawSpriteBox();             // 0x100B2800
    void RenderText();                // 0x100B2910 (DrawText is a windows.h macro)
    void Draw();                      // 0x100B2BF0
    void CreatePreview();             // 0x100B2C10 model preview (font 5)
    void DestroyPreview();            // 0x100B2E20
    void Unk_100B2C10() { CreatePreview(); }
    void Unk_100B2E20() { DestroyPreview(); }
};
#pragma pack(pop)
VALIDATE_SIZE(CTextDraw, CTextDraw::kSize);
namespace game::orig {
inline void InitTextDrawFonts() { samp::Cdecl<void>(0x100B2260); }   // [~] called from the pool's ctor
}

// Draws 3D text labels (singleton 0x1026E8A4).
class CLabelRenderer {
public:
    void* m_pDevice;   // +0x0 IDirect3DDevice9
    void* m_pSprite;   // +0x4 ID3DXSprite

    // gui/Labels.cpp
    CLabelRenderer* Construct(void* device);                 // 0x1006B440
    int  IsPosVisible(float x, float y, float z);           // 0x1006B4A0 opcode 0x06BD from the camera
    void Begin();                                            // 0x1006B500
    void End();                                              // 0x1006B510
    void Draw(VECTOR* pos, char* text, uint32_t color, int shadow, int testLOS);   // 0x1006B520
    // gui/D3DProxy.cpp
    void OnLostDevice();                                     // 0x1006B480
    void OnResetDevice();                                    // 0x1006B490
};
VALIDATE_SIZE(CLabelRenderer, 8);
namespace samp {
inline CLabelRenderer*& pLabelRenderer() { return Var<CLabelRenderer*>(0x1026E8A4); }
}

namespace game::orig {
// 0x100B5D40: line of sight test (stdcall): from, to, GTA entity to ignore, point, radius, flag.
inline bool IsLineOfSightClear(VECTOR* from, VECTOR* to, void* ignore, VECTOR* point, float radius, int flag) {
    return samp::Stdcall<bool>(0x100B5D40, from, to, ignore, point, radius, flag);
}
// 0x100B3E40: collision model by model id (stdcall), nullptr if there is none.
inline CColModelGta* GetModelColInfo(int model) { return samp::Stdcall<CColModelGta*>(0x100B3E40, model); }
// 0x100B5870: processes 3D label text shorter than 400 characters (cdecl) [~]
inline void Unk_100B5870(char* text, int maxLen) { samp::Cdecl<void>(0x100B5870, text, maxLen); }
}

// CGame::NewObject (0x1009FC20): the rotation is passed by value.
inline CObject* NewObject(int model, float x, float y, float z, VECTOR rot, float drawDist, uint8_t a, uint8_t b) {
    return samp::Thiscall<CObject*>(0x1009FC20, samp::Var<CGame*>(0x1026E8F4), model, x, y, z, rot, drawDist, a, b);
}
