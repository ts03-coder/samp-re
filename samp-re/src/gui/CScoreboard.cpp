// CScoreboard: the scoreboard (Tab): list of players (id, nick, score, ping) with the server name on top.
#include "CScoreboard.h"
#include "CChat.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/OrigCrt.h"
#include "../net/CNetGame.h"
#include "../net/CLocalPlayer.h"
#include "../net/Pools.h"
#include "../raknet/BitStream.h"
#include "../raknet/RakClient.h"
#include "../game/CGame.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

using raknet::BitStream;

namespace {
int g_rpcClickPlayer = 23;   // 0x100EA650

inline int& I(void* obj, size_t off) { return *reinterpret_cast<int*>(static_cast<uint8_t*>(obj) + off); }
inline HWND GameWindow() { return *reinterpret_cast<HWND*>(0x00C97C1C); }
inline int ScreenW() { return *reinterpret_cast<int*>(0x00C17044); }
inline int ScreenH() { return *reinterpret_cast<int*>(0x00C17048); }
// _ftol from MSVC 7.1: truncates an x87 value (53 bits).
inline int FtoL(double v) { return static_cast<int>(v); }

inline void SetEnabled(void* c, bool v) { dx::VCall<void, 0x38>(c, v); }
inline void SetVisible(void* c, bool v) { dx::VCall<void, 0x40>(c, v); }
inline void UpdateRects(void* c)        { dx::VCall<void, 0x4C>(c); }
inline void OnInit(void* c)             { dx::VCall<void, 0x04>(c); }
inline void* ListBoxConstruct(void* mem, void* dialog) { return samp::Thiscall<void*>(0x1008E680, mem, dialog); }
inline void RemoveAllItems(void* l) { samp::Thiscall<void>(0x1008C0E0, l); }
inline void AddItem(void* l, const char* text, void* data, uint32_t color) { samp::Thiscall<void>(0x1008A0E0, l, text, data, color); }
inline void SetItemColumn(void* l, int row, int col, const char* text) { samp::Thiscall<void>(0x100886F0, l, row, col, text); }
inline int  GetSelectedIndex(void* l, int prev) { return samp::Thiscall<int>(0x10088760, l, prev); }
inline char* GetItem(void* l, int index) { return samp::Thiscall<char*>(0x1008A2B0, l, index); }
inline void SelectItem(void* l, int index) { samp::Thiscall<void>(0x1008A2E0, l, index); }
inline void OnRender(void* d, float t) { samp::Thiscall<void>(0x100901D0, d, t); }
inline void BlendColorInit(void* c, uint32_t a, uint32_t b, uint32_t h) { samp::Thiscall<void>(0x10085D00, c, a, b, h); }
inline void* Element0Texture(void* control) { return **reinterpret_cast<uint8_t***>(static_cast<uint8_t*>(control) + 0x20) + 0x1C; }

void* Fonts() { return samp::Var<void*>(samp::addr::pFonts); }
SIZE* MeasureText(SIZE* out, const char* text, uint32_t format) { return samp::Thiscall<SIZE*>(0x1006AB40, Fonts(), out, text, format); }
void FontsDrawText(const char* text, RECT r, uint32_t color) {
    samp::Thiscall<void>(0x1006AD70, Fonts(), static_cast<void*>(nullptr), text, r, 0x120u, color, 1);
}

#pragma pack(push, 1)
struct ScoreEntry {
    uint32_t color;      // +0x00
    char     name[0x1D]; // +0x04
    uint32_t id;         // +0x21
    int      score;      // +0x25
    uint32_t ping;       // +0x29
};
#pragma pack(pop)
static_assert(sizeof(ScoreEntry) == 0x2D);
}

// 0x1006E0E0 / 0x1006E110: score and ping of a remote player (id <= 1004).
namespace {
int __fastcall GetScoreImpl(CPlayerPool* pp, void*, uint16_t id) {
    if (id <= MAX_PLAYERS && pp->m_pObject[id]) return pp->m_pObject[id]->m_nScore;
    return 0;
}
int __fastcall GetPingImpl(CPlayerPool* pp, void*, uint16_t id) {
    if (id <= MAX_PLAYERS && pp->m_pObject[id]) return pp->m_pObject[id]->m_nPing;
    return 0;
}
}

