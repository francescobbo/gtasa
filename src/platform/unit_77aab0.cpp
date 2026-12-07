// Unit containing 0x77aab0 (boundaries not determined yet; sits before WinMain's unit 0x77c230).
#include <windows.h>
#include "PsGlobal.h"

// Block of globals at 0xca3dac, initialised at 0x637460:
//   +0x0 title "GTA: San Andreas", +0x4 width 640, +0x8 height 480, +0xc 30 (?), +0x10 quit flag,
//   +0x14 pointer to the platform state. Same shape as RenderWare skeleton's global settings
//   (from memory, unverified) – names below are from usage only.
extern const char* gWindowTitle;     // 0xca3dac: lpWindowName of CreateWindowExA (0x7795cc) and FindWindowA
const char* gWindowClassName = "Grand theft auto San Andreas"; // 0x94db28 -> "Grand theft auto San Andreas": lpszClassName of RegisterClassA (0x77ce10)

// Single-instance guard, called first in WinMain: if another copy is running, bring its window to
// the front and return TRUE (WinMain then exits).
// 0x77aab0
BOOL IsAlreadyRunning() {
    CreateEventA(NULL, FALSE, TRUE, gWindowClassName);
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        HWND hWnd = FindWindowA(gWindowClassName, gWindowTitle);
        if (hWnd) {
            SetForegroundWindow(hWnd);
            return TRUE;
        }
        SetForegroundWindow(gp_ca3dc0->hWnd);
        return TRUE;
    }
    return FALSE;
}
