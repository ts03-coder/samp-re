// DXUTgui: CUniBuffer, the string behind a text input. Uniscribe works out the character positions.
// SA-MP changes: ANSI input and text (InsertCharAnsi, SetCharAnsi, SetTextAnsi), password mask.
// Not rebuilt (only dead code calls them): Clear 0x1009B2F0, SetFont/GetFont and other small accessors.
#include <algorithm>
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "DXUT.h"

namespace {
constexpr int kMaxSize = 0xFFFF;              // DXUT_MAX_EDITBOXLENGTH
constexpr DWORD kAnalyseFlags = 0x10E0;       // SSA_BREAK | SSA_GLYPHS | SSA_FALLBACK | SSA_LINK
constexpr uint8_t kWhiteSpace = 2, kWordStop = 8;   // SCRIPT_LOGATTR

using ApplyDigitSubstitutionFn = long(__stdcall*)(const void* digits, uint32_t* control, uint16_t* state);
using StringAnalyseFn = long(__stdcall*)(HDC dc, const wchar_t* text, int length, int glyphs, int charset, DWORD flags, int width,
                                         uint32_t* control, uint16_t* state, const int* dx, void* tabs, const uint8_t* classes, void** analysis);
using StringCPtoXFn = long(__stdcall*)(void* analysis, int cp, BOOL trail, int* x);
using StringXtoCPFn = long(__stdcall*)(void* analysis, int x, int* cp, int* trail);
using StringFreeFn = long(__stdcall*)(void** analysis);
using LogAttrFn = const uint8_t*(__stdcall*)(void* analysis);
using OutCharsFn = const int*(__stdcall*)(void* analysis);

// Pointers to usp10.dll functions. Without the library they stay on the Dummy_* stubs.
HMODULE& UspDll() { return samp::Var<HMODULE>(0x101424D8); }
ApplyDigitSubstitutionFn& ScriptApplyDigitSubstitution_() { return samp::Var<ApplyDigitSubstitutionFn>(0x10102BFC); }
StringAnalyseFn& ScriptStringAnalyse_() { return samp::Var<StringAnalyseFn>(0x10102C00); }
StringCPtoXFn& ScriptStringCPtoX_() { return samp::Var<StringCPtoXFn>(0x10102C04); }
StringXtoCPFn& ScriptStringXtoCP_() { return samp::Var<StringXtoCPFn>(0x10102C08); }
StringFreeFn& ScriptStringFree_() { return samp::Var<StringFreeFn>(0x10102C0C); }
LogAttrFn& ScriptStringLogAttr_() { return samp::Var<LogAttrFn>(0x10102C10); }
OutCharsFn& ScriptStringOutChars_() { return samp::Var<OutCharsFn>(0x10102C14); }

char* AnsiBuffer() { return &samp::Var<char>(0x10141A78); }         // [0x800]
wchar_t* MaskBuffer() { return &samp::Var<wchar_t>(0x101422C0); }   // [0x100]

template <class T>
void Load(T& slot, const char* name) {
    if (const FARPROC fn = GetProcAddress(UspDll(), name)) slot = reinterpret_cast<T>(fn);
}
} // namespace

namespace dxut {
long __stdcall Dummy_ScriptApplyDigitSubstitution(const void*, void*, void*) { return E_NOTIMPL; }
long __stdcall Dummy_ScriptStringAnalyse(HDC, const void*, int, int, int, DWORD, int, void*, void*, const int*, void*, const uint8_t*, void**) { return E_NOTIMPL; }
long __stdcall Dummy_ScriptStringCPtoX(void*, int, BOOL, int*) { return E_NOTIMPL; }
long __stdcall Dummy_ScriptStringXtoCP(void*, int, int*, int*) { return E_NOTIMPL; }
long __stdcall Dummy_ScriptStringFree(void**) { return E_NOTIMPL; }
const void* __stdcall Dummy_ScriptString_pLogAttr(void*) { return nullptr; }
const int* __stdcall Dummy_ScriptString_pcOutChars(void*) { return nullptr; }
}

