// The reply to ID_AUTH_KEY and the client serial (GPCI) sent in ClientJoin: 0x10056F60–0x10056FB0, 0x1005F860.
// Everything between 0x100550B0 and 0x10056F50 is dead code: RakNet's TCPInterface and TelnetTransport (nobody calls their factories
// 0x100374E0, 0x10037750, 0x10037880, 0x1002A090). list_unrebuilt.py still lists them because their vtables sit next to live ones.
#include <cstring>
#include "../Globals.h"
#include "../core/Hook.h"
#include "../game/CGame.h"
#include "AuthKey.h"
#include "TTMath.h"

namespace {
struct SHA1 {
    alignas(4) uint8_t state[0x68];
    SHA1() { samp::Thiscall<void*>(0x100633D0, state); }                  // SHA1::SHA1
    ~SHA1() { samp::Thiscall<void>(0x10063360, state); }                  // SHA1::~SHA1
    void Digest(const char* text, uint32_t (&digest)[5]) {
        samp::Thiscall<void>(0x10063BB0, state, text, static_cast<unsigned>(strlen(text)));   // SHA1::Input
        samp::Thiscall<bool>(0x10063AF0, state, digest);                  // SHA1::Result
    }
};
template <class R, class... A> R VCallArchive(uintptr_t slot, A... args) {
    void* archive = samp::Var<void*>(samp::addr::pArchive);
    return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(archive))[slot / 4](archive, args...);
}
constexpr uint32_t kAuthFileHash = 0xBADDEA6B;   // a file in samp.saa whose first 100 bytes are the key
constexpr uintptr_t kGtaCode = 0x4D3AA0;         // 20 bytes of gta_sa.exe code, also part of the key
} // namespace

// 0x10056F60
int __cdecl raknet::NibbleToHex(int nibble) {
    const int c = nibble + '0';
    return c > '9' ? c + 7 : c;
}
// 0x10056F70
void __cdecl raknet::DigestToHex(char* out, const uint8_t* digest) {
    int i = 0;
    for (; i < 40; ++digest) {
        out[i++] = static_cast<char>(NibbleToHex(*digest >> 4));
        out[i++] = static_cast<char>(NibbleToHex(*digest & 0xF));
    }
    out[i] = 0;
}
// 0x10056FB0: no reply is written without the game or a ped. The camera and the distance to the ped don't affect the result.
void __cdecl raknet::GenerateAuthKeyResponse(char* out, const char* key) {
    SHA1 sha;
    if (!samp::pGame() || !samp::Cdecl<void*>(0x100B33D0)) return;   // game::FindPlayerPedGta
    samp::pGame()->m_pCamera->SetPosition(1093.0f, -2036.0f, 90.0f, 0.0f, 0.0f, 0.0f);
    samp::pGame()->m_pCamera->LookAt(384.0f, -1557.0f, 20.0f, 2);
    uint32_t digest[5] = {};
    sha.Digest(key, digest);
    auto* bytes = reinterpret_cast<uint8_t*>(digest);
    void* ped = samp::Thiscall<void*>(0x10001010, samp::pGame());          // CGame::FindPlayerPed
    samp::Thiscall<double>(0x1009EA80, ped);                               // CEntity::GetDistanceFromLocalPlayerPed

    const int index = VCallArchive<int>(0x1C, kAuthFileHash);              // GetFileIndex
    if (index != -1) {
        const uint8_t* file = VCallArchive<const uint8_t*>(0x14, index);   // GetFileData
        constexpr uint8_t kGroupXor[4] = {0x2F, 0x45, 0x6F, 0xDB};
        for (int i = 0; i < 20; ++i)
            for (int k = 0; k < 100; ++k) bytes[i] ^= file[k] ^ kGroupXor[i / 5];
        samp::Cdecl<void>(0x100A9C30, kGtaCode, 20);                       // game::UnprotectMemory
        uint8_t code[20];
        memcpy(code, reinterpret_cast<const void*>(kGtaCode), sizeof(code));
        for (int i = 0; i < 20; ++i) bytes[i] ^= code[i];
    }
    DigestToHex(out, bytes);
}
// 0x1005F860: SHA-1 of the key with its bit pairs swapped, taken as a number, times multiplier, in hex. Without CNetGame the multiplier is 1 less.
void __cdecl raknet::GenerateGPCI(char* out, const char* key, uint32_t multiplier) {
    SHA1 sha;
    uint32_t digest[5] = {};
    sha.Digest(key, digest);
    auto* bytes = reinterpret_cast<uint8_t*>(digest);
    for (int i = 0; i < 20; ++i) {   // within each nibble, the larger bit pair goes to the top
        const unsigned b0 = bytes[i] & 3, b1 = bytes[i] >> 2 & 3, b2 = bytes[i] >> 4 & 3, b3 = bytes[i] >> 6;
        const unsigned low = b0 > b1 ? b0 << 2 | b1 : b1 << 2 | b0;
        const unsigned high = b2 > b3 ? b2 << 2 | b3 : b3 << 2 | b2;
        bytes[i] = static_cast<uint8_t>(high << 4 | low);
    }
    if (!samp::pNetGame()) --multiplier;
    char hex[41];
    DigestToHex(hex, bytes);
    ttmath::UInt100 number;
    number.FromString(hex, 16, nullptr, nullptr);
    number.MulInt(multiplier);
    msvc71::string text;
    strcpy(out, number.ToStringValue(&text, 16)->c_str());
    text.tidy();
}

void InjectAuthKeyHooks() {
    RH_FN("RakNet::NibbleToHex", 0x10056F60, &raknet::NibbleToHex);
    RH_FN("RakNet::DigestToHex", 0x10056F70, &raknet::DigestToHex);
    RH_FN("RakNet::GenerateAuthKeyResponse", 0x10056FB0, &raknet::GenerateAuthKeyResponse);
    RH_FN("RakNet::GenerateGPCI", 0x1005F860, &raknet::GenerateGPCI);
}