// 0x1006E2C0
CScoreboard* CScoreboard::Construct(void* device) {
    m_pDevice = device;
    m_pDialog = nullptr;
    m_pListBox = nullptr;
    m_pUnk3C = nullptr;
    m_nSortMode = 0;
    m_nPlayerCount = 0;
    if (samp::pGame() && ScreenW() > 800) {
        m_fWidth = 800.0f;
        m_fHeight = 600.0f;
    } else {
        m_fWidth = 640.0f;
        m_fHeight = 480.0f;
    }
    m_fHeaderHeight = 60.0f;
    m_fUnk20 = 0.0f;
    m_fColumnId = 0.085f;
    m_fColumnPing = 0.265625f;
    m_fColumnName = 0.4375f;
    Recalc();
    m_bIsToggled = 0;
    return this;
}

// 0x1006E1C0
void CScoreboard::Recalc() {
    RECT r;
    GetClientRect(GameWindow(), &r);
    m_fScale = 1.0f;
    m_fX = static_cast<float>(static_cast<double>(r.right) * 0.5f - static_cast<double>(m_fWidth) * 0.5f);
    m_fY = static_cast<float>(static_cast<double>(r.bottom) * 0.5f - static_cast<double>(m_fHeight) * 0.5f);
}

// 0x1006E340: the list below the header; column widths are fractions of the scoreboard's width.
void CScoreboard::Create(void* dialog) {
    m_pDialog = dialog;
    if (!dialog) return;
    int h = FtoL(m_fHeight);
    I(dialog, 0x11E) = FtoL(m_fWidth);
    I(dialog, 0x122) = h;
    void* mem = samp::crt::New(0x158);
    m_pListBox = mem ? ListBoxConstruct(mem, m_pDialog) : nullptr;
    dx::DialogAddControl(m_pDialog, m_pListBox);
    int top = FtoL(m_fHeaderHeight);
    I(m_pListBox, 8) = 0;
    I(m_pListBox, 0xC) = top;
    UpdateRects(m_pListBox);
    int lh = FtoL(static_cast<double>(m_fHeight) - m_fHeaderHeight);
    I(m_pListBox, 0x10) = FtoL(m_fWidth);
    I(m_pListBox, 0x14) = lh;
    UpdateRects(m_pListBox);
    OnInit(m_pListBox);
    BlendColorInit(Element0Texture(m_pListBox), 0xC8FFFFFF, 0xC8808080, 0);
    I(m_pListBox, 0x4D) = 3;
    I(m_pListBox, 0x51) = FtoL(static_cast<double>(m_fColumnId) * m_fWidth);
    I(m_pListBox, 0x59) = FtoL(static_cast<double>(m_fColumnPing) * m_fWidth);
    I(m_pListBox, 0x55) = FtoL(static_cast<double>(m_fColumnName) * m_fWidth);
    SetEnabled(m_pListBox, false);
    SetVisible(m_pListBox, false);
    Recalc();
}

// 0x1006E4A0: click on a player: RPC ClickPlayer (id, source 0), then closes the scoreboard.
void CScoreboard::ClickPlayer() {
    if (!m_bIsToggled || !m_pDialog) return;
    if (char* item = GetItem(m_pListBox, GetSelectedIndex(m_pListBox, -1))) {
        uint16_t id = static_cast<uint16_t>(std::atol(item));
        BitStream bs;
        bs.Write(id);
        uint8_t source = 0;
        bs.Write(source);
        samp::pNetGame()->m_pRakClient->RPC(&g_rpcClickPlayer, &bs, raknet::HIGH_PRIORITY, raknet::RELIABLE_ORDERED, 0, false);
    }
    if (m_bIsToggled && m_pDialog) {
        *(static_cast<uint8_t*>(m_pDialog) + 0x13) = 0;
        SetEnabled(m_pListBox, false);
        SetVisible(m_pListBox, false);
        samp::pGame()->Unk_1009FFE0(0, 0);
        m_bIsToggled = 0;
    }
}

