// Hooks for the kernel32 file functions (samp.dll 0x10061E10–0x10062870). A file whose name is found in samp.saa is opened
// as a virtual handle 0xFF000001…0xFF0000FF (50 slots) and read from the archive in memory.
// DllMain installs the hooks (0x10062530, Detours). In bin/samp.dll that call is NOPed out.
// Not rebuilt (never called or installed): 0x100624C0 (its original 0x1012E218 is never set), the MD5 check of IDE/IPL files
// 0x10061C60, 0x10061C00/0x10061DA0/0x10062280, CRC32/SHA1 of a file 0x100626F0/0x10062760, 0x10062910.
// MD5 0x10062940–0x10063360 is the RSA reference implementation (library), SHA1 is Paul E. Jones' class (library).
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "Sha1.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename R = long, typename... A> inline R VThis(void* obj, size_t off, A... a) {
    return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(obj))[off / 4](obj, a...);
}
struct VirtualFile {
    uint32_t handle;     // +0x00
    uint32_t position;   // +0x04
    uint32_t size;       // +0x08
    uint8_t* data;       // +0x0C
    uint8_t* cursor;     // +0x10 data + position
};
VALIDATE_SIZE(VirtualFile, 0x14);
inline int& SlotUsed(int i) { return G<int>(0x1012DD58 + i * 4); }
inline VirtualFile* Slot(int i) { return &G<VirtualFile>(0x1012DE20 + i * sizeof(VirtualFile)); }
// Detours 1.5 (stdcall).
inline void* DetourFindFunction(const char* mod, const char* fn) { return samp::Stdcall<void*>(0x100DF2F0, mod, fn); }
inline void* DetourFunction(void* target, void* detour) { return samp::Stdcall<void*>(0x100DEA70, target, detour); }
inline BOOL DetourRemove(void* tramp, void* detour) { return samp::Stdcall<BOOL>(0x100DE810, tramp, detour); }
// The original kernel32 functions (Detours trampolines stored in samp's data).
using ReadFileFn = BOOL(WINAPI*)(HANDLE, void*, DWORD, DWORD*, OVERLAPPED*);
using GetFileSizeFn = DWORD(WINAPI*)(HANDLE, DWORD*);
using SetFilePointerFn = DWORD(WINAPI*)(HANDLE, LONG, LONG*, DWORD);
using CloseHandleFn = BOOL(WINAPI*)(HANDLE);
using GetFileTypeFn = DWORD(WINAPI*)(HANDLE);
using CreateFileFn = HANDLE(WINAPI*)(const char*, DWORD, DWORD, SECURITY_ATTRIBUTES*, DWORD, DWORD, HANDLE);
inline const char* Str(uintptr_t a) { return reinterpret_cast<const char*>(samp::VA(a)); }
inline void* Code(uintptr_t a) { return reinterpret_cast<void*>(samp::VA(a)); }
}

