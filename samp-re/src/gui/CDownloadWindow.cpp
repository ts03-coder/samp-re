// CDownloadWindow: the window for models and textures downloaded from the server ("Updating models..").
// The list has type, CRC and progress; the title shows the file count and speed. In R3-1 only the dead CDownloader shows it.
#include "CDownloadWindow.h"
#include "CChat.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../raknet/RakClient.h"
#include <cstdio>
#include <cstring>

namespace {
inline int& I(void* obj, size_t off) { return *reinterpret_cast<int*>(static_cast<uint8_t*>(obj) + off); }
inline uint8_t& B(void* obj, size_t off) { return *(static_cast<uint8_t*>(obj) + off); }
inline char* DialogCaption(void* d) { return static_cast<char*>(d) + 0x16; }
inline HWND GameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }

inline void SetEnabled(void* c, bool v) { dx::VCall<void, 0x38>(c, v); }
inline void SetVisible(void* c, bool v) { dx::VCall<void, 0x40>(c, v); }
inline void UpdateRects(void* c)        { dx::VCall<void, 0x4C>(c); }
inline void OnInit(void* c)             { dx::VCall<void, 0x04>(c); }
inline void* ListBoxConstruct(void* mem, void* dialog) { return samp::Thiscall<void*>(0x1008E680, mem, dialog); }
inline void RemoveAllItems(void* l) { samp::Thiscall<void>(0x1008C0E0, l); }
inline void AddItem(void* l, const char* text, void* data, uint32_t color) { samp::Thiscall<void>(0x1008A0E0, l, text, data, color); }
inline void SetItemColumn(void* l, int row, int col, const char* text) { samp::Thiscall<void>(0x100886F0, l, row, col, text); }
inline uint8_t* GetItem(void* l, int index) { return samp::Thiscall<uint8_t*>(0x1008A2B0, l, index); }
inline void SelectItem(void* l, int index) { samp::Thiscall<void>(0x1008A2E0, l, index); }
inline void OnRender(void* d, float t) { samp::Thiscall<void>(0x100901D0, d, t); }
inline void BlendColorInit(void* c, uint32_t a, uint32_t b, uint32_t h) { samp::Thiscall<void>(0x10085D00, c, a, b, h); }
inline void* Element0Texture(void* control) { return **reinterpret_cast<uint8_t***>(static_cast<uint8_t*>(control) + 0x20) + 0x1C; }

void* Fonts() { return samp::Var<void*>(samp::addr::pFonts); }
SIZE* MeasureText(SIZE* out, const char* text, uint32_t format) { return samp::Thiscall<SIZE*>(0x1006AB40, Fonts(), out, text, format); }
SIZE* MeasureCaption(SIZE* out, const char* text, uint32_t format) { return samp::Thiscall<SIZE*>(0x1006AA90, Fonts(), out, text, format); }
void FontsDrawText(const char* text, RECT r, uint32_t color) {
    samp::Thiscall<void>(0x1006AD70, Fonts(), static_cast<void*>(nullptr), text, r, 0x120u, color, 1);
}
// Unsigned -> double, like fild + the 2^32 correction in the original.
inline double U2D(uint32_t v) { return static_cast<double>(v); }
}

// ---- CPtrArray ----

// 0x1006A2A0
bool CPtrArray::SetSize(uint32_t n) {
    if (n == 0) {
        if (m_pData) {
            samp::crt::Free(m_pData);
            m_pData = nullptr;
        }
        m_nCount = 0;
        return true;
    }
    auto* p = static_cast<void**>(samp::crt::Realloc(m_pData, n * sizeof(void*)));
    if (!p) return false;
    m_pData = p;
    for (uint32_t i = m_nCount; i < n; ++i) m_pData[i] = nullptr;
    m_nCount = n;
    return true;
}

