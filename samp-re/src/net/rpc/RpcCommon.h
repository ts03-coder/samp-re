// Shared by the RPC handlers.
#pragma once
#include "../CNetGame.h"
#include "../../Globals.h"
#include "../../core/Hook.h"
#include "../../raknet/BitStream.h"
#include "../../raknet/StringCompressor.h"
#include "../../game/CGame.h"
#include "../../game/GameObjects.h"
#include "../../gui/CChat.h"
#include "../../gui/CDialog.h"
#include "../../gui/CChatBubble.h"
#include "../../gui/CObjectEdit.h"
#include "../../gui/CObjectSelection.h"
#include <cstring>

namespace rpc {

// Length of the input buffer, calculated as in the original: bits / 8 (signed division) + 1.
inline uint32_t RpcLength(const raknet::RPCParameters* p) {
    return static_cast<uint32_t>(static_cast<int>(p->numberOfBitsOfData) / 8 + 1);
}

inline NetGamePools*    Pools()    { return samp::pNetGame()->m_pPools; }
inline NetGameSettings* Settings() { return samp::pNetGame()->m_pSettings; }

// Singletons for the object editor/selection and chat bubbles.
inline CObjectEdit* ObjEditA() { return samp::Var<CObjectEdit*>(samp::addr::pObjEditA); }
inline CObjectSelection* ObjectSelection() { return samp::Var<CObjectSelection*>(samp::addr::pObjectSelection); }
inline CTextDrawSelection* TextDrawSelection() { return samp::Var<CTextDrawSelection*>(samp::addr::pTextDrawSelection); }
inline CChatBubble* ChatBubbleObj() { return samp::Var<CChatBubble*>(samp::addr::pChatBubble); }

// RakNet StringCompressor (Huffman): Instance() 0x100534F0, DecodeString 0x10053B90.
inline bool DecodeString(char* out, int maxChars, raknet::BitStream* in) {
    raknet::StringCompressor* sc = raknet::StringCompressor::Instance();
    return sc->DecodeString(out, maxChars, in, 0);
}

} // namespace rpc
