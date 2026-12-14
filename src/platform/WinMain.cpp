// Boundary: unproven (objmap high confidence): the WinMain object, named for its entry point; the window procedure,
// RegisterClass and the pad read / init it calls are in the same run.
// WinMain.cpp, 0x77c230-0x77d704 (5 functions, no RTTI). Matched: 0x77c950 (pad read), 0x77cd20 (pad init),
// 0x77ce10 (window class), 0x77ce70 (WinMain). Near: 0x77c230 (window proc, msg in edi, original esi).
// 0x77ce10 is static: MSVC gave it a custom convention (hInstance in esi), which WinMain's code depends on.
// WinMain is called by the CRT startup at 0x858e50 as WinMain(0x400000, NULL, cmdline, nShow).
#include "GammaControl.h"
#include <windows.h>
#include "Maths.h"
#include "AudioEngine.h"
#include <stdio.h>
#include <stdlib.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h> // IID at 0x8a187c is IID_IDirectInput8A (same bytes); DirectInput8Create is a thunk import
#include <d3d9.h>
#include <math.h>
#include <Dbt.h>
#include <strmif.h> // FILTER_STATE
#include <control.h>
#include <Xinput.h> // XInputGetState: XINPUT1_3.dll ordinal 2 (per Wine's export table), thunk import
#include "AEAudioHardware.h"
#include "Pad.h"
#include "AEAudioGameState.h"
#include "Vector2D.h"
#include "PsGlobal.h"
#include "ControllerConfig.h"
#include "ControllerState.h"
#include "MouseState.h"
#include "MenuMgr.h"
#include "JoyStruct.h"
#include "rw_api.h"
#include "Game.h"
CJoySticks AllValidWinJoys; // 0xd1dc90
extern int gUseDefaultVideoMode; // 0x94db14
extern int gWindowActive; // 0x94db20
int gWinMainState; // 0xd19020
int gSubsystemEventSent; // 0xd1dc48

struct IMediaControl* gMediaControl; // 0xd1dc38 (DataGlobalsC.h; that header clashes with this unit's own globals)

// ---- Functions (all cdecl unless noted) ----
void DebugPrintf(const char* fmt, ...);                           // 0x421900 (gets "Active"/"Inactive")
void ReleaseMovieObject();                                   // 0x77ae90
void ActivateMenuOnFocus();                                          // 0x54b9c0
int SetVideoWindowPosition();                                           // 0x77a820
void WaitForMovieState(int a);                                     // 0x77a010
int HandleMovieEvents();                                           // 0x77a040
void SetupBackBufferVertex();                                          // 0x7437b0
void SkipCutscene();                                          // 0x5cc720
bool TranslateVirtualKey(LPARAM* out, LPARAM lParam, WPARAM vk); // 0x77b850, al
int SendKeyboardEvent(int msg, void* arg);                   // 0x6373c0
void SendShiftKeyEvents(LPARAM* key, int down);                     // 0x77bd20
HRESULT InitPads();                                          // 0x77b7f0
int ProcessXInputState(int pad, XINPUT_STATE* state);               // 0x77bf30
int RsPadEventHandler(int msg, void* arg);            // 0x637400
BOOL IsAlreadyRunning();                                     // 0x77aab0 (SingleInstance.cpp): single-instance guard
int RsEventHandler(int msg, void* arg);                           // 0x637a10, eax
// noalias only to match: lets argc live in a register and its stack slot be shared (frame 0x1ac);
// the original probably knew this from the callee being in the same file.
__declspec(noalias) char** ParseCommandLine(char* cmdLine, int* argc); // 0x77a520, returns argv
HWND CreateMainWindow(HINSTANCE hInstance);                       // 0x779560
HRESULT CreateMouseDevice(bool b);                                // 0x77ab60
void InitJoystickInfo();                                               // 0x77cd20 (same unit)
void SetUserFilesWorkDir();                                       // 0x548800
FILE* FileOpen(const char* name, const char* mode);               // 0x5488a0, jmp to CRT 0x856e69 (fopen-like)
int FileClose(FILE* f);                                           // 0x548970, jmp to CRT 0x856b31 (fclose-like)
void SetWorkDir(const char* s);                                   // 0x548760
void RsMouseSetPos(CVector2D* v);                             // 0x6372f0, jmp 0x7793e0
void PlayMovieInWindow(int nShow, const char* movie);                   // 0x77b5d0, plays a movie (strings)
void ReleaseMovieObjects();                                       // 0x77a8c0
void UpdatePads();                                               // 0x552d70
void InitLoadingScreen(int a);                                    // 0x59cba0
void DoPCTitleFadeIn(int a);                                          // 0x59d160
bool InitialiseCoreDataAfterRW();                                               // 0x5dd290
void DoPCTitleFadeOut(int a);                                          // 0x59d2b0
void InitialiseGame();                                               // 0x54e920
DWORD TimerRead();                                                // 0x57a890
unsigned TimerFreq();                                             // 0x57a840
void ResetCheats();                                               // 0x43a850
void StopPadsShaking();                                               // 0x552b40 (empty)
void StreamingDisableTimer();                                     // 0x57a8b0
int FreeVideoModeNames();                                         // 0x779ad0
void ShutdownMemoryMgr();                                               // 0x778600 (empty)

