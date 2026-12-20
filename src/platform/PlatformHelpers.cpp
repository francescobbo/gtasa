// Boundary: unproven (no RTTI, no dynamic initialiser): platform helpers of 0x77ab10-0x77c230: pad and key helpers,
// gamma ramp, system information, and the DirectShow movie player (0x77b5d0, in the middle of the run).
#include <windows.h>
#include "Text.h"
#include <math.h>
#include <stddef.h> // intptr_t
#include <new>      // new T[n] calls operator new[] / delete[] (0x852ef2 / 0x8533b5), as the original
#include <d3d9.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <strmif.h> // FILTER_STATE
#include <control.h> // IMediaControl
#include "Movie.h"
#include <objbase.h> // CoInitialize, CoCreateInstance
#include <Xinput.h>  // XINPUT_STATE
#include "MenuMgr.h"
#include "DataGlobalsC.h"
#include "PsGlobal.h"
#include "GammaControl.h"
#include "JoyStruct.h"
#include "ControllerConfig.h"
#include "rw_api.h"
PsGlobal gPlatform; // 0xd18ae8
PsGlobal* gRsGlobalPs; // 0xca3dc0 name: Android skeleton RsGlobal.ps (RsGlobal: appName 0xca3dac .. maxFPS 0xca3db8, quit, ps)
IGraphBuilder* gGraphBuilder; // 0xd1dc34 name: DirectShow API (the filter graph CoCreateInstance makes; RenderFile, QueryInterface)

// The COM out-parameter of CoCreateInstance / QueryInterface: the address of an interface pointer as void**.
template <class T> static inline void** ComOut(T*& p) { return (void**)&p; }


// GUID_SysMouse (original's copy at 0x8a19dc) and c_dfDIMouse2 (0x8d161c, dinput8.lib data whose
// object table sits at 0x84bd40 in .text, which our data blob doesn't carry): the SDK's are used.

// Creates, formats and acquires the DirectInput mouse; foreground, exclusive if asked. HRESULT.
// 0x77ab60
HRESULT CreateMouseDevice(bool exclusive) {
    DWORD level;
    if (!exclusive)
        level = DISCL_NONEXCLUSIVE | DISCL_FOREGROUND;
    else
        level = DISCL_EXCLUSIVE | DISCL_FOREGROUND;
    HRESULT hr = gRsGlobalPs->diInterface->CreateDevice(GUID_SysMouse, &gRsGlobalPs->diMouse, NULL);
    if (FAILED(hr))
        return hr;
    hr = gRsGlobalPs->diMouse->SetDataFormat(&c_dfDIMouse2);
    if (FAILED(hr))
        return hr;
    hr = gRsGlobalPs->diMouse->SetCooperativeLevel(gRsGlobalPs->hWnd, level);
    if (FAILED(hr))
        return hr;
    gRsGlobalPs->diMouse->Acquire();
    return S_OK;
}

