// Unit row 0x4ff2d9-0x507360 (no RTTI; among audio classes): CUserTracks (AEUserTracks.h), a thread starter, small helpers of unknown classes.
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "AEUserTracks.h"
extern int g_c339e0; // 0xc339e0
extern int g_c0fd74; // 0xc0fd74
extern char g_c339e4; // 0xc339e4
extern int g_bfaf60; // 0xbfaf60
extern char g_bfaf58; // 0xbfaf58

DWORD WINAPI ThreadProc_5002f0(LPVOID param); // 0x5002f0, gets the object as its parameter

class CThreadStarter_500470 { // placeholder name
public:
    bool Start();
    char   pad_0[0x8];
    DWORD  threadId; // +0x8, CreateThread lpThreadId
    HANDLE hThread;  // +0xc
    int    state;    // +0x10: 0 -> thread created (1); 2 and 3 answer true
};

class CUnk_4ff2d9 { // placeholder: class unknown (row 0x4ff2d9)
public:
    void Func_4ff380(int a0);
    void Func_5004c0(float a0);
    void Func_5015c0();
    void Func_5015d0();
    int Func_4ff7f0(int a0);
    void Func_500a20(int a0);
    void Func_500a50(int a0);
    void Func_4ff7c0(int a0);
    CUnk_4ff2d9* Func_4ff950(CUnk_4ff2d9* p0, CUnk_4ff2d9* p1);
    CUnk_4ff2d9* Func_4ffd40(CUnk_4ff2d9* p0, CUnk_4ff2d9* p1);
    int Func_4ff800(int a0);
    bool Func_5005a0();
    float Func_500510(unsigned char a0);
    void Func_4ff880(int a0, int a1);
    int Func_4ffdd0(int* p0, int* p1, int a2);
    int field_0; // +0x0
    int field_4; // +0x4
    float field_8[1]; // +0x8
    char pad_c[0x4];
    int field_10; // +0x10
    char pad_14[0x3c];
    float field_50; // +0x50
    char pad_54[0x69];
    char field_bd; // +0xbd
    char pad_be[0x12];
    int field_d0; // +0xd0
    int field_d4; // +0xd4
    char pad_d8[0x350];
    unsigned char : 5;
    unsigned char field_428_b5 : 1; // +0x428
    unsigned char : 2;
};

class CUnk_4ff2d9_2 { // placeholder: class unknown (row 0x4ff2d9)
public:
    void Func_501d40(CUnk_4ff2d9_2* p0, CUnk_4ff2d9_2* p1, CUnk_4ff2d9_2* p2);
    float Func_5004f0(unsigned char a0);
    char field_0; // +0x0
    char pad_1[0x3];
    float field_4[1]; // +0x4
    char pad_8[0x8];
    CUnk_4ff2d9_2* field_10; // +0x10
    char pad_14[0xe];
    short field_22; // +0x22
    char pad_24[0x12];
    char field_36; // +0x36
    char pad_37[0x71];
    char field_a8; // +0xa8
    char pad_a9[0x1f];
    char field_c8; // +0xc8
    char pad_c9[0x364];
    char field_42d; // +0x42d
    char pad_42e[0xe6];
    int field_514; // +0x514
};

class CUnk_4ff2d9_3 { // placeholder: class unknown (row 0x4ff2d9)
public:
    float Func_5004d0(unsigned char a0);
    float field_0[1]; // +0x0
};

class CUnk_4ff2d9_4 { // placeholder: class unknown (row 0x4ff2d9)
public:
    void Func_4ffe00();
    void Func_4ffeb0();
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
};


// ---- merged from the exe bring-up (build/exe/pending) ----
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int   FileRead(FILE* f, void* buf, int size);       // 0x5488f0
int   FileClose(FILE* f);                           // 0x548970
int   FileGetSize(FILE* f);                         // 0x548980
void  SetWorkDir(const char* dir);                  // 0x548760
void  SetUserFilesWorkDir();                        // 0x548800
void* MemAlloc(unsigned size, int hint);            // 0x778660
bool  Func_512720();                                // 0x512720: WMA decoder library loads
bool  Func_4f2fb0();                                // 0x4f2fb0: QuickTime starts
extern int g_93beb4;                                // 0x93beb4


// 0x4ff350
int Func_4ff350(int a0, int a1) { return a1; }

// 0x4ff380
void CUnk_4ff2d9::Func_4ff380(int a0) { field_10 = a0; }

