#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include "Unk_5cd0de.h"

// Unit 0x5d4090-0x5d7270 (split from unit_5cd0de.cpp; start: high objmap boundary): audio channel slots and
// audio engine start-up (0x5d4b60). End: low, by behaviour (the audio part ends somewhere in 0x5d4d60-0x5d7270).
extern float g_bf1304; // 0xbf1304
extern char g_bf1309; // 0xbf1309
extern int g_bf131c; // 0xbf131c
extern int g_bf1354; // 0xbf1354
extern short g_bf1358; // 0xbf1358
extern int g_bf135c; // 0xbf135c
FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0
int   FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int   FileClose(FILE* f);                             // 0x548970

// ---- Audio engine start-up (0x5d4b60 and helpers). The sound manager object at 0xbd6f60 is
// CUnk_4e20f2 (unit_4e20f2); its channel allocator 0x5d40a0 is emitted here. Layouts by offset.
#define AB(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define AW(p, o) (*(short*)((char*)(p) + (o)))
#define AD(p, o) (*(int*)((char*)(p) + (o)))
#define AF(p, o) (*(float*)((char*)(p) + (o)))
class CUnk_4e20f2 {
public:
    short Func_4e2bf0();                       // 0x4e2bf0: free channels
    void  Func_4e2cb0(int a0, int a1);         // 0x4e2cb0
    void  Func_4e3340(int a0, int a1, int a2); // 0x4e3340
    void  Func_4e3ac0(float a0);               // 0x4e3ac0
    bool  Func_4e3f40();                       // 0x4e3f40: hardware initialise
    int   Func_5d40a0(unsigned short n);       // 0x5d40a0: allocate n channels
};
extern CUnk_4e20f2 gSoundHw_bd6f60;            // 0xbd6f60
int Func_4e4240(int lo, int hi);               // 0x4e4240: random in [lo, hi]
unsigned __int64 Func_4e44e0();                // 0x4e44e0: milliseconds since start
void Func_4ee5f0();                            // 0x4ee5f0
char Func_4ff7b0();                            // 0x4ff7b0
int Func_56f620();                             // 0x56f620
extern int g_c0fd74;                           // 0xc0fd74

struct CAEChannelSlot_5d4090 {
    CAEChannelSlot_5d4090();
    ~CAEChannelSlot_5d4090();                  // 0x4fae50
    short v;
};

// 0x5d4090
CAEChannelSlot_5d4090::CAEChannelSlot_5d4090() {}

// 0x5d40a0
int CUnk_4e20f2::Func_5d40a0(unsigned short n) {
    char* self = (char*)this;
    if (n > (unsigned short)AW(self, 0x8c) || n < 1)
        return -1;
    for (int i = 0; i < 0x40;) {
        int used = (unsigned short)AW(self, 0x90 + i * 2);
        if (used <= 0) {
            AW(self, 0x90 + i * 2) = n;
            AW(self, 0x8c) -= n;
            return i;
        }
        i += used;
    }
    return -1;
}

