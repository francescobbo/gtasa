// Unit row 0x77ab10-0x77c230 (no RTTI; boundaries not determined): platform helpers.
#include <windows.h>
#include "Text.h"
#include <math.h>
#include <d3d9.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <objbase.h> // CoInitialize, CoCreateInstance
#include <Xinput.h>  // XINPUT_STATE

// The platform state 0xca3dc0 points at (see unit_77c230.cpp for more fields).
struct CStruct_ca3dc0 {
    HWND hWnd;                      // +0x0
    HINSTANCE hInstance;            // +0x4
    int field_8;                    // +0x8
    float field_c;                  // +0xc
    float field_10;                 // +0x10
    int field_14;                   // +0x14
    IDirectInput8A* field_18;       // +0x18
    IDirectInputDevice8A* field_1c; // +0x1c mouse
    IDirectInputDevice8A* field_20; // +0x20 pad 0
    IDirectInputDevice8A* field_24; // +0x24 pad 1
};
extern CStruct_ca3dc0 gPlatform;  // 0xd18ae8
extern CStruct_ca3dc0* gp_ca3dc0; // 0xca3dc0

// GUID_SysMouse (original's copy at 0x8a19dc) and c_dfDIMouse2 (0x8d161c, dinput8.lib data whose
// object table sits at 0x84bd40 in .text, which our data blob doesn't carry): the SDK's are used.

class CUnk_77ab10 { // placeholder: class unknown (row 0x77ab10)
public:
    int field_0; // +0x0
};

class CUnk_77ab10_2 { // placeholder: class unknown (row 0x77ab10)
public:
    char pad_0[0x2];
    short field_2; // +0x2
};

// Creates, formats and acquires the DirectInput mouse; foreground, exclusive if asked. HRESULT.
// 0x77ab60
HRESULT CreateMouseDevice(bool exclusive) {
    DWORD level = (exclusive ? DISCL_EXCLUSIVE : DISCL_NONEXCLUSIVE) | DISCL_FOREGROUND;
    HRESULT hr = gp_ca3dc0->field_18->CreateDevice(GUID_SysMouse, &gp_ca3dc0->field_1c, NULL);
    if (FAILED(hr))
        return hr;
    hr = gp_ca3dc0->field_1c->SetDataFormat(&c_dfDIMouse2);
    if (FAILED(hr))
        return hr;
    hr = gp_ca3dc0->field_1c->SetCooperativeLevel(gp_ca3dc0->hWnd, level);
    if (FAILED(hr))
        return hr;
    gp_ca3dc0->field_1c->Acquire();
    return S_OK;
}

extern unsigned char gPadInfo[2][16]; // 0xd1dc90: per pad; +5 has a Z axis, +6 has an Rz axis

// Sets the range -2000..2000 on the pad's X, Y, Z and Rz axes (those it has; Z/Rz noted in
// gPadInfo). 1 if setting a range fails.
// 0x77abe0
int SetPadAxisRanges(IDirectInputDevice8A* dev, int pad) {
    DIDEVICEOBJECTINSTANCEA obj;
    DIPROPRANGE range;
    obj.dwSize = sizeof(obj);
    range.diph.dwSize = sizeof(range);
    range.diph.dwHeaderSize = sizeof(range.diph);
    range.diph.dwHow = DIPH_BYOFFSET;
    range.diph.dwObj = DIJOFS_X;
    range.lMin = -2000;
    range.lMax = 2000;
    if (dev && SUCCEEDED(dev->GetObjectInfo(&obj, DIJOFS_X, DIPH_BYOFFSET)) && FAILED(dev->SetProperty(DIPROP_RANGE, &range.diph)))
        return 1;
    range.diph.dwObj = DIJOFS_Y;
    if (dev && SUCCEEDED(dev->GetObjectInfo(&obj, DIJOFS_Y, DIPH_BYOFFSET)) && FAILED(dev->SetProperty(DIPROP_RANGE, &range.diph)))
        return 1;
    range.diph.dwObj = DIJOFS_Z;
    if (dev && SUCCEEDED(dev->GetObjectInfo(&obj, DIJOFS_Z, DIPH_BYOFFSET))) {
        if (FAILED(dev->SetProperty(DIPROP_RANGE, &range.diph)))
            return 1;
        gPadInfo[pad][5] = 1;
    }
    range.diph.dwObj = DIJOFS_RZ;
    if (dev && SUCCEEDED(dev->GetObjectInfo(&obj, DIJOFS_RZ, DIPH_BYOFFSET))) {
        if (FAILED(dev->SetProperty(DIPROP_RANGE, &range.diph)))
            return 1;
        gPadInfo[pad][6] = 1;
    }
    return 0;
}

