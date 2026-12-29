// D3DX9 functions, called through samp.dll's import thunks (it links to d3dx9_25.dll).
#pragma once
#include "Base.h"

namespace d3dx {
constexpr uint32_t kDefault = 0xFFFFFFFF;   // D3DX_DEFAULT

inline long CreateRenderToSurface(void* device, uint32_t w, uint32_t h, uint32_t fmt, int depth, uint32_t depthFmt, void** out) {
    return samp::Stdcall<long>(0x100C64F8, device, w, h, fmt, depth, depthFmt, out);
}
inline long CreateTexture(void* device, uint32_t w, uint32_t h, uint32_t mips, uint32_t usage, uint32_t fmt, uint32_t pool, void** out) {
    return samp::Stdcall<long>(0x100C64FE, device, w, h, mips, usage, fmt, pool, out);
}
inline long CreateSprite(void* device, void** out) { return samp::Stdcall<long>(0x100C6504, device, out); }
inline long CreateD3DXFont(void* device, int height, uint32_t width, uint32_t weight, uint32_t mips, int italic,
                           uint32_t charset, uint32_t precision, uint32_t quality, uint32_t pitch, const char* face, void** out) {
    return samp::Stdcall<long>(0x100C650A, device, height, width, weight, mips, italic, charset, precision, quality, pitch, face, out);
}
inline void* Vec3Project(void* out, const void* v, const void* viewport, const void* projection, const void* view, const void* world) {
    return samp::Stdcall<void*>(0x100C6510, out, v, viewport, projection, view, world);
}
inline long LoadSurfaceFromSurface(void* dst, void* dstPalette, const RECT* dstRect, void* src, void* srcPalette,
                                   const RECT* srcRect, uint32_t filter, uint32_t colorKey) {
    return samp::Stdcall<long>(0x100C6516, dst, dstPalette, dstRect, src, srcPalette, srcRect, filter, colorKey);
}
inline long CreateTextureFromFileEx(void* device, const char* file, uint32_t w, uint32_t h, uint32_t mips, uint32_t usage,
                                    uint32_t fmt, uint32_t pool, uint32_t filter, uint32_t mipFilter, uint32_t colorKey,
                                    void* info, void* palette, void** out) {
    return samp::Stdcall<long>(0x100C651C, device, file, w, h, mips, usage, fmt, pool, filter, mipFilter, colorKey,
                               info, palette, out);
}
inline long CreateTextureFromFileInMemory(void* device, const void* data, uint32_t size, void** out) {
    return samp::Stdcall<long>(0x100C6522, device, data, size, out);
}
inline long CreateLine(void* device, void** out) { return samp::Stdcall<long>(0x100C6528, device, out); }
inline void* MatrixMultiply(void* out, const void* a, const void* b) { return samp::Stdcall<void*>(0x100C652E, out, a, b); }
inline void* MatrixInverse(void* out, float* determinant, const void* m) { return samp::Stdcall<void*>(0x100C6534, out, determinant, m); }
inline long SaveSurfaceToFile(const char* file, int fmt, void* surface, void* palette, const RECT* rect) {
    return samp::Stdcall<long>(0x100C653A, file, fmt, surface, palette, rect);
}
inline void* MatrixScaling(void* out, float x, float y, float z) { return samp::Stdcall<void*>(0x100C6546, out, x, y, z); }
inline void* QuaternionSlerp(void* out, const void* a, const void* b, float t) { return samp::Stdcall<void*>(0x100C65FA, out, a, b, t); }
inline void* QuaternionNormalize(void* out, const void* q) { return samp::Stdcall<void*>(0x100C6600, out, q); }
inline long LoadSurfaceFromFile(void* surface, void* palette, const RECT* dstRect, const char* file, const RECT* srcRect,
                                uint32_t filter, uint32_t colorKey, void* info) {
    return samp::Stdcall<long>(0x100C6606, surface, palette, dstRect, file, srcRect, filter, colorKey, info);
}
}