// 0x1006E5C0: the list: the local player first, then everyone else (no bots); bubble sort.
void CScoreboard::UpdateList() {
    if (!samp::pNetGame() || !samp::pNetGame()->m_pPools->m_pPlayer || !m_bIsToggled || !m_pDialog) return;
    int selected = GetSelectedIndex(m_pListBox, -1);
    dx::CDXUTScrollBar* sb = reinterpret_cast<dx::CDXUTScrollBar*>(static_cast<uint8_t*>(m_pListBox) + 0x5D);
    int scroll = sb->m_nPosition;
    RemoveAllItems(m_pListBox);
    CPlayerPool* pp = samp::pNetGame()->m_pPools->m_pPlayer;
    int remote = pp->GetCount(0);
    uint16_t localId = pp->m_localPlayerId;
    int count = remote + 1;
    auto* list = static_cast<ScoreEntry*>(samp::crt::Calloc(count, sizeof(ScoreEntry)));
    std::strcpy(list[0].name, pp->m_localPlayerName.c_str());
    list[0].color = pp->m_pLocalPlayer->GetColorAsARGB();
    list[0].score = pp->m_nLocalScore;
    list[0].ping = static_cast<uint32_t>(pp->m_nLocalPing);
    list[0].id = pp->m_localPlayerId;
    ScoreEntry* e = &list[1];
    for (uint32_t i = 0; i < MAX_PLAYERS; ++i) {
        uint16_t id = static_cast<uint16_t>(i);
        if (pp->m_bNotEmpty[id] != 1 || id == localId || pp->IsNPC(id)) continue;
        e->ping = static_cast<uint32_t>(GetPingImpl(pp, nullptr, id));
        std::strcpy(e->name, pp->GetPlayerName(id));
        e->score = GetScoreImpl(pp, nullptr, id);
        e->color = pp->GetAt(id)->GetColorAsARGB();
        e->id = i;
        ++e;
    }
    auto swap = [](ScoreEntry& a, ScoreEntry& b) { ScoreEntry t = a; a = b; b = t; };
    if (m_nSortMode == 1) {
        for (int n = remote; n > 0; --n)
            for (int j = 0; j < n; ++j)
                if (std::strcmp(list[j + 1].name, list[j].name) < 0) swap(list[j], list[j + 1]);
    } else if (m_nSortMode == 2) {
        for (int n = remote; n > 0; --n)
            for (int j = 0; j < n; ++j)
                if (list[j].score < list[j + 1].score) swap(list[j], list[j + 1]);
    }
    char buf[0x100];
    for (int i = 0; i < count; ++i) {
        std::sprintf(buf, "%u", list[i].id);
        AddItem(m_pListBox, buf, reinterpret_cast<void*>(static_cast<uintptr_t>(list[i].id)), list[i].color);
        if (GetItem(m_pListBox, i) && list[i].name[0]) {
            SetItemColumn(m_pListBox, i, 0, list[i].name);
            std::sprintf(buf, "%d", list[i].score);
            SetItemColumn(m_pListBox, i, 1, buf);
            std::sprintf(buf, "%u", list[i].ping);
            SetItemColumn(m_pListBox, i, 2, buf);
        }
    }
    SelectItem(m_pListBox, selected < 0 ? -1 : selected);
    samp::crt::Free(list);
    sb->m_nPosition = scroll;
    sb->Cap();
    sb->UpdateThumbRect();
}

