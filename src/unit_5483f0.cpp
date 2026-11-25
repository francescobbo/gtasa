// Unit row 0x5483f0-0x5531f0 (no RTTI; boundaries not determined).
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

// 0x54fbe0 clears one of these (0x270 bytes, a hole at +0x23c it doesn't touch); three globals.
class CClass_c00050 {
public:
    void Clear();
    unsigned char data[0x270];
};
extern CClass_c00050 gObj_c00050; // 0xc00050
extern CClass_c00050 gObj_c002c0; // 0xc002c0
extern CClass_c00050 gObj_c00530; // 0xc00530

// Mouse capabilities, returned by value from 0x54fd90 (0x14 bytes).
struct CStruct_54fd90 {
    unsigned char b[8]; // +0x0: [0..2] buttons 1..3 present, [3] and [4] set with 3 axes, [5], [6]
    float f8, fc, f10;  // +0x8
};
class CClass_c33930 {
public:
    CStruct_54fd90 Func_54fd90();
};
struct CStruct_ca3dc0 {
    HWND hWnd; HINSTANCE hInstance; int field_8; float field_c, field_10; int field_14;
    IDirectInput8A* field_18;       // +0x18
    IDirectInputDevice8A* field_1c; // +0x1c mouse
};
extern CStruct_ca3dc0* gp_ca3dc0; // 0xca3dc0
extern bool gField_c33994;        // 0xc33994
bool    Func_779d00();                     // 0x779d00: current video mode is exclusive (fullscreen)?
HRESULT CreateMouseDevice(bool exclusive); // 0x77ab60 (platform/unit_77ab10.cpp)

// 0x134-byte records, two of them at 0xc007e8, cleared by 0x552b60 (every byte but padding).
struct CStruct_c007e8 {
    void Clear(bool a, bool b);
    unsigned char data[0x134];
};
extern CStruct_c007e8 gArr_c007e8[2]; // 0xc007e8
// 7-byte groups (dword, word, byte) cleared by 0x552b60.
struct CStruct7 { int a; short b; char c; };
extern CStruct7 gField_c007a4; // 0xc007a4
extern CStruct7 gField_c007b8; // 0xc007b8
extern CStruct7 gField_c007cc; // 0xc007cc
extern char gField_c007a0;     // 0xc007a0
extern char gField_c007a1;     // 0xc007a1

extern char gCurrentDir[128];  // 0xbfedc0: _getcwd + "\\"
extern char gWorkDir[128];     // 0xbfed40: gCurrentDir + subdirectory, chdir'ed to
void Func_7785f0();            // 0x7785f0 (empty)
void Func_406c40(int channels); // 0x406c40 (unit_40418d.cpp): file/stream setup
void Func_552b60();            // 0x552b60
char* GetUserFilesDir();       // 0x778fa0 (platform/unit_70a21d.cpp)

bool Func_54b8c0();                                    // 0x54b8c0
void Func_54b990();                                    // 0x54b990
int  AttachPlugins();                                  // 0x54dbf0
void Func_54dc90();                                    // 0x54dc90
void Func_54eaf0();                                    // 0x54eaf0
void Func_54ecc0(int arg);                             // 0x54ecc0
int  Func_5dca20(int arg);                             // 0x5dca20
void Func_763d50(void* p, int arg, float f, float aspect); // 0x763d50
int  InstallInputHandlers();                            // 0x7780e0 (platform/unit_70a21d.cpp)
int  Func_637460();                                    // 0x637460 (unit_627771.cpp): settings defaults

extern void* gp_ca3da8;   // 0xca3da8
extern float gField_94cc04; // 0x94cc04, an angle in degrees (times pi/360, then tan)

// Current directory with a trailing backslash.
// noinline: the original calls it from 0x54b8c0, so it probably sits in another object of this range.
// 0x548680 target: ?Func_548680@@YAXXZ
__declspec(noinline) void Func_548680() {
    _getcwd(gCurrentDir, 128);
    strcat(gCurrentDir, "\\");
}

// chdir to gCurrentDir + dir (with a trailing backslash); "" = back to gCurrentDir.
// 0x548760
void SetWorkDir(const char* dir) {
    strcpy(gWorkDir, gCurrentDir);
    if (*dir) {
        strcat(gWorkDir, dir);
        if (dir[strlen(dir) - 1] != '\\')
            strcat(gWorkDir, "\\");
    }
    _chdir(gWorkDir);
}

