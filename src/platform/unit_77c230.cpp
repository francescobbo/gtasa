// unit_77c230.cpp, 0x77c230-0x77d704 (5 functions, no RTTI). Matched: 0x77c950 (pad read), 0x77cd20 (pad init),
// 0x77ce10 (window class). Near: 0x77c230 (window proc, register allocation: msg in edi, original esi),
// WinMain (one store-order difference).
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
CJoySticks AllValidWinJoys; // 0xd1dc90
int gField_94db14 = 1; // 0x94db14
int gField_94db20 = 1; // 0x94db20
int gField_d19020; // 0xd19020
int gField_d1dc48; // 0xd1dc48

struct IMediaControl* gPtr_d1dc38; // 0xd1dc38 (DataGlobalsC.h; that header clashes with this unit's own globals)

// ---- Functions (all cdecl unless noted) ----
void Func_421900(const char* fmt, ...);                           // 0x421900 (gets "Active"/"Inactive")
void ReleaseMovieObject();                                   // 0x77ae90
void Func_54b9c0();                                          // 0x54b9c0
int Func_77a820();                                           // 0x77a820
void Func_77a010(int a);                                     // 0x77a010
int Func_77a040();                                           // 0x77a040
void Func_7437b0();                                          // 0x7437b0
void Func_5cc720();                                          // 0x5cc720
bool Func_77b850(LPARAM* out, LPARAM lParam, WPARAM wParam); // 0x77b850, al
int SendKeyboardEvent(int msg, void* arg);                   // 0x6373c0
void Func_77bd20(LPARAM* key, int down);                     // 0x77bd20
HRESULT InitPads();                                          // 0x77b7f0
int Func_77bf30(int pad, XINPUT_STATE* state);               // 0x77bf30
int SendKeyboardEvent_637400(int msg, void* arg);            // 0x637400
BOOL IsAlreadyRunning();                                     // 0x77aab0 (unit_77aab0.cpp): single-instance guard
int Func_637a10(int msg, void* arg);                           // 0x637a10, eax
// noalias only to match: lets argc live in a register and its stack slot be shared (frame 0x1ac);
// the original probably knew this from the callee being in the same file.
__declspec(noalias) char** ParseCommandLine(char* cmdLine, int* argc); // 0x77a520, returns argv
HWND CreateMainWindow(HINSTANCE hInstance);                       // 0x779560
HRESULT CreateMouseDevice(bool b);                                // 0x77ab60
void Func_77cd20();                                               // 0x77cd20 (same unit)
void SetUserFilesWorkDir();                                       // 0x548800
FILE* FileOpen(const char* name, const char* mode);               // 0x5488a0, jmp to CRT 0x856e69 (fopen-like)
int FileClose(FILE* f);                                           // 0x548970, jmp to CRT 0x856b31 (fclose-like)
void SetWorkDir(const char* s);                                   // 0x548760
void Func_6372f0(CVector2D* v);                             // 0x6372f0, jmp 0x7793e0
void Func_77b5d0(int nShow, const char* movie);                   // 0x77b5d0, plays a movie (strings)
void ReleaseMovieObjects();                                       // 0x77a8c0
void Func_552d70();                                               // 0x552d70
void InitLoadingScreen(int a);                                    // 0x59cba0
void Func_59d160(int a);                                          // 0x59d160
bool Func_5d7580();                                               // 0x5d7580, al
bool Func_5dd290();                                               // 0x5dd290
void Func_59d2b0(int a);                                          // 0x59d2b0
void Func_54e920();                                               // 0x54e920
DWORD TimerRead();                                                // 0x57a890
unsigned TimerFreq();                                             // 0x57a840
void Func_43a850();                                               // 0x43a850
void Func_552b40();                                               // 0x552b40 (empty)
void StreamingDisableTimer();                                     // 0x57a8b0
void Draft_54c3a0();                                              // 0x54c3a0
void Draft_54c4d0();                                              // 0x54c4d0
bool Draft_54c7c0();                                              // 0x54c7c0
int FreeVideoModeNames();                                         // 0x779ad0
void Func_778600();                                               // 0x778600 (empty)