// sa-utrax.dat in the user files folder: 12-byte entries
// 0x4ff3f0
bool CUserTracks::LoadUserTracks() {
    SetUserFilesWorkDir();
    FILE* f = FileOpen("sa-utrax.dat", "rb");
    SetWorkDir("");
    if ((int)f <= 0)
        return false;
    unsigned size = FileGetSize(f);
    if (!size) {
        FileClose(f);
        return false;
    }
    m_nTracks = (short)(size / 12);
    m_pTracks = MemAlloc(size, 0);
    FileRead(f, m_pTracks, size);
    FileClose(f);
    return true;
}

// 0x4ff7b0
char Func_4ff7b0() { return g_c339e4; }

// 0x4ff7c0
void CUnk_4ff2d9::Func_4ff7c0(int a0) {
    if (a0 != -1) {
        g_c339e0 = a0;
    }
}

// 0x4ff7f0
int CUnk_4ff2d9::Func_4ff7f0(int a0) { return field_0 + a0 * 4; }

// 0x4ff800
int CUnk_4ff2d9::Func_4ff800(int a0) {
    if ((unsigned)a0 < field_4 && (unsigned)field_0 <= a0) {
        return 1;
    }
    return 0;
}

// 0x4ff880
void CUnk_4ff2d9::Func_4ff880(int a0, int a1) { operator delete((void*)a0); }

// 0x4ff8b0
int Func_4ff8b0(int a0) { return a0; }

// 0x4ff940
int Func_4ff940(int a0) { return a0; }

// 0x4ff950
CUnk_4ff2d9* CUnk_4ff2d9::Func_4ff950(CUnk_4ff2d9* p0, CUnk_4ff2d9* p1) {
    if (p0) {
        p0->field_0 = p1->field_0;
    }
    return p0;
}

// 0x4ff970
int Func_4ff970(int a0) { return a0; }

// 0x4ff9a0
CUnk_4ff2d9* Func_4ff9a0(CUnk_4ff2d9* p0, CUnk_4ff2d9* p1) {
    if (p0) {
        p0->field_0 = p1->field_0;
    }
    return p0;
}

// 0x4ff9d0
int Func_4ff9d0(int* p0, int* p1, int a2) { int n = p1 - p0; return (int)memmove((void*)a2, p0, n * sizeof(int)) + n * sizeof(int); }

// 0x4ffa00
void CUserTracks::Initialise() {
    unsigned char ok = LoadUserTracks();
    field_19 = ok;
    field_18 = ok;
    field_0 = field_1 = field_2 = m_bWMAAvailable = 0;
    m_bQTAvailable = 0;
    field_1 = 1;
    field_2 = 1;
    m_bWMAAvailable = Func_512720();
    m_bQTAvailable = Func_4f2fb0();
    if (!m_bQTAvailable)
        g_93beb4 = 3;
}

// 0x4ffd10
CUnk_4ff2d9* Func_4ffd10(int a0, CUnk_4ff2d9* p1, CUnk_4ff2d9* p2) {
    if (p1) {
        p1->field_0 = p2->field_0;
    }
    return p1;
}

// 0x4ffd40
CUnk_4ff2d9* CUnk_4ff2d9::Func_4ffd40(CUnk_4ff2d9* p0, CUnk_4ff2d9* p1) {
    if (p0) {
        p0->field_0 = p1->field_0;
    }
    return p0;
}

// 0x4ffd60
int Func_4ffd60(int* p0, int* p1, int a2) { int n = p1 - p0; return (int)memmove((void*)a2, p0, n * sizeof(int)) + n * sizeof(int); }

// 0x4ffdb0
CUnk_4ff2d9* Func_4ffdb0(int a0, CUnk_4ff2d9* p1, CUnk_4ff2d9* p2) {
    if (p1) {
        p1->field_0 = p2->field_0;
    }
    return p1;
}

// 0x4ffdd0
int CUnk_4ff2d9::Func_4ffdd0(int* p0, int* p1, int a2) { int n = p1 - p0; return (int)memmove((void*)a2, p0, n * sizeof(int)) + n * sizeof(int); }

// 0x4ffe00
void CUnk_4ff2d9_4::Func_4ffe00() {
    if (field_0) {
        operator delete((void*)field_0);
    }
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
}

// 0x4ffeb0
void CUnk_4ff2d9_4::Func_4ffeb0() {
    if (field_0) {
        operator delete((void*)field_0);
    }
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
}

