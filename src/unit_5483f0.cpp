#include "Rect.h"
#include "Unk_548b80.h"
// Unit row 0x5483f0-0x5531f0 (no RTTI; boundaries not determined).
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
extern const float g_flt_8a32dc; // 0x8a32dc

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
    void UpdateMouse();            // 0x54fe60
    void Update(int index);        // 0x552920
    short Func_550650();           // left stick x unless disabled
    short Func_550700();           // 0x550700 left stick y unless disabled
    bool Func_5508a0();            // 0x5508a0
    bool Func_550ec0();            // 0x550ec0
    bool Func_550f20();            // 0x550f20
    bool Func_550f60();            // 0x550f60
    bool Func_551040();            // 0x551040
    bool Func_551070();            // 0x551070
    bool Func_5510a0();            // 0x5510a0
    bool Func_551150();            // 0x551150
    bool Func_5511a0();            // 0x5511a0
    bool Func_5511d0();            // 0x5511d0
    bool Func_551bf0();            // 0x551bf0
    bool Func_551c10();            // 0x551c10
    short Func_551a80(void* ped);  // 0x551a80
    short Func_551b10(void* ped);  // 0x551b10
    bool Func_551380();            // stick up just pushed
    bool Func_5513b0();            // stick down just pushed
    bool Func_5513e0();            // stick left just pushed
    bool Func_551410();            // stick right just pushed
    struct CControllerState_550010* Reconcile(struct CControllerState_550010* out, struct CControllerState_550010* a, struct CControllerState_550010* b); // 0x550010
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
void Func_54ecc0(int arg);                             // 0x54ecc0
int  Func_5dca20(int arg);                             // 0x5dca20
void Func_763d50(void* p, int arg, float f, float aspect); // 0x763d50
int  InstallInputHandlers();                            // 0x7780e0 (platform/unit_70a21d.cpp)
int  Func_637460();                                    // 0x637460 (unit_627771.cpp): settings defaults

extern void* gp_ca3da8;   // 0xca3da8
extern float gField_94cc04; // 0x94cc04, an angle in degrees (times pi/360, then tan)

struct CColModel_548 {
    CColModel_548(); // 0x41a8c0
    char b[0x30];
};
struct CModelInfo_548 {
    void SetColModel(void* col, bool owns); // 0x4cebb0
};
struct CColPool_548 { char* objects; unsigned char* flags; };
extern CColPool_548* gColPool_548;            // 0x9e055c
extern char* gModelInfos_548[20000];           // 0xb12818
struct CModelVirt_548 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); };
unsigned HashKeyUpper(const char* s);          // 0x54d090
void* ColModelNew_548(size_t size);            // 0x41a9b0
char* GetModelInfoInRange_548(const char* name, int minId, int maxId); // 0x4cfa80
void LoadColV1_548(const char* buf, void* col, const char* name);              // 0x547620
void LoadColV2_548(const char* buf, int size, void* col, const char* name);    // 0x547e90
void LoadColV3_548(const char* buf, int size, void* col, const char* name);    // 0x547ca0
void LoadColV4_548(const char* buf, int size, void* col, const char* name);    // 0x547ab0
bool SetProcObjFlag_548(char* mi);                                             // 0x5f7390
// a streamed .col (after the first time): each entry reloads the col model of its model (found by
// id, else by name within the slot's id range)
// 0x5483f0
bool LoadColFromBuffer_5483f0(const char* buf, int size, unsigned char slot) {
    char* mi = 0;
    while (size > 8) {
        const int* h = (const int*)buf;
        int ver;
        if (h[0] == 0x4c4c4f43) ver = 0;
        else if (h[0] == 0x324c4f43) ver = 1;
        else if (h[0] == 0x334c4f43) ver = 2;
        else if (h[0] == 0x344c4f43) ver = 3;
        else break;
        int len = h[1];
        char name[0x18];
        memcpy(name, buf + 8, 0x18);
        unsigned id = *(const unsigned short*)(buf + 0x1e);
        const char* body = buf + 0x20;
        if (id < 20000)
            mi = gModelInfos_548[id];
        if (!mi || *(unsigned*)(mi + 4) != HashKeyUpper(name)) {
            char* d = (gColPool_548->flags[slot] & 0x80) ? 0 : gColPool_548->objects + slot * 0x2c;
            mi = GetModelInfoInRange_548(name, *(short*)(d + 0x22), *(short*)(d + 0x24));
        }
        if (mi && (mi[0x12] & 0x80)) {
            char* col = *(char**)(mi + 0x14);
            if (!col) {
                CColModel_548* n = (CColModel_548*)ColModelNew_548(0x30);
                if (n)
                    n->CColModel_548::CColModel_548();
                col = (char*)n;
                ((CModelInfo_548*)mi)->SetColModel(col, true);
            }
            switch (ver) {
            case 0: LoadColV1_548(body, col, name); break;
            case 1: LoadColV2_548(body, len - 0x18, col, name); break;
            case 2: LoadColV3_548(body, len - 0x18, col, name); break;
            case 3: LoadColV4_548(body, len - 0x18, col, name); break;
            }
            col[0x28] = (char)slot;
            if (((CModelVirt_548*)mi)->GetModelType() == 1)
                SetProcObjFlag_548(mi);
        }
        buf += len + 8;
        size -= len + 8;
    }
    return true;
}

