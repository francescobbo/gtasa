// Unit row 0x4ff2d9-0x507360 (no RTTI; among audio classes): CUserTracks (AEUserTracks.h), a thread starter, small helpers of unknown classes.
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "AEUserTracks.h"
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Placeable.h"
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

// the ten vehicle sound bank slots (7..16): bank id and users per slot
struct CVehBankSlot_500 { short bank; short users; };
extern CVehBankSlot_500 gVehBankSlots_bfaf64[10]; // 0xbfaf64
extern short gVehBankNext_bfaf5c;                 // 0xbfaf5c (round-robin start)
struct CAESoundManager_500 { void Func_4fbb90(short slot, char a1); }; // 0x4fbb90 (stops the slot's sounds)
extern CAESoundManager_500 gSoundManager_500;     // 0xbf2278
// a vehicle bank slot holding bank (one more user if it already does; else a free one, loaded), -1 when none
// 0x500610
short CAEVehicleAudioEntity::RequestBankSlot(short bank) {
    int freeSlot = -1;
    for (short i = 0; i < 10; i++) {
        if (gVehBankSlots_bfaf64[i].bank == bank) {
            gVehBankSlots_bfaf64[i].users++;
            return i + 7;
        }
        if (gVehBankSlots_bfaf64[i].users < 1)
            freeSlot = (unsigned short)i;
    }
    if ((short)freeSlot == -1)
        return -1;
    for (short k = 0; k < 10; k++) {
        int j = (k + gVehBankNext_bfaf5c) % 10;
        short js = (short)j;
        if (gVehBankSlots_bfaf64[js].users < 1) {
            gVehBankSlots_bfaf64[js].users++;
            gVehBankNext_bfaf5c = (short)((js + 1) % 10);
            freeSlot = j & 0xffff;
            break;
        }
    }
    gSoundManager_500.Func_4fbb90((short)(freeSlot + 7), 1);
    gAudioHardware_bd6f60.LoadSoundBank(bank, freeSlot + 7);
    short s = (short)freeSlot;
    gVehBankSlots_bfaf64[s].bank = bank;
    gVehBankSlots_bfaf64[s].users = 1;
    return s + 7;
}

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

extern float gVehSpeedUp_93bf84, gVehSpeedDown_93bf88; // 0x93bf84 0x93bf88
// the vehicle's (+0x49c) absolute speed into its smoothed copy (+0x964 for type 0, +0x808 for type 9),
// rising by at most 0x93bf84 and falling by 0x93bf88 per call
// 0x501890
void Func_501890(char* vehicle, int type) {
    float v = fabsf(*(float*)(vehicle + 0x49c));
    float* p;
    if (type == 0)
        p = (float*)(vehicle + 0x964);
    else if (type == 9)
        p = (float*)(vehicle + 0x808);
    else
        return;
    if (v <= *p) {
        float t = *p - gVehSpeedDown_93bf88;
        if (v < t) {
            *p = t;
            return;
        }
    } else {
        float t = *p + gVehSpeedUp_93bf84;
        if (t < v) {
            *p = t;
            return;
        }
    }
    *p = v;
}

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
// 0x501e80
CAEVehicleAudioEntity::CAEVehicleAudioEntity() {
    *((char*)this + 0xa4) = 0;
    field_4 = 0;
}

#ifndef VA
#define VA(t, o) (*(t*)((char*)this + (o)))
#endif
extern float g_93c0e0; // 0x93c0e0
extern float g_93c0e4; // 0x93c0e4
extern unsigned g_93c0e8; // 0x93c0e8
extern float g_bfaf8c; // 0xbfaf8c
extern float g_93c558; // 0x93c558
extern float g_93c55c; // 0x93c55c
extern float g_93c560; // 0x93c560
extern float g_bfb064; // 0xbfb064
extern float g_bfb068; // 0xbfb068
extern float g_d0d07c; // 0xd0d07c
extern unsigned gTimeMs_501;   // 0xc0fd74
extern char* gFrontendVolumes_501; // 0xc5d0fc
float Func_4e44b0_501(float a);    // 0x4e44b0
int Func_4e4240_501(int a, int b); // 0x4e4240
#define S1_(o) (*(float*)((char*)&s + (o)))
#define POS_ CVector* p = ((CEntity*)field_4)->m_matrix ? &((CEntity*)field_4)->m_matrix->pos : (CVector*)&((CEntity*)field_4)->m_placement
#define INIT_(bank, sfx, vol) do { POS_; s.Initialise(bank, sfx, this, p->x, p->y, p->z, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0); } while (0)

