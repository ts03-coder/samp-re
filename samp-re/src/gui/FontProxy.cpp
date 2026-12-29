// samp.dll's ID3DXFont and ID3DXSprite proxies, which make {RRGGBB} color codes work inside a string (0x100732B0–0x100737BB).
// The font proxy (vtable 0x100EA3B8, 8 bytes: vtable + the real font, created in CFonts) passes everything to
// the real font except DrawTextA. There the string is copied, converted to UTF-16 (the codes are parsed from that), the codes
// are stripped, and the real DrawTextA draws it through the sprite proxy 0x10102BD8 (vtable 0x100EA6EC). Before every
// glyph (Draw), the sprite proxy moves along the string, picks up color codes and changes the glyph's color.
// Dead code: 0x10073320 (the ANSI version of the parser), 0x100737C0–0x10073850.
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "CChat.h"
#include <windows.h>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
inline char* TextCopy()     { return G<char*>(0x1014083C); }   // the source string
inline char* StrippedCopy() { return G<char*>(0x10140840); }   // without the codes, this is what D3DX draws
inline wchar_t* WideText()  { return &G<wchar_t>(0x10136BF8); }   // UTF-16, 0x4E20 characters
inline bool IsSpace(wchar_t c) { return c == L' ' || c == L'\t' || c == L'\n' || c == L'\r'; }
}
// Address of the pointer to the current DrawTextA's real sprite (samp::VA(0x10136BF0)), for the naked thunks.
void** g_ppProxySprite = nullptr;

