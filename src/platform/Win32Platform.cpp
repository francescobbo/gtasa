// Boundary: unproven (objmap low confidence): Win32 wrappers, video mode list, CPU and sound-card detection in one
// run. The dynamic initialisers 0x89d0c0-0x89e160 (pool, heap and static globals) are in one sequence.
#include "App.h"
#include "Text.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include <strmif.h> // FILTER_STATE
#include <control.h> // IMediaControl
#include "Movie.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwCamera.h"
#include "RwRaster.h"
#include "RwImage.h"
#include "RwVideoMode.h"
#include "RwGlobals.h"
#include "RwCamera.h"
#include "StaticObjects.h"
#include "MemoryHeap.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Vector2D.h"
#include "PsGlobal.h"
#include "rw_api.h"
#include "utils.h"
#include "MenuMgr.h"
// Ownership inferred from monotone data order; see build/global-ownership/batch02/plan.json.
int gUseDefaultVideoMode = 1; // 0x94db14 name by behaviour: look for 800x600x32 fullscreen until the menu takes the mode
int gWindowActive = 1; // 0x94db20
const char* gWindowClassName = "Grand theft auto San Andreas"; // 0x94db28 -> "Grand theft auto San Andreas": lpszClassName of RegisterClassA (0x77ce10)
unsigned gXInputButtonMasks[14] = {4096, 8192, 16384, 32768, 16, 32, 256, 512, 1, 2, 4, 8, 64, 128}; // 0x94db2c name: XINPUT_GAMEPAD_* button bits
IMediaEventEx* gMediaEvent; // 0xd1dc3c name: its DirectShow interface
IVideoWindow* gVideoWindow; // 0xd1dc40 name: its DirectShow interface
IMediaSeeking* gMediaSeeking; // 0xd1dc44 name: its DirectShow interface


// Unit 0x778f60-0x77aab0 (split from Entity/Vehicle/VehicleRender.cpp; start: at or before 0x778f60, which is inlined into
// 0x778fa0 (same object); objmap boundary 0x778fa0 low, floating 0x778d30-; docs/binary-facts.md: the
// WinMain object starts at or before 0x778fa0): small Windows API wrappers. Names from the API semantics.
// Same objects as in SingleInstance.cpp (shared header once WinMain.cpp is finished).
const char* gWindowTitle; // 0xca3dac
void SetupBackBufferVertex();              // (RealTimeShadow.cpp)
// Opens the path for reading with FILE_FLAG_BACKUP_SEMANTICS (works for directories); if that
// fails, CreateDirectoryA creates it.
// 0x778f60
void EnsureDirectoryExists(const char* path) {
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                           FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        CreateDirectoryA(path, NULL);
        return;
    }
    CloseHandle(h);
}

char gUserFilesDir[256]; // 0xd1deb0
char gGalleryDir[256]; // 0xd1ddb0
char gUserTracksDir[256]; // 0xd1dcb0

// "My Documents" (Explorer Shell Folders\Personal) + "\\GTA San Andreas User Files", created if
// missing, plus its "\\Gallery" and "\\User Tracks" subfolders; "data" if the registry lookup fails.
// 0x778fa0
char* GetUserFilesDir() {
    HKEY key = NULL;
    DWORD type, size;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders",
                      0, KEY_READ, &key) == ERROR_SUCCESS) {
        size = 256;
        if (RegQueryValueExA(key, "Personal", NULL, &type, (BYTE*)gUserFilesDir, &size) == ERROR_SUCCESS) {
            RegCloseKey(key);
            strcat(gUserFilesDir, "\\GTA San Andreas User Files");
            EnsureDirectoryExists(gUserFilesDir);
            strcpy(gGalleryDir, gUserFilesDir);
            strcat(gGalleryDir, "\\Gallery");
            EnsureDirectoryExists(gGalleryDir);
            strcpy(gUserTracksDir, gUserFilesDir);
            strcat(gUserTracksDir, "\\User Tracks");
            EnsureDirectoryExists(gUserTracksDir);
            return gUserFilesDir;
        }
        RegCloseKey(key);
    }
    strcpy(gUserFilesDir, "data");
    return gUserFilesDir;
}

// SetWindowTextA on the main window (the HWND used by IsAlreadyRunning).
// 0x779190
void SetMainWindowText(const char* text) { SetWindowTextA(gRsGlobalPs->hWnd, text); }

// MessageBoxA with the window title as caption, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST.
// 0x7791b0
int ShowErrorMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST); }

// Same with MB_ICONWARNING.
// 0x7791d0
int ShowWarningMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONWARNING | MB_TASKMODAL | MB_TOPMOST); }

extern volatile bool gLoadingInited;             // 0xc36428 volatile as in menu/LoadingScreen.cpp (register load + test)

int RsEventHandler(int msg, void* arg);    // 0x637a10: event dispatcher
// begins the main camera's update (the argument is unused); on failure sends event 0x26
// 0x7791f0
int CameraBeginUpdate_7791f0(RwCamera* unused) {
    if (!RwCameraBeginUpdate(gRwCamera)) {
        RsEventHandler(0x26, 0);
        return 0;
    }
    return 1;
}

// 0x779500
char Func_779500() { return '\\'; }

// Shows the camera's frame in the window; flag 1 when 0xc33984 is set or the loading screens are up.
// 0x779220
RwCamera* ShowCameraRaster(RwCamera* cam) {
    if (gMenu.m_bPrefsFrameLimiter || gLoadingInited)
        return RwCameraShowRaster(cam, gRsGlobalPs->hWnd, 1);
    else
        return RwCameraShowRaster(cam, gRsGlobalPs->hWnd, 0);
}

