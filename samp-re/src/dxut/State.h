// DXUT core: the library state (DXUTState), the timer, the D3DX resource cache and the SDK file search.
// The game itself manages the window and the device, so most fields stay zero in samp. The fields were checked against the ctor and the methods in use.
#pragma once
#include "DXUT.h"

namespace dxut {
#pragma pack(push, 1)
struct DXUTDeviceSettings {
    unsigned AdapterOrdinal;                 // +0x00
    int DeviceType;                          // +0x04
    int AdapterFormat;                       // +0x08
    uint32_t BehaviorFlags;                  // +0x0C
    uint32_t pp[8];                          // +0x10 D3DPRESENT_PARAMETERS up to the Windowed field
    BOOL Windowed;                           // +0x30 pp.Windowed
};

struct DXUTState {
    void* m_D3D;                             // +0x000 IDirect3D9
    void* m_D3DDevice;                       // +0x004 IDirect3DDevice9
    void* m_DeviceList;                      // +0x008 CD3DEnumeration
    DXUTDeviceSettings* m_CurrentDeviceSettings;   // +0x00C
    uint32_t m_BackBufferSurfaceDesc[8];     // +0x010 D3DSURFACE_DESC
    uint32_t m_Caps[0x4C];                   // +0x030 D3DCAPS9
    uint8_t _pad160[4];
    HWND m_HWNDDeviceFullScreen;             // +0x164
    HWND m_HWNDDeviceWindowed;               // +0x168
    uint8_t _pad16C[0x4C];
    double m_Time;                           // +0x1B8
    uint8_t _pad1C0[0x21];
    bool m_flag1E1;                          // +0x1E1 starts as true
    bool m_AllowShortcutKeys;                // +0x1E2
    uint8_t _pad1E3[0x29];
    bool m_ShowMsgBoxOnError;                // +0x20C starts as true
    uint8_t _pad20D[8];
    bool m_flag215;                          // +0x215 starts as true
    uint8_t _pad216;
    int m_ExitCode;                          // +0x217
    uint8_t _pad21B[2];
    bool m_DeviceCreated;                    // +0x21D
    uint8_t _pad21E[3];
    bool m_DeviceObjectsCreated;             // +0x221
    bool m_DeviceObjectsReset;               // +0x222
    bool m_InsideDeviceCallback;             // +0x223
    uint8_t _pad224;
    bool m_flag225;                          // +0x225 starts as true
    uint8_t _pad226[0xC];
    bool m_KeyboardFlag;                     // +0x232 read by CDXUTDialog::MsgProc
    uint8_t _pad233;
    int m_n234;                              // +0x234 starts as -1
    uint8_t _pad238[2];
    int m_n23A, m_n23E;                      // +0x23A starts as -1
    uint8_t _pad242[0x26];
    void(__stdcall* m_DeviceLostFunc)(void* userContext);        // +0x268
    void(__stdcall* m_DeviceDestroyedFunc)(void* userContext);   // +0x26C
    uint8_t _pad270[0x28];
    void* m_DeviceLostFuncUserContext;       // +0x298
    void* m_DeviceDestroyedFuncUserContext;  // +0x29C
    uint8_t _pad2A0[0x41D];
    char m_WindowTitle[0x100];               // +0x6BD

    void Create();                                          // 0x100780B0
    void SetD3D(void* value);                               // 0x10078110
    void* GetD3D();                                         // 0x10078150
    void SetD3DDevice(void* value);                         // 0x10078190
    void* GetD3DDevice();                                   // 0x100781D0
    void SetDeviceList(void* value);                        // 0x10078210
    void SetCurrentDeviceSettings(DXUTDeviceSettings* value);   // 0x10078290
    DXUTDeviceSettings* GetCurrentDeviceSettings();         // 0x100782D0
    uint32_t* GetBackBufferSurfaceDesc();                   // 0x10078310
    uint32_t* GetCaps();                                    // 0x10078350
    HWND GetHWNDDeviceFullScreen();                         // 0x10078450
    HWND GetHWNDDeviceWindowed();                           // 0x100784D0
    double GetTime();                                       // 0x10078B10
    void SetAllowShortcutKeys(bool value);                  // 0x10078FB0
    bool GetShowMsgBoxOnError();                            // 0x100791B0
    void SetExitCode(int value);                            // 0x10079530
    void SetDeviceCreated(bool value);                      // 0x100796B0
    void SetInsideDeviceCallback(bool value);               // 0x100798B0
    void SetDeviceObjectsCreated(bool value);               // 0x100799B0
    bool GetDeviceObjectsCreated();                         // 0x100799F0
    void SetDeviceObjectsReset(bool value);                 // 0x10079A30
    bool GetDeviceObjectsReset();                           // 0x10079A70
    bool GetKeyboardFlag();                                 // 0x10079E30
    decltype(m_DeviceLostFunc) GetDeviceLostFunc();         // 0x1007A8B0
    decltype(m_DeviceDestroyedFunc) GetDeviceDestroyedFunc();   // 0x1007A930
    void* GetDeviceLostFuncUserContext();                   // 0x1007ADF0
    void* GetDeviceDestroyedFuncUserContext();              // 0x1007AE70
    char* GetWindowTitle();                                 // 0x1007B2B0
};

struct CDXUTTimer {
    bool m_bUsingQPF;                        // +0x00
    bool m_bTimerStopped;                    // +0x01
    int64_t m_llQPFTicksPerSec;              // +0x02
    int64_t m_llStopTime;                    // +0x0A
    int64_t m_llLastElapsedTime;             // +0x12
    int64_t m_llBaseTime;                    // +0x1A

