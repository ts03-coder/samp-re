// Window, screenshot and command functions, called by name through their original addresses.
// The call goes to the address and not straight to our function, so that hooks of other plugins
// sitting there keep working.
#pragma once
#include "../core/Base.h"
#include "../core/Msvc71String.h"
#include "../game/GameTypes.h"

namespace wnd::orig {
inline void SetupGameWindow() { samp::Cdecl<void>(0x10061780); }
inline int GetScreenshotPath(msvc71::string* out) { return samp::Cdecl<int>(0x10061B00, out); }
}

namespace cmd::orig {
inline void RawSave(const char* comment) { samp::Cdecl<void>(0x10068410, comment); }
inline void RegisterCommands() { samp::Cdecl<void>(0x100689A0); }
}

namespace d3dutil::orig {
inline void GetCursorRay(float dist, VECTOR* from, VECTOR* to) { samp::Cdecl<void>(0x10073850, dist, from, to); }
}
