// SA-MP 0.3.7-R3-1 client (samp.dll): addresses found by static analysis.
// SHA-256 of the file: 2f67bbeb54b9c82d16977cd0a16b8dee7a254ffb2c020e39508af7e2760bed58
// ImageBase 0x10000000. Inside the process: addr = (uintptr_t)GetModuleHandleA("samp.dll") + RVA,
// where RVA = an address below minus 0x10000000.
// [v] confirmed by code (strings/behaviour), [~] likely, needs checking.
#pragma once
#include <cstdint>

namespace samp037r3 {

constexpr uint32_t IMAGE_BASE      = 0x10000000;
constexpr uint32_t ENTRY_POINT_RVA = 0x000CC4D0;   // tells R3-1 apart from other builds
constexpr uint32_t TIMESTAMP       = 0x5C0B4243;   // 2018-12-08 04:02:11 UTC

// ---- Global pointers to singletons (.data) ----
// All of them are created in InitSamp (0x100C5020) in order: new -> ctor -> mov [global], eax
constexpr uint32_t pConfig          = 0x1026E8C4; // [v] CConfig (sa-mp.cfg), ctor 0x10065C70
constexpr uint32_t pD3DDevice       = 0x1026E888; // [v] IDirect3DDevice9*, 165 xref
constexpr uint32_t pFonts           = 0x1026E8E4; // [~] CFonts / FontRenderer, ctor 0x1006B380
constexpr uint32_t pChat            = 0x1026E8C8; // [v] CChat, ctor 0x10067C00 ("ChatWindow: ...", pagesize)
constexpr uint32_t pInput           = 0x1026E8CC; // [v] CInput, ctor 0x10068C60 ("I don't know that command.")
constexpr uint32_t pDeathWindow     = 0x1026E8D0; // [v] CDeathWindow (used by RPC DeathMessage)
constexpr uint32_t pHelpDialog      = 0x1026E8D8; // [~] ctor 0x10070800 draws "SA-MP 0.3.7-R3"
constexpr uint32_t pScoreboard      = 0x1026E894; // [v] CScoreboard ("Players: %d"; RPC UpdateScoresPingsIPs)
constexpr uint32_t pDialog          = 0x1026E898; // [v] CDialog (RPC ShowDialog)
constexpr uint32_t pSpawnScreen     = 0x1026E8A0; // [~] ctor 0x1006A860
constexpr uint32_t pObjectEditPair1 = 0x1026E8A8; // [v] CObjectEdit / CObjectSelection — RPC 27/28/116/117
constexpr uint32_t pObjectEditPair2 = 0x1026E8AC; // [v]   (not clear yet which of the two is which)
constexpr uint32_t pNetStats        = 0x1026E8B4; // [v] CNetStats ("Client Network Stats")
constexpr uint32_t pSrvNetStats     = 0x1026E8B8; // [~]
constexpr uint32_t pChatBubble      = 0x1026E8C0; // [v] CChatBubble (RPC ChatBubble)
constexpr uint32_t pNetGame         = 0x1026E8DC; // [v] CNetGame, ctor 0x1000B5F0, 394 xref
constexpr uint32_t pGame            = 0x1026E8F4; // [v] CGame, 406 xref

// ---- CNetGame ----
namespace NetGame {
    constexpr uint32_t ctor           = 0x1000B5F0; // prints "{FFFFFF}SA-MP {B9C9BF}0.3.7-R3 {FFFFFF}Started"
    constexpr uint32_t Process        = 0x1000B270; // main network tick
    constexpr uint32_t UpdateNetwork  = 0x1000AF20; // Receive() loop + switch on the packet ID
    constexpr uint32_t TryConnect     = 0x100085D0; // "Connecting to %s:%d..." every 3000 ms
    constexpr uint32_t RegisterCoreRPCs   = 0x10012100;
    constexpr uint32_t RegisterScriptRPCs = 0x1001D9E0;
    // Fields
    constexpr uint32_t off_pRakClient     = 0x2C;  // RakClientInterface*
    constexpr uint32_t off_szHostAddress  = 0x30;  // char[257]
    constexpr uint32_t off_nPort          = 0x235; // uint16 (reads as dword)
    constexpr uint32_t off_nGameState     = 0x3CD; // 1=wait connect, 2=connecting, 5=connected
    constexpr uint32_t off_lastConnectTry = 0x3D1; // GetTickCount() of the last attempt
}

// ---- Incoming packet handlers (UpdateNetwork) ----
namespace Packet {
    constexpr uint32_t AuthKey          = 0x10009D90; // ID 12  (ID_AUTH_KEY)
    constexpr uint32_t ConnectionLost   = 0x1000A990; // ID 33
    constexpr uint32_t Disconnected     = 0x10008A70; // ID 32
    constexpr uint32_t ConnAccepted     = 0x1000AA20; // ID 34
    constexpr uint32_t PlayerSync       = 0x1000A3E0; // ID 207
    constexpr uint32_t VehicleSync      = 0x1000A6B0; // ID 200
    constexpr uint32_t AimSync          = 0x100098D0; // ID 203
    constexpr uint32_t BulletSync       = 0x100097D0; // ID 206
    constexpr uint32_t MarkersSync      = 0x10009BA0; // ID 208
    constexpr uint32_t UnoccupiedSync   = 0x100096D0; // ID 209
    constexpr uint32_t TrailerSync      = 0x10009AB0; // ID 210
    constexpr uint32_t PassengerSync    = 0x100099C0; // ID 211
}

// ---- Sending sync data (CLocalPlayer): RakClient::Send = vtable +0x18 ----
namespace LocalPlayer {
    constexpr uint32_t SendUnoccupiedSync = 0x10004B60; // 0xD1
    constexpr uint32_t SendOnFootSync     = 0x10004D40; // 0xCF
    constexpr uint32_t SendAimSync        = 0x10005040; // 0xCB
    constexpr uint32_t SendTrailerSync    = 0x100051F0; // 0xD2
    constexpr uint32_t SendPassengerSync  = 0x100053B0; // 0xD3
    constexpr uint32_t SendStatsUpdate    = 0x10005B10; // 0xCD = 205 ID_STATS_UPDATE (money, drunk level)
    constexpr uint32_t SendWeaponsUpdate  = 0x10006090; // 0xCC = 204 ID_WEAPONS_UPDATE (weapon slots)
    constexpr uint32_t SendSpectatorSync  = 0x10006320; // 0xD4
    constexpr uint32_t SendBulletSync     = 0x10006990; // 0xCE
    constexpr uint32_t SendInCarSync      = 0x10006E40; // 0xC8
}

// ---- CChat ----
namespace Chat {
    constexpr uint32_t AddInfoMessage   = 0x10067970; // cdecl (CChat*, const char* fmt, ...)
    constexpr uint32_t AddMessage       = 0x100679F0; // [~] (color, text), called from RPC ClientMessage
    constexpr uint32_t AddChatMessage   = 0x100678A0; // [~] (name, color, text), from RPC Chat
}

// ---- CInput ----
namespace Input {
    constexpr uint32_t RegisterCommands = 0x100689A0;
    constexpr uint32_t AddCommand       = 0x10069000; // (const char* name, CMDPROC proc)
    constexpr uint32_t Cmd_Rcon         = 0x100688C0; // sends packet 0xC9 (ID_RCON_COMMAND)
}

// ---- RakNet ----
namespace RakClientVTable {           // offsets in RakClientInterface's vtable
    constexpr uint32_t Connect      = 0x04;
    constexpr uint32_t Disconnect   = 0x08;
    constexpr uint32_t Send         = 0x18;
    constexpr uint32_t Receive      = 0x20;
    constexpr uint32_t DeallocatePacket = 0x24;
    constexpr uint32_t RegisterAsRemoteProcedureCall = 0x58;
}
namespace BitStream {
    constexpr uint32_t ctor_from_data = 0x1001F100; // [~]
    constexpr uint32_t dtor           = 0x1001F190; // [~]
    constexpr uint32_t ReadBits       = 0x1001F270; // [~]
}

constexpr uint32_t InitSamp = 0x100C5020; // creates all singletons, reads sa-mp.cfg / chatlog.txt

} // namespace samp037r3
