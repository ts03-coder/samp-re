// DXUT for D3D9 as built into samp.dll 0.3.7-R3-1 (0x10075750–0x1009BB80): an old version of the library (ANSI strings, no GetTextCopy,
// none of the SetVisible fixes from later SDKs) with SA-MP's own changes. The structures are packed (pack 1), so we can't use
// C++ virtual functions: the vtable stays in the image and virtual calls go through VCall with an offset.
#pragma once
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <windows.h>
#include "../core/Base.h"
#include "../core/OrigCrt.h"

namespace dxut {

template <class R, size_t Off, class... A>
R VCall(void* obj, A... a) {
    return (*reinterpret_cast<R(__thiscall***)(void*, A...)>(obj))[Off / 4](obj, a...);
}

// Calls a COM method (D3D9, D3DX) by its vtable offset.
template <class R, size_t Off, class... A>
R ComCall(void* obj, A... a) {
    return (*reinterpret_cast<R(__stdcall***)(void*, A...)>(obj))[Off / 4](obj, a...);
}

enum ControlState { STATE_NORMAL, STATE_DISABLED, STATE_HIDDEN, STATE_FOCUS, STATE_MOUSEOVER, STATE_PRESSED };
enum ControlType { CONTROL_BUTTON = 0, CONTROL_STATIC = 1, CONTROL_CHECKBOX = 2, CONTROL_RADIOBUTTON = 3, CONTROL_COMBOBOX = 4,
                   CONTROL_SLIDER = 5, CONTROL_EDITBOX = 6, CONTROL_IMEEDITBOX = 7, CONTROL_LISTBOX = 8, CONTROL_SCROLLBAR = 9 };
constexpr unsigned EVENT_BUTTON_CLICKED = 0x101;
constexpr unsigned EVENT_BUTTON_PRESSED = 0x102;   // SA-MP change: fires on press, before the release
constexpr unsigned EVENT_SLIDER_VALUE_CHANGED = 0x501;
constexpr unsigned EVENT_EDITBOX_STRING = 0x601;   // Enter
constexpr unsigned EVENT_EDITBOX_CHANGE = 0x602;
constexpr unsigned EVENT_LISTBOX_ITEM_DBLCLK = 0x701;
constexpr unsigned EVENT_LISTBOX_SELECTION = 0x702;

#pragma pack(push, 1)
struct DXUTBlendColor {
    uint32_t States[6];                                                               // +0x00
    float Current[4];                                                                 // +0x18 D3DXCOLOR
    void Init(uint32_t defaultColor, uint32_t disabledColor, uint32_t hiddenColor) {
        samp::Thiscall<void>(0x10085D00, this, defaultColor, disabledColor, hiddenColor);
    }
    void Blend(unsigned state, float elapsed, float rate);                            // 0x10085DB0

    // Implementations of the methods above that are called through their original addresses.
    void InitImpl(uint32_t defaultColor, uint32_t disabledColor, uint32_t hiddenColor);
};

struct CDXUTElement {
    unsigned iTexture;               // +0x00
    unsigned iFont;                  // +0x04
    uint32_t dwTextFormat;           // +0x08
    RECT rcTexture;                  // +0x0C
    DXUTBlendColor TextureColor;     // +0x1C
    DXUTBlendColor FontColor;        // +0x44
    void SetTexture(unsigned texture, const RECT* rect, uint32_t defaultColor);       // 0x10085E80
    void SetFont(unsigned font, uint32_t defaultColor, uint32_t textFormat);          // 0x10085ED0
    void Refresh();                                                                   // 0x10085F00
};

// The array grows by doubling, starting at 16. Its memory lives in the original CRT heap.
template <class T>
struct CGrowableArray {
    T* m_pData;
    int m_nSize;
    int m_nMaxSize;