// State 0: CreateThread(ThreadProc_5002f0, this) and state 1. Returns true only in states 2 and 3.
// 0x500470
bool CThreadStarter_500470::Start() {
    bool done = false;
    switch (state) {
    case 0:
        state = 1;
        hThread = CreateThread(NULL, 0, ThreadProc_5002f0, this, 0, &threadId);
        done = false;
        break;
    case 1:
        done = false;
        break;
    case 2:
        done = true;
        break;
    case 3:
        done = true;
        break;
    }
    return done;
}

// 0x5004c0
void CUnk_4ff2d9::Func_5004c0(float a0) { field_50 = a0; }

// 0x5004d0
float CUnk_4ff2d9_3::Func_5004d0(unsigned char a0) { return field_0[a0 + a0 * 2]; }

// 0x5004f0
float CUnk_4ff2d9_2::Func_5004f0(unsigned char a0) { return field_4[a0 + a0 * 2]; }

// 0x500510
float CUnk_4ff2d9::Func_500510(unsigned char a0) { return field_8[a0 + a0 * 2]; }

// 0x5005a0
bool CUnk_4ff2d9::Func_5005a0() { return field_428_b5; }

// 0x5008c0
int Func_5008c0() { return g_bfaf60; }

// 0x5008d0
void Func_5008d0() { g_bfaf58 = 1; }

// 0x5008e0
void Func_5008e0() { g_bfaf58 = 0; }

// 0x500a20
void CUnk_4ff2d9::Func_500a20(int a0) { field_d0 = g_c0fd74 + a0; }

// 0x500a50
void CUnk_4ff2d9::Func_500a50(int a0) { field_d4 = g_c0fd74 + a0; }

// 0x5015c0
void CUnk_4ff2d9::Func_5015c0() { field_bd = 1; }

// 0x5015d0
void CUnk_4ff2d9::Func_5015d0() { field_bd = 0; }

