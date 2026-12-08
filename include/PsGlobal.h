#pragma once
#include <windows.h>
// The platform state the game keeps a pointer to at 0xca3dc0 (the RenderWare skeleton's psGlobal: window,
// instance, the DirectInput interface and its devices). The copies in other units are still named
// CStruct_ca3dc0; the layout here is what PlatformHelpers.cpp's functions prove.
struct IDirectInput8A;
struct IDirectInputDevice8A;
struct PsGlobal {
    HWND hWnd;                      // +0x0
    HINSTANCE hInstance;            // +0x4
    int field_8;                    // +0x8
    float field_c;                  // +0xc
    float field_10;                 // +0x10
    int field_14;                   // +0x14
    IDirectInput8A* field_18;       // +0x18 the DirectInput interface
    IDirectInputDevice8A* field_1c; // +0x1c mouse
    IDirectInputDevice8A* field_20; // +0x20 pad 0
    IDirectInputDevice8A* field_24; // +0x24 pad 1
};
extern PsGlobal gPlatform;  // 0xd18ae8
extern PsGlobal* gp_ca3dc0; // 0xca3dc0
