// DXUTgui: IME support: imm32.dll, detecting the keyboard layout and input method, the reading string.
// This is CDXUTIMEEditBox from an old DXUT; later SDKs moved this code to ImeUi.cpp.
#include <algorithm>
#include <cstring>
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "Ime.h"

using namespace dxut::ime;

namespace dxut {
// Stubs in case imm32.dll or version.dll fails to load.
uint8_t* __stdcall Dummy_ImmLockIMC(HANDLE) { return nullptr; }
BOOL __stdcall Dummy_ImmUnlockIMC(HANDLE) { return FALSE; }
void* __stdcall Dummy_ImmLockIMCC(HANDLE) { return nullptr; }
BOOL __stdcall Dummy_ImmUnlockIMCC(HANDLE) { return FALSE; }
BOOL __stdcall Dummy_ImmDisableTextFrameService(DWORD) { return TRUE; }
long __stdcall Dummy_ImmGetCompositionStringW(HANDLE, DWORD, void*, DWORD) { return -2; }   // IMM_ERROR_GENERAL
DWORD __stdcall Dummy_ImmGetCandidateListW(HANDLE, DWORD, void*, DWORD) { return 0; }
HANDLE __stdcall Dummy_ImmGetContext(HWND) { return nullptr; }
BOOL __stdcall Dummy_ImmReleaseContext(HWND, HANDLE) { return FALSE; }
HANDLE __stdcall Dummy_ImmAssociateContext(HWND, HANDLE) { return nullptr; }
BOOL __stdcall Dummy_ImmGetOpenStatus(HANDLE) { return FALSE; }
BOOL __stdcall Dummy_ImmSetOpenStatus(HANDLE, BOOL) { return FALSE; }
BOOL __stdcall Dummy_ImmGetConversionStatus(HANDLE, DWORD*, DWORD*) { return FALSE; }
HWND __stdcall Dummy_ImmGetDefaultIMEWnd(HWND) { return nullptr; }
UINT __stdcall Dummy_ImmGetIMEFileNameA(HKL, char*, UINT) { return 0; }
UINT __stdcall Dummy_ImmGetVirtualKey(HWND) { return 0; }
BOOL __stdcall Dummy_ImmNotifyIME(HANDLE, DWORD, DWORD, DWORD) { return FALSE; }
BOOL __stdcall Dummy_ImmSetConversionStatus(HANDLE, DWORD, DWORD) { return FALSE; }
BOOL __stdcall Dummy_ImmSimulateHotKey(HWND, DWORD) { return FALSE; }
BOOL __stdcall Dummy_ImmIsIME(HKL) { return FALSE; }
UINT __stdcall Dummy_GetReadingString(HANDLE, UINT, wchar_t*, int*, BOOL*, UINT*) { return 0; }
BOOL __stdcall Dummy_ShowReadingWindow(HANDLE, BOOL) { return FALSE; }
BOOL __stdcall Dummy_VerQueryValueA(const void*, const char*, void**, UINT*) { return FALSE; }
BOOL __stdcall Dummy_GetFileVersionInfoA(const char*, DWORD, DWORD, void*) { return FALSE; }
DWORD __stdcall Dummy_GetFileVersionInfoSizeA(const char*, DWORD*) { return 0; }
}

namespace {
template <class T>
void Load(HMODULE dll, T& slot, const char* name) {
    if (const FARPROC fn = GetProcAddress(dll, name)) slot = reinterpret_cast<T>(fn);
}
HMODULE LoadSystemDll(const char* name, bool& haveDirectory) {
    char path[MAX_PATH + 1];
    haveDirectory = GetSystemDirectoryA(path, sizeof path) != 0;
    if (!haveDirectory) return nullptr;
    const int length = static_cast<int>(strnlen(path, MAX_PATH));
    if (length < MAX_PATH) dxut::StringCopyWorkerA(path + length, static_cast<size_t>(MAX_PATH - length), name);
    return LoadLibraryA(path);
}
// Versions of the Chinese IMEs whose internal structures we know.
bool KnownIme(uint16_t language, uint32_t version) {
    if (language == kTaiwan)
        return version == 0x04020000 || version == 0x04030000 || version == 0x04040000 || version == 0x05000000 || version == 0x05010000 ||
               version == 0x05020000 || version == 0x06000000;
    return language == kChina && (version == 0x04010000 || version == 0x04020000 || version == 0x05030000);
}
template <class T>
T Read(const uint8_t* p, size_t offset) { return *reinterpret_cast<const T*>(p + offset); }
} // namespace

