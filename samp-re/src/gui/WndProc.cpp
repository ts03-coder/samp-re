// samp's window procedure on top of GTA's (0x10060EE0) and everything around it (samp.dll 0x10060B50–0x10061C00):
// passes messages to the DXUT dialogs/input/scoreboard/editors, handles keys (KeyUp 0x10060BF0: Enter, Esc, PgUp/PgDn,
// arrows, F6–F9; WM_CHAR 0x10060E20: T/`/t opens the input, Esc closes it), scrolls the chat with the wheel,
// switches to windowed mode on Alt+Enter; also installs the procedure and window class and picks screenshot file names.
#include "../game/CGame.h"
#include "../Globals.h"
#include "../core/Hook.h"
#include "../core/Msvc71String.h"
#include "CChat.h"
#include "CDeathWindow.h"
#include "CDialog.h"
#include "CInput.h"
#include "CObjectEdit.h"
#include "CObjectEditPanel.h"
#include "CObjectSelection.h"
#include "CScoreboard.h"
#include <cstdio>
#include <cstring>

namespace {
template <typename T> inline T& G(uintptr_t a) { return *reinterpret_cast<T*>(samp::VA(a)); }
template <typename T> inline T& Abs(uintptr_t a) { return *reinterpret_cast<T*>(a); }
inline CGame* Game() { return samp::pGame(); }
inline CObjectEditPanel* Panel() { return G<CObjectEditPanel*>(0x1026E89C); }
inline dxut::CDXUTDialog* ClassSel() { return G<dxut::CDXUTDialog*>(0x1026E974); }   // class selection panel
inline CObjectEdit* ObjEdit() { return G<CObjectEdit*>(0x1026E8A8); }
inline CObjectSelection* ObjSel() { return G<CObjectSelection*>(0x1026E8AC); }
inline CTextDrawSelection* TdSel() { return G<CTextDrawSelection*>(0x1026E8B0); }
// CDXUTDialog::MsgProc (thiscall hwnd, msg, wParam, lParam).
inline bool DlgMsgProc(void* dlg, HWND w, UINT m, WPARAM wp, LPARAM lp) { return samp::Thiscall<bool>(0x10089770, dlg, w, m, wp, lp); }
}

// 0x10060B50: F7: next mode, 0 -> 2 -> 1 -> 0.
void CChat::ToggleMode() {
    int mode = m_nMode;
    m_bRedraw = 1;
    if (mode == 0) m_nMode = 2;
    else if (mode == 1) m_nMode = 0;
    else if (mode == 2) m_nMode = 1;
}
// 0x10066C40: wheel: scrolls by lines × Windows' "lines per notch".
void CChat::Scroll(int lines) {
    if (!m_nMode || !m_pScrollBar) return;
    UINT n;
    SystemParametersInfoA(SPI_GETWHEELSCROLLLINES, 0, &n, 0);
    samp::Thiscall<void>(0x100880A0, m_pScrollBar, -static_cast<int>(n * lines));   // CDXUTScrollBar::Scroll
}
// 0x10069060: messages for the open input (DXUT's IME handler).
int CInput::MsgProc(UINT msg, WPARAM wp, LPARAM lp) {
    if (!m_bEnabled || !m_pEditBox) return 0;
    return samp::Cdecl<bool>(0x1008C130, msg, wp, lp) ? 1 : 0;   // CDXUTIMEEditBox::StaticMsgProc
}
// 0x10068CD0: size of the input dialog (left/top = 0).
RECT* CInput::GetRect(RECT* r) {
    *r = RECT{0, 0, 0, 0};
    if (m_pDialog) {
        r->right = m_pDialog->m_width;
        r->bottom = m_pDialog->m_height;
    }
    return r;
}
// 0x1006ED80: IME messages (this is unused).
int CDialog::MsgProc(UINT msg, WPARAM wp, LPARAM lp) { return samp::Cdecl<bool>(0x1008C130, msg, wp, lp) ? 1 : 0; }
// 0x1006EDA0: there is an edit box and it takes the input.
bool CDialog::Unk_1006EDA0() { return m_pEditBox ? samp::Thiscall<bool>(0x10085CD0, this) : false; }
// 0x1006E220: scoreboard rectangle (float x, y, w, h -> int).
void CScoreboard::GetRect(RECT* r) {
    int x = static_cast<int>(m_fX);
    r->left = x;
    r->right = static_cast<int>(m_fWidth) + x;
    int y = static_cast<int>(m_fY);
    r->top = y;
    r->bottom = static_cast<int>(m_fHeight) + y;
}