struct CClass_93b9e0 {
    bool Func_5d40f0(int channel); // 0x93b9e0
};
extern int g_bf2138[14][5];  // 0xbf2138
extern int g_bf1f78[14][8];  // 0xbf1f78
extern int g_bf16b8[14][40]; // 0xbf16b8
extern int g_bf1370[14][15]; // 0xbf1370
extern unsigned char g_bf2250[0x1c]; // 0xbf2250
// 0x5d40f0
bool CClass_93b9e0::Func_5d40f0(int channel) {
    char* self = (char*)this;
    AD(self, 0x64) = channel;
    AD(self, 0x68) = 7;
    AW(self, 0) = 0;
    memcpy(self + 0x18, (void*)Func_56f620(), 0x38);
    for (int k = 0; k < 14; k++) {
        for (int j = 0; j < 5; j++) g_bf2138[k][j] = -1;
        for (int j = 0; j < 8; j++) g_bf1f78[k][j] = -1;
        for (int j = 0; j < 40; j++) g_bf16b8[k][j] = -1;
        for (int j = 0; j < 15; j++) g_bf1370[k][j] = -1;
        char* e = self + 0x110 + k * 0x2c;
        AD(e, -4) = -1;
        AD(e, 0) = -1;
        AD(e, 4) = -1;
        AW(e, 0x17) = -1;
        for (int j = 0; j < 3; j++) {
            AD(e, -0x10 + j * 4) = 0;
            AD(e, 8 + j * 4) = -1;
            AB(e, 0x14 + j) = 6;
        }
        AB(self, 8 + k) = 0;
    }
    AB(self, 0xad) = (unsigned char)Func_4e4240(1, 13);
    AB(self, 0xae) = 0;
    AB(self, 0xac) = 2;
    for (int j = 0; j < 5; j++) {
        AB(self, 0xbb + j) = 0xff;
        AD(self, 0x88 + j * 4) = -1;
        AB(self, 0xb4 + j) = 6;
    }
    AW(self, 0xb9) = 0x606;
    AW(self, 0xc0) = -1;
    AW(self, 0x16) = -1;
    AB(self, 7) = 1;
    AB(self, 4) = 1;
    AD(self, 0x9c) = -1;
    AD(self, 0xa0) = -1;
    AD(self, 0xa4) = 0;
    AD(self, 0xa8) = 0;
    AD(self, 0x6c) = 0;
    AD(self, 0x70) = 0;
    AD(self, 0x50) = 0;
    AD(self, 0x54) = 0;
    AD(self, 0x58) = 0;
    AD(self, 0x60) = 0;
    AD(self, 0x5c) = 0;
    AW(self, 2) = 0;
    memcpy(self + 0xc4, self + 0x88, 0x3c);
    AD(self, 0x74) = -1;
    AD(self, 0x78) = -1;
    AD(self, 0x7c) = -1;
    g_bf2250[0x1a] = 0xff;
    g_bf2250[0x1b] = 3;
    AW(self, 5) = 0;
    AF(self, 0x80) = 0.0f;
    AF(self, 0x84) = 0.0f;
    g_bf2250[2] = 0xff;
    g_bf2250[1] = 0xff;
    for (int j = 3; j <= 0x19; j++)
        g_bf2250[j] = 0;
    g_bf2250[0] = 0xff;
    AB(self, 0x368) = Func_4ff7b0();
    return true;
}

struct CClass_bf2278 {
    bool Func_5d44a0(); // 0xbf2278
};
// 0x5d44a0
bool CClass_bf2278::Func_5d44a0() {
    char* self = (char*)this;
    unsigned short n = (unsigned short)gSoundHw_bd6f60.Func_4e2bf0();
    if (n <= 10)
        return false;
    if (n >= 300)
        n = 300;
    AW(self, 0) = n;
    AW(self, 2) = (short)gSoundHw_bd6f60.Func_5d40a0(n);
    if (AW(self, 2) == -1)
        return false;
    AD(self, 0x87f4) = (int)new CAEChannelSlot_5d4090[(unsigned short)AW(self, 0)];
    AD(self, 0x87f8) = (int)new short[(unsigned short)AW(self, 0)];
    AD(self, 0x87fc) = (int)new short[(unsigned short)AW(self, 0)];
    for (int i = 0; i < 300; i++) {
        AW(self, 0x5c + i * 0x74) = 0;
        AW(self, 0x62 + i * 0x74) = 0;
    }
    for (short i = 0; i < (unsigned short)AW(self, 0); i++)
        ((short*)AD(self, 0x87f4))[i] = -1;
    AD(self, 0x8cb0) = g_c0fd74;
    AD(self, 0x8cb8) = 0;
    AW(self, 0x8cb4) = 0;
    printf("Initialised SoundManager\n");
    return true;
}

extern float g_bd87a8; // 0xbd87a8
extern float g_bd87ac; // 0xbd87ac
extern float g_bd87b0; // 0xbd87b0
extern float g_bd87b4; // 0xbd87b4
extern float g_bd87b8[48][2];                        // 0xbd87b8
extern LARGE_INTEGER g_bd8798;                       // 0xbd8798: performance frequency
extern unsigned __int64 g_bd87a0;                    // 0xbd87a0: start time (ms)
// 0x5d4620
void Func_5d4620() {
    g_bd87a8 = 0.0f;
    g_bd87ac = -100.0f;
    g_bd87b0 = 1e-05f;
    float* p = g_bd87b8[0];
    for (int i = 0x2f, n = 0x30; n; i--, n--, p += 2) {
        float v = (float)pow(1.2000000476837158, (double)i);
        v = (float)(10.0 / v);
        *p = v;
        g_bd87b4 = (float)log10(v); // the original stores to this one address on every pass
    }
    if (!QueryPerformanceFrequency(&g_bd8798))
        GetLastError();
    g_bd87a0 = 0;
    g_bd87a0 = Func_4e44e0();
}

// 0x5d46e0
void Func_5d46e0() {
    gSoundHw_bd6f60.Func_4e2cb0(0, 0x29);
    gSoundHw_bd6f60.Func_4e2cb0(0x80, 0x20);
}