void __cdecl dxut::CDXUTIMEEditBox::Initialize() {
    if (Imm32Dll()) return;
    LastTick() = GetTickCount();
    CompString().CUniBuffer::SetBufferSize(0x100);
    ImmApi& imm = Imm();
    bool haveDirectory;
    const HMODULE dll = LoadSystemDll("\\imm32.dll", haveDirectory);
    if (!haveDirectory) return;
    Imm32Dll() = dll;
    if (dll) {
        Load(dll, imm.LockIMC, "ImmLockIMC");
        Load(dll, imm.UnlockIMC, "ImmUnlockIMC");
        Load(dll, imm.LockIMCC, "ImmLockIMCC");
        Load(dll, imm.UnlockIMCC, "ImmUnlockIMCC");
        Load(dll, imm.DisableTextFrameService, "ImmDisableTextFrameService");
        Load(dll, imm.GetCompositionString, "ImmGetCompositionStringW");
        Load(dll, imm.GetCandidateList, "ImmGetCandidateListW");
        Load(dll, imm.GetContext, "ImmGetContext");
        Load(dll, imm.ReleaseContext, "ImmReleaseContext");
        Load(dll, imm.AssociateContext, "ImmAssociateContext");
        Load(dll, imm.GetOpenStatus, "ImmGetOpenStatus");
        Load(dll, imm.SetOpenStatus, "ImmSetOpenStatus");
        Load(dll, imm.GetConversionStatus, "ImmGetConversionStatus");
        Load(dll, imm.GetDefaultIMEWnd, "ImmGetDefaultIMEWnd");
        Load(dll, imm.GetIMEFileName, "ImmGetIMEFileNameA");
        Load(dll, imm.GetVirtualKey, "ImmGetVirtualKey");
        Load(dll, imm.NotifyIME, "ImmNotifyIME");
        Load(dll, imm.SetConversionStatus, "ImmSetConversionStatus");
        Load(dll, imm.SimulateHotKey, "ImmSimulateHotKey");
        Load(dll, imm.IsIME, "ImmIsIME");
    }
    const HMODULE version = LoadSystemDll("\\version.dll", haveDirectory);
    if (!haveDirectory) return;
    VersionDll() = version;
    if (!version) return;
    Load(version, imm.VerQueryValue, "VerQueryValueA");
    Load(version, imm.GetFileVersionInfo, "GetFileVersionInfoA");
    Load(version, imm.GetFileVersionInfoSize, "GetFileVersionInfoSizeA");
}

long __cdecl dxut::CDXUTIMEEditBox::StaticOnCreateDeviceImpl() {
    Imm().DisableTextFrameService(static_cast<DWORD>(-1));
    DefaultContext() = Imm().GetContext(GameWindow());
    Imm().ReleaseContext(GameWindow(), DefaultContext());
    return S_OK;
}

void __cdecl dxut::CDXUTIMEEditBox::EnableImeSystemImpl(bool enable) { Enabled() = enable; }

// The IME has a window open or has just closed it: the key still belongs to the IME, not to the game.
bool __cdecl dxut::CDXUTIMEEditBox::IsImeActiveImpl() {
    return CandList().bShowWindow || ShowReading() || static_cast<int>(GetTickCount() - LastTick()) < 300;
}

void __cdecl dxut::CDXUTIMEEditBox::SendKey(uint8_t key) {
    keybd_event(key, 0, 0, 0);
    keybd_event(key, 0, KEYEVENTF_KEYUP, 0);
}

void __cdecl dxut::CDXUTIMEEditBox::ResetCompositionString() {
    CompCaret() = 0;
    CompString().CUniBuffer::SetText(L"");
    std::memset(CompAttributes(), 0, 0x100);
}