// Sets the range -2000..2000 on the pad's X, Y, Z and Rz axes (those it has; Z/Rz noted in
// AllValidWinJoys: bZAxisPresent at +5 and bZRotPresent at +6 of each 0x10-byte JoyStruct).
// 1 if setting a range fails.
// 0x77abe0
int SetPadAxisRanges(IDirectInputDevice8A* dev, int pad) {
    DIDEVICEOBJECTINSTANCEA obj;
    DIPROPRANGE range;
    obj.dwSize = sizeof(obj);
    range.diph.dwSize = sizeof(range);
    range.diph.dwHeaderSize = sizeof(range.diph);
    range.diph.dwHow = DIPH_BYOFFSET;
    range.diph.dwObj = 0; // DIJOFS_X = FIELD_OFFSET(DIJOYSTATE, lX)
    range.lMin = -2000;
    range.lMax = 2000;
    if (dev && SUCCEEDED(dev->GetObjectInfo(&obj, 0, DIPH_BYOFFSET)) && FAILED(dev->SetProperty(DIPROP_RANGE, &range.diph)))
        return 1;
    range.diph.dwObj = 4; // DIJOFS_Y = FIELD_OFFSET(DIJOYSTATE, lY)
    if (dev && SUCCEEDED(dev->GetObjectInfo(&obj, 4, DIPH_BYOFFSET)) && FAILED(dev->SetProperty(DIPROP_RANGE, &range.diph)))
        return 1;
    range.diph.dwObj = 8; // DIJOFS_Z = FIELD_OFFSET(DIJOYSTATE, lZ)
    if (dev && SUCCEEDED(dev->GetObjectInfo(&obj, 8, DIPH_BYOFFSET))) {
        if (FAILED(dev->SetProperty(DIPROP_RANGE, &range.diph)))
            return 1;
        AllValidWinJoys.JoyStickNum[pad].bZAxisPresent = 1;
    }
    range.diph.dwObj = 0x14; // DIJOFS_RZ = FIELD_OFFSET(DIJOYSTATE, lRz)
    if (dev && SUCCEEDED(dev->GetObjectInfo(&obj, 0x14, DIPH_BYOFFSET))) {
        if (FAILED(dev->SetProperty(DIPROP_RANGE, &range.diph)))
            return 1;
        AllValidWinJoys.JoyStickNum[pad].bZRotPresent = 1;
    }
    return 0;
}

static int gPadCount; // 0xd1dfb0

// mouse state (DIMOUSESTATE2); reacquires while the device reports E_ACCESSDENIED... (0x8007001e)
// 0x77ad30
HRESULT GetMouseState(DIMOUSESTATE2* st) {
    if (!gRsGlobalPs->diMouse)
        return 1;
    memset(st, 0, sizeof(*st));
    if (SUCCEEDED(gRsGlobalPs->diMouse->GetDeviceState(sizeof(*st), st)))
        return 0;
    while (gRsGlobalPs->diMouse->Acquire() == (HRESULT)0x8007001e);
    memset(st, 0, sizeof(*st));
    return gRsGlobalPs->diMouse->GetDeviceState(sizeof(*st), st);
}

// unacquires and releases the mouse device
// 0x77ade0
void ReleaseMouseDevice() {
    if (!gRsGlobalPs->diMouse)
        return;
    gRsGlobalPs->diMouse->Unacquire();
    gRsGlobalPs->diMouse->Release();
    gRsGlobalPs->diMouse = 0;
}

// releases the DirectInput interface (+0x18; the name is from an earlier reading, the object is IDirectInput8A)
// 0x77ae90
void ReleaseMovieObject() {
    if (gRsGlobalPs->diInterface) {
        gRsGlobalPs->diInterface->Release();
        gRsGlobalPs->diInterface = 0;
    }
}

// EnumDevices callback: the first two game controllers become pads 0 and 1 (joystick format,
// non-exclusive foreground); stops after two.
// 0x77aec0
BOOL CALLBACK EnumPadCallback(LPCDIDEVICEINSTANCEA inst, LPVOID) {
    IDirectInputDevice8A** slot = NULL;
    if (gPadCount == 0)
        slot = &gRsGlobalPs->diJoy1;
    else if (gPadCount == 1)
        slot = &gRsGlobalPs->diJoy2;
    if (gRsGlobalPs->diInterface->CreateDevice(inst->guidInstance, slot, NULL) != DI_OK)
        return DIENUM_CONTINUE;
    if ((*slot)->SetDataFormat(&c_dfDIJoystick2) != DI_OK) {
        (*slot)->Release(); // sic: the pointer stays
        return DIENUM_CONTINUE;
    }
    gPadCount++;
    if ((*slot)->SetCooperativeLevel(gRsGlobalPs->hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND) != DI_OK) {
        (*slot)->Release();
        return DIENUM_CONTINUE;
    }
    return gPadCount != 2;
}

