#include "Placeable.h"
#include "Text.h"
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
#include "Camera_763d50.h"

// Unit 0x778f60-0x77aab0 (split from platform/unit_70a21d.cpp; start: at or before 0x778f60, which is inlined into
// 0x778fa0 (same object); objmap boundary 0x778fa0 low, floating 0x778d30-; docs/binary-facts.md: the
// WinMain object starts at or before 0x778fa0): small Windows API wrappers. Names from the API semantics.
// Same objects as in unit_77aab0.cpp (shared header once unit_77c230.cpp is finished).
struct CStruct_ca3dc0 {
    HWND hWnd; // +0x0
};
extern const char*     gWindowTitle; // 0xca3dac
extern CStruct_ca3dc0* gApp;    // 0xca3dc0
void Func_7437b0();  // (unit_73eab0.cpp)
extern void* gRwCamera;             // 0xca3da8: main camera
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

extern char gUserFilesDir[256];  // 0xd1deb0
extern char gGalleryDir[256];    // 0xd1ddb0
extern char gUserTracksDir[256]; // 0xd1dcb0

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
void SetMainWindowText(const char* text) { SetWindowTextA(gApp->hWnd, text); }

// MessageBoxA with the window title as caption, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST.
// 0x7791b0
int ShowErrorMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST); }

// Same with MB_ICONWARNING.
// 0x7791d0
int ShowWarningMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONWARNING | MB_TASKMODAL | MB_TOPMOST); }

int  Func_822b80(void* cam, HWND wnd, int vsync); // 0x822b80 (RenderWare): camera show raster
extern bool gField_c33984; // 0xc33984: frame limiter / vsync setting?
extern bool gLoadingInited; // 0xc36428

void* RwCameraBeginUpdate(void* cam); // 0x8229a0 (RenderWare)
int Func_637a10(int msg, int arg);           // 0x637a10: event dispatcher
// begins the main camera's update (the argument is unused); on failure sends event 0x26
// 0x7791f0
int CameraBeginUpdate_7791f0(void* unused) {
    if (!RwCameraBeginUpdate(gRwCamera)) {
        Func_637a10(0x26, 0);
        return 0;
    }
    return 1;
}

// 0x779500
char Func_779500() { return '\\'; }

// Shows the camera's frame in the window; flag 1 when 0xc33984 is set or the loading screens are up.
// 0x779220
int ShowCameraRaster(void* cam) {
    return Func_822b80(cam, gApp->hWnd, gField_c33984 || gLoadingInited ? 1 : 0);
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

// ShowCursor passthrough.
// 0x7793d0
void ShowMouseCursor(BOOL show) { ShowCursor(show); }

struct CVector2_7793e0 { float x, y; };

// Puts the mouse cursor at the client position (truncated) and keeps it in the platform state
// (+0xc, +0x10).
// 0x7793e0
void SetMousePosition(CVector2_7793e0* v) {
    POINT pt;
    pt.x = (int)v->x;
    pt.y = (int)v->y;
    ClientToScreen(gApp->hWnd, &pt);
    SetCursorPos(pt.x, pt.y);
    int x = (int)v->x, y = (int)v->y;
    ((float*)gApp)[3] = (float)x;
    ((float*)gApp)[4] = (float)y;
}

extern char gField_94db78[]; // 0x94db78: passed to 0x8279b0 by 0x637b20
void Func_82e480();          // 0x82e480

// 0x779510
void* Func_779510() { return gField_94db78; }

// 0x779520
int Func_779520() { return 1; }

// 0x779530
void Func_779530() { Func_82e480(); }

extern char* gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table)
void* RwMalloc(int size, int hint); // 0x778660

// Copy of a path (RenderWare engine strlen/strcpy/strchr table) with every '/' turned into '\\'.
// Returns the copy, or 0 when RwMalloc fails.
// 0x779460
char* CopyPathWithBackslashes_779460(const char* path) {
    char* p = (char*)RwMalloc((*(int (**)(const char*))(gRwEngineInstance + 0x120))(path) + 1, 0);
    if (p) {
        (*(void (**)(char*, const char*))(gRwEngineInstance + 0xf8))(p, path);
        char* s = (*(char* (**)(char*, int))(gRwEngineInstance + 0x10c))(p, '/');
        while (s) {
            *s = '\\';
            s = (*(char* (**)(char*, int))(gRwEngineInstance + 0x10c))(p, '/');
        }
    }
    return p;
}

