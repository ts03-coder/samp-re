#pragma once
#include "../core/Base.h"

// CObjectSelection: SelectObject: the object under the cursor (up to 150 m) is marked with axes and a label,
// a click sends RPC 27 (SelectObject). Singleton 0x1026E8AC, ctor 0x1006D290, size 6.
#pragma pack(push, 1)
class CObjectSelection {
public:
    int      m_bEnabled;     // +0x0 [v]
    uint16_t m_nHoveredId;   // +0x4 [v] 0xFFFF means none

    CObjectSelection* Construct() { return samp::Thiscall<CObjectSelection*>(0x1006D290, this); }
    uint16_t GetObjectUnderCursor();               // 0x1006D2A0
    void     DrawHovered();                        // 0x1006D2F0
    void Enable(int enable) { samp::Thiscall<void>(0x1006D410, this, enable); }
    void Render() { samp::Thiscall<void>(0x1006D490, this); }
    void     SendSelection();                      // 0x1006D560 RPC 27
    int      OnMouseMessage(uint32_t msg, uint32_t wParam, uint32_t lParam); // 0x1006D6D0

    // Implementations of the methods above that are called through their original addresses.
    CObjectSelection* ConstructImpl();
    void EnableImpl(int enable);
    void RenderImpl();
};

// CTextDrawSelection: SelectTextDraw: selectable textdraws change color under the cursor,
// a click sends RPC 83 (ClickTextDraw). Singleton 0x1026E8B0 (ctor inlined in InitSamp), size 0xA.
class CTextDrawSelection {
public:
    int      m_bEnabled;     // +0x0 [v]
    uint32_t m_hoverColor;   // +0x4 [v] ARGB
    uint16_t m_nHoveredId;   // +0x8 [v] 0xFFFF means none

    void ResetHover();                             // 0x10070BC0
    void ProcessHover();                           // 0x10070C20
    void Render() { samp::Thiscall<void>(0x10070D20, this); }
    void Enable(uint32_t hoverColor) { samp::Thiscall<void>(0x10070D50, this, hoverColor); }   // color from RGBA
    void SendClick();                              // 0x10070D90 RPC 83
    void Disable() { samp::Thiscall<void>(0x10070E30, this); }   // (sends 0xFFFF, i.e. cancelled)
    int  OnMouseMessage(uint32_t msg, uint32_t wParam, uint32_t lParam); // 0x10070E80

    // Implementations of the methods above that are called through their original addresses.
    void RenderImpl();
    void EnableImpl(uint32_t hoverColor);
    void DisableImpl();
};
#pragma pack(pop)
VALIDATE_SIZE(CObjectSelection, 6);
VALIDATE_SIZE(CTextDrawSelection, 0xA);
