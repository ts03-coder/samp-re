// Game layer helpers (0x100B2FF0–0x100B3570): CTxdStore, CSprite2d, the memory reader,
// GTA pools (ped/vehicle/object <-> handle), model checks.
#include "../CGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include <cmath>

namespace {
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }   // a gta_sa.exe address
inline void* GetModelInfo(int model) { return samp::Stdcall<void*>(0x100A71B0, model); }
}

namespace game {
// ---- CTxdStore ----
// 0x100B2FF0 — CTxdStore::FindTxdSlot.
int __cdecl TxdFindSlot(const char* name) { return samp::Cdecl<int>(0x731850, name); }
// 0x100B3010 — CTxdStore::AddTxdSlot.
int __cdecl TxdAddSlot(const char* name) { return samp::Cdecl<int>(0x731C80, name); }
// 0x100B3030 — CTxdStore::LoadTxd(slot, path) → bool.
int __cdecl TxdLoad(int slot, const char* path) { return samp::Cdecl<uint8_t>(0x7320B0, slot, path); }
// 0x100B3060 / 0x100B3070 — CTxdStore::AddRef / RemoveRef.
int __cdecl TxdAddRef(int slot) { return samp::Cdecl<int>(0x731A00, slot); }
int __cdecl TxdRemoveRef(int slot) { return samp::Cdecl<int>(0x731A30, slot); }
// 0x100B3080 / 0x100B3090 — CTxdStore::PushCurrentTxd / PopCurrentTxd.
int __cdecl TxdPushCurrent() { return samp::Cdecl<int>(0x7316A0); }
int __cdecl TxdPopCurrent() { return samp::Cdecl<int>(0x7316B0); }
// 0x100B30A0 — CTxdStore::SetCurrentTxd.
int __cdecl TxdSetCurrent(int slot) { return samp::Cdecl<int>(0x7319C0, slot); }
// 0x100B30B0: texture by name through a temporary CSprite2d (SetTexture).
void* __cdecl SpriteTextureRead(const char* name) {
    void* tex = nullptr;
    samp::Thiscall<void>(0x727270, &tex, name);
    return tex;
}
// 0x100B30D0: CSprite2d::Delete on a copy of the pointer.
int __cdecl TextureDestroy(void* tex) {
    void* sprite = tex;
    return samp::Thiscall<int>(0x7281E0, &sprite);
}
// 0x100B30F0: deletes a TXD by name (CTxdStore 0x731CD0).
int __cdecl TxdRemoveByName(const char* name) {
    int slot = TxdFindSlot(name);
    if (slot == -1) return -1;
    return samp::Cdecl<int>(0x731CD0, slot);
}
// 0x100B3120 / 0x100B3140: 0x731E90 / 0x731CD0 for a slot (except -1).
int __cdecl TxdUnk_100B3120(int slot) { return slot != -1 ? samp::Cdecl<int>(0x731E90, slot) : slot; }
int __cdecl TxdUnk_100B3140(int slot) { return slot != -1 ? samp::Cdecl<int>(0x731CD0, slot) : slot; }
// 0x100B3160: CTxdStore::GetNumRefs (-1 for -1).
int __cdecl TxdGetNumRefs(int slot) { return slot != -1 ? samp::Cdecl<int>(0x731AA0, slot) : -1; }

// 0x100B3190: asin (_CIasin from the original CRT).
double __cdecl Asin(float v) { return std::asin(static_cast<double>(v)); }

// ---- world and pools ----
// 0x100B3280: jumps to 0x56BA00 with the same arguments.
__declspec(naked) void Unk_100B3280() {
    __asm {
        mov eax, 0x56BA00
        jmp eax
    }
}
// 0x100B3290 / 0x100B32B0 — CWorld::Add / CWorld::Remove.
int __stdcall WorldAdd(void* e) { return samp::Cdecl<int>(0x563220, e); }
int __stdcall WorldRemove(void* e) { return samp::Cdecl<int>(0x563280, e); }
// 0x100B32D0: empty.
void __cdecl Unk_100B32D0() {}
// 0x100B32E0 / 0x100B3310: ped pool (0xB74490): ped by handle / handle of a ped (0x4442D0).
void* __stdcall GetPedFromRef(int h) { return samp::Thiscall<void*>(0x404910, Abs<void*>(0xB74490), h); }
int __stdcall Unk_100B3310(int h) { return samp::Thiscall<int>(0x4442D0, Abs<void*>(0xB74490), h); }
// 0x100B3340 / 0x100B3370: vehicle pool (0xB74494): vehicle by handle / handle of a vehicle.
void* __stdcall GetVehicleFromRef(int h) { return samp::Thiscall<void*>(0x4048E0, Abs<void*>(0xB74494), h); }
int __stdcall GetVehicleRef(void* v) { return samp::Thiscall<int>(0x424160, Abs<void*>(0xB74494), v); }
// 0x100B33A0: object pool (0xB7449C), by handle.
void* __stdcall GetObjectFromHandle(int h) { return samp::Thiscall<void*>(0x465040, Abs<void*>(0xB7449C), h); }
// 0x100B33D0 — FindPlayerPed (0xB7CD98).
void* __cdecl FindPlayerPedGta() { return Abs<void*>(0xB7CD98); }
// 0x100B33E0 / 0x100B3400 / 0x100B3420: object arrays of pools 0xB74498 / 0xB744A0 / 0xB7449C.
void* __cdecl PoolObjects_B74498() { return *Abs<void**>(0xB74498); }
void* __cdecl PoolObjects_B744A0() { return *Abs<void**>(0xB744A0); }
void* __cdecl PoolObjects_B7449C() { return *Abs<void**>(0xB7449C); }
// 0x100B3440 / 0x100B3470: counts the non-zero bytes after pool->objects. Same as in the original, these are bytes
// of the CPool structure itself, not of its usage map.
static int CountPoolBytes(CPoolGta* pool) {
    const auto* bytes = reinterpret_cast<const uint8_t*>(&pool->slots);
    int n = 0, size = pool->size;
    for (int i = 0; i < size; ++i)
        if (bytes[i]) ++n;
    return n;
}
int __cdecl Unk_100B3440() { return CountPoolBytes(Abs<CPoolGta*>(0xB7449C)); }
int __cdecl Unk_100B3470() { return CountPoolBytes(Abs<CPoolGta*>(0xC8800C)); }
// 0x100B34A0: is there a GTA object with this model.
bool __cdecl IsObjectModelUsed(int model) {
    auto* e = static_cast<CObjectGta*>(PoolObjects_B7449C());
    for (int i = 0; i < 3000; ++i, ++e) {
        if (!e) continue;
        uintptr_t vt = e->vtable;
        if (vt && vt != kPlaceableVtable && e->modelIndex == model) return true;
    }
    return false;
}
// 0x100B3500: thiscall 0x403EC0(a, b).
int __cdecl Unk_100B3500(void* self, int a) { return samp::Thiscall<int>(0x403EC0, self, a); }
// 0x100B3520: the model info exists.
int __stdcall IsModelInfoPresent(int model) { return GetModelInfo(model) ? 1 : 0; }
// 0x100B3540: is a ped model (0..30000, vtable CPedModelInfo 0x85BDC0).
int __stdcall IsPedModel(int model) {
    if (model < 0 || model > 30000) return 0;
    void* mi = GetModelInfo(model);
    return mi && *static_cast<uintptr_t*>(mi) == 0x85BDC0 ? 1 : 0;
}
// 0x100B3570: free model slots (null pointers in 0xA9C068…0xAAE948).
int __cdecl FreeIdeSlots() {
    int n = 0;
    for (uintptr_t p = 0xA9C068; p != 0xAAE948; p += 4)
        if (!Abs<int>(p)) ++n;
    return n;
}
} // namespace game