// 0x1006A310
void CPtrArray::Trim() {
    int last = -1;
    for (uint32_t i = 0; i < m_nCount; ++i)
        if (m_pData[i]) last = static_cast<int>(i);
    SetSize(last == -1 ? 0 : static_cast<uint32_t>(last + 1));
}

// 0x1006A490
void CPtrArray::RemoveAll() { SetSize(0); }

// 0x1006A4A0
int CPtrArray::Add(void* p) {
    uint32_t n = m_nCount;
    for (uint32_t i = 0; i < n; ++i) {
        if (!m_pData[i]) {
            m_pData[i] = p;
            return static_cast<int>(i);
        }
    }
    if (!SetSize(n + 1)) return -1;
    m_pData[n] = p;
    return static_cast<int>(n);
}

// 0x1006A500
bool CPtrArray::RemoveAt(uint32_t i) {
    if (i >= m_nCount) return false;
    m_pData[i] = nullptr;
    Trim();
    return true;
}

// 0x1006A850
void CPtrArray::Destroy() { SetSize(0); }

namespace {
// 0x1006A460: finds a row by CRC (a method of the array itself in the original).
__declspec(noinline) int __fastcall FindEntry(CPtrArray* a, void*, uint32_t id) {
    for (uint32_t i = 0; i < a->m_nCount; ++i) {
        auto* e = static_cast<DownloadEntry*>(i < a->m_nCount ? a->m_pData[i] : nullptr);
        if (e->m_nId == id) return static_cast<int>(i);
    }
    return -1;
}
}

// ---- CDownloadWindow ----

// 0x1006A860
CDownloadWindow* CDownloadWindow::Construct(void* device) {
    m_entries.m_pData = nullptr;
    m_entries.m_nCount = 0;
    m_pDevice = device;
    m_pDialog = nullptr;
    m_bEnabled = 0;
    m_width = 640;
    m_height = 300;
    m_unk1C = 210;
    m_unk20 = 30;
    m_nColumns = 3;
    std::memcpy(m_headers[0], "Type", 5);
    std::memcpy(m_headers[1], "ID", 3);
    std::memcpy(m_headers[2], "Progress", 9);
    m_columnWidths[0] = 180;
    m_columnWidths[1] = 220;
    m_nCompleted = 0;
    m_nTotal = -1;
    m_lastSpeedTime = raknet::orig::GetTime();
    m_fSpeed = 0.0f;
    m_nBytes = 0;
    return this;
}

// 0x10069FF0
void CDownloadWindow::Recalc() {
    I(m_pDialog, 0x11E) = m_width;
    I(m_pDialog, 0x122) = m_height;
    RECT r;
    GetClientRect(GameWindow(), &r);
    int x = r.right / 2 - m_width / 2;
    int y = r.bottom / 2 - m_height / 2;
    m_x = x;
    m_y = y;
    I(m_pDialog, 0x116) = x;
    I(m_pDialog, 0x11A) = y;
    m_listHeight = m_height - I(m_pDialog, 0x126);
    SIZE s;
    MeasureText(&s, "Y", 0);
    I(m_pListBox, 8) = 2;
    I(m_pListBox, 0xC) = s.cy + 2;
    UpdateRects(m_pListBox);
    I(m_pListBox, 0x14) = m_listHeight - s.cy - 4;
    I(m_pListBox, 0x10) = m_width - 4;
    UpdateRects(m_pListBox);
}

// 0x1006A0D0
RECT* CDownloadWindow::GetRect(RECT* r) {
    r->left = m_x;
    r->right = m_x + m_width;
    r->top = m_y;
    r->bottom = m_y + m_height;
    return r;
}

// 0x1006A100
void CDownloadWindow::Show(int total) {
    m_nTotal = total;
    SIZE s;
    MeasureCaption(&s, "Y", 0);
    std::strcpy(DialogCaption(m_pDialog), "Updating models..");
    B(m_pDialog, 0x14) = 1;              // title
    I(m_pDialog, 0x126) = s.cy + 4;      // title height
    B(m_pDialog, 1) = 0;
    B(m_pDialog, 2) = 0;
    B(m_pDialog, 0x13) = 1;              // visible
    if (m_pListBox) {
        SetVisible(m_pListBox, true);
        SetEnabled(m_pListBox, true);
    }
    Recalc();
    m_bEnabled = 1;
}

