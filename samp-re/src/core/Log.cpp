#include "Log.h"
#include <cstdio>
#include <cstdarg>
#include <share.h>
#include <mutex>

#ifdef SAMP_RE_LOG
namespace samp::log {
static FILE* g_file = nullptr;
static std::mutex g_mtx;

void Open(const char* path) {
    std::lock_guard l(g_mtx);
    if (!g_file) g_file = _fsopen(path, "w", _SH_DENYWR);   // the log can be read while the game is running
}

void Write(const char* fmt, ...) {
    std::lock_guard l(g_mtx);
    if (!g_file) return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(g_file, fmt, ap);
    va_end(ap);
    fputc('\n', g_file);
    fflush(g_file);
}
}
#endif
