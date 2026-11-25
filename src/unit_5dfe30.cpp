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

// Unit 0x5dfe30-0x5ead60 (split from unit_5cd0de.cpp; start: high objmap boundary).
class CUnk_5cd0de;
void Func_5e31d0(int); // 0x5e31d0
void Func_5e3190(int); // 0x5e3190
int Func_5ec240(int, int, int, int, int, int); // 0x5ec240

// 0x5e4cf0
void Func_5e4cf0(int a0) { Func_5e31d0(a0); }

// 0x5e4d00
void Func_5e4d00(int a0) { Func_5e3190(a0); }

// 0x5e5540
CUnk_5cd0de_2* Func_5e5540(CUnk_5cd0de_2* p0) { p0->field_18->field_24 = 1; return p0; }

// 0x5e57c0
CUnk_5cd0de* Func_5e57c0(CUnk_5cd0de* p0) { p0->field_88 = 0; return p0; }

// 0x5e5d80
int Func_5e5d80(CUnk_5cd0de* p0, CUnk_5cd0de* p1, int a2, int a3, int a4) { return Func_5ec240(p1->field_0, a2, a3, 0, a4, p0->field_5c); }

void Fn_lit_5e7270(); // 0x5e7270
// 0x5e7370
CUnk_5cd0de* Func_5e7370(CUnk_5cd0de* p0) { p0->field_190->field_0 = (int)Fn_lit_5e7270; return p0; }

// 0x5e9ca0
CUnk_5cd0de* Func_5e9ca0(int a0, int a1, int a2, CUnk_5cd0de* p3) { p3->field_0 = a2; return p3; }

// 0x5e9cb0
CUnk_5cd0de* Func_5e9cb0(int a0, int a1, int a2, CUnk_5cd0de* p3) { p3->field_0 = 0; return p3; }

void Fn_lit_5ea3b0(); // 0x5ea3b0
void Fn_lit_5ea410(); // 0x5ea410
void Fn_lit_5ea3d0(); // 0x5ea3d0
void Fn_lit_5ea450(); // 0x5ea450
void Fn_lit_5ea500(); // 0x5ea500
extern char g_lit_8b66cc[]; // 0x8b66cc
// 0x5ea520
CUnk_5cd0de_4* Func_5ea520(CUnk_5cd0de_4* p0) {
    p0->field_0 = (int)Fn_lit_5ea3b0;
    p0->field_4 = (int)Fn_lit_5ea410;
    p0->field_8 = (int)Fn_lit_5ea3d0;
    p0->field_c = (int)Fn_lit_5ea450;
    p0->field_10 = (int)Fn_lit_5ea500;
    p0->field_68 = 0;
    p0->field_6c = 0;
    p0->field_14 = 0;
    p0->field_70 = (int)g_lit_8b66cc;
    p0->field_74 = 1;
    p0->field_78 = 0;
    p0->field_7c = 0;
    p0->field_80 = 0;
    return p0;
}
