// The samp.saa archive (samp.dll 0x10060300–0x10060580, 0x10063C80–0x10065490). DllMain opens it
// (in bin/samp.dll that call is NOPed out, see main/SampInit.cpp). GTA's files are served through FindFile/GetData (archive/FileHooks).
//   Streams: CAbstractStream 0x100E99E4, CFileStream 0x100E9A24 (FILE* from samp's CRT), CMemoryStream 0x100E9A04.
//   CArchiveFS 0x100E9A50 (base class CArchiveSAA2 0x100E970C, the old "SAA2" format; its methods are overridden).
//   Index: the last 0x80 bytes of the file are an RSA signature over a SHA1 (CryptoAPI, container "SAMP"); entries use XTEA.
//   SHA1 0x10063360–0x10063BB0 is Paul E. Jones' class (sha1.cpp), see archive/Sha1.cpp.
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename R = long, typename... A> inline R VThis(void* obj, size_t off, A... a) {
    return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(obj))[off / 4](obj, a...);
}
// samp.dll's CRT (FILE* and the heap have to be its own).
// How constants are obfuscated: ((v ^ 0x3D3E7) << 13) | ((v ^ 0xC107FFFF) >> 19).
inline uint32_t Deobf13(uint32_t v) { return ((v ^ 0x3D3E7) << 13) | ((v ^ 0xC107FFFFu) >> 19); }
inline uint32_t Rounds() { return G<uint32_t>(0x10102798); }   // read on every iteration, same as in the original
inline uint32_t RoundUp800(uint32_t n) { return (n & 0x7FF) ? n + (0x800 - (n & 0x7FF)) : n; }
}

// ---------------------------------------------------------------- streams
#pragma pack(push, 1)
struct CAbstractStream {
    uintptr_t m_vtable;   // +0x00

    CAbstractStream* CAbstractStream_Construct() { m_vtable = samp::VA(0x100E99E4); return this; }   // 0x10063C80
    void CAbstractStream_Destruct() { m_vtable = samp::VA(0x100E99E4); }                               // 0x10063C90
    CAbstractStream* CAbstractStream_ScalarDelete(uint8_t flags) {                                                  // 0x10063CF0
        m_vtable = samp::VA(0x100E99E4);
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
    size_t CAbstractStream_ReadElems(void* buf, size_t size, size_t count) { return VThis<size_t>(this, 0x08, buf, size * count); }          // 0x10063CA0
    size_t CAbstractStream_WriteElems(const void* buf, size_t size, size_t count) { return VThis<size_t>(this, 0x10, buf, size * count); }   // 0x10063CC0
    int CAbstractStream_SeekSet(long pos) { return VThis<int>(this, 0x18, pos, 0); }                                                         // 0x10063CE0
};
VALIDATE_SIZE(CAbstractStream, 0x4);
struct CFileStream {
    uintptr_t m_vtable;   // +0x00
    void*     m_pFile;    // +0x04 FILE

    // 0x10063D10: open. access: 0 "r", 1 "w", 2 "r+", 3 "a"; type: 0 text, 1 binary.
    bool Open(const char* path, int type, int access) { return samp::Thiscall<bool>(0x10063D10, this, path, type, access); }
    bool CFileStream_Open(const char* path, int type, int access) {
        if (m_pFile) VThis<void>(this, 0x28);   // Close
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
        m_pFile = samp::crt::FOpen(path, mode);
        return m_pFile != nullptr;
    }
    CFileStream* Construct(const char* path, int type, int access) {
        return samp::Thiscall<CFileStream*>(0x10064A00, this, path, type, access);
    }
    CFileStream* CFileStream_Construct(const char* path, int type, int access) {   // 0x10064A00
        m_pFile = nullptr;
        m_vtable = samp::VA(0x100E9A24);
        Open(path, type, access);
        return this;
    }
    bool CFileStream_IsOpen() { return m_pFile != nullptr; }                                                   // 0x10064A60
    void CFileStream_Close() {                                                                                           // 0x10064A70
        if (m_pFile) {
            samp::crt::FClose(m_pFile);
            m_pFile = nullptr;
        }
    }
    size_t CFileStream_Read(void* buf, size_t len) { return samp::crt::FRead(buf, 1, len, m_pFile); }                // 0x10064A90
    size_t CFileStream_ReadElems(void* buf, size_t s, size_t n) { return samp::crt::FRead(buf, s, n, m_pFile); }     // 0x10064AB0
    size_t CFileStream_Write(const void* buf, size_t len) { return samp::crt::FWrite(buf, 1, len, m_pFile); }        // 0x10064AD0
    size_t CFileStream_WriteElems(const void* b, size_t s, size_t n) { return samp::crt::FWrite(b, s, n, m_pFile); } // 0x10064AF0
    int CFileStream_Seek(long off, int origin) { return samp::crt::FSeek(m_pFile, off, origin); }                    // 0x10064B10
    long CFileStream_Tell() { return samp::crt::FTell(m_pFile); }                                                    // 0x10064B30
    void Destruct() { samp::Thiscall<void>(0x10064B60, this); }
    void CFileStream_Destruct() {                                                                                        // 0x10064B60
        m_vtable = samp::VA(0x100E9A24);
        if (m_pFile) {
            samp::crt::FClose(m_pFile);
            m_pFile = nullptr;
        }
        m_vtable = samp::VA(0x100E99E4);
    }
    CFileStream* CFileStream_ScalarDelete(uint8_t flags) {                                                               // 0x10064B40
        Destruct();
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
};
VALIDATE_SIZE(CFileStream, 0x8);
struct CMemoryStream {
    uintptr_t m_vtable;     // +0x00
    uint8_t*  m_pData;      // +0x04
    size_t    m_nPosition;  // +0x08
    size_t    m_nSize;      // +0x0C
    uint8_t   m_bOwnsData;  // +0x10