// Low word is the language, high word is the Chinese IME version; 0 means an unknown input method. Cached per layout.
uint32_t __cdecl dxut::CDXUTIMEEditBox::GetImeId(unsigned index) {
    if (index >= 2) return 0;
    uint32_t* ids = ImeIds();
    const uint32_t layout = Layout();
    if (ImeIdLayout() == layout) return ids[index];
    ImeIdLayout() = layout;

    char file[0x400];
    bool known = false;
    if ((layout == 0xE0080404 || layout == 0xE0090404 || layout == 0xE00E0804) &&
        Imm().GetIMEFileName(reinterpret_cast<HKL>(layout), file, 0x3FF)) {
        known = Imm().GetReadingString != nullptr;
        for (const char* name : {"TINTLGNT.IME", "CINTLGNT.IME", "MSTCIPHA.IME", "PINTLGNT.IME", "MSSCIPYA.IME"}) {
            if (known) break;
            known = CompareStringA(0x409, NORM_IGNORECASE, file, -1, name, -1) == CSTR_EQUAL;
        }
    }
    if (!known) {
        ids[1] = 0;
        ids[0] = 0;
        return ids[index];
    }
    DWORD handle;
    const DWORD size = Imm().GetFileVersionInfoSize(file, &handle);
    if (!size) return ids[index];   // the values from the previous layout stay
    if (void* block = HeapAlloc(GetProcessHeap(), 0, size)) {
        void* info;
        UINT length;
        if (Imm().GetFileVersionInfo(file, handle, size, block) && Imm().VerQueryValue(block, "\\", &info, &length)) {
            const auto* fixed = static_cast<const VS_FIXEDFILEINFO*>(info);
            const uint32_t version = (fixed->dwFileVersionMS & 0x00FF0000) << 8 | (fixed->dwFileVersionMS & 0xFF) << 16;
            if (Imm().GetReadingString || KnownIme(Language(), version)) {
                ids[0] = Language() | version;
                ids[1] = fixed->dwFileVersionLS;
            }
        }
        HeapFree(GetProcessHeap(), 0, block);
    }
    return ids[index];
}

void __cdecl dxut::CDXUTIMEEditBox::CheckInputLocale() {
    Layout() = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(GetKeyboardLayout(0)));
    if (LocaleLayout() == Layout()) return;
    LocaleLayout() = Layout();
    switch (PrimaryLanguage()) {
    case LANG_CHINESE:
        VerticalCand() = true;
        switch (SUBLANGID(Language())) {
        case SUBLANG_CHINESE_TRADITIONAL:
            CurrentIndicator() = Indicators()[INDICATOR_CHT];
            return;
        case SUBLANG_CHINESE_SIMPLIFIED:
            CurrentIndicator() = Indicators()[INDICATOR_CHS];
            VerticalCand() = GetImeId(0) == 0;
            return;
        }
        break;
    case LANG_KOREAN:
        CurrentIndicator() = Indicators()[INDICATOR_KOREAN];
        VerticalCand() = false;
        return;
    case LANG_JAPANESE:
        CurrentIndicator() = Indicators()[INDICATOR_JAPANESE];
        VerticalCand() = true;
        return;
    }
    CurrentIndicator() = Indicators()[INDICATOR_NON_IME];   // two letters of the language name: En, Uk…
    wchar_t name[5];
    GetLocaleInfoW(Language(), LOCALE_SABBREVLANGNAME, name, 5);
    CurrentIndicator()[0] = name[0];
    CurrentIndicator()[1] = ToLower(name[1]);
}

void __cdecl dxut::CDXUTIMEEditBox::CheckToggleState() {
    CheckInputLocale();
    const bool isIme = Imm().IsIME(reinterpret_cast<HKL>(Layout())) != 0;
    ChineseIme() = PrimaryLanguage() == LANG_CHINESE && isIme;
    const HANDLE context = Imm().GetContext(GameWindow());
    if (!context) {
        ImeState() = IME_OFF;
        return;
    }
    if (ChineseIme()) {
        DWORD conversion = 0, sentence;
        Imm().GetConversionStatus(context, &conversion, &sentence);
        ImeState() = conversion & 1 ? IME_ON : IME_ENGLISH;   // IME_CMODE_NATIVE
    } else {
        ImeState() = isIme && Imm().GetOpenStatus(context) ? IME_ON : IME_OFF;
    }
    Imm().ReleaseContext(GameWindow(), context);
}

