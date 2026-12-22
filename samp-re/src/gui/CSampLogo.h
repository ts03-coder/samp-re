#pragma once
#include "../core/Base.h"

// CSampLogo: the SA-MP logo in the bottom left (texture 0xBADDEA6B from samp.saa), the "SA-MP 0.3.7-R3" line
// and optional text above it. Singleton 0x1026E8D8 (Ghidra had it as CHelpDialog), ctor 0x10070800, size 0x20.
// In R3-1 nobody calls Draw; CLocalPlayer::Process only clears the text.
#pragma pack(push, 1)
class CSampLogo {
public:
    PAD(_pad0, 4);
    char*  m_szText;        // +0x04 [v] operator new[]
    void*  m_pFonts;        // +0x08 [v] CFonts; usually g_pFonts (if it is our own, it gets freed)
    void*  m_pDevice;       // +0x0C [v] IDirect3DDevice9
    void*  m_pTexture;      // +0x10 [v] IDirect3DTexture9
    void*  m_pStateSaved;   // +0x14 [v] IDirect3DStateBlock9: the state before drawing
    void*  m_pStateDraw;    // +0x18 [v] IDirect3DStateBlock9: the state for the logo
    PAD(_pad1C, 4);

    CSampLogo* Construct(void* device);   // 0x10070800
    void   Destruct();                    // 0x10070840 (unused)
    void   SetText(const char* text);     // 0x100704A0
    void   OnResetDevice();               // 0x10070500 texture and state blocks
    void   OnLostDevice();                // 0x100707B0
    void   Draw();                        // 0x100708A0 (unused)
};
#pragma pack(pop)
VALIDATE_OFFSET(CSampLogo, m_pStateDraw, 0x18);
VALIDATE_SIZE(CSampLogo, 0x20);
