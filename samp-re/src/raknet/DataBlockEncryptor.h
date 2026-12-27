// RakNet DataBlockEncryptor (field +0x463 of ReliabilityLayer). Stock RakNet uses Rijndael here; samp.dll replaced it with XTEA
// (32 rounds) using 8-bit key words. The space Rijndael used to take is still there, unused.
#pragma once
#include "../core/Base.h"

namespace raknet {
#pragma pack(push, 1)
// Base part: the constructor 0x10024E80 is a separate function, the destructor 0x10024E90 is an empty ret.
struct DataBlockEncryptorBase {
    uint8_t _unk000[0x249];   // +0x000 Rijndael keys and context, unused
    bool keySet;              // +0x249

    DataBlockEncryptorBase* Construct();   // 0x10024E80
};

struct DataBlockEncryptor : DataBlockEncryptorBase {
    uint8_t key[16];          // +0x24A nobody fills this in (see SetKey); only the first 4 bytes are used
    uint32_t initialSum;      // +0x25A delta * 32, the starting sum for decryption
    uint32_t delta;           // +0x25E 0x9E3779B9

    DataBlockEncryptor* Construct();   // 0x10056210 (the destructor 0x10056240 is a jmp to the empty 0x10024E90)
    bool IsKeySet() const;                               // 0x10056250
    void SetKey(const uint8_t* newKey);                  // 0x10056260
    void UnsetKey();                                     // 0x10056270
    void EncryptBlock(uint32_t* v0, uint32_t* v1);       // 0x10056280
    void DecryptBlock(uint32_t* v0, uint32_t* v1);       // 0x10056400
    void Encrypt(const uint8_t* input, int inputLength, uint8_t* output, int* outputLength);   // 0x10056590
    bool Decrypt(uint8_t* input, int inputLength, uint8_t* output, int* outputLength);         // 0x100566A0
};
#pragma pack(pop)
VALIDATE_OFFSET(DataBlockEncryptorBase, keySet, 0x249);
VALIDATE_SIZE(DataBlockEncryptorBase, 0x24A);
VALIDATE_SIZE(DataBlockEncryptor, 0x262);
} // namespace raknet