// timeGetTime with the timer resolution raised to its minimum period around the call.
// 0x779260
DWORD GetTimeMsPrecise() {
    TIMECAPS tc;
    timeGetDevCaps(&tc, sizeof(tc));
    timeBeginPeriod(tc.wPeriodMin);
    DWORD t = timeGetTime();
    timeEndPeriod(tc.wPeriodMin);
    return t;
}


// Copies the screen-sized surface (32-bit, from 0x82e5a0's raster) into a new image, rotating each
// pixel's bytes and setting alpha to 0xff. Size is the window client size (0 if no window).
// Draft: vtable slots are cast by hand (LockRect = slot 13, unverified).
// 0x7792a0
RwImage* psGrabScreen(RwCamera* unused) {
    IDirect3DDevice9* obj = (IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice();
    int size[2]; // [0] width, [1] height
    D3DDISPLAYMODE mode;
    obj->GetDisplayMode(0, &mode);
    size[0] = mode.Width;
    size[1] = mode.Height;
    IDirect3DSurface9* surf = 0;
    obj->CreateOffscreenPlainSurface(size[0], size[1], (D3DFORMAT)0x15, D3DPOOL_SYSTEMMEM, &surf, 0);
    obj->GetFrontBufferData(0, surf);
    D3DLOCKED_RECT locked;
    RECT rc;
    if (gRsGlobalPs->fullScreen == 0) {
        GetWindowRect(gRsGlobalPs->hWnd, &rc);
        size[1] = rc.bottom - rc.top;
        size[0] = rc.right - rc.left;
        surf->LockRect(&locked, &rc, D3DLOCK_READONLY);
    } else {
        surf->LockRect(&locked, 0, D3DLOCK_READONLY);
    }
    unsigned char* row = (unsigned char*)locked.pBits;
    RwImage* img = RwImageCreate(size[0], size[1], 0x20);
    if (!img)
        return 0;
    RwImageAllocatePixels(img);
    unsigned char* dst = img->cpPixels;
    for (unsigned y = 0; y < (unsigned)size[1]; y++) {
        unsigned char* p = row + 1;
        for (unsigned x = 0; x < (unsigned)size[0]; x++, p += 4, dst += 4) {
            dst[0] = p[1];
            dst[1] = p[0];
            dst[2] = p[-1];
            dst[3] = 0xff;
        }
        row += locked.Pitch;
    }
    return img;
}

// ShowCursor passthrough.
// 0x7793d0
void ShowMouseCursor(BOOL show) { ShowCursor(show); }

// Puts the mouse cursor at the client position (truncated) and keeps it in the platform state
// (+0xc, +0x10).
// 0x7793e0
void SetMousePosition(CVector2D* v) {
    POINT pt;
    pt.x = (int)v->x;
    pt.y = (int)v->y;
    ClientToScreen(gRsGlobalPs->hWnd, &pt);
    SetCursorPos(pt.x, pt.y);
    int x = (int)v->x, y = (int)v->y;
    gRsGlobalPs->lastMousePosX = (float)x;
    gRsGlobalPs->lastMousePosY = (float)y;
}

void* MemCalloc(size_t n, size_t size, RwUInt32 hint); // 0x7786b0
RwMemoryFunctions gMemoryFunctions = {RwMalloc, RwFree, RwRealloc, MemCalloc}; // 0x94db78 the engine's memory functions (name: psGetMemoryFunctions returns it) (passed to 0x8279b0 by 0x637b20)

// name: Android skeleton RsRwInitialize: RwEngineInit(psGetMemoryFunctions(), ...)
// 0x779510
RwMemoryFunctions* psGetMemoryFunctions() { return &gMemoryFunctions; }

// name: Android RsRwInitialize order, returns TRUE
// 0x779520
int psInstallFileSystem() { return 1; }

// name: Android RsRwInitialize order
// 0x779530
void psNativeTextureSupport() { RwD3D9DeviceSupportsDXTTexture(); }


// Copy of a path (RenderWare engine strlen/strcpy/strchr table) with every '/' turned into '\\'.
// Returns the copy, or 0 when RwMalloc fails.
// 0x779460
char* CopyPathWithBackslashes_779460(const char* path) {
    char* p = (char*)RwMalloc(gRwEngineInstance->stringFuncs.vecStrlen(path) + 1, 0);
    if (p) {
        gRwEngineInstance->stringFuncs.vecStrcpy(p, path);
        char* s = gRwEngineInstance->stringFuncs.vecStrchr(p, '/');
        while (s) {
            *s = '\\';
            s = gRwEngineInstance->stringFuncs.vecStrchr(p, '/');
        }
    }
    return p;
}

// Engine table +0x138 (free) on a non-null pointer.
// 0x7794e0
void LayoutBulkCall_7794e0(void* p) {
    if (p)
        gRwEngineInstance->memoryFuncs.rwfree(p);
}

// OutputDebugStringA on the message, then a newline (the first argument is unused).
// 0x779540
void DebugOutputLine_779540(void* unused, const char* msg) {
    OutputDebugStringA(msg);
    OutputDebugStringA("\n");
}

extern int gScreenH;                 // 0xca3db4: window height
extern const char* gWindowClassName; // 0x94db28

// The main window: WS_OVERLAPPEDWINDOW sized so the client area is width x height.
// 0x779560
HWND CreateMainWindow(HINSTANCE hInstance) {
    RECT rc;
    rc.top = 0;
    rc.left = 0;
    rc.right = gScreenW;
    rc.bottom = gScreenH;
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    return CreateWindowExA(0, gWindowClassName, gWindowTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, hInstance, NULL);
}

extern const GUID gIID_IDirectDraw7 = {0x15e65ec0, 0x3b9c, 0x11d2, {0xb9, 0x2f, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b}}; // 0x8a2edc: IID_IDirectDraw7 {15e65ec0-3b9c-11d2-b92f-00609797ea5b}

// IDirectDraw7::GetAvailableVidMem for DDSCAPS_VIDEOMEMORY; HRESULT.
// 0x7795e0
HRESULT GetVideoMemory(DWORD* total, DWORD* avail) {
    LPDIRECTDRAW7 dd;
    HRESULT hr = DirectDrawCreateEx(NULL, (void**)&dd, gIID_IDirectDraw7, NULL);
    if (FAILED(hr))
        return hr;
    DDSCAPS2 caps = {};
    caps.dwCaps = DDSCAPS_VIDEOMEMORY;
    hr = dd->GetAvailableVidMem(&caps, total, avail);
    dd->Release();
    return hr;
}

typedef HRESULT(WINAPI* DirectDrawCreateExFn)(GUID* guid, void** dd, REFIID iid, IUnknown* outer);

// DirectX version from what loads: DDRAW.DLL + DirectDrawCreateEx (else 0), D3D8.DLL (else 0x700),
// dpnhpast.dll (else 0x800), D3D9.DLL (else 0x801), else 0x900. Messages from the strings.
// 0x779640
unsigned GetDirectXVersion() {
    HMODULE ddraw = LoadLibraryA("DDRAW.DLL");
    if (!ddraw) {
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary DDraw\r\n");
        return 0;
    }
    DirectDrawCreateExFn create = (DirectDrawCreateExFn)GetProcAddress(ddraw, "DirectDrawCreateEx");
    if (!create) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't GetProcAddress DirectDrawCreateEx\r\n");
        return 0;
    }
    IDirectDraw7* dd;
    if (FAILED(create(NULL, (void**)&dd, gIID_IDirectDraw7, NULL))) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't DirectDrawCreateEx\r\n");
        return 0;
    }
    dd->Release();
    HMODULE d3d8 = LoadLibraryA("D3D8.DLL");
    if (!d3d8) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary D3D8.DLL\r\n");
        return 0x700;
    }
    HMODULE dpnh = LoadLibraryA("dpnhpast.dll");
    if (!dpnh) {
        FreeLibrary(dpnh); // sic: NULL
        FreeLibrary(ddraw);
        FreeLibrary(d3d8);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary dpnhpast.dll\r\n");
        return 0x800;
    }
    HMODULE d3d9 = LoadLibraryA("D3D9.DLL");
    if (!d3d9) {
        FreeLibrary(dpnh);
        FreeLibrary(ddraw);
        FreeLibrary(d3d8);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary D3D9.DLL\r\n");
        return 0x801;
    }
    FreeLibrary(dpnh);
    FreeLibrary(ddraw);
    FreeLibrary(d3d8);
    FreeLibrary(d3d9);
    return 0x900;
}

