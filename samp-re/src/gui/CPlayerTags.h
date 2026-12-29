// Nicks, status icons and health bars above players.
#pragma once
#include "../core/Base.h"
#include "../game/GameTypes.h"

class CPlayerTags {
public:
    void* m_pDevice;
    void* m_pStates;
    void* m_pSprite;

    CPlayerTags* Construct(void* device) { return samp::Thiscall<CPlayerTags*>(0x1006C580, this, device); }
    void Destruct();                                                           // 0x1006C5B0
    void EndHealthBar();                                                       // 0x1006C5E0
    void BeginLabel();                                                         // 0x1006C610
    void EndLabel();                                                           // 0x1006C620
    void DrawLabel(VECTOR* pos, const char* text, uint32_t color, float distToCam,
                   uint8_t drawStatus, int status);                            // 0x1006C630
    void DrawHealthBar(VECTOR* pos, float health, float armour, float distToCam);   // 0x1006C930
    void OnLostDevice() { samp::Thiscall<void>(0x1006CEE0, this); }
    void OnResetDevice() { samp::Thiscall<void>(0x1006CF10, this); }
    void BeginHealthBar();                                                     // 0x1006CF40

    // Implementations of the methods above that are called through their original addresses.
    CPlayerTags* ConstructImpl(void* device);
    void OnLostDeviceImpl();
    void OnResetDeviceImpl();
};