// 0x501d40
void CUnk_4ff2d9_2::Func_501d40(CUnk_4ff2d9_2* p0, CUnk_4ff2d9_2* p1, CUnk_4ff2d9_2* p2) {
    if (field_a8) {
        p0->field_0 = 0;
        return;
    }
    if (field_c8) {
        if ((p2->field_10->field_42d & 128)) {
            p0->field_0 = 1;
            if ((p2->field_10->field_36 & 248) != 32) {
                if (p2->field_10->field_514 && p2->field_10->field_22 != 423) {
                    p1->field_0 = 1;
                    return;
                }
                p1->field_0 = 0;
                return;
            } else {
                p0->field_0 = 0;
                return;
            }
        }
        p0->field_0 = 0;
        return;
    }
    p0->field_0 = 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_93bd5c; // 0x93bd5c
// 0x89a180 target: ??__Eg_bf2270@@YAXXZ
float g_bf2270 = g_93bd5c * 10.0; // 0xbf2270
extern float g_93c41c; // 0x93c41c
// 0x89a1e0 target: ??__Eg_bfafb8@@YAXXZ
float g_bfafb8 = g_93c41c * 10.0; // 0xbfafb8
extern float g_93bf58; // 0x93bf58
extern float g_93bf54; // 0x93bf54
// 0x89a200 target: ??__Eg_bfafbc@@YAXXZ
float g_bfafbc = g_93bf58 - g_93bf54; // 0xbfafbc
extern float g_93bf60; // 0x93bf60
extern float g_93bf5c; // 0x93bf5c
// 0x89a220 target: ??__Eg_bfafc0@@YAXXZ
float g_bfafc0 = g_93bf60 - g_93bf5c; // 0xbfafc0
extern float g_93bf70; // 0x93bf70
extern float g_93bf6c; // 0x93bf6c
// 0x89a240 target: ??__Eg_bfafc4@@YAXXZ
float g_bfafc4 = g_93bf70 - g_93bf6c; // 0xbfafc4
extern float g_bfaf90; // 0xbfaf90
extern float g_93bf74; // 0x93bf74
// 0x89a260 target: ??__Eg_bfafc8@@YAXXZ
float g_bfafc8 = g_bfaf90 - g_93bf74; // 0xbfafc8
extern int g_93bfb8; // 0x93bfb8
extern int g_93bfb4; // 0x93bfb4
// 0x89a280 target: ??__Eg_bfafcc@@YAXXZ
short g_bfafcc = g_93bfb8 - g_93bfb4; // 0xbfafcc
extern float g_93bfc4; // 0x93bfc4
extern float g_93bfc0; // 0x93bfc0
// 0x89a2e0 target: ??__Eg_bfafd4@@YAXXZ
float g_bfafd4 = g_93bfc4 - g_93bfc0; // 0xbfafd4
extern float g_93bfcc; // 0x93bfcc
extern float g_93bfc8; // 0x93bfc8
// 0x89a300 target: ??__Eg_bfafd8@@YAXXZ
float g_bfafd8 = g_93bfcc - g_93bfc8; // 0xbfafd8
// 0x89a320 target: ??__Eg_bfafdc@@YAXXZ
float g_bfafdc = g_bfafd8 / 5.0; // 0xbfafdc
// 0x89a340 target: ??__Eg_bfafe0@@YAXXZ
float g_bfafe0 = g_93bfc8; // 0xbfafe0
extern float g_93bfd8; // 0x93bfd8
extern float g_93bfd4; // 0x93bfd4
// 0x89a350 target: ??__Eg_bfafe4@@YAXXZ
float g_bfafe4 = g_93bfd8 - g_93bfd4; // 0xbfafe4
extern float g_93bfe0; // 0x93bfe0
extern float g_93bfdc; // 0x93bfdc
// 0x89a370 target: ??__Eg_bfafe8@@YAXXZ
float g_bfafe8 = g_93bfe0 - g_93bfdc; // 0xbfafe8
extern float g_93bfe8; // 0x93bfe8
extern float g_93bfe4; // 0x93bfe4
// 0x89a390 target: ??__Eg_bfafec@@YAXXZ
float g_bfafec = g_93bfe8 - g_93bfe4; // 0xbfafec
extern float g_93bff0; // 0x93bff0
extern float g_93bfec; // 0x93bfec
// 0x89a3b0 target: ??__Eg_bfaff0@@YAXXZ
float g_bfaff0 = g_93bff0 - g_93bfec; // 0xbfaff0
extern float g_93bfd0; // 0x93bfd0
// 0x89a430 target: ??__Eg_bfaffc@@YAXXZ
float g_bfaffc = g_93bfd0; // 0xbfaffc
extern float g_93c000; // 0x93c000
extern float g_93bffc; // 0x93bffc
// 0x89a440 target: ??__Eg_bfb000@@YAXXZ
float g_bfb000 = g_93c000 - g_93bffc; // 0xbfb000
extern float g_93c008; // 0x93c008
extern float g_93c004; // 0x93c004
// 0x89a460 target: ??__Eg_bfb004@@YAXXZ
float g_bfb004 = g_93c008 - g_93c004; // 0xbfb004
extern float g_93c014; // 0x93c014
extern float g_93c010; // 0x93c010
// 0x89a480 target: ??__Eg_bfb008@@YAXXZ
float g_bfb008 = g_93c014 - g_93c010; // 0xbfb008
extern float g_93c020; // 0x93c020
extern float g_93c01c; // 0x93c01c
// 0x89a4a0 target: ??__Eg_bfb00c@@YAXXZ
float g_bfb00c = g_93c020 - g_93c01c; // 0xbfb00c
extern float g_93c0c8; // 0x93c0c8
extern float g_93c0c4; // 0x93c0c4
// 0x89a4c0 target: ??__Eg_bfb010@@YAXXZ
float g_bfb010 = g_93c0c8 - g_93c0c4; // 0xbfb010
extern float g_93c0d4; // 0x93c0d4
extern float g_93c0d0; // 0x93c0d0
// 0x89a4e0 target: ??__Eg_bfb014@@YAXXZ
float g_bfb014 = g_93c0d4 - g_93c0d0; // 0xbfb014
extern float g_93c23c; // 0x93c23c
// 0x89a500 target: ??__Eg_bfb018@@YAXXZ
float g_bfb018 = g_93c23c - 0.6000000238418579; // 0xbfb018
extern float g_93c270; // 0x93c270
extern float g_93c274; // 0x93c274
// 0x89a520 target: ??__Eg_bfb01c@@YAXXZ
float g_bfb01c = g_93c270 - g_93c274; // 0xbfb01c
extern float g_93c278; // 0x93c278
extern float g_bfafb0; // 0xbfafb0
// 0x89a540 target: ??__Eg_bfb020@@YAXXZ
float g_bfb020 = g_93c278 - g_bfafb0; // 0xbfb020
extern float g_93c28c; // 0x93c28c
extern float g_93c290; // 0x93c290
// 0x89a560 target: ??__Eg_bfb024@@YAXXZ
float g_bfb024 = g_93c28c - g_93c290; // 0xbfb024
extern float g_93c294; // 0x93c294
extern float g_93c298; // 0x93c298
// 0x89a580 target: ??__Eg_bfb028@@YAXXZ
float g_bfb028 = g_93c294 - g_93c298; // 0xbfb028
extern float g_93c2b4; // 0x93c2b4
extern float g_93c2b0; // 0x93c2b0
// 0x89a5a0 target: ??__Eg_bfb02c@@YAXXZ
float g_bfb02c = g_93c2b4 - g_93c2b0; // 0xbfb02c
extern float g_93c2e4; // 0x93c2e4
extern float g_93c2e0; // 0x93c2e0
// 0x89a5c0 target: ??__Eg_bfb030@@YAXXZ
float g_bfb030 = g_93c2e4 - g_93c2e0; // 0xbfb030
extern float g_93c31c; // 0x93c31c
extern float g_93c318; // 0x93c318
// 0x89a600 target: ??__Eg_bfb034@@YAXXZ
float g_bfb034 = g_93c31c - g_93c318; // 0xbfb034
extern float g_93c324; // 0x93c324
extern float g_93c320; // 0x93c320
// 0x89a620 target: ??__Eg_bfb038@@YAXXZ
float g_bfb038 = g_93c324 - g_93c320; // 0xbfb038
extern float g_93c338; // 0x93c338
extern float g_93c334; // 0x93c334
// 0x89a640 target: ??__Eg_bfb03c@@YAXXZ
float g_bfb03c = g_93c338 - g_93c334; // 0xbfb03c
extern float g_93c340; // 0x93c340
extern float g_93c33c; // 0x93c33c
// 0x89a660 target: ??__Eg_bfb040@@YAXXZ
float g_bfb040 = g_93c340 - g_93c33c; // 0xbfb040
extern float g_93c368; // 0x93c368
extern float g_93c364; // 0x93c364
// 0x89a680 target: ??__Eg_bfb044@@YAXXZ
float g_bfb044 = g_93c368 - g_93c364; // 0xbfb044
extern float g_93c370; // 0x93c370
extern float g_93c36c; // 0x93c36c
// 0x89a6a0 target: ??__Eg_bfb048@@YAXXZ
float g_bfb048 = g_93c370 - g_93c36c; // 0xbfb048
extern float g_93c37c; // 0x93c37c
extern float g_93c378; // 0x93c378
// 0x89a6c0 target: ??__Eg_bfb04c@@YAXXZ
float g_bfb04c = g_93c37c - g_93c378; // 0xbfb04c
extern float g_93c384; // 0x93c384
extern float g_93c380; // 0x93c380
// 0x89a6e0 target: ??__Eg_bfb050@@YAXXZ
float g_bfb050 = g_93c384 - g_93c380; // 0xbfb050
extern float g_93c390; // 0x93c390
extern float g_93c38c; // 0x93c38c
// 0x89a700 target: ??__Eg_bfb054@@YAXXZ
float g_bfb054 = g_93c390 - g_93c38c; // 0xbfb054
extern float g_93c398; // 0x93c398
extern float g_93c394; // 0x93c394
// 0x89a720 target: ??__Eg_bfb058@@YAXXZ
float g_bfb058 = g_93c398 - g_93c394; // 0xbfb058
extern float g_93c3a0; // 0x93c3a0
extern float g_93c39c; // 0x93c39c
// 0x89a740 target: ??__Eg_bfb05c@@YAXXZ
float g_bfb05c = g_93c3a0 - g_93c39c; // 0xbfb05c
extern float g_93c3a8; // 0x93c3a8
extern float g_93c3a4; // 0x93c3a4
// 0x89a760 target: ??__Eg_bfb060@@YAXXZ
float g_bfb060 = g_93c3a8 - g_93c3a4; // 0xbfb060

#include "StaticObjects.h"
// 0x449ec0
CStatic_449ec0::CStatic_449ec0() { field_8 = 0; }
// 0x89a1a0 target: ??__Eg_bf227c@@YAXXZ
// 0x89d5b0 target: ??__Fg_bf227c@@YAXXZ
CStatic_449ec0 g_bf227c[300]; // 0xbf227c
// the object is not identifiable: its dtor is empty
// 0x89a1d0 target: ??__EgStatic_89a1d0@@YAXXZ
// 0x89d5d0 target: ??__FgStatic_89a1d0@@YAXXZ
CStaticE_89a1d0 gStatic_89a1d0;
