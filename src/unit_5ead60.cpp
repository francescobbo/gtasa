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

// Unit 0x5ead60-0x5f1820 (split from unit_5cd0de.cpp; start: medium objmap boundary).
class CUnk_5cd0de;
void Func_5eccb0(int, int); // 0x5eccb0
void Func_5ecd30(int, int); // 0x5ecd30
extern int g_c5d118; // 0xc5d118
void Func_548910(int, int, int); // 0x548910
int Func_778660(int, int); // 0x778660

// 0x5ebac0
int Func_5ebac0(int a0, int a1) { return Func_778660(a1, 0); }

// 0x5ebb00
int Func_5ebb00(int a0, int a1) { return Func_778660(a1, 0); }

// 0x5ebb40
int Func_5ebb40(int a0, int a1, int a2) { return a2; }

// 0x5ebb70
int Func_5ebb70() { return 0; }

// 0x5ebb80
void Func_5ebb80() {}

extern char g_lit_c5db20[]; // 0xc5db20
// 0x5ebbb0
CUnk_5cd0de_4* Func_5ebbb0(CUnk_5cd0de_4* p0) { p0->field_18->field_0 = (int)g_lit_c5db20; p0->field_18->field_4 = 0x32000; return p0; }

// 0x5ebd40
CUnk_5cd0de_4* Func_5ebd40(CUnk_5cd0de_4* p0) { p0->field_18->field_0 = (int)g_lit_c5db20; p0->field_18->field_4 = 0x32000; return p0; }

// 0x5ebd60
bool Func_5ebd60(CUnk_5cd0de_4* p0) {
    Func_548910(g_c5d118, (int)g_lit_c5db20, 0x32000);
    p0->field_18->field_0 = (int)g_lit_c5db20;
    p0->field_18->field_4 = 0x32000;
    return true;
}

// 0x5ec2f0
void CUnk_5cd0de::Func_5ec2f0(int a0) { field_0 = a0; }

extern char g_lit_ca3100[]; // 0xca3100
// 0x5ec940
int Func_5ec940(int a0) { return a0 * 260 + (int)g_lit_ca3100; }

extern char g_lit_b0d05c[]; // 0xb0d05c
extern char g_lit_b0d068[]; // 0xb0d068
// 0x5ef8e0
bool Func_5ef8e0() { Func_5eccb0((int)g_lit_b0d05c, 4); Func_5eccb0((int)g_lit_b0d068, 6720); return true; }

// 0x5ef910
bool Func_5ef910() { Func_5ecd30((int)g_lit_b0d05c, 4); Func_5ecd30((int)g_lit_b0d068, 6720); return true; }

// 0x5f1800
int CUnk_5cd0de::Func_5f1800(int a0) { return field_230[a0]; }