// ---- Globals ----
extern CAudioEngine AudioEngine;
extern int gScreenH;      // 0xca3db4 (height?)
int gMaxFPS; // 0xca3db8 (fild) name: Android skeleton RsGlobal.maxFPS (RsInitialize sets 30)
extern int gQuitFlag;      // 0xca3dbc quit flag
extern int gUseDefaultVideoMode;
extern int gWindowActive;
extern int gVideoMode;
extern char gReplayMode; // 0xabaa48 (Replay.cpp)
extern bool gAnisotropySupported; // 0xd1400c (TxdStreamRead.cpp)
extern int gWinMainState; // state machine
extern bool gMode32Bit; // 0xd1dc28 32-bit mode (Win32Platform.cpp)
int gSkipIntroMovies; // 0xd1dc2c (bss; defined nowhere else) name: behaviour (set on WM_ACTIVATEAPP deactivation in state 0; skips Logo.mpg and ends the movie states)
extern int gSubsystemEventSent;
extern int gAppActive; // 0xd1dc4c (Win32Platform.cpp)
extern int gMultipleSubSystems;

extern char gCutsceneRunning; // 0xbd6f3d (RealTimeShadow.cpp)
extern unsigned char gCodePause; // 0xc0fd39 set while waiting for the audio DVD (AERadioTrackManager.cpp)
extern bool gGammaSaved; // 0xd1dc29 (Pad.cpp)
int gWindowResizeAdjusted; // 0xd1dfb4 (bss; defined nowhere else)
extern D3DGAMMARAMP gSavedGamma; // 0xd19028 SetGammaRamp on deactivation (Pad.cpp)
extern D3DGAMMARAMP gGammaRamp; // 0xd19628 SetGammaRamp on activation (PlatformHelpers.cpp)
extern char gDebugKeyboardPad; // 0xc007a0 (Pad.cpp)
extern float gPadRX; // 0xd18b10 (PlatformHelpers.cpp)
extern float gPadRY; // 0xd18b14
extern float gPadLX; // 0xd18b18
extern float gPadLY; // 0xd18b1c

extern const char* gWindowClassName; // 0x94db28 "Grand theft auto San Andreas" (see SingleInstance.cpp)

