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

    RPCMap* Construct() { return samp::Thiscall<RPCMap*>(0x10050EF0, this); }
    void Destruct() { samp::Thiscall<void>(0x10050FA0, this); }
    void Clear() { samp::Thiscall<void>(0x10050F10, this); }
    RPCNode* GetNodeFromIndex(uint8_t index) { return samp::Thiscall<RPCNode*>(0x10050F40, this, index); }
    uint8_t GetIndexFromFunctionName(uint8_t uniqueIdentifier) {
        return samp::Thiscall<uint8_t>(0x10050F60, this, uniqueIdentifier);
    }
    void AddIdentifierWithFunction(uint8_t uniqueIdentifier, void* functionPointer, bool isPointerToMember) {
        samp::Thiscall<void>(0x10050F70, this, uniqueIdentifier, functionPointer, isPointerToMember);
    }

    // Implementations of the methods above that are called through their original addresses.
    RPCMap* ConstructImpl();
    void ClearImpl();
    RPCNode* GetNodeFromIndexImpl(uint8_t index);
    uint8_t GetIndexFromFunctionNameImpl(uint8_t uniqueIdentifier);
    void AddIdentifierWithFunctionImpl(uint8_t uniqueIdentifier, void* functionPointer, bool isPointerToMember);
    void DestructImpl();
};
VALIDATE_SIZE(RPCMap, 0x400);
} // namespace raknet
