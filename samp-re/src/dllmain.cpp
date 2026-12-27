// samp-re: a step-by-step rebuild of the SA-MP 0.3.7-R3-1 client (samp.dll) in C++23.
//
// Hybrid mode builds samp-re.asi, which an ASI loader brings into gta_sa.exe. The plugin waits for the original
// samp.dll, checks its build and puts jmp hooks on the rebuilt functions. Everything else keeps running from the original.
namespace samp { void InstallCrashLog(); void DumpThreads(const char* why); }
#include "core/SehFilter.h"
#include "core/Base.h"
#include "core/Hook.h"
#include "core/Log.h"
#include "core/Version.h"
#include "net/CNetGame.h"
#include "net/CLocalPlayer.h"
#include "gui/CInput.h"
#include <cstring>

void InjectNetRpcHooks();   // net/rpc/NetRPC.cpp
void InjectScriptRpcPlayerHooks(); // net/rpc/ScriptRPCPlayer.cpp
void InjectScriptRpcWorldHooks(); // net/rpc/ScriptRPCWorld.cpp
void InjectScriptRpcObjectsHooks(); // net/rpc/ScriptRPCObjects.cpp
void InjectSimplePoolHooks(); // net/pools/SimplePools.cpp
void InjectVehiclePoolHooks(); // net/pools/CVehiclePool.cpp
void InjectPlayerPoolHooks();  // net/pools/CPlayerPool.cpp
void InjectRemotePlayerHooks(); // net/pools/CRemotePlayer.cpp
void InjectRakNetGlueHooks();      // net/RakNetGlue.cpp
void InjectChatHooks();         // gui/CChat.cpp
void InjectDialogHooks();       // gui/CDialog.cpp
void InjectScoreboardHooks();   // gui/CScoreboard.cpp
void InjectDeathWindowHooks();  // gui/CDeathWindow.cpp
void InjectDownloadWindowHooks(); // gui/CDownloadWindow.cpp
void InjectSampLogoHooks();     // gui/CSampLogo.cpp
void InjectNetStatsHooks();     // gui/CNetStats.cpp
void InjectFontsHooks();        // gui/CFonts.cpp
void InjectObjectEditHooks();   // gui/CObjectEdit.cpp
void InjectObjectSelectionHooks(); // gui/CObjectSelection.cpp
void InjectEntityHooks();       // game/CEntity.cpp
void InjectCameraHooks();       // game/CCamera.cpp
void InjectGameHooks();     // game/CGame.cpp
void InjectGameWorldHooks();    // game/CGameWorld.cpp
void InjectGameFrameHooks();    // game/CGameFrame.cpp
void InjectObjectHooks();       // game/CObject.cpp
void InjectObjectProcessHooks();      // game/CObjectProcess.cpp
void InjectPlayerPedHooks();    // game/CPlayerPed.cpp
void InjectPlayerPedStateHooks();   // game/CPlayerPedState.cpp
void InjectPlayerPedActionsHooks();   // game/CPlayerPedActions.cpp
void InjectPlayerPedAnimHooks();   // game/CPlayerPedAnim.cpp
void InjectPlayerPedWeaponsHooks();   // game/CPlayerPedWeapons.cpp
void InjectPlayerPedAttachmentsHooks();   // game/CPlayerPedAttachments.cpp
void InjectRwHelpersHooks();   // game/util/RwHelpers.cpp
void InjectScriptAndTasksHooks(); // game/util/ScriptAndTasks.cpp
void InjectTextDrawHooks();     // game/CTextDraw.cpp
void InjectTxdAndPoolsHooks(); // game/util/TxdAndPools.cpp
void InjectModelInfoHooks(); // game/util/ModelInfo.cpp
void InjectVectorMathHooks(); // game/util/VectorMath.cpp
void InjectGameUtilsHooks(); // game/util/GameUtils.cpp
void InjectVehicleHooks(); // game/CVehicle.cpp
void InjectVehicleStateHooks(); // game/CVehicleState.cpp
void InjectVehicleTuningHooks(); // game/CVehicleTuning.cpp
void InjectVehicleCreateHooks(); // game/CVehicleCreate.cpp
void InjectFontMenuPadHooks(); // game/FontMenuPad.cpp
void InjectActorPedHooks(); // game/CActorPed.cpp
void InjectPlayerContextHooks(); // game/PlayerContext.cpp
void InjectDebugModeHooks(); // game/DebugMode.cpp
void InjectGameMiscHooks(); // game/GameMisc.cpp
void InjectGuiDialogHooks(); // main/SampInit.cpp
void InjectConfigHooks(); // core/CConfig.cpp
void InjectLabelsHooks(); // gui/Labels.cpp
void InjectAudioStreamHooks(); // audio/CAudioStream.cpp
void InjectPlayerTagsHooks(); // gui/PlayerTags.cpp
void InjectPlateAndEditPanelHooks(); // gui/PlateAndEditPanel.cpp
void InjectD3DProxyHooks(); // gui/D3DProxy.cpp
void InjectUtilHooks(); // core/Util.cpp
void InjectWndProcHooks(); // gui/WndProc.cpp
void InjectArchiveHooks(); // archive/ArchiveFS.cpp
void InjectFileHooks(); // archive/FileHooks.cpp
void InjectGtaContextSwapHooks(); // game/hooks/ContextSwapHooks.cpp
void InjectGtaPedHooks(); // game/hooks/PedHooks.cpp
void InjectGtaMiscHooks(); // game/hooks/MiscHooks.cpp
void InjectGtaRenderAndAnimHooks(); // game/hooks/RenderAndAnimHooks.cpp
void InjectGtaObjectHooks(); // game/hooks/ObjectHooks.cpp
void InjectGtaDamageHooks(); // game/hooks/DamageHooks.cpp
void InjectGtaLineOfSightHooks(); // game/hooks/LineOfSightHooks.cpp
void InjectGtaHookInstallers(); // game/hooks/HookInstallers.cpp
void InjectGtaPatches(); // game/hooks/GtaPatches.cpp
void InjectFontProxyHooks(); // gui/FontProxy.cpp
void InjectCrashReportHooks(); // core/CrashReport.cpp
void InjectHttpClientHooks(); // net/CHttpClient.cpp
void InjectSnapshotHooks(); // gui/Snapshot.cpp
void InjectMsvc71StringHooks(); // core/Msvc71String.cpp
void InjectBitStreamHooks();    // raknet/BitStream.cpp
void InjectSha1Hooks();         // archive/Sha1.cpp
void InjectCheckSumHooks();     // raknet/CheckSum.cpp
void InjectHuffmanHooks();      // raknet/HuffmanEncodingTree.cpp
void InjectGetTimeHooks();      // raknet/GetTime.cpp
void InjectInternalPacketPoolHooks(); // raknet/InternalPacketPool.cpp
void InjectCompilerHelperHooks(); // core/CompilerHelpers.cpp
void InjectRakNetTypesHooks(); // raknet/RakNetTypes.cpp
void InjectRakClientHooks(); // raknet/RakClient.cpp
void InjectRakPeerSettingsHooks(); // raknet/RakPeerSettings.cpp
void InjectRakPeerInternalsHooks(); // raknet/RakPeerInternals.cpp
void InjectRakPeerSendHooks(); // raknet/RakPeerSend.cpp
void InjectRakPeerConnectionHooks(); // raknet/RakPeerConnection.cpp
void InjectRakPeerHooks(); // raknet/RakPeer.cpp
void InjectBigTypesHooks(); // raknet/BigTypes.cpp
void InjectRSACryptHooks(); // raknet/RSACrypt.cpp
void InjectRandHooks(); // raknet/Rand.cpp
void InjectReliabilityLayerBasicsHooks(); // raknet/ReliabilityLayerBasics.cpp
void InjectReliabilityLayerListsHooks(); // raknet/ReliabilityLayerLists.cpp
void InjectReliabilityLayerBPlusTreeHooks(); // raknet/ReliabilityLayerBPlusTree.cpp
void InjectReliabilityLayerHooks(); // raknet/ReliabilityLayer.cpp
void InjectDataBlockEncryptorHooks(); // raknet/DataBlockEncryptor.cpp
void InjectRPCMapHooks(); // raknet/RPCMap.cpp
void InjectCSHA1Hooks(); // raknet/CSHA1.cpp
void InjectSocketLayerHooks(); // raknet/SocketLayer.cpp
void InjectStringCompressorHooks(); // raknet/StringCompressor.cpp
void InjectTTMathHooks();           // raknet/TTMath.cpp
void InjectAuthKeyHooks();          // raknet/AuthKey.cpp
void InjectRakNetStatisticsHooks(); // raknet/RakNetStatistics.cpp
void InjectDxutStrSafeHooks(); // dxut/StrSafe.cpp
void InjectDxutBasicControlsHooks(); // dxut/BasicControls.cpp
void InjectDxutSliderAndScrollBarHooks(); // dxut/SliderAndScrollBar.cpp
void InjectDxutResourceManagerHooks(); // dxut/ResourceManager.cpp
void InjectDxutDialogHooks(); // dxut/Dialog.cpp
void InjectDxutDialogDrawHooks(); // dxut/DialogDraw.cpp
void InjectDxutListBoxHooks(); // dxut/ListBox.cpp
void InjectDxutUniBufferHooks(); // dxut/UniBuffer.cpp
void InjectDxutEditBoxHooks(); // dxut/EditBox.cpp
void InjectDxutImeHooks(); // dxut/Ime.cpp
void InjectDxutIMEEditBoxHooks(); // dxut/IMEEditBox.cpp
void InjectDxutStateHooks(); // dxut/State.cpp
void InjectDxutTimerAndCacheHooks(); // dxut/TimerAndCache.cpp
void InjectDetoursHooks(); // detours/Detours.cpp
void InjectSampMainHooks(); // main/SampMain.cpp
void InjectSampInitHooks(); // main/SampInit.cpp

