// RakNet RPCMap: the table of registered RPCs, keyed by a one-byte id (stock RakNet 2.x uses the function name).
#pragma once
#include "../core/Base.h"

namespace raknet {
#pragma pack(push, 1)
struct RPCNode {
    uint8_t uniqueIdentifier;   // +0
    void* functionPointer;      // +1
    bool isPointerToMember;     // +5
};
#pragma pack(pop)
VALIDATE_SIZE(RPCNode, 6);

struct RPCMap {
    static constexpr unsigned kMaxRPCMapSize = 256;
    RPCNode* rpcSet[kMaxRPCMapSize];

    RPCMap* Construct();                                 // 0x10050EF0
    void Destruct();                                     // 0x10050FA0
    void Clear();                                        // 0x10050F10
    RPCNode* GetNodeFromIndex(uint8_t index);            // 0x10050F40
    uint8_t GetIndexFromFunctionName(uint8_t uniqueIdentifier);   // 0x10050F60
    void AddIdentifierWithFunction(uint8_t uniqueIdentifier, void* functionPointer, bool isPointerToMember);   // 0x10050F70
};
VALIDATE_SIZE(RPCMap, 0x400);
} // namespace raknet
