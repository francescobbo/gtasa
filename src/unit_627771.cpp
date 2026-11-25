#include <windows.h>
// Unit row 0x627771-0x6399c0 (no RTTI; boundaries not determined): platform event dispatcher used by
// WinMain (message ids 0x15..0x26 from WinMain's calls), its handlers and the settings block at 0xca3dac.
#include <string.h>
#include <stdio.h>

int  Func_54f000(int msg, int arg);   // 0x54f000: game-side handler, 2 = not handled
int  Func_77a220();                  // 0x77a220
void Func_779910();                  // 0x779910
int  Func_77b340();                  // 0x77b340
void Func_827660();                  // 0x827660
void Func_827740();                  // 0x827740
void Func_827970();                  // 0x827970
void* Func_779510();                 // 0x779510
int  Func_779520();                  // 0x779520: returns 1
void Func_779530();                  // 0x779530
int  Func_8279b0(void* a, int b, int c); // 0x8279b0
int  Func_8277b0(void* params);      // 0x8277b0
int  Func_8276b0();                  // 0x8276b0
void Func_827d70(int a);             // 0x827d70
void Func_827da0(int a);             // 0x827da0
int  Func_637b20(int hWnd);          // 0x637b20 (below)

// Block of globals at 0xca3dac (see unit_77aab0.cpp); names from usage only.
extern const char* gWindowTitle;  // 0xca3dac
extern int gField_ca3db0;         // 0xca3db0 (width?)
extern int gField_ca3db4;         // 0xca3db4 (height?)
extern int gField_ca3db8;         // 0xca3db8 (frame rate? WinMain's timer is 1000 / this)
extern int gField_ca3dbc;         // 0xca3dbc quit flag
extern int gField_ca3dc4;         // 0xca3dc4
extern int gField_ca3dd0;         // 0xca3dd0
extern int gField_ca3ddc;         // 0xca3ddc
extern int gField_946604;         // 0x946604, cleared by the "-vms" command-line option

extern char gSaveFilePrefix[]; // 0xca3c98: "<user files dir>\\GTASAsf" (save files GTASAsf<n>.b)

struct CListNode_4b0300;
struct CList_4b0300 { void AddToFront(CListNode_4b0300* node); }; // 0x4b0300
struct CClass_c9d5c8 { bool Func_635000(); };
// puts the 128 entries (0x98 bytes) on the free list at +0x4c00
// 0x635000
bool CClass_c9d5c8::Func_635000() {
    char* self = (char*)this;
    for (int i = 0; i < 0x80; i++)
        ((CList_4b0300*)(self + 0x4c00))->AddToFront((CListNode_4b0300*)(self + i * 0x98));
    return true;
}

struct CClass_ca21e0 { bool Func_635e00(); };
// puts the 32 entries (0x58 bytes) on the free list at +0xb0c
// 0x635e00
bool CClass_ca21e0::Func_635e00() {
    char* self = (char*)this;
    for (int i = 0; i < 0x20; i++)
        ((CList_4b0300*)(self + 0xb0c))->AddToFront((CListNode_4b0300*)(self + i * 0x58));
    return true;
}

// 0x636e30
void Func_636e30(const char* dir) { sprintf(gSaveFilePrefix, "%s\\%s", dir, "GTASAsf"); }

DWORD GetTimeMsPrecise(); // 0x779260 (platform/unit_70a21d.cpp)

// 0x637260
DWORD Func_637260() { return GetTimeMsPrecise(); }

int ShowCameraRaster(void* cam); // 0x779220 (platform/unit_70a21d.cpp)

// 0x637290
void Func_637290(void* cam) { ShowCameraRaster(cam); }

struct CVector2_7793e0 { float x, y; };
void SetMousePosition(CVector2_7793e0* v); // 0x7793e0 (platform/unit_70a21d.cpp)

// 0x6372f0
void Func_6372f0(CVector2_7793e0* v) { SetMousePosition(v); }

