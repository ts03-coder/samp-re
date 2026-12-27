// The reply to ID_AUTH_KEY and the client serial (GPCI).
#pragma once
#include <cstdint>

namespace raknet {
int __cdecl NibbleToHex(int nibble);                                             // 0x10056F60
void __cdecl DigestToHex(char* out, const uint8_t* digest);                      // 0x10056F70, 20 bytes -> 40 characters and a null
void __cdecl GenerateAuthKeyResponse(char* out, const char* key);                // 0x10056FB0
void __cdecl GenerateGPCI(char* out, const char* key, uint32_t multiplier);      // 0x1005F860
}
