// Startup functions and font settings, called by name through their original addresses.
// The call goes to the address and not straight to our function, so that hooks of other plugins
// sitting there keep working.
#pragma once
#include "../core/Base.h"

namespace game::orig {
inline void ParseCommandLine() { samp::Cdecl<void>(0x100C4E40); }
inline void InitSamp() { samp::Cdecl<void>(0x100C5020); }
inline int GetCaptionFontSize() { return samp::Cdecl<int>(0x100C5B20); }
inline int GetFontSize() { return samp::Cdecl<int>(0x100C5B70); }
inline int GetLargeFontSize() { return samp::Cdecl<int>(0x100C5BB0); }
inline int GetFontWeight() { return samp::Cdecl<int>(0x100C5BD0); }
inline const char* GetFontFace() { return samp::Cdecl<const char*>(0x100C5C00); }
inline void CreateDialogResourceManager() { samp::Cdecl<void>(0x100C5C30); }
inline void RecalcDialogs() { samp::Cdecl<void>(0x100C5CC0); }
}