    CMemoryStream* CMemoryStream_Construct(const void* data, size_t size, uint8_t copy) {   // 0x10063DC0
        m_vtable = samp::VA(0x100E9A04);
        m_bOwnsData = copy;
        m_nPosition = 0;
        m_nSize = size;
        if (copy) {
            m_pData = static_cast<uint8_t*>(samp::crt::Malloc(size));
            std::memcpy(m_pData, data, size);
        } else {
            m_pData = static_cast<uint8_t*>(const_cast<void*>(data));
        }
        return this;
    }
    size_t CMemoryStream_Read(void* buf, size_t len) {   // 0x10063E20
        size_t pos = m_nPosition, size = m_nSize;
        if (pos + len > size) len = size - pos;
        std::memcpy(buf, m_pData + pos, len);
        m_nPosition += len;
        return len;
    }
    size_t CMemoryStream_Write(const void* buf, size_t len) {   // 0x10063E70
        size_t pos = m_nPosition, size = m_nSize;
        if (pos + len > size) len = size - pos;
        std::memcpy(m_pData + pos, buf, len);
        m_nPosition += len;
        return len;
    }
    int CMemoryStream_Seek(long off, int origin) {   // 0x10063EC0 (the position never goes past the end)
        switch (origin) {
        case 0: m_nPosition = off; break;
        case 1: m_nPosition = m_nPosition + off; break;
        case 2: m_nPosition = m_nSize + off; break;
        default: break;
        }
        if (m_nPosition > m_nSize) m_nPosition = m_nSize;
        return static_cast<int>(m_nSize);
    }
    long CMemoryStream_Tell() { return static_cast<long>(m_nPosition); }   // 0x10063F00
    void Destruct() { samp::Thiscall<void>(0x10063F30, this); }
    void CMemoryStream_Destruct() {                                               // 0x10063F30
        m_vtable = samp::VA(0x100E9A04);
        if (m_bOwnsData && m_pData) samp::crt::Free(m_pData);
        m_vtable = samp::VA(0x100E99E4);
    }
    CMemoryStream* CMemoryStream_ScalarDelete(uint8_t flags) {   // 0x10063F10
        Destruct();
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
};
VALIDATE_SIZE(CMemoryStream, 0x11);

// ---------------------------------------------------------------- header (separate copies of inlined code)
struct CArchiveHeader {
    uint8_t  m_data[0xF8];   // +0x000
    uint32_t m_version;      // +0x0F8 encoded with m_versionKey
    uint32_t m_versionKey;   // +0x0FC
    uint32_t m_halfSize;     // +0x100 the header is 2*m_halfSize + 0x10 bytes

    CArchiveHeader* CArchiveHeader_Construct() { m_halfSize = 0x78; return this; }                // 0x10063F60
    uint32_t CArchiveHeader_GetSize() { return m_halfSize * 2 + 0x10; }                            // 0x10063F70
    int CArchiveHeader_IsValid() {                                                                               // 0x10063F80
        uint32_t v = m_version;
        return (v & 0xFFFFF) == 0x83433 && (v & 0x700000) == 0x200000 ? 1 : 0;
    }
    void CArchiveHeader_Decode() { m_version ^= m_versionKey; }                         // 0x10063FB0
    void CArchiveHeader_Read(void* stream) {                                                                     // 0x10063FD0
        VThis<size_t>(stream, 0x08, this, m_halfSize * 2 + 8);
        VThis<size_t>(stream, 0x08, &m_version, 8);
    }
};
VALIDATE_SIZE(CArchiveHeader, 0x104);

// One file of the archive: hash of its name and an obfuscated descriptor (size << 8 | index of the previous entry).
struct CArchiveEntry {
    uint32_t hash;   // +0x00
    uint32_t desc;   // +0x04
};
// ---------------------------------------------------------------- entry tree
struct CEntryNode {
    CArchiveEntry* m_pEntry;    // +0x00
    CEntryNode*    m_pLess;     // +0x04
    CEntryNode*    m_pGreater;  // +0x08
    void*          m_pData;     // +0x0C cached file data