// ---- string conversions ----

void __cdecl dxut::AnsiToWide(const char* text, wchar_t* out, int count) {
    std::memset(out, 0, static_cast<size_t>(count) * sizeof(wchar_t));
    const int needed = MultiByteToWideChar(CP_ACP, 0, text, static_cast<int>(std::strlen(text)), nullptr, 0);
    if (needed < count) MultiByteToWideChar(CP_ACP, 0, text, static_cast<int>(std::strlen(text)), out, needed);
}

char* __cdecl dxut::WideToAnsi(const wchar_t* text) {
    char* out = AnsiBuffer();
    std::memset(out, 0, 0x800);
    const int length = static_cast<int>(std::wcslen(text));
    const int needed = WideCharToMultiByte(CP_ACP, 0, text, length, nullptr, 0, nullptr, nullptr);
    if (needed <= 0x800) {
        WideCharToMultiByte(CP_ACP, 0, text, length, out, needed, nullptr, nullptr);
        out[needed] = 0;   // exactly 0x800 writes one byte past the buffer, same as in the original
    }
    return out;
}

wchar_t* __cdecl dxut::PasswordMask(const wchar_t* text) {
    wchar_t* out = MaskBuffer();
    std::memset(out, 0, 0x1FF);
    const int length = static_cast<int>(std::wcslen(text));
    if (length <= 0xFF) {
        for (int i = 0; i < length; ++i) out[i] = 0x25CF;   // ●
        out[length] = 0;
    }
    return out;
}

// ---- CUniBuffer ----

void __cdecl dxut::CUniBuffer::Initialize() {
    if (UspDll()) return;
    static constexpr char kName[] = "\\usp10.dll";
    char path[MAX_PATH + 1];
    if (!GetSystemDirectoryA(path, sizeof path)) return;
    const int length = lstrlenA(path);
    if (length + lstrlenA(kName) > MAX_PATH) return;
    StringCopyWorkerA(path + length, MAX_PATH - length, kName);
    UspDll() = LoadLibraryA(path);
    if (!UspDll()) return;
    Load(ScriptApplyDigitSubstitution_(), "ScriptApplyDigitSubstitution");
    Load(ScriptStringAnalyse_(), "ScriptStringAnalyse");
    Load(ScriptStringCPtoX_(), "ScriptStringCPtoX");
    Load(ScriptStringXtoCP_(), "ScriptStringXtoCP");
    Load(ScriptStringFree_(), "ScriptStringFree");
    Load(ScriptStringLogAttr_(), "ScriptString_pLogAttr");
    Load(ScriptStringOutChars_(), "ScriptString_pcOutChars");
}

dxut::CUniBuffer* dxut::CUniBuffer::Construct(int size) {
    CUniBuffer::Initialize();
    m_nBufferSize = 0;
    m_pwszBuffer = nullptr;
    m_bAnalyseRequired = true;
    m_Analysis = nullptr;
    m_pFontNode = nullptr;
    m_cLeadByte = 0;
    m_bPassword = false;
    if (size > 0) CUniBuffer::SetBufferSize(size);
    return this;
}

void dxut::CUniBuffer::Destruct() {
    samp::crt::Delete(m_pwszBuffer);
    if (m_Analysis) ScriptStringFree_()(&m_Analysis);
}

// Size in characters, with twice the room needed; -1 just doubles it.
bool dxut::CUniBuffer::SetBufferSize(int size) {
    if (m_nBufferSize == kMaxSize) return false;
    int allocate = size * 2;
    if (size == -1 || size < m_nBufferSize * 2) allocate = m_nBufferSize ? m_nBufferSize * 2 : 0x100;
    allocate = (std::min)(allocate, kMaxSize);
    const size_t bytes = static_cast<size_t>(allocate) * sizeof(wchar_t);
    auto* buffer = static_cast<wchar_t*>(samp::crt::New(bytes));
    if (!buffer) return false;
    if (m_pwszBuffer) {
        std::memcpy(buffer, m_pwszBuffer, static_cast<size_t>(m_nBufferSize) * sizeof(wchar_t));
        samp::crt::Delete(m_pwszBuffer);
    } else {
        std::memset(buffer, 0, bytes);
    }
    m_pwszBuffer = buffer;
    m_nBufferSize = allocate;
    return true;
}

