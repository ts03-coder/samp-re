// strsafe.h functions that the compiler kept as separate copies inside DXUT.
#include "../core/Hook.h"
#include "DXUT.h"

namespace {
constexpr long kInvalidArg = static_cast<long>(0x80070057);            // E_INVALIDARG
constexpr long kInsufficientBuffer = static_cast<long>(0x8007007A);    // STRSAFE_E_INSUFFICIENT_BUFFER
constexpr size_t kMaxCch = 0x7FFFFFFF;                                 // STRSAFE_MAX_CCH

template <class Ch>
long CopyWorker(Ch* dst, size_t cch, const Ch* src) {
    if (cch == 0) return kInvalidArg;
    while (*src) {
        *dst++ = *src++;
        if (--cch == 0) {
            dst[-1] = 0;   // truncated
            return kInsufficientBuffer;
        }
    }
    *dst = 0;
    return 0;
}
// written is the result of _vsnprintf with a limit of cch - 1.
template <class Ch>
long FinishPrintf(Ch* dst, size_t max, int written) {
    if (written < 0 || static_cast<size_t>(written) > max) {
        dst[max] = 0;
        return kInsufficientBuffer;
    }
    if (static_cast<size_t>(written) == max) dst[max] = 0;
    return 0;
}
} // namespace

long __stdcall dxut::StringCopyWorkerA(char* dst, size_t cch, const char* src) { return CopyWorker(dst, cch, src); }
long __stdcall dxut::StringCopyWorkerW(wchar_t* dst, size_t cch, const wchar_t* src) { return CopyWorker(dst, cch, src); }

long __stdcall dxut::StringVPrintfWorkerA(char* dst, size_t cch, const char* format, va_list args) {
    if (cch == 0) return kInvalidArg;
    return FinishPrintf(dst, cch - 1, samp::Cdecl<int>(0x100C920F, dst, cch - 1, format, args));   // _vsnprintf
}
long __stdcall dxut::StringVPrintfWorkerW(wchar_t* dst, size_t cch, const wchar_t* format, va_list args) {
    if (cch == 0) return kInvalidArg;
    return FinishPrintf(dst, cch - 1, samp::Cdecl<int>(0x100CB2FA, dst, cch - 1, format, args));   // _vsnwprintf
}

long __stdcall dxut::StringCchCopyA_(char* dst, size_t cch, const char* src) {
    if (cch > kMaxCch) return kInvalidArg;
    return StringCopyWorkerA(dst, cch, src);
}
long __cdecl dxut::StringCchPrintfA_(char* dst, size_t cch, const char* format, ...) {
    if (cch > kMaxCch) return kInvalidArg;
    va_list args;
    va_start(args, format);
    const long hr = StringVPrintfWorkerA(dst, cch, format, args);
    va_end(args);
    return hr;
}
long __cdecl dxut::StringCchPrintfW_(wchar_t* dst, size_t cch, const wchar_t* format, ...) {
    if (cch > kMaxCch) return kInvalidArg;
    va_list args;
    va_start(args, format);
    const long hr = StringVPrintfWorkerW(dst, cch, format, args);
    va_end(args);
    return hr;
}

void InjectDxutStrSafeHooks() {
    RH_FN("StringCopyWorkerA", 0x10077A00, &dxut::StringCopyWorkerA);
    RH_FN("StringVPrintfWorkerA", 0x10077A50, &dxut::StringVPrintfWorkerA);
    RH_FN("StringCchCopyA", 0x1007BAD0, &dxut::StringCchCopyA_);
    RH_FN("StringCchPrintfA", 0x1007BAF0, &dxut::StringCchPrintfA_);
    RH_FN("StringCopyWorkerW", 0x10083E10, &dxut::StringCopyWorkerW);
    RH_FN("StringVPrintfWorkerW", 0x10083E70, &dxut::StringVPrintfWorkerW);
    RH_FN("StringCchPrintfW", 0x10086720, &dxut::StringCchPrintfW_);
}