void __cdecl dxut::CDXUTIMEEditBox::SetupImeApi() {
    ImmApi& imm = Imm();
    imm.GetReadingString = nullptr;
    imm.ShowReadingWindow = nullptr;
    char file[MAX_PATH + 1];
    if (!imm.GetIMEFileName(reinterpret_cast<HKL>(Layout()), file, MAX_PATH)) return;
    if (ImeDll()) FreeLibrary(ImeDll());
    ImeDll() = LoadLibraryA(file);
    if (!ImeDll()) return;
    imm.GetReadingString = reinterpret_cast<decltype(imm.GetReadingString)>(GetProcAddress(ImeDll(), "GetReadingString"));
    imm.ShowReadingWindow = reinterpret_cast<decltype(imm.ShowReadingWindow)>(GetProcAddress(ImeDll(), "ShowReadingWindow"));
}

// The orientation of the Taiwanese IME's reading window depends on the key layout stored in the registry.
void __cdecl dxut::CDXUTIMEEditBox::GetReadingWindowOrientation(uint32_t imeId) {
    if (Layout() == 0xE00E0804 || Layout() == 0xE0090404 || !imeId) {
        HorizontalReading() = true;
        return;
    }
    HorizontalReading() = false;
    if (static_cast<uint16_t>(imeId) != kTaiwan) return;
    const uint32_t version = imeId & 0xFFFF0000;

    static constexpr char kPath[] = "software\\microsoft\\windows\\currentversion\\";
    char path[MAX_PATH];
    StringCopyWorkerA(path, MAX_PATH, kPath);
    StringCopyWorkerA(path + sizeof kPath - 1, MAX_PATH - (sizeof kPath - 1), version >= 0x05010000 ? "MSTCIPH" : "TINTLGNT");
    HKEY key;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, path, 0, KEY_READ, &key)) return;
    DWORD type, mapping, size = sizeof mapping;
    if (!RegQueryValueExA(key, "Keyboard Mapping", nullptr, &type, reinterpret_cast<BYTE*>(&mapping), &size)) {
        const auto map = static_cast<uint8_t>(mapping);
        if ((version <= 0x05000000 && (map == 0x22 || map == 0x23)) || ((version == 0x05010000 || version == 0x05020000) && map >= 0x22 && map <= 0x24))
            HorizontalReading() = true;
    }
    RegCloseKey(key);
}