    CEntryNode* CEntryNode_Construct() { std::memset(this, 0, 16); return this; }                           // 0x10064000
    CEntryNode* CEntryNode_ConstructWith(CArchiveEntry* entry) {                                                 // 0x10064010
        m_pEntry = entry;
        m_pData = nullptr;
        m_pGreater = nullptr;
        m_pLess = nullptr;
        return this;
    }
    // 0x10064030: insert by the entry's first word (the key is a hash of the name).
    void Insert(CArchiveEntry* entry) { samp::Thiscall<void>(0x10064030, this, entry); }
    void CEntryNode_Insert(CArchiveEntry* entry) {
        CEntryNode* n = this;
        if (!n->m_pEntry) {
            n->m_pEntry = entry;
            return;
        }
        for (;;) {
            CEntryNode*& side = entry->hash < n->m_pEntry->hash ? n->m_pLess : n->m_pGreater;
            CEntryNode* child = side;
            if (!child) {
                void* mem = samp::crt::New(16);
                CEntryNode* c = nullptr;
                if (mem) {
                    c = static_cast<CEntryNode*>(mem);
                    c->m_pData = nullptr;
                    c->m_pGreater = nullptr;
                    c->m_pLess = nullptr;
                    c->m_pEntry = entry;
                }
                side = c;
                return;
            }
            n = child;
            if (!n->m_pEntry) {
                n->m_pEntry = entry;
                return;
            }
        }
    }
    // 0x100640C0: find a node by key.
    CEntryNode* Find(uint32_t key) { return samp::Thiscall<CEntryNode*>(0x100640C0, this, key); }
    CEntryNode* CEntryNode_Find(uint32_t key) {
        CEntryNode* n = this;
        for (;;) {
            uint32_t k = n->m_pEntry->hash;
            if (key == k) return n;
            n = key < k ? n->m_pLess : n->m_pGreater;
            if (!n) return nullptr;
        }
    }
    // 0x10064B90: free the subtrees and the data.
    void Destruct() { samp::Thiscall<void>(0x10064B90, this); }
    void CEntryNode_Destruct() {
        if (CEntryNode* l = m_pLess) {
            l->Destruct();
            samp::crt::Delete(l);
        }
        if (CEntryNode* r = m_pGreater) {
            r->Destruct();
            samp::crt::Delete(r);
        }
        if (void* d = m_pData) samp::crt::Delete(d);
    }
    CEntryNode* CEntryNode_ScalarDelete(uint8_t flags) {   // 0x100640F0
        Destruct();
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
};
VALIDATE_SIZE(CEntryNode, 0x10);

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

// Called through their original addresses.
namespace orig {
inline BOOL AcquireContext(void* provider, const char* container, const char* providerName, DWORD type, DWORD flags) {
    return samp::Stdcall<BOOL>(0x10064F80, provider, container, providerName, type, flags);
}
inline BOOL ReleaseContext(uintptr_t provider, DWORD flags) { return samp::Stdcall<BOOL>(0x10064FB0, provider, flags); }
inline BOOL CreateHash(uintptr_t provider, DWORD algorithm, uintptr_t key, DWORD flags, void* hash) {
    return samp::Stdcall<BOOL>(0x10064FE0, provider, algorithm, key, flags, hash);
}
inline BOOL DestroyHash(uintptr_t hash) { return samp::Stdcall<BOOL>(0x10065010, hash); }
inline BOOL HashData(uintptr_t hash, const void* data, DWORD length, DWORD flags) {
    return samp::Stdcall<BOOL>(0x10065040, hash, data, length, flags);
}
inline BOOL DestroyKey(uintptr_t key) { return samp::Stdcall<BOOL>(0x10065070, key); }
inline BOOL ImportKey(uintptr_t provider, const void* data, DWORD length, uintptr_t publicKey, DWORD flags, void* key) {
    return samp::Stdcall<BOOL>(0x100650A0, provider, data, length, publicKey, flags, key);
}
inline BOOL VerifySignature(uintptr_t hash, const void* signature, DWORD length, uintptr_t key, const char* description, DWORD flags) {
    return samp::Stdcall<BOOL>(0x100650D0, hash, signature, length, key, description, flags);
}
}
}

// 0x1012E23C counts live contexts; the last one deletes the key container.
struct CCryptoContext {
    uintptr_t m_hProvider;   // +0x00 HCRYPTPROV

