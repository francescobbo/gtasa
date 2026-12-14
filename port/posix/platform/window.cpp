// macOS port: windows and the message loop, the part the renderer needs (phase 4 step 4; the rest is phase 5).
// A window is a port::Window; its SDL window is made by librw's GL3 backend when the game starts RenderWare
// on it (RwEngineOpen/RwEngineStart in port/posix/rw/rwapi.cpp). Messages: SDL's quit becomes WM_QUIT.
#include "platform.h"

#include <SDL3/SDL.h>

#include <map>
#include <string>

namespace {
std::map<std::string, WNDPROC> gClasses;  // RegisterClassA: class name -> window procedure
}

namespace port {
Window* WindowFrom(HWND h) { return reinterpret_cast<Window*>(h); }
}  // namespace port

ATOM RegisterClassA(const WNDCLASSA* wc) {
    gClasses[wc->lpszClassName ? wc->lpszClassName : ""] = wc->lpfnWndProc;
    return (ATOM)gClasses.size();
}

HWND CreateWindowExA(DWORD, LPCSTR className, LPCSTR title, DWORD style, int x, int y, int w, int h, HWND, HMENU,
                     HINSTANCE, LPVOID) {
    port::Window* win = new port::Window;
    auto it = gClasses.find(className ? className : "");
    win->proc = it != gClasses.end() ? it->second : nullptr;
    win->title = title ? title : "";
    win->style = style;
    win->x = x == CW_USEDEFAULT ? 0 : x;
    win->y = y == CW_USEDEFAULT ? 0 : y;
    if (w > 0 && w != CW_USEDEFAULT) win->width = w;
    if (h > 0 && h != CW_USEDEFAULT) win->height = h;
    port::InputSetMainWindow(reinterpret_cast<HWND>(win));
    return reinterpret_cast<HWND>(win);
}

BOOL DestroyWindow(HWND h) {
    port::Window* w = port::WindowFrom(h);
    if (!w) return FALSE;
    w->sdl = nullptr;  // librw owns the SDL window and destroys it at RwEngineStop
    delete w;
    return TRUE;
}

BOOL ShowWindow(HWND h, int cmd) {
    port::Window* w = port::WindowFrom(h);
    BOOL was = w && w->visible;
    if (w) {
        w->visible = cmd != SW_HIDE;
        if (w->sdl) (w->visible ? SDL_ShowWindow : SDL_HideWindow)((SDL_Window*)w->sdl);
    }
    return was;
}
BOOL UpdateWindow(HWND) { return TRUE; }
HWND SetFocus(HWND h) { return h; }
BOOL SetForegroundWindow(HWND) { return TRUE; }
BOOL IsIconic(HWND h) {
    port::Window* w = port::WindowFrom(h);
    return w && w->sdl && (SDL_GetWindowFlags((SDL_Window*)w->sdl) & SDL_WINDOW_MINIMIZED) ? TRUE : FALSE;
}
BOOL SetWindowTextA(HWND h, LPCSTR text) {
    port::Window* w = port::WindowFrom(h);
    if (!w) return FALSE;
    w->title = text ? text : "";
    if (w->sdl) SDL_SetWindowTitle((SDL_Window*)w->sdl, w->title.c_str());
    return TRUE;
}

static void ClientSize(port::Window* w, int* cw, int* ch) {
    *cw = w->width;
    *ch = w->height;
    if (w->sdl) SDL_GetWindowSizeInPixels((SDL_Window*)w->sdl, cw, ch);
}
BOOL GetClientRect(HWND h, LPRECT r) {
    port::Window* w = port::WindowFrom(h);
    if (!w || !r) return FALSE;
    int cw, ch;
    ClientSize(w, &cw, &ch);
    *r = RECT{0, 0, cw, ch};
    return TRUE;
}
BOOL GetWindowRect(HWND h, LPRECT r) {
    port::Window* w = port::WindowFrom(h);
    if (!w || !r) return FALSE;
    int cw, ch;
    ClientSize(w, &cw, &ch);
    *r = RECT{w->x, w->y, w->x + cw, w->y + ch};  // no frame: the SDL window's decorations are outside it
    return TRUE;
}
BOOL AdjustWindowRect(LPRECT, DWORD, BOOL) { return TRUE; }  // the client area is the window

int GetSystemMetrics(int index) {
    const SDL_DisplayMode* m = SDL_WasInit(SDL_INIT_VIDEO) ? SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay()) : nullptr;
    switch (index) {
    case SM_CXSCREEN: return m ? m->w : 1920;
    case SM_CYSCREEN: return m ? m->h : 1080;
    default: return 0;
    }
}