// The reading string (phonetic input for Chinese), taken from the IME's own function or from its internal structures.
void __cdecl dxut::CDXUTIMEEditBox::GetPrivateReadingString() {
    const uint32_t imeId = GetImeId(0);
    const HANDLE context = imeId ? Imm().GetContext(GameWindow()) : nullptr;
    if (!context) {
        ShowReading() = false;
        return;
    }
    uint32_t length = 0, error = 0;
    const uint8_t* text = nullptr;
    void* allocated = nullptr;
    const uint8_t* input = nullptr;   // INPUTCONTEXT
    bool unicode = false;
    const auto privateData = [&] { return static_cast<const uint8_t*>(Imm().LockIMCC(Read<HANDLE>(input, 0x124))); };
    const auto take = [&](const uint8_t* p, size_t textOffset, size_t lengthOffset, bool wide) {
        length = Read<uint32_t>(p, lengthOffset);
        error = Read<uint32_t>(p, lengthOffset + 4);
        text = p + textOffset;
        unicode = wide;
    };

    if (Imm().GetReadingString) {
        BOOL vertical = FALSE;
        UINT maxLength;
        length = Imm().GetReadingString(context, 0, nullptr, reinterpret_cast<int*>(&error), &vertical, &maxLength);
        if (length) {
            allocated = HeapAlloc(GetProcessHeap(), 0, length * sizeof(wchar_t));
            text = static_cast<const uint8_t*>(allocated);
            if (!allocated) {
                Imm().ReleaseContext(GameWindow(), context);
                return;
            }
            length = Imm().GetReadingString(context, length, static_cast<wchar_t*>(allocated), reinterpret_cast<int*>(&error), &vertical, &maxLength);
        }
        HorizontalReading() = !vertical;
        unicode = true;
    } else {
        input = Imm().LockIMC(context);
        switch (imeId) {
        case 0x04010804: {   // MSPY 1.5
            const size_t slot = GetImeId(1) < 2 ? 7 : 8;
            if (const auto* p = Read<const uint8_t*>(privateData(), slot * 4)) {
                take(p, 0x38, 0x9C, true);
                error = (std::min)(error, length);
            }
            break;
        }
        case 0x04020804: {   // MSPY 2
            OSVERSIONINFOW os = {sizeof os};
#pragma warning(suppress : 4996)
            GetVersionExW(&os);
            const bool nt = os.dwPlatformId == VER_PLATFORM_WIN32_NT;
            if (const auto* p = Read<const uint8_t*>(privateData(), 0x20)) take(p, 0x40, 0x40 + (nt ? 2 : 1) * 16, nt);
            break;
        }
        case 0x04020404:   // New Phonetic 98 and later
        case 0x04030404:
        case 0x04040404:
            if (const auto* p = Read<const uint8_t*>(privateData(), 0x18)) take(p, 0x38, 0x9C, true);
            break;
        case 0x05000404:
            if (const auto* p = Read<const uint8_t*>(privateData(), 0x0C))
                if ((p = Read<const uint8_t*>(p, 0x20)) != nullptr) take(p, 0x40, 0x50, false);
            break;
        case 0x05010404:
        case 0x05020404:
        case 0x05030804:   // MSPY 3
            if (const auto* p = Read<const uint8_t*>(privateData(), 0x04))
                if ((p = Read<const uint8_t*>(p, 0x18)) != nullptr) take(p, 0x40, 0x60, true);
            break;
        }
    }

    ImeCandList& list = CandList();
    for (int i = 0; i < 4; ++i) list.awszCandidate[i][0] = 0;
    list.dwCount = length;
    list.dwSelection = static_cast<uint32_t>(-1);
    if (unicode) {
        unsigned i = 0;
        for (; i < length; ++i) {
            if (error <= i && list.dwSelection == static_cast<uint32_t>(-1)) list.dwSelection = i;
            list.awszCandidate[i][0] = Read<wchar_t>(text, i * 2);
            list.awszCandidate[i][1] = 0;
        }
        list.awszCandidate[i][0] = 0;
    } else {
        unsigned count = 0;
        for (unsigned i = 0; i < length; ++i, ++count) {
            if (error <= i && list.dwSelection == static_cast<uint32_t>(-1)) list.dwSelection = count;
            UINT codePage = CP_ACP;
            wchar_t number[8];
            if (GetLocaleInfoW(Language(), LOCALE_IDEFAULTANSICODEPAGE, number, 8))
                codePage = samp::crt::WcsToUL(static_cast<const wchar_t*>(number), nullptr, 0);
            const auto* source = reinterpret_cast<const char*>(text) + i;
            MultiByteToWideChar(codePage, 0, source, IsDBCSLeadByteEx(codePage, static_cast<BYTE>(*source)) ? 2 : 1, list.awszCandidate[count], 1);
            if (IsDBCSLeadByteEx(codePage, static_cast<BYTE>(*source))) ++i;
        }
        list.awszCandidate[count][0] = 0;
        list.dwCount = count;
    }

    if (!Imm().GetReadingString) {
        Imm().UnlockIMCC(Read<HANDLE>(input, 0x124));
        Imm().UnlockIMC(context);
        GetReadingWindowOrientation(imeId);
    }
    Imm().ReleaseContext(GameWindow(), context);
    if (allocated) HeapFree(GetProcessHeap(), 0, allocated);
    ShowReading() = list.dwCount > 0;
    if (HorizontalReading()) BuildReadingString();
    list.dwPageSize = 10;
}

