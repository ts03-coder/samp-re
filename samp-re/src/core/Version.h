#pragma once
#include "Base.h"

namespace samp::version {

// Fingerprint of the supported build.
inline constexpr uint32_t kEntryPointRva = 0x000CC4D0; // 0.3.7-R3-1
inline constexpr uint32_t kTimeDateStamp = 0x5C0B4243;

// Finds the loaded samp.dll, checks the build and sets g_base.
// Returns false if the module isn't loaded or is a different version.
bool Detect();

} // namespace samp::version
