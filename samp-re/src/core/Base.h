// Basic helpers for the samp.dll 0.3.7-R3-1 rebuild.
// Every address in the project is written as in the original image (ImageBase 0x10000000)
// and is translated at run time using the actual base of the loaded samp.dll.
#pragma once
#include <cstdint>
#include <cstddef>
#include <type_traits>

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

static_assert(sizeof(void*) == 4, "samp-re must be built for Win32 (x86)");

namespace samp {

inline constexpr uintptr_t kOrigImageBase = 0x10000000;

// Actual base of samp.dll (set in Version::Detect()).
inline uintptr_t g_base = 0;

// Turns an address from the original image (base 0x10000000) into a real address in the process.
// Addresses outside the samp.dll image (gta_sa.exe, system DLLs) come back unchanged.
inline constexpr uintptr_t kOrigImageSize = 0x27E000;
inline uintptr_t VA(uintptr_t origAddr) {
    return origAddr - kOrigImageBase < kOrigImageSize ? origAddr - kOrigImageBase + g_base : origAddr;
}

template <typename T> inline T& Var(uintptr_t origAddr) { return *reinterpret_cast<T*>(VA(origAddr)); }

// Calls by original address. The address holds a jump to our function (or the original one, if its hook is switched off
// in samp-re.ini), so hooks that other plugins put there keep working.
// The calls are wrapped once and used by name: X() in a class goes through the address and XImpl() is our code for it;
// free functions have a wrapper with the same name in the nested namespace "orig".
template <typename Ret = void, typename... Args>
inline Ret Cdecl(uintptr_t origAddr, Args... args) {
    return reinterpret_cast<Ret(__cdecl*)(Args...)>(VA(origAddr))(args...);
}
template <typename Ret = void, typename... Args>
inline Ret Stdcall(uintptr_t origAddr, Args... args) {
    return reinterpret_cast<Ret(__stdcall*)(Args...)>(VA(origAddr))(args...);
}
template <typename Ret = void, typename This, typename... Args>
inline Ret Thiscall(uintptr_t origAddr, This self, Args... args) {
    return reinterpret_cast<Ret(__thiscall*)(This, Args...)>(VA(origAddr))(self, args...);
}

// Address of a non-static method as void* (MSVC x86: __thiscall).
template <typename F> inline void* FnPtr(F f) {
    static_assert(sizeof(F) == sizeof(void*), "multiple/virtual inheritance member pointers not supported");
    union { F f; void* p; } u{f};
    return u.p;
}

} // namespace samp

// Layout check: a rebuilt class must match the original byte for byte.
#define VALIDATE_SIZE(T, size) static_assert(sizeof(T) == (size), #T " has wrong size")
#define VALIDATE_OFFSET(T, member, off) static_assert(offsetof(T, member) == (off), #T "::" #member " has wrong offset")

// Marks fields whose purpose is unknown.
#define PAD(name, n) uint8_t name[n]
