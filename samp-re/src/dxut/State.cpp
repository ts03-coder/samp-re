// DXUT core: DXUTState, the functions the GUI controls need from it, and shutdown.
// The rest of DXUTState, DXUTInit/CreateWindow/MainLoop (0x1007C330–0x10083xxx), device enumeration and CD3DSettingsDlg are never called:
// the window, the device and the message loop belong to the game. The device in the state is always null, so DXUTCleanup3DEnvironment returns at once.
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "State.h"

using namespace dxut::core;

namespace {
inline bool& ThreadSafe() { return samp::Var<bool>(0x10102BF4); }                              // g_bThreadSafe
inline CRITICAL_SECTION& StateLock() { return samp::Var<CRITICAL_SECTION>(0x10140CE0); }       // g_cs
inline uint32_t& StateGuard() { return samp::Var<uint32_t>(0x101414E0); }
inline dxut::DXUTState& State() { return samp::Var<dxut::DXUTState>(0x10140D20); }
inline int AtExit(uintptr_t ea) { return samp::Cdecl<int>(0x100C9345, samp::VA(ea)); }         // atexit from the original CRT

struct DXUTLock {
    DXUTLock() { if (ThreadSafe()) EnterCriticalSection(&StateLock()); }
    ~DXUTLock() { if (ThreadSafe()) LeaveCriticalSection(&StateLock()); }
};
} // namespace

void dxut::DXUTState::Create() {
    DXUTGetGlobalResourceCache();   // the cache must be destroyed after the state
    std::memset(this, 0, sizeof *this);
    ThreadSafe() = true;
    InitializeCriticalSection(&StateLock());
    m_flag215 = true;
    m_ShowMsgBoxOnError = true;
    m_flag1E1 = true;
    m_flag225 = true;
    m_n23A = -1;
    m_n23E = -1;
    m_n234 = -1;
}

void dxut::DXUTState::SetD3D(void* value) { DXUTLock lock; m_D3D = value; }
void* dxut::DXUTState::GetD3D() { DXUTLock lock; return m_D3D; }
void dxut::DXUTState::SetD3DDevice(void* value) { DXUTLock lock; m_D3DDevice = value; }
void* dxut::DXUTState::GetD3DDevice() { DXUTLock lock; return m_D3DDevice; }
void dxut::DXUTState::SetDeviceList(void* value) { DXUTLock lock; m_DeviceList = value; }
void dxut::DXUTState::SetCurrentDeviceSettings(DXUTDeviceSettings* value) { DXUTLock lock; m_CurrentDeviceSettings = value; }
dxut::DXUTDeviceSettings* dxut::DXUTState::GetCurrentDeviceSettings() { DXUTLock lock; return m_CurrentDeviceSettings; }
uint32_t* dxut::DXUTState::GetBackBufferSurfaceDesc() { DXUTLock lock; return m_BackBufferSurfaceDesc; }
uint32_t* dxut::DXUTState::GetCaps() { DXUTLock lock; return m_Caps; }
HWND dxut::DXUTState::GetHWNDDeviceFullScreen() { DXUTLock lock; return m_HWNDDeviceFullScreen; }
HWND dxut::DXUTState::GetHWNDDeviceWindowed() { DXUTLock lock; return m_HWNDDeviceWindowed; }
double dxut::DXUTState::GetTime() { DXUTLock lock; return m_Time; }
void dxut::DXUTState::SetAllowShortcutKeys(bool value) { DXUTLock lock; m_AllowShortcutKeys = value; }
bool dxut::DXUTState::GetShowMsgBoxOnError() { DXUTLock lock; return m_ShowMsgBoxOnError; }
void dxut::DXUTState::SetExitCode(int value) { DXUTLock lock; m_ExitCode = value; }
void dxut::DXUTState::SetDeviceCreated(bool value) { DXUTLock lock; m_DeviceCreated = value; }
void dxut::DXUTState::SetInsideDeviceCallback(bool value) { DXUTLock lock; m_InsideDeviceCallback = value; }
void dxut::DXUTState::SetDeviceObjectsCreated(bool value) { DXUTLock lock; m_DeviceObjectsCreated = value; }
bool dxut::DXUTState::GetDeviceObjectsCreated() { DXUTLock lock; return m_DeviceObjectsCreated; }
void dxut::DXUTState::SetDeviceObjectsReset(bool value) { DXUTLock lock; m_DeviceObjectsReset = value; }
bool dxut::DXUTState::GetDeviceObjectsReset() { DXUTLock lock; return m_DeviceObjectsReset; }
bool dxut::DXUTState::GetKeyboardFlag() { DXUTLock lock; return m_KeyboardFlag; }
decltype(dxut::DXUTState::m_DeviceLostFunc) dxut::DXUTState::GetDeviceLostFunc() { DXUTLock lock; return m_DeviceLostFunc; }
decltype(dxut::DXUTState::m_DeviceDestroyedFunc) dxut::DXUTState::GetDeviceDestroyedFunc() { DXUTLock lock; return m_DeviceDestroyedFunc; }
void* dxut::DXUTState::GetDeviceLostFuncUserContext() { DXUTLock lock; return m_DeviceLostFuncUserContext; }
void* dxut::DXUTState::GetDeviceDestroyedFuncUserContext() { DXUTLock lock; return m_DeviceDestroyedFuncUserContext; }
char* dxut::DXUTState::GetWindowTitle() { DXUTLock lock; return m_WindowTitle; }