extern int gPadCount; // 0xd1dfb0

// mouse state (DIMOUSESTATE2); reacquires while the device reports E_ACCESSDENIED... (0x8007001e)
// 0x77ad30
HRESULT GetMouseState(DIMOUSESTATE2* st) {
    if (!gp_ca3dc0->field_1c)
        return 1;
    memset(st, 0, sizeof(*st));
    if (SUCCEEDED(gp_ca3dc0->field_1c->GetDeviceState(sizeof(*st), st)))
        return 0;
    while (gp_ca3dc0->field_1c->Acquire() == (HRESULT)0x8007001e);
    memset(st, 0, sizeof(*st));
    return gp_ca3dc0->field_1c->GetDeviceState(sizeof(*st), st);
}

// unacquires and releases the mouse device
// 0x77ade0
void Func_77ade0() {
    if (!gp_ca3dc0->field_1c)
        return;
    gp_ca3dc0->field_1c->Unacquire();
    gp_ca3dc0->field_1c->Release();
    gp_ca3dc0->field_1c = 0;
}

struct IUnknown_77a {
    virtual long __stdcall QueryInterface(void*, void**);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct CAppState_77a {
    char pad[0x18];
    IUnknown_77a* com; // +0x18: released here (DirectShow / movie object)
};
extern CAppState_77a* gApp_ca3dc0; // 0xca3dc0
// 0x77ae90
void ReleaseMovieObject() {
    if (gApp_ca3dc0->com) {
        gApp_ca3dc0->com->Release();
        gApp_ca3dc0->com = 0;
    }
}

// EnumDevices callback: the first two game controllers become pads 0 and 1 (joystick format,
// non-exclusive foreground); stops after two.
// 0x77aec0
BOOL CALLBACK EnumPadCallback(LPCDIDEVICEINSTANCEA inst, LPVOID) {
    IDirectInputDevice8A** slot = NULL;
    if (gPadCount == 0)
        slot = &gp_ca3dc0->field_20;
    else if (gPadCount == 1)
        slot = &gp_ca3dc0->field_24;
    if (gp_ca3dc0->field_18->CreateDevice(inst->guidInstance, slot, NULL) != DI_OK)
        return DIENUM_CONTINUE;
    if ((*slot)->SetDataFormat(&c_dfDIJoystick2) != DI_OK) {
        (*slot)->Release(); // sic: the pointer stays
        return DIENUM_CONTINUE;
    }
    gPadCount++;
    if ((*slot)->SetCooperativeLevel(gp_ca3dc0->hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND) != DI_OK) {
        (*slot)->Release();
        return DIENUM_CONTINUE;
    }
    return gPadCount != 2;
}

// Left or right shift key (0xa0/0xa1) state equals `down` (GetKeyState high bit): sets *key to
// 0x416/0x417; otherwise *key stays 0x420 (none) and it returns false. Other VKs: false.
// 0x77af50
bool Func_77af50(long* key, int vk, unsigned char down) {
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
    return b & 1;
}

// 0x77afd0
int Func_77afd0(CUnk_77ab10_2* p0) { return p0->field_2 & 255; }

// 0x77aff0
int Func_77aff0(CUnk_77ab10* p0) { return p0->field_0 & -0x20000001; }

// 0x949960: looks up text by key ("WIN_TTL", "WIN_95", ...) for the message boxes.
extern CText gText; // 0x949960

class CClass_c33938 {
public:
    void Func_590720(); // 0x590720
};
extern CClass_c33938 gMenu; // 0xc33938

void Func_421900(const char* fmt, ...);             // 0x421900: empty (debug printf, format strings only)
void Func_548680();                                 // 0x548680 (unit_5483f0.cpp): current directory
char* GetUserFilesDir();                            // 0x778fa0 (unit_70a21d.cpp)
void Func_636e30(const char* dir);                  // 0x636e30
void DetectLanguage();                              // 0x77a670 (unit_70a21d.cpp)
void DetectCpu();                                   // 0x779800 (unit_70a21d.cpp)
unsigned GetDirectXVersion();                       // 0x779640 (unit_70a21d.cpp): 0x900 = 9.0
HRESULT GetVideoMemory(DWORD* total, DWORD* avail); // 0x7795e0 (unit_70a21d.cpp)
int HaveSoundCard();                                // 0x7798b0 (unit_70a21d.cpp): no sound card = WIN_NSC

extern int gField_d19020;    // 0xd19020: WinMain state
extern int gOsType;          // 0xd18ac8: 0 Win95, 1 Win98, 2 NT4, 3 Win2000, 4 XP or later
extern unsigned gDxVersion;  // 0xd18acc
extern SIZE_T gTotalPhys;    // 0xd18ad0
extern SIZE_T gAvailPhys;    // 0xd18ad4
extern SIZE_T gTotalVirtual; // 0xd18ad8
extern SIZE_T gAvailVirtual; // 0xd18adc
extern DWORD gVideoMem;      // 0xd18ae0
extern DWORD gAvailVideoMem; // 0xd18ae4

IDirect3DDevice9* Func_82e5a0(); // 0x82e5a0: the D3D device
extern bool gGammaSaved;         // 0xd1dc29
extern D3DGAMMARAMP gSavedGamma; // 0xd19028: the ramp before the first change
extern D3DGAMMARAMP gGammaRamp;  // 0xd19628

// 0xd1dc80: brightness via the device gamma ramp (names from the D3D calls).
class CClass_d1dc80 {
public:
    void Func_77b0b0(float brightness, bool force);
    void Func_77b020(); // 0x77b020
    int field_0;        // +0x0: enabled
    float field_4;      // +0x4: set to a constant by Func_77b020 (0x8a1e20)
    float field_8;      // +0x8: applied value
    float field_c;      // +0xc: requested value
};

extern float g_8a1e20; // 0x8a1e20
extern float g_8a2444; // 0x8a2444
extern float g_8a2478; // 0x8a2478
char* Func_82f570();   // 0x82f570: object whose dword at +0xec holds a flag in bit 7 (unnamed)

// Sets the defaults, then enabled only if the D3D caps report full-screen gamma (0x20000) or
// gamma calibration (0x100000). The device's caps are read via GetDeviceCaps.
// 0x77b020
void CClass_d1dc80::Func_77b020() {
    field_4 = g_8a1e20;
    field_0 = 1;
    field_8 = g_8a2478;
    field_c = g_8a2444;
    D3DCAPS9 caps;
    Func_82e5a0()->GetDeviceCaps(&caps);
    char* obj = Func_82f570();
    unsigned f = *(unsigned*)(obj + 0xec);
    if ((signed char)f < 0) {
        f &= 0xffffff7f;
        *(unsigned*)(obj + 0xec) = f;
    }
    unsigned caps2 = caps.Caps2;
    int n = 0;
    if (caps2 & 0x20000)
        n = 1;
    if (caps2 & 0x100000)
        n++;
    if (n == 0)
        field_0 = 0;
}

// Scales by 0.7, and if changed (or forced) sets the ramp ((i+1)/256)^(1.2 - v) on all three
// channels (D3DSGR_CALIBRATE), saving the original ramp the first time.
// 0x77b0b0
void CClass_d1dc80::Func_77b0b0(float v, bool force) {
    v = v * 0.699999988079071; // (double)0.7f
    if (!field_0)
        return;
    field_c = v;
    if (field_8 == v) {
        if (!force)
            return;
    } else
        field_8 = v;
    IDirect3DDevice9* dev = Func_82e5a0();
    if (!dev)
        return;
    float t = 1.0f - v;
    float e = t + 0.20000000298023224; // (double)0.2f
    if (!gGammaSaved) {
        gGammaSaved = true;
        Func_82e5a0()->GetGammaRamp(0, &gSavedGamma);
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
            found = new char[lstrlenA(drive) + 0x21];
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
// Names unknown; table (0x94db2c) and object class are placeholders.
class CUnk_77b300 { // placeholder: class unknown (row 0x77ab10)
public:
    char pad_0[0x4];
    unsigned short field_4; // +0x4
};
extern unsigned int gUnk_94db2c[]; // 0x94db2c
// 0x77b300
bool Func_77b300(CUnk_77b300* p, int idx) {
    if (gUnk_94db2c[idx] & p->field_4)
        return true;
    return false;
}

// Platform init (via 0x637460): state reset, OS version, DirectX >= 9 check, memory sizes;
// message box and 0 on Win95, old DirectX or 0x7798b0 failing. Names from the strings.
// 0x77b340
int Func_77b340() {
    gPlatform.field_10 = 0.0f;
    gPlatform.field_c = 0.0f;
    gPlatform.field_8 = 0;
    gPlatform.field_18 = 0;
    gPlatform.field_1c = 0;
    gPlatform.field_20 = 0;
    gPlatform.field_24 = 0;
    gp_ca3dc0 = &gPlatform;
    Func_548680();
    Func_636e30(GetUserFilesDir());
    DetectLanguage();
    gField_d19020 = 0;
    DetectCpu();

    OSVERSIONINFOA vi;
    vi.dwOSVersionInfoSize = sizeof(vi);
    GetVersionExA(&vi);
    gOsType = 0;
    if (vi.dwPlatformId == VER_PLATFORM_WIN32_NT) {
        if (vi.dwMajorVersion == 4) {
            Func_421900("Operating System is WinNT\n");
            gOsType = 2;
        } else if (vi.dwMajorVersion == 5) {
            Func_421900("Operating System is Win2000\n");
            gOsType = 3;
        } else if (vi.dwMajorVersion > 5) {
            Func_421900("Operating System is WinXP or greater\n");
            gOsType = 4;
        }
    } else if (vi.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) {
        if (vi.dwMajorVersion > 4 || (vi.dwMajorVersion == 4 && vi.dwMinorVersion > 0)) {
            Func_421900("Operating System is Win98\n");
            gOsType = 1;
        } else {
            Func_421900("Operating System is Win95\n");
            gOsType = 0;
        }
    }
    gMenu.Func_590720();
    gDxVersion = GetDirectXVersion();
    Func_421900("DirectX version 0x%x\n", gDxVersion);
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
    Func_421900("Physical memory size %d\n", gTotalPhys);
    Func_421900("Available physical memory %d\n", gAvailPhys);
    Func_421900("Video memory size %d\n", gVideoMem);
    Func_421900("Available video memory %d\n", gAvailVideoMem);
    gText.Unload(0);
    return 1;
}

// DirectShow objects: IUnknown* with the interface slots called below (no DirectShow headers here).
extern IUnknown* gMovie_d1dc34;  // 0xd1dc34: IGraphBuilder (FilterGraph)
extern IUnknown* gMovie_d1dc38;  // 0xd1dc38: IMediaControl
extern IUnknown* gMovie_d1dc3c;  // 0xd1dc3c: IMediaEventEx
extern IUnknown* gMovie_d1dc40;  // 0xd1dc40: IVideoWindow
extern IUnknown* gMovie_d1dc44;  // 0xd1dc44: another IMedia* (IID unnamed)
extern const GUID gClsid_8bee9c; // 0x8bee9c: CLSID_FilterGraph (from the error text)
extern const GUID gIid_8d2f2c;   // 0x8d2f2c: IID_IGraphBuilder
extern const GUID gIid_8be78c;   // 0x8be78c: IID_IMediaControl
extern const GUID gIid_8be7ac;   // 0x8be7ac: IID_IMediaEventEx
extern const GUID gIid_8d2ffc;   // 0x8d2ffc: IID_IMedi... (unnamed)
extern const GUID gIid_8be7dc;   // 0x8be7dc: IID_IVideoWindow
int Func_77a820();               // 0x77a820
// Vtable slot i of a COM object (the DirectShow slot numbers are in the calls below).
static void* VSlot(void* obj, int i) { return (*(void***)obj)[i]; }

// Plays a movie full-window as a child of the game window: builds the DirectShow graph, puts it
// in the window and runs it. Each failure prints its HRESULT and returns. The format texts are
// cut where the dumped rodata stopped, so their tails are not checked.
// 0x77b5d0
void Func_77b5d0(int, const char* movie) {
    WCHAR wFileName[0x100];
    HRESULT hr;
    UpdateWindow(gp_ca3dc0->hWnd);
    MultiByteToWideChar(0, 0, movie, -1, wFileName, 0xff);
    hr = CoInitialize(NULL);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in CoInitialize(", hr);
        return;
    }
    hr = CoCreateInstance(gClsid_8bee9c, NULL, 3, gIid_8d2f2c, (void**)&gMovie_d1dc34);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in CoCreateInstance(CLSID_Filter", hr);
        return;
    }
    // IGraphBuilder::RenderFile (slot 13)
    hr = ((HRESULT(__stdcall*)(void*, const WCHAR*, void*))VSlot(gMovie_d1dc34, 13))(gMovie_d1dc34, wFileName, NULL);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pGB->RenderFile(&wFileName[0]", hr);
        return;
    }
    hr = gMovie_d1dc34->QueryInterface(gIid_8be78c, (void**)&gMovie_d1dc38);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pGB->QueryInterface(IID_IMedi", hr);
        return;
    }
    hr = gMovie_d1dc34->QueryInterface(gIid_8be7ac, (void**)&gMovie_d1dc3c);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pGB->QueryInterface(IID_IMedi", hr);
        return;
    }
    hr = gMovie_d1dc34->QueryInterface(gIid_8d2ffc, (void**)&gMovie_d1dc44);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pGB->QueryInterface(IID_IMedi", hr);
        return;
    }
    hr = gMovie_d1dc34->QueryInterface(gIid_8be7dc, (void**)&gMovie_d1dc40);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pGB->QueryInterface(IID_IVide", hr);
        return;
    }
    // IVideoWindow::put_Owner (slot 29), put_WindowStyle (slot 9) = WS_CHILD|CLIPSIBLINGS|CLIPCHILDREN
    hr = ((HRESULT(__stdcall*)(void*, LONG_PTR))VSlot(gMovie_d1dc40, 29))(gMovie_d1dc40, (LONG_PTR)gp_ca3dc0->hWnd);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pVW->put_Owner((OAHWND) PSGLOBAL", hr);
        return;
    }
    hr = ((HRESULT(__stdcall*)(void*, LONG))VSlot(gMovie_d1dc40, 9))(gMovie_d1dc40, 0x46000000);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pVW->put_WindowStyle(WS_CHILD", hr);
        return;
    }
    // IMediaEventEx::SetNotifyWindow (slot 13), message 0x40d
    hr = ((HRESULT(__stdcall*)(void*, LONG_PTR, LONG, LONG_PTR))VSlot(gMovie_d1dc3c, 13))(gMovie_d1dc3c, (LONG_PTR)gp_ca3dc0->hWnd, 0x40d, 0);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pME->SetNotifyWindow((OAHWND)", hr);
        return;
    }
    Func_77a820();
    // IMediaControl::Run (slot 7)
    hr = ((HRESULT(__stdcall*)(void*))VSlot(gMovie_d1dc38, 7))(gMovie_d1dc38);
    if (hr < 0) {
        Func_421900("FAILED(hr=0x%x) in pMC->Run()...\n", hr);
        return;
    }
    SetFocus(gp_ca3dc0->hWnd);
}

// Enumerates attached game controllers and sets up their axes; 1 if there is none.
// 0x77b7f0
HRESULT InitPads() {
    HRESULT hr = gp_ca3dc0->field_18->EnumDevices(DI8DEVCLASS_GAMECTRL, EnumPadCallback, NULL, DIEDFL_ATTACHEDONLY);
    if (hr != DI_OK)
        return hr;
    if (!gp_ca3dc0->field_20)
        return 1;
    SetPadAxisRanges(gp_ca3dc0->field_20, 0);
    if (gp_ca3dc0->field_24)
        SetPadAxisRanges(gp_ca3dc0->field_24, 1);
    return 0;
}

int SendKeyboardEvent(int msg, void* arg); // 0x6373c0
extern int gOsType;                        // 0xd18ac8
extern int gOsType;                        // 0xd18ac8: 1 = shift reported as one key
// Windows virtual key (+ lParam extended bit) to the engine's key code (0x420 = none)
// 0x77b850
bool Func_77b850(long* key, long lParam, unsigned vk) {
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
// 0x77bd20
void Func_77bd20(LPARAM* key, int down) {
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

extern CClass_d1dc80 gObj_d1dc80; // 0xd1dc80

// Brightness set: the same body as CClass_d1dc80::Func_77b0b0 with force false, on the global object.
// 0x77be10
void Func_77be10(float v) {
    gObj_d1dc80.Func_77b0b0(v, false);
}

extern double g_8a1cf8;                // 0x8a1cf8: 1/32768 (thumb scale, per unit_6c9550)
extern double g_8c05d0;                // 0x8c05d0: LY scale
extern double g_8a3248;                // 0x8a3248: trigger divisor
extern double g_8a30c0;                // 0x8a30c0: trigger threshold
extern unsigned gPadMask_94db2c[14];   // 0x94db2c: 14 button masks, 4 bytes apart up to 0x94db60
extern unsigned char gPadFirst_bfd4e0; // 0xbfd4e0: 1 until the first poll
extern unsigned gPadPrev_bfd704;       // 0xbfd704: flags of the previous poll
extern unsigned gPadCur_bfd708;        // 0xbfd708: flags of this poll
extern unsigned char gPadValid_bfd70c; // 0xbfd70c: set once polled
extern float gPadRX_d18b10;            // 0xd18b10
extern float gPadRY_d18b14;            // 0xd18b14
extern float gPadLX_d18b18;            // 0xd18b18
extern float gPadLY_d18b1c;            // 0xd18b1c

// Flag bit set by each mask in gPadMask_94db2c, in table order.
static const unsigned kPadFlag[14] = {0x2, 0x1, 0x4, 0x8, 0x800, 0x100, 0x10, 0x20, 0x1000, 0x4000, 0x8000, 0x2000, 0x200, 0x400};

// XInput state to the pad flags (buttons, triggers over a threshold, shift keys) and the stick
// values. Returns 1. The pad index is unused.
// 0x77bf30
int Func_77bf30(int, XINPUT_STATE* st) {
    if (gPadFirst_bfd4e0 == 1) {
        gPadPrev_bfd704 = 0;
        gPadCur_bfd708 = 0;
        gPadFirst_bfd4e0 = 0;
    } else
        gPadPrev_bfd704 = gPadCur_bfd708;
    gPadValid_bfd70c = 1;

    gPadLX_d18b18 = (float)(st->Gamepad.sThumbLX * g_8a1cf8);
    gPadLY_d18b1c = (float)(st->Gamepad.sThumbLY * g_8c05d0);
    gPadRX_d18b10 = (float)(st->Gamepad.sThumbRX * g_8a1cf8);
    gPadRY_d18b14 = (float)(st->Gamepad.sThumbRY * g_8a1cf8);

    unsigned cur = 0;
    for (int i = 0; i < 14; i++)
        if (gPadMask_94db2c[i] & st->Gamepad.wButtons)
            cur |= kPadFlag[i];
    // triggers: the comparisons as the asm makes them (LT/K1 <= K2 sets 0x40, RT/K1 > K2 sets 0x80)
    if (g_8a30c0 >= st->Gamepad.bLeftTrigger / g_8a3248)
        cur |= 0x40;
    if (st->Gamepad.bRightTrigger / g_8a3248 > g_8a30c0)
        cur |= 0x80;
    gPadCur_bfd708 = cur;

    // Shift keys: entry 4 (0x800) down sends 0x1c, up sends 0x1d, key code 1000.
    int key;
    if (gPadMask_94db2c[4] & st->Gamepad.wButtons) {
        if (!(gPadPrev_bfd704 & 0x800)) {
            key = 1000;
            SendKeyboardEvent(0x1c, &key);
        }
    } else if (gPadPrev_bfd704 & 0x800) {
        key = 1000;
        SendKeyboardEvent(0x1d, &key);
    }
    return 1;
}