    long SetSizeInternal(int newMaxSize) {
        if (newMaxSize < 0) return E_INVALIDARG;
        if (newMaxSize == 0) {
            if (m_pData) {
                samp::crt::Free(m_pData);
                m_pData = nullptr;
            }
            m_nMaxSize = 0;
            m_nSize = 0;
            return S_OK;
        }
        if (!m_pData || newMaxSize > m_nMaxSize) {
            const int grown = m_nMaxSize + (m_nMaxSize ? m_nMaxSize : 16);
            if (newMaxSize <= grown) newMaxSize = grown;
            auto* data = static_cast<T*>(samp::crt::Realloc(m_pData, static_cast<size_t>(newMaxSize) * sizeof(T)));
            if (!data) return E_OUTOFMEMORY;
            m_pData = data;
            m_nMaxSize = newMaxSize;
        }
        return S_OK;
    }
    long SetSize(int newMaxSize) { return SetSizeInternal(newMaxSize); }   // only ever called with 0, i.e. RemoveAll
    long Add(const T& value) {
        const long hr = SetSizeInternal(m_nSize + 1);
        if (hr < 0) return hr;
        m_pData[m_nSize] = value;
        ++m_nSize;
        return S_OK;
    }
    long Remove(int index) {
        if (index < 0 || index >= m_nSize) return E_INVALIDARG;
        std::memmove(static_cast<void*>(&m_pData[index]), &m_pData[index + 1], sizeof(T) * static_cast<size_t>(m_nSize - index - 1));
        --m_nSize;
        return S_OK;
    }
    long SetAt(int index, const T& value) {
        if (index < 0 || index >= m_nSize) return E_INVALIDARG;
        m_pData[index] = value;
        return S_OK;
    }
};

struct DXUTElementHolder {
    int nControlType;                // +0x00
    unsigned iElement;               // +0x04
    CDXUTElement Element;            // +0x08
};

struct DXUTTextureNode {
    char strFilename[0x104];         // +0x000
    void* pTexture;                  // +0x104 IDirect3DTexture9
    unsigned dwWidth;                // +0x108
    unsigned dwHeight;               // +0x10C
};

struct DXUTFontNode {
    char strFace[0x104];             // +0x000
    void* pFont;                     // +0x104 ID3DXFont proxy (vtable 0x100EA3B8)
    int nHeight;                     // +0x108
    int nWeight;                     // +0x10C
};

struct DXUTListBoxItem {
    char strText[0x100];             // +0x000
    uint8_t _unused100;
    char strColumns[3][0x81];        // +0x101 SA-MP change: extra columns (scoreboard, list dialogs)
    void* pData;                     // +0x284
    RECT rcActive;                   // +0x288
    bool bSelected;                  // +0x298
    uint32_t color;                  // +0x299 SA-MP change: text color, 0 means use the element's color
    bool bNoHighlight;               // +0x29D SA-MP change: don't highlight the selected row
};

struct CInputLocale {                // CDXUTIMEEditBox::s_Locale, filled in by 0x1008C130
    uint32_t hKL;                    // +0x00
    wchar_t wszLangAbb[3];           // +0x04
    wchar_t wszLang[0x40];           // +0x0A
};

struct CDXUTControl;
struct CDXUTButton;
struct CDXUTSlider;
struct CDXUTEditBox;
struct CDXUTDialogResourceManager;
using GuiEventCallback = void(__stdcall*)(unsigned event, int controlId, CDXUTControl* control, void* userContext);

using IntArray = CGrowableArray<int>;
using ControlArray = CGrowableArray<CDXUTControl*>;
using ElementHolderArray = CGrowableArray<DXUTElementHolder*>;
using TextureNodeArray = CGrowableArray<DXUTTextureNode*>;
using FontNodeArray = CGrowableArray<DXUTFontNode*>;
using ElementArray = CGrowableArray<CDXUTElement*>;
using ListItemArray = CGrowableArray<DXUTListBoxItem*>;
using LocaleArray = CGrowableArray<CInputLocale>;

struct CDXUTDialogResourceManager {
    void* m_pStateBlock;                  // +0x00 IDirect3DStateBlock9
    void* m_pSprite;                      // +0x04 ID3DXSprite
    TextureNodeArray m_TextureCache;      // +0x08
    FontNodeArray m_FontCache;            // +0x14
    void* m_pd3dDevice;                   // +0x20

    CDXUTDialogResourceManager* Construct() { return samp::Thiscall<CDXUTDialogResourceManager*>(0x1008C5F0, this); }
    long OnCreateDevice(void* device) { return samp::Thiscall<long>(0x1008C6D0, this, device); }
    long OnResetDevice() { return samp::Thiscall<long>(0x10086870, this); }
    void OnLostDevice() { samp::Thiscall<void>(0x100868D0, this); }
    int AddFont(const char* face, int height, int weight);           // 0x1008C760
    int AddTexture(const char* filename);                            // 0x10089640
    long CreateFont_(unsigned index);                                // 0x1008BFE0
    long CreateTexture(unsigned index);                              // 0x10087320

    // Implementations of the methods above that are called through their original addresses.
    long OnResetDeviceImpl();
    void OnLostDeviceImpl();
    CDXUTDialogResourceManager* ConstructImpl();
    long OnCreateDeviceImpl(void* device);
};

struct CDXUTDialog {
    bool m_bNonUserEvents;                // +0x00
    bool m_bKeyboardInput;                // +0x01
    bool m_bMouseInput;                   // +0x02
    int m_nDefaultControlID;              // +0x03
    double m_fTimeLastRefresh;            // +0x07
    CDXUTControl* m_pControlMouseOver;    // +0x0F
    bool m_bVisible;                      // +0x13
    bool m_bCaption;                      // +0x14
    bool m_bMinimized;                    // +0x15
    char m_szCaption[0x100];              // +0x16
    int m_x, m_y, m_width, m_height;      // +0x116
    int m_nCaptionHeight;                 // +0x126
    uint32_t m_colorTopLeft;              // +0x12A
    uint32_t m_colorTopRight;             // +0x12E
    uint32_t m_colorBottomLeft;           // +0x132
    uint32_t m_colorBottomRight;          // +0x136
    CDXUTDialogResourceManager* m_pManager;   // +0x13A
    GuiEventCallback m_pCallbackEvent;    // +0x13E
    void* m_pCallbackEventUserContext;    // +0x142
    IntArray m_Textures;                  // +0x146 indexes into m_pManager->m_TextureCache
    IntArray m_Fonts;                     // +0x152 indexes into m_pManager->m_FontCache
    ControlArray m_Controls;              // +0x15E
    ElementHolderArray m_DefaultElements; // +0x16A
    CDXUTElement m_CapElement;            // +0x176
    CDXUTDialog* m_pNextDialog;           // +0x1E2 ring of dialogs
    CDXUTDialog* m_pPrevDialog;           // +0x1E6