namespace wnd {
struct RwVideoMode {
    int width, height, depth;   // +0x00
    int refreshRate;            // +0x0C
    int flags;                  // +0x10 rwVIDEOMODEEXCLUSIVE: full screen
};
// 0x10060BA0: Alt+Enter: flips the "windowed" flag of the current RW video mode and sets the mode again.
void __cdecl ToggleWindowed() {
    int mode = Abs<int>(0xC97C18);
    RwVideoMode* entry = &Abs<RwVideoMode*>(0xC97C48)[mode];
    entry->flags = !entry->flags;
    Abs<int>(0xC97C18) = -1;
    reinterpret_cast<void(__cdecl*)(int)>(0x745C70)(mode);   // GTA's wrapper of RwEngineSetVideoMode
    Abs<int>(0xC97C18) = mode;
}
// 0x10060BF0 — WM_KEYUP.
int __cdecl OnKeyUp(int vk) {
    switch (vk) {
    case VK_RETURN:
        if (CDialog* d = samp::pDialog())
            if (d->m_bIsActive) d->Close(1);
        return 0;
    case VK_ESCAPE: {
        CInput* in = samp::pInput();
        if (in->m_bEnabled && !in->Unk_100690A0()) samp::pInput()->Close();
        return 0;
    }
    case VK_PRIOR:
    case VK_NEXT:
        if (samp::pNetGame() && samp::pChat() && !samp::pInput()->Unk_100690A0()) {
            if (vk == VK_PRIOR) samp::pChat()->PageUp();
            else samp::pChat()->PageDown();
        }
        return 0;
    case VK_UP:
    case VK_DOWN: {
        CInput* in = samp::pInput();
        if (in->m_bEnabled && !in->Unk_100690A0()) {
            if (vk == VK_UP) samp::pInput()->HistoryUp();
            else samp::pInput()->HistoryDown();
        }
        return 0;
    }
    case VK_SUBTRACT:
        if (G<int>(0x1026DD30)) samp::Cdecl<void>(0x10068410, reinterpret_cast<const char*>(samp::VA(0x100E59C9)));   // Cmd::rs("")
        return 0;
    case VK_F6:
        if (!samp::pInput()->m_bEnabled) samp::pInput()->Open();
        else samp::pInput()->Close();
        return 0;
    case VK_F7: samp::Thiscall<void>(0x10060B50, samp::pChat()); return 0;   // CChat::ToggleMode
    case VK_F8: G<int>(0x1012DD3C) = 1; return 0;                              // screenshot on the next frame
    case VK_F9: {
        CDeathWindow* dw = samp::pDeathWindow();
        dw->m_bEnabled = !dw->m_bEnabled;
        return 0;
    }
    default: return 0;
    }
}
// 0x10060E20: WM_CHAR: Esc closes the input/scoreboard/dialog; 'T', '`', 't' open the input.
int __cdecl OnChar(int ch) {
    CInput* in = samp::pInput();
    if (in && in->m_bEnabled) {
        if (ch != 0x1B) return 0;
        in->Close();
        return 1;
    }
    CScoreboard* sb = samp::pScoreboard();
    if (sb && sb->m_bIsToggled) {
        if (ch != 0x1B) return 0;
        samp::Thiscall<void>(0x1006E270, sb, 1);   // CScoreboard::Close
        return 1;
    }
    CDialog* dlg = samp::pDialog();
    if (dlg && dlg->m_bIsActive) {
        if (ch != 0x1B) return 0;
        dlg->Close(0);
        return 1;
    }
    if ((ch == 'T' || ch == '`' || ch == 't') && in && (!dlg || !dlg->m_bIsActive) && !Game()->Unk_100A0210()) {
        samp::pInput()->Open();
        return 1;
    }
    return 0;
}

// 0x10060EE0: WndProc. samp's open windows get the message first; if one of them takes it, GTA never sees it.
LRESULT __stdcall WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (G<uint32_t>(0x1026E918) > 10) return 0;
    if (msg == WM_ACTIVATEAPP && wp == 1 && Game() && G<void*>(0x1026E888) && !Game()->Unk_100A0210() &&
        !Game()->m_nCursorMode) {
        void* dev = G<void*>(0x1026E888);
        (*reinterpret_cast<long(__stdcall***)(void*, BOOL)>(dev))[0x30 / 4](dev, FALSE);   // IDirect3DDevice9::ShowCursor
    }
    if (CInput* in = samp::pInput()) samp::Thiscall<int>(0x10069060, in, msg, wp, lp);     // CInput::MsgProc
    if (CDialog* d = samp::pDialog()) samp::Thiscall<int>(0x1006ED80, d, msg, wp, lp);     // CDialog::MsgProc
    // Chat input (DXUT dialog 0x1026E96C).
    bool skipScoreboard = false;
    if (G<void*>(0x1026E96C) && samp::pInput() && samp::pInput()->m_bEnabled && !Game()->Unk_100A0210()) {
        if (DlgMsgProc(G<void*>(0x1026E96C), hwnd, msg, wp, lp)) return 0;
        if ((msg == WM_KEYUP || msg == WM_KEYDOWN) && wp == VK_RETURN) return 0;
        if (msg == WM_CHAR && wp == 0xA) return 0;
        skipScoreboard = true;
    }
    // Scoreboard (Tab): DXUT dialog 0x1026E970.
    if (!skipScoreboard && samp::pScoreboard() && G<void*>(0x1026E970)) {
        CScoreboard* sb = samp::pScoreboard();
        if (!Game()->Unk_100A0210() && msg == WM_KEYUP && wp == VK_TAB) {
            if (sb->m_bIsToggled) samp::Thiscall<void>(0x1006E270, sb, 1);   // CScoreboard::Close
            else if (!Panel()->m_bVisible) sb->Enable();
        }
        if (samp::pScoreboard()->m_bIsToggled && !Game()->Unk_100A0210())
            DlgMsgProc(G<void*>(0x1026E970), hwnd, msg, wp, lp);
    }
    // Class selection.
    if (dxut::CDXUTDialog* cs = ClassSel())
        if (cs->m_bVisible && !Game()->Unk_100A0210()) DlgMsgProc(ClassSel(), hwnd, msg, wp, lp);
    // Server dialog (DXUT 0x1026E978); the scoreboard and input have to be closed.
    if (CDialog* d = samp::pDialog()) {
        if (G<void*>(0x1026E978) && d->m_bIsActive && !samp::pScoreboard()->m_bIsToggled && !samp::pInput()->m_bEnabled &&
            !Game()->Unk_100A0210() && DlgMsgProc(G<void*>(0x1026E978), hwnd, msg, wp, lp)) {
            if (msg == WM_CHAR && wp == 0x1B && !samp::Thiscall<bool>(0x1006EDA0, samp::pDialog()))   // CDialog::Unk_1006EDA0
                samp::pDialog()->Close(0);
            return 0;
        }
    }
    // Object editor, object selection, textdraw selection: mouse and Esc.
    if (CObjectEdit* oe = ObjEdit()) {
        if (oe->OnMouseMessage(msg, wp, lp)) return 0;
        if (ObjEdit()->m_bEnabled && msg == WM_CHAR && wp == 0x1B) {
            ObjEdit()->Stop(0);
            return 0;
        }
    }
    if (CObjectSelection* os = ObjSel()) {
        if (os->OnMouseMessage(msg, wp, lp)) return 0;
        if (ObjSel()->m_bEnabled && msg == WM_CHAR && wp == 0x1B) {
            ObjSel()->Enable(0);
            return 0;
        }
    }
    if (CTextDrawSelection* ts = TdSel()) {
        if (ts->OnMouseMessage(msg, wp, lp)) return 0;
        if (TdSel()->m_bEnabled && msg == WM_CHAR && wp == 0x1B) {
            TdSel()->Disable();
            return 0;
        }
    }
    // Transform panel (DXUT 0x1026E97C).
    if (Panel() && G<void*>(0x1026E97C) && Panel()->m_bVisible && !samp::pScoreboard()->m_bIsToggled &&
        !samp::pInput()->m_bEnabled && !Game()->Unk_100A0210() && DlgMsgProc(G<void*>(0x1026E97C), hwnd, msg, wp, lp))
        return 0;

