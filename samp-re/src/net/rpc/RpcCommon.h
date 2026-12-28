// Shared by the RPC handlers.
#pragma once
#include "../CNetGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../raknet/BitStream.h"
#include "../../game/CGame.h"
#include "../../game/GameObjects.h"
#include "../../gui/CChat.h"
#include "../../gui/CDialog.h"
#include "../../gui/CObjectEdit.h"
#include <cstring>

namespace rpc {

// Length of the input buffer, calculated as in the original: bits / 8 (signed division) + 1.
inline uint32_t RpcLength(const raknet::RPCParameters* p) {
    return static_cast<uint32_t>(static_cast<int>(p->numberOfBitsOfData) / 8 + 1);
}

inline NetGamePools*    Pools()    { return samp::pNetGame()->m_pPools; }
inline NetGameSettings* Settings() { return samp::pNetGame()->m_pSettings; }

// Singletons for the object editor/selection and chat bubbles.
inline CObjectEdit* ObjEditA()  { return samp::Var<CObjectEdit*>(samp::addr::pObjEditA); }
inline int*     ObjectSelection()      { return samp::Var<int*>(samp::addr::pObjectSelection); }
inline int*     TextDrawSelection()  { return samp::Var<int*>(samp::addr::pTextDrawSelection); }
inline void*    ChatBubbleObj() { return samp::Var<void*>(samp::addr::pChatBubble); }

// RakNet StringCompressor (Huffman): Instance() 0x100534F0, DecodeString 0x10053B90.
inline bool DecodeString(char* out, int maxChars, raknet::BitStream* in) {
    void* sc = samp::Cdecl<void*>(0x100534F0);
    return samp::Thiscall<bool>(0x10053B90, sc, out, maxChars, in, 0);
}

} // namespace rpc
