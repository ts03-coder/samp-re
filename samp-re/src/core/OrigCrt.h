// Access to the static MSVC 7.1 CRT inside samp.dll.
//
// IMPORTANT in hybrid mode: memory that the original code may free or reallocate
// (pools, settings, GUI objects) must be allocated ONLY with these functions.
// Our CRT has its own heap, and mixing the two corrupts it immediately.
#pragma once
#include "Base.h"

namespace samp::crt {
inline void* New(size_t n)               { return Cdecl<void*>(0x100C6B0A, n); }      // operator new
inline void  Delete(void* p)             { Cdecl<void>(0x100C6CC3, p); }              // operator delete
inline void* Calloc(size_t n, size_t sz) { return Cdecl<void*>(0x100C71BA, n, sz); }
inline void  Free(void* p)               { Cdecl<void>(0x100C7275, p); }
inline void* Malloc(size_t n)            { return Cdecl<void*>(0x100C73F4, n); }
inline void* Realloc(void* p, size_t n)  { return Cdecl<void*>(0x100C79E6, p, n); }
[[noreturn]] inline void Exit(int code)  { Cdecl<void>(0x100C7FE4, code); __assume(0); } // _exit
}
