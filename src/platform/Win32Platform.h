#pragma once
// Declarations of Win32Platform.cpp's functions that other units call.

void SetMainWindowText(const char* text); // 0x779190

// declared for the units that call them (tools/declhome.py --move)
class CMemoryHeap;
class CVector2D;
struct RwCamera;
struct RwImage;
struct RwMemoryFunctions;
extern unsigned gXInputButtonMasks[14]; // 0x94db2c
extern const char* gWindowTitle; // 0xca3dac
extern int gAppActive; // 0xd1dc4c (Win32Platform.cpp)
char* CopyPathWithBackslashes_779460(const char* path); // 0x779460
HWND CreateMainWindow(HINSTANCE hInstance);                       // 0x779560
void DetectCpu();                                   // 0x779800 (Entity/Vehicle/VehicleRender.cpp)
void DetectLanguage();                              // 0x77a670 (Entity/Vehicle/VehicleRender.cpp)
int FindRefreshRate(int w, int h, int depth);             // 0x77a130 (below)
int FreeVideoModeNames();                                         // 0x779ad0
char Func_779500();                            // 0x779500
void Func_779920(int);       // 0x779920
void Func_779990(HWND combo); // 0x779990: fills the video mode combo (unit not written yet)
int Func_779ac0();                                  // 0x779ac0 (thunk: jumps to RwEngineGetNumVideoModes)
void Func_779cc0(int mode);             // 0x779cc0
unsigned GetDirectXVersion();                       // 0x779640 (Entity/Vehicle/VehicleRender.cpp): 0x900 = 9.0
DWORD GetTimeMsPrecise();        // 0x779260
char* GetUserFilesDir();                            // 0x778fa0 (Entity/Vehicle/VehicleRender.cpp)
HRESULT GetVideoMemory(DWORD* total, DWORD* avail); // 0x7795e0 (Entity/Vehicle/VehicleRender.cpp)
char** GetVideoModeNames();                                   // 0x779b40
int HandleMovieEvents();                                           // 0x77a040
int HaveSoundCard();                                // 0x7798b0 (Entity/Vehicle/VehicleRender.cpp): no sound card = WIN_NSC
bool IsVideoModeExclusive();                                                           // 0x779d00: exclusive video mode
void LayoutBulkCall_7794e0(void* p); // 0x7794e0
void ProcessWindowMessages();                        // 0x77aa40
extern const char* gWindowClassName; // 0x94db28 -> "Grand theft auto San Andreas": lpszClassName of RegisterClassA (0x77ce10)
void ReleaseMovieObjects();                                       // 0x77a8c0
int SelectVideoDevice();                // 0x77a220
int SetVideoWindowPosition();               // 0x77a820
int ShowErrorMessageBox(const char* text); // 0x7791b0
void ShowMouseCursor(BOOL);  // 0x7793d0
int ShowWarningMessageBox(const char* text); // 0x7791d0
INT_PTR CALLBACK VideoModeDialogProc(HWND, UINT, WPARAM, LPARAM); // 0x779ee0: device selection dialog
void WaitForMovieState(int a);                                     // 0x77a010
extern int gWindowActive;     // 0x94db20: window active (set by the window procedure)
extern int gUseDefaultVideoMode;                                 // 0x94db14: insist on 800x600x32 fullscreen
extern int gMultipleSubSystems;
extern int gVideoMode;        // 0x94db24: current video mode
extern bool gMode32Bit; // 0xd1dc28 32-bit mode (Win32Platform.cpp)
int psInstallFileSystem();                      // 0x779520: returns 1
void psNativeTextureSupport();                     // 0x779530
void psTerminate();                     // 0x779910

// declared for the units that call them (tools/declhome.py --move)
extern CMemoryHeap gPool_d189a8; // 0xd189a8
extern CMemoryHeap gPool_d18a38; // 0xd18a38
int CameraBeginUpdate_7791f0(RwCamera* cam); // 0x7791f0
void SetMousePosition(CVector2D* v); // 0x7793e0 (platform/unit_778fa0.cpp)
RwCamera* ShowCameraRaster(RwCamera* cam); // 0x779220 (platform/unit_778fa0.cpp)
extern CMemoryHeap gSmallBlockHeap; // 0xd189f0: small blocks (<= 0x800)
RwMemoryFunctions* psGetMemoryFunctions();       // 0x779510
RwImage* psGrabScreen(RwCamera* camera); // 0x7792a0
