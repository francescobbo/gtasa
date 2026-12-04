// unit_77c230.cpp, 0x77c230-0x77d704 (5 functions, no RTTI). Matched: 0x77c950 (pad read), 0x77cd20 (pad init),
// 0x77ce10 (window class). Near: 0x77c230 (window proc, register allocation: msg in edi, original esi),
// WinMain (one store-order difference).
// 0x77ce10 is static: MSVC gave it a custom convention (hInstance in esi), which WinMain's code depends on.
// WinMain is called by the CRT startup at 0x858e50 as WinMain(0x400000, NULL, cmdline, nShow).
#include <windows.h>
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

// ---- Placeholder types (layouts only as far as WinMain proves them) ----

// *0xca3dc0 (pointer global): window/app state.
struct CStruct_ca3dc0 {
    HWND hWnd;           // +0x0  from CreateMainWindow (creates the window?)
    HINSTANCE hInstance; // +0x4
    int field_8;         // +0x8
    int field_c[3];
    void* field_18;                 // +0x18 IDirectInput8A* (DirectInput8Create out-param)
    int field_1c;                   // +0x1c
    IDirectInputDevice8A* field_20; // +0x20 pad 0 device (0x77c950, 0x77cd20)
    IDirectInputDevice8A* field_24; // +0x24 pad 1 device
};

// Returned by value from CClass_c33930::Func_54fd90 (0x14 bytes; callee writes bytes 0-6 and floats 8-10).
struct CStruct_54fd90 {
    unsigned char b[8]; // +0x0
    float f8, fc, f10;  // +0x8
};

// 0xbfd4e0 (global object; all calls thiscall)
class CClass_bfd4e0 {
public:
    int Func_53b320();                                 // 0x53b320, returns eax
    void Func_53d9f0(const CStruct_54fd90& s, bool b); // 0x53d9f0
    void Func_53eb60();                                // 0x53eb60
    bool Func_53ebf0(FILE* f);                         // 0x53ebf0, returns al
    void Func_53ed00();                                // 0x53ed00
    void Func_541470();                                // 0x541470
    void Func_53ff90(int a);                           // 0x53ff90, ret 4

    unsigned char field_0; // +0x0 1 until the first DirectInput read
    DIJOYSTATE2 field_4;   // +0x4 previous joystick state
    DIJOYSTATE2 field_114; // +0x114 current joystick state
};

// 0xc33930 (global object)
class CClass_c33930 {
public:
    CStruct_54fd90 Func_54fd90(); // 0x54fd90, struct returned via hidden pointer (ret 4)
};

// 0xc33938 (global object)
class CClass_c33938 {
public:
    void Func_590410(); // 0x590410
    void Func_5882f0(); // 0x5882f0
};

// 0x93c998 (global object)

extern unsigned char gMouseCur; // byte
extern unsigned char gMouseOld; // byte

// Element of the array at 0xc007e8 (stride 0x134) returned by GetPad.
class CClass_c007e8 {
public:
    bool Func_4dfb00();                       // 0x4dfb00, al
    static bool __stdcall Func_4dfb30(int a); // 0x4dfb30, al, ret 4 (a plain stdcall: it never reads ecx)
    bool Func_54fb40();                       // 0x54fb40, al
    bool Func_778d50();                       // 0x778d50, al
    bool Func_778d90();                       // 0x778d90, al
    // Reads only globals; the call to GetPad before it stays (result unused).
    void Func_5524d0(int a, int b); // 0x5524d0, ret 8
    bool Inline_c007b8() { return gMouseCur && !gMouseOld; }

    unsigned char pad_0[0xa8];
    short field_a8; // +0xa8 written from the axes in 0x77c950
    short field_aa; // +0xaa
    short field_ac; // +0xac
    short field_ae; // +0xae
};

// 0xbd6f60 (global object)
class CClass_bd6f60 {
public:
    bool Func_4e3b20();                // 0x4e3b20, al
    unsigned char GetDVDDriveLetter(); // 0x4e3b30, al: a drive letter (compared with 'A')
    bool Func_4e3b40();                // 0x4e3b40, al: true once the audio DVD is back ("has been inserted")

    unsigned char field_0; // +0x0
};