// ---- memory reader ----
#pragma pack(push, 1)
class CMemReader {
public:
    CMemReader* Construct(uint8_t* buf, int size);   // 0x100B31A0
    float    ReadFloat();                            // 0x100B31D0
    int      ReadInt();                              // 0x100B31F0
    uint8_t  ReadByte();                             // 0x100B3210
    int      Skip(int n);                            // 0x100B3230
    void     Reset();                                // 0x100B3260
    uint8_t  IsEnd();                                // 0x100B3270
    CMemReader* ScalarDelete(uint8_t flags);         // 0x100B6030 (frees the buffer if it owns it)
private:
    void Read(void* dst, int n) { samp::Thiscall<void>(0x100BB050, this, dst, n); }

    uint8_t* m_pBuffer;       // +0x00
    int      m_nPosition;     // +0x04
    int      m_nSize;         // +0x08
    uint8_t  m_bEnd;          // +0x0C reached the end
    uint8_t  m_bOwnsBuffer;   // +0x0D
    int      m_nUnkE;         // +0x0E
    int      m_nUnk12;        // +0x12
    uint8_t  m_byteUnk16;     // +0x16
};
#pragma pack(pop)
CMemReader* CMemReader::Construct(uint8_t* buf, int size) {
    m_pBuffer = buf;
    m_nSize = size;
    m_nPosition = 0;
    m_bEnd = 0;
    m_bOwnsBuffer = 0;
    m_byteUnk16 = 0;
    m_nUnk12 = 0;
    m_nUnkE = 0;
    return this;
}
float CMemReader::ReadFloat() {
    float v = 0;
    Read(&v, 4);
    return v;
}
int CMemReader::ReadInt() {
    int v = 0;
    Read(&v, 4);
    return v;
}
uint8_t CMemReader::ReadByte() {
    uint8_t v = 0;
    Read(&v, 1);
    return v;
}
int CMemReader::Skip(int n) {
    unsigned pos = static_cast<unsigned>(m_nPosition + n);
    unsigned size = static_cast<unsigned>(m_nSize);
    if (pos < size) {
        m_nPosition = static_cast<int>(pos);
        return static_cast<int>(pos);
    }
    m_nPosition = static_cast<int>(size);
    m_bEnd = 1;
    return static_cast<int>(size);
}
void CMemReader::Reset() {
    m_nPosition = 0;
    m_bEnd = 0;
}
uint8_t CMemReader::IsEnd() { return m_bEnd; }
CMemReader* CMemReader::ScalarDelete(uint8_t flags) {
    if (m_bOwnsBuffer && m_pBuffer) {
        samp::Cdecl<void>(0x100C7275, m_pBuffer);   // crt::Free samp.dll
        m_pBuffer = nullptr;
    }
    if (flags & 1) samp::Cdecl<void>(0x100C6CC3, this);   // crt::Delete samp.dll
    return this;
}

