// user32, DirectX (D3D9, DirectDraw, DirectSound, DirectInput) and XInput on macOS.
// Phase 5 puts the window, input and sound on SDL3 / OpenAL and phase 4 the renderer on librw; until then those
// calls stop with PORT_UNIMPLEMENTED. Implemented now: what has a plain answer on a Mac (message boxes through
// SDL3, no other game instance, a US keyboard layout, no accessibility toggles to save, no XInput pads).
#include "platform.h"

#include <d3d9.h>
#include <ddraw.h>
#include <dinput.h>
#include <dsound.h>
#include <objbase.h>
#include <wmsdk.h>
#include <Xinput.h>

#include <SDL3/SDL_messagebox.h>

#include <string.h>

// ---- GUIDs and data formats the game references (SDK values; each one is also in gta-sa.exe's data) ----
extern "C" {
extern const IID IID_IUnknown = {0x00000000, 0x0000, 0x0000, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
extern const IID IID_IStream = {0x0000000c, 0x0000, 0x0000, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
extern const IID IID_IPersistFile = {0x0000010b, 0x0000, 0x0000, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
extern const GUID GUID_SysMouse = {0x6f1d2b60, 0xd5a0, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}};
extern const GUID GUID_SysKeyboard = {0x6f1d2b61, 0xd5a0, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}};
extern const GUID GUID_Joystick = {0x6f1d2b70, 0xd5a0, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}};
extern const GUID IID_IDirectInput8A = {0xbf798030, 0x483a, 0x4da2, {0xaa, 0x99, 0x5d, 0x64, 0xed, 0x36, 0x97, 0x00}};
extern const GUID IID_IDirectInput8 = {0xbf798030, 0x483a, 0x4da2, {0xaa, 0x99, 0x5d, 0x64, 0xed, 0x36, 0x97, 0x00}};
extern const GUID IID_IWMProfile = {0x96406bdb, 0x2b2b, 0x11d3, {0xb3, 0x6b, 0x00, 0xc0, 0x4f, 0x61, 0x08, 0xff}};
extern const GUID IID_IWMHeaderInfo3 = {0x15cc68e3, 0x27cc, 0x4ecd, {0xb2, 0x22, 0x3f, 0x5d, 0x02, 0xd8, 0x0b, 0xd5}};
extern const GUID WMMEDIATYPE_Audio = {0x73647561, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};
extern const WCHAR g_wszWMDuration[] = L"Duration";

// DirectInput's predefined formats: only their sizes matter until phase 5 implements SetDataFormat.
extern const DIDATAFORMAT c_dfDIMouse = {24, 16, 2, 16, 0, NULL};     // DIMOUSESTATE
extern const DIDATAFORMAT c_dfDIMouse2 = {24, 16, 2, 20, 0, NULL};    // DIMOUSESTATE2
extern const DIDATAFORMAT c_dfDIKeyboard = {24, 16, 2, 256, 0, NULL};
extern const DIDATAFORMAT c_dfDIJoystick = {24, 16, 1, 80, 0, NULL};  // DIJOYSTATE
extern const DIDATAFORMAT c_dfDIJoystick2 = {24, 16, 1, 272, 0, NULL};  // DIJOYSTATE2
}

#define PHASE5_WINDOW PORT_UNIMPLEMENTED("phase 5: SDL3 window and messages")
#define PHASE5_INPUT PORT_UNIMPLEMENTED("phase 5: SDL3 input")

extern "C" {

// ---- what has an answer now ----
int MessageBoxA(HWND, LPCSTR text, LPCSTR caption, UINT type) {
    SDL_MessageBoxButtonData ok[] = {{SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDOK, "OK"}};
    SDL_MessageBoxButtonData okCancel[] = {{SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDOK, "OK"},
                                           {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDCANCEL, "Cancel"}};
    SDL_MessageBoxButtonData yesNo[] = {{SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDYES, "Yes"},
                                        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDNO, "No"}};
    SDL_MessageBoxData box = {};
    UINT kind = type & 0xf;
    box.flags = (type & 0xf0) == MB_ICONERROR     ? SDL_MESSAGEBOX_ERROR
                : (type & 0xf0) == MB_ICONWARNING ? SDL_MESSAGEBOX_WARNING
                                                  : SDL_MESSAGEBOX_INFORMATION;
    box.title = caption ? caption : "";
    box.message = text ? text : "";
    box.buttons = kind == MB_YESNO ? yesNo : kind == MB_OKCANCEL ? okCancel : ok;
    box.numbuttons = kind == MB_YESNO || kind == MB_OKCANCEL ? 2 : 1;
    int hit = 0;
    if (!SDL_ShowMessageBox(&box, &hit) || hit < 0)
        hit = kind == MB_YESNO ? IDNO : kind == MB_OKCANCEL ? IDCANCEL : IDOK;
    return hit;
}

HWND FindWindowA(LPCSTR, LPCSTR) { return NULL; }  // no other game window exists
HKL GetKeyboardLayout(DWORD) { return (HKL)(uintptr_t)0x04090409; }  // en-US

// Sticky keys, screen saver and power settings: nothing to save or restore on a Mac.
BOOL SystemParametersInfoA(UINT action, UINT, PVOID p, UINT) {
    if (action == SPI_GETSTICKYKEYS && p)
        ((LPSTICKYKEYS)p)->dwFlags = 0;
    return TRUE;
}

DWORD XInputGetState(DWORD, XINPUT_STATE*) { return 1167; }  // ERROR_DEVICE_NOT_CONNECTED
DWORD XInputSetState(DWORD, XINPUT_VIBRATION*) { return 1167; }

