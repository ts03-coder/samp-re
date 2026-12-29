// A minimal model of SA-MP's RakNet 2.x (from the PlayerID days, before SystemAddress).
// vtable slots were worked out from calls in samp.dll. Signatures marked [v] are confirmed,
// the others come from the RakNet 2.x sources.
#pragma once
#include "../core/Base.h"

namespace raknet {
class RakPeer;
struct RakNetStatisticsStruct;

#pragma pack(push, 1)
struct PlayerID {
    uint32_t binaryAddress;
    uint16_t port;

    // RakNetTypes.cpp
    const char* ToString(bool writePort) const;           // 0x10033060
    void SetBinaryAddress(const char* str);               // 0x100330E0
    bool operator==(const PlayerID& right) const;         // 0x10032FA0
    bool operator!=(const PlayerID& right) const;         // 0x10032FD0
    bool operator>(const PlayerID& right) const;          // 0x10033000
    bool operator<(const PlayerID& right) const;          // 0x10033030
};
VALIDATE_SIZE(PlayerID, 6);

// RakNet 2.x NetworkID: in peer-to-peer mode playerId is compared too.
struct NetworkID {
    PlayerID playerId;
    uint16_t localSystemId;

    NetworkID* Assign(const NetworkID& input);            // 0x10033100 operator=
    bool operator==(const NetworkID& right) const;        // 0x10033120
    bool operator!=(const NetworkID& right) const;        // 0x10033170
    bool operator>(const NetworkID& right) const;         // 0x100331C0
    bool operator<(const NetworkID& right) const;         // 0x10033220
};
VALIDATE_SIZE(NetworkID, 8);

inline const PlayerID& UnassignedPlayerID()   { return samp::Var<const PlayerID>(0x100FE778); }  // UNASSIGNED_PLAYER_ID
inline const NetworkID& UnassignedNetworkID() { return samp::Var<const NetworkID>(0x100FE780); } // UNASSIGNED_NETWORK_ID
#pragma pack(pop)

struct Packet {
    uint16_t   playerIndex;   // +0x00
    PlayerID   playerId;      // +0x02
    uint32_t   length;        // +0x08 (bytes)
    uint32_t   bitSize;       // +0x0C
    uint8_t*   data;          // +0x10 [v] UpdateNetwork reads [packet+0x10]
    bool       deleteData;    // +0x14
};
VALIDATE_OFFSET(Packet, data, 0x10);

// RPC handler parameters (RakNet 2.x). A handler is void __cdecl(RPCParameters*).
struct RPCParameters {
    uint8_t* input;                 // +0x00 [v]
    uint32_t numberOfBitsOfData;    // +0x04 [v]
    PlayerID sender;                // +0x08
    void*    recipient;
    void*    replyToSender;
};

class BitStream; // the original's implementation: ctor 0x1001F100, dtor 0x1001F190, ReadBits 0x1001F270

enum PacketPriority : int { SYSTEM_PRIORITY, HIGH_PRIORITY, MEDIUM_PRIORITY, LOW_PRIORITY };
enum PacketReliability : int { UNRELIABLE = 6, UNRELIABLE_SEQUENCED, RELIABLE, RELIABLE_ORDERED, RELIABLE_SEQUENCED };

// Calls through the vtable by offset, so that we don't depend on the exact order of
// declarations in the original RakClientInterface.
class RakClientInterface {
public:
    template <typename Ret, size_t Off, typename... Args>
    Ret VCall(Args... a) {
        auto vtbl = *reinterpret_cast<uintptr_t**>(this);
        return reinterpret_cast<Ret(__thiscall*)(RakClientInterface*, Args...)>(vtbl[Off / 4])(this, a...);
    }