    // BasicControls.cpp
    void SetCallback(GuiEventCallback callback, void* userContext) {
        samp::Thiscall<void>(0x100842B0, this, callback, userContext);
    }
    void SendEvent(unsigned event, bool triggeredByUser, CDXUTControl* control);                          // 0x100842D0
    void RequestFocus(CDXUTControl* control) { samp::Thiscall<void>(0x10084320, this, control); }
    void SetBackgroundColors(uint32_t topLeft, uint32_t topRight, uint32_t bottomLeft, uint32_t bottomRight) {
        samp::Thiscall<void>(0x10084690, this, topLeft, topRight, bottomLeft, bottomRight);
    }
    static void __cdecl ClearFocus();                                                                     // 0x100846F0

    // Dialog.cpp
    CDXUTDialog* Construct() { return samp::Thiscall<CDXUTDialog*>(0x1008C450, this); }
    void Destruct() { samp::Thiscall<void>(0x1008C520, this); }
    void Init(CDXUTDialogResourceManager* manager) { samp::Thiscall<void>(0x100901B0, this, manager); }
    void Refresh();                                                                                       // 0x100895C0
    bool MsgProc(HWND wnd, unsigned msg, WPARAM wParam, LPARAM lParam) {
        return samp::Thiscall<bool>(0x10089770, this, wnd, msg, wParam, lParam);
    }
    void RemoveAllControls();                                                                             // 0x1008BEC0
    long InitControl(CDXUTControl* control);                                                              // 0x1008BF40
    long AddControl(CDXUTControl* control) { return samp::Thiscall<long>(0x1008BFB0, this, control); }
    long AddButton(int id, const char* text, int x, int y, int width, int height, unsigned hotkey, bool isDefault,
                   CDXUTButton** out) {
        return samp::Thiscall<long>(0x10090600, this, id, text, x, y, width, height, hotkey, isDefault, out);
    }
    long AddSlider(int id, int x, int y, int width, int height, int min, int max, int value, bool isDefault, CDXUTSlider** out) {
        return samp::Thiscall<long>(0x10090810, this, id, x, y, width, height, min, max, value, isDefault, out);
    }
    long AddEditBox(int id, const char* text, int x, int y, int width, int height, bool isDefault, CDXUTEditBox** out) {
        return samp::Thiscall<long>(0x100909A0, this, id, text, x, y, width, height, isDefault, out);
    }
    CDXUTControl* GetControl(int id);                                                                     // 0x10086B30
    CDXUTControl* GetControlOfType(int id, int type) { return samp::Thiscall<CDXUTControl*>(0x10086B60, this, id, type); }
    CDXUTControl* GetControlAtPoint(POINT pt);                                                            // 0x10086A10
    void OnMouseMove(POINT pt);                                                                           // 0x10086A90
    void FocusDefaultControl();                                                                           // 0x10087250
    bool OnCycleFocus(bool forward);                                                                      // 0x10087290
    static CDXUTControl* __cdecl GetNextControl(CDXUTControl* control);                                   // 0x10086BA0
    static CDXUTControl* __cdecl GetPrevControl(CDXUTControl* control);                                   // 0x10086BF0
    DXUTFontNode* GetFont(unsigned index) { return samp::Thiscall<DXUTFontNode*>(0x100869B0, this, index); }
    DXUTTextureNode* GetTexture(unsigned index);                                                          // 0x100869E0
    long SetFont(unsigned index, const char* face, int height, int weight);                               // 0x1008C8C0
    long SetTexture(unsigned index, const char* filename);                                                // 0x10089700
    long SetDefaultElement(int controlType, unsigned element, const CDXUTElement* value);                 // 0x10089B20

    // DialogDraw.cpp
    void SetFonts() { samp::Thiscall<void>(0x1008D030, this); }
    void InitDefaultElements();                                                                           // 0x1008D070
    long OnRender(float elapsed) { return samp::Thiscall<long>(0x100901D0, this, elapsed); }
    long DrawRect(const RECT* rect, uint32_t color);                                                      // 0x10084360
    long DrawSprite(CDXUTElement* element, const RECT* dest);                                             // 0x10086C90
    long DrawText_(const char* text, CDXUTElement* element, const RECT* dest, bool shadow, int count);    // 0x1008C950
    long DrawTextWide(const wchar_t* text, CDXUTElement* element, const RECT* dest, bool shadow, int count);   // 0x1008CCC0
    long CalcTextRectWide(const wchar_t* text, CDXUTElement* element, RECT* dest, int count);             // 0x100870D0