    CDXUTTimer* Construct();                 // 0x10092E30
    double GetAbsoluteTime() { return samp::Thiscall<double>(0x10092FC0, this); }

    // Implementations of the methods above that are called through their original addresses.
    double GetAbsoluteTimeImpl();
};

struct DXUTCacheTexture {
    uint8_t _pad000[0x124];
    int Pool;                                // +0x124 0 — D3DPOOL_DEFAULT
    int Type;                                // +0x128
    void* pTexture;                          // +0x12C
};
struct DXUTCacheEffect {
    uint8_t _pad000[0x110];
    void* pEffect;                           // +0x110
};
struct DXUTCacheFont {
    uint8_t _pad00[0x38];
    void* pFont;                             // +0x38
};
using CacheTextureArray = CGrowableArray<DXUTCacheTexture>;
using CacheEffectArray = CGrowableArray<DXUTCacheEffect>;
using CacheFontArray = CGrowableArray<DXUTCacheFont>;

struct CDXUTResourceCache {
    CacheTextureArray m_TextureCache;        // +0x00
    CacheEffectArray m_EffectCache;          // +0x0C
    CacheFontArray m_FontCache;              // +0x18

    long OnLostDevice();                     // 0x100984A0
    long OnDestroyDevice();                  // 0x10098560
    void Destruct();                         // 0x10098FC0
};
#pragma pack(pop)
VALIDATE_SIZE(DXUTDeviceSettings, 0x34);
VALIDATE_SIZE(DXUTState, 0x7BD);
VALIDATE_SIZE(CDXUTTimer, 0x22);
VALIDATE_SIZE(DXUTCacheTexture, 0x130);
VALIDATE_SIZE(DXUTCacheEffect, 0x114);
VALIDATE_SIZE(DXUTCacheFont, 0x3C);
VALIDATE_SIZE(CDXUTResourceCache, 0x24);

// Implementations. The rest of DXUT and the game call them by address (see the wrappers in DXUT.h).
namespace core {
DXUTState* __cdecl DXUTGetState();                                    // 0x1007CA30
CDXUTResourceCache* __cdecl DXUTGetGlobalResourceCache();             // 0x100990D0
CDXUTTimer* __cdecl DXUTGetGlobalTimer();                             // 0x10095CA0
bool __cdecl DXUTIsWindowed();                                        // 0x1007B330
HWND __cdecl DXUTGetHWND();                                           // 0x1007BD40
void* __cdecl DXUTGetD3DObject();                                     // 0x1007D1D0
void* __cdecl DXUTGetD3DDevice();                                     // 0x1007B310
char* __cdecl DXUTGetWindowTitle();                                   // 0x1007B320
double __cdecl DXUTGetTime();                                         // 0x1007D2C0
bool __cdecl DXUTGetKeyboardFlag();                                   // 0x1007D370
void __cdecl DXUTAllowShortcutKeys(bool allow);                       // 0x1007B2F0
void __cdecl DXUTDisplayErrorMessage(long hr);                        // 0x1007BDB0
void __cdecl DXUTCleanup3DEnvironment(bool releaseSettings);          // 0x1007C1C0
void __cdecl DXUTShutdown(int exitCode);                              // 0x1007C970
char* __cdecl DXUTMediaSearchPath();                                  // 0x10093100
bool __cdecl DXUTFindMediaSearchTypicalDirs(char* out, int cch, const char* leaf, const char* exePath, const char* exeName);   // 0x10096030
bool __cdecl DXUTFindMediaSearchParentDirs(char* out, int cch, const char* startAt, const char* leaf);                         // 0x10096190
long __cdecl DXUTFindDXSDKMediaFileCch(char* out, int cch, const char* filename);                                              // 0x10097120
} // namespace core
} // namespace dxut
