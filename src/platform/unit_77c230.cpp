// unit_77c230.cpp, 0x77c230-0x77d704 (5 functions, no RTTI). Done: 0x77ce10 (window class), WinMain.
// 0x77ce10 is static: MSVC gave it a custom convention (hInstance in esi), which WinMain's code depends on.
// WinMain is called by the CRT startup at 0x858e50 as WinMain(0x400000, NULL, cmdline, nShow).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h> // IID at 0x8a187c is IID_IDirectInput8A (same bytes); DirectInput8Create is a thunk import
#include <d3d9.h>

// ---- Placeholder types (layouts only as far as WinMain proves them) ----

// *0xca3dc0 (pointer global): window/app state.
struct CStruct_ca3dc0 {
    HWND      hWnd;      // +0x0  from Func_779560 (creates the window?)
    HINSTANCE hInstance; // +0x4
    int       field_8;   // +0x8
    int       field_c[3];
    void*     field_18;  // +0x18 IDirectInput8A* (DirectInput8Create out-param)
};

// Returned by value from CClass_c33930::Func_54fd90 (0x14 bytes; callee writes bytes 0-6 and floats 8-10).
struct CStruct_54fd90 {
    unsigned char b[8]; // +0x0
    float f8, fc, f10;  // +0x8
};

// 0xbfd4e0 (global object; all calls thiscall)
class CClass_bfd4e0 {
public:
    int  Func_53b320();                                  // 0x53b320, returns eax
    void Func_53d9f0(const CStruct_54fd90& s, bool b);   // 0x53d9f0
    void Func_53eb60();                                  // 0x53eb60
    bool Func_53ebf0(FILE* f);                           // 0x53ebf0, returns al
    void Func_53ed00();                                  // 0x53ed00
    void Func_541470();                                  // 0x541470
};

// 0xc33930 (global object)
class CClass_c33930 {
public:
    CStruct_54fd90 Func_54fd90(); // 0x54fd90, struct returned via hidden pointer (ret 4)
};

// 0xc33938 (global object)
class CClass_c33938 {
public:
    void Func_5882f0(); // 0x5882f0
};

// 0x93c998 (global object)
class CClass_93c998 {
public:
    bool Func_513370(); // 0x513370
    void Func_513640(); // 0x513640
    void Func_513b50(); // 0x513b50
    void Func_513f40(); // 0x513f40
};

extern unsigned char gField_c007b8; // byte
extern unsigned char gField_c007cc; // byte

// Element of the array at 0xc007e8 (stride 0x134) returned by Func_550530.
class CClass_c007e8 {
public:
    bool Func_4dfb00();      // 0x4dfb00, al
    bool Func_4dfb30(int a); // 0x4dfb30, al, ret 4
    bool Func_54fb40();      // 0x54fb40, al
    bool Func_778d50();      // 0x778d50, al
    bool Func_778d90();      // 0x778d90, al
    // Reads only globals; the call to Func_550530 before it stays (result unused).
    bool Inline_c007b8() { return gField_c007b8 && !gField_c007cc; }
};

// Returned by Func_82f570 (0xd283c0).
struct CStruct_82f570 {
    unsigned char pad_0[0x24];
    unsigned field_24_lo : 17; // +0x24
    unsigned field_24_b17 : 1;
    unsigned char pad_28[0xec - 0x28];
    unsigned field_ec;         // +0xec
};

// *0xd1dc38: COM-style object (this pushed, callee cleans); slot 9 (+0x24) called.
class CClass_d1dc38 {
public:
    virtual void __stdcall Vf_00();
    virtual void __stdcall Vf_04();
    virtual void __stdcall Vf_08();
    virtual void __stdcall Vf_0c();
    virtual void __stdcall Vf_10();
    virtual void __stdcall Vf_14();
    virtual void __stdcall Vf_18();
    virtual void __stdcall Vf_1c();
    virtual void __stdcall Vf_20();
    virtual void __stdcall Vf_24();
};

struct CVector2_6372f0 { float x, y; };