// Engine table +0x138 (free) on a non-null pointer.
// 0x7794e0
void LayoutBulkCall_7794e0(int p) {
    if (p)
        (*(void (**)(int))(gRwEngineInstance + 0x138))(p);
}

// OutputDebugStringA on the message, then a newline (the first argument is unused).
// 0x779540
void DebugOutputLine_779540(void* unused, const char* msg) {
    OutputDebugStringA(msg);
    OutputDebugStringA("\n");
}

extern int         gField_ca3db0;    // 0xca3db0: window width
extern int         gScreenH;    // 0xca3db4: window height
extern const char* gWindowClassName; // 0x94db28

// The main window: WS_OVERLAPPEDWINDOW sized so the client area is width x height.
// 0x779560
HWND CreateMainWindow(HINSTANCE hInstance) {
    RECT rc;
    rc.top = 0;
    rc.left = 0;
    rc.right = gField_ca3db0;
    rc.bottom = gScreenH;
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    return CreateWindowExA(0, gWindowClassName, gWindowTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, hInstance, NULL);
}

extern const GUID gIID_IDirectDraw7; // 0x8a2edc: IID_IDirectDraw7 {15e65ec0-3b9c-11d2-b92f-00609797ea5b}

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

typedef HRESULT (WINAPI* DirectDrawCreateExFn)(GUID* guid, void** dd, REFIID iid, IUnknown* outer);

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
    IUnknown* dd;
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

void Func_421900(const char* fmt, ...); // 0x421900: empty debug printf
extern char gCpuVendor[13]; // 0x94db88: CPUID leaf 0 vendor string (ebx, edx, ecx)

// CPUID: vendor string and MMX / SSE / 3DNow! flags, only reported through the debug printf.
// 0x779800
void DetectCpu() {
    unsigned features, extFeatures;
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
    Func_421900("Running on a %s", gCpuVendor);
    if (features & 0x800000)
        Func_421900("with MMX");
    if (features & 0x2000000)
        Func_421900("with SSE");
    if (extFeatures & 0x80000000)
        Func_421900("with 3DNow");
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

struct CVideoMode { int width, height, depth, flags, refRate, format; }; // flags & 1: fullscreen (exclusive)
int  Func_8274a0();                        // 0x8274a0: current subsystem
int  NumVideoModes();                        // 0x827500: number of video modes
void Func_827530(CVideoMode* vm, int i);   // 0x827530: video mode info
void Func_827530(CVideoMode_763d50* vm, int i);    // 0x827530 (RenderWare): video mode info (overload used by 0x779d00)
extern DWORD gVideoMem;                    // 0xd18ae0: total video memory (0x7795e0)
extern char*  gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table: +0xf0 sprintf, +0x138 free)
extern char** gModeNames;        // 0xd1dc30: per video mode, its "W X H X D" name or NULL if unusable
extern int    gModeNamesSub;     // 0x94db98: subsystem the list was made for
void* MemCalloc(size_t n, size_t size, int hint); // 0x7786b0 (below)

// Frees the mode name list.
// 0x779910
void Func_779910() {}

// 0x779ad0
int FreeVideoModeNames() {
    int n = NumVideoModes();
    if (gModeNames) {
        for (int i = 0; i < n; i++)
            (*(void (**)(void*))(gRwEngineInstance + 0x138))(gModeNames[i]);
        (*(void (**)(void*))(gRwEngineInstance + 0x138))(gModeNames);
        gModeNames = 0;
    }
    return 1;
}