// one-shot sounds of the vehicle by event id (0x4e-0x7a; a: the strength for 0x63)
// 0x501ec0
void CAEVehicleAudioEntity::Func_501ec0(int ev, float a) {
    CAESound_4fb s;
    char* fe = gFrontendVolumes_501;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13) || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2)
        || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x1b, 3))
        return;
    short sfx;
    float v;
    switch (ev) {
    case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x52: case 0x53:
    case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59: {
        bool first = ev <= 0x53;
        switch (VA(char, 0x98)) {
        case 0: sfx = first ? 0x27 : 0x20; break;
        case 1: sfx = first ? 0x29 : 0x22; break;
        default: sfx = first ? 0x28 : 0x21; break;
        case 3: sfx = first ? 0x2b : 0x24; break;
        case 4: sfx = first ? 0x2a : 0x23; break;
        }
        INIT_(0x13, sfx, (float)fe[first ? 0x4e : 0x54]);
        S1_(0x20) = 0.02f;
        gSoundManager_bf2278.RequestNewSound(&s);
        break;
    }
    case 0x5a: INIT_(3, 0, (float)fe[0x5a]); gSoundManager_bf2278.RequestNewSound(&s); break;
    case 0x5b: INIT_(2, 0x44, (float)fe[0x5b]); gSoundManager_bf2278.RequestNewSound(&s); break;
    case 0x5c: INIT_(2, 0x35, (float)fe[0x5c]); gSoundManager_bf2278.RequestNewSound(&s); break;
    case 0x63: {
        float base = (float)fe[0x63];
        if (gTimeMs_501 < VA(unsigned, 0xcc) + g_93c0e8 || !(g_93c0e0 <= a))
            break;
        float f = a / g_93c0e4, c = f < 1.0f ? f : 1.0f;
        if (c < 0.0)
            break;
        if (!(1.0f <= f) && !(9.999999747378752e-06f < c))
            break;
        if (!(g_d0d07c < 0.5f))
            break;
        INIT_(2, 0x42, (float)(Func_4e44b0_501(c) * 20.0 + base + g_bfaf8c));
        gSoundManager_bf2278.RequestNewSound(&s);
        VA(unsigned, 0xcc) = gTimeMs_501;
        break;
    }
    case 0x64:
        v = (float)fe[100];
        if (VA(short, 0xe0) == -1 || !gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xdc), VA(short, 0xe0)))
            break;
        sfx = (short)Func_4e4240_501(3, 5);
        INIT_(VA(short, 0xe0), sfx, v);
        S1_(0x1c) = 1.0f;
        S1_(0x20) = 0.1f;
        S1_(0x18) = 2.0f;
        gSoundManager_bf2278.RequestNewSound(&s);
        break;
    case 0x66:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5))
            break;
        v = (float)fe[0x66];
        if (gSoundManager_bf2278.Func_4fb3f0(0x66, this))
            break;
        INIT_(5, 0x53, v);
        S1_(0x1c) = 0.89f;
        S1_(0x20) = 0.03f;
        S1_(0x18) = 2.0f;
        s.field_56 = 0x80;
        s.Func_4fb6d0(field_4);
        s.field_c = 0x66;
        gSoundManager_bf2278.RequestNewSound(&s);
        break;
    case 0x67:
        INIT_(0x13, 0x25, (float)fe[0x67]);
        S1_(0x20) = 0.05f;
        S1_(0x18) = 2.0f;
        s.field_c = 0x67;
        gSoundManager_bf2278.RequestNewSound(&s);
        break;
    case 0x6b: case 0x6c: case 0x6d: case 0x6e: case 0x6f: {
        float add;
        switch (ev) {
        case 0x6b: add = g_93c55c; sfx = 0x26; break;
        case 0x6c: add = g_93c560; sfx = 0x1f; break;
        case 0x6d: add = g_bfb068; sfx = 0x2c; break;
        case 0x6e: add = g_bfb064; sfx = 0x2c; break;
        default: add = g_93c558; sfx = 0x26; break;
        }
        v = (float)fe[ev] + add;
        if (gSoundManager_bf2278.Func_4fb3f0((short)ev, this))
            break;
        INIT_(0x13, sfx, v);
        S1_(0x20) = 0.05f;
        S1_(0x18) = 2.0f;
        if (ev == 0x6d || ev == 0x6e) {
            s.field_56 = 0x20;
            s.field_5c = 0;
        }
        s.field_c = ev;
        gSoundManager_bf2278.RequestNewSound(&s);
        break;
    }
    case 0x71: case 0x72:
        v = (float)fe[ev];
        if (gSoundManager_bf2278.Func_4fb3f0(0x71, this) || gSoundManager_bf2278.Func_4fb3f0(0x72, this)
            || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5))
            break;
        INIT_(5, 0x46, v);
        S1_(0x1c) = ev == 0x71 ? 0.56f : 0.5f;
        S1_(0x20) = 0.05f;
        S1_(0x18) = 2.0f;
        s.field_56 = 0x80;
        s.Func_4fb6d0(field_4);
        s.field_c = ev;
        gSoundManager_bf2278.RequestNewSound(&s);
        break;
    case 0x73:
        v = (float)fe[0x73];
        if (gSoundManager_bf2278.Func_4fb3f0(0x73, this) || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x45, 0x28))
            break;
        INIT_(0x28, 4, v);
        S1_(0x20) = 0.05f;
        S1_(0x18) = 2.0f;
        s.field_56 = 0x80;
        s.Func_4fb6d0(field_4);
        s.field_c = 0x73;
        gSoundManager_bf2278.RequestNewSound(&s);
        break;
    case 0x77: case 0x78: case 0x79: case 0x7a: {
        v = (float)fe[ev];
        if (VA(char, 0x80) == 1)
            v = (float)(v - 3.0);
        else if (VA(char, 0x80) == 2)
            v = (float)(v - 6.0);
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2))
            break;
        float speed = 1.0f;
        short tail = 0;
        if (ev == 0x77) {
            if (!gSoundManager_bf2278.Func_4fb3f0(0x77, this))
                speed = 0.94f;
            else {
                tail = 0x28;
                speed = 0.8f;
            }
            INIT_(2, 0x1d, v);
        } else if (ev == 0x78)
            INIT_(2, (short)Func_4e4240_501(0x2f, 0x31), v);
        else
            INIT_(2, ev == 0x79 ? 0x21 : 0x1f, (float)(v - 2.0));
        S1_(0x1c) = speed;
        S1_(0x20) = 0.06f;
        S1_(0x18) = 1.5f;
        s.field_56 = 0x20;
        s.field_5c = tail;
        s.field_c = ev == 0x78 ? 0x79 : ev; // sic: 0x78 tags its sound 0x79
        gSoundManager_bf2278.RequestNewSound(&s);
        if (ev == 0x79 || ev == 0x7a) {
            INIT_(2, (short)Func_4e4240_501(0x14, 0x1c), v);
            S1_(0x1c) = 1.0f;
            S1_(0x20) = 0.06f;
            S1_(0x18) = 1.5f;
            s.field_56 = 0x20;
            s.field_5c = ev == 0x79 ? 0x37 : 0x19;
            s.field_c = ev;
            gSoundManager_bf2278.RequestNewSound(&s);
        }
        break;
    }
    }
}
#undef S1_
#undef POS_
#undef INIT_

