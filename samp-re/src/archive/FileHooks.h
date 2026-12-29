// Installers of the file hooks, called by name through their original addresses.
// The call goes to the address and not straight to our function, so that hooks of other plugins
// sitting there keep working.
#pragma once
#include "../core/Base.h"

namespace filehooks::orig {
inline void InstallShowCursorHook() { samp::Cdecl<void>(0x10062200); }
inline void Install() { samp::Cdecl<void>(0x10062530); }
inline void Uninstall() { samp::Cdecl<void>(0x10062620); }
inline void* ConstructArchiveFS(void* memory) { return samp::Thiscall<void*>(0x10064BE0, memory); }
}
