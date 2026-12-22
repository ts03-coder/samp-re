// Wrappers around samp.dll's game objects owned by the pools:
// actors, objects, menus, textdraws, 3D text labels.
// Constructors run on memory from samp::crt::New, same as in the original.
#pragma once
#include "../core/Base.h"
#include "CGame.h"

// Actor (samp's CActorPed, 0x56 bytes). Deleted through vtable slot 0 (scalar deleting dtor).
class CActorPed : public CEntity {
public:
    static constexpr size_t kSize = 0x56;
    // 0x1009BBA0 — ctor(model, x, y, z, angle)
    static CActorPed* Construct(void* mem, int model, float x, float y, float z, float angle) {
        return samp::Thiscall<CActorPed*>(0x1009BBA0, mem, model, x, y, z, angle);
    }
    // game/CActorPed.cpp. Fields: +0x44 handle, +0x48 GTA ped, +0x55 invulnerable. vtable 0x100EC298.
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
    void* GtaPed()                  { return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(this) + 0x48); } // +0x48 [v]
};

// Object (samp's CObject). Created by CGame::NewObject, deleted through vtable slot 0.
class CObject : public CEntity {
public:
    uint8_t  Byte49() { return reinterpret_cast<uint8_t*>(this)[0x49]; }   // [~] the object is drawn separately (material/text)
    uint8_t  Byte53() { return reinterpret_cast<uint8_t*>(this)[0x53]; }   // [~]
    uint8_t  Byte6C() { return reinterpret_cast<uint8_t*>(this)[0x6C]; }   // [~] semi-transparent, has to be sorted by distance
    int      Int118B(){ return *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(this) + 0x118B); } // has materials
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
    bool   IsInTimeWindow();                                    // 0x100A76C0 (hours 0x119A..0x119B)
    double GetDistanceToTarget(MATRIX4X4* m);                   // 0x100A7730
    float  AngleDifference(float a, float b);                   // 0x100A7770
    void   StopMoving();                                        // 0x100A77A0
    void   SetRotation(VECTOR* rot);                            // 0x100A7810 opcode 0x0453
    void   SetAttachedVehicle(uint16_t id, VECTOR* offset, VECTOR* rot);              // 0x100A7880
    void   SetAttachedObject(uint16_t id, VECTOR* offset, VECTOR* rot, uint8_t sync); // 0x100A7910
    void   AttachToVehicle(CEntity* vehicle);                   // 0x100A79B0 opcode 0x0681
    void   AttachToObject(CEntity* object);                     // 0x100A7A30 opcode 0x069A
    void   Unk_100A7AB0(void* a, VECTOR* pos, VECTOR* rotDeg);  // 0x100A7AB0 (unused)
    void   SetRotationMatrix(float rx, float ry, float rz);     // 0x100A7B30 (+0xDB.., degrees)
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

// Menu (samp's CMenu, 0x3B8 bytes, trivial dtor).
class CMenu {
public:
    static constexpr size_t kSize = 0x3B8;
    // 0x100A6CE0 — ctor(title, x, y, columns, col1Width, col2Width, interaction)
    static CMenu* Construct(void* mem, char* title, float x, float y, uint32_t columns, float w1, float w2, void* interaction) {
        return samp::Thiscall<CMenu*>(0x100A6CE0, mem, title, x, y, columns, w1, w2, interaction);
    }
    // game/FontMenuPad.cpp. Fields: +0x01 title, +0x21 items [12][2] of 0x20, +0x321 column headers [2],
    // +0x361 x, +0x365 y, +0x369/+0x36D widths, +0x371 columns, +0x372 interaction (+0x376 rows), +0x3B4 GTA menu.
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

// Textdraw (samp's CTextDraw, 0x9D6 bytes).
class CTextDraw {
public:
    static constexpr size_t kSize = 0x9D6;
    // 0x100B2E50 — ctor(transmit, text)
    static CTextDraw* Construct(void* mem, void* transmit, char* text) {
        return samp::Thiscall<CTextDraw*>(0x100B2E50, mem, transmit, text);
    }
    // game/CTextDraw.cpp
    CTextDraw* ConstructImpl(uint8_t* transmit, const char* text);   // 0x100B2E50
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
namespace game::orig {
inline void InitTextDrawFonts() { samp::Cdecl<void>(0x100B2260); }   // [~] called from the pool's ctor
}

// Draws 3D text labels (singleton 0x1026E8A4).
class CLabelRenderer {
public:
    // gui/Labels.cpp. +0 IDirect3DDevice9*, +4 ID3DXSprite*.
    CLabelRenderer* Construct(void* device);                 // 0x1006B440
    int  IsPosVisible(float x, float y, float z);           // 0x1006B4A0 opcode 0x06BD from the camera
    void Begin();                                            // 0x1006B500
    void End();                                              // 0x1006B510
    void Draw(VECTOR* pos, char* text, uint32_t color, int shadow, int testLOS);   // 0x1006B520
};
namespace samp {
inline CLabelRenderer*& pLabelRenderer() { return Var<CLabelRenderer*>(0x1026E8A4); }
}

namespace game::orig {
// 0x100B5D40: line of sight test (stdcall): from, to, GTA entity to ignore, point, radius, flag.
inline bool IsLineOfSightClear(VECTOR* from, VECTOR* to, void* ignore, VECTOR* point, float radius, int flag) {
    return samp::Stdcall<bool>(0x100B5D40, from, to, ignore, point, radius, flag);
}
// 0x100B3E40: collision model by model id (stdcall), nullptr if there is none.
inline uint8_t* GetModelColInfo(int model) { return samp::Stdcall<uint8_t*>(0x100B3E40, model); }
// 0x100B5870: processes 3D label text shorter than 400 characters (cdecl) [~]
inline void Unk_100B5870(char* text, int maxLen) { samp::Cdecl<void>(0x100B5870, text, maxLen); }
}

// CGame::NewObject (0x1009FC20): the rotation is passed by value.
inline CObject* NewObject(int model, float x, float y, float z, VECTOR rot, float drawDist, uint8_t a, uint8_t b) {
    return samp::Thiscall<CObject*>(0x1009FC20, samp::Var<CGame*>(0x1026E8F4), model, x, y, z, rot, drawDist, a, b);
}