    // [v] +0x04, called from CNetGame::UpdateConnecting: Connect(host, port, 0, 0, 2)
    bool Connect(const char* host, uint16_t serverPort, uint16_t clientPort, uint32_t depreciated, int threadSleepTimer) {
        return VCall<bool, 0x04>(host, static_cast<uint32_t>(serverPort), static_cast<uint32_t>(clientPort), depreciated, threadSleepTimer);
    }
    // [v] +0x08, Disconnect(0, 0) on a wrong password
    void Disconnect(uint32_t blockDuration, uint8_t orderingChannel) {
        VCall<void, 0x08>(blockDuration, static_cast<uint32_t>(orderingChannel));
    }
    // [~] +0x10, CNetGame::CNetGame passes the server password
    void SetPassword(const char* pass) { VCall<void, 0x10>(pass); }
    // [v] +0x18, all CLocalPlayer::Send*Sync, the AuthKey reply
    bool Send(BitStream* bs, PacketPriority prio, PacketReliability rel, char channel) {
        return VCall<bool, 0x18>(bs, prio, rel, static_cast<int>(channel));
    }
    // [v] +0x64, ClientJoin / UpdateScoresPingsIPs: RPC(&id, bs, HIGH_PRIORITY, RELIABLE, 0, false)
    bool RPC(int* uniqueID, BitStream* bs, PacketPriority prio, PacketReliability rel, char channel, bool shiftTimestamp) {
        return VCall<bool, 0x64>(uniqueID, bs, prio, rel, static_cast<int>(channel), static_cast<uint32_t>(shiftTimestamp));
    }
    // [v] +0x20 / +0x24, the receive loop in CNetGame::UpdateNetwork
    Packet* Receive() { return VCall<Packet*, 0x20>(); }
    void DeallocatePacket(Packet* p) { VCall<void, 0x24>(p); }
    // [v] +0x48 / +0xCC, the CNetStats window
    bool IsConnected() { return VCall<bool, 0x48>(); }
    void* GetStatistics() { return VCall<void*, 0xCC>(); }   // RakNetStatistics*
    // [v] +0x58, registering an RPC: (int* uniqueID, handler)
    void RegisterAsRemoteProcedureCall(int* id, void* handler) { VCall<void, 0x58>(id, handler); }
    // [v] +0x60, unregistering an RPC
    void UnregisterAsRemoteProcedureCall(int* id) { VCall<void, 0x60>(id); }
};

// Free functions of the RakNet/SA-MP network layer, called through their original addresses.
namespace orig {
inline void UnregisterCoreRPCs(raknet::RakClientInterface* rak) { samp::Cdecl<void>(0x1000E980, rak); }
inline void RegisterCoreRPCs(raknet::RakClientInterface* rak) { samp::Cdecl<void>(0x10012100, rak); }
inline void UnregisterScriptRPCs(raknet::RakClientInterface* rak) { samp::Cdecl<void>(0x10017A40, rak); }
inline void RegisterScriptRPCs(raknet::RakClientInterface* rak) { samp::Cdecl<void>(0x1001D9E0, rak); }
inline void InitEncryption(uint16_t serverPort) { samp::Cdecl<void>(0x1001EFD0, serverPort); }
inline uint32_t GetTime() { return samp::Cdecl<uint32_t>(0x1002E0B0); }
inline int64_t GetTimeNS() { return samp::Cdecl<int64_t>(0x1002E110); }
inline void* ConstructRakClient(void* memory) { return samp::Thiscall<void*>(0x10034460, memory); }
inline void StatisticsToString(const RakNetStatisticsStruct* s, char* out, int verbosity) {
    samp::Cdecl<void>(0x10035ED0, s, out, verbosity);
}
inline RakClientInterface* GetRakClientInterface() { return samp::Cdecl<RakClientInterface*>(0x10037170); }
inline void DestroyRakClientInterface(RakClientInterface* client) { samp::Cdecl<void>(0x10037680, client); }
inline void ProcessNetworkPacket(unsigned binaryAddress, uint16_t port, const char* data, int length, RakPeer* rakPeer) {
    samp::Stdcall<void>(0x1003ED00, binaryAddress, port, data, length, rakPeer);
}
inline void RakSleep(unsigned ms) { samp::Cdecl<void>(0x10043360, ms); }
inline void seedMT(uint32_t seed) { samp::Cdecl<void>(0x10043370, seed); }
inline uint32_t randomMT() { return samp::Cdecl<uint32_t>(0x100434C0); }
inline void GenerateAuthKeyResponse(char* out, const char* key) { samp::Cdecl<void>(0x10056FB0, out, key); }
inline void GenerateGPCI(char* out, const char* key, uint32_t multiplier) { samp::Cdecl<void>(0x1005F860, out, key, multiplier); }
}

// Outgoing RPCs (IDs are passed by pointer, as in RakNet 2.x).
enum RpcId : int {
    RPC_ClientJoin           = 25,
    RPC_UpdateScoresPingsIPs = 155,
};

// SA-MP 0.3.7 packet IDs (RakNet 2.x numbering, changed by SA-MP).
enum PacketId : uint8_t {
    ID_AUTH_KEY                       = 12,
    ID_CONNECTION_ATTEMPT_FAILED      = 29,
    ID_NO_FREE_INCOMING_CONNECTIONS   = 31,
    ID_DISCONNECTION_NOTIFICATION     = 32,
    ID_CONNECTION_LOST                = 33,
    ID_CONNECTION_REQUEST_ACCEPTED    = 34,
    ID_FAILED_INITIALIZE_ENCRIPTION   = 35,
    ID_CONNECTION_BANNED              = 36,
    ID_INVALID_PASSWORD               = 37,
    ID_TIMESTAMP                      = 40,
    ID_VEHICLE_SYNC                   = 200,
    ID_RCON_COMMAND                   = 201,
    ID_AIM_SYNC                       = 203,
    ID_WEAPONS_UPDATE                 = 204, // [v] CLocalPlayer::SendWeaponsUpdate (weapon slots)
    ID_STATS_UPDATE                   = 205, // [v] CLocalPlayer::SendStatsUpdate (money, drunk level)
    ID_BULLET_SYNC                    = 206,
    ID_PLAYER_SYNC                    = 207,
    ID_MARKERS_SYNC                   = 208,
    ID_UNOCCUPIED_SYNC                = 209,
    ID_TRAILER_SYNC                   = 210,
    ID_PASSENGER_SYNC                 = 211,
    ID_SPECTATOR_SYNC                 = 212,
};

} // namespace raknet