    // Implementations of the methods above that are called through their original addresses.
    void SetCallbackImpl(GuiEventCallback callback, void* userContext);
    void RequestFocusImpl(CDXUTControl* control);
    void SetBackgroundColorsImpl(uint32_t topLeft, uint32_t topRight, uint32_t bottomLeft, uint32_t bottomRight);
    DXUTFontNode* GetFontImpl(unsigned index);
    CDXUTControl* GetControlOfTypeImpl(int id, int type);
    bool MsgProcImpl(HWND wnd, unsigned msg, WPARAM wParam, LPARAM lParam);
    long AddControlImpl(CDXUTControl* control);
    CDXUTDialog* ConstructImpl();
    void DestructImpl();
    void SetFontsImpl();
    void InitImpl(CDXUTDialogResourceManager* manager);
    long OnRenderImpl(float elapsed);
    long AddButtonImpl(int id, const char* text, int x, int y, int width, int height, unsigned hotkey, bool isDefault, CDXUTButton** out);
    long AddSliderImpl(int id, int x, int y, int width, int height, int min, int max, int value, bool isDefault, CDXUTSlider** out);
    long AddEditBoxImpl(int id, const char* text, int x, int y, int width, int height, bool isDefault, CDXUTEditBox** out);
};

struct CDXUTControl {
    uintptr_t vptr;                              // +0x00
    bool m_bVisible;                             // +0x04
    bool m_bMouseOver;                           // +0x05
    bool m_bHasFocus;                            // +0x06
    bool m_bIsDefault;                           // +0x07
    int m_x, m_y, m_width, m_height;             // +0x08
    CDXUTDialog* m_pDialog;                      // +0x18
    unsigned m_Index;                            // +0x1C
    ElementArray m_Elements;                     // +0x20
    int m_ID;                                    // +0x2C
    int m_Type;                                  // +0x30
    unsigned m_nHotkey;                          // +0x34
    void* m_pUserData;                           // +0x38
    bool m_bEnabled;                             // +0x3C
    RECT m_rcBoundingBox;                        // +0x3D

    CDXUTControl* Construct(CDXUTDialog* dialog);                         // 0x1008DB30
    void Destruct();                                                      // 0x1008DC70
    // In vtable order.
    void* ScalarDelete(unsigned flags);                                   // +0x00 0x10090B10
    long OnInit();                                                        // +0x04 0x1008DB80
    void Refresh();                                                       // +0x08 0x100873D0
    void Render(void* device, float elapsed);                             // +0x0C 0x1008DB90
    bool MsgProc(unsigned msg, WPARAM wParam, LPARAM lParam);             // +0x10 0x1008DBA0
    bool HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM lParam);      // +0x14 0x1008DBB0
    bool HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam);   // +0x18 0x1008DBC0
    bool CanHaveFocus();                                                  // +0x1C 0x1008DBD0
    void OnFocusIn();                                                     // +0x20 0x10083F40
    void OnFocusOut();                                                    // +0x24 0x10083F50
    void OnMouseEnter();                                                  // +0x28 0x1008DBE0
    void OnMouseLeave();                                                  // +0x2C 0x1008DBF0
    void OnHotkey();                                                      // +0x30 0x1008DC00
    int ContainsPoint(POINT pt);                                          // +0x34 0x1008DC10
    void SetEnabled(bool enabled);                                        // +0x38 0x1008DC30
    bool GetEnabled();                                                    // +0x3C 0x1008DC40
    void SetVisible(bool visible);                                        // +0x40 0x1008DC50
    bool GetVisible();                                                    // +0x44 0x1008DC60
    void SetTextColor(uint32_t color);                                    // +0x48 0x100873B0
    void UpdateRects();                                                   // +0x4C 0x10084710

    long SetElement(unsigned element, const CDXUTElement* value);         // 0x10089BC0 (Dialog.cpp)

    bool VContainsPoint(POINT pt) { return VCall<int, 0x34>(this, pt) != 0; }
};

struct CDXUTStatic : CDXUTControl {
    char m_strText[0x104];                                                // +0x4D

    CDXUTStatic* Construct(CDXUTDialog* dialog);                          // 0x1008DCC0
    void Destruct();                                                      // 0x1008DD30
    void* ScalarDelete(unsigned flags);                                   // 0x10090B30
    void Render(void* device, float elapsed);                             // 0x1008DD40
    int ContainsPoint(POINT pt);                                          // 0x1008DD20
    long SetText(const char* text) { return samp::Thiscall<long>(0x10087430, this, text); }

    // Implementations of the methods above that are called through their original addresses.
    long SetTextImpl(const char* text);
};

struct CDXUTButton : CDXUTStatic {
    bool m_bPressed;                                                      // +0x151

    CDXUTButton* Construct(CDXUTDialog* dialog);                          // 0x1008DD90
    void Destruct();                                                      // 0x1008DE30
    void* ScalarDelete(unsigned flags);                                   // 0x10090B50
    void Render(void* device, float elapsed);                             // 0x1008DE40
    bool HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM lParam);      // 0x10084740
    bool HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam);   // 0x100847A0
    bool CanHaveFocus();                                                  // 0x1008DDF0
    void OnHotkey();                                                      // 0x1008DE10
    int ContainsPoint(POINT pt);                                          // 0x1008DDD0
};