    CInput* in = samp::pInput();
    CScoreboard* sb = samp::pScoreboard();
    switch (msg) {
    case WM_CHAR:
        OnChar(static_cast<int>(wp));
        break;
    case WM_KILLFOCUS:
        if (sb && sb->m_bIsToggled) samp::Thiscall<void>(0x1006E270, sb, 1);
        if ((in = samp::pInput()) && in->m_bEnabled) in->Close();
        if (dxut::CDXUTDialog* cs = ClassSel())
            if (cs->m_bVisible) Game()->Unk_1009FFE0(0, 1);
        Game()->Unk_1009FEC0();
        break;
    case WM_SETCURSOR:
        if (!G<int>(0x1012DD40)) {
            SetCursor(nullptr);
            G<int>(0x1012DD40) = 1;
        }
        return 1;
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE) {
            // Esc closes the samp window instead of opening GTA's menu.
            if (in && in->m_bEnabled) return 0;
            if (sb && sb->m_bIsToggled) return 0;
            if (samp::pDialog() && samp::pDialog()->m_bIsActive) return 0;
            if (Panel() && Panel()->m_bVisible) return 0;
            if (ClassSel() && ClassSel()->m_bVisible) return 0;
            if (ObjEdit() && ObjEdit()->m_bEnabled) return 0;
            if (ObjSel() && ObjSel()->m_bEnabled) return 0;
            if (TdSel() && TdSel()->m_bEnabled) return 0;
        }
        break;
    case WM_KEYUP:
        OnKeyUp(static_cast<int>(wp));
        break;
    case WM_SYSKEYUP:
        if (wp == VK_RETURN) ToggleWindowed();
        break;
    case WM_LBUTTONDOWN: {
        // A click outside the scoreboard/input closes them (when the button is released).
        int x = static_cast<short>(LOWORD(lp)), y = static_cast<short>(HIWORD(lp));
        RECT r;
        if (sb && sb->m_bIsToggled) {
            samp::Thiscall<void>(0x1006E220, sb, &r);   // CScoreboard::GetRect
            if (x < r.left || x > r.right || y < r.top || y > r.bottom) {
                G<int>(0x1012DD48) = 1;
                return 0;
            }
        } else if (in && in->m_bEnabled && !ObjEdit()->m_bEnabled && !ObjSel()->m_bEnabled) {
            samp::Thiscall<RECT*>(0x10068CD0, in, &r);   // CInput::GetRect
            if (x < r.left || x > r.right || y < r.top || y > r.bottom) {
                G<int>(0x1012DD44) = 1;
                return 0;
            }
        }
        break;
    }
    case WM_LBUTTONUP:
        if (G<int>(0x1012DD44)) {
            if (in && in->m_bEnabled) in->Close();
            G<int>(0x1012DD44) = 0;
            return 0;
        }
        if (G<int>(0x1012DD48)) {
            if (sb && sb->m_bIsToggled) samp::Thiscall<void>(0x1006E270, sb, 1);
            G<int>(0x1012DD48) = 0;
            return 0;
        }
        break;
    case WM_MOUSEWHEEL:
        if (in->m_bEnabled && samp::pChat()->m_nMode) {
            samp::Thiscall<void>(0x10066C40, samp::pChat(), static_cast<short>(HIWORD(wp)) / 120);   // CChat::Scroll
            return 0;
        }
        break;
    default: break;
    }
    return CallWindowProcA(G<WNDPROC>(0x1012DD38), hwnd, msg, wp, lp);
}

