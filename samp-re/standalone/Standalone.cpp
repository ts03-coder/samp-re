// Standalone samp.dll: all of the code is rebuilt from scratch, and the original library isn't needed at run time.
//
// The project refers to functions and variables by their addresses in the original image (samp::VA). So the DLL starts with an
// area that has exactly the same layout (image.asm). When the DLL loads, Data.cpp puts the data where it used to be, and every
// function gets a jmp to our implementation. The rest of the code range is int3, so a call into code we don't have stops at once
// instead of corrupting memory.
//
// Left out on purpose, because nothing in R3-1 can reach it:
//   CDownloader (0x1000BAF0–0x1000D5E0): only 0x10011B60 creates it and nobody calls that, so pDownloader is always 0;
//   the static object 0x10118A7C (constructor 0x100E4B50) and the key copy 0x10118A74 (0x100E4B70): only dead code reads them.
#include "Data.h"
#include "core/Base.h"
#include "core/Hook.h"
#include "core/Log.h"
#include <WinSock2.h>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>
#include <new>
#include <process.h>
#include <stdexcept>

extern "C" uint8_t samp_image[];
extern "C" void CxxThrow();   // _CxxThrowException: the compiler won't let us declare it under its real name
#pragma comment(linker, "/alternatename:_CxxThrow=__CxxThrowException@8")
extern "C" void BASS_Init();
extern "C" void D3DXCreateSprite();
void InjectAll();
namespace samp { void InstallCrashLog(); }