extern char gVehAudioSettings_8ab410[]; // 0x8ab410 (0x24 bytes per vehicle model, from model 400)
extern char* g_c5d0fc_503;              // 0xc5d0fc (+0x4d: the engine volume offset byte)
extern float gVehVolDrop_93c0bc;        // 0x93c0bc
struct CVehicleModel_503 { bool Func_7124a0(); }; // 0x7124a0
#define VA(t, o) (*(t*)((char*)this + (o)))
// 0x503200
void CAEVehicleAudioEntity::Initialise(CVehicle* vehicle) {
    VA(int, 0xac) = 0;
    VA(short, 0xe0) = -1;
    VA(short, 0xb2) = 0;
    VA(short, 0x7c) = 0;
    VA(short, 0xb4) = 0;
    VA(short, 0x148) = -1;
    VA(short, 0x14a) = -1;
    VA(int, 0x144) = 0;
    field_4 = vehicle;
    VA(int, 0xa5) = 0;
    VA(short, 0xa9) = 0;
    VA(int, 0xb8) = 0;
    VA(int, 0xcc) = 0;
    VA(int, 0xd0) = 0;
    VA(int, 0xd4) = 0;
    VA(char, 0x244) = 0;
    VA(short, 0xbc) = 0;
    VA(short, 0x154) = 0;
    VA(short, 0x14e) = 0;
    VA(short, 0x14c) = 0;
    for (short i = 0; i < 12; i++) {
        VA(short, 0xe4 + i * 8) = i;
        VA(int, 0xe8 + i * 8) = 0;
    }
    VA(float, 0xc4) = -100.0f;
    VA(short, 0x156) = -1;
    VA(float, 0x230) = -100.0f;
    VA(short, 0x15c) = -1;
    VA(float, 0x234) = -1.0f;
    VA(float, 0x22c) = -1.0f;
    VA(short, 0x164) = -1;
    VA(float, 0x248) = -1.0f;
    VA(short, 0x16c) = -1;
    VA(int, 0x238) = 0;
    VA(int, 0x158) = 0;
    VA(int, 0x160) = 0;
    VA(float, 0x23c) = 1.0f;
    VA(int, 0x168) = 0;
    VA(int, 0x170) = 0;
    VA(int, 0x178) = 0;
    VA(int, 0x17c) = 0;
    VA(int, 0x240) = 0;
    VA(int, 0x180) = 0;
    short model = *(short*)((char*)vehicle + 0x22);
    memcpy((char*)this + 0x80, gVehAudioSettings_8ab410 + (model - 400) * 0x24, 0x24);
    VA(char, 0xc8) = ((CVehicleModel_503*)vehicle)->Func_7124a0();
    if (VA(char, 0x9b) == 2)
        VA(char, 0x9a) = 0xd;
    VA(float, 0xd8) = (float)(int)g_c5d0fc_503[0x4d];
    switch (model) {
    case 0x1c0: case 0x1c9: case 0x1ce: case 0x1e5: case 0x212:
    case 0x21b: case 0x23b: case 0x23c: case 0x23e: case 0x247:
        VA(char, 0xb0) = 1;
        break;
    default:
        VA(char, 0xb0) = 0;
    }
    short bank;
    switch (VA(char, 0x80)) {
    case 0:
        VA(float, 0xd8) = VA(float, 0xd8) - gVehVolDrop_93c0bc;
    case 3:
        bank = VA(short, 0x84);
        VA(short, 0xdc) = bank;
        VA(short, 0xde) = VA(short, 0x82);
        if (!VA(char, 0xa4) && bank != -1 && bank != 0x81)
            VA(short, 0xe0) = RequestBankSlot(bank);
        break;
    case 1:
        VA(short, 0xde) = VA(short, 0x82);
        VA(float, 0xd8) = VA(float, 0xd8) - gVehVolDrop_93c0bc;
        goto common;
    case 2:
        VA(short, 0xde) = VA(short, 0x82);
        goto common;
    case 9:
        VA(short, 0xde) = VA(short, 0x82);
        VA(float, 0xd8) = VA(float, 0xd8) - gVehVolDrop_93c0bc;
    common:
        bank = VA(short, 0x84);
        VA(short, 0xdc) = bank;
        if (!VA(char, 0xa4) && bank != -1)
            VA(short, 0xe0) = RequestBankSlot(bank);
        break;
    case 4:
    case 6:
        VA(short, 0xdc) = VA(short, 0x84);
        VA(short, 0xde) = VA(short, 0x82);
        VA(char, 0xa4) = 1;
        return;
    case 5:
        bank = VA(short, 0x84);
        VA(short, 0xdc) = bank;
        VA(short, 0xde) = VA(short, 0x82);
        if (bank != -1 && !VA(char, 0xa4))
            VA(short, 0xe0) = RequestBankSlot(bank);
        break;
    case 8:
        bank = VA(short, 0x84);
        VA(short, 0xdc) = bank;
        VA(short, 0xde) = VA(short, 0x82);
        if (!VA(char, 0xa4) && bank != -1 && bank != 0x81)
            VA(short, 0xe0) = RequestBankSlot(bank);
        break;
    default:
        return;
    }
    VA(char, 0xa4) = 1;
}

// ---- the per-frame vehicle sounds (audioV); params: see CAEVehicleAudioEntity in AEAudioEntity.h
#define VP(t, o) (*(t*)(params + (o)))
#ifndef VA
#define VA(t, o) (*(t*)((char*)this + (o)))
#endif
struct CSurfaceInfos_504 { // 0xc0c750
    bool Func_5771f0(unsigned char s); // 0x5771f0
    bool Func_5772b0(unsigned char s); // 0x5772b0
    bool Func_577230(unsigned char s); // 0x577230
    bool Func_577210(unsigned char s); // 0x577210
    bool Func_577270(unsigned char s); // 0x577270
};
extern CSurfaceInfos_504 gSurfaceInfos_504; // 0xc0c750
struct CVehDamage_504 { int Func_6f54b0(int wheel); }; // 0x6f54b0 (a wheel's state, 1 burst?)
float Func_4e44b0(float a);                 // 0x4e44b0 (linear to dB)
int Func_4e4240_504(int a, int b);          // 0x4e4240 (random in [a, b])
extern float g_93c040; // 0x93c040
extern float g_93c044; // 0x93c044
extern float g_93c048; // 0x93c048
extern float g_93c04c; // 0x93c04c
extern float g_93c050; // 0x93c050
extern float g_93c054; // 0x93c054
extern float g_93c058; // 0x93c058
extern float g_93c05c; // 0x93c05c
extern float g_93c060; // 0x93c060
extern float g_93c064; // 0x93c064
extern float g_93c068; // 0x93c068
extern float g_93c06c; // 0x93c06c
extern float g_93c070; // 0x93c070
extern float g_93c074; // 0x93c074
extern float g_93c078; // 0x93c078
extern float g_93c07c; // 0x93c07c
extern float g_93c080; // 0x93c080
extern float g_93c084; // 0x93c084
extern float g_93c088; // 0x93c088
extern float g_93c08c; // 0x93c08c
extern float g_bfaf94; // 0xbfaf94
extern float g_bfaf98; // 0xbfaf98
extern float g_93c230; // 0x93c230
extern float g_93c234; // 0x93c234
extern float g_93c238; // 0x93c238
extern float g_93bf4c; // 0x93bf4c
extern float g_93bf50; // 0x93bf50
extern float gTimeStep_c0fd58;              // 0xc0fd58
extern unsigned gTimeMs_504;                // 0xc0fd74
extern char* gFrontendVolumes_504;          // 0xc5d0fc
extern char gHornPatterns_8ad4bc[];         // 0x8ad4bc
static inline CVector* VehPos_504(CEntity* v) {
    return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement;
}
#define VEH ((CEntity*)field_4)
#define SND (*(CAESound_4fb*)((char*)this + 8))