    CCryptoContext* Construct() { return samp::Thiscall<CCryptoContext*>(0x10064E40, this); }
    CCryptoContext* CCryptoContext_Construct() {   // 0x10064E40 (without a provider it throws the original's C++ exception, type 0x100FB700)
        const char* cont = G<const char*>(0x10102780);
        // the second attempt creates the key container (CRYPT_NEWKEYSET)
        if (!crypt::orig::AcquireContext(this, cont, G<const char*>(0x1012E240), G<DWORD>(0x1010277C), 0) &&
            !crypt::orig::AcquireContext(this, G<const char*>(0x10102780), G<const char*>(0x1012E240), G<DWORD>(0x1010277C), 8)) {
            int err = 1;
            samp::crt::ThrowException(&err, samp::VA(0x100FB700));
        }
        ++G<int>(0x1012E23C);
        return this;
    }
    void Destruct() { samp::Thiscall<void>(0x10064EB0, this); }
    void CCryptoContext_Destruct() {   // 0x10064EB0
        crypt::orig::ReleaseContext(m_hProvider, 0u);   // CryptReleaseContext
        if (--G<int>(0x1012E23C) == 0)   // CRYPT_DELETEKEYSET
            crypt::orig::AcquireContext(this, G<const char*>(0x10102780), G<const char*>(0x1012E240), G<DWORD>(0x1010277C), 0x10);
    }
    uintptr_t GetProvider() { return samp::Thiscall<uintptr_t>(0x10064EF0, this); }
    uintptr_t CCryptoContext_GetProvider() { return m_hProvider; }   // 0x10064EF0
};
VALIDATE_SIZE(CCryptoContext, 0x4);
// Hash algorithm: 0x10102790 (CALG_SHA1).
struct CHasher {
    uintptr_t       m_hHash;      // +0x00 HCRYPTHASH
    CCryptoContext* m_pContext;   // +0x04

    CHasher* Construct(CCryptoContext* ctx) { return samp::Thiscall<CHasher*>(0x10065100, this, ctx); }
    CHasher* CHasher_Construct(CCryptoContext* ctx) {   // 0x10065100
        m_pContext = ctx;
        crypt::orig::CreateHash(ctx->GetProvider(), G<DWORD>(0x10102790), 0u, 0u, this);
        return this;
    }
    void Destruct() { samp::Thiscall<void>(0x10065130, this); }
    void CHasher_Destruct() { crypt::orig::DestroyHash(m_hHash); }   // 0x10065130
    void AddData(size_t len, const void* data) { samp::Thiscall<void>(0x10065140, this, len, data); }
    void CHasher_AddData(size_t len, const void* data) { crypt::orig::HashData(m_hHash, data, len, 0u); }   // 0x10065140
    uintptr_t GetHandle() { return samp::Thiscall<uintptr_t>(0x10065160, this); }
    uintptr_t CHasher_GetHandle() { return m_hHash; }                                                       // 0x10065160
};
VALIDATE_SIZE(CHasher, 0x8);
struct CKey {
    uintptr_t       m_hKey;       // +0x00 HCRYPTKEY
    CCryptoContext* m_pContext;   // +0x04

    CKey* Construct(CCryptoContext* ctx) { return samp::Thiscall<CKey*>(0x10065170, this, ctx); }
    CKey* CKey_Construct(CCryptoContext* ctx) {   // 0x10065170
        m_pContext = ctx;
        m_hKey = 0;
        return this;
    }
    void Release() { samp::Thiscall<void>(0x10065190, this); }
    void CKey_Release() {   // 0x10065190
        crypt::orig::DestroyKey(m_hKey);
        m_hKey = 0;
    }
    // 0x100651B0: import a public key (the blob is XOR-decoded first if xorKey is set).
    void Import(size_t len, const uint8_t* data, uint8_t xorKey) { samp::Thiscall<void>(0x100651B0, this, len, data, xorKey); }
    void CKey_Import(size_t len, const uint8_t* data, uint8_t xorKey) {
        const uint8_t* blob = data;
        uint8_t* tmp = nullptr;
        if (xorKey) {
            tmp = static_cast<uint8_t*>(samp::crt::New(len));
            for (size_t i = 0; i < len; ++i) tmp[i] = static_cast<uint8_t>(data[i] ^ xorKey);
            blob = tmp;
        }
        crypt::orig::ImportKey(m_pContext->GetProvider(), blob, len, 0u, 0u, this);
        if (xorKey) samp::crt::Delete(tmp);
    }
    uintptr_t GetHandle() { return samp::Thiscall<uintptr_t>(0x10065230, this); }
    uintptr_t CKey_GetHandle() { return m_hKey; }   // 0x10065230
    void Destruct() { samp::Thiscall<void>(0x10065240, this); }
    void CKey_Destruct() {                                         // 0x10065240
        if (m_hKey) Release();
    }
};
VALIDATE_SIZE(CKey, 0x8);
struct CSignature {
    void*  m_pData;     // +0x00
    size_t m_nLength;   // +0x04

    CSignature* Construct() { return samp::Thiscall<CSignature*>(0x10065250, this); }
    CSignature* CSignature_Construct() { m_nLength = 0; m_pData = nullptr; return this; }   // 0x10065250
    void Destruct() { samp::Thiscall<void>(0x10065260, this); }
    void CSignature_Destruct() { if (m_pData) samp::crt::Delete(m_pData); }                       // 0x10065260
    void Set(size_t len, const void* data) { samp::Thiscall<void>(0x10065270, this, len, data); }
    void CSignature_Set(size_t len, const void* data) {                                                             // 0x10065270
        if (m_pData) samp::crt::Delete(m_pData);
        m_nLength = len;
        m_pData = samp::crt::New(len);
        std::memcpy(m_pData, data, m_nLength);
    }
    BOOL Verify(CHasher* h, CKey* k) { return samp::Thiscall<BOOL>(0x100652C0, this, h, k); }
    BOOL CSignature_Verify(CHasher* h, CKey* k) {   // 0x100652C0 (CRYPT_NOHASHOID)
        uintptr_t hh = h->GetHandle();
        uintptr_t hk = k->GetHandle();
        return crypt::orig::VerifySignature(hh, m_pData, m_nLength, hk, nullptr, 1u);
    }
};
VALIDATE_SIZE(CSignature, 0x8);
// XTEA: rounds 0x10102798, delta 0x1010279C (decoded once), sum 0x1012E268.
struct CXTEA {
    uint32_t m_key[4];   // +0x00

