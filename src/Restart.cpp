#include "Placeable.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

// Unit 0x464ef0-0x465600 (split from unit_44ac20.cpp; start: high objmap boundary).
extern char g_ababfb; // 0xababfb
extern char g_ababf8; // 0xababf8
extern int g_abadcc;  // 0xabadcc
extern int g_abadd0;  // 0xabadd0
extern int g_abadd4;  // 0xabadd4

struct CVec_464 {
    float x, y, z;
};
extern int g_abac90_464[10];      // 0xabac90
extern CVec_464 g_abacb8_464[10]; // 0xabacb8
extern int g_abac40_464[10];      // 0xabac40
extern CVec_464 g_abad30_464[10]; // 0xabad30
extern int g_abac0c_464;          // 0xabac0c
extern int g_abac14_464;          // 0xabac14
extern int g_abac10_464;          // 0xabac10
extern int gFloat;                // 0xabac08
extern int gFloat_abac00;         // 0xabac00
extern char g_ababfb;             // 0xababfb
extern int g_abada8_464;          // 0xabada8
extern int g_abadac_464;          // 0xabadac
extern int g_abadb0_464;          // 0xabadb0
extern char g_ababfa;             // 0xababfa
extern char g_ababf9;             // 0xababf9
extern char g_ababf8;             // 0xababf8

// 0x464ef0
void Func_464ef0() {
    for (int i = 0; i < 10; i++)
        g_abac90_464[i] = 0;
    for (int i = 0; i < 10; i++) {
        g_abacb8_464[i].x = 0.0f;
        g_abacb8_464[i].y = 0.0f;
        g_abacb8_464[i].z = 0.0f;
    }
    for (int i = 0; i < 10; i++)
        g_abac40_464[i] = 0;
    for (int i = 0; i < 10; i++) {
        g_abad30_464[i].x = 0.0f;
        g_abad30_464[i].y = 0.0f;
        g_abad30_464[i].z = 0.0f;
    }
    g_abac0c_464 = 0;
    g_abac14_464 = 0;
    g_abac10_464 = 0;
    gFloat = 0;
    gFloat_abac00 = 0;
    g_ababfb = 0;
    g_abada8_464 = 0;
    g_abadac_464 = 0;
    g_abadb0_464 = 0;
    g_ababfa = 1;
    g_ababf9 = 1;
    g_ababf8 = 0;
}

extern unsigned short gNumListA_abac14, gNumListB_abac10; // 0xabac14, 0xabac10 (declcheck-ok: Func_464ef0 clears 0xabac14 as an int, 0x465030 counts it as a word)
extern CVector gListAPos_abacb8[];                        // 0xabacb8
extern float gListARadius_abac90[];                       // 0xabac90 (declcheck-ok: Func_464ef0 zeroes the floats as ints)
extern int gListAValue_abac68[];                          // 0xabac68
extern CVector gListBPos_abad30[];                        // 0xabad30
extern float gListBRadius_abac40[];                       // 0xabac40 (declcheck-ok: Func_464ef0 zeroes the floats as ints)
extern int gListBValue_abac18[];                          // 0xabac18
// appends a position, a float and a value to list A (count 0xabac14)
// 0x465030
void AddToListA(const CVector* pos, float r, int v) {
    *(int*)&gListAPos_abacb8[gNumListA_abac14].x = *(int*)&pos->x;
    *(int*)&gListAPos_abacb8[gNumListA_abac14].y = *(int*)&pos->y;
    *(int*)&gListAPos_abacb8[gNumListA_abac14].z = *(int*)&pos->z;
    gListARadius_abac90[gNumListA_abac14] = r;
    gNumListA_abac14++;
    gListAValue_abac68[gNumListA_abac14 - 1] = v;
}

// the same for list B (count 0xabac10)
// 0x465080
void AddToListB(const CVector* pos, float r, int v) {
    *(int*)&gListBPos_abad30[gNumListB_abac10].x = *(int*)&pos->x;
    *(int*)&gListBPos_abad30[gNumListB_abac10].y = *(int*)&pos->y;
    *(int*)&gListBPos_abad30[gNumListB_abac10].z = *(int*)&pos->z;
    gListBRadius_abac40[gNumListB_abac10] = r;
    gNumListB_abac10++;
    gListBValue_abac18[gNumListB_abac10 - 1] = v;
}

// 0x4650d0
void SetInfluencePosition(const CVector* pos, float radius) {
    g_abada8_464 = *(int*)&pos->x;
    g_abadac_464 = *(int*)&pos->y;
    g_abadb0_464 = *(int*)&pos->z;
    *(float*)&g_abac0c_464 = radius;
    g_ababfb = 1;
}

// 0x465110
void Func_465110() { g_ababfb = 0; }

// 0x465120
void Func_465120(int a0, int a1, int a2) {
    g_ababf8 = 1;
    g_abadcc = a0;
    g_abadd0 = a1;
    g_abadd4 = a2;
}

