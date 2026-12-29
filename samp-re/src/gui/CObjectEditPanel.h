#pragma once
#include "../dxut/DXUT.h"

// CObjectEditPanel: the object editor's "Transform" panel with three sliders. Singleton 0x1026E89C, size 0x28.
#pragma pack(push, 1)
class CObjectEditPanel {
public:
    void* m_pDevice;                // +0x00 IDirect3DDevice9
    int   m_x, m_y;                 // +0x04
    int   m_width, m_height;        // +0x0C 280×150
    int   m_sliderWidth;            // +0x14 210
    int   m_sliderHeight;           // +0x18 30
    int   m_nSliderStep;            // +0x1C 38, distance between the sliders
    dxut::CDXUTDialog* m_pDialog;   // +0x20
    int   m_bVisible;               // +0x24

    CObjectEditPanel* Construct(void* device) { return samp::Thiscall<CObjectEditPanel*>(0x10070F70, this, device); }
    void SetDialog(dxut::CDXUTDialog* dlg) { samp::Thiscall<void>(0x10070FB0, this, dlg); }
    void  UpdatePosition();                      // 0x10071130
    RECT* GetRect(RECT* out);                    // 0x10071190
    void  Show();                                // 0x100711C0
    void  Hide();                                // 0x10071230
    void  ApplySliders();                        // 0x10071240
    void  DrawAxisIcons();                       // 0x100712F0
    void Draw() { samp::Thiscall<void>(0x100713D0, this); }

    // Implementations of the methods above that are called through their original addresses.
    CObjectEditPanel* ConstructImpl(void* device);
    void SetDialogImpl(dxut::CDXUTDialog* dlg);
    void DrawImpl();
};
#pragma pack(pop)
VALIDATE_SIZE(CObjectEditPanel, 0x28);