struct CDXUTSlider : CDXUTControl {
    int m_nValue;                                                         // +0x4D
    int m_nMin;                                                           // +0x51
    int m_nMax;                                                           // +0x55
    int m_nDragX;                                                         // +0x59
    int m_nDragOffset;                                                    // +0x5D
    int m_nButtonX;                                                       // +0x61
    bool m_bPressed;                                                      // +0x65
    RECT m_rcButton;                                                      // +0x66
    bool m_bCustomButtonColor;                                            // +0x76 SA-MP change: draw the thumb color without blending
    float m_buttonColor[4];                                               // +0x77

    CDXUTSlider* Construct(CDXUTDialog* dialog);                          // 0x1008E550
    void Destruct();                                                      // 0x10090CB0
    void* ScalarDelete(unsigned flags);                                   // 0x10090C90
    void Render(void* device, float elapsed);                             // 0x10087F40
    bool HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM lParam);      // 0x10087CF0
    bool HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam);   // 0x10087D90
    bool CanHaveFocus();                                                  // 0x1008E5A0
    int ContainsPoint(POINT pt);                                          // 0x10084AA0
    void UpdateRects();                                                   // 0x10084AE0
    int ValueFromPos(int x);                                              // 0x10084B80
    void SetValueInternal(int value, bool fromInput);                     // 0x10084BD0
    void SetRange(int min, int max);                                      // 0x10087F10
};

enum ArrowState { ARROW_CLEAR, ARROW_CLICKED_UP, ARROW_CLICKED_DOWN, ARROW_HELD_UP, ARROW_HELD_DOWN };

struct CDXUTScrollBar : CDXUTControl {
    bool m_bShowThumb;                                                    // +0x4D
    RECT m_rcUpButton;                                                    // +0x4E
    RECT m_rcDownButton;                                                  // +0x5E
    RECT m_rcTrack;                                                       // +0x6E
    RECT m_rcThumb;                                                       // +0x7E
    int m_nPosition;                                                      // +0x8E
    int m_nPageSize;                                                      // +0x92
    int m_nStart;                                                         // +0x96
    int m_nEnd;                                                           // +0x9A
    POINT m_LastMouse;                                                    // +0x9E
    int m_Arrow;                                                          // +0xA6 ArrowState
    double m_dArrowTS;                                                    // +0xAA

    CDXUTScrollBar* Construct(CDXUTDialog* dialog) { return samp::Thiscall<CDXUTScrollBar*>(0x1008E5C0, this, dialog); }
    void Destruct();                                                      // 0x1008E670
    void* ScalarDelete(unsigned flags);                                   // 0x10090CC0
    void Render(void* device, float elapsed);                             // 0x10088340
    bool HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM lParam);      // 0x10084CE0
    bool HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam);   // 0x100880C0
    void UpdateRects();                                                   // 0x10088020
    void UpdateThumbRect();                                               // 0x10084C10
    void Cap();                                                           // 0x10084CF0
    void Scroll(int delta) { samp::Thiscall<void>(0x100880A0, this, delta); }
    void ShowItem(int index);                                             // 0x10084CA0
    void SetTrackRange(int start, int end);                               // 0x10088540

    // Implementations of the methods above that are called through their original addresses.
    void ScrollImpl(int delta);
    CDXUTScrollBar* ConstructImpl(CDXUTDialog* dialog);
};

struct CDXUTListBox : CDXUTControl {
    int m_nColumns;                                                       // +0x4D SA-MP change: number of extra columns
    int m_ColumnWidth[3];                                                 // +0x51 offset of each column from the previous one
    CDXUTScrollBar m_ScrollBar;                                           // +0x5D
    RECT m_rcText;                                                        // +0x10F
    RECT m_rcSelection;                                                   // +0x11F
    int m_nSBWidth;                                                       // +0x12F
    int m_nBorder;                                                        // +0x133
    int m_nMargin;                                                        // +0x137
    int m_nTextHeight;                                                    // +0x13B
    uint32_t m_dwStyle;                                                   // +0x13F bit 0 is MULTISELECTION
    int m_nSelected;                                                      // +0x143
    int m_nSelStart;                                                      // +0x147
    bool m_bDrag;                                                         // +0x14B
    ListItemArray m_Items;                                                // +0x14C