// 0x10061750: installs samp's WndProc (the previous one is kept in 0x1012DD38).
void __cdecl InstallWndProc() {
    HWND w = Abs<HWND>(0xC97C1C);
    if (!w) return;
    G<LONG>(0x1012DD38) = GetWindowLongA(w, GWL_WNDPROC);
    if (G<LONG>(0x1012DD38) != static_cast<LONG>(samp::VA(0x10060EE0)))
        SetWindowLongA(w, GWL_WNDPROC, static_cast<LONG>(samp::VA(0x10060EE0)));
}
// 0x10061780: GTA window: double clicks, samp's WndProc, "GTA:SA:MP" title.
int __cdecl SetupGameWindow() {
    HWND w = Abs<HWND>(0xC97C1C);
    if (!w) return 0;
    SetClassLongA(w, GCL_STYLE, GetClassLongA(w, GCL_STYLE) | CS_DBLCLKS);
    if (HWND w2 = Abs<HWND>(0xC97C1C)) {
        G<LONG>(0x1012DD38) = GetWindowLongA(w2, GWL_WNDPROC);
        if (G<LONG>(0x1012DD38) != static_cast<LONG>(samp::VA(0x10060EE0)))
            SetWindowLongA(w2, GWL_WNDPROC, static_cast<LONG>(samp::VA(0x10060EE0)));
    }
    SetWindowTextA(w, reinterpret_cast<const char*>(samp::VA(0x100E988C)));
    IsWindowUnicode(w);
    return 1;
}
// 0x10061B00: path of the first free "...\screens\sa-mp-NNN.png" (up to 1000); returns the number.
int __cdecl GetScreenshotPath(msvc71::string* out) {
    const char* dir = samp::Cdecl<const char*>(0x100C4350);   // game::UserFilesDir
    out->assign(dir, std::strlen(dir));
    char name[0x101] = {};
    WIN32_FIND_DATAA fd;
    int i = 0;
    for (;;) {
        msvc71::string fmt;
        samp::Cdecl<msvc71::string*>(0x10061A50, &fmt, out, reinterpret_cast<const char*>(samp::VA(0x100E9898)));   // operator+(string, "\\screens\\sa-mp-%03i.png")
        std::sprintf(name, fmt.c_str(), i);
        if (fmt.capacity >= 16) samp::crt::Delete(fmt._bx.ptr);
        HANDLE h = FindFirstFileA(name, &fd);
        if (h == INVALID_HANDLE_VALUE) break;
        FindClose(h);
        if (++i >= 1000) break;
    }
    out->assign(name, std::strlen(name));
    return i;
}
} // namespace wnd

