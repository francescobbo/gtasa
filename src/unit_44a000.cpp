#include "Placeable.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"

// Unit 0x44a000-0x458e20 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): garages
// (0x44a0c0..0x44bb60), then path nodes (0x451250..0x458de0); likely two or more objects, no boundary found between them.
// 0x44ac20: is byte +0x4d of entry i (216-byte records at 0x9e3ac0) zero?
// Note: `return f == 0;` does NOT match (MSVC emits xor/cmp reg); if/return does.
class SUnk_9e3b0c;
extern int g_9e3ab4; // 0x9e3ab4
class SUnk_9e3b0d;
extern int g_9ef5f0; // 0x9ef5f0
extern int g_9e64f8[]; // 0x9e64f8
extern int g_9e6518; // 0x9e6518
extern int g_9ef5bc[]; // 0x9ef5bc
extern char g_9e3a74; // 0x9e3a74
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

extern SUnk_9e3b0d g_9e3b0d[]; // 0x9e3b0d
extern SUnk_9e3b0c g_9e3b0c[]; // 0x9e3b0c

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
// garage fields used here (float index): base 0..1, bottom z 2, edge directions 3..4 / 5..6, top z 7,
// edge lengths 8, 9; type byte +0x4c
struct CGarage_44b {
    bool IsPointInsideGarage(float x, float y, float z, float margin); // 0x44b6a0
    bool IsVehicleAccepted(char* v); // 0x44a5f0
    float CalcDistToGarageRectangleSquared(float x, float y); // 0x44ac70
    bool IsEntityEntirelyOutside(CEntity* e, float margin);   // 0x44bd90
    bool IsPlayerOutsideGarage(float margin);                 // 0x44bee0
    float f[0x36];
};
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

// garage by name (+0x44), -1 if none
// 0x44a550
short FindGarageIndex_44a550(const char* name) {
    for (short i = 0; (unsigned)i < gNumGarages_9e3ab4; i++)
        if (!_stricmp(name, gGarages_9e3ac0[i] + 0x44))
            return i;
    return -1;
}

// garage type (+0x4c); types 2..5 open (door +0x4d, door position +0x38 = 1), 0x2b keeps the door
// 0x44a5a0
void SetGarageType_44a5a0(short i, unsigned char type) {
    char* g = gGarages_9e3ac0[i];
    g[0x4c] = type;
    if (type > 1) {
        if (type < 6) {
            if (g[0x4d])
                return;
            g[0x4d] = 1;
            *(float*)(g + 0x38) = 1.0f;
            return;
        }
        if (type == 0x2b)
            return;
    }
    g[0x4d] = 0;
    *(float*)(g + 0x38) = 0.0f;
}

extern char* gModelInfos_44a5[20000]; // 0xb12818 (+0x4a: handling index)
extern char gHandling_caca24[][0xe0]; // 0xcaca24 (+0xd0: flags)
// a respray garage ('$' / '%' / '&' types) takes the vehicle by its handling flags (0x2000000, 0x4000000,
// neither)
// 0x44a5f0
bool CGarage_44b::IsVehicleAccepted(char* v) {
    if (!v)
        return false;
    char t = ((char*)this)[0x4c];
    unsigned f = *(unsigned*)(gHandling_caca24[(unsigned char)gModelInfos_44a5[*(short*)(v + 0x22)][0x4a]] + 0xd0);
    if (t == '$') {
        if (f & 0x2000000)
            return true;
    } else if (t == '%') {
        if (f & 0x4000000)
            return true;
    } else if (t == '&' && !(f & 0x6000000))
        return true;
    return false;
}

// 0x44ab80
bool Func_44ab80(short a0) { return g_9e3b0d[a0].field_0 == 5; }

// 0x44aba0
void SetGarageFlag2_44aba0(short i) { gGarages_9e3ac0[i][0x4e] |= 2; }