void InjectAll() {
    CNetGame::InjectHooks();
    CNetGame::InjectSyncHooks();
    CLocalPlayer::InjectHooks();
    CLocalPlayer::InjectMiscHooks();
    InjectInputHooks();
    InjectNetRpcHooks();
    InjectScriptRpcPlayerHooks();
    InjectScriptRpcWorldHooks();
    InjectScriptRpcObjectsHooks();
    InjectSimplePoolHooks();
    InjectVehiclePoolHooks();
    InjectPlayerPoolHooks();
    InjectRemotePlayerHooks();
    InjectRakNetGlueHooks();
    InjectChatHooks();
    InjectDialogHooks();
    InjectScoreboardHooks();
    InjectDeathWindowHooks();
    InjectDownloadWindowHooks();
    InjectSampLogoHooks();
    InjectNetStatsHooks();
    InjectFontsHooks();
    InjectObjectEditHooks();
    InjectObjectSelectionHooks();
    InjectEntityHooks();
    InjectCameraHooks();
    InjectGameHooks();
    InjectGameWorldHooks();
    InjectGameFrameHooks();
    InjectObjectHooks();
    InjectObjectProcessHooks();
    InjectPlayerPedHooks();
    InjectPlayerPedStateHooks();
    InjectPlayerPedActionsHooks();
    InjectPlayerPedAnimHooks();
    InjectPlayerPedWeaponsHooks();
    InjectPlayerPedAttachmentsHooks();
    InjectRwHelpersHooks();
    InjectScriptAndTasksHooks();
    InjectTextDrawHooks();
    InjectTxdAndPoolsHooks();
    InjectModelInfoHooks();
    InjectVectorMathHooks();
    InjectGameUtilsHooks();
    InjectVehicleHooks();
    InjectVehicleStateHooks();
    InjectVehicleTuningHooks();
    InjectVehicleCreateHooks();
    InjectFontMenuPadHooks();
    InjectActorPedHooks();
    InjectPlayerContextHooks();
    InjectDebugModeHooks();
    InjectGameMiscHooks();
    InjectSampMainHooks();
    InjectSampInitHooks();
    InjectGuiDialogHooks();
    InjectConfigHooks();
    InjectLabelsHooks();
    InjectAudioStreamHooks();
    InjectPlayerTagsHooks();
    InjectPlateAndEditPanelHooks();
    InjectD3DProxyHooks();
    InjectUtilHooks();
    InjectWndProcHooks();
    InjectArchiveHooks();
    InjectFileHooks();
    InjectGtaContextSwapHooks();
    InjectGtaPedHooks();
    InjectGtaMiscHooks();
    InjectGtaRenderAndAnimHooks();
    InjectGtaObjectHooks();
    InjectGtaDamageHooks();
    InjectGtaLineOfSightHooks();
    InjectGtaHookInstallers();
    InjectGtaPatches();
    InjectFontProxyHooks();
    InjectCrashReportHooks();
    InjectHttpClientHooks();
    InjectSnapshotHooks();
    InjectMsvc71StringHooks();
    InjectBitStreamHooks();
    InjectSha1Hooks();
    InjectCheckSumHooks();
    InjectHuffmanHooks();
    InjectGetTimeHooks();
    InjectInternalPacketPoolHooks();
    InjectCompilerHelperHooks();
    InjectRakNetTypesHooks();
    InjectRakClientHooks();
    InjectRakPeerSettingsHooks();
    InjectRakPeerInternalsHooks();
    InjectRakPeerSendHooks();
    InjectRakPeerConnectionHooks();
    InjectRakPeerHooks();
    InjectBigTypesHooks();
    InjectRSACryptHooks();
    InjectRandHooks();
    InjectReliabilityLayerBasicsHooks();
    InjectReliabilityLayerListsHooks();
    InjectReliabilityLayerBPlusTreeHooks();
    InjectReliabilityLayerHooks();
    InjectDataBlockEncryptorHooks();
    InjectRPCMapHooks();
    InjectCSHA1Hooks();
    InjectSocketLayerHooks();
    InjectStringCompressorHooks();
    InjectTTMathHooks();
    InjectAuthKeyHooks();
    InjectRakNetStatisticsHooks();
    InjectDxutStrSafeHooks();
    InjectDxutBasicControlsHooks();
    InjectDxutSliderAndScrollBarHooks();
    InjectDxutResourceManagerHooks();
    InjectDxutDialogHooks();
    InjectDxutDialogDrawHooks();
    InjectDxutListBoxHooks();
    InjectDxutUniBufferHooks();
    InjectDxutEditBoxHooks();
    InjectDxutImeHooks();
    InjectDxutIMEEditBoxHooks();
    InjectDxutStateHooks();
    InjectDxutTimerAndCacheHooks();
    InjectDetoursHooks();
}

