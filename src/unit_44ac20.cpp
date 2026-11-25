#include <stdio.h>
// Unit around 0x44ac20. is byte +0x4d of entry i (216-byte records at 0x9e3ac0) zero?
// Note: `return f == 0;` does NOT match (MSVC emits xor/cmp reg); if/return does.
class SUnk_9e3b0c;
extern int g_9e3ab4; // 0x9e3ab4
class SUnk_9e3b0d;
class SUnk_9f02f2;
extern int g_9ef5f0; // 0x9ef5f0
extern int g_c100d0; // 0xc100d0
extern int g_c10260; // 0xc10260
extern char g_abaa48; // 0xabaa48
extern int g_9f7210[]; // 0x9f7210
extern int g_9f7058[]; // 0x9f7058
extern int g_bc612c; // 0xbc612c
extern int g_9e64f8[]; // 0x9e64f8
extern int g_9e6518; // 0x9e6518
extern int g_9ef5bc[]; // 0x9ef5bc
extern char g_9e3a74; // 0x9e3a74
extern char g_914ac4; // 0x914ac4
extern char g_ababfb; // 0xababfb
extern char g_ababf8; // 0xababf8
extern char g_916448; // 0x916448
extern char g_916449; // 0x916449
extern int g_9e25ec; // 0x9e25ec
extern float g_9e25fc; // 0x9e25fc
extern int g_9e2604; // 0x9e2604
extern char g_9e2630; // 0x9e2630
extern int g_9e2634; // 0x9e2634
extern char g_9e2640; // 0x9e2640
extern int g_abadcc; // 0xabadcc
extern int g_abadd0; // 0xabadd0
extern int g_abadd4; // 0xabadd4
extern char g_9e2306; // 0x9e2306
extern char g_9e2307; // 0x9e2307
extern int g_9e230c; // 0x9e230c
extern int g_9e2358; // 0x9e2358
extern int g_9e2360; // 0x9e2360
extern char g_9e2364; // 0x9e2364
extern int g_9e2368; // 0x9e2368
extern int g_9e236c; // 0x9e236c
extern char g_9e6a6f; // 0x9e6a6f
extern int g_9ef5b0; // 0x9ef5b0
extern int g_9ef5b4; // 0x9ef5b4
extern int g_9ef5b8; // 0x9ef5b8
struct CEntry216 {
    char pad[0x4d];
    unsigned char field4d;
    char pad2[0xd8 - 0x4e];
};
extern CEntry216 g_entries216[];
class SUnk_9e3b0c { // placeholder: struct array element, size 0xd8
public:
    char field_0; // +0x0
    char field_1; // +0x1
    char pad_2[0xd6];
};

class CUnk_4437ab { // placeholder: class unknown (row 0x4437ab)
public:
    void Func_450ba0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16);
    void Func_450bb0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
    void Func_450bc0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13);
    void Func_450bd0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16);
    void Func_443e00(char a0);
    void Func_449f40(char a0);
    void Func_450270(char a0);
    void Func_450850(int a0);
    void Func_450860(int a0);
    void Func_451680();
    void Func_451fa0();
    void Func_458150(float a0);
    void Func_45f570(float a0);
    void Func_45f590(float a0);
    void Func_45f5d0(float a0);
    void Func_45f5e0(float a0);
    void Func_446750(char a0);
    void Func_446760(float a0);
    void Func_446770(float a0);
    void Func_443dc0(CUnk_4437ab* p0);
    void Func_451650(CUnk_4437ab* p0);
    CUnk_4437ab* Func_444b70(CUnk_4437ab* p0);
    int Func_450820(int a0);
    unsigned short Func_458120(unsigned short a0);
    void Func_4519e0(int a0, int a1);
    int Func_460120(int, float); // 0x460120
    int Func_4605d0(int a0, float a1);
    void Func_44ac40();
    void Func_44ac60();
    int Func_443d40();
    char Func_458500(int a0);
    float Func_451250(int a0);
    float Func_451270(int a0);
    int Func_449ea0(unsigned char a0);
    void Func_450cb0();
    int Func_456a60(float, float, float, float, float, float, int, int, int); // 0x456a60
    int Func_456ce0(float a0, float a1, float a2, float a3, float a4, float a5, int a6, int a7);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
    int field_10; // +0x10
    char field_14; // +0x14
    char pad_15[0x1];
    short field_16; // +0x16
    float field_18; // +0x18
    float field_1c; // +0x1c
    char pad_20[0x4];
    float field_24; // +0x24
    char pad_28[0x6];
    unsigned short field_2e; // +0x2e
    char pad_30[0x10];
    char field_40; // +0x40
    char pad_41[0x5];
    short field_46; // +0x46
    char pad_48[0x5];
    char field_4d; // +0x4d
    char pad_4e[0x22];
    float field_70; // +0x70
    float field_74; // +0x74
    char pad_78[0x4e0];
    float field_558; // +0x558
    float field_55c; // +0x55c
    char pad_560[0x1ba];
    char field_71a; // +0x71a
    char pad_71b[0x2e4d];
    int field_3568; // +0x3568
    char pad_356c[0x700];
    char field_3c6c; // +0x3c6c
};

