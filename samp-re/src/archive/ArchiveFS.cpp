// The samp.saa archive (samp.dll 0x10060300–0x10060580, 0x10063C80–0x10065490). DllMain opens it
// (in bin/samp.dll that call is NOPed out, see main/SampInit.cpp). GTA's files are served through FindFile/GetData (archive/FileHooks).
//   Streams: CAbstractStream 0x100E99E4, CFileStream 0x100E9A24 (FILE* from samp's CRT), CMemoryStream 0x100E9A04.
//   CArchiveFS 0x100E9A50 (base class CArchiveSAA2 0x100E970C, the old "SAA2" format; its methods are overridden):
//     +0x13 is open, +0x14 stream, +0x18 index is loaded, +0x19 header (0xF8 bytes; +0x111 version ^ +0x115),
//     +0x119 half of the header size (0x78), +0x11D entries of 8 bytes, +0x91D tree root (16-byte nodes),
//     +0x92D mask (0 if the signature is wrong), +0x931 number of entries (0x100).
//   Index: the last 0x80 bytes of the file are an RSA signature over a SHA1 (CryptoAPI, container "SAMP"); entries use XTEA.
//   SHA1 0x10063360–0x10063BB0 is Paul E. Jones' class (sha1.cpp), see archive/Sha1.cpp.
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename R = long, typename... A> inline R VThis(void* obj, size_t off, A... a) {
    return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(obj))[off / 4](obj, a...);
}
// samp.dll's CRT (FILE* and the heap have to be its own).
namespace crt {
inline void* fopen(const char* p, const char* m) { return samp::Cdecl<void*>(0x100C8789, p, m); }
inline int fclose(void* f) { return samp::Cdecl<int>(0x100C8698, f); }
inline size_t fread(void* b, size_t s, size_t n, void* f) { return samp::Cdecl<size_t>(0x100C8CC2, b, s, n, f); }
inline size_t fwrite(const void* b, size_t s, size_t n, void* f) { return samp::Cdecl<size_t>(0x100C82B2, b, s, n, f); }
inline int fseek(void* f, long o, int w) { return samp::Cdecl<int>(0x100C8FBF, f, o, w); }
inline long ftell(void* f) { return samp::Cdecl<long>(0x100C8EEF, f); }
inline void* malloc(size_t n) { return samp::Cdecl<void*>(0x100C73F4, n); }
inline void free(void* p) { samp::Cdecl<void>(0x100C7275, p); }
inline char* strlwr(char* s) { return samp::Cdecl<char*>(0x100C9A88, s); }
inline int stricmp(const char* a, const char* b) { return samp::Cdecl<int>(0x100C87B2, a, b); }
}
// How constants are obfuscated: ((v ^ 0x3D3E7) << 13) | ((v ^ 0xC107FFFF) >> 19).
inline uint32_t Deobf13(uint32_t v) { return ((v ^ 0x3D3E7) << 13) | ((v ^ 0xC107FFFFu) >> 19); }
inline uint32_t Rounds() { return G<uint32_t>(0x10102798); }   // read on every iteration, same as in the original
inline uint32_t RoundUp800(uint32_t n) { return (n & 0x7FF) ? n + (0x800 - (n & 0x7FF)) : n; }
}

