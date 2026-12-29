// CDownloadWindow: the window for models and textures downloaded from the server ("Updating models..").
// The list has type, CRC and progress; the title shows the file count and speed. In R3-1 only the dead CDownloader shows it.
#include "CDownloadWindow.h"
#include "CChat.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../raknet/RakClient.h"
#include "../dxut/DXUT.h"
#include <cstdio>
#include <cstring>

namespace {
inline HWND GameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }

inline void SetEnabled(void* c, bool v) { dx::VCall<void, 0x38>(c, v); }
inline void SetVisible(void* c, bool v) { dx::VCall<void, 0x40>(c, v); }
inline void UpdateRects(void* c)        { dx::VCall<void, 0x4C>(c); }
inline void OnInit(void* c)             { dx::VCall<void, 0x04>(c); }
inline dxut::CDXUTListBox* ListBoxConstruct(void* mem, dxut::CDXUTDialog* dialog) { return static_cast<dxut::CDXUTListBox*>(mem)->Construct(dialog); }
inline dxut::DXUTBlendColor* Element0Texture(dxut::CDXUTControl* control) { return &control->m_Elements.m_pData[0]->TextureColor; }

CFonts* Fonts() { return samp::Var<CFonts*>(samp::addr::pFonts); }
SIZE* MeasureText(SIZE* out, const char* text, uint32_t format) { return Fonts()->MeasureSmallText(out, text, format); }
SIZE* MeasureCaption(SIZE* out, const char* text, uint32_t format) { return Fonts()->MeasureText(out, text, format); }
void FontsDrawText(const char* text, RECT r, uint32_t color) {
    Fonts()->RenderSmallText(nullptr, text, r, 0x120u, color, 1);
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
CDownloadWindow* CDownloadWindow::ConstructImpl(void* device) {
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
void CDownloadWindow::RecalcImpl() {
    m_pDialog->m_width = m_width;
    m_pDialog->m_height = m_height;
    RECT r;
    GetClientRect(GameWindow(), &r);
    int x = r.right / 2 - m_width / 2;
    int y = r.bottom / 2 - m_height / 2;
    m_x = x;
    m_y = y;
    m_pDialog->m_x = x;
    m_pDialog->m_y = y;
    m_listHeight = m_height - m_pDialog->m_nCaptionHeight;
    SIZE s;
    MeasureText(&s, "Y", 0);
    m_pListBox->m_x = 2;
    m_pListBox->m_y = s.cy + 2;
    UpdateRects(m_pListBox);
    m_pListBox->m_height = m_listHeight - s.cy - 4;
    m_pListBox->m_width = m_width - 4;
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
    std::strcpy(m_pDialog->m_szCaption, "Updating models..");
    m_pDialog->m_bCaption = true;
    m_pDialog->m_nCaptionHeight = s.cy + 4;
    m_pDialog->m_bKeyboardInput = false;
    m_pDialog->m_bMouseInput = false;
    m_pDialog->m_bVisible = true;
    if (m_pListBox) {
        SetVisible(m_pListBox, true);
        SetEnabled(m_pListBox, true);
    }
    Recalc();
    m_bEnabled = 1;
}

// 0x1006A1A0: the dialog and column headers.
void CDownloadWindow::DrawImpl() {
    if (!m_bEnabled) return;
    if (m_pDialog) m_pDialog->OnRender(10.0f);
    RECT r;
    GetRect(&r);
    int top = r.top + m_pDialog->m_nCaptionHeight + 3;
    int left = r.left + 16;
    for (int i = 0; i < m_nColumns; ++i) {
        FontsDrawText(m_headers[i], RECT{left, top, r.right, r.bottom}, 0xFFA9C4E4);
        left += m_columnWidths[i];
    }
}

// 0x1006A350
void CDownloadWindow::CreateImpl(dxut::CDXUTDialog* dialog) {
    m_pDialog = dialog;
    if (!dialog) return;
    void* mem = samp::crt::New(sizeof(dxut::CDXUTListBox));
    m_pListBox = mem ? ListBoxConstruct(mem, m_pDialog) : nullptr;
    dx::DialogAddControl(m_pDialog, m_pListBox);
    m_pListBox->m_x = 2;
    m_pListBox->m_y = 2;
    UpdateRects(m_pListBox);
    m_pListBox->m_height = m_height - 0x23;
    m_pListBox->m_width = m_width - 4;
    UpdateRects(m_pListBox);
    OnInit(m_pListBox);
    Element0Texture(m_pListBox)->Init(0xC8FFFFFF, 0xC8808080, 0);
    SetEnabled(m_pListBox, false);
    SetVisible(m_pListBox, false);
    m_pListBox->m_nColumns = 2;
    m_pListBox->m_ColumnWidth[0] = m_columnWidths[0];
    m_pListBox->m_ColumnWidth[1] = m_columnWidths[1];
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
    m_pListBox->RemoveAllItems();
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
        m_pListBox->AddItem(text, reinterpret_cast<void*>(-1), 0xFFFFFFFF);
        e->m_nRow = m_entries.m_nCount;
        m_entries.Add(e);
        std::snprintf(text, sizeof(text), "0x%X", id);
        m_pListBox->SetItemColumn(e->m_nRow, 0, text);
        m_pListBox->SelectItem(e->m_nRow);
        m_pListBox->GetItem(e->m_nRow)->bNoHighlight = true;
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
    m_pListBox->SetItemColumn(e->m_nRow, 1, text);

    if (m_nTotal > 0) {
        std::snprintf(caption, sizeof(caption), "Updating models.. [%d/%d] (%.2f KB/s)", m_nCompleted, m_nTotal,
                      static_cast<double>(m_fSpeed));
        std::strcpy(m_pDialog->m_szCaption, caption);
    }
}

// 0x1006A960
void CDownloadWindow::Hide() {
    m_pDialog->m_bVisible = false;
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
    RH_METHOD("CDownloadWindow::CDownloadWindow", 0x1006A860, &CDownloadWindow::ConstructImpl);
    RH_METHOD("CDownloadWindow::Recalc",         0x10069FF0, &CDownloadWindow::RecalcImpl);
    RH_METHOD("CDownloadWindow::GetRect",        0x1006A0D0, &CDownloadWindow::GetRect);
    RH_METHOD("CDownloadWindow::Show",           0x1006A100, &CDownloadWindow::Show);
    RH_METHOD("CDownloadWindow::Draw",           0x1006A1A0, &CDownloadWindow::DrawImpl);
    RH_METHOD("CDownloadWindow::Create",         0x1006A350, &CDownloadWindow::CreateImpl);
    RH_METHOD("CDownloadWindow::Clear",          0x1006A530, &CDownloadWindow::Clear);
    RH_METHOD("CDownloadWindow::UpdateEntry",    0x1006A570, &CDownloadWindow::UpdateEntry);
    RH_METHOD("CDownloadWindow::Hide",           0x1006A960, &CDownloadWindow::Hide);
}