namespace dxut::core {
void __cdecl DestroyState() {   // destructor of the static DXUTState, called by atexit
    DXUTShutdown(0);
    DeleteCriticalSection(&StateLock());
}
}

dxut::DXUTState* __cdecl dxut::core::DXUTGetState() {
    if (!(StateGuard() & 1)) {
        StateGuard() |= 1;
        State().DXUTState::Create();
        AtExit(0x100E4C20);   // DestroyState
    }
    return &State();
}

bool __cdecl dxut::core::DXUTIsWindowed() {
    const DXUTDeviceSettings* settings = DXUTGetState()->GetCurrentDeviceSettings();
    return settings && settings->Windowed;
}

HWND __cdecl dxut::core::DXUTGetHWND() {
    return DXUTIsWindowed() ? DXUTGetState()->GetHWNDDeviceWindowed() : DXUTGetState()->GetHWNDDeviceFullScreen();
}

void* __cdecl dxut::core::DXUTGetD3DObject() { return DXUTGetState()->GetD3D(); }
void* __cdecl dxut::core::DXUTGetD3DDevice() { return DXUTGetState()->GetD3DDevice(); }
char* __cdecl dxut::core::DXUTGetWindowTitle() { return DXUTGetState()->GetWindowTitle(); }
double __cdecl dxut::core::DXUTGetTime() { return DXUTGetState()->GetTime(); }
bool __cdecl dxut::core::DXUTGetKeyboardFlag() { return DXUTGetState()->GetKeyboardFlag(); }
void __cdecl dxut::core::DXUTAllowShortcutKeys(bool allow) { DXUTGetState()->SetAllowShortcutKeys(allow); }

void __cdecl dxut::core::DXUTDisplayErrorMessage(long hr) {
    int exitCode = 1;
    const char* text = nullptr;
    switch (static_cast<unsigned long>(hr)) {   // DXUTERR_*
    case 0x80040901: exitCode = 2; text = "Could not initialize Direct3D. You may want to check that the latest version of DirectX is correctly installed"
              " on your system.  Also make sure that this program was compiled with header files that match the installed Dir"
              "ectX DLLs."; break;
    case 0x80040902: exitCode = 3; text = GetSystemMetrics(SM_REMOTESESSION) ? "Direct3D does not work over a remote session." : "Could not find any compatible Direct3D devices."; break;
    case 0x80040903: exitCode = 4; text = "Could not find required media. Ensure that the DirectX SDK is correctly installed."; break;
    case 0x80040904: exitCode = 5; text = "The D3D device has a non-zero reference count, meaning some objects were not released."; break;
    case 0x80040905: exitCode = 6; text = "Failed creating the Direct3D device."; break;
    case 0x80040906: exitCode = 7; text = "Failed resetting the Direct3D device."; break;
    case 0x80040907: exitCode = 8; text = "Failed creating Direct3D device objects."; break;
    case 0x80040908: exitCode = 9; text = "Failed resetting Direct3D device objects."; break;
    case 0x80040909: exitCode = 10; text = "Incorrect version of Direct3D and/or D3DX."; break;
    }
    DXUTGetState()->SetExitCode(exitCode);
    const bool show = DXUTGetState()->GetShowMsgBoxOnError();
    if (!text || !show) return;
    if (!DXUTGetWindowTitle()[0]) MessageBoxA(DXUTGetHWND(), text, "DirectX Application", MB_ICONERROR);
    else MessageBoxA(DXUTGetHWND(), text, DXUTGetWindowTitle(), MB_ICONERROR);
}