// the engine twin loop (bank 0x13, sfx and sfx + 1) restarted when sfx changes, else updated
// 0x504060
void CAEVehicleAudioEntity::Func_504060(short sfx, float speed, float vol) {
    CAESound_4fb unused;
    vol = VA(float, 0xd8) + vol;
    if (VA(short, 0x156) == sfx) {
        if (VA(short, 0x156) != -1) {
            CVector* p = VehPos_504(VEH);
            m_twinLoop.Update(*p, vol, speed);
        }
    } else {
        if (m_twinLoop.field_88)
            m_twinLoop.StopSoundAndForget();
        VA(short, 0x156) = sfx;
        if (sfx != -1) {
            m_twinLoop.Initialise(0x13, sfx, sfx + 1, this, 200, 1000, -1, -1);
            CVector* p = VehPos_504(VEH);
            m_twinLoop.Play(*p, vol, speed, g_93c068, 1.0f, 0);
        }
    }
}

// a looped bank 0x13 sound kept in slot/sound (+0x15c/+0x160, +0x164/+0x168): restarted on a new sfx
static inline void LoopSound_504(CAEVehicleAudioEntity* self, int slotOff, int soundOff, short sfx, float speed,
                                 float vol, float a18) {
    char* me = (char*)self;
    CAESound_4fb s;
    vol = *(float*)(me + 0xd8) + vol;
    CAESound_4fb*& cur = *(CAESound_4fb**)(me + soundOff);
    if (*(short*)(me + slotOff) == sfx) {
        if (*(short*)(me + slotOff) != -1 && cur) {
            *(float*)((char*)cur + 0x1c) = speed;
            *(float*)((char*)cur + 0x14) = vol;
        }
    } else {
        if (cur) {
            cur->Func_4fb0f0(4, 0);
            cur->Func_4fafa0();
            cur = 0;
        }
        *(short*)(me + slotOff) = sfx;
        if (sfx != -1) {
            CVector* p = VehPos_504((CEntity*)self->field_4);
            s.Initialise(0x13, sfx, self, p->x, p->y, p->z, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            *(float*)((char*)&s + 0x1c) = speed;
            *(float*)((char*)&s + 0x18) = a18;
            s.field_56 = 4;
            *(float*)((char*)&s + 0x14) = vol;
            cur = gSoundManager_bf2278.RequestNewSound(&s);
        }
    }
}
// 0x5041b0
void CAEVehicleAudioEntity::Func_5041b0(short sfx, float speed, float vol) { LoopSound_504(this, 0x15c, 0x160, sfx, speed, vol, g_93c080); }
// 0x504310
void CAEVehicleAudioEntity::Func_504310(short sfx, float speed, float vol) { LoopSound_504(this, 0x164, 0x168, sfx, speed, vol, g_93c08c); }

// skid / wheel spin on wet or soft ground: sfx 0x15 / 0x16 by the surface under the vehicle (+0xba)
// 0x504770
void CAEVehicleAudioEntity::Func_504770(char* params) {
    float vol = -100.0f, speed = 1.0f;
    short sfx = -1;
    char* v = VP(char*, 0x10);
    char on;
    if (VP(int, 4) == 0)
        on = v[0x960];
    else if (VP(int, 4) == 9)
        on = v[0x804];
    else
        on = 4;
    short model = *(short*)(v + 0x22);
    bool always = model == 0x1b3 || model == 0x1c2 || model == 0x248 || model == 0x24f;
    if ((always || VP(int, 0x14)) && on) {
        float f = fabsf(VP(float, 0x1c));
        if (0.0f < f) {
            f = f + f;
            if (1.0f < f)
                f = 1.0f;
            float r = sqrtf(f) / g_93c07c;
            if (r < 1.0f)
                r = 1.0f;
            speed = (float)(r * 0.5 + 0.75);
            unsigned char surf = (unsigned char)v[0xba];
            float base;
            if (gSurfaceInfos_504.Func_5771f0(surf) || gSurfaceInfos_504.Func_5772b0((unsigned char)VP(char*, 0x10)[0xba])) {
                speed = g_93c070 * speed;
                base = g_bfaf98 + g_93c06c;
                sfx = 0x15;
            } else if (gSurfaceInfos_504.Func_577230((unsigned char)VP(char*, 0x10)[0xba])
                       || gSurfaceInfos_504.Func_577210((unsigned char)VP(char*, 0x10)[0xba])
                       || gSurfaceInfos_504.Func_577270((unsigned char)VP(char*, 0x10)[0xba])) {
                sfx = 0x16;
                speed = g_93c078 * speed;
                base = g_93c074 + g_93c06c;
            } else {
                base = g_93c06c;
                sfx = 0x15;
            }
            if (7.999999797903001e-05f < f)
                vol = (float)(Func_4e44b0(f) * 20.0 + base);
        }
    }
    Func_5041b0(sfx, speed, vol);
}

// a burst tyre (wheel state 1) turning: sfx 4, louder with the speed
// 0x5045c0
void CAEVehicleAudioEntity::Func_5045c0(char* params) {
    float vol = -100.0f;
    char* v = VP(char*, 0x10);
    bool hit = false;
    switch (VA(char, 0x80)) {
    case 0:
        for (unsigned char w = 0; w < 4; w++)
            if (((CVehDamage_504*)VP(char*, 0x10))->Func_6f54b0(w) == 1 && 0.0f < *(float*)(VP(char*, 0x10) + 0x7f4 + w * 4)) {
                hit = true;
                break;
            }
        break;
    case 1:
    case 2:
        for (unsigned char w = 0; w < 2; w++)
            if (VP(char*, 0x10)[w + 0x65c] == 1 && 0.0f < *(float*)(VP(char*, 0x10) + 0x730 + w * 4)) {
                hit = true;
                break;
            }
        break;
    case 9:
        if (*(short*)(v + 0x22) == 0x1c9)
            for (unsigned char w = 0; w < 4; w++)
                if (((CVehDamage_504*)VP(char*, 0x10))->Func_6f54b0(w) == 1 && 0.0f < *(float*)(VP(char*, 0x10) + 0x7f4 + w * 4)) {
                    hit = true;
                    break;
                }
        break;
    }
    if (!hit) {
        Func_504310(-1, 1.0f, -100.0f);
        return;
    }
    float f = (float)(fabsf(VP(float, 0x1c)) / (*(float*)(VP(char*, 0x14) + 0x58) * 0.30000001192092896));
    if (1.0f < f)
        f = 1.0f;
    float speed = f * g_93c084 + 1.0f;
    if (0.0f < f)
        vol = (float)(Func_4e44b0(f) * 20.0 + g_93c088);
    Func_504310(4, speed, vol);
}

// the tyre skid sounds: the wheels' skid values (by wheel state and the drive type F / R / 4) summed,
// sfx 6 / 8 / 0x18 by the surface (0 for bikes in mode 2)
// 0x504b90
void CAEVehicleAudioEntity::Func_504b90(char* params) {
    float speedOut = 1.0f;
    bool notTank = true;
    short sfx = -1;
    float base = 0.0f;
    float sum;
    int skidType;
    char on;
    int* states;
    char* skids;
    unsigned char n;
    char* v = VP(char*, 0x10);
    int stateRear;
    if (VP(int, 4) == 0) {
        skidType = *(int*)(v + 0x964);
        on = v[0x960];
        states = (int*)(v + 0x968);
        skids = v + 0x7f4;
        n = 4;
        if (*(int*)(v + 0x96c) == 2)
            notTank = false;
        else {
            stateRear = *(int*)(v + 0x974);
            if (stateRear == 2)
                notTank = false;
        }
    } else {
        if (VP(int, 4) != 9)
            return;
        skidType = *(int*)(v + 0x808);
        on = v[0x804];
        stateRear = *(int*)(v + 0x810);
        states = (int*)(v + 0x80c);
        n = 2;
        skids = v + 0x730;
        if (stateRear == 2)
            notTank = false;
    }
    if (!on || gTimeStep_c0fd58 == 0.0f || n == 0)
        sum = 0.0f;
    else {
        sum = 0.0f;
        for (unsigned char i = 0; i < n; i++) {
            int st = states[i];
            if (st && 0.0f < *(float*)(skids + i * 4) && (!notTank || (i != 0 && i != 2) || st != 2)) {
                char* tr = VP(char*, 0x14);
                char drive = tr[0x48];
                float one = 0.0f;
                if (drive == '4')
                    one = Func_501900((CVehicle*)VP(char*, 0x10), st, skidType, tr, VP(float, 0x1c));
                else if (drive == 'F')
                    one = (i == 0 || i == 2) ? Func_501900((CVehicle*)VP(char*, 0x10), st, skidType, tr, VP(float, 0x1c))
                                             : Func_501a40((CVehicle*)VP(char*, 0x10), st, tr, VP(float, 0x1c));
                else if (drive == 'R')
                    one = (i == 1 || i == 3) ? Func_501900((CVehicle*)VP(char*, 0x10), st, skidType, tr, VP(float, 0x1c))
                                             : Func_501a40((CVehicle*)VP(char*, 0x10), st, tr, VP(float, 0x1c));
                sum += one;
            }
        }
        if (0.0f < sum) {
            if (VA(char, 0x80) == 2) {
                sfx = 0;
                speedOut = g_93c05c * sum + g_93c058;
                base = g_93c064;
            } else {
                unsigned char surf = (unsigned char)VP(char*, 0x10)[0xba];
                if (gSurfaceInfos_504.Func_5771f0(surf) || gSurfaceInfos_504.Func_5772b0((unsigned char)VP(char*, 0x10)[0xba])) {
                    sfx = 6;
                    speedOut = g_93c048 + sum * g_93c04c;
                    base = -12.0f;
                } else if (gSurfaceInfos_504.Func_577230((unsigned char)VP(char*, 0x10)[0xba])
                           || gSurfaceInfos_504.Func_577210((unsigned char)VP(char*, 0x10)[0xba])
                           || gSurfaceInfos_504.Func_577270((unsigned char)VP(char*, 0x10)[0xba])) {
                    sfx = 8;
                    speedOut = g_93c040 + sum * g_93c044;
                    base = -9.0f;
                } else {
                    sfx = 0x18;
                    speedOut = g_93c050 + sum * g_93c054;
                    if (VA(char, 0x80) == 1)
                        speedOut = (float)(speedOut * 1.2000000476837158);
                }
                if (VA(char, 0x80) == 5 || VA(char, 0x80) == 4)
                    base = g_93c060 + base;
            }
        }
    }
    float vol;
    if (9.999999747378752e-06f < sum / (float)n
        && (vol = (float)(g_bfaf94 + base + Func_4e44b0(sum / (float)n) * 20.0), -100.0 <= vol)) {
    } else {
        sfx = -1;
        vol = -100.0f;
    }
    Func_504060(sfx, speedOut, vol);
}

extern float g_93c698; // 0x93c698
extern float g_93c100; // 0x93c100
extern float g_93c3b0; // 0x93c3b0
extern float g_93c3ac; // 0x93c3ac
extern float g_93c394; // 0x93c394
extern float g_93c38c; // 0x93c38c
extern float g_93c39c; // 0x93c39c
extern float g_93c3a4; // 0x93c3a4
extern float g_bfb054; // 0xbfb054
extern float g_bfb058; // 0xbfb058
extern float g_bfb05c; // 0xbfb05c
extern float g_bfb060; // 0xbfb060
extern float g_93c36c; // 0x93c36c
extern float g_93c364; // 0x93c364
extern float g_93c374; // 0x93c374
extern float g_bfb044; // 0xbfb044
extern float g_bfb048; // 0xbfb048
extern float g_bfb04c; // 0xbfb04c
extern float g_bfb050; // 0xbfb050
extern float g_93c378; // 0x93c378
extern float g_93c380; // 0x93c380
extern float g_93c388; // 0x93c388
extern float g_93bfa4; // 0x93bfa4
extern float g_93bfa8; // 0x93bfa8
extern float g_93c3bc; // 0x93c3bc
extern float g_93c3b4; // 0x93c3b4
extern float g_93c3b8; // 0x93c3b8
extern float g_93c3c0; // 0x93c3c0
extern float g_93c3c4; // 0x93c3c4
extern float g_93c3c8; // 0x93c3c8
extern float g_93c3cc; // 0x93c3cc
extern float g_93c3d0; // 0x93c3d0
extern float g_93c3d4; // 0x93c3d4
extern float g_93c3d8; // 0x93c3d8
extern float g_93c3dc; // 0x93c3dc
extern float g_93c3e0; // 0x93c3e0
extern float g_93c3e4; // 0x93c3e4
extern float g_93c3e8; // 0x93c3e8
extern float g_93c3ec; // 0x93c3ec
extern float g_93c3f0; // 0x93c3f0
extern float g_93c3f4; // 0x93c3f4
extern float g_93c3f8; // 0x93c3f8
extern float g_93c3fc; // 0x93c3fc
extern float g_93c400; // 0x93c400
extern float g_93c404; // 0x93c404
extern float g_93c408; // 0x93c408
extern float g_93c40c; // 0x93c40c
extern float g_93c264; // 0x93c264
extern short g_93c0fc; // 0x93c0fc

// a random engine-ignition sputter (bank 6, sfx 0xc-0xf, event 0x8e) every 0x93c0fc calls
// 0x504f70
void CAEVehicleAudioEntity::Func_504f70(char* params) {
    float vol = g_93c698;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x69, 6) || !(-100.0 < g_93c698))
        return;
    VA(short, 0xb2)++;
    vol = vol + g_93c100;
    if (VA(short, 0xb2) < g_93c0fc)
        return;
    VA(short, 0xb2) = 0;
    short sfx = (short)Func_4e4240_504(0xc, 0xf);
    CVector* p = VehPos_504(VEH);
    SND.Initialise(6, sfx, this, p->x, p->y, p->z, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    VA(float, 0x28) = 0.1f;
    VA(float, 0x20) = 1.0f;
    VA(int, 0x14) = 0x8e;
    gSoundManager_bf2278.RequestNewSound(&SND);
}

