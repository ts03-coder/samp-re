#pragma once
#include "../core/Base.h"

// Downloads custom models (.dff/.txd from the server) [~]. Singleton 0x1026E8E0 (not created in InitSamp).
#pragma pack(push, 1)
class CDownloader {
public:
    PAD(_pad0, 0x217);
    int     m_nUnk217;                 // +0x217 [v] != 0: there is something to download
    PAD(_pad21b, 0x220 - 0x21B);
    uint8_t m_byteUnk220;              // +0x220 = 0 together with m_bFinished
    uint8_t m_bFinished;               // +0x221 [v] != 0: downloading is finished, normal game loop

    int  Unk_1000CB00() { return samp::Thiscall<int>(0x1000CB00, this); }   // [~] number of models still waiting
    void Process()      { samp::Thiscall<void>(0x1000D5E0, this); }
    // Custom models (ID < 0), used by CObjectPool::New
    bool    IsCustomModel(int model)   { return samp::Thiscall<bool>(0x1000CE10, this, model); }      // [~]
    uint8_t Unk_1000D050(int model)    { return samp::Thiscall<uint8_t>(0x1000D050, this, model); }
    uint8_t Unk_1000D090(int model)    { return samp::Thiscall<uint8_t>(0x1000D090, this, model); }
    bool    Unk_1000CE50(int model)    { return samp::Thiscall<bool>(0x1000CE50, this, model); }      // [~] the model is loaded
    int     Unk_1000CFE0(int model)    { return samp::Thiscall<int>(0x1000CFE0, this, model); }
    bool Unk_1000CDD0(int model) { return samp::Thiscall<bool>(0x1000CDD0, this, model); }
    void Unk_1000CE90(int model) { samp::Thiscall<void>(0x1000CE90, this, model); }
    uint32_t Unk_1000CF40(int model) { return samp::Thiscall<uint32_t>(0x1000CF40, this, model); }
    int Unk_1000CF80(int model) { return samp::Thiscall<int>(0x1000CF80, this, model); }
};
#pragma pack(pop)
VALIDATE_OFFSET(CDownloader, m_nUnk217, 0x217);
VALIDATE_OFFSET(CDownloader, m_bFinished, 0x221);
