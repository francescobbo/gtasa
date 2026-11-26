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

// Unit 0x5ec2c7-0x5f1820 (0x5ead60-0x5ec2c7 is libjpeg: third_party/jpeg-6b) (split from unit_5cd0de.cpp; start: medium objmap boundary).
class CUnk_5cd0de;
void Func_5eccb0(int, int); // 0x5eccb0
void Func_5ecd30(int, int); // 0x5ecd30

class CUnk_5ec2c7 { // placeholder: class unknown (row 0x5ec2c7)
public:
    void Func_5edf70(CUnk_5ec2c7* p0);
    int field_0; // +0x0
    short field_4; // +0x4
    char field_6; // +0x6
    char pad_7[0x1];
    float field_8; // +0x8
    int field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0x3];
    int field_14; // +0x14
    int field_18; // +0x18
    char field_1c; // +0x1c
    char field_1d; // +0x1d
    char field_1e; // +0x1e
    char field_1f; // +0x1f
    char field_20; // +0x20
    char field_21; // +0x21
    char field_22; // +0x22
    char field_23; // +0x23
    char field_24; // +0x24
    char pad_25[0x1];
    short field_26; // +0x26
    char pad_28[0x90];
    int field_b8; // +0xb8
    int field_bc; // +0xbc
    int field_c0; // +0xc0
    int field_c4; // +0xc4
    char pad_c8[0x14];
    unsigned char field_dc; // +0xdc
    char pad_dd[0x53];
    short field_130; // +0x130
    char pad_132[0x2];
    float field_134; // +0x134
    char pad_138[0xc];
    unsigned char field_144; // +0x144
    char pad_145[0x7];
    unsigned char field_14c; // +0x14c
    unsigned char field_14d; // +0x14d
    unsigned char field_14e; // +0x14e
    unsigned char field_14f; // +0x14f
    unsigned char field_150; // +0x150
    unsigned char field_151; // +0x151
    unsigned char field_152; // +0x152
    unsigned char field_153; // +0x153
    unsigned char field_154; // +0x154
    char pad_155[0x1];
    short field_156; // +0x156
};

class CUnk_5ec2c7_2 { // placeholder: class unknown (row 0x5ec2c7)
public:
    void Func_5ee030(CUnk_5ec2c7_2* p0);
    int field_0; // +0x0
    unsigned short field_4; // +0x4
    unsigned char field_6; // +0x6
    char pad_7[0x1];
    float field_8; // +0x8
    int field_c; // +0xc
    unsigned char field_10; // +0x10
    char pad_11[0x3];
    int field_14; // +0x14
    int field_18; // +0x18
    unsigned char field_1c; // +0x1c
    unsigned char field_1d; // +0x1d
    unsigned char field_1e; // +0x1e
    unsigned char field_1f; // +0x1f
    unsigned char field_20; // +0x20
    unsigned char field_21; // +0x21
    unsigned char field_22; // +0x22
    unsigned char field_23; // +0x23
    unsigned char field_24; // +0x24
    char pad_25[0x1];
    short field_26; // +0x26
    char pad_28[0x90];
    int field_b8; // +0xb8
    int field_bc; // +0xbc
    int field_c0; // +0xc0
    int field_c4; // +0xc4
    char pad_c8[0x14];
    char field_dc; // +0xdc
    char pad_dd[0x53];
    short field_130; // +0x130
    char pad_132[0x2];
    float field_134; // +0x134
    char pad_138[0xc];
    short field_144; // +0x144
    char pad_146[0x6];
    char field_14c; // +0x14c
    char field_14d; // +0x14d
    char field_14e; // +0x14e
    char field_14f; // +0x14f
    char field_150; // +0x150
    char field_151; // +0x151
    char field_152; // +0x152
    char field_153; // +0x153
    char field_154; // +0x154
    char pad_155[0x1];
    short field_156; // +0x156
};

// 0x5ec2f0
void CUnk_5cd0de::Func_5ec2f0(int a0) { field_0 = a0; }

extern char g_lit_ca3100[]; // 0xca3100
// 0x5ec940
int Func_5ec940(int a0) { return a0 * 260 + (int)g_lit_ca3100; }

extern char g_lit_b0d05c[]; // 0xb0d05c
extern char g_lit_b0d068[]; // 0xb0d068
// 0x5edf70
void CUnk_5ec2c7::Func_5edf70(CUnk_5ec2c7* p0) {
    field_0 = p0->field_b8;
    field_4 = p0->field_130;
    field_6 = p0->field_dc;
    field_8 = p0->field_134;
    field_c = p0->field_bc;
    field_10 = p0->field_144;
    field_14 = p0->field_c0;
    field_18 = p0->field_c4;
    field_1c = p0->field_14c;
    field_1d = p0->field_14d;
    field_1e = p0->field_14e;
    field_1f = p0->field_14f;
    field_20 = p0->field_150;
    field_21 = p0->field_151;
    field_22 = p0->field_152;
    field_23 = p0->field_153;
    field_24 = p0->field_154;
    field_26 = p0->field_156;
}

// 0x5ee030
void CUnk_5ec2c7_2::Func_5ee030(CUnk_5ec2c7_2* p0) {
    p0->field_b8 = field_0;
    p0->field_130 = field_4;
    p0->field_dc = field_6;
    p0->field_130 = field_4;
    p0->field_134 = field_8;
    p0->field_bc = field_c;
    p0->field_144 = field_10;
    p0->field_c0 = field_14;
    p0->field_c4 = field_18;
    p0->field_14c = field_1c;
    p0->field_14d = field_1d;
    p0->field_14e = field_1e;
    p0->field_14f = field_1f;
    p0->field_150 = field_20;
    p0->field_151 = field_21;
    p0->field_152 = field_22;
    p0->field_153 = field_23;
    p0->field_154 = field_24;
    p0->field_156 = field_26;
}

// 0x5ef8e0
bool Func_5ef8e0() { Func_5eccb0((int)g_lit_b0d05c, 4); Func_5eccb0((int)g_lit_b0d068, 6720); return true; }

// 0x5ef910
bool Func_5ef910() { Func_5ecd30((int)g_lit_b0d05c, 4); Func_5ecd30((int)g_lit_b0d068, 6720); return true; }

// 0x5f1800
int CUnk_5cd0de::Func_5f1800(int a0) { return field_230[a0]; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943fa4; // 0x943fa4
// 0x89b860 target: ??__Eg_c5d10c@@YAXXZ
float g_c5d10c = g_943fa4 * 10.0; // 0xc5d10c
extern float g_943fb8; // 0x943fb8
// 0x89b880 target: ??__Eg_c8fb2c@@YAXXZ
float g_c8fb2c = g_943fb8 * 10.0; // 0xc8fb2c
extern float g_943fcc; // 0x943fcc
// 0x89b8a0 target: ??__Eg_c8fb30@@YAXXZ
float g_c8fb30 = g_943fcc * 10.0; // 0xc8fb30