// ---- phase 5: input ----
UINT MapVirtualKeyA(UINT, UINT) { PHASE5_INPUT; }
SHORT GetKeyState(int) { PHASE5_INPUT; }
SHORT GetAsyncKeyState(int) { PHASE5_INPUT; }
BOOL GetCursorPos(LPPOINT) { PHASE5_INPUT; }
BOOL SetCursorPos(int, int) { PHASE5_INPUT; }
int ShowCursor(BOOL) { PHASE5_INPUT; }
HCURSOR SetCursor(HCURSOR) { PHASE5_INPUT; }
HCURSOR LoadCursorA(HINSTANCE, LPCSTR) { PHASE5_INPUT; }
BOOL ClipCursor(const RECT*) { PHASE5_INPUT; }
HWND SetCapture(HWND) { PHASE5_INPUT; }
BOOL ReleaseCapture(void) { PHASE5_INPUT; }
HRESULT DirectInput8Create(HINSTANCE, DWORD, REFIID, LPVOID*, LPUNKNOWN) { PHASE5_INPUT; }

// ---- phase 5: window and messages ----
HWND CreateWindowExA(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID) { PHASE5_WINDOW; }
BOOL DestroyWindow(HWND) { PHASE5_WINDOW; }
ATOM RegisterClassA(const WNDCLASSA*) { PHASE5_WINDOW; }
BOOL ShowWindow(HWND, int) { PHASE5_WINDOW; }
BOOL UpdateWindow(HWND) { PHASE5_WINDOW; }
HWND SetFocus(HWND) { PHASE5_WINDOW; }
BOOL SetForegroundWindow(HWND) { PHASE5_WINDOW; }
BOOL SetWindowPos(HWND, HWND, int, int, int, int, UINT) { PHASE5_WINDOW; }
LONG SetWindowLongA(HWND, int, LONG) { PHASE5_WINDOW; }
LONG GetWindowLongA(HWND, int) { PHASE5_WINDOW; }
BOOL GetClientRect(HWND, LPRECT) { PHASE5_WINDOW; }
BOOL GetWindowRect(HWND, LPRECT) { PHASE5_WINDOW; }
BOOL AdjustWindowRect(LPRECT, DWORD, BOOL) { PHASE5_WINDOW; }
BOOL ClientToScreen(HWND, LPPOINT) { PHASE5_WINDOW; }
BOOL ScreenToClient(HWND, LPPOINT) { PHASE5_WINDOW; }
HICON LoadIconA(HINSTANCE, LPCSTR) { PHASE5_WINDOW; }
BOOL PeekMessageA(LPMSG, HWND, UINT, UINT, UINT) { PHASE5_WINDOW; }
BOOL GetMessageA(LPMSG, HWND, UINT, UINT) { PHASE5_WINDOW; }
BOOL TranslateMessage(const MSG*) { PHASE5_WINDOW; }
LRESULT DispatchMessageA(const MSG*) { PHASE5_WINDOW; }
LRESULT DefWindowProcA(HWND, UINT, WPARAM, LPARAM) { PHASE5_WINDOW; }
LRESULT SendMessageA(HWND, UINT, WPARAM, LPARAM) { PHASE5_WINDOW; }
LRESULT SendDlgItemMessageA(HWND, int, UINT, WPARAM, LPARAM) { PHASE5_WINDOW; }
BOOL PostMessageA(HWND, UINT, WPARAM, LPARAM) { PHASE5_WINDOW; }
void PostQuitMessage(int) { PHASE5_WINDOW; }
INT_PTR DialogBoxParamA(HINSTANCE, LPCSTR, HWND, DLGPROC, LPARAM) { PHASE5_WINDOW; }
BOOL EndDialog(HWND, INT_PTR) { PHASE5_WINDOW; }
HWND GetDlgItem(HWND, int) { PHASE5_WINDOW; }
int GetSystemMetrics(int) { PHASE5_WINDOW; }
BOOL IsIconic(HWND) { PHASE5_WINDOW; }
BOOL SetWindowTextA(HWND, LPCSTR) { PHASE5_WINDOW; }
UINT_PTR SetTimer(HWND, UINT_PTR, UINT, TIMERPROC) { PHASE5_WINDOW; }
BOOL KillTimer(HWND, UINT_PTR) { PHASE5_WINDOW; }
BOOL GetWindowPlacement(HWND, WINDOWPLACEMENT*) { PHASE5_WINDOW; }
BOOL SetWindowPlacement(HWND, const WINDOWPLACEMENT*) { PHASE5_WINDOW; }

// ---- phase 4 / 5: graphics and sound devices ----
IDirect3D9* Direct3DCreate9(UINT) { PORT_UNIMPLEMENTED("phase 4: renderer (librw)"); }
HRESULT DirectDrawCreateEx(GUID*, LPVOID*, REFIID, IUnknown*) { PORT_UNIMPLEMENTED("phase 4: renderer (librw)"); }
HRESULT DirectSoundCreate8(LPCGUID, LPDIRECTSOUND8*, IUnknown*) { PORT_UNIMPLEMENTED("phase 5: audio (OpenAL)"); }
HRESULT DirectSoundCreate(LPCGUID, LPDIRECTSOUND*, IUnknown*) { PORT_UNIMPLEMENTED("phase 5: audio (OpenAL)"); }
HRESULT EAXDirectSoundCreate8(LPCGUID, LPDIRECTSOUND8*, IUnknown*) { PORT_UNIMPLEMENTED("phase 5: audio (OpenAL)"); }

}  // extern "C"