    CXTEA* Construct() { return samp::Thiscall<CXTEA*>(0x100652F0, this); }
    CXTEA* CXTEA_Construct() {   // 0x100652F0
        if (!G<int>(0x1012E26C)) {
            uint32_t d = Deobf13(G<uint32_t>(0x1010279C));
            G<uint32_t>(0x1010279C) = d;
            G<uint32_t>(0x1012E268) = G<uint32_t>(0x10102798) * d;
            G<int>(0x1012E26C) = 1;
        }
        return this;
    }
    void SetKey(const uint8_t* key, uint8_t xorKey) { samp::Thiscall<void>(0x10065350, this, key, xorKey); }
    void CXTEA_SetKey(const uint8_t* key, uint8_t xorKey) {   // 0x10065350
        std::memcpy(m_key, key, 16);
        if (xorKey)
            for (int i = 0; i < 16; ++i) reinterpret_cast<uint8_t*>(m_key)[i] ^= xorKey;
    }
    // 0x10065390: XTEA-decrypts a block, then key ^= the encrypted block (y into words 0 and 2, z into 1 and 3).
    void DecryptBlock(uint32_t* v0, uint32_t* v1) { samp::Thiscall<void>(0x10065390, this, v0, v1); }
    void CXTEA_DecryptBlock(uint32_t* v0, uint32_t* v1) {
        uint32_t sum = G<uint32_t>(0x1012E268);
        uint32_t y0 = *v0, z0 = *v1;
        for (uint32_t i = 0; i < Rounds(); ++i) {
            uint32_t y = *v0;
            *v1 -= (((y >> 5) ^ (y << 4)) + y) ^ (m_key[(sum >> 11) & 3] + sum);
            sum -= G<uint32_t>(0x1010279C);
            uint32_t z = *v1;
            *v0 -= (((z >> 5) ^ (z << 4)) + z) ^ (m_key[sum & 3] + sum);
        }
        m_key[1] ^= z0;
        m_key[2] ^= y0;
        m_key[0] ^= y0;
        m_key[3] ^= z0;
    }
    void Decrypt(size_t len, uint8_t* data) { samp::Thiscall<void>(0x10065450, this, len, data); }
    void CXTEA_Decrypt(size_t len, uint8_t* data) {   // 0x10065450
        size_t words = len >> 2;
        if (!words) return;
        for (size_t n = ((words - 1) >> 1) + 1; n; --n, data += 8)
            DecryptBlock(reinterpret_cast<uint32_t*>(data), reinterpret_cast<uint32_t*>(data + 4));
    }
    void Destruct() { samp::Thiscall<void>(0x10065340, this); }   // empty
};
VALIDATE_SIZE(CXTEA, 0x10);

// ---------------------------------------------------------------- base class: the "SAA2" format (CArchiveFS overrides its methods)
struct CSAA2Entry {
    uint8_t  m_unk0[8];     // +0x00
    char     m_szName[0x18];// +0x08
    uint32_t m_nSize;       // +0x20
    uint8_t  m_unk24[2];    // +0x24
};
VALIDATE_SIZE(CSAA2Entry, 0x26);
struct CArchiveSAA2 {
    uintptr_t   m_vtable;     // +0x00
    uint8_t     m_bLoaded;    // +0x04
    uint32_t    m_nEntries;   // +0x05
    uint16_t    m_key;        // +0x09
    CSAA2Entry* m_pEntries;   // +0x0B
    void**      m_pData;      // +0x0F contents of each file