long dxut::CUniBuffer::Analyse() {
    if (m_Analysis) ScriptStringFree_()(&m_Analysis);
    uint32_t control = 0;
    uint16_t state = 0;
    ScriptApplyDigitSubstitution_()(nullptr, &control, &state);
    if (!m_pFontNode) return E_FAIL;
    void* font = m_pFontNode->pFont;
    const HDC dc = font ? ComCall<HDC, 0x20>(font) : nullptr;   // ID3DXFont::GetDC
    const int glyphs = lstrlenW(m_bPassword ? PasswordMask(m_pwszBuffer) : m_pwszBuffer) * 3 / 2 + 16;
    const int length = lstrlenW(m_bPassword ? PasswordMask(m_pwszBuffer) : m_pwszBuffer) + 1;
    const wchar_t* text = m_bPassword ? PasswordMask(m_pwszBuffer) : m_pwszBuffer;
    const long hr = ScriptStringAnalyse_()(dc, text, length, glyphs, -1, kAnalyseFlags, 0, &control, &state, nullptr, nullptr, nullptr, &m_Analysis);
    if (hr >= 0) m_bAnalyseRequired = false;
    return hr;
}

wchar_t* dxut::CUniBuffer::At(int index) {
    m_bAnalyseRequired = true;   // the caller may change the character through the reference
    return m_pwszBuffer + index;
}

bool dxut::CUniBuffer::InsertChar(int index, wchar_t ch) {
    if (index < 0 || index > Length() || Length() + 1 >= kMaxSize) return false;
    if (Length() + 1 >= m_nBufferSize && !CUniBuffer::SetBufferSize(-1)) return false;
    std::memmove(m_pwszBuffer + index + 1, m_pwszBuffer + index, static_cast<size_t>(Length() - index + 1) * sizeof(wchar_t));
    m_pwszBuffer[index] = ch;
    m_bAnalyseRequired = true;
    return true;
}

// false means only the first byte of a double-byte character has arrived.
bool dxut::CUniBuffer::InsertCharAnsi(int index, char ch) {
    wchar_t wide = 0;
    if (m_cLeadByte) {
        const char bytes[3] = {m_cLeadByte, ch, 0};
        MultiByteToWideChar(CP_ACP, 0, bytes, 2, &wide, 1);
        InsertChar(index, wide);
        m_cLeadByte = 0;
        return true;
    }
    if (IsDBCSLeadByteEx(CP_ACP, static_cast<BYTE>(ch))) {
        m_cLeadByte = ch;
        return false;
    }
    MultiByteToWideChar(CP_ACP, 0, &ch, 1, &wide, 1);
    InsertChar(index, wide);
    return true;
}

// Overwrite mode (Insert is off). BUG IN THE ORIGINAL, kept as is: instead of character [index] it overwrites "CUniBuffer number index"
// with a temporary object whose buffer is freed right away. In other words, it corrupts memory at this + index * 0x13.
bool dxut::CUniBuffer::SetCharAnsi(int index, char ch) {
    wchar_t wide = 0;
    if (m_cLeadByte) {
        const char bytes[3] = {m_cLeadByte, ch, 0};
        MultiByteToWideChar(CP_ACP, 0, bytes, 2, &wide, 1);
        InsertChar(index, wide);
        m_cLeadByte = 0;
        return true;
    }
    if (IsDBCSLeadByteEx(CP_ACP, static_cast<BYTE>(ch))) {
        m_cLeadByte = ch;
        return false;
    }
    MultiByteToWideChar(CP_ACP, 0, &ch, 1, &wide, 1);
    CUniBuffer temporary;
    temporary.CUniBuffer::Construct(wide);
    this[index] = temporary;
    temporary.CUniBuffer::Destruct();
    return true;
}

