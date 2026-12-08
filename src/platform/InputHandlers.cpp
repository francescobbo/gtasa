#include "Pad.h"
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
#include "Camera.h"
#include "ControllerConfig.h"
#include "DataGlobalsC.h"
#include "MenuMgr.h"

// Unit 0x777f30-0x778130 (split from Entity/Vehicle/VehicleRender.cpp; start: high objmap boundary): input handlers.
typedef int (*InputHandler)(int event, void* param);
int SetInputHandler(int device, InputHandler h); // 0x637310 (app/platform/platform.cpp)
int KeyboardHandler(int event, void* param);     // 0x777f30
int PadHandler(int event, void* param);          // 0x7780b0
int KeyboardDown_7773a0(int* event);             // (Keyboard.cpp)
int KeyboardUp_7779e0(int* event);               // (Keyboard.cpp)
int PadDown_777f70(void);                        // 0x777f70 (no args read; name from its use only)
int PadUp_778000(void);                          // 0x778000 (tail-jumped with the caller's args; name from its use only)

// 0x777f30
int KeyboardHandler(int msg, void* param) {
    if (msg == 0x1c)
        return KeyboardDown_7773a0((int*)param);
    if (msg == 0x1d)
        return KeyboardUp_7779e0((int*)param);
    return 2;
}

// 0x777f70 and 0x778000 take the pad index from eax on entry (*eax is the GetPad argument).
// Both run a 16-slot loop over the pads, thiscall on the global object at 0xbfd4e0.
void __stdcall Draft_53bbc0(int param_1, int param_2); // 0x53bbc0 (stdcall, ret 8: no object)
void __stdcall Draft_53bde0(int param_1, int param_2); // 0x53bde0 (stdcall, ret 8: no object)
extern char gDebugKeyboardPad;            // 0xc007a0: debug pad on the keyboard

// 0x777f70
int PadDown_777f70(void) {
    unsigned int* in;
#ifdef GTA_PORT
    in = nullptr;
    GTA_PORT_TODO("pad index pointer arrives in eax; its setter is not in our source");
#else
    __asm mov in, eax;
#endif
    bool local = false;
    CPad::GetPad((int)*in);
    bool flag;
    if (gDebugKeyboardPad != 0) {
        flag = true;
        local = true;
    } else {
        flag = false;
    }
    gControls.Func_53d7b0(flag);
    for (int i = 1; i < 0x11; i++) {
        int pad = gControls.field_b65[i - 1] == 1 ? i : 0; // button i - 1 is pad i (0xbfe044 + i)
        if (gMenu.field_5c != 0 || local)
            Draft_53bbc0(pad, flag);
        else
            gControls.Func_540360(pad, 3);
    }
    return 1;
}

// 0x778000
int PadUp_778000(void) {
    unsigned int* in;
#ifdef GTA_PORT
    in = nullptr;
    GTA_PORT_TODO("pad index pointer arrives in eax; its setter is not in our source");
#else
    __asm mov in, eax;
#endif
    bool camFlag = false;
    CPad::GetPad((int)*in);
    bool flag;
    if (gDebugKeyboardPad != 0)
        flag = true;
    else
        flag = false;
    unsigned short mode = (unsigned short)gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
    if (mode == 0x11 || mode == 0xf)
        camFlag = true;
    gControls.Func_53d7b0(flag);
    for (int i = 2; i < 0x11; i++) {
        int pad = gControls.field_b65[i - 1] == 0 ? i : 0;
        if (gMenu.field_5c != 0 || flag || camFlag)
            Draft_53bde0(pad, flag);
        else
            gControls.Func_540520(pad, 3);
    }
    return 1;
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
