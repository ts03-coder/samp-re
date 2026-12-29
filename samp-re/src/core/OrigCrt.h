// Access to the static MSVC 7.1 CRT inside samp.dll.
//
// IMPORTANT in hybrid mode: memory that the original code may free or reallocate
// (pools, settings, GUI objects) must be allocated ONLY with these functions.
// Our CRT has its own heap, and mixing the two corrupts it immediately.
#pragma once
#include "Base.h"

namespace samp::crt {
// Memory
inline void* New(size_t n) { return Cdecl<void*>(0x100C6B0A, n); }   // operator new
inline void* NewArray(size_t n) { return Cdecl<void*>(0x100C6C05, n); }   // operator new[]
inline void Delete(void* p) { Cdecl<void>(0x100C6CC3, p); }   // operator delete
inline void* Calloc(size_t n, size_t size) { return Cdecl<void*>(0x100C71BA, n, size); }
inline void Free(void* p) { Cdecl<void>(0x100C7275, p); }
inline void* Malloc(size_t n) { return Cdecl<void*>(0x100C73F4, n); }
inline void* Realloc(void* p, size_t n) { return Cdecl<void*>(0x100C79E6, p, n); }
// Strings
inline const char* StrChr(const char* s, int c) { return Cdecl<const char*>(0x100C7420, s, c); }
inline void StrNCpy(char* dst, const char* src, size_t n) { Cdecl<void>(0x100C8030, dst, src, n); }
inline int StrICmp(const char* a, const char* b) { return Cdecl<int>(0x100C87B2, a, b); }
inline char* StrLwr(char* s) { return Cdecl<char*>(0x100C9A88, s); }
inline int ToLower(int c) { return Cdecl<int>(0x100C9A66, c); }
inline wchar_t ToWLower(unsigned c) { return Cdecl<wchar_t>(0x100CB3E5, c); }
inline char* IToA(int value, char* buf, int radix) { return Cdecl<char*>(0x100C9395, value, buf, radix); }   // _itoa
inline unsigned WcsToUL(const wchar_t* s, wchar_t** end, int base) { return Cdecl<unsigned>(0x100CB7A1, s, end, base); }
inline int VSNPrintf(char* buf, size_t n, const char* format, va_list args) { return Cdecl<int>(0x100C920F, buf, n, format, args); }   // _vsnprintf
inline int VSNWPrintf(wchar_t* buf, size_t n, const wchar_t* format, va_list args) {
    return Cdecl<int>(0x100CB2FA, buf, n, format, args);
}
// Files (FILE* belongs to samp.dll's CRT)
inline void* FOpen(const char* path, const char* mode) { return Cdecl<void*>(0x100C8789, path, mode); }
inline int FClose(void* file) { return Cdecl<int>(0x100C8698, file); }
inline size_t FRead(void* buf, size_t size, size_t n, void* file) { return Cdecl<size_t>(0x100C8CC2, buf, size, n, file); }
inline size_t FWrite(const void* buf, size_t size, size_t n, void* file) { return Cdecl<size_t>(0x100C82B2, buf, size, n, file); }
inline int FSeek(void* file, long offset, int origin) { return Cdecl<int>(0x100C8FBF, file, offset, origin); }
inline long FTell(void* file) { return Cdecl<long>(0x100C8EEF, file); }
// Time and random numbers
inline uint32_t Time(void* out) { return Cdecl<uint32_t>(0x100CAB0B, out); }
inline void SRand(uint32_t seed) { Cdecl<void>(0x100CB8A9, seed); }
inline int Rand() { return Cdecl<int>(0x100CB8B6); }
// Threads and process
inline uintptr_t BeginThread(uintptr_t func, unsigned stackSize, void* arg) { return Cdecl<uintptr_t>(0x100C83CE, func, stackSize, arg); }   // _beginthread
inline uintptr_t BeginThreadEx(void* security, unsigned stackSize, uintptr_t func, void* arg, unsigned flags, unsigned* threadId) {
    return Cdecl<uintptr_t>(0x100C9628, security, stackSize, func, arg, flags, threadId);
}
inline int AtExit(uintptr_t func) { return Cdecl<int>(0x100C9345, func); }
// Arrays with constructors, exceptions (compiler helpers)
inline void VectorConstructorIterator(void* array, uint32_t size, int count, uintptr_t constructor) {
    Stdcall<void>(0x1002C6A0, array, size, count, constructor);
}
inline void EhVectorConstructorIterator(void* array, uint32_t size, int count, uintptr_t constructor, uintptr_t destructor) {
    Stdcall<void>(0x100C890F, array, size, count, constructor, destructor);
}
inline void EhVectorDestructorIterator(void* array, uint32_t size, int count, uintptr_t destructor) {
    Stdcall<void>(0x100C88AF, array, size, count, destructor);
}
inline void ThrowException(void* object, uintptr_t throwInfo) { Stdcall<void>(0x100C7E05, object, throwInfo); }   // _CxxThrowException
[[noreturn]] inline void Exit(int code) { Cdecl<void>(0x100C7FE4, code); __assume(0); }   // _exit
}

// Windows functions called through samp.dll's import table, like in the original.
namespace samp::imports {
inline void Sleep(unsigned ms) { Stdcall<void>(Var<uintptr_t>(0x100E5254), ms); }
inline int CloseHandle(void* handle) { return Stdcall<int>(Var<uintptr_t>(0x100E5260), handle); }
inline uint32_t InetAddr(const char* host) { return Stdcall<uint32_t>(Var<uintptr_t>(0x100E5440), host); }
inline const char* InetNtoa(uint32_t address) { return Stdcall<const char*>(Var<uintptr_t>(0x100E5444), address); }
}