typedef int (*InputHandler)(int event, void* param);
extern int          gField_ca3dc8; // 0xca3dc8: keyboard handler set
extern InputHandler gField_ca3dcc; // 0xca3dcc: keyboard handler
extern int          gField_ca3dd4; // 0xca3dd4: mouse handler set
extern InputHandler gField_ca3dd8; // 0xca3dd8: mouse handler
extern int          gField_ca3de0; // 0xca3de0: pad handler set
extern InputHandler gField_ca3de4; // 0xca3de4: pad handler

// Input device handler: 0 keyboard, 1 mouse, 2 pad (from the handlers registered by 0x7780e0).
// 0x637310
int SetInputHandler(int device, InputHandler h) {
    switch (device) {
    case 0: gField_ca3dcc = h; gField_ca3dc8 = 1; return 1;
    case 1: gField_ca3dd8 = h; gField_ca3dd4 = 1; return 1;
    case 2: gField_ca3de4 = h; gField_ca3de0 = 1; return 1;
    }
    return 0;
}

// Command-line option "-vms": clears 0x946604. Argument in eax (file-local convention).
// 0x637380
static int Func_637380(const char* arg) {
    if (strcmp(arg, "-vms") == 0) {
        gField_946604 = 0;
        return 1;
    }
    return 0;
}

// sends a keyboard event to the keyboard handler (2 = not handled)
// 0x6373c0
int SendKeyboardEvent(int msg, void* arg) {
    if (gField_ca3dc8)
        return gField_ca3dcc(msg, arg);
    return 2;
}

// 0x637440
void Func_637440() {
    Func_827660();
    Func_827740();
    Func_827970();
}

// Defaults of the settings block: title, 640x480, 30, flags.
// 0x637460
int Func_637460() {
    gWindowTitle = "GTA: San Andreas";
    gField_ca3db0 = 640;
    gField_ca3db4 = 480;
    gField_ca3db8 = 30;
    gField_ca3dbc = 0;
    gField_ca3dc4 = 0;
    gField_ca3dcc = 0;
    gField_ca3dc8 = 0;
    gField_ca3dd0 = 1;
    gField_ca3dd8 = 0;
    gField_ca3dd4 = 0;
    gField_ca3ddc = 2;
    gField_ca3de4 = 0;
    gField_ca3de0 = 0;
    return Func_77b340();
}

// Dispatcher: the game-side handler first; what it leaves (2) is handled here. 0x1e also sets the
// quit flag.
// 0x637a10
int Func_637a10(int msg, int arg) {
    int r = Func_54f000(msg, arg);
    if (msg == 0x1e)
        gField_ca3dbc = 1;
    if (r != 2)
        return r;
    switch (msg) {
    case 0x17: return Func_77a220() != 0;
    case 0x01: Func_637a10(2, arg); return 1;
    case 0x03:
    case 0x0a: return 1;
    case 0x25: return Func_637380((const char*)arg) != 0;
    case 0x16: Func_637440(); return 1;
    case 0x15: return Func_637b20(arg) != 0;
    case 0x19: Func_779910(); return 1;
    case 0x18: return Func_637460() != 0;
    }
    return 2;
}

// Engine start-up for the window (event 0x15): 0x8279b0 with 0x779510() and 0x400000, then events 3,
// 9 and 4 (2 = not handled is fine), 0x8277b0 with the window handle, event 0x17 (default
// 0x77a220), 0x8276b0; on failure undoes with 0x827740 / 0x827970. Same shape as RenderWare's
// skeleton RwEngineInit/Open/Start (from memory, unverified), so no names.
// 0x637b20
int Func_637b20(int hWnd) {
    if (!Func_8279b0(Func_779510(), 0, 0x400000))
        return 0;
    Func_54f000(3, 0);
    Func_779520();
    int r = Func_54f000(9, 0);
    if (r != 2 && !r)
        return 0;
    r = Func_54f000(4, 0);
    if (r != 2 && !r)
        return 0;
    int param = hWnd;
    if (Func_8277b0(&param)) {
        r = Func_54f000(0x17, hWnd);
        if (r == 2)
            r = Func_77a220() != 0;
        if (r && Func_8276b0()) {
            Func_54f000(0xa, 0);
            Func_779530();
            Func_827d70(1);
            Func_827da0(1);
            return 1;
        }
        Func_827740();
    }
    Func_827970();
    return 0;
}
