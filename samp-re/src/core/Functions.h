// String helpers and script events, called by name through their original addresses.
// The call goes to the address and not straight to our function, so that hooks of other plugins
// sitting there keep working.
#pragma once
#include "Base.h"

class CObject;
namespace raknet {
class BitStream;
}

namespace util::orig {
inline void ScmEvent(int playerId, int event, int p1, int p2, int p3) { samp::Cdecl<void>(0x10001A50, playerId, event, p1, p2, p3); }
inline int WordWrap(char* s, int lineLen, int tolerance) { return samp::Cdecl<int>(0x10016FB0, s, lineLen, tolerance); }
inline char* StrStrI(const char* hay, const char* needle) { return samp::Cdecl<char*>(0x10017190, hay, needle); }
inline void StrUpper(char* s) { samp::Cdecl<void>(0x10017250, s); }
inline void Base64Encode(const char* in, char* out) { samp::Cdecl<void>(0x100174B0, in, out); }
inline void ReadObjectMaterials(uint8_t count, CObject* obj, raknet::BitStream* bs) { samp::Cdecl<void>(0x1001A980, count, obj, bs); }
}
