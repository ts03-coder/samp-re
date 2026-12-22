// Screenshot: copies the back buffer right before Present, so samp's GUI is already on it. Also works when the window is covered.
#include "Game.h"
#include <d3d9.h>
#include <objidl.h>
#include <cstdio>
#include <utility>
#include <algorithm>
#include <memory>
#include <vector>
namespace Gdiplus { using std::max; using std::min; }
#include <gdiplus.h>

namespace game_link {
namespace {
constexpr uintptr_t kGameDevice = 0xC97C28;     // the game's IDirect3DDevice9*; samp puts its wrapper here
constexpr uintptr_t kSampDevice = 0x1026E888;   // the real device: the wrapper calls its Present after samp's GUI has been drawn
constexpr int kPresent = 17;

using PresentFn = HRESULT(__stdcall*)(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*);
struct Shot {
    HANDLE done = CreateEventA(nullptr, TRUE, FALSE, nullptr);
    HRESULT result = E_FAIL;
    int width = 0, height = 0;
    std::vector<uint32_t> pixels;
    ~Shot() { CloseHandle(done); }
};
void** g_slot = nullptr;
PresentFn g_present = nullptr;
std::shared_ptr<Shot> g_shot;   // main thread only

template <class T> struct ComPtr {
    T* p = nullptr;
    ~ComPtr() { if (p) p->Release(); }
    T* operator->() const { return p; }
};

HRESULT Copy(IDirect3DDevice9* device, Shot& shot) {
    ComPtr<IDirect3DSurface9> back, plain, memory;
    HRESULT hr = device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &back.p);
    D3DSURFACE_DESC desc{};
    if (SUCCEEDED(hr)) hr = back->GetDesc(&desc);
    // The intermediate surface resolves antialiasing and converts the format to 32 bits.
    if (SUCCEEDED(hr)) hr = device->CreateRenderTarget(desc.Width, desc.Height, D3DFMT_X8R8G8B8, D3DMULTISAMPLE_NONE, 0, FALSE, &plain.p, nullptr);
    if (SUCCEEDED(hr)) hr = device->StretchRect(back.p, nullptr, plain.p, nullptr, D3DTEXF_NONE);
    if (SUCCEEDED(hr)) hr = device->CreateOffscreenPlainSurface(desc.Width, desc.Height, D3DFMT_X8R8G8B8, D3DPOOL_SYSTEMMEM, &memory.p, nullptr);
    if (SUCCEEDED(hr)) hr = device->GetRenderTargetData(plain.p, memory.p);
    D3DLOCKED_RECT locked{};
    if (SUCCEEDED(hr)) hr = memory->LockRect(&locked, nullptr, D3DLOCK_READONLY);
    if (FAILED(hr)) return hr;
    shot.width = static_cast<int>(desc.Width);
    shot.height = static_cast<int>(desc.Height);
    shot.pixels.resize(size_t{desc.Width} * desc.Height);
    for (UINT y = 0; y < desc.Height; ++y)
        std::copy_n(reinterpret_cast<const uint32_t*>(static_cast<const uint8_t*>(locked.pBits) + size_t{y} * static_cast<size_t>(locked.Pitch)), desc.Width, &shot.pixels[size_t{y} * desc.Width]);
    memory->UnlockRect();
    return S_OK;
}

void WriteSlot(void** slot, void* value) {
    DWORD old;
    if (!VirtualProtect(slot, sizeof *slot, PAGE_READWRITE, &old)) throw ToolError("cannot patch the device vtable");
    *slot = value;
    VirtualProtect(slot, sizeof *slot, old, &old);
}

// Only installed while one screenshot is being taken.
HRESULT __stdcall PresentHook(IDirect3DDevice9* device, const RECT* src, const RECT* dst, HWND wnd, const RGNDATA* dirty) {
    const PresentFn original = g_present;
    if (g_slot && *g_slot == reinterpret_cast<void*>(&PresentHook)) {
        WriteSlot(g_slot, reinterpret_cast<void*>(original));
        g_slot = nullptr;
    }
    if (const auto shot = std::exchange(g_shot, nullptr)) {
        shot->result = Copy(device, *shot);
        SetEvent(shot->done);
    }
    return original(device, src, dst, wnd, dirty);
}

std::string Encode(const Shot& shot, int maxWidth, bool png, int& width, int& height) {
    static const ULONG_PTR token = [] {
        ULONG_PTR t = 0;
        Gdiplus::GdiplusStartupInput input;
        Gdiplus::GdiplusStartup(&t, &input, nullptr);
        return t;
    }();
    if (!token) throw ToolError("GDI+ failed to start");
    width = shot.width;
    height = shot.height;
    if (maxWidth > 0 && width > maxWidth) {
        height = std::max(1, MulDiv(height, maxWidth, width));
        width = maxWidth;
    }
    Gdiplus::Bitmap source(shot.width, shot.height, shot.width * 4, PixelFormat32bppRGB, reinterpret_cast<BYTE*>(const_cast<uint32_t*>(shot.pixels.data())));
    Gdiplus::Bitmap scaled(width, height, PixelFormat24bppRGB);
    {
        Gdiplus::Graphics g(&scaled);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        g.DrawImage(&source, Gdiplus::Rect(0, 0, width, height), 0, 0, shot.width, shot.height, Gdiplus::UnitPixel);
    }
    // CLSIDs of the built-in GDI+ encoders.
    static const CLSID jpegId{0x557CF401, 0x1A04, 0x11D3, {0x9A, 0x73, 0x00, 0x00, 0xF8, 0x1E, 0xF3, 0x2E}};
    static const CLSID pngId{0x557CF406, 0x1A04, 0x11D3, {0x9A, 0x73, 0x00, 0x00, 0xF8, 0x1E, 0xF3, 0x2E}};
    ComPtr<IStream> stream;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &stream.p)) || scaled.Save(stream.p, png ? &pngId : &jpegId) != Gdiplus::Ok) throw ToolError("cannot encode the image");
    STATSTG stat{};
    stream->Stat(&stat, STATFLAG_NONAME);
    std::string out(stat.cbSize.LowPart, 0);
    stream->Seek({}, STREAM_SEEK_SET, nullptr);
    ULONG got = 0;
    stream->Read(out.data(), static_cast<ULONG>(out.size()), &got);
    out.resize(got);
    return out;
}
} // namespace

