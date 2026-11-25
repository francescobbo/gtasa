#include <math.h>
#include <string.h>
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

struct CCamera_444 {
    void RestoreWithJumpCut(int a, int b, int c); // 0x518690
    void Fade(float seconds, short direction);    // 0x5172f0
};
extern CCamera_444 gCamera_444;  // 0xbfc448
extern int gGameLogicState_9e2358; // 0x9e2358
extern const float gHalf_8a1e20;     // 0x8a1e20 (0.5; a separate constant from the 0.5 at 0x8bae28)
char* GetPad_444(int i);           // 0x550530
// leaves the game-logic state (2: restores the camera with a fade-in) unless keep and state 4
// 0x4441f0
void ResetGameLogicState_4441f0(char keep) {
    if (keep && gGameLogicState_9e2358 == 4)
        return;
    if (gGameLogicState_9e2358 == 2) {
        gCamera_444.RestoreWithJumpCut(0, 0, 0);
        gCamera_444.Fade(gHalf_8a1e20, 1);
    }
    gGameLogicState_9e2358 = 0;
    *(unsigned short*)(GetPad_444(0) + 0x10e) &= 0xfeff;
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

struct CWeaponCtor_444 {
    CWeaponCtor_444* Construct();
    char b[0x1c];
};
// CWeapon ctor (0x1c): fx +0x14 and +0x18 cleared
// 0x444ba0
CWeaponCtor_444* CWeaponCtor_444::Construct() {
    *(short*)(b + 0x14) = 0;
    *(int*)(b + 0x18) = 0;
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

struct CMatrix_449 {
    void UpdateRwMatrix(float* rw); // 0x5b11d0
};
struct CPlaceable_449 {
    void UpdateRwMatrix(float* rw); // 0x560070
};
struct CEntity_449 {
    void UpdateRW();
    char b[0x20];
};
// the rw frame matrix from the entity's matrix (or placement)
// 0x449e50
void CEntity_449::UpdateRW() {
    if (!*(char**)(b + 0x18))
        return;
    float* rw = (float*)(*(char**)(*(char**)(b + 0x18) + 4) + 0x10);
    if (*(char**)(b + 0x14))
        (*(CMatrix_449**)(b + 0x14))->UpdateRwMatrix(rw);
    else
        ((CPlaceable_449*)(b + 4))->UpdateRwMatrix(rw);
}

// 0x449ea0
int CUnk_4437ab::Func_449ea0(unsigned char a0) { return a0 * 224 + (int)this + 20; }

// 0x449f40
void CUnk_4437ab::Func_449f40(char a0) { field_4d = a0; }

extern char g_lit_bc5bc0[]; // 0xbc5bc0
// 0x449f70
int Func_449f70(int a0) { return a0 * 4 + (int)g_lit_bc5bc0; }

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

// Garages (0xd8 each at 0x9e3ac0, count 0x9e3ab4): base corner, two edge directions (normalised)
// and lengths, top z, xy bounds, name, type, flags. Fields by offset.
extern char gGarages_9e3ac0[][0xd8]; // 0x9e3ac0
extern unsigned gNumGarages_9e3ab4;  // 0x9e3ab4
static float Min4_44a(float a, float b, float c, float d) { float m = a < b ? a : b; m = m < c ? m : c; return m < d ? m : d; }
static float Max4_44a(float a, float b, float c, float d) { float m = a > b ? a : b; m = m > c ? m : c; return m > d ? m : d; }
// adds a garage (corner p1, neighbours p2 and p3, top z); returns its index
// 0x44a0c0
unsigned short AddGarage_44a0c0(float x1, float y1, float z1, float x2, float y2, float x3, float y3, float ztop,
                                char type, int, const char* name, unsigned char flags) {
    unsigned n = gNumGarages_9e3ab4;
    char* g = gGarages_9e3ac0[n];
    float* f = (float*)g;
    f[10] = Min4_44a(x1, x2, x3, x2 + x3 - x1);
    f[11] = Max4_44a(x1, x2, x3, x2 + x3 - x1);
    f[12] = Min4_44a(y1, y2, y3, y2 + y3 - y1);
    f[13] = Max4_44a(y1, y2, y3, y2 + y3 - y1);
    f[0] = x1;
    f[1] = y1;
    f[2] = z1;
    f[3] = x2 - x1;
    f[4] = y2 - y1;
    f[5] = x3 - x1;
    f[6] = y3 - y1;
    f[7] = ztop;
    f[8] = sqrtf(f[3] * f[3] + f[4] * f[4]);
    f[3] /= f[8];
    f[4] /= f[8];
    f[9] = sqrtf(f[5] * f[5] + f[6] * f[6]);
    f[5] /= f[9];
    f[6] /= f[9];
    g[0x4c] = type;
    g[0x4f] = type;
    strncpy(g + 0x44, name, 7);
    unsigned char& b = *(unsigned char*)(g + 0x4e);
    if (flags & 1) b |= 8; else b &= 0xf7;
    if (flags & 2) b |= 0x10; else b &= 0xef;
    if (flags & 4) b |= 0x20; else b &= 0xdf;
    gNumGarages_9e3ab4 = n + 1;
    return (unsigned short)n;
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

struct CAEDoorAudio_44b {
    void Initialise(); // 0x4e7150
};
extern char g_9e3a75_44b;        // 0x9e3a75
extern short gGarageCars_9e267a[]; // 0x9e267a: 4 x 20 stored cars (0x100 apart, groups 0x40 apart)
// garages back to their initial state (types 2-5 start closed with a full door)
// 0x44bb60
void InitGarages_44bb60() {
    for (unsigned i = 0; i < gNumGarages_9e3ab4; i++) {
        char* g = gGarages_9e3ac0[i];
        g[0x4c] = g[0x4f];
        g[0x4d] = 0;
        *(int*)(g + 0x3c) = 0;
        g[0x4e] = (g[0x4e] & 0x39) | 0x40;
        unsigned char t = (unsigned char)g[0x4c];
        if (t >= 1 && t <= 0x2d && t != 0xd) {
            if (t >= 2 && t <= 5) {
                g[0x4d] = 1;
                *(float*)(g + 0x38) = 1.0f;
            } else {
                g[0x4d] = 0;
                *(float*)(g + 0x38) = 0.0f;
            }
        }
        ((CAEDoorAudio_44b*)(g + 0x50))->Initialise();
    }
    g_9e3a75_44b = 0;
    for (int k = 0; k < 4; k++)
        for (int j = 0; j < 0x14; j++)
            gGarageCars_9e267a[k * 0x20 + j * 0x80] = 0;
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

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
void RequestModel_451(int id, int flags);    // 0x408b00
static int PathArea_451(float v) {
    int a = (int)v;
    return a < 0 ? 0 : a > 6 ? 7 : a;
}
struct CPathFind_451 {
    void LoadSceneForPathNodes(float x, float y, float z);
};
// requests the path node areas (750 m squares) within 350 m of the position
// 0x451780
void CPathFind_451::LoadSceneForPathNodes(float x, float y, float) {
    memset(gPathAreaRequested_9e6a28, 0, 0x40);
    int x0 = PathArea_451((float)((x - 350.0 - -3000.0) / 750.0));
    int x1 = PathArea_451((float)((x + 350.0 - -3000.0) / 750.0));
    int y0 = PathArea_451((float)((y - 350.0 - -3000.0) / 750.0));
    int y1 = PathArea_451((float)((y + 350.0 - -3000.0) / 750.0));
    for (int i = x0; i <= x1; i++)
        if (y0 <= y1)
            memset(&gPathAreaRequested_9e6a28[i][y0], 1, y1 - y0 + 1);
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            if (gPathAreaRequested_9e6a28[i][j])
                RequestModel_451(0x63a7 + i + j * 8, 0);
}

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

// Pickups (0x20 each at 0x9f02d8, 620): +0 ?, object +4, ammo +8, timer +0xc, position * 8 +0x10..
// +0x14, money +0x16, model +0x18, reference +0x1a, type +0x1c, flags +0x1d. Fields by offset.
struct CPickup_459 {
    bool IsVisible();
    void GiveUsAPickUpObject(void** obj, int slot); // 0x45af10
    int   field_0;
    void* object;
    int   ammo;
    int   timer;
    short x, y, z;
    short money;
    short model;
    unsigned short ref;
    unsigned char type;
    unsigned char flags;
    short pad_1e;
};
extern CPickup_459 gPickups_9f02d8[620]; // 0x9f02d8
extern char gCameraPlaceable_bfc448[];  // 0xbfc448 (camera placeable: position +4, matrix +0x14)
// within 100 units (2d) of the camera
// 0x459b80
bool CPickup_459::IsVisible() {
    float px = x * 0.125f, py = y * 0.125f;
    char* m = *(char**)(gCameraPlaceable_bfc448 + 0x14);
    float* c = m ? (float*)(m + 0x30) : (float*)(gCameraPlaceable_bfc448 + 4);
    float dx = c[0] - px, dy = c[1] - py;
    return sqrtf(dx * dx + dy * dy) < 100.0;
}

struct CEntityDel_45b { virtual void* DeletingDtor(unsigned flags); };
void WorldRemove_45b(void* e); // 0x57c480
void WorldAdd_45b(void* e);    // 0x57c410
extern int gTimeInMs_45b;      // 0xc0fd74
// a new pickup in a free slot (types 0xb / 0xd and forced ones from the top); replaces the oldest
// type 8, then type 4 / 5 one when full. Returns the handle (reference << 16 | slot) or -1.
// 0x45b650
int GenerateNewPickup_45b650(float px, float py, float pz, short model, unsigned char type, int ammo,
                             short money, bool forced, const char* name) {
    int i;
    if (type == 0xd || type == 0xb || forced) {
        for (i = 619; i >= 0; i--)
            if (!gPickups_9f02d8[i].type)
                goto found;
    }
    for (i = 0; i < 620; i++)
        if (!gPickups_9f02d8[i].type)
            goto found;
    for (i = 0; i < 620; i++)
        if (gPickups_9f02d8[i].type == 8)
            goto replace;
    for (i = 0; i < 620; i++)
        if (gPickups_9f02d8[i].type == 4 || gPickups_9f02d8[i].type == 5)
            goto replace;
    return -1;
replace:
    if (gPickups_9f02d8[i].object) {
        WorldRemove_45b(gPickups_9f02d8[i].object);
        if (gPickups_9f02d8[i].object)
            ((CEntityDel_45b*)gPickups_9f02d8[i].object)->DeletingDtor(1);
        gPickups_9f02d8[i].object = 0;
    }
found:
    {
        CPickup_459* p = &gPickups_9f02d8[i];
        p->type = type;
        p->field_0 = 0;
        p->ammo = ammo;
        p->money = money;
        int t = gTimeInMs_45b;
        p->timer = t;
        p->flags = (unsigned char)((forced & 1) * 2) | (p->flags & 0xf8);
        if (type == 4)
            p->timer = t + 20000;
        else if (type == 5)
            p->timer = t + 120000;
        else if (type == 8)
            p->timer = t + 30000;
        else {
            if (type == 9 || type == 10) {
                p->type = 9;
                p->timer = t + 1500;
            }
            if (type == 0xb || type == 0xc) {
                p->type = 0xb;
                p->timer = t + 1500;
            }
        }
        p->model = model;
        int prop = !name ? 0 : !_stricmp("PROP_3", name) ? 1 : _stricmp("PROP_4", name) ? 0 : 2;
        p->flags ^= ((prop << 4) ^ p->flags) & 0x70;
        p->x = (short)(px * 8.0);
        p->y = (short)(py * 8.0);
        p->z = (short)(pz * 8.0);
        bool vis = p->IsVisible();
        p->object = 0;
        p->flags ^= ((vis << 3) ^ p->flags) & 8;
        if (p->flags & 8) {
            p->GiveUsAPickUpObject(&p->object, -1);
            if (p->object)
                WorldAdd_45b(p->object);
        }
        if (p->ref < 0xfffe) {
            p->ref++;
            return (p->ref << 16) | i;
        }
        p->ref = 1;
        return i | 0x10000;
    }
}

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