// Returned by Func_82f570 (0xd283c0).
struct CStruct_82f570 {
    unsigned char pad_0[0x24];
    unsigned field_24_lo : 17; // +0x24
    unsigned field_24_b17 : 1;
    unsigned char pad_28[0xec - 0x28];
    unsigned field_ec; // +0xec
};

struct CVector2_6372f0 {
    float x, y;
};

// 0xd1dc90: per-pad state, indexed by pad (0x77c950, 0x77cd20).
struct CPad_d1dc90 {
    int field_0;           // +0x0
    unsigned char field_4; // +0x4 set when the pad's DirectInput device exists
    unsigned char field_5; // +0x5
    unsigned char field_6; // +0x6
    DWORD vendorId;        // +0x8 LOWORD of DIPROP_VIDPID
    DWORD productId;       // +0xc HIWORD of DIPROP_VIDPID
};
extern CPad_d1dc90 gPads_d1dc90[2];

// ---- Functions (all cdecl unless noted) ----
void Func_421900(const char* s);                             // 0x421900 (gets "Active"/"Inactive")
void ReleaseMovieObject();                                   // 0x77ae90
void Func_54b9c0();                                          // 0x54b9c0
void Func_77a820();                                          // 0x77a820
void Func_77a010(int a);                                     // 0x77a010
void Func_77a040();                                          // 0x77a040
void Func_7437b0();                                          // 0x7437b0
void Func_5cc720();                                          // 0x5cc720
bool Func_77b850(LPARAM* out, LPARAM lParam, WPARAM wParam); // 0x77b850, al
void SendKeyboardEvent(int msg, void* arg);                  // 0x6373c0
void Func_77bd20(LPARAM* key, int down);                     // 0x77bd20
void InitPads();                                             // 0x77b7f0
void Func_77bf30(int pad, XINPUT_STATE* state);              // 0x77bf30
void SendKeyboardEvent_637400(int msg, void* arg);           // 0x637400
BOOL IsAlreadyRunning();                                     // 0x77aab0 (unit_77aab0.cpp): single-instance guard
int Func_637a10(int msg, int arg);                           // 0x637a10, eax
// noalias only to match: lets argc live in a register and its stack slot be shared (frame 0x1ac);
// the original probably knew this from the callee being in the same file.
__declspec(noalias) char** Func_77a520(char* cmdLine, int* argc); // 0x77a520, returns argv
HWND CreateMainWindow(HINSTANCE hInstance);                       // 0x779560
void CreateMouseDevice(bool b);                                   // 0x77ab60
void Func_77cd20();                                               // 0x77cd20 (same unit)
void SetUserFilesWorkDir();                                       // 0x548800
FILE* FileOpen(const char* name, const char* mode);               // 0x5488a0, jmp to CRT 0x856e69 (fopen-like)
void FileClose(FILE* f);                                          // 0x548970, jmp to CRT 0x856b31 (fclose-like)
void SetWorkDir(const char* s);                                   // 0x548760
void Func_6372f0(CVector2_6372f0* v);                             // 0x6372f0, jmp 0x7793e0
IDirect3DDevice9* Func_82e5a0();                                  // 0x82e5a0; slot 7 + 0x130-byte arg + D3DCAPS2 bits = GetDeviceCaps
CStruct_82f570* Func_82f570();                                    // 0x82f570
void Func_77b5d0(int nShow, const char* movie);                   // 0x77b5d0, plays a movie (strings)
void ReleaseMovieObjects();                                       // 0x77a8c0
void Func_552d70();                                               // 0x552d70
CClass_c007e8* GetPad(int i);                                     // 0x550530, &array_c007e8[i]
void InitLoadingScreen(int a);                                    // 0x59cba0
void Func_59d160(int a);                                          // 0x59d160
bool Func_5d7580();                                               // 0x5d7580, al
void Func_5dd290();                                               // 0x5dd290
void Func_59d2b0(int a);                                          // 0x59d2b0
void Func_54e920();                                               // 0x54e920
unsigned TimerRead();                                             // 0x57a890
unsigned TimerFreq();                                             // 0x57a840
void Func_43a850();                                               // 0x43a850
void Func_552b40();                                               // 0x552b40 (empty)
void StreamingDisableTimer();                                     // 0x57a8b0
void Func_54c3a0();                                               // 0x54c3a0
void Func_54c4d0();                                               // 0x54c4d0
void Func_54c7c0();                                               // 0x54c7c0
void FreeVideoModeNames();                                        // 0x779ad0
void Func_778600();                                               // 0x778600 (empty)