void __cdecl dxut::core::DXUTCleanup3DEnvironment(bool releaseSettings) {
    void* device = DXUTGetD3DDevice();
    if (!device) return;
    DXUTGetState()->SetInsideDeviceCallback(true);
    if (DXUTGetState()->GetDeviceObjectsReset()) {
        if (const auto lost = DXUTGetState()->GetDeviceLostFunc()) lost(DXUTGetState()->GetDeviceLostFuncUserContext());
        DXUTGetState()->SetDeviceObjectsReset(false);
        DXUTGetGlobalResourceCache()->CDXUTResourceCache::OnLostDevice();
    }
    if (DXUTGetState()->GetDeviceObjectsCreated()) {
        if (const auto destroyed = DXUTGetState()->GetDeviceDestroyedFunc()) destroyed(DXUTGetState()->GetDeviceDestroyedFuncUserContext());
        DXUTGetState()->SetDeviceObjectsCreated(false);
        DXUTGetGlobalResourceCache()->CDXUTResourceCache::OnDestroyDevice();
    }
    DXUTGetState()->SetInsideDeviceCallback(false);
    if (ComCall<unsigned long, 0x08>(device) > 0) DXUTDisplayErrorMessage(static_cast<long>(0x80040904));   // DXUTERR_NONZEROREFCOUNT
    DXUTGetState()->SetD3DDevice(nullptr);
    if (releaseSettings) {
        if (DXUTDeviceSettings* settings = DXUTGetState()->GetCurrentDeviceSettings()) samp::crt::Delete(settings);
        DXUTGetState()->SetCurrentDeviceSettings(nullptr);
    }
    std::memset(DXUTGetState()->GetBackBufferSurfaceDesc(), 0, sizeof DXUTState::m_BackBufferSurfaceDesc);
    std::memset(DXUTGetState()->GetCaps(), 0, sizeof DXUTState::m_Caps);
    DXUTGetState()->SetDeviceCreated(false);
}

void __cdecl dxut::core::DXUTShutdown(int exitCode) {
    if (const HWND wnd = DXUTGetHWND()) SendMessageA(wnd, WM_CLOSE, 0, 0);
    DXUTGetState()->SetExitCode(exitCode);
    DXUTCleanup3DEnvironment(true);
    DXUTAllowShortcutKeys(true);
    DXUTGetState()->SetDeviceList(nullptr);
    if (void* d3d = DXUTGetD3DObject()) ComCall<unsigned long, 0x08>(d3d);
    DXUTGetState()->SetD3D(nullptr);
}

