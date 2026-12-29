// SA-MP's own network code around RakNet: encrypting outgoing datagrams, registering RPCs,
// replying to ClientCheck and small pool helpers.
#include "CNetGame.h"
#include "CLocalPlayer.h"
#include "Pools.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../raknet/BitStream.h"
#include "../raknet/RakClient.h"
#include <cstring>

using raknet::BitStream;

namespace net {

// Encryption key: server port ^ 0xCCCC (the low byte is used for odd bytes).
inline uint16_t& EncryptionKey() { return samp::Var<uint16_t>(0x10118A50); }
// Byte substitution table (256 values).
inline const uint8_t* EncryptionTable() { return reinterpret_cast<const uint8_t*>(samp::VA(0x100FE4E8)); }

// 0x1001EFD0: called from CNetGame::CNetGame.
void __cdecl InitEncryption(uint16_t serverPort) {
    EncryptionKey() = static_cast<uint16_t>(serverPort ^ 0xCCCC);
}

// 0x1001EEF0: check byte: XOR of the bytes masked with 0xAA.
uint8_t __cdecl EncryptChecksum(const uint8_t* data, int len) {
    uint8_t sum = 0;
    for (int i = 0; i < len; ++i) sum ^= data[i] & 0xAA;
    return sum;
}

// 0x1001EF20: table substitution, then XOR: even bytes with key0, odd bytes with key1.
void __cdecl EncryptBuffer(uint8_t key0, uint8_t key1, uint8_t* data, int len) {
    int odd = 0;
    for (int i = 0; i < len; ++i) {
        uint8_t b = EncryptionTable()[data[i]];
        data[i] = b;
        if (!odd) {
            b ^= key0;
            odd = 1;
        } else {
            b ^= key1;
            --odd;
        }
        data[i] = b;
    }
}

// 0x1001EF70: outgoing datagram: [checksum][data], the data is encrypted; it gets 1 byte longer.
void __cdecl EncryptPacket(uint8_t* out, const uint8_t* in, uint32_t* len) {
    uint8_t key = static_cast<uint8_t>(EncryptionKey());
    out[0] = EncryptChecksum(in, static_cast<int>(*len));
    std::memcpy(out + 1, in, *len);
    EncryptBuffer(0, key, out + 1, static_cast<int>(*len));
    ++*len;
}

// 0x1000E740: checksum of a memory block for the ClientCheck reply (mask 0xCC).
uint8_t __cdecl ClientCheckChecksum(const uint8_t* data, uint16_t len) {
    uint8_t sum = 0;
    for (uint32_t i = 0; i < len; ++i) sum ^= data[i] & 0xCC;
    return sum;
}

namespace {
int g_rpcClientCheck = 103;   // 0x100E5E90
}

// 0x10011640: reply to RPC ClientCheck: type, address, result.
void __cdecl SendClientCheckResponse(uint8_t type, uint32_t address, uint8_t result) {
    BitStream bs;
    bs.Write(type);
    bs.Write(address);
    bs.Write(result);
    samp::pNetGame()->m_pRakClient->RPC(&g_rpcClientCheck, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
}

// --- RPC registration (tables taken from the disassembly) ----------------------------------
struct RpcEntry { uintptr_t id; uintptr_t handler; };
#include "rpc/RpcTables.inc"

template <size_t N> void RegisterAll(raknet::RakClientInterface* rak, const RpcEntry (&t)[N]) {
    for (const RpcEntry& e : t)
        rak->RegisterAsRemoteProcedureCall(reinterpret_cast<int*>(samp::VA(e.id)), reinterpret_cast<void*>(samp::VA(e.handler)));
}
template <size_t N> void UnregisterAll(raknet::RakClientInterface* rak, const uintptr_t (&t)[N]) {
    for (uintptr_t id : t) rak->UnregisterAsRemoteProcedureCall(reinterpret_cast<int*>(samp::VA(id)));
}

// 0x10012100 / 0x1000E980 / 0x1001D9E0 / 0x10017A40. The handlers are the original's addresses, which our hooks sit on.
// 95 script RPCs are registered but only 94 are unregistered (same as in the original).
void __cdecl RegisterCoreRPCs(raknet::RakClientInterface* rak)     { RegisterAll(rak, kCoreRpcRegister); }
void __cdecl UnregisterCoreRPCs(raknet::RakClientInterface* rak)   { UnregisterAll(rak, kCoreRpcUnregister); }
void __cdecl RegisterScriptRPCs(raknet::RakClientInterface* rak)   { RegisterAll(rak, kScriptRpcRegister); }
void __cdecl UnregisterScriptRPCs(raknet::RakClientInterface* rak) { UnregisterAll(rak, kScriptRpcUnregister); }

} // namespace net

// 0x1000E130: the player is a bot (NPC). The limit is id <= 1004.
int CPlayerPool::IsNPCImpl(uint16_t id) {
    if (id > MAX_PLAYERS || !m_pObject[id]) return 0;
    return m_pObject[id]->m_bIsNPC;
}

// 0x1000E0E0: resets surfing (for the RPC that removes the vehicle we stand on).
void CLocalPlayer::ResetSurfingImpl() {
    m_nSurfingMode = 0;
    SetUnk2DA(0, 0);
}

void InjectRakNetGlueHooks() {
    RH_FN("RakNet::InitEncryption",        0x1001EFD0, &net::InitEncryption);
    RH_FN("RakNet::EncryptChecksum",       0x1001EEF0, &net::EncryptChecksum);
    RH_FN("RakNet::EncryptBuffer",         0x1001EF20, &net::EncryptBuffer);
    RH_FN("RakNet::EncryptPacket",         0x1001EF70, &net::EncryptPacket);
    RH_FN("Checksum",                      0x1000E740, &net::ClientCheckChecksum);
    RH_FN("SendClientCheckResponse",       0x10011640, &net::SendClientCheckResponse);
    RH_FN("RakNet::RegisterCoreRPCs",      0x10012100, &net::RegisterCoreRPCs);
    RH_FN("RakNet::UnregisterCoreRPCs",    0x1000E980, &net::UnregisterCoreRPCs);
    RH_FN("RakNet::RegisterScriptRPCs",    0x1001D9E0, &net::RegisterScriptRPCs);
    RH_FN("RakNet::UnregisterScriptRPCs",  0x10017A40, &net::UnregisterScriptRPCs);
    RH_METHOD("CPlayerPool::IsNPC",        0x1000E130, &CPlayerPool::IsNPCImpl);
    RH_METHOD("CLocalPlayer::ResetSurfing",0x1000E0E0, &CLocalPlayer::ResetSurfingImpl);
}