// ---- Functions (all cdecl unless noted) ----
int            Func_77aab0();                         // 0x77aab0, eax
int            Func_637a10(int msg, int arg);         // 0x637a10, eax
// noalias only to match: lets argc live in a register and its stack slot be shared (frame 0x1ac);
// the original probably knew this from the callee being in the same file.
__declspec(noalias) char** Func_77a520(char* cmdLine, int* argc); // 0x77a520, returns argv
HWND           Func_779560(HINSTANCE hInstance);      // 0x779560
void           Func_77ab60(bool b);                   // 0x77ab60
void           Func_77cd20();                         // 0x77cd20 (same unit)
void           Func_548800();                         // 0x548800
FILE*          Func_5488a0(const char* name, const char* mode); // 0x5488a0, jmp to CRT 0x856e69 (fopen-like)
void           Func_548970(FILE* f);                  // 0x548970, jmp to CRT 0x856b31 (fclose-like)
void           Func_548760(const char* s);            // 0x548760
void           Func_6372f0(CVector2_6372f0* v);       // 0x6372f0, jmp 0x7793e0
IDirect3DDevice9* Func_82e5a0();                      // 0x82e5a0; slot 7 + 0x130-byte arg + D3DCAPS2 bits = GetDeviceCaps
CStruct_82f570* Func_82f570();                        // 0x82f570
void           Func_77b5d0(int nShow, const char* movie); // 0x77b5d0, plays a movie (strings)
void           Func_77a8c0();                         // 0x77a8c0
void           Func_552d70();                         // 0x552d70
CClass_c007e8* Func_550530(int i);                    // 0x550530, &array_c007e8[i]
void           Func_59cba0(int a);                    // 0x59cba0
void           Func_59d160(int a);                    // 0x59d160
bool           Func_5d7580();                         // 0x5d7580, al
void           Func_5dd290();                         // 0x5dd290
void           Func_59d2b0(int a);                    // 0x59d2b0
void           Func_54e920();                         // 0x54e920
unsigned       Func_57a890();                         // 0x57a890
unsigned       Func_57a840();                         // 0x57a840
void           Func_43a850();                         // 0x43a850
void           Func_552b40();                         // 0x552b40 (empty)
void           Func_57a8b0();                         // 0x57a8b0
void           Func_54c3a0();                         // 0x54c3a0
void           Func_54c4d0();                         // 0x54c4d0
void           Func_54c7c0();                         // 0x54c7c0
void           Func_779ad0();                         // 0x779ad0
void           Func_778600();                         // 0x778600 (empty)

// ---- Globals ----
extern CClass_bfd4e0   gObj_bfd4e0;
extern CClass_c33930   gObj_c33930;
extern CClass_c33938   gObj_c33938;
extern CClass_93c998   gObj_93c998;
extern CStruct_ca3dc0* gp_ca3dc0;     // 0xca3dc0
extern CClass_d1dc38*  gp_d1dc38;     // 0xd1dc38
extern int           gField_ca3db0;   // 0xca3db0 (width?)
extern int           gField_ca3db4;   // 0xca3db4 (height?)
extern int           gField_ca3db8;   // 0xca3db8 (fild)
extern int           gField_ca3dbc;   // 0xca3dbc quit flag
extern int           gField_94db14;
extern int           gField_94db20;
extern int           gField_94db24;
extern unsigned char gField_abaa48;
extern unsigned char gField_c3396b;
extern unsigned char gField_c33984;
extern unsigned char gField_c33994;
// Two adjacent flags; the original clears both with one word store, which MSVC only does for
// adjacent members of one object, so they are members here (enclosing object unknown).
struct CFlags_c33995 {
    unsigned char field_0; // 0xc33995
    unsigned char field_1; // 0xc33996
};
extern CFlags_c33995 gFlags_c33995;
extern unsigned char gField_c33998;
extern int           gField_c339b4;   // language? (7 and 12 pick GTAtitlesGER.mpg)
extern unsigned char gField_c33a04;
extern int           gField_c33a08;
extern int           gField_c33a0c;
extern unsigned char gField_c33a1d;
extern unsigned char gField_d1400c;
extern int           gField_d19020;   // state machine
extern unsigned char gField_d1dc28;
extern int           gField_d1dc2c;
extern int           gField_d1dc48;
extern int           gField_d1dc4c;
extern int           gField_d1dc78;
extern int           gField_d1dc80;
extern float         gField_d1dc84;
extern float         gField_d1dc88;
extern float         gField_d1dc8c;

extern char* gField_94db28; // 0x94db28 window class name

LRESULT CALLBACK Func_77c230(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam); // 0x77c230 window proc (same unit)

// 0x77ce10
static BOOL Func_77ce10(HINSTANCE hInstance)
{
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
    wc.lpszClassName = gField_94db28;
    return RegisterClassA(&wc);
}