extern unsigned char g_bf1258[6][0x1c]; // 0xbf1258
extern short g_bf0a50[0x96][2];         // 0xbf0a50
extern int g_bf0ca8[0x168];             // 0xbf0ca8
extern short g_bf0a28[4][2];            // 0xbf0a28
extern unsigned char g_bf0a10[0x40];    // 0xbf0a10: misc fields, by offset from 0xbf0a10
// 0x5d4700
void Func_5d4700() {
    for (int i = 0; i < 6; i++) {
        unsigned char* e = g_bf1258[i];
        AW(e, 0) = 0;
        AW(e, 0xc) = -1;
        AW(e, 0xe) = -1;
        AW(e, 0x14) = -1;
        AD(e, 4) = 0;
        AD(e, 8) = 0;
        AD(e, 0x10) = 0;
        AW(e, 0x16) = -1;
        AW(e, 0x19) = 0;
        AB(e, 0x18) = 0;
    }
    for (int i = 0; i < 0x96; i++)
        g_bf0a50[i][0] = g_bf0a50[i][1] = -1;
    AW(g_bf0a10, 0x3c) = 0;
    Func_4ee5f0();
    for (int i = 0; i < 0x168; i++)
        g_bf0ca8[i] = g_c0fd74 + Func_4e4240(3000, 7000);
    AW(g_bf0a10, 0x30) = -1;
    AD(g_bf0a10, 0x38) = 0;
    AD(g_bf0a10, 0x34) = 0;
    AW(g_bf0a10, 0x2c) = -1;
    AD(g_bf0a10, 0x28) = 0;
    AB(g_bf0a10, 0xa) = 0;
    AB(g_bf0a10, 7) = 0;
    for (int i = 0; i < 4; i++)
        g_bf0a28[i][0] = g_bf0a28[i][1] = -1;
    AW(g_bf0a10, 0x3c) = 0;
    AW(g_bf0a10, 0xc) = -1;
    AB(g_bf0a10, 6) = 0;
    AB(g_bf0a10, 3) = 0;
    AB(g_bf0a10, 2) = 0;
    AD(g_bf0a10, 0x10) = 0;
    AW(g_bf0a10, 8) = -1;
    AW(g_bf0a10, 4) = -1;
    AW(g_bf0a10, 0) = -1;
}

extern short g_bfaf64[10][2];       // 0xbfaf64
extern unsigned char g_bfaf50[0x14]; // 0xbfaf50
// 0x5d4840
void Func_5d4840() {
    for (int i = 0; i < 10; i++) {
        g_bfaf64[i][0] = -1;
        g_bfaf64[i][1] = 0;
    }
    gSoundHw_bd6f60.Func_4e2cb0(0x8a, 0x13);
    gSoundHw_bd6f60.Func_4e2cb0(0xd, 0x12);
    gSoundHw_bd6f60.Func_4e2cb0(0x4a, 0x11);
    AD(g_bfaf50, 0x10) = 0;
    AD(g_bfaf50, 0) = 0;
    AD(g_bfaf50, 4) = 0;
    AW(g_bfaf50, 0xc) = 0;
    AB(g_bfaf50, 8) = 0;
}

struct CClass_5d4900 { void Func_5d4900(); };
// 0x5d4900
void CClass_5d4900::Func_5d4900() {
    char* self = (char*)this;
    AD(self, 0x84) = 0;
    AD(self, 0x88) = 0;
    AD(self, 0x8c) = 0;
    AD(self, 0x80) = 0x1c0000;
    AW(self, 0x7e) = -1;
    AD(self, 0x90) = 0;
    AD(self, 0x94) = 0;
    AB(self, 0x7c) = 0;
    AD(self, 0x98) = 0;
    gSoundHw_bd6f60.Func_4e2cb0(0x3c, 1);
    gSoundHw_bd6f60.Func_4e2cb0(0x3b, 0);
    gSoundHw_bd6f60.Func_4e2cb0(0x1c, 0x2a);
    AB(self, 0x7d) = (unsigned char)Func_4e4240(0, 3);
    gSoundHw_bd6f60.Func_4e3340(0x52, (unsigned short)((signed char)AB(self, 0x7d) * 2), 2);
    gSoundHw_bd6f60.Func_4e3340(0x52, (unsigned short)((signed char)AB(self, 0x7d) * 2 + 1), 5);
}

