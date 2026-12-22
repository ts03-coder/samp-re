// samp.dll's IDirect3DDevice9 proxy (vtable 0x100ED8C8, 119 methods; InitSamp puts it over GTA's device).
// 113 methods are thunks to the real device (0x1026E888: swap this and jmp into its vtable). The special ones are
// Reset (losing/restoring all of samp's resources: 0x100C47D0 / 0x100C4A30), Present (gui/PlayerTags.cpp),
// CreateDepthStencilSurface without multisampling, EndScene with a check of the GTA pools, SetTransform (keeps copies of the
// view, projection and world matrices for the GUI) and SetTexture (replaces object material and license plate textures).
// The small OnLost/OnReset methods that are only called from here are in this file too.
#include "../game/CGame.h"
#include "../game/GameObjects.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../net/CNetGame.h"
#include "../net/Pools.h"
#include "CChat.h"
#include "../core/OrigCrt.h"
#include "CDeathWindow.h"
#include "CFonts.h"
#include "CInput.h"
#include "CObjectEdit.h"
#include "CSampLogo.h"
#include "CScoreboard.h"

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& F(void* p, size_t off) { return *reinterpret_cast<T*>(static_cast<uint8_t*>(p) + off); }
template <typename R = long, typename... A> inline R VCall(void* obj, size_t off, A... a) {
    return (*reinterpret_cast<R(__stdcall***)(void*, A...)>(obj))[off / 4](obj, a...);
}
// Virtual method with this in ecx (DXUT controls).
template <typename R = void, typename... A> inline R VThis(void* obj, size_t off, A... a) {
    return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(obj))[off / 4](obj, a...);
}
inline void* Device() { return G<void*>(0x1026E888); }
}
// Address of the pointer to the real device, for the naked thunks (samp::VA(0x1026E888)).
void** g_ppD3DDevice = nullptr;