static inline void StopSlot_506(CAESound_4fb*& s) {
    if (s) {
        s->Func_4fb0f0(4, 0);
        s->Func_4fafa0();
        s = 0;
    }
}
static inline float GasRatio_506(char* params) {
    if (!VP(char*, 0x14))
        return 0.0f;
    float f = fabsf(VP(float, 0x1c) / *(float*)(VP(char*, 0x14) + 0x58));
    float c = f;
    if (1.0f < f)
        c = 1.0f;
    if (c < 0.0)
        return 0.0f;
    if (1.0f < f)
        f = 1.0f;
    return f;
}

// the engine damage sounds by the health (+0x4c0) and the flag +0x42b bit 6: slot 9 (bank 0x8f) and
// slot 10 (bank 0x8a)
// 0x506a50
void CAEVehicleAudioEntity::Func_506a50(char* params) {
    float h = *(float*)(VP(char*, 0x10) + 0x4c0);
    bool a, b;
    if (h < 250.0) {
        a = true;
        b = true;
    } else if (h < 390.0f) {
        a = true;
        b = true;
    } else {
        a = h < 460.0 ? true : h < 650.0f;
        b = false;
    }
    if (((unsigned char*)VEH)[0x42b] & 0x40) {
        a = false;
        b = true;
    }
    if (VA(char, 0x80))
        b = false;
    float f = GasRatio_506(params);
    bool skip = false;
    if (!VA(char, 0xa8)) {
        if (a) {
            Func_506960(9, 5, 0x8f, 0x1c, f * g_bfb048 + g_93c36c, g_bfb044 * f + g_93c364, g_93c374);
            skip = true;
        }
    } else
        b = false;
    if (!skip)
        StopSlot_506(VA(CAESound_4fb*, 0x130));
    if (b && (VP(char*, 0x10)[0x428] & 0x10)) {
        float vol = g_bfb04c * f + g_93c378;
        float speed = f * g_bfb050 + g_93c380;
        if (((unsigned char*)VEH)[0x42b] & 0x40) {
            vol = vol - g_93bfa4;
            speed = g_93bfa8 * speed;
        }
        Func_506960(10, 0x13, 0x8a, 2, speed, vol, g_93c388);
        return;
    }
    StopSlot_506(VA(CAESound_4fb*, 0x138));
}

