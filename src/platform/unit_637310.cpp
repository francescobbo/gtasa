#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>

// Unit 0x637310-0x638000 (split from unit_627771.cpp; start: medium objmap boundary): platform event
// dispatcher used by WinMain (message ids 0x15..0x26 from WinMain's calls), its handlers and the settings block at 0xca3dac.
int  Func_54f000(int msg, int arg);   // 0x54f000: game-side handler, 2 = not handled
int  SelectVideoDevice();                  // 0x77a220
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
void SetMipmapping(int a);             // 0x827d70
void Func_827da0(int a);             // 0x827da0
int  Func_637b20(int hWnd);          // 0x637b20 (below)

// Block of globals at 0xca3dac (see unit_77aab0.cpp); names from usage only.
extern const char* gWindowTitle;  // 0xca3dac
extern int gScreenW;         // 0xca3db0 (width?)
extern int gScreenH;         // 0xca3db4 (height?)
extern int gField_ca3db8;         // 0xca3db8 (frame rate? WinMain's timer is 1000 / this)
extern int g_ca3dbc;         // 0xca3dbc quit flag
extern int gField_ca3dc4;         // 0xca3dc4
extern int gField_ca3dd0;         // 0xca3dd0
extern int gField_ca3ddc;         // 0xca3ddc
extern int gField_946604;         // 0x946604, cleared by the "-vms" command-line option

typedef int (*InputHandler)(int event, void* param);
extern int          gField_ca3dc8; // 0xca3dc8: keyboard handler set
extern InputHandler gField_ca3dcc; // 0xca3dcc: keyboard handler
extern int          gField_ca3dd4; // 0xca3dd4: mouse handler set
extern InputHandler gField_ca3dd8; // 0xca3dd8: mouse handler
extern int          gField_ca3de0; // 0xca3de0: pad handler set
extern InputHandler gField_ca3de4; // 0xca3de4: pad handler

class CUnk_637310_t4706a0 { // placeholder: layout of CUnk_46f3a0 (copy of 0x4706a0)
public:
    void Func_6c7e40(); // 0x6c7e40
    CUnk_637310_t4706a0* Func_637fd0();
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0xf];
    float field_20; // +0x20
    char pad_24[0xd];
    char field_31; // +0x31
    char pad_32[0x12];
    int field_44; // +0x44
};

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

// 0x6373e0
int SendKeyboardEvent_6373e0(int msg, void* arg) {
    if (gField_ca3dd4)
        return gField_ca3dd8(msg, arg);
    return 2;
}