// Thunks: this = the real device, then a tail jump to method n of its vtable.
namespace d3dproxy {
// 0x10073DD0
__declspec(naked) void QueryInterface() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx]
    }
}
// 0x10073DE0
__declspec(naked) void AddRef() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x4]
    }
}
// 0x10073DF0
__declspec(naked) void Release() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x8]
    }
}
// 0x10073E00
__declspec(naked) void TestCooperativeLevel() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xc]
    }
}
// 0x10073E10
__declspec(naked) void GetAvailableTextureMem() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x10]
    }
}
// 0x10073E20
__declspec(naked) void EvictManagedResources() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x14]
    }
}
// 0x10073E30
__declspec(naked) void GetDirect3D() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x18]
    }
}
// 0x10073E40
__declspec(naked) void GetDeviceCaps() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1c]
    }
}
// 0x10073E50
__declspec(naked) void GetDisplayMode() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x20]
    }
}
// 0x10073E60
__declspec(naked) void GetCreationParameters() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x24]
    }
}
// 0x10073E70
__declspec(naked) void SetCursorProperties() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x28]
    }
}
// 0x10073E80
__declspec(naked) void SetCursorPosition() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x2c]
    }
}
// 0x10073E90
__declspec(naked) void ShowCursor() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x30]
    }
}
// 0x10073EA0
__declspec(naked) void CreateAdditionalSwapChain() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x34]
    }
}
// 0x10073EB0
__declspec(naked) void GetSwapChain() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x38]
    }
}
// 0x10073EC0
__declspec(naked) void GetNumberOfSwapChains() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x3c]
    }
}
// 0x10073F00
__declspec(naked) void GetBackBuffer() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x48]
    }
}
// 0x10073F10
__declspec(naked) void GetRasterStatus() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x4c]
    }
}
// 0x10073F20
__declspec(naked) void SetDialogBoxMode() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x50]
    }
}
// 0x10073F30
__declspec(naked) void SetGammaRamp() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x54]
    }
}
// 0x10073F40
__declspec(naked) void GetGammaRamp() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x58]
    }
}
// 0x10073F50
__declspec(naked) void CreateTexture() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x5c]
    }
}
// 0x10073F60
__declspec(naked) void CreateVolumeTexture() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x60]
    }
}
// 0x10073F70
__declspec(naked) void CreateCubeTexture() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x64]
    }
}
// 0x10073F80
__declspec(naked) void CreateVertexBuffer() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x68]
    }
}
// 0x10073F90
__declspec(naked) void CreateIndexBuffer() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x6c]
    }
}
// 0x10073FA0
__declspec(naked) void CreateRenderTarget() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x70]
    }
}
// 0x10073FD0
__declspec(naked) void UpdateSurface() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x78]
    }
}
// 0x10073FE0
__declspec(naked) void UpdateTexture() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x7c]
    }
}
// 0x10073FF0
__declspec(naked) void GetRenderTargetData() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x80]
    }
}
// 0x10074010
__declspec(naked) void GetFrontBufferData() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x84]
    }
}
// 0x10074030
__declspec(naked) void StretchRect() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x88]
    }
}
// 0x10074050
__declspec(naked) void ColorFill() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x8c]
    }
}
// 0x10074070
__declspec(naked) void CreateOffscreenPlainSurface() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x90]
    }
}
// 0x10074090
__declspec(naked) void SetRenderTarget() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x94]
    }
}
// 0x100740B0
__declspec(naked) void GetRenderTarget() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x98]
    }
}
// 0x100740D0
__declspec(naked) void SetDepthStencilSurface() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x9c]
    }
}
// 0x100740F0
__declspec(naked) void GetDepthStencilSurface() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xa0]
    }
}
// 0x10074110
__declspec(naked) void BeginScene() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xa4]
    }
}
// 0x10074160
__declspec(naked) void Clear() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xac]
    }
}
// 0x100741D0
__declspec(naked) void GetTransform() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xb4]
    }
}
// 0x100741F0
__declspec(naked) void MultiplyTransform() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xb8]
    }
}
// 0x10074210
__declspec(naked) void SetViewport() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xbc]
    }
}
// 0x10074230
__declspec(naked) void GetViewport() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xc0]
    }
}
// 0x10074250
__declspec(naked) void SetMaterial() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xc4]
    }
}
// 0x10074270
__declspec(naked) void GetMaterial() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xc8]
    }
}
// 0x10074290
__declspec(naked) void SetLight() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xcc]
    }
}
// 0x100742B0
__declspec(naked) void GetLight() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xd0]
    }
}
// 0x100742D0
__declspec(naked) void LightEnable() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xd4]
    }
}
// 0x100742F0
__declspec(naked) void GetLightEnable() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xd8]
    }
}
// 0x10074310
__declspec(naked) void SetClipPlane() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xdc]
    }
}
// 0x10074330
__declspec(naked) void GetClipPlane() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xe0]
    }
}
// 0x10074350
__declspec(naked) void SetRenderState() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xe4]
    }
}
// 0x10074370
__declspec(naked) void GetRenderState() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xe8]
    }
}
// 0x10074390
__declspec(naked) void CreateStateBlock() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xec]
    }
}
// 0x100743B0
__declspec(naked) void BeginStateBlock() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xf0]
    }
}
// 0x100743D0
__declspec(naked) void EndStateBlock() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xf4]
    }
}
// 0x100743F0
__declspec(naked) void SetClipStatus() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xf8]
    }
}
// 0x10074410
__declspec(naked) void GetClipStatus() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xfc]
    }
}
// 0x10074430
__declspec(naked) void GetTexture() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x100]
    }
}
// 0x10074590
__declspec(naked) void GetTextureStageState() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x108]
    }
}
// 0x100745B0
__declspec(naked) void SetTextureStageState() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x10c]
    }
}
// 0x100745D0
__declspec(naked) void GetSamplerState() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x110]
    }
}
// 0x100745F0
__declspec(naked) void SetSamplerState() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x114]
    }
}
// 0x10074610
__declspec(naked) void ValidateDevice() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x118]
    }
}
// 0x10074630
__declspec(naked) void SetPaletteEntries() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x11c]
    }
}
// 0x10074650
__declspec(naked) void GetPaletteEntries() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x120]
    }
}
// 0x10074670
__declspec(naked) void SetCurrentTexturePalette() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x124]
    }
}
// 0x10074690
__declspec(naked) void GetCurrentTexturePalette() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x128]
    }
}
// 0x100746B0
__declspec(naked) void SetScissorRect() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x12c]
    }
}
// 0x100746D0
__declspec(naked) void GetScissorRect() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x130]
    }
}
// 0x100746F0
__declspec(naked) void SetSoftwareVertexProcessing() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x134]
    }
}
// 0x10074710
__declspec(naked) void GetSoftwareVertexProcessing() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x138]
    }
}
// 0x10074730
__declspec(naked) void SetNPatchMode() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x13c]
    }
}
// 0x10074750
__declspec(naked) void GetNPatchMode() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x140]
    }
}
// 0x10074770
__declspec(naked) void DrawPrimitive() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x144]
    }
}
// 0x10074790
__declspec(naked) void DrawIndexedPrimitive() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x148]
    }
}
// 0x100747B0
__declspec(naked) void DrawPrimitiveUP() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x14c]
    }
}
// 0x100747D0
__declspec(naked) void DrawIndexedPrimitiveUP() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x150]
    }
}
// 0x100747F0
__declspec(naked) void ProcessVertices() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x154]
    }
}
// 0x10074810
__declspec(naked) void CreateVertexDeclaration() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x158]
    }
}
// 0x10074830
__declspec(naked) void SetVertexDeclaration() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x15c]
    }
}
// 0x10074850
__declspec(naked) void GetVertexDeclaration() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x160]
    }
}
// 0x10074870
__declspec(naked) void SetFVF() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x164]
    }
}
// 0x10074890
__declspec(naked) void GetFVF() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x168]
    }
}
// 0x100748B0
__declspec(naked) void CreateVertexShader() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x16c]
    }
}
// 0x100748D0
__declspec(naked) void SetVertexShader() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x170]
    }
}
// 0x100748F0
__declspec(naked) void GetVertexShader() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x174]
    }
}
// 0x10074910
__declspec(naked) void SetVertexShaderConstantF() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x178]
    }
}
// 0x10074930
__declspec(naked) void GetVertexShaderConstantF() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x17c]
    }
}
// 0x10074950
__declspec(naked) void SetVertexShaderConstantI() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x180]
    }
}
// 0x10074970
__declspec(naked) void GetVertexShaderConstantI() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x184]
    }
}
// 0x10074990
__declspec(naked) void SetVertexShaderConstantB() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x188]
    }
}
// 0x100749B0
__declspec(naked) void GetVertexShaderConstantB() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x18c]
    }
}
// 0x100749D0
__declspec(naked) void SetStreamSource() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x190]
    }
}
// 0x100749F0
__declspec(naked) void GetStreamSource() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x194]
    }
}
// 0x10074A10
__declspec(naked) void SetStreamSourceFreq() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x198]
    }
}
// 0x10074A30
__declspec(naked) void GetStreamSourceFreq() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x19c]
    }
}
// 0x10074A50
__declspec(naked) void SetIndices() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1a0]
    }
}
// 0x10074A70
__declspec(naked) void GetIndices() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1a4]
    }
}
// 0x10074A90
__declspec(naked) void CreatePixelShader() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1a8]
    }
}
// 0x10074AB0
__declspec(naked) void SetPixelShader() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1ac]
    }
}
// 0x10074AD0
__declspec(naked) void GetPixelShader() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1b0]
    }
}
// 0x10074AF0
__declspec(naked) void SetPixelShaderConstantF() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1b4]
    }
}
// 0x10074B10
__declspec(naked) void GetPixelShaderConstantF() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1b8]
    }
}
// 0x10074B30
__declspec(naked) void SetPixelShaderConstantI() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1bc]
    }
}
// 0x10074B50
__declspec(naked) void GetPixelShaderConstantI() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1c0]
    }
}
// 0x10074B70
__declspec(naked) void SetPixelShaderConstantB() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1c4]
    }
}
// 0x10074B90
__declspec(naked) void GetPixelShaderConstantB() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1c8]
    }
}
// 0x10074BB0
__declspec(naked) void DrawRectPatch() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1cc]
    }
}
// 0x10074BD0
__declspec(naked) void DrawTriPatch() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1d0]
    }
}
// 0x10074BF0
__declspec(naked) void DeletePatch() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1d4]
    }
}
// 0x10074C10
__declspec(naked) void CreateQuery() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1d8]
    }
}