namespace fontproxy {
// Functions of this file that are called through their original addresses.
namespace orig {
inline void ToWide(const char* s, wchar_t* out, int cap) { samp::Cdecl<void>(0x100732B0, s, out, cap); }
inline void AdvanceGlyph() { samp::Cdecl<void>(0x100733F0); }
}

// 0x100732B0: converts a string to UTF-16 (ANSI code page) into out[cap] if it fits; out is zeroed first.
void __cdecl ToWide(const char* s, wchar_t* out, int cap) {
    std::memset(out, 0, cap * 2);
    const int n = MultiByteToWideChar(CP_ACP, 0, s, static_cast<int>(std::strlen(s)), nullptr, 0);
    if (n < cap) MultiByteToWideChar(CP_ACP, 0, s, static_cast<int>(std::strlen(s)), out, n);
}

// 0x100733F0: before the next glyph: skips spaces, applies any {RRGGBB} codes in a row
// (color 0x10136BE0, position 0x10136BF4) and moves to the next character.
void __cdecl AdvanceGlyph() {
    int i = G<int>(0x10136BF4);
    if (WideText()[i]) {
        while (IsSpace(WideText()[i])) ++i;
        G<int>(0x10136BF4) = i;
    }
    for (int c = game::orig::ParseColorCodeW(&WideText()[i]); c != -1;
         c = game::orig::ParseColorCodeW(&WideText()[i])) {
        i = G<int>(0x10136BF4) + 8;
        G<uint32_t>(0x10136BE0) = static_cast<uint32_t>(c) | 0xFF000000;
        G<int>(0x10136BF4) = i;
        if (WideText()[i]) {
            while (IsSpace(WideText()[i])) ++i;
            G<int>(0x10136BF4) = i;
        }
    }
    if (TextCopy()[G<int>(0x10136BF4)]) ++G<int>(0x10136BF4);
}

// Body of 0x100734D0: frame is [return address, this, texture, rect, center, position, color]. Swaps this for the real
// sprite and the color for the current one, returns the sprite's Draw.
uintptr_t __cdecl SpriteDrawBody(uint32_t* frame) {
    orig::AdvanceGlyph();
    void* sprite = G<void*>(0x10136BF0);
    frame[6] = G<uint32_t>(0x10136BE0);
    frame[1] = reinterpret_cast<uint32_t>(sprite);
    return (*reinterpret_cast<uintptr_t**>(sprite))[9];
}
// 0x100734D0: ID3DXSprite::Draw of the sprite proxy.
__declspec(naked) void SpriteDraw() {
    __asm {
        mov eax, esp
        push eax
        call SpriteDrawBody
        add esp, 4
        jmp eax
    }
}

// 0x100734F0: ID3DXFont::DrawTextA of the font proxy (strings longer than 100000 aren't drawn).
int __stdcall FontDrawTextA(void** self, void* sprite, const char* text, int count, RECT* rect, uint32_t format,
                            uint32_t color) {
    void* font = self[1];
    if (!sprite) return dx::ComCall<int, 0x38>(font, nullptr, text, count, rect, format, color);
    G<void*>(0x10136BF0) = sprite;
    G<uint32_t>(0x10136BE0) = color;
    G<int>(0x10136BF4) = 0;
    if (std::strlen(text) > 100000) return 0;
    std::strcpy(TextCopy(), text);
    std::strcpy(StrippedCopy(), text);
    orig::ToWide(TextCopy(), WideText(), 0x4E20);
    game::orig::StripColorCodes(StrippedCopy());
    return dx::ComCall<int, 0x38>(font, reinterpret_cast<void*>(samp::VA(0x10102BD8)), StrippedCopy(),
                                  static_cast<int>(std::strlen(StrippedCopy())), rect, format, color);
}

// Font proxy thunks: this = the real font (this+4), then a tail jump into its vtable.
// 0x100735E0: ID3DXFont::QueryInterface
__declspec(naked) void FontQueryInterface() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x0]
    }
}
// 0x100735F0 — ID3DXFont::AddRef
__declspec(naked) void FontAddRef() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x4]
    }
}
// 0x10073600 — ID3DXFont::Release
__declspec(naked) void FontRelease() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x8]
    }
}
// 0x10073610 — ID3DXFont::GetDevice
__declspec(naked) void FontGetDevice() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xC]
    }
}
// 0x10073620 — ID3DXFont::GetDescA
__declspec(naked) void FontGetDescA() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x10]
    }
}
// 0x10073630 — ID3DXFont::GetDescW
__declspec(naked) void FontGetDescW() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x14]
    }
}
// 0x10073640 — ID3DXFont::GetTextMetricsA
__declspec(naked) void FontGetTextMetricsA() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x18]
    }
}
// 0x10073650 — ID3DXFont::GetTextMetricsW
__declspec(naked) void FontGetTextMetricsW() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1C]
    }
}
// 0x10073660 — ID3DXFont::GetDC
__declspec(naked) void FontGetDC() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x20]
    }
}
// 0x10073670 — ID3DXFont::GetGlyphData
__declspec(naked) void FontGetGlyphData() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x24]
    }
}
// 0x10073680 — ID3DXFont::PreloadCharacters
__declspec(naked) void FontPreloadCharacters() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x28]
    }
}
// 0x10073690 — ID3DXFont::PreloadGlyphs
__declspec(naked) void FontPreloadGlyphs() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x2C]
    }
}
// 0x100736A0 — ID3DXFont::PreloadTextA
__declspec(naked) void FontPreloadTextA() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x30]
    }
}
// 0x100736B0 — ID3DXFont::PreloadTextW
__declspec(naked) void FontPreloadTextW() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x34]
    }
}
// 0x100736C0 — ID3DXFont::DrawTextW
__declspec(naked) void FontDrawTextW() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x3C]
    }
}
// 0x100736D0 — ID3DXFont::OnLostDevice
__declspec(naked) void FontOnLostDevice() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x40]
    }
}
// 0x100736E0 — ID3DXFont::OnResetDevice
__declspec(naked) void FontOnResetDevice() {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov eax, dword ptr [eax + 4]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x44]
    }
}
// Sprite proxy thunks: this = the real sprite of the current DrawTextA (0x10136BF0).
// 0x100736F0: ID3DXSprite::QueryInterface
__declspec(naked) void SpriteQueryInterface() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x0]
    }
}
// 0x10073700 — ID3DXSprite::AddRef
__declspec(naked) void SpriteAddRef() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x4]
    }
}
// 0x10073710 — ID3DXSprite::Release
__declspec(naked) void SpriteRelease() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x8]
    }
}
// 0x10073720 — ID3DXSprite::GetDevice
__declspec(naked) void SpriteGetDevice() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0xC]
    }
}
// 0x10073730 — ID3DXSprite::GetTransform
__declspec(naked) void SpriteGetTransform() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x10]
    }
}
// 0x10073740 — ID3DXSprite::SetTransform
__declspec(naked) void SpriteSetTransform() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x14]
    }
}
// 0x10073750 — ID3DXSprite::SetWorldViewRH
__declspec(naked) void SpriteSetWorldViewRH() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x18]
    }
}
// 0x10073760 — ID3DXSprite::SetWorldViewLH
__declspec(naked) void SpriteSetWorldViewLH() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x1C]
    }
}
// 0x10073770 — ID3DXSprite::Begin
__declspec(naked) void SpriteBegin() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x20]
    }
}
// 0x10073780 — ID3DXSprite::Flush
__declspec(naked) void SpriteFlush() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x28]
    }
}
// 0x10073790 — ID3DXSprite::OnLostDevice
__declspec(naked) void SpriteOnLostDevice() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x2C]
    }
}
// 0x100737A0 — ID3DXSprite::OnResetDevice
__declspec(naked) void SpriteOnResetDevice() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x30]
    }
}
// 0x100737B0 — ID3DXSprite::End
__declspec(naked) void SpriteEnd() {
    __asm {
        mov eax, g_ppProxySprite
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax]
        mov dword ptr [esp + 4], eax
        jmp dword ptr [ecx + 0x34]
    }
}
} // namespace fontproxy