// ---- Globals ----
extern CClass_bfd4e0 gControls;
extern CClass_c33930 gMouseInvert;
extern CClass_c33938 gMenu;
extern CAudioEngine gAudio;
extern CStruct_ca3dc0* gApp; // 0xca3dc0
// 0xd1dc38: slots Run/Pause/Stop/GetState (+0x1c..+0x28) with "Failed to run/pause the MPEG"
// and State_Running checks in the window proc, so a DirectShow IMediaControl (movies).
extern IMediaControl* gp_d1dc38;
extern int gScreenW;      // 0xca3db0 (width?)
extern int gScreenH;      // 0xca3db4 (height?)
extern int gField_ca3db8; // 0xca3db8 (fild)
extern int g_ca3dbc;      // 0xca3dbc quit flag
extern int gField_94db14;
extern int gField_94db20;
extern int gVideoMode;
extern unsigned char gField_abaa48;
extern unsigned char g_c3396b;
extern unsigned char gField_c33984;
extern unsigned char g_c33994;
// Two adjacent flags; the original clears both with one word store, which MSVC only does for
// adjacent members of one object, so they are members here (enclosing object unknown).
struct CFlags_c33995 {
    unsigned char field_0; // 0xc33995
    unsigned char field_1; // 0xc33996
};
extern CFlags_c33995 gFlags_c33995;
extern unsigned char gField_c33998;
extern int gField_c339b4; // language? (7 and 12 pick GTAtitlesGER.mpg)
extern unsigned char gField_c33a04;
extern int gField_c33a08;
extern int gField_c33a0c;
extern unsigned char g_c33a1d;
extern unsigned char gField_d1400c;
extern int gField_d19020; // state machine
extern unsigned char gField_d1dc28;
extern int gField_d1dc2c;
extern int gField_d1dc48;
extern int gField_d1dc4c;
extern int gField_d1dc78;
extern int gField_d1dc80;
extern float gField_d1dc84;
extern float gField_d1dc88;
extern float gField_d1dc8c;