    CDXUTListBox* Construct(CDXUTDialog* dialog) { return samp::Thiscall<CDXUTListBox*>(0x1008E680, this, dialog); }
    void Destruct();                                                      // 0x1008E740
    void* ScalarDelete(unsigned flags);                                   // 0x10090CE0
    long OnInit();                                                        // 0x1008E730
    void Render(void* device, float elapsed);                             // 0x1008E770
    bool HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM lParam);      // 0x1008A370
    bool HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam);   // 0x1008A550
    int CanHaveFocus();                                                   // 0x1008E710
    void UpdateRects();                                                   // 0x10088570
    long AddItem(const char* text, void* data, uint32_t color) {
        return samp::Thiscall<long>(0x1008A0E0, this, text, data, color);
    }
    void SetItemColumn(int row, int column, const char* text) { samp::Thiscall<void>(0x100886F0, this, row, column, text); }
    void RemoveAllItems() { samp::Thiscall<void>(0x1008C0E0, this); }
    DXUTListBoxItem* GetItem(int index) { return samp::Thiscall<DXUTListBoxItem*>(0x1008A2B0, this, index); }
    int GetSelectedIndex(int previous) { return samp::Thiscall<int>(0x10088760, this, previous); }
    void SelectItem(int index) { samp::Thiscall<void>(0x1008A2E0, this, index); }

    bool IsMultiSelect() const { return m_dwStyle & 1; }
    void NotifySelection() { m_pDialog->CDXUTDialog::SendEvent(EVENT_LISTBOX_SELECTION, true, this); }
    int ItemFromY(int y) const { return m_nTextHeight ? m_ScrollBar.m_nPosition + (y - m_rcText.top) / m_nTextHeight : -1; }

    // Implementations of the methods above that are called through their original addresses.
    void SetItemColumnImpl(int row, int column, const char* text);
    int GetSelectedIndexImpl(int previous);
    long AddItemImpl(const char* text, void* data, uint32_t color);
    DXUTListBoxItem* GetItemImpl(int index);
    void SelectItemImpl(int index);
    void RemoveAllItemsImpl();
    CDXUTListBox* ConstructImpl(CDXUTDialog* dialog);
};

// A UTF-16 string laid out with Uniscribe (usp10.dll is loaded at run time).
struct CUniBuffer {
    wchar_t* m_pwszBuffer;                                                // +0x00
    int m_nBufferSize;                                                    // +0x04
    char m_cLeadByte;                                                     // +0x08 SA-MP change: first byte of a double-byte ANSI character
    DXUTFontNode* m_pFontNode;                                            // +0x09
    bool m_bAnalyseRequired;                                              // +0x0D
    void* m_Analysis;                                                     // +0x0E SCRIPT_STRING_ANALYSIS
    bool m_bPassword;                                                     // +0x12 SA-MP change: measure the password mask made of dots

    static void __cdecl Initialize();                                     // 0x1009B8D0
    CUniBuffer* Construct(int size);                                      // 0x1009BA20
    void Destruct();                                                      // 0x1009B2B0
    bool SetBufferSize(int size);                                         // 0x1009B0B0
    long Analyse();                                                       // 0x1009B180
    wchar_t* At(int index);                                               // 0x1009B2E0 operator[]
    bool InsertChar(int index, wchar_t ch);                               // 0x1009B300
    bool InsertCharAnsi(int index, char ch);                              // 0x1009B390
    bool SetCharAnsi(int index, char ch);                                 // 0x1009BA60
    bool RemoveChar(int index);                                           // 0x1009B440
    bool InsertString(int index, const wchar_t* text, int count);         // 0x1009B4A0
    bool SetText(const wchar_t* text);                                    // 0x1009B810
    bool SetTextAnsi(const char* text);                                   // 0x1009B870
    long CPtoX(int cp, BOOL trail, int* x);                               // 0x1009B5E0
    long XtoCP(int x, int* cp, int* trail);                               // 0x1009B620
    void GetPriorItemPos(int cp, int* prior);                             // 0x1009B6B0
    void GetNextItemPos(int cp, int* next);                               // 0x1009B740

    int Length() const { return lstrlenW(m_pwszBuffer); }
};

struct CDXUTEditBox : CDXUTControl {
    CUniBuffer m_Buffer;                                                  // +0x4D
    int m_nBorder;                                                        // +0x60
    int m_nSpacing;                                                       // +0x64
    RECT m_rcText;                                                        // +0x68
    RECT m_rcRender[9];                                                   // +0x78
    double m_dfBlink;                                                     // +0x108
    double m_dfLastBlink;                                                 // +0x110
    bool m_bCaretOn;                                                      // +0x118
    int m_nCaret;                                                         // +0x119
    bool m_bInsertMode;                                                   // +0x11D
    int m_nSelStart;                                                      // +0x11E
    int m_nFirstVisible;                                                  // +0x122
    bool m_bPassword;                                                     // +0x126 SA-MP change: draw dots
    uint32_t m_TextColor;                                                 // +0x127
    uint32_t m_SelTextColor;                                              // +0x12B
    uint32_t m_SelBkColor;                                                // +0x12F
    uint32_t m_CaretColor;                                                // +0x133
    bool m_bMouseDrag;                                                    // +0x137