// chdir to the user files directory.
// 0x548800
void SetUserFilesWorkDir() {
    strcpy(gWorkDir, GetUserFilesDir());
    _chdir(gWorkDir);
}

// 0x5488a0
FILE* FileOpen(const char* name, const char* mode) { return fopen(name, mode); }

// 0x5488f0
int FileRead(FILE* f, void* buf, int size) { return fread(buf, 1, size, f); }

// fseek; true on failure.
// 0x548930
bool FileSeek(FILE* f, long offset, int origin) { return fseek(f, offset, origin) ? true : false; }

// fgets; true if a line was read.
// 0x548950
bool FileReadLine(FILE* f, char* buf, int size) { return fgets(buf, size, f) ? true : false; }

// 0x548970
int FileClose(FILE* f) { return fclose(f); }

// size of an open file; the position is kept
// 0x548980
int FileGetSize(FILE* f) {
    long pos = ftell(f);
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, pos, SEEK_SET);
    return size;
}

// 0x54b8c0
bool Func_54b8c0() {
    Func_7785f0();
    Func_548680();
    Func_406c40(5);
    Func_552b60();
    return true;
}

extern unsigned gCrcTable[256]; // 0x93f8c0: CRC-32 table

extern char gField_c33a1d; // 0xc33a1d
extern char gField_c3396b; // 0xc3396b

// Sets 0xc3396b unless 0xc33a1d or 0xc33994 (called from the window procedure).
// 0x54b9c0
void Func_54b9c0() {
    if (!gField_c33a1d && !gField_c33994)
        gField_c3396b = 1;
}

// Case-insensitive CRC-32 of a string (initial ~0, no final xor): the GXT key hash.
// 0x54d090
unsigned HashKeyUpper(const char* s) {
    unsigned crc = 0xffffffff;
    for (; *s; s++)
        crc = (crc >> 8) ^ gCrcTable[(toupper((unsigned char)*s) ^ crc) & 0xff];
    return crc;
}

// Three flags set together by 0x54d6a0..0x54d700 (0x77a670 picks one from the system languages:
// German -> 0x54d700, French -> 0x54d6e0).
extern char gFlag_bffed8; // 0xbffed8
extern char gFlag_bffed9; // 0xbffed9
extern char gFlag_bffeda; // 0xbffeda

// 0x54d6a0
void Func_54d6a0() { gFlag_bffed8 = 1; gFlag_bffed9 = 0; gFlag_bffeda = 0; }

// 0x54d6c0
void Func_54d6c0() { gFlag_bffed8 = 1; gFlag_bffeda = 0; gFlag_bffed9 = 0; }

// 0x54d6e0
void Func_54d6e0() { gFlag_bffeda = 1; gFlag_bffed9 = 0; gFlag_bffed8 = 1; }

// 0x54d700
void Func_54d700() { gFlag_bffed9 = 1; gFlag_bffeda = 0; gFlag_bffed8 = 0; }

// Plugin attach calls (event 9, RenderWare RwEngineInit..Open time). RenderWare 3.6 functions
// (library code): 0x784590, 0x7fb030, 0x8014b0, 0x7f8e00, 0x8452d0, 0x800150, 0x77d760.
int  Func_784590();  // 0x784590
int  Func_7fb030();  // 0x7fb030
int  Func_8014b0();  // 0x8014b0
int  Func_7f8e00();  // 0x7f8e00
int  Func_763b80();  // 0x763b80
int  Func_7675a0();  // 0x7675a0
int  Func_4e0310();  // 0x4e0310
bool Func_765c70();  // 0x765c70
int  Func_8452d0();  // 0x8452d0
int  Func_800150();  // 0x800150
int  Func_5f39c0();  // 0x5f39c0
int  Func_5f1880();  // 0x5f1880
int  Func_77d760();  // 0x77d760
int  Func_5b3be0();  // 0x5b3be0
bool Func_419d00();  // 0x419d00
bool Func_72a160();  // 0x72a160
int  Func_763ca0();  // 0x763ca0

// 0x54dbf0
int AttachPlugins() {
    if (!Func_784590() || !Func_7fb030() || !Func_8014b0() || !Func_7f8e00() || !Func_763b80() || !Func_7675a0()
        || !Func_4e0310() || !Func_765c70() || !Func_8452d0() || !Func_800150() || !Func_5f39c0() || !Func_5f1880())
        return 0;
    Func_77d760();
    if (!Func_5b3be0() || !Func_419d00() || !Func_72a160())
        return 0;
    return Func_763ca0() != 0;
}