#ifndef SAMP_RE_STANDALONE   // the standalone samp.dll has its entry point in standalone/Standalone.cpp
namespace {
HMODULE g_self = nullptr;

DWORD WINAPI Bootstrap(LPVOID) {
    // samp.dll creates its singletons later, in the game loop (InitSamp 0x100C5020),
    // so the hooks are in place before the first call.
    for (int i = 0; i < 60000 && !GetModuleHandleA("samp.dll"); ++i) Sleep(1);
    if (!samp::version::Detect()) return 0;
    samp::InstallCrashLog();
    InjectAll();
    // Without a full path, the profile functions look in the Windows folder, so build the path from samp-re.asi's own location.
    char ini[MAX_PATH] = {};
    GetModuleFileNameA(g_self, ini, MAX_PATH);
    if (char* slash = std::strrchr(ini, '\\')) std::strcpy(slash + 1, "samp-re.ini");
    samp::hooks::LoadConfig(ini);
    size_t off = 0;
    for (auto& h : samp::hooks::Registry()) off += !h.wanted;
    samp::log::Write("config %s: %zu hooks disabled", ini, off);
    samp::hooks::InstallAll();
    if constexpr (samp::log::kEnabled) {
        // Launcher mods may hook samp.dll after us, so note that in the log.
        Sleep(15000);
        samp::hooks::VerifyAll("15s");
        if (!samp::Var<void*>(0x1026E8DC)) samp::DumpThreads("no CNetGame after 15 s");   // hung at startup
        Sleep(45000);
        samp::hooks::VerifyAll("60s");
    }
    return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE mod, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(mod);
        g_self = mod;
        samp::log::Open(".\\samp-re.log");
        if (HANDLE t = CreateThread(nullptr, 0, Bootstrap, nullptr, 0, nullptr)) CloseHandle(t);
    } else if (reason == DLL_PROCESS_DETACH && samp::log::kEnabled) {
        // Who is ending the process: the stack of the thread that called ExitProcess (crashes are logged in CrashLog.cpp).
        uintptr_t marker = 0;
        samp::log::Write("process detach (%s), thread %lu", reserved ? "process exit" : "FreeLibrary", GetCurrentThreadId());
        samp::LogStack(&marker, 40, true, 8192);   // skips ntdll/kernel/samp-re, we want to know who asked to exit
    }
    return TRUE;
}
#endif
