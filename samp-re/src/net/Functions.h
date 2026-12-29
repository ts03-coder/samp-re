// Handlers and helpers of the network layer, called by name through their original addresses.
// The call goes to the address and not straight to our function, so that hooks of other plugins
// sitting there keep working.
#pragma once
#include "../core/Base.h"

class CObject;
namespace raknet {
class BitStream;
}

namespace net::orig {
inline uint8_t ClientCheckChecksum(uintptr_t data, uint16_t length) { return samp::Cdecl<uint8_t>(0x1000E740, data, length); }
inline void SendClientCheckResponse(uint8_t type, uint32_t address, uint8_t result) {
    samp::Cdecl<void>(0x10011640, type, address, result);
}
inline void EncryptPacket(void* out, const void* in, int* length) { samp::Cdecl<void>(0x1001EF70, out, in, length); }
}