// Left or right shift key (0xa0/0xa1) state equals `down` (GetKeyState high bit): sets *key to
// 0x416/0x417; otherwise *key stays 0x420 (none) and it returns false. Other VKs: false.
// 0x77af50
bool Func_77af50(int* key, int vk, unsigned char down) {
    *key = 0x420;
    switch (vk) {
        case VK_LSHIFT:
            if ((unsigned char)(GetKeyState(VK_LSHIFT) >> 15) == down) {
                *key = 0x416;
                return true;
            }
            break;
        case VK_RSHIFT:
            if ((unsigned char)(GetKeyState(VK_RSHIFT) >> 15) == down) {
                *key = 0x417;
                return true;
            }
            break;
        default:
            return false;
    }
    return *key != 0x420;
}

// 0x77afc0
unsigned char Func_77afc0(unsigned flags) {
    unsigned char b = flags >> 24;
    b &= 1;
    return b;
}

// 0x77afd0
int Func_77afd0(short* p0) { return p0[1] & 255; } // the short at +2 of some object

// 0x77aff0
int Func_77aff0(int* p0) { return *p0 & -0x20000001; } // a flags word without bit 29

// 0x949960: looks up text by key ("WIN_TTL", "WIN_95", ...) for the message boxes.
extern CText gText; // 0x949960


void DebugPrintf(const char* fmt, ...);             // 0x421900: empty (debug printf, format strings only)
void Func_548680();                                 // 0x548680 (Pad.cpp): current directory
char* GetUserFilesDir();                            // 0x778fa0 (Entity/Vehicle/VehicleRender.cpp)
void Func_636e30(const char* dir);                  // 0x636e30
void DetectLanguage();                              // 0x77a670 (Entity/Vehicle/VehicleRender.cpp)
void DetectCpu();                                   // 0x779800 (Entity/Vehicle/VehicleRender.cpp)
unsigned GetDirectXVersion();                       // 0x779640 (Entity/Vehicle/VehicleRender.cpp): 0x900 = 9.0
HRESULT GetVideoMemory(DWORD* total, DWORD* avail); // 0x7795e0 (Entity/Vehicle/VehicleRender.cpp)
int HaveSoundCard();                                // 0x7798b0 (Entity/Vehicle/VehicleRender.cpp): no sound card = WIN_NSC

extern int gWinMainState;    // 0xd19020: WinMain state
int gOsType; // 0xd18ac8 0 Win95, 1 Win98, 2 NT4, 3 Win2000, 4 XP or later
unsigned gDxVersion; // 0xd18acc
SIZE_T gTotalPhys; // 0xd18ad0
SIZE_T gAvailPhys; // 0xd18ad4
SIZE_T gTotalVirtual; // 0xd18ad8
SIZE_T gAvailVirtual; // 0xd18adc
DWORD gVideoMem; // 0xd18ae0
DWORD gAvailVideoMem; // 0xd18ae4

extern bool gGammaSaved;         // 0xd1dc29
extern D3DGAMMARAMP gSavedGamma; // 0xd19028: the ramp before the first change
D3DGAMMARAMP gGammaRamp; // 0xd19628