class CUnk_4437ab_2 { // placeholder: class unknown (row 0x4437ab)
public:
    int Func_443e10(int a0);
    float Func_458da0();
    float Func_458dc0();
    float Func_458de0();
    float Func_45db60();
    char Func_458cc0(int a0);
    void Func_458cf0(unsigned char a0);
    int field_0[1]; // +0x0
    char pad_4[0x4];
    short field_8; // +0x8
    char pad_a[0x6];
    short field_10; // +0x10
    short field_12; // +0x12
    short field_14; // +0x14
    char pad_16[0x2];
    int field_18; // +0x18
    char pad_1c[0x24];
    unsigned int : 23;
    unsigned int field_40_b23 : 1; // +0x40
    unsigned int : 8;
};

class CUnk_4437ab_4 { // placeholder: class unknown (row 0x4437ab)
public:
    bool Func_4508f0(CUnk_4437ab_4* p0);
    int field_0; // +0x0
    int field_4[1]; // +0x4
};

class CUnk_4437ab_3 { // placeholder: class unknown (row 0x4437ab)
public:
    bool Func_450ce0(CUnk_4437ab_3* p0);
    char pad_0[0x1a];
    char field_1a; // +0x1a
};

class SUnk_9e3b0d { // placeholder: struct array element, size 0xd8
public:
    char field_0; // +0x0
    char pad_1[0xd7];
};

class SUnk_9f02f2 { // placeholder: struct array element, size 0x20
public:
    unsigned short field_0; // +0x0
    char pad_2[0x1e];
};

extern SUnk_9e3b0d g_9e3b0d[]; // 0x9e3b0d
extern SUnk_9f02f2 g_9f02f2[]; // 0x9f02f2
extern SUnk_9e3b0c g_9e3b0c[]; // 0x9e3b0c
// 0x443d40
int CUnk_4437ab::Func_443d40() {
    if (field_16 && !field_46) {
        return 1;
    }
    return 0;
}

// 0x443dc0
void CUnk_4437ab::Func_443dc0(CUnk_4437ab* p0) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
    field_c = p0->field_c;
    field_10 = p0->field_10;
}

// 0x443e00
void CUnk_4437ab::Func_443e00(char a0) { field_14 = a0; }

// 0x443e10
int CUnk_4437ab_2::Func_443e10(int a0) { return field_0[a0]; }

// 0x443e60
void Func_443e60() {
    g_9e2364 = 1;
    g_9e2358 = 0;
    g_9e230c = 0;
    g_9e2307 = 0;
    g_9e2360 = 0;
    g_9e2368 = 0;
    g_9e236c = 0;
    g_9e2306 = 0;
}

// 0x444000
int Func_444000() {
    if (g_c100d0 && g_c10260) {
        return 1;
    }
    return 0;
}

// 0x444340
bool Func_444340() {
    if (g_9e2358 == 5) {
        g_9e2358 = 0;
        return true;
    }
    return false;
}

// 0x444b70
CUnk_4437ab* CUnk_4437ab::Func_444b70(CUnk_4437ab* p0) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
    field_c = p0->field_c;
    field_10 = p0->field_10;
    return this;
}

// 0x446750
void CUnk_4437ab::Func_446750(char a0) { field_71a = a0; }

// 0x446760
void CUnk_4437ab::Func_446760(float a0) { field_55c = a0; }

// 0x446770
void CUnk_4437ab::Func_446770(float a0) { field_558 = a0; }

// 0x446780
void Func_446780() { g_9e25fc = 0.0f; g_9e2630 = 0; g_9e2604 = 0; g_9e25ec = 0; g_9e2634 = 0; g_9e2640 = 0; }

// 0x446840
bool Func_446840() { return g_9e2604 != 0; }