HICON LoadIconA(HINSTANCE, LPCSTR) { return nullptr; }
LRESULT DefWindowProcA(HWND, UINT, WPARAM, LPARAM) { return 0; }

// The message loop: SDL's events become messages (input.cpp); PostQuitMessage's WM_QUIT comes first.
static bool gQuitPosted = false;
static int gQuitCode = 0;
void PostQuitMessage(int code) {
    gQuitPosted = true;
    gQuitCode = code;
}
BOOL PeekMessageA(LPMSG msg, HWND, UINT, UINT, UINT remove) {
    port::MovieTick();  // an intro movie draws its frames from here (movie.cpp)
    if (gQuitPosted) {
        *msg = MSG{};
        msg->message = WM_QUIT;
        msg->wParam = (WPARAM)gQuitCode;
        if (remove & PM_REMOVE) gQuitPosted = false;
        return TRUE;
    }
    return port::InputNextMessage(msg, (remove & PM_REMOVE) != 0) ? TRUE : FALSE;
}
BOOL GetMessageA(LPMSG msg, HWND h, UINT lo, UINT hi) {
    while (!PeekMessageA(msg, h, lo, hi, PM_REMOVE)) SDL_Delay(1);
    return msg->message != WM_QUIT;
}
BOOL TranslateMessage(const MSG*) { return FALSE; }  // the game reads WM_KEYDOWN, not WM_CHAR
LRESULT DispatchMessageA(const MSG* msg) {
    port::Window* w = port::WindowFrom(msg->hwnd);
    return w && w->proc ? w->proc(msg->hwnd, msg->message, msg->wParam, msg->lParam) : 0;
}
LRESULT SendMessageA(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    port::Window* w = port::WindowFrom(h);
    return w && w->proc ? w->proc(h, m, wp, lp) : 0;
}
BOOL PostMessageA(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    port::InputPost(h, m, wp, lp);
    return TRUE;
}

// Position and size: the SDL window's when there is one
BOOL SetWindowPos(HWND h, HWND, int x, int y, int cx, int cy, UINT flags) {
    port::Window* w = port::WindowFrom(h);
    if (!w) return FALSE;
    if (!(flags & SWP_NOMOVE)) {
        w->x = x;
        w->y = y;
    }
    if (!(flags & SWP_NOSIZE) && cx > 0 && cy > 0) {
        w->width = cx;
        w->height = cy;
        if (w->sdl) SDL_SetWindowSize((SDL_Window*)w->sdl, cx, cy);
    }
    return TRUE;
}
LONG GetWindowLongA(HWND h, int index) {
    port::Window* w = port::WindowFrom(h);
    return w && index == GWL_STYLE ? (LONG)w->style : 0;
}
LONG SetWindowLongA(HWND h, int index, LONG v) {
    port::Window* w = port::WindowFrom(h);
    if (!w || index != GWL_STYLE) return 0;
    LONG old = (LONG)w->style;
    w->style = (DWORD)v;
    return old;
}
BOOL ClientToScreen(HWND h, LPPOINT p) {
    port::Window* w = port::WindowFrom(h);
    if (!w) return FALSE;
    p->x += w->x;
    p->y += w->y;
    return TRUE;
}
BOOL ScreenToClient(HWND h, LPPOINT p) {
    port::Window* w = port::WindowFrom(h);
    if (!w) return FALSE;
    p->x -= w->x;
    p->y -= w->y;
    return TRUE;
}
BOOL GetWindowPlacement(HWND h, WINDOWPLACEMENT* wp) {
    port::Window* w = port::WindowFrom(h);
    if (!w) return FALSE;
    int cw, ch;
    ClientSize(w, &cw, &ch);
    wp->length = sizeof *wp;
    wp->flags = 0;
    wp->showCmd = w->sdl && (SDL_GetWindowFlags((SDL_Window*)w->sdl) & SDL_WINDOW_MAXIMIZED) ? SW_SHOWMAXIMIZED
                  : w->visible                                                                ? SW_SHOWNORMAL
                                                                                              : SW_HIDE;
    wp->rcNormalPosition = RECT{w->x, w->y, w->x + cw, w->y + ch};
    return TRUE;
}
BOOL SetWindowPlacement(HWND h, const WINDOWPLACEMENT* wp) {
    const RECT& r = wp->rcNormalPosition;
    return SetWindowPos(h, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top, 0);
}

// Timers: the game sets one while inactive (WM_ACTIVATE) and returns 0 for WM_TIMER; none is sent
UINT_PTR SetTimer(HWND, UINT_PTR id, UINT, TIMERPROC) { return id ? id : 1; }
BOOL KillTimer(HWND, UINT_PTR) { return TRUE; }