// Sets the defaults, then enabled only if the D3D caps report full-screen gamma (0x20000) or
// gamma calibration (0x100000). The device's caps are read via GetDeviceCaps.
// 0x77b020
void CGammaControl::Init() {
    field_4 = 0.5f;
    m_enabled = 1;
    m_applied = -1000.0f;
    m_requested = 1000.0f;
    D3DCAPS9 caps;
    ((IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice())->GetDeviceCaps(&caps);
    D3DCAPS9* obj = (D3DCAPS9*)RwD3D9GetCaps(); // the game edits RenderWare's copy of the caps (the SDK returns const void*)
    unsigned f = obj->DeclTypes;
    if ((signed char)f < 0) {
        f &= 0xffffff7f;
        obj->DeclTypes = f;
    }
    unsigned caps2 = caps.Caps2;
    int n = 0;
    if (caps2 & 0x20000)
        n = 1;
    if (caps2 & 0x100000)
        n++;
    if (n == 0)
        m_enabled = 0;
}

// Scales by 0.7, and if changed (or forced) sets the ramp ((i+1)/256)^(1.2 - v) on all three
// channels (D3DSGR_CALIBRATE), saving the original ramp the first time.
// 0x77b0b0
void CGammaControl::SetBrightness(float v, bool force) {
    v = v * 0.699999988079071; // (double)0.7f
    if (!m_enabled)
        return;
    m_requested = v;
    if (m_applied == v) {
        if (!force)
            return;
    } else
        m_applied = v;
    IDirect3DDevice9* dev = (IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice();
    if (!dev)
        return;
    float t = 1.0f - v;
    float e = t + 0.20000000298023224; // (double)0.2f
    if (!gGammaSaved) {
        gGammaSaved = true;
        ((IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice())->GetGammaRamp(0, &gSavedGamma);
    }
    for (int i = 0; i < 256; i++) {
        float x = (i + 1) * 0.00390625;
        float p = pow(x, e);
        WORD w = (WORD)(int)(p * 65535.0);
        gGammaRamp.blue[i] = w;
        gGammaRamp.green[i] = w;
        gGammaRamp.red[i] = w;
    }
    dev->SetGammaRamp(0, D3DSGR_CALIBRATE, &gGammaRamp);
}

// Root of the CD drive whose volume label is GTA_SAN_ANDREAS (new[]'d string), else 0.
// 0x77b1d0
char* FindGameCdDrive() {
    char* found = 0;
    char drive[8];
    char label[0x104 + 4];
    int k = 0;
    SetErrorMode(SEM_FAILCRITICALERRORS);
    DWORD n = GetLogicalDriveStringsA(0, 0);
    char* all = new char[n];
    DWORD len = GetLogicalDriveStringsA(n, all);
    for (DWORD i = 0; i < len; i++) {
        drive[k++] = all[i];
        if (all[i])
            continue;
        if (GetDriveTypeA(drive) == DRIVE_CDROM &&
            GetVolumeInformationA(drive, label, 0xff, 0, 0, 0, 0, 0) && !strcmp(label, "GTA_SAN_ANDREAS")) {
            found = new char[lstrlenA(drive) + 33];
            lstrcpyA(found, drive);
            delete[] all;
            return found;
        }
        k = 0;
    }
    delete[] all;
    return found;
}

// Bit test: is any bit of the table entry at 0x94db2c[idx] set in the ushort at +4 of the object.
// Names unknown; the table (0x94db2c) is a placeholder and p points at the object (a short flag word at +4).
extern unsigned gXInputButtonMasks[14]; // 0x94db2c
// 0x77b300
bool Func_77b300(unsigned short* p, int idx) {
    if (gXInputButtonMasks[idx] & p[2])
        return true;
    return false;
}

// Platform init (via 0x637460): state reset, OS version, DirectX >= 9 check, memory sizes;
// message box and 0 on Win95, old DirectX or 0x7798b0 failing. Names from the strings.
// 0x77b340
int Func_77b340() {
    gPlatform.lastMousePosY = 0.0f;
    gPlatform.lastMousePosX = 0.0f;
    gPlatform.fullScreen = 0;
    gPlatform.diInterface = 0;
    gPlatform.diMouse = 0;
    gPlatform.diJoy1 = 0;
    gPlatform.diJoy2 = 0;
    gRsGlobalPs = &gPlatform;
    Func_548680();
    Func_636e30(GetUserFilesDir());
    DetectLanguage();
    gWinMainState = 0;
    DetectCpu();

    OSVERSIONINFOA vi;
    vi.dwOSVersionInfoSize = sizeof(vi);
    GetVersionExA(&vi);
    gOsType = 0;
    if (vi.dwPlatformId == VER_PLATFORM_WIN32_NT) {
        if (vi.dwMajorVersion == 4) {
            DebugPrintf("Operating System is WinNT\n");
            gOsType = 2;
        } else if (vi.dwMajorVersion == 5) {
            DebugPrintf("Operating System is Win2000\n");
            gOsType = 3;
        } else if (vi.dwMajorVersion > 5) {
            DebugPrintf("Operating System is WinXP or greater\n");
            gOsType = 4;
        }
    } else if (vi.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) {
        if (vi.dwMajorVersion > 4 || (vi.dwMajorVersion == 4 && vi.dwMinorVersion > 0)) {
            DebugPrintf("Operating System is Win98\n");
            gOsType = 1;
        } else {
            DebugPrintf("Operating System is Win95\n");
            gOsType = 0;
        }
    }
    gMenu.LoadSettings();
    gDxVersion = GetDirectXVersion();
    DebugPrintf("DirectX version 0x%x\n", gDxVersion);
    if (gOsType == 0) {
        MessageBoxA(NULL, gText.Get("WIN_95"), gText.Get("WIN_TTL"), 0);
        return 0;
    }
    if (gDxVersion < 0x900) {
        MessageBoxA(NULL, gText.Get("WIN_DX"), gText.Get("WIN_TTL"), 0);
        return 0;
    }
    MEMORYSTATUS ms;
    GlobalMemoryStatus(&ms);
    gTotalPhys = ms.dwTotalPhys;
    gAvailPhys = ms.dwAvailPhys;
    gTotalVirtual = ms.dwTotalVirtual;
    gAvailVirtual = ms.dwAvailVirtual;
    GetVideoMemory(&gVideoMem, &gAvailVideoMem);
    if (!HaveSoundCard()) {
        MessageBoxA(NULL, gText.Get("WIN_NSC"), gText.Get("WIN_TTL"), MB_ICONWARNING);
        return 0;
    }
    DebugPrintf("Physical memory size %d\n", gTotalPhys);
    DebugPrintf("Available physical memory %d\n", gAvailPhys);
    DebugPrintf("Video memory size %d\n", gVideoMem);
    DebugPrintf("Available video memory %d\n", gAvailVideoMem);
    gText.Unload(0);
    return 1;
}

// CLSID_FilterGraph (from the error text)
extern const GUID gClsidFilterGraph = {0xe436ebb3, 0x524f, 0x11ce, {0x9f, 0x53, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}}; // 0x8bee9c
// IID_IGraphBuilder
extern const GUID gIidGraphBuilder = {0x56a868a9, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}}; // 0x8d2f2c
// IID_IMediaControl
extern const GUID gIidMediaControl = {0x56a868b1, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}}; // 0x8be78c
// IID_IMediaEventEx
extern const GUID gIidMediaEventEx = {0x56a868c0, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}}; // 0x8be7ac
// IID_IMediaSeeking (bytes 36b73880-c2c8-11cf-8b46-00805f6cef60)
extern const GUID gIidMediaSeeking = {0x36b73880, 0xc2c8, 0x11cf, {0x8b, 0x46, 0x00, 0x80, 0x5f, 0x6c, 0xef, 0x60}}; // 0x8d2ffc
// IID_IVideoWindow
extern const GUID gIidVideoWindow = {0x56a868b4, 0x0ad4, 0x11ce, {0xb0, 0x3a, 0x00, 0x20, 0xaf, 0x0b, 0xa7, 0x70}}; // 0x8be7dc
int SetVideoWindowPosition();               // 0x77a820