// 0x1006A1A0: the dialog and column headers.
void CDownloadWindow::Draw() {
    if (!m_bEnabled) return;
    if (m_pDialog) OnRender(m_pDialog, 10.0f);
    RECT r;
    GetRect(&r);
    int top = r.top + I(m_pDialog, 0x126) + 3;
    int left = r.left + 16;
    for (int i = 0; i < m_nColumns; ++i) {
        FontsDrawText(m_headers[i], RECT{left, top, r.right, r.bottom}, 0xFFA9C4E4);
        left += m_columnWidths[i];
    }
}

// 0x1006A350
void CDownloadWindow::Create(void* dialog) {
    m_pDialog = dialog;
    if (!dialog) return;
    void* mem = samp::crt::New(0x158);
    m_pListBox = mem ? ListBoxConstruct(mem, m_pDialog) : nullptr;
    dx::DialogAddControl(m_pDialog, m_pListBox);
    I(m_pListBox, 8) = 2;
    I(m_pListBox, 0xC) = 2;
    UpdateRects(m_pListBox);
    I(m_pListBox, 0x14) = m_height - 0x23;
    I(m_pListBox, 0x10) = m_width - 4;
    UpdateRects(m_pListBox);
    OnInit(m_pListBox);
    BlendColorInit(Element0Texture(m_pListBox), 0xC8FFFFFF, 0xC8808080, 0);
    SetEnabled(m_pListBox, false);
    SetVisible(m_pListBox, false);
    I(m_pListBox, 0x4D) = 2;
    I(m_pListBox, 0x51) = m_columnWidths[0];
    I(m_pListBox, 0x55) = m_columnWidths[1];
}

// 0x1006A530
void CDownloadWindow::Clear() {
    int n = static_cast<int>(m_entries.m_nCount);
    for (int i = 0; i < n; ++i) {
        if (static_cast<uint32_t>(i) < m_entries.m_nCount && m_entries.m_pData[i]) {
            samp::crt::Free(m_entries.m_pData[i]);
            m_entries.RemoveAt(i);
        }
    }
    RemoveAllItems(m_pListBox);
}