    CDXUTEditBox* Construct(CDXUTDialog* dialog);                         // 0x1008EB70
    void Destruct();                                                      // 0x1008ECA0
    void* ScalarDelete(unsigned flags);                                   // 0x10090D00
    void Render(void* device, float elapsed);                             // 0x1008ECF0
    bool MsgProc(unsigned msg, WPARAM wParam, LPARAM lParam);             // 0x10088C10
    bool HandleKeyboard(unsigned msg, WPARAM wParam, LPARAM lParam);      // 0x100887E0
    bool HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam);   // 0x10088A50
    int CanHaveFocus();                                                   // 0x1008EC70
    void OnFocusIn();                                                     // 0x10088C00
    void SetTextColor(uint32_t color);                                    // 0x1008EC90
    void UpdateRects();                                                   // 0x10084FA0
    void PlaceCaret(int cp);                                              // 0x10084D60
    void SetText(const char* text, bool selected) { samp::Thiscall<void>(0x10084E70, this, text, selected); }
    char* GetText() { return samp::Thiscall<char*>(0x10084F40, this); }
    void DeleteSelectionText();                                           // 0x10084F50
    void CopyToClipboard();                                               // 0x100850D0
    void PasteFromClipboard();                                            // 0x10085190
    void ResetCaretBlink();                                               // 0x10085B60

    void NotifyChange() { m_pDialog->CDXUTDialog::SendEvent(EVENT_EDITBOX_CHANGE, true, this); }

    // Implementations of the methods above that are called through their original addresses.
    void SetTextImpl(const char* text, bool selected);
    char* GetTextImpl();
};

struct ImeCandList {                 // CDXUTIMEEditBox::s_CandList: the candidate list or the reading string
    wchar_t awszCandidate[10][0x100];     // +0x0000
    CUniBuffer HoriCand;                  // +0x1400 all candidates in one string
    int nFirstSelected;                   // +0x1413
    int nHoriSelectedLen;                 // +0x1417
    uint32_t dwCount;                     // +0x141B
    uint32_t dwSelection;                 // +0x141F
    uint32_t dwPageSize;                  // +0x1423
    int nReadingError;                    // +0x1427
    bool bShowWindow;                     // +0x142B
    RECT rcCandidate;                     // +0x142C
};

struct CDXUTIMEEditBox : CDXUTEditBox {
    uint32_t m_ReadingColor, m_ReadingWinColor, m_ReadingSelColor, m_ReadingSelBkColor;           // +0x138
    uint32_t m_CandidateColor, m_CandidateWinColor, m_CandidateSelColor, m_CandidateSelBkColor;   // +0x148
    uint32_t m_CompColor, m_CompWinColor, m_CompCaretColor;                                       // +0x158
    uint32_t m_CompTargetColor, m_CompTargetBkColor, m_CompTargetNonColor, m_CompTargetNonBkColor;   // +0x164
    uint32_t m_IndicatorImeColor, m_IndicatorEngColor, m_IndicatorBkColor;                        // +0x174
    int m_nIndicatorWidth;                                                // +0x180
    RECT m_rcIndicator;                                                   // +0x184

    CDXUTIMEEditBox* Construct(CDXUTDialog* dialog) { return samp::Thiscall<CDXUTIMEEditBox*>(0x1008F1E0, this, dialog); }
    void Destruct();                                                      // 0x1008F2E0
    void* ScalarDelete(unsigned flags);                                   // 0x10090D20
    void Render(void* device, float elapsed);                             // 0x100900A0
    bool MsgProc(unsigned msg, WPARAM wParam, LPARAM lParam);             // 0x1008B170
    bool HandleMouse(unsigned msg, POINT pt, WPARAM wParam, LPARAM lParam);   // 0x10088F80
    void OnFocusIn();                                                     // 0x10088F20
    void OnFocusOut();                                                    // 0x10085B30
    void UpdateRects();                                                   // 0x10085300
    void RenderCandidateReadingWindow(void* device, float elapsed, bool reading);   // +0x50 0x1008F2F0
    void RenderComposition(void* device, float elapsed);                  // +0x54 0x1008F910
    void RenderIndicator(void* device, float elapsed);                    // +0x58 0x1008FF50
    void TruncateCompString(bool useBackSpace, int newLength);            // 0x10085880
    void SendCompString();                                                // 0x10085990
    void FinalizeString(bool send);                                       // 0x100859E0

    static void __cdecl Initialize();                                     // 0x1008BB30
    static long StaticOnCreateDevice() { return samp::Cdecl<long>(0x100852D0); }
    static bool StaticMsgProc(unsigned msg, WPARAM wParam, LPARAM lParam) {
        return samp::Cdecl<bool>(0x1008C130, msg, wParam, lParam);
    }
    static void EnableImeSystem(bool enable) { samp::Cdecl<void>(0x100857B0, enable); }
    static void __cdecl SendKey(uint8_t key);                             // 0x100852A0
    static bool IsImeActive() { return samp::Cdecl<bool>(0x10085CD0); }   // used by the chat input and by dialogs
    static uint32_t __cdecl GetImeId(unsigned index);                     // 0x10085370
    static void __cdecl CheckInputLocale();                               // 0x100855D0
    static void __cdecl CheckToggleState();                               // 0x100856D0
    static void __cdecl SetupImeApi();                                    // 0x100857C0
    static void __cdecl ResetCompositionString();                         // 0x10085850
    static void __cdecl GetReadingWindowOrientation(uint32_t imeId);      // 0x1008AAE0
    static void __cdecl GetPrivateReadingString();                        // 0x1008AC40