// Plays a movie full-window as a child of the game window: builds the DirectShow graph, puts it
// in the window and runs it. Each failure prints its HRESULT and returns. The format texts are
// cut where the dumped rodata stopped, so their tails are not checked.
// name: DirectShow: the error texts (pGB/pMC/pME/pVW) are those of the DX SDK PlayWnd sample
// 0x77b5d0
void PlayMovieInWindow(int, const char* movie) {
    WCHAR wFileName[0x100];
    HRESULT hr;
    UpdateWindow(gRsGlobalPs->hWnd);
    MultiByteToWideChar(0, 0, movie, -1, wFileName, 0xff);
    hr = CoInitialize(NULL);
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in CoInitialize(", hr);
        return;
    }
    hr = CoCreateInstance(gClsidFilterGraph, NULL, 3, gIidGraphBuilder, ComOut(gGraphBuilder));
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in CoCreateInstance(CLSID_Filter", hr);
        return;
    }
    hr = gGraphBuilder->RenderFile(wFileName, NULL);
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pGB->RenderFile(&wFileName[0]", hr);
        return;
    }
    hr = gGraphBuilder->QueryInterface(gIidMediaControl, ComOut(gMediaControl));
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pGB->QueryInterface(IID_IMedi", hr);
        return;
    }
    hr = gGraphBuilder->QueryInterface(gIidMediaEventEx, ComOut(gMediaEvent));
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pGB->QueryInterface(IID_IMedi", hr);
        return;
    }
    hr = gGraphBuilder->QueryInterface(gIidMediaSeeking, ComOut(gMediaSeeking));
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pGB->QueryInterface(IID_IMedi", hr);
        return;
    }
    hr = gGraphBuilder->QueryInterface(gIidVideoWindow, ComOut(gVideoWindow));
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pGB->QueryInterface(IID_IVide", hr);
        return;
    }
    // put_WindowStyle 0x46000000 = WS_CHILD|WS_CLIPSIBLINGS|WS_CLIPCHILDREN
    hr = gVideoWindow->put_Owner((OAHWND)(intptr_t)gRsGlobalPs->hWnd);
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pVW->put_Owner((OAHWND) PSGLOBAL", hr);
        return;
    }
    hr = gVideoWindow->put_WindowStyle(0x46000000);
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pVW->put_WindowStyle(WS_CHILD", hr);
        return;
    }
    // notify message 0x40d
    hr = gMediaEvent->SetNotifyWindow((OAHWND)(intptr_t)gRsGlobalPs->hWnd, 0x40d, 0);
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pME->SetNotifyWindow((OAHWND)", hr);
        return;
    }
    SetVideoWindowPosition();
    hr = gMediaControl->Run();
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in pMC->Run()...\n", hr);
        return;
    }
    SetFocus(gRsGlobalPs->hWnd);
}

