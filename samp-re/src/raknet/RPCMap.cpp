// RakNet RPCMap. Dead code, not rebuilt: GetNodeFromFunctionName 0x10050F50.
#include <cstring>
#include "../core/Base.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "RPCMap.h"

// 0x10050EF0
raknet::RPCMap* raknet::RPCMap::ConstructImpl() {
    memset(rpcSet, 0, sizeof(rpcSet));
    return this;
}
// 0x10050FA0
void raknet::RPCMap::DestructImpl() { Clear(); }
// 0x10050F10
void raknet::RPCMap::ClearImpl() {
    for (unsigned index = 0; index < kMaxRPCMapSize; index++) {
        if (rpcSet[index]) samp::crt::Delete(rpcSet[index]);
        rpcSet[index] = nullptr;
    }
}
// 0x10050F40
raknet::RPCNode* raknet::RPCMap::GetNodeFromIndexImpl(uint8_t index) { return rpcSet[index]; }
// 0x10050F60: samp.dll addresses RPCs by number, so the index is the id itself.
uint8_t raknet::RPCMap::GetIndexFromFunctionNameImpl(uint8_t uniqueIdentifier) { return uniqueIdentifier; }
// 0x10050F70: a previous node with the same id is not freed (a leak in the original).
void raknet::RPCMap::AddIdentifierWithFunctionImpl(uint8_t uniqueIdentifier, void* functionPointer, bool isPointerToMember) {
    RPCNode* node = static_cast<RPCNode*>(samp::crt::New(sizeof(RPCNode)));
    node->uniqueIdentifier = uniqueIdentifier;
    node->functionPointer = functionPointer;
    node->isPointerToMember = isPointerToMember;
    rpcSet[uniqueIdentifier] = node;
}

void InjectRPCMapHooks() {
    RH_METHOD("RPCMap::RPCMap", 0x10050EF0, &raknet::RPCMap::ConstructImpl);
    RH_METHOD("RPCMap::~RPCMap", 0x10050FA0, &raknet::RPCMap::DestructImpl);
    RH_METHOD("RPCMap::Clear", 0x10050F10, &raknet::RPCMap::ClearImpl);
    RH_METHOD("RPCMap::GetNodeFromIndex", 0x10050F40, &raknet::RPCMap::GetNodeFromIndexImpl);
    RH_METHOD("RPCMap::GetIndexFromFunctionName", 0x10050F60, &raknet::RPCMap::GetIndexFromFunctionNameImpl);
    RH_METHOD("RPCMap::AddIdentifierWithFunction", 0x10050F70, &raknet::RPCMap::AddIdentifierWithFunctionImpl);
}