namespace filehooks {
// Functions of this file that are called through their original addresses.
namespace orig {
inline int IsVirtualHandle(void* handle) { return samp::Cdecl<int>(0x10061E10, handle); }
inline int FindFreeSlot() { return samp::Cdecl<int>(0x10061E30); }
inline int FindSlot(void* handle) { return samp::Cdecl<int>(0x10061E50, handle); }
inline uint32_t OpenVirtual(intptr_t index) { return samp::Cdecl<uint32_t>(0x10061E80, index); }
inline char* Basename(char* path) { return samp::Cdecl<char*>(0x10062220, path); }
inline char* StrLower(char* s) { return samp::Cdecl<char*>(0x100622E0, s); }
inline void CheckNameHash(const uint32_t* d) { samp::Cdecl<void>(0x10062310, d); }
inline void Sha1Buffer(const void* data, UINT_PTR len, uint32_t* out) { samp::Cdecl<void>(0x10062870, data, len, out); }
}

// 0x10061E10
int __cdecl IsVirtualHandle(uint32_t h) { return h >= 0xFF000001 && h < 0xFF000101 ? 1 : 0; }
// 0x10061E30
int __cdecl FindFreeSlot() {
    for (int i = 0; i < 50; ++i)
        if (!SlotUsed(i)) return i;
    return -1;
}
// 0x10061E50
int __cdecl FindSlot(uint32_t h) {
    for (int i = 0; i < 50; ++i)
        if (SlotUsed(i) == 1 && Slot(i)->handle == h) return i;
    return -1;
}
// 0x10061E80: take a slot for an archive file (index is the entry's node). Handles go up in steps of 2.
uint32_t __cdecl OpenVirtual(intptr_t index) {
    int i = orig::FindFreeSlot();
    if (i == -1) return 0;
    void* arc = G<void*>(0x1026E88C);
    SlotUsed(i) = 1;
    VirtualFile* s = Slot(i);
    s->handle = G<uint32_t>(0x10102338);
    G<uint32_t>(0x10102338) += 2;
    s->position = 0;
    s->size = VThis<uint32_t>(arc, 0x10, index);                        // GetFileSize
    s->cursor = s->data = VThis<uint8_t*>(G<void*>(0x1026E88C), 0x14, index);   // GetFileData
    return s->handle;
}
// 0x10061F00: ReadFile. At the end of the file sets ERROR_HANDLE_EOF; signals the OVERLAPPED event.
BOOL __stdcall ReadFileHook(HANDLE h, void* buf, DWORD n, DWORD* read, OVERLAPPED* ov) {
    HANDLE ev = nullptr;
    int i;
    if (orig::IsVirtualHandle(h) && (i = orig::FindSlot(h)) != -1) {
        VirtualFile* s = Slot(i);
        uint32_t size = s->size;
        if (ov) {
            s->position = ov->Offset;
            s->cursor = s->data + ov->Offset;
            ev = ov->hEvent;
        }
        uint32_t pos = s->position;
        if (pos >= size) {
            if (read) *read = 0;
            if (ev) SetEvent(ev);
            SetLastError(ERROR_HANDLE_EOF);
            return TRUE;
        }
        if (pos + n >= size) {
            uint32_t cnt = size - (pos + n) + n;
            std::memcpy(buf, s->cursor, cnt);
            s->cursor += cnt;
            s->position += cnt;
            if (read) *read = cnt;
            if (ev) SetEvent(ev);
            SetLastError(ERROR_HANDLE_EOF);
            return TRUE;
        }
        std::memcpy(buf, s->cursor, n);
        s->cursor += n;
        s->position += n;
        if (read) *read = n;
        if (ev) SetEvent(ev);
        return TRUE;
    }
    return G<ReadFileFn>(0x1012E21C)(h, buf, n, read, ov);
}
// 0x10062080 — GetFileSize.
DWORD __stdcall GetFileSizeHook(HANDLE h, DWORD* high) {
    int i;
    if (orig::IsVirtualHandle(h) && (i = orig::FindSlot(h)) != -1) {
        if (high) *high = 0;
        return Slot(i)->size;
    }
    return G<GetFileSizeFn>(0x1012E20C)(h, high);
}
// 0x100620D0: SetFilePointer (FILE_END jumps to the end and ignores the offset, same as in the original).
DWORD __stdcall SetFilePointerHook(HANDLE h, LONG dist, LONG* high, DWORD method) {
    int i;
    if (orig::IsVirtualHandle(h) && (i = orig::FindSlot(h)) != -1) {
        VirtualFile* s = Slot(i);
        if (method == FILE_BEGIN) {
            s->position = dist;
            s->cursor = s->data + dist;
        } else if (method == FILE_CURRENT) {
            s->position += dist;
            s->cursor = s->cursor + dist;
        } else if (method == FILE_END) {
            s->position = s->size;
            s->cursor = s->data + s->size;
        }
        return Slot(i)->position;
    }
    return G<SetFilePointerFn>(0x1012E210)(h, dist, high, method);
}
// 0x10062170 — CloseHandle.
BOOL __stdcall CloseHandleHook(HANDLE h) {
    int i;
    if (orig::IsVirtualHandle(h) && (i = orig::FindSlot(h)) != -1) {
        SlotUsed(i) = 0;
        return TRUE;
    }
    return G<CloseHandleFn>(0x1012E220)(h);
}
// 0x100621B0: GetFileType: a virtual file is FILE_TYPE_DISK.
DWORD __stdcall GetFileTypeHook(HANDLE h) {
    if (orig::IsVirtualHandle(h) && orig::FindSlot(h) != -1) return FILE_TYPE_DISK;
    return G<GetFileTypeFn>(0x1012E224)(h);
}
// 0x100621F0: ShowCursor: leaves the counter alone (0 for show, −1 for hide).
int __stdcall ShowCursorHook(BOOL show) { return show ? 0 : -1; }
// 0x10062200: hooks user32!ShowCursor (called from DllMain).
void __cdecl InstallShowCursorHook() {
    G<void*>(0x1012E228) = DetourFunction(DetourFindFunction(Str(0x100E98B0), Str(0x100E98BC)), Code(0x100621F0));
}
// 0x10062220: file name without the path (cuts a trailing space in place).
char* __cdecl Basename(char* path) {
    size_t n = std::strlen(path);
    if (path[n - 1] == ' ') path[std::strlen(path) - 1] = 0;
    char* p = path + std::strlen(path);
    while (p != path) {
        if (*p == '/' || *p == '\\') return p + 1;
        --p;
    }
    return path;
}
// 0x100622E0: lowercase in place (tolower from samp's CRT).
char* __cdecl StrLower(char* s) {
    for (char* p = s; *p; ++p) *p = static_cast<char>(samp::crt::ToLower(static_cast<int>(*p)));
    return s;
}
// 0x10062310: if the SHA1 of the name matches one of three known ones, bumps CGame's counter of suspicious files.
void __cdecl CheckNameHash(const uint32_t* d) {
    const uint32_t* tables[3] = {&G<uint32_t>(0x1010233C), &G<uint32_t>(0x10102350), &G<uint32_t>(0x10102364)};
    for (const uint32_t* k : tables) {
        if (d[0] == k[0] && d[1] == k[1] && d[2] == k[2] && d[3] == k[3] && d[4] == k[4])
            if (CGame* g = samp::pGame()) ++g->m_nUnk55;
    }
}
// 0x10062870: SHA1 of a buffer (Paul E. Jones' class); all zeros if the memory can't be read.
void __cdecl Sha1Buffer(const void* data, UINT_PTR len, uint32_t* out) {
    SHA1 sha;
    sha.Construct();
    std::memset(out, 0, 20);
    if (!IsBadReadPtr(data, len)) {
        sha.InputChars(static_cast<const char*>(data), static_cast<unsigned>(len));
        sha.Result(out);
    }
    sha.Destruct();
}
// 0x100623E0: CreateFileA: if the archive has a file with this name, returns a virtual handle.
HANDLE __stdcall CreateFileHook(const char* name, DWORD access, DWORD share, SECURITY_ATTRIBUTES* sa, DWORD disp,
                                DWORD flags, HANDLE tmpl) {
    void* arc = G<void*>(0x1026E88C);
    char* base = orig::Basename(const_cast<char*>(name));
    intptr_t index = VThis<intptr_t>(arc, 0x0C, base);                        // CArchiveFS::FindFileByName
    if (index == -1)
        return G<CreateFileFn>(0x1012E214)(
            name, access, share, sa, disp, flags, tmpl);
    uint32_t h = orig::OpenVirtual(index);
    char buf[0x104];
    std::strcpy(buf, orig::Basename(const_cast<char*>(name)));
    orig::StrLower(buf);
    uint32_t digest[5];
    orig::Sha1Buffer(buf, static_cast<UINT_PTR>(std::strlen(buf)), digest);
    orig::CheckNameHash(digest);
    return reinterpret_cast<HANDLE>(static_cast<uintptr_t>(h));
}
// 0x10062530: installs the kernel32 hooks (once) after clearing the slot table.
void __cdecl Install() {
    if (G<int>(0x1012E238)) return;
    std::memset(&G<uint8_t>(0x1012DE20), 0, 0xFA * 4);
    std::memset(&G<uint8_t>(0x1012DD58), 0, 0x32 * 4);
    const char* k32 = Str(0x100E9908);
    G<void*>(0x1012E214) = DetourFunction(DetourFindFunction(k32, Str(0x100E9918)), Code(0x100623E0));   // CreateFileA
    G<void*>(0x1012E21C) = DetourFunction(DetourFindFunction(k32, Str(0x100E98FC)), Code(0x10061F00));   // ReadFile
    G<void*>(0x1012E20C) = DetourFunction(DetourFindFunction(k32, Str(0x100E98F0)), Code(0x10062080));   // GetFileSize
    G<void*>(0x1012E210) = DetourFunction(DetourFindFunction(k32, Str(0x100E98E0)), Code(0x100620D0));   // SetFilePointer
    G<void*>(0x1012E220) = DetourFunction(DetourFindFunction(k32, Str(0x100E98D4)), Code(0x10062170));   // CloseHandle
    G<void*>(0x1012E224) = DetourFunction(DetourFindFunction(k32, Str(0x100E98C8)), Code(0x100621B0));   // GetFileType
    G<int>(0x1012E238) = 1;
}
// 0x10062620: removes the hooks (ShowCursor too).
void __cdecl Uninstall() {
    if (!G<int>(0x1012E238)) return;
    DetourRemove(G<void*>(0x1012E214), Code(0x100623E0));
    DetourRemove(G<void*>(0x1012E21C), Code(0x10061F00));
    DetourRemove(G<void*>(0x1012E20C), Code(0x10062080));
    DetourRemove(G<void*>(0x1012E210), Code(0x100620D0));
    DetourRemove(G<void*>(0x1012E220), Code(0x10062170));
    DetourRemove(G<void*>(0x1012E224), Code(0x100621B0));
    DetourRemove(G<void*>(0x1012E228), Code(0x100621F0));
    G<int>(0x1012E238) = 0;
}
} // namespace filehooks