// Enumerates attached game controllers and sets up their axes; 1 if there is none.
// 0x77b7f0
HRESULT InitPads() {
    HRESULT hr = gRsGlobalPs->diInterface->EnumDevices(DI8DEVCLASS_GAMECTRL, EnumPadCallback, NULL, DIEDFL_ATTACHEDONLY);
    if (hr != DI_OK)
        return hr;
    LPDIRECTINPUTDEVICE8 pad = gRsGlobalPs->diJoy1;
    if (pad) {
        SetPadAxisRanges(pad, 0);
        LPDIRECTINPUTDEVICE8 pad2 = gRsGlobalPs->diJoy2;
        if (pad2)
            SetPadAxisRanges(pad2, 1);
        return 0;
    }
    return 1;
}

int SendKeyboardEvent(int msg, void* arg); // 0x6373c0
extern int gOsType;                        // 0xd18ac8
extern int gOsType;                        // 0xd18ac8: 1 = shift reported as one key
// Windows virtual key (+ lParam extended bit) to the engine's key code (0x420 = none)
// name: behaviour: Windows virtual key (+ extended bit) to engine key code
// 0x77b850
bool TranslateVirtualKey(LPARAM* key, LPARAM lParam, WPARAM vk) {
    bool ext = (lParam & 0x1000000) != 0;
    *key = 0x420;
    if (vk >= 0x70 && vk <= 0x7b) { // F1..F12
        *key = 0x3e9 + (vk - 0x70);
        return true;
    }
    switch (vk) {
        case VK_BACK: *key = 0x412; return true;
        case VK_TAB: *key = 0x413; return true;
        case VK_RETURN: *key = ext ? 0x40f : 0x415; return true;
        case VK_SHIFT:
            if (gOsType == 1) {
                *key = 0x418;
                return true;
            }
            return false;
        case VK_CONTROL: *key = 0x419 + ext; return true;
        case VK_MENU: *key = 0x41b + ext; return true;
        case VK_PAUSE: *key = 0x411; return true;
        case VK_CAPITAL: *key = 0x414; return true;
        case VK_ESCAPE: *key = 1000; return true;
        case VK_PRIOR: *key = ext ? 0x3f9 : 0x40d; return true;
        case VK_NEXT: *key = ext ? 0x3fa : 0x406; return true;
        case VK_END: *key = ext ? 0x3f8 : 0x404; return true;
        case VK_HOME: *key = ext ? 0x3f7 : 0x40b; return true;
        case VK_LEFT: *key = ext ? 0x3fd : 0x407; return true;
        case VK_UP: *key = ext ? 0x3fb : 0x40c; return true;
        case VK_RIGHT: *key = ext ? 0x3fe : 0x40a; return true;
        case VK_DOWN: *key = ext ? 0x3fc : 0x405; return true;
        case VK_INSERT: *key = ext ? 0x3f5 : 0x40e; return true;
        case VK_DELETE: *key = ext ? 0x3f6 : 0x403; return true;
        case VK_LWIN: *key = 0x41d; return true;
        case VK_RWIN: *key = 0x41e; return true;
        case VK_APPS: *key = 0x41f; return true;
        case VK_NUMPAD0: *key = 0x40e; return true;
        case VK_NUMPAD1: *key = 0x404; return true;
        case VK_NUMPAD2: *key = 0x405; return true;
        case VK_NUMPAD3: *key = 0x406; return true;
        case VK_NUMPAD4: *key = 0x407; return true;
        case VK_NUMPAD5: *key = 0x408; return true;
        case VK_NUMPAD6: *key = 0x40a; return true;
        case VK_NUMPAD7: *key = 0x40b; return true;
        case VK_NUMPAD8: *key = 0x40c; return true;
        case VK_NUMPAD9: *key = 0x40d; return true;
        case VK_MULTIPLY: *key = 0x400; return true;
        case VK_ADD: *key = 0x401; return true;
        case VK_SUBTRACT: *key = 0x402; return true;
        case VK_DECIMAL: *key = 0x403; return true;
        case VK_DIVIDE: *key = 0x3ff; return true;
        case VK_NUMLOCK: *key = 0x409; return true;
        case VK_SCROLL: *key = 0x410; return true;
    }
    unsigned c = MapVirtualKeyA(vk, 2) & 0xffff;
    if (c < 0xff)
        *key = c;
    return *key != 0x420;
}

