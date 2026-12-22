// CSHA1 (Dominik Reichl's SHA1.cpp, bundled with RakNet). Not to be confused with Paul E. Jones' SHA1 in archive/Sha1.cpp.
#pragma once
#include "../core/Base.h"

namespace raknet {
struct CSHA1 {
    uintptr_t vtbl;            // +0x00 0x100E9358
    uint32_t state[5];         // +0x04
    uint32_t count[2];         // +0x18 length in bits, low word first
    uint8_t buffer[64];        // +0x20
    uint8_t digest[20];        // +0x60
    uint32_t block[16];        // +0x74 work block for Transform

    CSHA1* Construct();                                          // 0x10053060
    void Destruct();                                             // 0x10053070
    CSHA1* ScalarDeletingDestructor(unsigned flags);             // 0x10053080 (vtable)
    void Reset();                                                // 0x10050FB0
    void Transform(uint32_t* pState, const uint8_t* pBuffer);    // 0x10050FE0
    void Update(const uint8_t* data, unsigned length);           // 0x10052C00
    void Final();                                                // 0x10052DB0
    uint8_t* GetHash();                                          // 0x10053050
};
VALIDATE_OFFSET(CSHA1, digest, 0x60);
VALIDATE_SIZE(CSHA1, 0xB4);
} // namespace raknet