// 0x637400
int SendKeyboardEvent_637400(int msg, void* arg) {
    if (gField_ca3de0)
        return gField_ca3de4(msg, arg);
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
    gScreenW = 640;
    gScreenH = 480;
    gField_ca3db8 = 30;
    g_ca3dbc = 0;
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
        g_ca3dbc = 1;
    if (r != 2)
        return r;
    switch (msg) {
    case 0x17: return SelectVideoDevice() != 0;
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
// 0x637fd0
CUnk_637310_t4706a0* CUnk_637310_t4706a0::Func_637fd0() { Func_6c7e40(); return this; }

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
            r = SelectVideoDevice() != 0;
        if (r && Func_8276b0()) {
            Func_54f000(0xa, 0);
            Func_779530();
            SetMipmapping(1);
            Func_827da0(1);
            return 1;
        }
        Func_827740();
    }
    Func_827970();
    return 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_9463c4; // 0x9463c4
// 0x89be70 target: ??__Eg_ca3d9c@@YAXXZ
float g_ca3d9c = g_9463c4 * 10.0; // 0xca3d9c
extern float g_946614; // 0x946614
// 0x89be90 target: ??__Eg_ca3e00@@YAXXZ
float g_ca3e00 = g_946614 * 10.0; // 0xca3e00
extern float g_946628; // 0x946628
// 0x89bec0 target: ??__Eg_ca48fc@@YAXXZ
float g_ca48fc = g_946628 * 10.0; // 0xca48fc
extern float g_94663c; // 0x94663c
// 0x89bee0 target: ??__Eg_ca4900@@YAXXZ
float g_ca4900 = g_94663c * 10.0; // 0xca4900

#include "StaticObjects.h"
extern int          gField_ca3dd4; // 0xca3dd4
extern InputHandler gField_ca3dd8; // 0xca3dd8
extern int          gField_ca3de0; // 0xca3de0
extern InputHandler gField_ca3de4; // 0xca3de4
// 0x89beb0 target: ??__EgListHead@@YAXXZ
// 0x89dd30 target: ??__FgListHead@@YAXXZ
CStatic_d567f20 gListHead; // 0xca3e04

extern unsigned int gGlobalDraft_946600; // 0x946600
extern unsigned int gGlobalDraft_ca3dec; // 0xca3dec
unsigned int GlobalBulkCall_637600(int, int); // 0x637600

// 0x6376d0
bool Func_6376d0(int param_1) {
    unsigned int uVar1;

    if ((param_1 != 0) && (gGlobalDraft_ca3dec != 0)) {
      gGlobalDraft_946600 = gGlobalDraft_946600 + 1;
      if (gGlobalDraft_ca3dec <= gGlobalDraft_946600) {
        gGlobalDraft_946600 = 0;
      }
      uVar1 = GlobalBulkCall_637600((int)(param_1), (int)(gGlobalDraft_946600));
      return uVar1 != 0;
    }
    return false;
}

// 0x637710
bool Func_637710(int param_1) {
    unsigned int uVar1;

    if ((param_1 != 0) && (gGlobalDraft_ca3dec != 0)) {
      gGlobalDraft_946600 = gGlobalDraft_946600 + -1;
      if (gGlobalDraft_946600 < 0) {
        gGlobalDraft_946600 = gGlobalDraft_ca3dec + -1;
      }
      uVar1 = GlobalBulkCall_637600((int)(param_1), (int)(gGlobalDraft_946600));
      return uVar1 != 0;
    }
    return false;
}

int LayoutBulkCall_7792a0(); // 0x7792a0
void LayoutBulkCall_7794e0(int); // 0x7794e0

// 0x637420
void Func_637420(int param_1) {
    LayoutBulkCall_7794e0((int)(param_1));
    return;
}

// 0x637980
void* Func_637980(void* unused) { // callers pass one argument (cdecl) that 0x7792a0 ignores
    return (void*)LayoutBulkCall_7792a0();
}

// Linked list of records at 0xca3de8 (count at 0xca3dec): frees each record and its +0x1c buffer.
struct Unk_637750 { char pad_0[0x1c]; void* field_1c; Unk_637750* field_20; }; // +0x20 = next
extern Unk_637750* gField_ca3de8; // 0xca3de8
extern int gField_ca3dec;         // 0xca3dec
void RwFree(void* p);             // 0x778680

// 0x637750
int Func_637750() {
    Unk_637750* node = gField_ca3de8;
    while (node) {
        Unk_637750* next = node->field_20;
        if (node->field_1c)
            RwFree(node->field_1c);
        RwFree(node);
        node = next;
    }
    gField_ca3de8 = 0;
    gField_ca3dec = 0;
    return 1;
}

int ShowErrorMessageBox(const char* text); // 0x7791b0

// Input-handler notification 0x1d with a 0x420 payload, then the error box.
// 0x637990
void Func_637990(const char* text) {
    int local = 0x420;
    if (gField_ca3dc8)
        gField_ca3dcc(0x1d, &local);
    ShowErrorMessageBox(text);
}

int ShowWarningMessageBox(const char* text); // 0x7791d0

// Same as Func_637990 with the warning box.
// 0x6379d0
void Func_6379d0(const char* text) {
    int local = 0x420;
    if (gField_ca3dc8)
        gField_ca3dcc(0x1d, &local);
    ShowWarningMessageBox(text);
}