void InjectFileHooks() {
    RH_FN("filehooks::IsVirtualHandle",       0x10061E10, &filehooks::IsVirtualHandle);
    RH_FN("filehooks::FindFreeSlot",          0x10061E30, &filehooks::FindFreeSlot);
    RH_FN("filehooks::FindSlot",              0x10061E50, &filehooks::FindSlot);
    RH_FN("filehooks::OpenVirtual",           0x10061E80, &filehooks::OpenVirtual);
    RH_FN("filehooks::ReadFileHook",          0x10061F00, &filehooks::ReadFileHook);
    RH_FN("filehooks::GetFileSizeHook",       0x10062080, &filehooks::GetFileSizeHook);
    RH_FN("filehooks::SetFilePointerHook",    0x100620D0, &filehooks::SetFilePointerHook);
    RH_FN("filehooks::CloseHandleHook",       0x10062170, &filehooks::CloseHandleHook);
    RH_FN("filehooks::GetFileTypeHook",       0x100621B0, &filehooks::GetFileTypeHook);
    RH_FN("filehooks::ShowCursorHook",        0x100621F0, &filehooks::ShowCursorHook);
    RH_FN("filehooks::InstallShowCursorHook", 0x10062200, &filehooks::InstallShowCursorHook);
    RH_FN("filehooks::Basename",              0x10062220, &filehooks::Basename);
    RH_FN("filehooks::StrLower",              0x100622E0, &filehooks::StrLower);
    RH_FN("filehooks::CheckNameHash",         0x10062310, &filehooks::CheckNameHash);
    RH_FN("filehooks::CreateFileHook",        0x100623E0, &filehooks::CreateFileHook);
    RH_FN("filehooks::Install",               0x10062530, &filehooks::Install);
    RH_FN("filehooks::Uninstall",             0x10062620, &filehooks::Uninstall);
    RH_FN("filehooks::Sha1Buffer",            0x10062870, &filehooks::Sha1Buffer);
}