// the garage's door state (+0x4d) is 1 or 4
// 0x44abf0
bool IsGarageDoorState1Or4_44abf0(short i) {
    char s = gGarages_9e3ac0[i][0x4d];
    if (s != 1 && s != 4)
        return false;
    return true;
}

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

// squared 2D distance from the garage's xy bounds (+0x28..+0x34)
// 0x44ac70
float CGarage_44b::CalcDistToGarageRectangleSquared(float x, float y) {
    float dx, dy = 0.0f;
    if (x < f[10])
        dx = x - f[10];
    else if (x <= f[11])
        dx = 0.0f;
    else
        dx = x - f[11];
    if (y < f[12])
        dy = y - f[12];
    else if (f[13] < y)
        dy = y - f[13];
    return dx * dx + dy * dy;
}

// 0x44b520
char Func_44b520() { return g_9e3a74; }

// the point is inside the garage box, grown by margin
// 0x44b6a0
bool CGarage_44b::IsPointInsideGarage(float x, float y, float z, float margin) {
    if (!(f[2] - margin <= z) || !(f[7] + margin >= z))
        return false;
    float a = f[4] * (y - f[1]) + f[3] * (x - f[0]);
    float m = -margin;
    if (!(m <= a) || f[8] + margin < a)
        return false;
    a = f[5] * (x - f[0]) + f[6] * (y - f[1]);
    if (!(a >= m) || !(a <= f[9] + margin))
        return false;
    return true;
}

struct CModelInfo_44b { virtual void v0(); virtual char* AsAtomic(); };
extern CModelInfo_44b* gModelInfos_44b[20000]; // 0xb12818
// an atomic model whose flags (+0x12) say 0x3800 in bits 11-14 (garage door object)
// 0x44bae0
bool IsModelGarageDoor_44bae0(int id) {
    CModelInfo_44b* mi;
    if (id >= 0 && (mi = gModelInfos_44b[id]) && mi->AsAtomic() && (*(unsigned short*)(mi->AsAtomic() + 0x12) & 0x7800) == 0x3800)
        return true;
    return false;
}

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