bool dxut::CUniBuffer::RemoveChar(int index) {
    if (!Length() || index < 0 || index >= Length()) return false;
    std::memmove(m_pwszBuffer + index, m_pwszBuffer + index + 1, static_cast<size_t>(Length() - index) * sizeof(wchar_t));
    m_bAnalyseRequired = true;
    return true;
}

bool dxut::CUniBuffer::InsertString(int index, const wchar_t* text, int count) {
    if (index > Length()) return false;
    if (count == -1) count = lstrlenW(text);
    if (Length() + count >= kMaxSize) return false;
    if (Length() + count >= m_nBufferSize && !CUniBuffer::SetBufferSize(Length() + count + 1)) return false;
    std::memmove(m_pwszBuffer + index + count, m_pwszBuffer + index, static_cast<size_t>(Length() - index + 1) * sizeof(wchar_t));
    std::memcpy(m_pwszBuffer + index, text, static_cast<size_t>(count) * sizeof(wchar_t));
    m_bAnalyseRequired = true;
    return true;
}

bool dxut::CUniBuffer::SetText(const wchar_t* text) {
    const int required = lstrlenW(text) + 1;
    if (required >= kMaxSize) return false;
    while (m_nBufferSize < required)
        if (!CUniBuffer::SetBufferSize(-1)) break;
    if (m_nBufferSize < required) return false;
    StringCopyWorkerW(m_pwszBuffer, static_cast<size_t>(m_nBufferSize), text);
    m_bAnalyseRequired = true;
    return true;
}

bool dxut::CUniBuffer::SetTextAnsi(const char* text) {
    if (lstrlenA(text) > 0x400) return false;
    wchar_t wide[0x800];
    AnsiToWide(text, wide, 0x800);
    CUniBuffer::SetText(wide);
    return true;
}

long dxut::CUniBuffer::CPtoX(int cp, BOOL trail, int* x) {
    *x = 0;
    if (m_bAnalyseRequired)
        if (const long hr = Analyse(); hr < 0) return hr;
    return ScriptStringCPtoX_()(m_Analysis, cp, trail, x);
}

long dxut::CUniBuffer::XtoCP(int x, int* cp, int* trail) {
    *cp = 0;
    *trail = 0;
    long hr = S_OK;
    if (m_bAnalyseRequired) hr = Analyse();
    if (hr >= 0) hr = ScriptStringXtoCP_()(m_Analysis, x, cp, trail);
    if (*cp == -1 && *trail == 1) {   // left of the text
        *cp = 0;
        *trail = 0;
    } else if (*cp > Length() && !*trail) {   // right of the text
        *cp = Length();
        *trail = 1;
    }
    return hr;
}

void dxut::CUniBuffer::GetPriorItemPos(int cp, int* prior) {
    *prior = cp;
    if (m_bAnalyseRequired && Analyse() < 0) return;
    const uint8_t* attributes = ScriptStringLogAttr_()(m_Analysis);
    if (!attributes || !ScriptStringOutChars_()(m_Analysis)) return;
    for (int i = (std::min)(cp - 1, *ScriptStringOutChars_()(m_Analysis)); i > 0; --i)
        if (attributes[i] & kWordStop || (!(attributes[i] & kWhiteSpace) && attributes[i - 1] & kWhiteSpace)) {
            *prior = i;
            return;
        }
    *prior = 0;
}

void dxut::CUniBuffer::GetNextItemPos(int cp, int* next) {
    *next = cp;
    if (m_bAnalyseRequired && Analyse() < 0) return;
    const uint8_t* attributes = ScriptStringLogAttr_()(m_Analysis);
    if (!attributes || !ScriptStringOutChars_()(m_Analysis)) return;
    for (int i = (std::min)(cp + 1, *ScriptStringOutChars_()(m_Analysis)); i < *ScriptStringOutChars_()(m_Analysis) - 1; ++i) {
        if (attributes[i] & kWordStop) {
            *next = i;
            return;
        }
        if (attributes[i] & kWhiteSpace && !(attributes[i + 1] & kWhiteSpace)) {
            *next = i + 1;
            return;
        }
    }
    *next = *ScriptStringOutChars_()(m_Analysis) - 1;
}

