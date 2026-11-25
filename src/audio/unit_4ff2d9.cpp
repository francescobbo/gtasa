// Unit row 0x4ff2d9-0x507360 (no RTTI; among audio classes): CreateThread wrapper of an unknown class.
#include <windows.h>
#include <string.h>
#include <stdio.h>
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
// decoder availability on the object at 0xbfaf34. Fields by offset.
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

struct CClass_bfaf34 {
    bool LoadUserTracks();
    void Func_4ffa00();
};
#define UB(o) (*(unsigned char*)((char*)this + (o)))

// State 0: CreateThread(ThreadProc_5002f0, this) and state 1. Returns true only in states 2 and 3.
// 0x4ff350
int Func_4ff350(int a0, int a1) { return a1; }

// 0x4ff380
void CUnk_4ff2d9::Func_4ff380(int a0) { field_10 = a0; }

// sa-utrax.dat in the user files folder: 12-byte entries
// 0x4ff3f0
bool CClass_bfaf34::LoadUserTracks() {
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
    *(short*)((char*)this + 0x1a) = (short)(size / 12);
    *(void**)((char*)this + 0x14) = MemAlloc(size, 0);
    FileRead(f, *(void**)((char*)this + 0x14), size);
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
void CClass_bfaf34::Func_4ffa00() {
    unsigned char ok = LoadUserTracks();
    UB(0x19) = ok;
    UB(0x18) = ok;
    *(int*)this = 0;
    UB(4) = 0;
    *(short*)((char*)this + 1) = 0x101;
    UB(3) = Func_512720();
    UB(4) = Func_4f2fb0();
    if (!UB(4))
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