// 0x1006E960
void CScoreboard::Draw() {
    if (!m_bIsToggled) return;
    if (CNetGame* ng = samp::pNetGame()) {
        int n = ng->m_pPools->m_pPlayer->GetCount(0) + 1;
        if (n != m_nPlayerCount) {
            m_nPlayerCount = n;
            UpdateList();
        }
        samp::pNetGame()->RequestScoresAndPings();
    }
    if (m_pDialog) {
        int sw = ScreenW(), sh = ScreenH();
        if (sw > 0 && sh > 0) {
            int h = FtoL(m_fHeight);
            int w = FtoL(m_fWidth);
            I(m_pDialog, 0x116) = sw / 2 - w / 2;
            I(m_pDialog, 0x11A) = sh / 2 - h / 2;
        }
        OnRender(m_pDialog, 10.0f);
    }
    int players = 0;
    if (samp::pNetGame() && samp::pNetGame()->m_pPools->m_pPlayer) players = samp::pNetGame()->m_pPools->m_pPlayer->GetCount(0) + 1;
    char text[0x40];
    std::sprintf(text, "Players: %d", players);
    int left = FtoL(static_cast<double>(m_fX) + 5.0f);
    int top = FtoL(static_cast<double>(m_fY) + 5.0f);
    int right = FtoL(static_cast<double>(m_fX) + m_fWidth);
    int bottom = FtoL(static_cast<double>(m_fHeaderHeight) + m_fY);
    FontsDrawText(samp::pNetGame()->m_szHostname, RECT{left, top, right, bottom}, 0xFFBEBEBE);
    SIZE s;
    MeasureText(&s, "Players: 10000", 0);
    int pl = FtoL(static_cast<double>(m_fWidth) - s.cx + m_fX);
    int pr = FtoL(static_cast<double>(m_fX) + m_fWidth);
    FontsDrawText(text, RECT{pl, top, pr, bottom}, 0xFFBEBEBE);

    int x = FtoL(static_cast<double>(m_fScale) * 10.0f + m_fX);
    int x2 = FtoL(static_cast<double>(m_fScale) * 56.0f + m_fX);
    int headerH = FtoL(m_fHeaderHeight);
    int hTop = FtoL(static_cast<double>(headerH - *reinterpret_cast<int*>(static_cast<uint8_t*>(Fonts()) + 0x24) - 3) + m_fY);
    int hBottom = FtoL(static_cast<double>(headerH) + m_fY);
    FontsDrawText("id", RECT{x, hTop, x2, hBottom}, 0xFF95B0D0);
    int d = FtoL(static_cast<double>(m_fColumnId) * m_fWidth);
    x += d; x2 += d;
    FontsDrawText("name", RECT{x, hTop, x2, hBottom}, 0xFF95B0D0);
    d = FtoL(static_cast<double>(m_fColumnName) * m_fWidth);
    x += d; x2 += d;
    FontsDrawText("score", RECT{x, hTop, x2, hBottom}, 0xFF95B0D0);
    d = FtoL(static_cast<double>(m_fColumnPing) * m_fWidth);
    x += d; x2 += d;
    FontsDrawText("ping", RECT{x, hTop, x2, hBottom}, 0xFF95B0D0);
}

// 0x1006EC80: opens the scoreboard.
void CScoreboard::Enable() {
    if (m_bIsToggled || !m_pDialog) return;
    *(static_cast<uint8_t*>(m_pDialog) + 0x13) = 1;
    SetEnabled(m_pListBox, true);
    UpdateRects(m_pListBox);
    SetVisible(m_pListBox, true);
    UpdateList();
    samp::pGame()->Unk_1009FFE0(3, 0);
    m_bIsToggled = 1;
}

void InjectScoreboardHooks() {
    RH_METHOD("CScoreboard::CScoreboard",  0x1006E2C0, &CScoreboard::Construct);
    RH_METHOD("CScoreboard::Recalc",       0x1006E1C0, &CScoreboard::Recalc);
    RH_METHOD("CScoreboard::Create",       0x1006E340, &CScoreboard::Create);
    RH_METHOD("CScoreboard::ClickPlayer",  0x1006E4A0, &CScoreboard::ClickPlayer);
    RH_METHOD("CScoreboard::UpdateList",   0x1006E5C0, &CScoreboard::UpdateList);
    RH_METHOD("CScoreboard::Draw",         0x1006E960, &CScoreboard::Draw);
    RH_METHOD("CScoreboard::Enable",       0x1006EC80, &CScoreboard::Enable);
    RH_FN("CPlayerPool::GetScore",         0x1006E0E0, &GetScoreImpl);
    RH_FN("CPlayerPool::GetPing",          0x1006E110, &GetPingImpl);
}