// ---- Globals ----
extern CAudioEngine AudioEngine;
extern int gScreenH;      // 0xca3db4 (height?)
int gField_ca3db8; // 0xca3db8 (fild)
extern int g_ca3dbc;      // 0xca3dbc quit flag
extern int gField_94db14;
extern int gField_94db20;
extern int gVideoMode;
extern char gReplayMode; // 0xabaa48 (unit_45f3e0.cpp)
extern char g_c3396b; // 0xc3396b (unit_5483f0.cpp)
extern bool gField_c33984; // 0xc33984 (unit_778f60.cpp)
extern char g_c33994; // 0xc33994 (unit_5483f0.cpp)
extern char g_c33998; // 0xc33998 load a saved game (unit_5483f0.cpp)
extern int gSystemLanguage; // 0xc339b4 PRIMARYLANGID of the system LCID (7 and 12 pick GTAtitlesGER.mpg)
extern char g_c33a04_a4b; // 0xc33a04 (unit_516ff4.cpp)
extern int gField_c33a08;
extern int gField_c33a0c;
extern bool gField_d1400c; // 0xd1400c (unit_7650c0.cpp)
extern int gField_d19020; // state machine
extern bool gField_d1dc28; // 0xd1dc28 32-bit mode (unit_778f60.cpp)
int gField_d1dc2c; // 0xd1dc2c (bss; defined nowhere else)
extern int gField_d1dc48;
extern int gAppActive_d1dc4c; // 0xd1dc4c (unit_778f60.cpp)
extern int gField_d1dc78;

extern char g_bd6f3d; // 0xbd6f3d (unit_73eab0.cpp)
extern unsigned char gCodePause; // 0xc0fd39 set while waiting for the audio DVD (AERadioTrackManager.cpp)
unsigned char gField_c33990; // 0xc33990 (bss; defined nowhere else)
extern bool gGammaSaved; // 0xd1dc29 (unit_5483f0.cpp)
int gField_d1dfb4; // 0xd1dfb4 (bss; defined nowhere else)
int gMouseX; // 0xc33a14 (bss; defined nowhere else) mouse x (WM_MOUSEMOVE; name from behaviour)
int gMouseY; // 0xc33a18 (bss; defined nowhere else) mouse y (name from behaviour)
extern D3DGAMMARAMP gSavedGamma; // 0xd19028 SetGammaRamp on deactivation (unit_5483f0.cpp)
extern D3DGAMMARAMP gGammaRamp; // 0xd19628 SetGammaRamp on activation (unit_77ab10.cpp)
extern char gPadValid; // 0xbfd70c (unit_77ab10.cpp)
extern char g_c007a0; // 0xc007a0 (unit_5483f0.cpp)
unsigned char gPadInvertLX; // 0xc339e5 (bss; defined nowhere else) negate axis X (name from behaviour)
unsigned char gPadInvertLY; // 0xc339e6 (bss; defined nowhere else) negate axis Y (name from behaviour)
unsigned char gPadInvertRX; // 0xc339e7 (bss; defined nowhere else) negate axis Z (name from behaviour)
unsigned char gPadInvertRY; // 0xc339e8 (bss; defined nowhere else) negate axis Rz (name from behaviour)
unsigned char gPadSwapLXY; // 0xc339e9 (bss; defined nowhere else) swap X/Y targets (name from behaviour)
unsigned char gPadSwapRXY; // 0xc339ea (bss; defined nowhere else) swap Z/Rz targets (name from behaviour)
extern float gPadRX_d18b10; // 0xd18b10 (unit_77ab10.cpp)
extern float gPadRY_d18b14; // 0xd18b14
extern float gPadLX_d18b18; // 0xd18b18
extern float gPadLY_d18b1c; // 0xd18b1c

extern const char* gWindowClassName; // 0x94db28 "Grand theft auto San Andreas" (see unit_77aab0.cpp)