// 0x10073FB0 — CreateDepthStencilSurface: MultiSample := D3DMULTISAMPLE_NONE.
__declspec(naked) void CreateDepthStencilSurface() {
    __asm {
        mov eax, g_ppD3DDevice
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 0x14], 0
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 29 * 4]
    }
}
}

class CLabelRendererDev {
public:
    // 0x1006B480 / 0x1006B490: CLabelRenderer: sprite OnLostDevice / OnResetDevice.
    void OnLostDevice() { if (void* s = F<void*>(this, 4)) VCall(s, 0x30); }
    void OnResetDevice() { if (void* s = F<void*>(this, 4)) VCall(s, 0x34); }
};
// CMaterialTextGenerator (0x1026E8EC): +0 device, +4/+8 D3DX sprites.
class CMaterialTextGenerator {
public:
    CMaterialTextGenerator* Construct(void* device);   // 0x10070190
    void OnLostDevice();                                // 0x10070140
    void OnResetDevice();                               // 0x10070170
    void* Generate(const char* text, const char* face, int fontSize, int width, int height, uint32_t fontColor,
                   uint32_t bgColor, int bold, uint8_t align);   // 0x100701C0
};
// 0x100701C0: object material text (SetObjectMaterialText) into a new width×height texture: rendered through
// ID3DXRenderToSurface with font face (using samp's ID3DXFont proxy). Returns an IDirect3DTexture9 or nullptr.
// Same as in the original, the font proxy (8 bytes) is never freed, and neither is the texture if the font fails.
void* CMaterialTextGenerator::Generate(const char* text, const char* face, int fontSize, int width, int height,
                                       uint32_t fontColor, uint32_t bgColor, int bold, uint8_t align) {
    void* device = F<void*>(this, 0);
    if (!device || !G<void*>(0x1026E8E4)) return nullptr;   // g_pFonts
    uint8_t mode[0x10];
    VCall(device, 0x20, 0, mode);   // GetDisplayMode
    void* texture;
    if (dx::CreateTexture(device, width, height, 1, 1, bgColor ? 0x16 : 0x15, 0, &texture) < 0) return nullptr;
    void* surface;
    VCall(texture, 0x48, 0, &surface);   // GetSurfaceLevel
    uint32_t desc[8];                     // D3DSURFACE_DESC
    VCall(surface, 0x30, desc);           // GetDesc
    void* rts;
    if (dx::CreateRenderToSurface(device, desc[6], desc[7], desc[0], 1, 0x50, &rts) < 0) return nullptr;   // D3DFMT_D16
    const uint32_t weight = bold ? 700 : 400;
    uint32_t format = 0;
    if (align == 1) format = 5;        // DT_CENTER | DT_VCENTER
    else if (align == 2) format = 2;   // DT_RIGHT
    void* font;
    if (dx::CreateD3DXFont(device, fontSize, 0, weight, 1, 0, 1, 0, 0, 0, face, &font) < 0) {
        G<CChat*>(0x1026E8C8)->AddInfoMessage("SignText: Can't create font %s", face);
        return nullptr;
    }
    void** proxy = static_cast<void**>(samp::crt::New(8));
    if (proxy) proxy[0] = reinterpret_cast<void*>(samp::VA(0x100EA3B8));   // ID3DXFont proxy vtable
    proxy[1] = font;
    VCall(rts, 0x14, surface, nullptr);   // BeginScene
    VCall(device, 0xAC, 0, nullptr, 3, bgColor, 0.0f, 0);   // Clear(TARGET | ZBUFFER)
    VCall(F<void*>(this, 4), 0x20, 0x10);   // Sprite::Begin(D3DXSPRITE_ALPHABLEND)
    if (!bgColor) VCall(device, 0xE4, 0x14, 0xE);   // SetRenderState(D3DRS_DESTBLEND, …)
    RECT rect;
    rect.bottom = height;
    rect.right = width;
    rect.left = 0;
    rect.top = 0;
    VCall<int>(proxy, 0x38, F<void*>(this, 4), text, -1, &rect, format | 0x100, fontColor);   // DrawTextA, DT_NOCLIP
    VCall(F<void*>(this, 4), 0x2C);   // Sprite::End
    VCall(rts, 0x18, 0);              // EndScene
    VCall(proxy, 0x08);               // Release
    if (surface) {
        VCall(surface, 0x08);
        surface = nullptr;
    }
    if (rts) VCall(rts, 0x08);
    return texture;
}
void CMaterialTextGenerator::OnLostDevice() {
    for (size_t off : {size_t(8), size_t(4)}) {
        if (void*& s = F<void*>(this, off)) {
            VCall(s, 0x08);
            s = nullptr;
        }
    }
}
void CMaterialTextGenerator::OnResetDevice() {
    dx::CreateSprite(F<void*>(this, 0), &F<void*>(this, 4));
    dx::CreateSprite(F<void*>(this, 0), &F<void*>(this, 8));
}
CMaterialTextGenerator* CMaterialTextGenerator::Construct(void* device) {
    F<void*>(this, 0) = device;
    F<void*>(this, 4) = nullptr;
    F<void*>(this, 8) = nullptr;
    OnResetDevice();
    return this;
}
// 0x1006E270: CScoreboard: closes the scoreboard (restore gives control back to the player).
class CScoreboardClose {
public:
    void Close(uint8_t restore) {
        if (!F<int>(this, 0) || !F<void*>(this, 0x34)) return;
        F<uint8_t>(F<void*>(this, 0x34), 0x13) = 0;
        VThis(F<void*>(this, 0x38), 0x38, 0);   // player list: virtual methods of a DXUT control
        VThis(F<void*>(this, 0x38), 0x40, 0);
        if (restore) samp::pGame()->Unk_1009FFE0(0, 0);
        F<int>(this, 0) = 0;
    }
};