// 0x77ce70 target: _WinMain@16
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    char bFirst = 1;
    SystemParametersInfoA(SPI_SETFOREGROUNDLOCKTIMEOUT, 0, NULL, SPIF_SENDCHANGE);
    if (Func_77aab0())
        return 0;
    if (!Func_637a10(0x18, 0))
        return 0;
    if (!Func_77ce10(hInstance))
        return 0;

    int argc;
    char* cmdLine = GetCommandLineA();
    char** argv = Func_77a520(cmdLine, &argc);
    for (int i = 1; i < argc; i++)
        Func_637a10(0x25, (int)argv[i]);

    gp_ca3dc0->hWnd = Func_779560(hInstance);
    if (!gp_ca3dc0->hWnd)
        return 0;
    gp_ca3dc0->hInstance = hInstance;
    gObj_bfd4e0.Func_53eb60();
    gObj_bfd4e0.Func_53ed00();
    if (gp_ca3dc0->field_18
        || SUCCEEDED(DirectInput8Create(GetModuleHandleA(NULL), DIRECTINPUT_VERSION, IID_IDirectInput8A, &gp_ca3dc0->field_18, NULL))) {
        Func_77ab60(false);
        Func_77cd20();
    }
    {
        gObj_bfd4e0.Func_53d9f0(gObj_c33930.Func_54fd90(), gField_c33a04 == 0);
    }
    if (!Func_637a10(0x15, (int)gp_ca3dc0->hWnd)) {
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
        Func_637a10(1, (int)argv[i]);

    {
        RECT rect = { 0, 0, gField_ca3db0, gField_ca3db4 };
        Func_637a10(0, (int)&rect);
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

    Func_548800();
    FILE* f = Func_5488a0("gta_sa.set", "rb");
    if (f) {
        if (!gObj_bfd4e0.Func_53ebf0(f))
            gObj_bfd4e0.Func_541470();
        Func_548970(f);
    }
    Func_548760("");
    SetErrorMode(SEM_FAILCRITICALERRORS);

    MSG msg;
    WINDOWPLACEMENT wp;
    CVector2_6372f0 v; // outside the loop only for the frame layout
    for (;;) {
        v.x = gField_ca3db0 * 0.5;
        gField_d1dc48 = 1;
        v.y = gField_ca3db4 * 0.5;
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

        while (!gField_ca3dbc && !gFlags_c33995.field_0) {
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
                        gp_d1dc38->Vf_24();
                    Func_77a8c0();
                    if (gField_c339b4 == 12 || gField_c339b4 == 7)
                        Func_77b5d0(nCmdShow, "movies\\GTAtitlesGER.mpg");
                    else
                        Func_77b5d0(nCmdShow, "movies\\GTAtitles.mpg");
                    gField_d19020 = 4;
                    break;
                case 2:
                case 4:
                    Func_552d70();
                    if (gField_d1dc2c || gObj_bfd4e0.Func_53b320() || Func_550530(0)->Func_54fb40()
                        || Func_550530(0)->Inline_c007b8() || Func_550530(0)->Func_4dfb00()
                        || Func_550530(0)->Func_4dfb30(0x20) || Func_550530(0)->Func_778d50()
                        || Func_550530(0)->Func_778d90())
                        gField_d19020++;
                    break;
                case 5:
                    if (gp_d1dc38)
                        gp_d1dc38->Vf_24();
                    Func_77a8c0();
                    Func_59cba0(1);
                    Func_59d160(-1);
                    if (!Func_5d7580())
                        gField_ca3dbc = 1;
                    Func_5dd290();
                    gField_d19020 = 6;
                    gField_d1400c = Func_82f570()->field_24_b17;
                    break;
                case 6:
                    gField_c3396b = 1;
                    gField_c33a1d = 1;
                    if (gField_94db14) {
                        gField_c33a08 = gField_94db24;
                        gField_c33a0c = gField_94db24;
                        gField_94db14 = 0;
                    }
                    gField_d19020 = 7;
                    Func_59d2b0(-1);
                    break;
                case 7:
                    GetWindowPlacement(gp_ca3dc0->hWnd, &wp);
                    if (wp.showCmd != SW_SHOWMINIMIZED)
                        Func_637a10(0x1b, 0);
                    if (gField_c33994 && !gField_c33998)
                        break;
                    gField_d19020 = 8;
                    if (!gField_c33998)
                        break;
                    // fall through
                case 8:
                    gObj_93c998.Func_513640();
                    Func_54e920();
                    gField_d19020 = 9;
                    gField_c33a1d = 0;
                    gObj_93c998.Func_513b50();
                    break;
                case 9: {
                    float r = (float)Func_57a890() / (float)Func_57a840();
                    if (gField_d1dc48
                        && (!(gField_c33984 || gField_abaa48 == 1 || gObj_93c998.Func_513370())
                            || r > 1000.0 / gField_ca3db8))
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
        gObj_c33938.Func_5882f0();
        if (!gFlags_c33995.field_0)
            break;
        Func_43a850();
        Func_552b40();
        Func_57a8b0();
        if (gField_c33998) {
            Func_54c3a0();
            Func_54c4d0();
            gField_c33998 = 0;
        } else if (bFirst) {
            Func_57a8b0();
            gField_d19020 = gFlags_c33995.field_1 == 1 ? 6 : 8;
        } else {
            Func_43a850();
            Func_54c3a0();
            Func_57a8b0();
            Func_54c4d0();
        }
        bFirst = 0;
        gFlags_c33995.field_0 = 0;
        gFlags_c33995.field_1 = 0;
    }

    if (gField_d19020 == 9)
        Func_54c7c0();
    gObj_93c998.Func_513f40();
    Func_779ad0();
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
