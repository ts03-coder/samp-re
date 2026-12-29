// The F1 window with the key help.
#pragma once
#include "../core/Base.h"

class CKeyHelp {
public:
    void* m_pDevice;                     // +0x0 IDirect3DDevice9

    CKeyHelp* Construct(void* device) { return samp::Thiscall<CKeyHelp*>(0x1006B3B0, this, device); }
    void Show() { samp::Thiscall<void>(0x1006B3C0, this); }

    // Implementations of the methods above that are called through their original addresses.
    CKeyHelp* ConstructImpl(void* device);
    void ShowImpl();
};