static inline CVector* PosOf_44b(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
struct CEntityCol_44b { char* GetColModel(); }; // 0x545010
// the entity is outside the garage: its position outside the xy bounds and none of its col spheres
// inside the garage (both grown by margin)
// 0x44bd90
bool CGarage_44b::IsEntityEntirelyOutside(CEntity* e, float margin) {
    if (f[10] - margin < PosOf_44b(e)->x && PosOf_44b(e)->x < f[11] + margin
        && f[12] - margin < PosOf_44b(e)->y && PosOf_44b(e)->y < f[13] + margin)
        return false;
    char* data = *(char**)(((CEntityCol_44b*)e)->GetColModel() + 0x2c);
    if (data)
        for (short i = 0; i < *(short*)data; i++) {
            char* s = *(char**)(data + 8);
            CVector t;
            CVector* p = Func_5b3320(&t, e->GetMatrix(), (CVector*)(s + i * 0x14));
            if (IsPointInsideGarage(p->x, p->y, p->z, *(float*)(*(char**)(data + 8) + 0xc + i * 0x14) + margin))
                return false;
        }
    return true;
}

char* FindPlayerVehicle_44b(int player, bool remote); // 0x560da0
CEntity* FindPlayerPed_44b(int player);                // 0x560ee0
// the player (his vehicle if any) is outside the garage
// 0x44bee0
bool CGarage_44b::IsPlayerOutsideGarage(float margin) {
    if (FindPlayerVehicle_44b(-1, false))
        return IsEntityEntirelyOutside((CEntity*)FindPlayerVehicle_44b(-1, false), margin);
    return IsEntityEntirelyOutside(FindPlayerPed_44b(-1), margin);
}

// the point is inside a garage: types 8, 9, 10 and 0x16 with fixed half-metre margins inlined, type 0
// ignored, the rest through 0x44b6a0 (margin 0.5)
// 0x44cc60
bool IsPointInsideAnyGarage_44cc60(float x, float y, float z) {
    for (CGarage_44b* g = (CGarage_44b*)gGarages_9e3ac0[0]; g < (CGarage_44b*)gGarages_9e3ac0[50]; g++) {
        unsigned char t = ((unsigned char*)g)[0x4c];
        if (t == 0)
            continue;
        if (t == 8 || t == 9 || t == 10 || t == 0x16) {
            if (g->f[2] - 0.5 <= z && z <= g->f[7] + 0.5) {
                float a = g->f[4] * (y - g->f[1]) + g->f[3] * (x - g->f[0]);
                if (-0.5f <= a && a <= g->f[8] + 0.5) {
                    a = (x - g->f[0]) * g->f[5] + g->f[6] * (y - g->f[1]);
                    if (-0.5f <= a && a <= g->f[9] + 0.5)
                        return true;
                }
            }
        } else if (g->IsPointInsideGarage(x, y, z, 0.5f))
            return true;
    }
    return false;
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

extern char  g_abaa48_4504;      // 0xabaa48
extern float gTimeStep_4504;     // 0xc0fd50
extern char  g_bfc485_4504;      // 0xbfc485
extern char  gScriptSpace_ac12d0[]; // 0xac12d0: script globals (the timer's variable at offset +0)
struct CFrontEndAudio_4504 { void Func_512f80(int ev, float a, float b); }; // 0x512f80
extern CFrontEndAudio_4504 gAudio_4504; // 0x93c998
// an on-screen script timer (+0 variable offset, +0x39 counts down, +0x3c beep below n seconds, +0x151
// paused): the variable moves by the frame time in ms; a countdown stops at 0 and beeps near its end
struct COnscreenTimer_450 { void Process(); };
// 0x4504d0
void COnscreenTimer_450::Process() {
    char* b = (char*)this;
    if (g_abaa48_4504 == 1 || b[0x151])
        return;
    int off = *(int*)b;
    if (!off)
        return;
    int old = *(int*)(gScriptSpace_ac12d0 + off);
    int dt = (int)(__int64)(gTimeStep_4504 / 50.0 * 1000.0);
    unsigned secs = old / 1000;
    if (!b[0x39]) {
        *(int*)(gScriptSpace_ac12d0 + off) = old + dt;
        return;
    }
    *(int*)(gScriptSpace_ac12d0 + off) = old - dt;
    if (*(int*)(gScriptSpace_ac12d0 + *(int*)b) < 0) {
        *(int*)(gScriptSpace_ac12d0 + *(int*)b) = 0;
        *(int*)b = 0;
        b[4] = 0;
        b[0x38] = 0;
        return;
    }
    if (secs < *(unsigned*)(b + 0x3c) && !g_bfc485_4504)
        gAudio_4504.Func_512f80(0x21, 0.0f, 1.0f);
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

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
static int PathAreaD_4514(double v) {
    int a = (int)v;
    a = a > 0 ? a : 0;
    return a >= 7 ? 7 : a;
}
// marks the path node areas (750 m squares from -3000) within r of (x, y)
// 0x4514f0
void MarkRegionsForCoors_4514f0(float x, float y, float, float r) {
    float t = x - r;
    int x0 = PathAreaD_4514((t - -3000.0) / 750.0);
    t = x + r;
    int x1 = PathAreaD_4514((t - -3000.0) / 750.0);
    t = y - r;
    int y0 = PathAreaD_4514((t - -3000.0) / 750.0);
    t = y + r;
    int y1 = PathAreaD_4514((t - -3000.0) / 750.0);
    for (int i = x0; i <= x1; i++)
        if (y0 <= y1)
            memset(&gPathAreaRequested_9e6a28[i][y0], 1, y1 - y0 + 1);
}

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

// The path finder at 0x9e6a90 (fields by offset, per area 0..63: nodes +0x804, +0x924, +0xa44, +0xb64,
// +0xc84, +0xda4; counts: nodes +0xfa4, vehicle nodes +0x10c4, +0x11e4, +0x1304, links +0x1424).
// Node: 0x1c bytes, compressed position (shorts, 1/8 m) at +8, flags +0x18 (bit 5) / +0x19 (bit 0).
struct CPathNode_456 { CVector* GetPosition(CVector* out); }; // 0x421b80
struct CPathFind_456 {
    void SwitchNodesInBox(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int area, int c); // 0x4565b0
    void LoadNodes(void* stream, int area);                                // 0x456780
    bool Func_450ce0(char* node);                                          // 0x450ce0
    void Func_455ef0(char* node, char** next1, char** next2, int off, int c); // 0x455ef0
    char* NodesOf(int area) { return *(char**)((char*)this + 0x804 + area * 4); }
    int& Count(int off, int area) { return *(int*)((char*)this + off + area * 4); }
};
void* RwMalloc_456(int size, int hint);                     // 0x778660
unsigned RwStreamRead_456(void* stream, void* buf, unsigned len); // 0x8211e0 (RenderWare)
// the nodes of the area (vehicle nodes or the rest) inside the box are switched on / off (bit 5 of +0x18
// against off; with c, against bit 0 of +0x19), with the nodes 0x455ef0 links them to
// 0x4565b0
void CPathFind_456::SwitchNodesInBox(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int area, int c) {
    if (!NodesOf(area))
        return;
    char offv = (char)off; // off and vehicleNodes are reused below as the out slots of 0x455ef0
    int i, end;
    if ((char)vehicleNodes) {
        end = Count(0x10c4, area);
        i = 0;
    } else {
        i = Count(0x10c4, area);
        end = Count(0xfa4, area);
    }
    for (; i < end; i++) {
        char* n = NodesOf(area) + i * 0x1c;
        float x = (float)(*(short*)(n + 8) * 0.125);
        if (!(x0 <= x) || x1 < x)
            continue;
        float y = (float)(*(short*)(n + 0xa) * 0.125);
        if (!(y0 <= y) || y1 < y)
            continue;
        float z = (float)(*(short*)(n + 0xc) * 0.125);
        if (!(z0 <= z))
            continue;
        CVector p;
        if (z1 < ((CPathNode_456*)n)->GetPosition(&p)->z || !Func_450ce0(n))
            continue;
        bool same;
        if ((char)c)
            same = !(((n[0x18] >> 5) ^ n[0x19]) & 1);
        else
            same = ((n[0x18] >> 5) & 1) == offv;
        if (same)
            continue;
        Func_455ef0(n, (char**)&vehicleNodes, (char**)&off, offv, c);
        while (vehicleNodes)
            Func_455ef0((char*)vehicleNodes, (char**)&vehicleNodes, 0, offv, c);
        while (off)
            Func_455ef0((char*)off, (char**)&off, 0, offv, c);
    }
}

// reads the node area file (counts, nodes, navi nodes, links and link data), resets the per-node flag, and
// applies the stored switch boxes (+0x356c, 0x1c each, count +0x3568) to the area
// 0x456780
void CPathFind_456::LoadNodes(void* stream, int area) {
    RwStreamRead_456(stream, &Count(0xfa4, area), 4);
    RwStreamRead_456(stream, &Count(0x10c4, area), 4);
    RwStreamRead_456(stream, &Count(0x11e4, area), 4);
    RwStreamRead_456(stream, &Count(0x1304, area), 4);
    RwStreamRead_456(stream, &Count(0x1424, area), 4);
    char** nodes = (char**)((char*)this + 0x804 + area * 4);
    if (Count(0xfa4, area)) {
        *nodes = (char*)RwMalloc_456(Count(0xfa4, area) * 0x1c, 0);
        RwStreamRead_456(stream, *nodes, Count(0xfa4, area) * 0x1c);
    } else
        *nodes = (char*)RwMalloc_456(0x1c, 0);
    void** navi = (void**)((char*)this + 0x924 + area * 4);
    if (Count(0x1304, area)) {
        *navi = RwMalloc_456(Count(0x1304, area) * 0xe, 0);
        RwStreamRead_456(stream, *navi, Count(0x1304, area) * 0xe);
    } else
        *navi = 0;
    void** links = (void**)((char*)this + 0xa44 + area * 4);
    void** l2 = (void**)((char*)this + 0xda4 + area * 4);
    void** l3 = (void**)((char*)this + 0xb64 + area * 4);
    void** l4 = (void**)((char*)this + 0xc84 + area * 4);
    int nl = Count(0x1424, area);
    if (nl) {
        *links = RwMalloc_456(nl * 4 + 0x300, 0);
        *l2 = RwMalloc_456(Count(0x1424, area) * 2, 0);
        *l3 = RwMalloc_456(Count(0x1424, area) + 0xc0, 0);
        *l4 = RwMalloc_456(Count(0x1424, area) + 0xc0, 0);
        RwStreamRead_456(stream, *links, Count(0x1424, area) * 4 + 0x300);
        RwStreamRead_456(stream, *l2, Count(0x1424, area) * 2);
        RwStreamRead_456(stream, *l3, Count(0x1424, area) + 0xc0);
        RwStreamRead_456(stream, *l4, Count(0x1424, area) + 0xc0);
    } else {
        *links = 0;
        *l2 = 0;
        *l3 = 0;
        *l4 = 0;
    }
    for (int i = 0; i < Count(0xfa4, area); i++) {
        char* n = NodesOf(area) + i * 0x1c;
        n[0x19] ^= ((n[0x18] >> 5) ^ n[0x19]) & 1;
    }

    for (int i = 0; i < *(int*)((char*)this + 0x3568); i++) {
        float* b = (float*)((char*)this + 0x356c + i * 0x1c);
        unsigned char* f = (unsigned char*)(b + 6);
        SwitchNodesInBox(b[0], b[1], b[2], b[3], b[4], b[5], f[0], f[1], area, 0);
    }

    int* p = (int*)((char*)this + 0x1544 + area * 0x40);
    for (int i = 0; i < 16; i++, p++) {
        p[0x400] = -1;
        *p = -1;
    }
}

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

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_9147b8; // 0x9147b8
// 0x899360 target: ??__Eg_9e2644@@YAXXZ
float g_9e2644 = g_9147b8 * 10.0; // 0x9e2644
extern float g_914810; // 0x914810
// 0x899380 target: ??__Eg_9e3abc@@YAXXZ
float g_9e3abc = g_914810 * 10.0; // 0x9e3abc
extern float g_914824; // 0x914824
// 0x8993d0 target: ??__Eg_9e64f4@@YAXXZ
float g_9e64f4 = g_914824 * 10.0; // 0x9e64f4
extern float g_914838; // 0x914838
// 0x8993f0 target: ??__Eg_9e6a8c@@YAXXZ
float g_9e6a8c = g_914838 * 10.0; // 0x9e6a8c
extern float g_914850; // 0x914850
// 0x899490 target: ??__Eg_9ef5e0@@YAXXZ
float g_9ef5e0 = g_914850 * 10.0; // 0x9ef5e0

// static initializers: arrays whose element ctor (inline) sets a short to -1
struct SUnk_9ea710 { // placeholder: 4-byte element whose ctor sets the first short to -1
    SUnk_9ea710() { field_0 = 0xffff; }
    unsigned short field_0; // +0x0
    short field_2; // +0x2
};
// 0x899410 target: ??__Eg_9ea710@@YAXXZ
SUnk_9ea710 g_9ea710[5000]; // 0x9ea710
// 0x899430 target: ??__Eg_9ef530@@YAXXZ
SUnk_9ea710 g_9ef530[32]; // 0x9ef530
// 0x899450 target: ??__EgS_9ef5bc@@YAXXZ
SUnk_9ea710 gS_9ef5bc[8]; // 0x9ef5bc