// Usable video modes: fullscreen, at least 640x480, aspect (h/w) 3/4, 0.6, 5/8 or 9/16, and (except
// 640x480) leaving more than 0xb4000 * 64 bytes of video memory after one frame buffer.
// 0x779b40
char** GetVideoModeNames() {
    if (gModeNames) {
        if (gModeNamesSub == Func_8274a0())
            return gModeNames;
        FreeVideoModeNames();
    }
    gModeNamesSub = Func_8274a0();
    int n = NumVideoModes();
    if (n <= 0)
        return 0;
    gModeNames = (char**)MemCalloc(n, 4, 0);
    if (!gModeNames)
        return 0;
    for (int i = 0; i < n; i++) {
        CVideoMode vm;
        Func_827530(&vm, i);
        if (!(vm.flags & 1)) {
            gModeNames[i] = 0;
            continue;
        }
        float aspect = (float)vm.height / vm.width;
        if (vm.width < 640 || vm.height < 480
            || (aspect != 0.75f && aspect != 0.6f && aspect != 0.625f && aspect != 0.5625f)) {
            gModeNames[i] = 0;
            continue;
        }
        if (!(vm.width == 640 && vm.height == 480)
            && (gVideoMem >> 6) - vm.depth * vm.width * vm.height / 8 / 64 <= 0xb4000) {
            gModeNames[i] = 0;
            continue;
        }
        gModeNames[i] = (char*)MemCalloc(100, 1, 0);
        if (gModeNames[i])
            (*(int (**)(char*, const char*, ...))(gRwEngineInstance + 0xf0))(gModeNames[i], "%lu X %lu X %lu",
                                                                             vm.width, vm.height, vm.depth);
    }
    return gModeNames;
}

// ---- Video device / mode selection. 0x827440..0x827590, 0x82cd40, 0x82cdd0 are RenderWare 3.6
// library calls; their shapes match RwEngineGetNumSubSystems / GetSubSystemInfo /
// GetCurrentSubSystem / SetSubSystem / GetNumVideoModes / GetVideoModeInfo / SetVideoMode
// (from memory, unverified), so they stay unnamed.
int  Func_827440();                        // 0x827440: number of subsystems
void Func_827470(void* info, int i);       // 0x827470: subsystem info (0x50 bytes)
int  Func_8274d0(int sub);                 // 0x8274d0: select subsystem
int  Func_827590(int i);                   // 0x827590: set video mode
void Func_82cd40(int a);                   // 0x82cd40
void Func_82cdd0(int refRate);             // 0x82cdd0
int  FindRefreshRate(int w, int h, int depth); // 0x77a130 (below)
INT_PTR CALLBACK Func_779ee0(HWND, UINT, WPARAM, LPARAM); // 0x779ee0: device selection dialog
extern int  gField_d1dc5c;          // 0xd1dc5c: selection done before
extern int  gNumSubSystems;         // 0xd1dc50
extern char gSubSystems[16][0x50];  // 0xd18b20
extern int  gCurSubSystem;          // 0xd1dc54
extern unsigned gTsc_d1dc64;        // 0xd1dc64: rdtsc high
extern unsigned gTsc_d1dc68;        // 0xd1dc68: rdtsc low
extern int  gField_d1dc78;          // 0xd1dc78: more than one subsystem
extern int  gVideoMode;             // 0x94db24
extern int  gField_94db14;          // 0x94db14: insist on 800x600x32 fullscreen
extern int  gField_c33a0c;          // 0xc33a0c: saved video mode
extern int  gField_c33a08;          // 0xc33a08
extern int  gField_c3398c;          // 0xc3398c
extern int  gField_c339fc;          // 0xc339fc
extern bool gField_d1dc28;          // 0xd1dc28: 32-bit mode

extern int gField_94db20; // 0x94db20: window active (set by the window procedure)
extern int gVideoMode; // 0x94db24: current video mode
void Func_82ce90(void* p);   // 0x82ce90 (RenderWare)
extern int gField_ca3db0_779; // 0xca3db0
extern int gScreenH; // 0xca3db4
// 0x779cc0
void Func_779cc0(void* p) {
    Func_82ce90(p);
    Func_7437b0();
    CCamera_763d50* cam = (CCamera_763d50*)gRwCamera;
    gField_ca3db0_779 = cam->frameBuffer->width;
    gScreenH = cam->frameBuffer->height;
}

// is the current video mode exclusive (fullscreen)?
// 0x779d00
bool Func_779d00() {
    CVideoMode_763d50 vm;
    Func_827530(&vm, gVideoMode);
    return (vm.flags & 1) != 0;
}

// 0x77a0f0
bool Func_77a0f0() { return gField_94db20 != 0; }

extern int gAppActive_d1dc4c; // 0xd1dc4c
// 0x77a100
bool IsAppActive() { return gAppActive_d1dc4c != 0; }