namespace game {
// 0x100A3D60: texture of the vehicle material GTA is drawing now (material 0x10151418, texture at +0x34).
void* __cdecl GetRenderedMaterialTexture() {
    if (!G<void*>(0x10151418)) return nullptr;
    G<void*>(0x1015141C) = F<void*>(G<void*>(0x10151418), 0x34);
    return G<void*>(0x1015141C);
}
}

namespace d3dproxy {
// 0x100C47D0: device lost: releases the D3D resources of all samp objects, closes the input and scoreboard.
void __cdecl OnDeviceLost() {
    if (void* t = G<void*>(0x1026E890)) samp::Thiscall<void>(0x1006CEE0, t);   // CPlayerTags::OnLostDevice
    if (CFonts* f = G<CFonts*>(0x1026E8E4)) f->OnLostDevice();
    if (CSampLogo* l = G<CSampLogo*>(0x1026E8D8)) l->OnLostDevice();
    if (void* r = G<void*>(0x1026E8A4)) samp::Thiscall<void>(0x1006B480, r);   // CLabelRenderer::OnLostDevice
    if (void* p = G<void*>(0x1026E8E8)) samp::Thiscall<void>(0x1006D040, p);   // CLicensePlate::Release
    if (void* m = G<void*>(0x1026E8EC)) samp::Thiscall<void>(0x10070140, m);   // CMaterialTextGenerator::OnLostDevice
    if (CNetGame* ng = samp::pNetGame())
        if (CObjectPool* op = ng->m_pPools->m_pObject) op->Unk_10012800();
    static const size_t dwFonts[5] = {0x137, 0x13B, 0x13F, 0x14F, 0x153};
    for (size_t off : dwFonts) {
        CDeathWindow* dw = samp::pDeathWindow();
        if (!dw) break;
        if (void* f = F<void*>(dw, off)) VCall(f, 0x40);   // ID3DXFont::OnLostDevice
    }
    if (CDeathWindow* dw = samp::pDeathWindow())
        if (void* s = dw->m_pSprite) VCall(s, 0x30);
    if (CObjectEdit* oe = G<CObjectEdit*>(0x1026E8A8)) {
        if (void* f = oe->m_pIconFont) VCall(f, 0x40);
        if ((oe = G<CObjectEdit*>(0x1026E8A8)) && oe->m_pButtonFont) VCall(oe->m_pButtonFont, 0x40);
        if ((oe = G<CObjectEdit*>(0x1026E8A8)) && oe->m_pLine) VCall(oe->m_pLine, 0x48);   // ID3DXLine::OnLostDevice
    }
    if (CChat* c = samp::pChat()) {
        c->OnLostDevice();
        if ((c = samp::pChat()) && c->m_pSprite) VCall(c->m_pSprite, 0x30);
        if ((c = samp::pChat()) && c->m_pSprite2) VCall(c->m_pSprite2, 0x30);
    }
    if (CInput* in = samp::pInput())
        if (in->m_bEnabled) in->Close();
    if (void* sb = samp::pScoreboard())
        if (F<int>(sb, 0)) samp::Thiscall<void>(0x1006E270, sb, 1);   // CScoreboard::Close
    if (void* rm = G<void*>(0x1026E968)) samp::Thiscall<void>(0x100868D0, rm);   // CDXUTDialogResourceManager::OnD3D9LostDevice
    if (void*& cur = G<void*>(0x1026E984)) {   // surface of the mouse.png cursor
        VCall(cur, 0x08);
        cur = nullptr;
    }
    G<int>(0x1012DD40) = 0;
    G<int>(0x10113AC0) = 0;
    if (CNetGame* ng = samp::pNetGame()) {
        if (CVehiclePool* vp = ng->m_pPools->m_pVehicle) {
            vp->m_bNeedsToInitLicensePlates = 0;
            samp::pNetGame()->m_pPools->m_pVehicle->Unk_1001E690();
        }
        if (CNetGame* ng2 = samp::pNetGame())
            if (CTextDrawPool* td = ng2->m_pPools->m_pTextDraw) td->Unk_1001E150();
    }
}
// 0x100C4A30: device restored: resources again, cursor from mouse.png, scoreboard layout and control mode.
void __cdecl OnDeviceReset() {
    SetCursor(nullptr);
    if (void* rm = G<void*>(0x1026E968)) samp::Thiscall<long>(0x10086870, rm);   // CDXUTDialogResourceManager::OnD3D9ResetDevice
    if (void* t = G<void*>(0x1026E890)) samp::Thiscall<void>(0x1006CF10, t);     // CPlayerTags::OnResetDevice
    if (CFonts* f = G<CFonts*>(0x1026E8E4)) f->OnResetDevice();
    if (CSampLogo* l = G<CSampLogo*>(0x1026E8D8)) l->OnResetDevice();
    if (void* r = G<void*>(0x1026E8A4)) samp::Thiscall<void>(0x1006B490, r);     // CLabelRenderer::OnResetDevice
    if (void* p = G<void*>(0x1026E8E8)) samp::Thiscall<void>(0x1006D090, p);     // CLicensePlate::Init
    if (void* m = G<void*>(0x1026E8EC)) samp::Thiscall<void>(0x10070170, m);     // CMaterialTextGenerator::OnResetDevice
    static const size_t dwFonts[5] = {0x137, 0x13B, 0x13F, 0x14F, 0x153};
    for (size_t off : dwFonts) {
        CDeathWindow* dw = samp::pDeathWindow();
        if (!dw) break;
        if (void* f = F<void*>(dw, off)) VCall(f, 0x44);   // ID3DXFont::OnResetDevice
    }
    if (CDeathWindow* dw = samp::pDeathWindow())
        if (void* s = dw->m_pSprite) VCall(s, 0x34);
    if (CObjectEdit* oe = G<CObjectEdit*>(0x1026E8A8)) {
        if (void* f = oe->m_pIconFont) VCall(f, 0x44);
        if ((oe = G<CObjectEdit*>(0x1026E8A8)) && oe->m_pButtonFont) VCall(oe->m_pButtonFont, 0x44);
        if ((oe = G<CObjectEdit*>(0x1026E8A8)) && oe->m_pLine) VCall(oe->m_pLine, 0x4C);
    }
    if (CChat* c = samp::pChat()) {
        c->OnResetDevice();
        if ((c = samp::pChat()) && c->m_pSprite) VCall(c->m_pSprite, 0x34);
        if ((c = samp::pChat()) && c->m_pSprite2) VCall(c->m_pSprite2, 0x34);
    }
    VCall(Device(), 0x90, 0x20u, 0x20u, 0x15u, 2u, &G<void*>(0x1026E984), static_cast<void*>(nullptr));   // SYSTEMMEM
    samp::Stdcall<long>(0x100C6606, G<void*>(0x1026E984), nullptr, nullptr,
                        reinterpret_cast<const char*>(samp::VA(0x100ED8B8)), nullptr, 1u, 0u, nullptr);   // D3DXLoadSurfaceFromFileA("mouse.png")
    if (void* cur = G<void*>(0x1026E984)) VCall(Device(), 0x28, 0u, 0u, cur);   // SetCursorProperties
    if (CScoreboard* sb = samp::pScoreboard()) sb->Recalc();
    if (!samp::pGame()->Unk_100A0210()) {
        samp::pGame()->Unk_1009FFE0(2, 0);
        samp::pGame()->Unk_1009FFE0(0, 1);
        samp::pGame()->Unk_1009FEC0();
    }
    G<int>(0x10113AC0) = 1;
    if (CNetGame* ng = samp::pNetGame())
        if (CVehiclePool* vp = ng->m_pPools->m_pVehicle) vp->m_bNeedsToInitLicensePlates = 1;
}

// 0x10073ED0 — Reset.
long __stdcall Reset(void* /*proxy*/, void* params) {
    samp::Cdecl<void>(0x100C47D0);   // d3dproxy::OnDeviceLost
    long hr = VCall(Device(), 0x40, params);
    if (hr >= 0) samp::Cdecl<void>(0x100C4A30);   // d3dproxy::OnDeviceReset
    return hr;
}
// 0x10074130: EndScene between two checks of the GTA pools.
long __stdcall EndScene(void* /*proxy*/) {
    samp::Cdecl<void>(0x1009D1A0);   // game::CheckPoolIntegrity
    long hr = VCall(Device(), 0xA8);
    samp::Cdecl<void>(0x1009D1A0);
    return hr;
}
// 0x10074180: SetTransform: copies of the view (2), projection (3) and world (0x100) matrices for the GUI's D3DXVec3Project.
long __stdcall SetTransform(void* /*proxy*/, int state, const float* m) {
    float* dst = nullptr;
    switch (state) {
    case 2: dst = &G<float>(0x10140AC0); break;
    case 3: dst = &G<float>(0x10140B00); break;
    case 0x100: dst = &G<float>(0x10140B40); break;
    default: break;
    }
    if (dst)
        for (int i = 0; i < 16; ++i) dst[i] = m[i];
    return VCall(Device(), 0xB0, state, m);
}
// 0x10074450: SetTexture: for an object with replaced materials (0x101A2348/0x101A234C, original textures
// +0x110B[16] -> replacements +0x114B[16]) sets the replacement. For a vehicle's license plate texture, sets samp's plate
// for that vehicle (CVehicle +0x8F) or the default one (CLicensePlate +0x20), with filtering.
long __stdcall SetTexture(void* /*proxy*/, uint32_t stage, void* tex) {
    if (G<int>(0x101A2348)) {
        if (void* obj = G<void*>(0x101A234C)) {
            int& i = G<int>(0x10140AB0);
            for (i = 0; i < 16; ++i)
                if (F<void*>(obj, 0x110B + i * 4) == tex && F<void*>(obj, 0x114B + i * 4))
                    return VCall(Device(), 0x104, stage, F<void*>(obj, 0x114B + i * 4));
        }
    }
    void* cur = samp::Cdecl<void*>(0x100A3D60);   // game::GetRenderedMaterialTexture
    if (cur && cur == tex && samp::pNetGame()) {
        if (CVehiclePool* vp = samp::pNetGame()->m_pPools->m_pVehicle) {
            CVehicle* v = vp->GetAt(vp->FindIDFromGtaPtr(G<void*>(0x10151428)));
            if (v && F<void*>(v, 0x8F)) {
                samp::Cdecl<void>(0x100C46A0, 9, 2);   // game::RwRenderStateSet(TEXTUREFILTER, LINEAR)
                return VCall(Device(), 0x104, stage, F<void*>(v, 0x8F));
            }
            if (F<void*>(G<void*>(0x1026E8E8), 0x20)) {
                samp::Cdecl<void>(0x100C46A0, 9, 2);
                return VCall(Device(), 0x104, stage, F<void*>(G<void*>(0x1026E8E8), 0x20));
            }
        }
    }
    return VCall(Device(), 0x104, stage, tex);
}
} // namespace d3dproxy

