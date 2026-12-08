// Minimal DirectInput 8 surface for the macOS build (method order is ours; the port layer implements it).
#pragma once
#include "windows.h"

#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif
#define DI_OK S_OK
#define DIERR_INPUTLOST ((HRESULT)0x8007001E)
#define DIERR_NOTACQUIRED ((HRESULT)0x8007000C)
#define DISCL_EXCLUSIVE 0x1
#define DISCL_NONEXCLUSIVE 0x2
#define DISCL_FOREGROUND 0x4
#define DISCL_BACKGROUND 0x8
#define DI8DEVCLASS_ALL 0
#define DI8DEVCLASS_DEVICE 1
#define DI8DEVCLASS_POINTER 2
#define DI8DEVCLASS_KEYBOARD 3
#define DI8DEVCLASS_GAMECTRL 4
#define DIEDFL_ALLDEVICES 0x0
#define DIEDFL_ATTACHEDONLY 0x1
#define DIENUM_STOP 0
#define DIENUM_CONTINUE 1
#define DIPH_DEVICE 0
#define DIPH_BYOFFSET 1
#define DIPH_BYID 2
#define DIDFT_AXIS 0x3
#define DIDFT_ABSAXIS 0x2
#define DIDFT_BUTTON 0xC
#define DIDFT_POV 0x10
// DIPROP_* are small integers cast to a GUID reference in the SDK.
#define MAKEDIPROP(prop) (*(const GUID*)(prop))
#define DIPROP_RANGE MAKEDIPROP(4)
#define DIPROP_DEADZONE MAKEDIPROP(5)
#define DIPROP_VIDPID MAKEDIPROP(24)

typedef struct DIPROPHEADER { DWORD dwSize, dwHeaderSize, dwObj, dwHow; } DIPROPHEADER, *LPDIPROPHEADER;
typedef const DIPROPHEADER* LPCDIPROPHEADER;
typedef struct DIPROPDWORD { DIPROPHEADER diph; DWORD dwData; } DIPROPDWORD;
typedef struct DIPROPRANGE { DIPROPHEADER diph; LONG lMin, lMax; } DIPROPRANGE;
typedef struct DIDEVCAPS {
    DWORD dwSize, dwFlags, dwDevType, dwAxes, dwButtons, dwPOVs, dwFFSamplePeriod, dwFFMinTimeResolution;
    DWORD dwFirmwareRevision, dwHardwareRevision, dwFFDriverVersion;
} DIDEVCAPS, *LPDIDEVCAPS;
typedef struct DIMOUSESTATE2 { LONG lX, lY, lZ; BYTE rgbButtons[8]; } DIMOUSESTATE2;
typedef struct DIJOYSTATE2 {
    LONG lX, lY, lZ, lRx, lRy, lRz, rglSlider[2];
    DWORD rgdwPOV[4];
    BYTE rgbButtons[128];
    LONG lVX, lVY, lVZ, lVRx, lVRy, lVRz, rglVSlider[2];
    LONG lAX, lAY, lAZ, lARx, lARy, lARz, rglASlider[2];
    LONG lFX, lFY, lFZ, lFRx, lFRy, lFRz, rglFSlider[2];
} DIJOYSTATE2;
#define DIJOFS_X offsetof(DIJOYSTATE2, lX)
#define DIJOFS_Y offsetof(DIJOYSTATE2, lY)
#define DIJOFS_Z offsetof(DIJOYSTATE2, lZ)
#define DIJOFS_RX offsetof(DIJOYSTATE2, lRx)
#define DIJOFS_RY offsetof(DIJOYSTATE2, lRy)
#define DIJOFS_RZ offsetof(DIJOYSTATE2, lRz)
#define DIJOFS_SLIDER(n) (offsetof(DIJOYSTATE2, rglSlider) + (n) * sizeof(LONG))
#define DIJOFS_POV(n) (offsetof(DIJOYSTATE2, rgdwPOV) + (n) * sizeof(DWORD))
#define DIJOFS_BUTTON(n) (offsetof(DIJOYSTATE2, rgbButtons) + (n))