std::string CaptureFrame(int maxWidth, bool png, int& width, int& height) {
    auto shot = std::make_shared<Shot>();
    OnMainThread([shot] {
        auto device = SampReady() ? Peek<uintptr_t>(samp::VA(kSampDevice)) : 0;
        if (!device) device = Peek<uintptr_t>(kGameDevice);
        const auto vtable = device ? Peek<uintptr_t>(device) : 0;
        if (!vtable) throw ToolError("the Direct3D device does not exist yet");
        if (g_slot) throw ToolError("another screenshot is in progress");
        g_shot = shot;
        g_slot = reinterpret_cast<void**>(vtable) + kPresent;
        g_present = reinterpret_cast<PresentFn>(*g_slot);
        WriteSlot(g_slot, reinterpret_cast<void*>(&PresentHook));
    });
    if (WaitForSingleObject(shot->done, 3000) != WAIT_OBJECT_0) {
        OnMainThread([shot] {
            if (g_shot != shot) return;
            if (g_slot && *g_slot == reinterpret_cast<void*>(&PresentHook)) WriteSlot(g_slot, reinterpret_cast<void*>(g_present));
            g_slot = nullptr;
            g_shot = nullptr;
        });
        if (WaitForSingleObject(shot->done, 0) != WAIT_OBJECT_0) throw ToolError("no frame was presented in 3 s: the game is minimized or not rendering");
    }
    if (FAILED(shot->result)) {
        char text[64];
        std::snprintf(text, sizeof text, "copying the frame failed: 0x%08lX", shot->result);
        throw ToolError(text);
    }
    return Encode(*shot, maxWidth, png, width, height);
}
} // namespace game_link