void DebugPrintf(const char* fmt, ...); // 0x421900: empty debug printf
char gCpuVendor[13] = "UnknownVendr"; // 0x94db88 CPUID leaf 0 vendor string (ebx, edx, ecx)

// CPUID: vendor string and MMX / SSE / 3DNow! flags, only reported through the debug printf.
// 0x779800
void DetectCpu() {
    unsigned features, extFeatures;
#ifdef GTA_PORT
    features = extFeatures = 0; // no x86 feature flags
    strcpy(gCpuVendor, "arm64");
#else
    __asm {
        mov eax, 1
        cpuid
        mov features, edx
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000000
        jbe noext
        mov eax, 0x80000001
        cpuid
        mov extFeatures, edx
        jmp done
    noext:
        xor eax, eax
        mov extFeatures, eax
    done:
        xor eax, eax
        cpuid
        mov dword ptr gCpuVendor, ebx
        mov dword ptr gCpuVendor + 4, edx
        mov dword ptr gCpuVendor + 8, ecx
    }
#endif
    DebugPrintf("Running on a %s", gCpuVendor);
    if (features & 0x800000)
        DebugPrintf("with MMX");
    if (features & 0x2000000)
        DebugPrintf("with SSE");
    if (extFeatures & 0x80000000)
        DebugPrintf("with 3DNow");
}

// CoInitialize, then a DirectSound8 device must report its caps: 1 if so.
// 0x7798b0
int HaveSoundCard() {
    int ok = 1;
    CoInitialize(NULL);
    LPDIRECTSOUND8 ds;
    if (FAILED(DirectSoundCreate8(NULL, &ds, NULL)))
        return 0;
    DSCAPS caps;
    caps.dwSize = sizeof(caps);
    if (ds->GetCaps(&caps))
        ok = 0;
    ds->Release();
    return ok;
}

extern DWORD gVideoMem;                           // 0xd18ae0: total video memory (0x7795e0)
char** gModeNames; // 0xd1dc30 per video mode, its "W X H X D" name or NULL if unusable
int gModeNamesSub = -1; // 0x94db98 subsystem the list was made for

// Frees the mode name list.
// name: Android RsEventHandler rsTERMINATE -> RsTerminate -> psTerminate (empty)
// 0x779910
void psTerminate() {}


// Adds each video mode that is at least 640x480 with a known aspect to the combo box, with its
// "W x H x D (FULLSCREEN|WIDESCREEN)" text and the mode index as item data.
// 0x779990
void Func_779990(HWND combo) {
    int count = RwEngineGetNumVideoModes();
    for (int i = 0; i < count; i++) {
        RwVideoMode vm;
        RwEngineGetVideoModeInfo(&vm, i);
        if ((vm.flags & 1) && vm.width > 0x27f && vm.height > 0x1df) {
            float aspect = (float)vm.height / (float)vm.width;
            printf("%f\n", aspect);
            if (aspect == 0.75f || aspect == 0.6f || aspect == 0.625f || aspect == 0.5625f) {
                char buf[100];
                const char* suffix = aspect == 0.75f ? "(FULLSCREEN)" : "(WIDESCREEN)";
                gRwEngineInstance->stringFuncs.vecSprintf(buf, "%lu x %lu x %lu %s",
                                                                                                 vm.width, vm.height, vm.depth, suffix);
                WPARAM idx = SendMessageA(combo, CB_ADDSTRING, 0, (LPARAM)(intptr_t)buf);
                SendMessageA(combo, CB_SETITEMDATA, idx, i);
            }
        }
    }
}