// Lowest refresh rate >= 60 Hz the current adapter offers for w x h at the depth's format
// (32: X8R8G8B8, 24: R8G8B8, else R5G6B5); 0 if one reports 0 Hz, -1 if none.
// 0x77a130
int FindRefreshRate(int w, int h, int depth) {
    IDirect3D9* d3d = Direct3DCreate9(D3D_SDK_VERSION);
    UINT best = 0x7fffffff;
    D3DFORMAT fmt = depth == 32 ? D3DFMT_X8R8G8B8 : depth == 24 ? D3DFMT_R8G8B8 : D3DFMT_R5G6B5;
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
    if (!gField_d1dc5c) {
        hWnd = gApp->hWnd;
        hInst = (HINSTANCE)((void**)gApp)[1];
        gNumSubSystems = Func_827440();
        if (!gNumSubSystems)
            return 0;
        if (gNumSubSystems > 16)
            gNumSubSystems = 16;
        for (int i = 0; i < gNumSubSystems; i++)
            Func_827470(gSubSystems[i], i);
        gCurSubSystem = Func_8274a0();
        unsigned hi, lo;
        __asm {
            rdtsc
            mov hi, edx
            mov lo, eax
        }
        gTsc_d1dc64 = hi;
        gTsc_d1dc68 = lo;
    }
    CVideoMode vm;
    if (gNumSubSystems > 1) {
        gField_d1dc78 = 1;
        if (!gField_d1dc5c && !DialogBoxParamA(hInst, MAKEINTRESOURCEA(0x68), hWnd, Func_779ee0, 0))
            return 0;
        if (!Func_8274d0(gCurSubSystem))
            return 0;
    } else {
        gField_d1dc78 = 0;
        if (!Func_8274d0(gCurSubSystem))
            return 0;
        if (!gField_d1dc5c) {
            char** usable = GetVideoModeNames();
            if (usable && gField_c33a0c > 0 && gField_c33a0c < NumVideoModes() && usable[gField_c33a0c]) {
                gField_c33a08 = gField_c33a0c;
                gVideoMode = gField_c33a0c;
            } else {
                for (;;) {
                    if (gVideoMode >= NumVideoModes()) {
                        MessageBoxA(NULL, "Cannot find 800x600x32 video mode", "GTA: San Andreas", 0);
                        return 0;
                    }
                    Func_827530(&vm, gVideoMode);
                    if (!gField_94db14)
                        break;
                    if (vm.width == 800 && vm.height == 600 && vm.depth == 32 && (vm.flags & 1))
                        break;
                    gVideoMode++;
                }
            }
        }
    }
    Func_827530(&vm, gVideoMode);
    gField_c3398c = 0;
    if (!Func_827590(gVideoMode))
        return 0;
    if (vm.flags & 1) {
        Func_421900("%dx%dx%d", vm.width, vm.height, vm.depth);
        int rr = FindRefreshRate(vm.width, vm.height, vm.depth);
        if (rr != -1) {
            Func_421900("refresh %d", rr);
            Func_82cdd0(rr);
        }
        if (vm.flags & 1) {
            gField_ca3db0 = vm.width;
            gScreenH = vm.height;
            ((int*)gApp)[2] = 1;
        }
    }
    if (vm.depth == 32)
        gField_d1dc28 = true;
    Func_82cd40(gField_c339fc);
    return 1;
}

// Splits the command line at unquoted whitespace (<= ' '); quotes around an argument are dropped.
// One malloc holds the pointer array and a copy of the string; *argc gets the count.
// 0x77a520
char** ParseCommandLine(char* cmd, int* argc) {
    int count = 0;
    int len = strlen(cmd);
    int inArg = 0, inQuote = 0;
    for (int i = 0; i <= len; i++) {
        unsigned char c = cmd[i];
        if (c == '"')
            inQuote = !inQuote;
        if ((c <= ' ' && !inQuote) || i == len) {
            if (inArg) {
                inArg = 0;
                count++;
            }
        } else if (!inArg)
            inArg = 1;
    }
    char** argv = (char**)malloc(len + count * 4 + 1);
    char* buf = (char*)(argv + count);
    char** out = argv;
    strcpy(buf, cmd);
    inQuote = 0;
    inArg = 0;
    for (int i = 0; i <= len; i++) {
        unsigned char c = cmd[i];
        if (c == '"')
            inQuote = !inQuote;
        if ((c <= ' ' && !inQuote) || i == len) {
            if (inArg) {
                if (buf[i - 1] == '"')
                    buf[i - 1] = 0;
                else
                    buf[i] = 0;
                inArg = 0;
            }
        } else if (!inArg && c != '"') {
            *out++ = &buf[i];
            inArg = 1;
        }
    }
    *argc = count;
    return argv;
}