// left/right shift down (0x1c) and up (0x1d) events; *key is the key code (0x416/0x417, 0x420 none)
// name: behaviour: sends key-down (0x1c) / key-up (0x1d) events for left/right Shift from GetKeyState
// 0x77bd20
void SendShiftKeyEvents(LPARAM* key, int down) {
    if (gOsType == 1)
        return;
    *key = 0x420;
    if (GetKeyState(VK_LSHIFT) & 0x8000)
        *key = 0x416;
    if (*key != 0x420)
        SendKeyboardEvent(0x1c, key);
    *key = 0x420;
    if (GetKeyState(VK_RSHIFT) & 0x8000)
        *key = 0x417;
    if (*key != 0x420)
        SendKeyboardEvent(0x1c, key);
    *key = 0x420;
    if (!(GetKeyState(VK_LSHIFT) & 0x8000))
        *key = 0x416;
    if (*key != 0x420)
        SendKeyboardEvent(0x1d, key);
    *key = 0x420;
    if (!(GetKeyState(VK_RSHIFT) & 0x8000)) {
        *key = 0x417;
        SendKeyboardEvent(0x1d, key);
    } else if (*key != 0x420)
        SendKeyboardEvent(0x1d, key);
}

// Brightness set: the same body as CGammaControl::SetBrightness with force false, on the global object.
// 0x77be10
// The original inlines CGammaControl::SetBrightness here (0x77b0b0 is its out-of-line copy), so the body is written out.
void Func_77be10(float v) {
    CGammaControl* g = &gGammaControl;
    v = v * 0.699999988079071; // (double)0.7f
    if (!g->m_enabled)
        return;
    g->m_requested = v;
    if (g->m_applied == v) {
        return; // force is false
    } else
        g->m_applied = v;
    IDirect3DDevice9* dev = (IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice();
    if (!dev)
        return;
    float t = 1.0f - v;
    float e = t + 0.20000000298023224; // (double)0.2f
    if (!gGammaSaved) {
        gGammaSaved = true;
        ((IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice())->GetGammaRamp(0, &gSavedGamma);
    }
    for (int i = 0; i < 256; i++) {
        float x = (i + 1) * 0.00390625;
        float p = pow(x, e);
        WORD w = (WORD)(int)(p * 65535.0);
        gGammaRamp.blue[i] = w;
        gGammaRamp.green[i] = w;
        gGammaRamp.red[i] = w;
    }
    dev->SetGammaRamp(0, D3DSGR_CALIBRATE, &gGammaRamp);
}

extern unsigned gXInputButtonMasks[14];   // 0x94db2c: 14 button masks, 4 bytes apart up to 0x94db60
float gPadRX; // 0xd18b10
float gPadRY; // 0xd18b14
float gPadLX; // 0xd18b18
float gPadLY; // 0xd18b1c

static inline bool XInputButtonDown(const XINPUT_STATE* st, int button) {
    if (gXInputButtonMasks[button] & st->Gamepad.wButtons)
        return true;
    return false;
}

// XInput state to the pad flags (buttons, triggers over a threshold, shift keys) and the stick
// values. Returns 1. The pad index is unused.
// name: behaviour: converts an XINPUT_STATE into pad flags and stick values
// 0x77bf30
int ProcessXInputState(int, XINPUT_STATE* st) {
    if (gControls.m_bJoyJustInitialised == 1) { // the first byte of gControls (0xbfd4e0): 1 until the first poll
        gControls.m_OldXInputButtons = 0;
        gControls.m_NewXInputButtons = 0;
        gControls.m_bJoyJustInitialised = 0;
    } else
        gControls.m_OldXInputButtons = gControls.m_NewXInputButtons;
    gControls.m_bPadPolled = 1;

    gPadLX = (float)(st->Gamepad.sThumbLX * 0.000030517578125);
    gPadLY = (float)(st->Gamepad.sThumbLY * -0.000030517578125);
    gPadRX = (float)(st->Gamepad.sThumbRX * 0.000030517578125);
    gPadRY = (float)(st->Gamepad.sThumbRY * 0.000030517578125);

    gControls.m_NewXInputButtons = 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 1) ? 0x1 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 0) ? 0x2 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 2) ? 0x4 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 3) ? 0x8 : 0;

    // Read each pair before updating the state. The explicit 16-bit mask for the
    // second button keeps MSVC from combining the two ORs before the store.
    bool left = XInputButtonDown(st, 6);
    bool right = XInputButtonDown(st, 7);
    gControls.m_NewXInputButtons |= left ? 0x10 : 0;
    unsigned short rightMask;
    if (right)
        rightMask = 0x20;
    else
        rightMask = 0;
    gControls.m_NewXInputButtons |= rightMask;

    bool leftTrigger = st->Gamepad.bLeftTrigger / 255.0 > 0.75;
    bool rightTrigger = st->Gamepad.bRightTrigger / 255.0 > 0.75;
    gControls.m_NewXInputButtons |= leftTrigger ? 0x40 : 0;
    unsigned short rightTriggerMask;
    if (rightTrigger)
        rightTriggerMask = 0x80;
    else
        rightTriggerMask = 0;
    gControls.m_NewXInputButtons |= rightTriggerMask;

    gControls.m_NewXInputButtons |= XInputButtonDown(st, 5) ? 0x100 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 12) ? 0x200 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 13) ? 0x400 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 4) ? 0x800 : 0;

    // Shift keys: entry 4 (0x800) down sends 0x1c, up sends 0x1d, key code 1000.
    int key;
    if ((gXInputButtonMasks[4] & st->Gamepad.wButtons) && !(gControls.m_OldXInputButtons & 0x800)) {
        key = 1000;
        SendKeyboardEvent(0x1c, &key);
    } else if ((gControls.m_OldXInputButtons & 0x800) && !(gXInputButtonMasks[4] & st->Gamepad.wButtons)) {
        key = 1000;
        SendKeyboardEvent(0x1d, &key);
    }

    gControls.m_NewXInputButtons |= XInputButtonDown(st, 8) ? 0x1000 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 11) ? 0x2000 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 9) ? 0x4000 : 0;
    gControls.m_NewXInputButtons |= XInputButtonDown(st, 10) ? 0x8000 : 0;
    return 1;
}