// 0x465150
void Func_465150() { g_ababf8 = 0; }

extern CVector g_abadb4_464;             // 0xabadb4
extern float g_abac04_464;               // 0xabac04
extern double g_8a1d58;                  // 0x8a1d58
extern float g_8a2530;                   // 0x8a2530
int Func_585c80(const CVector* pos);     // 0x585c80
float GetStatValue(unsigned short stat); // 0x56f540

// 0x465160
void Func_465160(CVector pos, CVector* outPos, float* outHeading) {
    short bestIdx = -1;
    if (g_ababfb != 0) {
        *(int*)&outPos->x = g_abada8_464;
        *(int*)&outPos->y = g_abadac_464;
        *(int*)&outPos->z = g_abadb0_464;
        *(int*)outHeading = g_abac0c_464;
        g_ababfb = 0;
        return;
    }
    if (g_ababf8 != 0) {
        *(int*)&pos.x = g_abadcc;
        *(int*)&pos.y = g_abadd0;
        *(int*)&pos.z = g_abadd4;
        g_ababf8 = 0;
    }
    float extraRadius = *(float*)&gFloat;
    if (extraRadius > 0.0f) {
        float dx = pos.x - g_abadb4_464.x;
        float dy = pos.y - g_abadb4_464.y;
        float dz = pos.z - g_abadb4_464.z;
        if ((float)sqrt(dx * dx + dy * dy + dz * dz) < extraRadius) {
            *outPos = g_abadb4_464;
            *outHeading = g_abac04_464;
            return;
        }
    }
    int posZone = Func_585c80(&pos);
    float bestDist = 1e+07f;
    for (unsigned short i = 0; i < gNumListA_abac14; i++) {
        if ((double)gListAValue_abac68[i] <= GetStatValue(0xb5)) {
            float dx = pos.x - gListAPos_abacb8[i].x;
            float dy = pos.y - gListAPos_abacb8[i].y;
            float dz = pos.z - gListAPos_abacb8[i].z;
            float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
            if (posZone != 0 && posZone != Func_585c80(&gListAPos_abacb8[i])) {
                dist = dist * (float)6.0;
            }
            if (dist < bestDist) {
                bestDist = dist;
                bestIdx = (short)i;
            }
        }
    }
    if (bestIdx >= 0) {
        *outPos = gListAPos_abacb8[bestIdx];
        *outHeading = gListARadius_abac90[bestIdx];
    }
}

extern CVector g_abadc0_464; // 0xabadc0
extern float g_ababfc_464;   // 0xababfc
extern float g_8a2488;       // 0x8a2488

// 0x465390
void Func_465390(CVector pos, CVector* outPos, float* outHeading) {
    short bestIdx = -1;
    if (g_ababfb != 0) {
        *(int*)&outPos->x = g_abada8_464;
        *(int*)&outPos->y = g_abadac_464;
        *(int*)&outPos->z = g_abadb0_464;
        *(int*)outHeading = g_abac0c_464;
        g_ababfb = 0;
        return;
    }
    if (g_ababf8 != 0) {
        *(int*)&pos.x = g_abadcc;
        *(int*)&pos.y = g_abadd0;
        *(int*)&pos.z = g_abadd4;
        g_ababf8 = 0;
    }
    float extraRadius = *(float*)&gFloat_abac00;
    if (extraRadius > 0.0f) {
        float dx = pos.x - g_abadc0_464.x;
        float dy = pos.y - g_abadc0_464.y;
        float dz = pos.z - g_abadc0_464.z;
        if ((float)sqrt(dx * dx + dy * dy + dz * dz) < extraRadius) {
            *outPos = g_abadc0_464;
            *outHeading = g_ababfc_464;
            return;
        }
    }
    int posZone = Func_585c80(&pos);
    float bestDist = 99999.9f;
    for (unsigned short i = 0; i < gNumListB_abac10; i++) {
        if ((float)gListBValue_abac18[i] <= GetStatValue(0xb5)) {
            float dx = pos.x - gListBPos_abad30[i].x;
            float dy = pos.y - gListBPos_abad30[i].y;
            float dz = pos.z - gListBPos_abad30[i].z;
            float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
            if (posZone != 0 && posZone != Func_585c80(&gListBPos_abad30[i])) {
                dist = dist * (float)6.0;
            }
            if (dist < bestDist) {
                bestDist = dist;
                bestIdx = (short)i;
            }
        }
    }
    if (bestIdx >= 0) {
        *outPos = gListBPos_abad30[bestIdx];
        *outHeading = gListBRadius_abac40[bestIdx];
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914ad4; // 0x914ad4
// 0x899560 target: ??__Eg_abaa58@@YAXXZ
float g_abaa58 = g_914ad4 * 10.0; // 0xabaa58

// 0x4655c0
void CMatrix::SetTranslationFromVector(const CVector* pos) {
    SetTranslateOnly(pos->x, pos->y, pos->z);
}