// Thunk: tail-jumps to RwEngineGetNumVideoModes (0x827500).
#ifdef GTA_PORT
int Func_779ac0() { return RwEngineGetNumVideoModes(); }
#else
// 0x779ac0 target: ?Func_779ac0@@YAHXZ
__declspec(naked) int Func_779ac0() {
    __asm { jmp RwEngineGetNumVideoModes }
}
#endif

// 0x779ad0
int FreeVideoModeNames() {
    int n = RwEngineGetNumVideoModes();
    if (gModeNames) {
        for (int i = 0; i < n; i++)
            gRwEngineInstance->memoryFuncs.rwfree(gModeNames[i]);
        gRwEngineInstance->memoryFuncs.rwfree(gModeNames);
        gModeNames = 0;
    }
    return 1;
}

// Usable video modes: fullscreen, at least 640x480, aspect (h/w) 3/4, 0.6, 5/8 or 9/16, and (except
// 640x480) leaving more than 0xb4000 * 64 bytes of video memory after one frame buffer.
// 0x779b40
char** GetVideoModeNames() {
    if (gModeNames) {
        if (gModeNamesSub == RwEngineGetCurrentSubSystem())
            return gModeNames;
        FreeVideoModeNames();
    }
    gModeNamesSub = RwEngineGetCurrentSubSystem();
    int n = RwEngineGetNumVideoModes();
    // sic: the original assumes both allocations succeed.
    gModeNames = (char**)MemCalloc(n, sizeof(char*), 0);
    for (int i = 0; i < n; i++) {
        RwVideoMode vm;
        RwEngineGetVideoModeInfo(&vm, i);
        if (vm.flags & 1) {
            float aspect = (float)vm.height / vm.width;
#ifdef GTA_PORT
            // any aspect: the display's own size (a laptop panel is none of the four below) must be in the list
            (void)aspect;
            if (vm.width >= 640 && vm.height >= 480 &&
#else
            if (vm.width >= 640 && vm.height >= 480 &&
                (aspect == 0.75f || aspect == 0.6f || aspect == 0.625f || aspect == 0.5625f) &&
#endif
                ((vm.width == 640 && vm.height == 480) ||
                 (gVideoMem >> 6) - vm.depth * vm.width * vm.height / 8 / 64 > 0xb4000)) {
                char* name = (char*)MemCalloc(100, 1, 0);
                gModeNames[i] = name;
#ifdef GTA_PORT
                gRwEngineInstance->stringFuncs.vecSprintf(name, "%lu X %lu", vm.width, vm.height); // every mode is 32-bit
#else
                gRwEngineInstance->stringFuncs.vecSprintf(name, "%lu X %lu X %lu",
                                                         vm.width, vm.height, vm.depth);
#endif
            } else {
                gModeNames[i] = 0;
            }
        } else {
            gModeNames[i] = 0;
        }
    }
    return gModeNames;
}

// ---- Video device / mode selection. 0x827440..0x827590, 0x82cd40, 0x82cdd0 are RenderWare 3.6
// library calls; their shapes match RwEngineGetNumSubSystems / GetSubSystemInfo /
// GetCurrentSubSystem / SetSubSystem / GetNumVideoModes / GetVideoModeInfo / SetVideoMode
// (from memory, unverified), so they stay unnamed.
int FindRefreshRate(int w, int h, int depth);             // 0x77a130 (below)
INT_PTR CALLBACK VideoModeDialogProc(HWND, UINT, WPARAM, LPARAM); // 0x779ee0: device selection dialog
int gVideoModeSelected; // 0xd1dc5c selection done before
int gNumSubSystems; // 0xd1dc50
RwSubSystemInfo gSubSystems[16]; // 0xd18b20
int gCurSubSystem; // 0xd1dc54
unsigned gDeviceSelectTscHigh; // 0xd1dc64 rdtsc high (name by behaviour: written by SelectVideoDevice, never read)
unsigned gDeviceSelectTscLow; // 0xd1dc68 rdtsc low (name by behaviour, as above)
int gMultipleSubSystems; // 0xd1dc78 more than one subsystem (name by behaviour: RwEngineGetNumSubSystems > 1)
int gVideoMode = -1; // 0x94db24
extern int gUseDefaultVideoMode;                                 // 0x94db14: insist on 800x600x32 fullscreen

bool gMode32Bit; // 0xd1dc28 32-bit mode

extern int gWindowActive;     // 0x94db20: window active (set by the window procedure)
extern int gVideoMode;        // 0x94db24: current video mode
extern int gScreenH;          // 0xca3db4
// 0x779cc0
void Func_779cc0(int mode) {
    RwD3D9ChangeVideoMode(mode);
    SetupBackBufferVertex();
    RwCamera* cam = gRwCamera;
    gScreenW = cam->frameBuffer->width;
    gScreenH = cam->frameBuffer->height;
}

// is the current video mode exclusive (fullscreen)?
// name: behaviour: rwVIDEOMODEEXCLUSIVE bit of the current video mode
// 0x779d00
bool IsVideoModeExclusive() {
    RwVideoMode vm;
    RwEngineGetVideoModeInfo(&vm, gVideoMode);
    unsigned char flags = vm.flags;
    flags &= 1;
    return flags;
}

// Device selection dialog init (WM_INITDIALOG). Dialog handle in eax. Fills the subsystem combo (1000)
// and the video mode combo (0x3e9), selects the saved subsystem and mode, focuses the subsystem combo.
// 0x779d30
static void InitVideoModeDialog(HWND hDlg) {
    HWND cbSub = GetDlgItem(hDlg, 1000);
    HWND cbMode = GetDlgItem(hDlg, 0x3e9);
    for (int i = 0; i < gNumSubSystems; i++) {
        SendMessageA(cbSub, CB_ADDSTRING, 0, (LPARAM)(intptr_t)gSubSystems[i].name);
        SendMessageA(cbSub, CB_SETITEMDATA, i, i);
    }
    SendMessageA(cbSub, CB_SETCURSEL, gCurSubSystem, 0);
    Func_779990(cbMode);
    char** names = GetVideoModeNames();
    if (gVideoMode == -1 && gMenu.m_PrefsResolutionDisp < RwEngineGetNumVideoModes() && names[gMenu.m_PrefsResolutionDisp] != 0) {
        for (int i = 0; i < RwEngineGetNumVideoModes(); i++) {
            if (SendMessageA(cbMode, CB_GETITEMDATA, i, 0) == gMenu.m_PrefsResolutionDisp) {
                gVideoMode = i;
                break;
            }
        }
    } else {
        gVideoMode = RwEngineGetCurrentVideoMode();
    }
    SendMessageA(cbMode, CB_SETCURSEL, gVideoMode, 0);
    SetFocus(cbSub);
}

// 0x77a0f0
bool IsForegroundApp() {
    if (gWindowActive != 0) return true;
    return false;
}

int gAppActive; // 0xd1dc4c name by behaviour: IsAppActive's flag, set while WinMain runs the foreground loop
// 0x77a100
bool IsAppActive() {
    if (gAppActive != 0) return true;
    return false;
}

// Lowest refresh rate >= 60 Hz the current adapter offers for w x h at the depth's format
// (32: X8R8G8B8, 24: R8G8B8, else R5G6B5); 0 if one reports 0 Hz, -1 if none.
// 0x77a130
int FindRefreshRate(int w, int h, int depth) {
    IDirect3D9* d3d = Direct3DCreate9(D3D_SDK_VERSION);
    UINT best = 0x7fffffff;
    D3DFORMAT fmt = depth == 32 ? D3DFMT_X8R8G8B8 : depth == 24 ? D3DFMT_R8G8B8
                                                                : D3DFMT_R5G6B5;
    int n = d3d->GetAdapterModeCount(gCurSubSystem, fmt);
    for (int i = 0; i < n; i++) {
        D3DDISPLAYMODE m;
        d3d->EnumAdapterModes(gCurSubSystem, fmt, i, &m);
        if (m.Width == (UINT)w && m.Height == (UINT)h && m.Format == fmt) {
            if (m.RefreshRate == 0) {
                d3d->Release();
                return 0;
            }
            if (m.RefreshRate < best && m.RefreshRate >= 60)
                best = m.RefreshRate;
        }
    }
    d3d->Release();
    return best == 0x7fffffff ? -1 : best;
}

// Event 0x17 default: picks the device (dialog 0x68 if there are several) and the video mode
// (the saved one if usable, else the first 800x600x32 fullscreen one), sets it; fullscreen modes
// set the window size and refresh rate.
// 0x77a220
int SelectVideoDevice() {
    HWND hWnd;
    HINSTANCE hInst;
    if (!gVideoModeSelected) {
        hWnd = gRsGlobalPs->hWnd;
        hInst = gRsGlobalPs->hInstance;
        gNumSubSystems = RwEngineGetNumSubSystems();
        if (!gNumSubSystems)
            return 0;
        if (gNumSubSystems > 16)
            gNumSubSystems = 16;
        for (int i = 0; i < gNumSubSystems; i++)
            RwEngineGetSubSystemInfo(&gSubSystems[i], i);
        gCurSubSystem = RwEngineGetCurrentSubSystem();
#ifdef GTA_PORT
        unsigned long long tsc = __builtin_readcyclecounter();
        gDeviceSelectTscHigh = (unsigned)(tsc >> 32);
        gDeviceSelectTscLow = (unsigned)tsc;
#else
        __asm {
            mov edx, gDeviceSelectTscHigh
            mov eax, gDeviceSelectTscLow
            rdtsc
            mov gDeviceSelectTscHigh, edx
            mov gDeviceSelectTscLow, eax
        }
#endif
    }
    RwVideoMode vm;
    if (gNumSubSystems > 1) {
        gMultipleSubSystems = 1;
        if (!gVideoModeSelected && !DialogBoxParamA(hInst, MAKEINTRESOURCEA(0x68), hWnd, VideoModeDialogProc, 0))
            return 0;
        if (!RwEngineSetSubSystem(gCurSubSystem))
            return 0;
        RwEngineGetVideoModeInfo(&vm, gVideoMode);
    } else {
        gMultipleSubSystems = 0;
        if (!RwEngineSetSubSystem(gCurSubSystem))
            return 0;
        if (!gVideoModeSelected) {
            char** usable = GetVideoModeNames();
            // sic: indexes the saved mode before checking it, with no bounds test.
            if (usable[gMenu.m_PrefsResolutionDisp] && gMenu.m_PrefsResolutionDisp) {
                gMenu.m_PrefsResolution = gMenu.m_PrefsResolutionDisp;
                gVideoMode = gMenu.m_PrefsResolutionDisp;
            } else {
                bool found = false;
                while (!found) {
                    if (gVideoMode >= RwEngineGetNumVideoModes()) {
                        MessageBoxA(NULL, "Cannot find 800x600x32 video mode", "GTA: San Andreas", 0);
                        return 0;
                    }
                    RwEngineGetVideoModeInfo(&vm, gVideoMode);
#ifdef GTA_PORT
                    // no saved resolution: the display's native size, 32-bit (mode 0 is the desktop's size, not exclusive)
                    RwVideoMode desktop;
                    RwEngineGetVideoModeInfo(&desktop, 0);
                    if (!gUseDefaultVideoMode ||
                        (vm.width == desktop.width && vm.height == desktop.height && vm.depth == 32 && (vm.flags & 1)))
#else
                    if (!gUseDefaultVideoMode ||
                        (vm.width == 800 && vm.height == 600 && vm.depth == 32 && (vm.flags & 1)))
#endif
                        found = true;
                    else
                        gVideoMode++;
                }
            }
        }
        RwEngineGetVideoModeInfo(&vm, gVideoMode);
    }
    gMenu.m_nCurrentScreenItem = 0;
    if (!RwEngineSetVideoMode(gVideoMode))
        return 0;
    if (vm.flags & 1) {
        DebugPrintf("%dx%dx%d", vm.width, vm.height, vm.depth);
        int rr = FindRefreshRate(vm.width, vm.height, vm.depth);
        if (rr != -1) {
            DebugPrintf("refresh %d", rr);
            RwD3D9EngineSetRefreshRate(rr);
        }
        if (vm.flags & 1) {
            gScreenW = vm.width;
            gScreenH = vm.height;
            gRsGlobalPs->fullScreen = 1;
        }
    }
    if (vm.depth == 32)
        gMode32Bit = true;
    RwD3D9EngineSetMultiSamplingLevels(gMenu.m_PrefsAntiAliasing);
    return 1;
}

// Splits the command line at unquoted whitespace (<= ' '); quotes around an argument are dropped.
// One malloc holds the pointer array and a copy of the string; *argc gets the count.
// 0x77a520
char** ParseCommandLine(char* cmd, int* argc) {
    int i;
    int count = 0;
    int len = strlen(cmd);
    int inQuote = 0;
    int inArg = 0;
    for (i = 0; i <= len; i++) {
        if (cmd[i] == '"')
            inQuote = !inQuote;
        if (((unsigned char)cmd[i] <= ' ' && !inQuote) || i == len) {
            if (inArg) {
                inArg = 0;
                count++;
            }
        } else if (!inArg)
            inArg = 1;
    }
    char** argv = (char**)malloc(len + count * sizeof(char*) + 1);
    char* buf = (char*)(argv + count);
    char** out = argv;
    strcpy(buf, cmd);
    inArg = 0;
    inQuote = 0;
    for (i = 0; i <= len; i++) {
        if (cmd[i] == '"')
            inQuote = !inQuote;
        if (((unsigned char)cmd[i] <= ' ' && !inQuote) || i == len) {
            if (inArg) {
                if (buf[i - 1] == '"')
                    buf[i - 1] = 0;
                else
                    buf[i] = 0;
                inArg = 0;
            }
        } else if (!inArg && cmd[i] != '"') {
            *out++ = &buf[i];
            inArg = 1;
        }
    }
    *argc = count;
    return argv;
}

void Func_54d6a0();           // 0x54d6a0 (Pad.cpp)
void Func_54d6c0();           // 0x54d6c0
void Func_54d6e0();           // 0x54d6e0
void Func_54d700();           // 0x54d700
extern CText gText;           // 0x949960

// Language detection from GetSystemDefaultLCID / GetUserDefaultLCID / GetKeyboardLayout (primary
// language ids 7 German, 0xa Spanish, 0xc French, 0x10 Italian; 9 English as the fallback).
// 0x77a670
void DetectLanguage() {
    Func_54d6a0();
    int sys = GetSystemDefaultLCID() & 0x3ff;
    int user = GetUserDefaultLCID() & 0x3ff;
    int kb = (intptr_t)GetKeyboardLayout(0) & 0x3ff;
    GetSystemDefaultLCID();
    int sub = (WORD)GetUserDefaultLCID() >> 10;
    GetKeyboardLayout(0);
    Func_54d6c0();
    if (sys == 7 || user == 7 || kb == 7)
        Func_54d700();
    if (sys == 0xc || user == 0xc || kb == 0xc)
        Func_54d6e0();
    int lang;
    if (user == 7 || user == 0xc || user == 0xa || user == 0x10)
        lang = user;
    else
        lang = sub == 3 ? -99 : 9; // sic? sublanguage 3 gives no language
    gMenu.OS_Language = sys;
    switch (kb) {
        case 0xc: gMenu.m_PrefsKeyboardLanguage = 1; break;
        case 7: gMenu.m_PrefsKeyboardLanguage = 2; break;
        case 0xa: gMenu.m_PrefsKeyboardLanguage = 4; break;
        case 0x10: gMenu.m_PrefsKeyboardLanguage = 3; break;
        default: gMenu.m_PrefsKeyboardLanguage = 0; break;
    }
    switch (lang) {
        case 0xc: gMenu.m_PrefsLanguage = 1; break;
        case 7: gMenu.m_PrefsLanguage = 2; break;
        case 0xa: gMenu.m_PrefsLanguage = 4; break;
        case 0x10: gMenu.m_PrefsLanguage = 3; break;
        default: gMenu.m_PrefsLanguage = 0; break;
    }
    gText.Unload(0);
    gText.Load(0);
}

// Releases the movie player's interfaces.
// 0x77a8c0
void ReleaseMovieObjects() {
    SAFE_RELEASE(gMediaEvent)
    SAFE_RELEASE(gMediaEvent)
    SAFE_RELEASE(gMediaSeeking)
    SAFE_RELEASE(gMediaControl)
    SAFE_RELEASE(gVideoWindow)
    SAFE_RELEASE(gGraphBuilder)
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float gAccelConstWin32Platform = 0.0004f; // 0x94db04
// 0x89d0c0 target: ??__EgAccelConstX10Win32Platform@@YAXXZ
float gAccelConstX10Win32Platform = gAccelConstWin32Platform * 10.0; // 0xd187fc
float g_94db70 = 0.0004f; // 0x94db70
// 0x89d110 target: ??__Eg_d1dc7c@@YAXXZ
float g_d1dc7c = g_94db70 * 10.0; // 0xd1dc7c

// 0x89d0e0 target: ??__EgPool_d189a8@@YAXXZ
CMemoryHeap gPool_d189a8; // 0xd189a8
// 0x89d0f0 target: ??__EgSmallBlockHeap@@YAXXZ
CMemoryHeap gSmallBlockHeap; // 0xd189f0
// 0x89d100 target: ??__EgPool_d18a38@@YAXXZ
CMemoryHeap gPool_d18a38; // 0xd18a38
// the object is not identifiable: its dtor is empty
// 0x89d130 target: ??__EgStatic_89d130@@YAXXZ
// 0x89e160 target: ??__FgStatic_89d130@@YAXXZ
CStaticLifetimeAnchor gStatic_89d130;

// CPUID leaf 1: feature flags in edx.
// 0x7797b0
unsigned Func_7797b0() {
    unsigned features;
#ifdef GTA_PORT
    features = 0; // no x86 feature flags
#else
    __asm {
        mov eax, 1
        cpuid
        mov features, edx
    }
#endif
    return features;
}

// CPUID extended leaf 0x80000001 edx, or 0 if the CPU has no extended leaves.
// 0x7797d0
unsigned Func_7797d0() {
    unsigned ext;
#ifdef GTA_PORT
    ext = 0; // no extended x86 leaves
#else
    __asm {
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000000
        jbe noext
        mov eax, 0x80000001
        cpuid
        mov ext, edx
        jmp done
    noext:
        xor eax, eax
        mov ext, eax
    done:
    }
#endif
    return ext;
}

// 0x779920
void Func_779920(int topmost) {
    RECT r;
    HWND hWnd = gRsGlobalPs->hWnd;
    GetWindowRect(hWnd, &r);
    if (topmost)
        SetWindowPos(hWnd, HWND_TOPMOST, r.left, r.top, r.right - r.left, r.bottom - r.top, 0);
    else
        SetWindowPos(hWnd, HWND_NOTOPMOST, r.left, r.top, r.right - r.left, r.bottom - r.top, 0);
}

// Calls the object's slot 10 with a pointer to the argument until the argument stops changing
// (the callee can rewrite it).
// name: behaviour: IMediaControl::GetState(10 ms) until the movie reaches the state
// 0x77a010
void WaitForMovieState(int a) {
    int saved = a;
    do {
        gMediaControl->GetState(10, (OAFilterState*)&a);
    } while (saved != a);
}

// Sums the low 24 bits of the 32-bit words in [start, end), unrolled by two, plus the last
// partial word; returns 0 for an empty range. Used for a 24-bit checksum-like walk.
// 0x77a960
int Func_77a960(unsigned int* param_1, unsigned int* param_2) {
    int iVar4 = 0, iVar5 = 0;
    unsigned int uVar3 = 0;
    if (param_1 < param_2) {
        intptr_t iVar2 = (intptr_t)param_2 + (3 - (intptr_t)param_1);
        if (1 < (iVar2 + (iVar2 >> 0x1f & 3)) >> 2) {
            do {
                iVar4 = iVar4 + (int)(*param_1 & 0xffffff);
                unsigned int* puVar1 = param_1 + 1;
                param_1 = param_1 + 2;
                iVar5 = iVar5 + (int)(*puVar1 & 0xffffff);
            } while ((intptr_t)param_1 < (intptr_t)(param_2 + -1));
        }
        if (param_1 < param_2) {
            uVar3 = *param_1 & 0xffffff;
        }
        return iVar4 + iVar5 + (int)uVar3;
    }
    return 0;
}

extern int gQuitFlag; // 0xca3dbc quit flag

// Pumps the thread's window messages: WM_QUIT sets the quit flag, everything else is translated and dispatched.
// name: behaviour: PeekMessage/TranslateMessage/DispatchMessage loop, WM_QUIT -> quit flag
// 0x77aa40
void ProcessWindowMessages() {
    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE | 0x2)) {
        if (msg.message == WM_QUIT)
            gQuitFlag = 1;
        else {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
}

int gTamperKitArmed = 32; // 0x94db10 one-time init flag for the call through 0x8a00d8

// Never called (no call or stored address of 0x77a9d0 or 0x77a960 in the exe): an anti-tamper kit's leftover. It sums
// the 24-bit words of its own code between two inline-asm marks (each stores its own address: `start`, `end`), and
// once calls GetCurrentThread (a no-argument API) with marker values in eax / ecx and &gTamperKitArmed in ebx: a signature
// for a post-build tool. The kit is not identified; the macros are written out as inline asm.
// 0x77a9d0
int Func_77a9d0() {
#ifdef GTA_PORT
    GTA_PORT_TODO("self-check over the original's code bytes between the start/end marks");
#else
    unsigned int* lo = 0;
    unsigned int* hi = 0;
    int sum;
    __asm {
    start:
        push eax
        push ebx
        mov eax, offset start
        lea ebx, lo
        mov [ebx], eax
        pop ebx
        pop eax
        cmp gTamperKitArmed, 0
        je end
        push eax
        push ebx
        push ecx
        lea ebx, gTamperKitArmed
        mov eax, 0x937502a4
        mov ecx, 0xcc2f0ab3
        call GetCurrentThread
        pop ecx
        pop ebx
        pop eax
    end:
        push eax
        push ebx
        mov eax, offset end
        lea ebx, hi
        mov [ebx], eax
        pop ebx
        pop eax
    }
    sum = Func_77a960(lo, hi);
    return sum;
#endif
}

// Declarations for 0x779e40 / 0x77a040 (this unit only).
void Func_779990(HWND combo); // 0x779990: fills the video mode combo (unit not written yet)
extern int gWinMainState;     // 0xd19020: WinMain state

// Subsystem combo (id 1000) and video mode combo (id 0x3e9) of the device selection dialog.
// MSVC passes the dialog handle in eax.
// 0x779e40
static void OnVideoSubsystemChanged(HWND hDlg) {
    HWND cbSub = GetDlgItem(hDlg, 1000);
    GetDlgItem(hDlg, 0x3e9);
    int sel = (int)SendMessageA(cbSub, CB_GETCURSEL, 0, 0);
    if (sel != gCurSubSystem) {
        gCurSubSystem = (int)SendMessageA(cbSub, CB_GETITEMDATA, sel, 0);
        RwEngineSetSubSystem(gCurSubSystem);
        HWND cbMode = GetDlgItem(hDlg, 0x3e9);
        SendMessageA(cbMode, CB_RESETCONTENT, 0, 0);
        Func_779990(cbMode);
        gVideoMode = RwEngineGetCurrentVideoMode();
        SendMessageA(cbMode, CB_SETCURSEL, gVideoMode, 0);
    }
}

// Device selection dialog procedure. WM_INITDIALOG fills it (0x779d30); WM_COMMAND: 1000 changes the
// subsystem, 0x3e9 (selection change) stores the mode, 1 (OK) stores it and ends with 1, 0x3ea
// (cancel) ends with 0. Returns 1 when the command is handled, else 0.
// name: behaviour: DialogBoxParamA procedure of dialog 0x68 (video mode selection)
// 0x779ee0
INT_PTR CALLBACK VideoModeDialogProc(HWND hDlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_INITDIALOG:
            InitVideoModeDialog(hDlg);
            break;
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case 1000:
                    OnVideoSubsystemChanged(hDlg);
                    return TRUE;
                case 1001:
                    if (HIWORD(wParam) == CBN_SELCHANGE) {
                        HWND cbMode = GetDlgItem(hDlg, 1001);
                        int sel = (int)SendMessageA(cbMode, CB_GETCURSEL, 0, 0);
                        gVideoMode = (int)SendMessageA(cbMode, CB_GETITEMDATA, sel, 0);
                    }
                    return TRUE;
                case 1002:
                    if (HIWORD(wParam) == BN_CLICKED)
                        EndDialog(hDlg, 0);
                    return TRUE;
                case IDOK:
                    if (HIWORD(wParam) == BN_CLICKED) {
                        HWND cbMode = GetDlgItem(hDlg, 1001);
                        int sel = (int)SendMessageA(cbMode, CB_GETCURSEL, 0, 0);
                        gVideoMode = (int)SendMessageA(cbMode, CB_GETITEMDATA, sel, 0);
                        EndDialog(hDlg, 1);
                    }
                    return TRUE;
                default:
                    return FALSE;
            }
    }
    return FALSE;
}