// Window messages common to all fields. Returns true if the message was handled.
bool __cdecl dxut::CDXUTIMEEditBox::StaticMsgProcImpl(unsigned msg, WPARAM wParam, LPARAM) {
    if (!Enabled()) return false;
    switch (msg) {
    case WM_INPUTLANGCHANGE: {
        const unsigned previous = PrimaryLanguage();
        CheckToggleState();
        if (previous != PrimaryLanguage()) InsertOnType() = PrimaryLanguage() == LANG_KOREAN;
        SetupImeApi();
        if (Imm().ShowReadingWindow) {   // we draw the reading window ourselves
            if (const HANDLE context = Imm().GetContext(GameWindow())) {
                Imm().ShowReadingWindow(context, FALSE);
                Imm().ReleaseContext(GameWindow(), context);
            }
        }
        return true;
    }
    case WM_ACTIVATEAPP: {   // list of layouts
        if (!wParam) return false;
        const auto count = static_cast<unsigned>(GetKeyboardLayoutList(0, nullptr));
        LocaleArray& locales = Locales();
        locales.SetSize(0);
        auto* layouts = static_cast<uint32_t*>(samp::crt::New(count * sizeof(uint32_t)));
        if (!layouts) return false;
        GetKeyboardLayoutList(static_cast<int>(count), reinterpret_cast<HKL*>(layouts));
        for (unsigned i = 0; i < count; ++i) {
            const auto language = static_cast<uint16_t>(layouts[i]);
            const unsigned primary = PRIMARYLANGID(language);
            if ((primary == LANG_CHINESE || primary == LANG_JAPANESE || primary == LANG_KOREAN) && !Imm().IsIME(reinterpret_cast<HKL>(layouts[i]))) continue;
            bool known = false;
            for (int j = 0; j < locales.m_nSize && !known; ++j) known = static_cast<uint16_t>(locales.m_pData[j].hKL) == language;
            if (known) break;   // same as the original: a repeated language cuts the whole list short

            CInputLocale locale{};
            locale.hKL = layouts[i];
            wchar_t name[0x80]{};
            const wchar_t* sign = nullptr;
            if (primary == LANG_KOREAN) sign = Indicators()[INDICATOR_KOREAN];
            else if (primary == LANG_JAPANESE) sign = Indicators()[INDICATOR_JAPANESE];
            else if (primary == LANG_CHINESE && SUBLANGID(language) == SUBLANG_CHINESE_TRADITIONAL) sign = Indicators()[INDICATOR_CHT];
            else if (primary == LANG_CHINESE && SUBLANGID(language) == SUBLANG_CHINESE_SIMPLIFIED) sign = Indicators()[INDICATOR_CHS];
            if (sign) {
                StringCopyWorkerW(locale.wszLangAbb, 3, sign);
            } else {
                GetLocaleInfoW(language, LOCALE_SABBREVLANGNAME, name, 0x80);
                locale.wszLangAbb[0] = name[0];
                locale.wszLangAbb[1] = ToLower(name[1]);
                locale.wszLangAbb[2] = 0;
            }
            GetLocaleInfoW(language, LOCALE_SLANGUAGE, name, 0x80);
            StringCopyWorkerW(locale.wszLang, 0x40, name);
            locales.Add(locale);
        }
        samp::crt::Delete(layouts);
        return false;
    }
    case WM_IME_STARTCOMPOSITION:
        ResetCompositionString();
        HideCaret() = true;
        return true;
    case WM_IME_COMPOSITION:
        return true;
    default:
        return false;
    }
}