namespace {
// ---- CRT: MSVC 7.1 addresses -> our CRT ----

void* __cdecl New(size_t n) { return ::operator new(n); }
void __cdecl Free(void* p) { std::free(p); }
void* __cdecl Malloc(size_t n) { return std::malloc(n); }
void* __cdecl Calloc(size_t n, size_t size) { return std::calloc(n, size); }
void* __cdecl Realloc(void* p, size_t n) { return std::realloc(p, n); }
void __cdecl Exit(int code) { std::exit(code); }
int __cdecl AtExit(void(__cdecl* fn)()) { return std::atexit(fn); }
[[noreturn]] void __fastcall Xran(void*) { throw std::out_of_range("invalid string position"); }
[[noreturn]] void __fastcall Xlen(void*) { throw std::length_error("string too long"); }
const char* __cdecl StrChr(const char* s, int c) { return std::strchr(s, c); }
char* __cdecl StrNCpy(char* d, const char* s, size_t n) { return std::strncpy(d, s, n); }
int __cdecl StrICmp(const char* a, const char* b) { return _stricmp(a, b); }
char* __cdecl StrLwr(char* s) { return _strlwr(s); }
int __cdecl ToLower(int c) { return std::tolower(c); }
wint_t __cdecl ToWLower(wint_t c) { return std::towlower(c); }
unsigned long __cdecl WcsToUl(const wchar_t* s, wchar_t** end, int radix) { return std::wcstoul(s, end, radix); }
char* __cdecl IToA(int v, char* s, int radix) { return _itoa(v, s, radix); }
int __cdecl SPrintF(char* out, const char* format, ...) {
    va_list args;
    va_start(args, format);
    const int n = std::vsprintf(out, format, args);
    va_end(args);
    return n;
}
int __cdecl VSNPrintF(char* out, size_t n, const char* format, va_list args) { return _vsnprintf(out, n, format, args); }
int __cdecl VSNWPrintF(wchar_t* out, size_t n, const wchar_t* format, va_list args) { return _vsnwprintf(out, n, format, args); }
FILE* __cdecl FOpen(const char* path, const char* mode) { return std::fopen(path, mode); }
int __cdecl FClose(FILE* f) { return std::fclose(f); }
size_t __cdecl FRead(void* p, size_t size, size_t n, FILE* f) { return std::fread(p, size, n, f); }
size_t __cdecl FWrite(const void* p, size_t size, size_t n, FILE* f) { return std::fwrite(p, size, n, f); }
long __cdecl FTell(FILE* f) { return std::ftell(f); }
int __cdecl FSeek(FILE* f, long offset, int origin) { return std::fseek(f, offset, origin); }
uintptr_t __cdecl BeginThread(void(__cdecl* fn)(void*), unsigned stack, void* arg) { return _beginthread(fn, stack, arg); }
uintptr_t __cdecl BeginThreadEx(void* security, unsigned stack, unsigned(__stdcall* fn)(void*), void* arg, unsigned flags, unsigned* id) {
    return _beginthreadex(security, stack, fn, arg, flags, id);
}
__time32_t __cdecl Time(__time32_t* t) { return _time32(t); }
void __cdecl SRand(unsigned seed) { std::srand(seed); }
int __cdecl Rand() { return std::rand(); }

using Element = void(__thiscall*)(void*);
void __stdcall VectorConstruct(char* p, size_t size, int count, Element construct, Element destroy) {   // `eh vector constructor iterator'
    int done = 0;
    try {
        for (; done < count; ++done) construct(p + size * done);
    } catch (...) {
        while (done > 0) destroy(p + size * --done);
        throw;
    }
}
void __stdcall VectorDestruct(char* p, size_t size, int count, Element destroy) {   // `eh vector destructor iterator'
    while (--count >= 0) destroy(p + size * count);
}

// std::exception as MSVC 7.1 lays it out: vtable, text, "owns the text" flag.
struct Exception71 {
    uintptr_t   vtable;
    const char* what;
    int         owned;
};
Exception71* __fastcall ExceptionConstruct(Exception71* e) {
    *e = {samp::VA(0x100F03F8), nullptr, 0};
    return e;
}
Exception71* __fastcall ExceptionCopy(Exception71* e, void*, const Exception71* other) {
    *e = {samp::VA(0x100F03F8), other->what, other->owned};
    if (other->owned) e->what = _strdup(other->what);
    return e;
}
void __fastcall ExceptionDestruct(Exception71* e) {
    e->vtable = samp::VA(0x100F03F8);
    if (e->owned) std::free(const_cast<char*>(e->what));
}
const char* __fastcall ExceptionWhat(Exception71* e) { return e->what ? e->what : "Unknown exception"; }
Exception71* __fastcall ExceptionScalarDelete(Exception71* e, void*, uint8_t flags) {
    ExceptionDestruct(e);
    if (flags & 1) Free(e);
    return e;
}
void __cdecl PureCall() { std::abort(); }

// ---- short samp functions that are too small to hook ----

void __fastcall Nothing(void*) {}
void __cdecl RpcNothing(void*) {}   // RPC 125 (0x100179F0)
void __fastcall NothingArg(void*, void*, int) {}

// 0x100BB050 is MemReader::Read: reads up to size bytes and zero-fills the rest of out; hitting the end of the data sets a flag.
struct MemReader {
    const uint8_t* data;
    uint32_t       pos;
    uint32_t       size;
    uint8_t        eof;
};
uint32_t __fastcall MemReaderRead(MemReader* r, void*, void* out, uint32_t n) {
    std::memset(out, 0, n);
    if (r->pos + n > r->size) n = r->size - r->pos;
    if (!n) return 0;
    std::memcpy(out, r->data + r->pos, n);
    if (r->pos + n < r->size) {
        r->pos += n;
    } else {
        r->pos = r->size;
        r->eof = 1;
    }
    return n;
}

struct Entry { uintptr_t address; const void* fn; };
#define CRT(address, fn) {address, reinterpret_cast<const void*>(&fn)}
const Entry kRuntime[] = {
    CRT(0x100C6B0A, New), CRT(0x100C6C05, New), CRT(0x100C6CC3, Free), CRT(0x100C7275, Free), CRT(0x100C73F4, Malloc),
    CRT(0x100C71BA, Calloc), CRT(0x100C79E6, Realloc), CRT(0x100C7FE4, Exit), CRT(0x100C9345, AtExit),
    CRT(0x100C6B6D, Xran), CRT(0x100C6BC5, Xlen), CRT(0x100C7420, StrChr), CRT(0x100C8030, StrNCpy), CRT(0x100C87B2, StrICmp),
    CRT(0x100C9A88, StrLwr), CRT(0x100C9A66, ToLower), CRT(0x100CB3E5, ToWLower), CRT(0x100CB7A1, WcsToUl), CRT(0x100C9395, IToA),
    CRT(0x100C7B93, SPrintF), CRT(0x100C920F, VSNPrintF), CRT(0x100CB2FA, VSNWPrintF),
    CRT(0x100C8789, FOpen), CRT(0x100C8698, FClose), CRT(0x100C8CC2, FRead), CRT(0x100C82B2, FWrite), CRT(0x100C8EEF, FTell), CRT(0x100C8FBF, FSeek),
    CRT(0x100C83CE, BeginThread), CRT(0x100C9628, BeginThreadEx), CRT(0x100CAB0B, Time), CRT(0x100CB8A9, SRand), CRT(0x100CB8B6, Rand),
    CRT(0x100C890F, VectorConstruct), CRT(0x100C88AF, VectorDestruct), CRT(0x100C881B, PureCall), CRT(0x100C7E05, CxxThrow),
    CRT(0x100C96CD, ExceptionConstruct), CRT(0x100C971B, ExceptionCopy), CRT(0x100C9765, ExceptionDestruct),
    CRT(0x100C977B, ExceptionWhat), CRT(0x100C983B, ExceptionScalarDelete),
    CRT(0x100179F0, RpcNothing), CRT(0x10056240, Nothing), CRT(0x10065340, Nothing), CRT(0x10070B70, Nothing), CRT(0x1000CE90, NothingArg),
    CRT(0x100BB050, MemReaderRead),
};
// Thunks from the original: `jmp function`.
const uintptr_t kThunks[][2] = {{0x10008570, 0x1002E0B0}, {0x10069F40, 0x10069E60}, {0x10072B10, 0x10072540}};

struct Import { const char* dll; const char* name; uintptr_t slot; uintptr_t thunk; };
const Import kImports[] = {
#include "data/Imports.inc"
};

void Jump(uintptr_t from, const void* to) {
    auto* p = reinterpret_cast<uint8_t*>(samp::VA(from));
    const auto rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(to) - reinterpret_cast<uintptr_t>(p) - 5);
    p[0] = 0xE9;
    std::memcpy(p + 1, &rel, 4);
}