// the nitro loops (slots 7 and 8) while the vehicle's nitro is on (+0x38c bit 19, +0x8a4 < 0)
// 0x506cb0
void CAEVehicleAudioEntity::Func_506cb0(char* params) {
    char* v = VP(char*, 0x10);
    if (!(*(unsigned*)(v + 0x38c) & 0x80000) || 0.0f <= *(float*)(v + 0x8a4) || !(v[0x428] & 0x10)
        || (v[0x42b] & 0x40)) {
        if (VA(char, 0x244)) {
            StopSlot_506(VA(CAESound_4fb*, 0x120));
            StopSlot_506(VA(CAESound_4fb*, 0x128));
        }
        VA(char, 0x244) = 0;
        VA(float, 0x248) = -1.0f;
        return;
    }
    if (!VA(char, 0x244))
        Func_501ec0(0x66, 0.0f);
    float t = (float)(VP(short, 0x20) / 255.0);
    float cur = VA(float, 0x248);
    if (cur < 0.0f) {
        VA(float, 0x248) = t;
        cur = t;
    }
    float n;
    if (!(cur < t)) {
        n = cur - g_93c3b0;
        if (!(t <= n))
            n = t;
    } else {
        n = cur + g_93c3ac;
        if (!(n <= t))
            n = t;
    }
    VA(float, 0x248) = n;
    float v2 = g_bfb060 * n + g_93c3a4;
    float s2 = g_bfb05c * n + g_93c39c;
    Func_506960(7, 5, 0x8f, 10, n * g_bfb058 + g_93c394, g_bfb054 * n + g_93c38c, 3.0f);
    Func_506960(8, 0x13, 0x8a, 0x1a, v2, s2, 3.0f);
    VA(char, 0x244) = 1;
}

// the hydraulics / tow-truck arm sound (slot 11) of six models, from the arm movement (+0x86c - +0x86e)
// 0x506eb0
void CAEVehicleAudioEntity::Func_506eb0(char* params) {
    char* v = VP(char*, 0x10);
    short m = *(short*)(v + 0x22);
    if (m != 0x1bb && m != 0x1e6 && m != 0x196 && m != 0x20c && m != 0x250 && m != 0x212)
        return;
    float d = (float)((int)*(unsigned short*)(v + 0x86c) - (int)*(unsigned short*)(v + 0x86e)) / g_93c3bc;
    float a = fabsf(d), c = a;
    if (1.0f < a)
        c = 1.0f;
    if (0.0 <= c) {
        if (1.0f < a)
            a = 1.0f;
    } else
        a = 0.0f;
    float cur = VA(float, 0x238), n;
    if (a <= cur) {
        n = cur - g_93c3b8;
        if (n < a)
            n = a;
    } else {
        n = cur + g_93c3b4;
        if (a < n)
            n = a;
    }
    VA(float, 0x238) = n;
    short slot, bank = 0x8a, sfx = 0xf;
    float speed, vol;
    double db;
    switch (*(short*)(VP(char*, 0x10) + 0x22)) {
    case 0x196:
        slot = 0x13;
        if (d <= 0.0f) { speed = g_93c3fc; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c3f4; }
        else { speed = g_93c3f8; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c3f0; }
        break;
    case 0x1bb:
        slot = 0x13;
        if (d <= 0.0f) { speed = g_93c3dc; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c3d4; }
        else { speed = g_93c3d8; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c3d0; }
        break;
    case 0x1e6:
        slot = 0x13;
        if (d <= 0.0f) { speed = g_93c3ec; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c3e4; }
        else { speed = g_93c3e8; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c3e0; }
        break;
    case 0x212:
        slot = VA(short, 0xe0);
        bank = 0x39;
        sfx = 2;
        if (d <= 0.0f) { speed = g_93c3cc; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c3c4; }
        else { speed = g_93c3c8; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c3c0; }
        break;
    case 0x250:
        slot = 0x13;
        if (d <= 0.0f) { speed = g_93c40c; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c404; }
        else { speed = g_93c408; db = Func_4e44b0(VA(float, 0x238)) * 20.0 + g_93c400; }
        break;
    default:
        return; // 0x20c too (sic: let through by the first test, no case)
    }
    vol = (float)db;
    if (vol <= -100.0) {
        StopSlot_506(VA(CAESound_4fb*, 0x140));
        return;
    }
    Func_506960(0xb, slot, bank, sfx, speed, vol, 1.5f);
}

