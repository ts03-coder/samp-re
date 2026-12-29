#pragma once
#include "../core/Base.h"

// CMaterialTextGenerator (0x1026E8EC)
class CMaterialTextGenerator {
public:
    void* m_pDevice;    // +0x0 IDirect3DDevice9
    void* m_pSprite;    // +0x4 ID3DXSprite
    void* m_pSprite2;   // +0x8 ID3DXSprite (never used for drawing)

    CMaterialTextGenerator* Construct(void* device) { return samp::Thiscall<CMaterialTextGenerator*>(0x10070190, this, device); }
    void OnLostDevice() { samp::Thiscall<void>(0x10070140, this); }
    void OnResetDevice() { samp::Thiscall<void>(0x10070170, this); }
    void* Generate(const char* text, const char* face, int fontSize, int width, int height, uint32_t fontColor,
                   uint32_t bgColor, int bold, uint8_t align) {
        return samp::Thiscall<void*>(0x100701C0, this, text, face, fontSize, width, height, fontColor, bgColor, bold, align);
    }

    // Implementations of the methods above that are called through their original addresses.
    CMaterialTextGenerator* ConstructImpl(void* device);
    void OnLostDeviceImpl();
    void OnResetDeviceImpl();
    void* GenerateImpl(const char* text, const char* face, int fontSize, int width, int height, uint32_t fontColor,
                       uint32_t bgColor, int bold, uint8_t align);
};