void Func_54d6a0(); // 0x54d6a0 (unit_5483f0.cpp)
void Func_54d6c0(); // 0x54d6c0
void Func_54d6e0(); // 0x54d6e0
void Func_54d700(); // 0x54d700
extern CText gText; // 0x949960
extern int  gSystemLanguage;   // 0xc339b4: PRIMARYLANGID of the system LCID
extern int  gKeyboardLanguage; // 0xc339b8: 0 other, 1 French, 2 German, 3 Italian, 4 Spanish
extern char gLanguage;         // 0xc339bc: same coding, from the user LCID

// Language detection from GetSystemDefaultLCID / GetUserDefaultLCID / GetKeyboardLayout (primary
// language ids 7 German, 0xa Spanish, 0xc French, 0x10 Italian; 9 English as the fallback).
// 0x77a670
void DetectLanguage() {
    Func_54d6a0();
    int sys = GetSystemDefaultLCID() & 0x3ff;
    int user = GetUserDefaultLCID() & 0x3ff;
    int kb = (int)GetKeyboardLayout(0) & 0x3ff;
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
    gSystemLanguage = sys;
    switch (kb) {
    case 0xc:  gKeyboardLanguage = 1; break;
    case 7:    gKeyboardLanguage = 2; break;
    case 0xa:  gKeyboardLanguage = 4; break;
    case 0x10: gKeyboardLanguage = 3; break;
    default:   gKeyboardLanguage = 0; break;
    }
    switch (lang) {
    case 0xc:  gLanguage = 1; break;
    case 7:    gLanguage = 2; break;
    case 0xa:  gLanguage = 4; break;
    case 0x10: gLanguage = 3; break;
    default:   gLanguage = 0; break;
    }
    gText.Unload(0);
    gText.Func_6cdba0(0);
}

// DirectShow movie objects (0xd1dc38 is the IMediaControl, see unit_77c230.cpp).
extern IUnknown* gMovie_d1dc34; // 0xd1dc34
extern IUnknown* gMovie_d1dc38; // 0xd1dc38
extern IUnknown* gMovie_d1dc3c; // 0xd1dc3c
extern IUnknown* gMovie_d1dc40; // 0xd1dc40
extern IUnknown* gMovie_d1dc44; // 0xd1dc44