// 0x1006A570: adds or updates a file's row and recalculates the speed (once a second).
void CDownloadWindow::UpdateEntry(uint8_t type, uint32_t id, uint8_t state, uint32_t done, uint32_t total,
                                  int error, const char* errorText) {
    char text[0x40] = {};   // in the original, for state 2 the column gets an uninitialized buffer
    char caption[0x40];
    DownloadEntry* e;
    uint32_t delta;
    int index = FindEntry(&m_entries, nullptr, id);
    if (index == -1) {
        e = static_cast<DownloadEntry*>(samp::crt::Calloc(1, sizeof(DownloadEntry)));
        e->m_nType = type;
        e->m_nId = id;
        e->m_nState = state;
        e->m_nDone = done;
        e->m_nTotal = total;
        std::snprintf(text, sizeof(text), type == 1 ? "Model" : "Texture");
        AddItem(m_pListBox, text, reinterpret_cast<void*>(-1), 0xFFFFFFFF);
        e->m_nRow = m_entries.m_nCount;
        m_entries.Add(e);
        std::snprintf(text, sizeof(text), "0x%X", id);
        SetItemColumn(m_pListBox, e->m_nRow, 0, text);
        SelectItem(m_pListBox, e->m_nRow);
        GetItem(m_pListBox, e->m_nRow)[0x29D] = 1;
        delta = done;
    } else {
        e = static_cast<DownloadEntry*>(static_cast<uint32_t>(index) < m_entries.m_nCount ? m_entries.m_pData[index] : nullptr);
        delta = done - e->m_nDone;
        e->m_nState = state;
        e->m_nDone = done;
    }
    float percent = 0.0f;
    if (done > 0 && e->m_nTotal > 0)
        percent = static_cast<float>(U2D(done) * 100.0f / U2D(e->m_nTotal));

    m_nBytes += delta;
    if (raknet::orig::GetTime() - m_lastSpeedTime > 1000) {
        m_lastSpeedTime = raknet::orig::GetTime();
        m_fSpeed = 0.0f;
        if (m_nBytes > 0) m_fSpeed = static_cast<float>(U2D(m_nBytes) * 0.0009765625f);
        m_nBytes = 0;
    }

    switch (state) {
    case 0: std::snprintf(text, sizeof(text), "0%%"); break;
    case 1: std::snprintf(text, sizeof(text), "%.0f%%", static_cast<double>(percent)); break;
    case 3:
        if (errorText) std::snprintf(text, sizeof(text), "{CC8888}(%d) %.16s..", error, errorText);
        else std::snprintf(text, sizeof(text), "{CC8888}Error(%d) %d/%d", error, e->m_nDone, e->m_nTotal);
        break;
    case 4:
        ++m_nCompleted;
        std::snprintf(text, sizeof(text), "{77AA77}%.0f%%", static_cast<double>(percent));
        break;
    }
    SetItemColumn(m_pListBox, e->m_nRow, 1, text);

    if (m_nTotal > 0) {
        std::snprintf(caption, sizeof(caption), "Updating models.. [%d/%d] (%.2f KB/s)", m_nCompleted, m_nTotal,
                      static_cast<double>(m_fSpeed));
        std::strcpy(DialogCaption(m_pDialog), caption);
    }
}

// 0x1006A960
void CDownloadWindow::Hide() {
    B(m_pDialog, 0x13) = 0;
    m_bEnabled = 0;
    Clear();
    m_nCompleted = 0;
    m_nTotal = -1;
}

void InjectDownloadWindowHooks() {
    RH_METHOD("CPtrArray::SetSize",              0x1006A2A0, &CPtrArray::SetSize);
    RH_METHOD("CPtrArray::Trim",                 0x1006A310, &CPtrArray::Trim);
    RH_FN("CDownloadWindow::FindEntry",            0x1006A460, &FindEntry);
    RH_METHOD("CPtrArray::RemoveAll",            0x1006A490, &CPtrArray::RemoveAll);
    RH_METHOD("CPtrArray::Add",                  0x1006A4A0, &CPtrArray::Add);
    RH_METHOD("CPtrArray::RemoveAt",             0x1006A500, &CPtrArray::RemoveAt);
    RH_METHOD("CPtrArray::Destroy",              0x1006A850, &CPtrArray::Destroy);
    RH_METHOD("CDownloadWindow::CDownloadWindow", 0x1006A860, &CDownloadWindow::Construct);
    RH_METHOD("CDownloadWindow::Recalc",         0x10069FF0, &CDownloadWindow::Recalc);
    RH_METHOD("CDownloadWindow::GetRect",        0x1006A0D0, &CDownloadWindow::GetRect);
    RH_METHOD("CDownloadWindow::Show",           0x1006A100, &CDownloadWindow::Show);
    RH_METHOD("CDownloadWindow::Draw",           0x1006A1A0, &CDownloadWindow::Draw);
    RH_METHOD("CDownloadWindow::Create",         0x1006A350, &CDownloadWindow::Create);
    RH_METHOD("CDownloadWindow::Clear",          0x1006A530, &CDownloadWindow::Clear);
    RH_METHOD("CDownloadWindow::UpdateEntry",    0x1006A570, &CDownloadWindow::UpdateEntry);
    RH_METHOD("CDownloadWindow::Hide",           0x1006A960, &CDownloadWindow::Hide);
}