// 0x446930
int Func_446930() {
    if (!g_9e2604 && !g_9e25ec) {
        return 0;
    }
    return 1;
}

// 0x446950
int Func_446950() {
    if (!g_9e2604 && g_9e25ec != 2) {
        return 0;
    }
    return 1;
}

// 0x449ea0
int CUnk_4437ab::Func_449ea0(unsigned char a0) { return a0 * 224 + (int)this + 20; }

// 0x449f40
void CUnk_4437ab::Func_449f40(char a0) { field_4d = a0; }

// 0x449f70
int Func_449f70(int a0) { return a0 * 4 + 0xbc5bc0; }

// 0x449f80
void Func_449f80(char a0, char a1) { g_916448 = a0; g_916449 = a1; }

extern int  g_9e3ab4_44a; // 0x9e3ab4
extern int  g_9e3aac_44a; // 0x9e3aac
extern int  g_9e3ab0_44a; // 0x9e3ab0
extern char g_9e3a98_44a; // 0x9e3a98
extern char g_9e3a77_44a; // 0x9e3a77
extern int  g_9e3a94_44a; // 0x9e3a94
extern int  g_9e3a90_44a; // 0x9e3a90
extern int  g_9e3a8c_44a; // 0x9e3a8c
extern int  g_9e3a7c_44a[4]; // 0x9e3a7c
extern int  g_9e3a78_44a; // 0x9e3a78
extern int  g_9e3a70_44a; // 0x9e3a70
extern int  g_9e3a6c_44a; // 0x9e3a6c
extern char g_9e3a75_44a; // 0x9e3a75
extern char g_9e267a_44a[20][0x100]; // 0x9e267a: 20 rows; 4 shorts per row at 0x40 apart cleared
// 0x44a000
void Func_44a000() {
    g_9e3ab4_44a = 0;
    g_9e3aac_44a = 0;
    g_9e3ab0_44a = 0;
    g_9e3a98_44a = 0;
    g_9e3a77_44a = 0;
    g_9e3a94_44a = 0;
    g_9e3a90_44a = 0;
    g_9e3a8c_44a = 0;
    for (int i = 0; i < 4; i++)
        g_9e3a7c_44a[i] = 0;
    g_9e3a78_44a = -1;
    g_9e3a70_44a = 0;
    g_9e3a6c_44a = -1;
    g_9e3a75_44a = 0;
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 20; i++)
            *(short*)&g_9e267a_44a[i][j * 0x40] = 0;
}

// 0x44ab80
bool Func_44ab80(short a0) { return g_9e3b0d[a0].field_0 == 5; }

// 0x44ac20
bool IsField4dZero(short i) {
    if (g_entries216[i].field4d)
        return false;
    return true;
}

// 0x44ac40
void CUnk_4437ab::Func_44ac40() {
    if (field_4d) {
        if (field_4d != 2) {
            if (field_4d == 5) {
                field_4d = 3;
            }
            return;
        }
    }
    field_4d = 3;
}

// 0x44ac60
void CUnk_4437ab::Func_44ac60() {
    if (field_4d != 1) {
        if (field_4d == 3) {
            field_4d = 2;
        }
        return;
    }
    field_4d = 2;
}

// 0x44b520
char Func_44b520() { return g_9e3a74; }

// 0x44bb30
void Func_44bb30(char a0) {
    if (g_9e3ab4) {
        unsigned i;
        for (i = 0; i < g_9e3ab4; i++) {
            if (g_9e3b0c[i].field_0 == 5) {
                g_9e3b0c[i].field_1 = a0 != 0;
            }
        }
        return;
    }
}

// 0x450270
void CUnk_4437ab::Func_450270(char a0) { field_40 = a0; }

// The object at 0xc0fd80 (fields by offset; four 0x44-byte entries at +0x40).
struct CObj_c0fd80 {
    void Func_450350();
    int   field_0, field_4, field_8;
    short field_c;
    char  pad_e[0x2a];
    short field_38;
    int   field_3c;
    struct Entry { int a, b, c, d, e; char pad[0x2a]; short f3e; int pad_40; } entries[4];
    char  pad_150;
    char  field_151;
};
// 0x450350
void CObj_c0fd80::Func_450350() {
    field_151 = 0;
    for (int i = 0; i < 4; i++) {
        entries[i].a = 0;
        entries[i].b = 0;
        entries[i].c = 0;
        entries[i].d = 0;
        entries[i].e = 0;
        entries[i].f3e = 0x100;
    }
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_38 = 0x100;
    field_3c = 0xc;
}