// Releases the movie player's interfaces.
// 0x77a8c0
void ReleaseMovieObjects() {
    if (gMovie_d1dc3c) gMovie_d1dc3c->Release();
    gMovie_d1dc3c = 0;
    if (gMovie_d1dc44) gMovie_d1dc44->Release();
    gMovie_d1dc44 = 0;
    if (gMovie_d1dc38) gMovie_d1dc38->Release();
    gMovie_d1dc38 = 0;
    if (gMovie_d1dc40) gMovie_d1dc40->Release();
    gMovie_d1dc40 = 0;
    if (gMovie_d1dc34) gMovie_d1dc34->Release();
    gMovie_d1dc34 = 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94db04; // 0x94db04
// 0x89d0c0 target: ??__Eg_d187fc@@YAXXZ
float g_d187fc = g_94db04 * 10.0; // 0xd187fc
extern float g_94db70; // 0x94db70
// 0x89d110 target: ??__Eg_d1dc7c@@YAXXZ
float g_d1dc7c = g_94db70 * 10.0; // 0xd1dc7c

#include "StaticObjects.h"
// 0x89d0e0 target: ??__EgPool_d189a8@@YAXXZ
CStatic_762fc0 gPool_d189a8; // 0xd189a8
// 0x89d0f0 target: ??__EgPool_d189f0@@YAXXZ
CStatic_762fc0 gPool_d189f0; // 0xd189f0
// 0x89d100 target: ??__EgPool_d18a38@@YAXXZ
CStatic_762fc0 gPool_d18a38; // 0xd18a38
// the object is not identifiable: its dtor is empty
// 0x89d130 target: ??__EgStatic_89d130@@YAXXZ
// 0x89e160 target: ??__FgStatic_89d130@@YAXXZ
CStaticE_89d130 gStatic_89d130;

// CPUID leaf 1: feature flags in edx.
// 0x7797b0
unsigned Func_7797b0() {
    unsigned features;
    __asm {
        mov eax, 1
        cpuid
        mov features, edx
    }
    return features;
}

// CPUID extended leaf 0x80000001 edx, or 0 if the CPU has no extended leaves.
// 0x7797d0
unsigned Func_7797d0() {
    unsigned ext;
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
    return ext;
}

// 0x779920
void Func_779920(int topmost) {
    RECT r;
    HWND hWnd = gApp->hWnd;
    GetWindowRect(hWnd, &r);
    if (topmost)
        SetWindowPos(hWnd, HWND_TOPMOST, r.left, r.top, r.right - r.left, r.bottom - r.top, 0);
    else
        SetWindowPos(hWnd, HWND_NOTOPMOST, r.left, r.top, r.right - r.left, r.bottom - r.top, 0);
}

// Object pointer whose vtable slot 10 (+0x28) is called with (obj, 10, &arg); no name yet.
extern char* gPtr_d1dc38; // 0xd1dc38
typedef void (__stdcall *Slot10Fn)(void* obj, int msg, int* arg);

// Calls the object's slot 10 with a pointer to the argument until the argument stops changing
// (the callee can rewrite it).
// 0x77a010
void Func_77a010(int a) {
    int saved = a;
    do {
        void* obj = gPtr_d1dc38;
        Slot10Fn fn = (Slot10Fn)(*(void***)obj)[10];
        fn(obj, 10, &a);
    } while (saved != a);
}

// Sums the low 24 bits of the 32-bit words in [start, end), unrolled by two, plus the last
// partial word; returns 0 for an empty range. Used for a 24-bit checksum-like walk.
// 0x77a960
int Func_77a960(unsigned int* param_1, unsigned int* param_2) {
    int iVar4 = 0, iVar5 = 0;
    unsigned int uVar3 = 0;
    if (param_1 < param_2) {
        int iVar2 = (int)param_2 + (3 - (int)param_1);
        if (1 < (iVar2 + (iVar2 >> 0x1f & 3)) >> 2) {
            do {
                iVar4 = iVar4 + (int)(*param_1 & 0xffffff);
                unsigned int* puVar1 = param_1 + 1;
                param_1 = param_1 + 2;
                iVar5 = iVar5 + (int)(*puVar1 & 0xffffff);
            } while ((int)param_1 < (int)(param_2 + -1));
        }
        if (param_1 < param_2) {
            uVar3 = *param_1 & 0xffffff;
        }
        return iVar4 + iVar5 + (int)uVar3;
    }
    return 0;
}

extern int g_ca3dbc; // 0xca3dbc quit flag

// Pumps the thread's window messages: WM_QUIT sets the quit flag, everything else is translated and dispatched.
// 0x77aa40
void Func_77aa40() {
    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE | 0x2)) {
        if (msg.message == WM_QUIT)
            g_ca3dbc = 1;
        else {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
}

extern int g_94db10; // 0x94db10: one-time init flag for the call through 0x8a00d8

// Sums the 24-bit words of its own code bytes [0x77a9e5, 0x77aa18) via Func_77a960 (the compiler emitted
// the range bounds as code addresses, so this reads this function's own code: a self-check).
// The one-time call through 0x8a00d8 is kept as inline asm (its target is not identified).
// 0x77a9d0
int Func_77a9d0() {
    unsigned int* lo = (unsigned int*)0x77a9e5;
    unsigned int* hi = (unsigned int*)0x77aa18;
    if (g_94db10) {
        __asm {
            push eax
            push ebx
            push ecx
            lea ebx, g_94db10
            mov eax, 0x937502a4
            mov ecx, 0xcc2f0ab3
            call DWORD PTR ds:0x8a00d8
            pop ecx
            pop ebx
            pop eax
        }
    }
    return Func_77a960(lo, hi);
}
