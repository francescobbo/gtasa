// macOS port: keyboard, mouse and cursor (phase 5). SDL's events become the window messages the game's window
// procedure reads (0x747eb0: WM_KEYDOWN/UP with a VK code and the extended-key bit, WM_MOUSEMOVE, buttons, focus);
// the mouse device is DirectInput 8's (0x77ab60: relative motion and buttons, DIMOUSESTATE2). No joysticks yet:
// DirectInput enumerates none and XInput reports none (user32_dx.cpp).
//
// GTA_AUTOKEYS="wait:8000,enter,wait:1500,enter" (as tools/exe/runtime.c): scripted key presses posted as the same
// messages (lmb / rmb: the mouse buttons); wait:N in ms (the clock starts at the first message poll), a key is held 100 ms, key*N for N ms;
// enter, esc, space, up, down, left, right, single letters a-z.
#include "platform.h"

#include <dinput.h>
#include <SDL3/SDL.h>

#include <deque>
#include <string>
#include <vector>

void PortDebugRequestSave();  // game/debugstart.cpp: F9 (port only), done between frames
void PortDebugRequestPass();  // game/debugstart.cpp: F10 (port only), pass the running mission
void PortDebugRequestTeleport(const char* to);  // game/debugstart.cpp: autokey tp:...
void PortDebugFrame();        // game/debugstart.cpp: GTA_NEWGAME / GTA_LOAD_SLOT / GTA_TELEPORT / the F9 save
namespace {

// ---- SDL scancode -> VK, extended-key bit (lParam bit 24) ----
struct VkEntry {
    UINT vk;
    bool ext;
};
VkEntry VkFromScancode(SDL_Scancode s) {
    if (s >= SDL_SCANCODE_A && s <= SDL_SCANCODE_Z) return {(UINT)('A' + (s - SDL_SCANCODE_A)), false};
    if (s >= SDL_SCANCODE_1 && s <= SDL_SCANCODE_9) return {(UINT)('1' + (s - SDL_SCANCODE_1)), false};
    if (s >= SDL_SCANCODE_F1 && s <= SDL_SCANCODE_F12) return {(UINT)(0x70 + (s - SDL_SCANCODE_F1)), false};
    if (s >= SDL_SCANCODE_KP_1 && s <= SDL_SCANCODE_KP_9) return {(UINT)(0x61 + (s - SDL_SCANCODE_KP_1)), false};
    switch (s) {
    case SDL_SCANCODE_0: return {'0', false};
    case SDL_SCANCODE_RETURN: return {0x0d, false};
    case SDL_SCANCODE_KP_ENTER: return {0x0d, true};
    case SDL_SCANCODE_ESCAPE: return {0x1b, false};
    case SDL_SCANCODE_BACKSPACE: return {0x08, false};
    case SDL_SCANCODE_TAB: return {0x09, false};
    case SDL_SCANCODE_SPACE: return {0x20, false};
    case SDL_SCANCODE_MINUS: return {0xbd, false};         // VK_OEM_MINUS
    case SDL_SCANCODE_EQUALS: return {0xbb, false};        // VK_OEM_PLUS
    case SDL_SCANCODE_LEFTBRACKET: return {0xdb, false};   // VK_OEM_4
    case SDL_SCANCODE_RIGHTBRACKET: return {0xdd, false};  // VK_OEM_6
    case SDL_SCANCODE_BACKSLASH: return {0xdc, false};     // VK_OEM_5
    case SDL_SCANCODE_SEMICOLON: return {0xba, false};     // VK_OEM_1
    case SDL_SCANCODE_APOSTROPHE: return {0xde, false};    // VK_OEM_7
    case SDL_SCANCODE_GRAVE: return {0xc0, false};         // VK_OEM_3
    case SDL_SCANCODE_COMMA: return {0xbc, false};         // VK_OEM_COMMA
    case SDL_SCANCODE_PERIOD: return {0xbe, false};        // VK_OEM_PERIOD
    case SDL_SCANCODE_SLASH: return {0xbf, false};         // VK_OEM_2
    case SDL_SCANCODE_CAPSLOCK: return {0x14, false};
    case SDL_SCANCODE_PRINTSCREEN: return {0x2c, true};
    case SDL_SCANCODE_SCROLLLOCK: return {0x91, false};
    case SDL_SCANCODE_PAUSE: return {0x13, false};
    case SDL_SCANCODE_INSERT: return {0x2d, true};
    case SDL_SCANCODE_HOME: return {0x24, true};
    case SDL_SCANCODE_PAGEUP: return {0x21, true};
    case SDL_SCANCODE_DELETE: return {0x2e, true};
    case SDL_SCANCODE_END: return {0x23, true};
    case SDL_SCANCODE_PAGEDOWN: return {0x22, true};
    case SDL_SCANCODE_RIGHT: return {0x27, true};
    case SDL_SCANCODE_LEFT: return {0x25, true};
    case SDL_SCANCODE_DOWN: return {0x28, true};
    case SDL_SCANCODE_UP: return {0x26, true};
    case SDL_SCANCODE_NUMLOCKCLEAR: return {0x90, true};
    case SDL_SCANCODE_KP_DIVIDE: return {0x6f, true};
    case SDL_SCANCODE_KP_MULTIPLY: return {0x6a, false};
    case SDL_SCANCODE_KP_MINUS: return {0x6d, false};
    case SDL_SCANCODE_KP_PLUS: return {0x6b, false};
    case SDL_SCANCODE_KP_0: return {0x60, false};
    case SDL_SCANCODE_KP_PERIOD: return {0x6e, false};
    case SDL_SCANCODE_APPLICATION: return {0x5d, true};
    case SDL_SCANCODE_LCTRL: return {0x11, false};   // VK_CONTROL; GetKeyState tells left from right
    case SDL_SCANCODE_RCTRL: return {0x11, true};
    case SDL_SCANCODE_LSHIFT: return {0x10, false};  // VK_SHIFT
    case SDL_SCANCODE_RSHIFT: return {0x10, false};
    case SDL_SCANCODE_LALT: return {0x12, false};    // VK_MENU
    case SDL_SCANCODE_RALT: return {0x12, true};
    case SDL_SCANCODE_LGUI: return {0x5b, true};
    case SDL_SCANCODE_RGUI: return {0x5c, true};
    default: return {0, false};
    }
}

// VK -> SDL scancode for GetKeyState (the left/right and generic modifier VKs included)
bool VkDown(int vk, const bool* ks) {
    switch (vk) {
    case 0x10: return ks[SDL_SCANCODE_LSHIFT] || ks[SDL_SCANCODE_RSHIFT];
    case 0x11: return ks[SDL_SCANCODE_LCTRL] || ks[SDL_SCANCODE_RCTRL];
    case 0x12: return ks[SDL_SCANCODE_LALT] || ks[SDL_SCANCODE_RALT];
    case 0xa0: return ks[SDL_SCANCODE_LSHIFT];
    case 0xa1: return ks[SDL_SCANCODE_RSHIFT];
    case 0xa2: return ks[SDL_SCANCODE_LCTRL];
    case 0xa3: return ks[SDL_SCANCODE_RCTRL];
    case 0xa4: return ks[SDL_SCANCODE_LALT];
    case 0xa5: return ks[SDL_SCANCODE_RALT];
    }
    for (int s = 0; s < SDL_SCANCODE_COUNT; s++)
        if (ks[s] && VkFromScancode((SDL_Scancode)s).vk == (UINT)vk) return true;
    return false;
}

// ---- state ----
std::deque<MSG> gQueue;
HWND gMainWindow;  // the first window created: the game has one
std::vector<bool> gAutoDown(256);  // keys an autokeys press holds
extern "C" void PortToggleFullscreen();  // rw/rwapi.cpp: Cmd/Alt+Enter
float gMouseDx, gMouseDy, gWheel;
bool gResized;  // the window's pixel size changed: PortWindowResized at the next message poll
BYTE gMouseButtons[8];
bool gMouseAcquired;
POINT gCursor;
int gCursorCount;  // ShowCursor's display counter

// The game wants the mouse held in the window (in play: the mouse turns the camera) or free (in the menus: the
// game draws its own cursor from the motion, and the player can leave the window by the side).
bool gWantRelative = true;

// Relative mouse mode (hidden cursor held in the window) while the game holds the mouse; not in autokeys runs
void SetRelative(bool on) {
    port::Window* w = gMainWindow ? port::WindowFrom(gMainWindow) : nullptr;
    if (!w || !w->sdl || (on && getenv("GTA_AUTOKEYS"))) return;
    SDL_SetWindowRelativeMouseMode((SDL_Window*)w->sdl, on);
}

void Post(UINT msg, WPARAM w, LPARAM l) {
    MSG m = {};
    m.hwnd = gMainWindow;
    m.message = msg;
    m.wParam = w;
    m.lParam = l;
    m.time = (DWORD)SDL_GetTicks();
    gQueue.push_back(m);
}

LPARAM KeyLParam(UINT vk, bool ext, bool up, bool repeat) {
    LPARAM l = 1 | (LPARAM)(MapVirtualKeyA(vk, 0) & 0xff) << 16 | (ext ? 1 << 24 : 0);
    if (up) l |= (LPARAM)0xc0000000u;
    else if (repeat) l |= 1 << 30;
    return l;
}

// ---- autokeys ----
struct AutoStep {
    Uint64 at;  // ms after the start
    UINT vk;  // 0: a mouse move of mx pixels
    bool ext, up;
    int mx;
    std::string tp;  // vk == kAutoTeleport: where
};
const UINT kAutoSave = 0x10000;  // not a key: the F9 debug save
const UINT kAutoPass = 0x10001;  // not a key: the F10 mission pass
const UINT kAutoTeleport = 0x10002;  // not a key: tp:x,y,z
const UINT kAutoFullscreen = 0x10003;  // not a key: Cmd/Alt+Enter
const UINT kAutoMouseButton = 0x10010;  // not a key: lmb / rmb (+ the DirectInput button index)
std::vector<AutoStep> gAuto;
size_t gAutoNext;
Uint64 gAutoStart;
bool gAutoParsed;

void ParseAutoKeys() {
    gAutoParsed = true;
    const char* env = getenv("GTA_AUTOKEYS");
    if (!env) return;
    static const struct {
        const char* name;
        UINT vk;
        bool ext;
    } names[] = {{"enter", 0x0d, false}, {"esc", 0x1b, false}, {"space", 0x20, false}, {"up", 0x26, true},
                 {"down", 0x28, true},   {"left", 0x25, true},  {"right", 0x27, true}};
    Uint64 t = 0;
    std::string s = env;
    size_t p = 0;
    while (p <= s.size()) {
        size_t e = s.find(',', p);
        if (e == std::string::npos) e = s.size();
        std::string tok = s.substr(p, e - p);
        p = e + 1;
        if (tok.empty()) continue;
        if (tok.compare(0, 5, "wait:") == 0) {
            t += (Uint64)atoi(tok.c_str() + 5);
            continue;
        }
        if (tok == "save") {  // the F9 debug save (game/debugstart.cpp)
            gAuto.push_back({t, kAutoSave, false, false, 0});
            continue;
        }
        if (tok.compare(0, 3, "tp:") == 0) {  // tp:x,y,z[,area] (game/debugstart.cpp)
            gAuto.push_back({t, kAutoTeleport, false, false, 0, tok.substr(3)});
            continue;
        }
        if (tok == "fs") {  // Cmd/Alt+Enter: fullscreen on or off
            gAuto.push_back({t, kAutoFullscreen, false, false, 0});
            continue;
        }
        if (tok == "pass") {  // the F10 mission pass (game/debugstart.cpp)
            gAuto.push_back({t, kAutoPass, false, false, 0});
            continue;
        }
        if (tok.compare(0, 3, "mx:") == 0) {  // mx:N moves the mouse N pixels right (negative: left)
            gAuto.push_back({t, 0, false, false, atoi(tok.c_str() + 3)});
            continue;
        }
        if (tok == "lmb+" || tok == "lmb-" || tok == "rmb+" || tok == "rmb-") {  // one button down or up, no time passes
            UINT b = kAutoMouseButton + (tok[0] == 'l' ? 0 : 1);
            gAuto.push_back({t, b, false, tok[3] == '-', 0});
            continue;
        }
        int hold = 100;
        size_t star = tok.find('*');
        if (star != std::string::npos) {
            hold = atoi(tok.c_str() + star + 1);
            tok.resize(star);
        }
        UINT vk = 0;
        bool ext = false;
        if (tok == "lmb" || tok == "rmb") vk = kAutoMouseButton + (tok == "lmb" ? 0 : 1);  // lmb*N: the left button held N ms
        for (auto& n : names)
            if (tok == n.name) vk = n.vk, ext = n.ext;
        if (!vk && tok.size() == 1 && tok[0] >= 'a' && tok[0] <= 'z') vk = (UINT)(tok[0] - 'a' + 'A');
        if (!vk) {
            fprintf(stderr, "[port] AUTOKEYS unknown key %s\n", tok.c_str());
            continue;
        }
        gAuto.push_back({t, vk, ext, false, 0});
        t += (Uint64)hold;
        gAuto.push_back({t, vk, ext, true, 0});
    }
}

// a letter key held for holdMs from now, queued with the GTA_AUTOKEYS steps (game/debugstart.cpp's GTA_CAR_TP_KEYS)
void QueueKey(char letter, int holdMs) {
    Uint64 now = SDL_GetTicks();
    if (!gAutoStart) gAutoStart = now;
    UINT vk = (UINT)(letter >= 'a' && letter <= 'z' ? letter - 'a' + 'A' : letter);
    AutoStep down{now - gAutoStart, vk, false, false, 0, {}};
    AutoStep up{now - gAutoStart + (Uint64)holdMs, vk, false, true, 0, {}};
    for (const AutoStep& st : {down, up}) {
        size_t i = gAutoNext;
        while (i < gAuto.size() && gAuto[i].at <= st.at) i++;
        gAuto.insert(gAuto.begin() + i, st);
    }
}

void RunAutoKeys() {
    if (!gAutoParsed) ParseAutoKeys();
    if (gAutoNext >= gAuto.size() || !gMainWindow) return;
    Uint64 now = SDL_GetTicks();
    if (!gAutoStart) gAutoStart = now;
    while (gAutoNext < gAuto.size() && now - gAutoStart >= gAuto[gAutoNext].at) {
        const AutoStep& a = gAuto[gAutoNext++];
        if (a.vk == kAutoSave) {
            fprintf(stderr, "[port] AUTOKEYS save\n");
            PortDebugRequestSave();
            continue;
        }
        if (a.vk == kAutoTeleport) {
            fprintf(stderr, "[port] AUTOKEYS tp:%s\n", a.tp.c_str());
            PortDebugRequestTeleport(a.tp.c_str());
            continue;
        }
        if (a.vk == kAutoFullscreen) {
            fprintf(stderr, "[port] AUTOKEYS fullscreen\n");
            PortToggleFullscreen();
            continue;
        }
        if (a.vk == kAutoPass) {
            fprintf(stderr, "[port] AUTOKEYS pass\n");
            PortDebugRequestPass();
            continue;
        }
        if (!a.vk) {
            fprintf(stderr, "[port] AUTOKEYS mouse %+d\n", a.mx);
            gMouseDx += (float)a.mx;
            continue;
        }
        if (a.vk >= kAutoMouseButton && a.vk < kAutoMouseButton + 8) {
            fprintf(stderr, "[port] AUTOKEYS mouse button %u %s\n", a.vk - kAutoMouseButton, a.up ? "up" : "down");
            gMouseButtons[a.vk - kAutoMouseButton] = a.up ? 0 : 0x80;
            continue;
        }
        fprintf(stderr, "[port] AUTOKEYS vk 0x%x %s\n", a.vk, a.up ? "up" : "down");
        gAutoDown[a.vk & 0xff] = !a.up;
        Post(a.up ? WM_KEYUP : WM_KEYDOWN, a.vk, KeyLParam(a.vk, a.ext, a.up, false));
    }
}

void Pump() {
    if (!SDL_WasInit(SDL_INIT_VIDEO)) return;
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_EVENT_QUIT: Post(WM_CLOSE, 0, 0); break;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP: {
            // Cmd+Enter / Alt+Enter: fullscreen on the desktop's resolution, or back to the window (port only: the
            // game has no windowed mode). The game does not see the key.
            if ((e.key.scancode == SDL_SCANCODE_RETURN || e.key.scancode == SDL_SCANCODE_KP_ENTER) &&
                (e.key.mod & (SDL_KMOD_GUI | SDL_KMOD_ALT))) {
                if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) PortToggleFullscreen();
                break;
            }
            // F9: the debug save into a slot, wherever the player is (port only; game/debugstart.cpp)
            if (e.key.scancode == SDL_SCANCODE_F9) {
                if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) PortDebugRequestSave();
                break;
            }
            if (e.key.scancode == SDL_SCANCODE_F10) {  // F10: pass the running mission (port only)
                if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) PortDebugRequestPass();
                break;
            }
            VkEntry k = VkFromScancode(e.key.scancode);
            if (!k.vk) break;
            bool up = e.type == SDL_EVENT_KEY_UP;
            bool alt = (e.key.mod & SDL_KMOD_ALT) != 0;
            Post(alt ? (up ? WM_SYSKEYUP : WM_SYSKEYDOWN) : (up ? WM_KEYUP : WM_KEYDOWN), k.vk,
                 KeyLParam(k.vk, k.ext, up, e.key.repeat));
            break;
        }
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: gResized = true; break;  // handled between frames
        case SDL_EVENT_MOUSE_MOTION:
            gMouseDx += e.motion.xrel;
            gMouseDy += e.motion.yrel;
            gCursor = {(LONG)e.motion.x, (LONG)e.motion.y};
            Post(WM_MOUSEMOVE, 0, (LPARAM)((WORD)(short)e.motion.x | (DWORD)(WORD)(short)e.motion.y << 16));
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            bool down = e.type == SDL_EVENT_MOUSE_BUTTON_DOWN;
            int b = e.button.button;  // 1 left, 2 middle, 3 right, 4/5 x buttons
            int di = b == 1 ? 0 : b == 3 ? 1 : b == 2 ? 2 : b - 1;
            if (di >= 0 && di < 8) gMouseButtons[di] = down ? 0x80 : 0;
            UINT msg = b == 1 ? (down ? WM_LBUTTONDOWN : WM_LBUTTONUP)
                       : b == 3 ? (down ? WM_RBUTTONDOWN : WM_RBUTTONUP)
                       : b == 2 ? (down ? WM_MBUTTONDOWN : WM_MBUTTONUP) : 0;
            if (msg) Post(msg, 0, (LPARAM)((WORD)(short)e.button.x | (DWORD)(WORD)(short)e.button.y << 16));
            break;
        }
        case SDL_EVENT_MOUSE_WHEEL: gWheel += e.wheel.y * 120.0f; break;  // WHEEL_DELTA a notch
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            Post(WM_ACTIVATEAPP, 1, 0);
            Post(WM_ACTIVATE, WA_ACTIVE, 0);
            Post(WM_SETFOCUS, 0, 0);
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            // GTA_NOPAUSE=1 (port only): the game does not learn that its window lost focus, so it keeps running
            // (the game sleeps while inactive): for scripted test runs while the desktop is in use
            if (static const bool noPause = getenv("GTA_NOPAUSE") && *getenv("GTA_NOPAUSE") == '1'; noPause) break;
            Post(WM_ACTIVATEAPP, 0, 0);
            Post(WM_ACTIVATE, WA_INACTIVE, 0);
            Post(WM_KILLFOCUS, 0, 0);
            break;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED: Post(WM_CLOSE, 0, 0); break;
        default: break;
        }
    }
}