// Pumps the movie's events until GetEvent fails; returns the last FreeEventParams result.
// (declared void in WinMain.cpp; the original returns the result in eax)
// name: behaviour: IMediaEventEx GetEvent / FreeEventParams loop
// 0x77a040
int HandleMovieEvents() {
    LONG evCode;
    LONG_PTR p1, p2;
    LONG result = 0;
    HRESULT hr = gMediaEvent->GetEvent(&evCode, &p1, &p2, 0);
    while (hr >= 0) {
        result = gMediaEvent->FreeEventParams(evCode, p1, p2);
        if (evCode == 1) {
            switch (gWinMainState) {
                case 2: gWinMainState = 3; break;
                case 4: gWinMainState = 5; break;
            }
            gMediaEvent->SetNotifyWindow(0, 0, 0);
        }
        hr = gMediaEvent->GetEvent(&evCode, &p1, &p2, 0);
    }
    return (int)result;
}

extern int gSubsystemEventSent; // 0xd1dc48: set to 1 once the subsystem event is sent

// 0x77a490
int Func_77a490(int param1, int param2) {
    gSubsystemEventSent = 0;
    RsEventHandler(0x16, 0);
    gCurSubSystem = param1;
    HWND hwnd = gRsGlobalPs->hWnd;
    gVideoMode = param2;
    gVideoModeSelected = 1;
    if (RsEventHandler(0x15, hwnd) == 0) return 0;
    int rc[4];
    int w = gScreenW;
    int h = gScreenH;
    gSubsystemEventSent = 1;
    gVideoModeSelected = 0;
    rc[0] = 0;
    rc[1] = 0;
    rc[2] = w;
    rc[3] = h;
    RsEventHandler(0, rc);
    return 1;
}

// name: strings pVW->SetWindowPosition / put_MessageDrain
// 0x77a820
int SetVideoWindowPosition() {
    RECT rc;
    GetClientRect(gRsGlobalPs->hWnd, &rc);
    HRESULT hr = gVideoWindow->SetWindowPosition(rc.left, rc.top, rc.right, rc.bottom);
    if (hr < 0) {
        DebugPrintf("pVW->SetWindowPosition() failed/n");
        return hr;
    }
    hr = gVideoWindow->put_MessageDrain((OAHWND)(intptr_t)gRsGlobalPs->hWnd);
    if (hr < 0) {
        DebugPrintf("FAILED(hr=0x%x) in (pVW->put_MessageDrain((OAHWND) PSGLOBAL(window)))\n", hr);
    }
    SetFocus(gRsGlobalPs->hWnd);
    return hr;
}