void InjectDxutStateHooks() {
    RH_METHOD("DXUTState::Create", 0x100780B0, &dxut::DXUTState::Create);
    RH_METHOD("DXUTState::SetD3D", 0x10078110, &dxut::DXUTState::SetD3D);
    RH_METHOD("DXUTState::GetD3D", 0x10078150, &dxut::DXUTState::GetD3D);
    RH_METHOD("DXUTState::SetD3DDevice", 0x10078190, &dxut::DXUTState::SetD3DDevice);
    RH_METHOD("DXUTState::GetD3DDevice", 0x100781D0, &dxut::DXUTState::GetD3DDevice);
    RH_METHOD("DXUTState::SetDeviceList", 0x10078210, &dxut::DXUTState::SetDeviceList);
    RH_METHOD("DXUTState::SetCurrentDeviceSettings", 0x10078290, &dxut::DXUTState::SetCurrentDeviceSettings);
    RH_METHOD("DXUTState::GetCurrentDeviceSettings", 0x100782D0, &dxut::DXUTState::GetCurrentDeviceSettings);
    RH_METHOD("DXUTState::GetBackBufferSurfaceDesc", 0x10078310, &dxut::DXUTState::GetBackBufferSurfaceDesc);
    RH_METHOD("DXUTState::GetCaps", 0x10078350, &dxut::DXUTState::GetCaps);
    RH_METHOD("DXUTState::GetHWNDDeviceFullScreen", 0x10078450, &dxut::DXUTState::GetHWNDDeviceFullScreen);
    RH_METHOD("DXUTState::GetHWNDDeviceWindowed", 0x100784D0, &dxut::DXUTState::GetHWNDDeviceWindowed);
    RH_METHOD("DXUTState::GetTime", 0x10078B10, &dxut::DXUTState::GetTime);
    RH_METHOD("DXUTState::SetAllowShortcutKeys", 0x10078FB0, &dxut::DXUTState::SetAllowShortcutKeys);
    RH_METHOD("DXUTState::GetShowMsgBoxOnError", 0x100791B0, &dxut::DXUTState::GetShowMsgBoxOnError);
    RH_METHOD("DXUTState::SetExitCode", 0x10079530, &dxut::DXUTState::SetExitCode);
    RH_METHOD("DXUTState::SetDeviceCreated", 0x100796B0, &dxut::DXUTState::SetDeviceCreated);
    RH_METHOD("DXUTState::SetInsideDeviceCallback", 0x100798B0, &dxut::DXUTState::SetInsideDeviceCallback);
    RH_METHOD("DXUTState::SetDeviceObjectsCreated", 0x100799B0, &dxut::DXUTState::SetDeviceObjectsCreated);
    RH_METHOD("DXUTState::GetDeviceObjectsCreated", 0x100799F0, &dxut::DXUTState::GetDeviceObjectsCreated);
    RH_METHOD("DXUTState::SetDeviceObjectsReset", 0x10079A30, &dxut::DXUTState::SetDeviceObjectsReset);
    RH_METHOD("DXUTState::GetDeviceObjectsReset", 0x10079A70, &dxut::DXUTState::GetDeviceObjectsReset);
    RH_METHOD("DXUTState::GetKeyboardFlag", 0x10079E30, &dxut::DXUTState::GetKeyboardFlag);
    RH_METHOD("DXUTState::GetDeviceLostFunc", 0x1007A8B0, &dxut::DXUTState::GetDeviceLostFunc);
    RH_METHOD("DXUTState::GetDeviceDestroyedFunc", 0x1007A930, &dxut::DXUTState::GetDeviceDestroyedFunc);
    RH_METHOD("DXUTState::GetDeviceLostFuncUserContext", 0x1007ADF0, &dxut::DXUTState::GetDeviceLostFuncUserContext);
    RH_METHOD("DXUTState::GetDeviceDestroyedFuncUserContext", 0x1007AE70, &dxut::DXUTState::GetDeviceDestroyedFuncUserContext);
    RH_METHOD("DXUTState::GetWindowTitle", 0x1007B2B0, &dxut::DXUTState::GetWindowTitle);
    RH_FN("DXUTIsWindowed", 0x1007B330, &dxut::core::DXUTIsWindowed);
    RH_FN("DXUTGetHWND", 0x1007BD40, &dxut::core::DXUTGetHWND);
    RH_FN("DXUTGetD3DObject", 0x1007D1D0, &dxut::core::DXUTGetD3DObject);
    RH_FN("DXUTGetD3DDevice", 0x1007B310, &dxut::core::DXUTGetD3DDevice);
    RH_FN("DXUTGetWindowTitle", 0x1007B320, &dxut::core::DXUTGetWindowTitle);
    RH_FN("DXUTGetTime", 0x1007D2C0, &dxut::core::DXUTGetTime);
    RH_FN("DXUTGetKeyboardFlag", 0x1007D370, &dxut::core::DXUTGetKeyboardFlag);
    RH_FN("DXUTAllowShortcutKeys", 0x1007B2F0, &dxut::core::DXUTAllowShortcutKeys);
    RH_FN("DXUTDisplayErrorMessage", 0x1007BDB0, &dxut::core::DXUTDisplayErrorMessage);
    RH_FN("DXUTCleanup3DEnvironment", 0x1007C1C0, &dxut::core::DXUTCleanup3DEnvironment);
    RH_FN("DXUTShutdown", 0x1007C970, &dxut::core::DXUTShutdown);
    RH_FN("DXUTGetState", 0x1007CA30, &dxut::core::DXUTGetState);
    RH_FN("DXUTState::~DXUTState", 0x100E4C20, &dxut::core::DestroyState);
}
