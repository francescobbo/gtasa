// macOS port: windows and the message loop, the part the renderer needs (phase 4 step 4; the rest is phase 5).
// A window is a port::Window; its SDL window is made by librw's GL3 backend when the game starts RenderWare
// on it (RwEngineOpen/RwEngineStart in port/macos/rw/rwapi.cpp). Messages: SDL's quit becomes WM_QUIT.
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

// The message loop: SDL's events. Only quit is a message yet; input and focus come with phase 5.
static bool gQuitPosted = false;
static int gQuitCode = 0;
void PostQuitMessage(int code) {
    gQuitPosted = true;
    gQuitCode = code;
}
BOOL PeekMessageA(LPMSG msg, HWND, UINT, UINT, UINT remove) {
    if (SDL_WasInit(SDL_INIT_VIDEO)) {
        SDL_Event e;
        while (SDL_PollEvent(&e))
            if (e.type == SDL_EVENT_QUIT) gQuitPosted = true;
    }
    if (!gQuitPosted) return FALSE;
    *msg = MSG{};
    msg->message = WM_QUIT;
    msg->wParam = (WPARAM)gQuitCode;
    if (remove & PM_REMOVE) gQuitPosted = false;
    return TRUE;
}
BOOL TranslateMessage(const MSG*) { return FALSE; }
LRESULT DispatchMessageA(const MSG* msg) {
    port::Window* w = port::WindowFrom(msg->hwnd);
    return w && w->proc ? w->proc(msg->hwnd, msg->message, msg->wParam, msg->lParam) : 0;
}
