#pragma once
#include "../core/Base.h"

// CAudioStream: streaming audio through BASS (PlayAudioStreamForPlayer). Singleton 0x1026E8D4; the object is 1 byte
// (+0 is initialized). The stream state lives in samp's globals (audio/CAudioStream.cpp).
class CAudioStream {
public:
    int  Initialize();                                                         // 0x10065D10
    int  Stop(uint8_t wait);                                                   // 0x10065DF0
    int  Play(const char* url, float x, float y, float z, float dist, uint8_t usePos);   // 0x100661F0
    void Process();                                                            // 0x10066310
    void DrawInfo();                                                           // 0x10066340
};