void InjectDxutImeHooks() {
    RH_FN("Dummy_ImmLockIMC", 0x100840C0, &dxut::Dummy_ImmLockIMC);
    RH_FN("Dummy_ImmUnlockIMC", 0x100840D0, &dxut::Dummy_ImmUnlockIMC);
    RH_FN("Dummy_ImmLockIMCC", 0x100840E0, &dxut::Dummy_ImmLockIMCC);
    RH_FN("Dummy_ImmUnlockIMCC", 0x100840F0, &dxut::Dummy_ImmUnlockIMCC);
    RH_FN("Dummy_ImmDisableTextFrameService", 0x10084100, &dxut::Dummy_ImmDisableTextFrameService);
    RH_FN("Dummy_ImmGetCompositionStringW", 0x10084110, &dxut::Dummy_ImmGetCompositionStringW);
    RH_FN("Dummy_ImmGetCandidateListW", 0x10084120, &dxut::Dummy_ImmGetCandidateListW);
    RH_FN("Dummy_ImmGetContext", 0x10084130, &dxut::Dummy_ImmGetContext);
    RH_FN("Dummy_ImmReleaseContext", 0x10084140, &dxut::Dummy_ImmReleaseContext);
    RH_FN("Dummy_ImmAssociateContext", 0x10084150, &dxut::Dummy_ImmAssociateContext);
    RH_FN("Dummy_ImmGetOpenStatus", 0x10084160, &dxut::Dummy_ImmGetOpenStatus);
    RH_FN("Dummy_ImmSetOpenStatus", 0x10084170, &dxut::Dummy_ImmSetOpenStatus);
    RH_FN("Dummy_ImmGetConversionStatus", 0x10084180, &dxut::Dummy_ImmGetConversionStatus);
    RH_FN("Dummy_ImmGetDefaultIMEWnd", 0x10084190, &dxut::Dummy_ImmGetDefaultIMEWnd);
    RH_FN("Dummy_ImmGetIMEFileNameA", 0x100841A0, &dxut::Dummy_ImmGetIMEFileNameA);
    RH_FN("Dummy_ImmGetVirtualKey", 0x100841B0, &dxut::Dummy_ImmGetVirtualKey);
    RH_FN("Dummy_ImmNotifyIME", 0x100841C0, &dxut::Dummy_ImmNotifyIME);
    RH_FN("Dummy_ImmSetConversionStatus", 0x100841D0, &dxut::Dummy_ImmSetConversionStatus);
    RH_FN("Dummy_ImmSimulateHotKey", 0x100841E0, &dxut::Dummy_ImmSimulateHotKey);
    RH_FN("Dummy_ImmIsIME", 0x100841F0, &dxut::Dummy_ImmIsIME);
    RH_FN("Dummy_GetReadingString", 0x10084200, &dxut::Dummy_GetReadingString);
    RH_FN("Dummy_ShowReadingWindow", 0x10084210, &dxut::Dummy_ShowReadingWindow);
    RH_FN("Dummy_VerQueryValueA", 0x10084220, &dxut::Dummy_VerQueryValueA);
    RH_FN("Dummy_GetFileVersionInfoA", 0x10084230, &dxut::Dummy_GetFileVersionInfoA);
    RH_FN("Dummy_GetFileVersionInfoSizeA", 0x10084240, &dxut::Dummy_GetFileVersionInfoSizeA);
    RH_FN("CDXUTIMEEditBox::Initialize", 0x1008BB30, &dxut::CDXUTIMEEditBox::Initialize);
    RH_FN("CDXUTIMEEditBox::StaticOnCreateDevice", 0x100852D0, &dxut::CDXUTIMEEditBox::StaticOnCreateDeviceImpl);
    RH_FN("CDXUTIMEEditBox::StaticMsgProc", 0x1008C130, &dxut::CDXUTIMEEditBox::StaticMsgProcImpl);
    RH_FN("CDXUTIMEEditBox::EnableImeSystem", 0x100857B0, &dxut::CDXUTIMEEditBox::EnableImeSystemImpl);
    RH_FN("CDXUTIMEEditBox::IsImeActive", 0x10085CD0, &dxut::CDXUTIMEEditBox::IsImeActiveImpl);
    RH_FN("CDXUTIMEEditBox::SendKey", 0x100852A0, &dxut::CDXUTIMEEditBox::SendKey);
    RH_FN("CDXUTIMEEditBox::GetImeId", 0x10085370, &dxut::CDXUTIMEEditBox::GetImeId);
    RH_FN("CDXUTIMEEditBox::CheckInputLocale", 0x100855D0, &dxut::CDXUTIMEEditBox::CheckInputLocale);
    RH_FN("CDXUTIMEEditBox::CheckToggleState", 0x100856D0, &dxut::CDXUTIMEEditBox::CheckToggleState);
    RH_FN("CDXUTIMEEditBox::SetupImeApi", 0x100857C0, &dxut::CDXUTIMEEditBox::SetupImeApi);
    RH_FN("CDXUTIMEEditBox::ResetCompositionString", 0x10085850, &dxut::CDXUTIMEEditBox::ResetCompositionString);
    RH_FN("CDXUTIMEEditBox::GetReadingWindowOrientation", 0x1008AAE0, &dxut::CDXUTIMEEditBox::GetReadingWindowOrientation);
    RH_FN("CDXUTIMEEditBox::GetPrivateReadingString", 0x1008AC40, &dxut::CDXUTIMEEditBox::GetPrivateReadingString);
}