void InjectTxdAndPoolsHooks() {
    RH_FN("game::TxdFindSlot",          0x100B2FF0, &game::TxdFindSlot);
    RH_FN("game::TxdAddSlot",           0x100B3010, &game::TxdAddSlot);
    RH_FN("game::TxdLoad",              0x100B3030, &game::TxdLoad);
    RH_FN("game::TxdAddRef",            0x100B3060, &game::TxdAddRef);
    RH_FN("game::TxdRemoveRef",         0x100B3070, &game::TxdRemoveRef);
    RH_FN("game::TxdPushCurrent",       0x100B3080, &game::TxdPushCurrent);
    RH_FN("game::TxdPopCurrent",        0x100B3090, &game::TxdPopCurrent);
    RH_FN("game::TxdSetCurrent",        0x100B30A0, &game::TxdSetCurrent);
    RH_FN("game::SpriteTextureRead",    0x100B30B0, &game::SpriteTextureRead);
    RH_FN("game::TextureDestroy",       0x100B30D0, &game::TextureDestroy);
    RH_FN("game::TxdRemoveByName",      0x100B30F0, &game::TxdRemoveByName);
    RH_FN("game::TxdUnk_100B3120",      0x100B3120, &game::TxdUnk_100B3120);
    RH_FN("game::TxdUnk_100B3140",      0x100B3140, &game::TxdUnk_100B3140);
    RH_FN("game::TxdGetNumRefs",        0x100B3160, &game::TxdGetNumRefs);
    RH_FN("game::Asin",                 0x100B3190, &game::Asin);
    RH_METHOD("CMemReader::Construct",  0x100B31A0, &CMemReader::Construct);
    RH_METHOD("CMemReader::ReadFloat",  0x100B31D0, &CMemReader::ReadFloat);
    RH_METHOD("CMemReader::ReadInt",    0x100B31F0, &CMemReader::ReadInt);
    RH_METHOD("CMemReader::ReadByte",   0x100B3210, &CMemReader::ReadByte);
    RH_METHOD("CMemReader::Skip",       0x100B3230, &CMemReader::Skip);
    RH_METHOD("CMemReader::Reset",      0x100B3260, &CMemReader::Reset);
    RH_METHOD("CMemReader::IsEnd",      0x100B3270, &CMemReader::IsEnd);
    RH_METHOD("CMemReader::ScalarDelete", 0x100B6030, &CMemReader::ScalarDelete);
    RH_FN("game::Unk_100B3280",         0x100B3280, &game::Unk_100B3280);
    RH_FN("game::WorldAdd",             0x100B3290, &game::WorldAdd);
    RH_FN("game::WorldRemove",          0x100B32B0, &game::WorldRemove);
    RH_FN("game::Unk_100B32D0",         0x100B32D0, &game::Unk_100B32D0);
    RH_FN("game::GetPedFromRef",        0x100B32E0, &game::GetPedFromRef);
    RH_FN("game::Unk_100B3310",         0x100B3310, &game::Unk_100B3310);
    RH_FN("game::GetVehicleFromRef",    0x100B3340, &game::GetVehicleFromRef);
    RH_FN("game::GetVehicleRef",        0x100B3370, &game::GetVehicleRef);
    RH_FN("game::GetObjectFromHandle",  0x100B33A0, &game::GetObjectFromHandle);
    RH_FN("game::FindPlayerPedGta",     0x100B33D0, &game::FindPlayerPedGta);
    RH_FN("game::PoolObjects_B74498",   0x100B33E0, &game::PoolObjects_B74498);
    RH_FN("game::PoolObjects_B744A0",   0x100B3400, &game::PoolObjects_B744A0);
    RH_FN("game::PoolObjects_B7449C",   0x100B3420, &game::PoolObjects_B7449C);
    RH_FN("game::Unk_100B3440",         0x100B3440, &game::Unk_100B3440);
    RH_FN("game::Unk_100B3470",         0x100B3470, &game::Unk_100B3470);
    RH_FN("game::IsObjectModelUsed",    0x100B34A0, &game::IsObjectModelUsed);
    RH_FN("game::Unk_100B3500",         0x100B3500, &game::Unk_100B3500);
    RH_FN("game::IsModelInfoPresent",   0x100B3520, &game::IsModelInfoPresent);
    RH_FN("game::IsPedModel",           0x100B3540, &game::IsPedModel);
    RH_FN("game::FreeIdeSlots",         0x100B3570, &game::FreeIdeSlots);
}
