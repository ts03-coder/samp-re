// Global singleton pointers of samp.dll 0.3.7-R3-1 (.data).
// They are created in InitSamp (0x100C5020). [v] means confirmed, [~] means likely.
#pragma once
#include "core/Base.h"

class CNetGame;
class CChat;
class CInput;
class CDialog;
class CScoreboard;
class CDeathWindow;
class CChatBubble;
class CConfig;
class CGame;
struct IDirect3DDevice9;
class CAudioStream;
class CDownloadWindow;
class CDownloader;

namespace samp::addr {
inline constexpr uintptr_t pD3DDevice   = 0x1026E888; // [v]
inline constexpr uintptr_t pScoreboard  = 0x1026E894; // [v]
inline constexpr uintptr_t pDialog      = 0x1026E898; // [v]
inline constexpr uintptr_t pDownloadWindow = 0x1026E8A0; // [v] model download window (not the spawn screen)
inline constexpr uintptr_t pObjEditA    = 0x1026E8A8; // [v] CObjectEdit
inline constexpr uintptr_t pObjectSelection    = 0x1026E8AC; // [v] CObjectSelection (SelectObject)
inline constexpr uintptr_t pNetStats    = 0x1026E8B4; // [v]
inline constexpr uintptr_t pSrvNetStats = 0x1026E8B8; // [~]
inline constexpr uintptr_t pChatBubble  = 0x1026E8C0; // [v]
inline constexpr uintptr_t pConfig      = 0x1026E8C4; // [v]
inline constexpr uintptr_t pChat        = 0x1026E8C8; // [v]
inline constexpr uintptr_t pInput       = 0x1026E8CC; // [v]
inline constexpr uintptr_t pDeathWindow = 0x1026E8D0; // [v]
inline constexpr uintptr_t pSampLogo    = 0x1026E8D8; // [v] logo and version (Ghidra had it as CHelpDialog)
inline constexpr uintptr_t pArchive     = 0x1026E88C; // [v] CArchiveFS (samp.saa)
inline constexpr uintptr_t pNetGame     = 0x1026E8DC; // [v]
inline constexpr uintptr_t pFonts       = 0x1026E8E4; // [~]
inline constexpr uintptr_t pGame        = 0x1026E8F4; // [v]
inline constexpr uintptr_t pAudioStream = 0x1026E8D4; // [v] CAudioStream (BASS)
inline constexpr uintptr_t pDownloader  = 0x1026E8E0; // [~] model downloader

// Sync send rates (the server can change them)
inline constexpr uintptr_t nOnfootSendRate = 0x100FE0A8; // = 30
inline constexpr uintptr_t nIncarSendRate  = 0x100FE0AC; // = 30
inline constexpr uintptr_t nFiringSendRate = 0x100FE0B0; // = 30 while shooting and nUnk10118970 == 2
inline constexpr uintptr_t nUnk10118970    = 0x10118970; // [~] lag compensation mode (InitGame: 1->0, 2->1, anything else 2)
inline constexpr uintptr_t nSendMultiplier = 0x100FE0B4; // [~] the fourth rate value from InitGame
inline constexpr uintptr_t pTextDrawSelection = 0x1026E8B0; // [v] CTextDrawSelection (SelectTextDraw)
inline constexpr uintptr_t dwCameraRestoreTick = 0x100FE0A4; // -1, or the moment after which the camera returns
inline constexpr uintptr_t pClassSelectionDialog = 0x1026E974; // [~] DXUT class selection panel
inline constexpr uintptr_t bSkipSpawnReset = 0x100FE0A0; // = 1: the first Spawn doesn't call CPlayerPed::Unk_100AB340

// Command line parameters (InitSamp passes them to CNetGame::CNetGame)
inline constexpr uintptr_t szPassword   = 0x1026DD3C;
inline constexpr uintptr_t szHost       = 0x1026DE3D;
inline constexpr uintptr_t szPort       = 0x1026DF3E; // a string, goes through atoi()
inline constexpr uintptr_t szNickName   = 0x1026E03F;
}

namespace samp {
inline CNetGame*&     pNetGame()    { return Var<CNetGame*>(addr::pNetGame); }
inline CChat*&        pChat()       { return Var<CChat*>(addr::pChat); }
inline CInput*&       pInput()      { return Var<CInput*>(addr::pInput); }
inline CDialog*&      pDialog()     { return Var<CDialog*>(addr::pDialog); }
inline CScoreboard*&  pScoreboard() { return Var<CScoreboard*>(addr::pScoreboard); }
inline CDeathWindow*& pDeathWindow(){ return Var<CDeathWindow*>(addr::pDeathWindow); }
inline CConfig*&      pConfig()     { return Var<CConfig*>(addr::pConfig); }
inline CGame*&        pGame()       { return Var<CGame*>(addr::pGame); }
inline CAudioStream*& pAudioStream(){ return Var<CAudioStream*>(addr::pAudioStream); }
inline CDownloadWindow*& pDownloadWindow(){ return Var<CDownloadWindow*>(addr::pDownloadWindow); }
inline CDownloader*&  pDownloader() { return Var<CDownloader*>(addr::pDownloader); }
}
