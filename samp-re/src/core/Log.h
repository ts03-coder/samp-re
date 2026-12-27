#pragma once
namespace samp::log {
// samp-re.log is written only in Debug builds (SAMP_RE_LOG is set in CMakeLists.txt). In the others these calls do nothing.
#ifdef SAMP_RE_LOG
inline constexpr bool kEnabled = true;
void Open(const char* path);
void Write(const char* fmt, ...);
#else
inline constexpr bool kEnabled = false;
inline void Open(const char*) {}
template <typename... Args> inline void Write(const char*, const Args&...) {}   // a template, so that the texts don't end up in the binary
#endif
}
