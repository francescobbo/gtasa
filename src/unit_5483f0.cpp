#include "Rect.h"
#include "AudioZones.h"
#include "App.h"
#include "Text.h"
#include "Menu.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "ModelInfo.h"
#include "TaskMgr.h"
#include "Intel.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "ColData.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "Unk_548b80.h"
#include "Unk_unit_5483f0.h"
#include "Cam.h"
// Unit row 0x5483f0-0x5531f0 (no RTTI; boundaries not determined).
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
extern const float g_flt_8a32dc; // 0x8a32dc

class CUnk_5483f0_t6061d0 { // placeholder: layout of CUnk_605a20 (copy of 0x6061d0)
public:
    CUnk_5483f0_t6061d0* Func_54c280(int a0, int a1);
    CUnk_5483f0_t6061d0* Func_54c330(int a0, int a1);
    int field_0; // +0x0
    int field_4; // +0x4
};

class CUnk_5483f0_t6074d0 { // placeholder: layout of CUnk_606350 (copy of 0x6074d0)
public:
    bool Func_54c340(CUnk_5483f0_t6074d0* p0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    char pad_1c[0x4];
    int field_20; // +0x20
    int field_24; // +0x24
    int field_28; // +0x28
    char pad_2c[0x4];
    int field_30; // +0x30
    int field_34; // +0x34
    int field_38; // +0x38
    char pad_3c[0x4];
    int field_40; // +0x40
    int field_44; // +0x44
    int field_48; // +0x48
    char pad_4c[0x4];
    int field_50; // +0x50
    int field_54; // +0x54
    int field_58; // +0x58
    char pad_5c[0x4];
    int field_60; // +0x60
    int field_64; // +0x64
    int field_68; // +0x68
    char pad_6c[0x4];
    int field_70; // +0x70
    int field_74; // +0x74
    int field_78; // +0x78
    char pad_7c[0x4];
    int field_80; // +0x80
    int field_84; // +0x84
    int field_88; // +0x88
    char pad_8c[0x4];
    int field_90; // +0x90
    int field_94; // +0x94
    int field_98; // +0x98
};

class CUnk_5483f0_t608370 { // placeholder: layout of CUnk_606350 (copy of 0x608370)
public:
    CUnk_5483f0_t608370* Func_54c690(CUnk_5483f0_t608370* p0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    char pad_1c[0x4];
    int field_20; // +0x20
    int field_24; // +0x24
    int field_28; // +0x28
    char pad_2c[0x4];
    int field_30; // +0x30
    int field_34; // +0x34
    int field_38; // +0x38
    char pad_3c[0x4];
    int field_40; // +0x40
    int field_44; // +0x44
    int field_48; // +0x48
    char pad_4c[0x4];
    int field_50; // +0x50
    int field_54; // +0x54
    int field_58; // +0x58
    char pad_5c[0x4];
    int field_60; // +0x60
    int field_64; // +0x64
    int field_68; // +0x68
    char pad_6c[0x4];
    int field_70; // +0x70
    int field_74; // +0x74
    int field_78; // +0x78
    char pad_7c[0x4];
    int field_80; // +0x80
    int field_84; // +0x84
    int field_88; // +0x88
    char pad_8c[0x4];
    int field_90; // +0x90
    int field_94; // +0x94
    int field_98; // +0x98
};

class CUnk_5483f0_t608380 { // placeholder: layout of CUnk_606350 (copy of 0x608380)
public:
    CUnk_5483f0_t608380* Func_54c6a0(CUnk_5483f0_t608380* p0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    char pad_1c[0x4];
    int field_20; // +0x20
    int field_24; // +0x24
    int field_28; // +0x28
    char pad_2c[0x4];
    int field_30; // +0x30
    int field_34; // +0x34
    int field_38; // +0x38
    char pad_3c[0x4];
    int field_40; // +0x40
    int field_44; // +0x44
    int field_48; // +0x48
    char pad_4c[0x4];
    int field_50; // +0x50
    int field_54; // +0x54
    int field_58; // +0x58
    char pad_5c[0x4];
    int field_60; // +0x60
    int field_64; // +0x64
    int field_68; // +0x68
    char pad_6c[0x4];
    int field_70; // +0x70
    int field_74; // +0x74
    int field_78; // +0x78
    char pad_7c[0x4];
    int field_80; // +0x80
    int field_84; // +0x84
    int field_88; // +0x88
    char pad_8c[0x4];
    int field_90; // +0x90
    int field_94; // +0x94
    int field_98; // +0x98
};

class CUnk_5483f0_t608470 { // placeholder: layout of CUnk_606350 (copy of 0x608470)
public:
    bool Func_54c6d0(CUnk_5483f0_t608470* p0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    char pad_1c[0x4];
    int field_20; // +0x20
    int field_24; // +0x24
    int field_28; // +0x28
    char pad_2c[0x4];
    int field_30; // +0x30
    int field_34; // +0x34
    int field_38; // +0x38
    char pad_3c[0x4];
    int field_40; // +0x40
    int field_44; // +0x44
    int field_48; // +0x48
    char pad_4c[0x4];
    int field_50; // +0x50
    int field_54; // +0x54
    int field_58; // +0x58
    char pad_5c[0x4];
    int field_60; // +0x60
    int field_64; // +0x64
    int field_68; // +0x68
    char pad_6c[0x4];
    int field_70; // +0x70
    int field_74; // +0x74
    int field_78; // +0x78
    char pad_7c[0x4];
    int field_80; // +0x80
    int field_84; // +0x84
    int field_88; // +0x88
    char pad_8c[0x4];
    int field_90; // +0x90
    int field_94; // +0x94
    int field_98; // +0x98
};

class CUnk_5483f0_t608510 { // placeholder: layout of CUnk_606350 (copy of 0x608510)
public:
    CUnk_5483f0_t608510* Func_54c6b0(CUnk_5483f0_t608510* p0, int a1);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    char pad_1c[0x4];
    int field_20; // +0x20
    int field_24; // +0x24
    int field_28; // +0x28
    char pad_2c[0x4];
    int field_30; // +0x30
    int field_34; // +0x34
    int field_38; // +0x38
    char pad_3c[0x4];
    int field_40; // +0x40
    int field_44; // +0x44
    int field_48; // +0x48
    char pad_4c[0x4];
    int field_50; // +0x50
    int field_54; // +0x54
    int field_58; // +0x58
    char pad_5c[0x4];
    int field_60; // +0x60
    int field_64; // +0x64
    int field_68; // +0x68
    char pad_6c[0x4];
    int field_70; // +0x70
    int field_74; // +0x74
    int field_78; // +0x78
    char pad_7c[0x4];
    int field_80; // +0x80
    int field_84; // +0x84
    int field_88; // +0x88
    char pad_8c[0x4];
    int field_90; // +0x90
    int field_94; // +0x94
    int field_98; // +0x98
};

// 0x548a80
float Func_548a80(float f) { return (float)ceil(f); }

// 0x54c280
CUnk_5483f0_t6061d0* CUnk_5483f0_t6061d0::Func_54c280(int a0, int a1) {
    field_0 = a0;
    return this;
}

// 0x54c2b0
int Func_54c2b0(int* p0, int* p1, int a2) {
    int n = p1 - p0;
    memmove((void*)a2, p0, n * sizeof(int));
    return n * sizeof(int) + a2;
}

// 0x54c330
CUnk_5483f0_t6061d0* CUnk_5483f0_t6061d0::Func_54c330(int a0, int a1) {
    field_0 = a0;
    return this;
}

// 0x54c340
bool CUnk_5483f0_t6074d0::Func_54c340(CUnk_5483f0_t6074d0* p0) { return field_0 == p0->field_0; }

// 0x54c360
int Func_54c360(int* p0, int* p1, int a2) {
    int n = p1 - p0;
    memmove((void*)a2, p0, n * sizeof(int));
    return n * sizeof(int) + a2;
}

// 0x54c690
CUnk_5483f0_t608370* CUnk_5483f0_t608370::Func_54c690(CUnk_5483f0_t608370* p0) {
    p0->field_0 = field_0;
    return p0;
}

// 0x54c6a0
CUnk_5483f0_t608380* CUnk_5483f0_t608380::Func_54c6a0(CUnk_5483f0_t608380* p0) {
    p0->field_0 = field_4;
    return p0;
}

// 0x54c6b0
CUnk_5483f0_t608510* CUnk_5483f0_t608510::Func_54c6b0(CUnk_5483f0_t608510* p0, int a1) {
    p0->field_0 = a1;
    return p0;
}

// 0x54c6d0
bool CUnk_5483f0_t608470::Func_54c6d0(CUnk_5483f0_t608470* p0) { return field_0 != p0->field_0; }

// 0x54fbe0 clears one of these (0x270 bytes, a hole at +0x23c it doesn't touch); three globals.
class CClass_c00050 {
public:
    __declspec(noinline) void Clear();
    unsigned char data[0x270];
};
extern CClass_c00050 gKeyNew;     // 0xc00050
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
    HWND hWnd;
    HINSTANCE hInstance;
    int field_8;
    float field_c, field_10;
    int field_14;
    IDirectInput8A* field_18;       // +0x18
    IDirectInputDevice8A* field_1c; // +0x1c mouse
};
extern CStruct_ca3dc0* gApp;               // 0xca3dc0
extern bool g_c33994;                      // 0xc33994
bool Func_779d00();                        // 0x779d00: current video mode is exclusive (fullscreen)?
HRESULT CreateMouseDevice(bool exclusive); // 0x77ab60 (platform/unit_77ab10.cpp)

// 0x134-byte records, two of them at 0xc007e8, cleared by 0x552b60 (every byte but padding).
struct CStruct_c007e8 {
    void Clear(bool a, bool b);
    void UpdateMouse();                                                                                                                                   // 0x54fe60
    void Update(int index);                                                                                                                               // 0x552920
    short Func_550650();                                                                                                                                  // left stick x unless disabled
    short Func_550700();                                                                                                                                  // 0x550700 left stick y unless disabled
    bool Func_550850();                                                                                                                                   // 0x550850
    bool Func_550ae0();                                                                                                                                   // 0x550ae0
    short Func_550a50();                                                                                                                                  // 0x550a50
    bool Func_5507b0();                                                                                                                                   // 0x5507b0
    bool Func_5507f0();                                                                                                                                   // 0x5507f0
    bool Func_5508a0();                                                                                                                                   // 0x5508a0
    bool Func_5508c0();                                                                                                                                   // 0x5508c0
    bool Func_550ec0();                                                                                                                                   // 0x550ec0
    bool Func_550f20();                                                                                                                                   // 0x550f20
    bool Func_550f60();                                                                                                                                   // 0x550f60
    bool Func_551040();                                                                                                                                   // 0x551040
    bool Func_551070();                                                                                                                                   // 0x551070
    bool Func_5510a0();                                                                                                                                   // 0x5510a0
    bool Func_551150();                                                                                                                                   // 0x551150
    bool Func_5511a0();                                                                                                                                   // 0x5511a0
    bool Func_5511d0();                                                                                                                                   // 0x5511d0
    bool Func_551220();                                                                                                                                   // 0x551220
    short Func_5512e0(char* ped);                                                                                                                         // 0x5512e0
    bool Func_551bf0();                                                                                                                                   // 0x551bf0
    bool Func_551c10();                                                                                                                                   // 0x551c10
    short Func_551a80(void* ped);                                                                                                                         // 0x551a80
    bool Func_54faf0();                                                                                                                                   // 0x54faf0
    bool Func_550b30();                                                                                                                                   // 0x550b30
    short Func_5509f0();                                                                                                                                  // 0x5509f0
    char Func_550db0(bool b);                                                                                                                             // 0x550db0
    short GetBrake();                                                                                                                                     // 0x550a90 brake: +0x1c, mode 3: twice +6 when positive
    short GetAccelerate();                                                                                                                                // 0x550e10 accelerate: +0x20, mode 3: twice -(+6) when positive
    short Func_550550();                                                                                                                                  // 0x550550 steering: +0x0 into the +0x60 history, the entry at +0x74
    short Func_550590();                                                                                                                                  // 0x550590
    bool Func_550e60();                                                                                                                                   // 0x550e60 +0x20 newly pressed (mode 3: +0x6)
    bool Func_5514a0();                                                                                                                                   // 0x5514a0
    bool Func_54f930();                                                                                                                                   // 0x54f930
    __declspec(noinline) bool Func_54fad0();                                                                                                              // 0x54fad0
    bool Func_550c60(void* ped);                                                                                                                          // 0x550c60
    bool Func_4dfb60();                                                                                                                                   // 0x4dfb60
    bool Func_54f990();                                                                                                                                   // 0x54f990
    bool Func_54f9d0();                                                                                                                                   // 0x54f9d0
    void Func_54fce0();                                                                                                                                   // 0x54fce0 +0x120 = now
    int Func_54fcf0();                                                                                                                                    // 0x54fcf0 now - +0x120
    short Func_551b10(void* ped);                                                                                                                         // 0x551b10
    bool Func_551380();                                                                                                                                   // stick up just pushed
    bool Func_5513b0();                                                                                                                                   // stick down just pushed
    bool Func_5513e0();                                                                                                                                   // stick left just pushed
    bool Func_551410();                                                                                                                                   // stick right just pushed
    struct CControllerState_550010* Reconcile(struct CControllerState_550010* out, struct CControllerState_550010* a, struct CControllerState_550010* b); // 0x550010
    unsigned char data[0x134];
};
extern CStruct_c007e8 gArr_c007e8[2]; // 0xc007e8
// 7-byte groups (dword, word, byte) cleared by 0x552b60.
struct CStruct7 {
    int a;
    short b;
    char c;
};
extern CStruct7 gField_c007a4; // 0xc007a4
extern CStruct7 gField_c007b8; // 0xc007b8
extern CStruct7 gField_c007cc; // 0xc007cc
extern char g_c007a0;          // 0xc007a0
extern char gField_c007a1;     // 0xc007a1

extern char gCurrentDir[128];   // 0xbfedc0: _getcwd + "\\"
extern char gWorkDir[128];      // 0xbfed40: gCurrentDir + subdirectory, chdir'ed to
void Func_7785f0();             // 0x7785f0 (empty)
void Func_406c40(int channels); // 0x406c40 (unit_40418d.cpp): file/stream setup
void Func_552b60();             // 0x552b60
char* GetUserFilesDir();        // 0x778fa0 (platform/unit_70a21d.cpp)

bool Func_54b8c0();                                       // 0x54b8c0
void Func_54b990();                                       // 0x54b990
int AttachPlugins();                                      // 0x54dbf0
void Func_54dc90();                                       // 0x54dc90
void Func_54ecc0(int arg);                                // 0x54ecc0
int Func_5dca20(int arg);                                 // 0x5dca20
void CameraSize(void* p, int arg, float f, float aspect); // 0x763d50
int InstallInputHandlers();                               // 0x7780e0 (platform/unit_70a21d.cpp)
int Func_637460();                                        // 0x637460 (unit_627771.cpp): settings defaults

extern void* gRwCamera; // 0xca3da8
extern float gFov;      // 0x94cc04, an angle in degrees (times pi/360, then tan)

struct CColModel_548 {
    CColModel_548();                        // 0x41a8c0
    static void* operator new(size_t size); // 0x41a9b0 (from the col model pool)
    char b[0x30];
};
struct CColPool_548 {
    char* objects;
    unsigned char* flags;
};
extern CColPool_548* gColPool;             // 0x9e055c
extern CBaseModelInfo* gModelInfos[20000]; // 0xb12818
struct CModelVirt_548 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual char GetModelType();
};
unsigned HashKeyUpper_548(const char* s);                                            // 0x54d090
void* ColModelNew(size_t size);                                                      // 0x41a9b0
char* GetModelInfoInRange(const char* name, int minId, int maxId);                   // 0x4cfa80
void LoadCollisionModel(const char* buf, void* col, const char* name);               // 0x547620
void LoadCollisionModelVer2(const char* buf, int size, void* col, const char* name); // 0x547e90
void LoadCollisionModelVer3(const char* buf, int size, void* col, const char* name); // 0x547ca0
void LoadCollisionModelVer4(const char* buf, int size, void* col, const char* name); // 0x547ab0
bool SetProcObjFlag(char* mi);                                                       // 0x5f7390
struct CModelFlags_548 {
    unsigned char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
}; // mi+0x12
// a streamed .col (after the first time): each entry reloads the col model of its model (found by
// id, else by name within the slot's id range)
// 0x5483f0
bool LoadColFromBuffer_5483f0(const char* buf, int size, unsigned char slot) {
    char* mi = 0;
    while (size > 8) {
        const int* h = (const int*)buf;
        int len = h[1];
        size -= 8;
        int ver;
        switch (h[0]) {
            case 0x4c4c4f43: ver = 0; break;
            case 0x324c4f43: ver = 1; break;
            case 0x334c4f43: ver = 2; break;
            case 0x344c4f43: ver = 3; break;
            default: return true;
        }
        char name[0x18];
        memcpy(name, buf + 8, 0x16);
        unsigned id = *(const unsigned short*)(buf + 0x1e);
        const char* body = buf + 0x20;
        mi = id < 20000 ? ((char*)gModelInfos[id]) : 0;
        if (!mi || *(unsigned*)(mi + 4) != HashKeyUpper_548(name)) {
            int minId = (gColPool->flags[slot] & 0x80) ? 0 : *(short*)(gColPool->objects + slot * 0x2c + 0x22);
            int maxId = (gColPool->flags[slot] & 0x80) ? 0 : *(short*)(gColPool->objects + slot * 0x2c + 0x24);
            mi = GetModelInfoInRange(name, minId, maxId);
        }
        if (mi && (((unsigned char)mi[0x12] >> 7) & 1)) {
            char* col = *(char**)(mi + 0x14);
            if (!col) {
                col = (char*)new CColModel_548();
                ((CModelInfo*)mi)->SetColModel(col, true);
            }
            switch (ver) {
                case 0: LoadCollisionModel(body, col, name); break;
                case 1: LoadCollisionModelVer2(body, len - 0x18, col, name); break;
                case 2: LoadCollisionModelVer3(body, len - 0x18, col, name); break;
                case 3: LoadCollisionModelVer4(body, len - 0x18, col, name); break;
            }
            col[0x28] = (char)slot;
            if (((CModelVirt_548*)mi)->GetModelType() == 1)
                SetProcObjFlag(mi);
        }
        buf += len + 8;
        size -= len;
    }
    return true;
}

struct CFileObjectInstance_54862 {
    float pos[3];
    float rot[4];
    int model;
    unsigned flags;
    int lod;
};
char* CreateEntityForInstance(CFileObjectInstance_54862* inst, const char* name); // 0x548020
// inst line: "id model area x y z qx qy qz qw lod"
// 0x548620
void* LoadObjectInstance(const char* l) {
    CFileObjectInstance_54862 inst;
    char name[24];
    sscanf(l, "%d %s %d %f %f %f %f %f %f %f %d", &inst.model, name, &inst.flags, &inst.pos[0], &inst.pos[1],
           &inst.pos[2], &inst.rot[0], &inst.rot[1], &inst.rot[2], &inst.rot[3], &inst.lod);
    return CreateEntityForInstance(&inst, name);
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

// 0x5488a0 target: ?FileOpen@@YAPAU_iobuf@@PBD0@Z
__declspec(noinline) FILE* FileOpen(const char* name, const char* mode) { return fopen(name, mode); }

// 0x5488b0
FILE* FileOpenWrite(const char* name) { return fopen(name, "wb"); }

// 0x5488d0
FILE* FileOpenAppend(const char* name) { return fopen(name, "a"); }

// 0x5488f0
int FileRead(FILE* f, void* buf, int size) { return fread(buf, 1, size, f); }

// 0x548910
int FileWrite(FILE* f, const void* buf, int size) { return (int)fwrite(buf, 1, size, f); }

// fseek; true on failure.
// 0x548930
bool FileSeek(FILE* f, long offset, int origin) { return fseek(f, offset, origin) ? true : false; }

// fgets; true if a line was read.
// 0x548950 target: ?FileReadLine@@YA_NPAU_iobuf@@PADH@Z
__declspec(noinline) bool FileReadLine(FILE* f, char* buf, int size) { return fgets(buf, size, f) ? true : false; }

// 0x548970 target: ?FileClose@@YAHPAU_iobuf@@@Z
__declspec(noinline) int FileClose(FILE* f) { return fclose(f); }

void** RwOsGetFileInterface(); // 0x838980

// size of an open file; the position is kept
// 0x548980
int FileGetSize(FILE* f) {
    long pos = ((long (*)(FILE*))RwOsGetFileInterface()[10])(f);
    ((void (*)(FILE*, long, int))RwOsGetFileInterface()[8])(f, 0, SEEK_END);
    long size = ((long (*)(FILE*))RwOsGetFileInterface()[10])(f);
    ((void (*)(FILE*, long, int))RwOsGetFileInterface()[8])(f, pos, SEEK_SET);
    return size;
}

// 0x5489d0
long FileTell(FILE* stream) {
    return ((long (*)(FILE*))RwOsGetFileInterface()[10])(stream);
}

// 0x548a00
int FileError(FILE* stream) { return ferror(stream); }

// rounds up
// 0x548aa0
float Func_548aa0(float f) { return (float)ceil(f); }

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

extern unsigned gFrameCounter;       // 0xc0fd40 frame counter
extern unsigned char g_bfee48_549[]; // 0xbfee48: 32 x 32 bytes
// steps down one cell (by the frame counter) of the 32 x 32 byte map: 4 -> 0, 5 / 6 -> 4 / 5
// the active record nearest pos in 2d, without flag 8 / flag 2 as asked, not on a ped (+0x10 type 3)
// 0x548eb0
CUnk_549a70* CUnk_bff250::Func_548eb0(CVector* pos, bool skip8, bool skip2) {
    float best = 3.402823466e+38f;
    CUnk_549a70* r = 0;
    for (int i = 0; i < 60; i++) {
        CUnk_549a70* f = &records[i];
        if (!(f->flags & 1))
            continue;
        if (skip2 && (f->flags & 2))
            continue;
        if (skip8 && (f->flags & 8))
            continue;
        char* e = (char*)f->field_10;
        if (e && (e[0x36] & 7) == 3)
            continue;
        float dx = f->pos.x - pos->x;
        float dy = f->pos.y - pos->y;
        float d = dy * dy + dx * dx + 0.0f;
        if (d < best) {
            r = f;
            best = d;
        }
    }
    return r;
}

struct CFx_549 {
    void Kill(); // 0x4b1a10 (the fx system's kill)
};
struct CRefList_549 {
    void RemoveReference(void* slot); // 0x568cf0 (unlinks slot from the list)
};
// 0x549220 target: ?Func_549220@CUnk_549a70@@QAEXXZ
__declspec(noinline) void CUnk_549a70::Func_549220() {
    if (!(flags & 1))
        return;
    field_18 = 0;
    flags = flags & 0xf6 | 0x10;
    if (field_24) {
        ((CFx_549*)field_24)->Kill();
        field_24 = 0;
    }
    char* e = (char*)field_10;
    if (e) {
        unsigned char t = e[0x36] & 7;
        if (t == 3)
            *(int*)(e + 0x730) = 0;
        else if (t == 2)
            *(int*)(e + 0x490) = 0;
        if (field_10)
            ((CEntity*)field_10)->CleanUpOldReference((void**)&field_10);
        field_10 = 0;
    }
}

// 0x548e90
int CUnk_bff250::CountActiveUnmarkedFires() {
    int count = 0;
    CUnk_549a70* fire = records;
    int remaining = 60;
    do {
        if ((fire->flags & 1) && !(fire->flags & 2))
            ++count;
        ++fire;
    } while (--remaining);
    return count;
}

// 0x549280
void CUnk_bff250::Func_549280(float x, float y, float z, float r) {
    CUnk_549a70* f = records;
    int n = 60;
    do {
        if (f->flags & 1) {
            float d = (y - f->pos.y) * (y - f->pos.y) + (x - f->pos.x) * (x - f->pos.x) + (z - f->pos.z) * (z - f->pos.z);
            if (d < r * r) {
                f->flags &= 0xfd;
                f->Func_549220();
            }
        }
        f++;
    } while (--n);
}

struct CFireManager_5495 {
    void Func_5495e0();
    char fires[0x3c][0x28];
};
// 0x549540
void CUnk_bff250::ClearMarkedFire(short slot) {
    CUnk_549a70* fire = &records[slot];
    if (fire->flags & 2) {
        fire->flags &= 0xfd;
        fire->Func_549220();
    }
}

// every fire's +0 bit 1 cleared
// 0x5495e0
void CFireManager_5495::Func_5495e0() {
    for (int i = 0; i < 0x3c; i++)
        fires[i][0] &= 0xfd;
}

// 0x5495f0
CUnk_549a70* CUnk_bff250::SetFireFlagBit2(short slot, unsigned char enabled) {
    if (enabled) {
        records[slot].flags |= 4;
        return &records[slot];
    }
    records[slot].flags &= 0xfb;
    return &records[slot];
}

// 0x549620
CVector* CUnk_bff250::GetFirePosition(short slot) { return &records[slot].pos; }

// 0x549960 target: ?Func_549960@@YAXXZ
__declspec(noinline) void Func_549960() {
    unsigned char* c = &g_bfee48_549[(gFrameCounter & 0x1f) * 32 + ((gFrameCounter >> 5) & 0x1f)];
    unsigned char v = *c;
    if (v == 4)
        *c = 0;
    else if ((unsigned char)(v - 5) <= 1)
        *c = v - 1;
}

// 0x549a70
CUnk_549a70::CUnk_549a70() {
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    pos = zero;
    field_2 = 1;
    field_1c = 1.0f;
    field_18 = 0;
    field_10 = 0;
    field_14 = 0;
    flags = (flags & 0xf4) | 0x14;
    field_24 = 0;
    field_20 = 0x3c64;
}

// ---- one record's frame (0x54a290). Record (0x28): flags +0 (1 active, 2 script, 8, 0x10), position
// +4, entity on fire +0x10 (a reference), creator +0x14, end time +0x18, strength +0x1c (grows
// towards 3), generations +0x20 (signed byte), visibility radius +0x21, fx system +0x24
extern float gTimeStep;        // 0xc0fd50
extern unsigned gTimeMs_54a2;  // 0xc0fd74
extern float* gCamMatrix_54a2; // 0xbfc45c
extern float gCamPos_54a2[3];  // 0xbfc44c
struct CVehF_54a {
    void InflictDamage(void* damager, int weapon, float intensity, CVector at); // 0x711d10
    unsigned char Func_711c40(float x, float y);                                // 0x711c40 the wheel nearest (x, y)
};
struct CEntF_54a {
    CVector* GetMatrix(); // 0x410120
};
struct CObjF_54a {
    void Func_5b86b0(float damage, void* creator); // 0x5b86b0
};
struct CFxF_54a {
    void SetOffsetPos(CVector* p);      // 0x4b1ca0
    void SetConstTime(int on, float t); // 0x4b1d00
};
struct CFireRecF_54a {
    void Func_5491a0(CVector* pos, int a); // 0x5491a0 (the fx for the strength)
};
struct CPoolF_54a {
    char* objects;
    unsigned char* flags;
    int size;
};
extern CPoolF_54a* gVehiclePool;                                            // 0xc018ac (0xa18 each)
extern CPoolF_54a* gObjectPool;                                             // 0xc018b4 (0x19c each)
char* FindPlayerVehicle_560da0(int player, bool b);                         // 0x560da0
char* FindPlayerPed_54a2(int player);                                       // 0x560ee0
CVector* MultiplyMatrixWithVector(CVector* out, CVector* m, CVector* v);    // 0x5b3320
char StartFireAt(CVector pos, int gen, int a, char script, float strength); // 0x54a170
struct CFireMgrF_54a {
    void StartFire(char* e, void* creator, float size, int a, int time, int gen); // 0x549da0
};
extern CFireMgrF_54a gFireMgr_54a2;                                                                                      // 0xbff250
void AddLight(int type, CVector pos, CVector dir, float radius, float r, float g, float b, int fog, int shadows, int e); // 0x73f180
static CVector* EntityPos_54a2(char* e) { return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4); }
static void SetOnFireFromPlayerNear_54a2(CUnk_549a70* f) {
    ((CPed*)FindPlayerPed_54a2(-1))->Func_626c80();
    gFireMgr_54a2.StartFire(FindPlayerPed_54a2(-1), (void*)f->field_14, 0.8f, 1, 7000, 100);
}
// burns on: follows its entity (and sets it alight), spreads to the player, vehicles and objects
// near it, now and then starts new fires around it or merges with a weak one, keeps its fx
// timed; goes out when its time is up and it is out of sight (script fires keep burning)
// 0x54a290
void CUnk_549a70::Func_54a290() {
    unsigned char* b = (unsigned char*)this;
    float old = field_1c;
    float nw = gTimeStep * 0.0020000000949949026 + field_1c > 3.0 ? 3.0 : gTimeStep * 0.0020000000949949026 + field_1c;
    field_1c = nw;
    if ((int)old != (int)nw)
        field_1c = old;
    CPed* e = (CPed*)((char*)field_10);
    if (((char*)e)) {
        pos = *EntityPos_54a2(((char*)e));
        unsigned char type = ((char*)e)[0x36] & 7;
        if (type == 3) {
            if ((*(CUnk_549a70**)&e->field_730) != this) {
                Func_549220();
                return;
            }
            int st = e->m_pedState;
            if (st == 0x36 || st == 0x37)
                pos.z = (float)(pos.z - 1.0);
            char* v;
            if ((e->field_46c & 0x100) && (v = (*(char**)&e->field_58c)) != 0) {
                if (*(short*)(v + 0x22) != 0x197 && !*(int*)(v + 0x590))
                    *(float*)(v + 0x4c0) = 75.0f;
            } else if (!((CPed*)((char*)e))->IsPlayer() && !((CPed*)((char*)e))->IsAlive())
                e->m_physicalFlags |= 0x20000000;
        } else if (type == 2) {
            if ((*(CUnk_549a70**)&e->field_488[2]) != this) {
                Func_549220();
                return;
            }
            if (!(flags & 2)) {
                CVector z = {0.0f, 0.0f, 0.0f};
                ((CVehF_54a*)((char*)e))->InflictDamage((void*)field_14, 0x25, (float)(gTimeStep * 1.2000000476837158), z);
            }
            char* v = (char*)field_10;
            if (!*(int*)(v + 0x590)) {
                CVector* eng = *(CVector**)(((char*)gModelInfos[*(short*)(v + 0x22)]) + 0x5c);
                CVector o = *eng;
                o.z = (float)(o.z + 0.15000000596046448);
                CVector out;
                pos = *MultiplyMatrixWithVector(&out, ((CEntF_54a*)v)->GetMatrix(), &o);
            }
        }
        if (field_24) {
            char* v = (char*)field_10;
            float t = gTimeStep + gTimeStep;
            CVector p = {pos.x + t * *(float*)(v + 0x44), pos.y + *(float*)(v + 0x48) * t, pos.z + t * *(float*)(v + 0x4c)};
            ((CFxF_54a*)field_24)->SetOffsetPos(&p);
        }
    }
    if ((!field_10 || (((char*)field_10)[0x36] & 7) != 2) && !FindPlayerVehicle_560da0(-1, false) && !*(int*)(FindPlayerPed_54a2(-1) + 0x730) && !(*(unsigned*)(FindPlayerPed_54a2(-1) + 0x40) & 0x80000) && !*(int*)(FindPlayerPed_54a2(-1) + 0xfc)) {
        CVector* pp = EntityPos_54a2(FindPlayerPed_54a2(-1));
        float dx = pp->x - pos.x, dy = pp->y - pos.y, dz = pp->z - pos.z;
        if (dz * dz + dx * dx + dy * dy < 1.2f)
            SetOnFireFromPlayerNear_54a2(this);
    }
    if (!(rand() & 0x1f)) {
        CPoolF_54a* pool = gVehiclePool;
        for (int i = pool->size; i != 0;) {
            i--;
            if (pool->flags[i] & 0x80)
                continue;
            char* v = pool->objects + i * 0xa18;
            if (!v || *(int*)(v + 0x490) || *(short*)(v + 0x22) == 0x197)
                continue;
            CVector* vp = EntityPos_54a2(v);
            float dx = vp->x - pos.x, dy = vp->y - pos.y, dz = vp->z - pos.z;
            if (sqrtf(dz * dz + dy * dy + dx * dx) < 2.0f) {
                if (*(int*)(v + 0x594) == 10) {
                    SetOnFireFromPlayerNear_54a2(this);
                    unsigned char w = ((CVehF_54a*)v)->Func_711c40(pos.x, pos.y);
                    typedef void(__thiscall * BurstFn)(void*, int, int);
                    (*(BurstFn*)(*(char**)v + 0xb0))(v, (unsigned char)(w + 13), 0);
                } else
                    gFireMgr_54a2.StartFire(v, (void*)field_14, 0.8f, 1, 7000, 0);
            }
        }
    }
    if (!(rand() & 3)) {
        CPoolF_54a* pool = gObjectPool;
        for (int i = pool->size; i != 0;) {
            i--;
            if (pool->flags[i] & 0x80)
                continue;
            char* o = pool->objects + i * 0x19c;
            if (!o)
                continue;
            CVector* op = EntityPos_54a2(o);
            float dx = op->x - pos.x, dy = op->y - pos.y, dz = op->z - pos.z;
            if (sqrtf(dz * dz + dy * dy + dx * dx) < 3.0f)
                ((CObjF_54a*)o)->Func_5b86b0((float)(gTimeStep * 8.0), (void*)field_14);
        }
    }
    if ((signed char)b[0x20] > 0 && !(rand() & 0x7f)) {
        int n = 0;
        for (int i = 0; i < 60; i++)
            if (g_bff250.records[i].flags & 1)
                n++;
        if (n < 25) {
            float r1 = (float)(rand() / 32767.0);
            float r2 = (float)(rand() / 32767.0);
            CVector d = {(float)(r2 * 2.0 - 1.0), (float)(2.0 * r1 - 1.0), 0.0f};
            d.Normalise();
            float dist = (float)((float)(rand() / 32767.0) + 2.0);
            CVector p = {pos.x + d.x * dist, pos.y + d.y * dist, (float)(pos.z + dist * d.z + 2.0)};
            StartFireAt(p, (unsigned char)(b[0x20] - 1), 0, flags >> 1 & 1, 10.0f);
        }
    }
    if (field_1c <= 2.0f && b[0x20] && !(rand() & 0xf)) {
        float u = (float)((unsigned short)rand() * 3.0517578125e-05);
        CUnk_549a70* o = &g_bff250.records[(int)(u * 60.0)];
        if (o != this && (o->flags & 1) && !(o->flags & 2) && o->field_1c <= 1.0f) {
            CVector d = {pos.x - o->pos.x, pos.y - o->pos.y, pos.z - o->pos.z};
            if (d.Magnitude() < 3.5) {
                CVector a = {(float)(o->pos.x * 0.30000001192092896), (float)(o->pos.y * 0.30000001192092896), (float)(0.30000001192092896 * o->pos.z)};
                CVector c = {(float)(pos.x * 0.699999988079071), (float)(pos.y * 0.699999988079071), (float)(0.699999988079071 * pos.z)};
                pos.x = c.x + a.x;
                pos.y = c.y + a.y;
                pos.z = c.z + a.z;
                field_1c = (float)(field_1c + 1.0);
                unsigned t = gTimeMs_54a2 + 7000;
                if ((unsigned)field_18 > t)
                    t = field_18;
                field_18 = t;
                ((CFireRecF_54a*)this)->Func_5491a0(&pos, 0);
                signed char g = (signed char)b[0x20];
                if (g >= ((signed char*)o)[0x20])
                    g = ((signed char*)o)[0x20];
                b[0x20] = g;
                o->Func_549220();
            }
        }
    }
    if (field_24) {
        float frac = field_1c - (int)field_1c;
        float t = (float)((double)(unsigned)(field_18 - gTimeMs_54a2) / 3500.0);
        ((CFxF_54a*)field_24)->SetConstTime(1, t <= frac ? t : frac);
    }
    bool light;
    if (gTimeMs_54a2 < (unsigned)field_18) {
        float* c = gCamMatrix_54a2 ? gCamMatrix_54a2 + 12 : gCamPos_54a2;
        float dx = c[0] - pos.x, dy = c[1] - pos.y;
        float dist = sqrtf(dx * dx + dy * dy);
        light = (float)b[0x21] > dist || (flags & 2);
    } else
        light = (flags & 2) != 0;
    if (!light) {
        if (1.0f < field_1c) {
            field_1c = (float)(field_1c - 1.0);
            field_18 = gTimeMs_54a2 + 7000;
            ((CFireRecF_54a*)this)->Func_5491a0(&pos, 0);
            return;
        }
        Func_549220();
        return;
    }
    float f = (float)((short)(rand() & 0x7f) * 0.001953125);
    CVector z = {0.0f, 0.0f, 0.0f};
    AddLight(0, pos, z, 8.0f, f, f, 0.0f, 0, 0, 0);
}

extern char g_abaa48;                                                 // 0xabaa48
bool IsPlayerInSpecialArea();                                         // 0x4449a0
extern unsigned gTimeNow_54a;                                         // 0xc0fd74
extern unsigned gPrevTimeInMs;                                        // 0xc0fd6c
float RandomFloat(float lo, float hi);                                // 0x41cc40
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50
bool StoreStaticShadow(void* id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                       short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist, float scale,
                       float drawDist, char temporary, float upDist); // 0x74b1d0
void RegisterCorona(unsigned id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip, char fadeState,
                    float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
struct CFireMgrF2_54a {
    void* StartFire(CVector pos, float size, int a, int b, int time, int c, int d); // 0x549c30
};
extern float gCamHeading_54a2;     // 0xbfc458
extern unsigned char g_93f814_54a; // 0x93f814
extern unsigned char g_93f815_54a; // 0x93f815
extern unsigned char g_93f816_54a; // 0x93f816
extern void* gTex;                 // 0xcdb304
extern CVector gCamMatrix_bfcdbc;  // 0xbfcdbc
static inline float RandRange_54a(float lo, float hi) {
    float r = (float)(rand() / 32767.0);
    return (hi - lo) * r + lo;
}
static inline CVector Sub_54a(const CVector& a, const CVector& b) {
    CVector r = {a.x - b.x, a.y - b.y, a.z - b.z};
    return r;
}
// updates every active record (0x54a290); then, while the player is in the special area (0x4449a0), every
// 500 ms a spawn at a random point 35..60 away from the camera (a fire, or "riot_smoke" when the ground
// there is lit...); then the lights / coronas of the active records: records within 6 of the strongest
// remaining one are grouped (a strength above 4 in total draws a shadow, above 6 also four coronas)
// 0x54ac90 target: ?Func_54ac90@CUnk_bff250@@QAEXXZ
__declspec(noinline) void CUnk_bff250::Func_54ac90() {
    if (g_abaa48 == 1)
        return;
    for (int i = 0; i < 60; i++)
        if (records[i].flags & 1)
            records[i].Func_54a290();
    if (IsPlayerInSpecialArea() && gTimeNow_54a / 500 != gPrevTimeInMs / 500) {
        bool found;
        CVector p;
        CEntity* hit;
        float dist;
        float angle;
        CVector fwd;
        CVector d;
        angle = RandRange_54a(0.0f, 6.2831855f);
        float r2 = (float)(rand() / 32767.0);
        dist = (float)(r2 * 25.0 + 35.0);
        p.x = sinf(angle) * dist;
        p.y = cosf(angle) * dist;
        p.z = 10.0f;
        float* c = gCamMatrix_54a2 ? gCamMatrix_54a2 + 12 : gCamPos_54a2;
        p.x = c[0] + p.x;
        p.y = c[1] + p.y;
        p.z = (float)(c[2] + 10.0);
        p.z = GroundZ(p.x, p.y, p.z, &found, &hit);
        c = gCamMatrix_54a2 ? gCamMatrix_54a2 + 12 : gCamPos_54a2;
        float ty = p.y - c[1];
        float tz = p.z - c[2];
        d.x = p.x - c[0];
        d.y = ty;
        d.z = tz;
        d.Normalise();
        if (gCamMatrix_54a2) {
            fwd = *(CVector*)&gCamMatrix_54a2[4];
        } else {
            fwd.x = -sinf(gCamHeading_54a2);
            fwd.y = cosf(gCamHeading_54a2);
            fwd.z = 0.0f;
        }
        if (hit && hit->m_flagBits.bit16 && found && p.z > 0.5f) {
            float dot = fwd.x * d.x + fwd.y * d.y + fwd.z * d.z;
            if (!(dot > 0.2) && rand() >= 0x3fff)
                ((CFireMgrF2_54a*)this)->StartFire(p, RandomFloat(0.5f, 2.5f), 1, 0, 30000, 5, 1);
            else {
                CFxSystem* fx = gFxManager.CreateFxSystemByName("riot_smoke", &p, 0, 1);
                if (fx)
                    fx->PlayAndKill();
            }
        }
    }
    char used[60];
    int remaining = 0;
    CUnk_549a70* r = records;
    memset(used, 0, 60);
    {
        int k = 60;
        do {
            if (r->flags & 1)
                remaining++;
            r++;
        } while (--k);
    }
    if (remaining <= 0)
        return;
    do {
        float best = -1.0f;
        int bi = -1;
        for (int i = 0; i < 60; i += 6) {
            if (!used[i] && (records[i].flags & 1) && records[i].field_1c > best) {
                best = records[i].field_1c;
                bi = i;
            }
            if (!used[i + 1] && (records[i + 1].flags & 1) && records[i + 1].field_1c > best) {
                best = records[i + 1].field_1c;
                bi = i + 1;
            }
            if (!used[i + 2] && (records[i + 2].flags & 1) && records[i + 2].field_1c > best) {
                best = records[i + 2].field_1c;
                bi = i + 2;
            }
            if (!used[i + 3] && (records[i + 3].flags & 1) && records[i + 3].field_1c > best) {
                bi = i + 3;
                best = records[i + 3].field_1c;
            }
            if (!used[i + 4] && (records[i + 4].flags & 1) && records[i + 4].field_1c > best) {
                bi = i + 4;
                best = records[i + 4].field_1c;
            }
            if (!used[i + 5] && (records[i + 5].flags & 1) && records[i + 5].field_1c > best) {
                bi = i + 5;
                best = records[i + 5].field_1c;
            }
        }
        float sum = 0.0f;
        int cnt = 0;
        for (int i = 0; i < 60; i++) {
            if (!used[i] && (records[i].flags & 1)) {
                CVector* bp = &records[bi].pos;
                CVector diff; // z not set (only x, y are used)
                diff.x = records[i].pos.x - bp->x;
                diff.y = records[i].pos.y - bp->y;
                float len = sqrtf(diff.x * diff.x + diff.y * diff.y);
                if (len < 6.0f) {
                    sum = records[i].field_1c + sum;
                    float cl = (float)ceil(records[i].field_1c);
                    cnt += (int)cl;
                    remaining--;
                    used[i] = 1;
                }
            }
        }
        if (sum > 4.0f && cnt != 0) {
            float size = 7.0 < sum - 6.0 + 3.0 ? 7.0 : sum - 6.0 + 3.0;
            float f = (float)(rand() / 32767.0);
            CUnk_549a70* rec = &records[bi];
            CVector sp = rec->pos;
            f = (float)(f * 0.3999999761581421 + 0.6000000238418579);
            sp.z = (float)(sp.z + 5.0);
            StoreStaticShadow(rec, 2, gTex, &sp, (float)(size * 1.2000000476837158), 0.0f, 0.0f, (float)(-size * 1.2000000476837158), 0,
                              (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                              (unsigned char)(g_93f816_54a * f), 10.0f, 1.0f, 40.0f, 0, 0.0f);
            if (sum > 6.0f) {
                f = (float)(f * 0.800000011920929);
                CVector cp = rec->pos;
                cp.z = (float)(cp.z + 2.5999999046325684);
                float* c = gCamMatrix_54a2 ? gCamMatrix_54a2 + 12 : gCamPos_54a2;
                float ty2 = c[1] - cp.y;
                float tz2 = c[2] - cp.z;
                CVector d;
                d.x = c[0] - cp.x;
                d.y = ty2;
                d.z = tz2;
                d.Normalise();
                CVector t = {(float)(d.x * 3.5), (float)(d.y * 3.5), (float)(d.z * 3.5)};
                cp.x = t.x + cp.x;
                cp.y = t.y + cp.y;
                cp.z = t.z + cp.z;
                float csz = (float)(size * 0.5);
                RegisterCorona((unsigned)(uintptr_t)rec, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 2, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
                cp.z = (float)(cp.z + 2.0);
                RegisterCorona((unsigned)(uintptr_t)rec + 1, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
                CVector rt = gCamMatrix_bfcdbc;
                cp.z = (float)(cp.z - 2.0);
                rt.z = 0.0f;
                rt.Normalise();
                CVector t2 = {(float)(rt.x * 2.0), (float)(rt.y * 2.0), (float)(rt.z * 2.0)};
                cp.x = t2.x + cp.x;
                cp.y = t2.y + cp.y;
                cp.z = t2.z + cp.z;
                RegisterCorona((unsigned)(uintptr_t)rec + 2, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
                CVector t3 = {(float)(rt.x * 4.0), (float)(rt.y * 4.0), (float)(rt.z * 4.0)};
                cp.x = cp.x - t3.x;
                cp.y = cp.y - t3.y;
                cp.z = cp.z - t3.z;
                RegisterCorona((unsigned)(uintptr_t)rec + 3, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
            }
        }
    } while (remaining > 0);
}

extern float g_ccef24_5d7; // 0xccef24
// 0x54b850
void Func_54b850(float value) { g_ccef24_5d7 = value; }

// 0x54b8c0
bool Func_54b8c0() {
    Func_7785f0();
    Func_548680();
    Func_406c40(5);
    Func_552b60();
    return true;
}

int RwMatrixDestroy(void* matrix);                      // 0x827260
void FreeLoadingSprites_54b(int unused);                // 0x59c820
void FreeHudSprites_54b();                              // 0x5948b0
void FreeFontSprites_54b(bool buttonsOnly);             // 0x7360e0
void Func_73e840();                                     // 0x73e840
void Func_761270();                                     // 0x761270
void* RemoveWorldLights_54b(void* world);               // 0x7625a0
void FreeRenderBuffers_54b();                           // 0x767620
void* RemoveWorldCamera_54b(void* world, void* camera); // 0x785740
int DestroyWorld_54b(void* world);                      // 0x783e00
void Func_763e50(void* camera);                         // 0x763e50
void FreeD3dPools_54b();                                // 0x764b60
void Func_740260();                                     // 0x740260
extern void* gTmpMatrixA;                               // 0xbffbf0
extern void* gTmpMatrixB;                               // 0xbffbf4
extern void* gWorld;                                    // 0xca3da4
struct CPlayerRenderState_54b {
    void DestroyTexture(); // 0x561830
    char data[0x190];
};
extern CPlayerRenderState_54b gPlayers[2]; // 0xc100d0

// 0x54b8e0
void Func_54b8e0() {
    RwMatrixDestroy(gTmpMatrixA);
    RwMatrixDestroy(gTmpMatrixB);
    FreeLoadingSprites_54b(0);
    FreeHudSprites_54b();
    FreeFontSprites_54b(false);
    for (int i = 0; i < 2; ++i)
        gPlayers[i].DestroyTexture();
    Func_73e840();
    Func_761270();
    RemoveWorldLights_54b(gWorld);
    FreeRenderBuffers_54b();
    RemoveWorldCamera_54b(gWorld, gRwCamera);
    DestroyWorld_54b(gWorld);
    Func_763e50(gRwCamera);
    gWorld = 0;
    gRwCamera = 0;
    FreeD3dPools_54b();
    Func_740260();
}

struct CPathShutdown_54b {
    void UnloadAll(); // 0x4544d0
};
extern CPathShutdown_54b gPathsForShutdown; // 0x9e6a90
void FreeSharedCollision();                 // 0x41c650
void FreeTextureDictionaryPool();           // 0x766640
void FreePedStats();                        // 0x6251f0
extern CText gText;                         // 0x949960
void CloseStreamChannels();                 // 0x4063f0

// 0x54b990
void Func_54b990() {
    gPathsForShutdown.UnloadAll();
    FreeSharedCollision();
    FreeTextureDictionaryPool();
    FreePedStats();
    gText.Unload(false);
    CloseStreamChannels();
}

extern unsigned gCrcTable[256]; // 0x93f8c0: CRC-32 table

extern char g_c33a1d; // 0xc33a1d
extern char g_c3396b; // 0xc3396b

// Sets 0xc3396b unless 0xc33a1d or 0xc33994 (called from the window procedure).
// 0x54b9c0
void Func_54b9c0() {
    if (!g_c33a1d && !g_c33994)
        g_c3396b = 1;
}

char* Func_560ee0_54c(int player);                                   // 0x560ee0
void Func_7646e0(int n);                                             // 0x7646e0
void Func_764920(int n);                                             // 0x764920
void Func_5dd000(const char* dat);                                   // 0x5dd000
void Func_5cd7d0();                                                  // 0x5cd7d0
void LoadLevel_5d3d30(const char* dat);                              // 0x5d3d30: IDE / IPL / ... list file
void EndColAccelCache();                                             // 0x5cd110
void Func_5d75c0(const char* dat);                                   // 0x5d75c0
void Func_7587d0();                                                  // 0x7587d0
void LoadingScreen_5d7(const char* a, const char* b, const char* c); // 0x54e240
void Func_469dd0();                                                  // 0x469dd0
void ProcessScripts();                                               // 0x46ef30
extern CCamera gCamera_54b9e0;                                       // 0xbfc448
void Func_5d7830(const char* dat);                                   // 0x5d7830
// new game: loads the level list (DEFAULT.DAT, then dat) and starts the scripts
// 0x54b9e0
bool Func_54b9e0(const char* dat) {
    Func_5dd000(dat);
    Func_5cd7d0();
    LoadLevel_5d3d30("DATA\\DEFAULT.DAT");
    LoadLevel_5d3d30(dat);
    EndColAccelCache();
    Func_5d75c0(dat);
    Func_7587d0();
    LoadingScreen_5d7("Loading the Game", "Start script", 0);
    Func_469dd0();
    ProcessScripts();
    gCamera_54b9e0.Func_5397c0();
    Func_5d7830(dat);
    return true;
}

extern int gCurrArea; // 0xbffbe4
// ---- game process (placeholders for the subsystems it updates, by address)
unsigned TimerRead_54b();      // 0x57a890
unsigned TimerFreq_54b();      // 0x57a840
void Func_552d70();            // 0x552d70
void Func_7569a0();            // 0x7569a0
void Sprite2dInitPerFrame();   // 0x756aa0
void Func_737110();            // 0x737110
extern CMenu gMenu_c33938_54b; // 0xc33938
struct CTimer_54b {
    void Func_54d1a0();
    void Func_54d210();
}; // 0x54d1a0, 0x54d210 (the 0xbffc28 timing object)
extern CTimer_54b gTimer_bffc28_54b; // 0xbffc28
void Update();                       // 0x40f870
void Func_4dfe90();                  // 0x4dfe90
extern char g_bd6f3e;                // 0xbd6f3e
extern char g_c0fd39_54b;            // 0xc0fd39
extern char g_c0fd3a_54b;            // 0xc0fd3a
void Func_586900();                  // 0x586900
void Func_6391f0();                  // 0x6391f0
struct CVector_54b {
    float x, y, z;
};
extern char* gCameraMatrix_bfc45c_54b;          // 0xbfc45c (the camera's matrix, pos at +0x30)
extern CVector_54b gCameraPlacement_bfc44c_54b; // 0xbfc44c
extern int g_d0d108;                            // 0xd0d108
void DoCheats();                                // 0x43bf50
void Func_53b020();                             // 0x53b020
void Func_75df20();                             // 0x75df20
void ProcessScripts();                          // 0x46ef30
void Func_410780();                             // 0x410780
struct CObj_9e6a90_54b {
    void Func_454630(int a); // 0x454630
};
extern CObj_9e6a90_54b gObj_9e6a90_54b; // 0x9e6a90
void Func_705b80();                     // 0x705b80
void Func_6fc2b0();                     // 0x6fc2b0
void Func_440380();                     // 0x440380
void Func_74c970();                     // 0x74c970
void Func_738ba0();                     // 0x738ba0
void Func_57b460();                     // 0x57b460
void Func_549960();                     // 0x549960
void Func_4a0890();                     // 0x4a0890
void Func_6345c0(int a);                // 0x6345c0
void Func_76d670();                     // 0x76d670
extern char g_bd6f3d;                   // 0xbd6f3d
void Process();                         // 0x6f5240
void Func_6f52e0();                     // 0x6f52e0
extern char g_abaa48;                   // 0xabaa48
void Func_72b400();                     // 0x72b400
void Func_735bc0();                     // 0x735bc0
void Func_75c8c0();                     // 0x75c8c0
void Func_57adb0();                     // 0x57adb0
void Func_464da0();                     // 0x464da0
void Func_581770();                     // 0x581770
extern char gFlag_c0fd7d;               // 0xc0fd7d
void UpdatePickups();                   // 0x45d540
void Func_4256d0();                     // 0x4256d0
void Func_450010();                     // 0x450010
void Func_443960();                     // 0x443960
void Func_4a2820();                     // 0x4a2820
void Func_72a630();                     // 0x72a630
void Func_753180();                     // 0x753180
void Func_56f490();                     // 0x56f490
void Func_743ac0();                     // 0x743ac0
void Func_57a530();                     // 0x57a530
void Func_62e5a0();                     // 0x62e5a0
extern unsigned char g_c97fb4;          // 0xc97fb4
struct CObj_c97e88_54b {
    void Func_621ff0(); // 0x621ff0
};
extern CObj_c97e88_54b g_c97e88;             // 0xc97e88
bool Func_460aa0();                          // 0x460aa0
extern CCamera gCamera_54b;                  // 0xbfc448
void Func_7609e0();                          // 0x7609e0
void Func_445920();                          // 0x445920
void Func_449510();                          // 0x449510
void Func_43ec60();                          // 0x43ec60
void Func_43d720();                          // 0x43d720
void Func_41cad0();                          // 0x41cad0
void Func_731140();                          // 0x731140
void Func_72f7f0();                          // 0x72f7f0
void Func_74c2a0();                          // 0x74c2a0
void Func_5f8f00(CVector_54b* pos);          // 0x5f8f00
void Func_5f3b40();                          // 0x5f3b40
extern int gTimeCycleIndex;                  // 0xc0d064
extern float gTc[];                          // 0xc0d1a8
extern float gTc_c0d168[];                   // 0xc0d168
void SetNormalisedDir(CVector_54b* v);       // 0x759800
void UpdateStencilShadows(CVector_54b* pos); // 0x75ad60
void GenerateRandomCars();                   // 0x4366a0
void Func_467280();                          // 0x467280
void Func_42eb80();                          // 0x42eb80
void Func_4344a0();                          // 0x4344a0
extern float gTimeStep;                      // 0xc0fd50
extern int g_bfcd9c_54b;                     // 0xbfcd9c
struct CObj_b125e0_54b {
    void Func_4a4be0(int a, float t); // 0x4a4be0
};
extern CObj_b125e0_54b gObj_b125e0_54b; // 0xb125e0
struct CObj_c41308_54b {
    void Func_5b5130(float t); // 0x5b5130
};
extern CObj_c41308_54b gObj_c41308_54b; // 0xc41308
struct CObj_c3c788_54b {
    void Func_5aef60(); // 0x5aef60
};
extern CObj_c3c788_54b gInteriorMgr; // 0xc3c788
struct CObj_c44d20_54b {
    void Func_5ba320(); // 0x5ba320
};
extern CObj_c44d20_54b g_c44d20; // 0xc44d20
struct CObj_cba5c8_54b {
    void Func_71f760(float t); // 0x71f760
};
extern CObj_cba5c8_54b g_cba5c8; // 0xcba5c8
void UpdateWater();              // 0x725bc0
static CVector_54b* CameraPos_54b() {
    return gCameraMatrix_bfc45c_54b ? (CVector_54b*)(gCameraMatrix_bfc45c_54b + 0x30) : &gCameraPlacement_bfc44c_54b;
}
static unsigned Ms_54b() { return TimerRead_54b() / TimerFreq_54b(); }
// One game step: input, the front end, then (unless paused) every world system in a fixed order;
// the streaming update gets 1 when the earlier work took under 4 ms
// 0x54bc50
void Func_54bc50() {
    Func_552d70();
    gTimer_bffc28_54b.Func_54d1a0();
    unsigned t0 = Ms_54b();
    Update();
    unsigned dt = Ms_54b() - t0;
    Func_4dfe90();
    if (!g_bd6f3e && !g_c0fd39_54b)
        gMenu_c33938_54b.Func_58f1f0();
    Func_586900();
    Func_6391f0();
    CVector_54b* cp = CameraPos_54b();
    CAudioZones::Update(false, cp->x, cp->y, cp->z);
    g_d0d108 = 0;
    if (!g_c0fd3a_54b && !g_c0fd39_54b) {
        Func_7569a0();
        Sprite2dInitPerFrame();
        Func_737110();
        DoCheats();
        Func_53b020();
        Func_75df20();
        ProcessScripts();
        Func_410780();
        gObj_9e6a90_54b.Func_454630(0);
        Func_705b80();
        Func_6fc2b0();
        Func_440380();
        Func_74c970();
        Func_738ba0();
        Func_57b460();
        Func_549960();
        Func_4a0890();
        g_bff250.Func_54ac90();
        if (dt < 4) {
            unsigned t1 = Ms_54b();
            Func_6345c0(1);
            dt = Ms_54b() - t1;
        } else
            Func_6345c0(0);
        Func_76d670();
        if (!g_bd6f3d)
            Process();
        if (g_abaa48 != 1)
            Func_6f52e0();
        Func_72b400();
        Func_735bc0();
        Func_75c8c0();
        Func_57adb0();
        Func_464da0();
        Func_581770();
        gTimer_bffc28_54b.Func_54d210();
        if (!gFlag_c0fd7d) {
            UpdatePickups();
            Func_4256d0();
            Func_450010();
            Func_443960();
            Func_4a2820();
            Func_72a630();
            Func_753180();
            Func_56f490();
        }
        Func_743ac0();
        Func_57a530();
        Func_62e5a0();
        if (g_c97fb4 & 1)
            g_c97e88.Func_621ff0();
        if (Func_460aa0())
            gCamera_54b.Func_5397c0();
        else
            gCamera_54b.Func_517d00();
        Func_7609e0();
        if (g_abaa48 != 1) {
            Func_445920();
            Func_449510();
        }
        Func_43ec60();
        Func_43d720();
        Func_41cad0();
        Func_731140();
        Func_72f7f0();
        Func_74c2a0();
        Func_5f8f00(CameraPos_54b());
        Func_5f3b40();
        CVector_54b v;
        v.x = (float)(gTc[gTimeCycleIndex] * 2.0);
        v.y = (float)(2.0 * gTc_c0d168[gTimeCycleIndex]);
        v.z = -1.5f;
        SetNormalisedDir(&v);
        UpdateStencilShadows(CameraPos_54b());
        if (g_abaa48 != 1) {
            if (dt < 4)
                GenerateRandomCars();
            Func_467280();
            Func_42eb80();
            Func_4344a0();
        }
        gObj_b125e0_54b.Func_4a4be0(g_bfcd9c_54b, (float)(gTimeStep / 50.0));
        gObj_c41308_54b.Func_5b5130(gTimeStep);
        gInteriorMgr.Func_5aef60();
        g_c44d20.Func_5ba320();
        g_cba5c8.Func_71f760((float)(gTimeStep / 50.0));
    }
    UpdateWater();
}

// 0x54c250
bool Func_54c250() { return gCurrArea == 0; }

// 0x54c260
bool Func_54c260() {
    return gCurrArea == 0 || gCurrArea == 5;
}

// 0x54c2f0
void Func_54c2f0(int unused, bool flush) {
    if (Func_560ee0_54c(0) && flush) {
        Func_7646e0(100);
        Func_764920(200);
    }
}

extern char g_bfe9b0[];    // 0xbfe9b0
extern float g_93f8b4_54c; // 0x93f8b4
extern float g_93f8b8_54c; // 0x93f8b8
extern int g_9141a8;       // 0x9141a8
extern int g_945cb8;       // 0x945cb8
// x clamped to [-25, 25], then wrapped into [-pi, pi)
// 0x54c670
void Func_54c670(int) {
    Func_7646e0(100);
    Func_764920(200);
}

// 0x54ca40
float LimitAngle(float x) {
    if (x < -25.0)
        x = -25.0f;
    if (x > 25.0)
        x = 25.0f;
    while (x >= 3.1415927f)
        x -= 2 * 3.1415927f;
    while (x < -3.1415927f)
        x += 2 * 3.1415927f;
    return x;
}

// the angle (0..2pi) of the direction (x, y)
// the heading from (x1, y1) to (x2, y2) (re3: CGeneral::GetRadianAngleBetweenPoints)
// 0x54cae0
float GetRadianAngleBetweenPoints_54cae0(float x1, float y1, float x2, float y2) {
    float x = x2 - x1;
    float y = y2 - y1;
    if (y == 0.0f)
        y = 0.0001f;
    if (x > 0.0f) {
        if (y > 0.0f)
            return (float)(1.5707963705062866 + (1.5707963705062866 - atanf(x / y)));
        return (float)(1.5707963705062866 - (atanf(x / y) + 1.5707963705062866));
    }
    if (y > 0.0f)
        return (float)(-1.5707963705062866 - (atanf(x / y) + 1.5707963705062866));
    return (float)((1.5707963705062866 - atanf(x / y)) - 1.5707963705062866);
}

// 0x54cbd0
float GetATanOfXY(float x, float y) {
    if (x == 0.0f && y == 0.0f)
        return 0.0f;

    // The original uses double constants rounded to float precision.
    const double halfPi = 1.5707963267948966f;
    const double pi = 3.1415926535897932f;
    const double threeHalfPi = 4.71238898038469f;
    const double twoPi = 6.283185307179586f;

    float ax = x < 0.0f ? -x : x;
    float ay = y < 0.0f ? -y : y;
    if (ax < ay) {
        if (y > 0.0f) {
            if (x > 0.0f)
                return (float)(halfPi - atanf(x / y));
            return (float)(halfPi + atanf(-x / y));
        }
        if (x > 0.0f)
            return (float)(threeHalfPi + atanf(x / -y));
        return (float)(threeHalfPi - atanf(x / y));
    }
    if (y > 0.0f) {
        if (x > 0.0f)
            return atanf(y / x);
        return (float)(pi - atanf(y / -x));
    }
    if (x > 0.0f)
        return (float)(twoPi - atanf(-y / x));
    return (float)(pi + atanf(y / x));
}

// optional gta3.ini in the game folder: two scale factors
// the node heading (0..7, 45 degree steps from north) of the direction (x, y) (re3:
// CGeneral::GetNodeHeadingFromVector)
// 0x54cd90
unsigned char GetNodeHeadingFromVector_54cd90(float x, float y) {
    float a = GetRadianAngleBetweenPoints_54cae0(x, y, 0.0f, 0.0f);
    if (a < 0.0f)
        a = (float)(a + 6.2831854820251465);
    a = (float)(6.2831854820251465 - a + 0.39269909262657166);
    if (a >= 6.2831854820251465)
        a = (float)(a - 6.2831854820251465);
    return (unsigned char)(short)floor((float)(a / 6.2831854820251465 * 8.0));
}

// the real roots of a x^2 + b x + c (false if none)
// 0x54ce50
bool SolveQuadratic(float a, float b, float c, float* x1, float* x2) {
    float d = (float)(b * b - a * 4.0 * c);
    if (d < 0.0f)
        return false;
    float s = sqrtf(d);
    *x2 = (float)((s - b) * 0.5 / a);
    *x1 = (float)(0.5 * (-b - s) / a);
    return true;
}

// 0x54cf20
void Func_54cf20() {
    SetWorkDir("");
    FILE* f = FileOpen("gta3.ini", "r");
    if (f) {
        FileReadLine(f, g_bfe9b0, 200);
        sscanf(g_bfe9b0, "%f", &g_93f8b4_54c);
        if (0.5 > g_93f8b4_54c) g_93f8b4_54c = 0.5f;
        if (3.0 < g_93f8b4_54c) g_93f8b4_54c = 3.0f;
        FileReadLine(f, g_bfe9b0, 200);
        sscanf(g_bfe9b0, "%f", &g_93f8b8_54c);
        if (0.5 > g_93f8b8_54c) g_93f8b8_54c = 0.5f;
        if (3.0 < g_93f8b8_54c) g_93f8b8_54c = 3.0f;
        FileClose(f);
    }
    g_945cb8 = 0x19;
    g_9141a8 = 0xc;
}

// 0x54d030
unsigned HashBytesWithLength(const char* text, int length) {
    unsigned key = ~0u;
    for (; length > 0; ++text, --length)
        key = (key >> 8) ^ gCrcTable[((unsigned char)*text ^ key) & 0xff];
    return key;
}

// CRC-32 of a string as it is (initial ~0, no final xor); 0x54d090 is the case-insensitive one
// 0x54d060
unsigned GetUppercaseKey(const char* str) {
    unsigned h = 0xffffffff;
    for (; *str; str++)
        h = (h >> 8) ^ gCrcTable[((unsigned char)*str ^ h) & 0xff];
    return h;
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

int Func_57a890();   // 0x57a890 (a time stamp)
extern int g_c0fd74; // 0xc0fd74
// placeholder: the object at 0xbffc28 (timing brackets: start times +0x2c[4], sums +0x3c[4])
class CUnk_bffc28 {
public:
    CUnk_bffc28(); // 0x54d100
    ~CUnk_bffc28() {}
    void Func_54d1a0();      // 0x54d1a0
    void Func_54d1c0(int i); // 0x54d1c0
    void Func_54d1e0(int i); // 0x54d1e0
    void Func_54d210();      // 0x54d210 per-second averages and the load level +0x14
    int field_0;             // +0x0
    int field_4;             // +0x4
    int field_8;             // +0x8 forces the load level (+0x14 = +0x18)
    int field_c;             // +0xc
    int field_10;            // +0x10
    int field_14;            // +0x14
    int field_18;            // +0x18
    unsigned char field_1c;  // +0x1c
    char pad_1d[3];
    int field_20;       // +0x20
    int field_24;       // +0x24
    int field_28;       // +0x28
    int field_2c[4];    // +0x2c
    int field_3c[4];    // +0x3c
    int field_4c[4];    // +0x4c
    float field_5c[4];  // +0x5c
    float field_6c;     // +0x6c
    float field_70;     // +0x70
    float field_74;     // +0x74
    float field_78;     // +0x78
    float field_7c[4];  // +0x7c load / threshold
    float field_8c[4];  // +0x8c
    int field_9c[4][8]; // +0x9c
};
extern unsigned gCrcTable[256]; // 0x93f8c0 crc table
// the key extended by the characters of s
// 0x54d0d0
unsigned AppendKey(unsigned key, const char* s) {
    for (; *s; s++) {
        unsigned c = (unsigned char)*s;
        key = (key >> 8) ^ gCrcTable[(c ^ key) & 0xff];
    }
    return key;
}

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
        field_4c[i] = 0;
        field_8c[i] = 0.0f;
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

char* FindPlayerPed_54d(int i);   // 0x560ee0
unsigned TimerFreq_54d();         // 0x57a840
extern unsigned gTime_c0fd74_54d; // 0xc0fd74
// Once a second: averages of the four counters (+0x3c: three timing brackets and the player's
// speed * 50), an 8-entry history, peaks (+0x4c), and the load level +0x14 (0..2) from the
// ratios to the limits +0x6c (above 2/3: 2, above 1/3: 1)
// 0x54d210
void CUnk_bffc28::Func_54d210() {
    char* ped = FindPlayerPed_54d(-1);
    if (ped) {
        float* v = (float*)(ped + 0x44);
        if (*(unsigned*)(ped + 0x46c) & 0x100) {
            char* veh = *(char**)(ped + 0x58c);
            if (veh)
                v = (float*)(veh + 0x44);
        }
        float x = v[0] * 50.0f, y = v[1] * 50.0f, z = v[2] * 50.0f;
        field_3c[3] = (int)(float)sqrt(y * y + x * x + z * z);
    }
    for (int i = 0; i < 4; i++) {
        if ((unsigned)field_3c[i] > (unsigned)field_4c[i])
            field_4c[i] = field_3c[i];
        field_8c[i] += (float)(unsigned)field_3c[i];
    }
    unsigned dt = gTime_c0fd74_54d - field_20;
    if (dt > 2000) {
        field_24 = 0;
        field_20 = gTime_c0fd74_54d;
        return;
    }
    if (dt < 1000)
        field_24++;
    else {
        field_28 = field_24;
        field_20 = gTime_c0fd74_54d;
        if (field_24 == 0)
            field_24 = 1;
        float inv = 1.0f / (float)(unsigned)field_24;
        for (int i = 0; i < 4; i++)
            field_8c[i] *= inv;
        field_24 = 0;
        for (int i = 0; i < 4; i++) {
            for (int k = 7; k > 0; k--)
                field_9c[i][k] = field_9c[i][k - 1];
            field_9c[i][0] = (int)field_8c[i];
            field_8c[i] = 0.0f;
        }
        field_14 = 0;
        for (int i = 0; i < 4; i++) {
            if (field_4c[i]) {
                float sum = 0.0f;
                for (int k = 0; k < 8; k++)
                    sum = (float)(sum + (double)(float)(unsigned)field_9c[i][k]);
                float avg = (float)(sum * 0.125);
                float m = (float)(unsigned)field_4c[i];
                field_5c[i] = (m > avg) ? avg : m;
            } else
                field_5c[i] = 0.0f;
            float x;
            if (i == 3)
                x = field_5c[3];
            else if (i == 2)
                x = field_5c[2];
            else
                x = (float)(field_5c[i] / (double)TimerFreq_54d());
            float r = x / (&field_6c)[i];
            if (r > 0.66666f) {
                if (field_14 < 2)
                    field_14 = 2;
            } else if (r > 0.33333f) {
                if (field_14 < 1)
                    field_14 = 1;
            }
            field_7c[i] = r;
            field_5c[i] = field_5c[i] / (float)(unsigned)field_4c[i];
        }
    }
    if (field_8)
        field_14 = field_18;
}

// 0x54d6a0
void Func_54d6a0() {
    gFlag_bffed8 = 1;
    gFlag_bffed9 = 0;
    gFlag_bffeda = 0;
}

// 0x54d6c0
void Func_54d6c0() {
    gFlag_bffed8 = 1;
    gFlag_bffeda = 0;
    gFlag_bffed9 = 0;
}

// 0x54d6e0
void Func_54d6e0() {
    gFlag_bffeda = 1;
    gFlag_bffed9 = 0;
    gFlag_bffed8 = 1;
}

// 0x54d700
void Func_54d700() {
    gFlag_bffed9 = 1;
    gFlag_bffeda = 0;
    gFlag_bffed8 = 0;
}

// 0x54d720
bool Func_54d720() { return gFlag_bffed9 ? true : false; }

IDirect3DDevice9* Func_82e5a0(); // 0x82e5a0
extern bool gGammaSaved;         // 0xd1dc29
extern D3DGAMMARAMP gSavedGamma; // 0xd19028
void Func_637440();              // 0x637440

// 0x54dc90
void Func_54dc90() {
    Func_54b8e0();
    if (gGammaSaved) {
        IDirect3DDevice9* device = Func_82e5a0();
        if (device)
            device->SetGammaRamp(0, D3DSGR_CALIBRATE, &gSavedGamma);
        gGammaSaved = false;
    }
    Func_637440();
}

// Plugin attach calls (event 9, RenderWare RwEngineInit..Open time). RenderWare 3.6 functions
// (library code): 0x784590, 0x7fb030, 0x8014b0, 0x7f8e00, 0x8452d0, 0x800150, 0x77d760.
int Func_784590();  // 0x784590
int Func_7fb030();  // 0x7fb030
int Func_8014b0();  // 0x8014b0
int Func_7f8e00();  // 0x7f8e00
int Func_763b80();  // 0x763b80
int Func_7675a0();  // 0x7675a0
int Func_4e0310();  // 0x4e0310
bool Func_765c70(); // 0x765c70
int Func_8452d0();  // 0x8452d0
int Func_800150();  // 0x800150
int Func_5f39c0();  // 0x5f39c0
int Func_5f1880();  // 0x5f1880
int Func_77d760();  // 0x77d760
int Func_5b3be0();  // 0x5b3be0
bool Func_419d00(); // 0x419d00
bool Func_72a160(); // 0x72a160
int Func_763ca0();  // 0x763ca0

void Func_736da0(float a);                             // 0x736da0
float Func_734240();                                   // 0x734240
extern float g_ccef30;                                 // 0xccef30
void Func_766fe0(void* cam);                           // 0x766fe0
void* RwCameraClear(void* cam, void* color, int mode); // 0x822b50 (RenderWare)
void* RwCameraEndUpdate_822990(void* cam);             // 0x822990 (RenderWare)
int RsCameraBeginUpdate(void* cam);                    // 0x6372a0
extern char gLanguage;                                 // 0xc339bc
// 0x54d740
bool Func_54d740() { return gLanguage ? true : false; }

// 0x54d750
bool BloodOn() { return true; }

// 0x54d790
bool Func_54d790() { return true; }

// 0x54d7a0
bool Func_54d7a0() { return gFlag_bffed8 ? true : false; }

// 0x54d7b0
bool Func_54d7b0() { return gFlag_bffed8 ? true : false; }

// 0x54d7c0
char Func_54d7c0() { return (char)(gFlag_bffed8 ? true : false); }

// 0x54d7d0
bool Func_54d7d0() { return gFlag_bffed8 ? true : false; }

// 0x54d7e0
bool Func_54d7e0() { return gFlag_bffed8 ? true : false; }

// 0x54d7f0
bool Func_54d7f0() { return gFlag_bffed8 ? true : false; }

void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void Func_637290(void* cam);                                           // 0x637290
void Func_757730(float* rect, void* c0, void* c1, void* c2, void* c3); // 0x757730: draw a filled rect
extern int gField_ca3db0_54d;                                          // 0xca3db0
extern int gScreenH;                                                   // 0xca3db4
// begins a frame cleared to (r, g, b) and, with alpha, covered by a rectangle of (r2, g2, b2, a)
// 0x54da10
bool Func_54da10(char r, char g, char b, char r2, char g2, char b2, short a) {
    Func_734240();
    Func_736da0(g_flt_8a32dc);
    unsigned char clear[4] = {(unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a};
    unsigned char fill[4] = {(unsigned char)r2, (unsigned char)g2, (unsigned char)b2, (unsigned char)a};
    float aspect = g_ccef30;
    float t = (float)(gFov * 0.008726646192371845);
    CameraSize(gRwCamera, 0, (float)tan(t), aspect);
    Func_766fe0(gRwCamera);
    RwCameraClear(gRwCamera, clear, 2);
    if (!RsCameraBeginUpdate(gRwCamera))
        return false;
    Sprite2dInitPerFrame();
    if (a) {
        float rect[4];
        rect[0] = 0.0f;
        rect[3] = 0.0f;
        rect[2] = (float)gField_ca3db0_54d;
        rect[1] = (float)gScreenH;
        Func_757730(rect, fill, fill, clear, clear);
    }
    return true;
}

void Func_7612a0();         // 0x7612a0
extern CCamera gViewMatrix; // 0xbfce4c
void RenderSkyBackdrop();   // 0x72c930
extern char g_bfff40[4];    // 0xbfff40
// begins the 3d frame (the colours are unused): view window from the fov, cleared to 0xbfff40
// 0x54db10
bool Func_54db10(unsigned short, unsigned short, unsigned short, unsigned short, unsigned short, unsigned short, short) {
    float t = (float)(gFov * 0.008726646192371845);
    Func_734240();
    CameraSize(gRwCamera, 0, (float)tan(t), g_ccef30);
    Func_766fe0(gRwCamera);
    RwCameraClear(gRwCamera, g_bfff40, 6);
    if (!RsCameraBeginUpdate(gRwCamera))
        return false;
    Func_7612a0();
    gViewMatrix.Func_5b1db0();
    RenderSkyBackdrop();
    return true;
}

// 0x54dbc0
void Func_54dbc0() {
    Func_541b70();
    Func_761290();
    RwCameraEndUpdate_822990(gRwCamera);
    Func_637290(gRwCamera);
}

// 0x54dbf0
int AttachPlugins() {
    if (!Func_784590())
        return 0;
    if (!Func_7fb030())
        return 0;
    if (!Func_8014b0())
        return 0;
    if (!Func_7f8e00())
        return 0;
    if (!Func_763b80())
        return 0;
    if (!Func_7675a0())
        return 0;
    if (!Func_4e0310())
        return 0;
    if (!Func_765c70())
        return 0;
    if (!Func_8452d0())
        return 0;
    if (!Func_800150())
        return 0;
    if (!Func_5f39c0())
        return 0;
    if (!Func_5f1880())
        return 0;
    Func_77d760();
    if (!Func_5b3be0())
        return 0;
    if (!Func_419d00())
        return 0;
    if (!Func_72a160())
        return 0;
    return Func_763ca0() != 0;
}

float Func_734240();         // 0x734240
void StreamingEnableTimer(); // 0x57a920
void Func_7569a0();          // 0x7569a0
void Sprite2dInitPerFrame(); // 0x756aa0
void Func_737110();          // 0x737110
void Func_552d70();          // 0x552d70
struct CClass_c33938 {
    void Func_58f1f0();                              // 0x58f1f0
    void Func_5900c0();                              // 0x5900c0
    void Func_58cfd0(const char* key, int a, int b); // 0x58cfd0
};
extern CClass_c33938 gObj_c33938;                      // 0xc33938: front-end menu manager
extern CAudioEngine gAudioEngine_93c998;               // 0x93c998
void Func_766fe0(void* cam);                           // 0x766fe0
void* RwCameraClear(void* cam, void* color, int mode); // 0x822b50 (RenderWare)
void* RwCameraEndUpdate_822990(void* cam);             // 0x822990 (RenderWare)
int RsCameraBeginUpdate(void* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void Func_7782d0();                                    // 0x7782d0
void Func_54e9a0();                                    // 0x54e9a0
void Func_599b80();                                    // 0x599b80
void Func_6cc9a0(int a);                               // 0x6cc9a0
void FontRender();                                     // 0x737b80
void Func_5c0870();                                    // 0x5c0870
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void Func_637290(void* cam);                           // 0x637290: show raster
extern char g_c3396b;                                  // 0xc3396b
extern int g_ca3dbc;                                   // 0xca3dbc
extern float g_ccef30;                                 // 0xccef30: aspect ratio
extern char g_bfff40[4];                               // 0xbfff40: clear colour
extern char g_cceee0;                                  // 0xcceee0

extern CCamera gCamera_54e;                                      // 0xbfc448
void DrawRect(const CRect& r, const unsigned char* c);           // 0x757690
extern char g_c0fd3a_54e;                                        // 0xc0fd3a
extern char g_c0fd39_54e;                                        // 0xc0fd39
extern unsigned g_c0fd74_54e;                                    // 0xc0fd74: time (ms)
extern char g_ca3c74_54e;                                        // 0xca3c74
extern char g_ca3c75_54e;                                        // 0xca3c75
extern unsigned g_ca3c78_54e;                                    // 0xca3c78
extern unsigned g_946378_54e;                                    // 0x946378: 1750
extern unsigned char g_ccef34[4];                                // 0xccef34: screen fade colour, alpha at +3
extern char g_bfc49d_54e;                                        // 0xbfc49d
extern int g_ca3db0_54e;                                         // 0xca3db0
extern int gScreenH;                                             // 0xca3db4
extern short g_bfff20_54e;                                       // 0xbfff20
extern char g_c33998_54e;                                        // 0xc33998: load a saved game
extern char g_c33995;                                            // 0xc33995
extern CAudioEngine gAudio_93c998_54e9;                          // 0x93c998
void SetLoadingText_59cb00(const char* title, const char* text); // 0x59cb00
void LoadingScreenStep();                                        // 0x59d660
// loading screen: texts (when given) and one step
// 0x54e240
void LoadingScreen_54e240(const char* title, const char* text, const char*) {
    if (title)
        SetLoadingText_59cb00(title, text);
    LoadingScreenStep();
}

typedef int (*RwRenderStateSet_54e)(int state, int value);
extern RwGlobals* gRwEngine_54e; // 0xd23664
#define RS_54E(st, v) (*(RwRenderStateSet_54e*)&gRwEngine_54e->dOpenDevice.fpRenderStateSet)(st, v)
void Func_73f080();             // 0x73f080
void Func_734b80();             // 0x734b80
void RenderSky();               // 0x72bc60
void Func_5f1890();             // 0x5f1890
void Func_569a80();             // 0x569a80
void RenderCoronaReflections(); // 0x730110
void Func_569b30();             // 0x569b30
struct CBreakMgr_54e {
    void Render(char a); // 0x5b53b0
};
extern CBreakMgr_54e gBreakMgr_54e;                 // 0xc41308
void Func_569250();                                 // 0x569250
void RenderWater();                                 // 0x728ae0
void Func_569210();                                 // 0x569210
void UpdateStaticShadows();                         // 0x7476d0
void RenderStaticShadows();                         // 0x747b60
void RenderStoredShadows();                         // 0x74a120
void Func_5f7860();                                 // 0x5f7860
void RenderCloudBottoms();                          // 0x72d710
void RenderRainStreaks();                           // 0x75d610
void RenderSunReflection();                         // 0x7305b0
void RenderStencilShadows();                        // 0x75a140
void* RwCameraEndUpdate_54e(void* cam);             // 0x822990
void* RwCameraSetNearClipPlane(void* cam, float n); // 0x8229e0
void* RwCameraBeginUpdate(void* cam);               // 0x8229a0
extern float gUnderWaterness;                       // 0xd0d07c
extern int gMirrorsOn;                              // 0xce9500
extern char gRenderingMirror;                       // 0xce9504
extern float g_93fd70_54e;                          // 0x93fd70
extern float g_93fd74_54e;                          // 0x93fd74
extern unsigned char gActiveCam;                    // 0xbfc4a1
extern char gCams_bfc5bc[];                         // 0xbfc5bc the camera's cams (0x238 each)
// the 3d scene: the world, then (with the near plane pulled in) the effects drawn close up
// 0x54e2b0
void Func_54e2b0() {
    Func_73f080();
    bool day = gUnderWaterness <= 0.0f;
    RS_54E(1, 0);
    RS_54E(6, 0);
    RS_54E(8, 0);
    RS_54E(0xc, 0);
    if (!gMirrorsOn) {
        Func_734b80();
        RenderSky();
    }
    RS_54E(6, 1);
    RS_54E(8, 1);
    RS_54E(7, 2);
    Func_5f1890();
    Func_569a80();
    RenderCoronaReflections();
    Func_569b30();
    gBreakMgr_54e.Render(0);
    Func_569250();
    if (day) {
        RS_54E(0x14, 1);
        RenderWater();
        RS_54E(0x14, 2);
    }
    Func_569210();
    if (!gRenderingMirror) {
        float k = g_93fd74_54e * g_93fd70_54e;
        float n = *(float*)((char*)gRwCamera + 0x80);
        float v = *(float*)(gCams_bfc5bc + gActiveCam * 0x238 + 0x198);
        float t = v <= 0.0f ? -v : 0.0f;
        float f = *(float*)((char*)gRwCamera + 0x84);
        float d = (f - n) * (float)((0.25 * k - k) * t + k); // rounded to float before + n (0x54e422)
        RwCameraEndUpdate_54e(gRwCamera);
        RwCameraSetNearClipPlane(gRwCamera, d + n);
        RwCameraBeginUpdate(gRwCamera);
        UpdateStaticShadows();
        RenderStaticShadows();
        RenderStoredShadows();
        RwCameraEndUpdate_54e(gRwCamera);
        RwCameraSetNearClipPlane(gRwCamera, n);
        RwCameraBeginUpdate(gRwCamera);
    }
    gBreakMgr_54e.Render(1);
    Func_5f7860();
    RS_54E(0x14, 1);
    if (!gMirrorsOn) {
        RenderCloudBottoms();
        RenderRainStreaks();
        RenderSunReflection();
    }
    if (!day) {
        RS_54E(0x14, 1);
        RenderWater();
        RS_54E(0x14, 2);
    }
    RenderStencilShadows();
}

void RenderBirds();            // 0x72ab60
void RenderSkidmarks();        // 0x74c9f0
void Func_56cdc0();            // 0x56cdc0
void Func_73a930();            // 0x73a930
void Func_7342d0();            // 0x7342d0
void Func_768070();            // 0x768070
void RenderCoronas();          // 0x72f8b0
void Func_75bf50();            // 0x75bf50
void RenderWaterFog();         // 0x721e00
void RenderLowFog();           // 0x72ef20
void RenderVolumetricClouds(); // 0x72e600
void Func_6f8f40();            // 0x6f8f40
void Func_6fc590();            // 0x6fc590
void Func_499910();            // 0x499910
void Func_6f8ff0();            // 0x6f8ff0
void RenderWeaponEffects();    // 0x776040
void Func_7531a0();            // 0x7531a0
void Func_45e5a0();            // 0x45e5a0
void RenderFogEffect_73f370(); // 0x73f370
void Func_569dd0();            // 0x569dd0
void RenderPostEffects();      // 0x743b00
struct CFx_54e {
    void Func_4a4c00(void* cam, bool b); // 0x4a4c00
};
extern CFx_54e gFx_54e;              // 0xb125e0
extern int g_bfcd9c_54e;             // 0xbfcd9c
extern int g_cb9044;                 // 0xcb9044
extern short g_b02d9c;               // 0xb02d9c (a count; word accesses, 0x54e1b1)
extern char g_abaa48;                // 0xabaa48
char* GetPad_54e(int i);             // 0x550530
char* FindPlayerPed_54e(int player); // 0x560ee0
extern int g_93fd60[];               // 0x93fd60
// 0x54e230
int Func_54e230(int index) { return g_93fd60[index]; }

// the effects drawn after the scene
// 0x54e510
void Func_54e510() {
    RenderBirds();
    RenderSkidmarks();
    Func_56cdc0();
    Func_73a930();
    Func_7342d0();
    Func_768070();
    RenderCoronas();
    gFx_54e.Func_4a4c00((void*)g_bfcd9c_54e, false);
    Func_75bf50();
    RenderWaterFog();
    RenderLowFog();
    RenderVolumetricClouds();
    if (g_cb9044 || g_b02d9c) {
        Func_6f8f40();
        Func_6fc590();
        Func_499910();
        Func_6f8ff0();
    }
    RenderWeaponEffects();
    if (g_abaa48 != 1 && !*(short*)(GetPad_54e(0) + 0x10e))
        ((CPed*)FindPlayerPed_54e(-1))->RenderAimedAtPedMarker();
    Func_7531a0();
    Func_45e5a0();
    RenderFogEffect_73f370();
    Func_569dd0();
    RenderPostEffects();
}

void DisplayReplayText();    // 0x460870
void Func_62d150();          // 0x62d150
void RenderPickupTexts();    // 0x4593a0
extern CCamera gCamera_54e5; // 0xbfc448
extern char g_bfc485;        // 0xbfc485
extern char g_c33983;        // 0xc33983
struct CRGBA_54e {
    CRGBA_54e* Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a); // 0x72f340
    unsigned char c[4];
};
void DrawRect(float* rect, CRGBA_54e* c); // 0x757690
extern int gScreenW_ca3db0_54e;           // 0xca3db0
extern int gScreenH;                      // 0xca3db4
void Func_59c440();                       // 0x59c440
void RenderScreenEffects();               // 0x74d9f0
struct COnscreenDisplay_54e {
    void Process(); // 0x4503a0
};
extern COnscreenDisplay_54e gUserDisplay; // 0xc0fd80
void Func_6cc9a0(int a);                  // 0x6cc9a0
void DrawRampageMessages();               // 0x43f700
void PrintGarageMessages();               // 0x44a660
void FontRender();                        // 0x737b80
// the 2d pass: render states, then the bars of the sniper / camera scope modes, the hud and menus
// 0x54e5d0
void Func_54e5d0() {
    RS_54E(6, 0);
    RS_54E(8, 0);
    RS_54E(0xc, 1);
    RS_54E(10, 5);
    RS_54E(0xb, 6);
    RS_54E(0xe, 0);
    RS_54E(0x14, 1);
    DisplayReplayText();
    Func_62d150();
    RenderPickupTexts();
    if (g_bfc485 && !g_c33983)
        gCamera_54e5.DrawBorders_521770();
    char* ped = FindPlayerPed_54e(-1);
    int weapon; // sic: no ped means the original reads an uninitialised local here
    if (ped)
        weapon = *(int*)(ped + 0x5a0 + *(signed char*)(ped + 0x718) * 0x1c);
    short mode = *(short*)(gCams_bfc5bc + gActiveCam * 0x238 + 0xc);
    bool scope = false;
    if (mode == 7 || mode == 0x27 || mode == 8 || mode == 0x28 || mode == 0x2e || mode == 0x2d)
        scope = true;
    if ((weapon == 0x22 || weapon == 0x13) && scope) {
        CRGBA_54e black;
        black.Set(0, 0, 0, 0xff);
        float r[4];
        r[0] = 0.0f;
        r[3] = 0.0f;
        r[2] = (float)gScreenW_ca3db0_54e;
        if (weapon == 0x13) {
            r[1] = (float)((float)(gScreenH / 2) - (float)gScreenH / 448.0 * 180.0);
            DrawRect(r, &black);
            r[0] = 0.0f;
            r[3] = (float)((float)gScreenH / 448.0 * 170.0 + (float)(gScreenH / 2));
        } else {
            r[1] = (float)((float)(gScreenH / 2) - (float)gScreenH / 448.0 * 210.0);
            DrawRect(r, &black);
            r[0] = 0.0f;
            r[3] = (float)((float)gScreenH / 448.0 * 210.0 + (float)(gScreenH / 2));
        }
        r[2] = (float)gScreenW_ca3db0_54e;
        r[1] = (float)gScreenH;
        DrawRect(r, &black);
        r[0] = 0.0f;
        r[3] = 0.0f;
        r[2] = (float)((float)(gScreenW_ca3db0_54e / 2) - (float)gScreenW_ca3db0_54e / 640.0 * 210.0);
        r[1] = (float)gScreenH;
        DrawRect(r, &black);
        r[2] = (float)gScreenW_ca3db0_54e;
        r[0] = (float)((float)gScreenW_ca3db0_54e / 640.0 * 210.0 + (float)(gScreenW_ca3db0_54e / 2));
        r[3] = 0.0f;
        r[1] = (float)gScreenH;
        DrawRect(r, &black);
    }
    AudioEngine.DisplayRadioStationName();
    Func_59c440();
    RenderScreenEffects();
    gUserDisplay.Process();
    Func_6cc9a0(1);
    DrawRampageMessages();
    PrintGarageMessages();
    FontRender();
}

// state 8 of WinMain: initialise the game
// 0x54e920
void Func_54e920() {
    g_bfff20_54e = 0x61;
    Func_54b9e0("DATA\\GTA.DAT");
    gAudio_93c998_54e9.Restart();
    if (g_c33998_54e)
        g_c33995 = 1;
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
            gCamera_54e.Fade(3.0f, 1);
            gCamera_54e.Func_517d00();
            gCamera_54e.Func_517e30();
        } else {
            gCamera_54e.RestoreWithJumpCut(0, 0, 0);
            gCamera_54e.Fade(0.0f, 0);
            gCamera_54e.Func_517d00();
        }
    }
    int a = g_ccef34[3];
    if (!a)
        return;
    unsigned char c[4];
    if (g_bfc49d_54e)
        *(int*)c = 0;
    else if (!a)
        *(int*)c = 0;
    else {
        c[0] = (unsigned char)((int)(g_ccef34[0] * a) / (int)a);
        c[1] = (unsigned char)((int)(g_ccef34[1] * a) / (int)a);
        c[2] = (unsigned char)((int)(g_ccef34[2] * a) / (int)a);
        c[3] = (unsigned char)a;
    }
    CRect r;
    r.left = -5.0f;
    r.right = (float)(g_ca3db0_54e + 5);
    r.bottom = -5.0f;
    r.top = (float)(gScreenH + 5);
    DrawRect(r, c);
}

// Front-end frame (dispatcher event 0x1b): update the menu, then draw it.
// 0x54eaf0
void Func_54eaf0() {
    Func_734240();
    StreamingEnableTimer();
    Func_7569a0();
    Sprite2dInitPerFrame();
    Func_737110();
    Func_552d70();
    if (g_c3396b)
        g_c33994 = 1;
    gObj_c33938.Func_58f1f0();
    if (g_ca3dbc)
        return;
    gAudioEngine_93c998.Service();
    float a = gFov * 0.008726646192371845;
    float t = (float)tan(a);
    CameraSize(gRwCamera, 0, t, g_ccef30);
    Func_766fe0(gRwCamera);
    RwCameraClear(gRwCamera, g_bfff40, 2);
    if (!RsCameraBeginUpdate(gRwCamera))
        return;
    Func_7612a0();
    if (g_c33994)
        gObj_c33938.Func_5900c0();
    Func_7782d0();
    Func_54e9a0();
    Func_599b80();
    Func_6cc9a0(0);
    FontRender();
    if (g_cceee0 && !g_c33994)
        Func_5c0870();
    FontRender();
    Func_541b70();
    Func_761290();
    RwCameraEndUpdate_822990(gRwCamera);
    Func_637290(gRwCamera);
}

unsigned TimerRead_54ec();            // 0x57a890
unsigned TimerFreq_54ec();            // 0x57a840
extern unsigned g_bfff48_54ec;        // 0xbfff48 last frame time
extern unsigned g_93fd78_54ec;        // 0x93fd78 minimum frame time
extern int gNumPointLights;           // 0xcda008
void Func_54bc50();                   // 0x54bc50
void SetLightsFromTimeCycle(void* a); // 0x762380 (lights from the time cycle; the argument is unused)
extern void* gWorld;                  // 0xca3da4
extern CCamera gCamera_54ec;          // 0xbfc448
struct CVector2_54ec {
    float x, y;
};
void Func_6372f0(CVector2_54ec* v); // 0x6372f0
void Func_56b890();                 // 0x56b890 (the game-world update)
void Func_569980();                 // 0x569980
void Func_57c620();                 // 0x57c620
struct CObj_cdb260_54ec {
    void Func_7461d0(); // 0x7461d0
};
extern CObj_cdb260_54ec gRealTimeShadows; // 0xcdb260
void RenderMirror();                      // 0x7538c0
extern char gLightningFlash;              // 0xd0d001
extern unsigned short gSkyTop_c0f6c4[3];  // 0xc0f6c4 (rgb)
extern unsigned short gSkyBot[3];         // 0xc0f6ca (rgb)

// 0x54d8d0
void Func_54d8d0(unsigned short red) { gSkyBot[0] = red; }

// 0x54d8e0
void Func_54d8e0(unsigned short green) { gSkyBot[1] = green; }

// 0x54d8f0
void Func_54d8f0(unsigned short blue) { gSkyBot[2] = blue; }
bool Func_54db10(unsigned short r, unsigned short g, unsigned short b, unsigned short r2, unsigned short g2, unsigned short b2, short a); // 0x54db10 begin the frame
void RwCameraSetFarClipPlane(void* cam, float d);                                                                                         // 0x822ab0 far clip
extern float g_c0f6f0_54ec;                                                                                                               // 0xc0f6f0 far clip
extern float g_c0f6f4_54ec;                                                                                                               // 0xc0f6f4 fog distance (camera +0x88)
void DrawMirror();                                                                                                                        // 0x7527d0
void Func_54e2b0();                                                                                                                       // 0x54e2b0
void RenderPedWeapons();                                                                                                                  // 0x7676a0
struct CLink_54ec {
    void InsertAfter(CLink_54ec* link); // 0x54e960
    int data;
    CLink_54ec* prev;
    CLink_54ec* next;
};
// two link lists with head / tail sentinels: used (+0, +0xc), free (+0x18, +0x24)
struct CObj_d1421c_54ec {
    void RecycleLink(CLink_54ec* link); // 0x54ec30
    void Func_54ec70();                 // 0x54ec70
    CLink_54ec usedHead, usedTail, freeHead, freeTail;
};
extern CObj_d1421c_54ec gList; // 0xd1421c
// 0x54e960
void CLink_54ec::InsertAfter(CLink_54ec* link) {
    link->next = next;
    next->prev = link;
    link->prev = this;
    next = link;
}

// 0x54ec30
void CObj_d1421c_54ec::RecycleLink(CLink_54ec* link) {
    link->next->prev = link->prev;
    link->prev->next = link->next;
    CLink_54ec* head = &freeHead;
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}

// every used link back to the free list (after the free head)
// 0x54ec70
void CObj_d1421c_54ec::Func_54ec70() {
    CLink_54ec* head = &freeHead;
    while (usedHead.next != &usedTail) {
        CLink_54ec* l = usedHead.next;
        l->next->prev = l->prev;
        l->prev->next = l->next;
        l->next = head->next;
        head->next->prev = l;
        l->prev = head;
        head->next = l;
    }
}
void Func_54e510();                       // 0x54e510
void Func_54e5d0();                       // 0x54e5d0
extern int g_bfc4d8_54ec;                 // 0xbfc4d8
extern float g_bfc58c_54ec;               // 0xbfc58c
extern RwGlobals* gRwEngineInstance_54ec; // 0xd23664
// Game frame (dispatcher event 0x1a): frame limiter, timers and updates; with arg, the world update
// and render (or the menu frame while the front end or a save load is up), then the 2d layers.
// 0x54ecc0
void Func_54ecc0(int arg) {
    TimerRead_54ec();
    TimerFreq_54ec();
    while (TimerRead_54ec() / TimerFreq_54ec() - g_bfff48_54ec < g_93fd78_54ec);
    g_bfff48_54ec = TimerRead_54ec() / TimerFreq_54ec();
    StreamingEnableTimer();
    Sprite2dInitPerFrame();
    Func_737110();
    gNumPointLights = 0;
    Func_54bc50();
    gAudioEngine_93c998.Service();
    SetLightsFromTimeCycle(gWorld);
    if (!arg)
        return;
    if (!g_c33998_54e && !g_c33995) {
        bool menuFrame = true;
        if (!g_c33994) {
            if (gCamera_54ec.Func_517530() != 2) {
                CVector2_54ec v;
                v.x = g_ca3db0_54e * 0.5f;
                v.y = (float)(0.5 * gScreenH);
                Func_6372f0(&v);
                Func_56b890();
                Func_569980();
                Func_57c620();
                gRealTimeShadows.Func_7461d0();
                RenderMirror();
                bool ok;
                if (gLightningFlash) {
                    *(int*)gSkyBot = 0xff00ff;
                    gSkyBot[2] = 0xff;
                    ok = Func_54db10(0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
                } else
                    ok = Func_54db10(gSkyTop_c0f6c4[0], gSkyTop_c0f6c4[1], gSkyTop_c0f6c4[2], gSkyBot[0],
                                     gSkyBot[1], gSkyBot[2], 0xff);
                if (!ok)
                    return;
                Func_7612a0();
                RwCameraSetFarClipPlane(gRwCamera, g_c0f6f0_54ec);
                *(float*)((char*)gRwCamera + 0x88) = g_c0f6f4_54ec;
                DrawMirror();
                Func_54e2b0();
                RenderPedWeapons();
                gList.Func_54ec70();
                Func_54e510();
                if ((g_bfc4d8_54ec == 0 || g_bfc4d8_54ec == 2) && !(0.0f >= g_bfc58c_54ec))
                    gCamera_54ec.Func_518710(150);
                gCamera_54ec.Func_518060();
                Func_54e5d0();
                menuFrame = false;
            } else if (g_c33998_54e || g_c33995)
                menuFrame = false;
        }
        if (menuFrame) {
            Func_734240();
            float t = (float)tan((float)(gFov * 0.008726646192371845)); // half-angle rounded to float (0x54eef8)
            CameraSize(gRwCamera, 0, t, g_ccef30);
            Func_766fe0(gRwCamera);
            RwCameraClear(gRwCamera, g_bfff40, 2);
            if (!RsCameraBeginUpdate(gRwCamera))
                return;
        }
    }
    if (g_c33994)
        gObj_c33938.Func_5900c0();
    ((int (*)(int, int))(*(void**)&gRwEngineInstance_54ec->dOpenDevice.fpRenderStateSet))(1, 0); // render state 1 = 0
    Func_54e9a0();
    Func_599b80();
    Func_6cc9a0(0);
    FontRender();
    if (g_cceee0) {
        if (!g_c33994)
            Func_5c0870();
        if (g_cceee0 && !g_c33994)
            Func_5c0870();
    }
    if (!g_c33998_54e && !g_c33995) {
        Func_541b70();
        Func_761290();
        RwCameraEndUpdate_822990(gRwCamera);
        Func_637290(gRwCamera);
    }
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
            CameraSize(gRwCamera, arg, tanf(gFov * 0.008726646192371845), 4.0f / 3.0f);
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

extern int gTime_54fcf0; // 0xc0fd74
#define PW2(o) (*(short*)(data + (o)))
// 0x54f8e0
void Func_54f8e0(char value) { g_c007a0 = value; }

// 0x54f8f0
void Func_54f8f0(char value) { gField_c007a1 = value; }

// 0x54f930 target: ?Func_54f930@CStruct_c007e8@@QAE_NXZ
__declspec(noinline) bool CStruct_c007e8::Func_54f930() { return PW2(0x8) && !PW2(0x38); }

// 0x54f990
bool CStruct_c007e8::Func_54f990() { return PW2(0xc) && !PW2(0x3c); }

// 0x54f9d0
bool CStruct_c007e8::Func_54f9d0() { return PW2(0x10) && !PW2(0x40); }

// 0x54faf0
bool CStruct_c007e8::Func_54faf0() { return PW2(0x22) && !PW2(0x52); }

// 0x54fce0
void CStruct_c007e8::Func_54fce0() { *(int*)(data + 0x120) = gTime_54fcf0; }

// 0x54fcf0
int CStruct_c007e8::Func_54fcf0() { return gTime_54fcf0 - *(int*)(data + 0x120); }

// any stick, button or d-pad input?
// 0x54fb40
bool CControllerState_550010::HasInput() {
    return (w[2] ||
            w[3] ||
            w[0] ||
            w[1] ||
            w[8] ||
            w[9] ||
            w[10] ||
            w[11] ||
            w[15] ||
            w[16] ||
            w[17] ||
            w[14] ||
            w[12] ||
            w[13] ||
            w[4] ||
            w[5] ||
            w[6] ||
            w[7] ||
            w[18] ||
            w[19])
               ? true
               : false;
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
    gKeyNew.Clear();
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
    if (!gApp->field_1c) {
        bool exclusive = false;
        if (!g_c33994 && Func_779d00())
            exclusive = true;
        CreateMouseDevice(exclusive);
        if (!gApp->field_1c)
            return r;
    }
    DIDEVCAPS caps;
    caps.dwSize = sizeof(caps);
    gApp->field_1c->GetCapabilities(&caps);
    switch (caps.dwButtons) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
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

extern IDirectInputDevice8A* gMouseDevice_d18b04; // 0xd18b04 (= window state +0x1c)
HRESULT GetMouseState(DIMOUSESTATE2* st);         // 0x77ad30
extern unsigned char gMouseInvert[2];             // 0xc33930: invert x, invert y
extern int g_c0fd74;                              // 0xc0fd74: time (ms)
// reads the mouse into 0xc007a4 and shifts the current/old states; +0x120: time of last mouse input
// 0x54fe60
void CStruct_c007e8::UpdateMouse() {
    if (!IsForegroundApp())
        return;
    if (!gMouseDevice_d18b04) {
        bool exclusive = false;
        if (!g_c33994 && Func_779d00())
            exclusive = true;
        CreateMouseDevice(exclusive);
        if (!gMouseDevice_d18b04)
            return;
    }
    DIMOUSESTATE2 st;
    if (FAILED(GetMouseState(&st)))
        return;
    int sx = 1, sy = 1;
    if (!g_c33994) {
        if (gMouseInvert[1])
            sy = -1;
        if (gMouseInvert[0])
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
    for (int i = 0; i < 24; i++)
        r.w[i] = 0;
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

struct CPad_5504 {
    void Func_550470(int a);
    char pad_0[0x74];
    int field_74; // +0x74
};

// 0x550470
void CPad_5504::Func_550470(int a) { field_74 = a; }

extern char gVibration_c33958_5504; // 0xc33958 (menu: vibration on)
extern char g_bd6f3d;               // 0xbd6f3d
extern unsigned gTimeMs_5504;       // 0xc0fd74
// pad shake: freq 0 stops it; otherwise (unless a stronger one still runs) the longer duration and its
// frequency (+0x10c / +0x110), the frequency and end time (+0x130 / +0x12c) of this one
// 0x550480
void CPad::StartShake(short dur, unsigned char freq, int time) {
    char* p = (char*)this;
    if (!gVibration_c33958_5504 || g_bd6f3d)
        return;
    if (!freq) {
        (*(short*)&this->pad_10c) = 0;
        p[0x110] = 0;
        return;
    }
    if (gTimeMs_5504 < (*(unsigned int*)&this->pad_110[28]) && freq <= (*(unsigned char*)&this->pad_110[32]))
        return;
    if ((short)dur > (*(short*)&this->pad_10c)) {
        (*(short*)&this->pad_10c) = (short)dur;
        p[0x110] = freq;
    }
    p[0x130] = freq;
    (*(unsigned int*)&this->pad_110[28]) = gTimeMs_5504 + time;
}

// 0x550510
void CPad::Func_550510(int) {}

// &gArr_c007e8[i] (pads, by the WinMain unit's use).
// noinline: the original's callers call it
// 0x550530 target: ?GetPad@@YAPAUCStruct_c007e8@@H@Z
__declspec(noinline) CStruct_c007e8* GetPad(int i) { return &gArr_c007e8[i]; }

// the left stick x (+0x0) stored as the newest +0x60 entry; returns the entry the +0x74 index picks
// 0x550550
short CStruct_c007e8::Func_550550() {
    if (*(short*)(data + 0x10e))
        return 0;
    switch (*(unsigned short*)(data + 0x10a)) {
        case 0: break;
        case 1: break;
        case 2: break;
        case 3: break;
        default: return 0;
    }
    *(short*)(data + 0x60) = *(short*)data;
    return *(short*)(data + 0x60 + *(int*)(data + 0x74) * 2);
}

// the left stick y (+0x2) in pad modes 0-3
// 0x550590
short CStruct_c007e8::Func_550590() {
    if (*(short*)(data + 0x10e))
        return 0;
    switch (*(unsigned short*)(data + 0x10a)) {
        case 0: return *(short*)(data + 0x2);
        case 1: return *(short*)(data + 0x2);
        case 2: return *(short*)(data + 0x2);
        case 3: return *(short*)(data + 0x2);
    }
    return 0;
}

// 0x550650
short CStruct_c007e8::Func_550650() {
    if (*(short*)(data + 0x10e))
        return 0;
    // four separate case bodies: identical bodies fold to a non-table switch, the original keeps a jump table
    switch (*(unsigned short*)(data + 0x10a)) {
        case 0:
            return *(short*)data;
        case 1:
            return *(short*)data;
        case 2:
            return *(short*)data;
        case 3:
            return *(short*)data;
        default:
            return 0;
    }
}

extern short gPad0Stick_c007e8[2]; // 0xc007e8: pad 1 left stick x, y
extern short g_c00a80;             // 0xc00a80
extern short g_c00a84;             // 0xc00a84
extern short g_c00a88;             // 0xc00a88
extern short g_c00a8c;             // 0xc00a8c
// pad state words: new state +0x0, old +0x30 (shorts), mode +0x10a, disabled +0x10e
#define PW(o) (*(short*)(data + (o)))
#define PMODE (*(unsigned short*)(data + 0x10a))
#define PDISABLED (*(short*)(data + 0x10e))
// 0x550700
short CStruct_c007e8::Func_550700() {
    if (PDISABLED)
        return 0;
    switch (PMODE) {
        case 0: return PW(0x2);
        case 1: return PW(0x2);
        case 2: return PW(0x2);
        case 3: return PW(0x2);
    }
    return 0;
}

// button +0xa held (now and last frame) and +0xe not (now nor last frame)
// 0x5507b0
bool CStruct_c007e8::Func_5507b0() {
    if (PDISABLED)
        return false;
    if (PW(0xa) && !PW(0x3a))
        return false;
    if (!PW(0xe) && PW(0x3e))
        return false;
    return PW(0xa) && !PW(0xe);
}

// the same with +0xe and +0xa swapped
// 0x5507f0
bool CStruct_c007e8::Func_5507f0() {
    if (PDISABLED)
        return false;
    if (PW(0xe) && !PW(0x3e))
        return false;
    if (!PW(0xa) && PW(0x3a))
        return false;
    return PW(0xe) && !PW(0xa);
}

// both buttons +0xa and +0xe held, now or last frame (+0x3a, +0x3e)
// 0x550850
bool CStruct_c007e8::Func_550850() {
    if (PDISABLED)
        return false;
    bool a = PW(0xa) || PW(0x3a);
    bool b = PW(0xe) || PW(0x3e);
    return a && b;
}

// 0x5508a0
bool CStruct_c007e8::Func_5508a0() {
    if (PDISABLED)
        return false;
    return PW(0x26) ? true : false;
}

// 0x5508c0
bool CStruct_c007e8::Func_5508c0() {
    if (!PDISABLED) {
        switch (PMODE) {
            case 0:
            case 3:
                return PW(0x24) ? true : false;
            case 1:
                return PW(0x8) ? true : false;
            case 2:
                return PW(0xc) ? true : false;
        }
    }
    return false;
}

// 0x550980
bool CPad::Func_550980() {
    if (field_10e)
        return false;
    return (*(short*)&this->pad_18[14]) ? true : false;
}

// 0x5509f0
short CStruct_c007e8::Func_5509f0() {
    if (!PDISABLED) {
        switch (PMODE) {
            case 0:
            case 1:
            case 2:
                if (PW(0x22) && !PW(0x52))
                    return 1;
                if (!data[0x11c] && Func_54f930())
                    return 2;
                break;
            case 3:
                if (PW(0xc) && !PW(0x3c))
                    return 1;
                break;
        }
    }
    return 0;
}

// 0x550a50
short CStruct_c007e8::Func_550a50() {
    if (PDISABLED)
        return 0;
    switch (PMODE) {
        case 0:
        case 1:
            return PW(0xc);
        case 2:
            return PW(0x1e);
        case 3:
            return PW(0x8);
    }
    return 0;
}

// the button at +0x1e (mode 2: +0x8) held; false while the pad is disabled (+0x10e) or +0x119 is set
// 0x550ae0
bool CStruct_c007e8::Func_550ae0() {
    if (PDISABLED || data[0x119])
        return false;
    switch (PMODE) {
        case 0:
        case 1:
        case 3:
            return PW(0x1e) ? true : false;
        case 2:
            return PW(0x8) ? true : false;
    }
    return false;
}

// 0x550b30
bool CStruct_c007e8::Func_550b30() {
    if (PDISABLED)
        return false;
    if (data[0x119])
        return false;
    switch (PMODE) {
        case 0:
        case 1:
        case 3:
            return PW(0x1e) && !PW(0x4e);
        case 2:
            return Func_54f930();
    }
    return false;
}

struct CTask_550 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int GetTaskType();
};
struct CTaskMgrPad_550 {
    CTask_550* GetSimplestActiveTask(); // 0x6adb90
};
// a button by mode (0, 1: +0x22 just pressed, or with the ped aiming / using task 0x3fe / on
// something, also 0x54f930; 2: 0x4dfb60; 3: 0x54f990); none while disabled or flagged +0x11b
// 0x550c60
bool CStruct_c007e8::Func_550c60(void* ped) {
    if (PDISABLED)
        return false;
    if (data[0x11b])
        return false;
    bool alt = false;
    if (ped) {
        // ped->+0x47c is re-read for every call (the original does not keep it in a register)
        if (((CIntel*)*(char**)((char*)ped + 0x47c))->Func_61d310())
            alt = true;
        else {
            if (((CTaskMgrPad_550*)(*(char**)((char*)ped + 0x47c) + 4))->GetSimplestActiveTask() &&
                ((CTaskMgrPad_550*)(*(char**)((char*)ped + 0x47c) + 4))->GetSimplestActiveTask()->GetTaskType() == 0x3fe)
                alt = true;
            else if (*(int*)((char*)ped + 0xfc))
                alt = true;
        }
    }
    if (data[0x11c])
        alt = false;
    switch (PMODE) {
        case 0:
        case 1:
            if (Func_54faf0() || (alt && Func_54f930()))
                return true;
            return false;
        case 2:
            return Func_4dfb60();
        case 3:
            return Func_54f990();
    }
    return false;
}

// 0x550a90
short CStruct_c007e8::GetBrake() {
    if (PDISABLED)
        return 0;
    switch (PMODE) {
        case 0: return PW(0x1c);
        case 1: return PW(0x1c);
        case 2: return PW(0x1c);
        case 3: {
            int v = PW(6) * 2;
            return (short)(v < 0 ? 0 : v);
        }
    }
    return 0;
}

// 1..4 by which of four buttons was pressed (2..4 only with b), else 0
// 0x550db0
char CStruct_c007e8::Func_550db0(bool b) {
    if (!PDISABLED) {
        if (PW(0x22) && !PW(0x52))
            return 1;
        if (b) {
            if (PW(0x20) && !PW(0x50))
                return 2;
            if (PW(0x1c))
                return 3;
            if (Func_54fad0())
                return 4;
        }
    }
    return 0;
}

// 0x54fad0
bool CStruct_c007e8::Func_54fad0() { return PW2(0x1e) && !PW2(0x4e); }

// 0x550e10
short CStruct_c007e8::GetAccelerate() {
    if (PDISABLED)
        return 0;
    switch (PMODE) {
        case 0: return PW(0x20);
        case 1: return PW(0x20);
        case 2: return PW(0x20);
        case 3: {
            int v = -PW(6) * 2;
            return (short)(v < 0 ? 0 : v);
        }
    }
    return 0;
}

// 0x550e60
bool CStruct_c007e8::Func_550e60() {
    if (PDISABLED)
        return false;
    switch (PMODE) {
        case 0: return PW(0x20) && !PW(0x50) ? 1 : 0;
        case 1: return PW(0x20) && !PW(0x50) ? 1 : 0;
        case 2: return PW(0x20) && !PW(0x50) ? 1 : 0;
        case 3:
            return PW(6) && !PW(0x36) ? 1 : 0;
    }
    return false;
}

// just pressed: +0x1a (mode 1: +0x10)
// 0x550ec0
bool CStruct_c007e8::Func_550ec0() {
    switch (PMODE) {
        case 0:
        case 2:
        case 3:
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
        case 0:
        case 2:
        case 3:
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

// 0x550fe0
bool CPad::NextStationJustUp() {
    if (field_10e)
        return false;
    return !this->field_10 && (*(short*)&this->pad_30[16]);
}

// 0x551010
bool CPad::LastStationJustUp() {
    if (field_10e)
        return false;
    return !field_12 && field_42;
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
    if (!PDISABLED) {
        int m = PMODE;
        if (m >= 0) {
            if (m > 2) {
                if (m == 3)
                    return PW(0x8) ? true : false;
            } else
                return PW(0xc) ? true : false;
        }
    }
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
        case 0:
        case 1:
        case 3:
            return PW(0x20) ? true : false;
        case 2:
            return PW(0x22) ? true : false;
    }
    return false;
}

// as 0x5511d0, on the press only (not held in the old state)
// 0x551220
bool CStruct_c007e8::Func_551220() {
    if (PDISABLED)
        return false;
    switch (PMODE) {
        case 0:
        case 1:
        case 3:
            return PW(0x20) && !PW(0x50);
        case 2:
            return PW(0x22) && !PW(0x52);
    }
    return false;
}

// the skip button (+8) held, unless the pad is disabled (+0x10e / +0x11f), in a mode above 3, or the ped
// is busy (intelligence 0x61d310, or its simplest active task is 0x3fe)
// 0x551280
bool CPad::Func_551280() {
    if (field_10e)
        return false;
    return (*(short*)&this->pad_4[6]) && !(*(short*)&this->pad_30[10]);
}

// 0x5512b0
bool CPad::Func_5512b0() {
    if (field_10e)
        return false;
    return (*(short*)&this->pad_4[10]) && !(*(short*)&this->pad_30[14]);
}

// 0x5512e0
short CStruct_c007e8::Func_5512e0(char* ped) {
    if (PDISABLED)
        return 0;
    if (data[0x11f])
        return 0;
    bool busy = false;
    if (ped) {
        if (((CIntel*)*(char**)(ped + 0x47c))->Func_61d310())
            busy = true;
        else if (((CTaskMgr*)(*(char**)(ped + 0x47c) + 4))->GetSimplestActiveTask()) {
            char* t = (char*)((CTaskMgr*)(*(char**)(ped + 0x47c) + 4))->GetSimplestActiveTask();
            typedef int(__thiscall * GetType)(char*);
            if ((*(GetType*)(*(char**)t + 0x10))(t) == 0x3fe)
                busy = true;
        }
    }
    if (PMODE > 3 || busy)
        return 0;
    return 0 != PW(8);
}

// edge detectors on pad 1's left stick (past +-15 after being within +-5); `this` is unused
// 0x551380
bool CStruct_c007e8::Func_551380() {
    short v = gPad0Stick_c007e8[1];
    if (v < -15 && g_c00a80 >= -5) {
        g_c00a80 = v;
        return true;
    }
    g_c00a80 = v;
    return false;
}

// 0x5513b0
bool CStruct_c007e8::Func_5513b0() {
    short v = gPad0Stick_c007e8[1];
    if (v > 15 && g_c00a84 <= 5) {
        g_c00a84 = v;
        return true;
    }
    g_c00a84 = v;
    return false;
}

// 0x5513e0
bool CStruct_c007e8::Func_5513e0() {
    short v = gPad0Stick_c007e8[0];
    if (v < -15 && g_c00a88 >= -5) {
        g_c00a88 = v;
        return true;
    }
    g_c00a88 = v;
    return false;
}

// 0x551410
bool CStruct_c007e8::Func_551410() {
    short v = gPad0Stick_c007e8[0];
    if (v > 15 && g_c00a8c <= 5) {
        g_c00a8c = v;
        return true;
    }
    g_c00a8c = v;
    return false;
}

struct CPadA_551 {
    bool Func_551510();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x8];
    short field_8; // +0x8
    char pad_a[0x14];
    short field_1e; // +0x1e
    char pad_20[0x2];
    short field_22; // +0x22
    char pad_24[0xe6];
    unsigned short field_10a; // +0x10a
    char pad_10c[0x2];
    short field_10e; // +0x10e
};
// 0x5514a0
bool CStruct_c007e8::Func_5514a0() {
    if (PDISABLED)
        return false;
    switch (PMODE) {
        case 0:
        case 1:
            return PW(0x8) && !PW(0x38);
        case 2:
            return PW(0x1e) && !PW(0x4e);
        case 3:
            return PW(0x22) && !PW(0x52);
    }
    return false;
}

// a pad button by control mode (+0x10a: 0/1 +0x8, 2 +0x1e, 3 +0x22); none while disabled (+0x10e)
// 0x551510
bool CPadA_551::Func_551510() {
    char* p = (char*)this;
    if (this->field_10e)
        return false;
    switch (this->field_10a) {
        case 0:
        case 1:
            if (this->field_8)
                return true;
            return false;
        case 2:
            if (this->field_1e)
                return true;
            return false;
        case 3:
            if (this->field_22)
                return true;
            return false;
    }
    return false;
}

extern char g_bfc063; // 0xbfc063
extern char g_c007a2; // 0xc007a2 (invert)
// a ped on foot or a vehicle passenger also steers with the left stick when it is deflected more
static bool UsesBothSticks_551(char* ped) {
    if (g_bfc063 || !ped)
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
    if (UsesBothSticks_551((char*)ped) && fabs((float)l) > fabs((float)r))
        r = l;
    return r;
}

// right stick y (+0x6) the same way (+0x2), negated with 0xc007a2
// 0x551b10
short CStruct_c007e8::Func_551b10(void* ped) {
    if (PDISABLED)
        return 0;
    short r = PW(0x6), l = PW(0x2);
    if (UsesBothSticks_551((char*)ped) && fabs((float)l) > fabs((float)r))
        r = l;
    if (g_c007a2)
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
extern int g_c00a98_551; // 0xc00a98 a counter
// 0x551d80
void Func_551d80() { g_c00a98_551++; }

extern short gKeyCurrent_551[0x138];  // 0xc00530
extern short gKeyPrevious_551[0x138]; // 0xc002c0

// 0x551ef0
int* Func_551ef0(int* key) {
    *key = 0x420;
    for (int i = 0; i < 255; ++i) {
        if (gKeyCurrent_551[12 + i] && !gKeyPrevious_551[12 + i])
            *key = i;
    }
    for (int i = 0; i < 12; ++i) {
        if (gKeyCurrent_551[i] && !gKeyPrevious_551[i])
            *key = 0x3e9 + i;
    }
    // the original is this chain unrolled; 0x416, 0x418 and 0x417 are checked in that order
    if (gKeyCurrent_551[268] && !gKeyPrevious_551[268]) *key = 1000;
    if (gKeyCurrent_551[269] && !gKeyPrevious_551[269]) *key = 0x3f5;
    if (gKeyCurrent_551[270] && !gKeyPrevious_551[270]) *key = 0x3f6;
    if (gKeyCurrent_551[271] && !gKeyPrevious_551[271]) *key = 0x3f7;
    if (gKeyCurrent_551[272] && !gKeyPrevious_551[272]) *key = 0x3f8;
    if (gKeyCurrent_551[273] && !gKeyPrevious_551[273]) *key = 0x3f9;
    if (gKeyCurrent_551[274] && !gKeyPrevious_551[274]) *key = 0x3fa;
    if (gKeyCurrent_551[275] && !gKeyPrevious_551[275]) *key = 0x3fb;
    if (gKeyCurrent_551[276] && !gKeyPrevious_551[276]) *key = 0x3fc;
    if (gKeyCurrent_551[277] && !gKeyPrevious_551[277]) *key = 0x3fd;
    if (gKeyCurrent_551[278] && !gKeyPrevious_551[278]) *key = 0x3fe;
    if (gKeyCurrent_551[279] && !gKeyPrevious_551[279]) *key = 0x410;
    if (gKeyCurrent_551[280] && !gKeyPrevious_551[280]) *key = 0x411;
    if (gKeyCurrent_551[281] && !gKeyPrevious_551[281]) *key = 0x409;
    if (gKeyCurrent_551[282] && !gKeyPrevious_551[282]) *key = 0x3ff;
    if (gKeyCurrent_551[283] && !gKeyPrevious_551[283]) *key = 0x400;
    if (gKeyCurrent_551[284] && !gKeyPrevious_551[284]) *key = 0x402;
    if (gKeyCurrent_551[285] && !gKeyPrevious_551[285]) *key = 0x401;
    if (gKeyCurrent_551[286] && !gKeyPrevious_551[286]) *key = 0x40f;
    if (gKeyCurrent_551[287] && !gKeyPrevious_551[287]) *key = 0x403;
    if (gKeyCurrent_551[288] && !gKeyPrevious_551[288]) *key = 0x404;
    if (gKeyCurrent_551[289] && !gKeyPrevious_551[289]) *key = 0x405;
    if (gKeyCurrent_551[290] && !gKeyPrevious_551[290]) *key = 0x406;
    if (gKeyCurrent_551[291] && !gKeyPrevious_551[291]) *key = 0x407;
    if (gKeyCurrent_551[292] && !gKeyPrevious_551[292]) *key = 0x408;
    if (gKeyCurrent_551[293] && !gKeyPrevious_551[293]) *key = 0x40a;
    if (gKeyCurrent_551[294] && !gKeyPrevious_551[294]) *key = 0x40b;
    if (gKeyCurrent_551[295] && !gKeyPrevious_551[295]) *key = 0x40c;
    if (gKeyCurrent_551[296] && !gKeyPrevious_551[296]) *key = 0x40d;
    if (gKeyCurrent_551[297] && !gKeyPrevious_551[297]) *key = 0x40e;
    if (gKeyCurrent_551[298] && !gKeyPrevious_551[298]) *key = 0x412;
    if (gKeyCurrent_551[299] && !gKeyPrevious_551[299]) *key = 0x413;
    if (gKeyCurrent_551[300] && !gKeyPrevious_551[300]) *key = 0x414;
    if (gKeyCurrent_551[301] && !gKeyPrevious_551[301]) *key = 0x415;
    if (gKeyCurrent_551[302] && !gKeyPrevious_551[302]) *key = 0x416;
    if (gKeyCurrent_551[304] && !gKeyPrevious_551[304]) *key = 0x418;
    if (gKeyCurrent_551[303] && !gKeyPrevious_551[303]) *key = 0x417;
    if (gKeyCurrent_551[305] && !gKeyPrevious_551[305]) *key = 0x419;
    if (gKeyCurrent_551[306] && !gKeyPrevious_551[306]) *key = 0x41a;
    if (gKeyCurrent_551[307] && !gKeyPrevious_551[307]) *key = 0x41b;
    if (gKeyCurrent_551[308] && !gKeyPrevious_551[308]) *key = 0x41c;
    if (gKeyCurrent_551[309] && !gKeyPrevious_551[309]) *key = 0x41d;
    if (gKeyCurrent_551[310] && !gKeyPrevious_551[310]) *key = 0x41e;
    if (gKeyCurrent_551[311] && !gKeyPrevious_551[311]) *key = 0x41f;
    return key;
}

// 0x5524d0
void CStruct_c007e8::Clear(bool a, bool b) {
    memset(data, 0, 0x60);
    memset(data + 0x60, 0, 0xa8);
    gObj_c00530.Clear();
    gObj_c002c0.Clear();
    gKeyNew.Clear();
    gField_c007b8.a = 0;
    gField_c007b8.b = 0;
    gField_c007b8.c = 0;
    gField_c007cc.a = 0;
    gField_c007cc.b = 0;
    gField_c007cc.c = 0;
    gField_c007a4.a = 0;
    gField_c007a4.b = 0;
    gField_c007a4.c = 0;
    if (b)
        data[0x108] = 0;
    *(short*)(data + 0x10c) = 0;
    data[0x110] = 0;
    if (a) {
        *(short*)(data + 0x10e) = 0;
        memset(data + 0x119, 0, 7);
    }
    memset(data + 0x111, 0, 8); // bytes +0x111..+0x118
    memset(data + 0x120, 0, 0x10);
    data[0x130] = 0;
}

// mouse states (new, current, old): buttons cleared, axes kept
// 0x5526e0
void Func_5526e0() {
    gMouseNew_c007a4.lmb = 0;
    gMouseNew_c007a4.rmb = 0;
    gMouseNew_c007a4.mmb = 0;
    gMouseNew_c007a4.wheelUp = 0;
    gMouseNew_c007a4.wheelDown = 0;
    gMouseNew_c007a4.x1 = 0;
    gMouseNew_c007a4.x2 = 0;
    gMouseCur_c007b8.lmb = 0;
    gMouseCur_c007b8.rmb = 0;
    gMouseCur_c007b8.mmb = 0;
    gMouseCur_c007b8.wheelUp = 0;
    gMouseCur_c007b8.wheelDown = 0;
    gMouseCur_c007b8.x1 = 0;
    gMouseCur_c007b8.x2 = 0;
    gMouseOld_c007cc.lmb = 0;
    gMouseOld_c007cc.rmb = 0;
    gMouseOld_c007cc.mmb = 0;
    gMouseOld_c007cc.wheelUp = 0;
    gMouseOld_c007cc.wheelDown = 0;
    gMouseOld_c007cc.x1 = 0;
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
            case 0:
            case 3: b = st->w[0x12] != 0; break;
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
    g_c007a0 = 0;
    gField_c007a1 = 0;
}

HRESULT Func_77c950(int pad); // 0x77c950: poll joystick
struct CClass_bfd4e0 {        // 0xbfd4e0: controller configuration
    void Func_53bfb0();       // 0x53bfb0
    void Func_540600();       // 0x540600
    void Func_540990();       // 0x540990
};
extern CClass_bfd4e0 gControls; // 0xbfd4e0
// 0x551c30
bool CPad::Func_551c30() {
    const char* self = (const char*)this;
    if (field_10e)
        return false;
    return !(*(const short*)&this->field_16) && (*(const short*)&this->pad_44[2]);
}

// 0x551c60
bool CPad::Func_551c60() {
    const char* self = (const char*)this;
    if (field_10e)
        return false;
    return !(*(const short*)&this->field_14) && (*(const short*)&this->pad_44[0]);
}

// per-frame pad update: mouse, joystick, controller config, both pads; keyboard states shift
// 0x552d70
void Func_552d70() {
    gArr_c007e8[0].UpdateMouse();
    Func_77c950(0);
    gControls.Func_53bfb0();
    gControls.Func_540600();
    gControls.Func_540990();
    gArr_c007e8[0].Update(0);
    gArr_c007e8[1].Update(1);
    gObj_c002c0 = gObj_c00530;
    gObj_c00530 = gKeyNew;
}

extern float gTimeStep; // 0xc0fd50
struct CEntityStatus_552 {
    bool Func_552ee0();
    unsigned char pad[0x36];
    unsigned char typeStatus;
};
// 0x552df0
void UpdatePads_552df0() { Func_552d70(); }

// 0x552e30
int CColData::GetLineCount() {
    const char* self = (const char*)this;
    if (self[7] & 1)
        return 0;
    return (signed char)self[6];
}

// 0x552eb0
void CMatrix::RotateByVector_552eb0(const CVector* angles) {
    Func_5b16b0(angles->x, angles->y, angles->z);
}

// is the entity's status (+0x36 bits 3..7) 0, i.e. the player?
// 0x552ee0
bool CEntityStatus_552::Func_552ee0() { return (typeStatus & 0xf8) ? false : true; }

// 0x552ef0
void CEntity::SetFlagBit1_552(unsigned char value) {
    m_flagBits.bit1 = value;
}

// 0x552f10
void CEntity::SetFlagBit3_552(unsigned char value) {
    m_flagBits.bit3 = value;
}

// 0x552f40
void CEntity::SetFlagBit4_552(unsigned char value) {
    m_flagBits.bit4 = value;
}

// 0x552f70
void CEntity::SetFlagBit6_552(unsigned char value) {
    m_flagBits.bit6 = value;
}

// 0x552f90
void CEntity::SetFlagBit12_552(unsigned char value) {
    m_flagBits.bit12 = value;
}

// the time step, at least 1e-5
// 0x552fc0
void Func_552fc0(float step) {
    if (step <= 0.00001f)
        step = 0.00001f;
    gTimeStep = step;
}

// 0x553000
void CEntryInfoList::FlushDetached_553000() { Flush(); }

// 0x553020
void CPhysical::SetElasticity_553020(float value) { m_elasticity = value; }

// 0x553030
unsigned CPhysical::GetPhysicalFlagBit23_553030() { return (m_physicalFlags >> 23) & 1; }

// 0x553040
void CPhysical::SetPhysicalFlagBit25_553040(unsigned char value) {
    m_physicalFlagBit25 = value;
}

// 0x5530c0
CEntryInfoNode::CEntryInfoNode(void* sectorValue, CPtrListDouble* listValue, CPtrNodeDouble* nodeValue) {
    sector = sectorValue;
    list = listValue;
    node = nodeValue;
}

// 0x553110
void CEntryInfoNode::SetSector(void* value) { sector = value; }

// 0x553120
void CEntryInfoNode::SetList(CPtrListDouble* value) { list = value; }

// 0x553130
void CEntryInfoNode::InsertAtHead(CEntryInfoNode** head) {
    prev = 0;
    next = *head;
    if (*head)
        (*head)->prev = this;
    *head = this;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_93f80c; // 0x93f80c
// 0x89aaf0 target: ??__Eg_bfed38@@YAXXZ
float g_bfed38 = g_93f80c * 10.0; // 0xbfed38
extern float g_93f824;            // 0x93f824
// 0x89ab10 target: ??__Eg_bff248@@YAXXZ
float g_bff248 = g_93f824 * 10.0; // 0xbff248
extern float g_93f8a4;            // 0x93f8a4
// 0x89ab60 target: ??__Eg_bffbf8@@YAXXZ
float g_bffbf8 = g_93f8a4 * 10.0; // 0xbffbf8
extern float g_93fccc;            // 0x93fccc
// 0x89ab80 target: ??__Eg_bffc20@@YAXXZ
float g_bffc20 = g_93fccc * 10.0; // 0xbffc20
extern float g_93fd50;            // 0x93fd50
// 0x89abc0 target: ??__Eg_bfff3c@@YAXXZ
float g_bfff3c = g_93fd50 * 10.0; // 0xbfff3c
extern float g_940024;            // 0x940024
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

extern double gDraft_8a37f0;        // 0x8a37f0
extern float gDraft_8ae698;         // 0x8ae698
extern float gDraft_8ae69c;         // 0x8ae69c
extern unsigned char gDraft_940014; // 0x940014
extern unsigned char gDraft_bfc063; // 0xbfc063
extern unsigned char gDraft_c007a3; // 0xc007a3

// Field offsets follow the original object layout.
class CBulkView_5483f0 {
public:
    unsigned char Func_54c2a0();
    bool Func_551130();
    void Func_552e50(float param_2, float param_3, float param_4);
    unsigned short Func_551810(int param_2);
    unsigned short Func_551860(int param_2);
    int Func_5496e0(float param_2, float param_3, float param_4, float param_5, float param_6, float param_7);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x2];
    unsigned short field_2; // +0x2
    char pad_4[0x2];
    unsigned short field_6; // +0x6
    char pad_8[0x1c];
    short field_24; // +0x24
    char pad_26[0xe8];
    short field_10e; // +0x10e
    char pad_110[0xa];
    char field_11a; // +0x11a
};

// 0x548ac0
void Func_548ac0(float* dst, float* src) {
    dst[0] = src[0];
    dst[1] = src[1];
}

// 0x548ae0
int CVehicleModelInfo::Func_548ae0(int param_2) {
    int param_1 = (intptr_t)this;
    return (*(int*)&this->m_pVehicleStruct) + param_2 * 0xc;
}

// 0x548b00
void CFire::Func_548b00() {
    unsigned char* param_1 = (unsigned char*)this;
    CVector_54b zero = {0.0f, 0.0f, 0.0f};
    this->field_2 = 1;
    (*(CVector_54b*)&this->field_4) = zero;
    this->field_1c = 1.0f;
    unsigned char flags = *param_1 & 0xf4 | 0x14;
    int z = 0;
    this->field_18 = z;
    (*(int*)&this->field_10) = z;
    (*(int*)&this->field_14) = z;
    *param_1 = flags;
    this->field_24 = z;
    // two byte stores: matches the original's single imm16 store
    this->field_20 = 0x64;
    this->field_21 = 0x3c;
}

// 0x5496e0
int CBulkView_5483f0::Func_5496e0(float param_2, float param_3, float param_4, float param_5, float param_6, float param_7) {
    float* pfVar1;
    int iVar2;
    int iVar3;

    iVar2 = 0;
    pfVar1 = (float*)((char*)this + 8);
    iVar3 = 10;
    do {
        if (((*(unsigned char*)&pfVar1[-2] & 1) != 0) && ((*(unsigned char*)&pfVar1[-2] & 2) == 0) &&
            (param_2 <= pfVar1[-1]) && (pfVar1[-1] <= param_5) &&
            (param_3 <= pfVar1[0]) && (pfVar1[0] <= param_6) &&
            (param_4 <= pfVar1[1]) && (pfVar1[1] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[8] & 1) != 0) && ((*(unsigned char*)&pfVar1[8] & 2) == 0) &&
            (param_2 <= pfVar1[9]) && (pfVar1[9] <= param_5) &&
            (param_3 <= pfVar1[10]) && (pfVar1[10] <= param_6) &&
            (param_4 <= pfVar1[11]) && (pfVar1[11] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[0x12] & 1) != 0) && ((*(unsigned char*)&pfVar1[0x12] & 2) == 0) &&
            (param_2 <= pfVar1[0x13]) && (pfVar1[0x13] <= param_5) &&
            (param_3 <= pfVar1[0x14]) && (pfVar1[0x14] <= param_6) &&
            (param_4 <= pfVar1[0x15]) && (pfVar1[0x15] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[0x1c] & 1) != 0) && ((*(unsigned char*)&pfVar1[0x1c] & 2) == 0) &&
            (param_2 <= pfVar1[0x1d]) && (pfVar1[0x1d] <= param_5) &&
            (param_3 <= pfVar1[0x1e]) && (pfVar1[0x1e] <= param_6) &&
            (param_4 <= pfVar1[0x1f]) && (pfVar1[0x1f] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[0x26] & 1) != 0) && ((*(unsigned char*)&pfVar1[0x26] & 2) == 0) &&
            (param_2 <= pfVar1[0x27]) && (pfVar1[0x27] <= param_5) &&
            (param_3 <= pfVar1[0x28]) && (pfVar1[0x28] <= param_6) &&
            (param_4 <= pfVar1[0x29]) && (pfVar1[0x29] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[0x30] & 1) != 0) && ((*(unsigned char*)&pfVar1[0x30] & 2) == 0) &&
            (param_2 <= pfVar1[0x31]) && (pfVar1[0x31] <= param_5) &&
            (param_3 <= pfVar1[0x32]) && (pfVar1[0x32] <= param_6) &&
            (param_4 <= pfVar1[0x33]) && (pfVar1[0x33] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        pfVar1 = pfVar1 + 0x3c;
        iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    return iVar2;
}

// 0x54c2a0
// returns a local that is never written: the original reads an uninitialised stack byte (sic)
unsigned char CBulkView_5483f0::Func_54c2a0() {
    unsigned char local_5;
    return local_5;
}

// 0x54c9d0
float Func_54c9d0(float param_1) {
    while (param_1 >= 1.8e+02f)
        param_1 -= 360.0;
    if (param_1 < -1.8e+02f) {
        do
            param_1 += 360.0;
        while (param_1 < -1.8e+02f);
    }
    return param_1;
}

// 0x5505d0
short CPad::Func_5505d0() {
    int param_1 = (intptr_t)this;
    if (this->field_10e == 0) {
        int m = (*(unsigned short*)&this->field_10a);
        if (m > 2) {
            if (m == 3)
                return ((int)this->field_10 - (int)this->field_12) / 2;
            return 0;
        }
        return (*(unsigned short*)&this->pad_4[2]);
    }
    return 0;
}

// 0x550610
short CPad::Func_550610() {
    int param_1 = (intptr_t)this;
    if (this->field_10e == 0) {
        int m = (*(unsigned short*)&this->field_10a);
        if (m > 2) {
            if (m == 3)
                return ((int)this->field_16 - (int)this->field_14) / 2;
            return 0;
        }
        return (unsigned int)(*(unsigned short*)&this->pad_4[0]);
    }
    return 0;
}

// 0x550d60
unsigned char CPad::Func_550d60(char param_2) {
    int param_1 = (intptr_t)this;
    if (this->field_10e == 0) {
        if ((*(short*)&this->pad_18[10]) != 0) {
            return 1;
        }
        if (param_2 != '\0') {
            if ((*(short*)&this->pad_18[8]) != 0) {
                return 2;
            }
            if ((*(short*)&this->pad_18[4]) != 0) {
                return 3;
            }
            if ((*(short*)&this->pad_18[6]) != 0) {
                return 4;
            }
        }
    }
    return 0;
}

// 0x551130
bool CBulkView_5483f0::Func_551130() {
    int param_1 = (intptr_t)this;
    if (this->field_10e != 0) return false;
    if (this->field_11a != '\0') return false;
    if (this->field_24) return true;
    return false;
}

// 0x551180
bool CPad::Func_551180() {
    int param_1 = (intptr_t)this;
    if (this->field_10e != 0) return false;
    if (this->pad_110[14] != '\0') return false;
    if ((*(short*)&this->pad_18[4])) return true;
    return false;
}

// 0x551810
unsigned short CBulkView_5483f0::Func_551810(int param_2) {
    unsigned short* param_1 = (unsigned short*)this;
    unsigned short uVar1;

    uVar1 = 0;
    if ((param_1[0x87] == 0) && ((gDraft_c007a3 != '\0' || (gDraft_bfc063 != '\0')))) {
        if ((param_2 != 0) && (*(int*)(param_2 + 0xfc) != 0)) {
            return 0;
        }
        if (gDraft_940014 != '\0') {
            return *param_1;
        }
        uVar1 = param_1[2];
    }
    return uVar1;
}

// 0x551860
unsigned short CBulkView_5483f0::Func_551860(int param_2) {
    int param_1 = (intptr_t)this;
    unsigned short uVar1;

    uVar1 = 0;
    if ((this->field_10e == 0) && ((gDraft_c007a3 != '\0' || (gDraft_bfc063 != '\0')))) {
        if ((param_2 != 0) && (*(int*)(param_2 + 0xfc) != 0)) {
            return 0;
        }
        if (gDraft_940014 != '\0') {
            return this->field_2;
        }
        uVar1 = this->field_6;
    }
    return uVar1;
}

struct V3_552e00 {
    float x, y, z;
};
// 0x552e00 target: ?Func_552e00@@YA?AUV3_552e00@@PBU1@0@Z
// returns the result by value (hidden pointer in eax on return), arguments are pointers
V3_552e00 Func_552e00(const V3_552e00* a, const V3_552e00* b) {
    V3_552e00 r;
    r.x = a->x * b->x;
    r.y = a->y * b->y;
    r.z = a->z * b->z;
    return r;
}

// 0x552e40
int CColData::Func_552e40(int param_2) {
    return param_2 * 0x20 + (*(int*)&this->field_10);
}

// 0x552e50
void CBulkView_5483f0::Func_552e50(float param_2, float param_3, float param_4) {
    float v[3];
    v[0] = param_2;
    v[1] = param_3;
    v[2] = param_4;
    unsigned int* u = (unsigned int*)v;
    unsigned int* d = (unsigned int*)((char*)this + 0x10);
    d[0] = u[0];
    d[1] = u[1];
    d[2] = u[2];
}

extern unsigned int gDraft_bffbb4;          // 0xbffbb4
unsigned int BulkCall_778760(unsigned int); // 0x778760

// 0x54bfe0
bool Func_54bfe0(int* param_1) {
    int iVar1;
    int v = *param_1;

    if (v != 0) {
        gDraft_bffbb4 = gDraft_bffbb4 + 1;
        iVar1 = BulkCall_778760((unsigned int)v);
        if (iVar1 != *param_1) {
            *param_1 = iVar1;
            return true;
        }
    }
    return false;
}

// 0x54c190
int Func_54c190(int param_1) {
    int iVar1;

    iVar1 = BulkCall_778760((unsigned int)(param_1));
    if (iVar1 != param_1) {
        param_1 = iVar1 - param_1;
        if (*(int*)(iVar1 + 0x2c) != 0) {
            *(int*)(iVar1 + 0x2c) = *(int*)(iVar1 + 0x2c) + param_1;
        }
        if (*(int*)(iVar1 + 0x30) != 0) {
            *(int*)(iVar1 + 0x30) = *(int*)(iVar1 + 0x30) + param_1;
        }
        if (*(int*)(iVar1 + 0x34) != 0) {
            *(int*)(iVar1 + 0x34) = *(int*)(iVar1 + 0x34) + param_1;
        }
        if (*(int*)(iVar1 + 0x38) != 0) {
            *(int*)(iVar1 + 0x38) = *(int*)(iVar1 + 0x38) + param_1;
        }
        **(int**)(iVar1 + 0x5c) = iVar1;
        return iVar1;
    }
    return 0;
}

#include <string.h>

// Field offsets follow the original object layout.
class CMathBulkView_5483f0 {
public:
    void Func_54c750();
    void Func_54c6f0(unsigned int* param_2, void* param_3, void* param_4);
};

// 0x54c6f0
void CMathBulkView_5483f0::Func_54c6f0(unsigned int* param_2, void* param_3, void* param_4) {
    unsigned int* param_1 = (unsigned int*)this;
    void* _Dst = param_3;
    int _Size;

    if (_Dst != param_4) {
        _Size = ((int)(param_1[1] - (uintptr_t)param_4) >> 2) * 4;
        memmove(_Dst, param_4, _Size);
        param_1[1] = _Size + (uintptr_t)_Dst;
    }
    *param_2 = (uintptr_t)_Dst;
}

// 0x54c750
void CMathBulkView_5483f0::Func_54c750() {
    unsigned int* param_1 = (unsigned int*)this;
    void* _Dst;

    _Dst = (void*)*param_1;
    if (_Dst != (void*)param_1[1]) {
        memmove((void*)(_Dst), (const void*)((void*)param_1[1]), (size_t)(0));
        param_1[1] = (uintptr_t)_Dst;
    }
    return;
}

class CBranchBulkCall_4b1a90 {
public:
    void Call(void*, void*, float, void*, float, float, float, bool); // 0x4b1a90
};
class CBranchBulkCall_4b2990 {
public:
    void* Call(float, float, float, float, float, float, float); // 0x4b2990
};
class CBranchBulkCall_5491a0 {
public:
    void Call(unsigned int, unsigned int); // 0x5491a0
};
class CBranchBulkCall_549220 {
public:
    void Call(); // 0x549220
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern double gBranchDraft_8a1d38;       // 0x8a1d38
extern double gBranchDraft_8a1ef0;       // 0x8a1ef0
extern double gBranchDraft_8a3560;       // 0x8a3560
extern float gBranchDraft_8a1dc8;        // 0x8a1dc8
extern float gBranchDraft_8a1fc8;        // 0x8a1fc8
extern float gBranchDraft_8a2290;        // 0x8a2290
extern float gBranchDraft_8a22e0;        // 0x8a22e0
extern float gBranchDraft_8a2550;        // 0x8a2550
extern float gBranchDraft_8a38d4;        // 0x8a38d4
extern float gBranchDraft_8adcac;        // 0x8adcac
extern float gBranchDraft_c0fd50;        // 0xc0fd50
extern unsigned int gBranchDraft_b12604; // 0xb12604
unsigned int BranchBulkCall_853e0c();    // 0x853e0c

// Field offsets follow the original object layout.
class CBranchBulkView_5483f0 {
public:
    unsigned char Func_549300(float param_2, float param_3, float param_4, float param_5, float param_6);
};

// 0x549300
// Partial reconstruction. Unwritten call paths stop at their original addresses.
unsigned char CBranchBulkView_5483f0::Func_549300(float param_2, float param_3, float param_4, float param_5, float param_6) {
    int param_1 = (intptr_t)this;
    float* pfVar1;
    unsigned char bVar2;
    unsigned int uVar3;
    int iVar4;
    int iVar5;
    float* pfVar6;
    unsigned char local_50[28];
    unsigned int local_34;
    unsigned int local_30;
    unsigned int local_2c;
    unsigned int local_28;
    unsigned int local_24;
    unsigned int local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    int local_8;

    bVar2 = 0;
    pfVar6 = (float*)(param_1 + 0x1c);
    local_8 = 0x3c;
    do {
        if (((unsigned int)pfVar6[-7] & 1) != 0) {
            pfVar1 = pfVar6 + -6;
            local_c = param_5 * param_5;
            if ((param_4 - pfVar6[-4]) * (param_4 - pfVar6[-4]) +
                    (param_2 - *pfVar1) * (param_2 - *pfVar1) +
                    (param_3 - pfVar6[-5]) * (param_3 - pfVar6[-5]) <
                local_c) {
                local_10 = *pfVar6;
                local_1c = *pfVar1;
                local_18 = pfVar6[-5];
                local_14 = pfVar6[-4];
                *pfVar6 = *pfVar6 - (param_6 / (float)50.0) * gBranchDraft_c0fd50;
                uVar3 = BranchBulkCall_853e0c();
                local_c = (float)((uVar3 & 0xff) - 0x80);
                local_1c = (float)(int)local_c * (float)0.009999999776482582 + local_1c;
                uVar3 = BranchBulkCall_853e0c();
                local_c = (float)((uVar3 & 0xff) - 0x80);
                local_18 = (float)(int)local_c * (float)0.009999999776482582 + local_18;
                uVar3 = BranchBulkCall_853e0c();
                local_c = (float)(uVar3 & 0xff);
                local_14 = (float)(int)local_c * (float)0.004999999888241291 + local_14;
                local_28 = 0;
                local_24 = 0;
                local_20 = 0.8f;
                local_34 = 0;
                local_30 = 0;
                local_2c = 1.4f;
                ((CBranchBulkCall_4b2990*)(local_50))->Call((float)(1.0), (float)(1.0), (float)(1.0), (float)(0.6f), (float)(0.75f), (float)(0.0), (float)(0.4f));
                ((CBranchBulkCall_4b1a90*)(gBranchDraft_b12604))->Call((void*)(&local_1c), (void*)(&local_28), (float)(0.0), (void*)(local_50), (float)(-1.0f), (float)(1.2f), (float)(0.6f), (bool)(false));
                ((CBranchBulkCall_4b1a90*)(gBranchDraft_b12604))->Call((void*)(&local_1c), (void*)(&local_34), (float)(0.0), (void*)(local_50), (float)(-1.0f), (float)(1.2f), (float)(0.6f), (bool)(false));
                *(unsigned char*)(pfVar6 + -7) = *(unsigned char*)(pfVar6 + -7) | 8;
                if (0.0 <= *pfVar6) {
                    iVar4 = (int)local_c; // _ftol of the float at [ebp-0xc]
                    iVar5 = (int)*pfVar6; // _ftol of [esi]
                    if (iVar4 != iVar5) {
                        ((CBranchBulkCall_5491a0*)((intptr_t)(pfVar6 + -7)))->Call((unsigned int)((uintptr_t)pfVar1), (unsigned int)(0));
                    }
                } else {
                    ((CBranchBulkCall_549220*)(pfVar6 + -7))->Call();
                }
                bVar2 = 1;
            }
        }
        pfVar6 = pfVar6 + 10;
        local_8 = local_8 + -1;
    } while (local_8 != 0);
    return bVar2;
}

// ---- Rough first drafts for 41 unstarted functions in unit_5483f0.cpp ----

extern float gDraft_8a1f38;           // 0x8a1f38
extern float gDraft_8a1ef8;           // 0x8a1ef8
extern double gDraft_8a1f20;          // 0x8a1f20
extern double gDraft_8ae608;          // 0x8ae608
extern double gDraft_8a1dc0;          // 0x8a1dc0
extern float gDraft_8a38d4;           // 0x8a38d4
extern float gDraft_8a30c8;           // 0x8a30c8
extern float gDraft_8a2010;           // 0x8a2010
extern double gDraft_8a3e88;          // 0x8a3e88
extern double gDraft_8a1de8;          // 0x8a1de8
extern double gDraft_8a23f8;          // 0x8a23f8
extern float gDraft_8a2504;           // 0x8a2504
extern double gDraft_8ae768;          // 0x8ae768
extern double gDraft_8a2228;          // 0x8a2228
extern double gDraft_8a1d38;          // 0x8a1d38
extern double gDraft_8a1dd0;          // 0x8a1dd0 (0.5)
extern float gDraft_8a1ff0;           // 0x8a1ff0
extern float gDraft_8a31d0;           // 0x8a31d0
extern double gDraft_8a30d0;          // 0x8a30d0
extern double gDraft_8a1d48;          // 0x8a1d48
extern float gDraft_93fd5c;           // 0x93fd5c
extern float gDraft_93fd58;           // 0x93fd58
extern short gDraft_b02d9c;           // 0xb02d9c
extern int gDraft_b12818[];           // 0xb12818
extern char gDraft_bd6f3d;            // 0xbd6f3d
extern float gDraft_bfc44c[];         // 0xbfc44c
extern int gDraft_bfc45c;             // 0xbfc45c
extern unsigned char gDraft_bfc4a1;   // 0xbfc4a1
extern float gDraft_bfc754[];         // 0xbfc754
extern int gDraft_bfcd9c;             // 0xbfcd9c
extern unsigned char gDraft_bfee48[]; // 0xbfee48
extern unsigned char gDraft_bff250[]; // 0xbff250
extern int gDraft_bffbb0;             // 0xbffbb0
extern int gDraft_bffbb8;             // 0xbffbb8
extern int gDraft_bffbdc;             // 0xbffbdc
extern char gDraft_bffbe0;            // 0xbffbe0
extern unsigned int gDraft_bffbe4;    // 0xbffbe4
extern char gDraft_bffc14;            // 0xbffc14
extern char gDraft_bffc15;            // 0xbffc15
extern float gDraft_bfff24;           // 0xbfff24
extern unsigned char gDraft_bfff40;   // 0xbfff40
extern unsigned char gDraft_bfff41;   // 0xbfff41
extern unsigned char gDraft_bfff42;   // 0xbfff42
extern unsigned char gDraft_bfff43;   // 0xbfff43
extern unsigned char gDraft_bfff44;   // 0xbfff44
extern unsigned char gDraft_bfff45;   // 0xbfff45
extern unsigned char gDraft_bfff46;   // 0xbfff46
extern unsigned char gDraft_bfff47;   // 0xbfff47
extern char gDraft_bfff50[128];       // 0xbfff50
extern char gDraft_bfffd0[128];       // 0xbfffd0
extern char gDraft_8ae758[];          // 0x8ae758
extern short gDraft_c00318;           // 0xc00318
extern short gDraft_c00338[];         // 0xc00338
extern short gDraft_c0035a[];         // 0xc0035a
extern short gDraft_c0039a[];         // 0xc0039a
extern short gDraft_c004dc;           // 0xc004dc
extern short gDraft_c004e6;           // 0xc004e6
extern short gDraft_c004e8;           // 0xc004e8
extern short gDraft_c00514;           // 0xc00514
extern short gDraft_c0051a;           // 0xc0051a
extern short gDraft_c00588;           // 0xc00588
extern short gDraft_c005a8[];         // 0xc005a8
extern short gDraft_c005ca[];         // 0xc005ca
extern short gDraft_c0060a[];         // 0xc0060a
extern short gDraft_c0074c;           // 0xc0074c
extern short gDraft_c00756;           // 0xc00756
extern short gDraft_c00758;           // 0xc00758
extern short gDraft_c00784;           // 0xc00784
extern short gDraft_c0078a;           // 0xc0078a
extern char gDraft_c007a2;            // 0xc007a2
extern short gDraft_c007ec;           // 0xc007ec
extern short gDraft_c007ee;           // 0xc007ee
extern float gDraft_c0f6f0;           // 0xc0f6f0
extern float gDraft_c0f6f4;           // 0xc0f6f4
extern int gDraft_c0fd74;             // 0xc0fd74
extern char gDraft_c100bb;            // 0xc100bb
extern char gDraft_c100bc;            // 0xc100bc
extern int gDraft_c100d0[];           // 0xc100d0
extern char gDraft_c30938[100];       // 0xc30938
extern char gDraft_c33958;            // 0xc33958
extern char gDraft_c33985;            // 0xc33985
extern char gDraft_c33987;            // 0xc33987
extern char gDraft_c33988;            // 0xc33988
extern char gDraft_c33989;            // 0xc33989
extern unsigned char gDraft_c3398a;   // 0xc3398a
extern char gDraft_c33998;            // 0xc33998
extern void* gDraft_c9671c;           // 0xc9671c
extern void* gDraft_c96720;           // 0xc96720
extern int gDraft_c97e80;             // 0xc97e80
extern int gDraft_ca3da4;             // 0xca3da4
extern int gDraft_ca3da8;             // 0xca3da8
extern int gDraft_ca3db0;             // 0xca3db0
extern int gDraft_ca3db4;             // 0xca3db4
extern int gDraft_ca5088;             // 0xca5088
extern int gDraft_ca5094;             // 0xca5094
extern int gDraft_cb9044;             // 0xcb9044
extern char gDraft_cb92e8;            // 0xcb92e8
extern float gDraft_ccef24;           // 0xccef24
extern char gDraft_ce9504;            // 0xce9504
extern int gDraft_d23664;             // 0xd23664

// Thiscall targets of Draft_54ba50 / Draft_54c7c0: the object each one takes in ecx is cast from the global.
extern char gDraft_ca3e04; // 0xca3e04
class CDraftThis_54ba50 {
public:
    void Call_5d99d0();            // 0x5d99d0
    void Call_518880(int cam);     // 0x518880
    void Call_451fa0();            // 0x451fa0
    void Call_5de7d0();            // 0x5de7d0
    void Call_5bb1f0();            // 0x5bb1f0
    void Call_71e6d0();            // 0x71e6d0
    void Call_745ea0();            // 0x745ea0
    void ResetStatistics_512de0(); // 0x512de0
    void Call_5397c0();            // 0x5397c0
    void Call_5b5120();            // 0x5b5120
    void Call_5adf70();            // 0x5adf70
    void Call_5bb340();            // 0x5bb340
    void Call_71e710();            // 0x71e710
    void Call_4a7bb0();            // 0x4a7bb0
    void Call_635030();            // 0x635030
    void Call_635e30();            // 0x635e30
    void Call_746170();            // 0x746170
    void Call_567f20();            // 0x567f20
};
void Func_443e60();                        // 0x443e60
void Func_446780();                        // 0x446780
void Func_57add0();                        // 0x57add0
void ClearSkidmarks();                     // 0x74c940
void Func_75cad0();                        // 0x75cad0
void Func_638000();                        // 0x638000
void Func_57abf0();                        // 0x57abf0
void Func_6cc7e0();                        // 0x6cc7e0
void Func_464ef0();                        // 0x464ef0
void Func_740290();                        // 0x740290
void Func_5948e0();                        // 0x5948e0
void InitRadar();                          // 0x5a5800
void DraftCall_4225b0();                   // 0x4225b0
void Func_5d95f0();                        // 0x5d95f0
void Func_5fac50();                        // 0x5fac50
void Func_76d610();                        // 0x76d610
void InitPopulation();                     // 0x62e7d0
void InitLights();                         // 0x738350
void InitScripts();                        // 0x46dbb0
void Func_59f350();                        // 0x59f350
void Func_57a5b0();                        // 0x57a5b0
void Func_6f45e0();                        // 0x6f45e0
void InitObjGroups();                      // 0x735310
void Func_43f6f0();                        // 0x43f6f0
void InitStats();                          // 0x572b60
void InitGarages();                        // 0x44bb60
void InitRoadBlocks();                     // 0x465b10
void InitCheckpoints();                    // 0x752ff0
void Func_56bed0();                        // 0x56bed0
void InitScriptSounds();                   // 0x75b090
void DraftCall_624350();                   // 0x624350
void Func_45dbd0();                        // 0x45dbd0
void ReleasePedSlots_40c220();             // 0x40c220
void Func_6f52c0();                        // 0x6f52c0
void InitTrains();                         // 0x7077a0
void Func_463900();                        // 0x463900
void Func_4634c0();                        // 0x4634c0
void RemoveAllObjGroups_734c30();          // 0x734c30
void Func_734fa0();                        // 0x734fa0
void Func_486710();                        // 0x486710
void RestoreScriptObjects();               // 0x486750
void Func_56d0b0();                        // 0x56d0b0
void Func_57d5d0();                        // 0x57d5d0
void Func_57a690();                        // 0x57a690
void RemoveAllStreamedModels_40f760();     // 0x40f760
void Func_5a1eb0();                        // 0x5a1eb0
void Func_49f480();                        // 0x49f480
void Func_43cd50();                        // 0x43cd50
void Func_43d0e0();                        // 0x43d0e0
void DraftCall_6254e0();                   // 0x6254e0
void Func_74f780();                        // 0x74f780
void Func_585a50();                        // 0x585a50
void ShutdownEntryExitsLevel_443870();     // 0x443870
void DraftCall_4a15d0();                   // 0x4a15d0
void DraftCall_4a30a0();                   // 0x4a30a0
void Func_4a2f00();                        // 0x4a2f00
void RemoveUnusedBuildingModels_409750();  // 0x409750
void Func_578c80();                        // 0x578c80
void InitWeaponEffects();                  // 0x775da0
void Func_6ffb30();                        // 0x6ffb30
void Func_636c50();                        // 0x636c50
void DraftCall_77aa40();                   // 0x77aa40
void StreamingDisableTimer();              // 0x57a8b0
void LoadCollisionAroundCamera_410790();   // 0x410790
void Func_5b5120();                        // 0x5b5120
void DraftCall_75a0a0();                   // 0x75a0a0
void Func_5f76c0();                        // 0x5f76c0
void Func_5f6750();                        // 0x5f6750
void DraftCall_705b50();                   // 0x705b50
void Func_72a5d0();                        // 0x72a5d0
void InitialiseGarageAudio();              // 0x44a090
void DraftCall_4a3000();                   // 0x4a3000
void DraftCall_76d640();                   // 0x76d640
void Func_569200();                        // 0x569200
void Func_57d250();                        // 0x57d250
void ShutdownEntryExits_4437b0();          // 0x4437b0
void ShutdownModelInfos_4d05e0();          // 0x4d05e0
void ShutdownAnimManager_4de2f0();         // 0x4de2f0
void ReleaseCutsceneAnimTable();           // 0x4dfff0
void Func_4d2a50();                        // 0x4d2a50
void Func_4d2ab0();                        // 0x4d2ab0
void DraftCall_5a2c00();                   // 0x5a2c00
void ShutdownStreaming_408850();           // 0x408850
void DraftCall_7666a0();                   // 0x7666a0
void ShutdownCollision_414960();           // 0x414960
void Func_720110();                        // 0x720110
void Func_72b3b0();                        // 0x72b3b0
void Func_7465f0();                        // 0x7465f0
void Func_72f4a0();                        // 0x72f4a0
void ShutdownSkidmarks();                  // 0x74c920
void ShutdownWeaponEffects();              // 0x775eb0
void Func_578c70();                        // 0x578c70
void FlushAllGroups_617520();              // 0x617520
void DraftCall_6551a0();                   // 0x6551a0
void Func_4b3c00();                        // 0x4b3c00
void Func_4b3a70();                        // 0x4b3a70
void DraftCall_567600();                   // 0x567600
void Func_5f1850();                        // 0x5f1850
void Func_5f39b0();                        // 0x5f39b0
void Func_4d1690();                        // 0x4d1690
void DraftCall_70a9a0();                   // 0x70a9a0
void Func_7324c0();                        // 0x7324c0
void Func_732f00();                        // 0x732f00
void Func_6a5970();                        // 0x6a5970
void Func_46ab90();                        // 0x46ab90
void SyncAllChannels();                    // 0x406730
void DraftCall_764c70();                   // 0x764c70
int DraftCall_637980(int a1);              // 0x637980
int DraftCall_8031a0(int a1, char* a2);    // 0x8031a0
int DraftCall_836f90(int a1);              // 0x836f90
void DraftCall_785710(int scene, int cam); // 0x785710
float DraftCall_755250();                  // 0x755250
void RenderPlaneTrails_734590();           // 0x734590
void DraftCall_541b60(const char* str);    // 0x541b60

// 0x5491a0
void CFire::Draft_5491a0(void* pos, void* mat) {
    char* self = (char*)this;
    if (this->field_24 != 0) {
        ((CFxSystem*)(this->field_24))->Kill();
        this->field_24 = 0;
    }
    int fx;
    if (this->field_1c <= 1.0f) {
        fx = (intptr_t)gFxManager.CreateFxSystemByName("fire", (CVector*)pos, (RwMatrix_fx*)mat, 1);
    } else {
        if (2.0f < this->field_1c)
            fx = (intptr_t)gFxManager.CreateFxSystemByName("fire_large", (CVector*)pos, (RwMatrix_fx*)mat, 1);
        else
            fx = (intptr_t)gFxManager.CreateFxSystemByName("fire_med", (CVector*)pos, (RwMatrix_fx*)mat, 1);
    }
    this->field_24 = fx;
    if (fx != 0) {
        ((CFxSystem*)fx)->Play();
    }
}

// 0x549520
bool CDraft_5483f0::Draft_549520(short slot) {
    unsigned char* self = (unsigned char*)this;
    return (self[slot * 0x28] & 1) ? false : true;
}

// 0x549560
void CDraft_5483f0::Draft_549560() {
    unsigned char* p = (unsigned char*)this;
    for (int i = 0; i < 0x3c; i++, p += 0x28) {
        unsigned char flags = *p;
        if (flags & 2) {
            flags &= 0xfd;
            *p = flags;
            if (flags & 1) {
                *(int*)(p + 0x18) = 0;
                *p = (flags & 0xf6) | 0x10;
                if (*(int*)(p + 0x24) != 0) {
                    ((CFxSystem*)(*(int*)(p + 0x24)))->Kill();
                    *(int*)(p + 0x24) = 0;
                }
                int ent = *(int*)(p + 0x10);
                if (ent != 0) {
                    unsigned char t = *(unsigned char*)(ent + 0x36) & 7;
                    if (t == 3)
                        *(int*)(ent + 0x730) = 0;
                    else if (t == 2)
                        *(int*)(ent + 0x490) = 0;
                    if (*(int*)(p + 0x10) != 0)
                        ((CEntity*)(*(int*)(p + 0x10)))->CleanUpOldReference((void**)(p + 0x10));
                    *(int*)(p + 0x10) = 0;
                }
            }
        }
    }
}

// 0x549640
int CDraft_5483f0::Draft_549640(CVector* pos, float radius) {
    unsigned char* p = (unsigned char*)this;
    int count = 0;
    int i = 0x3c;
    do {
        if ((*p & 1) && !(*p & 2)) {
            volatile float px = pos->x;
            volatile float py = pos->y;
            volatile float ex = *(float*)(p + 4);
            volatile float ey = *(float*)(p + 8);
            float dx = ex - px;
            float dy = ey - py;
            if (sqrtf(dx * dx + dy * dy) <= radius)
                count++;
        }
        p += 0x28;
    } while (--i != 0);
    return count;
}

// 0x5499a0
void CDraft_5483f0::Draft_5499a0() {
    unsigned char* p = (unsigned char*)this;
    for (int i = 0; i < 0x3c; i++, p += 0x28) {
        if ((*p & 1) && *(int*)(p + 0x24) != 0) {
            gFxManager.DestroyFxSystem((CFxSystem*)(*(int*)(p + 0x24)));
            *(int*)(p + 0x24) = 0;
        }
    }
}

struct CFireFx_5499e0 { // one 0x28 fire record, as the inlined start of Draft_5491a0 sees it
    char pad[0x18];
    float size;
    int pad2;
    int fx;
};
static __forceinline void StartFx_5499e0(CFireFx_5499e0* f, void* pos) {
    if (f->fx != 0) {
        ((CFxSystem*)f->fx)->Kill();
        f->fx = 0;
    }
    int fx;
    if (1.0f < f->size) {
        if (gDraft_8a1f38 < f->size)
            fx = (intptr_t)gFxManager.CreateFxSystemByName("fire_large", (CVector*)pos, (RwMatrix_fx*)0, 1);
        else
            fx = (intptr_t)gFxManager.CreateFxSystemByName("fire_med", (CVector*)pos, (RwMatrix_fx*)0, 1);
    } else {
        fx = (intptr_t)gFxManager.CreateFxSystemByName("fire", (CVector*)pos, (RwMatrix_fx*)0, 1);
    }
    f->fx = fx;
    if (fx != 0)
        ((CFxSystem*)fx)->Play();
}
// 0x5499e0
void CDraft_5483f0::Draft_5499e0() {
    unsigned char* p = (unsigned char*)this;
    int i = 0x3c;
    do {
        if ((*p & 1) && *(int*)(p + 0x24) == 0)
            StartFx_5499e0((CFireFx_5499e0*)(p + 4), p + 4);
        p += 0x28;
    } while (--i);
}

// 0x549b00
void CDraft_5483f0::Draft_549b00() {
    int* piVar4 = (int*)((unsigned char*)this + 0x10);
    int n = 0x3c;
    do {
        unsigned char* fl = (unsigned char*)(piVar4 - 4);
        *fl &= 0xfd;
        unsigned char b = *fl;
        if (b & 1) {
            int fx = piVar4[5];
            piVar4[2] = 0;
            *fl = b & 0xf6 | 0x10;
            if (fx != 0) {
                ((CFx_549*)fx)->Kill();
                piVar4[5] = 0;
            }
            int ent = piVar4[0];
            if (ent != 0) {
                unsigned char t = *(unsigned char*)(ent + 0x36) & 7;
                if (t == 3)
                    *(int*)(ent + 0x730) = 0;
                else if (t == 2)
                    *(int*)(ent + 0x490) = 0;
                if (piVar4[0] != 0)
                    ((CRefList_549*)piVar4[0])->RemoveReference(piVar4);
                piVar4[0] = 0;
            }
        }
        piVar4 += 10;
    } while (--n != 0);
}

// 0x549b70
unsigned char* CDraft_5483f0::Draft_549b70(char force) {
    unsigned char* base = (unsigned char*)this;
    for (int i = 0; i < 0x3c; i++) {
        if ((base[i * 0x28] & 3) == 0)
            return base + i * 0x28;
    }
    if (force) {
        for (int i = 0; i < 0x3c; i++) {
            unsigned char* p = base + i * 0x28;
            if (((base[i * 0x28] & 2) == 0) || ((base[i * 0x28] & 0x10) == 0)) {
                base[i * 0x28] &= 0xfd;
                if (base[i * 0x28] & 1) {
                    *(int*)(p + 0x18) = 0;
                    base[i * 0x28] = (base[i * 0x28] & 0xf6) | 0x10;
                    if (*(int*)(p + 0x24) != 0) {
                        ((CFxSystem*)(*(int*)(p + 0x24)))->Kill();
                        *(int*)(p + 0x24) = 0;
                    }
                    int ent = *(int*)(p + 0x10);
                    if (ent != 0) {
                        unsigned char t = *(unsigned char*)(ent + 0x36) & 7;
                        if (t == 3)
                            *(int*)(ent + 0x730) = 0;
                        else if (t == 2)
                            *(int*)(ent + 0x490) = 0;
                        if (*(int*)(p + 0x10) != 0)
                            ((CEntity*)(*(int*)(p + 0x10)))->CleanUpOldReference((void**)(p + 0x10));
                        *(int*)(p + 0x10) = 0;
                    }
                }
                return p;
            }
        }
    }
    return 0;
}

// 0x549c30
unsigned char* CDraft_5483f0::Draft_549c30(float x, float y, float z, float size, int a5, void* creator, int time, char gen, int) {
    float waterZ = 0.0f;
    if (GetWaterLevelNoWaves_722bc0(x, y, z, &waterZ, 0, 0) && z < waterZ)
        return 0;
    unsigned char* base = (unsigned char*)this;
    for (int i = 0; i < 0x3c; i++) {
        if ((base[i * 0x28] & 3) == 0) {
            CFire* p = (CFire*)(base + i * 0x28);
            *(unsigned char*)p = (*(unsigned char*)p & 0xfd) | 0x15;
            p->field_4 = x;
            p->field_8 = y;
            p->field_c = z;
            int now = gDraft_c0fd74;
            int rnd = BranchBulkCall_853e0c();
            float fTime = (float)time;
            if (time < 0)
                fTime += 4.2949673e+09f;
            float fNow = (float)now;
            if (now < 0)
                fNow += 4.2949673e+09f;
            p->field_18 = (int)(fNow + fTime * (((float)rnd / (float)32767.0) * (float)0.2999999523162842 + (float)1.0));
            if ((*(int*)&p->field_10) != 0)
                ((CEntity*)((*(int*)&p->field_10)))->CleanUpOldReference((void**)((char*)p + 0x10));
            *(unsigned char*)p &= 0xf7;
            (*(int*)&p->field_10) = 0;
            if ((*(int*)&p->field_14) != 0)
                ((CEntity*)((*(int*)&p->field_14)))->CleanUpOldReference((void**)((char*)p + 0x14));
            (*(void**)&p->field_14) = creator;
            int g = (int)gen;
            if (gDraft_bffbb0 <= gen)
                g = gDraft_bffbb0;
            ((unsigned char*)p)[0x20] = (unsigned char)g;
            p->field_1c = 1.0f;
            if (creator != 0)
                ((CEntity*)creator)->RegisterReference((void**)((char*)p + 0x14));
            ((CFire*)p)->Draft_5491a0((char*)p + 4, 0);
            return (unsigned char*)p;
        }
    }
    return 0;
}

// 0x549da0
unsigned char* CDraft_5483f0::Draft_549da0(int entity, int creator, float size, int a4, int time, unsigned char gen) {
    unsigned char t = *(unsigned char*)(entity + 0x36) & 7;
    if (t == 3) {
        if (*(int*)(entity + 0x730) != 0)
            return 0;
        if (!((CPed*)entity)->Func_5ff670())
            return 0;
        if (*(unsigned int*)(entity + 0x40) & 0x80000)
            return 0;
    } else if (t == 2) {
        if (*(int*)(entity + 0x490) != 0)
            return 0;
        if (*(int*)(entity + 0x590) == 0 && (unsigned int)((CUnk_6f3e47*)(entity + 0x5a0))->Func_6f55c0() > 0xe0)
            return 0;
        if (*(unsigned int*)(entity + 0x40) & 0x80000)
            return 0;
    } else if (t == 4 && *(int*)(entity + 0x164) != 0) {
        return 0;
    }
    unsigned char* base = (unsigned char*)this;
    int i = 0;
    while ((base[i * 0x28] & 3) != 0) {
        i++;
        if (i >= 0x3c)
            return 0;
    }
    CFire* p = (CFire*)(base + i * 0x28);
    t = *(unsigned char*)(entity + 0x36) & 7;
    if (t == 3) {
        *(unsigned char**)(entity + 0x730) = (unsigned char*)p;
        FindPlayerPed_54a2(-1);
        if (creator != 0) {
            if (*(int*)(entity + 0x598) == 6)
                ReportCrime(0xe, (CEntity*)entity, (CPed*)creator);
            else
                ReportCrime(0xd, (CEntity*)entity, (CPed*)creator);
        }
    } else if (t == 2) {
        *(unsigned char**)(entity + 0x490) = (unsigned char*)p;
        if (creator != 0)
            ReportCrime(0xf, (CEntity*)entity, (CPed*)creator);
    } else if (t == 4) {
        *(unsigned char**)(entity + 0x164) = (unsigned char*)p;
    }
    float* pos = *(int*)(entity + 0x14) ? (float*)(*(int*)(entity + 0x14) + 0x30) : (float*)(entity + 4);
    p->field_1c = 1.0f;
    p->field_4 = pos[0];
    p->field_8 = pos[1];
    *(unsigned char*)p = (*(unsigned char*)p & 0xf5) | 0x11;
    p->field_c = pos[2];
    if (((*(unsigned char*)(entity + 0x36) & 7) == 3) && ((CPed*)entity)->IsPlayer()) {
        p->field_18 = gDraft_c0fd74 + 0x91d;
    } else if ((*(unsigned char*)(entity + 0x36) & 7) == 2) {
        p->field_18 = RandomRange(0, 1000) + 3000 + gDraft_c0fd74;
    } else {
        p->field_18 = RandomRange(0, 1000) + gDraft_c0fd74 + time;
    }
    if ((*(int*)&p->field_10) != 0)
        ((CEntity*)((*(int*)&p->field_10)))->CleanUpOldReference((void**)((char*)p + 0x10));
    (*(int*)&p->field_10) = entity;
    ((CEntity*)entity)->RegisterReference((void**)((char*)p + 0x10));
    if ((*(int*)&p->field_14) != 0)
        ((CEntity*)((*(int*)&p->field_14)))->CleanUpOldReference((void**)((char*)p + 0x14));
    (*(int*)&p->field_14) = creator;
    if (creator != 0)
        ((CEntity*)creator)->RegisterReference((void**)((char*)p + 0x14));
    *(unsigned char*)p |= 4;
    if (gDraft_bffbb0 <= (char)gen)
        gen = (unsigned char)gDraft_bffbb0;
    ((unsigned char*)p)[0x20] = gen;
    ((CFire*)p)->Draft_5491a0((char*)p + 4, 0);
    return (unsigned char*)p;
}

// 0x549fb0
int CDraft_5483f0::Draft_549fb0(float* pos, int entity, int a3, int a4, char gen, int size) {
    if (entity != 0) {
        unsigned char t = *(unsigned char*)(entity + 0x36) & 7;
        if (t == 3) {
            unsigned char* f = *(unsigned char**)(entity + 0x730);
            if (f != 0) {
                *f &= 0xfd;
                ((CUnk_549a70*)f)->Func_549220();
            }
        } else if (t == 2) {
            unsigned char* f = *(unsigned char**)(entity + 0x490);
            if (f != 0) {
                *f &= 0xfd;
                ((CUnk_549a70*)f)->Func_549220();
            }
            if (*(int*)(entity + 0x590) == 0 && (unsigned int)((CUnk_6f3e47*)(entity + 0x5a0))->Func_6f55c0() > 0xe0)
                ((CUnk_6f53d0*)(entity + 0x5a0))->Func_6f55a0(0xd7);
        }
    }
    CFire* p = (CFire*)Draft_549b70(1);
    if (p == 0)
        return -1;
    *(unsigned char*)p |= 7;
    p->field_4 = pos[0];
    p->field_8 = pos[1];
    *(unsigned char*)p = (*(unsigned char*)p & 0xf7) | 0x10;
    p->field_c = pos[2];
    int g = (int)gen;
    if (gDraft_bffbb0 <= gen)
        g = gDraft_bffbb0;
    ((unsigned char*)p)[0x20] = (unsigned char)g;
    if ((*(int*)&p->field_10) != 0)
        ((CEntity*)((*(int*)&p->field_10)))->CleanUpOldReference((void**)((char*)p + 0x10));
    (*(int*)&p->field_10) = entity;
    if (entity != 0)
        ((CEntity*)entity)->RegisterReference((void**)((char*)p + 0x10));
    if ((*(int*)&p->field_14) != 0)
        ((CEntity*)((*(int*)&p->field_14)))->CleanUpOldReference((void**)((char*)p + 0x14));
    (*(int*)&p->field_14) = 0;
    p->field_1c = (float)size;
    float localPos[3] = {0.0f, 0.0f, 0.0f};
    float* fxPos = pos;
    bool createFx = true;
    if (entity != 0) {
        unsigned char t = *(unsigned char*)(entity + 0x36) & 7;
        if (t == 3) {
            *(unsigned char**)(entity + 0x730) = (unsigned char*)p;
            float* ep = *(int*)(entity + 0x14) ? (float*)(*(int*)(entity + 0x14) + 0x30) : (float*)(entity + 4);
            localPos[0] = ep[0];
            localPos[1] = ep[1];
            localPos[2] = ep[2];
            fxPos = localPos;
        } else if (t == 2) {
            *(unsigned char**)(entity + 0x490) = (unsigned char*)p;
            float* ep = *(int*)(entity + 0x14) ? (float*)(*(int*)(entity + 0x14) + 0x30) : (float*)(entity + 4);
            localPos[0] = ep[0];
            localPos[1] = ep[1];
            localPos[2] = ep[2];
            fxPos = localPos;
        } else {
            createFx = false;
        }
    }
    if (createFx)
        ((CFire*)p)->Draft_5491a0(fxPos, 0);
    return GetScriptThingHandle_488ad0(((intptr_t)p - (intptr_t)this) / 0x28, 5);
}

// 0x54a170
char Draft_54a170(CVector pos, int gen, int a5, char script, float dist) {
    char ret = 0;
    unsigned char* cell = gDraft_bfee48 + (((int)pos.x & 0x1f) << 5) + ((int)pos.y & 0x1f);
    if (*cell != 0)
        return ret;
    int freeCount = 0;
    for (int p = (intptr_t)gDraft_bff250; p < (intptr_t)gDraft_bff250 + 0x3c * 0x28; p += 0x28) {
        if ((*(unsigned char*)p & 1) == 0 && ++freeCount >= 6)
            goto found;
    }
    return 0;
found:
    float colBuf[11];
    float hitZ = pos.z - dist;
    CVector startPos = pos;
    if (!ProcessVerticalLine(&startPos, hitZ, colBuf, (CEntity**)&hitZ, 1, 0, 0, 0, 0, 0, 0))
        return 0;
    ret = script;
    startPos.z = colBuf[2];
    *cell = 6;
    unsigned char* f = ((CDraft_5483f0*)gDraft_bff250)->Draft_549c30(startPos.x, startPos.y, startPos.z, gDraft_8a38d4, 1, 0, 20000, gen, ret == 0);
    if (!f)
        return 0;
    *f = ((ret & 1) << 1) | (*f & 0xed);
    return 1;
}

// 0x54ba50
void Draft_54ba50() {
    ((CDraftThis_54ba50*)&gCamera_54b9e0)->Call_5d99d0();
    Func_443e60();
    Func_446780();
    Func_57add0();
    ((CDraftThis_54ba50*)&gCamera_54b9e0)->Call_5d99d0();
    ((CDraftThis_54ba50*)&gCamera_54b9e0)->Call_518880(gDraft_ca3da8);
    ClearSkidmarks();
    Func_75cad0();
    Func_638000();
    Func_57abf0();
    Func_6cc7e0();
    Func_464ef0();
    Func_740290();
    gDraft_c100bb = 0;
    Func_5948e0();
    InitRadar();
    DraftCall_4225b0();
    ((CDraftThis_54ba50*)&gPathsForShutdown)->Call_451fa0();
    Func_5d8f70(0);
    Func_5d95f0();
    Func_734230(gDraft_8a30c8);
    gDraft_ccef24 = gDraft_8a2010;
    gDraft_bffbe4 = 0;
    Func_5fac50();
    Func_76d610();
    InitPopulation();
    int* p = gDraft_c100d0;
    for (int n = 2; n != 0; n--) {
        ((CPlayerInfo_562*)p)->Clear();
        p += 100;
    }
    gDraft_c100bc = 0;
    InitLights();
    gDraft_bffc15 = 0;
    gDraft_bffc14 = 0;
    InitScripts();
    Func_59f350();
    Func_5fa680();
    Func_57a5b0();
    Func_53ae90(1000);
    Func_6f45e0();
    Func_6f8e10();
    InitObjGroups();
    Func_43f6f0();
    InitStats();
    InitGarages();
    InitRoadBlocks();
    Func_407fb0(0);
    InitCheckpoints();
    Func_56bed0();
    InitScriptSounds();
    DraftCall_624350();
    Func_45dbd0();
    ((CUnk_bff250*)gDraft_bff250)->Init();
    ((CDraftThis_54ba50*)&gInteriorMgr)->Call_5de7d0();
    ((CDraftThis_54ba50*)&g_c44d20)->Call_5bb1f0();
    ((CDraftThis_54ba50*)&g_cba5c8)->Call_71e6d0();
    ((CDraftThis_54ba50*)&gRealTimeShadows)->Call_745ea0();
    ReleasePedSlots_40c220();
    ((CAudioEngine*)&gAudio_93c998_54e9)->ResetStatistics();
    if (gDraft_c33998 == 0) {
        Func_6f52c0();
        Func_469dd0();
        ProcessScripts();
        ((CDraftThis_54ba50*)&gCamera_54b9e0)->Call_5397c0();
        InitTrains();
    }
    GetPad(0)->Clear(1, 1);
    GetPad(1)->Clear(1, 1);
}

// 0x54c010
bool Draft_54c010(int param_1, char param_2) {
    int p = *(int*)(param_1 + 0x2c);
    if (p == 0)
        return 0;
    if ((*(unsigned char*)(param_1 + 0x29) & 2) == 0) {
        if (*(int*)(p + 8) != 0) {
            gDraft_bffbb4++;
            int n = BulkCall_778760(*(int*)(p + 8));
            if (n != *(int*)(p + 8)) {
                *(int*)(p + 8) = n;
                if (param_2)
                    return 1;
            }
        }
        if (*(int*)(p + 0x10) != 0) {
            gDraft_bffbb4++;
            int n = BulkCall_778760(*(int*)(p + 0x10));
            if (n != *(int*)(p + 0x10)) {
                *(int*)(p + 0x10) = n;
                if (param_2)
                    return 1;
            }
        }
        if (*(int*)(p + 0xc) != 0) {
            gDraft_bffbb4++;
            int n = BulkCall_778760(*(int*)(p + 0xc));
            if (n != *(int*)(p + 0xc)) {
                *(int*)(p + 0xc) = n;
                if (param_2)
                    return 1;
            }
        }
        if (*(int*)(p + 0x14) != 0) {
            gDraft_bffbb4++;
            int n = BulkCall_778760(*(int*)(p + 0x14));
            if (n != *(int*)(p + 0x14)) {
                *(int*)(p + 0x14) = n;
                if (param_2)
                    return 1;
            }
        }
        if (Func_54bfe0((int*)(p + 0x18)) && param_2)
            return 1;
    } else {
        CColData_414* n = (CColData_414*)(intptr_t)(BulkCall_778760(p));
        if (((int)(intptr_t)n) != p) {
            *(int*)(param_1 + 0x2c) = ((int)(intptr_t)n);
            int diff = ((int)(intptr_t)n) - p;
            if (*(int*)(((int)(intptr_t)n) + 8) != 0) *(int*)(((int)(intptr_t)n) + 8) += diff;
            if (*(int*)(((int)(intptr_t)n) + 0xc) != 0) *(int*)(((int)(intptr_t)n) + 0xc) += diff;
            if (*(int*)(((int)(intptr_t)n) + 0x10) != 0) *(int*)(((int)(intptr_t)n) + 0x10) += diff;
            if (*(int*)(((int)(intptr_t)n) + 0x14) != 0) *(int*)(((int)(intptr_t)n) + 0x14) += diff;
            if (*(int*)(((int)(intptr_t)n) + 0x18) != 0) *(int*)(((int)(intptr_t)n) + 0x18) += diff;
            if (*(int*)(((int)(intptr_t)n) + 0x1c) != 0) {
                int* link = (int*)((CColData_414*)((int)(intptr_t)n))->GetPlanesLink();
                *link = ((int)(intptr_t)n);
            }
            p = ((int)(intptr_t)n);
            if (param_2)
                return 1;
        }
    }
    if (*(int*)(p + 0x1c) != 0) {
        gDraft_bffbb4++;
        int n = BulkCall_778760(*(int*)(p + 0x1c));
        if (n != *(int*)(p + 0x1c)) {
            *(int*)(p + 0x1c) = n;
            if (param_2)
                return 1;
        }
    }
    return 0;
}

// 0x54c1f0
bool Draft_54c1f0(int param_1, char param_2) {
    int mi = gDraft_b12818[*(short*)(param_1 + 0x22)];
    int res = ((int(__thiscall*)(int))(*(int*)(*(int*)mi + 4)))(mi);
    if (res == 0)
        return false;
    int rw = *(int*)(param_1 + 0x18);
    if (*(short*)(res + 8) <= 1) {
        int geom = *(int*)(res + 0x1c);
        int moved = Func_54c190(*(int*)(geom + 0x18));
        if (moved != 0) {
            if (*(int*)(rw + 0x18) == *(int*)(geom + 0x18))
                *(int*)(rw + 0x18) = moved;
            *(int*)(geom + 0x18) = moved;
            if (param_2)
                return true;
        }
    }
    return false;
}

// The thiscall targets of Draft_54c3a0: ecx = the global object (address comments on each).
class CDraftThis_54c3a0 {
public:
    void Call_5adf70(); // 0x5adf70
    void Call_5bb340(); // 0x5bb340
    void Call_71e710(); // 0x71e710
    void Call_5882f0(); // 0x5882f0
    void Call_4a5080(); // 0x4a5080
    void Call_5b55e0(); // 0x5b55e0
    void Call_635040(); // 0x635040
    void Call_635ea0(); // 0x635ea0
    void Call_746170(); // 0x746170
};
extern char gDraft_c3c788; // 0xc3c788
extern char gDraft_c44d20; // 0xc44d20
extern char gDraft_cba5c8; // 0xcba5c8
extern char gDraft_c33938; // 0xc33938
extern int gDraft_b125e0;  // 0xb125e0
extern char gDraft_c41308; // 0xc41308
extern char gDraft_c9d5c8; // 0xc9d5c8
extern char gDraft_ca21e0; // 0xca21e0
extern char gDraft_cdb260; // 0xcdb260

// 0x54c3a0
void Draft_54c3a0() {
    Func_764d40(0);
    Func_45dcc0();
    Func_463900();
    Func_4634c0();
    Func_734fa0();
    char* p = (char*)gDraft_c100d0;
    int i = 2;
    do {
        ((CPlayerInfo_562*)p)->Clear();
        p += 0x190;
    } while (--i != 0);
    memset(gDraft_c30938, 0, 100);
    Func_486710();
    RestoreScriptObjects();
    ((CDraftThis_54c3a0*)&gDraft_c3c788)->Call_5adf70();
    ((CDraftThis_54c3a0*)&gDraft_c44d20)->Call_5bb340();
    ((CDraftThis_54c3a0*)&gDraft_cba5c8)->Call_71e710();
    Func_56d0b0();
    Func_57d5d0();
    ResetGameLogicState(0);
    Func_57a690();
    RemoveAllStreamedModels_40f760();
    Func_5a1eb0();
    ((CDraftThis_54c3a0*)&gDraft_c33938)->Call_5882f0();
    Func_49f480();
    Func_43cd50();
    Func_43d0e0();
    DraftCall_6254e0();
    Func_74f780();
    ((CDraft_5483f0*)gDraft_bff250)->Draft_549b00();
    ((CDraftThis_54c3a0*)&gDraft_b125e0)->Call_4a5080();
    ((CDraftThis_54c3a0*)&gDraft_c41308)->Call_5b55e0();
    ((CDraftThis_54c3a0*)&gDraft_c9d5c8)->Call_635040();
    ((CDraftThis_54c3a0*)&gDraft_ca21e0)->Call_635ea0();
    ((CDraftThis_54c3a0*)&gDraft_cdb260)->Call_746170();
    Func_585a50();
    ShutdownEntryExitsLevel_443870();
    DraftCall_4a15d0();
    DraftCall_4a30a0();
    Func_4a2f00();
    FindPlayerPed_54a2(0);
    *(char*)&gDraft_cb92e8 = 0;
}

struct CRGBA_54c4d0 {
    unsigned char r, g, b, a;
    CRGBA_54c4d0(unsigned char r, unsigned char g, unsigned char b, unsigned char a); // 0x72f340
};

// 0x54c4d0
void Draft_54c4d0() {
    bool flag;
    CRGBA_54c4d0 col(0xff, 0xff, 0xff, 0xff);
    Func_57a5b0();
    gDraft_c97e80 = 0;
    if (gDraft_c33998 != 0) {
        gObj_c33938.Func_58cfd0("FELD_WR", 1, 0);
        gObj_c33938.Func_58cfd0("FELD_WR", 1, 0);
        if (gDraft_c33998 != 0) {
            Func_636de0();
            RemoveUnusedBuildingModels_409750();
        }
    }
    Draft_54ba50();
    Func_578c80();
    InitWeaponEffects();
    Func_6ffb30();
    if (gDraft_c33998 != 0) {
        gDraft_c33998 = 0;
        Func_636c50();
        if (Func_5ed1d0(&flag)) {
            InitTrains();
        } else {
            for (int i = 0; i < 0x32; i++) {
                DraftCall_77aa40();
                if (flag)
                    gObj_c33938.Func_58cfd0("FES_LOC", 1, 0);
                else
                    gObj_c33938.Func_58cfd0("FED_LFL", 1, 0);
            }
            gDraft_bffbe0 = 0;
            gCamera_54b9e0.RestoreWithJumpCut(0, 0, 0);
            Draft_54c3a0();
            StreamingDisableTimer();
            Func_57a5b0();
            gDraft_c33998 = 0;
            Draft_54ba50();
            gDraft_bffbdc = 0;
            LoadCollisionAroundCamera_410790();
        }
    }
    StreamingEnableTimer();
    gAudio_93c998_54e9.ResetSoundEffects();
    gAudio_93c998_54e9.Restart();
    gAudio_93c998_54e9.SetMusicMasterVolume(gDraft_c33988);
    gAudio_93c998_54e9.SetEffectsMasterVolume(gDraft_c33987);
    gAudio_93c998_54e9.SetBassEnhanceOnOff(gDraft_c33989);
    gAudio_93c998_54e9.SetRadioAutoRetuneOnOff(gDraft_c33985);
    gAudio_93c998_54e9.InitialiseRadioStationID(gDraft_c3398a);
    Func_764d40(1);
}

// 0x54c7c0
bool Draft_54c7c0() {
    ((CDraftThis_54ba50*)&gDraft_c41308)->Call_5b5120();
    ((CDraftThis_54ba50*)&gInteriorMgr)->Call_5adf70();
    ((CDraftThis_54ba50*)&g_c44d20)->Call_5bb340();
    ((CDraftThis_54ba50*)&g_cba5c8)->Call_71e710();
    Func_764d40(0);
    DraftCall_75a0a0();
    Func_5f76c0();
    Func_5f6750();
    Func_56d0b0();
    Func_45dcc0();
    Func_463900();
    Func_4634c0();
    DraftCall_705b50();
    Func_72a5d0();
    Func_74f780();
    InitialiseGarageAudio();
    DraftCall_4a3000();
    Func_734fa0();
    DraftCall_76d640();
    DraftCall_6254e0();
    for (int* pi = gDraft_c100d0; (intptr_t)pi < (intptr_t)(gDraft_c100d0 + 200); pi += 100) {
        if (*pi != 0) {
            WorldRemove((CEntity*)*pi);
            if (*pi != 0)
                ((void(__thiscall*)(int, int))(**(int**)*pi))(*pi, 1);
            *pi = 0;
        }
        ((CPlayerInfo_562*)pi)->Clear();
    }
    Func_569200();
    Func_57d250();
    ShutdownEntryExits_4437b0();
    ((CDraftThis_54ba50*)&gDraft_b125e0)->Call_4a7bb0();
    ((CDraftThis_54ba50*)&gDraft_c9d5c8)->Call_635030();
    ((CDraftThis_54ba50*)&gDraft_ca21e0)->Call_635e30();
    ((CDraftThis_54ba50*)&gRealTimeShadows)->Call_746170();
    ShutdownModelInfos_4d05e0();
    ShutdownAnimManager_4de2f0();
    ReleaseCutsceneAnimTable();
    Func_4d2a50();
    Func_4d2ab0();
    DraftCall_5a2c00();
    ShutdownStreaming_408850();
    DraftCall_7666a0();
    ShutdownCollision_414960();
    Func_720110();
    Func_72b3b0();
    Func_7465f0();
    Func_72f4a0();
    ShutdownSkidmarks();
    ShutdownWeaponEffects();
    Func_578c70();
    ((CDraftThis_54ba50*)&gDraft_ca3e04)->Call_567f20();
    FlushAllGroups_617520();
    DraftCall_6551a0();
    Func_4b3c00();
    Func_4b3a70();
    DraftCall_567600();
    Func_5f1850();
    Func_5f39b0();
    Func_4d1690();
    DraftCall_70a9a0();
    Func_5f1850();
    Func_7324c0();
    Func_732f00();
    Func_5948e0();
    RemoveTxdSlot(gDraft_bffbb8);
    RemoveTxdSlot(FindTxdSlot("particle"));
    gDraft_ca5094 = 0;
    gDraft_ca5088 = 0;
    Func_6a5970();
    // inlined std::vector<void*>::erase(begin, end): memmove of the (empty) tail, then end = begin + count
    void** vfirst = (void**)gDraft_c9671c;
    void** vlast = (void**)gDraft_c96720;
    if (vfirst != vlast) {
        int vcount = (void**)gDraft_c96720 - vlast;
        memmove(vfirst, vlast, vcount * 4);
        gDraft_c96720 = vfirst + vcount;
    }
    Func_46ab90();
    Func_73b7d0();
    SyncAllChannels();
    DraftCall_764c70();
    return 1;
}

// 0x54ced0
float Draft_54ced0(float x1, float y1, float x2, float y2) {
    return (float)(GetRadianAngleBetweenPoints_54cae0(x1, y1, x2, y2) * gDraft_8a3e88);
}

// 0x54d990
bool Draft_54d990(int param_1, const char* param_2) {
    char buf[256];
    int txd = DraftCall_637980(param_1);
    int ok = 1;
    if (txd != 0) {
        strcpy(buf, param_2);
        if (DraftCall_8031a0(txd, buf) == 0)
            ok = 0;
        DraftCall_836f90(txd);
    }
    return ok;
}

// 0x54dcd0
int Draft_54dcd0(int param_1, int param_2, int param_3) {
    int prevCam = gDraft_ca3da8;
    gDraft_ca3da8 = param_1;
    Func_734240();
    DraftCall_785710(gDraft_ca3da4, gDraft_ca3da8);
    Func_766fe0((void*)gDraft_ca3da8);
    RwCameraClear((void*)gDraft_ca3da8, &gDraft_bfff40, 6);
    RsCameraBeginUpdate((void*)gDraft_ca3da8);
    gDraft_bfff24 = DraftCall_755250();
    float rect[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    gDraft_bfff43 = 0xff;
    gDraft_bfff47 = 0xff;
    if (0.0f <= gDraft_bfff24) {
        if (gDraft_bfff24 <= (float)gDraft_ca3db4) {
            rect[1] = gDraft_bfff24 + (float)4.0;
            rect[2] = (float)gDraft_ca3db0;
            if (param_3 == 1) {
                if (rect[2] <= rect[1])
                    rect[1] = rect[2];
                rect[3] = (float)-gDraft_ca3db4;
            } else if (rect[2] <= rect[1]) {
                rect[1] = rect[2];
            }
            gDraft_bfff46 = (unsigned char)gSkyBot[2];
            gDraft_bfff45 = (unsigned char)gSkyBot[1];
            gDraft_bfff44 = (unsigned char)gSkyBot[0];
            gDraft_bfff42 = (unsigned char)gSkyTop_c0f6c4[2];
            gDraft_bfff41 = (unsigned char)gSkyTop_c0f6c4[1];
            gDraft_bfff40 = (unsigned char)gSkyTop_c0f6c4[0];
            Func_757730(rect, &gDraft_bfff44, &gDraft_bfff44, &gDraft_bfff40, &gDraft_bfff40);
            gDraft_bfff40 = (unsigned char)gSkyBot[0];
            gDraft_bfff41 = (unsigned char)gSkyBot[1];
            gDraft_bfff42 = (unsigned char)gSkyBot[2];
            gDraft_bfff44 = (unsigned char)gSkyBot[0];
            gDraft_bfff45 = (unsigned char)gSkyBot[1];
            gDraft_bfff46 = (unsigned char)gSkyBot[2];
        } else {
            gDraft_bfff40 = (unsigned char)gSkyTop_c0f6c4[0];
            gDraft_bfff41 = (unsigned char)gSkyTop_c0f6c4[1];
            rect[2] = (float)gDraft_ca3db0;
            gDraft_bfff42 = (unsigned char)gSkyTop_c0f6c4[2];
            rect[1] = gDraft_bfff24;
            gDraft_bfff44 = (unsigned char)gSkyBot[0];
            gDraft_bfff45 = (unsigned char)gSkyBot[1];
            gDraft_bfff46 = (unsigned char)gSkyBot[2];
            Func_757730(rect, &gDraft_bfff44, &gDraft_bfff44, &gDraft_bfff40, &gDraft_bfff40);
        }
    } else {
        rect[2] = (float)gDraft_ca3db0;
        gDraft_bfff42 = (unsigned char)gSkyBot[2];
        rect[1] = (float)gDraft_ca3db4;
        gDraft_bfff46 = (unsigned char)gSkyBot[2];
        gDraft_bfff40 = (unsigned char)gSkyBot[0];
        gDraft_bfff41 = (unsigned char)gSkyBot[1];
        gDraft_bfff44 = (unsigned char)gSkyBot[0];
        gDraft_bfff45 = (unsigned char)gSkyBot[1];
        Func_757730(rect, &gDraft_bfff44, &gDraft_bfff44, &gDraft_bfff40, &gDraft_bfff40);
    }
    Func_7612a0();
    RwCameraSetFarClipPlane((void*)gDraft_ca3da8, gDraft_c0f6f0);
    *(int*)(gDraft_ca3da8 + 0x88) = gDraft_c0f6f4;
    RenderPlaneTrails_734590();
    RenderSky();
    Func_569a80();
    RenderCoronaReflections();
    Func_7612a0();
    RwCameraSetFarClipPlane((void*)gDraft_ca3da8, gDraft_c0f6f0);
    *(int*)(gDraft_ca3da8 + 0x88) = gDraft_c0f6f4;
    void (*setRenderState)(int, unsigned int) = *(void (**)(int, unsigned int))(gDraft_d23664 + 0x20);
    setRenderState(0xe, 1);
    setRenderState(0x10, 1);
    setRenderState(0xf, (((unsigned int)gSkyBot[0] | 0xffffff00u) << 8 | (unsigned int)gSkyBot[1]) << 8 | (unsigned int)gSkyBot[2]);
    Func_569b30();
    Func_7612a0();
    RenderWater();
    float f2 = gDraft_93fd5c * gDraft_93fd58;
    float nearClip = *(float*)(gDraft_ca3da8 + 0x80);
    float farClip = *(float*)(gDraft_ca3da8 + 0x84);
    float f1 = 0.0f;
    float camVal = gDraft_bfc754[(unsigned int)gDraft_bfc4a1 * 0x8e];
    if (camVal <= 0.0f)
        f1 = -camVal;
    f1 = (farClip - nearClip) * (((float)0.25 * f2 - f2) * f1 + f2);
    RwCameraSetNearClipPlane((void*)gDraft_ca3da8, nearClip + f1);
    RwCameraSetFarClipPlane((void*)gDraft_ca3da8, farClip + f1);
    UpdateStaticShadows();
    if (gDraft_ce9504 == 0) {
        RenderStaticShadows();
        if (gDraft_ce9504 == 0)
            RenderStoredShadows();
    }
    RwCameraSetNearClipPlane((void*)gDraft_ca3da8, nearClip);
    RwCameraSetFarClipPlane((void*)gDraft_ca3da8, farClip);
    RenderBirds();
    Func_73a930();
    Func_75bf50();
    Func_7531a0();
    Func_56cdc0();
    Func_45e5a0();
    if (gDraft_cb9044 != 0 || gDraft_b02d9c != 0) {
        Func_6f8f40();
        Func_6fc590();
        Func_499910();
        Func_6f8ff0();
    }
    RenderSkidmarks();
    RenderWeaponEffects();
    RenderFogEffect_73f370();
    Func_7342d0();
    gFx_54e.Func_4a4c00((void*)gDraft_bfcd9c, 0);
    RwCameraEndUpdate_822990((void*)gDraft_ca3da8);
    RemoveWorldCamera_54b((void*)gDraft_ca3da4, (void*)gDraft_ca3da8);
    gDraft_ca3da8 = prevCam;
    return param_1;
}

// 0x54f150
void Draft_54f150(int param_1, char* param_2) {
    bool neg = param_1 < 0;
    if (neg) {
        *param_2 = '-';
        param_1 = -param_1;
    }
    short digits = 1;
    short s = (short)param_1;
    while (s > 9) {
        s = (short)(s / 10);
        digits++;
    }
    short offset = neg ? 1 : 0;
    if (digits > 0) {
        char* p = param_2 + offset + digits - 1;
        int v = param_1;
        for (int i = digits; i != 0; i--) {
            *p-- = (char)(v % 10) + '0';
            v /= 10;
        }
    }
    param_2[offset + digits] = '\0';
}

// 0x54f200
void Draft_54f200(int param_1) {
    Draft_54f150(param_1, gDraft_bfffd0);
    DraftCall_541b60(gDraft_bfffd0);
}

// 0x54f220
void Draft_54f220(int param_1, int param_2) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    DraftCall_541b60(gDraft_bfffd0);
}

// 0x54f2b0
void Draft_54f2b0(int param_1, int param_2, int param_3) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_3, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    DraftCall_541b60(gDraft_bfffd0);
}

// 0x54f3a0
void Draft_54f3a0(int param_1, int param_2, int param_3, int param_4) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_3, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_4, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    DraftCall_541b60(gDraft_bfffd0);
}

// 0x54f4f0
void Draft_54f4f0(int param_1, int param_2, int param_3, int param_4, int param_5) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_3, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_4, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_5, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    DraftCall_541b60(gDraft_bfffd0);
}

// 0x54f6a0
void Draft_54f6a0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6) {
    Draft_54f150(param_1, gDraft_bfffd0);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_2, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_3, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_4, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_5, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    strcat(gDraft_bfffd0, "  ");
    Draft_54f150(param_6, gDraft_bfff50);
    strcat(gDraft_bfffd0, gDraft_bfff50);
    DraftCall_541b60(gDraft_bfffd0);
}

// 0x550910
bool CPad::Func_550910() {
    char* self = (char*)this;
    if (this->field_10e != 0)
        return false;
    switch ((*(unsigned short*)&this->field_10a)) {
        case 0:
        case 3:
            return ((*(short*)&this->pad_18[12]) != 0) && ((*(short*)&this->pad_44[16]) == 0);
        case 1:
            return ((*(short*)&this->pad_4[4]) != 0) && ((*(short*)&this->pad_30[8]) == 0);
        case 2:
            return ((*(short*)&this->pad_4[8]) != 0) && ((*(short*)&this->pad_30[12]) == 0);
        default:
            return false;
    }
}

// 0x5509a0
short CPad::Func_5509a0() {
    char* self = (char*)this;
    if (this->field_10e == 0) {
        int mode = (*(unsigned short*)&this->field_10a);
        if (mode >= 0) {
            if (mode > 2) {
                if (mode == 3 && (*(short*)&this->pad_4[8]) != 0)
                    return 1;
            } else {
                if ((*(short*)&this->pad_18[10]) != 0)
                    return 1;
                if (this->pad_110[12] == 0 && (*(short*)&this->pad_4[4]) != 0)
                    return 2;
            }
        }
    }
    return 0;
}

// 0x550b90
int CPad::Func_550b90(CPed* ped_) {
    int ped = (int)ped_;
    if (this->field_10e != 0)
        return 0;
    if (this->pad_110[11] != 0)
        return 0;
    bool useAlt = false;
    if (ped) {
        if (((CIntel*)(*(int*)&ped_->m_intelligence))->Func_61d310() != 0) {
            useAlt = true;
        } else {
            if (((CTaskMgr*)((*(int*)&ped_->m_intelligence) + 4))->GetSimplestActiveTask() != 0) {
                int task = (intptr_t)((CTaskMgr*)((*(int*)&ped_->m_intelligence) + 4))->GetSimplestActiveTask();
                int* vt = *(int**)task;
                if (((int(__thiscall*)(int))vt[4])(task) == 0x3fe)
                    useAlt = true;
            }
            if (!useAlt && ((intptr_t)ped_->m_attachedTo) != 0)
                useAlt = true;
        }
    }
    if (this->pad_110[12] != 0)
        useAlt = false;
    int r = 0;
    switch ((*(unsigned short*)&this->field_10a)) {
        case 0:
        case 1:
            r = (int)(*(short*)&this->pad_18[10]);
            if (useAlt)
                r += (int)(*(short*)&this->pad_4[4]);
            break;
        case 2:
            return (int)(*(short*)&this->pad_18[8]);
        case 3:
            r = (int)(*(short*)&this->pad_4[8]);
            break;
    }
    return r;
}

// 0x5510e0
bool CPad::Func_5510e0() {
    char* self = (char*)this;
    if (this->field_10e != 0)
        return false;
    int mode = (*(unsigned short*)&this->field_10a);
    if (mode >= 0) {
        if (mode > 2) {
            if (mode == 3)
                return ((*(short*)&this->pad_4[4]) != 0) && ((*(short*)&this->pad_30[8]) == 0);
        } else {
            return ((*(short*)&this->pad_4[8]) != 0) && ((*(short*)&this->pad_30[12]) == 0);
        }
    }
    return false;
}

// 0x551560
bool CPad::Func_551560() {
    char* self = (char*)this;
    if (this->field_10e != 0)
        return false;
    switch ((*(unsigned short*)&this->field_10a)) {
        case 0:
        case 1:
        case 3:
            return ((*(short*)&this->pad_4[6]) != 0) || ((*(short*)&this->pad_18[4]) != 0);
        case 2:
            return (*(short*)&this->pad_18[6]) ? true : false;
        default:
            return false;
    }
}

// 0x5515b0
bool CPad::Func_5515b0() {
    char* self = (char*)this;
    if (this->field_10e != 0)
        return false;
    switch ((*(unsigned short*)&this->field_10a)) {
        case 0:
        case 1:
        case 3:
            return ((*(short*)&this->pad_4[10]) != 0) || ((*(short*)&this->pad_18[8]) != 0);
        case 2:
            return (*(short*)&this->pad_18[4]) ? true : false;
        default:
            return false;
    }
}

// 0x551600
unsigned short CDraft_5483f0::Draft_551600(int ped) {
    short* self = (short*)this;
    if (self[0x87] == 0) {
        short s3, s2;
        if (gDraft_940014 != 0) {
            s3 = self[2];
            s2 = self[0];
        } else {
            s3 = self[0];
            s2 = self[2];
        }
        // the original compares in both branches (the condition is not merged)
        if (gDraft_bfc063 == 0) {
            if (gDraft_c007a3 != 0) {
                if (ped != 0 && *(int*)(ped + 0xfc) != 0) {
                    if (fabsf((float)s2) > fabsf((float)s3))
                        s3 = s2;
                }
            } else {
                if (fabsf((float)s2) > fabsf((float)s3))
                    s3 = s2;
            }
        }
        float f = (float)s3;
        if (fabsf(f) > 35.0f) {
            float g = (float)(f > 0.0f ? f - 35.0 : f + 35.0);
            return (unsigned short)(int)(g * 1.376344084739685);
        }
    }
    return 0;
}

// 0x551700
short CDraft_5483f0::Draft_551700(int ped) {
    short* self = (short*)this;
    if (self[0x87] == 0) {
        short s3, s2;
        if (gDraft_940014 != 0) {
            s3 = self[3];
            s2 = self[1];
        } else {
            s3 = self[1];
            s2 = self[3];
        }
        // the original compares in both branches (the condition is not merged)
        if (gDraft_bfc063 == 0) {
            if (gDraft_c007a3 != 0) {
                if (ped != 0 && *(int*)(ped + 0xfc) != 0) {
                    if (fabsf((float)s2) > fabsf((float)s3))
                        s3 = s2;
                }
            } else {
                if (fabsf((float)s2) > fabsf((float)s3))
                    s3 = s2;
            }
        }
        if (gDraft_c007a2 != 0)
            s3 = -s3;
        float f = (float)(int)s3;
        if (fabsf(f) > 35.0f) {
            float g = (float)(f > 0.0f ? f - 35.0 : f + 35.0);
            return (unsigned short)(int)(g * 1.376344084739685);
        }
    }
    return 0;
}

static inline bool Draft_5518b0_nz(short v) { return v != 0; } // bool temp, matches setne/test

// 0x5518b0
short CPad::Func_5518b0() {
    char* self = (char*)this;
    float f = (float)(int)gDraft_c007ec;
    float af = f < 0.0f ? -f : f;
    if (gDraft_8a2228 < af && !(this->field_10e == 0 ? Draft_5518b0_nz((*(short*)&this->pad_18[14])) : false)) {
        return (int)(f > 0.0f ? (f - gDraft_8a2228) + gDraft_8a1d38 : (gDraft_8a2228 + f) - gDraft_8a1d38);
    }
    if (((CCam*)gCams_bfc5bc)->Func_516ee0() != 0) {
        float af2 = f < 0.0f ? -f : f;
        if (gDraft_8a1d38 < af2)
            return (int)((f > 0.0f ? f - gDraft_8a1d38 : gDraft_8a1d38 + f) * gDraft_8a1dd0);
    }
    return 0;
}

static __forceinline bool Draft_5519c0_nz(char* p) { return *(short*)(p + 0x26) != 0; }

// 0x5519c0
int CPad::Func_5519c0() {
    char* self = (char*)this;
    short s = gDraft_c007ee;
    if (gDraft_c007a2 != 0)
        s = -s;
    int absS = s < 0 ? -s : s;
    if (absS > 100) {
        if (this->field_10e != 0 || !Draft_5519c0_nz(self)) {
            if (s > 0)
                return s - 0x32;
            return s + 0x32;
        }
    }
    if (((CCam*)gCams_bfc5bc)->Func_516ee0() != 0 && absS > 0x32) {
        if (s > 0)
            return (int)((double)(s - 0x32) * gDraft_8a1dd0); // (int) of st0 = _ftol2_sse
        return (int)((double)(s + 0x32) * gDraft_8a1dd0);
    }
    return 0;
}

// 0x551d90
char* Draft_551d90(char* param_1, int param_2) {
    int len = (int)strlen(param_1);
    for (int i = 0; i < 0x1a; i++) {
        if (gDraft_c005ca[i] != 0 && gDraft_c0035a[i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + 'A');
            param_1[len] = '\0';
        }
        if (gDraft_c0060a[i] != 0 && gDraft_c0039a[i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + 'a');
            param_1[len] = '\0';
        }
    }
    for (int i = 0; i < 10; i++) {
        if (gDraft_c005a8[i] != 0 && gDraft_c00338[i] == 0 && len < param_2 - 1) {
            param_1[len++] = (char)(i + '0');
            param_1[len] = '\0';
        }
    }
    if (gDraft_c00588 != 0 && gDraft_c00318 == 0 && len < param_2 - 1) {
        param_1[len++] = ' ';
        param_1[len] = '\0';
    }
    if (((gDraft_c0074c != 0 && gDraft_c004dc == 0) || (gDraft_c00784 != 0 && gDraft_c00514 == 0)) && len > 0) {
        param_1[len - 1] = '\0';
    }
    if ((gDraft_c0078a == 0 || gDraft_c0051a != 0) &&
        (gDraft_c00756 == 0 || gDraft_c004e6 != 0) &&
        (gDraft_c00758 == 0 || gDraft_c004e8 != 0)) {
        return param_1;
    }
    return 0;
}

// 0x552730
void CPad::StartShake_Distance(short param_2, unsigned char param_3, float x, float y, float z) {
    char* self = (char*)this;
    if (gDraft_c33958 != 0 && gDraft_bd6f3d == 0) {
        float* cam = gDraft_bfc45c ? (float*)(gDraft_bfc45c + 0x30) : (float*)gDraft_bfc44c;
        float dy = cam[1] - y;
        float dx = cam[0] - x;
        float dz = cam[2] - z;
        y = (float)sqrt(dy * dy + dx * dx + dz * dz);
        if (!(y < 7e+01f))
            return;
        if (param_3 == 0) {
            (*(short*)&this->pad_10c) = 0;
            this->pad_110[0] = 0;
            return;
        }
        if ((*(short*)&this->pad_10c) < param_2) {
            (*(short*)&this->pad_10c) = param_2;
            this->pad_110[0] = param_3;
        }
    }
}

// the original inlines a squared-distance helper whose operands are separate copies of the camera pointer
static __forceinline float Draft_552810_Dist2(const float* a, const float* b, const float* c, const float* d, float x, float y) {
    return (a[1] - y) * (b[1] - y) + (c[0] - x) * (d[0] - x);
}

// 0x552810
void CPad::Func_552810(float param_2, float param_3) {
    if (gDraft_c33958 != 0 && gDraft_bd6f3d == 0) {
        if (FindPlayerVehicle_560da0(-1, 0) == 0 || *(int*)(FindPlayerVehicle_560da0(-1, 0) + 0x590) != 6) {
            float* camPos = gDraft_bfc45c ? (float*)(gDraft_bfc45c + 0x30) : gDraft_bfc44c;
            param_3 = Draft_552810_Dist2(camPos, camPos, camPos, camPos, param_2, param_3);
            if (4.9e+03f > param_3 && 100 > (*(short*)&this->pad_10c)) {
                (*(short*)&this->pad_10c) = 100;
                param_3 = (float)sqrt((double)param_3);
                (*(unsigned char*)&this->pad_110[0]) = (unsigned char)(int)(((70.0 - param_3) * 70.0) / 70.0 + 30.0);
            }
        }
    }
}