void InjectWndProcHooks() {
    RH_METHOD("CChat::ToggleMode",          0x10060B50, &CChat::ToggleMode);
    RH_FN("wnd::ToggleWindowed",            0x10060BA0, &wnd::ToggleWindowed);
    RH_FN("wnd::OnKeyUp",                   0x10060BF0, &wnd::OnKeyUp);
    RH_FN("wnd::OnChar",                    0x10060E20, &wnd::OnChar);
    RH_FN("wnd::WndProc",                   0x10060EE0, &wnd::WndProc);
    RH_FN("wnd::InstallWndProc",            0x10061750, &wnd::InstallWndProc);
    RH_FN("wnd::SetupGameWindow",           0x10061780, &wnd::SetupGameWindow);
    RH_FN("wnd::GetScreenshotPath",         0x10061B00, &wnd::GetScreenshotPath);
    RH_METHOD("CChat::Scroll",              0x10066C40, &CChat::Scroll);
    RH_METHOD("CInput::GetRect",            0x10068CD0, &CInput::GetRect);
    RH_METHOD("CInput::MsgProc",            0x10069060, &CInput::MsgProc);
    RH_METHOD("CScoreboard::GetRect",       0x1006E220, &CScoreboard::GetRect);
    RH_METHOD("CDialog::MsgProc",           0x1006ED80, &CDialog::MsgProc);
    RH_METHOD("CDialog::Unk_1006EDA0",      0x1006EDA0, &CDialog::Unk_1006EDA0);
}