// Game-side event handler, called first by the dispatcher 0x637a10; returns 2 for events it leaves.
// 0x54f000
int Func_54f000(int msg, int arg) {
    switch (msg) {
    case 0x18:
        Func_54b8c0();
        return Func_637460() != 0;
    case 0x00:
        // tan of half the angle; 4:3 aspect
        Func_763d50(gp_ca3da8, arg, tanf(gField_94cc04 * 0.008726646192371845), 4.0f / 3.0f);
    case 0x26:
        return 1;
    case 0x15: return Func_5dca20(arg) != 0;
    case 0x16: Func_54dc90(); return 1;
    case 0x19: Func_54b990(); return 1;
    case 0x09: return AttachPlugins() != 0;
    case 0x04: InstallInputHandlers(); return 1;
    case 0x1a: Func_54ecc0(arg); return 1;
    case 0x1b: Func_54eaf0(); return 1;
    }
    return 2;
}

// Zeroes the object; the original writes fields one by one (word-pattern fills, rep stos for
// 0x18..0x218), skipping +0x23c..+0x23d. Behaviourally equal, not matched.
// 0x54fbe0
void CClass_c00050::Clear() {
    memset(data, 0, 0x23c);
    memset(data + 0x23e, 0, 0x270 - 0x23e);
}

// Mouse capabilities (creating the mouse device first if needed, exclusive in a fullscreen mode
// unless 0xc33994): buttons and whether there is a third axis.
// 0x54fd90
CStruct_54fd90 CClass_c33930::Func_54fd90() {
    CStruct_54fd90 r;
    r.f8 = 0.0f;
    *(int*)r.b = 0;
    r.fc = 0.0f;
    *(short*)(r.b + 4) = 0;
    r.f10 = 0.0f;
    r.b[6] = 0;
    if (!gp_ca3dc0->field_1c) {
        bool exclusive = false;
        if (!gField_c33994 && Func_779d00())
            exclusive = true;
        CreateMouseDevice(exclusive);
        if (!gp_ca3dc0->field_1c)
            return r;
    }
    DIDEVCAPS caps;
    caps.dwSize = sizeof(caps);
    gp_ca3dc0->field_1c->GetCapabilities(&caps);
    switch (caps.dwButtons) {
    case 3: case 4: case 5: case 6: case 7: case 8:
        r.b[2] = 1;
    case 2:
        r.b[1] = 1;
    case 1:
        r.b[0] = 1;
    }
    if (caps.dwAxes == 3) {
        r.b[3] = 1;
        r.b[4] = 1;
    }
    return r;
}

// &gArr_c007e8[i] (pads, by the WinMain unit's use).
// 0x550530
CStruct_c007e8* GetPad(int i) { return &gArr_c007e8[i]; }

// Pad reset: zeroes the record (field by field in the original) except +0x108 (only with b),
// +0x10e and +0x119..+0x11f (only with a); also the three CClass_c00050 globals and 7-byte groups.
// Behaviourally equal, not matched.
// 0x5524d0
void CStruct_c007e8::Clear(bool a, bool b) {
    memset(data, 0, 0x108);
    gObj_c00530.Clear();
    gObj_c002c0.Clear();
    gObj_c00050.Clear();
    gField_c007b8.a = 0; gField_c007b8.b = 0; gField_c007b8.c = 0;
    gField_c007cc.a = 0; gField_c007cc.b = 0; gField_c007cc.c = 0;
    gField_c007a4.a = 0; gField_c007a4.b = 0; gField_c007a4.c = 0;
    if (b)
        data[0x108] = 0;
    *(short*)(data + 0x10c) = 0;
    data[0x110] = 0;
    if (a) {
        *(short*)(data + 0x10e) = 0;
        memset(data + 0x119, 0, 7);
    }
    memset(data + 0x111, 0, 8); // 0x111..0x118
    memset(data + 0x120, 0, 0x10);
    data[0x130] = 0;
}

// Both pads Clear(true, true) (inlined in the original), then two flags. Behaviourally equal.
// 0x552b60
void Func_552b60() {
    for (int i = 0; i < 2; i++)
        gArr_c007e8[i].Clear(true, true);
    gField_c007a0 = 0;
    gField_c007a1 = 0;
}