// 0x450820
int CUnk_4437ab::Func_450820(int a0) { return a0 & 511; }

// 0x450850
void CUnk_4437ab::Func_450850(int a0) { field_4 = a0; }

// 0x450860
void CUnk_4437ab::Func_450860(int a0) { field_0 = a0; }

// 0x4508f0
bool CUnk_4437ab_4::Func_4508f0(CUnk_4437ab_4* p0) {
    if (field_0 < 8) {
        field_4[field_0] = p0->field_0;
        field_0++;
        return true;
    }
    return false;
}

extern int g_9e6a84_450; // 0x9e6a84
struct CObj_9e6a90 { void Func_450940(); };
// clears the object at 0x9e6a90 (seven 0x48-int tables, eight ids -1); fields by offset
// 0x450940
void CObj_9e6a90::Func_450940() {
    char* p = (char*)this;
    g_9e6a84_450 = 0;
    *(int*)(p + 0x3568) = 0;
    p[0x3c6c] = 0;
    static const int tables[7] = {0x804, 0x924, 0xa44, 0xb64, 0xc84, 0xda4, 0xea4};
    for (int i = 0; i < 0x48; i++)
        for (int t = 0; t < 7; t++)
            *(int*)(p + tables[t] + i * 4) = 0;
    for (int i = 0; i < 8; i++)
        *(int*)(p + 0x3548 + i * 4) = -1;
}

// 0x4509d0
void Func_4509d0() {}

// 0x450b90
void Func_450b90() {}

// 0x450ba0
void CUnk_4437ab::Func_450ba0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16) {}

// 0x450bb0
void CUnk_4437ab::Func_450bb0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11) {}

// 0x450bc0
void CUnk_4437ab::Func_450bc0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13) {}

// 0x450bd0
void CUnk_4437ab::Func_450bd0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16) {}

// 0x450cb0
void CUnk_4437ab::Func_450cb0() { field_3568 = field_3568 >= 54 ? 54 : field_3568; }

// 0x450ce0
bool CUnk_4437ab_3::Func_450ce0(CUnk_4437ab_3* p0) {
    if ((unsigned char)p0->field_1a >> 4 != 1 && (unsigned char)p0->field_1a >> 4 != 2) {
        return true;
    }
    return false;
}

// 0x451250
float CUnk_4437ab::Func_451250(int a0) { return a0 * 750.0 - 3000.0; }

// 0x451270
float CUnk_4437ab::Func_451270(int a0) { return a0 * 750.0 - 3000.0; }

// 0x451650
void CUnk_4437ab::Func_451650(CUnk_4437ab* p0) { g_9ef5b0 = p0->field_0; g_9ef5b4 = p0->field_4; g_9ef5b8 = p0->field_8; g_9e6a6f = 1; }

// 0x451680
void CUnk_4437ab::Func_451680() { field_3c6c = 0; }

// 0x4519e0
void CUnk_4437ab::Func_4519e0(int a0, int a1) { g_9e64f8[g_9e6518] = a0; g_9ef5bc[g_9e6518] = a1; g_9e6518 = g_9e6518 + 1; }

// 0x451fa0
void CUnk_4437ab::Func_451fa0() { field_3c6c = 0; field_3568 = 0; }

// 0x456ce0
int CUnk_4437ab::Func_456ce0(float a0, float a1, float a2, float a3, float a4, float a5, int a6, int a7) { return Func_456a60(a0, a1, a2, a3, a4, a5, a6, 0, a7); }

// 0x458120
unsigned short CUnk_4437ab::Func_458120(unsigned short a0) { field_2e |= a0; return a0; }

// 0x458150
void CUnk_4437ab::Func_458150(float a0) { field_1c = a0; }

// 0x458500
char CUnk_4437ab::Func_458500(int a0) { return g_9ef5f0 == a0 * 52 + (int)this + 8; }

// 0x458cc0
char CUnk_4437ab_2::Func_458cc0(int a0) { return (field_18 & a0) != 0; }

// 0x458cd0
int Func_458cd0(int a0) {
    if (a0 != 3 && a0 != 4 && a0 != 5) {
        return 0;
    }
    return 1;
}

// 0x458cf0
void CUnk_4437ab_2::Func_458cf0(unsigned char a0) { field_40_b23 = a0; }