// the engine twin loop of bank 0x28 slot +0xde (when loaded), as 0x504060
// 0x5062c0
void CAEVehicleAudioEntity::Func_5062c0(int sfx, float speed, float vol) {
    CAESound_4fb unused;
    if (VA(short, 0xde) == -1 || !gAudioHardware_bd6f60.IsSoundBankLoaded(VA(unsigned short, 0xde), 0x28))
        return;
    vol = VA(float, 0xd8) + vol;
    short s = (short)sfx;
    if (VA(short, 0x156) == s) {
        if (VA(short, 0x156) != -1) {
            CVector* p = VehPos_504(VEH);
            m_twinLoop.Update(*p, vol, speed);
        }
    } else {
        if (m_twinLoop.field_88)
            m_twinLoop.StopSoundAndForget();
        VA(short, 0x156) = s;
        if (s != -1) {
            m_twinLoop.Initialise(0x28, s, s + 1, this, 200, 1000, -1, -1);
            CVector* p = VehPos_504(VEH);
            m_twinLoop.Play(*p, vol, speed, g_93c264, 1.0f, 0);
        }
    }
}

extern float g_bfafbc; // 0xbfafbc
extern float g_bfafc0; // 0xbfafc0
extern float g_bfafc4; // 0xbfafc4
extern float g_bfafc8; // 0xbfafc8
extern float g_93bf54; // 0x93bf54
extern float g_93bf5c; // 0x93bf5c
extern float g_93bf6c; // 0x93bf6c
extern float g_93bf74; // 0x93bf74
extern float g_93bfa0; // 0x93bfa0
extern float g_93bf8c; // 0x93bf8c
extern float g_93bf90; // 0x93bf90
extern float g_93c444[]; // 0x93c444 (5-point curve)
extern float g_93c46c[]; // 0x93c46c
extern float g_93c494[]; // 0x93c494
extern float g_93c4bc[]; // 0x93c4bc
float Func_4e43e0(float x, int n, float* curve); // 0x4e43e0 (piecewise curve)
static inline float Clamp01_500(float f) {
    if (1.0f <= f || 0.0f <= f)
        return 1.0f <= f ? 1.0f : f;
    return 0.0f;
}
static inline float EngineAdjust_500(CAEVehicleAudioEntity* self, float v) {
    char* veh = (char*)self->field_4;
    if ((unsigned char)veh[0x42b] & 0x40)
        v = v - g_93bfa4;
    if (*(int*)(veh + 0x4c8))
        v = g_93bfa0 + v;
    return v;
}

// the gas-off engine loop's volume / speed (0x500d00) for the gas pedal a and the fade b
// 0x500be0
float CAEVehicleAudioEntity::Func_500be0(float a, float b) {
    if (*(short*)((char*)field_4 + 0x22) == 0x1c9)
        return (float)(g_93bf5c - 30.0);
    float v = Clamp01_500(a / g_93bf4c) * g_bfafc0 + g_93bf5c;
    double d;
    if (VA(char, 0xa9) == 2)
        d = Func_4e44b0(Func_4e43e0(b, 5, g_93c444)) * 20.0;
    else if (0.9900000095367432f < b)
        d = 0.0;
    else
        d = Func_4e44b0(b) * 10.0;
    v = EngineAdjust_500(this, v);
    return (float)((float)d + v + VA(float, 0xa0));
}

// 0x500d00
float CAEVehicleAudioEntity::Func_500d00(float a, float b) {
    if (*(short*)((char*)field_4 + 0x22) == 0x1c9)
        return 1.0f;
    float v = Clamp01_500(a / g_93bf4c) * g_bfafbc + g_93bf54;
    float k = VA(char, 0xa9) == 2 ? Func_4e43e0(b, 5, g_93c46c) : 1.0f;
    if (((unsigned char*)field_4)[0x42b] & 0x40)
        v = g_93bfa8 * v;
    return k * v;
}

// the gas-on engine loop's volume / speed (0x500ed0)
// 0x500dc0
float CAEVehicleAudioEntity::Func_500dc0(float a, float b) {
    float v = Clamp01_500((a - g_93bf50) / (1.0f - g_93bf50)) * g_bfafc8 + g_93bf74;
    double d;
    if (VA(char, 0xa9) == 2) {
        if (0.99 < b)
            d = 0.0;
        else
            d = Func_4e44b0(Func_4e43e0(b, 5, g_93c494)) * 20.0;
    } else
        d = Func_4e44b0(1.0f - b) * 10.0;
    v = EngineAdjust_500(this, v);
    return (float)((float)d + v + VA(float, 0xa0));
}

// 0x500ed0
float CAEVehicleAudioEntity::Func_500ed0(float a, float b) {
    float v = Clamp01_500((a - g_93bf50) / (1.0f - g_93bf50)) * g_bfafc4 + g_93bf6c;
    float k = (VA(char, 0xa9) != 2 || 0.99 < b) ? 1.0f : Func_4e43e0(b, 5, g_93c4bc);
    if (((unsigned char*)field_4)[0x42b] & 0x40)
        v = g_93bfa8 * v;
    return k * v;
}

// stops engine sound slot a (0..11); for slot 4 keeps where it was (+0x14e: % of the length)
// 0x500fa0
void CAEVehicleAudioEntity::Func_500fa0(unsigned short a) {
    CAESound_4fb*& s = VA(CAESound_4fb*, 0xe8 + (short)a * 8);
    short len = -1;
    if (s)
        len = *(short*)((char*)s + 0x70);
    if (a >= 0xc)
        return;
    StopSlot_506(s);
    if (a == 4) {
        VA(short, 0x154) = VA(short, 0x148);
        VA(unsigned, 0x150) = gTimeMs_504;
        VA(short, 0x148) = -1;
        VA(short, 0x14a) = -1;
        if (0 < len) {
            float r = (float)VA(short, 0x154) / (float)len;
            if (!(r < 1.0f))
                r = 1.0f;
            if (r < 0.0)
                r = 0.0f;
            VA(short, 0x14e) = (short)(int)(r * 100.0);
            return;
        }
        VA(short, 0x14e) = 0;
    }
}

// 0x5010c0
void CAEVehicleAudioEntity::Func_5010c0(short slot, float speed, float vol) {
    float add = VA(float, 0xd8);
    CAESound_4fb* s = VA(CAESound_4fb*, 0xe8 + slot * 8);
    if (s) {
        *(float*)((char*)s + 0x1c) = speed;
        *(float*)((char*)s + 0x14) = add + vol;
    }
}

