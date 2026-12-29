#pragma once
#include "../core/Base.h"

namespace dxut {
struct CDXUTDialog;
struct CDXUTListBox;
}

// CScoreboard: the player list (Tab). Singleton samp::pScoreboard() (0x1026E894), ctor 0x1006E2C0, size 0x44.
#pragma pack(push, 1)
class CScoreboard {
public:
    int    m_bIsToggled;        // +0x00 [v]
    int    m_nPlayerCount;      // +0x04 [v] when this changes, the list is rebuilt
    float  m_fX, m_fY;          // +0x08 [v]
    float  m_fScale;            // +0x10 [v] 1.0
    float  m_fWidth, m_fHeight; // +0x14 [v] 640×480, or 800×600 if the screen is wider than 800
    float  m_fHeaderHeight;     // +0x1C [v] 60
    float  m_fUnk20;            // +0x20 [v] 0
    float  m_fColumnId;         // +0x24 [v] 0.085 of the width
    float  m_fColumnPing;       // +0x28 [v] 0.265625
    float  m_fColumnName;       // +0x2C [v] 0.4375
    void*  m_pDevice;           // +0x30 [v]
    dxut::CDXUTDialog*  m_pDialog;    // +0x34 [v]
    dxut::CDXUTListBox* m_pListBox;   // +0x38 [v] 3 columns
    void*  m_pUnk3C;            // +0x3C
    int    m_nSortMode;         // +0x40 [v] 1 by nick, 2 by score

    CScoreboard* Construct(void* device) { return samp::Thiscall<CScoreboard*>(0x1006E2C0, this, device); }
    void   Recalc();                        // 0x1006E1C0 centers it in the window
    void GetRect(RECT* r) { samp::Thiscall<void>(0x1006E220, this, r); }
    void Close(uint8_t restore) { samp::Thiscall<void>(0x1006E270, this, restore); }
    void Create(dxut::CDXUTDialog* dialog) { samp::Thiscall<void>(0x1006E340, this, dialog); }
    void   ClickPlayer();                   // 0x1006E4A0 RPC 23 and close
    void UpdateList() { samp::Thiscall<void>(0x1006E5C0, this); }
    void   Draw();                          // 0x1006E960
    void   Enable();                        // 0x1006EC80

    // Implementations of the methods above that are called through their original addresses.
    CScoreboard* ConstructImpl(void* device);
    void GetRectImpl(RECT* r);
    void CloseImpl(uint8_t restore);
    void CreateImpl(dxut::CDXUTDialog* dialog);
    void UpdateListImpl();
};
#pragma pack(pop)
VALIDATE_OFFSET(CScoreboard, m_pDevice, 0x30);
VALIDATE_SIZE(CScoreboard, 0x44);