// ---------------------------------------------------------------- streams
struct CAbstractStream {
    CAbstractStream* CAbstractStream_Construct() { F<uintptr_t>(this, 0) = samp::VA(0x100E99E4); return this; }   // 0x10063C80
    void CAbstractStream_Destruct() { F<uintptr_t>(this, 0) = samp::VA(0x100E99E4); }                               // 0x10063C90
    CAbstractStream* CAbstractStream_ScalarDelete(uint8_t flags) {                                                  // 0x10063CF0
        F<uintptr_t>(this, 0) = samp::VA(0x100E99E4);
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
    size_t CAbstractStream_ReadElems(void* buf, size_t size, size_t count) { return VThis<size_t>(this, 0x08, buf, size * count); }          // 0x10063CA0
    size_t CAbstractStream_WriteElems(const void* buf, size_t size, size_t count) { return VThis<size_t>(this, 0x10, buf, size * count); }   // 0x10063CC0
    int CAbstractStream_SeekSet(long pos) { return VThis<int>(this, 0x18, pos, 0); }                                                         // 0x10063CE0
};
// CFileStream: +4 FILE*.
struct CFileStream {
    // 0x10063D10: open. access: 0 "r", 1 "w", 2 "r+", 3 "a"; type: 0 text, 1 binary.
    bool CFileStream_Open(const char* path, int type, int access) {
        if (F<void*>(this, 4)) VThis<void>(this, 0x28);   // Close
        char mode[4] = {};
        int n = 0;
        switch (access) {
        case 0: mode[0] = 'r'; n = 1; break;
        case 1: mode[0] = 'w'; n = 1; break;
        case 2: mode[0] = 'r'; mode[1] = '+'; n = 2; break;
        case 3: mode[0] = 'a'; n = 1; break;
        default: break;
        }
        if (type == 0) mode[n] = 't';
        else if (type == 1) mode[n] = 'b';
        F<void*>(this, 4) = crt::fopen(path, mode);
        return F<void*>(this, 4) != nullptr;
    }
    CFileStream* CFileStream_Construct(const char* path, int type, int access) {   // 0x10064A00
        F<void*>(this, 4) = nullptr;
        F<uintptr_t>(this, 0) = samp::VA(0x100E9A24);
        samp::Thiscall<bool>(0x10063D10, this, path, type, access);   // CFileStream::Open
        return this;
    }
    bool CFileStream_IsOpen() { return F<void*>(this, 4) != nullptr; }                                                   // 0x10064A60
    void CFileStream_Close() {                                                                                           // 0x10064A70
        if (F<void*>(this, 4)) {
            crt::fclose(F<void*>(this, 4));
            F<void*>(this, 4) = nullptr;
        }
    }
    size_t CFileStream_Read(void* buf, size_t len) { return crt::fread(buf, 1, len, F<void*>(this, 4)); }                // 0x10064A90
    size_t CFileStream_ReadElems(void* buf, size_t s, size_t n) { return crt::fread(buf, s, n, F<void*>(this, 4)); }     // 0x10064AB0
    size_t CFileStream_Write(const void* buf, size_t len) { return crt::fwrite(buf, 1, len, F<void*>(this, 4)); }        // 0x10064AD0
    size_t CFileStream_WriteElems(const void* b, size_t s, size_t n) { return crt::fwrite(b, s, n, F<void*>(this, 4)); } // 0x10064AF0
    int CFileStream_Seek(long off, int origin) { return crt::fseek(F<void*>(this, 4), off, origin); }                    // 0x10064B10
    long CFileStream_Tell() { return crt::ftell(F<void*>(this, 4)); }                                                    // 0x10064B30
    void CFileStream_Destruct() {                                                                                        // 0x10064B60
        F<uintptr_t>(this, 0) = samp::VA(0x100E9A24);
        if (F<void*>(this, 4)) {
            crt::fclose(F<void*>(this, 4));
            F<void*>(this, 4) = nullptr;
        }
        F<uintptr_t>(this, 0) = samp::VA(0x100E99E4);
    }
    CFileStream* CFileStream_ScalarDelete(uint8_t flags) {                                                               // 0x10064B40
        samp::Thiscall<void>(0x10064B60, this);   // ~CFileStream
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
};
// CMemoryStream: +4 data, +8 position, +0xC size, +0x10 owns its copy.
struct CMemoryStream {
    CMemoryStream* CMemoryStream_Construct(const void* data, size_t size, uint8_t copy) {   // 0x10063DC0
        F<uintptr_t>(this, 0) = samp::VA(0x100E9A04);
        F<uint8_t>(this, 0x10) = copy;
        F<size_t>(this, 8) = 0;
        F<size_t>(this, 0xC) = size;
        if (copy) {
            void* p = crt::malloc(size);
            F<void*>(this, 4) = p;
            std::memcpy(p, data, size);
        } else {
            F<const void*>(this, 4) = data;
        }
        return this;
    }
    size_t CMemoryStream_Read(void* buf, size_t len) {   // 0x10063E20
        size_t pos = F<size_t>(this, 8), size = F<size_t>(this, 0xC);
        if (pos + len > size) len = size - pos;
        std::memcpy(buf, F<uint8_t*>(this, 4) + pos, len);
        F<size_t>(this, 8) += len;
        return len;
    }
    size_t CMemoryStream_Write(const void* buf, size_t len) {   // 0x10063E70
        size_t pos = F<size_t>(this, 8), size = F<size_t>(this, 0xC);
        if (pos + len > size) len = size - pos;
        std::memcpy(F<uint8_t*>(this, 4) + pos, buf, len);
        F<size_t>(this, 8) += len;
        return len;
    }
    int CMemoryStream_Seek(long off, int origin) {   // 0x10063EC0 (the position never goes past the end)
        switch (origin) {
        case 0: F<size_t>(this, 8) = off; break;
        case 1: F<size_t>(this, 8) = F<size_t>(this, 8) + off; break;
        case 2: F<size_t>(this, 8) = F<size_t>(this, 0xC) + off; break;
        default: break;
        }
        if (F<size_t>(this, 8) > F<size_t>(this, 0xC)) F<size_t>(this, 8) = F<size_t>(this, 0xC);
        return static_cast<int>(F<size_t>(this, 0xC));
    }
    long CMemoryStream_Tell() { return static_cast<long>(F<size_t>(this, 8)); }   // 0x10063F00
    void CMemoryStream_Destruct() {                                               // 0x10063F30
        F<uintptr_t>(this, 0) = samp::VA(0x100E9A04);
        if (F<uint8_t>(this, 0x10) && F<void*>(this, 4)) crt::free(F<void*>(this, 4));
        F<uintptr_t>(this, 0) = samp::VA(0x100E99E4);
    }
    CMemoryStream* CMemoryStream_ScalarDelete(uint8_t flags) {   // 0x10063F10
        samp::Thiscall<void>(0x10063F30, this);   // ~CMemoryStream
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
};

// ---------------------------------------------------------------- header (separate copies of inlined code)
struct CArchiveHeader {   // +0 0xF8 bytes, +0xF8 version, +0xFC version key, +0x100 half size
    CArchiveHeader* CArchiveHeader_Construct() { F<uint32_t>(this, 0x100) = 0x78; return this; }                // 0x10063F60
    uint32_t CArchiveHeader_GetSize() { return F<uint32_t>(this, 0x100) * 2 + 0x10; }                            // 0x10063F70
    int CArchiveHeader_IsValid() {                                                                               // 0x10063F80
        uint32_t v = F<uint32_t>(this, 0xF8);
        return (v & 0xFFFFF) == 0x83433 && (v & 0x700000) == 0x200000 ? 1 : 0;
    }
    void CArchiveHeader_Decode() { F<uint32_t>(this, 0xF8) ^= F<uint32_t>(this, 0xFC); }                         // 0x10063FB0
    void CArchiveHeader_Read(void* stream) {                                                                     // 0x10063FD0
        VThis<size_t>(stream, 0x08, this, F<uint32_t>(this, 0x100) * 2 + 8);
        VThis<size_t>(stream, 0x08, &F<uint8_t>(this, 0xF8), 8);
    }
};

// ---------------------------------------------------------------- entry tree (node: +0 entry, +4 less, +8 greater, +0xC data)
struct CEntryNode {
    CEntryNode* CEntryNode_Construct() { std::memset(this, 0, 16); return this; }                           // 0x10064000
    CEntryNode* CEntryNode_ConstructWith(uint32_t* entry) {                                                 // 0x10064010
        F<uint32_t*>(this, 0) = entry;
        F<void*>(this, 4) = F<void*>(this, 8) = F<void*>(this, 0xC) = nullptr;
        return this;
    }
    // 0x10064030: insert by the entry's first word (the key is a hash of the name).
    void CEntryNode_Insert(uint32_t* entry) {
        CEntryNode* n = this;
        if (!F<uint32_t*>(n, 0)) {
            F<uint32_t*>(n, 0) = entry;
            return;
        }
        for (;;) {
            size_t side = entry[0] < F<uint32_t*>(n, 0)[0] ? 4 : 8;
            CEntryNode* child = F<CEntryNode*>(n, side);
            if (!child) {
                void* mem = samp::crt::New(16);
                CEntryNode* c = nullptr;
                if (mem) {
                    c = static_cast<CEntryNode*>(mem);
                    F<void*>(c, 4) = F<void*>(c, 8) = F<void*>(c, 0xC) = nullptr;
                    F<uint32_t*>(c, 0) = entry;
                }
                F<CEntryNode*>(n, side) = c;
                return;
            }
            n = child;
            if (!F<uint32_t*>(n, 0)) {
                F<uint32_t*>(n, 0) = entry;
                return;
            }
        }
    }
    // 0x100640C0: find a node by key.
    CEntryNode* CEntryNode_Find(uint32_t key) {
        CEntryNode* n = this;
        for (;;) {
            uint32_t k = F<uint32_t*>(n, 0)[0];
            if (key == k) return n;
            n = key < k ? F<CEntryNode*>(n, 4) : F<CEntryNode*>(n, 8);
            if (!n) return nullptr;
        }
    }
    // 0x10064B90: free the subtrees and the data.
    void CEntryNode_Destruct() {
        if (CEntryNode* l = F<CEntryNode*>(this, 4)) {
            samp::Thiscall<void>(0x10064B90, l);
            samp::crt::Delete(l);
        }
        if (CEntryNode* r = F<CEntryNode*>(this, 8)) {
            samp::Thiscall<void>(0x10064B90, r);
            samp::crt::Delete(r);
        }
        if (void* d = F<void*>(this, 0xC)) samp::crt::Delete(d);
    }
    CEntryNode* CEntryNode_ScalarDelete(uint8_t flags) {   // 0x100640F0
        samp::Thiscall<void>(0x10064B90, this);
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
};

// ---------------------------------------------------------------- CryptoAPI (advapi32 functions, their names XORed with 0x55)
namespace archive {
// 0x10064F00: address of an advapi32 function (the name buffer has no terminating null and is never freed, same as in the original).
void* __cdecl ResolveCryptFn(const char* encoded) {
    char* lib = static_cast<char*>(samp::crt::New(9));
    std::memcpy(lib, "advapi32", 9);
    size_t n = std::strlen(encoded);
    char* name = static_cast<char*>(samp::crt::New(n));
    for (size_t i = 0; i < n; ++i) name[i] = static_cast<char>(encoded[i] ^ 0x55);
    return reinterpret_cast<void*>(GetProcAddress(GetModuleHandleA(lib), name));
}
}
// Lazy thunks 0x10064F80…0x100650D0: the address is cached in samp's data, then a tail jump (arguments stay on the stack).
void* g_cryptCache[8];
const char* g_cryptName[8];
namespace crypt {
// 0x10064F80
__declspec(naked) void AcquireContext() {
    __asm {
        mov eax, dword ptr [g_cryptCache + 0 * 4]
        cmp dword ptr [eax], 0
        jne done
        push dword ptr [g_cryptName + 0 * 4]
        call archive::ResolveCryptFn   ; 0x10064F00
        add esp, 4
        mov ecx, dword ptr [g_cryptCache + 0 * 4]
        mov dword ptr [ecx], eax
    done:
        mov eax, dword ptr [g_cryptCache + 0 * 4]
        mov eax, dword ptr [eax]
        jmp eax
    }
}
// 0x10064FB0
__declspec(naked) void ReleaseContext() {
    __asm {
        mov eax, dword ptr [g_cryptCache + 1 * 4]
        cmp dword ptr [eax], 0
        jne done
        push dword ptr [g_cryptName + 1 * 4]
        call archive::ResolveCryptFn   ; 0x10064F00
        add esp, 4
        mov ecx, dword ptr [g_cryptCache + 1 * 4]
        mov dword ptr [ecx], eax
    done:
        mov eax, dword ptr [g_cryptCache + 1 * 4]
        mov eax, dword ptr [eax]
        jmp eax
    }
}
// 0x10064FE0
__declspec(naked) void CreateHash() {
    __asm {
        mov eax, dword ptr [g_cryptCache + 2 * 4]
        cmp dword ptr [eax], 0
        jne done
        push dword ptr [g_cryptName + 2 * 4]
        call archive::ResolveCryptFn   ; 0x10064F00
        add esp, 4
        mov ecx, dword ptr [g_cryptCache + 2 * 4]
        mov dword ptr [ecx], eax
    done:
        mov eax, dword ptr [g_cryptCache + 2 * 4]
        mov eax, dword ptr [eax]
        jmp eax
    }
}
// 0x10065010
__declspec(naked) void DestroyHash() {
    __asm {
        mov eax, dword ptr [g_cryptCache + 3 * 4]
        cmp dword ptr [eax], 0
        jne done
        push dword ptr [g_cryptName + 3 * 4]
        call archive::ResolveCryptFn   ; 0x10064F00
        add esp, 4
        mov ecx, dword ptr [g_cryptCache + 3 * 4]
        mov dword ptr [ecx], eax
    done:
        mov eax, dword ptr [g_cryptCache + 3 * 4]
        mov eax, dword ptr [eax]
        jmp eax
    }
}
// 0x10065040
__declspec(naked) void HashData() {
    __asm {
        mov eax, dword ptr [g_cryptCache + 4 * 4]
        cmp dword ptr [eax], 0
        jne done
        push dword ptr [g_cryptName + 4 * 4]
        call archive::ResolveCryptFn   ; 0x10064F00
        add esp, 4
        mov ecx, dword ptr [g_cryptCache + 4 * 4]
        mov dword ptr [ecx], eax
    done:
        mov eax, dword ptr [g_cryptCache + 4 * 4]
        mov eax, dword ptr [eax]
        jmp eax
    }
}
// 0x10065070
__declspec(naked) void DestroyKey() {
    __asm {
        mov eax, dword ptr [g_cryptCache + 5 * 4]
        cmp dword ptr [eax], 0
        jne done
        push dword ptr [g_cryptName + 5 * 4]
        call archive::ResolveCryptFn   ; 0x10064F00
        add esp, 4
        mov ecx, dword ptr [g_cryptCache + 5 * 4]
        mov dword ptr [ecx], eax
    done:
        mov eax, dword ptr [g_cryptCache + 5 * 4]
        mov eax, dword ptr [eax]
        jmp eax
    }
}
// 0x100650A0
__declspec(naked) void ImportKey() {
    __asm {
        mov eax, dword ptr [g_cryptCache + 6 * 4]
        cmp dword ptr [eax], 0
        jne done
        push dword ptr [g_cryptName + 6 * 4]
        call archive::ResolveCryptFn   ; 0x10064F00
        add esp, 4
        mov ecx, dword ptr [g_cryptCache + 6 * 4]
        mov dword ptr [ecx], eax
    done:
        mov eax, dword ptr [g_cryptCache + 6 * 4]
        mov eax, dword ptr [eax]
        jmp eax
    }
}
// 0x100650D0
__declspec(naked) void VerifySignature() {
    __asm {
        mov eax, dword ptr [g_cryptCache + 7 * 4]
        cmp dword ptr [eax], 0
        jne done
        push dword ptr [g_cryptName + 7 * 4]
        call archive::ResolveCryptFn   ; 0x10064F00
        add esp, 4
        mov ecx, dword ptr [g_cryptCache + 7 * 4]
        mov dword ptr [ecx], eax
    done:
        mov eax, dword ptr [g_cryptCache + 7 * 4]
        mov eax, dword ptr [eax]
        jmp eax
    }
}
}

// CCryptoContext (+0 HCRYPTPROV). 0x1012E23C counts live contexts; the last one deletes the key container.
struct CCryptoContext {
    CCryptoContext* CCryptoContext_Construct() {   // 0x10064E40 (without a provider it throws the original's C++ exception, type 0x100FB700)
        const char* cont = G<const char*>(0x10102780);
        if (!samp::Stdcall<BOOL>(0x10064F80, this, cont, G<const char*>(0x1012E240), G<DWORD>(0x1010277C), 0) &&
            !samp::Stdcall<BOOL>(0x10064F80, this, G<const char*>(0x10102780), G<const char*>(0x1012E240), G<DWORD>(0x1010277C), 8)) {   // CRYPT_NEWKEYSET
            int err = 1;
            samp::Stdcall<void>(0x100C7E05, &err, reinterpret_cast<void*>(samp::VA(0x100FB700)));   // _CxxThrowException
        }
        ++G<int>(0x1012E23C);
        return this;
    }
    void CCryptoContext_Destruct() {   // 0x10064EB0
        samp::Stdcall<BOOL>(0x10064FB0, F<uintptr_t>(this, 0), 0u);   // CryptReleaseContext
        if (--G<int>(0x1012E23C) == 0)
            samp::Stdcall<BOOL>(0x10064F80, this, G<const char*>(0x10102780), G<const char*>(0x1012E240), G<DWORD>(0x1010277C), 0x10);   // CRYPT_DELETEKEYSET
    }
    uintptr_t CCryptoContext_GetProvider() { return F<uintptr_t>(this, 0); }   // 0x10064EF0
};
// CHasher (+0 HCRYPTHASH, +4 context), algorithm 0x10102790 (CALG_SHA1).
struct CHasher {
    CHasher* CHasher_Construct(CCryptoContext* ctx) {   // 0x10065100
        F<CCryptoContext*>(this, 4) = ctx;
        samp::Stdcall<BOOL>(0x10064FE0, samp::Thiscall<uintptr_t>(0x10064EF0, ctx), G<DWORD>(0x10102790), 0u, 0u, this);
        return this;
    }
    void CHasher_Destruct() { samp::Stdcall<BOOL>(0x10065010, F<uintptr_t>(this, 0)); }                                   // 0x10065130
    void CHasher_AddData(size_t len, const void* data) { samp::Stdcall<BOOL>(0x10065040, F<uintptr_t>(this, 0), data, len, 0u); }   // 0x10065140
    uintptr_t CHasher_GetHandle() { return F<uintptr_t>(this, 0); }                                                       // 0x10065160
};
// CKey (+0 HCRYPTKEY, +4 context).
struct CKey {
    CKey* CKey_Construct(CCryptoContext* ctx) {   // 0x10065170
        F<CCryptoContext*>(this, 4) = ctx;
        F<uintptr_t>(this, 0) = 0;
        return this;
    }
    void CKey_Release() {   // 0x10065190
        samp::Stdcall<BOOL>(0x10065070, F<uintptr_t>(this, 0));
        F<uintptr_t>(this, 0) = 0;
    }
    // 0x100651B0: import a public key (the blob is XOR-decoded first if xorKey is set).
    void CKey_Import(size_t len, const uint8_t* data, uint8_t xorKey) {
        const uint8_t* blob = data;
        uint8_t* tmp = nullptr;
        if (xorKey) {
            tmp = static_cast<uint8_t*>(samp::crt::New(len));
            for (size_t i = 0; i < len; ++i) tmp[i] = static_cast<uint8_t>(data[i] ^ xorKey);
            blob = tmp;
        }
        samp::Stdcall<BOOL>(0x100650A0, samp::Thiscall<uintptr_t>(0x10064EF0, F<CCryptoContext*>(this, 4)), blob, len, 0u, 0u, this);
        if (xorKey) samp::crt::Delete(tmp);
    }
    uintptr_t CKey_GetHandle() { return F<uintptr_t>(this, 0); }   // 0x10065230
    void CKey_Destruct() {                                         // 0x10065240
        if (F<uintptr_t>(this, 0)) samp::Thiscall<void>(0x10065190, this);
    }
};
// CSignature (+0 data, +4 length).
struct CSignature {
    CSignature* CSignature_Construct() { F<void*>(this, 4) = nullptr; F<void*>(this, 0) = nullptr; return this; }   // 0x10065250
    void CSignature_Destruct() { if (F<void*>(this, 0)) samp::crt::Delete(F<void*>(this, 0)); }                       // 0x10065260
    void CSignature_Set(size_t len, const void* data) {                                                             // 0x10065270
        if (F<void*>(this, 0)) samp::crt::Delete(F<void*>(this, 0));
        F<size_t>(this, 4) = len;
        F<void*>(this, 0) = samp::crt::New(len);
        std::memcpy(F<void*>(this, 0), data, F<size_t>(this, 4));
    }
    BOOL CSignature_Verify(CHasher* h, CKey* k) {   // 0x100652C0 (CRYPT_NOHASHOID)
        uintptr_t hh = samp::Thiscall<uintptr_t>(0x10065160, h);
        uintptr_t hk = samp::Thiscall<uintptr_t>(0x10065230, k);
        return samp::Stdcall<BOOL>(0x100650D0, hh, F<void*>(this, 0), F<size_t>(this, 4), hk, nullptr, 1u);
    }
};
// CXTEA: +0 key (4 words). Rounds 0x10102798, delta 0x1010279C (decoded once), sum 0x1012E268.
struct CXTEA {
    CXTEA* CXTEA_Construct() {   // 0x100652F0
        if (!G<int>(0x1012E26C)) {
            uint32_t d = Deobf13(G<uint32_t>(0x1010279C));
            G<uint32_t>(0x1010279C) = d;
            G<uint32_t>(0x1012E268) = G<uint32_t>(0x10102798) * d;
            G<int>(0x1012E26C) = 1;
        }
        return this;
    }
    void Destruct() {}   // 0x10065340
    void CXTEA_SetKey(const uint8_t* key, uint8_t xorKey) {   // 0x10065350
        std::memcpy(this, key, 16);
        if (xorKey)
            for (int i = 0; i < 16; ++i) F<uint8_t>(this, i) ^= xorKey;
    }
    // 0x10065390: XTEA-decrypts a block, then key ^= the encrypted block (y into words 0 and 2, z into 1 and 3).
    void CXTEA_DecryptBlock(uint32_t* v0, uint32_t* v1) {
        uint32_t* k = reinterpret_cast<uint32_t*>(this);
        uint32_t sum = G<uint32_t>(0x1012E268);
        uint32_t y0 = *v0, z0 = *v1;
        for (uint32_t i = 0; i < Rounds(); ++i) {
            uint32_t y = *v0;
            *v1 -= (((y >> 5) ^ (y << 4)) + y) ^ (k[(sum >> 11) & 3] + sum);
            sum -= G<uint32_t>(0x1010279C);
            uint32_t z = *v1;
            *v0 -= (((z >> 5) ^ (z << 4)) + z) ^ (k[sum & 3] + sum);
        }
        k[1] ^= z0;
        k[2] ^= y0;
        k[0] ^= y0;
        k[3] ^= z0;
    }
    void CXTEA_Decrypt(size_t len, uint8_t* data) {   // 0x10065450
        size_t words = len >> 2;
        if (!words) return;
        for (size_t n = ((words - 1) >> 1) + 1; n; --n, data += 8)
            samp::Thiscall<void>(0x10065390, this, data, data + 4);
    }
};

// ---------------------------------------------------------------- base class: the "SAA2" format (CArchiveFS overrides its methods)
// +4 is loaded, +5 number of entries, +9 key, +0xB entries of 0x26 bytes (+8 name, +0x20 size), +0xF data[].
struct CArchiveSAA2 {
    CArchiveSAA2* CArchiveSAA2_Construct() {   // 0x10060300
        F<uintptr_t>(this, 0) = samp::VA(0x100E970C);
        F<uint8_t>(this, 4) = 0;
        F<uint32_t>(this, 5) = 0;
        F<void*>(this, 0xB) = nullptr;
        F<void*>(this, 0xF) = nullptr;
        return this;
    }
    void CArchiveSAA2_Unload() {   // 0x10060320
        if (!F<uint8_t>(this, 4)) return;
        if (F<void*>(this, 0xB)) crt::free(F<void*>(this, 0xB));
        for (uint32_t i = 0; i < F<uint32_t>(this, 5); ++i) {
            void** data = F<void**>(this, 0xF);
            if (data[i]) crt::free(data);   // the original frees the array itself instead of the element
        }
        if (F<void*>(this, 0xF)) crt::free(F<void*>(this, 0xF));
        F<uint32_t>(this, 5) = 0;
        F<uint8_t>(this, 4) = 0;
    }
    int CArchiveSAA2_FindFile(const char* name) {   // 0x10060380
        if (!F<uint8_t>(this, 4)) return -1;
        for (uint32_t i = 0; i < F<uint32_t>(this, 5); ++i)
            if (!crt::stricmp(F<char*>(this, 0xB) + i * 0x26 + 8, name)) return static_cast<int>(i);
        return -1;
    }
    uint32_t CArchiveSAA2_GetFileSize(int i) {   // 0x100603E0
        if (!F<uint8_t>(this, 4) || i == -1 || static_cast<uint32_t>(i) >= F<uint32_t>(this, 5)) return 0;
        return F<uint32_t>(F<uint8_t*>(this, 0xB) + i * 0x26, 0x20);
    }
    void* CArchiveSAA2_GetFileData(int i) {   // 0x10060410
        if (!F<uint8_t>(this, 4) || i == -1 || static_cast<uint32_t>(i) >= F<uint32_t>(this, 5)) return nullptr;
        return F<void**>(this, 0xF)[i];
    }
    // 0x10060440: stream cipher for the table: c ^= key>>8, key = 0x664A − (c + key) × 0x29D7 (16 bits).
    void CArchiveSAA2_Decrypt(uint8_t* data, uint32_t len, uint32_t key) {
        uint32_t k = key ^ 0x92F9;
        for (uint32_t i = 0; i < len; ++i) {
            uint8_t c = data[i];
            data[i] = static_cast<uint8_t>(c ^ (k >> 8));
            k = 0x664A - (static_cast<uint16_t>(c) + k) * 0x29D7;
        }
    }
    void CArchiveSAA2_Destruct() {   // 0x10060490
        F<uintptr_t>(this, 0) = samp::VA(0x100E970C);
        if (F<uint8_t>(this, 4)) samp::Thiscall<void>(0x10060320, this);
    }
    // 0x100604B0: load an "SAA2" table (the file data itself isn't read).
    bool CArchiveSAA2_Load(const char* path) {
        if (F<uint8_t>(this, 4)) VThis<void>(this, 0x08);   // Unload
        void* f = crt::fopen(path, reinterpret_cast<const char*>(samp::VA(0x100E6D8C)));   // "rb"
        if (!f) return F<uint8_t>(this, 4) != 0;
        struct { uint32_t magic; uint32_t count; uint16_t key; } hdr;
        crt::fread(&hdr, 10, 1, f);
        if (hdr.magic != 0x32414153) {   // "SAA2"
            crt::fclose(f);
            return false;
        }
        F<uint32_t>(this, 5) = hdr.count;
        F<uint16_t>(this, 9) = hdr.key;
        void* table = crt::malloc(hdr.count * 0x26);
        F<void*>(this, 0xB) = table;
        crt::fread(table, 1, F<uint32_t>(this, 5) * 0x26, f);
        samp::Thiscall<void>(0x10060440, this, F<void*>(this, 0xB), F<uint32_t>(this, 5) * 0x26,
                             static_cast<uint32_t>(F<uint16_t>(this, 9)));
        F<uint32_t>(this, 5) = 0;
        crt::fclose(f);
        F<uint8_t>(this, 4) = 1;
        return F<uint8_t>(this, 4) != 0;
    }
    CArchiveSAA2* CArchiveSAA2_ScalarDelete(uint8_t flags) {   // 0x10060580
        F<uintptr_t>(this, 0) = samp::VA(0x100E970C);
        if (F<uint8_t>(this, 4)) samp::Thiscall<void>(0x10060320, this);
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
};

// ---------------------------------------------------------------- CArchiveFS
struct CArchiveFS {
    CArchiveFS* CArchiveFS_Construct() {   // 0x10064BE0
        samp::Thiscall<void*>(0x10060300, this);
        F<uintptr_t>(this, 0) = samp::VA(0x100E9A50);
        F<uint32_t>(this, 0x119) = 0x78;
        F<void*>(this, 0x91D) = F<void*>(this, 0x921) = F<void*>(this, 0x925) = F<void*>(this, 0x929) = nullptr;
        F<uint8_t>(this, 0x13) = 0;
        F<uint8_t>(this, 0x18) = 0;
        F<uint32_t>(this, 0x931) = 0x100;
        return this;
    }
    CArchiveFS* CArchiveFS_ConstructEx(uint32_t count, uint32_t halfHeader) {   // 0x10064C30
        samp::Thiscall<void*>(0x10060300, this);
        F<uintptr_t>(this, 0) = samp::VA(0x100E9A50);
        F<uint32_t>(this, 0x119) = 0x78;
        F<void*>(this, 0x91D) = F<void*>(this, 0x921) = F<void*>(this, 0x925) = F<void*>(this, 0x929) = nullptr;
        F<uint8_t>(this, 0x13) = 0;
        F<uint8_t>(this, 0x18) = 0;
        F<uint32_t>(this, 0x931) = count;
        F<uint32_t>(this, 0x119) = halfHeader;
        return this;
    }
    void CArchiveFS_Destruct() {   // 0x10064C90
        F<uintptr_t>(this, 0) = samp::VA(0x100E9A50);
        for (size_t off : {size_t(0x921), size_t(0x925)}) {
            if (void* n = F<void*>(this, off)) {
                samp::Thiscall<void>(0x10064B90, n);   // CEntryNode::Destruct
                samp::crt::Delete(n);
            }
        }
        if (void* d = F<void*>(this, 0x929)) samp::crt::Delete(d);
        samp::Thiscall<void>(0x10060490, this);   // ~CArchiveSAA2
    }
    CArchiveFS* CArchiveFS_ScalarDelete(uint8_t flags) {   // 0x10064E20
        samp::Thiscall<void>(0x10064C90, this);
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
    // Common to Open and OpenMemory: the header, version 0x2?83433.
    bool ReadHeader(void* stream) {
        F<void*>(this, 0x14) = stream;
        uint8_t* hdr = &F<uint8_t>(this, 0x19);
        VThis<size_t>(stream, 0x08, hdr, F<uint32_t>(this, 0x119) * 2 + 8);
        VThis<size_t>(stream, 0x08, hdr + 0xF8, 8);
        F<uint32_t>(hdr, 0xF8) ^= F<uint32_t>(hdr, 0xFC);
        F<uint8_t>(this, 0x13) = 1;
        uint32_t v = F<uint32_t>(hdr, 0xF8);
        if ((v & 0xFFFFF) == 0x83433 && (v & 0x700000) == 0x200000) return true;
        VThis<void>(this, 0x08);   // Unload
        return false;
    }
    // 0x10064D30: open a file.
    bool CArchiveFS_Open(const char* path) {
        if (F<uint8_t>(this, 0x13)) VThis<void>(this, 0x08);
        void* mem = samp::crt::New(8);
        void* s = mem ? samp::Thiscall<void*>(0x10064A00, mem, path, 1, 0) : nullptr;   // CFileStream(path, binary, read)
        return ReadHeader(s);
    }
    // 0x100645C0: open from memory (copies the data).
    bool CArchiveFS_OpenMemory(const void* data, size_t size) {
        if (F<uint8_t>(this, 0x13)) VThis<void>(this, 0x08);
        void* mem = samp::crt::New(0x11);
        void* s = nullptr;
        if (mem) {
            F<uintptr_t>(mem, 0) = samp::VA(0x100E9A04);
            F<uint8_t>(mem, 0x10) = 1;
            F<size_t>(mem, 8) = 0;
            F<size_t>(mem, 0xC) = size;
            void* copy = crt::malloc(size);
            F<void*>(mem, 4) = copy;
            std::memcpy(copy, data, size);
            s = mem;
        }
        return ReadHeader(s);
    }
    void CArchiveFS_Unload() {   // 0x100646A0
        if (!F<uint8_t>(this, 0x13)) return;
        if (void* s = F<void*>(this, 0x14)) VThis<void*>(s, 0x00, 1);   // scalar deleting dtor
        F<void*>(this, 0x14) = nullptr;
        F<uint8_t>(this, 0x13) = 0;
        F<uint8_t>(this, 0x18) = 0;
    }
    // 0x10064360: index: checks the signature at the end of the file against the SHA1 of its contents, then puts the entries (XTEA) into the tree.
    void CArchiveFS_LoadEntries() {
        uint32_t ctx[1];   // CCryptoContext (HCRYPTPROV)
        samp::Thiscall<void*>(0x10064E40, ctx);
        uint8_t key[8], hasher[8], sig[8], tea[16];
        samp::Thiscall<void*>(0x10065170, key, ctx);
        samp::Thiscall<void*>(0x10065100, hasher, ctx);
        samp::Thiscall<void*>(0x10065250, sig);
        samp::Thiscall<void*>(0x100652F0, tea);
        void* stream = F<void*>(this, 0x14);
        uint8_t* tail = static_cast<uint8_t*>(samp::crt::New(0x80));
        VThis<int>(stream, 0x18, -0x80L, 2);   // SEEK_END
        uint32_t end = static_cast<uint32_t>(VThis<long>(F<void*>(this, 0x14), 0x1C));
        VThis<size_t>(F<void*>(this, 0x14), 0x08, tail, 0x80);
        VThis<int>(F<void*>(this, 0x14), 0x14, static_cast<long>(F<uint32_t>(this, 0x119) * 2 + 0x10));
        uint8_t* chunk = static_cast<uint8_t*>(samp::crt::New(0x2800));
        for (uint32_t pos = F<uint32_t>(this, 0x119) * 2 + 0x10; pos < end;) {
            uint32_t n = static_cast<uint32_t>(VThis<size_t>(F<void*>(this, 0x14), 0x08, chunk, 0x2800));
            uint32_t next = n + pos;
            samp::Thiscall<void>(0x10065140, hasher, next > end ? end - pos : n, chunk);   // CHasher::AddData
            pos = next;
        }
        samp::crt::Delete(chunk);
        samp::Thiscall<void>(0x100651B0, key, 0x94u, reinterpret_cast<const uint8_t*>(samp::VA(0x100E9940)), 0xAA);   // CKey::Import
        samp::Thiscall<void>(0x10065270, sig, 0x80u, tail);                                                            // CSignature::Set
        BOOL ok = samp::Thiscall<BOOL>(0x100652C0, sig, hasher, key);                                                  // CSignature::Verify
        samp::crt::Delete(tail);
        F<uint32_t>(this, 0x92D) = static_cast<uint32_t>(-ok);   // mask: −1 if the signature is valid
        uint32_t count = F<uint32_t>(this, 0x931);
        VThis<int>(F<void*>(this, 0x14), 0x14, static_cast<long>(end - count * 8));
        VThis<long>(F<void*>(this, 0x14), 0x1C);
        uint8_t* entries = &F<uint8_t>(this, 0x11D);
        VThis<size_t>(F<void*>(this, 0x14), 0x04, entries, 8u, F<uint32_t>(this, 0x931));
        VThis<long>(F<void*>(this, 0x14), 0x1C);
        samp::Thiscall<void>(0x10065350, tea, reinterpret_cast<const uint8_t*>(samp::VA(0x100E99D4)), 0xAA);   // CXTEA::SetKey
        samp::Thiscall<void>(0x10065450, tea, F<uint32_t>(this, 0x931) * 8, entries);                         // CXTEA::Decrypt
        for (uint32_t i = 0; i < F<uint32_t>(this, 0x931); ++i)
            samp::Thiscall<void>(0x10064030, &F<uint8_t>(this, 0x91D), entries + i * 8);   // CEntryNode::Insert
        F<uint8_t>(this, 0x18) = 1;
        samp::Thiscall<void>(0x10065340, tea);
        samp::Thiscall<void>(0x10065260, sig);
        samp::Thiscall<void>(0x10065130, hasher);
        samp::Thiscall<void>(0x10065240, key);
        samp::Thiscall<void>(0x10064EB0, ctx);
    }
    // 0x100646D0: finds an entry's node by name hash (this is the file's "index") or returns −1. An obfuscated check from the original: if the entry
    // sits in the slot whose number is computed from its own handle, the result is −1.
    intptr_t CArchiveFS_FindFile(uint32_t hash) {
        if (!F<uint8_t>(this, 0x18)) samp::Thiscall<void>(0x10064360, this);
        CEntryNode* root = &F<CEntryNode>(this, 0x91D);
        CEntryNode* n;
        uint32_t k = F<uint32_t*>(root, 0)[0];
        if (hash == k) {
            n = root;
        } else {
            n = hash < k ? F<CEntryNode*>(root, 4) : F<CEntryNode*>(root, 8);
            if (!n) return -1;
            n = samp::Thiscall<CEntryNode*>(0x100640C0, n, hash);   // CEntryNode::Find
        }
        if (!n) return -1;
        uint32_t* e = F<uint32_t*>(n, 0);
        uint32_t slot = ((F<uint32_t>(this, 0x92D) & e[0]) ^ ((e[1] ^ 0x1000000) >> 0x13)) & 0xFF;
        if (e == reinterpret_cast<uint32_t*>(&F<uint8_t>(this, 0x11D + slot * 8))) return -1;   // same as in the original (jne -> found)
        return reinterpret_cast<intptr_t>(n);
    }
    // 0x10064750: by name: lowercase (samp's CRT), then hash.
    intptr_t CArchiveFS_FindFileByName(const char* name) {
        if (!F<uint8_t>(this, 0x18)) samp::Thiscall<void>(0x10064360, this);   // LoadEntries
        char buf[0x104];
        std::strcpy(buf, name);
        crt::strlwr(buf);
        uint32_t h = samp::Thiscall<uint32_t>(0x10064110, this, buf);
        return VThis<intptr_t>(this, 0x1C, h);
    }
    // 0x10064110: name hash, Bob Jenkins' lookup2 (a = b = decoded 0x10102778, c = 0x12345678).
    uint32_t CArchiveFS_HashName(const char* name) {
        const uint8_t* k = reinterpret_cast<const uint8_t*>(name);
        uint32_t len = static_cast<uint32_t>(std::strlen(name));
        uint32_t a = Deobf13(G<uint32_t>(0x10102778)), b = a, c = 0x12345678;
        uint32_t left = len;
#define MIX(a, b, c)                    \
        a -= b; a -= c; a ^= c >> 13;   \
        b -= c; b -= a; b ^= a << 8;    \
        c -= a; c -= b; c ^= b >> 13;   \
        a -= b; a -= c; a ^= c >> 12;   \
        b -= c; b -= a; b ^= a << 16;   \
        c -= a; c -= b; c ^= b >> 5;    \
        a -= b; a -= c; a ^= c >> 3;    \
        b -= c; b -= a; b ^= a << 10;   \
        c -= a; c -= b; c ^= b >> 15;
        while (left >= 12) {
            a += k[0] + (static_cast<uint32_t>(k[1]) << 8) + (static_cast<uint32_t>(k[2]) << 16) + (static_cast<uint32_t>(k[3]) << 24);
            b += k[4] + (static_cast<uint32_t>(k[5]) << 8) + (static_cast<uint32_t>(k[6]) << 16) + (static_cast<uint32_t>(k[7]) << 24);
            c += k[8] + (static_cast<uint32_t>(k[9]) << 8) + (static_cast<uint32_t>(k[10]) << 16) + (static_cast<uint32_t>(k[11]) << 24);
            MIX(a, b, c)
            k += 12;
            left -= 12;
        }
        c += len;
        switch (left) {
        case 11: c += static_cast<uint32_t>(k[10]) << 24; [[fallthrough]];
        case 10: c += static_cast<uint32_t>(k[9]) << 16; [[fallthrough]];
        case 9: c += static_cast<uint32_t>(k[8]) << 8; [[fallthrough]];
        case 8: b += static_cast<uint32_t>(k[7]) << 24; [[fallthrough]];
        case 7: b += static_cast<uint32_t>(k[6]) << 16; [[fallthrough]];
        case 6: b += static_cast<uint32_t>(k[5]) << 8; [[fallthrough]];
        case 5: b += k[4]; [[fallthrough]];
        case 4: a += static_cast<uint32_t>(k[3]) << 24; [[fallthrough]];
        case 3: a += static_cast<uint32_t>(k[2]) << 16; [[fallthrough]];
        case 2: a += static_cast<uint32_t>(k[1]) << 8; [[fallthrough]];
        case 1: a += k[0]; [[fallthrough]];
        default: break;
        }
        MIX(a, b, c)
#undef MIX
        return c;
    }
    // 0x100647B0: file size, taken from the entry's descriptor.
    uint32_t CArchiveFS_GetFileSize(CEntryNode* node) {
        uint32_t* e = F<uint32_t*>(node, 0);
        uint32_t lo = ((e[1] ^ 0x3D3E7) & 0x7FFFF) << 5 | ((e[1] ^ 0xC7FFFFFFu) >> 0x1B);
        return lo ^ ((F<uint32_t>(this, 0x92D) >> 8) & (e[0] >> 8));
    }
    // 0x100647F0: file data (cached in the node at +0xC). The offset is the sum of the blocks (0x800 each) of the entry chain from the first one;
    // the XTEA key is 16 bytes of the entry table at offset e[0] % (count×8 − 16).
    void* CArchiveFS_GetFileData(CEntryNode* node) {
        uint8_t tea[16];
        samp::Thiscall<void*>(0x100652F0, tea);
        uint32_t* e = F<uint32_t*>(node, 0);
        uint32_t e0 = e[0];
        uint32_t desc = Deobf13(e[1]) ^ (e0 & F<uint32_t>(this, 0x92D));
        if (void* cached = F<void*>(node, 0xC)) {
            samp::Thiscall<void>(0x10065340, tea);
            return cached;
        }
        uint32_t size = desc >> 8;
        F<void*>(node, 0xC) = samp::crt::New(RoundUp800(size));
        uint32_t first = (F<uint32_t>(this, 0x115) >> 5) & 0xFF;
        uint32_t offset = F<uint32_t>(this, 0x119) * 2 + 0x10;
        if ((desc & 0xFF) != first) {
            uint32_t d = desc;
            do {
                uint32_t idx = d & 0xFF;
                uint32_t* p = &F<uint32_t>(this, 0x11D + idx * 8);
                d = Deobf13(p[1]) ^ (F<uint32_t>(this, 0x92D) & p[0]);
                offset += RoundUp800(d >> 8);
            } while ((d & 0xFF) != first);
        }
        VThis<int>(F<void*>(this, 0x14), 0x14, static_cast<long>(offset));
        uint32_t keyOff = e0 % (F<uint32_t>(this, 0x931) * 8 - 0x10);
        samp::Thiscall<void>(0x10065350, tea, &F<uint8_t>(this, 0x11D + keyOff), 0);
        uint8_t* data = F<uint8_t*>(node, 0xC);
        for (uint32_t i = 0; i < size; i += 0x800) {
            VThis<size_t>(F<void*>(this, 0x14), 0x08, data + i, 0x800);
            samp::Thiscall<void>(0x10065450, tea, 0x800u, data + i);
        }
        uint8_t* result = F<uint8_t*>(node, 0xC);
        samp::Thiscall<void>(0x10065340, tea);
        return result;
    }
    // 0x100649E0: drop a file's cached data.
    void CArchiveFS_FreeFileData(CEntryNode* node) {
        if (F<void*>(node, 0xC)) {
            samp::crt::Delete(F<void*>(node, 0xC));
            F<void*>(node, 0xC) = nullptr;
        }
    }
};

void InjectArchiveHooks() {
    g_cryptCache[0] = reinterpret_cast<void*>(samp::VA(0x1012E248));   g_cryptName[0] = reinterpret_cast<const char*>(samp::VA(0x100E9A88));
    g_cryptCache[1] = reinterpret_cast<void*>(samp::VA(0x1012E24C));   g_cryptName[1] = reinterpret_cast<const char*>(samp::VA(0x100E9AA0));
    g_cryptCache[2] = reinterpret_cast<void*>(samp::VA(0x1012E250));   g_cryptName[2] = reinterpret_cast<const char*>(samp::VA(0x100E9AB8));
    g_cryptCache[3] = reinterpret_cast<void*>(samp::VA(0x1012E254));   g_cryptName[3] = reinterpret_cast<const char*>(samp::VA(0x100E9AC8));
    g_cryptCache[4] = reinterpret_cast<void*>(samp::VA(0x1012E258));   g_cryptName[4] = reinterpret_cast<const char*>(samp::VA(0x100E9AE0));
    g_cryptCache[5] = reinterpret_cast<void*>(samp::VA(0x1012E25C));   g_cryptName[5] = reinterpret_cast<const char*>(samp::VA(0x100E9AF0));
    g_cryptCache[6] = reinterpret_cast<void*>(samp::VA(0x1012E260));   g_cryptName[6] = reinterpret_cast<const char*>(samp::VA(0x100E9B00));
    g_cryptCache[7] = reinterpret_cast<void*>(samp::VA(0x1012E264));   g_cryptName[7] = reinterpret_cast<const char*>(samp::VA(0x100E9B10));
    RH_METHOD("CArchiveSAA2::CArchiveSAA2",   0x10060300, &CArchiveSAA2::CArchiveSAA2_Construct);
    RH_METHOD("CArchiveSAA2::Unload",         0x10060320, &CArchiveSAA2::CArchiveSAA2_Unload);
    RH_METHOD("CArchiveSAA2::FindFile",       0x10060380, &CArchiveSAA2::CArchiveSAA2_FindFile);
    RH_METHOD("CArchiveSAA2::GetFileSize",    0x100603E0, &CArchiveSAA2::CArchiveSAA2_GetFileSize);
    RH_METHOD("CArchiveSAA2::GetFileData",    0x10060410, &CArchiveSAA2::CArchiveSAA2_GetFileData);
    RH_METHOD("CArchiveSAA2::Decrypt",        0x10060440, &CArchiveSAA2::CArchiveSAA2_Decrypt);
    RH_METHOD("CArchiveSAA2::~CArchiveSAA2",  0x10060490, &CArchiveSAA2::CArchiveSAA2_Destruct);
    RH_METHOD("CArchiveSAA2::Load",           0x100604B0, &CArchiveSAA2::CArchiveSAA2_Load);
    RH_METHOD("CArchiveSAA2::ScalarDelete",   0x10060580, &CArchiveSAA2::CArchiveSAA2_ScalarDelete);
    RH_METHOD("CAbstractStream::CAbstractStream", 0x10063C80, &CAbstractStream::CAbstractStream_Construct);
    RH_METHOD("CAbstractStream::~CAbstractStream", 0x10063C90, &CAbstractStream::CAbstractStream_Destruct);
    RH_METHOD("CAbstractStream::ReadElems",   0x10063CA0, &CAbstractStream::CAbstractStream_ReadElems);
    RH_METHOD("CAbstractStream::WriteElems",  0x10063CC0, &CAbstractStream::CAbstractStream_WriteElems);
    RH_METHOD("CAbstractStream::SeekSet",     0x10063CE0, &CAbstractStream::CAbstractStream_SeekSet);
    RH_METHOD("CAbstractStream::ScalarDelete",0x10063CF0, &CAbstractStream::CAbstractStream_ScalarDelete);
    RH_METHOD("CFileStream::Open",            0x10063D10, &CFileStream::CFileStream_Open);
    RH_METHOD("CMemoryStream::CMemoryStream", 0x10063DC0, &CMemoryStream::CMemoryStream_Construct);
    RH_METHOD("CMemoryStream::Read",          0x10063E20, &CMemoryStream::CMemoryStream_Read);
    RH_METHOD("CMemoryStream::Write",         0x10063E70, &CMemoryStream::CMemoryStream_Write);
    RH_METHOD("CMemoryStream::Seek",          0x10063EC0, &CMemoryStream::CMemoryStream_Seek);
    RH_METHOD("CMemoryStream::Tell",          0x10063F00, &CMemoryStream::CMemoryStream_Tell);
    RH_METHOD("CMemoryStream::ScalarDelete",  0x10063F10, &CMemoryStream::CMemoryStream_ScalarDelete);
    RH_METHOD("CMemoryStream::~CMemoryStream",0x10063F30, &CMemoryStream::CMemoryStream_Destruct);
    RH_METHOD("CArchiveHeader::CArchiveHeader", 0x10063F60, &CArchiveHeader::CArchiveHeader_Construct);
    RH_METHOD("CArchiveHeader::GetSize",      0x10063F70, &CArchiveHeader::CArchiveHeader_GetSize);
    RH_METHOD("CArchiveHeader::IsValid",      0x10063F80, &CArchiveHeader::CArchiveHeader_IsValid);
    RH_METHOD("CArchiveHeader::Decode",       0x10063FB0, &CArchiveHeader::CArchiveHeader_Decode);
    RH_METHOD("CArchiveHeader::Read",         0x10063FD0, &CArchiveHeader::CArchiveHeader_Read);
    RH_METHOD("CEntryNode::CEntryNode",       0x10064000, &CEntryNode::CEntryNode_Construct);
    RH_METHOD("CEntryNode::CEntryNodeWith",   0x10064010, &CEntryNode::CEntryNode_ConstructWith);
    RH_METHOD("CEntryNode::Insert",           0x10064030, &CEntryNode::CEntryNode_Insert);
    RH_METHOD("CEntryNode::Find",             0x100640C0, &CEntryNode::CEntryNode_Find);
    RH_METHOD("CEntryNode::ScalarDelete",     0x100640F0, &CEntryNode::CEntryNode_ScalarDelete);
    RH_METHOD("CArchiveFS::HashName",         0x10064110, &CArchiveFS::CArchiveFS_HashName);
    RH_METHOD("CArchiveFS::LoadEntries",      0x10064360, &CArchiveFS::CArchiveFS_LoadEntries);
    RH_METHOD("CArchiveFS::OpenMemory",       0x100645C0, &CArchiveFS::CArchiveFS_OpenMemory);
    RH_METHOD("CArchiveFS::Unload",           0x100646A0, &CArchiveFS::CArchiveFS_Unload);
    RH_METHOD("CArchiveFS::FindFile",         0x100646D0, &CArchiveFS::CArchiveFS_FindFile);
    RH_METHOD("CArchiveFS::FindFileByName",   0x10064750, &CArchiveFS::CArchiveFS_FindFileByName);
    RH_METHOD("CArchiveFS::GetFileSize",      0x100647B0, &CArchiveFS::CArchiveFS_GetFileSize);
    RH_METHOD("CArchiveFS::GetFileData",      0x100647F0, &CArchiveFS::CArchiveFS_GetFileData);
    RH_METHOD("CArchiveFS::FreeFileData",     0x100649E0, &CArchiveFS::CArchiveFS_FreeFileData);
    RH_METHOD("CFileStream::CFileStream",     0x10064A00, &CFileStream::CFileStream_Construct);
    RH_METHOD("CFileStream::IsOpen",          0x10064A60, &CFileStream::CFileStream_IsOpen);
    RH_METHOD("CFileStream::Close",           0x10064A70, &CFileStream::CFileStream_Close);
    RH_METHOD("CFileStream::Read",            0x10064A90, &CFileStream::CFileStream_Read);
    RH_METHOD("CFileStream::ReadElems",       0x10064AB0, &CFileStream::CFileStream_ReadElems);
    RH_METHOD("CFileStream::Write",           0x10064AD0, &CFileStream::CFileStream_Write);
    RH_METHOD("CFileStream::WriteElems",      0x10064AF0, &CFileStream::CFileStream_WriteElems);
    RH_METHOD("CFileStream::Seek",            0x10064B10, &CFileStream::CFileStream_Seek);
    RH_METHOD("CFileStream::Tell",            0x10064B30, &CFileStream::CFileStream_Tell);
    RH_METHOD("CFileStream::ScalarDelete",    0x10064B40, &CFileStream::CFileStream_ScalarDelete);
    RH_METHOD("CFileStream::~CFileStream",    0x10064B60, &CFileStream::CFileStream_Destruct);
    RH_METHOD("CEntryNode::~CEntryNode",      0x10064B90, &CEntryNode::CEntryNode_Destruct);
    RH_METHOD("CArchiveFS::CArchiveFS",       0x10064BE0, &CArchiveFS::CArchiveFS_Construct);
    RH_METHOD("CArchiveFS::CArchiveFSEx",     0x10064C30, &CArchiveFS::CArchiveFS_ConstructEx);
    RH_METHOD("CArchiveFS::~CArchiveFS",      0x10064C90, &CArchiveFS::CArchiveFS_Destruct);
    RH_METHOD("CArchiveFS::Open",             0x10064D30, &CArchiveFS::CArchiveFS_Open);
    RH_METHOD("CArchiveFS::ScalarDelete",     0x10064E20, &CArchiveFS::CArchiveFS_ScalarDelete);
    RH_METHOD("CCryptoContext::CCryptoContext", 0x10064E40, &CCryptoContext::CCryptoContext_Construct);
    RH_METHOD("CCryptoContext::~CCryptoContext", 0x10064EB0, &CCryptoContext::CCryptoContext_Destruct);
    RH_METHOD("CCryptoContext::GetProvider",  0x10064EF0, &CCryptoContext::CCryptoContext_GetProvider);
    RH_FN("archive::ResolveCryptFn",          0x10064F00, &archive::ResolveCryptFn);
    RH_FN("crypt::AcquireContext",            0x10064F80, &crypt::AcquireContext);
    RH_FN("crypt::ReleaseContext",            0x10064FB0, &crypt::ReleaseContext);
    RH_FN("crypt::CreateHash",                0x10064FE0, &crypt::CreateHash);
    RH_FN("crypt::DestroyHash",               0x10065010, &crypt::DestroyHash);
    RH_FN("crypt::HashData",                  0x10065040, &crypt::HashData);
    RH_FN("crypt::DestroyKey",                0x10065070, &crypt::DestroyKey);
    RH_FN("crypt::ImportKey",                 0x100650A0, &crypt::ImportKey);
    RH_FN("crypt::VerifySignature",           0x100650D0, &crypt::VerifySignature);
    RH_METHOD("CHasher::CHasher",             0x10065100, &CHasher::CHasher_Construct);
    RH_METHOD("CHasher::~CHasher",            0x10065130, &CHasher::CHasher_Destruct);
    RH_METHOD("CHasher::AddData",             0x10065140, &CHasher::CHasher_AddData);
    RH_METHOD("CHasher::GetHandle",           0x10065160, &CHasher::CHasher_GetHandle);
    RH_METHOD("CKey::CKey",                   0x10065170, &CKey::CKey_Construct);
    RH_METHOD("CKey::Release",                0x10065190, &CKey::CKey_Release);
    RH_METHOD("CKey::Import",                 0x100651B0, &CKey::CKey_Import);
    RH_METHOD("CKey::GetHandle",              0x10065230, &CKey::CKey_GetHandle);
    RH_METHOD("CKey::~CKey",                  0x10065240, &CKey::CKey_Destruct);
    RH_METHOD("CSignature::CSignature",       0x10065250, &CSignature::CSignature_Construct);
    RH_METHOD("CSignature::~CSignature",      0x10065260, &CSignature::CSignature_Destruct);
    RH_METHOD("CSignature::Set",              0x10065270, &CSignature::CSignature_Set);
    RH_METHOD("CSignature::Verify",           0x100652C0, &CSignature::CSignature_Verify);
    RH_METHOD("CXTEA::CXTEA",                 0x100652F0, &CXTEA::CXTEA_Construct);
    RH_METHOD("CXTEA::SetKey",                0x10065350, &CXTEA::CXTEA_SetKey);
    RH_METHOD("CXTEA::DecryptBlock",          0x10065390, &CXTEA::CXTEA_DecryptBlock);
    RH_METHOD("CXTEA::Decrypt",               0x10065450, &CXTEA::CXTEA_Decrypt);
}