extern CClass_bd6f60 gAudioHardware;
extern unsigned char gField_bd6f3d;
extern unsigned char gField_c0fd39; // set while waiting for the audio DVD
extern unsigned char gField_c33990;
extern unsigned char gField_d1dc29;
extern int gField_d1dfb4;
extern int gField_c33a14;              // mouse x (WM_MOUSEMOVE)
extern int gField_c33a18;              // mouse y
extern D3DGAMMARAMP gGammaRamp_d19028; // SetGammaRamp on deactivation
extern D3DGAMMARAMP gGammaRamp_d19628; // SetGammaRamp on activation
extern unsigned char gField_bfd70c;
extern unsigned char g_c007a0;
extern unsigned char gField_c339e5; // negate axis X
extern unsigned char gField_c339e6; // negate axis Y
extern unsigned char gField_c339e7; // negate axis Z
extern unsigned char gField_c339e8; // negate axis Rz
extern unsigned char gField_c339e9; // swap X/Y targets
extern unsigned char gField_c339ea; // swap Z/Rz targets
extern float gField_d18b10;
extern float gField_d18b14;
extern float gField_d18b18;
extern float gField_d18b1c;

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
                Func_637a10(0, (intptr_t)&r);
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
                gAudio.PauseAllSounds();
                gField_94db20 = 0;
                SetTimer(hWnd, 1, (UINT)(1000.0 / gField_ca3db8), NULL);
                Func_637a10(0x26, 0);
            } else {
                Func_421900("Active");
                gAudio.ResumeAllSounds();
                ShowCursor(FALSE);
                Func_637a10(0x26, 1);
                gField_94db20 = 1;
            }
            GetPad(0)->Func_5524d0(0, 1);
            GetPad(1)->Func_5524d0(0, 1);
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
            if (gField_d1dc29) {
                IDirect3DDevice9* dev = Func_82e5a0();
                if (!wParam) {
                    if (dev)
                        dev->SetGammaRamp(0, D3DSGR_CALIBRATE, &gGammaRamp_d19028);
                } else if (dev) {
                    dev->SetGammaRamp(0, D3DSGR_CALIBRATE, &gGammaRamp_d19628);
                }
            }
            switch (gField_d19020) {
                case 0:
                    if (!LOWORD(wParam) && gApp->field_8)
                        gField_d1dc2c = 1;
                    break;
                case 2:
                case 4: {
                    OAFilterState& state = lParam; // the original reuses the parameter
                    gp_d1dc38->GetState(10, &state);
                    if (!LOWORD(wParam)) {
                        if (state == State_Running && gp_d1dc38) {
                            if (gp_d1dc38->Pause() != S_OK)
                                OutputDebugStringA("Failed to pause the MPEG");
                            else
                                Func_77a010(1);
                        }
                    } else {
                        Func_77a820();
                        if (state != State_Running && gp_d1dc38) {
                            if (gp_d1dc38->Run() != S_OK) {
                                OutputDebugStringA("Failed to run the MPEG");
                            } else {
                                Func_77a010(2);
                                SetFocus(gApp->hWnd);
                            }
                        }
                    }
                    break;
                }
            }
            GetPad(0)->Func_5524d0(0, 1);
            GetPad(1)->Func_5524d0(0, 1);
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
                Func_637a10(0x1a, 1);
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
            gField_c33a14 = (short)LOWORD(lParam);
            gField_c33a18 = (short)HIWORD(lParam);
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
                if (vol->dbcv_devicetype == DBT_DEVTYP_VOLUME && gAudioHardware.field_0 && gAudioHardware.Func_4e3b20() && (vol->dbcv_flags & DBTF_MEDIA)) {
                    unsigned char drive = gAudioHardware.GetDVDDriveLetter();
                    if (drive >= 'A' && (vol->dbcv_unitmask & (1 << (drive - 'A')))) {
                        OutputDebugStringA("About to check CD drive...");
                        gField_c0fd39 = 1;
                        if (gField_bd6f3d == 1)
                            Func_5cc720();
                        gMenu.Func_590410();
                        for (;;) {
                            if (gField_c33990) {
                                OutputDebugStringA("Exiting game as Audio CD was not inserted");
                                break;
                            }
                            if (gAudioHardware.Func_4e3b40()) {
                                OutputDebugStringA("GTA Audio DVD has been inserted");
                                gField_c0fd39 = 0;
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
        dev = &gApp->field_20;
    else if (pad == 1)
        dev = &gApp->field_24;
    XINPUT_STATE xs;
    DIJOYSTATE2 js;
    bool isXInput = XInputGetState(pad, &xs) == ERROR_SUCCESS;
    if (isXInput) {
        Func_77bf30(pad, &xs);
    } else {
        if (!*dev)
            return S_OK;
        gField_bfd70c = 1;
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
        if (gControls.field_0 == 1) {
            gControls.field_4 = js;
            gControls.field_114 = js;
            gControls.field_0 = 0;
        } else {
            gControls.field_4 = gControls.field_114;
            gControls.field_114 = js;
        }
    }
    SendKeyboardEvent_637400(0x20, &pad);
    if (!isXInput && *dev) {
        gField_d18b18 = js.lX / 2000.0;
        gField_d18b1c = js.lY / 2000.0;
        if (LOWORD(js.rgdwPOV[0]) != 0xFFFF) {
            float a = (float)js.rgdwPOV[0] / 100.0;
            a = a * 3.1415927f / 180.0;
            gField_d18b18 = sin(a);
            gField_d18b1c = cos(a) * -1.0;
        }
        if (gPads_d1dc90[pad].field_6 && gPads_d1dc90[pad].field_5) {
            gField_d18b10 = js.lZ / 2000.0;
            gField_d18b14 = js.lRz / 2000.0;
        }
    }
    pad = g_c007a0 != 0; // the original reuses the parameter
    SendKeyboardEvent_637400(0x20, &pad);
    SendKeyboardEvent_637400(0x1f, &pad);
    pad = g_c007a0 != 0;
    CClass_c007e8* p = GetPad(pad);
    if (fabs(gField_d18b18) > 0.3f) {
        if (gField_c339e5)
            gField_d18b18 = -gField_d18b18;
        if (!gField_c339e9)
            p->field_a8 = (short)(gField_d18b18 * 128.0);
        else
            p->field_aa = (short)(gField_d18b18 * 128.0);
    }
    if (fabs(gField_d18b1c) > 0.3f) {
        if (gField_c339e6)
            gField_d18b1c = -gField_d18b1c;
        if (!gField_c339e9)
            p->field_aa = (short)(gField_d18b1c * 128.0);
        else
            p->field_a8 = (short)(gField_d18b1c * 128.0);
    }
    if (fabs(gField_d18b10) > 0.3f) {
        if (gField_c339e7)
            gField_d18b10 = -gField_d18b10;
        if (!gField_c339ea)
            p->field_ac = (short)(gField_d18b10 * 128.0);
        else
            p->field_ae = (short)(gField_d18b10 * 128.0);
    }
    if (fabs(gField_d18b14) > 0.3f) {
        if (gField_c339e8)
            gField_d18b14 = -gField_d18b14;
        if (!gField_c339ea)
            p->field_ae = (short)(gField_d18b14 * 128.0);
        else
            p->field_ac = (short)(gField_d18b14 * 128.0);
    }
    return S_OK;
}

// 0x77cd20
void Func_77cd20() {
    gPads_d1dc90[0].field_0 = 0;
    gPads_d1dc90[0].field_4 = 0;
    gPads_d1dc90[0].field_5 = 0;
    gPads_d1dc90[0].field_6 = 0;
    gPads_d1dc90[1].field_0 = 0;
    gPads_d1dc90[1].field_4 = 0;
    gPads_d1dc90[1].field_5 = 0;
    gPads_d1dc90[1].field_6 = 0;
    InitPads();
    DIPROPDWORD prop;
    if (gApp->field_20) {
        gPads_d1dc90[0].field_4 = 1;
        DIDEVCAPS caps;
        caps.dwSize = sizeof(caps);
        gApp->field_20->GetCapabilities(&caps);
        prop.diph.dwSize = sizeof(DIPROPDWORD);
        prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        prop.diph.dwObj = 0;
        prop.diph.dwHow = DIPH_DEVICE;
        gApp->field_20->GetProperty(DIPROP_VIDPID, &prop.diph);
        gPads_d1dc90[0].vendorId = LOWORD(prop.dwData);
        gPads_d1dc90[0].productId = HIWORD(prop.dwData);
        gControls.Func_53ff90(0x20);
    }
    if (gApp->field_24) {
        gApp->field_24->GetProperty(DIPROP_VIDPID, &prop.diph); // sic: header only set up if pad 0 exists
        gPads_d1dc90[1].vendorId = LOWORD(prop.dwData);
        gPads_d1dc90[1].productId = HIWORD(prop.dwData);
        gPads_d1dc90[1].field_4 = 1;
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
    char** argv = Func_77a520(cmdLine, &argc);
    for (int i = 1; i < argc; i++)
        Func_637a10(0x25, (intptr_t)argv[i]);

    gApp->hWnd = CreateMainWindow(hInstance);
    if (!gApp->hWnd)
        return 0;
    gApp->hInstance = hInstance;
    gControls.Func_53eb60();
    gControls.Func_53ed00();
    if (gApp->field_18 || SUCCEEDED(DirectInput8Create(GetModuleHandleA(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8A, &gApp->field_18, NULL))) {
        CreateMouseDevice(false);
        Func_77cd20();
    }
    {
        gControls.Func_53d9f0(gMouseInvert.Func_54fd90(), gField_c33a04 == 0);
    }
    if (!Func_637a10(0x15, (intptr_t)gApp->hWnd)) {
        DestroyWindow(gApp->hWnd);
        Func_637a10(0x19, 0);
        return 0;
    }
    if (gField_d1dc78) {
        if (gApp->field_8) {
            SetWindowLongA(gApp->hWnd, GWL_STYLE, WS_POPUP);
            SetWindowPos(gApp->hWnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
        }
    } else {
        SetWindowLongA(gApp->hWnd, GWL_STYLE, WS_POPUP);
        SetWindowPos(gApp->hWnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED);
    }
    for (int i = 1; i < argc; i++)
        Func_637a10(1, (intptr_t)argv[i]);

    {
        RECT rect = {0, 0, gScreenW, gScreenH};
        Func_637a10(0, (intptr_t)&rect);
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
    ShowWindow(gApp->hWnd, nCmdShow);
    UpdateWindow(gApp->hWnd);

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
    CVector2_6372f0 v; // outside the loop only for the frame layout
    for (;;) {
        v.x = gScreenW * 0.5;
        gField_d1dc48 = 1;
        v.y = gScreenH * 0.5;
        Func_6372f0(&v);
        gField_d1dc84 = 0.5f;
        wp.length = sizeof(wp);
        gField_d1dc80 = 1;
        gField_d1dc88 = -1000.0f;
        gField_d1dc8c = 1000.0f;
        D3DCAPS9 caps;
        IDirect3DDevice9* dev = Func_82e5a0();
        int n = 0;
        dev->GetDeviceCaps(&caps);
        CStruct_82f570* p = Func_82f570();
        if (p->field_ec & 0x80)
            p->field_ec &= ~0x80;
        if (caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA)
            n = 1;
        if (caps.Caps2 & D3DCAPS2_CANCALIBRATEGAMMA)
            n++;
        if (n == 0)
            gField_d1dc80 = 0;
        // (one mismatch above: the original stores gField_d1dc48 after the first fmul, not before)

        while (!g_ca3dbc && !gFlags_c33995.field_0) {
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
                        if (gp_d1dc38)
                            gp_d1dc38->Stop();
                        ReleaseMovieObjects();
                        if (gField_c339b4 == 12 || gField_c339b4 == 7)
                            Func_77b5d0(nCmdShow, "movies\\GTAtitlesGER.mpg");
                        else
                            Func_77b5d0(nCmdShow, "movies\\GTAtitles.mpg");
                        gField_d19020 = 4;
                        break;
                    case 2:
                    case 4:
                        Func_552d70();
                        if (gField_d1dc2c || gControls.Func_53b320() || GetPad(0)->Func_54fb40() || GetPad(0)->Inline_c007b8() || GetPad(0)->Func_4dfb00() || GetPad(0)->Func_4dfb30(0x20) || GetPad(0)->Func_778d50() || GetPad(0)->Func_778d90())
                            gField_d19020++;
                        break;
                    case 5:
                        if (gp_d1dc38)
                            gp_d1dc38->Stop();
                        ReleaseMovieObjects();
                        InitLoadingScreen(1);
                        Func_59d160(-1);
                        if (!Func_5d7580())
                            g_ca3dbc = 1;
                        Func_5dd290();
                        gField_d19020 = 6;
                        gField_d1400c = Func_82f570()->field_24_b17;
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
                        GetWindowPlacement(gApp->hWnd, &wp);
                        if (wp.showCmd != SW_SHOWMINIMIZED)
                            Func_637a10(0x1b, 0);
                        if (g_c33994 && !gField_c33998)
                            break;
                        gField_d19020 = 8;
                        if (!gField_c33998)
                            break;
                        // fall through
                    case 8:
                        gAudio.StartLoadingTune();
                        Func_54e920();
                        gField_d19020 = 9;
                        g_c33a1d = 0;
                        gAudio.InitialisePostLoading();
                        break;
                    case 9: {
                        float r = (float)TimerRead() / (float)TimerFreq();
                        if (gField_d1dc48 && (!(gField_c33984 || gField_abaa48 == 1 || gAudio.IsBeatInfoPresent()) || r > 1000.0 / gField_ca3db8))
                            Func_637a10(0x1a, 1);
                        break;
                    }
                }
                if (!gField_d1dc4c)
                    gField_d1dc4c = 1;
            } else {
                if (gField_d1dc4c == 1)
                    gField_d1dc4c = 0;
                Sleep(100);
            }
        }
        gField_d1dc48 = 0;
        gMenu.Func_5882f0();
        if (!gFlags_c33995.field_0)
            break;
        Func_43a850();
        Func_552b40();
        StreamingDisableTimer();
        if (gField_c33998) {
            Func_54c3a0();
            Func_54c4d0();
            gField_c33998 = 0;
        } else if (bFirst) {
            StreamingDisableTimer();
            gField_d19020 = gFlags_c33995.field_1 == 1 ? 6 : 8;
        } else {
            Func_43a850();
            Func_54c3a0();
            StreamingDisableTimer();
            Func_54c4d0();
        }
        bFirst = 0;
        gFlags_c33995.field_0 = 0;
        gFlags_c33995.field_1 = 0;
    }

    if (gField_d19020 == 9)
        Func_54c7c0();
    gAudio.Shutdown();
    FreeVideoModeNames();
    Func_637a10(0x16, 0);
    DestroyWindow(gApp->hWnd);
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
