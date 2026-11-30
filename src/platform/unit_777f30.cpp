#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

// Unit 0x777f30-0x778130 (split from platform/unit_70a21d.cpp; start: high objmap boundary): input handlers.
typedef int (*InputHandler)(int event, void* param);
int SetInputHandler(int device, InputHandler h); // 0x637310 (platform/unit_637310.cpp)
int KeyboardHandler(int event, void* param);     // 0x777f30
int PadHandler(int event, void* param);          // 0x7780b0
int KeyboardDown_7773a0(int* event);  // (unit_7773a0.cpp)
int KeyboardUp_7779e0(int* event);  // (unit_7773a0.cpp)
int PadDown_777f70(void);  // 0x777f70 (no args read; name from its use only)
int PadUp_778000(void);    // 0x778000 (tail-jumped with the caller's args; name from its use only)

// 0x777f30
int KeyboardHandler(int msg, void* param) {
    if (msg == 0x1c)
        return KeyboardDown_7773a0((int*)param);
    if (msg == 0x1d)
        return KeyboardUp_7779e0((int*)param);
    return 2;
}

// 0x7780b0
int PadHandler(int msg, void* param) {
    if (msg == 0x1f)
        return PadDown_777f70();
    if (msg == 0x20)
        return PadUp_778000();
    return 2;
}

// Event 4: keyboard and pad input handlers.
// 0x7780e0
int InstallInputHandlers() {
    SetInputHandler(0, KeyboardHandler);
    SetInputHandler(2, PadHandler);
    return 1;
}
