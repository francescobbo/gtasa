// Boundary: unproven: the original calls 0x637990 (Func_637990, the error box) from 0x637c00 (Func_637c00, the views.txt reader in platform.cpp); it is a separate object from platform.cpp (found by inlining trial).
#include <windows.h>
#include "Win32Platform.h"
#include "ErrorMessageBox.h"
#include "platform.h"

// the input handler and its set flag (defined in platform.cpp)
typedef int (*InputHandler)(int event, void* param);
extern InputHandler gKeyboardHandler; // 0xca3dcc


// Input-handler notification 0x1d with a 0x420 payload, then the error box.
// 0x637990
void Func_637990(const char* text) {
    int local = 0x420;
    if (gKeyboardHandlerSet)
        gKeyboardHandler(0x1d, &local);
    ShowErrorMessageBox(text);
}