// engine loop slot 1 (sfx 0) / 2 (sfx 1) of the vehicle's bank slot +0xe0: started, else updated
// 0x503b00
void CAEVehicleAudioEntity::Func_503b00(short slot, float speed, float vol) {
    CAESound_4fb snd;
    vol = VA(float, 0xd8) + vol;
    CAESound_4fb*& cur = VA(CAESound_4fb*, 0xe8 + slot * 8);
    if (cur) {
        *(float*)((char*)cur + 0x1c) = speed;
        *(float*)((char*)cur + 0x14) = vol;
        return;
    }
    short sfx;
    float a18;
    if (slot == 1) {
        sfx = 0;
        a18 = g_93bf90;
    } else if (slot == 2) {
        sfx = 1;
        a18 = g_93bf8c;
    } else
        return;
    CVector* p = VehPos_504(VEH);
    snd.Initialise(VA(short, 0xe0), sfx, this, p->x, p->y, p->z, 0.0f, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
    *(float*)((char*)&snd + 0x1c) = speed;
    snd.field_56 = 4;
    *(float*)((char*)&snd + 0x14) = vol;
    *(float*)((char*)&snd + 0x18) = a18;
    cur = gSoundManager_bf2278.RequestNewSound(&snd);
}

// 0x501c80
void CAEVehicleAudioEntity::Func_501c80(char* out, char* params) {
    if (VA(char, 0xa8)) {
        *out = 0;
        return;
    }
    char* v = VP(char*, 0x10);
    short h = *(short*)(v + 0x45c);
    if ((h == 0 || h == -1 || ((unsigned char)v[0x36] & 0xf8) == 0x28) && *(unsigned*)(v + 0x514)) {
        if ((unsigned char)v[0x36] & 0xf8) {
            if (0x2c < *(unsigned*)(v + 0x514))
                *(unsigned*)(v + 0x514) = 0x2c;
            if (*(int*)(VP(char*, 0x10) + 0x514) == 0x2c)
                VP(char*, 0x10)[0x518] = (char)Func_4e4240_504(0, 7);
            if (!gHornPatterns_8ad4bc[(unsigned char)VP(char*, 0x10)[0x518] * 0x2c - *(int*)(VP(char*, 0x10) + 0x514)]) {
                *out = 0;
                return;
            }
        }
        *out = 1;
        return;
    }
    *out = 0;
}

// the horn (+0x178), siren (+0x17c, +0x180 for the second tone) loops on and off
// 0x505640
void CAEVehicleAudioEntity::Func_505640(char horn, char siren, char siren2, char* params) {
    char hornVol = gFrontendVolumes_504[0x60];
    char sirenVol = gFrontendVolumes_504[0x61];
    char hornSfx = VA(char, 0x90);
    CAESound_4fb*& hornS = VA(CAESound_4fb*, 0x178);
    CAESound_4fb*& sirenS = VA(CAESound_4fb*, 0x17c);
    CAESound_4fb*& siren2S = VA(CAESound_4fb*, 0x180);
    bool start = false;
    float spd = 1.0f;
    if (!hornSfx) {
        if (!horn || VA(char, 0xbe)) {
            float v = VA(float, 0xc4) - g_93c238;
            if (v <= -100.0f)
                v = -100.0f;
            VA(float, 0xc4) = v;
            if (hornS) {
                if (v <= -100.0f) {
                    hornS->StopSoundAndForget();
                    hornS = 0;
                } else
                    *(float*)((char*)hornS + 0x14) = v;
            }
        } else {
            if (hornS) {
                hornS->StopSoundAndForget();
                hornS = 0;
            }
            VA(float, 0xc4) = (float)hornVol;
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
                return;
            CVector* p = VehPos_504(VEH);
            SND.Initialise(0x11, (short)VA(char, 0x90), this, p->x, p->y, p->z, VA(float, 0xc4), 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            start = true;
            spd = 1.0f;
        }
    } else if (!horn) {
        if (VA(char, 0xbe) && hornS) {
            hornS->StopSoundAndForget();
            hornS = 0;
        }
    } else if (!VA(char, 0xbe)) {
        if (hornSfx < 1 || hornSfx > 9)
            return;
        VA(float, 0xc4) = VA(float, 0xa0) + (float)gFrontendVolumes_504[0x5f];
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13))
            return;
        if (hornS)
            return;
        CVector* p = VehPos_504(VEH);
        SND.Initialise(0x11, (short)VA(char, 0x90), this, p->x, p->y, p->z, VA(float, 0xc4), 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        start = true;
        spd = VA(float, 0x94);
    }
    if (start) {
        VA(float, 0x24) = spd;
        VA(short, 0x5e) = 4;
        VA(float, 0x20) = 2.5f;
        VA(float, 0x58) = g_93c230;
        hornS = gSoundManager_bf2278.RequestNewSound(&SND);
    }
    bool on1 = siren && !siren2;
    bool was1 = VA(char, 0xbf) && !VA(char, 0xc0);
    if (on1) {
        if (!was1) {
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) || sirenS)
                return;
            short bank, sfx;
            if (*(short*)(VP(char*, 0x10) + 0x22) == 0x1a7) {
                if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x4f, 0x28))
                    return;
                bank = 0x28;
                sfx = 3;
            } else {
                bank = 0x11;
                sfx = 10;
            }
            CVector* p = VehPos_504(VEH);
            SND.Initialise(bank, sfx, this, p->x, p->y, p->z, (float)sirenVol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            VA(float, 0x24) = 1.0f;
            VA(float, 0x20) = 3.0f;
            VA(short, 0x5e) = 4;
            VA(float, 0x58) = g_93c234;
            sirenS = gSoundManager_bf2278.RequestNewSound(&SND);
        }
    } else if (was1 && sirenS) {
        sirenS->StopSoundAndForget();
        sirenS = 0;
    }
    if (!siren2) {
        if (VA(char, 0xc0) && siren2S) {
            siren2S->StopSoundAndForget();
            siren2S = 0;
        }
    } else if (!VA(char, 0xc0) && gAudioHardware_bd6f60.IsSoundBankLoaded(0x4a, 0x11) && !siren2S) {
        CVector* p = VehPos_504(VEH);
        SND.Initialise(0x11, 0xb, this, p->x, p->y, p->z, (float)sirenVol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        VA(float, 0x24) = 1.0f;
        VA(float, 0x20) = 3.0f;
        VA(short, 0x5e) = 4;
        VA(float, 0x58) = g_93c234;
        siren2S = gSoundManager_bf2278.RequestNewSound(&SND);
    }
}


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