bool FillImports() {
    for (auto& i : kImports) {
        const HMODULE m = LoadLibraryA(i.dll);
        const FARPROC f = m ? GetProcAddress(m, i.name) : nullptr;
        if (!f) return false;
        samp::Var<FARPROC>(i.slot) = f;
        if (!i.thunk) continue;
        auto* p = reinterpret_cast<uint8_t*>(samp::VA(i.thunk));   // jmp dword ptr [slot]
        const uintptr_t slot = samp::VA(i.slot);
        p[0] = 0xFF;
        p[1] = 0x25;
        std::memcpy(p + 2, &slot, 4);
    }
    return true;
}

// ---- static initialization (the original's table at 0x100FE008) ----

void __cdecl StopSockets() {   // 0x10053110
    if (samp::Var<uint8_t>(0x10121910) != 1) return;
    WSACleanup();
    samp::Var<uint8_t>(0x10121910) = 0;
}
void __cdecl DestroyCompString() { samp::Thiscall<void>(0x1009B2B0, samp::VA(0x101424EC)); }      // 0x100E4C50
void __cdecl DestroyReadingString() { samp::Thiscall<void>(0x1009B2B0, samp::VA(0x10143900)); }   // 0x100E4C60
void __cdecl ClearLocales() { samp::Thiscall<void>(0x10089510, samp::VA(0x101424E0), 0); }         // 0x100E4C70

void ConstructStatics() {
    if (!samp::Var<uint8_t>(0x10121910)) {   // 0x100E4B90 → 0x100530E0
        WSAStartup(0x202, &samp::Var<WSADATA>(0x10119780));
        samp::Var<uint8_t>(0x10121910) = 1;
    }
    std::atexit(StopSockets);
    samp::Thiscall<void*>(0x1009BA20, samp::VA(0x101424EC), 0);   // 0x100E4BB0: the IME composition string
    std::atexit(DestroyCompString);
    samp::Thiscall<void*>(0x1009BA20, samp::VA(0x10143900), 1);   // 0x100E4BD0 -> 0x10085270: the IME reading string (0x10142500 + 0x1400)
    std::atexit(DestroyReadingString);
    std::atexit(ClearLocales);                                    // 0x100E4BF0
}

bool Prepare() {
    samp::g_base = reinterpret_cast<uintptr_t>(samp_image) - 0x1000;
    constexpr size_t text = 0xE4000, rdata = 0x19000, all = 0x270000;
    DWORD old;
    if (!VirtualProtect(samp_image, all, PAGE_READWRITE, &old)) return false;
    std::memset(samp_image, 0xCC, text);
    FillImageData();
    InjectAll();
    for (auto& h : samp::hooks::Registry()) Jump(h.origAddr, h.impl);
    for (auto& e : kRuntime) Jump(e.address, e.fn);
    for (auto& t : kThunks) Jump(t[0], reinterpret_cast<const void*>(samp::VA(t[1])));
    const bool ok = FillImports();
    VirtualProtect(samp_image, text, PAGE_EXECUTE_READ, &old);
    VirtualProtect(samp_image + text, rdata, PAGE_READONLY, &old);
    FlushInstructionCache(GetCurrentProcess(), samp_image, text);
    return ok;
}
} // namespace

// Makes the loader bring in BASS and D3DX together with us, as it does for the original.
extern "C" const void* const samp_static_imports[] = {reinterpret_cast<const void*>(&BASS_Init), reinterpret_cast<const void*>(&D3DXCreateSprite)};

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        samp::log::Open(".\\samp-re.log");
        samp::InstallCrashLog();
        if (!Prepare()) return FALSE;
        samp::log::Write("standalone samp.dll at 0x%08X, %zu functions", static_cast<unsigned>(samp::g_base), samp::hooks::Registry().size());
        ConstructStatics();
    }
    return samp::Stdcall<BOOL>(0x100C5B00, module, reason, reserved);
}