// ---- DirectInput 8: the system mouse only ----
struct Mouse final : IDirectInputDevice8A {
    ULONG refs = 1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** p) override {
        *p = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --refs;
        if (!r) {
            gMouseAcquired = false;
            delete this;
        }
        return r;
    }
    HRESULT STDMETHODCALLTYPE GetCapabilities(LPDIDEVCAPS caps) override {
        caps->dwAxes = 3;
        caps->dwButtons = 5;
        caps->dwPOVs = 0;
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(REFGUID, LPDIPROPHEADER) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetProperty(REFGUID, LPCDIPROPHEADER) override { return DI_OK; }
    // Acquired: relative motion with the cursor hidden and held in the window, as an exclusive DirectInput mouse
    HRESULT STDMETHODCALLTYPE Acquire() override {
        gMouseAcquired = true;
        gMouseDx = gMouseDy = gWheel = 0;
        SetRelative(gWantRelative);
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE Unacquire() override {
        gMouseAcquired = false;
        SetRelative(false);
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE GetDeviceState(DWORD size, LPVOID data) override {
        if (!gMouseAcquired) return DIERR_NOTACQUIRED;
        Pump();
        DIMOUSESTATE2 st = {};
        st.lX = (LONG)gMouseDx;
        st.lY = (LONG)gMouseDy;
        st.lZ = (LONG)gWheel;
        gMouseDx -= (float)st.lX;  // the fraction stays for the next read
        gMouseDy -= (float)st.lY;
        gWheel -= (float)st.lZ;
        memcpy(st.rgbButtons, gMouseButtons, sizeof st.rgbButtons);
        memcpy(data, &st, size < sizeof st ? size : sizeof st);
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE SetDataFormat(LPCDIDATAFORMAT) override { return DI_OK; }  // c_dfDIMouse2
    HRESULT STDMETHODCALLTYPE SetCooperativeLevel(HWND, DWORD) override { return DI_OK; }
    HRESULT STDMETHODCALLTYPE GetObjectInfo(LPDIDEVICEOBJECTINSTANCEA, DWORD, DWORD) override { return E_FAIL; }
    HRESULT STDMETHODCALLTYPE Poll() override { return DI_OK; }
};

struct DirectInput final : IDirectInput8A {
    ULONG refs = 1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void** p) override {
        *p = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = --refs;
        if (!r) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE CreateDevice(REFGUID guid, IDirectInputDevice8A** dev, LPUNKNOWN) override {
        *dev = nullptr;
        if (memcmp(&guid, &GUID_SysMouse, sizeof(GUID)) != 0) return E_FAIL;  // no joysticks are enumerated
        *dev = new Mouse;
        return DI_OK;
    }
    HRESULT STDMETHODCALLTYPE EnumDevices(DWORD, LPDIENUMDEVICESCALLBACKA, LPVOID, DWORD) override { return DI_OK; }
};

}  // namespace

void PortQueueKey(char letter, int holdMs) { QueueKey(letter, holdMs); }

extern "C" int PortWindowResized();  // rw/rwapi.cpp: device back buffer, then WM_SIZE; 1 if the size changed
int RwEngineGetCurrentVideoMode();  // rw/rwapi.cpp
void Func_779cc0(int mode);  // 0x779cc0 (src/platform/Win32Platform.cpp): the game's video mode change
namespace port {
void InputSetMainWindow(HWND h) {
    if (!gMainWindow) gMainWindow = h;
}
HWND InputMainWindow() { return gMainWindow; }
// The next message for PeekMessageA: SDL's events and the autokeys, in order.
bool InputNextMessage(MSG* msg, bool remove) {
    RunAutoKeys();
    Pump();
    if (gResized) {  // here, between frames, as Windows delivers WM_SIZE: not inside a mouse read mid-frame
        gResized = false;
        // A resize the game did not ask for (Cmd+Enter, the window's controls): after WM_SIZE, the rest of the
        // game's own mode change, with the current mode (RW then changes nothing): the post-effect screen copy
        // (0x7437b0) and the screen size globals follow the camera. Without it the old-size copy stays on screen.
        if (PortWindowResized()) Func_779cc0(RwEngineGetCurrentVideoMode());
    }
    PortDebugFrame();
    if (gQueue.empty()) return false;
    *msg = gQueue.front();
    if (remove) gQueue.pop_front();
    return true;
}
void InputPost(HWND h, UINT msg, WPARAM w, LPARAM l) {
    Post(msg, w, l);
    gQueue.back().hwnd = h;
}
}  // namespace port

extern "C" {

HRESULT DirectInput8Create(HINSTANCE, DWORD, REFIID, LPVOID* out, LPUNKNOWN) {
    *out = static_cast<IDirectInput8A*>(new DirectInput);
    return DI_OK;
}

// bit 15: down (SDL's keyboard state, or a key an autokeys press holds); bit 0 (toggle) is not kept
SHORT GetKeyState(int vk) {
    if (vk == 0x01 || vk == 0x02 || vk == 0x04) {  // mouse buttons
        int di = vk == 0x01 ? 0 : vk == 0x02 ? 1 : 2;
        return gMouseButtons[di] ? (SHORT)0x8000 : 0;
    }
    bool down = vk >= 0 && vk < 256 && gAutoDown[vk];
    if (!down && SDL_WasInit(SDL_INIT_VIDEO)) down = VkDown(vk, SDL_GetKeyboardState(nullptr));
    return down ? (SHORT)0x8000 : 0;
}
SHORT GetAsyncKeyState(int vk) { return GetKeyState(vk); }

// MAPVK_VK_TO_VSC (0): the set-1 scan code of the main keys; MAPVK_VK_TO_CHAR (2): the unshifted character of
// the US layout, letters as capitals (as Windows)
UINT MapVirtualKeyA(UINT code, UINT type) {
    if (type == 2) {
        if ((code >= 'A' && code <= 'Z') || (code >= '0' && code <= '9') || code == ' ') return code;
        switch (code) {
        case 0xba: return ';';
        case 0xbb: return '=';
        case 0xbc: return ',';
        case 0xbd: return '-';
        case 0xbe: return '.';
        case 0xbf: return '/';
        case 0xc0: return '`';
        case 0xdb: return '[';
        case 0xdc: return '\\';
        case 0xdd: return ']';
        case 0xde: return '\'';
        case 0x6a: return '*';
        case 0x6b: return '+';
        case 0x6d: return '-';
        case 0x6e: return '.';
        case 0x6f: return '/';
        }
        return 0;
    }
    if (type == 0) {
        static const char kRow1[] = "QWERTYUIOP", kRow2[] = "ASDFGHJKL", kRow3[] = "ZXCVBNM";
        if (code >= '1' && code <= '9') return 2 + (code - '1');
        if (code == '0') return 0x0b;
        for (int i = 0; kRow1[i]; i++) if (code == (UINT)kRow1[i]) return 0x10 + i;
        for (int i = 0; kRow2[i]; i++) if (code == (UINT)kRow2[i]) return 0x1e + i;
        for (int i = 0; kRow3[i]; i++) if (code == (UINT)kRow3[i]) return 0x2c + i;
        switch (code) {
        case 0x1b: return 0x01;
        case 0x08: return 0x0e;
        case 0x09: return 0x0f;
        case 0x0d: return 0x1c;
        case 0x11: return 0x1d;
        case 0x10: return 0x2a;
        case 0x12: return 0x38;
        case 0x20: return 0x39;
        case 0x26: return 0x48;
        case 0x25: return 0x4b;
        case 0x27: return 0x4d;
        case 0x28: return 0x50;
        }
        if (code >= 0x70 && code <= 0x79) return 0x3b + (code - 0x70);
        return 0;
    }
    return 0;
}

// CPad::UpdateMouse (src/platform/Pad.cpp) tells every frame whether the game holds the mouse (true) or the menu is up
// (false: the pointer moves out of the window at its sides; the motion still reaches the game's cursor).
extern "C" void PortMouseRelative(bool want) {
    if (want == gWantRelative) return;
    gWantRelative = want;
    if (gMouseAcquired) SetRelative(want);
}

// ---- cursor: the game hides it and reads the mouse through DirectInput ----
BOOL GetCursorPos(LPPOINT p) {
    Pump();
    *p = gCursor;
    return TRUE;
}
BOOL SetCursorPos(int x, int y) {
    gCursor = {x, y};
    return TRUE;  // the Mac cursor is not moved: the game sets it only to centre a hidden cursor
}
int ShowCursor(BOOL show) {
    gCursorCount += show ? 1 : -1;
    if (SDL_WasInit(SDL_INIT_VIDEO)) (gCursorCount >= 0 ? SDL_ShowCursor : SDL_HideCursor)();
    return gCursorCount;
}
HCURSOR SetCursor(HCURSOR c) { return c; }
HCURSOR LoadCursorA(HINSTANCE, LPCSTR) { return nullptr; }
BOOL ClipCursor(const RECT*) { return TRUE; }
HWND SetCapture(HWND h) { return h; }
BOOL ReleaseCapture(void) { return TRUE; }

}  // extern "C"

// ---- XInput: SDL gamepads, in the order SDL lists them (user 0 = the first) ----
#include <Xinput.h>
namespace {
SDL_Gamepad* gPads[XUSER_MAX_COUNT];
DWORD gPacket[XUSER_MAX_COUNT];
SDL_Gamepad* Pad(DWORD user) {
    if (user >= XUSER_MAX_COUNT) return nullptr;
    if (!SDL_WasInit(SDL_INIT_GAMEPAD) && !SDL_InitSubSystem(SDL_INIT_GAMEPAD)) return nullptr;
    if (gPads[user] && !SDL_GamepadConnected(gPads[user])) {
        SDL_CloseGamepad(gPads[user]);
        gPads[user] = nullptr;
    }
    if (!gPads[user]) {
        int n = 0;
        SDL_JoystickID* ids = SDL_GetGamepads(&n);
        if (ids && (int)user < n) gPads[user] = SDL_OpenGamepad(ids[user]);
        SDL_free(ids);
    }
    return gPads[user];
}
SHORT Axis(SDL_Gamepad* g, SDL_GamepadAxis a, bool invert) {
    int v = SDL_GetGamepadAxis(g, a);  // -32768..32767, y down
    if (invert) v = -v - 1;            // XInput's y is up
    return (SHORT)(v < -32768 ? -32768 : v > 32767 ? 32767 : v);
}
}  // namespace

extern "C" {
DWORD XInputGetState(DWORD user, XINPUT_STATE* st) {
    SDL_Gamepad* g = Pad(user);
    if (!g) return 1167;  // ERROR_DEVICE_NOT_CONNECTED
    SDL_UpdateGamepads();
    XINPUT_GAMEPAD p = {};
    static const struct {
        SDL_GamepadButton b;
        WORD x;
    } kButtons[] = {{SDL_GAMEPAD_BUTTON_DPAD_UP, XINPUT_GAMEPAD_DPAD_UP},
                    {SDL_GAMEPAD_BUTTON_DPAD_DOWN, XINPUT_GAMEPAD_DPAD_DOWN},
                    {SDL_GAMEPAD_BUTTON_DPAD_LEFT, XINPUT_GAMEPAD_DPAD_LEFT},
                    {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, XINPUT_GAMEPAD_DPAD_RIGHT},
                    {SDL_GAMEPAD_BUTTON_START, XINPUT_GAMEPAD_START},
                    {SDL_GAMEPAD_BUTTON_BACK, XINPUT_GAMEPAD_BACK},
                    {SDL_GAMEPAD_BUTTON_LEFT_STICK, XINPUT_GAMEPAD_LEFT_THUMB},
                    {SDL_GAMEPAD_BUTTON_RIGHT_STICK, XINPUT_GAMEPAD_RIGHT_THUMB},
                    {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, XINPUT_GAMEPAD_LEFT_SHOULDER},
                    {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, XINPUT_GAMEPAD_RIGHT_SHOULDER},
                    {SDL_GAMEPAD_BUTTON_SOUTH, XINPUT_GAMEPAD_A},
                    {SDL_GAMEPAD_BUTTON_EAST, XINPUT_GAMEPAD_B},
                    {SDL_GAMEPAD_BUTTON_WEST, XINPUT_GAMEPAD_X},
                    {SDL_GAMEPAD_BUTTON_NORTH, XINPUT_GAMEPAD_Y}};
    for (auto& k : kButtons)
        if (SDL_GetGamepadButton(g, k.b)) p.wButtons |= k.x;
    p.bLeftTrigger = (BYTE)(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) * 255 / 32767);
    p.bRightTrigger = (BYTE)(SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) * 255 / 32767);
    p.sThumbLX = Axis(g, SDL_GAMEPAD_AXIS_LEFTX, false);
    p.sThumbLY = Axis(g, SDL_GAMEPAD_AXIS_LEFTY, true);
    p.sThumbRX = Axis(g, SDL_GAMEPAD_AXIS_RIGHTX, false);
    p.sThumbRY = Axis(g, SDL_GAMEPAD_AXIS_RIGHTY, true);
    if (memcmp(&p, &st->Gamepad, sizeof p)) gPacket[user]++;
    st->dwPacketNumber = gPacket[user];
    st->Gamepad = p;
    return 0;
}
DWORD XInputSetState(DWORD user, XINPUT_VIBRATION* v) {
    SDL_Gamepad* g = Pad(user);
    if (!g) return 1167;
    SDL_RumbleGamepad(g, v->wLeftMotorSpeed, v->wRightMotorSpeed, 1000);
    return 0;
}
}