struct CFileObjectInstance_54862 { float pos[3]; float rot[4]; int model; unsigned flags; int lod; };
char* CreateEntityForInstance_548020(CFileObjectInstance_54862* inst, const char* name); // 0x548020
// inst line: "id model area x y z qx qy qz qw lod"
// 0x548620
void* LoadObjectInstance_548620(const char* l) {
    CFileObjectInstance_54862 inst;
    char name[24];
    sscanf(l, "%d %s %d %f %f %f %f %f %f %f %d", &inst.model, name, &inst.flags, &inst.pos[0], &inst.pos[1],
           &inst.pos[2], &inst.rot[0], &inst.rot[1], &inst.rot[2], &inst.rot[3], &inst.lod);
    return CreateEntityForInstance_548020(&inst, name);
}

// Current directory with a trailing backslash.
// noinline: the original calls it from 0x54b8c0, so it probably sits in another object of this range.
// 0x548680 target: ?Func_548680@@YAXXZ
__declspec(noinline) void Func_548680() {
    _getcwd(gCurrentDir, 128);
    strcat(gCurrentDir, "\\");
}

extern char gRootDir_bfedc0[]; // 0xbfedc0: the game's start directory
// changes into dir: a leading '\' starts from the root directory, otherwise relative to the current one
// 0x5486c0
void SetDir(const char* dir) {
    if (*dir == '\\') {
        strcpy(gWorkDir, gRootDir_bfedc0);
        dir++;
    }
    if (*dir) {
        strcat(gWorkDir, dir);
        if (dir[strlen(dir) - 1] != '\\')
            strcat(gWorkDir, "\\");
    }
    _chdir(gWorkDir);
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

// whole file into buf (null-terminated); its size or -1
// 0x548830
int FileLoad(const char* name, char* buf, int unused, const char* mode) {
    FILE* f = fopen(name, mode);
    if (!f)
        return -1;
    int n = 0, r;
    do {
        r = (int)fread(buf + n, 1, 0x4000, f);
        if (r < 0)
            return -1;
        n += r;
    } while (r == 0x4000);
    buf[n] = 0;
    fclose(f);
    return n;
}

// 0x5488a0
FILE* FileOpen(const char* name, const char* mode) { return fopen(name, mode); }

// 0x5488b0
FILE* FileOpenWrite(const char* name) { return fopen(name, "wb"); }

// 0x5488f0
int FileRead(FILE* f, void* buf, int size) { return fread(buf, 1, size, f); }

// 0x548910
int FileWrite(FILE* f, const void* buf, int size) { return (int)fwrite(buf, 1, size, f); }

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

// 0x548b60
CUnk_549a70::~CUnk_549a70() {}

// 0x548b80
void CUnk_bff250::Init() {
    for (int i = 0; i < 60; i++) {
        CUnk_549a70* r = &records[i];
        r->pos.x = 0.0f;
        r->pos.y = 0.0f;
        r->pos.z = 0.0f;
        r->field_18 = 0;
        r->field_10 = 0;
        r->field_14 = 0;
        r->field_24 = 0;
        r->field_20 = 0x3c64;
        r->field_2 = 1;
        r->flags = (r->flags & 0xfc) | 0x14;
        r->field_1c = 1.0f;
        r->flags &= 0xf7;
    }
    field_960 = 999999;
}

// 0x549a70
CUnk_549a70::CUnk_549a70() {
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    field_2 = 1;
    field_1c = 1.0f;
    flags = (flags & 0xf4) | 0x14;
    field_18 = 0;
    field_10 = 0;
    field_14 = 0;
    field_24 = 0;
    field_20 = 0x3c64;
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

char* Func_560ee0_54c(int player);   // 0x560ee0
void Func_7646e0_54c(int n);         // 0x7646e0
void Func_764920_54c(int n);         // 0x764920
void Func_5dd000(const char* dat);  // 0x5dd000
void Func_5cd7d0();                 // 0x5cd7d0
void LoadLevel_5d3d30(const char* dat); // 0x5d3d30: IDE / IPL / ... list file
void Func_5cd110();                 // 0x5cd110
void Func_5d75c0(const char* dat);  // 0x5d75c0
void Func_7587d0();                 // 0x7587d0
void LoadingScreen_5d7(const char* a, const char* b, const char* c); // 0x54e240
void Func_469dd0();                 // 0x469dd0
void Func_46ef30();                 // 0x46ef30
struct CCamera_54b9e0 { void Func_5397c0(); }; // 0x5397c0
extern CCamera_54b9e0 gCamera_54b9e0; // 0xbfc448
void Func_5d7830(const char* dat);  // 0x5d7830
// new game: loads the level list (DEFAULT.DAT, then dat) and starts the scripts
// 0x54b9e0
bool Func_54b9e0(const char* dat) {
    Func_5dd000(dat);
    Func_5cd7d0();
    LoadLevel_5d3d30("DATA\\DEFAULT.DAT");
    LoadLevel_5d3d30(dat);
    Func_5cd110();
    Func_5d75c0(dat);
    Func_7587d0();
    LoadingScreen_5d7("Loading the Game", "Start script", 0);
    Func_469dd0();
    Func_46ef30();
    gCamera_54b9e0.Func_5397c0();
    Func_5d7830(dat);
    return true;
}

// 0x54c2f0
void Func_54c2f0(int unused, bool flush) {
    if (Func_560ee0_54c(0) && flush) {
        Func_7646e0_54c(100);
        Func_764920_54c(200);
    }
}

extern char  g_bfe9b0_54c[];           // 0xbfe9b0
extern float g_93f8b4_54c; // 0x93f8b4
extern float g_93f8b8_54c; // 0x93f8b8
extern int g_9141a8_54c; // 0x9141a8
extern int g_945cb8_54c; // 0x945cb8
static void ReadIniValue_54cf20(FILE* f, float* v) {
    FileReadLine(f, g_bfe9b0_54c, 200);
    sscanf(g_bfe9b0_54c, "%f", v);
    if (*v < 0.5f)
        *v = 0.5f;
    if (*v > 3.0f)
        *v = 3.0f;
}
// the angle (0..2pi) of the direction (x, y)
// 0x54cbd0
float GetATanOfXY_54cbd0(float x, float y) {
    if (x == 0.0f && y == 0.0f)
        return 0.0f;
    float ax = x < 0.0f ? -x : x;
    float ay = 0.0f <= y ? y : -y;
    if (ay <= ax) {
        float t = (float)atan(ay / ax);
        if (y <= 0.0f)
            return x <= 0.0f ? (float)(t + 3.1415927410125732) : (float)(6.2831854820251465 - t);
        return x <= 0.0f ? (float)(3.1415927410125732 - t) : t;
    }
    float t = (float)atan(ax / ay);
    if (y <= 0.0f)
        return x <= 0.0f ? (float)(4.71238899230957 - t) : (float)(t + 4.71238899230957);
    return x <= 0.0f ? (float)(t + 1.5707963705062866) : (float)(1.5707963705062866 - t);
}

// optional gta3.ini in the game folder: two scale factors
// 0x54cf20
void Func_54cf20() {
    SetWorkDir("");
    FILE* f = FileOpen("gta3.ini", "r");
    if (f) {
        ReadIniValue_54cf20(f, &g_93f8b4_54c);
        ReadIniValue_54cf20(f, &g_93f8b8_54c);
        FileClose(f);
    }
    g_9141a8_54c = 0xc;
    g_945cb8_54c = 0x19;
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

int Func_57a890(); // 0x57a890 (a time stamp)
extern int g_c0fd74; // 0xc0fd74
// placeholder: the object at 0xbffc28 (timing brackets: start times +0x2c[4], sums +0x3c[4])
class CUnk_bffc28 {
public:
    CUnk_bffc28();             // 0x54d100
    ~CUnk_bffc28() {}
    void Func_54d1a0();        // 0x54d1a0
    void Func_54d1c0(int i);   // 0x54d1c0
    void Func_54d1e0(int i);   // 0x54d1e0
    int field_0;               // +0x0
    int field_4;               // +0x4
    int pad_8;
    int field_c;               // +0xc
    int field_10;              // +0x10
    int field_14;              // +0x14
    int pad_18;
    unsigned char field_1c;    // +0x1c
    char pad_1d[3];
    int field_20;              // +0x20
    int field_24;              // +0x24
    int field_28;              // +0x28
    int field_2c[4];           // +0x2c
    int field_3c[4];           // +0x3c
    int field_4c[4];           // +0x4c
    char pad_5c[0x10];
    float field_6c;            // +0x6c
    float field_70;            // +0x70
    float field_74;            // +0x74
    float field_78;            // +0x78
    char pad_7c[0x10];
    float field_8c[4];         // +0x8c
    int field_9c[4][8];        // +0x9c
};
// 0x54d100
CUnk_bffc28::CUnk_bffc28() {
    field_4 = 1;
    field_1c = 1;
    field_0 = 0;
    field_14 = 0;
    field_20 = g_c0fd74;
    field_24 = 0;
    field_28 = 0;
    for (int i = 0; i < 4; i++) {
        field_8c[i] = 0.0f;
        field_4c[i] = 0;
        for (int j = 0; j < 8; j++)
            field_9c[i][j] = 0;
    }
    field_c = 0;
    field_6c = 15.0f;
    field_10 = 0;
    field_70 = 20.0f;
    field_74 = 10.0f;
    field_78 = 50.0f;
}

// 0x54d1a0
void CUnk_bffc28::Func_54d1a0() {
    field_3c[0] = 0;
    field_3c[1] = 0;
    field_3c[2] = 0;
    field_3c[3] = 0;
    field_0 = 1;
}

// 0x54d1c0
void CUnk_bffc28::Func_54d1c0(int i) { field_2c[i] = Func_57a890(); }

// 0x54d1e0
void CUnk_bffc28::Func_54d1e0(int i) { field_3c[i] += Func_57a890() - field_2c[i]; }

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

void Func_736da0(float a);                    // 0x736da0
float Func_734240();                          // 0x734240
extern float g_ccef30;                        // 0xccef30
void Func_766fe0(void* cam);                  // 0x766fe0
void* RwCameraClear_822b50(void* cam, void* color, int mode); // 0x822b50 (RenderWare)
void* RwCameraEndUpdate_822990(void* cam);    // 0x822990 (RenderWare)
int  Func_6372a0(void* cam);                  // 0x6372a0
void Sprite2dInitPerFrame();                  // 0x756aa0
void Func_541b70();                           // 0x541b70
void Func_761290();                           // 0x761290
void Func_637290(void* cam);                  // 0x637290
void Func_757730(float* rect, void* c0, void* c1, void* c2, void* c3); // 0x757730: draw a filled rect
extern int gField_ca3db0_54d;                  // 0xca3db0
extern int gField_ca3db4_54d;                  // 0xca3db4
// begins a frame cleared to (r, g, b) and, with alpha, covered by a rectangle of (r2, g2, b2, a)
// 0x54da10
bool Func_54da10(char r, char g, char b, char r2, char g2, char b2, short a) {
    Func_734240();
    Func_736da0(g_flt_8a32dc);
    unsigned char clear[4] = {(unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a};
    unsigned char fill[4] = {(unsigned char)r2, (unsigned char)g2, (unsigned char)b2, (unsigned char)a};
    float t = (float)tan(gField_94cc04 * 0.008726646192371845);
    Func_763d50(gp_ca3da8, 0, t, g_ccef30);
    Func_766fe0(gp_ca3da8);
    RwCameraClear_822b50(gp_ca3da8, clear, 2);
    if (!Func_6372a0(gp_ca3da8))
        return false;
    Sprite2dInitPerFrame();
    if (a) {
        float rect[4] = {0.0f, (float)gField_ca3db4_54d, (float)gField_ca3db0_54d, 0.0f};
        Func_757730(rect, fill, fill, clear, clear);
    }
    return true;
}

// 0x54dbc0
void Func_54dbc0() {
    Func_541b70();
    Func_761290();
    RwCameraEndUpdate_822990(gp_ca3da8);
    Func_637290(gp_ca3da8);
}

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

float Func_734240();      // 0x734240
void Func_57a920();       // 0x57a920
void Func_7569a0();       // 0x7569a0
void Sprite2dInitPerFrame(); // 0x756aa0
void Func_737110();       // 0x737110
void Func_552d70();       // 0x552d70
struct CClass_c33938 {
    void Func_58f1f0(); // 0x58f1f0
    void Func_5900c0(); // 0x5900c0
};
extern CClass_c33938 gObj_c33938; // 0xc33938: front-end menu manager
struct CAudioEngine_54eaf0 {
    void Func_513970(); // 0x513970
};
extern CAudioEngine_54eaf0 gAudioEngine_93c998; // 0x93c998
void Func_766fe0(void* cam);                     // 0x766fe0
void* RwCameraClear_822b50(void* cam, void* color, int mode); // 0x822b50 (RenderWare)
void* RwCameraEndUpdate_822990(void* cam);       // 0x822990 (RenderWare)
int  Func_6372a0(void* cam);                     // 0x6372a0: begin frame
void Func_7612a0();                              // 0x7612a0
void Func_7782d0();                              // 0x7782d0
void Func_54e9a0();                              // 0x54e9a0
void Func_599b80();                              // 0x599b80
void Func_6cc9a0(int a);                         // 0x6cc9a0
void Func_737b80();                              // 0x737b80
void Func_5c0870();                              // 0x5c0870
void Func_541b70();                              // 0x541b70
void Func_761290();                              // 0x761290
void Func_637290(void* cam);                     // 0x637290: show raster
extern char gField_c3396b;   // 0xc3396b
extern int  g_ca3dbc;        // 0xca3dbc
extern float g_ccef30;       // 0xccef30: aspect ratio
extern char g_bfff40[4];     // 0xbfff40: clear colour
extern char g_cceee0;        // 0xcceee0

struct CClass_bfc448_54e {
    void Func_5172f0(float a, short b); // 0x5172f0
    void Func_517d00();                // 0x517d00
    void Func_517e30();                // 0x517e30
    void Func_518690(char a, char b, char c); // 0x518690
};
extern CClass_bfc448_54e gCamera_54e; // 0xbfc448
void DrawRect_54e(const CRect& r, const unsigned char* c); // 0x757690
extern char g_c0fd3a_54e; // 0xc0fd3a
extern char g_c0fd39_54e; // 0xc0fd39
extern unsigned g_c0fd74_54e;                // 0xc0fd74: time (ms)
extern char g_ca3c74_54e; // 0xca3c74
extern char g_ca3c75_54e; // 0xca3c75
extern unsigned g_ca3c78_54e;                // 0xca3c78
extern unsigned g_946378_54e;                // 0x946378: 1750
extern unsigned char g_ccef34_54e[4];        // 0xccef34: screen fade colour, alpha at +3
extern char g_bfc49d_54e;                    // 0xbfc49d
extern int g_ca3db0_54e; // 0xca3db0
extern int g_ca3db4_54e; // 0xca3db4
extern short g_bfff20_54e;   // 0xbfff20
extern char  g_c33998_54e;   // 0xc33998: load a saved game
extern char  g_c33995_54e;   // 0xc33995
struct CAudio_54e920 {
    void Func_512df0(); // 0x512df0
};
extern CAudio_54e920 gAudio_93c998_54e9; // 0x93c998
void SetLoadingText_59cb00(const char* title, const char* text); // 0x59cb00
void LoadingScreenStep_59d660();                                 // 0x59d660
// loading screen: texts (when given) and one step
// 0x54e240
void LoadingScreen_54e240(const char* title, const char* text, const char*) {
    if (title)
        SetLoadingText_59cb00(title, text);
    LoadingScreenStep_59d660();
}

// state 8 of WinMain: initialise the game
// 0x54e920
void Func_54e920() {
    g_bfff20_54e = 0x61;
    Func_54b9e0("DATA\\GTA.DAT");
    gAudio_93c998_54e9.Func_512df0();
    if (g_c33998_54e)
        g_c33995_54e = 1;
}

// timed camera fade, then the full-screen fade rectangle
// 0x54e9a0
void Func_54e9a0() {
    if (g_c0fd3a_54e || g_c0fd39_54e)
        return;
    if (g_ca3c74_54e == 1) {
        g_ca3c78_54e = g_c0fd74_54e;
        g_ca3c74_54e = 0;
    }
    if (g_ca3c75_54e == 1) {
        if (g_c0fd74_54e - g_ca3c78_54e > g_946378_54e) {
            g_ca3c75_54e = 0;
            gCamera_54e.Func_5172f0(3.0f, 1);
            gCamera_54e.Func_517d00();
            gCamera_54e.Func_517e30();
        } else {
            gCamera_54e.Func_518690(0, 0, 0);
            gCamera_54e.Func_5172f0(0.0f, 0);
            gCamera_54e.Func_517d00();
        }
    }
    unsigned a = g_ccef34_54e[3];
    if (!a)
        return;
    unsigned char c[4];
    if (g_bfc49d_54e || !a)
        *(int*)c = 0;
    else {
        c[0] = (unsigned char)((int)(g_ccef34_54e[0] * a) / (int)a);
        c[1] = (unsigned char)((int)(g_ccef34_54e[1] * a) / (int)a);
        c[2] = (unsigned char)((int)(g_ccef34_54e[2] * a) / (int)a);
        c[3] = (unsigned char)a;
    }
    CRect r;
    r.left = -5.0f;
    r.bottom = -5.0f;
    r.right = (float)(g_ca3db0_54e + 5);
    r.top = (float)(g_ca3db4_54e + 5);
    DrawRect_54e(r, c);
}

// Front-end frame (dispatcher event 0x1b): update the menu, then draw it.
// 0x54eaf0
void Func_54eaf0() {
    Func_734240();
    Func_57a920();
    Func_7569a0();
    Sprite2dInitPerFrame();
    Func_737110();
    Func_552d70();
    if (gField_c3396b)
        gField_c33994 = 1;
    gObj_c33938.Func_58f1f0();
    if (g_ca3dbc)
        return;
    gAudioEngine_93c998.Func_513970();
    float t = (float)tan(gField_94cc04 * 0.008726646192371845);
    Func_763d50(gp_ca3da8, 0, t, g_ccef30);
    Func_766fe0(gp_ca3da8);
    RwCameraClear_822b50(gp_ca3da8, g_bfff40, 2);
    if (!Func_6372a0(gp_ca3da8))
        return;
    Func_7612a0();
    if (gField_c33994)
        gObj_c33938.Func_5900c0();
    Func_7782d0();
    Func_54e9a0();
    Func_599b80();
    Func_6cc9a0(0);
    Func_737b80();
    if (g_cceee0 && !gField_c33994)
        Func_5c0870();
    Func_737b80();
    Func_541b70();
    Func_761290();
    RwCameraEndUpdate_822990(gp_ca3da8);
    Func_637290(gp_ca3da8);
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

// pad controller state: 24 words (sticks at 0..3, shoulders 4..7, d-pad 8..11, buttons 12..23)
struct CControllerState_550010 {
    bool HasInput();
    short w[24];
};
// 0x54f140
void Func_54f140() {}

// any stick, button or d-pad input?
// 0x54fb40
bool CControllerState_550010::HasInput() {
    static const unsigned char idx[] = {2, 3, 0, 1, 8, 9, 10, 11, 15, 16, 17, 14, 12, 13, 4, 5, 6, 7, 18, 19};
    for (int i = 0; i < sizeof(idx); i++)
        if (w[idx[i]])
            return true;
    return false;
}

// Zeroes the object; the original writes fields one by one (word-pattern fills, rep stos for
// 0x18..0x218), skipping +0x23c..+0x23d. Behaviourally equal, not matched.
// 0x54fbe0
void CClass_c00050::Clear() {
    memset(data, 0, 0x23c);
    memset(data + 0x23e, 0, 0x270 - 0x23e);
}

// Mouse state: buttons (left, right, middle, wheel up, wheel down, x1, x2), then wheel, x, y.
struct CMouseState_54fd40 {
    bool HasInput();
    unsigned char lmb, rmb, mmb, wheelUp, wheelDown, x1, x2;
    char pad_7;
    float z, x, y;
};
extern CMouseState_54fd40 gMouseNew_c007a4; // 0xc007a4
extern CMouseState_54fd40 gMouseCur_c007b8; // 0xc007b8
extern CMouseState_54fd40 gMouseOld_c007cc; // 0xc007cc
// 0x54fcc0
void Func_54fcc0() {
    gObj_c00530.Clear();
    gObj_c002c0.Clear();
    gObj_c00050.Clear();
}

// 0x54fd40
bool CMouseState_54fd40::HasInput() {
    if (lmb || rmb || mmb || wheelUp || wheelDown || x1 || x2)
        return true;
    if (x != 0.0f || y != 0.0f)
        return true;
    return false;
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

bool Func_77a0f0();                            // 0x77a0f0: window active
extern IDirectInputDevice8A* gMouseDevice_d18b04; // 0xd18b04 (= window state +0x1c)
HRESULT GetMouseState(DIMOUSESTATE2* st);      // 0x77ad30
extern unsigned char gMouseInvert_c33930[2];   // 0xc33930: invert x, invert y
extern int g_c0fd74;                           // 0xc0fd74: time (ms)
// reads the mouse into 0xc007a4 and shifts the current/old states; +0x120: time of last mouse input
// 0x54fe60
void CStruct_c007e8::UpdateMouse() {
    if (!Func_77a0f0())
        return;
    if (!gMouseDevice_d18b04) {
        bool exclusive = false;
        if (!gField_c33994 && Func_779d00())
            exclusive = true;
        CreateMouseDevice(exclusive);
        if (!gMouseDevice_d18b04)
            return;
    }
    DIMOUSESTATE2 st;
    if (FAILED(GetMouseState(&st)))
        return;
    int sx = 1, sy = 1;
    if (!gField_c33994) {
        if (gMouseInvert_c33930[1])
            sy = -1;
        if (gMouseInvert_c33930[0])
            sx = -1;
    }
    gMouseNew_c007a4.x = (float)(st.lX * sx);
    gMouseNew_c007a4.y = (float)(st.lY * sy);
    gMouseNew_c007a4.z = (float)st.lZ;
    gMouseNew_c007a4.lmb = st.rgbButtons[0] & 0x80;
    gMouseNew_c007a4.rmb = st.rgbButtons[1] & 0x80;
    gMouseNew_c007a4.mmb = st.rgbButtons[2] & 0x80;
    gMouseNew_c007a4.wheelUp = 0;
    gMouseNew_c007a4.wheelDown = 0;
    gMouseNew_c007a4.x1 = st.rgbButtons[3] & 0x80;
    gMouseNew_c007a4.x2 = st.rgbButtons[4] & 0x80;
    if (st.lZ > 0)
        gMouseNew_c007a4.wheelUp = 1;
    else if (st.lZ < 0)
        gMouseNew_c007a4.wheelDown = 1;
    gMouseOld_c007cc = gMouseCur_c007b8;
    gMouseCur_c007b8 = gMouseNew_c007a4;
    if (gMouseCur_c007b8.HasInput())
        *(int*)(data + 0x120) = g_c0fd74;
}

extern CControllerState_550010 gReconciled_c00a50; // 0xc00a50
static short CombineAxis_550010(short a, short b) {
    short r = 0;
    if (a >= 0 && b >= 0)
        r = a > b ? a : b;
    if (a <= 0 && b <= 0)
        r = a < b ? a : b;
    if ((a > 0 && b < 0) || (a < 0 && b > 0))
        r = 0;
    return r;
}
// merges two controller states: buttons or'ed (0xff), sticks by the larger deflection (0 if opposed);
// a d-pad direction against the stick cancels both
// 0x550010
CControllerState_550010* CStruct_c007e8::Reconcile(CControllerState_550010* out, CControllerState_550010* a, CControllerState_550010* b) {
    CControllerState_550010& r = gReconciled_c00a50;
    memset(&r, 0, sizeof(r));
    static const unsigned char btn[] = {4, 5, 6, 7, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 23, 22};
    for (int i = 0; i < sizeof(btn); i++)
        if (a->w[btn[i]] || b->w[btn[i]])
            r.w[btn[i]] = 0xff;
    for (int i = 0; i < 4; i++)
        r.w[i] = CombineAxis_550010(a->w[i], b->w[i]);
    for (int i = 8; i < 12; i++)
        if (a->w[i] || b->w[i])
            r.w[i] = 0xff;
    if ((r.w[8] || r.w[1] < 0) && (r.w[9] || r.w[1] > 0)) {
        r.w[8] = r.w[9] = 0;
        r.w[1] = 0;
    }
    if ((r.w[10] || r.w[0] < 0) && (r.w[11] || r.w[0] > 0)) {
        r.w[10] = r.w[11] = 0;
        r.w[0] = 0;
    }
    *out = r;
    return out;
}

// &gArr_c007e8[i] (pads, by the WinMain unit's use).
// 0x550530
CStruct_c007e8* GetPad(int i) { return &gArr_c007e8[i]; }

// 0x550650
short CStruct_c007e8::Func_550650() {
    if (*(short*)(data + 0x10e) || *(unsigned short*)(data + 0x10a) > 3)
        return 0;
    return *(short*)data;
}

extern short gPad0Stick_c007e8[2]; // 0xc007e8: pad 1 left stick x, y
extern short g_c00a80; // 0xc00a80
extern short g_c00a84; // 0xc00a84
extern short g_c00a88; // 0xc00a88
extern short g_c00a8c; // 0xc00a8c
// pad state words: new state +0x0, old +0x30 (shorts), mode +0x10a, disabled +0x10e
#define PW(o) (*(short*)(data + (o)))
#define PMODE (*(unsigned short*)(data + 0x10a))
#define PDISABLED (*(short*)(data + 0x10e))
// 0x550700
short CStruct_c007e8::Func_550700() {
    if (PDISABLED)
        return 0;
    switch (PMODE) {
    case 0: case 1: case 2: case 3:
        return PW(0x2);
    }
    return 0;
}

// 0x5508a0
bool CStruct_c007e8::Func_5508a0() {
    if (PDISABLED)
        return false;
    return PW(0x26) ? true : false;
}

// just pressed: +0x1a (mode 1: +0x10)
// 0x550ec0
bool CStruct_c007e8::Func_550ec0() {
    switch (PMODE) {
    case 0: case 2: case 3:
        return PW(0x1a) && !PW(0x4a);
    case 1:
        return PW(0x10) && !PW(0x40);
    }
    return false;
}

// just pressed: +0x12 in mode 1
// 0x550f20
bool CStruct_c007e8::Func_550f20() {
    switch (PMODE) {
    case 0: case 2: case 3:
        return false;
    case 1:
        return PW(0x12) && !PW(0x42);
    }
    return false;
}

// either of the two above
// 0x550f60
bool CStruct_c007e8::Func_550f60() {
    return Func_550ec0() || Func_550f20();
}

// 0x551040
bool CStruct_c007e8::Func_551040() {
    if (PDISABLED)
        return false;
    if (data[0x11d])
        return false;
    return PW(0xa) && !PW(0x3a);
}

// 0x551070
bool CStruct_c007e8::Func_551070() {
    if (PDISABLED)
        return false;
    if (data[0x11d])
        return false;
    return PW(0xe) && !PW(0x3e);
}

// 0x5510a0
bool CStruct_c007e8::Func_5510a0() {
    if (PDISABLED)
        return false;
    int m = PMODE;
    if (m <= 2)
        return PW(0xc) ? true : false;
    if (m == 3)
        return PW(0x8) ? true : false;
    return false;
}

// 0x551150
bool CStruct_c007e8::Func_551150() {
    if (PDISABLED)
        return false;
    if (data[0x11a])
        return false;
    return PW(0x24) && !PW(0x54);
}

// 0x5511a0
bool CStruct_c007e8::Func_5511a0() {
    if (PDISABLED)
        return false;
    if (data[0x11e])
        return false;
    return PW(0x1c) && !PW(0x4c);
}

// 0x5511d0
bool CStruct_c007e8::Func_5511d0() {
    if (PDISABLED)
        return false;
    switch (PMODE) {
    case 0: case 1: case 3:
        return PW(0x20) ? true : false;
    case 2:
        return PW(0x22) ? true : false;
    }
    return false;
}

// edge detectors on pad 1's left stick (past +-15 after being within +-5); `this` is unused
// 0x551380
bool CStruct_c007e8::Func_551380() {
    short v = gPad0Stick_c007e8[1];
    bool r = v < -15 && g_c00a80 >= -5;
    g_c00a80 = v;
    return r;
}

// 0x5513b0
bool CStruct_c007e8::Func_5513b0() {
    short v = gPad0Stick_c007e8[1];
    bool r = v > 15 && g_c00a84 <= 5;
    g_c00a84 = v;
    return r;
}

// 0x5513e0
bool CStruct_c007e8::Func_5513e0() {
    short v = gPad0Stick_c007e8[0];
    bool r = v < -15 && g_c00a88 >= -5;
    g_c00a88 = v;
    return r;
}

// 0x551410
bool CStruct_c007e8::Func_551410() {
    short v = gPad0Stick_c007e8[0];
    bool r = v > 15 && g_c00a8c <= 5;
    g_c00a8c = v;
    return r;
}

struct CPadA_551 { bool Func_551510(); };
// a pad button by control mode (+0x10a: 0/1 +0x8, 2 +0x1e, 3 +0x22); none while disabled (+0x10e)
// 0x551510
bool CPadA_551::Func_551510() {
    char* p = (char*)this;
    if (*(short*)(p + 0x10e))
        return false;
    switch (*(unsigned short*)(p + 0x10a)) {
    case 0:
    case 1:
        return *(short*)(p + 0x8) != 0;
    case 2:
        return *(short*)(p + 0x1e) != 0;
    case 3:
        return *(short*)(p + 0x22) != 0;
    }
    return false;
}

extern char g_bfc063_551; // 0xbfc063
extern char g_c007a2_551; // 0xc007a2 (invert)
// a ped on foot or a vehicle passenger also steers with the left stick when it is deflected more
static bool UsesBothSticks_551(char* ped) {
    if (g_bfc063_551 || !ped)
        return false;
    if (*(int*)(ped + 0xfc))
        return true;
    if (!(*(unsigned*)(ped + 0x46c) & 0x100))
        return false;
    char* veh = *(char**)(ped + 0x58c);
    return veh && *(char**)(veh + 0x460) != ped;
}
// right stick x (+0x4), or the left one (+0x0) when larger for such a ped
// 0x551a80
short CStruct_c007e8::Func_551a80(void* ped) {
    if (PDISABLED)
        return 0;
    short r = PW(0x4), l = PW(0x0);
    if (UsesBothSticks_551((char*)ped) && fabs((float)r) <= fabs((float)l))
        r = l;
    return r;
}

// right stick y (+0x6) the same way (+0x2), negated with 0xc007a2
// 0x551b10
short CStruct_c007e8::Func_551b10(void* ped) {
    if (PDISABLED)
        return 0;
    short r = PW(0x6), l = PW(0x2);
    if (UsesBothSticks_551((char*)ped) && fabs((float)r) <= fabs((float)l))
        r = l;
    if (g_c007a2_551)
        r = -r;
    return r;
}

// 0x551bf0
bool CStruct_c007e8::Func_551bf0() {
    if (PDISABLED)
        return false;
    return PW(0x10) ? true : false;
}

// 0x551c10
bool CStruct_c007e8::Func_551c10() {
    if (PDISABLED)
        return false;
    return PW(0x12) ? true : false;
}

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

// mouse states (new, current, old): buttons cleared, axes kept
// 0x5526e0
void Func_5526e0() {
    *(int*)&gMouseNew_c007a4.lmb = 0;
    *(short*)&gMouseNew_c007a4.wheelDown = 0;
    gMouseNew_c007a4.x2 = 0;
    *(int*)&gMouseCur_c007b8.lmb = 0;
    *(short*)&gMouseCur_c007b8.wheelDown = 0;
    gMouseCur_c007b8.x2 = 0;
    *(int*)&gMouseOld_c007cc.lmb = 0;
    *(short*)&gMouseOld_c007cc.wheelDown = 0;
    gMouseOld_c007cc.x2 = 0;
}

// per-frame pad update: old = new; new = keyboard + joystick + mouse temp states (then cleared);
// input time, a 5-frame history of a button chosen by the mode (+0x10a), stick history +0x60..+0x72
// 0x552920
void CStruct_c007e8::Update(int index) {
    CControllerState_550010* st = (CControllerState_550010*)data;
    memcpy(data + 0x30, data, 0x30);
    CControllerState_550010 tmp;
    *st = *Reconcile(&tmp, (CControllerState_550010*)(data + 0x78), (CControllerState_550010*)(data + 0xa8));
    *st = *Reconcile(&tmp, (CControllerState_550010*)(data + 0xd8), st);
    memset(data + 0x78, 0, 0x90);
    if (st->HasInput())
        *(int*)(data + 0x120) = g_c0fd74;
    if (++data[0x116] >= 5)
        data[0x116] = 0;
    bool b = false;
    if (!*(short*)(data + 0x10e)) {
        switch (*(unsigned short*)(data + 0x10a)) {
        case 0: case 3: b = st->w[0x12] != 0; break;
        case 1: b = st->w[4] != 0; break;
        case 2: b = st->w[6] != 0; break;
        }
    }
    data[0x111 + data[0x116]] = b;
    for (int i = 9; i > 0; i--)
        *(short*)(data + 0x60 + i * 2) = *(short*)(data + 0x60 + (i - 1) * 2);
    if (data[0x117])
        data[0x117]--;
}

// 0x552b40
void Func_552b40() {}

// Both pads Clear(true, true) (inlined in the original), then two flags. Behaviourally equal.
// 0x552b60
void Func_552b60() {
    for (int i = 0; i < 2; i++)
        gArr_c007e8[i].Clear(true, true);
    gField_c007a0 = 0;
    gField_c007a1 = 0;
}

HRESULT Func_77c950(int pad);                  // 0x77c950: poll joystick
struct CClass_bfd4e0 {              // 0xbfd4e0: controller configuration
    void Func_53bfb0();                        // 0x53bfb0
    void Func_540600();                        // 0x540600
    void Func_540990();                        // 0x540990
};
extern CClass_bfd4e0 gControls_bfd4e0; // 0xbfd4e0
// per-frame pad update: mouse, joystick, controller config, both pads; keyboard states shift
// 0x552d70
void Func_552d70() {
    gArr_c007e8[0].UpdateMouse();
    Func_77c950(0);
    gControls_bfd4e0.Func_53bfb0();
    gControls_bfd4e0.Func_540600();
    gControls_bfd4e0.Func_540990();
    gArr_c007e8[0].Update(0);
    gArr_c007e8[1].Update(1);
    gObj_c002c0 = gObj_c00530;
    gObj_c00530 = gObj_c00050;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_93f80c; // 0x93f80c
// 0x89aaf0 target: ??__Eg_bfed38@@YAXXZ
float g_bfed38 = g_93f80c * 10.0; // 0xbfed38
extern float g_93f824; // 0x93f824
// 0x89ab10 target: ??__Eg_bff248@@YAXXZ
float g_bff248 = g_93f824 * 10.0; // 0xbff248
extern float g_93f8a4; // 0x93f8a4
// 0x89ab60 target: ??__Eg_bffbf8@@YAXXZ
float g_bffbf8 = g_93f8a4 * 10.0; // 0xbffbf8
extern float g_93fccc; // 0x93fccc
// 0x89ab80 target: ??__Eg_bffc20@@YAXXZ
float g_bffc20 = g_93fccc * 10.0; // 0xbffc20
extern float g_93fd50; // 0x93fd50
// 0x89abc0 target: ??__Eg_bfff3c@@YAXXZ
float g_bfff3c = g_93fd50 * 10.0; // 0xbfff3c
extern float g_940024; // 0x940024
// 0x89ac00 target: ??__Eg_c007e0@@YAXXZ
float g_c007e0 = g_940024 * 10.0; // 0xc007e0

#include "StaticObjects.h"
// the object is not identifiable: its dtor is empty
// 0x89abe0 target: ??__EgStatic_89abe0@@YAXXZ
// 0x89d6b0 target: ??__FgStatic_89abe0@@YAXXZ
CStaticE_89abe0 gStatic_89abe0;
// the object is not identifiable: its dtor is empty
// 0x89abf0 target: ??__EgStatic_89abf0@@YAXXZ
// 0x89d6c0 target: ??__FgStatic_89abf0@@YAXXZ
CStaticE_89abf0 gStatic_89abf0;
// 0x89ab30 target: ??__Eg_bff250@@YAXXZ
// 0x89d680 target: ??__Fg_bff250@@YAXXZ
CUnk_bff250 g_bff250; // 0xbff250

// 0x89aba0 target: ??__Eg_bffc28@@YAXXZ
// 0x89d6a0 target: ??__Fg_bffc28@@YAXXZ
CUnk_bffc28 g_bffc28; // 0xbffc28