void InjectFontProxyHooks() {
    g_ppProxySprite = &G<void*>(0x10136BF0);
    RH_FN("fontproxy::ToWide", 0x100732B0, &fontproxy::ToWide);
    RH_FN("fontproxy::AdvanceGlyph", 0x100733F0, &fontproxy::AdvanceGlyph);
    RH_FN("fontproxy::SpriteDraw", 0x100734D0, &fontproxy::SpriteDraw);
    RH_FN("fontproxy::FontDrawTextA", 0x100734F0, &fontproxy::FontDrawTextA);
    RH_FN("fontproxy::FontQueryInterface", 0x100735E0, &fontproxy::FontQueryInterface);
    RH_FN("fontproxy::FontAddRef", 0x100735F0, &fontproxy::FontAddRef);
    RH_FN("fontproxy::FontRelease", 0x10073600, &fontproxy::FontRelease);
    RH_FN("fontproxy::FontGetDevice", 0x10073610, &fontproxy::FontGetDevice);
    RH_FN("fontproxy::FontGetDescA", 0x10073620, &fontproxy::FontGetDescA);
    RH_FN("fontproxy::FontGetDescW", 0x10073630, &fontproxy::FontGetDescW);
    RH_FN("fontproxy::FontGetTextMetricsA", 0x10073640, &fontproxy::FontGetTextMetricsA);
    RH_FN("fontproxy::FontGetTextMetricsW", 0x10073650, &fontproxy::FontGetTextMetricsW);
    RH_FN("fontproxy::FontGetDC", 0x10073660, &fontproxy::FontGetDC);
    RH_FN("fontproxy::FontGetGlyphData", 0x10073670, &fontproxy::FontGetGlyphData);
    RH_FN("fontproxy::FontPreloadCharacters", 0x10073680, &fontproxy::FontPreloadCharacters);
    RH_FN("fontproxy::FontPreloadGlyphs", 0x10073690, &fontproxy::FontPreloadGlyphs);
    RH_FN("fontproxy::FontPreloadTextA", 0x100736A0, &fontproxy::FontPreloadTextA);
    RH_FN("fontproxy::FontPreloadTextW", 0x100736B0, &fontproxy::FontPreloadTextW);
    RH_FN("fontproxy::FontDrawTextW", 0x100736C0, &fontproxy::FontDrawTextW);
    RH_FN("fontproxy::FontOnLostDevice", 0x100736D0, &fontproxy::FontOnLostDevice);
    RH_FN("fontproxy::FontOnResetDevice", 0x100736E0, &fontproxy::FontOnResetDevice);
    RH_FN("fontproxy::SpriteQueryInterface", 0x100736F0, &fontproxy::SpriteQueryInterface);
    RH_FN("fontproxy::SpriteAddRef", 0x10073700, &fontproxy::SpriteAddRef);
    RH_FN("fontproxy::SpriteRelease", 0x10073710, &fontproxy::SpriteRelease);
    RH_FN("fontproxy::SpriteGetDevice", 0x10073720, &fontproxy::SpriteGetDevice);
    RH_FN("fontproxy::SpriteGetTransform", 0x10073730, &fontproxy::SpriteGetTransform);
    RH_FN("fontproxy::SpriteSetTransform", 0x10073740, &fontproxy::SpriteSetTransform);
    RH_FN("fontproxy::SpriteSetWorldViewRH", 0x10073750, &fontproxy::SpriteSetWorldViewRH);
    RH_FN("fontproxy::SpriteSetWorldViewLH", 0x10073760, &fontproxy::SpriteSetWorldViewLH);
    RH_FN("fontproxy::SpriteBegin", 0x10073770, &fontproxy::SpriteBegin);
    RH_FN("fontproxy::SpriteFlush", 0x10073780, &fontproxy::SpriteFlush);
    RH_FN("fontproxy::SpriteOnLostDevice", 0x10073790, &fontproxy::SpriteOnLostDevice);
    RH_FN("fontproxy::SpriteOnResetDevice", 0x100737A0, &fontproxy::SpriteOnResetDevice);
    RH_FN("fontproxy::SpriteEnd", 0x100737B0, &fontproxy::SpriteEnd);
}