// 0x458da0
float CUnk_4437ab_2::Func_458da0() { return field_10 * 0.125; }

// 0x458dc0
float CUnk_4437ab_2::Func_458dc0() { return field_12 * 0.125; }

// 0x458de0
float CUnk_4437ab_2::Func_458de0() { return field_14 * 0.125; }

struct CRec_9f02dc { int a; char pad[0x12]; short b; char c; char pad2[7]; }; // 0x20 bytes
extern short g_9f0090_458;            // 0x9f0090
extern CRec_9f02dc gRecs_9f02dc[620]; // 0x9f02dc
extern int   g_9f0040_458[20];        // 0x9f0040
extern short g_9f003c_458;            // 0x9f003c
extern char  g_914870_458;            // 0x914870
// 0x458e20
void Func_458e20() {
    g_9f0090_458 = 0;
    for (int i = 0; i < 620; i++) {
        gRecs_9f02dc[i].c = 0;
        gRecs_9f02dc[i].b = 1;
        gRecs_9f02dc[i].a = 0;
    }
    for (int i = 0; i < 20; i++)
        g_9f0040_458[i] = 0;
    g_9f003c_458 = 0;
    g_914870_458 = 10;
}

// 0x459680
int Func_459680(int a0) { return g_9f02f2[a0].field_0 << 16 | a0; }

// 0x45db60
float CUnk_4437ab_2::Func_45db60() { return field_8 / 16383.5; }

extern int g_9f50d0_45d[4]; // 0x9f50d0
extern int g_9f50f0_45d[4]; // 0x9f50f0
extern int g_9f5200_45d[32]; // 0x9f5200
struct CRec_9f5284 { int a; int pad; char b; char pad2[7]; };
extern CRec_9f5284 gRecs_9f5284[475]; // 0x9f5284
// 0x45dbd0
void Func_45dbd0() {
    for (int i = 0; i < 4; i++)
        g_9f50d0_45d[i] = 0;
    for (int i = 0; i < 4; i++)
        g_9f50f0_45d[i] = 0;
    for (int i = 0; i < 32; i++)
        g_9f5200_45d[i] = 0;
    for (int i = 0; i < 475; i++) {
        gRecs_9f5284[i].a = 0;
        gRecs_9f5284[i].b = 0;
    }
}

// 0x45e5a0
void Func_45e5a0() {}

// Clears tables at 0x9f50d0..0x9f703c.
struct CEntry_45e7f0 { // 0x10 bytes, 475 entries at 0x9f5284
    int field_0;
    int field_4;
    unsigned char field_8;
    char pad_9[7];
};
extern CEntry_45e7f0 gEntries_9f5284[475]; // 0x9f5284
extern int g_9f50d0[4];  // 0x9f50d0
extern int g_9f50f0[4];  // 0x9f50f0
extern int g_9f5200[32]; // 0x9f5200

struct CCarRec_9f5280 { int number; int data; int pad[2]; };
extern CCarRec_9f5280 gCarRecs_9f5280[]; // 0x9f5280
extern int gNumCarRecs_9f7030;           // 0x9f7030
// registers carrec<n>.rrr; returns its index
// 0x45e5b0
int RegisterCarRecording_45e5b0(const char* name) {
    int n = 0x352;
    if (!sscanf(name, "carrec%d", &n))
        sscanf(name, "CARREC%d", &n);
    int i = gNumCarRecs_9f7030;
    gCarRecs_9f5280[i].number = n;
    gCarRecs_9f5280[i].data = 0;
    gNumCarRecs_9f7030 = i + 1;
    return i;
}

// 0x45e7f0
void Func_45e7f0() {
    for (int i = 0; i < 475; i++)
        gEntries_9f5284[i].field_0 = 0;
    for (int i = 0; i < 4; i++)
        g_9f50d0[i] = 0;
    for (int i = 0; i < 4; i++)
        g_9f50f0[i] = 0;
    for (int i = 0; i < 32; i++)
        g_9f5200[i] = 0;
    for (int i = 0; i < 475; i++) {
        gEntries_9f5284[i].field_0 = 0;
        gEntries_9f5284[i].field_8 = 0;
    }
}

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

// 0x465110
void Func_465110() { g_ababfb = 0; }

// 0x465120
void Func_465120(int a0, int a1, int a2) { g_ababf8 = 1; g_abadcc = a0; g_abadd0 = a1; g_abadd4 = a2; }

// 0x465150
void Func_465150() { g_ababf8 = 0; }