    void OnImeOpenCandidate();
    void OnImeComposition(LPARAM lParam);

    // Implementations of the methods above that are called through their original addresses.
    static long __cdecl StaticOnCreateDeviceImpl();
    static void __cdecl EnableImeSystemImpl(bool enable);
    static bool __cdecl IsImeActiveImpl();
    static bool __cdecl StaticMsgProcImpl(unsigned msg, WPARAM wParam, LPARAM lParam);
    CDXUTIMEEditBox* ConstructImpl(CDXUTDialog* dialog);
};
#pragma pack(pop)
VALIDATE_SIZE(DXUTBlendColor, 0x28);
VALIDATE_SIZE(CDXUTElement, 0x6C);
VALIDATE_SIZE(DXUTElementHolder, 0x74);
VALIDATE_SIZE(DXUTTextureNode, 0x110);
VALIDATE_SIZE(DXUTFontNode, 0x110);
VALIDATE_SIZE(CDXUTDialogResourceManager, 0x24);
VALIDATE_SIZE(CDXUTDialog, 0x1EA);
VALIDATE_OFFSET(CDXUTDialog, m_Controls, 0x15E);
VALIDATE_SIZE(CDXUTControl, 0x4D);
VALIDATE_SIZE(CDXUTStatic, 0x151);
VALIDATE_SIZE(CDXUTButton, 0x152);
VALIDATE_SIZE(CDXUTSlider, 0x87);
VALIDATE_SIZE(CDXUTScrollBar, 0xB2);
VALIDATE_SIZE(DXUTListBoxItem, 0x29E);
VALIDATE_SIZE(CInputLocale, 0x8A);
VALIDATE_SIZE(CDXUTListBox, 0x158);
VALIDATE_SIZE(CUniBuffer, 0x13);
VALIDATE_SIZE(CDXUTEditBox, 0x138);
VALIDATE_SIZE(ImeCandList, 0x143C);
VALIDATE_SIZE(CDXUTIMEEditBox, 0x194);

// D3DXCOLOR(D3DCOLOR)
inline void ToColor(uint32_t argb, float* out) {
    constexpr float f = 1.0f / 255.0f;
    out[0] = f * static_cast<float>(static_cast<uint8_t>(argb >> 16));
    out[1] = f * static_cast<float>(static_cast<uint8_t>(argb >> 8));
    out[2] = f * static_cast<float>(static_cast<uint8_t>(argb));
    out[3] = f * static_cast<float>(static_cast<uint8_t>(argb >> 24));
}

// strsafe.h as inlined into DXUT (StrSafe.cpp)
long __stdcall StringCopyWorkerA(char* dst, size_t cch, const char* src);                     // 0x10077A00
long __stdcall StringVPrintfWorkerA(char* dst, size_t cch, const char* format, va_list args);   // 0x10077A50
long __stdcall StringCchCopyA_(char* dst, size_t cch, const char* src);                       // 0x1007BAD0
long __cdecl StringCchPrintfA_(char* dst, size_t cch, const char* format, ...);               // 0x1007BAF0
long __stdcall StringCopyWorkerW(wchar_t* dst, size_t cch, const wchar_t* src);               // 0x10083E10
long __stdcall StringVPrintfWorkerW(wchar_t* dst, size_t cch, const wchar_t* format, va_list args);   // 0x10083E70
long __cdecl StringCchPrintfW_(wchar_t* dst, size_t cch, const wchar_t* format, ...);         // 0x10086720

// String conversions for the edit box (UniBuffer.cpp). The last two return a static buffer.
void __cdecl AnsiToWide(const char* text, wchar_t* out, int count);       // 0x1009B570
char* __cdecl WideToAnsi(const wchar_t* text);                            // 0x10084ED0
wchar_t* __cdecl PasswordMask(const wchar_t* text);                       // 0x10085210

inline void* DXUTGetGlobalTimer() { return samp::Cdecl<void*>(0x10095CA0); }
inline double DXUTTimerAbsoluteTime(void* timer) { return samp::Thiscall<double>(0x10092FC0, timer); }
inline HWND DXUTGetHWND() { return samp::Cdecl<HWND>(0x1007BD40); }
inline double DXUTGetTime() { return samp::Cdecl<double>(0x1007D2C0); }
inline bool DXUTGetKeyboardFlag() { return samp::Cdecl<bool>(0x1007D370); }
inline long DXUTFindDXSDKMediaFileCch(char* out, int cch, const char* filename) {
    return samp::Cdecl<long>(0x10097120, out, cch, filename);
}
inline CDXUTControl*& ControlFocus() { return samp::Var<CDXUTControl*>(0x101424D0); }   // CDXUTDialog::s_pControlFocus
inline CDXUTControl*& ControlPressed() { return samp::Var<CDXUTControl*>(0x101424D4); }   // CDXUTDialog::s_pControlPressed
inline double& TimeRefresh() { return samp::Var<double>(0x101424C8); }   // CDXUTDialog::s_fTimeRefresh
} // namespace dxut
