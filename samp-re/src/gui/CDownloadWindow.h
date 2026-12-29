#pragma once
#include "../core/Base.h"

namespace dxut {
struct CDXUTDialog;
struct CDXUTListBox;
}

// A growing array of pointers (data, count) that reuses empty slots. Methods 0x1006A260–0x1006A500.
#pragma pack(push, 1)
struct CPtrArray {
    void**   m_pData;   // +0x0 [v] crt::Realloc
    uint32_t m_nCount;  // +0x4 [v]

    // 0x1006A260 ctor, 0x1006A270 GetAt, 0x1006A290 GetSize: never called (inlined), so they aren't here.
    bool     SetSize(uint32_t n);    // 0x1006A2A0 new slots are zeroed
    void     Trim();                 // 0x1006A310 trims empty slots at the end
    void     RemoveAll();            // 0x1006A490
    int      Add(void* p);           // 0x1006A4A0 the first empty slot, or the end
    bool     RemoveAt(uint32_t i);   // 0x1006A500
    void     Destroy();              // 0x1006A850 a copy of RemoveAll (cleanup for the window's ctor)
};

// A row of the download window (crt::Calloc 0x12).
struct DownloadEntry {
    uint32_t m_nRow;     // +0x0 [v] list row
    uint8_t  m_nType;    // +0x4 [v] 1 is a model, anything else a texture
    uint32_t m_nId;      // +0x5 [v] file CRC
    uint8_t  m_nState;   // +0x9 [v] 0 waiting, 1 downloading, 3 error, 4 done
    uint32_t m_nDone;    // +0xA [v] bytes received
    uint32_t m_nTotal;   // +0xE [v]
};

// CDownloadWindow: the "Updating models.." window (0.3.DL model downloads).
// Singleton samp::pDownloadWindow() (0x1026E8A0), ctor 0x1006A860, size 0x260.
// Only CDownloader shows it, and that is dead code in R3-1.
class CDownloadWindow {
public:
    CPtrArray m_entries;            // +0x000 [v] DownloadEntry*
    void*    m_pDevice;             // +0x008 [v]
    int      m_x, m_y;              // +0x00C [v]
    int      m_width, m_height;     // +0x014 [v] 640×300
    int      m_unk1C, m_unk20;      // +0x01C [v] 210, 30 (never read)
    int      m_listHeight;          // +0x024 [v] height without the title
    dxut::CDXUTDialog*  m_pDialog;  // +0x028 [v]
    dxut::CDXUTListBox* m_pListBox; // +0x02C [v]
    int      m_bEnabled;            // +0x030 [v]
    int      m_nColumns;            // +0x034 [v] 3
    char     m_headers[4][0x81];    // +0x038 [v] "Type", "ID", "Progress"
    int      m_columnWidths[4];     // +0x23C [v] 180, 220 (the rest are never set)
    int      m_nCompleted;          // +0x24C [v] finished files
    int      m_nTotal;              // +0x250 [v] total, -1 if unknown
    uint32_t m_lastSpeedTime;       // +0x254 [v] RakNet::GetTime
    uint32_t m_nBytes;              // +0x258 [v] bytes during the current second
    float    m_fSpeed;              // +0x25C [v] KB/s

    CDownloadWindow* Construct(void* device) { return samp::Thiscall<CDownloadWindow*>(0x1006A860, this, device); }
    void Recalc() { samp::Thiscall<void>(0x10069FF0, this); }   // centers it in the game window
    RECT*    GetRect(RECT* r);                  // 0x1006A0D0
    void     Show(int total);                   // 0x1006A100
    void Draw() { samp::Thiscall<void>(0x1006A1A0, this); }
    void Create(dxut::CDXUTDialog* dialog) { samp::Thiscall<void>(0x1006A350, this, dialog); }
    void     Clear();                           // 0x1006A530
    void     UpdateEntry(uint8_t type, uint32_t id, uint8_t state, uint32_t done, uint32_t total,
                         int error, const char* errorText);   // 0x1006A570
    void     Hide();                            // 0x1006A960

    // Implementations of the methods above that are called through their original addresses.
    CDownloadWindow* ConstructImpl(void* device);
    void RecalcImpl();
    void DrawImpl();
    void CreateImpl(dxut::CDXUTDialog* dialog);
};
#pragma pack(pop)
VALIDATE_SIZE(DownloadEntry, 0x12);
VALIDATE_OFFSET(CDownloadWindow, m_bEnabled, 0x30);
VALIDATE_OFFSET(CDownloadWindow, m_headers, 0x38);
VALIDATE_OFFSET(CDownloadWindow, m_columnWidths, 0x23C);
VALIDATE_OFFSET(CDownloadWindow, m_nCompleted, 0x24C);
VALIDATE_SIZE(CDownloadWindow, 0x260);