void InjectDxutUniBufferHooks() {
    RH_FN("AnsiToWide", 0x1009B570, &dxut::AnsiToWide);
    RH_FN("WideToAnsi", 0x10084ED0, &dxut::WideToAnsi);
    RH_FN("PasswordMask", 0x10085210, &dxut::PasswordMask);
    RH_FN("Dummy_ScriptApplyDigitSubstitution", 0x10084050, &dxut::Dummy_ScriptApplyDigitSubstitution);
    RH_FN("Dummy_ScriptStringAnalyse", 0x10084060, &dxut::Dummy_ScriptStringAnalyse);
    RH_FN("Dummy_ScriptStringCPtoX", 0x10084070, &dxut::Dummy_ScriptStringCPtoX);
    RH_FN("Dummy_ScriptStringXtoCP", 0x10084080, &dxut::Dummy_ScriptStringXtoCP);
    RH_FN("Dummy_ScriptStringFree", 0x10084090, &dxut::Dummy_ScriptStringFree);
    RH_FN("Dummy_ScriptString_pLogAttr", 0x100840A0, &dxut::Dummy_ScriptString_pLogAttr);
    RH_FN("Dummy_ScriptString_pcOutChars", 0x100840B0, &dxut::Dummy_ScriptString_pcOutChars);
    RH_FN("CUniBuffer::Initialize", 0x1009B8D0, &dxut::CUniBuffer::Initialize);
    RH_METHOD("CUniBuffer::CUniBuffer", 0x1009BA20, &dxut::CUniBuffer::Construct);
    RH_METHOD("CUniBuffer::~CUniBuffer", 0x1009B2B0, &dxut::CUniBuffer::Destruct);
    RH_METHOD("CUniBuffer::SetBufferSize", 0x1009B0B0, &dxut::CUniBuffer::SetBufferSize);
    RH_METHOD("CUniBuffer::Analyse", 0x1009B180, &dxut::CUniBuffer::Analyse);
    RH_METHOD("CUniBuffer::At", 0x1009B2E0, &dxut::CUniBuffer::At);
    RH_METHOD("CUniBuffer::InsertChar", 0x1009B300, &dxut::CUniBuffer::InsertChar);
    RH_METHOD("CUniBuffer::InsertCharAnsi", 0x1009B390, &dxut::CUniBuffer::InsertCharAnsi);
    RH_METHOD("CUniBuffer::SetCharAnsi", 0x1009BA60, &dxut::CUniBuffer::SetCharAnsi);
    RH_METHOD("CUniBuffer::RemoveChar", 0x1009B440, &dxut::CUniBuffer::RemoveChar);
    RH_METHOD("CUniBuffer::InsertString", 0x1009B4A0, &dxut::CUniBuffer::InsertString);
    RH_METHOD("CUniBuffer::SetText", 0x1009B810, &dxut::CUniBuffer::SetText);
    RH_METHOD("CUniBuffer::SetTextAnsi", 0x1009B870, &dxut::CUniBuffer::SetTextAnsi);
    RH_METHOD("CUniBuffer::CPtoX", 0x1009B5E0, &dxut::CUniBuffer::CPtoX);
    RH_METHOD("CUniBuffer::XtoCP", 0x1009B620, &dxut::CUniBuffer::XtoCP);
    RH_METHOD("CUniBuffer::GetPriorItemPos", 0x1009B6B0, &dxut::CUniBuffer::GetPriorItemPos);
    RH_METHOD("CUniBuffer::GetNextItemPos", 0x1009B740, &dxut::CUniBuffer::GetNextItemPos);
}