// name: behaviour: the lpfnWndProc RegisterMainWindowClass registers
// 0x77c230
// Remaining mismatch is register allocation: the original keeps msg in esi (vol/the OutputDebugStringA
// pointer in edi), ours swaps them; the WM_DEVICECHANGE block decides it (removing it flips msg to esi).
// Knock-on: temp registers in WM_SIZE/WM_SIZING/WM_MOUSEMOVE and the missing loop-head padding there.
LRESULT CALLBACK MainWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SIZE: {
            RECT r = {0, 0, LOWORD(lParam), HIWORD(lParam)};
            int h = r.bottom;
            int w = r.right;
            if (gSubsystemEventSent && h > 0 && w > 0) {
                RsEventHandler(0, &r);
                if (r.right != w && r.bottom != h) {
                    gWindowResizeAdjusted = 1;
                    ReleaseCapture();
                    WINDOWPLACEMENT wp;
                    GetWindowPlacement(hWnd, &wp);
                    if (wp.showCmd == SW_SHOWMAXIMIZED)
                        SendMessageA(hWnd, WM_WINDOWPOSCHANGED, 0, 0);
                    return 0;
                }
                gWindowResizeAdjusted = 0;
            }
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                DebugPrintf("Inactive");
                AudioEngine.PauseAllSounds();
                gWindowActive = 0;
                SetTimer(hWnd, 1, (UINT)(1000.0 / gMaxFPS), NULL);
                RsEventHandler(0x26, 0);
            } else {
                DebugPrintf("Active");
                AudioEngine.ResumeAllSounds();
                ShowCursor(FALSE);
                RsEventHandler(0x26, (void*)1);
                gWindowActive = 1;
            }
            CPad::GetPad(0)->Clear(0, 1);
            CPad::GetPad(1)->Clear(0, 1);
            break;
        case WM_DESTROY:
        case WM_CLOSE:
            ClipCursor(NULL);
            ReleaseMovieObject();
            PostQuitMessage(0);
            return 0;
        case WM_KILLFOCUS:
            gWindowActive = 0;
            break;
        case WM_SETFOCUS:
            ActivateMenuOnFocus();
            gWindowActive = 1;
            break;
        case WM_ACTIVATEAPP:
            if (gGammaSaved) {
                IDirect3DDevice9* dev = (IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice();
                if (!wParam) {
                    if (dev)
                        dev->SetGammaRamp(0, D3DSGR_CALIBRATE, &gSavedGamma);
                } else if (dev) {
                    dev->SetGammaRamp(0, D3DSGR_CALIBRATE, &gGammaRamp);
                }
            }
            switch (gWinMainState) {
                case 0:
                    if (!LOWORD(wParam) && gRsGlobalPs->fullScreen)
                        gSkipIntroMovies = 1;
                    break;
                case 2:
                case 4: {
                    OAFilterState& state = lParam; // the original reuses the parameter
                    gMediaControl->GetState(10, &state);
                    if (!LOWORD(wParam)) {
                        if (state == State_Running && gMediaControl) {
                            if (gMediaControl->Pause() != S_OK)
                                OutputDebugStringA("Failed to pause the MPEG");
                            else
                                WaitForMovieState(1);
                        }
                    } else {
                        SetVideoWindowPosition();
                        if (state != State_Running && gMediaControl) {
                            if (gMediaControl->Run() != S_OK) {
                                OutputDebugStringA("Failed to run the MPEG");
                            } else {
                                WaitForMovieState(2);
                                SetFocus(gRsGlobalPs->hWnd);
                            }
                        }
                    }
                    break;
                }
            }
            CPad::GetPad(0)->Clear(0, 1);
            CPad::GetPad(1)->Clear(0, 1);
            return 0;
        case WM_SETCURSOR:
            ShowCursor(FALSE);
            SetCursor(NULL);
            break;
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN: {
            if (TranslateVirtualKey(&lParam, lParam, wParam)) // the original reuses the parameter
                SendKeyboardEvent(0x1c, &lParam);
            if (wParam == VK_SHIFT)
                SendShiftKeyEvents(&lParam, 1);
            return 0;
        }
        case WM_KEYUP:
        case WM_SYSKEYUP: {
            if (TranslateVirtualKey(&lParam, lParam, wParam)) // the original reuses the parameter
                SendKeyboardEvent(0x1d, &lParam);
            if (wParam == VK_SHIFT)
                SendShiftKeyEvents(&lParam, 0);
            return 0;
        }
        case WM_TIMER:
            return 0;
        case WM_SIZING: {
            if (gSubsystemEventSent && gWinMainState == 9)
                RsEventHandler(0x1a, (void*)1);
            RECT* r = (RECT*)lParam;
            SetWindowPos(hWnd, NULL, 0, 0, r->right - r->left, r->bottom - r->top, SWP_NOMOVE);
            SetupBackBufferVertex();
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
            SetCapture(hWnd);
            return 0;
        case WM_MOUSEMOVE:
            gMenu.m_mouseXUnclamped = (short)LOWORD(lParam);
            gMenu.m_mouseYUnclamped = (short)HIWORD(lParam);
            return 0;
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        case WM_MBUTTONUP:
            ReleaseCapture();
            return 0;
        case WM_MOUSEWHEEL:
            return 0;
        case WM_DEVICECHANGE:
            if (wParam == DBT_DEVICEREMOVECOMPLETE) {
                DEV_BROADCAST_VOLUME* vol = (DEV_BROADCAST_VOLUME*)lParam;
                if (vol->dbcv_devicetype == DBT_DEVTYP_VOLUME && AEAudioHardware.m_bInitialised && AEAudioHardware.IsStreamingFromDVD() && (vol->dbcv_flags & DBTF_MEDIA)) {
                    unsigned char drive = AEAudioHardware.GetDVDDriveLetter();
                    if (drive >= 'A' && (vol->dbcv_unitmask & (1 << (drive - 'A')))) {
                        OutputDebugStringA("About to check CD drive...");
                        gCodePause = 1;
                        if (gCutsceneRunning == 1)
                            SkipCutscene();
                        gMenu.ShowNoCDMessage();
                        for (;;) {
                            if (gMenu.ExitToOS) {
                                OutputDebugStringA("Exiting game as Audio CD was not inserted");
                                break;
                            }
                            if (AEAudioHardware.CheckDVD()) {
                                OutputDebugStringA("GTA Audio DVD has been inserted");
                                gCodePause = 0;
                                break;
                            }
                            gMenu.ShowNoCDMessage();
                        }
                    }
                }
            }
            break;
        case WM_USER + 13:
            if (gWinMainState == 4 || gWinMainState == 2)
                HandleMovieEvents();
            break;
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

// name: behaviour: XInputGetState / IDirectInputDevice8 Poll+GetDeviceState
// 0x77c950
HRESULT PollJoystick(int pad) {
    IDirectInputDevice8A** dev = NULL;
    if (pad == 0)
        dev = &gRsGlobalPs->diJoy1;
    else if (pad == 1)
        dev = &gRsGlobalPs->diJoy2;
    XINPUT_STATE xs;
    DIJOYSTATE2 js;
    bool isXInput = XInputGetState(pad, &xs) == ERROR_SUCCESS;
    if (isXInput) {
        ProcessXInputState(pad, &xs);
    } else {
        if (!*dev)
            return S_OK;
        gControls.m_bPadPolled = 1;
        HRESULT hr = (*dev)->Poll();
        if (FAILED(hr)) {
            hr = (*dev)->Acquire();
            while (hr == DIERR_INPUTLOST)
                hr = (*dev)->Acquire();
            if (FAILED(hr))
                return hr;
            hr = (*dev)->Poll();
            if (FAILED(hr))
                return hr;
        }
        hr = (*dev)->GetDeviceState(sizeof(DIJOYSTATE2), &js);
        if (FAILED(hr))
            return hr;
        if (gControls.m_bJoyJustInitialised == 1) {
            memcpy(gControls.m_OldJoyState, &js, sizeof js);
            memcpy(gControls.m_NewJoyState, &js, sizeof js);
            gControls.m_bJoyJustInitialised = 0;
        } else {
            memcpy(gControls.m_OldJoyState, gControls.m_NewJoyState, sizeof gControls.m_OldJoyState);
            memcpy(gControls.m_NewJoyState, &js, sizeof js);
        }
    }
    RsPadEventHandler(0x20, &pad);
    if (!isXInput && *dev) {
        gPadLX = js.lX / 2000.0;
        gPadLY = js.lY / 2000.0;
        if (LOWORD(js.rgdwPOV[0]) != 0xFFFF) {
            float a = (float)js.rgdwPOV[0] / 100.0;
            a = a * PI / 180.0;
            gPadLX = sin(a);
            gPadLY = cos(a) * -1.0;
        }
        if (AllValidWinJoys.JoyStickNum[pad].bZRotPresent && AllValidWinJoys.JoyStickNum[pad].bZAxisPresent) {
            gPadRX = js.lZ / 2000.0;
            gPadRY = js.lRz / 2000.0;
        }
    }
    pad = gDebugKeyboardPad != 0; // the original reuses the parameter
    RsPadEventHandler(0x20, &pad);
    RsPadEventHandler(0x1f, &pad);
    pad = gDebugKeyboardPad != 0;
    CPad* p = CPad::GetPad(pad);
    if (fabs(gPadLX) > 0.3f) {
        if (gMenu.m_onOffOptions[0])
            gPadLX = -gPadLX;
        if (!gMenu.m_onOffOptions[4])
            p->PCTempJoyState.LeftStickX = (short)(gPadLX * 128.0);
        else
            p->PCTempJoyState.LeftStickY = (short)(gPadLX * 128.0);
    }
    if (fabs(gPadLY) > 0.3f) {
        if (gMenu.m_onOffOptions[1])
            gPadLY = -gPadLY;
        if (!gMenu.m_onOffOptions[4])
            p->PCTempJoyState.LeftStickY = (short)(gPadLY * 128.0);
        else
            p->PCTempJoyState.LeftStickX = (short)(gPadLY * 128.0);
    }
    if (fabs(gPadRX) > 0.3f) {
        if (gMenu.m_onOffOptions[2])
            gPadRX = -gPadRX;
        if (!gMenu.m_onOffOptions[5])
            p->PCTempJoyState.RightStickX = (short)(gPadRX * 128.0);
        else
            p->PCTempJoyState.RightStickY = (short)(gPadRX * 128.0);
    }
    if (fabs(gPadRY) > 0.3f) {
        if (gMenu.m_onOffOptions[3])
            gPadRY = -gPadRY;
        if (!gMenu.m_onOffOptions[5])
            p->PCTempJoyState.RightStickY = (short)(gPadRY * 128.0);
        else
            p->PCTempJoyState.RightStickX = (short)(gPadRY * 128.0);
    }
    return S_OK;
}

// name: behaviour: fills AllValidWinJoys (VID/PID via DIPROP_VIDPID)
// 0x77cd20
void InitJoystickInfo() {
    AllValidWinJoys.JoyStickNum[0].wDeviceID = 0;
    AllValidWinJoys.JoyStickNum[0].bJoyAttachedToPort = 0;
    AllValidWinJoys.JoyStickNum[0].bZAxisPresent = 0;
    AllValidWinJoys.JoyStickNum[0].bZRotPresent = 0;
    AllValidWinJoys.JoyStickNum[1].wDeviceID = 0;
    AllValidWinJoys.JoyStickNum[1].bJoyAttachedToPort = 0;
    AllValidWinJoys.JoyStickNum[1].bZAxisPresent = 0;
    AllValidWinJoys.JoyStickNum[1].bZRotPresent = 0;
    InitPads();
    DIPROPDWORD prop;
    if (gRsGlobalPs->diJoy1) {
        AllValidWinJoys.JoyStickNum[0].bJoyAttachedToPort = 1;
        DIDEVCAPS caps;
        caps.dwSize = sizeof(caps);
        gRsGlobalPs->diJoy1->GetCapabilities(&caps);
        prop.diph.dwSize = sizeof(DIPROPDWORD);
        prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        prop.diph.dwObj = 0;
        prop.diph.dwHow = DIPH_DEVICE;
        gRsGlobalPs->diJoy1->GetProperty(DIPROP_VIDPID, &prop.diph);
        AllValidWinJoys.JoyStickNum[0].wVendorID = LOWORD(prop.dwData);
        AllValidWinJoys.JoyStickNum[0].wProductID = HIWORD(prop.dwData);
        gControls.InitDefaultControlConfigJoyPad(0x20);
    }
    if (gRsGlobalPs->diJoy2) {
        gRsGlobalPs->diJoy2->GetProperty(DIPROP_VIDPID, &prop.diph); // sic: header only set up if pad 0 exists
        AllValidWinJoys.JoyStickNum[1].wVendorID = LOWORD(prop.dwData);
        AllValidWinJoys.JoyStickNum[1].wProductID = HIWORD(prop.dwData);
        AllValidWinJoys.JoyStickNum[1].bJoyAttachedToPort = 1;
    }
}

// name: behaviour: RegisterClassA of the main window class
// 0x77ce10
static BOOL RegisterMainWindowClass(HINSTANCE hInstance) {
    WNDCLASSA wc;
    HICON icon = LoadIconA(hInstance, MAKEINTRESOURCEA(100));
    wc.style = CS_BYTEALIGNWINDOW;
    wc.lpfnWndProc = MainWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = icon;
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    wc.lpszMenuName = NULL;
    wc.lpszClassName = gWindowClassName;
    return RegisterClassA(&wc);
}

// 0x77ce70 target: _WinMain@16
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    char bFirst = 1;
    SystemParametersInfoA(SPI_SETFOREGROUNDLOCKTIMEOUT, 0, NULL, SPIF_SENDCHANGE);
    if (IsAlreadyRunning())
        return 0;
    if (!RsEventHandler(0x18, 0))
        return 0;
    if (!RegisterMainWindowClass(hInstance))
        return 0;

    int argc;
    char* cmdLine = GetCommandLineA();
    char** argv = ParseCommandLine(cmdLine, &argc);
    for (int i = 1; i < argc; i++)
        RsEventHandler(0x25, argv[i]);

    gRsGlobalPs->hWnd = CreateMainWindow(hInstance);
    if (!gRsGlobalPs->hWnd)
        return 0;
    gRsGlobalPs->hInstance = hInstance;
    gControls.MakeControllerActionsBlank();
    gControls.InitDefaultControlConfiguration();
    if (gRsGlobalPs->diInterface || SUCCEEDED(DirectInput8Create(GetModuleHandleA(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8A, (void**)&gRsGlobalPs->diInterface, NULL))) {
        CreateMouseDevice(false);
        InitJoystickInfo();
    }
    {
        gControls.InitDefaultControlConfigMouse(gMouseSettings.GetMouseSetUp(), gMenu.m_ControlMethod == 0);
#ifdef GTA_PORT
        // Port fix of an original bug: the pad's default bindings (slot 3) were set only when a pad was connected
        // here (InitJoystickInfo), so a game saved without one kept a blank slot 3 for good. They are always set now;
        // a saved table still replaces them (LoadSettings below), so what the player cleared stays cleared.
        gControls.InitDefaultControlConfigJoyPad(0x20);
#endif
    }
    if (!RsEventHandler(0x15, gRsGlobalPs->hWnd)) {
        DestroyWindow(gRsGlobalPs->hWnd);
        RsEventHandler(0x19, 0);
        return 0;
    }
    if (gMultipleSubSystems) {
        if (gRsGlobalPs->fullScreen) {
            SetWindowLongA(gRsGlobalPs->hWnd, GWL_STYLE, WS_POPUP);
            SetWindowPos(gRsGlobalPs->hWnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
        }
    } else {
        SetWindowLongA(gRsGlobalPs->hWnd, GWL_STYLE, WS_POPUP);
        SetWindowPos(gRsGlobalPs->hWnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
    for (int i = 1; i < argc; i++)
        RsEventHandler(1, argv[i]);

    {
        RECT rect = {0, 0, gScreenW, gScreenH};
        RsEventHandler(0, &rect);
    }
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, FALSE, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, FALSE, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, FALSE, NULL, SPIF_SENDCHANGE);
    STICKYKEYS sk[2]; // array only to fix the frame order: [0] saved setting, [1] the one applied
    sk[0].cbSize = sizeof(STICKYKEYS);
    sk[1].cbSize = sizeof(STICKYKEYS);
    SystemParametersInfoA(SPI_GETSTICKYKEYS, sizeof(STICKYKEYS), &sk[0], SPIF_SENDCHANGE);
    sk[1].dwFlags = SKF_TWOKEYSOFF;
    SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &sk[1], SPIF_SENDCHANGE);
    ShowWindow(gRsGlobalPs->hWnd, nCmdShow);
    UpdateWindow(gRsGlobalPs->hWnd);

    SetUserFilesWorkDir();
    FILE* f = FileOpen("gta_sa.set", "rb");
    if (f) {
        if (!gControls.LoadSettings(f))
            gControls.ReinitControls();
        FileClose(f);
    }
    SetWorkDir("");
    SetErrorMode(SEM_FAILCRITICALERRORS);

    MSG msg;
    WINDOWPLACEMENT wp;
    CVector2D v; // outside the loop only for the frame layout
    // Keep the restart label for matching. MSVC schedules it before the flag store,
    // letting the first fmul issue ahead of the store without adding any bytes.
restart:
    {
        gSubsystemEventSent = 1;
        v.x = gScreenW * 0.5;
        v.y = gScreenH * 0.5;
        RsMouseSetPos(&v);
        gGammaControl.field_4 = 0.5f;
        wp.length = sizeof(wp);
        gGammaControl.m_enabled = 1;
        gGammaControl.m_applied = -1000.0f;
        gGammaControl.m_requested = 1000.0f;
        D3DCAPS9 caps;
        IDirect3DDevice9* dev = (IDirect3DDevice9*)RwD3D9GetCurrentD3DDevice();
        int n = 0;
        dev->GetDeviceCaps(&caps);
        D3DCAPS9* p = (D3DCAPS9*)RwD3D9GetCaps(); // the game edits RenderWare's copy of the caps (the SDK returns const void*)
        if (p->DeclTypes & D3DDTCAPS_DEC3N)
            p->DeclTypes &= ~D3DDTCAPS_DEC3N;
        if (caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA)
            n = 1;
        if (caps.Caps2 & D3DCAPS2_CANCALIBRATEGAMMA)
            n++;
        if (n == 0)
            gGammaControl.m_enabled = 0;

        while (!gQuitFlag && !gMenu.m_bStartGameLoading) {
            if (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE | PM_NOYIELD)) {
                if (msg.message == WM_QUIT)
                    break;
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            } else if (gWindowActive) {
                switch (gWinMainState) {
                    case 0:
#ifdef GTA_PORT
                        gWinMainState = 1; // the original skips the intro movies in a 32-bit mode; the port plays them (port/posix/platform/movie.cpp)
#else
                        gWinMainState = gMode32Bit ? 5 : 1;
#endif
                        break;
                    case 1:
                        if (!gSkipIntroMovies)
                            PlayMovieInWindow(nCmdShow, "movies\\Logo.mpg");
                        gWinMainState = 2;
                        break;
                    case 3:
                        if (gMediaControl)
                            gMediaControl->Stop();
                        ReleaseMovieObjects();
                        if (gMenu.OS_Language == 12 || gMenu.OS_Language == 7)
                            PlayMovieInWindow(nCmdShow, "movies\\GTAtitlesGER.mpg");
                        else
                            PlayMovieInWindow(nCmdShow, "movies\\GTAtitles.mpg");
                        gWinMainState = 4;
                        break;
                    case 2:
                    case 4:
                        UpdatePads();
                        if (gSkipIntroMovies || gControls.GetJoyButtonJustDown() || ((CControllerState*)CPad::GetPad(0))->HasInput() || (CPad::GetPad(0), gMouseCur.lmb && !gMouseOld.lmb) || CPad::GetPad(0)->IsCutsceneSkipKeyPressed() || CPad::GetPad(0)->GetKeyJustDown(0x20) || CPad::GetPad(0)->GetAltJustDown() || CPad::GetPad(0)->GetTabJustDown())
                            gWinMainState++;
                        break;
                    case 5:
                        if (gMediaControl)
                            gMediaControl->Stop();
                        ReleaseMovieObjects();
                        InitLoadingScreen(1);
                        DoPCTitleFadeIn(-1);
                        if (!CGame::InitialiseEssentialsAfterRW())
                            gQuitFlag = 1;
                        InitialiseCoreDataAfterRW();
                        gWinMainState = 6;
                        gAnisotropySupported = (((const D3DCAPS9*)RwD3D9GetCaps())->RasterCaps >> 17) & 1; // D3DPRASTERCAPS_ANISOTROPY
                        break;
                    case 6:
                        gMenu.m_bActivateMenuNextFrame = 1;
                        gMenu.m_MainMenu = 1;
                        if (gUseDefaultVideoMode) {
                            gMenu.m_PrefsResolution = gVideoMode;
                            gMenu.m_PrefsResolutionDisp = gVideoMode;
                            gUseDefaultVideoMode = 0;
                        }
                        gWinMainState = 7;
                        DoPCTitleFadeOut(-1);
                        break;
                    case 7:
                        GetWindowPlacement(gRsGlobalPs->hWnd, &wp);
                        if (wp.showCmd != SW_SHOWMINIMIZED)
                            RsEventHandler(0x1b, 0);
                        if (gMenu.InOptionsMenu && !gMenu.WantsToLoad)
                            break;
                        gWinMainState = 8;
                        if (!gMenu.WantsToLoad)
                            break;
                        // fall through
                    case 8:
                        AudioEngine.StartLoadingTune();
                        InitialiseGame();
                        gWinMainState = 9;
                        gMenu.m_MainMenu = 0;
                        AudioEngine.InitialisePostLoading();
                        break;
                    case 9: {
                        float r = (float)TimerRead() / (float)TimerFreq();
                        if (gSubsystemEventSent && (!(gMenu.m_bPrefsFrameLimiter || gReplayMode == 1 || AudioEngine.IsBeatInfoPresent()) || r > 1000.0 / gMaxFPS))
                            RsEventHandler(0x1a, (void*)1);
                        break;
                    }
                }
                if (!gAppActive)
                    gAppActive = 1;
            } else {
                if (gAppActive == 1)
                    gAppActive = 0;
                Sleep(100);
            }
        }
        gSubsystemEventSent = 0;
        gMenu.UnloadTextures();
        if (!gMenu.m_bStartGameLoading)
            goto shutdown;
        ResetCheats();
        StopPadsShaking();
        StreamingDisableTimer();
        if (gMenu.WantsToLoad) {
            CGame::ShutDownForRestart();
            CGame::InitialiseWhenRestarting();
            gMenu.WantsToLoad = 0;
        } else if (bFirst) {
            StreamingDisableTimer();
            gWinMainState = gMenu.field_5e == 1 ? 6 : 8;
        } else {
            ResetCheats();
            CGame::ShutDownForRestart();
            StreamingDisableTimer();
            CGame::InitialiseWhenRestarting();
        }
        bFirst = 0;
        gMenu.m_bStartGameLoading = 0;
        gMenu.field_5e = 0;
        goto restart;
    }

shutdown:
    if (gWinMainState == 9)
        CGame::Shutdown();
    AudioEngine.Shutdown();
    FreeVideoModeNames();
    RsEventHandler(0x16, 0);
    DestroyWindow(gRsGlobalPs->hWnd);
    RsEventHandler(0x19, 0);
    free(argv);
    ShowCursor(TRUE);
    SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &sk[0], SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, TRUE, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, TRUE, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, TRUE, NULL, SPIF_SENDCHANGE);
    ShutdownMemoryMgr();
    SetErrorMode(0);
    return msg.wParam;
}
