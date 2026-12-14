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
    int fullScreen; // +0x8 name: Android psGlobalType::fullScreen (windowed: GetWindowRect; full screen: WS_POPUP)
    float lastMousePosX; // +0xc name: Android psGlobalType::lastMousePos.x (set from the cursor position)
    float lastMousePosY; // +0x10 name: Android psGlobalType::lastMousePos.y
    int lastRenderTime; // +0x14 name: Android psGlobalType::lastRenderTime (by position only: neighbours agree, no use seen)
    IDirectInput8A* diInterface; // +0x18 name: API, the IDirectInput8 from DirectInput8Create
    IDirectInputDevice8A* diMouse; // +0x1c name: API, the GUID_SysMouse device of CreateDevice
    IDirectInputDevice8A* diJoy1; // +0x20 name: API, the first DI8DEVCLASS_GAMECTRL device (pad 0)
    IDirectInputDevice8A* diJoy2; // +0x24 name: API, the second DI8DEVCLASS_GAMECTRL device (pad 1)
};
extern PsGlobal gPlatform;  // 0xd18ae8
extern PsGlobal* gRsGlobalPs; // 0xca3dc0