typedef struct DIOBJECTDATAFORMAT { const GUID* pguid; DWORD dwOfs, dwType, dwFlags; } DIOBJECTDATAFORMAT;
typedef struct DIDATAFORMAT {
    DWORD dwSize, dwObjSize, dwFlags, dwDataSize, dwNumObjs;
    DIOBJECTDATAFORMAT* rgodf;
} DIDATAFORMAT, *LPDIDATAFORMAT;
typedef const DIDATAFORMAT* LPCDIDATAFORMAT;
typedef struct DIDEVICEINSTANCEA {
    DWORD dwSize; GUID guidInstance, guidProduct; DWORD dwDevType;
    CHAR tszInstanceName[MAX_PATH], tszProductName[MAX_PATH];
    GUID guidFFDriver; WORD wUsagePage, wUsage;
} DIDEVICEINSTANCEA, *LPDIDEVICEINSTANCEA;
typedef const DIDEVICEINSTANCEA* LPCDIDEVICEINSTANCEA;
typedef struct DIDEVICEOBJECTINSTANCEA {
    DWORD dwSize; GUID guidType; DWORD dwOfs, dwType, dwFlags; CHAR tszName[MAX_PATH];
    DWORD dwFFMaxForce, dwFFForceResolution; WORD wCollectionNumber, wDesignatorIndex, wUsagePage, wUsage;
    DWORD dwDimension; WORD wExponent, wReportId;
} DIDEVICEOBJECTINSTANCEA, *LPDIDEVICEOBJECTINSTANCEA;
typedef DIDEVICEINSTANCEA DIDEVICEINSTANCE;
typedef DIDEVICEOBJECTINSTANCEA DIDEVICEOBJECTINSTANCE;
typedef BOOL (CALLBACK* LPDIENUMDEVICESCALLBACKA)(LPCDIDEVICEINSTANCEA, LPVOID);

struct IDirectInputDevice8A : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetCapabilities(LPDIDEVCAPS caps) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(REFGUID prop, LPDIPROPHEADER ph) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProperty(REFGUID prop, LPCDIPROPHEADER ph) = 0;
    virtual HRESULT STDMETHODCALLTYPE Acquire() = 0;
    virtual HRESULT STDMETHODCALLTYPE Unacquire() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceState(DWORD size, LPVOID data) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDataFormat(LPCDIDATAFORMAT fmt) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetCooperativeLevel(HWND wnd, DWORD flags) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetObjectInfo(LPDIDEVICEOBJECTINSTANCEA info, DWORD obj, DWORD how) = 0;
    virtual HRESULT STDMETHODCALLTYPE Poll() = 0;
};
struct IDirectInput8A : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateDevice(REFGUID guid, IDirectInputDevice8A** dev, LPUNKNOWN outer) = 0;
    virtual HRESULT STDMETHODCALLTYPE EnumDevices(DWORD type, LPDIENUMDEVICESCALLBACKA cb, LPVOID ref, DWORD flags) = 0;
};
typedef IDirectInput8A IDirectInput8;
typedef IDirectInputDevice8A IDirectInputDevice8;
typedef IDirectInput8A* LPDIRECTINPUT8;
typedef IDirectInputDevice8A* LPDIRECTINPUTDEVICE8;
typedef IDirectInputDevice8A* LPDIRECTINPUTDEVICE8A;

extern "C" const GUID GUID_SysMouse, GUID_SysKeyboard, GUID_Joystick, IID_IDirectInput8A, IID_IDirectInput8;
extern "C" const DIDATAFORMAT c_dfDIMouse, c_dfDIMouse2, c_dfDIKeyboard, c_dfDIJoystick, c_dfDIJoystick2;
extern "C" HRESULT DirectInput8Create(HINSTANCE inst, DWORD version, REFIID riid, LPVOID* out, LPUNKNOWN outer);
