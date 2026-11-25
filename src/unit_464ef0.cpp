#include "Placeable.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

// Unit 0x464ef0-0x465600 (split from unit_44ac20.cpp; start: high objmap boundary).
extern char g_ababfb; // 0xababfb
extern char g_ababf8; // 0xababf8
extern int g_abadcc; // 0xabadcc
extern int g_abadd0; // 0xabadd0
extern int g_abadd4; // 0xabadd4

struct CVec_464 { float x, y, z; };
extern int      g_abac90_464[10]; // 0xabac90
extern CVec_464 g_abacb8_464[10]; // 0xabacb8
extern int      g_abac40_464[10]; // 0xabac40
extern CVec_464 g_abad30_464[10]; // 0xabad30
extern int  g_abac0c_464; // 0xabac0c
extern int  g_abac14_464; // 0xabac14
extern int  g_abac10_464; // 0xabac10
extern int  g_abac08_464; // 0xabac08
extern int  g_abac00_464; // 0xabac00
extern char g_ababfb_464; // 0xababfb
extern int  g_abada8_464; // 0xabada8
extern int  g_abadac_464; // 0xabadac
extern int  g_abadb0_464; // 0xabadb0
extern char g_ababfa_464; // 0xababfa
extern char g_ababf9_464; // 0xababf9
extern char g_ababf8_464; // 0xababf8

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
    g_abac08_464 = 0;
    g_abac00_464 = 0;
    g_ababfb_464 = 0;
    g_abada8_464 = 0;
    g_abadac_464 = 0;
    g_abadb0_464 = 0;
    g_ababfa_464 = 1;
    g_ababf9_464 = 1;
    g_ababf8_464 = 0;
}

extern unsigned short gNumListA_abac14, gNumListB_abac10; // 0xabac14, 0xabac10 (declcheck-ok: Func_464ef0 clears 0xabac14 as an int, 0x465030 counts it as a word)
extern CVector gListAPos_abacb8[];  // 0xabacb8
extern float gListARadius_abac90[]; // 0xabac90 (declcheck-ok: Func_464ef0 zeroes the floats as ints)
extern int gListAValue_abac68[];    // 0xabac68
extern CVector gListBPos_abad30[];  // 0xabad30
extern float gListBRadius_abac40[]; // 0xabac40 (declcheck-ok: Func_464ef0 zeroes the floats as ints)
extern int gListBValue_abac18[];    // 0xabac18
// appends a position, a float and a value to list A (count 0xabac14)
// 0x465030
void AddToListA_465030(const CVector* pos, float r, int v) {
    unsigned short n = gNumListA_abac14;
    gListAPos_abacb8[n] = *pos;
    gNumListA_abac14 = n + 1;
    gListARadius_abac90[n] = r;
    gListAValue_abac68[n] = v;
}

// the same for list B (count 0xabac10)
// 0x465080
void AddToListB_465080(const CVector* pos, float r, int v) {
    unsigned short n = gNumListB_abac10;
    gListBPos_abad30[n] = *pos;
    gNumListB_abac10 = n + 1;
    gListBRadius_abac40[n] = r;
    gListBValue_abac18[n] = v;
}

// 0x465110
void Func_465110() { g_ababfb = 0; }

// 0x465120
void Func_465120(int a0, int a1, int a2) { g_ababf8 = 1; g_abadcc = a0; g_abadd0 = a1; g_abadd4 = a2; }

// 0x465150
void Func_465150() { g_ababf8 = 0; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914ad4; // 0x914ad4
// 0x899560 target: ??__Eg_abaa58@@YAXXZ
float g_abaa58 = g_914ad4 * 10.0; // 0xabaa58
