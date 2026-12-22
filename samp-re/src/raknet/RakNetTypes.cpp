// RakNet 2.x RakNetTypes.cpp: PlayerID and NetworkID (0x10032FA0–0x10033271).
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "RakClient.h"

namespace {
char* ToStringBuffer() { return reinterpret_cast<char*>(samp::VA(0x10118AA0)); }   // static char str[22]
bool PeerToPeerMode() { return samp::Var<bool>(0x10118A9C); }                      // NetworkID::peerToPeerMode
}

// 0x10032FA0
bool raknet::PlayerID::operator==(const PlayerID& right) const {
    return binaryAddress == right.binaryAddress && port == right.port;
}
// 0x10032FD0
bool raknet::PlayerID::operator!=(const PlayerID& right) const {
    return binaryAddress != right.binaryAddress || port != right.port;
}
// 0x10033000
bool raknet::PlayerID::operator>(const PlayerID& right) const {
    return binaryAddress > right.binaryAddress || (binaryAddress == right.binaryAddress && port > right.port);
}
// 0x10033030
bool raknet::PlayerID::operator<(const PlayerID& right) const {
    return binaryAddress < right.binaryAddress || (binaryAddress == right.binaryAddress && port < right.port);
}
// 0x10033060
const char* raknet::PlayerID::ToString(bool writePort) const {
    char* str = ToStringBuffer();
    strcpy(str, samp::Stdcall<const char*>(samp::Var<uintptr_t>(0x100E5444), binaryAddress));   // inet_ntoa
    if (writePort) {
        strcat(str, ":");
        samp::Cdecl<char*>(0x100C9395, static_cast<int>(port), str + strlen(str), 10);         // _itoa
    }
    return str;
}
// 0x100330E0
void raknet::PlayerID::SetBinaryAddress(const char* str) {
    binaryAddress = samp::Stdcall<uint32_t>(samp::Var<uintptr_t>(0x100E5440), str);            // inet_addr
}

// 0x10033100
raknet::NetworkID* raknet::NetworkID::Assign(const NetworkID& input) {
    playerId.binaryAddress = input.playerId.binaryAddress;
    playerId.port = input.playerId.port;
    localSystemId = input.localSystemId;
    return this;
}
// 0x10033120
bool raknet::NetworkID::operator==(const NetworkID& right) const {
    if (PeerToPeerMode()) return playerId == right.playerId && localSystemId == right.localSystemId;
    return localSystemId == right.localSystemId;
}
// 0x10033170
bool raknet::NetworkID::operator!=(const NetworkID& right) const {
    if (PeerToPeerMode()) return playerId != right.playerId || localSystemId != right.localSystemId;
    return localSystemId != right.localSystemId;
}
// 0x100331C0
bool raknet::NetworkID::operator>(const NetworkID& right) const {
    if (PeerToPeerMode())
        return playerId > right.playerId || (playerId == right.playerId && localSystemId > right.localSystemId);
    return localSystemId > right.localSystemId;
}
// 0x10033220
bool raknet::NetworkID::operator<(const NetworkID& right) const {
    if (PeerToPeerMode())
        return playerId < right.playerId || (playerId == right.playerId && localSystemId < right.localSystemId);
    return localSystemId < right.localSystemId;
}

void InjectRakNetTypesHooks() {
    RH_METHOD("PlayerID::operator==", 0x10032FA0, &raknet::PlayerID::operator==);
    RH_METHOD("PlayerID::operator!=", 0x10032FD0, &raknet::PlayerID::operator!=);
    RH_METHOD("PlayerID::operator>", 0x10033000, &raknet::PlayerID::operator>);
    RH_METHOD("PlayerID::operator<", 0x10033030, &raknet::PlayerID::operator<);
    RH_METHOD("PlayerID::ToString", 0x10033060, &raknet::PlayerID::ToString);
    RH_METHOD("PlayerID::SetBinaryAddress", 0x100330E0, &raknet::PlayerID::SetBinaryAddress);
    RH_METHOD("NetworkID::operator=", 0x10033100, &raknet::NetworkID::Assign);
    RH_METHOD("NetworkID::operator==", 0x10033120, &raknet::NetworkID::operator==);
    RH_METHOD("NetworkID::operator!=", 0x10033170, &raknet::NetworkID::operator!=);
    RH_METHOD("NetworkID::operator>", 0x100331C0, &raknet::NetworkID::operator>);
    RH_METHOD("NetworkID::operator<", 0x10033220, &raknet::NetworkID::operator<);
}