// 0x77c230
// Remaining mismatch is register allocation: the original keeps msg in esi (vol/the OutputDebugStringA
// pointer in edi), ours swaps them; the WM_DEVICECHANGE block decides it (removing it flips msg to esi).
// Knock-on: temp registers in WM_SIZE/WM_SIZING/WM_MOUSEMOVE and the missing loop-head padding there.
LRESULT CALLBACK Func_77c230(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_SIZE: {
            RECT r = {0, 0, LOWORD(lParam), HIWORD(lParam)};
            int h = r.bottom;
            int w = r.right;
            if (gField_d1dc48 && h > 0 && w > 0) {
                Func_637a10(0, &r);
                if (r.right != w && r.bottom != h) {
                    gField_d1dfb4 = 1;
                    ReleaseCapture();
                    WINDOWPLACEMENT wp;
                    GetWindowPlacement(hWnd, &wp);
                    if (wp.showCmd == SW_SHOWMAXIMIZED)
                        SendMessageA(hWnd, WM_WINDOWPOSCHANGED, 0, 0);
                    return 0;
                }
                gField_d1dfb4 = 0;
            }
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                Func_421900("Inactive");
                AudioEngine.PauseAllSounds();
                gField_94db20 = 0;
                SetTimer(hWnd, 1, (UINT)(1000.0 / gField_ca3db8), NULL);
                Func_637a10(0x26, 0);
            } else {
                Func_421900("Active");
                AudioEngine.ResumeAllSounds();
                ShowCursor(FALSE);
                Func_637a10(0x26, (void*)1);
                gField_94db20 = 1;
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
            gField_94db20 = 0;
            break;
        case WM_SETFOCUS:
            Func_54b9c0();
            gField_94db20 = 1;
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
            switch (gField_d19020) {
                case 0:
                    if (!LOWORD(wParam) && gp_ca3dc0->field_8)
                        gField_d1dc2c = 1;
                    break;
                case 2:
                case 4: {
                    OAFilterState& state = lParam; // the original reuses the parameter
                    gPtr_d1dc38->GetState(10, &state);
                    if (!LOWORD(wParam)) {
                        if (state == State_Running && gPtr_d1dc38) {
                            if (gPtr_d1dc38->Pause() != S_OK)
                                OutputDebugStringA("Failed to pause the MPEG");
                            else
                                Func_77a010(1);
                        }
                    } else {
                        Func_77a820();
                        if (state != State_Running && gPtr_d1dc38) {
                            if (gPtr_d1dc38->Run() != S_OK) {
                                OutputDebugStringA("Failed to run the MPEG");
                            } else {
                                Func_77a010(2);
                                SetFocus(gp_ca3dc0->hWnd);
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
            if (Func_77b850(&lParam, lParam, wParam)) // the original reuses the parameter
                SendKeyboardEvent(0x1c, &lParam);
            if (wParam == VK_SHIFT)
                Func_77bd20(&lParam, 1);
            return 0;
        }
        case WM_KEYUP:
        case WM_SYSKEYUP: {
            if (Func_77b850(&lParam, lParam, wParam)) // the original reuses the parameter
                SendKeyboardEvent(0x1d, &lParam);
            if (wParam == VK_SHIFT)
                Func_77bd20(&lParam, 0);
            return 0;
        }
        case WM_TIMER:
            return 0;
        case WM_SIZING: {
            if (gField_d1dc48 && gField_d19020 == 9)
                Func_637a10(0x1a, (void*)1);
            RECT* r = (RECT*)lParam;
            SetWindowPos(hWnd, NULL, 0, 0, r->right - r->left, r->bottom - r->top, SWP_NOMOVE);
            Func_7437b0();
            return 0;
        }
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
            SetCapture(hWnd);
            return 0;
        case WM_MOUSEMOVE:
            gMouseX = (short)LOWORD(lParam);
            gMouseY = (short)HIWORD(lParam);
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
                        if (g_bd6f3d == 1)
                            Func_5cc720();
                        gMenu.Func_590410();
                        for (;;) {
                            if (gField_c33990) {
                                OutputDebugStringA("Exiting game as Audio CD was not inserted");
                                break;
                            }
                            if (AEAudioHardware.CheckDVD()) {
                                OutputDebugStringA("GTA Audio DVD has been inserted");
                                gCodePause = 0;
                                break;
                            }
                            gMenu.Func_590410();
                        }
                    }
                }
            }
            break;
        case WM_USER + 13:
            if (gField_d19020 == 4 || gField_d19020 == 2)
                Func_77a040();
            break;
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

// 0x77c950
HRESULT Func_77c950(int pad) {
    IDirectInputDevice8A** dev = NULL;
    if (pad == 0)
        dev = &gp_ca3dc0->field_20;
    else if (pad == 1)
        dev = &gp_ca3dc0->field_24;
    XINPUT_STATE xs;
    DIJOYSTATE2 js;
    bool isXInput = XInputGetState(pad, &xs) == ERROR_SUCCESS;
    if (isXInput) {
        Func_77bf30(pad, &xs);
    } else {
        if (!*dev)
            return S_OK;
        gPadValid = 1;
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
    SendKeyboardEvent_637400(0x20, &pad);
    if (!isXInput && *dev) {
        gPadLX_d18b18 = js.lX / 2000.0;
        gPadLY_d18b1c = js.lY / 2000.0;
        if (LOWORD(js.rgdwPOV[0]) != 0xFFFF) {
            float a = (float)js.rgdwPOV[0] / 100.0;
            a = a * PI / 180.0;
            gPadLX_d18b18 = sin(a);
            gPadLY_d18b1c = cos(a) * -1.0;
        }
        if (AllValidWinJoys.JoyStickNum[pad].bZRotPresent && AllValidWinJoys.JoyStickNum[pad].bZAxisPresent) {
            gPadRX_d18b10 = js.lZ / 2000.0;
            gPadRY_d18b14 = js.lRz / 2000.0;
        }
    }
    pad = g_c007a0 != 0; // the original reuses the parameter
    SendKeyboardEvent_637400(0x20, &pad);
    SendKeyboardEvent_637400(0x1f, &pad);
    pad = g_c007a0 != 0;
    CPad* p = CPad::GetPad(pad);
    if (fabs(gPadLX_d18b18) > 0.3f) {
        if (gPadInvertLX)
            gPadLX_d18b18 = -gPadLX_d18b18;
        if (!gPadSwapLXY)
            p->field_a8 = (short)(gPadLX_d18b18 * 128.0);
        else
            p->field_aa = (short)(gPadLX_d18b18 * 128.0);
    }
    if (fabs(gPadLY_d18b1c) > 0.3f) {
        if (gPadInvertLY)
            gPadLY_d18b1c = -gPadLY_d18b1c;
        if (!gPadSwapLXY)
            p->field_aa = (short)(gPadLY_d18b1c * 128.0);
        else
            p->field_a8 = (short)(gPadLY_d18b1c * 128.0);
    }
    if (fabs(gPadRX_d18b10) > 0.3f) {
        if (gPadInvertRX)
            gPadRX_d18b10 = -gPadRX_d18b10;
        if (!gPadSwapRXY)
            p->field_ac = (short)(gPadRX_d18b10 * 128.0);
        else
            p->field_ae = (short)(gPadRX_d18b10 * 128.0);
    }
    if (fabs(gPadRY_d18b14) > 0.3f) {
        if (gPadInvertRY)
            gPadRY_d18b14 = -gPadRY_d18b14;
        if (!gPadSwapRXY)
            p->field_ae = (short)(gPadRY_d18b14 * 128.0);
        else
            p->field_ac = (short)(gPadRY_d18b14 * 128.0);
    }
    return S_OK;
}

// 0x77cd20
void Func_77cd20() {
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
    if (gp_ca3dc0->field_20) {
        AllValidWinJoys.JoyStickNum[0].bJoyAttachedToPort = 1;
        DIDEVCAPS caps;
        caps.dwSize = sizeof(caps);
        gp_ca3dc0->field_20->GetCapabilities(&caps);
        prop.diph.dwSize = sizeof(DIPROPDWORD);
        prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        prop.diph.dwObj = 0;
        prop.diph.dwHow = DIPH_DEVICE;
        gp_ca3dc0->field_20->GetProperty(DIPROP_VIDPID, &prop.diph);
        AllValidWinJoys.JoyStickNum[0].wVendorID = LOWORD(prop.dwData);
        AllValidWinJoys.JoyStickNum[0].wProductID = HIWORD(prop.dwData);
        gControls.Func_53ff90(0x20);
    }
    if (gp_ca3dc0->field_24) {
        gp_ca3dc0->field_24->GetProperty(DIPROP_VIDPID, &prop.diph); // sic: header only set up if pad 0 exists
        AllValidWinJoys.JoyStickNum[1].wVendorID = LOWORD(prop.dwData);
        AllValidWinJoys.JoyStickNum[1].wProductID = HIWORD(prop.dwData);
        AllValidWinJoys.JoyStickNum[1].bJoyAttachedToPort = 1;
    }
}

// 0x77ce10
static BOOL Func_77ce10(HINSTANCE hInstance) {
    WNDCLASSA wc;
    HICON icon = LoadIconA(hInstance, MAKEINTRESOURCEA(100));
    wc.style = CS_BYTEALIGNWINDOW;
    wc.lpfnWndProc = Func_77c230;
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
    if (!Func_637a10(0x18, 0))
        return 0;
    if (!Func_77ce10(hInstance))
        return 0;

    int argc;
    char* cmdLine = GetCommandLineA();
    char** argv = ParseCommandLine(cmdLine, &argc);
    for (int i = 1; i < argc; i++)
        Func_637a10(0x25, argv[i]);

    gp_ca3dc0->hWnd = CreateMainWindow(hInstance);
    if (!gp_ca3dc0->hWnd)
        return 0;
    gp_ca3dc0->hInstance = hInstance;
    gControls.Func_53eb60();
    gControls.Func_53ed00();
    if (gp_ca3dc0->field_18 || SUCCEEDED(DirectInput8Create(GetModuleHandleA(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8A, (void**)&gp_ca3dc0->field_18, NULL))) {
        CreateMouseDevice(false);
        Func_77cd20();
    }
    {
        gControls.Func_53d9f0(gMouseSettings.Func_54fd90(), g_c33a04_a4b == 0);
    }
    if (!Func_637a10(0x15, gp_ca3dc0->hWnd)) {
        DestroyWindow(gp_ca3dc0->hWnd);
        Func_637a10(0x19, 0);
        return 0;
    }
    if (gField_d1dc78) {
        if (gp_ca3dc0->field_8) {
            SetWindowLongA(gp_ca3dc0->hWnd, GWL_STYLE, WS_POPUP);
            SetWindowPos(gp_ca3dc0->hWnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
        }
    } else {
        SetWindowLongA(gp_ca3dc0->hWnd, GWL_STYLE, WS_POPUP);
        SetWindowPos(gp_ca3dc0->hWnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
    for (int i = 1; i < argc; i++)
        Func_637a10(1, argv[i]);

    {
        RECT rect = {0, 0, gScreenW, gScreenH};
        Func_637a10(0, &rect);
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
    ShowWindow(gp_ca3dc0->hWnd, nCmdShow);
    UpdateWindow(gp_ca3dc0->hWnd);

    SetUserFilesWorkDir();
    FILE* f = FileOpen("gta_sa.set", "rb");
    if (f) {
        if (!gControls.Func_53ebf0(f))
            gControls.Func_541470();
        FileClose(f);
    }
    SetWorkDir("");
    SetErrorMode(SEM_FAILCRITICALERRORS);

    MSG msg;
    WINDOWPLACEMENT wp;
    CVector2D v; // outside the loop only for the frame layout
    for (;;) {
        v.x = gScreenW * 0.5;
        gField_d1dc48 = 1;
        v.y = gScreenH * 0.5;
        Func_6372f0(&v);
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
        if (p->NumberOfAdaptersInGroup & 0x80)
            p->NumberOfAdaptersInGroup &= ~0x80;
        if (caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA)
            n = 1;
        if (caps.Caps2 & D3DCAPS2_CANCALIBRATEGAMMA)
            n++;
        if (n == 0)
            gGammaControl.m_enabled = 0;
        // (one mismatch above: the original stores gField_d1dc48 after the first fmul, not before)

        while (!g_ca3dbc && !gMenu.m_bStartGameLoading) {
            if (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE | PM_NOYIELD)) {
                if (msg.message == WM_QUIT)
                    break;
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            } else if (gField_94db20) {
                switch (gField_d19020) {
                    case 0:
                        gField_d19020 = gField_d1dc28 ? 5 : 1;
                        break;
                    case 1:
                        if (!gField_d1dc2c)
                            Func_77b5d0(nCmdShow, "movies\\Logo.mpg");
                        gField_d19020 = 2;
                        break;
                    case 3:
                        if (gPtr_d1dc38)
                            gPtr_d1dc38->Stop();
                        ReleaseMovieObjects();
                        if (gSystemLanguage == 12 || gSystemLanguage == 7)
                            Func_77b5d0(nCmdShow, "movies\\GTAtitlesGER.mpg");
                        else
                            Func_77b5d0(nCmdShow, "movies\\GTAtitles.mpg");
                        gField_d19020 = 4;
                        break;
                    case 2:
                    case 4:
                        Func_552d70();
                        if (gField_d1dc2c || gControls.Func_53b320() || ((CControllerState*)CPad::GetPad(0))->HasInput() || (CPad::GetPad(0), gMouseCur.lmb && !gMouseOld.lmb) || CPad::GetPad(0)->IsCutsceneSkipKeyPressed() || CPad::GetPad(0)->IsStdKeyJustDown(0x20) || CPad::GetPad(0)->Func_778d50() || CPad::GetPad(0)->Func_778d90())
                            gField_d19020++;
                        break;
                    case 5:
                        if (gPtr_d1dc38)
                            gPtr_d1dc38->Stop();
                        ReleaseMovieObjects();
                        InitLoadingScreen(1);
                        Func_59d160(-1);
                        if (!Func_5d7580())
                            g_ca3dbc = 1;
                        Func_5dd290();
                        gField_d19020 = 6;
                        gField_d1400c = (((const D3DCAPS9*)RwD3D9GetCaps())->RasterCaps >> 17) & 1; // D3DPRASTERCAPS_ANISOTROPY
                        break;
                    case 6:
                        g_c3396b = 1;
                        g_c33a1d = 1;
                        if (gField_94db14) {
                            gField_c33a08 = gVideoMode;
                            gField_c33a0c = gVideoMode;
                            gField_94db14 = 0;
                        }
                        gField_d19020 = 7;
                        Func_59d2b0(-1);
                        break;
                    case 7:
                        GetWindowPlacement(gp_ca3dc0->hWnd, &wp);
                        if (wp.showCmd != SW_SHOWMINIMIZED)
                            Func_637a10(0x1b, 0);
                        if (g_c33994 && !g_c33998)
                            break;
                        gField_d19020 = 8;
                        if (!g_c33998)
                            break;
                        // fall through
                    case 8:
                        AudioEngine.StartLoadingTune();
                        Func_54e920();
                        gField_d19020 = 9;
                        g_c33a1d = 0;
                        AudioEngine.InitialisePostLoading();
                        break;
                    case 9: {
                        float r = (float)TimerRead() / (float)TimerFreq();
                        if (gField_d1dc48 && (!(gField_c33984 || gReplayMode == 1 || AudioEngine.IsBeatInfoPresent()) || r > 1000.0 / gField_ca3db8))
                            Func_637a10(0x1a, (void*)1);
                        break;
                    }
                }
                if (!gAppActive_d1dc4c)
                    gAppActive_d1dc4c = 1;
            } else {
                if (gAppActive_d1dc4c == 1)
                    gAppActive_d1dc4c = 0;
                Sleep(100);
            }
        }
        gField_d1dc48 = 0;
        gMenu.Func_5882f0();
        if (!gMenu.m_bStartGameLoading)
            break;
        Func_43a850();
        Func_552b40();
        StreamingDisableTimer();
        if (g_c33998) {
            Draft_54c3a0();
            Draft_54c4d0();
            g_c33998 = 0;
        } else if (bFirst) {
            StreamingDisableTimer();
            gField_d19020 = gMenu.field_5e == 1 ? 6 : 8;
        } else {
            Func_43a850();
            Draft_54c3a0();
            StreamingDisableTimer();
            Draft_54c4d0();
        }
        bFirst = 0;
        gMenu.m_bStartGameLoading = 0;
        gMenu.field_5e = 0;
    }

    if (gField_d19020 == 9)
        Draft_54c7c0();
    AudioEngine.Shutdown();
    FreeVideoModeNames();
    Func_637a10(0x16, 0);
    DestroyWindow(gp_ca3dc0->hWnd);
    Func_637a10(0x19, 0);
    free(argv);
    ShowCursor(TRUE);
    SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &sk[0], SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, TRUE, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, TRUE, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, TRUE, NULL, SPIF_SENDCHANGE);
    Func_778600();
    SetErrorMode(0);
    return msg.wParam;
}