    CArchiveSAA2* Construct() { return samp::Thiscall<CArchiveSAA2*>(0x10060300, this); }
    CArchiveSAA2* CArchiveSAA2_Construct() {   // 0x10060300
        m_vtable = samp::VA(0x100E970C);
        m_bLoaded = 0;
        m_nEntries = 0;
        m_pEntries = nullptr;
        m_pData = nullptr;
        return this;
    }
    void Unload() { samp::Thiscall<void>(0x10060320, this); }
    void CArchiveSAA2_Unload() {   // 0x10060320
        if (!m_bLoaded) return;
        if (m_pEntries) samp::crt::Free(m_pEntries);
        for (uint32_t i = 0; i < m_nEntries; ++i) {
            void** data = m_pData;
            if (data[i]) samp::crt::Free(data);   // the original frees the array itself instead of the element
        }
        if (m_pData) samp::crt::Free(m_pData);
        m_nEntries = 0;
        m_bLoaded = 0;
    }
    int CArchiveSAA2_FindFile(const char* name) {   // 0x10060380
        if (!m_bLoaded) return -1;
        for (uint32_t i = 0; i < m_nEntries; ++i)
            if (!samp::crt::StrICmp(m_pEntries[i].m_szName, name)) return static_cast<int>(i);
        return -1;
    }
    uint32_t CArchiveSAA2_GetFileSize(int i) {   // 0x100603E0
        if (!m_bLoaded || i == -1 || static_cast<uint32_t>(i) >= m_nEntries) return 0;
        return m_pEntries[i].m_nSize;
    }
    void* CArchiveSAA2_GetFileData(int i) {   // 0x10060410
        if (!m_bLoaded || i == -1 || static_cast<uint32_t>(i) >= m_nEntries) return nullptr;
        return m_pData[i];
    }
    // 0x10060440: stream cipher for the table: c ^= key>>8, key = 0x664A − (c + key) × 0x29D7 (16 bits).
    void Decrypt(uint8_t* data, uint32_t len, uint32_t key) { samp::Thiscall<void>(0x10060440, this, data, len, key); }
    void CArchiveSAA2_Decrypt(uint8_t* data, uint32_t len, uint32_t key) {
        uint32_t k = key ^ 0x92F9;
        for (uint32_t i = 0; i < len; ++i) {
            uint8_t c = data[i];
            data[i] = static_cast<uint8_t>(c ^ (k >> 8));
            k = 0x664A - (static_cast<uint16_t>(c) + k) * 0x29D7;
        }
    }
    void Destruct() { samp::Thiscall<void>(0x10060490, this); }
    void CArchiveSAA2_Destruct() {   // 0x10060490
        m_vtable = samp::VA(0x100E970C);
        if (m_bLoaded) Unload();
    }
    // 0x100604B0: load an "SAA2" table (the file data itself isn't read).
    bool CArchiveSAA2_Load(const char* path) {
        if (m_bLoaded) VThis<void>(this, 0x08);   // Unload
        void* f = samp::crt::FOpen(path, reinterpret_cast<const char*>(samp::VA(0x100E6D8C)));   // "rb"
        if (!f) return m_bLoaded != 0;
        struct { uint32_t magic; uint32_t count; uint16_t key; } hdr;
        samp::crt::FRead(&hdr, 10, 1, f);
        if (hdr.magic != 0x32414153) {   // "SAA2"
            samp::crt::FClose(f);
            return false;
        }
        m_nEntries = hdr.count;
        m_key = hdr.key;
        CSAA2Entry* table = static_cast<CSAA2Entry*>(samp::crt::Malloc(hdr.count * sizeof(CSAA2Entry)));
        m_pEntries = table;
        samp::crt::FRead(table, 1, m_nEntries * sizeof(CSAA2Entry), f);
        Decrypt(reinterpret_cast<uint8_t*>(m_pEntries), m_nEntries * sizeof(CSAA2Entry), static_cast<uint32_t>(m_key));
        m_nEntries = 0;
        samp::crt::FClose(f);
        m_bLoaded = 1;
        return m_bLoaded != 0;
    }
    CArchiveSAA2* CArchiveSAA2_ScalarDelete(uint8_t flags) {   // 0x10060580
        m_vtable = samp::VA(0x100E970C);
        if (m_bLoaded) Unload();
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
};
VALIDATE_SIZE(CArchiveSAA2, 0x13);

// ---------------------------------------------------------------- CArchiveFS
struct CArchiveFS : CArchiveSAA2 {
    uint8_t        m_bOpen;            // +0x013
    void*          m_pStream;          // +0x014 CAbstractStream
    uint8_t        m_bIndexLoaded;     // +0x018
    CArchiveHeader m_header;           // +0x019
    CArchiveEntry  m_entries[0x100];   // +0x11D
    CEntryNode     m_root;             // +0x91D m_entries sorted by hash
    uint32_t       m_signatureMask;    // +0x92D 0xFFFFFFFF if the signature is valid, otherwise 0
    uint32_t       m_nEntryCount;      // +0x931