void InjectD3DProxyHooks() {
    g_ppD3DDevice = &G<void*>(0x1026E888);
    RH_FN("d3dproxy::QueryInterface", 0x10073DD0, &d3dproxy::QueryInterface);
    RH_FN("d3dproxy::AddRef", 0x10073DE0, &d3dproxy::AddRef);
    RH_FN("d3dproxy::Release", 0x10073DF0, &d3dproxy::Release);
    RH_FN("d3dproxy::TestCooperativeLevel", 0x10073E00, &d3dproxy::TestCooperativeLevel);
    RH_FN("d3dproxy::GetAvailableTextureMem", 0x10073E10, &d3dproxy::GetAvailableTextureMem);
    RH_FN("d3dproxy::EvictManagedResources", 0x10073E20, &d3dproxy::EvictManagedResources);
    RH_FN("d3dproxy::GetDirect3D", 0x10073E30, &d3dproxy::GetDirect3D);
    RH_FN("d3dproxy::GetDeviceCaps", 0x10073E40, &d3dproxy::GetDeviceCaps);
    RH_FN("d3dproxy::GetDisplayMode", 0x10073E50, &d3dproxy::GetDisplayMode);
    RH_FN("d3dproxy::GetCreationParameters", 0x10073E60, &d3dproxy::GetCreationParameters);
    RH_FN("d3dproxy::SetCursorProperties", 0x10073E70, &d3dproxy::SetCursorProperties);
    RH_FN("d3dproxy::SetCursorPosition", 0x10073E80, &d3dproxy::SetCursorPosition);
    RH_FN("d3dproxy::ShowCursor", 0x10073E90, &d3dproxy::ShowCursor);
    RH_FN("d3dproxy::CreateAdditionalSwapChain", 0x10073EA0, &d3dproxy::CreateAdditionalSwapChain);
    RH_FN("d3dproxy::GetSwapChain", 0x10073EB0, &d3dproxy::GetSwapChain);
    RH_FN("d3dproxy::GetNumberOfSwapChains", 0x10073EC0, &d3dproxy::GetNumberOfSwapChains);
    RH_FN("d3dproxy::GetBackBuffer", 0x10073F00, &d3dproxy::GetBackBuffer);
    RH_FN("d3dproxy::GetRasterStatus", 0x10073F10, &d3dproxy::GetRasterStatus);
    RH_FN("d3dproxy::SetDialogBoxMode", 0x10073F20, &d3dproxy::SetDialogBoxMode);
    RH_FN("d3dproxy::SetGammaRamp", 0x10073F30, &d3dproxy::SetGammaRamp);
    RH_FN("d3dproxy::GetGammaRamp", 0x10073F40, &d3dproxy::GetGammaRamp);
    RH_FN("d3dproxy::CreateTexture", 0x10073F50, &d3dproxy::CreateTexture);
    RH_FN("d3dproxy::CreateVolumeTexture", 0x10073F60, &d3dproxy::CreateVolumeTexture);
    RH_FN("d3dproxy::CreateCubeTexture", 0x10073F70, &d3dproxy::CreateCubeTexture);
    RH_FN("d3dproxy::CreateVertexBuffer", 0x10073F80, &d3dproxy::CreateVertexBuffer);
    RH_FN("d3dproxy::CreateIndexBuffer", 0x10073F90, &d3dproxy::CreateIndexBuffer);
    RH_FN("d3dproxy::CreateRenderTarget", 0x10073FA0, &d3dproxy::CreateRenderTarget);
    RH_FN("d3dproxy::UpdateSurface", 0x10073FD0, &d3dproxy::UpdateSurface);
    RH_FN("d3dproxy::UpdateTexture", 0x10073FE0, &d3dproxy::UpdateTexture);
    RH_FN("d3dproxy::GetRenderTargetData", 0x10073FF0, &d3dproxy::GetRenderTargetData);
    RH_FN("d3dproxy::GetFrontBufferData", 0x10074010, &d3dproxy::GetFrontBufferData);
    RH_FN("d3dproxy::StretchRect", 0x10074030, &d3dproxy::StretchRect);
    RH_FN("d3dproxy::ColorFill", 0x10074050, &d3dproxy::ColorFill);
    RH_FN("d3dproxy::CreateOffscreenPlainSurface", 0x10074070, &d3dproxy::CreateOffscreenPlainSurface);
    RH_FN("d3dproxy::SetRenderTarget", 0x10074090, &d3dproxy::SetRenderTarget);
    RH_FN("d3dproxy::GetRenderTarget", 0x100740B0, &d3dproxy::GetRenderTarget);
    RH_FN("d3dproxy::SetDepthStencilSurface", 0x100740D0, &d3dproxy::SetDepthStencilSurface);
    RH_FN("d3dproxy::GetDepthStencilSurface", 0x100740F0, &d3dproxy::GetDepthStencilSurface);
    RH_FN("d3dproxy::BeginScene", 0x10074110, &d3dproxy::BeginScene);
    RH_FN("d3dproxy::Clear", 0x10074160, &d3dproxy::Clear);
    RH_FN("d3dproxy::GetTransform", 0x100741D0, &d3dproxy::GetTransform);
    RH_FN("d3dproxy::MultiplyTransform", 0x100741F0, &d3dproxy::MultiplyTransform);
    RH_FN("d3dproxy::SetViewport", 0x10074210, &d3dproxy::SetViewport);
    RH_FN("d3dproxy::GetViewport", 0x10074230, &d3dproxy::GetViewport);
    RH_FN("d3dproxy::SetMaterial", 0x10074250, &d3dproxy::SetMaterial);
    RH_FN("d3dproxy::GetMaterial", 0x10074270, &d3dproxy::GetMaterial);
    RH_FN("d3dproxy::SetLight", 0x10074290, &d3dproxy::SetLight);
    RH_FN("d3dproxy::GetLight", 0x100742B0, &d3dproxy::GetLight);
    RH_FN("d3dproxy::LightEnable", 0x100742D0, &d3dproxy::LightEnable);
    RH_FN("d3dproxy::GetLightEnable", 0x100742F0, &d3dproxy::GetLightEnable);
    RH_FN("d3dproxy::SetClipPlane", 0x10074310, &d3dproxy::SetClipPlane);
    RH_FN("d3dproxy::GetClipPlane", 0x10074330, &d3dproxy::GetClipPlane);
    RH_FN("d3dproxy::SetRenderState", 0x10074350, &d3dproxy::SetRenderState);
    RH_FN("d3dproxy::GetRenderState", 0x10074370, &d3dproxy::GetRenderState);
    RH_FN("d3dproxy::CreateStateBlock", 0x10074390, &d3dproxy::CreateStateBlock);
    RH_FN("d3dproxy::BeginStateBlock", 0x100743B0, &d3dproxy::BeginStateBlock);
    RH_FN("d3dproxy::EndStateBlock", 0x100743D0, &d3dproxy::EndStateBlock);
    RH_FN("d3dproxy::SetClipStatus", 0x100743F0, &d3dproxy::SetClipStatus);
    RH_FN("d3dproxy::GetClipStatus", 0x10074410, &d3dproxy::GetClipStatus);
    RH_FN("d3dproxy::GetTexture", 0x10074430, &d3dproxy::GetTexture);
    RH_FN("d3dproxy::GetTextureStageState", 0x10074590, &d3dproxy::GetTextureStageState);
    RH_FN("d3dproxy::SetTextureStageState", 0x100745B0, &d3dproxy::SetTextureStageState);
    RH_FN("d3dproxy::GetSamplerState", 0x100745D0, &d3dproxy::GetSamplerState);
    RH_FN("d3dproxy::SetSamplerState", 0x100745F0, &d3dproxy::SetSamplerState);
    RH_FN("d3dproxy::ValidateDevice", 0x10074610, &d3dproxy::ValidateDevice);
    RH_FN("d3dproxy::SetPaletteEntries", 0x10074630, &d3dproxy::SetPaletteEntries);
    RH_FN("d3dproxy::GetPaletteEntries", 0x10074650, &d3dproxy::GetPaletteEntries);
    RH_FN("d3dproxy::SetCurrentTexturePalette", 0x10074670, &d3dproxy::SetCurrentTexturePalette);
    RH_FN("d3dproxy::GetCurrentTexturePalette", 0x10074690, &d3dproxy::GetCurrentTexturePalette);
    RH_FN("d3dproxy::SetScissorRect", 0x100746B0, &d3dproxy::SetScissorRect);
    RH_FN("d3dproxy::GetScissorRect", 0x100746D0, &d3dproxy::GetScissorRect);
    RH_FN("d3dproxy::SetSoftwareVertexProcessing", 0x100746F0, &d3dproxy::SetSoftwareVertexProcessing);
    RH_FN("d3dproxy::GetSoftwareVertexProcessing", 0x10074710, &d3dproxy::GetSoftwareVertexProcessing);
    RH_FN("d3dproxy::SetNPatchMode", 0x10074730, &d3dproxy::SetNPatchMode);
    RH_FN("d3dproxy::GetNPatchMode", 0x10074750, &d3dproxy::GetNPatchMode);
    RH_FN("d3dproxy::DrawPrimitive", 0x10074770, &d3dproxy::DrawPrimitive);
    RH_FN("d3dproxy::DrawIndexedPrimitive", 0x10074790, &d3dproxy::DrawIndexedPrimitive);
    RH_FN("d3dproxy::DrawPrimitiveUP", 0x100747B0, &d3dproxy::DrawPrimitiveUP);
    RH_FN("d3dproxy::DrawIndexedPrimitiveUP", 0x100747D0, &d3dproxy::DrawIndexedPrimitiveUP);
    RH_FN("d3dproxy::ProcessVertices", 0x100747F0, &d3dproxy::ProcessVertices);
    RH_FN("d3dproxy::CreateVertexDeclaration", 0x10074810, &d3dproxy::CreateVertexDeclaration);
    RH_FN("d3dproxy::SetVertexDeclaration", 0x10074830, &d3dproxy::SetVertexDeclaration);
    RH_FN("d3dproxy::GetVertexDeclaration", 0x10074850, &d3dproxy::GetVertexDeclaration);
    RH_FN("d3dproxy::SetFVF", 0x10074870, &d3dproxy::SetFVF);
    RH_FN("d3dproxy::GetFVF", 0x10074890, &d3dproxy::GetFVF);
    RH_FN("d3dproxy::CreateVertexShader", 0x100748B0, &d3dproxy::CreateVertexShader);
    RH_FN("d3dproxy::SetVertexShader", 0x100748D0, &d3dproxy::SetVertexShader);
    RH_FN("d3dproxy::GetVertexShader", 0x100748F0, &d3dproxy::GetVertexShader);
    RH_FN("d3dproxy::SetVertexShaderConstantF", 0x10074910, &d3dproxy::SetVertexShaderConstantF);
    RH_FN("d3dproxy::GetVertexShaderConstantF", 0x10074930, &d3dproxy::GetVertexShaderConstantF);
    RH_FN("d3dproxy::SetVertexShaderConstantI", 0x10074950, &d3dproxy::SetVertexShaderConstantI);
    RH_FN("d3dproxy::GetVertexShaderConstantI", 0x10074970, &d3dproxy::GetVertexShaderConstantI);
    RH_FN("d3dproxy::SetVertexShaderConstantB", 0x10074990, &d3dproxy::SetVertexShaderConstantB);
    RH_FN("d3dproxy::GetVertexShaderConstantB", 0x100749B0, &d3dproxy::GetVertexShaderConstantB);
    RH_FN("d3dproxy::SetStreamSource", 0x100749D0, &d3dproxy::SetStreamSource);
    RH_FN("d3dproxy::GetStreamSource", 0x100749F0, &d3dproxy::GetStreamSource);
    RH_FN("d3dproxy::SetStreamSourceFreq", 0x10074A10, &d3dproxy::SetStreamSourceFreq);
    RH_FN("d3dproxy::GetStreamSourceFreq", 0x10074A30, &d3dproxy::GetStreamSourceFreq);
    RH_FN("d3dproxy::SetIndices", 0x10074A50, &d3dproxy::SetIndices);
    RH_FN("d3dproxy::GetIndices", 0x10074A70, &d3dproxy::GetIndices);
    RH_FN("d3dproxy::CreatePixelShader", 0x10074A90, &d3dproxy::CreatePixelShader);
    RH_FN("d3dproxy::SetPixelShader", 0x10074AB0, &d3dproxy::SetPixelShader);
    RH_FN("d3dproxy::GetPixelShader", 0x10074AD0, &d3dproxy::GetPixelShader);
    RH_FN("d3dproxy::SetPixelShaderConstantF", 0x10074AF0, &d3dproxy::SetPixelShaderConstantF);
    RH_FN("d3dproxy::GetPixelShaderConstantF", 0x10074B10, &d3dproxy::GetPixelShaderConstantF);
    RH_FN("d3dproxy::SetPixelShaderConstantI", 0x10074B30, &d3dproxy::SetPixelShaderConstantI);
    RH_FN("d3dproxy::GetPixelShaderConstantI", 0x10074B50, &d3dproxy::GetPixelShaderConstantI);
    RH_FN("d3dproxy::SetPixelShaderConstantB", 0x10074B70, &d3dproxy::SetPixelShaderConstantB);
    RH_FN("d3dproxy::GetPixelShaderConstantB", 0x10074B90, &d3dproxy::GetPixelShaderConstantB);
    RH_FN("d3dproxy::DrawRectPatch", 0x10074BB0, &d3dproxy::DrawRectPatch);
    RH_FN("d3dproxy::DrawTriPatch", 0x10074BD0, &d3dproxy::DrawTriPatch);
    RH_FN("d3dproxy::DeletePatch", 0x10074BF0, &d3dproxy::DeletePatch);
    RH_FN("d3dproxy::CreateQuery", 0x10074C10, &d3dproxy::CreateQuery);
    RH_FN("d3dproxy::Reset",                     0x10073ED0, &d3dproxy::Reset);
    RH_FN("d3dproxy::CreateDepthStencilSurface", 0x10073FB0, &d3dproxy::CreateDepthStencilSurface);
    RH_FN("d3dproxy::EndScene",                  0x10074130, &d3dproxy::EndScene);
    RH_FN("d3dproxy::SetTransform",              0x10074180, &d3dproxy::SetTransform);
    RH_FN("d3dproxy::SetTexture",                0x10074450, &d3dproxy::SetTexture);
    RH_FN("d3dproxy::OnDeviceLost",               0x100C47D0, &d3dproxy::OnDeviceLost);
    RH_FN("d3dproxy::OnDeviceReset",             0x100C4A30, &d3dproxy::OnDeviceReset);
    RH_FN("game::GetRenderedMaterialTexture",    0x100A3D60, &game::GetRenderedMaterialTexture);
    RH_METHOD("CLabelRenderer::OnLostDevice",    0x1006B480, &CLabelRendererDev::OnLostDevice);
    RH_METHOD("CLabelRenderer::OnResetDevice",   0x1006B490, &CLabelRendererDev::OnResetDevice);
    RH_METHOD("CMaterialTextGenerator::OnLostDevice",  0x10070140, &CMaterialTextGenerator::OnLostDevice);
    RH_METHOD("CMaterialTextGenerator::OnResetDevice", 0x10070170, &CMaterialTextGenerator::OnResetDevice);
    RH_METHOD("CMaterialTextGenerator::CMaterialTextGenerator", 0x10070190, &CMaterialTextGenerator::Construct);
    RH_METHOD("CMaterialTextGenerator::Generate", 0x100701C0, &CMaterialTextGenerator::Generate);
    RH_METHOD("CScoreboard::Close",              0x1006E270, &CScoreboardClose::Close);
}
