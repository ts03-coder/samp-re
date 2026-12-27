// IME state shared by all inputs (static members of CDXUTIMEEditBox) and pointers into imm32.dll and version.dll.
#pragma once
#include "DXUT.h"

namespace dxut::ime {
enum State { IME_OFF, IME_ON, IME_ENGLISH };
enum Indicator { INDICATOR_NON_IME, INDICATOR_CHS, INDICATOR_CHT, INDICATOR_KOREAN, INDICATOR_JAPANESE };

struct ImmApi {   // 0x10102C18; without the library these are the Dummy_* stubs from Ime.cpp
    uint8_t*(__stdcall* LockIMC)(HANDLE context);
    BOOL(__stdcall* UnlockIMC)(HANDLE context);
    void*(__stdcall* LockIMCC)(HANDLE component);
    BOOL(__stdcall* UnlockIMCC)(HANDLE component);
    BOOL(__stdcall* DisableTextFrameService)(DWORD thread);
    long(__stdcall* GetCompositionString)(HANDLE context, DWORD index, void* out, DWORD bytes);
    DWORD(__stdcall* GetCandidateList)(HANDLE context, DWORD index, void* out, DWORD bytes);
    HANDLE(__stdcall* GetContext)(HWND wnd);
    BOOL(__stdcall* ReleaseContext)(HWND wnd, HANDLE context);
    HANDLE(__stdcall* AssociateContext)(HWND wnd, HANDLE context);
    BOOL(__stdcall* GetOpenStatus)(HANDLE context);
    BOOL(__stdcall* SetOpenStatus)(HANDLE context, BOOL open);
    BOOL(__stdcall* GetConversionStatus)(HANDLE context, DWORD* conversion, DWORD* sentence);
    HWND(__stdcall* GetDefaultIMEWnd)(HWND wnd);
    UINT(__stdcall* GetIMEFileName)(HKL layout, char* out, UINT size);
    UINT(__stdcall* GetVirtualKey)(HWND wnd);
    BOOL(__stdcall* NotifyIME)(HANDLE context, DWORD action, DWORD index, DWORD value);
    BOOL(__stdcall* SetConversionStatus)(HANDLE context, DWORD conversion, DWORD sentence);
    BOOL(__stdcall* SimulateHotKey)(HWND wnd, DWORD id);
    BOOL(__stdcall* IsIME)(HKL layout);
    // Functions of the IME library itself (SetupImeApi). They may be null.
    UINT(__stdcall* GetReadingString)(HANDLE context, UINT size, wchar_t* out, int* errorIndex, BOOL* vertical, UINT* maxLength);
    BOOL(__stdcall* ShowReadingWindow)(HANDLE context, BOOL show);
    BOOL(__stdcall* VerQueryValue)(const void* block, const char* path, void** value, UINT* length);
    BOOL(__stdcall* GetFileVersionInfo)(const char* file, DWORD handle, DWORD size, void* out);
    DWORD(__stdcall* GetFileVersionInfoSize)(const char* file, DWORD* handle);
};
VALIDATE_SIZE(ImmApi, 0x64);

inline ImmApi& Imm() { return samp::Var<ImmApi>(0x10102C18); }
inline wchar_t (*Indicators())[3] { return &samp::Var<wchar_t[3]>(0x10102C7C); }          // s_aszIndicator[5]: En 简 繁 가 あ
inline wchar_t*& CurrentIndicator() { return samp::Var<wchar_t*>(0x10102C9C); }            // s_wszCurrIndicator
inline LPARAM& ShiftParam() { return samp::Var<LPARAM>(0x10102CB0); }                      // static in MsgProc: lParam of the last key press
inline LPARAM& ControlParam() { return samp::Var<LPARAM>(0x10102CB4); }
inline LPARAM& AltParam() { return samp::Var<LPARAM>(0x10102CB8); }

inline int& CompCaret() { return samp::Var<int>(0x10141550); }
inline bool& HideCaret() { return samp::Var<bool>(0x10141554); }
inline bool& InsertOnType() { return samp::Var<bool>(0x10141555); }                        // Korean: the character goes into the field right away
inline bool& ShowReading() { return samp::Var<bool>(0x10141556); }
inline DWORD& LastTick() { return samp::Var<DWORD>(0x10141558); }                          // last change of the list or the composition
inline POINT& CompPoint() { return samp::Var<POINT>(0x1014155C); }
inline HMODULE& VersionDll() { return samp::Var<HMODULE>(0x10141564); }
inline HANDLE& DefaultContext() { return samp::Var<HANDLE>(0x10141568); }
inline int& FirstTargetConv() { return samp::Var<int>(0x1014156C); }
inline bool& Enabled() { return samp::Var<bool>(0x10141570); }                             // s_bEnableImeSystem
inline bool& VerticalCand() { return samp::Var<bool>(0x10141571); }
inline HMODULE& ImeDll() { return samp::Var<HMODULE>(0x10141574); }
inline uint8_t* CompAttributes() { return &samp::Var<uint8_t>(0x10141578); }               // [0x100]
inline uint32_t* CompClauses() { return &samp::Var<uint32_t>(0x10141678); }                // [0x100]
inline bool& ChineseIme() { return samp::Var<bool>(0x10142279); }
inline bool& HorizontalReading() { return samp::Var<bool>(0x1014227A); }
inline wchar_t* ReadingString() { return &samp::Var<wchar_t>(0x10142280); }                // [0x20]
inline uint32_t& Layout() { return samp::Var<uint32_t>(0x101424C0); }                      // s_hklCurrent
inline HMODULE& Imm32Dll() { return samp::Var<HMODULE>(0x101424C4); }
inline int& ImeState() { return samp::Var<int>(0x101424DC); }
inline LocaleArray& Locales() { return samp::Var<LocaleArray>(0x101424E0); }
inline CUniBuffer& CompString() { return samp::Var<CUniBuffer>(0x101424EC); }
inline ImeCandList& CandList() { return samp::Var<ImeCandList>(0x10142500); }
inline uint32_t* ImeIds() { return &samp::Var<uint32_t>(0x1014393C); }                     // static in GetImeId: [2]
inline uint32_t& ImeIdLayout() { return samp::Var<uint32_t>(0x10143944); }
inline uint32_t& LocaleLayout() { return samp::Var<uint32_t>(0x10143948); }                // static in CheckInputLocale
inline bool& Finalizing() { return samp::Var<bool>(0x1014394C); }                          // static in FinalizeString

inline HWND GameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }
inline uint16_t Language() { return static_cast<uint16_t>(Layout()); }
inline unsigned PrimaryLanguage() { return Layout() & 0x3FF; }
inline wchar_t ToLower(wchar_t c) { return samp::Cdecl<wchar_t>(0x100CB3E5, static_cast<unsigned>(c)); }   // towlower from the original CRT
constexpr uint16_t kTaiwan = 0x404, kChina = 0x804;

// Builds the reading string for the horizontal window from the characters in CandList, along with the position of the wrong character.
inline void BuildReadingString() {
    ImeCandList& list = CandList();
    list.nReadingError = -1;
    ReadingString()[0] = 0;
    for (unsigned i = 0; i < list.dwCount; ++i) {
        if (list.dwSelection == i) list.nReadingError = lstrlenW(ReadingString());
        const int length = static_cast<int>(wcsnlen(ReadingString(), 0x20));
        if (length < 0x20) StringCopyWorkerW(ReadingString() + length, static_cast<size_t>(0x20 - length), list.awszCandidate[i]);
    }
}
} // namespace dxut::ime