    CArchiveFS* CArchiveFS_Construct() {   // 0x10064BE0
        Construct();
        m_vtable = samp::VA(0x100E9A50);
        m_header.m_halfSize = 0x78;
        m_root.m_pData = nullptr;
        m_root.m_pGreater = nullptr;
        m_root.m_pLess = nullptr;
        m_root.m_pEntry = nullptr;
        m_bOpen = 0;
        m_bIndexLoaded = 0;
        m_nEntryCount = 0x100;
        return this;
    }
    CArchiveFS* CArchiveFS_ConstructEx(uint32_t count, uint32_t halfHeader) {   // 0x10064C30
        Construct();
        m_vtable = samp::VA(0x100E9A50);
        m_header.m_halfSize = 0x78;
        m_root.m_pData = nullptr;
        m_root.m_pGreater = nullptr;
        m_root.m_pLess = nullptr;
        m_root.m_pEntry = nullptr;
        m_bOpen = 0;
        m_bIndexLoaded = 0;
        m_nEntryCount = count;
        m_header.m_halfSize = halfHeader;
        return this;
    }
    void Destruct() { samp::Thiscall<void>(0x10064C90, this); }
    void CArchiveFS_Destruct() {   // 0x10064C90
        m_vtable = samp::VA(0x100E9A50);
        if (m_root.m_pLess) {
            CEntryNode* n = m_root.m_pLess;
            n->Destruct();
            samp::crt::Delete(n);
        }
        if (m_root.m_pGreater) {
            CEntryNode* n = m_root.m_pGreater;
            n->Destruct();
            samp::crt::Delete(n);
        }
        if (void* d = m_root.m_pData) samp::crt::Delete(d);
        CArchiveSAA2::Destruct();
    }
    CArchiveFS* CArchiveFS_ScalarDelete(uint8_t flags) {   // 0x10064E20
        Destruct();
        if (flags & 1) samp::crt::Delete(this);
        return this;
    }
    // Common to Open and OpenMemory: the header, version 0x2?83433.
    bool ReadHeader(void* stream) {
        m_pStream = stream;
        VThis<size_t>(stream, 0x08, &m_header, m_header.m_halfSize * 2 + 8);
        VThis<size_t>(stream, 0x08, &m_header.m_version, 8);
        m_header.m_version ^= m_header.m_versionKey;
        m_bOpen = 1;
        uint32_t v = m_header.m_version;
        if ((v & 0xFFFFF) == 0x83433 && (v & 0x700000) == 0x200000) return true;
        VThis<void>(this, 0x08);   // Unload
        return false;
    }
    // 0x10064D30: open a file.
    bool CArchiveFS_Open(const char* path) {
        if (m_bOpen) VThis<void>(this, 0x08);
        void* mem = samp::crt::New(sizeof(CFileStream));
        void* s = mem ? static_cast<CFileStream*>(mem)->Construct(path, 1, 0) : nullptr;
        return ReadHeader(s);
    }
    // 0x100645C0: open from memory (copies the data).
    bool CArchiveFS_OpenMemory(const void* data, size_t size) {
        if (m_bOpen) VThis<void>(this, 0x08);
        void* mem = samp::crt::New(sizeof(CMemoryStream));
        CMemoryStream* s = nullptr;
        if (mem) {
            s = static_cast<CMemoryStream*>(mem);
            s->m_vtable = samp::VA(0x100E9A04);
            s->m_bOwnsData = 1;
            s->m_nPosition = 0;
            s->m_nSize = size;
            s->m_pData = static_cast<uint8_t*>(samp::crt::Malloc(size));
            std::memcpy(s->m_pData, data, size);
        }
        return ReadHeader(s);
    }
    void CArchiveFS_Unload() {   // 0x100646A0
        if (!m_bOpen) return;
        if (void* s = m_pStream) VThis<void*>(s, 0x00, 1);   // scalar deleting dtor
        m_pStream = nullptr;
        m_bOpen = 0;
        m_bIndexLoaded = 0;
    }
    // 0x10064360: index: checks the signature at the end of the file against the SHA1 of its contents, then puts the entries (XTEA) into the tree.
    void LoadEntries() { samp::Thiscall<void>(0x10064360, this); }
    void CArchiveFS_LoadEntries() {
        CCryptoContext ctx;
        ctx.Construct();
        CKey key;
        CHasher hasher;
        CSignature sig;
        CXTEA tea;
        key.Construct(&ctx);
        hasher.Construct(&ctx);
        sig.Construct();
        tea.Construct();
        void* stream = m_pStream;
        uint8_t* tail = static_cast<uint8_t*>(samp::crt::New(0x80));
        VThis<int>(stream, 0x18, -0x80L, 2);   // SEEK_END
        uint32_t end = static_cast<uint32_t>(VThis<long>(m_pStream, 0x1C));
        VThis<size_t>(m_pStream, 0x08, tail, 0x80);
        VThis<int>(m_pStream, 0x14, static_cast<long>(m_header.m_halfSize * 2 + 0x10));
        uint8_t* chunk = static_cast<uint8_t*>(samp::crt::New(0x2800));
        for (uint32_t pos = m_header.m_halfSize * 2 + 0x10; pos < end;) {
            uint32_t n = static_cast<uint32_t>(VThis<size_t>(m_pStream, 0x08, chunk, 0x2800));
            uint32_t next = n + pos;
            hasher.AddData(next > end ? end - pos : n, chunk);
            pos = next;
        }
        samp::crt::Delete(chunk);
        key.Import(0x94u, reinterpret_cast<const uint8_t*>(samp::VA(0x100E9940)), 0xAA);
        sig.Set(0x80u, tail);
        BOOL ok = sig.Verify(&hasher, &key);
        samp::crt::Delete(tail);
        m_signatureMask = static_cast<uint32_t>(-ok);   // mask: −1 if the signature is valid
        uint32_t count = m_nEntryCount;
        VThis<int>(m_pStream, 0x14, static_cast<long>(end - count * 8));
        VThis<long>(m_pStream, 0x1C);
        VThis<size_t>(m_pStream, 0x04, m_entries, 8u, m_nEntryCount);
        VThis<long>(m_pStream, 0x1C);
        tea.SetKey(reinterpret_cast<const uint8_t*>(samp::VA(0x100E99D4)), 0xAA);
        tea.Decrypt(m_nEntryCount * 8, reinterpret_cast<uint8_t*>(m_entries));
        for (uint32_t i = 0; i < m_nEntryCount; ++i)
            m_root.Insert(&m_entries[i]);
        m_bIndexLoaded = 1;
        tea.Destruct();
        sig.Destruct();
        hasher.Destruct();
        key.Destruct();
        ctx.Destruct();
    }
    // 0x100646D0: finds an entry's node by name hash (this is the file's "index") or returns −1. An obfuscated check from the original: if the entry
    // sits in the slot whose number is computed from its own handle, the result is −1.
    intptr_t CArchiveFS_FindFile(uint32_t hash) {
        if (!m_bIndexLoaded) LoadEntries();
        CEntryNode* root = &m_root;
        CEntryNode* n;
        uint32_t k = root->m_pEntry->hash;
        if (hash == k) {
            n = root;
        } else {
            n = hash < k ? root->m_pLess : root->m_pGreater;
            if (!n) return -1;
            n = n->Find(hash);
        }
        if (!n) return -1;
        CArchiveEntry* e = n->m_pEntry;
        uint32_t slot = ((m_signatureMask & e->hash) ^ ((e->desc ^ 0x1000000) >> 0x13)) & 0xFF;
        if (e == &m_entries[slot]) return -1;   // same as in the original (jne -> found)
        return reinterpret_cast<intptr_t>(n);
    }
    // 0x10064750: by name: lowercase (samp's CRT), then hash.
    intptr_t CArchiveFS_FindFileByName(const char* name) {
        if (!m_bIndexLoaded) LoadEntries();
        char buf[0x104];
        std::strcpy(buf, name);
        samp::crt::StrLwr(buf);
        uint32_t h = HashName(buf);
        return VThis<intptr_t>(this, 0x1C, h);
    }
    // 0x10064110: name hash, Bob Jenkins' lookup2 (a = b = decoded 0x10102778, c = 0x12345678).
    uint32_t HashName(const char* name) { return samp::Thiscall<uint32_t>(0x10064110, this, name); }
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
        CArchiveEntry* e = node->m_pEntry;
        uint32_t lo = ((e->desc ^ 0x3D3E7) & 0x7FFFF) << 5 | ((e->desc ^ 0xC7FFFFFFu) >> 0x1B);
        return lo ^ ((m_signatureMask >> 8) & (e->hash >> 8));
    }
    // 0x100647F0: file data (cached in the tree node). The offset is the sum of the blocks (0x800 each) of the entry chain from the first one;
    // the XTEA key is 16 bytes of the entry table at offset e->hash % (count×8 − 16).
    void* CArchiveFS_GetFileData(CEntryNode* node) {
        CXTEA tea;
        tea.Construct();
        CArchiveEntry* e = node->m_pEntry;
        uint32_t e0 = e->hash;
        uint32_t desc = Deobf13(e->desc) ^ (e0 & m_signatureMask);
        if (void* cached = node->m_pData) {
            tea.Destruct();
            return cached;
        }
        uint32_t size = desc >> 8;
        node->m_pData = samp::crt::New(RoundUp800(size));
        uint32_t first = (m_header.m_versionKey >> 5) & 0xFF;
        uint32_t offset = m_header.m_halfSize * 2 + 0x10;
        if ((desc & 0xFF) != first) {
            uint32_t d = desc;
            do {
                uint32_t idx = d & 0xFF;
                CArchiveEntry* p = &m_entries[idx];
                d = Deobf13(p->desc) ^ (m_signatureMask & p->hash);
                offset += RoundUp800(d >> 8);
            } while ((d & 0xFF) != first);
        }
        VThis<int>(m_pStream, 0x14, static_cast<long>(offset));
        uint32_t keyOff = e0 % (m_nEntryCount * 8 - 0x10);
        tea.SetKey(reinterpret_cast<uint8_t*>(m_entries) + keyOff, 0);
        uint8_t* data = static_cast<uint8_t*>(node->m_pData);
        for (uint32_t i = 0; i < size; i += 0x800) {
            VThis<size_t>(m_pStream, 0x08, data + i, 0x800);
            tea.Decrypt(0x800u, data + i);
        }
        void* result = node->m_pData;
        tea.Destruct();
        return result;
    }
    // 0x100649E0: drop a file's cached data.
    void CArchiveFS_FreeFileData(CEntryNode* node) {
        if (node->m_pData) {
            samp::crt::Delete(node->m_pData);
            node->m_pData = nullptr;
        }
    }
};
VALIDATE_SIZE(CArchiveFS, 0x935);
#pragma pack(pop)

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