struct CClass_5d49b0 { void Func_5d49b0(); };
// 0x5d49b0
void CClass_5d49b0::Func_5d49b0() {
    char* self = (char*)this;
    for (int k = 0; k < 4; k++) {
        char* e = self + 0x90 + k * 0x20;
        AF(e, 0) = AF(e, 4) = AF(e, 8) = -1000.0f;
        AD(e, 0xc) = AD(e, 0x10) = 0;
        AD(e, 0x14) = AD(e, 0x18) = AD(e, 0x1c) = -1;
    }
}

struct CClass_5d4ad0 { void Func_5d4ad0(); };
// 0x5d4ad0
void CClass_5d4ad0::Func_5d4ad0() {
    char* self = (char*)this;
    AD(self, 0x204) = 0;
    // Start four bytes into each record to reproduce the target's addressing.
    char* e = self + 0x20c;
    for (int i = 0; i < 300; ++i, e += 0x14) {
        AD(e, -0x4) = 0;
        AD(e, 0x0) = 0;
        AB(e, 0xd) = 0xc3;
        AB(e, 0xe) = 0xc3;
        AD(e, 0x4) = 0;
        AB(e, 0xc) = 0;
        AD(e, 0x8) = 0;
    }
    for (int i = 0; i < 195; i++)
        AW(self, 0x7c + i * 2) = -1;
    AW(self, 0x202) = -1;
}

// 0x5d4b30
void Func_5d4b30() { g_bf1304 = 0.0f; g_bf135c = 0; g_bf1309 = 0; g_bf1358 = 0; g_bf1354 = 0; g_bf131c = 0; }
extern CClass_93b9e0 gObj_93b9e0;   // 0x93b9e0
extern CClass_bf2278 gObj_bf2278;   // 0xbf2278
extern char* g_c5d0fc;              // 0xc5d0fc: AUDIO\CONFIG\EVENTVOL.DAT contents
extern int g_91e68c[8];             // 0x91e68c..0x91e6a8 (word/int/byte fields by offset)
extern int g_91c220[10];            // 0x91c220..0x91c244
void Func_59cbe0();                 // 0x59cbe0
void Func_59cbf0();                 // 0x59cbf0
struct CClass_4efd50 {
    void Func_4efd50(); // 0x4efd50
};
// 0x5d4b60
bool CClass_93c998_5d4b60::Func_5d4b60() {
    char* self = (char*)this;
    Func_59cbe0();
    if (!gSoundHw_bd6f60.Func_4e3f40())
        return false;
    AD(self, 4) = (short)gSoundHw_bd6f60.Func_5d40a0(1);
    if (!gObj_93b9e0.Func_5d40f0(AD(self, 4)))
        return false;
    char* a = (char*)g_91e68c;
    AD(a, 4) = AD(self, 4);
    AD(a, 8) = 8;
    AW(a, 0) = 0;
    AB(a, 0x1c) = 0;
    AD(a, 0xc) = -1;
    AD(a, 0x10) = -1;
    AD(a, 0x14) = 0;
    AD(a, 0x18) = 0;
    char* b = (char*)g_91c220;
    AF(b, 0x14) = -100.0f;
    AD(b, 0) = AD(self, 4);
    AF(b, 0x18) = 1.0f;
    AD(b, 4) = 8;
    AB(b, 0x24) = 3;
    AD(b, 0x1c) = -1;
    AD(b, 0x20) = -1;
    if (!gObj_bf2278.Func_5d44a0())
        return false;
    g_c5d0fc = new char[0xb159];
    FILE* f = FileOpen("AUDIO\\CONFIG\\EVENTVOL.DAT", "r");
    if (!f)
        return false;
    if (FileRead(f, g_c5d0fc, 0xb159) != 0xb159) {
        FileClose(f);
        return false;
    }
    FileClose(f);
    ((CClass_5d4900*)(self + 0xb4))->Func_5d4900();
    Func_512f00(0.0f);
    Func_5d4620();
    Func_5d46e0();
    Func_5d4700();
    Func_5d4840();
    gSoundHw_bd6f60.Func_4e2cb0(0x34, 4);
    gSoundHw_bd6f60.Func_4e2cb0(0x69, 6);
    gSoundHw_bd6f60.Func_4e2cb0(0x33, 0x1f);
    gSoundHw_bd6f60.Func_4e2cb0(0x34, 4);
    Func_5d4b30();
    ((CClass_5d49b0*)(self + 0x2a0))->Func_5d49b0();
    ((CClass_4efd50*)(self + 0x1e38))->Func_4efd50();
    ((CClass_5d4ad0*)(self + 0x4bc))->Func_5d4ad0();
    AB(self, 2) = 0xff;
    AW(self, 0) = 0;
    Func_59cbf0();
    return true;
}
