#include "Placeable.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"

// Unit 0x45f3e0-0x464ef0 (split from unit_44ac20.cpp; start: medium objmap boundary).
extern char g_abaa48; // 0xabaa48
extern int g_9f7210[]; // 0x9f7210
extern int g_9f7058[]; // 0x9f7058
extern int g_bc612c; // 0xbc612c
extern char g_914ac4; // 0x914ac4

// 0x45f570
void CUnk_4437ab::Func_45f570(float a0) { field_70 = a0; }

// 0x45f590
void CUnk_4437ab::Func_45f590(float a0) { field_74 = a0; }

// 0x45f5d0
void CUnk_4437ab::Func_45f5d0(float a0) { field_18 = a0; }

// 0x45f5e0
void CUnk_4437ab::Func_45f5e0(float a0) { field_24 = a0; }

// 0x45f640
int Func_45f640(int a0) { return g_bc612c + (a0 + a0 * 4) * 4; }

// 0x45f6b0
void Func_45f6b0() { g_914ac4 = 0; }

// 0x45f6c0
void Func_45f6c0() { g_914ac4 = 1; }

// 0x4605d0
int CUnk_4437ab::Func_4605d0(int a0, float a1) { return Func_460120(a0, a1); }

// 0x460aa0
char Func_460aa0() { return g_abaa48 != 1; }

// 0x460ab0
int Func_460ab0(int a0) { return g_9f7210[a0]; }

// 0x460ac0
int Func_460ac0(int a0) { return g_9f7058[a0]; }

// 0x460ad0
bool Func_460ad0(int a0) { return g_9f7210[a0] >= 0; }

// 0x460af0
bool Func_460af0(int a0) { return g_9f7058[a0] >= 0; }
struct CPool_462 {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_462* gPedPool_462;     // 0xc018a8
extern CPool_462* gVehiclePool_462; // 0xc018ac
extern int  g_9f7534_462;   // 0x9f7534
extern int  g_9f7528_462;   // 0x9f7528
extern int  g_9f752c_462;   // 0x9f752c
extern char g_9f7530_462;   // 0x9f7530
extern char g_abaa48_462;   // 0xabaa48
extern int  g_9f74c0_462[7]; // 0x9f74c0 (+0, +4, +0xc .. +0x18)
extern int  g_9f7544_462;   // 0x9f7544
extern char g_9f753c_462;   // 0x9f753c
extern char* g_9f7538_462;  // 0x9f7538
extern char g_9f7540_462;   // 0x9f7540
extern char g_9f7548_462[]; // 0x9f7548
extern char g_9f74ad_462;   // 0x9f74ad
extern char g_9f7047_462;   // 0x9f7047
extern int  g_9f749c_462;   // 0x9f749c
extern char g_914ac4_462;   // 0x914ac4
// a record of type 0x13: 0x70 bytes of the source copied to +4, then two floats (+0x70, +0x74) as shorts
// 0x460db0
void MakeRecord13_460db0(const int* src, char* out) {
    out[0] = 0x13;
    for (int i = 0; i < 10; i++)
        ((int*)(out + 4))[i] = src[i];
    for (int i = 0; i < 0x12; i++)
        ((int*)(out + 0x2c))[i] = src[10 + i];
    *(short*)(out + 0x74) = (short)*(const float*)(src + 0x1c);
    *(short*)(out + 0x76) = (short)*(const float*)(src + 0x1d);
}

// cutscene / replay-ish state reset; clears a ped flag (0x2000 at +0x470) and a vehicle flag (4 at +0x42b)
// 0x462c70
void Func_462c70() {
    CPool_462* peds = gPedPool_462;
    g_9f7534_462 = 0;
    g_9f7528_462 = 0;
    g_9f752c_462 = 0;
    g_9f7530_462 = 0;
    g_abaa48_462 = 0;
    g_9f74c0_462[6] = g_9f74c0_462[5] = g_9f74c0_462[4] = g_9f74c0_462[3] = 0;
    g_9f74c0_462[1] = g_9f74c0_462[0] = 0;
    g_9f7544_462 = 0;
    g_9f753c_462 = 0;
    g_9f7538_462 = g_9f7548_462;
    g_9f7540_462 = 2;
    g_9f7548_462[0] = 0;
    g_9f74ad_462 = 0;
    g_9f7047_462 = 0;
    g_9f749c_462 = 0;
    g_914ac4_462 = 1;
    for (int i = peds->size; i;) {
        i--;
        if (!(peds->flags[i] & 0x80) && peds->objects + i * 0x7c4)
            *(unsigned*)(peds->objects + i * 0x7c4 + 0x470) &= ~0x2000u;
    }
    CPool_462* vehs = gVehiclePool_462;
    for (int i = vehs->size; i;) {
        i--;
        if (!(vehs->flags[i] & 0x80) && vehs->objects + i * 0xa18)
            *(vehs->objects + i * 0xa18 + 0x42b) &= ~4;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914abc; // 0x914abc
// 0x899540 target: ??__Eg_9f7038@@YAXXZ
float g_9f7038 = g_914abc * 10.0; // 0x9f7038
