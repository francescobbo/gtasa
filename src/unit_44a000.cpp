#include "StaticObjects.h"
#include "DraftArg.h"
#include "PathNode.h"
#include "PickupPos.h"
#include "VehCtor.h"
#include "AudioEngine.h"
#include "Fx.h"
#include "HudColours.h"
#include "TaskManager.h"
#include "Wanted.h"
#include "PathFind.h"
#include "PlayerInfo.h"
#include "ModelInfo.h"
#include "Text.h"
#include "Camera.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Object.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"
extern char g_9ef5ed; // 0x9ef5ed
class CUnk_44a000_3_e14x34;

class CUnk_44a000_e34x34 { // placeholder: struct array element, size 0x34
public:
    int field_0; // +0x0
    char pad_4[0x30];
};

class CUnk_44a000_3_e14x34 { // placeholder: struct array element, size 0x34
public:
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    char pad_18[0x8];
    int field_20; // +0x20
    char pad_24[0x10];
};

class CUnk_44a000 { // placeholder: class unknown (row 0x44a000)
public:
    float Func_4508a0();
    bool Func_4584c0(int a0);
    void Func_4507d0(float a0, float a1, float a2);
    void Func_458d10(float a0, float a1, float a2);
    float field_0; // +0x0
    float field_4; // +0x4
    short field_8; // +0x8
    short field_a; // +0xa
    short field_c; // +0xc
    char pad_e[0x2];
    short field_10; // +0x10
    short field_12; // +0x12
    short field_14; // +0x14
    char pad_16[0x1e];
    CUnk_44a000_e34x34 field_34[1]; // +0x34
};

class CUnk_44a000_3 { // placeholder: class unknown (row 0x44a000)
public:
    void Func_458420(int a0, int a1, int a2, int a3, int a4, int a5, int a6);
    void Func_458470(int a0, int a1, int a2, int a3, int a4, int a5, int a6);
    char pad_0[0x14];
    CUnk_44a000_3_e14x34 field_14[1]; // +0x14
};

// Unit 0x44a000-0x458e20 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): garages
// (0x44a0c0..0x44bb60), then path nodes (0x451250..0x458de0); likely two or more objects, no boundary found between them.
// 0x44ac20: is byte +0x4d of entry i (216-byte records at 0x9e3ac0) zero?
// Note: `return f == 0;` does NOT match (MSVC emits xor/cmp reg); if/return does.
class SUnk_9e3b0c;
extern int g_9e3ab4; // 0x9e3ab4
class SUnk_9e3b0d;
extern int g_9ef5f0;   // 0x9ef5f0
extern int g_9e64f8[]; // 0x9e64f8
extern int g_9e6518;   // 0x9e6518
struct SUnk_9ea710 {   // placeholder: 4-byte element whose ctor sets the first short to -1
    SUnk_9ea710() { field_0 = 0xffff; }
    unsigned short field_0; // +0x0
    short field_2;          // +0x2
};
extern SUnk_9ea710 gS_9ef5bc[8]; // 0x9ef5bc (defined below); also read as dwords
extern char g_9e3a74;            // 0x9e3a74
extern char g_9e6a6f;            // 0x9e6a6f
extern int g_9ef5b0;             // 0x9ef5b0
extern int g_9ef5b4;             // 0x9ef5b4
extern int g_9ef5b8;             // 0x9ef5b8
class CUnk_44a000_e1c {          // placeholder: struct array element, size 0x1c (flags at +0x18..+0x1a)
public:
    char pad_0[0x8];
    short field_8;          // +0x8
    short field_a;          // +0xa
    short field_c;          // +0xc
    short field_e;          // +0xe
    short field_10;         // +0x10
    short field_12;         // +0x12
    short field_14;         // +0x14
    unsigned char field_16; // +0x16
    char field_17;          // +0x17
    unsigned char : 4;
    unsigned char f18_4 : 1;
    unsigned char f18_5 : 1;
    unsigned char f18_6 : 1;
    unsigned char f18_7 : 1;
    unsigned char f19_0 : 1;
    unsigned char f19_1 : 1;
    unsigned char f19_2 : 1;
    unsigned char f19_3 : 1;
    unsigned char f19_45 : 2;
    unsigned char : 2;
    unsigned char f1a_lo : 4;
    unsigned char f1a_hi : 4;
    char pad_1b;
};
extern double gD44a_8a24b0; // 0x8a24b0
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
    int field_0;    // +0x0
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

extern int g_9e3ab4_44a;             // 0x9e3ab4
extern int g_9e3aac_44a;             // 0x9e3aac
extern int g_9e3ab0_44a;             // 0x9e3ab0
extern char g_9e3a98_44a;            // 0x9e3a98
extern char gNoBombCharge;           // 0x9e3a77
extern int g_9e3a94_44a;             // 0x9e3a94
extern int g_9e3a90_44a;             // 0x9e3a90
extern int g_9e3a8c_44a;             // 0x9e3a8c
extern int g_9e3a7c_44a[4];          // 0x9e3a7c
extern int g_9e3a78_44a;             // 0x9e3a78
extern int g_9e3a70_44a;             // 0x9e3a70
extern int gLastResprayGarage;       // 0x9e3a6c
extern char g_9e3a75;                // 0x9e3a75
extern char g_9e267a_44a[20][0x100]; // 0x9e267a: 20 rows; 4 shorts per row at 0x40 apart cleared
// 0x44a000
void Func_44a000() {
    g_9e3ab4_44a = 0;
    g_9e3aac_44a = 0;
    g_9e3ab0_44a = 0;
    g_9e3a98_44a = 0;
    gNoBombCharge = 0;
    g_9e3a94_44a = 0;
    g_9e3a90_44a = 0;
    g_9e3a8c_44a = 0;
    for (int i = 0; i < 4; i++)
        g_9e3a7c_44a[i] = 0;
    g_9e3a78_44a = -1;
    g_9e3a70_44a = 0;
    gLastResprayGarage = -1;
    g_9e3a75 = 0;
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 20; i++)
            *(short*)&g_9e267a_44a[i][j * 0x40] = 0;
}

// Garages (0xd8 each at 0x9e3ac0, count 0x9e3ab4): base corner, two edge directions (normalised)
// and lengths, top z, xy bounds, name, type, flags. Fields by offset.
// The path finder at 0x9e6a90 (fields by offset, per area 0..63: nodes +0x804, +0x924, +0xa44, +0xb64,
// +0xc84, +0xda4; counts: nodes +0xfa4, vehicle nodes +0x10c4, +0x11e4, +0x1304, links +0x1424).
// Node: 0x1c bytes, compressed position (shorts, 1/8 m) at +8, flags +0x18 (bit 5) / +0x19 (bit 0).
extern char gGarages_9e3ac0[][0xd8]; // 0x9e3ac0
extern unsigned gNumGarages_9e3ab4;  // 0x9e3ab4
// garage fields used here (float index): base 0..1, bottom z 2, edge directions 3..4 / 5..6, top z 7,
// edge lengths 8, 9; type byte +0x4c
struct CGarage_44b {
    __declspec(noinline) bool IsPointInsideGarage(CVector pos, float margin); // 0x44b6a0 (every caller copies the CVector by value)
    bool IsVehicleAccepted(char* v);                                          // 0x44a5f0
    float CalcDistToGarageRectangleSquared(float x, float y);                 // 0x44ac70
    bool IsEntityEntirelyOutside(CEntity* e, float margin);                   // 0x44bd90
    bool IsPlayerOutsideGarage(float margin);                                 // 0x44bee0
    bool IsEntityEntirelyInside3D(CEntity* e, float margin);                  // 0x44bc40
    bool IsStaticPlayerCarEntirelyInside();                                   // 0x44dbe0
    void Update(int index);                                                   // 0x44dfa0
    __declspec(noinline) bool IsPointInside(CVector p);                       // 0x44b600
    void RemoveWreckedOrTippedCarsInside();                                   // 0x44cdf0
    void RemoveWreckedCarsInside();                                           // 0x44cec0
    void Func_44b210(char* storedCars);                                       // 0x44b210
    bool Func_44b420(char* storedCars);                                       // 0x44b420
    bool Func_44b490(char* storedCars);                                       // 0x44b490
    __declspec(noinline) bool Func_44bf80(char* v);                           // 0x44bf80
    bool IsCarTooBig(char* v, float margin);                                  // 0x44c100
    bool Func_44c1b0(char* except);                                           // 0x44c1b0
    void Func_44c2d0(char* v);                                                // 0x44c2d0
    bool Func_44c590();                                                       // 0x44c590
    int Func_44c690(char* v);                                                 // 0x44c690
    void Func_44c720();                                                       // 0x44c720
    void Func_44c9c0(char* storedCars, int a);                                // 0x44c9c0
    void Func_44cb10(char* storedCars, int a);                                // 0x44cb10
    void Func_44d210(char** car1, char** car2);                               // 0x44d210
    bool Func_44da00();                                                       // 0x44da00
    bool Func_44daf0();                                                       // 0x44daf0
    bool Func_44dd90();                                                       // 0x44dd90
    void Func_44d0a0(int param_2);                                            // 0x44d0a0 (reads the bounds +0x28..+0x34)
    union {
        float f[0x36];
        struct {
            char pad_0[0x40];
            char* field_40; /* the target vehicle */
            char pad_44[0x94];
        };
    };
};
static inline CVector* PosOf_44b(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
char* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0
CEntity* FindPlayerPed_44b(int player);                  // 0x560ee0
static float Min4_44a(float a, float b, float c, float d) {
    float m = a < b ? a : b;
    m = m < c ? m : c;
    return m < d ? m : d;
}
static float Max4_44a(float a, float b, float c, float d) {
    float m = a > b ? a : b;
    m = m > c ? m : c;
    return m > d ? m : d;
}
struct CAEDoorAudio_44b {
    void Initialise(); // 0x4e7150
};

// 0x44a090
void InitialiseGarageAudio() {
    gNumGarages_9e3ab4 = 0;
    char* audio = gGarages_9e3ac0[0] + 0x50;
    for (; (intptr_t)audio < (intptr_t)(gGarages_9e3ac0[50] + 0x50); audio += 0xd8)
        ((CAEDoorAudio_44b*)audio)->Initialise();
}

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
    if (flags & 1) b |= 8;
    else b &= 0xf7;
    if (flags & 2) b |= 0x10;
    else b &= 0xef;
    if (flags & 4) b |= 0x20;
    else b &= 0xdf;
    gNumGarages_9e3ab4 = n + 1;
    return (unsigned short)n;
}

// garage by name (+0x44), -1 if none
// 0x44a550
short FindGarageIndex(const char* name) {
    for (short i = 0; (unsigned)i < gNumGarages_9e3ab4; i++)
        if (!_stricmp(name, gGarages_9e3ac0[i] + 0x44))
            return i;
    return -1;
}

// garage type (+0x4c); types 2..5 open (door +0x4d, door position +0x38 = 1), 0x2b keeps the door
// 0x44a5a0
void SetGarageType(short i, unsigned char type) {
    char* g = gGarages_9e3ac0[i];
    g[0x4c] = type;
    if (type < 2 || (type > 5 && type != 0x2b)) {
        g[0x4d] = 0;
        *(float*)(g + 0x38) = 0.0f;
    } else if (type <= 5) {
        if (g[0x4d])
            return;
        g[0x4d] = 1;
        *(float*)(g + 0x38) = 1.0f;
    }
}

extern char* gModelInfos_44a5[20000]; // 0xb12818 (+0x4a: handling index)
extern char gHandling_caca24[][0xe0]; // 0xcaca24 (+0xd0: flags)
// a respray garage ('$' / '%' / '&' types) takes the vehicle by its handling flags (0x2000000, 0x4000000,
// neither)
// 0x44a5f0
bool CGarage_44b::IsVehicleAccepted(char* v) {
    if (!v)
        return false;
    char* h = gHandling_caca24[(unsigned char)gModelInfos_44a5[*(short*)(v + 0x22)][0x4a]];
    switch ((unsigned char)((char*)this)[0x4c]) {
        case '$':
            if (*(unsigned*)(h + 0xd0) & 0x2000000)
                return true;
            break;
        case '%':
            if (*(unsigned*)(h + 0xd0) & 0x4000000)
                return true;
            break;
        case '&':
            if (!(*(unsigned*)(h + 0xd0) & 0x6000000))
                return true;
            break;
    }
    return false;
}

extern char gMsg_44a6[];         // 0x9e3aa4
extern unsigned gMsgStart_44a6;  // 0x9e3ab0
extern unsigned gMsgEnd_44a6;    // 0x9e3aac
extern int gMsgNum1;             // 0x9e3aa0
extern int gMsgNum2;             // 0x9e3a9c
extern unsigned gTimeInMs_44a6;  // 0xc0fd74
extern int gScreenW, gScreenH;   // 0xca3db0, 0xca3db4
extern unsigned short gGxtBuf[]; // 0xca7c48
struct CText_44a6 {
    unsigned short* Get(const char* key); // 0x6cda20
};
extern CText_44a6 gText_44a6; // 0x949960
struct CRGBA_72f340 {
    unsigned char r, g, b, a;
    CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a); // 0x72f340
};
extern CHudColours gHudColours;                                                                             // 0xc3633c
void FontSetScale(float w, float h);                                                                        // 0x736c00
void Font_736e80(int a);                                                                                    // 0x736e80
void Font_736e90(int a, int b);                                                                             // 0x736e90
void Font_736d80(float a);                                                                                  // 0x736d80
void Font_736ef0(int a);                                                                                    // 0x736ef0
void Font_736d30(int a);                                                                                    // 0x736d30
void FontSetColor(CRGBA_72f340 c);                                                                          // 0x736ca0
void Font_736e60(int a);                                                                                    // 0x736e60
void Font_736db0(CRGBA_72f340 c);                                                                           // 0x736db0
void InsertNumbers(const unsigned short* s, int a, int b, int c, int d, int e, int f, unsigned short* out); // 0x6cb9c0
void PrintString(float x, float y, const unsigned short* s);                                                // 0x738180
// draws the current garage message (with up to two numbers) while it is due, else clears it
// 0x44a660
void PrintGarageMessages() {
    if (gTimeInMs_44a6 < gMsgStart_44a6 || gTimeInMs_44a6 >= gMsgEnd_44a6) {
        gMsg_44a6[0] = 0;
        return;
    }
    unsigned int c; // CRGBA without a constructor call: GetRGBA fills it
    FontSetScale((float)((float)gScreenW / 640.0 * 0.5), (float)((float)gScreenH / 448.0 * 1.399999976158142));
    Font_736e80(1);
    Font_736e90(0, 0);
    Font_736d80((float)((float)gScreenW - (float)gScreenW / 640.0 * 230.0));
    Font_736ef0(0);
    Font_736d30(2);
    FontSetColor(*gHudColours.GetRGBA((CRGBA_72f340*)&c, 3));
    Font_736e60(2);
    Font_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    const unsigned short* s;
    if (gMsgNum2 >= 0) {
        InsertNumbers(gText_44a6.Get(gMsg_44a6), gMsgNum1, gMsgNum2, -1, -1, -1, -1, gGxtBuf);
        s = gGxtBuf;
    } else if (gMsgNum1 >= 0) {
        InsertNumbers(gText_44a6.Get(gMsg_44a6), gMsgNum1, -1, -1, -1, -1, -1, gGxtBuf);
        s = gGxtBuf;
    } else
        s = gText_44a6.Get(gMsg_44a6);
    PrintString((float)(gScreenW / 2), (float)((float)gScreenH / 448.0 * 155.0), s);
}

// a respray garage takes the vehicle: not 0x70c4c0, not vehicle type 10 and not one of the models 0x197,
// 0x1a0, 0x1af, 0x1b5 (and -2)
// 0x44a890
bool CanBeResprayed_44a890(char* v_) {
    CVehicle* v = (CVehicle*)v_;
    if (v->Func_70c4c0() || v->m_nVehicleSubType == 10)
        return false;
    switch ((unsigned)v->m_modelIndex) {
        case 0x197:
        case 0x1a0:
        case 0x1af:
        case 0x1b5:
        case 0xfffffffe: // (sic: in the original)
            return false;
        default:
            return true;
    }
}

static CMatrix* MatrixOf_44a(CPlaceable* p) {
    if (!p->m_matrix) {
        p->AllocateMatrix();
        p->m_placement.UpdateMatrix((CMatrix*)p->m_matrix);
    }
    return (CMatrix*)p->m_matrix;
}
// tips a garage door object: at = (-sin a * up.y, sin a * up.x, cos a) with a = -f * pi/2, right = up x at
// 0x44a8e0
void TiltDoor_44a8e0(CPlaceable* door, float f) {
    f = (float)(-f * 1.5707963705062866);
    float s = (float)sin(f);
    f = (float)cos(f); // the original keeps cos in the parameter's slot
    float c = f;
    MatrixOf_44a(door);
    float* mp = (float*)door->m_matrix; // sic: the original reuses this pointer after its null path
    if (!mp) {
        door->AllocateMatrix();
        door->m_placement.UpdateMatrix((CMatrix*)door->m_matrix);
    }
    CVector at;
    f = s * mp[4]; // at.y goes through the parameter's slot
    at.y = f;
    at.x = -s * mp[5];
    at.z = c;
    CVector r;
    CrossProduct_5b3220(&r, (CVector*)(mp + 4), &at);
    float* m = (float*)MatrixOf_44a(door);
    m[0] = r.x;
    ((float*)MatrixOf_44a(door))[1] = r.y;
    ((float*)MatrixOf_44a(door))[2] = r.z;
    ((float*)MatrixOf_44a(door))[8] = at.x;
    ((float*)MatrixOf_44a(door))[9] = at.y;
    ((float*)MatrixOf_44a(door))[10] = at.z;
}

extern char gGarageMsg_9e3aa4[];        // 0x9e3aa4 key
extern unsigned gGarageMsgStart_9e3ab0; // 0x9e3ab0
extern unsigned gGarageMsgEnd_9e3aac;   // 0x9e3aac
extern int gMsgNum1;                    // 0x9e3aa0
extern int gMsgNum2;                    // 0x9e3a9c
extern unsigned gTimeInMs_44aa;         // 0xc0fd74
// shows a garage message for time ms; the same message while it shows only keeps showing (restarted 500 ms
// back once older than that)
// 0x44aa80
void ShowGarageMessage_44aa80(const char* key, short num1, unsigned short time, short num2) {
    bool same = strcmp(key, gGarageMsg_9e3aa4) == 0;
    unsigned now = gTimeInMs_44aa;
    unsigned end;
    if (same && now >= gGarageMsgStart_9e3ab0 && now <= gGarageMsgEnd_9e3aac) {
        if (now - gGarageMsgStart_9e3ab0 <= 500)
            return;
        gGarageMsgStart_9e3ab0 = now - 500;
        end = gGarageMsgStart_9e3ab0 + time;
    } else {
        strcpy(gGarageMsg_9e3aa4, key);
        gGarageMsgStart_9e3ab0 = now;
        end = time + gGarageMsgStart_9e3ab0;
    }
    gMsgNum2 = num2;
    gMsgNum1 = num1;
    gGarageMsgEnd_9e3aac = end;
}

// 0x44ab80
bool Func_44ab80(short a0) { return g_9e3b0d[a0].field_0 == 5; }

// 0x44aba0
void SetGarageFlag2(short i) {
    char* g = gGarages_9e3ac0[i];
    g[0x4e] |= 2;
}

// flag 2 cleared; a type 0xb garage with its door state 0 gets state 3
// 0x44abc0
void ClearGarageFlag2(short i) {
    char* g = gGarages_9e3ac0[i];
    g[0x4e] &= 0xfd;
    if (g[0x4c] == 0xb && g[0x4d] == 0)
        g[0x4d] = 3;
}

// the garage's door state (+0x4d) is 1 or 4
// 0x44abf0
bool IsGarageDoorState1Or4(short i) {
    CEntry216* g = &g_entries216[i];
    unsigned char s = g->field4d;
    if (s == 1 || s == 4)
        return true;
    return false;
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
    float dx, dy;
    if (x < f[10])
        dx = x - f[10];
    else if (f[11] < x)
        dx = x - f[11];
    else
        dx = 0.0f;
    if (y < f[12])
        dy = y - f[12];
    else if (f[13] < y)
        dy = y - f[13];
    else
        dy = 0.0f;
    return dx * dx + dy * dy;
}

// 0x44ad30, 0x44c810. The 0x40-byte record layout is proven by the two methods below and agrees with
// gta-reversed's CStoredCar (names paired by offset).
struct CStoredCar_44b {
    CVehicle* RestoreCar();
    void StoreCar(char* v);
    CVector m_vPosn;                 // +0x0
    unsigned m_nHandlingFlags;       // +0xc
    unsigned char m_nStoredCarFlags; // +0x10
    unsigned char pad_11;
    unsigned short m_wModelIndex;     // +0x12
    short m_awCarMods[15];            // +0x14
    unsigned char m_nPrimaryColor;    // +0x32
    unsigned char m_nSecondaryColor;  // +0x33
    unsigned char m_nTertiaryColor;   // +0x34
    unsigned char m_nQuaternaryColor; // +0x35
    unsigned char m_nRadioStation;    // +0x36
    unsigned char m_anCompsToUse[2];  // +0x37
    unsigned char m_nBombType;        // +0x39
    unsigned char m_nPaintJob;        // +0x3a
    unsigned char m_nNitroBoosts;     // +0x3b
    unsigned char m_nPackedForwardX;  // +0x3c
    unsigned char m_nPackedForwardY;  // +0x3d
    unsigned char m_nPackedForwardZ;  // +0x3e
    unsigned char pad_3f;
};
typedef char CStoredCar_44b_size_check[sizeof(CStoredCar_44b) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
void WorldAdd(void* e);                        // 0x57c410
void RequestModel_44ad(int id, int flags);     // 0x408b00
void RequestVehicleUpgrade(int id, int flags); // 0x409010
bool HasVehicleUpgradeLoaded(int id);          // 0x407a30
extern char gStreamingInfo[][0x14];            // 0x95c8a0 (+0x10 load state)
extern char g_916448;                          // 0x916448 (the next vehicle's colours)
extern char g_916449;                          // 0x916449 (the next vehicle's colours)
extern char* gModelInfos_44ad[];               // 0xb12818
void* VehicleNew(unsigned size);               // 0x71d270
// a stored car back as a vehicle once its model and upgrades are loaded (else requested, 0 returned): type
// by the model's vehicle type, position, forward, flags, upgrades and colours from the record
// 0x44ad30
CVehicle* CStoredCar_44b::RestoreCar() {
    char* r = (char*)this;
    RequestModel_44ad(this->m_wModelIndex, 8);
    for (int i = 0; i < 15; i++) {
        short u = *(short*)(r + 0x14 + i * 2);
        if ((unsigned short)u != 0xffff)
            RequestVehicleUpgrade(u, 0);
    }
    if (gStreamingInfo[this->m_wModelIndex][0x10] != 1)
        return 0;
    for (int i = 0; i < 15; i++) {
        short u = *(short*)(r + 0x14 + i * 2);
        if ((unsigned short)u != 0xffff && !HasVehicleUpgradeLoaded(u))
            return 0;
    }
    g_916449 = r[0x38];
    g_916448 = r[0x37];
    int model = this->m_wModelIndex;
    void* m;
    CVehicle* v;
    switch (*(int*)(gModelInfos_44ad[model] + 0x3c)) {
        case 1:
            m = VehicleNew(0x99c);
            v = m ? (CVehicle*)((CVehCtor*)m)->Ctor1(model, 1) : 0;
            break;
        case 2:
            m = VehicleNew(0x9bc);
            v = m ? (CVehicle*)((CVehCtor*)m)->Ctor2(model, 1) : 0;
            break;
        case 3:
            m = VehicleNew(0xa18);
            v = m ? (CVehicle*)((CVehCtor*)m)->Ctor3(model, 1) : 0;
            break;
        case 4:
            m = VehicleNew(0xa04);
            v = m ? (CVehicle*)((CVehCtor*)m)->Ctor4(model, 1) : 0;
            break;
        case 5:
            m = VehicleNew(0x7e8);
            v = m ? (CVehicle*)((CVehCtor*)m)->Ctor5(model, 1) : 0;
            break;
        case 9:
            m = VehicleNew(0x814);
            v = m ? (CVehicle*)((CVehCtor*)m)->Ctor9(model, 1) : 0;
            ((char*)v)[0x614] |= 0x10; // also through NULL, sic
            break;
        case 10:
            m = VehicleNew(0x838);
            v = m ? (CVehicle*)((CVehCtor*)m)->Ctor10(model, 1) : 0;
            ((char*)v)[0x614] |= 0x10;
            break;
        case 11:
            m = VehicleNew(0x9f4);
            v = m ? (CVehicle*)((CVehCtor*)m)->Ctor11(model, 1) : 0;
            break;
        default:
            m = VehicleNew(0x988);
            v = m ? (CVehicle*)((CVehCtor*)m)->CtorDefault(model, 1, 1) : 0;
            break;
    }
    float px = *(float*)r, py = this->m_vPosn.y, pz = this->m_vPosn.z;
    float* mat = (*(float**)&v->m_matrix);
    if (mat) {
        mat[12] = px;
        ((*(float**)&v->m_matrix))[13] = py;
        ((*(float**)&v->m_matrix))[14] = pz;
    } else {
        v->m_placement.x = px;
        v->m_placement.y = py;
        v->m_placement.z = pz;
    }
    float fx = (float)((signed char)r[0x3c] / 100.0), fy = (float)((signed char)r[0x3d] / 100.0),
          fz = (float)((signed char)r[0x3e] / 100.0);
    ((*(float**)&v->m_matrix))[4] = fx;
    ((*(float**)&v->m_matrix))[5] = fy;
    ((*(float**)&v->m_matrix))[6] = fz;
    ((*(float**)&v->m_matrix))[0] = fy;
    ((*(float**)&v->m_matrix))[1] = -fx;
    ((*(float**)&v->m_matrix))[2] = 0.0f;
    ((char*)v)[0x36] = (((char*)v)[0x36] & 7) | 0x20;
    ((*(float**)&v->m_matrix))[8] = 0.0f;
    ((*(float**)&v->m_matrix))[9] = 0.0f;
    ((*(float**)&v->m_matrix))[10] = 1.0f;
    (*(int*)&v->m_driver) = 0;
    ((char*)v)[0x1d2] = r[0x36];
    ((char*)v)[0x428] &= 0x7f;
    ((char*)v)[0x42a] |= 2;
    (*(int*)&v->m_nHandlingFlags) = (*(int*)&this->m_nHandlingFlags);
    (*(int*)&v->pad_4e4[20]) = 1;
    if (v->m_nVehicleType == 0)
        ((char*)v)[0x4a8] ^= (r[0x39] ^ ((char*)v)[0x4a8]) & 7;
    unsigned char f = r[0x10];
    if (f & 1)
        v->m_physicalFlags |= 0x40000;
    if (r[0x10] & 2)
        v->m_physicalFlags |= 0x80000;
    if (r[0x10] & 4)
        v->m_physicalFlags |= 0x800000;
    if (r[0x10] & 8)
        v->m_physicalFlags |= 0x100000;
    if (r[0x10] & 0x10)
        v->m_physicalFlags |= 0x200000;
    if (r[0x10] & 0x20) {
        ((char*)v)[0x42e] |= 0x10;
        ((char*)v)[0x1be] = 1;
    }
    if (r[0x10] & 0x40)
        v->m_nHandlingFlags |= 0x20000;
    if (r[0x10] & 0x80)
        v->m_nHandlingFlags |= 0x80000;
    for (int i = 0; i < 15; i++)
        *(short*)((char*)v + 0x43a + i * 2) = *(short*)(r + 0x14 + i * 2);
    v->Func_71d8c0();
    v->Func_70aa60((signed char)r[0x3a]);
    ((char*)v)[0x428] &= 0xef;
    ((char*)v)[0x48a] = r[0x3b];
    ((char*)v)[0x434] = r[0x32];
    ((char*)v)[0x435] = r[0x33];
    ((char*)v)[0x436] = r[0x34];
    ((char*)v)[0x42f] |= 4;
    ((char*)v)[0x437] = r[0x35];
    (void)f;
    return v;
}

// lines the (up to 3) stored cars up across the garage: 4 m apart through the centre (0.5 m up) along the
// first edge, facing along the other edge
// 0x44b210
void CGarage_44b::Func_44b210(char* sc) {
    float* g = (float*)this;
    float half = 0.5f;
    CVector c;
    c.x = g[0];
    c.y = g[1];
    c.z = (float)(g[2] + 0.5);
    float l1 = g[8];
    c.x = g[3] * l1 * half + c.x;
    c.y = g[4] * l1 * half + c.y;
    c.z = 0.0f * l1 * half + c.z;
    float l2 = g[9];
    c.x = g[5] * l2 * half + c.x;
    c.y = g[6] * l2 * half + c.y;
    c.z = l2 * 0.0f * half + c.z;
    CVector d;
    d.x = g[3];
    d.y = g[4];
    d.z = 0.0f;
    d.Normalise();
    float fx = d.y, fy = -d.x;
    d.x = (float)(d.x * 4.0);
    d.y = (float)(d.y * 4.0);
    d.z = (float)(d.z * 4.0);
    c.x = c.x - d.x;
    c.y = c.y - d.y;
    c.z = c.z - d.z;
    char* r = sc + 4; // the original walks a pointer 4 bytes into each record
    for (int k = 0; k < 3 && *(short*)(r + 0xe); k++, r += 0x40) {
        float f = (float)k;
        *(float*)(r - 4) = f * d.x + c.x;
        *(float*)r = f * d.y + c.y;
        *(float*)(r + 4) = f * d.z + c.z;
        r[0x38] = (char)(int)(fx * 100.0);
        r[0x39] = (char)(int)(fy * 100.0);
        r[0x3a] = (char)(int)(0.0f * 100.0);
    }
}

// the stored cars (4 records of 0x40; model short at +0x12) are put back into the world; true when none is
// left
// 0x44b420
bool CGarage_44b::Func_44b420(char* sc) {
    for (int i = 0; i < 4; i++) {
        CStoredCar_44b* r = (CStoredCar_44b*)(sc + i * 0x40);
        if (!(*(short*)&r->m_wModelIndex))
            continue;
        CVehicle* v = ((CStoredCar_44b*)((char*)r))->RestoreCar();
        if (!v)
            continue;
        ((char*)v)[0x42d] &= 0xdf;
        WorldAdd(v);
        (*(short*)&r->m_wModelIndex) = 0;
    }
    for (int i = 0; i < 4; i++)
        if (*(short*)(sc + i * 0x40 + 0x12))
            return false;
    return true;
}

// the three stored cars (0x40 each) back into the world, flagged (+0x42d bit 0x20) and set down; true when
// none is left
// 0x44b490
bool CGarage_44b::Func_44b490(char* sc) {
    for (int i = 0; i < 3; i++) {
        CStoredCar_44b* r = (CStoredCar_44b*)(sc + i * 0x40);
        if (!(*(short*)&r->m_wModelIndex))
            continue;
        CVehicle* v = ((CStoredCar_44b*)((char*)r))->RestoreCar();
        if (!v)
            continue;
        ((char*)v)[0x42d] |= 0x20;
        WorldAdd(v);
        if (v->m_nVehicleSubType == 0)
            v->AutomobileSetup();
        else if (v->m_nVehicleSubType == 9)
            v->BikeSetup();
        (*(short*)&r->m_wModelIndex) = 0;
    }
    for (int i = 0; i < 3; i++)
        if (*(short*)(sc + i * 0x40 + 0x12))
            return false;
    return true;
}

// 0x44b520
char Func_44b520() { return g_9e3a74; }

char* GetWeaponInfo_44b(int type, int skill); // 0x7771e0
// the player gets a detonator (weapon 0x28) and switches to it
// 0x44b530
void GiveDetonator_44b530() {
    CPed* ped = (CPed*)FindPlayerPed_44b(-1);
    int slot = *(int*)(GetWeaponInfo_44b(0x28, 1) + 0x14);
    ped->GiveWeapon(0x28, 1, 1);
    *(int*)((char*)ped + 0x5a4 + slot * 0x1c) = 0;
    ((char*)ped->m_playerData)[0x20] = (char)slot;
    if (ped->field_70c != 0x37)
        ped->field_70c = 0x28;
}

// p inside the garage box: base +0..+8, z up to +0x1c, edge directions +0xc / +0x14 with lengths +0x20 / +0x24
// 0x44b600
bool CGarage_44b::IsPointInside(CVector p) {
    float* g = (float*)this;
    if (p.z < g[2] || g[7] < p.z)
        return false;
    float a = g[3] * (p.x - g[0]) + g[4] * (p.y - g[1]);
    if (a < 0.0f || g[8] < a)
        return false;
    float b = g[5] * (p.x - g[0]) + g[6] * (p.y - g[1]);
    if (b < 0.0f || g[9] < b)
        return false;
    return true;
}

// the point is inside the garage box, grown by margin
// 0x44b6a0
bool CGarage_44b::IsPointInsideGarage(CVector pos, float margin) {
    if (!(pos.z >= f[2] - margin) || !(f[7] + margin >= pos.z))
        return false;
    float a = f[4] * (pos.y - f[1]) + f[3] * (pos.x - f[0]);
    float m = -margin;
    if (!(a >= m) || f[8] + margin < a)
        return false;
    a = f[5] * (pos.x - f[0]) + f[6] * (pos.y - f[1]);
    if (!(a >= m) || !(a <= f[9] + margin))
        return false;
    return true;
}

struct CModelInfo_44b {
    virtual void v0();
    virtual char* AsAtomic();
};
extern CModelInfo_44b* gModelInfos_44b[20000]; // 0xb12818
extern CGarage_44b gGarages_44b7[50];          // 0x9e3ac0
// p inside a garage of one of the car storing / tuning types
// 0x44b7e0
bool IsPointInsideAnyGarage(const CVector* p) {
    // loop pointer sits on f[7] (the 0x44b7e0 loop runs over it); f[k] = g[k - 7]
    for (float* g = gGarages_44b7[0].f + 7; g < gGarages_44b7[50].f + 7; g += 54) {
        switch (((unsigned char*)g)[0x30]) {
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x18:
            case 0x19:
            case 0x1a:
            case 0x1b:
            case 0x1c:
            case 0x1d:
            case 0x1e:
            case 0x1f:
            case 0x20:
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2a:
            case 0x2d: {
                CVector q = *p;
                if (q.z <= g[0] && q.z >= g[-5]) {
                    float a = g[-3] * (q.y - g[-6]) + g[-4] * (q.x - g[-7]);
                    if (a >= 0.0f && g[1] >= a) {
                        float b = (q.x - g[-7]) * g[-2] + g[-1] * (q.y - g[-6]);
                        if (b >= 0.0f && g[2] >= b)
                            return true;
                    }
                }
                break;
            }
        }
    }
    return false;
}

// 0x44b8f0
bool Func_44b8f0(CVector* position) {
    for (int i = 0; i < 50; ++i) {
        float* garage = (float*)&gGarages_44b7[i];
        if (!((unsigned char*)garage)[0x4c] || garage[2] > position->z || garage[7] < position->z)
            continue;
        float x = position->x - garage[0];
        float y = position->y - garage[1];
        float forward = garage[3] * x + garage[4] * y;
        if (forward < 0.0f || garage[8] < forward)
            continue;
        float side = garage[5] * x + garage[6] * y;
        if (!(side < 0.0f || garage[9] < side))
            return true;
    }
    return false;
}

// the stored-cars slot of a garage type (0 for types without one)
// 0x44b9c0
int StoredCarsIndex_44b9c0(int type) {
    switch (type) {
        case 0x10: return 0;
        case 0x11: return 1;
        case 0x12: return 2;
        case 0x18: return 3;
        case 0x19: return 4;
        case 0x1a: return 5;
        case 0x1b: return 6;
        case 0x1c: return 7;
        case 0x1d: return 8;
        case 0x1e: return 9;
        case 0x1f: return 10;
        case 0x20: return 11;
        case 0x21: return 12;
        case 0x22: return 13;
        case 0x23: return 14;
        case 0x27: return 15;
        case 0x28: return 16;
        case 0x29: return 17;
        case 0x2a: return 18;
        case 0x2d: return 19;
    }
    return 0;
}

// an atomic model whose flags (+0x12) say 0x3800 in bits 11-14 (garage door object)
// 0x44bae0
bool IsModelGarageDoor(int id) {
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

extern char g_9e3a75;              // 0x9e3a75
extern short gGarageCars_9e267a[]; // 0x9e267a: 4 x 20 stored cars (0x100 apart, groups 0x40 apart)
// garages back to their initial state (types 2-5 start closed with a full door)
// 0x44bb60
void InitGarages() {
    char* g = gGarages_9e3ac0[0];
    for (unsigned i = 0; i < gNumGarages_9e3ab4; i++, g += 0xd8) {
        g[0x4c] = g[0x4f];
        g[0x4d] = 0;
        *(int*)(g + 0x3c) = 0;
        g[0x4e] = (g[0x4e] & 0x39) | 0x40;
        switch ((unsigned char)g[0x4c]) {
            case 2:
            case 3:
            case 4:
            case 5:
                g[0x4d] = 1;
                *(float*)(g + 0x38) = 1.0f;
                break;
            case 1:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 0xb:
            case 0xc:
            case 0xe:
            case 0xf:
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x18:
            case 0x19:
            case 0x1a:
            case 0x1b:
            case 0x1c:
            case 0x1d:
            case 0x1e:
            case 0x1f:
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x27:
            case 0x28:
            case 0x29:
            case 0x2a:
            case 0x2b:
            case 0x2c:
            case 0x2d:
                g[0x4d] = 0;
                *(float*)(g + 0x38) = 0.0f;
                break;
            default:
                break;
        }
        ((CAEDoorAudio_44b*)(g + 0x50))->Initialise();
    }
    g_9e3a75 = 0;
    for (int k = 0; k < 4; k++)
        for (int j = 0; j < 0x14; j++)
            gGarageCars_9e267a[k * 0x20 + j * 0x80] = 0;
}

// the entity's position is inside the garage's bounds (xy rect, z bottom..top) and every col sphere is
// inside the garage shrunk by its radius (all grown by margin)
// 0x44bc40
bool CGarage_44b::IsEntityEntirelyInside3D(CEntity* e, float margin) {
    if (!(f[10] - margin <= PosOf_44b(e)->x) || !(PosOf_44b(e)->x <= f[11] + margin) || !(f[12] - margin <= PosOf_44b(e)->y) || !(PosOf_44b(e)->y <= f[13] + margin) || !(f[2] - margin <= PosOf_44b(e)->z) || !(PosOf_44b(e)->z <= f[7] + margin))
        return false;
    char* data = *(char**)(((CEntity*)e)->GetColModel() + 0x2c);
    if (data)
        for (short i = 0; i < *(short*)data; i++) {
            CVector t;
            CVector* p = MultiplyMatrixWithVector(&t, e->GetMatrix(), (CVector*)(*(char**)(data + 8) + i * 0x14));
            if (!IsPointInsideGarage(*p, margin - *(float*)(*(char**)(data + 8) + 0xc + i * 0x14)))
                return false;
        }
    return true;
}

// the entity is outside the garage: its position outside the xy bounds and none of its col spheres
// inside the garage (both grown by margin)
// 0x44bd90
bool CGarage_44b::IsEntityEntirelyOutside(CEntity* e, float margin) {
    if (f[10] - margin < PosOf_44b(e)->x && PosOf_44b(e)->x < f[11] + margin && f[12] - margin < PosOf_44b(e)->y && PosOf_44b(e)->y < f[13] + margin)
        return false;
    char* data = *(char**)(((CEntity*)e)->GetColModel() + 0x2c);
    if (data)
        for (short i = 0; i < *(short*)data; i++) {
            char* s = *(char**)(data + 8);
            CVector t;
            CVector* p = MultiplyMatrixWithVector(&t, MatrixOf_44a((CPlaceable*)e), (CVector*)(s + i * 0x14));
            if (IsPointInsideGarage(*p, *(float*)(*(char**)(data + 8) + 0xc + i * 0x14) + margin))
                return false;
        }
    return true;
}

// the player (his vehicle if any) is outside the garage
// 0x44bee0
bool CGarage_44b::IsPlayerOutsideGarage(float margin) {
    if (FindPlayerVehicle_560da0(-1, false))
        return IsEntityEntirelyOutside((CEntity*)FindPlayerVehicle_560da0(-1, false), margin);
    return IsEntityEntirelyOutside(FindPlayerPed_44b(-1), margin);
}

struct CPool_44c {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_44c* gVehiclePool_44c; // 0xc018ac
extern char* gModelInfos_44bf[];    // 0xb12818
// the entity's bounding sphere reaches the garage's box (+0x28 / +0x2c x, +0x30 / +0x34 y, +8 / +0x1c z)
// and one of its col spheres is inside the garage
// 0x44bf80
bool CGarage_44b::Func_44bf80(char* v) {
    float* g = (float*)this;
    float r = *(float*)(*(char**)(gModelInfos_44bf[*(short*)(v + 0x22)] + 0x14) + 0x24);
    CVector* p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
    if (p->x < g[10] - r || g[11] + r < p->x || g[12] - r > p->y || g[13] + r < p->y || g[2] - r > p->z || p->z > g[7] + r)
        return false;
    char* data = *(char**)(((CEntity*)v)->GetColModel() + 0x2c);
    for (int i = 0; i < *(short*)data; i++) {
        char* s = *(char**)(data + 8) + i * 0x14;
        CPlaceable* e = (CPlaceable*)v;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix((CMatrix*)e->m_matrix);
        }
        CVector t;
        CVector* c = MultiplyMatrixWithVector(&t, (CMatrix*)e->m_matrix, (CVector*)s);
        if (IsPointInsideGarage(*c, *(float*)(*(char**)(data + 8) + i * 0x14 + 0xc)))
            return true;
    }
    return false;
}

// a col sphere of the vehicle (radius + margin) is not inside the garage
// 0x44c100
bool CGarage_44b::IsCarTooBig(char* v, float margin) {
    char* data = *(char**)(((CEntity*)v)->GetColModel() + 0x2c);
    for (int i = 0; i < *(short*)data; i++) {
        char* s = *(char**)(data + 8) + i * 0x14;
        CPlaceable* e = (CPlaceable*)v;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix((CMatrix*)e->m_matrix);
        }
        CVector t;
        CMatrix* m = (CMatrix*)e->m_matrix;
        CVector* c = MultiplyMatrixWithVector(&t, m, (CVector*)s);
        float r = *(float*)(*(char**)(data + 8) + i * 0x14 + 0xc) + margin;
        if (!IsPointInsideGarage(*c, r))
            return true;
    }
    return false;
}

// another (not wrecked) vehicle than except has a col sphere inside the garage
// 0x44c1b0
bool CGarage_44b::Func_44c1b0(char* except) {
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        CEntity* v = (CEntity*)(p->objects + i * 0xa18);
        if (!v || (char*)v == except || (((char*)v)[0x36] & 0xf8) == 0x28 || !Func_44bf80((char*)v))
            continue;
        char* data = *(char**)(v->GetColModel() + 0x2c);
        for (int k = 0; k < *(short*)data; k++) {
            CVector t;
            CVector* sp = (CVector*)(*(char**)(data + 8) + k * 0x14);
            CMatrix* m = (*(CMatrix**)&v->m_matrix);
            CVector* c = MultiplyMatrixWithVector(&t, m, sp);
            if (IsPointInsideGarage(*c, *(float*)(*(char**)(data + 8) + k * 0x14 + 0xc)))
                return true;
        }
    }
    return false;
}

extern float gTimeStep; // 0xc0fd50
// vehicles (other than except) touching the garage with a col sphere outside it are pushed away from its
// centre (speed += dir * 0.02 * timestep)
// 0x44c2d0
void CGarage_44b::Func_44c2d0(char* except) {
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        char* v = p->objects + i * 0xa18;
        if (!v || v == except || !Func_44bf80(v))
            continue;
        char* data = *(char**)(((CEntity*)v)->GetColModel() + 0x2c);
        for (int k = 0; k < *(short*)data; k++) {
            CVector t;
            CVector* c = MultiplyMatrixWithVector(&t, *(CMatrix**)(v + 0x14), (CVector*)(*(char**)(data + 8) + k * 0x14));
            if (IsPointInsideGarage(*c, 0.0f))
                continue;
            CVector d;
            d.x = ((CPlaceable*)v)->GetPosition()->x - (float)((((float*)this)[11] + ((float*)this)[10]) * 0.5);
            d.y = ((CPlaceable*)v)->GetPosition()->y - (float)((((float*)this)[13] + ((float*)this)[12]) * 0.5);
            d.z = 0.0f;
            d.Normalise();
            float s = (float)0.019999999552965164;
            CVector a;
            a.x = d.x * s;
            a.y = d.y * s;
            a.z = s * d.z;
            float* sp = (float*)(v + 0x44);
            sp[0] = sp[0] + gTimeStep * a.x;
            sp[1] = sp[1] + gTimeStep * a.y;
            sp[2] = sp[2] + gTimeStep * a.z;
            break;
        }
    }
}

// a vehicle touching the garage has a col sphere outside it
// 0x44c590
bool CGarage_44b::Func_44c590() {
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        CEntity* v = (CEntity*)(p->objects + i * 0xa18);
        if (!v || !Func_44bf80((char*)v))
            continue;
        char* data = *(char**)(v->GetColModel() + 0x2c);
        for (int k = 0; k < *(short*)data; k++) {
            CVector t;
            int off = k * 0x14;
            CVector* c = MultiplyMatrixWithVector(&t, (*(CMatrix**)&v->m_matrix), (CVector*)(*(char**)(data + 8) + off));
            if (!IsPointInsideGarage(*c, *(float*)(off + *(char**)(data + 8) + 0xc)))
                return true;
        }
    }
    return false;
}

// the number of other vehicles whose position is inside the garage
// 0x44c690
int CGarage_44b::Func_44c690(char* v) {
    CPool_44c* p = gVehiclePool_44c;
    int n = 0;
    for (int i = p->size; i;) {
        i--;
        char* o = p->objects + i * 0xa18;
        if (p->flags[i] & 0x80 || !o || o == v)
            continue;
        if (IsPointInside(*PosOf_44b((CEntity*)o)))
            n++;
    }
    return n;
}

void WorldRemove_44c7(char* e); // 0x57c480
// the first deletable non-mission vehicle in the garage's way (touching, but its position outside) is removed
// 0x44c720
void CGarage_44b::Func_44c720() {
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        CVehicle* v = (CVehicle*)(p->objects + i * 0xa18);
        if (!v || !Func_44bf80((char*)v))
            continue;
        CVector* q = (*(char**)&v->m_matrix) ? (CVector*)((*(char**)&v->m_matrix) + 0x30) : (CVector*)((char*)v + 4);
        if (IsPointInside(*q) || (((char*)v)[0x428] & 8) || !v->CanBeDeleted())
            continue;
        WorldRemove_44c7((char*)v);
        ((void(__thiscall*)(char*, int))(**(void***)v))((char*)v, 1);
        return;
    }
}

extern char gPlayers[][0x190];          // 0xc100d0
extern unsigned char gPlayerIndex_44c9; // 0xc100bc
void WorldRemove_44c9(char* e);         // 0x57c480
// 0x44c7e0
bool IsEntityEntirelyInsideGarage(short index, CEntity* entity) {
    return ((CGarage_44b*)gGarages_9e3ac0)[index].IsEntityEntirelyInside3D(entity, 0.0f);
}

// a stored car record (0x40): position +0, the vehicle's +0x38c flags +0xc, packed flags +0x10, model
// +0x12, the upgrades (+0x43a, 15 shorts) +0x14, colours / extras +0x32..+0x3b, forward x/y/z * 100 +0x3c
// 0x44c810
void CStoredCar_44b::StoreCar(char* v_) {
    CVehicle* v = (CVehicle*)v_;
    char* r = (char*)this;
    (*(short*)&this->m_wModelIndex) = v->m_modelIndex;
    CVector* p = (*(char**)&v->m_matrix) ? (CVector*)((*(char**)&v->m_matrix) + 0x30) : (CVector*)((char*)v + 4);
    *(float*)r = p->x;
    p = (*(char**)&v->m_matrix) ? (CVector*)((*(char**)&v->m_matrix) + 0x30) : (CVector*)((char*)v + 4);
    this->m_vPosn.y = p->y;
    p = (*(char**)&v->m_matrix) ? (CVector*)((*(char**)&v->m_matrix) + 0x30) : (CVector*)((char*)v + 4);
    this->m_vPosn.z = p->z;
    r[0x3c] = (char)(int)(((float*)(*(char**)&v->m_matrix))[4] * 100.0);
    r[0x3d] = (char)(int)(((float*)(*(char**)&v->m_matrix))[5] * 100.0);
    r[0x3e] = (char)(int)(((float*)(*(char**)&v->m_matrix))[6] * 100.0);
    r[0x32] = ((char*)v)[0x434];
    r[0x33] = ((char*)v)[0x435];
    r[0x34] = ((char*)v)[0x436];
    r[0x35] = ((char*)v)[0x437];
    r[0x36] = ((char*)v)[0x1d2];
    (*(int*)&this->m_nHandlingFlags) = (*(int*)&v->m_nHandlingFlags);
    r[0x37] = ((char*)v)[0x438];
    r[0x38] = ((char*)v)[0x439];
    unsigned short& fl = (*(unsigned short*)&this->m_nStoredCarFlags);
    fl = 0;
    if (v->m_physicalFlags & 0x40000)
        fl = 1;
    if (v->m_physicalFlags & 0x80000)
        fl |= 2;
    if (v->m_physicalFlags & 0x800000)
        fl |= 4;
    if (v->m_physicalFlags & 0x100000)
        fl |= 8;
    if (v->m_physicalFlags & 0x200000)
        fl |= 0x10;
    if (((char*)v)[0x42e] & 0x10)
        fl |= 0x20;
    if (v->m_nHandlingFlags & 0x20000)
        fl |= 0x40;
    if (v->m_nHandlingFlags & 0x80000)
        fl |= 0x80;
    if (v->m_nVehicleType == 0 || v->m_nVehicleType == 9)
        r[0x39] = ((char*)v)[0x4a8] & 7;
    for (int i = 0; i < 15; i++)
        *(short*)(r + 0x14 + i * 2) = *(short*)((char*)v + 0x43a + i * 2);
    r[0x3a] = (char)v->GetRemapIndex();
    r[0x3b] = ((char*)v)[0x48a];
}

// stores up to max (at most 4) of the vehicles inside the garage (+0x4a4 != 2) in the records and removes
// every one of them from the world; the unused records are cleared
// 0x44c9c0
void CGarage_44b::Func_44c9c0(char* sc, int max) {
    for (int k = 0; k < 4; k++)
        *(short*)(sc + k * 0x40 + 0x12) = 0;
    int n = 0;
    char* rec = sc;
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        char* v = p->objects + i * 0xa18;
        if (!v)
            continue;
        CVector* q = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
        if (!IsPointInside(*q) || v[0x4a4] == 2)
            continue;
        if (n < (max < 4 ? max : 4) && !IsCarTooBig(v, 1.0f)) {
            ((CStoredCar_44b*)rec)->StoreCar(v);
            n++;
            rec += 0x40;
        }
        ((CPlayerInfo*)gPlayers[gPlayerIndex_44c9])->Func_561580(v);
        WorldRemove_44c9(v);
        ((void(__thiscall*)(char*, int))(**(void***)v))(v, 1);
    }
    for (; n < 4; n++)
        *(short*)(sc + n * 0x40 + 0x12) = 0;
}

// the same code a second time (another garage type's copy)
// 0x44cb10
void CGarage_44b::Func_44cb10(char* sc, int max) {
    for (int k = 0; k < 4; k++)
        *(short*)(sc + k * 0x40 + 0x12) = 0;
    int n = 0;
    char* rec = sc;
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        char* v = p->objects + i * 0xa18;
        if (!v)
            continue;
        CVector* q = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
        if (!IsPointInside(*q) || v[0x4a4] == 2)
            continue;
        if (n < (max < 4 ? max : 4) && !IsCarTooBig(v, 1.0f)) {
            ((CStoredCar_44b*)rec)->StoreCar(v);
            n++;
            rec += 0x40;
        }
        ((CPlayerInfo*)gPlayers[gPlayerIndex_44c9])->Func_561580(v);
        WorldRemove_44c9(v);
        ((void(__thiscall*)(char*, int))(**(void***)v))(v, 1);
    }
    for (; n < 4; n++)
        *(short*)(sc + n * 0x40 + 0x12) = 0;
}

// the point is inside a garage: types 8, 9, 10 and 0x16 with fixed half-metre margins inlined, type 0
// ignored, the rest through 0x44b6a0 (margin 0.5)
// 0x44cc60
bool IsPointInsideAnyGarage_44cc60(float x, float y, float z) {
    for (char* p = gGarages_9e3ac0[0] + 0x1c; p < gGarages_9e3ac0[50] + 0x1c; p += 0xd8) {
        CGarage_44b* g = (CGarage_44b*)(p - 0x1c);
        switch ((unsigned char)p[0x30]) {
            case 0:
                continue;
            case 8:
            case 9:
            case 10:
            case 0x16:
                if (g->f[2] - 0.5 <= z && z <= g->f[7] + 0.5) {
                    float a = g->f[3] * (x - g->f[0]) + g->f[4] * (y - g->f[1]);
                    if (-0.5f <= a && a <= g->f[8] + 0.5) {
                        a = (x - g->f[0]) * g->f[5] + g->f[6] * (y - g->f[1]);
                        if (-0.5f <= a && a <= g->f[9] + 0.5)
                            return true;
                    }
                }
                break;
            default:
                CVector pt = {x, y, z};
                if (g->IsPointInsideGarage(pt, 0.5f))
                    return true;
                break;
        }
    }
    return false;
}

void WorldRemove_44c(char* e); // 0x57c480
// 0x44cdc0
float GarageDoorTravel(int model) {
    char* box = *(char**)(gModelInfos_44ad[model] + 0x14);
    return (float)((*(float*)(box + 0x14) - *(float*)(box + 8)) - 0.10000000149011612);
}

// vehicles (types 0 / 9) inside the garage that are wrecked or tipped over (up.z below 0.5) are removed
// 0x44cdf0
void CGarage_44b::RemoveWreckedOrTippedCarsInside() {
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size - 1; i; i--) {
        if (p->flags[i] & 0x80)
            continue;
        char* v = p->objects + i * 0xa18;
        if (!v || (*(int*)(v + 0x590) != 0 && *(int*)(v + 0x590) != 9))
            continue;
        char* m = *(char**)(v + 0x14);
        if (!IsPointInside(*(m ? (CVector*)(m + 0x30) : (CVector*)(v + 4))))
            continue;
        if ((v[0x36] & 0xf8) != 0x28 && !(0.5f > *(float*)(m + 0x28)))
            continue;
        WorldRemove_44c(v);
        ((void(__thiscall*)(char*, int))(**(void***)v))(v, 1);
    }
}

// wrecked vehicles (types 0 / 9) fully inside are removed; with +0x4d only those with a col sphere
// sticking out of the garage
// 0x44cec0
void CGarage_44b::RemoveWreckedCarsInside() {
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size - 1, off = i * 0xa18; i; i--, off -= 0xa18) {
        if (p->flags[i] & 0x80)
            continue;
        char* v = p->objects + off;
        if (!v || (*(int*)(v + 0x590) != 0 && *(int*)(v + 0x590) != 9))
            continue;
        if ((v[0x36] & 0xf8) != 0x28 || !Func_44bf80(v))
            continue;
        char out = 0;
        if (((char*)this)[0x4d]) {
            char* data = *(char**)(((CEntity*)v)->GetColModel() + 0x2c);
            CVector t;
            for (int k = 0; k < *(short*)data; k++) {
                CVector* c = MultiplyMatrixWithVector(&t, *(CMatrix**)(v + 0x14), (CVector*)(*(char**)(data + 8) + k * 0x14));
                if (!IsPointInsideGarage(*c, *(float*)(*(char**)(data + 8) + k * 0x14 + 0xc)))
                    out = 1;
            }
            if (!out)
                continue;
        }
        WorldRemove_44c(v);
        ((void(__thiscall*)(char*, int))(**(void***)v))(v, 1);
    }
}

extern CGarage_44b gGarages_44d[50]; // 0x9e3ac0
struct CObjPool_44d {
    char* objects;
    signed char* flags;
    int size;
};
extern CObjPool_44d* gObjectPool; // 0xc018b4 (0x19c)
// the two door objects of this garage (+0x147 the garage index) nearest its centre (2D), 0 for none
// 0x44d210
void CGarage_44b::Func_44d210(char** door1, char** door2) {
    float* g = (float*)this;
    float best1 = 99999.8984375f, best2 = best1;
    *door2 = 0;
    *door1 = 0;
    char index = (char)(((char*)this - (char*)gGarages_44d) / 0xd8);
    float a = (float)(g[8] * 0.5), b = g[9] * 0.5f;
    float cx = g[3] * a + g[0], cy = g[4] * a + g[1];
    b = (float)(g[9] * 0.5);
    cx = g[5] * b + cx;
    cy = g[6] * b + cy;
    CObjPool_44d* p = gObjectPool;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        char* o = p->objects + i * 0x19c;
        if (!o || o[0x147] != index)
            continue;
        CVector* op = *(char**)(o + 0x14) ? (CVector*)(*(char**)(o + 0x14) + 0x30) : (CVector*)(o + 4);
        float dx = cx - op->x, dy = cy - op->y;
        float d = (float)sqrt(dx * dx + dy * dy);
        if (!*door1) {
            best1 = d;
            *door1 = o;
        } else if (best1 > d) {
            best2 = best1;
            *door2 = *door1;
            best1 = d;
            *door1 = o;
        } else if (!*door2 || best2 > d) {
            best2 = d;
            *door2 = o;
        }
    }
}

extern char gStoredCars[][0x100]; // 0x9e2668 (4 records of 0x40 per garage type)
// the number of cars stored for a garage type
// 0x44d460
int Func_44d460(char type) {
    int n = 0;
    for (int k = 0; k < 4; k++)
        if (*(short*)(gStoredCars[StoredCarsIndex_44b9c0((unsigned char)type)] + k * 0x40 + 0x12))
            n++;
    return n;
}

// the garage (index, -1 for none) whose area (7 m margin) holds the object, nearest to its centre
// 0x44d5a0
int FindGarageForObject_44d5a0(char* obj) {
    float best = 99999.8984375f;
    int found = -1;
    CGarage_44b* gp = gGarages_44d;
    for (unsigned i = 0; i < gNumGarages_9e3ab4; i++, gp++) {
        float* g = (float*)gp;
        CVector c0 = *((CPlaceable*)obj)->GetPosition();
        if (!gp->IsPointInsideGarage(c0, 7.0f))
            continue;
        float a = (float)(g[8] * 0.5), b = (float)(g[9] * 0.5);
        CVector c;
        c.x = g[0] + g[3] * a;
        c.y = g[1] + g[4] * a;
        c.z = g[2] + a * 0.0f;
        c.x = g[5] * b + c.x;
        c.y = g[6] * b + c.y;
        c.z = b * 0.0f + c.z;
        CVector* p = ((CPlaceable*)obj)->GetPosition();
        float dx = p->x - c.x, dy = p->y - c.y, dz = p->z - c.z;
        float d = (float)sqrt(dx * dx + dy * dy + dz * dz);
        if (best > d) {
            best = d;
            found = i;
        }
    }
    return found;
}

extern char* gModelInfos_44d8[];         // 0xb12818
int FindGarageForObject_44d8(char* obj); // 0x44d5a0 (alias against same-unit inlining)
// a garage door object follows its garage's door position (+0x38): raised by the door height, slid sideways
// (type 0x2d), or tilted (flag 8; 0x10 the other way); +0x147 caches the garage, +0x170 the closed door
// 0x44d860
void CObject::Func_44d860() {
    CEntity* obj = (CEntity*)((char*)this);
    if (((char*)obj)[0x147] < 0)
        ((char*)obj)[0x147] = (char)FindGarageForObject_44d8(((char*)obj));
    signed char idx = ((char*)obj)[0x147];
    if (idx < 0)
        return;
    char* base = (*(char**)&this->field_170);
    CVector bpv = *(*(char**)(base + 0x14) ? (CVector*)(*(char**)(base + 0x14) + 0x30) : (CVector*)(base + 4));
    CGarage_44b* g = (CGarage_44b*)((char*)&gGarages_44d[idx]);
    char* bbox = *(char**)(gModelInfos_44d8[this->m_modelIndex] + 0x14);
    float h = (float)((*(float*)(bbox + 0x14) - *(float*)(bbox + 8)) - 0.10000000149011612);
    if (!(((char*)g)[0x4e] & 8)) {
        float* m = (*(float**)&this->m_matrix);
        float door = g->f[14];
        if ((unsigned char)((char*)g)[0x4c] == 0x2c)
            m[14] = bpv.z - door * h;
        else if ((unsigned char)((char*)g)[0x4c] == 0x2d)
            m[12] = (float)(bpv.x - door * m[0] * 14.0);
        else
            m[14] = (float)(door * h / 1.100000023841858 + bpv.z);
    } else {
        float* m = (*(float**)&this->m_matrix);
        float door = g->f[14];
        m[14] = (float)(door * h * 0.47999998927116394 + bpv.z);
        float a = (&gGarages_44d[((char*)obj)[0x147]])->f[14];
        if (((char*)&gGarages_44d[((char*)obj)[0x147]])[0x4e] & 0x10)
            a = -a;
        TiltDoor_44a8e0((CPlaceable*)((char*)obj), a);
    }
    obj->m_flags ^= ((unsigned)((unsigned char)((char*)&gGarages_44d[((char*)obj)[0x147]])[0x4e] >> 6) ^ obj->m_flags) & 1;
    char* rw = (*(char**)&this->m_rwObject);
    if (rw) {
        float* frame = (float*)(*(char**)(rw + 4) + 0x10);
        if ((*(char**)&this->m_matrix))
            ((CMatrix*)(*(char**)&this->m_matrix))->UpdateRwMatrix(frame);
        else
            ((CPlaceable*)((char*)obj))->m_placement.UpdateRwMatrix(frame);
    }
    ((CEntity*)((char*)obj))->UpdateRwFrame();
}

extern float gTimeStep; // 0xc0fd50
struct CAEDoorAudio_44d {
    void AddAudioEvent(int id, CVector* pos, float vol, float speed); // 0x4e7310 (garage +0x50)
};
// the door opens a step (slower for the sliding / lift types 0x2c, 0x2d); true once fully open, with
// the open / opening sound on the nearest door
// 0x44da00
bool CGarage_44b::Func_44da00() {
    char* g = (char*)this;
    double step = gTimeStep;
    if ((unsigned char)g[0x4c] == 0x2c || (unsigned char)g[0x4c] == 0x2d)
        step = step * 0.0010999999940395355;
    else
        step = step * 0.010999999940395355;
    this->f[14] = step + this->f[14];
    char* d1 = 0;
    char* d2 = 0;
    bool done = !(1.0f > this->f[14]);
    if (done)
        this->f[14] = 1.0f;
    Func_44d210(&d1, &d2);
    if (d1) {
        CVector* p = *(char**)(d1 + 0x14) ? (CVector*)(*(char**)(d1 + 0x14) + 0x30) : (CVector*)(d1 + 4);
        ((CAEDoorAudio_44d*)(g + 0x50))->AddAudioEvent(done ? 0xa0 : 0x9f, p, 0.0f, 1.0f);
    }
    return done;
}

// the door closes a step; true once shut (shut / closing sound)
// 0x44daf0
bool CGarage_44b::Func_44daf0() {
    char* g = (char*)this;
    double x = this->f[14];
    double step = gTimeStep;
    if ((unsigned char)g[0x4c] == 0x2c || (unsigned char)g[0x4c] == 0x2d)
        step = step * 0.0013000000035390258;
    else
        step = step * 0.013000000268220901;
    this->f[14] = x - step;
    char* d1 = 0;
    char* d2 = 0;
    bool done = !(0.0f < this->f[14]);
    if (done)
        this->f[14] = 0.0f;
    Func_44d210(&d1, &d2);
    if (d1) {
        CVector* p = *(char**)(d1 + 0x14) ? (CVector*)(*(char**)(d1 + 0x14) + 0x30) : (CVector*)(d1 + 4);
        ((CAEDoorAudio_44d*)(g + 0x50))->AddAudioEvent(done ? 0xa2 : 0xa1, p, 0.0f, 1.0f);
    }
    return done;
}

// the player's car (automobile or bike type 9), with no task 0x2c0 running, is in the garage's xy bounds,
// nearly still (each speed component and the squared speed small) and entirely inside
// 0x44dbe0
bool CGarage_44b::IsStaticPlayerCarEntirelyInside() {
    if (!FindPlayerVehicle_560da0(-1, false))
        return false;
    if (*(int*)(FindPlayerVehicle_560da0(-1, false) + 0x590) != 0 && *(int*)(FindPlayerVehicle_560da0(-1, false) + 0x590) != 9)
        return false;
    char* ped = (char*)FindPlayerPed_44b(-1);
    if (((CTaskManager*)(*(char**)(ped + 0x47c) + 4))->FindActiveTaskByType(0x2c0))
        return false;
    CEntity* v = (CEntity*)FindPlayerVehicle_560da0(-1, false);
    CVector* p = PosOf_44b(v);
    if (!(f[10] <= p->x) || !(f[11] >= p->x) || !(f[12] <= p->y) || !(f[13] >= p->y))
        return false;
    float* sp = (float*)((char*)v + 0x44);
    float sx = fabs(sp[0]);
    if (!(sx <= 0.01f))
        return false;
    float sy = fabs(sp[1]);
    if (sy > 0.01f)
        return false;
    float sz = fabs(sp[2]);
    if (sz > 0.01f)
        return false;
    if (!(sx * sx + sy * sy + sz * sz <= 0.0001))
        return false;
    return IsEntityEntirelyInside3D(v, 0.0f);
}

// CGarage_44b::Update (0x44dfa0) and what it uses. Garage fields by offset: door position +0x38, timer +0x3c,
// target vehicle +0x40, type +0x4c, state +0x4d, flags +0x4e
extern char g_9e3a74;                    // 0x9e3a74
extern char gNoBombCharge;               // 0x9e3a77 (bomb shops don't charge)
extern char gNoResprayCharge_9e3a76;     // 0x9e3a76 (resprays don't charge)
extern char g_9e3a75;                    // 0x9e3a75
extern int gLastResprayGarage;           // 0x9e3a6c
extern unsigned gLastFullMsgTime_9e3a70; // 0x9e3a70
extern char* gGarageInside_bfcc64;       // 0xbfcc64
extern char* gGarageNotOutside_bfcc68;   // 0xbfcc68
extern unsigned gTimeInMs_44d;           // 0xc0fd74
extern unsigned gFrameCounter;           // 0xc0fd40
extern unsigned char gCurrentPlayer_44d; // 0xc100bc
extern int gPlayerMoney[];               // 0xc10188 (player info stride 0x190)
extern char gModel16cLoadState_95e520;   // 0x95e520 (streaming info of model 0x16c, load state)
extern char gStoredCars[][0x100];        // 0x9e2668
extern unsigned gCarColours[];           // 0xbc5bc0 (RGBA)
extern char* gModelInfos_44d[];          // 0xb12818
struct CFxPrtMult_44d {
    float r, g, b, a, size, f5, life;
    CFxPrtMult_44d* Init(float r, float g, float b, float a, float size, float f5, float life); // 0x4b2990
};
extern CFxSystem* gFxSmoke; // 0xb12600
struct CAudioFront_44d {
    void ReportFrontendAudioEvent(int ev, float a, float b); // 0x512f80
};
extern CAudioFront_44d gAudioFront_93c998;                                          // 0x93c998
extern CText gText_949960;                                                          // 0x949960
CVector* FindPlayerCoors_44d(CVector* out, int player);                             // 0x560ce0
char* FindPlayerWanted(int player);                                                 // 0x560f00 (+0x1e flags, +0x2c level)
char* GetPad(int i);                                                                // 0x550530
void IncrementStat(unsigned short stat, float v);                                   // 0x572cd0
float GetStatValue(unsigned short stat);                                            // 0x56f540
void SetStatValue(unsigned short stat, float v);                                    // 0x570900
void RequestModel_44d(int id, int flags);                                           // 0x408b00
void SetHelpMessage(const char* text, int a, int b, int c);                         // 0x594cb0
float RandomFloat(float lo, float hi);                                              // 0x41cc40
void Func_57fcb0_44d(float x0, float y0, float x1, float y1);                       // 0x57fcb0
void Func_70c3a0_44d(char* v);                                                      // 0x70c3a0
bool CanBeResprayed_44a890(char* v);                                                // 0x44a890
void ShowGarageMessage_44d(const char* key, short a, unsigned short time, short b); // 0x44aa80
void GiveDetonator_44b530();                                                        // 0x44b530
int StoredCarsIndex_44b9c0(int type);                                               // 0x44b9c0
int Func_44d460(char type);                                                         // 0x44d460

static float DistFromCentreSq_44d(CGarage_44b* g) {
    float* f = (float*)g;
    CVector p;
    float dy = FindPlayerCoors_44d(&p, -1)->y - (f[13] + f[12]) * 0.5;
    float ddy = (FindPlayerCoors_44d(&p, -1)->y - (f[13] + f[12]) * 0.5) * dy;
    float dx = FindPlayerCoors_44d(&p, -1)->x - (f[10] + f[11]) * 0.5;
    return (FindPlayerCoors_44d(&p, -1)->x - (f[10] + f[11]) * 0.5) * dx + ddy;
}
static void ClearAround_44d(CGarage_44b* g) {
    float* f = (float*)g;
    Func_57fcb0_44d(f[10] - 10.0, f[12] - 10.0, f[11] + 10.0, f[13] + 10.0);
}
static float VehDistSq_44d(CGarage_44b* g) {
    CVector* p = PosOf_44b((CEntity*)FindPlayerVehicle_560da0(-1, false));
    return g->CalcDistToGarageRectangleSquared(PosOf_44b((CEntity*)FindPlayerVehicle_560da0(-1, false))->x, p->y);
}
static float Dist2DSq_44d(CEntity* a, CEntity* b) {
    CVector* p = PosOf_44b(a);
    CVector* q = PosOf_44b(b);
    return (p->x - q->x) * (p->x - q->x) + (p->y - q->y) * (p->y - q->y);
}
static void TakeMoney_44d(int amount) {
    int& m = gPlayerMoney[gCurrentPlayer_44d * 100];
    if (m > 0) {
        int v = m - amount;
        m = v < 0 ? 0 : v;
    }
}

void FindObjectsIntersectingCube_44dd(CVector* mn, CVector* mx, short* count, short max, char** list, bool b,
                                      bool v, bool p, bool o, bool d); // 0x582110
// no vehicle or ped (of up to 16 in the garage's box) has a col sphere inside the garage
// 0x44dd90
bool CGarage_44b::Func_44dd90() {
    float* g = (float*)this;
    char* list[16];
    short count;
    CVector box[2];
    CVector& mn = box[0];
    CVector& mx = box[1];
    mx.x = g[11];
    mx.y = g[13];
    mx.z = g[7];
    mn.x = g[10];
    mn.y = g[12];
    mn.z = g[2];
    FindObjectsIntersectingCube_44dd(&mn, &mx, &count, 16, list, false, true, true, false, false);
    for (int i = 0; (short)i < count; i++) {
        CEntity* v = (CEntity*)(list[(short)i]);
        float r = *(float*)(*(char**)(gModelInfos_44bf[v->m_modelIndex] + 0x14) + 0x24);
        if (PosOf_44b((CEntity*)((char*)v))->x < g[10] - r || PosOf_44b((CEntity*)((char*)v))->x > r + g[11] || PosOf_44b((CEntity*)((char*)v))->y < g[12] - r || PosOf_44b((CEntity*)((char*)v))->y > g[13] + r || PosOf_44b((CEntity*)((char*)v))->z < g[2] - r || PosOf_44b((CEntity*)((char*)v))->z > g[7] + r)
            continue;
        char* data = *(char**)(((CEntity*)((char*)v))->GetColModel() + 0x2c);
        for (int k = 0; k < *(short*)data; k++) {
            char* s = *(char**)(data + 8) + k * 0x14;
            CPlaceable* e = (CPlaceable*)((char*)v);
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix((CMatrix*)e->m_matrix);
            }
            CVector* c = MultiplyMatrixWithVector(&mn, (CMatrix*)e->m_matrix, (CVector*)s);
            if (IsPointInsideGarage(*c, *(float*)(s + 0xc)))
                return false;
        }
    }
    return true;
}

// one frame of the garage: tracks whether the player is inside, then runs the door state machine of its type
// (1 mission, 2-4 bomb shops, 5 respray, 0xb, 0xe/0x15, 0xf, stored-car garages, 0x13, 0x14, 0x17,
// 0x21-0x23, 0x24-0x26 respray variants, 0x2b)
// 0x44dfa0
void CGarage_44b::Update(int index) {
    char* g = (char*)this;
    unsigned char& state = (*(unsigned char*)&this->pad_44[9]);
    unsigned char& flags = (*(unsigned char*)&this->pad_44[10]);
    char*& target = this->field_40;
    unsigned& timer = (*(unsigned int*)&this->f[15]);
    CVector tmp;
    char c;
    if (g[0x4c] != 0xd && state < 6 && FindPlayerPed_44b(-1) && !(flags & 0x20)) {
        CVehicle* veh = (CVehicle*)FindPlayerVehicle_560da0(-1, false);
        char* e = (char*)FindPlayerPed_44b(-1);
        if ((((CPed*)FindPlayerPed_44b(-1))->field_46c & 0x100) && ((char*)((CPed*)FindPlayerPed_44b(-1))->field_58c) && (((CPed*)FindPlayerPed_44b(-1))->field_58c)->m_modelIndex == 0x23b)
            e = ((char*)((CPed*)FindPlayerPed_44b(-1))->field_58c);
        if (IsEntityEntirelyInside3D((CEntity*)e, 0.25f) == true) {
            g_9e3a74 = 1;
            gGarageInside_bfcc64 = g;
        }
        if (veh) {
            if (!IsEntityEntirelyOutside((CEntity*)veh, 0.0f))
                gGarageNotOutside_bfcc68 = g;
            if (veh->m_modelIndex == 0x1a7) {
                CVector* p = PosOf_44b((CEntity*)veh);
                float x = p->x, y = p->y;
                float m = 0.5;
                if (f[10] - m < x && x < f[11] + m && f[12] - m < y && y < f[13] + m) {
                    g_9e3a74 = 1;
                    gGarageInside_bfcc64 = g;
                }
            }
        }
    }
    if ((flags & 2) && state == 0)
        return;
    if (flags & 8) {
        if ((state == 3 && f[14] > 0.4) || state == 1)
            flags &= 0xbf;
        else
            flags |= 0x40;
    }
    char type = g[0x4c];
    switch (type) {
        case 1:
            switch (state) {
                case 0:
                    if (FindPlayerVehicle_560da0(-1, false) != target || !target)
                        return;
                    goto near64;
                case 1:
                    if (DistFromCentreSq_44d(this) <= 900.0) {
                        char* tv = target;
                        if (FindPlayerVehicle_560da0(-1, false) == tv || !tv)
                            return;
                        if (!IsEntityEntirelyInside3D((CEntity*)tv, 0.0f))
                            return;
                        CEntity* e = FindPlayerVehicle_560da0(-1, false) ? (CEntity*)FindPlayerVehicle_560da0(-1, false) : FindPlayerPed_44b(-1);
                        if (!IsEntityEntirelyOutside(e, 2.0f))
                            return;
                        goto closeWithPlayer;
                    }
                    if (gFrameCounter & 0x1f)
                        return;
                    if (!target)
                        goto closeAndKeep;
                    c = Func_44bf80(target);
                    goto closeUnless;
                case 2:
                    if (target)
                        Func_44c2d0(target);
                    if (!Func_44daf0())
                        return;
                    if (flags & 1)
                        goto toState0;
                    if (target) {
                        state = 5;
                        Func_70c3a0_44d(target);
                        target = 0;
                        goto releasePlayer;
                    }
                    goto closedEmpty;
                case 3:
                    goto opening;
                default:
                    return;
            }
        case 2:
        case 3:
        case 4:
            switch (state) {
                case 0: {
                    if (gTimeInMs_44d <= timer)
                        return;
                    if (type == 4 && gModel16cLoadState_95e520 != 1) {
                        RequestModel_44d(0x16c, 2);
                        return;
                    }
                    if (type == 2)
                        gAudioFront_93c998.ReportFrontendAudioEvent(0x12, 0.0f, 1.0f);
                    else if (type == 3)
                        gAudioFront_93c998.ReportFrontendAudioEvent(0x13, 0.0f, 1.0f);
                    else if (type == 4)
                        gAudioFront_93c998.ReportFrontendAudioEvent(0x14, 0.0f, 1.0f);
                    state = 3;
                    if (!gNoBombCharge)
                        TakeMoney_44d(500);
                    if (FindPlayerVehicle_560da0(-1, false) && (*(int*)(FindPlayerVehicle_560da0(-1, false) + 0x590) == 0 || *(int*)(FindPlayerVehicle_560da0(-1, false) + 0x590) == 9)) {
                        char* v = FindPlayerVehicle_560da0(-1, false);
                        v[0x4a8] = (v[0x4a8] & 0xf8) | ((g[0x4c] - 1) & 7);
                        char* ped = (char*)FindPlayerPed_44b(-1);
                        *(char**)(FindPlayerVehicle_560da0(-1, false) + 0x4cc) = ped;
                        if (g[0x4c] == 4)
                            GiveDetonator_44b530();
                        IncrementStat(0x7f, 10.0f);
                    }
                    const char* key;
                    type = g[0x4c];
                    if (type == 2) {
                        if (*(unsigned short*)(GetPad(0) + 0x10a) < 3)
                            key = "GA_6";
                        else if (*(unsigned short*)(GetPad(0) + 0x10a) == 3)
                            key = "GA_6B";
                        else
                            return;
                    } else if (type == 3) {
                        if (*(unsigned short*)(GetPad(0) + 0x10a) < 3)
                            key = "GA_7";
                        else if (*(unsigned short*)(GetPad(0) + 0x10a) == 3)
                            key = "GA_7B";
                        else
                            return;
                    } else if (type == 4)
                        key = "GA_8";
                    else
                        return;
                    SetHelpMessage(gText_949960.Get(key), 0, 0, 1);
                    return;
                }
                case 1:
                    if (!IsStaticPlayerCarEntirelyInside())
                        return;
                    if (!FindPlayerVehicle_560da0(-1, false))
                        return;
                    if (*(int*)(FindPlayerVehicle_560da0(-1, false) + 0x594) == 9)
                        return;
                    if (*(int*)(FindPlayerVehicle_560da0(-1, false) + 0x594) == 10)
                        return;
                    if (FindPlayerVehicle_560da0(-1, false)[0x4a8] & 7) {
                        ShowGarageMessage_44d("GA_5", -1, 4000, -1);
                        state = 4;
                        gAudioFront_93c998.ReportFrontendAudioEvent(0x11, 0.0f, 1.0f);
                        return;
                    }
                    if (!gNoBombCharge && gPlayerMoney[gCurrentPlayer_44d * 100] < 500) {
                        ShowGarageMessage_44d("GA_4", -1, 4000, -1);
                        state = 4;
                        gAudioFront_93c998.ReportFrontendAudioEvent(0xe, 0.0f, 1.0f);
                        return;
                    }
                    state = 2;
                    *(unsigned short*)(GetPad(0) + 0x10e) |= 4;
                    FindPlayerWanted(-1)[0x1e] |= 2;
                    return;
                case 2:
                    if (FindPlayerVehicle_560da0(-1, false))
                        Func_44c2d0(FindPlayerVehicle_560da0(-1, false));
                    if (Func_44daf0()) {
                        state = 0;
                        timer = gTimeInMs_44d + 2000;
                    }
                    if (g[0x4c] != 4)
                        return;
                    RequestModel_44d(0x16c, 2);
                    return;
                case 3:
                    if (Func_44da00())
                        state = 4;
                    if (f[14] <= 0.5f)
                        return;
                    *(unsigned short*)(GetPad(0) + 0x10e) &= 0xfffb;
                    FindPlayerWanted(-1)[0x1e] &= 0xfd;
                    return;
                case 4:
                    goto waitPlayerOut;
                default:
                    return;
            }
        case 5:
            if (950.0 <= FindPlayerCoors_44d(&tmp, -1)->z)
                return;
            switch (state) {
                case 0: {
                    if (g_9e3a75)
                        return;
                    if (gTimeInMs_44d <= timer)
                        goto clearArea;
                    state = 3;
                    bool repaired = false;
                    bool hadWanted = *(int*)(FindPlayerWanted(-1) + 0x2c) != 0;
                    if (hadWanted) {
                        repaired = true;
                        ((CWanted*)FindPlayerWanted(-1))->Func_57b6c0();
                    }
                    char changed = 0; // the original leaves this unset (stack garbage) when there is no vehicle
                    if (FindPlayerVehicle_560da0(-1, false) && (*(int*)(FindPlayerVehicle_560da0(-1, false) + 0x590) == 0 || *(int*)(FindPlayerVehicle_560da0(-1, false) + 0x590) == 9)) {
                        if (*(float*)(FindPlayerVehicle_560da0(-1, false) + 0x4c0) < 970.0)
                            repaired = true;
                        float h = *(float*)(FindPlayerVehicle_560da0(-1, false) + 0x4c0);
                        if (h < 1000.0)
                            h = 1000.0f;
                        *(float*)(FindPlayerVehicle_560da0(-1, false) + 0x4c0) = h;
                        if (*(int*)(FindPlayerVehicle_560da0(-1, false) + 0x590) == 0)
                            *(int*)(FindPlayerVehicle_560da0(-1, false) + 0x8e4) = 0;
                        else
                            *(int*)(FindPlayerVehicle_560da0(-1, false) + 0x7bc) = 0;
                        char* fv = FindPlayerVehicle_560da0(-1, false);
                        ((void(__thiscall*)(char*))(*(void***)fv)[0xc8 / 4])(fv);
                        IncrementStat(0x8a, 1.0f);
                        if (*(float*)(*(char**)(FindPlayerVehicle_560da0(-1, false) + 0x14) + 0x28) < 0.0f) {
                            for (int k = 0x20; k <= 0x28; k += 4) {
                                float* src = (float*)(*(char**)(FindPlayerVehicle_560da0(-1, false) + 0x14) + k);
                                *(float*)(*(char**)(FindPlayerVehicle_560da0(-1, false) + 0x14) + k) = -*src;
                            }
                            for (int k = 0; k <= 8; k += 4) {
                                float* src = (float*)(*(char**)(FindPlayerVehicle_560da0(-1, false) + 0x14) + k);
                                *(float*)(*(char**)(FindPlayerVehicle_560da0(-1, false) + 0x14) + k) = -*src;
                            }
                        }
                        changed = 0;
                        CVehicle* v = (CVehicle*)FindPlayerVehicle_560da0(-1, false);
                        if (!(((char*)v)[0x868] & 2) && v->GetRemapIndex() < 0) {
                            char c1, c2, c3, c4;
                            ((CModelInfo*)gModelInfos_44d[v->m_modelIndex])->ChooseVehicleColour(&c1, &c2, &c3, &c4, 1);
                            if (((char*)v)[0x434] != c1 || ((char*)v)[0x435] != c2 || ((char*)v)[0x436] != c3 || ((char*)v)[0x437] != c4)
                                changed = 1;
                            ((char*)v)[0x434] = c1;
                            ((char*)v)[0x435] = c2;
                            ((char*)v)[0x436] = c3;
                            ((char*)v)[0x437] = c4;
                            v->Func_70aa60(-1);
                            if (changed) {
                                CFxPrtMult_44d prt;
                                prt.Init(1.0f, 0.0f, 0.0f, 0.6f, 0.7f, 1.0f, 0.4f);
                                unsigned col = gCarColours[(unsigned char)((char*)v)[0x434]];
                                float s = 255.0;
                                prt.r = (int)(col & 0xff) / s;
                                prt.g = (int)(col >> 8 & 0xff) / s;
                                prt.b = (int)(col >> 16 & 0xff) / s;
                                CVector vel;
                                vel.x = 0.0f;
                                vel.y = 0.0f;
                                vel.z = 0.0f;
                                for (int n = 10; n; n--) {
                                    CVector pos = *((CPlaceable*)v)->GetPosition();
                                    pos.x = RandomFloat(-3.0f, 3.0f) + pos.x;
                                    pos.y = RandomFloat(-3.0f, 3.0f) + pos.y;
                                    vel.z = RandomFloat(0.0f, 0.05f);
                                    gFxSmoke->AddParticle(&pos, &vel, 0.0f, (CFxPrtMult*)(&prt), -1.0f, 1.2f, 0.6f, 0);
                                }
                            }
                        }
                        ((char*)v)[0x42e] &= 0x7f;
                        (*(int*)&v->pad_4a9[7]) = 0;
                    }
                    const char* key;
                    if (!(flags & 0x80)) {
                        if (repaired && !gNoResprayCharge_9e3a76) {
                            TakeMoney_44d(100);
                            IncrementStat(0x10, 100.0f);
                            key = hadWanted ? "GA_2" : "GA_XX";
                        } else if (changed)
                            key = (rand() & 1) ? "GA_15" : "GA_16";
                        else
                            goto noMessage;
                    } else
                        key = "GA_22";
                    ShowGarageMessage_44d(key, -1, 4000, -1);
                noMessage:
                    flags |= 4;
                    if (FindPlayerVehicle_560da0(-1, false))
                        FindPlayerVehicle_560da0(-1, false)[0x42f] |= 1;
                    goto clearArea;
                }
                case 1: {
                    if (g_9e3a75)
                        return;
                    if (!IsStaticPlayerCarEntirelyInside()) {
                        if (!IsPlayerOutsideGarage(0.0f)) {
                            FindPlayerWanted(-1)[0x1e] |= 2;
                            gLastResprayGarage = index;
                        } else if (index == gLastResprayGarage)
                            FindPlayerWanted(-1)[0x1e] &= 0xfd;
                        goto nearClear;
                    }
                    int ev;
                    if (!CanBeResprayed_44a890(FindPlayerVehicle_560da0(-1, false))) {
                        ShowGarageMessage_44d(*(int*)(FindPlayerVehicle_560da0(-1, false) + 0x594) == 10 ? "GA_1B" : "GA_1", -1, 4000, -1);
                        ev = 0xf;
                    reject:
                        state = 4;
                        gAudioFront_93c998.ReportFrontendAudioEvent(ev, 0.0f, 1.0f);
                    } else {
                        if (gPlayerMoney[gCurrentPlayer_44d * 100] < 100 && !gNoResprayCharge_9e3a76) {
                            ShowGarageMessage_44d("GA_3", -1, 4000, -1);
                            ev = 0xe;
                            goto reject;
                        }
                        state = 2;
                        *(unsigned short*)(GetPad(0) + 0x10e) |= 4;
                        *(int*)(FindPlayerVehicle_560da0(-1, false) + 0x4b0) = 0;
                    }
                    FindPlayerWanted(-1)[0x1e] |= 2;
                    gLastResprayGarage = index;
                nearClear:
                    if (!FindPlayerVehicle_560da0(-1, false))
                        return;
                    if (VehDistSq_44d(this) >= 64.0f)
                        return;
                    goto clearArea;
                }
                case 2:
                    if (FindPlayerVehicle_560da0(-1, false))
                        Func_44c2d0(FindPlayerVehicle_560da0(-1, false));
                    if (Func_44daf0()) {
                        state = 0;
                        gAudioFront_93c998.ReportFrontendAudioEvent(0x10, 0.0f, 1.0f);
                        timer = gTimeInMs_44d + 2000;
                        IncrementStat(0xb1, GetStatValue(0xb0));
                        SetStatValue(0xb0, 0.0f);
                    }
                    if (FindPlayerVehicle_560da0(-1, false)) {
                        *(int*)(FindPlayerVehicle_560da0(-1, false) + 0x8e4) = 0;
                        FindPlayerVehicle_560da0(-1, false)[0x42e] |= 0x80;
                    }
                clearArea:
                    ClearAround_44d(this);
                    return;
                case 3:
                    if (Func_44da00())
                        state = 4;
                    if (f[14] <= 0.5f)
                        return;
                    goto releasePlayer;
                case 4:
                    goto waitPlayerOut;
                default:
                    return;
            }
        case 0xb:
            if (state == 1) {
                if (!Func_44dd90())
                    return;
                goto toState2;
            }
            if (state == 2) {
                if (Func_44daf0())
                    state = 0;
                if (Func_44dd90())
                    return;
                state = 3;
                return;
            }
            if (state == 3)
                goto opening;
            return;
        case 0xe:
        case 0x15:
            switch (state) {
                case 0:
                    if (FindPlayerVehicle_560da0(-1, false) != target || !target)
                        return;
                    if (VehDistSq_44d(this) >= 289.0f)
                        return;
                    state = 3;
                    return;
                case 1:
                    if (DistFromCentreSq_44d(this) <= 900.0 && target) {
                        if (target != FindPlayerVehicle_560da0(-1, false))
                            return;
                        if (!IsStaticPlayerCarEntirelyInside())
                            return;
                        if (Func_44c590())
                            return;
                        goto closeWithPlayer;
                    }
                    goto closeAndKeep;
                case 2:
                    if (target)
                        Func_44c2d0(target);
                    if (!Func_44daf0())
                        return;
                    if (flags & 1)
                        goto toState0;
                    if (target) {
                        state = 5;
                        timer = gTimeInMs_44d + 2000;
                        target = 0;
                        goto releasePlayer;
                    }
                    goto closedEmpty;
                case 3:
                    goto opening;
                case 5:
                    if (type != 0xe)
                        return;
                    if (gTimeInMs_44d <= timer)
                        return;
                    goto toState3;
                default:
                    return;
            }
        case 0xf:
            if (state == 3)
                goto opening;
            return;
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2c:
        case 0x2d:
            switch (state) {
                case 0: {
                    if (950.0 <= FindPlayerCoors_44d(&tmp, -1)->z)
                        return;
                    CVector* px = FindPlayerCoors_44d(&tmp, -1);
                    CVector py;
                    float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_44d(&py, -1)->y);
                    if (d >= 12.25f) {
                        if (d >= 100.0)
                            return;
                        if (!FindPlayerVehicle_560da0(-1, false))
                            return;
                        if (*(int*)(FindPlayerVehicle_560da0(-1, false) + 0x594) == 10)
                            return;
                    }
                    if (!FindPlayerVehicle_560da0(-1, false) || g[0x4c] == 0x2c || Func_44d460(g[0x4c]) < (g[0x4c] != 0x10) * 2 + 2) {
                        if (g[0x4c] != 0x2c && !Func_44b420(gStoredCars[StoredCarsIndex_44b9c0(g[0x4c])]))
                            return;
                        state = 3;
                        return;
                    }
                    char* car1;
                    char* car2;
                    Func_44d210(&car1, &car2);
                    if (!(car1 && Dist2DSq_44d((CEntity*)car1, (CEntity*)FindPlayerVehicle_560da0(-1, false)) < 25.0)) {
                        if (!car2)
                            return;
                        if (Dist2DSq_44d((CEntity*)car2, (CEntity*)FindPlayerVehicle_560da0(-1, false)) >= 25.0)
                            return;
                    }
                    if (gTimeInMs_44d - gLastFullMsgTime_9e3a70 <= 18000)
                        return;
                    if (((CVehicle*)FindPlayerVehicle_560da0(-1, false))->Func_70b040() == 3)
                        return;
                    if (((CVehicle*)FindPlayerVehicle_560da0(-1, false))->Func_70b040() == 5)
                        return;
                    SetHelpMessage(gText_949960.Get("GA_21"), 0, 0, 1);
                    gLastFullMsgTime_9e3a70 = gTimeInMs_44d;
                    return;
                }
                case 1: {
                    CVector* px = FindPlayerCoors_44d(&tmp, -1);
                    CVector py;
                    float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_44d(&py, -1)->y);
                    if ((d > 225.0 || (d > 16.0f && (!FindPlayerVehicle_560da0(-1, false) || *(int*)(FindPlayerVehicle_560da0(-1, false) + 0x594) == 10))) && !Func_44c590())
                        goto toState2;
                    if (FindPlayerVehicle_560da0(-1, false)) {
                        int cap = (g[0x4c] != 0x10) * 2 + 2;
                        if (Func_44c690(FindPlayerVehicle_560da0(-1, false)) >= cap && IsPlayerOutsideGarage(0.25f))
                            goto toState2;
                    }
                    if (d <= 4900.0f)
                        return;
                    state = 2;
                    Func_44c720();
                    return;
                }
                case 2:
                    Func_44daf0();
                    if (!IsPlayerOutsideGarage(0.0f))
                        goto toState3;
                    if (f[14] != 0.0f)
                        return;
                    state = 0;
                    if (g[0x4c] == 0x2c)
                        return;
                    Func_44c9c0(gStoredCars[StoredCarsIndex_44b9c0(g[0x4c])], 4);
                    return;
                case 3:
                    goto opening;
                default:
                    return;
            }
        case 0x13:
            if (state == 2)
                goto closeDone;
            if (state == 3)
                goto opening;
            return;
        case 0x14:
            switch (state) {
                case 0:
                    if (FindPlayerVehicle_560da0(-1, false) != target || !target)
                        return;
                    goto near64;
                case 1:
                    if (DistFromCentreSq_44d(this) <= 900.0)
                        return;
                    if (!target)
                        return;
                    if (!IsEntityEntirelyOutside((CEntity*)target, 0.0f))
                        return;
                    flags |= 1;
                    state = 2;
                    return;
                case 2:
                    if (!target)
                        goto closeDone;
                    Func_44c2d0(target);
                    goto closeDone;
                case 3:
                    goto opening;
                default:
                    return;
            }
        case 0x17:
            if (state == 1) {
                if (!target)
                    return;
                if (!IsEntityEntirelyInside3D((CEntity*)target, 0.0f))
                    return;
                if (Func_44c590())
                    return;
                if (!IsPlayerOutsideGarage(0.0f))
                    return;
                *(unsigned short*)(GetPad(0) + 0x10e) |= 4;
                flags &= 0xfe;
                state = 2;
                return;
            }
            if (state == 2) {
                if (!Func_44daf0())
                    return;
                state = 0;
                *(unsigned short*)(GetPad(0) + 0x10e) &= 0xfffb;
                return;
            }
            if (state != 3)
                return;
            c = Func_44da00();
            break;
        case 0x21:
        case 0x22:
        case 0x23: {
            CVector* px;
            CVector py;
            if (state != 0) {
                if ((unsigned char)(state - 1) > 1)
                    return;
                px = FindPlayerCoors_44d(&tmp, -1);
                float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_44d(&py, -1)->y);
                bool inside = false;
                if (FindPlayerCoors_44d(&py, -1)->z < f[7] - 2.0 && f[2] < FindPlayerCoors_44d(&py, -1)->z)
                    inside = true;
                if (d <= 4225.0f && inside && state != 2)
                    return;
                state = 0;
                Func_44cb10(gStoredCars[StoredCarsIndex_44b9c0(g[0x4c])], 3);
                return;
            }
            px = FindPlayerCoors_44d(&tmp, -1);
            float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_44d(&py, -1)->y);
            bool inside = false;
            if (FindPlayerCoors_44d(&py, -1)->z < f[7] - 2.0 && f[2] < FindPlayerCoors_44d(&py, -1)->z)
                inside = true;
            if (d >= 3600.0)
                return;
            if (!inside)
                return;
            Func_44b210(gStoredCars[StoredCarsIndex_44b9c0(g[0x4c])]);
            c = Func_44b490(gStoredCars[StoredCarsIndex_44b9c0(g[0x4c])]);
            break;
        }
        case 0x24:
        case 0x25:
        case 0x26:
            switch (state) {
                case 0:
                    if (!IsVehicleAccepted(FindPlayerVehicle_560da0(-1, false)))
                        return;
                    goto near64;
                case 1:
                    if (DistFromCentreSq_44d(this) <= 900.0)
                        return;
                    if (gFrameCounter & 0x1f)
                        return;
                    if (IsVehicleAccepted(FindPlayerVehicle_560da0(-1, false)) && Func_44bf80(FindPlayerVehicle_560da0(-1, false)))
                        return;
                    c = Func_44c1b0(0);
                    goto closeUnless;
                case 2:
                    goto closePlayerCar;
                case 3:
                    goto opening;
                default:
                    return;
            }
        case 0x2b:
            if (state == 1) {
                if (DistFromCentreSq_44d(this) <= 900.0)
                    return;
                if (Func_44c1b0(0))
                    return;
                state = 2;
                return;
            }
            if (state == 2)
                goto closePlayerCar;
            if (state == 3)
                goto opening;
            return;
        default:
            return;
    }
    // states that wait for something, then open (state 1)
    if (c)
        state = 1;
    return;

near64:
    if (VehDistSq_44d(this) >= 64.0f)
        return;
toState3:
    state = 3;
    return;
closeWithPlayer:
    *(unsigned short*)(GetPad(0) + 0x10e) |= 4;
    FindPlayerWanted(-1)[0x1e] |= 2;
    flags &= 0xfe;
    state = 2;
    return;
closeUnless:
    if (c)
        return;
closeAndKeep:
    flags |= 1;
toState2:
    state = 2;
    return;
closedEmpty:
    state = 0;
releasePlayer:
    *(unsigned short*)(GetPad(0) + 0x10e) &= 0xfffb;
    FindPlayerWanted(-1)[0x1e] &= 0xfd;
    return;
closePlayerCar:
    if (FindPlayerVehicle_560da0(-1, false))
        Func_44c2d0(FindPlayerVehicle_560da0(-1, false));
closeDone:
    if (!Func_44daf0())
        return;
toState0:
    state = 0;
    return;
waitPlayerOut:
    if (IsPlayerOutsideGarage(0.0f))
        state = 1;
    return;
opening:
    if (Func_44da00())
        state = 1;
    return;
}

int Func_444000();                   // 0x444000 two players
extern char g_abaa48;                // 0xabaa48 replay mode
extern int g_9e3a68_450;             // 0x9e3a68
extern int g_bfcc64_450;             // 0xbfcc64
extern int g_bfcc68_450;             // 0xbfcc68
extern char g_9e3a74;                // 0x9e3a74
extern unsigned g_9e64f0_450;        // 0x9e64f0 garage checked this frame
extern CGarage_44b gGarages_450[50]; // 0x9e3ac0
extern char* gCamMatrix;             // 0xbfc45c
extern CVector gCamPos;              // 0xbfc44c
// every active garage updates; every 16 frames one garage clears wrecked cars (all of them inside when the
// camera is within 40 m, else the wrecked / tipped ones)
// 0x450010
void UpdateGarages_450010() {
    if (g_abaa48 == 1 || Func_444000())
        return;
    g_9e3a74 = 0;
    g_9e3a68_450 = g_bfcc64_450;
    g_bfcc64_450 = 0;
    g_bfcc68_450 = 0;
    for (int i = 0; i < 50; i++)
        if (((char*)&gGarages_450[i])[0x4c])
            gGarages_450[i].Update(i);
    if ((gFrameCounter & 0xf) != 0xc)
        return;
    if (++g_9e64f0_450 >= 50)
        g_9e64f0_450 = 0;
    CGarage_44b* g = &gGarages_450[g_9e64f0_450];
    char* gb = (char*)g;
    if (!gb[0x4c])
        return;
    CVector* cam = gCamMatrix ? (CVector*)(gCamMatrix + 0x30) : &gCamPos;
    float dx = cam->x - g->f[10];
    if (!(0.0f <= dx))
        dx = -dx;
    if (!(40.0 < dx)) {
        float dy = cam->y - g->f[12];
        if (!(0.0f <= dy))
            dy = -dy;
        if (!(dy > 40.0)) {
            g->RemoveWreckedCarsInside();
            return;
        }
    }
    g->RemoveWreckedOrTippedCarsInside();
}

// 0x450270
void CUnk_4437ab::Func_450270(char a0) { field_40 = a0; }

// The object at 0xc0fd80 (fields by offset; four 0x44-byte entries at +0x40).
struct CObj_c0fd80 {
    void Func_450350();
    int field_0, field_4, field_8;
    short field_c;
    char pad_e[0x2a];
    short field_38;
    int field_3c;
    struct Entry {
        int a, b, c, d, e;
        char pad[0x2a];
        short f3e;
        int pad_40;
    } entries[4];
    char pad_150;
    char field_151;
};
// 0x450350
void CObj_c0fd80::Func_450350() {
    field_151 = 0;
    char* e = (char*)entries + 4; // walks the entries from their b field
    int n = 4;
    do {
        *(int*)(e - 4) = 0;
        *(int*)(e + 0) = 0;
        *(int*)(e + 4) = 0;
        *(int*)(e + 8) = 0;
        *(int*)(e + 0xc) = 0;
        *(short*)(e + 0x3a) = 0x100;
        e += sizeof(Entry);
    } while (--n);
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_38 = 0x100;
    field_3c = 0xc;
}

extern char g_abaa48;              // 0xabaa48
extern float gTimeStep;            // 0xc0fd50
extern char g_bfc485;              // 0xbfc485
extern char gScriptSpace_ac12d0[]; // 0xac12d0: script globals (the timer's variable at offset +0)
// an on-screen script timer (+0 variable offset, +0x39 counts down, +0x3c beep below n seconds, +0x151
// paused): the variable moves by the frame time in ms; a countdown stops at 0 and beeps near its end
// Layouts proven by the two Process functions here; names from gta-reversed (COnscreenTimer 0x154, entries 0x40 / 0x44), paired by offset.
struct COnscreenTimerEntry_450 {
    void Process();                  // 0x450280
    unsigned m_nVarId;               // +0x0 script variable offset
    char m_szDescriptionTextKey[10]; // +0x4
    char m_szDisplayedText[42];      // +0xe
    unsigned char m_bEnabled;        // +0x38
    unsigned char m_nTimerDirection; // +0x39 0 counts up, else down
    char pad_3a[2];
    unsigned m_nClockBeepCountdownSecs; // +0x3c
};
typedef char COnscreenTimerEntry_450_size_check[sizeof(COnscreenTimerEntry_450) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
struct COnscreenCounterEntry_450 {
    unsigned m_nVarId;                        // +0x0
    unsigned m_nMaxVarValue;                  // +0x4
    char m_szDescriptionTextKey[10];          // +0x8
    unsigned short m_nType;                   // +0x12
    char m_szDisplayedText[42];               // +0x14
    unsigned char m_bEnabled;                 // +0x3e
    unsigned char m_bFlashWhenFirstDisplayed; // +0x3f
    int m_nColourId;                          // +0x40
};
typedef char COnscreenCounterEntry_450_size_check[sizeof(COnscreenCounterEntry_450) == 0x44 || sizeof(void*) != 4 ? 1 : -1];
struct COnscreenTimer_450 {
    void Process();
    COnscreenTimerEntry_450 m_Clock;          // +0x0
    COnscreenCounterEntry_450 m_aCounters[4]; // +0x40
    unsigned char m_bDisplay;                 // +0x150
    unsigned char m_bPaused;                  // +0x151
    char pad_152[2];
};
typedef char COnscreenTimer_450_size_check[sizeof(COnscreenTimer_450) == 0x154 || sizeof(void*) != 4 ? 1 : -1];
extern char gHudOn;              // 0xc3552a
extern char gScriptSpace_4503[]; // 0xac12d0
// the on-screen timer / counters (0xc0fd80): the timer's text ("mm:ss" of its script variable +0, text +0xe,
// shown +0x38) and 4 counters (0x44 each from +0x40: variable +0, second variable +4, type +0x12, text
// +0x14, shown +0x3e); +0x150 something is shown
struct COnscreenDisplay_450 {
    void Process(); // 0x4503a0
};
// 0x4503a0
void COnscreenDisplay_450::Process() {
    char* t = (char*)this;
    int max;
    int n;
    if (!gHudOn)
        return;
    t[0x150] = 0;
    t[0x38] = 0;
    if (*(int*)t) {
        int ms = *(int*)(gScriptSpace_4503 + *(int*)t);
        int s = ms / 1000;
        sprintf(t + 0xe, "%02d:%02d", s / 60 % 100, s % 60);
        t[0x38] = 1;
        t[0x150] = 1;
    }
    char* c = t + 0x40;
    for (n = 4; n; n--, c += 0x44) {
        c[0x3e] = 0;
        if (!*(int*)c)
            continue;
        int v = *(int*)(gScriptSpace_4503 + *(int*)c);
        v = v < 0 ? 0 : v;
        int type = *(unsigned short*)(c + 0x12);
        if (type == 2)
            max = *(int*)(gScriptSpace_4503 + *(int*)(c + 4));
        switch (type) {
            case 0:
            case 1:
                sprintf(c + 0x14, "%d", v);
                break;
            case 2:
                sprintf(c + 0x14, "%d / %d", v, max);
                break;
        }
        c[0x3e] = 1;
        t[0x150] = 1;
    }
}

// 0x4504d0
void COnscreenTimer_450::Process() {
    char* b = (char*)this;
    if (g_abaa48 == 1 || b[0x151])
        return;
    int off = *(int*)b;
    if (!off)
        return;
    int old = *(int*)(gScriptSpace_ac12d0 + off);
    int dt = (int)(gTimeStep / 50.0 * 1000.0);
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
    if (secs < this->m_Clock.m_nClockBeepCountdownSecs && !g_bfc485)
        AudioEngine.ReportFrontendAudioEvent(0x21, 0.0f, 1.0f);
}

// the on-screen timer / counters' script commands (0xc0fd80; layout as for 0x4503a0)
struct COnscreenCmds_450 {
    void Func_4505c0(int var, const char* label, bool down);
    void Func_450610(int var, int type, const char* label, int slot);
    void Func_4506e0(int var);
    void Func_450740(int var, char value);
    void Func_450770(int var, int value);
    void Func_4507a0(int var, char value);
    void Func_450700(int var);
};
// the timer (one) on script variable var with a text label, counting down when down; nothing if one is on
// 0x4505c0
void COnscreenCmds_450::Func_4505c0(int var, const char* label, bool down) {
    for (unsigned short i = 0; i < 1; i++) {
        char* t = (char*)this + i * 0x40;
        if (*(int*)t)
            continue;
        *(int*)t = var;
        t[0x39] = down;
        if (label)
            strncpy(t + 4, label, 10);
        else
            t[4] = 0;
        return;
    }
}

// counter slot (var, display type, text label) unless the slot is in use
// 0x450610
void COnscreenCmds_450::Func_450610(int var, int type, const char* label, int slot) {
    char* c = (char*)this + 0x40 + (unsigned short)slot * 0x44;
    if (*(int*)c)
        return;
    *(int*)c = var;
    if (label)
        strncpy(c + 8, label, 10);
    else
        c[8] = 0;
    *(int*)(c + 4) = 0;
    *(short*)(c + 0x12) = (short)type;
    c[0x3f] = 1;
    c[0x40] = 3;
}

// the timer on var cleared
// 0x4506e0
void COnscreenCmds_450::Func_4506e0(int var) {
    char* t = (char*)this;
    if (*(int*)t != var)
        return;
    struct {
        int v;
    } zero = {};
    *(int*)t = zero.v;
    t[4] = (char)zero.v;
    ((unsigned char*)t)[0x38] = 0;
    ((unsigned char*)t)[0x39] = 1;
}

// every counter on var cleared
// 0x450700
void COnscreenCmds_450::Func_450700(int var) {
    char* c = (char*)this + 0x40;
    for (int n = 4; n; n--) {
        if (*(int*)c == var) {
            *(int*)c = 0;
            *(int*)(c + 4) = 0;
            c[8] = 0;
            *(short*)(c + 0x12) = 0;
            c[0x3e] = 0;
        }
        c += 0x44;
    }
}

// 0x450740
void COnscreenCmds_450::Func_450740(int var, char value) {
    char* c = (char*)this + 0x7f;
    for (int n = 4; n; --n, c += 0x44)
        if (*(int*)(c - 0x3f) == var)
            *c = value;
}

// 0x450770
void COnscreenCmds_450::Func_450770(int var, int value) {
    char* t = (char*)this;
    for (int n = 4; n; --n, t += 0x40)
        if (*(int*)t == var)
            *(int*)(t + 0x3c) = value;
}

// 0x4507a0
void COnscreenCmds_450::Func_4507a0(int var, char value) {
    char* c = (char*)this + 0x80;
    for (int n = 4; n; --n, c += 0x44)
        if (*(int*)(c - 0x40) == var)
            *c = value;
}

// 0x4507d0
void CUnk_44a000::Func_4507d0(float a0, float a1, float a2) {
    field_8 = (int)(a0 * 8.0);
    field_a = (int)(a1 * 8.0);
    field_c = (int)(8.0 * a2);
}

// 0x450820
int CUnk_4437ab::Func_450820(int a0) { return a0 & 511; }

// 0x450850
void CUnk_4437ab::Func_450850(int a0) { field_4 = a0; }

// 0x450860
void CUnk_4437ab::Func_450860(int a0) { field_0 = a0; }

// 0x450870
float Func_450870(float a0, float a1) { return (float)(a0 / sqrt(a1)); }

// 0x4508a0
float CUnk_44a000::Func_4508a0() { return (float)(field_4 * field_4 + field_0 * field_0); }

// 0x4508f0
bool CUnk_4437ab_4::Func_4508f0(CUnk_4437ab_4* p0) {
    if (field_0 < 8) {
        field_4[field_0] = p0->field_0;
        field_0++;
        return true;
    }
    return false;
}

// 0x450920
void RequestPathDataModel(int area, int flags) { RequestModel_44d(area + 0x63a7, flags); }

extern int g_9e6a84_450; // 0x9e6a84
// clears the object at 0x9e6a90 (seven 0x48-int tables, eight ids -1); fields by offset
// 0x450940
void CPathFind::Func_450940() {
    char* p = (char*)this;
    g_9e6a84_450 = 0;
    this->m_nNumNodeSwitches = 0;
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

void RwFree(void* p); // 0x778680
// frees an area's node data (nodes +0x804, navi nodes +0x924, links +0xa44, navi links +0xda4, link lengths
// +0xb64, link flags +0xc84)
// 0x4509e0
void CPathFind::UnLoadNodes(int area) {
    char* s = (char*)this;
    if (*(void**)(s + 0x804 + area * 4)) RwFree(*(void**)(s + 0x804 + area * 4));
    if (*(void**)(s + 0x924 + area * 4)) RwFree(*(void**)(s + 0x924 + area * 4));
    if (*(void**)(s + 0xa44 + area * 4)) RwFree(*(void**)(s + 0xa44 + area * 4));
    if (*(void**)(s + 0xda4 + area * 4)) RwFree(*(void**)(s + 0xda4 + area * 4));
    if (*(void**)(s + 0xb64 + area * 4)) RwFree(*(void**)(s + 0xb64 + area * 4));
    if (*(void**)(s + 0xc84 + area * 4)) RwFree(*(void**)(s + 0xc84 + area * 4));
    *(void**)(s + 0x804 + area * 4) = 0;
    *(void**)(s + 0x924 + area * 4) = 0;
    *(void**)(s + 0xa44 + area * 4) = 0;
    *(void**)(s + 0xda4 + area * 4) = 0;
    *(void**)(s + 0xb64 + area * 4) = 0;
    *(void**)(s + 0xc84 + area * 4) = 0;
}

// 0x450aa0
void CPathFind::Func_450aa0(char* node) {
    char* previous = *(char**)(node + 4);
    *(char**)previous = *(char**)node;
    char* next = *(char**)node;
    if (next)
        *(char**)(next + 4) = *(char**)(node + 4);
    --this->m_totalNumNodesInPathFindHashTable;
}

// 0x450b90
void Func_450b90() {}

// 0x450ba0
void CUnk_4437ab::Func_450ba0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, float a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16) {}

// 0x450bb0
void CUnk_4437ab::Func_450bb0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, float a7, int a8, int a9, int a10, int a11) {}

// 0x450bc0
void CUnk_4437ab::Func_450bc0(int a0, int a1, int a2, float a3, float a4, float a5, float a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13) {}

// 0x450bd0
void CUnk_4437ab::Func_450bd0(int a0, int a1, int a2, float a3, float a4, float a5, float a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16) {}

// 0x450cb0
void CUnk_4437ab::Func_450cb0() { field_3568 = field_3568 >= 54 ? 54 : field_3568; }

// 0x450ce0
bool CUnk_4437ab_3::Func_450ce0(CUnk_4437ab_3* p0) {
    if ((unsigned char)p0->field_1a >> 4 != 1 && (unsigned char)p0->field_1a >> 4 != 2) {
        return true;
    }
    return false;
}

// every loaded area's vehicle nodes (+0x804, count +0x10c4): node flag bit 2 (+0x19) cleared
// 0x450d00
void CUnk_4437ab::Func_450d00() {
    for (int a = 0; a < 64; a++) {
        char* nodes = *(char**)((char*)this + 0x804 + a * 4);
        if (!nodes)
            continue;
        int n = *(int*)((char*)this + 0x10c4 + a * 4);
        for (int j = 0; j < n; j++)
            nodes[j * 0x1c + 0x19] &= 0xfb;
    }
}

// bit 1 of the link flags (+0xc84) of the link from node a to node b (false when either area is not loaded
// or there is no such link)
// 0x450d70
bool CPathFind::LinkFlag2_450d70(unsigned a, unsigned b) {
    char* self = (char*)this;
    char** nodes = (char**)(self + 0x804);
    if (!nodes[a & 0xffff] || !nodes[b & 0xffff])
        return false;
    char* n = nodes[a & 0xffff] + (a >> 16) * 0x1c;
    for (short k = 0; k < (n[0x18] & 0xf); k++) {
        short* l = (short*)(*(char**)(self + 0xa44 + (a & 0xffff) * 4) + (k + *(short*)(n + 0x10)) * 4);
        if (l[0] == (short)b && l[1] == (short)(b >> 16))
            return (*(unsigned char*)(*(char**)(self + 0xc84 + (a & 0xffff) * 4) + *(short*)(n + 0x10) + k) >> 1) & 1;
    }
    return false;
}

// bit 0 of the link flags (+0xc84) of the link from node a to node b
// 0x4510d0
bool CPathFind::LinkFlag1_4510d0(unsigned a, unsigned b) {
    char* self = (char*)this;
    char** nodes = (char**)(self + 0x804);
    if (!nodes[a & 0xffff] || !nodes[b & 0xffff])
        return false;
    char* n = nodes[a & 0xffff] + (a >> 16) * 0x1c;
    for (short k = 0; k < (n[0x18] & 0xf); k++) {
        short* l = (short*)(*(char**)(self + 0xa44 + (a & 0xffff) * 4) + (k + *(short*)(n + 0x10)) * 4);
        if (l[0] == (short)b && l[1] == (short)(b >> 16))
            return *(unsigned char*)(*(char**)(self + 0xc84 + (a & 0xffff) * 4) + *(short*)(n + 0x10) + k) & 1;
    }
    return false;
}

// 0x451250
float CUnk_4437ab::Func_451250(int a0) { return a0 * 750.0 - 3000.0; }

// 0x451270
float CUnk_4437ab::Func_451270(int a0) { return a0 * 750.0 - 3000.0; }

// 0x451290
void CUnk_4437ab::Func_451290(int xi, int yi, float* x, float* y) {
    *x = (float)(xi * 750.0 - 3000.0);
    *y = (float)(yi * 750.0 - 3000.0);
}

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
static int PathAreaD_4514(double v) {
    int a = (int)v;
    a = a > 0 ? a : 0;
    return a >= 7 ? 7 : a;
}
// moves (x, y) sideways by the lane offsets packed in `lanes` (low / high nibble - 7), scaled by the
// narrower width (+0x16) of the two nodes (addresses: area | node << 16)
// 0x451390
void CPathFind::AddLaneOffset(unsigned a, unsigned b, short lanes, float* x, float* y) {
    unsigned short ia = (unsigned short)a, ib = (unsigned short)b;
    if (ia == 0xffff)
        return;
    char** sa = (char**)((char*)this + 0x804) + ia;
    if (!*(int*)sa)
        return;
    if (ib == 0xffff)
        return;
    char** sb = (char**)((char*)this + 0x804) + ib;
    if (!*(int*)sb)
        return;
    unsigned char* na = (unsigned char*)*sa + (a >> 16) * 0x1c;
    unsigned char* nb = (unsigned char*)*sb + (b >> 16) * 0x1c;
    unsigned char w = na[0x16] < nb[0x16] ? na[0x16] : nb[0x16];
    *x = *x + (int)(((lanes & 0xf) - 7) * w) * 0.00775;
    w = na[0x16] < nb[0x16] ? na[0x16] : nb[0x16];
    *y = 0.00775 * (int)((((lanes >> 4) & 0xf) - 7) * w) + *y;
}

// a car path link's lane width from its lane counts (+0xb bits 0-2 / 3-5) or its width byte (+0xa)
struct CCarPathLink_451 {
    float GetLaneOffset();
};
// 0x451470
float CCarPathLink_451::GetLaneOffset() {
    unsigned char f = ((unsigned char*)this)[0xb];
    if (!(f & 7))
        return 0.5 - ((f >> 3) & 7) * 0.5;
    if (!(f & 0x38))
        return 0.5 - (f & 7) * 0.5;
    return ((unsigned char*)this)[0xa] / 86.4000015258789 + 0.5;
}

// marks the path node areas (750 m squares from -3000) within r of (x, y)
// 0x4514f0
void __stdcall MarkRegionsForCoors_4514f0(float x, float y, float, float r) { // original: thiscall member (this unused), ret 0x10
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
void CUnk_4437ab::Func_451650(CUnk_4437ab* p0) {
    g_9ef5b0 = p0->field_0;
    g_9ef5b4 = p0->field_4;
    g_9ef5b8 = p0->field_8;
    g_9e6a6f = 1;
}

// 0x451680
void CUnk_4437ab::Func_451680() { field_3c6c = 0; }

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
void RequestModel_451(int id, int flags);    // 0x408b00
static int PathArea_451(float v) {
    int a = (int)v;
    return a < 0 ? 0 : a > 6 ? 7
                             : a;
}
struct CPathLoadCheck_451 {
    bool ArePathsLoaded(float minX, float maxX, float minY, float maxY);
};

static int ClampPathCoordinate_4511(float coordinate);

extern double gPathAreaOrigin_8a32a8; // 0x8a32a8

// 0x451690
bool CPathLoadCheck_451::ArePathsLoaded(float minX, float maxX, float minY, float maxY) {
    int firstX = (int)((minX - gPathAreaOrigin_8a32a8) / 750.0);
    firstX = firstX > 0 ? firstX : 0;
    if (firstX >= 7) firstX = 7;
    int firstY = (int)((minY - gPathAreaOrigin_8a32a8) / 750.0);
    firstY = firstY > 0 ? firstY : 0;
    if (firstY >= 7) firstY = 7;
    int lastX = (int)((maxX - gPathAreaOrigin_8a32a8) / 750.0);
    lastX = lastX > 0 ? lastX : 0;
    if (lastX >= 7) lastX = 7;
    int lastY = (int)((maxY - gPathAreaOrigin_8a32a8) / 750.0);
    lastY = lastY > 0 ? lastY : 0;
    if (lastY >= 7) lastY = 7;
    for (int x = firstX; x <= lastX; ++x) {
        for (int y = firstY; y <= lastY; ++y) {
            if (!*(void**)((char*)this + 0x804 + (x + y * 8) * 4))
                return false;
        }
    }
    return true;
}

extern char* gPathNodes[];              // 0x9e7294
extern char* gCarPathLinks[];           // 0x9e73b4
extern unsigned* gPathLinks[];          // 0x9e74d4
extern unsigned short* gPathCarLinks[]; // 0x9e7834

static bool HasTrafficLightOnPathLink_450(unsigned from, unsigned to) {
    unsigned area = from & 0xffff;
    const char* node = gPathNodes[area] + (from >> 16) * 0x1c;
    int firstLink = *(const short*)(node + 0x10);
    int linkCount = node[0x18] & 0xf;
    for (int i = 0; i < linkCount; ++i) {
        int link = firstLink + i;
        if (gPathLinks[area][link] == to) {
            unsigned carLink = gPathCarLinks[area][link];
            unsigned carArea = carLink >> 10;
            if (gPathNodes[carArea] && (gCarPathLinks[carArea][(carLink & 0x3ff) * 0xe + 0xc] & 3))
                return true;
        }
    }
    return false;
}

// 0x450e40
bool CVehicle::Func_450e40() {
    if (m_status != 2 && m_status != 3)
        return false;

    unsigned current = (*(unsigned int*)&this->m_autoPilot.m_currentAddress);
    if (!gPathNodes[current & 0xffff])
        return false;
    unsigned short next = (*(unsigned short*)&this->m_autoPilot.m_startingRouteNode);
    if (!gPathNodes[next])
        return false;
    if (HasTrafficLightOnPathLink_450(current, next))
        return true;

    unsigned short previous = (*(unsigned short*)&this->m_autoPilot.m_endingRouteNode);
    unsigned area = previous;
    return area != 0xffff && gPathNodes[area] && HasTrafficLightOnPathLink_450(previous, current);
}

extern double gPathAreaOrigin_8a32a8; // 0x8a32a8

static int ClampPathCoordinate_4511(float coordinate) {
    int index = (int)((coordinate - gPathAreaOrigin_8a32a8) / 750.0);
    index &= (index <= 0) - 1;
    return index < 7 ? index : 7;
}

// 0x4511f0
int CPathFind::ColumnFromCoordinate(float x) {
    return ClampPathCoordinate_4511(x);
}

// 0x451220
int CPathFind::RowFromCoordinate(float y) {
    return ClampPathCoordinate_4511(y);
}

// requests the path node areas (750 m squares) within 350 m of the position
// 0x451780
void CPathFind::LoadSceneForPathNodes(float x, float y, float) {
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
void CUnk_4437ab::Func_4519e0(int a0, int a1) {
    g_9e64f8[g_9e6518] = a0;
    *(int*)&gS_9ef5bc[g_9e6518] = a1;
    g_9e6518 = g_9e6518 + 1;
}

struct CVector2D_451 {
    float x, y;
    void Normalise();
}; // (unit_5fc40e.cpp calls it CVector2D_5fd)
// to unit length; (1, y) when zero
// 0x451a60
void AddPathInteriorLink(char a, char id) {
    extern signed char gInteriorLinks_9e6520[][6]; // 0x9e6520
    int i;
    for (i = 0; i < 6; ++i)
        if (gInteriorLinks_9e6520[(signed char)id][i] == a)
            return;
    for (i = 0; i < 6; ++i)
        if (gInteriorLinks_9e6520[(signed char)id][i] < 0) {
            gInteriorLinks_9e6520[(signed char)id][i] = a;
            return;
        }
}

// 0x451f00
float Func_451f00(float a0) { return (float)(1.0f / sqrt(a0)); }

// 0x451f20
void CVector2D_451::Normalise() {
    float sq = x * x + y * y;
    if (sq <= 0.0f) {
        x = 1.0f;
        return;
    }
    float inv = 1.0f / sqrt(sq);
    x = x * inv;
    y = inv * y;
}

void RemoveModel(int id); // 0x408cd0

// 0x451f80
void RemovePathDataModel(int area) { RemoveModel(area + 0x63a7); }

// 0x451fa0
void CUnk_4437ab::Func_451fa0() {
    field_3c6c = 0;
    field_3568 = 0;
}

// 0x451fb0
void CPathFind::TrimRouteStart(CVector position, unsigned* route, short* count) {
    if (*count < 2)
        return;
    char** areas = (char**)((char*)this + 0x804);
    if (!areas[route[0] & 0xffff])
        return;
    if (!areas[route[1] & 0xffff])
        return;
    short* first = (short*)(areas[route[0] & 0xffff] + (route[0] >> 16) * 0x1c + 8);
    short* second = (short*)(areas[route[1] & 0xffff] + (route[1] >> 16) * 0x1c + 8);
    float by = (float)(second[1] * 0.125) - position.y;
    float ay = (float)(first[1] * 0.125) - position.y;
    float bx = (float)(second[0] * 0.125) - position.x;
    float ax = (float)(first[0] * 0.125) - position.x;
    if (ax * bx + ay * by < 0.0f) {
        --*count;
        for (short i = 0; i < *count; ++i)
            route[i] = route[i + 1];
    }
}

void* RwMalloc(int size, int hint);                           // 0x778660
unsigned RwStreamRead(void* stream, void* buf, unsigned len); // 0x8211e0 (RenderWare)
extern char gPathAreaPriority_9e69e8[8][8];                   // 0x9e69e8
extern char g_9e6a6f;                                         // 0x9e6a6f: extra position pending
extern float gPathExtraPos_9ef5b0[3];                         // 0x9ef5b0
extern unsigned gPrevTimeInMs, gTimeInMs_454;                 // 0xc0fd6c, 0xc0fd74
struct CPool_454 {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_454* gVehiclePool_454;                                             // 0xc018ac
char* FindPlayerPed_454(int player);                                            // 0x560ee0
CVector* FindPlayerCoors_454(CVector* out, int player);                         // 0x560ce0
void RequestModel_454(int id, int flags);                                       // 0x408b00
void RemoveModel(int id);                                                       // 0x408cd0
float DistSqPointSegment(const CVector& a, const CVector& b, const CVector& p); // 0x411230
extern CCamera gCamera;                                                         // 0xbfc448
float GroundZ(float x, float y, float z, bool* found, void* e);                 // 0x582a50
// a ped spawn point on a random link of a random node of the area around (px, py): up to 300 nodes
// (spawn rate above a random density), 5 points on each link; a visible point lies between minR and maxR,
// an unseen one (half the time) between minOff and maxOff; then placed on the ground (within 3 m)
// 0x452280
bool CPathFind::GeneratePedCreationCoors(float px, float py, float minR, float maxR, float minOff,
                                         float maxOff, CVector* out, int* nodeA, int* nodeB, float* t,
                                         bool anyNodes, int cam) {
    char* self = (char*)this;
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    int density = (int)(r * 15.0);
    float far = (float)(maxR + 30.0);
    float farSq = far * far;
    int ax = (int)((px - -3000.0) / 750.0);
    ax = ax <= 0 ? 0 : ax;
    if (ax >= 7)
        ax = 7;
    int ay = (int)((py - -3000.0) / 750.0);
    ay = ay <= 0 ? 0 : ay;
    if (ay >= 7)
        ay = 7;
    int area = ax + ay * 8;
    char** nodes = (char**)(self + 0x804);
    int* numPed = (int*)(self + 0x11e4);
    int* firstPed = (int*)(self + 0x10c4);
    char** linkFlags = (char**)(self + 0xc84);
    unsigned** links = (unsigned**)(self + 0xa44);
    for (int tries = 0; tries < 300; tries++) {
        if (!nodes[area] || !numPed[area])
            continue;
        int idx = (rand() >> 6) % numPed[area] + firstPed[area];
        char* node = nodes[area] + idx * 0x1c;
        float dx = (float)(*(short*)(node + 8) * 0.125) - px;
        float ny = (float)(*(short*)(node + 10) * 0.125);
        float dSq = (ny - py) * (ny - py) + dx * dx;
        if (!(dSq < farSq) || (int)(node[0x1a] & 0xf) <= density)
            continue;
        int numLinks = node[0x18] & 0xf;
        for (int k = 0; k < numLinks; k++) {
            int li = *(short*)(node + 0x10) + k;
            if (linkFlags[area][li] & 1)
                continue;
            unsigned la = links[area][li];
            if ((unsigned short)la >= 0x40 || !nodes[la & 0xffff])
                continue;
            CPathNode* other = (CPathNode*)(nodes[la & 0xffff] + (la >> 16) * 0x1c);
            if (((node[0x18] & 0x20) || (((char*)other)[0x18] & 0x20)) && !anyNodes)
                continue;
            if ((int)(((char*)other)[0x1a] & 0xf) <= density)
                continue;
            float d1 = (float)sqrt(dSq);
            double oy = ((CPathNode*)((char*)other))->GetPos().y - py;
            double sy = (((CPathNode*)((char*)other))->GetPos().y - py) * oy;
            double ox = ((CPathNode*)((char*)other))->GetPos().x - px;
            float d2Sq = (float)((((CPathNode*)((char*)other))->GetPos().x - px) * ox + sy);
            if (!(maxR > d1) && !((float)sqrt(d2Sq) < maxR))
                continue;
            for (int n = 0; n < 5; n++) {
                float f = (float)((rand() & 0xff) * 0.00390625);
                *t = f;
                CVector a, b;
                a.x = (float)(other->field_8 * 0.125);
                a.y = (float)(other->field_a * 0.125);
                a.z = (float)(other->field_c * 0.125);
                b.x = (float)(*(short*)(node + 8) * 0.125);
                b.y = (float)(*(short*)(node + 10) * 0.125);
                b.z = (float)(*(short*)(node + 12) * 0.125);
                float g = 1.0f - f;
                CVector p;
                p.x = g * b.x + f * a.x;
                p.y = g * b.y + f * a.y;
                p.z = g * b.z + f * a.z;
                float ex = p.x - px, ey = p.y - py;
                float d = (float)sqrt(ex * ex + ey * ey);
                bool vis = cam ? gCamera.IsSphereVisibleM(&p, 2.0f, (void*)cam) : gCamera.IsSphereVisible(&p, 2.0f);
                if (vis) {
                    if (!(minR < d) || !(maxR > d))
                        continue;
                } else if (!(minOff < d) || !(maxOff > d) || !(rand() & 1))
                    continue;
                *nodeA = *(int*)(node + 0x12);
                *nodeB = (*(int*)&other->pad_e[4]);
                *out = p;
                bool found;
                float gz = GroundZ(p.x, p.y, (float)(p.z + 2.0), &found, 0);
                if (!found)
                    continue;
                if (!(fabs(gz - p.z) <= 3.0f))
                    return false;
                out->z = gz;
                return true;
            }
        }
    }
    return false;
}

// road density around (x, y): over the vehicle nodes within 80 m (per axis), each loaded link's 2D length
// times its lanes (both directions, navi node +0xb), / 2500
// 0x452b10
float CPathFind::CalcRoadDensity(float x, float y) {
    float sum = 0.0f;
    int* piVar6 = (int*)((char*)this + 0x804);
    int areas = 0x40;
    do {
        if (*piVar6 != 0 && piVar6[0x230] > 0) {
            int count = piVar6[0x230];
            short* psVar7 = (short*)(*piVar6 + 8);
            do {
                float nx = (float)(psVar7[0] * 0.125), ny = (float)(psVar7[1] * 0.125);
                if (fabs(nx - x) < 80.0f && fabs(ny - y) < 80.0f && (*(unsigned char*)(psVar7 + 8) & 0xf) != 0) {
                    unsigned links = *(unsigned char*)(psVar7 + 8) & 0xf;
                    int idx = psVar7[4] * 2;
                    unsigned* puVar4 = (unsigned*)(piVar6[0x90] + psVar7[4] * 4);
                    do {
                        if (*(int*)((char*)this + 0x804 + (*puVar4 & 0xffff) * 4) != 0) {
                            char* o = *(char**)((char*)this + 0x804 + (*puVar4 & 0xffff) * 4) + (*puVar4 >> 16) * 0x1c;
                            float dx = (float)(psVar7[0] * 0.125) - (float)(*(short*)(o + 8) * 0.125);
                            float dy = (float)(psVar7[1] * 0.125) - (float)(*(short*)(o + 10) * 0.125);
                            float d = (float)sqrt(dx * dx + dy * dy);
                            unsigned uVar5 = *(unsigned short*)(idx + piVar6[0x168]) >> 10;
                            if (*(int*)((char*)this + 0x804 + uVar5 * 4) != 0) {
                                unsigned char bVar1 = *(unsigned char*)(*(int*)((char*)this + 0x924 + uVar5 * 4) + 0xb + (*(unsigned short*)(idx + piVar6[0x168]) & 0x3ff) * 0xe);
                                sum = sum + d * (float)(bVar1 & 7) + (float)(bVar1 >> 3 & 7) * d;
                            }
                        }
                        puVar4 = puVar4 + 1;
                        idx = idx + 2;
                        links--;
                    } while (links != 0);
                }
                psVar7 = psVar7 + 0xe;
                count--;
            } while (count != 0);
        }
        piVar6 = piVar6 + 1;
        areas--;
    } while (areas != 0);
    return sum / 2500.0f;
}

// distance of pos from the nearest of the node's links (segments to the linked nodes, link addresses at
// +0xa44[area] from index +0x10, count +0x18 bits 0-3); links into unloaded areas are skipped
// 0x452d50
float CPathFind::DistToNodeLinks(const char* node, CVector pos) {
    float best = 999999.875f;
    for (int i = 0; i < ((unsigned char)node[0x18] & 0xf); i++) {
        unsigned l = (*(unsigned**)((char*)this + 0xa44 + *(unsigned short*)(node + 0x12) * 4))[*(short*)(node + 0x10) + i];
        char* nodes = NodesOf((unsigned short)l);
        if (!nodes)
            continue;
        const char* n2 = nodes + (l >> 16) * 0x1c;
        CVector a, b;
        a.x = (float)(*(short*)(node + 8) * 0.125);
        a.y = (float)(*(short*)(node + 0xa) * 0.125);
        a.z = (float)(*(short*)(node + 0xc) * 0.125);
        b.y = (float)(*(short*)(n2 + 0xa) * 0.125);
        b.z = (float)(*(short*)(n2 + 0xc) * 0.125);
        b.x = (float)(*(short*)(n2 + 8) * 0.125);
        float d = DistSqPointSegment(a, b, pos);
        if (d <= best)
            best = d;
    }
    return sqrt(best);
}

// the area's nodes of the type (0 vehicle, 1 ped) are scored by distance (z counts 3 times; scaled 0.3) plus
// 0.2 * their distance to their links; the best under *best goes to out. a skips switched-off nodes
// (+0x18 bit 5), b nodes marked by 0x453540 (+0x19 bit 1), c must equal +0x18 bit 7
// 0x452e80
void CPathFind::FindNodeClosestInArea(unsigned short* out, unsigned short area, CVector pos, unsigned char type, float* best, char a, char b, unsigned char c, int) {
    if (!NodesOf(area))
        return;
    int i, end;
    if (type == 0) {
        end = Count(0x10c4, area);
        i = 0;
    } else if (type == 1) {
        i = Count(0x10c4, area);
        end = Count(0xfa4, area);
    } else
        i = end = type;
    for (; i < end; i++) {
        unsigned char* n = (unsigned char*)NodesOf(area) + i * 0x1c;
        if (a && (n[0x18] & 0x20))
            continue;
        if (b && (n[0x19] & 2))
            continue;
        if (c != n[0x18] >> 7)
            continue;
        float dy = (float)fabs((float)(*(short*)(n + 0xa) * 0.125) - pos.y);
        float dx = (float)fabs((float)(*(short*)(n + 8) * 0.125) - pos.x);
        float dz = (float)fabs((float)(*(short*)(n + 0xc) * 0.125) - pos.z);
        float s = (float)((dy + dx + dz * 3.0) * 0.3);
        if (!(*best > s))
            continue;
        float t = (float)(DistToNodeLinks((char*)n, pos) * 0.2 + s);
        if (*best > t) {
            *best = t;
            out[0] = area;
            out[1] = (unsigned short)i;
        }
    }
}

// the nearest node of the type to pos within maxDist: its own area, then rings of areas around it while
// they could be nearer (up to 4 rings), then (unless noInteriors) the interior areas 0x40..0x47
// 0x453020
CNodeAddress_456 CPathFind::FindNodeClosestToCoors(CVector pos, unsigned char type, float maxDist, bool a, bool, bool b, bool c, bool noInteriors) {
    CNodeAddress_456 r;
    unsigned short* out = &r.area;
    float best = maxDist;
    out[0] = 0xffff;
    int ax = PathAreaD_4514((pos.x - -3000.0) / 750.0);
    int ay = PathAreaD_4514((pos.y - -3000.0) / 750.0);
    float x0 = (float)(ax * 750.0 - 3000.0);
    float x1 = (float)((ax + 1) * 750.0 - 3000.0);
    float y0 = (float)(ay * 750.0 - 3000.0);
    float y1 = (float)((ay + 1) * 750.0 - 3000.0);
    float edge = x1 - pos.x;
    if (pos.x - x0 < edge)
        edge = pos.x - x0;
    if (pos.y - y0 < edge)
        edge = pos.y - y0;
    if (y1 - pos.y < edge)
        edge = y1 - pos.y;
    FindNodeClosestInArea(out, (unsigned short)(ax + ay * 8), pos, (unsigned char)type, &best, a, b, c, noInteriors);
    if (edge < best) {
        int x = ax, y = ay, xe = ax + 1, top = ay + 1;
        for (int ring = 1; ring < 5; ring++) {
            y--;
            if ((unsigned)(x - 1) < 8)
                for (int r = y; r <= top; r++)
                    if ((unsigned)r < 8)
                        FindNodeClosestInArea(out, (unsigned short)(x - 1 + r * 8), pos, (unsigned char)type, &best, a, b, c, noInteriors);
            if ((unsigned)xe < 8)
                for (int r = y; r <= top; r++)
                    if ((unsigned)r < 8)
                        FindNodeClosestInArea(out, (unsigned short)(xe + r * 8), pos, (unsigned char)type, &best, a, b, c, noInteriors);
            if ((unsigned)y < 8)
                for (int k = x; k < xe; k++)
                    if ((unsigned)k < 8)
                        FindNodeClosestInArea(out, (unsigned short)(k + y * 8), pos, (unsigned char)type, &best, a, b, c, noInteriors);
            if ((unsigned)top < 8)
                for (int k = x; k < xe; k++)
                    if ((unsigned)k < 8)
                        FindNodeClosestInArea(out, (unsigned short)(k + top * 8), pos, (unsigned char)type, &best, a, b, c, noInteriors);
            edge += 750.0f;
            if (best < edge)
                break;
            x--;
            xe++;
            top++;
        }
    }
    if (!noInteriors)
        for (unsigned short ar = 0x40; ar < 0x48; ar++)
            FindNodeClosestInArea(out, ar, pos, (unsigned char)type, &best, a, b, c, 0);
    return r;
}

// the n nearest nodes of the type into out (marking each found node so the next search skips it)
// 0x453540
void CPathFind::FindNthNodesClosestToCoors(CVector pos, unsigned char type, int n, unsigned* out, float maxDist, char a, int unused, unsigned char c, char noInteriors) {
    for (int ar = 0; ar < 0x48; ar++) {
        if (!NodesOf(ar))
            continue;
        int i = 0, end = type;
        if (type == 0)
            end = Count(0x10c4, ar);
        else if (type == 1) {
            i = Count(0x10c4, ar);
            end = Count(0xfa4, ar);
        }
        for (; i < end; i++)
            NodesOf(ar)[i * 0x1c + 0x19] &= 0xfd;
    }
    for (; n > 0; n--) {
        CNodeAddress_456 r = FindNodeClosestToCoors(pos, type, maxDist, a != 0, unused != 0, true, c != 0, noInteriors != 0);
        unsigned short addr[2] = {r.area, r.node};
        if (addr[0] == 0xffff)
            return;
        unsigned v = addr[0] | addr[1] << 16;
        NodesOf(addr[0])[addr[1] * 0x1c + 0x19] |= 2;
        *out++ = v;
    }
}

// (name from behaviour) the node of the type nearest pos by |dx| + |dy| + 3 |dz|, less 20 * (1 - cos)
// of the angle between (dirX, dirY) and the way to the node
// 0x4537e0
CNodeAddress_456 CPathFind::FindNodeClosestToCoorsFavourDirection(CVector pos, int type, float dirX, float dirY) {
    CNodeAddress_456 r;
    r.area = 0xffff;
    float len = (float)sqrt(dirX * dirX + dirY * dirY);
    if (len == 0.0f) {
        dirX = 1.0f;
    } else {
        dirX /= len;
        dirY /= len;
    }
    float best = 10000.0f;
    r.area = 0xffff;
    int start = 0, end = type;
    for (int ar = 0; ar < 0x48; ar++) {
        if (!NodesOf(ar))
            continue;
        if ((unsigned char)type == 0) {
            end = Count(0x10c4, ar);
            start = 0;
        } else if ((unsigned char)type == 1) {
            start = Count(0x10c4, ar);
            end = Count(0xfa4, ar);
        }
        for (int i = start; i < end; i++) {
            short* n = (short*)(NodesOf(ar) + i * 0x1c + 8);
            float t0 = (float)fabs(n[0] * 0.125 - pos.x);
            float t1 = (float)fabs(n[1] * 0.125 - pos.y);
            float d = (float)(t0 + t1 + (float)(fabs(n[2] * 0.125 - pos.z) * 3.0));
            if (!(d < best))
                continue;
            float dx = (float)(n[0] * 0.125 - pos.x), dy = (float)(n[1] * 0.125 - pos.y);
            float l = (float)sqrt(dx * dx + dy * dy);
            if (l == 0.0f) {
                dx = 1.0f;
            } else {
                dx /= l;
                dy /= l;
            }
            d = (float)(d - (dx * dirX + dy * dirY - 1.0) * 20.0);
            if (d < best) {
                best = d;
                r.area = (unsigned short)ar;
                r.node = (unsigned short)i;
            }
        }
    }
    return r;
}

// the node's loaded links to nodes whose +0x1a type (high nibble) is not 1 or 2
// 0x454000
int CPathFind::Func_454000(char* node) {
    char* self = (char*)this;
    int n = 0;
    int cnt = (unsigned char)node[0x18] & 0xf;
    if (cnt > 0) {
        unsigned* l = &(*(unsigned**)(self + 0xa44 + *(unsigned short*)(node + 0x12) * 4))[*(short*)(node + 0x10)];
        do {
            unsigned v = *l;
            char** tab = (char**)(self + 0x804);
            if (!tab[(unsigned short)v])
                continue;
            unsigned char t = (unsigned char)tab[(unsigned short)v][(v >> 16) * 0x1c + 0x1a] >> 4;
            if (t != 1 && t != 2)
                n++;
            l++;
        } while (--cnt != 0);
    }
    return n;
}

// the node's position (1/8 units) moved sideways by the lane offsets packed in `lanes`, scaled by its
// width (+0x16); 0 for no node
// 0x454540
CVector* CPathFind::GetNodePositionWithLane(CVector* out, unsigned addr, short lanes) {
    if ((short)addr != -1 && NodesOf(addr & 0xffff)) {
        char* n = NodesOf(addr & 0xffff) + (addr >> 16) * 0x1c;
        unsigned char w = (unsigned char)n[0x16];
        out->x = *(short*)(n + 8) * 0.125f + (int)(((lanes & 0xfu) - 7) * w) * 0.00775f;
        out->y = 0.00775f * (int)((((lanes >> 4) & 0xfu) - 7) * w) + *(short*)(n + 0xa) * 0.125f;
        out->z = *(short*)(n + 0xc) * 0.125f;
        return out;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    return out;
}

// (forced, on an extra position, or every 512 ms) the path node areas around the player (350 m), the extra
// position and AI-driven vehicles (300 m) are requested; the forced box (+0x3c6c, rect +0x3c70) gets
// priority; areas no longer needed are removed
// 0x4544d0
void CPathFind::UnloadAll() {
    void** nodes = (void**)((char*)this + 0x804);
    for (int x = 0; x < 8; ++x) {
        for (int y = 0; y < 8; ++y) {
            int area = y * 8 + x;
            if (nodes[area])
                RemoveModel(0x63a7 + area);
        }
    }
}

// 0x454630
void CPathFind::UpdateStreaming(char force) {
    if (!force && !g_9e6a6f && !((gPrevTimeInMs ^ gTimeInMs_454) & ~0x1ffu))
        return;
    memset(gPathAreaRequested_9e6a28, 0, 0x40);
    memset(gPathAreaPriority_9e69e8, 0, 0x40);
    if (FindPlayerPed_454(-1)) {
        CVector t;
        CVector* p = FindPlayerCoors_454(&t, -1);
        MarkRegionsForCoors_4514f0(p->x, p->y, p->z, 350.0f);
    }
    if (g_9e6a6f) {
        MarkRegionsForCoors_4514f0(gPathExtraPos_9ef5b0[0], gPathExtraPos_9ef5b0[1], gPathExtraPos_9ef5b0[2], 300.0f);
        g_9e6a6f = 0;
    }
    CPool_454* vp = gVehiclePool_454;
    for (int i = vp->size; i;) {
        i--;
        char* v = vp->objects + i * 0xa18;
        if (vp->flags[i] & 0x80 || !v)
            continue;
        int t = *(int*)(v + 0x594);
        if (t == 3 || t == 4 || t == 5 || t == 6 || t == 8 || v[0x4a4] != 2)
            continue;
        CVector* p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
        MarkRegionsForCoors_4514f0(p->x, p->y, p->z, 300.0f);
    }
    char* b = (char*)this;
    if (b[0x3c6c]) {
        float* r = (float*)(b + 0x3c70);
        int x0 = PathAreaD_4514((r[0] - -3000.0) / 750.0);
        int x1 = PathAreaD_4514((r[1] - -3000.0) / 750.0);
        int y0 = PathAreaD_4514((r[2] - -3000.0) / 750.0);
        int y1 = PathAreaD_4514((r[3] - -3000.0) / 750.0);
        for (int x = x0; x <= x1; x++)
            if (y0 <= y1) {
                memset(&gPathAreaPriority_9e69e8[x][y0], 1, y1 - y0 + 1);
                memset(&gPathAreaRequested_9e6a28[x][y0], 1, y1 - y0 + 1);
            }
    }
    for (int x = 0; x < 8; x++)
        for (int y = 0; y < 8; y++) {
            int id = 0x63a7 + x + y * 8;
            if (!gPathAreaRequested_9e6a28[x][y]) {
                if (NodesOf(x + y * 8))
                    RemoveModel(id);
            } else if (!NodesOf(x + y * 8))
                RequestModel_454(id, gPathAreaPriority_9e69e8[x][y] ? 4 : 8);
        }
}

extern CPathFind gPaths; // 0x9e6a90
// a vehicle node with flag 0x80 (+0x18) within radius (2D) of pos
// 0x4549a0
bool CPathFind::Func_4549a0(CVector pos, float radius) {
    char* self = (char*)this;
    for (int area = 0; area < 0x40; area++) {
        char* nodes = *(char**)(self + 0x804 + area * 4);
        if (!nodes)
            continue;
        int count = *(int*)(self + 0x10c4 + area * 4);
        for (int i = 0; i < count; i++) {
            char* n = nodes + i * 0x1c;
            if (!(n[0x18] & 0x80))
                continue;
            float sx = (float)(*(short*)(n + 8) * 0.125);
            float sy = (float)(*(short*)(n + 10) * 0.125);
            float dx = pos.x - sx;
            float dy = pos.y - sy;
            if (radius > (float)sqrt(dx * dx + dy * dy))
                return true;
        }
    }
    return false;
}

extern unsigned gForbiddenNode;            // 0x914840
extern unsigned gPathVisited_9ea710[5000]; // 0x9ea710 nodes whose distance (+0xe) to reset to 0x7ffe
// the path between the nodes of a and b (closest ones when not given or not loaded; same group +0x17):
// a bucket search (0x200 distance buckets at +4, count +0x3544) out from b's node until a's node is
// reached, then a's node and the chain back towards b into outNodes (at most maxNodes); outDist the
// distance (100000 when there is no path); checkLanes skips links without lanes that way, forbidden
// a node, anyDir allows links whose +0x18 bit 7 differs

// 0x455230
void CPathFind::DoPathSearch(int type, CVector a, unsigned aNode, CVector b, unsigned* outNodes,
                             short* outCount, int maxNodes, float* outDist, float maxDist, unsigned* bNode,
                             float maxSteps, char checkLanes, unsigned forbidden, char anyDir, char water) {
    char* self = (char*)this;
    char** nodes = (char**)(self + 0x804);
    char** buckets = (char**)(self + 4);
    int& count = this->m_totalNumNodesInPathFindHashTable;
    count = 0;
    unsigned sAddr;
    if (!bNode || (short)*bNode == -1 || !nodes[(sAddr = *bNode) & 0xffff]) {
        CNodeAddress_456 r = FindNodeClosestToCoors(b, (unsigned char)type, maxDist, false, false, false, water != 0, false);
        sAddr = *(unsigned*)&r;
    }
    if ((short)sAddr == -1) {
        *outCount = 0;
    } else {
        if ((short)aNode == -1 || !nodes[aNode & 0xffff]) {
            CNodeAddress_456 r = FindNodeClosestToCoors(a, (unsigned char)type, maxDist, false, false, false, water != 0, false);
            aNode = *(unsigned*)&r;
        }
        if ((short)aNode == -1) {
            *outCount = 0;
        } else {
            if ((short)aNode == (short)sAddr && (short)(aNode >> 16) == (short)(sAddr >> 16)) {
                *outCount = 0;
                if (outDist)
                    *outDist = 0.0f;
                return;
            }
            char* start = nodes[sAddr & 0xffff] + (sAddr >> 16) * 0x1c;
            char* target = nodes[aNode & 0xffff] + (aNode >> 16) * 0x1c;
            if (start[0x17] == target[0x17]) {
                memset(buckets, 0, 0x200 * 4);
                *(char**)start = buckets[0];
                *(char***)(start + 4) = &buckets[0];
                if (buckets[0])
                    *(char**)(buckets[0] + 4) = start;
                buckets[0] = start;
                *(short*)(start + 0xe) = 0;
                count++;
                gPathVisited_9ea710[0] = *(unsigned*)(start + 0x12);
                int nVisited = 1;
                int step = 0;
                bool found = false;
                unsigned bucket = 0;
                for (;;) {
                    for (char* n = buckets[bucket]; n; n = *(char**)n) {
                        if (n == target)
                            found = true;
                        for (int k = 0; k < (n[0x18] & 0xf); k++) {
                            unsigned short area = *(unsigned short*)(n + 0x12);
                            int li = *(short*)(n + 0x10) + k;
                            unsigned la = (*(unsigned**)(self + 0xa44 + area * 4))[li];
                            if (!nodes[la & 0xffff])
                                continue;
                            char* o = nodes[la & 0xffff] + (la >> 16) * 0x1c;
                            bool blocked = false;
                            short hi = (short)(la >> 16);
                            if (checkLanes) {
                                unsigned short navi = (*(unsigned short**)(self + 0xda4 + area * 4))[li];
                                unsigned na = navi >> 10;
                                if (nodes[na]) {
                                    char* nn = *(char**)(self + 0x924 + na * 4) + (navi & 0x3ff) * 0xe;
                                    unsigned char lanes;
                                    if (*(short*)(nn + 4) == (short)la && *(short*)(nn + 6) == hi)
                                        lanes = (unsigned char)nn[0xb] >> 3;
                                    else
                                        lanes = nn[0xb];
                                    if (!(lanes & 7))
                                        blocked = true;
                                }
                            }
                            if ((short)forbidden == (short)la && (short)(forbidden >> 16) == hi)
                                blocked = true;
                            if (((signed char)(o[0x18] ^ n[0x18]) >= 0 || anyDir) && !blocked) {
                                int d = *(unsigned char*)(*(char**)(self + 0xb64 + area * 4) + li) + *(short*)(n + 0xe);
                                if (d < *(short*)(o + 0xe)) {
                                    if (*(short*)(o + 0xe) != 0x7ffe) {
                                        **(char***)(o + 4) = *(char**)o;
                                        if (*(char**)o)
                                            *(char**)(*(char**)o + 4) = *(char**)(o + 4);
                                        count--;
                                    }
                                    if (*(short*)(o + 0xe) == 0x7ffe && nVisited < 5000)
                                        gPathVisited_9ea710[nVisited++] = *(unsigned*)(o + 0x12);
                                    char** bk = &buckets[(short)((unsigned short)d & 0x1ff)];
                                    *(char**)o = *bk;
                                    *(char***)(o + 4) = bk;
                                    if (*bk)
                                        *(char**)(*bk + 4) = o;
                                    *bk = o;
                                    *(short*)(o + 0xe) = (short)d;
                                    count++;
                                }
                            }
                        }
                        **(char***)(n + 4) = *(char**)n;
                        if (*(char**)n)
                            *(char**)(*(char**)n + 4) = *(char**)(n + 4);
                        count--;
                    }
                    step++;
                    bucket = step & 0x1ff;
                    if (!count || maxSteps < (float)step || nVisited > 0x1355)
                        break;
                    if (found) {
                        *outCount = 0;
                        if (outDist)
                            *outDist = (float)*(short*)(target + 0xe);
                        if (outNodes)
                            outNodes[(*outCount)++] = *(unsigned*)(target + 0x12);
                        char* t = target;
                        while (*outCount < maxNodes && t != start) {
                            for (int k = 0; k < (t[0x18] & 0xf); k++) {
                                unsigned short area = *(unsigned short*)(t + 0x12);
                                int li = *(short*)(t + 0x10) + k;
                                unsigned la = (*(unsigned**)(self + 0xa44 + area * 4))[li];
                                if (!nodes[la & 0xffff])
                                    continue;
                                char* o = nodes[la & 0xffff] + (la >> 16) * 0x1c;
                                if (*(short*)(t + 0xe) - *(unsigned char*)(*(char**)(self + 0xb64 + area * 4) + li) == *(short*)(o + 0xe)) {
                                    outNodes[(*outCount)++] = *(unsigned*)(o + 0x12);
                                    t = o;
                                    break;
                                }
                            }
                        }
                        for (int i = 0; i < nVisited; i++) {
                            unsigned v = gPathVisited_9ea710[i];
                            *(short*)(nodes[v & 0xffff] + 0xe + (v >> 16) * 0x1c) = 0x7ffe;
                        }
                        return;
                    }
                }
                *outCount = 0;
                for (int i = 0; i < nVisited; i++) {
                    unsigned v = gPathVisited_9ea710[i];
                    *(short*)(nodes[v & 0xffff] + 0xe + (v >> 16) * 0x1c) = 0x7ffe;
                }
                return;
            }
            *outCount = 0;
        }
    }
    if (outDist)
        *outDist = 100000.0f;
}

// the next node when wandering: the current node (or the closest one when more than max(width, 7) m away)
// and its allowed link most in line with the heading octant; dir is that link's compass octant; a dead end turns
// back to the node's first loaded link
// 0x4557c0
void CPathFind::FindNextNodeWandering(unsigned type, float x, float y, float z, unsigned* cur, unsigned* next,
                                      unsigned char heading, char* dir) {
    char* self = (char*)this;
    char** nodes = (char**)(self + 0x804);
    unsigned** links = (unsigned**)(self + 0xa44);
    unsigned orig = 0xffff;
    unsigned addr;
    if (!cur || (unsigned short)(orig = addr = *cur) == 0xffff) {
    closest:
        CVector p;
        p.x = x;
        p.y = y;
        p.z = z;
        CNodeAddress_456 r = FindNodeClosestToCoors(p, (unsigned char)type, 999999.875f, false, false, false, false, false);
        addr = *(unsigned*)&r;
    } else {
        if (!nodes[addr & 0xffff]) {
            *(short*)next = -1;
            *dir = 0;
            return;
        }
        char* n = nodes[addr & 0xffff] + (addr >> 16) * 0x1c;
        float dx = x - (float)(*(short*)(n + 8) * 0.125), dy = y - (float)(*(short*)(n + 10) * 0.125),
              dz = z - (float)(*(short*)(n + 12) * 0.125);
        float d = (float)sqrt(dz * dz + dy * dy + dx * dx);
        float w = (float)(*(unsigned char*)(n + 0x16) * 0.125);
        if (w < 7.0)
            w = 7.0f;
        if (w < d)
            goto closest;
    }
    unsigned res;
    if ((short)addr == -1 || !nodes[addr & 0xffff]) {
        *(short*)next = -1;
        res = (addr & 0xffff0000) | 0xffff;
    } else {
        char* n = nodes[addr & 0xffff] + (addr >> 16) * 0x1c;
        float angle = (float)(heading * 0.7853981852531433); // octant -> radians
        float s = sin(angle);
        float c = cos(angle);
        float best = -999999.0f;
        *(short*)next = -1;
        for (int k = 0; k < (n[0x18] & 0xf); k++) {
            unsigned la = links[*(unsigned short*)(n + 0x12)][*(short*)(n + 0x10) + k];
            if (!nodes[la & 0xffff])
                continue;
            char* o = nodes[la & 0xffff] + (la >> 16) * 0x1c;
            if (!(n[0x18] & 0x20) && (o[0x18] & 0x20))
                continue;
            if (!(n[0x19] & 4) && (o[0x19] & 4))
                continue;
            float ex = (float)(*(short*)(o + 8) * 0.125) - (float)(*(short*)(n + 8) * 0.125);
            float ey = (float)(*(short*)(o + 10) * 0.125) - (float)(*(short*)(n + 10) * 0.125);
            float len = (float)sqrt(ex * ex + ey * ey);
            ex = ex / len;
            ey = ey / len;
            float dot = ex * s + ey * c;
            if (!(best < dot))
                continue;
            *next = la;
            best = dot;
            if (ex < 0.0f) {
                if (-ex <= fabs(ey) * 2.0f) {
                    if (-ex * 2.0f < ey)
                        *dir = 0;
                    else if (2.0f * ex <= ey)
                        *dir = ey <= 0.0f ? 5 : 7;
                    else
                        *dir = 4;
                } else
                    *dir = 6;
            } else if (ex <= fabs(ey) * 2.0f) {
                if (ey <= 2.0f * ex) {
                    if (ex * -2.0f <= ey)
                        *dir = ey <= 0.0f ? 3 : 1;
                    else
                        *dir = 4;
                } else
                    *dir = 0;
            } else
                *dir = 2;
        }
        *cur = addr;
        res = addr;
        if ((short)*next != -1)
            goto dead;
    }
    *dir = 0;
    *next = res;
dead:
    if ((short)*next == (short)orig && *((short*)next + 1) == (short)(orig >> 16) && (short)orig != -1 && nodes[orig & 0xffff]) {
        char* n = nodes[orig & 0xffff] + (orig >> 16) * 0x1c;
        unsigned* l = &links[*(unsigned short*)(n + 0x12)][*(short*)(n + 0x10)];
        for (int k = 0; k < (n[0x18] & 0xf); k++, l++)
            if (nodes[*l & 0xffff]) {
                *next = *l;
                return;
            }
    }
}

// the vehicle node nearest pos and a second one of the 3 next nearest that is not linked to it
// (0xffff for none)
// 0x455dc0
void CPathFind::FindNodePairClosestToCoors(float x, float y, float z, unsigned* first, unsigned* second, char a) {
    unsigned n[4];
    *(unsigned short*)&n[0] = 0xffff;
    *(unsigned short*)&n[2] = 0xffff;
    *(unsigned short*)&n[1] = 0xffff;
    *(unsigned short*)&n[3] = 0xffff;
    CVector pos = *(CVector*)&x;
    FindNthNodesClosestToCoors(pos, 0, 4, n, 999999.875f, a, 0, 0, 1);
    if ((short)n[0] == -1) {
        *(unsigned short*)first = 0xffff;
        *(unsigned short*)second = 0xffff;
        return;
    }
    *first = n[0];
    for (int k = 1; k < 4; k++) {
        if ((short)n[k] == -1)
            continue;
        unsigned char* n0 = (unsigned char*)NodesOf(n[0] & 0xffff) + (n[0] >> 16) * 0x1c;
        int cnt = n0[0x18] & 0xf;
        short* l = (short*)(*(char**)((char*)this + 0xa44 + (n[0] & 0xffff) * 4) + *(short*)(n0 + 0x10) * 4);
        int i;
        for (i = 0; i < cnt; i++, l += 2)
            if (l[0] == (short)n[k] && l[1] == (short)(n[k] >> 16))
                break;
        if (i >= cnt) {
            *second = n[k];
            return;
        }
    }
}

// switches the node (bit 5 of +0x18: off, or with restore its original +0x19 bit 0) and returns up to two
// neighbours along a road (fewer than 3 such links) still to switch
// 0x455ef0
void CPathFind::Func_455ef0(char* node, char** next1, char** next2, int off, int restore) {
    if ((char)restore)
        node[0x18] ^= ((node[0x19] << 5) ^ node[0x18]) & 0x20;
    else
        node[0x18] ^= (((char)off << 5) ^ node[0x18]) & 0x20;
    *next1 = 0;
    if (next2)
        *next2 = 0;
    if (Func_454000(node) >= 3)
        return;
    char* self = (char*)this;
    for (int k = 0; k < (node[0x18] & 0xf); k++) {
        unsigned la = (*(unsigned**)(self + 0xa44 + *(unsigned short*)(node + 0x12) * 4))[*(short*)(node + 0x10) + k];
        char* a = *(char**)(self + 0x804 + (la & 0xffff) * 4);
        if (!a)
            continue;
        char* o = a + (la >> 16) * 0x1c;
        unsigned char t = (unsigned char)o[0x1a] >> 4;
        if (t == 1 || t == 2)
            continue;
        if ((char)restore) {
            if (!((((unsigned char)o[0x18] >> 5) ^ o[0x19]) & 1))
                continue;
        } else if ((((unsigned char)o[0x18] >> 5) & 1) == (char)off)
            continue;
        if (Func_454000(o) >= 3)
            continue;
        if (!*next1)
            *next1 = o;
        else
            *next2 = o;
    }
}

// a route (count, then up to 8 nodes) from a to b over nodes of the type
// 0x4564e0
void CPathFind::ComputeRoute(int type, CVector* a, CVector* b, unsigned* aNode, int* route) {
    unsigned n[8];
    for (int i = 0; i < 8; i++)
        *(unsigned short*)&n[i] = 0xffff;
    short cnt = 0;
    DoPathSearch(type, *a, *aNode, *b, n, &cnt, 8, 0, 999999.875f, 0, 999999.875f, 0, gForbiddenNode, 0, 0);
    route[0] = 0;
    for (int i = 0; i < cnt; i++)
        if (route[0] < 8)
            route[++route[0]] = n[i];
}

// the nodes of the area (vehicle nodes or the rest) inside the box are switched on / off (bit 5 of +0x18
// against off; with c, against bit 0 of +0x19), with the nodes 0x455ef0 links them to
// 0x4565b0
void CPathFind::SwitchNodesInBox(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int area, int c) {
    if (!NodesOf(area))
        return;
    char offv = (char)off; // off and vehicleNodes are reused below as the out slots of 0x455ef0
    int start, end;
    if (!(char)vehicleNodes) {
        start = Count(0x10c4, area);
        end = Count(0xfa4, area);
    } else {
        end = Count(0x10c4, area);
        start = 0;
    }
    if (start < end) {
        int n = end - start;
        int ofs = start * 0x1c;
        do {
            CPathNode* nd = (CPathNode*)(NodesOf(area) + ofs);
            float x = (float)(nd->field_8 * 0.125);
            if (x0 <= x && x <= x1) {
                float y = (float)(nd->field_a * 0.125);
                if (y0 <= y && y <= y1) {
                    float z = (float)(nd->field_c * 0.125);
                    if (z0 <= z && ((CPathNode*)((char*)nd))->GetPos().z <= z1 && Func_450ce0(((char*)nd))) {
                        bool same;
                        if ((char)c)
                            same = !(((((char*)nd)[0x18] >> 5) ^ ((char*)nd)[0x19]) & 1);
                        else
                            same = ((((char*)nd)[0x18] >> 5) & 1) == offv;
                        if (!same) {
                            Func_455ef0(((char*)nd), (char**)&vehicleNodes, (char**)&off, offv, c);
                            while (vehicleNodes)
                                Func_455ef0((char*)vehicleNodes, (char**)&vehicleNodes, 0, offv, c);
                            while (off)
                                Func_455ef0((char*)off, (char**)&off, 0, offv, c);
                        }
                    }
                }
            }
            ofs += 0x1c;
            n--;
        } while (n != 0);
    }
}

// reads the node area file (counts, nodes, navi nodes, links and link data), resets the per-node flag, and
// applies the stored switch boxes (+0x356c, 0x1c each, count +0x3568) to the area
// 0x456780
void CPathFind::LoadNodes(void* stream, int area) {
    RwStreamRead(stream, &Count(0xfa4, area), 4);
    RwStreamRead(stream, &Count(0x10c4, area), 4);
    RwStreamRead(stream, &Count(0x11e4, area), 4);
    RwStreamRead(stream, &Count(0x1304, area), 4);
    RwStreamRead(stream, &Count(0x1424, area), 4);
    char** nodes = (char**)((char*)this + 0x804 + area * 4);
    if (Count(0xfa4, area)) {
        *nodes = (char*)RwMalloc(Count(0xfa4, area) * 0x1c, 0);
        RwStreamRead(stream, *nodes, Count(0xfa4, area) * 0x1c);
    } else
        *nodes = (char*)RwMalloc(0x1c, 0);
    void** navi = (void**)((char*)this + 0x924 + area * 4);
    if (Count(0x1304, area)) {
        *navi = RwMalloc(Count(0x1304, area) * 0xe, 0);
        RwStreamRead(stream, *navi, Count(0x1304, area) * 0xe);
    } else
        *navi = 0;
    void** links = (void**)((char*)this + 0xa44 + area * 4);
    void** l2 = (void**)((char*)this + 0xda4 + area * 4);
    void** l3 = (void**)((char*)this + 0xb64 + area * 4);
    void** l4 = (void**)((char*)this + 0xc84 + area * 4);
    int nl = Count(0x1424, area);
    if (nl) {
        *links = RwMalloc(nl * 4 + 0x300, 0);
        *l2 = RwMalloc(Count(0x1424, area) * 2, 0);
        *l3 = RwMalloc(Count(0x1424, area) + 0xc0, 0);
        *l4 = RwMalloc(Count(0x1424, area) + 0xc0, 0);
        RwStreamRead(stream, *links, Count(0x1424, area) * 4 + 0x300);
        RwStreamRead(stream, *l2, Count(0x1424, area) * 2);
        RwStreamRead(stream, *l3, Count(0x1424, area) + 0xc0);
        RwStreamRead(stream, *l4, Count(0x1424, area) + 0xc0);
    } else {
        *links = 0;
        *l2 = 0;
        *l3 = 0;
        *l4 = 0;
    }
    for (int off = 0, i = 0; i < Count(0xfa4, area); i++, off += 0x1c) {
        unsigned char* n = (unsigned char*)NodesOf(area) + off;
        n[0x19] ^= ((n[0x18] >> 5) ^ n[0x19]) & 1;
    }

    for (int i = 0; i < this->m_nNumNodeSwitches; i++) {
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

// switches nodes in the box in all 64 areas; stored boxes inside it are dropped (sic: only the next
// record moves down, the original's copy loop does not advance), and unless c the box is stored (64 max)
// for areas loaded later (0x456780)
// 0x456a60
void CPathFind::SwitchRoadsInArea(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int c) {
    for (int a = 0; a < 0x40; a++)
        SwitchNodesInBox(x0, x1, y0, y1, z0, z1, off, vehicleNodes, a, c);
    int& n = this->m_nNumNodeSwitches;
    float (*r)[7] = (float (*)[7])((char*)this + 0x356c);
    for (int i = 0; i < n; i++)
        if (x0 <= r[i][0] && y0 <= r[i][2] && z0 <= r[i][4] && r[i][1] <= x1 && r[i][3] <= y1 && r[i][5] <= z1) {
            for (int k = i; k < n - 1; k++)
                memcpy(r[i], r[i + 1], 0x1c); // sic
            n--;
            i--;
        }
    if ((char)c || n >= 0x40)
        return;
    r[n][0] = x0;
    r[n][1] = x1;
    r[n][2] = y0;
    r[n][3] = y1;
    r[n][4] = z0;
    r[n][5] = z1;
    ((char*)r[n])[0x18] = (char)off;
    ((char*)r[n])[0x19] = (char)vehicleNodes;
    n++;
}

// 0x456ce0
void CUnk_4437ab::Func_456ce0(float a0, float a1, float a2, float a3, float a4, float a5, int a6, int a7) { Func_456a60(a0, a1, a2, a3, a4, a5, a6, 0, a7); }

// 0x456da0
void UnlinkPathRecord(char* node) {
    char* previous = *(char**)(node + 0xc);
    *(char**)(previous + 8) = *(char**)(node + 8);
    char* next = *(char**)(node + 8);
    if (next)
        *(char**)(next + 0xc) = *(char**)(node + 0xc);
}

// 0x458120
unsigned short CUnk_4437ab::Func_458120(unsigned short a0) {
    field_2e |= a0;
    return a0;
}

// 0x458130
void CUnk_4437ab::Func_458130(unsigned short flags) { field_2e &= ~flags; }

// 0x458140
float CUnk_4437ab::Func_458140() { return field_18; }

// 0x458150
void CUnk_4437ab::Func_458150(float a0) { field_1c = a0; }

// 0x458420
void CUnk_44a000_3::Func_458420(int a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    if (a1) {
        field_14[a0].field_0 = a1;
        field_14[a0].field_4 = a2;
        field_14[a0].field_8 = a3;
        field_14[a0].field_c = a4;
        field_14[a0].field_10 = a5;
        field_14[a0].field_14 = a6;
        field_14[a0].field_20 = 5;
    } else {
        field_14[a0].field_20 = 3;
    }
}

// 0x458470
void CUnk_44a000_3::Func_458470(int a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    if (a1) {
        field_14[a0].field_0 = a1;
        field_14[a0].field_4 = a2;
        field_14[a0].field_8 = a3;
        field_14[a0].field_c = a4;
        field_14[a0].field_10 = a5;
        field_14[a0].field_14 = a6;
        field_14[a0].field_20 = 4;
    } else {
        field_14[a0].field_20 = 3;
    }
}

// 0x4584c0
bool CUnk_44a000::Func_4584c0(int a0) {
    if (!g_9ef5ed) {
        if (field_34[a0].field_0 != 6 && field_34[a0].field_0 != 7 && field_34[a0].field_0 != 8) {
            return false;
        }
        return true;
    }
    return false;
}

// 0x458500
char CUnk_4437ab::Func_458500(int a0) { return g_9ef5f0 == a0 * 52 + (intptr_t)this + 8; }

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

// a pickup's position (shorts at +0x10, 1/8 units)
// 0x458d10
void CUnk_44a000::Func_458d10(float a0, float a1, float a2) {
    field_10 = (int)(a0 * 8.0);
    field_12 = (int)(a1 * 8.0);
    field_14 = (int)(8.0 * a2);
}

// 0x458d50
CVector* CPickupPos::GetPosn(CVector* out) {
    short* p = (short*)((char*)this + 0x10);
    out->x = p[0] * 0.125;
    out->y = p[1] * 0.125;
    out->z = p[2] * 0.125;
    return out;
}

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
extern float g_914810;            // 0x914810
// 0x899380 target: ??__Eg_9e3abc@@YAXXZ
float g_9e3abc = g_914810 * 10.0; // 0x9e3abc
extern float g_914824;            // 0x914824
// 0x8993d0 target: ??__Eg_9e64f4@@YAXXZ
float g_9e64f4 = g_914824 * 10.0; // 0x9e64f4
extern float g_914838;            // 0x914838
// 0x8993f0 target: ??__Eg_9e6a8c@@YAXXZ
float g_9e6a8c = g_914838 * 10.0; // 0x9e6a8c
extern float g_914850;            // 0x914850
// 0x899490 target: ??__Eg_9ef5e0@@YAXXZ
float g_9ef5e0 = g_914850 * 10.0; // 0x9ef5e0

// static initializers: arrays whose element ctor (inline) sets a short to -1
// 0x899410 target: ??__Eg_9ea710@@YAXXZ
SUnk_9ea710 g_9ea710[5000]; // 0x9ea710
// 0x899430 target: ??__Eg_9ef530@@YAXXZ
SUnk_9ea710 g_9ef530[32]; // 0x9ef530
// 0x899450 target: ??__EgS_9ef5bc@@YAXXZ
SUnk_9ea710 gS_9ef5bc[8]; // 0x9ef5bc

// 0x4582d0
CStatic_4582c0::~CStatic_4582c0() {}

extern double gDraft_8a1ed8; // 0x8a1ed8

class CBulkView_44a000 {
public:
    void Func_4508c0(float param_2);
    void Func_454f70(short* param_2, int param_3, short param_4);
    void Func_4512c0(float param_2, float param_3, float param_4, float param_5, char param_6);
    void Func_451aa0(unsigned int param_2, unsigned int param_3);
};

// 0x4508c0
void CBulkView_44a000::Func_4508c0(float param_2) {
    float* param_1 = (float*)this;
    *param_1 = param_2 * *param_1;
    param_1[1] = param_2 * param_1[1];
    return;
}

// 0x4512c0
void CBulkView_44a000::Func_4512c0(float param_2, float param_3, float param_4, float param_5, char param_6) {
    int param_1 = (intptr_t)this;
    float fVar1;
    float fVar2;
    int iVar3;
    int* piVar4;
    int iVar5;
    int iVar6;
    int local_8;

    fVar2 = (float)0.125;
    piVar4 = (int*)(param_1 + 0x1304);
    local_8 = 0x40;
    do {
        if ((piVar4[-0x2c0] != 0) && (iVar5 = 0, 0 < *piVar4)) {
            iVar6 = 0;
            do {
                iVar3 = piVar4[-0x278] + iVar6;
                fVar1 = (float)(int)*(short*)(piVar4[-0x278] + iVar6) * fVar2;
                if ((((param_2 < fVar1) && (fVar1 < param_3)) &&
                     (fVar1 = (float)(int)*(short*)(iVar3 + 2) * fVar2, param_4 < fVar1)) &&
                    (fVar1 < param_5)) {
                    *(unsigned char*)(iVar3 + 0xc) =
                        *(unsigned char*)(iVar3 + 0xc) ^ (param_6 * '\x04' ^ *(unsigned char*)(iVar3 + 0xc)) & 4;
                }
                iVar5 = iVar5 + 1;
                iVar6 = iVar6 + 0xe;
            } while (iVar5 < *piVar4);
        }
        piVar4 = piVar4 + 1;
        local_8 = local_8 + -1;
    } while (local_8 != 0);
    return;
}

// 0x451aa0
void CBulkView_44a000::Func_451aa0(unsigned int param_2, unsigned int param_3) {
    int param_1 = (intptr_t)this;
    int iVar1;
    unsigned char bVar2;
    short sVar3;
    unsigned int uVar4;
    int iVar5;
    int* piVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    short* psVar10;
    int local_10;
    int local_c;

    uVar4 = param_2 & 0xffff;
    iVar8 = *(int*)(param_1 + 0x1424 + uVar4 * 4);
    iVar1 = *(int*)(param_1 + 0x804 + uVar4 * 4) + (param_2 >> 0x10) * 0x1c;
    iVar9 = (int)*(short*)(iVar1 + 0x10);
    iVar7 = iVar9;
    if (iVar9 < iVar8) {
        psVar10 = (short*)(*(int*)(param_1 + 0xa44 + uVar4 * 4) + iVar8 * 4);
        iVar7 = 0;
        sVar3 = *psVar10;
        while (sVar3 != -1) {
            psVar10 = psVar10 + 0x18;
            iVar7 = iVar7 + 1;
            sVar3 = *psVar10;
        }
        iVar7 = *(int*)(param_1 + 0x1424 + uVar4 * 4) + iVar7 * 0xc;
        iVar8 = 0;
        if ((*(unsigned char*)(iVar1 + 0x18) & 0xf) != 0) {
            local_10 = iVar7 * 4;
            local_c = iVar9 * 4;
            do {
                iVar5 = *(int*)(param_1 + 0xa44 + uVar4 * 4);
                *(unsigned int*)(local_10 + iVar5) = *(unsigned int*)(local_c + iVar5);
                iVar5 = *(int*)(param_1 + 0xb64 + uVar4 * 4) + iVar8;
                *(unsigned char*)(iVar5 + iVar7) = *(unsigned char*)(iVar5 + iVar9);
                iVar5 = *(int*)(param_1 + 0xc84 + uVar4 * 4) + iVar8;
                *(unsigned char*)(iVar5 + iVar7) = *(unsigned char*)(iVar5 + iVar9);
                local_c = local_c + 4;
                local_10 = local_10 + 4;
                iVar8 = iVar8 + 1;
            } while (iVar8 < (int)(*(unsigned char*)(iVar1 + 0x18) & 0xf));
        }
        if (uVar4 < 0x40) {
            iVar8 = 0;
            piVar6 = (int*)(uVar4 * 0x40 + 0x1544 + param_1);
            do {
                if (*piVar6 < 0) {
                    iVar8 = iVar8 + uVar4 * 0x10;
                    *(int*)(param_1 + 0x1544 + iVar8 * 4) = (int)*(short*)(iVar1 + 0x10);
                    *(int*)(param_1 + 0x2544 + iVar8 * 4) = iVar7;
                    break;
                }
                iVar8 = iVar8 + 1;
                piVar6 = piVar6 + 1;
            } while (iVar8 < 0x10);
        }
    }
    *(unsigned int*)(*(int*)(param_1 + 0xa44 + uVar4 * 4) + ((*(unsigned char*)(iVar1 + 0x18) & 0xf) + iVar7) * 4) = param_3;
    *(unsigned char*)((*(unsigned char*)(iVar1 + 0x18) & 0xf) + *(int*)(param_1 + 0xb64 + uVar4 * 4) + iVar7) =
        5;
    *(unsigned char*)((*(unsigned char*)(iVar1 + 0x18) & 0xf) + *(int*)(param_1 + 0xc84 + uVar4 * 4) + iVar7) =
        0;
    bVar2 = *(unsigned char*)(iVar1 + 0x18);
    *(short*)(iVar1 + 0x10) = (short)iVar7;
    *(unsigned char*)(iVar1 + 0x18) = (bVar2 + 1 ^ bVar2) & 0xf ^ bVar2;
    return;
}

// 0x454f70
void CBulkView_44a000::Func_454f70(short* param_2, int param_3, short param_4) {
    int param_1 = (intptr_t)this;
    int* piVar1;
    int iVar2;

    *param_2 = -1;
    iVar2 = 0;
    piVar1 = (int*)(param_1 + 0x3548);
    do {
        if (*piVar1 == param_3) {
            param_2[1] = param_4;
            *param_2 = (short)iVar2 + 0x40;
            return;
        }
        iVar2 = iVar2 + 1;
        piVar1 = piVar1 + 1;
    } while (iVar2 < 8);
    *param_2 = 0xffff;
    return;
}

// 0x456dc0
void Func_456dc0(int param_1, short param_2, int param_3) {
    int iVar1;

    iVar1 = param_3 + param_2 * 0x10;
    *(unsigned int*)(param_1 + 8) = *(unsigned int*)(param_3 + 8 + param_2 * 0x10);
    *(int*)(param_1 + 0xc) = iVar1;
    if (*(int*)(iVar1 + 8) != 0) {
        *(int*)(*(int*)(iVar1 + 8) + 0xc) = param_1;
    }
    *(int*)(iVar1 + 8) = param_1;
    *(short*)(param_1 + 4) = param_2;
    return;
}

struct Node_456e00 {
    char kind; // +0
    char pad1[3];
    short index; // +4
    short pad6;
    Node_456e00* next; // +8
    Node_456e00* prev; // +0xc
};
// 0x456e00
// target: ?Func_456e00@@YAXPAUNode_456e00@@FH@Z
void Func_456e00(Node_456e00* n, short idx, int table) {
    if (n->kind != 0) return;
    short cur = n->index;
    if (idx < cur) {
        if (cur != 0x7fff) {
            n->prev->next = n->next;
            if (n->next) n->next->prev = n->prev;
        }
        Node_456e00* h = (Node_456e00*)((char*)(table + idx * 16));
        n->next = h->next;
        n->prev = h;
        if (h->next != 0) h->next->prev = n;
        h->next = n;
        n->index = idx;
    }
}

extern unsigned char gIndexedDraft_9e3b0e; // 0x9e3b0e
extern unsigned int gIndexedDraft_9e74d4;  // 0x9e74d4

class CBulkIndexedView_44a000 {
public:
    bool Func_450bf0(int param_2, int param_3);
};

struct Bit2_44ad00 {
    unsigned char lo : 2;
    unsigned char b2 : 1;
};

// 0x44ad00
unsigned char Func_44ad00(short param_1) {
    unsigned char r = ((Bit2_44ad00*)&(&gIndexedDraft_9e3b0e)[param_1 * 0xd8])->b2;
    ((Bit2_44ad00*)&(&gIndexedDraft_9e3b0e)[param_1 * 0xd8])->b2 = 0;
    return r;
}

// 0x450bf0
bool CBulkIndexedView_44a000::Func_450bf0(int param_2, int param_3) {
    int param_1 = (intptr_t)this;
    int iVar1;
    unsigned int uVar2;
    int iVar3;
    unsigned int* puVar4;
    int local_8;
    int n;

    do {
        iVar3 = 0;
        local_8 = 0;
        n = *(unsigned char*)(param_2 + 0x18) & 0xf;
        if (iVar3 < n) {
            puVar4 = (unsigned int*)(*(int*)((char*)&gIndexedDraft_9e74d4 + (unsigned int)*(unsigned short*)(param_2 + 0x12) * 4) +
                                     *(short*)(param_2 + 0x10) * 4);
            do {
                uVar2 = *puVar4 & 0xffff;
                if ((((*(int*)(param_1 + 0x804 + uVar2 * 4) != 0) &&
                      (iVar1 = *(int*)(param_1 + 0x804 + uVar2 * 4) + (*puVar4 >> 0x10) * 0x1c, iVar1 != 0)) &&
                     (iVar1 != param_3)) &&
                    (*(unsigned char*)(iVar1 + 0x1a) >> 4 == 0 || (10 < *(unsigned char*)(iVar1 + 0x1a) >> 4))) {
                    if (local_8 != 0) {
                        return false;
                    }
                    local_8 = iVar1;
                }
                puVar4 = puVar4 + 1;
                iVar3++;
            } while (iVar3 < n);
        }
        if (local_8 == 0) {
            return true;
        }
        param_3 = param_2;
        param_2 = local_8;
    } while (true);
}

class CTypedBulkCall_451aa0 {
public:
    void Call(unsigned int, unsigned int); // 0x451aa0
};
class CTypedBulkCall_600740 {
public:
    void Call(int); // 0x600740
};
extern float gTypedDraft_8a1e20;           // 0x8a1e20
extern float gTypedDraft_8a2478;           // 0x8a2478
unsigned short* TypedBulkCall_550530(int); // 0x550530

class CTypedBulkView_44a000 {
public:
    void Func_454f40(unsigned int param_2, unsigned int param_3);
};

// 0x454f40
void CTypedBulkView_44a000::Func_454f40(unsigned int param_2, unsigned int param_3) {
    CTypedBulkCall_451aa0* self = (CTypedBulkCall_451aa0*)this;
    self->Call((unsigned int)(param_2), (unsigned int)(param_3));
    self->Call((unsigned int)(param_3), (unsigned int)(param_2));
    return;
}

// 0x458260
void Func_458260(int param_1, int param_2) {
    unsigned short* puVar3;

    *(float*)(param_1 + 0x1c) = -1e+03f;
    *(unsigned short*)(param_1 + 0x2e) = *(unsigned short*)(param_1 + 0x2e) | 4;
    puVar3 = TypedBulkCall_550530((int)(0));
    puVar3[0x87] = puVar3[0x87] & 0xffbf;
    if (0.5f > *(float*)(param_1 + 0x18)) {
        *(unsigned int*)(param_2 + 0x46c) = *(unsigned int*)(param_2 + 0x46c) | 0x4000;
    }
    if (*(int*)(param_2 + 0x530) == 0x13) {
        ((CTypedBulkCall_600740*)(param_2))->Call((int)(1));
    }
    return;
}

// 0x450ad0
void CPathFind::Func_450ad0(unsigned int* param_2, unsigned short param_3) {
    int param_1 = (intptr_t)this;
    int* piVar1;
    short idx = (short)(param_3 & 0x1ff);

    piVar1 = (int*)(param_1 + 4 + idx * 4);
    *param_2 = *(unsigned int*)(param_1 + 4 + idx * 4);
    param_2[1] = (uintptr_t)piVar1;
    if (*piVar1 != 0) {
        *(unsigned int**)(*piVar1 + 4) = param_2;
    }
    *piVar1 = (intptr_t)param_2;
    *(unsigned short*)((intptr_t)param_2 + 0xe) = param_3;
    this->m_totalNumNodesInPathFindHashTable = this->m_totalNumNodesInPathFindHashTable + 1;
    return;
}

extern float gGlobalDraft_8a1e20;                                             // 0x8a1e20
extern float gGlobalDraft_8a251c;                                             // 0x8a251c
extern unsigned char gGlobalDraft_9e6a88;                                     // 0x9e6a88
extern unsigned char gGlobalDraft_9ef5ec;                                     // 0x9ef5ec
extern unsigned char gGlobalDraft_9ef5ed;                                     // 0x9ef5ed
extern unsigned int gGlobalDraft_9e6518;                                      // 0x9e6518
extern unsigned int gGlobalDraft_9e651c;                                      // 0x9e651c
extern unsigned int gGlobalDraft_9e69e0;                                      // 0x9e69e0
extern unsigned int gGlobalDraft_9e69e4;                                      // 0x9e69e4
extern unsigned int gGlobalDraft_9ef5e8;                                      // 0x9ef5e8
extern unsigned int gGlobalDraft_9ef5f0;                                      // 0x9ef5f0
extern unsigned int gGlobalDraft_9ef5f4;                                      // 0x9ef5f4
extern unsigned int gGlobalDraft_c0fd74;                                      // 0xc0fd74
int* GlobalBulkCall_4de870(int, int, int, float);                             // 0x4de870
void GlobalBulkCall_6ccaa0(unsigned int, unsigned int, unsigned short, char); // 0x6ccaa0

// 0x451930
void CPathFind::Func_451930(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;

    gGlobalDraft_9e69e4 = param_2;
    gGlobalDraft_9e6a88 = 1;
    gGlobalDraft_9e651c = 0;
    gGlobalDraft_9e6518 = 0;
    gGlobalDraft_9e69e0 = 0;
    iVar1 = this->m_interiorIDs[0];
    while (iVar1 != -1) {
        gGlobalDraft_9e69e0 = gGlobalDraft_9e69e0 + 1;
        iVar1 = *(int*)(param_1 + 0x3548 + gGlobalDraft_9e69e0 * 4);
    }
    return;
}

// 0x458160
void Func_458160(int param_1, int param_2) {
    unsigned int* puVar4;
    int iVar3;
    unsigned int uVar5;

    iVar3 = param_2;
    uVar5 = 0;
    puVar4 = (unsigned int*)(param_2 + 0xc);
    param_2 = 6;
    do {
        if (*puVar4 != 0) {
            GlobalBulkCall_6ccaa0((unsigned int)(*puVar4), (unsigned int)(3000), (unsigned short)(0), (char)('\x01'));
            uVar5 = uVar5 + 3000;
        }
        puVar4 = puVar4 + 1;
        param_2 = param_2 + -1;
    } while (param_2 != 0);
    if (*(int*)(iVar3 + 0x2c) == 4) {
        gGlobalDraft_9ef5f4 = (uVar5 & 0xffff) + gGlobalDraft_c0fd74;
        gGlobalDraft_9ef5ed = 1;
        gGlobalDraft_9ef5f0 = iVar3;
        gGlobalDraft_9ef5ec = 0;
        *(unsigned int*)(iVar3 + 0x2c) = 7;
    } else {
        gGlobalDraft_9ef5f4 = (uVar5 & 0xffff) + gGlobalDraft_c0fd74;
        gGlobalDraft_9ef5ed = 1;
        gGlobalDraft_9ef5f0 = iVar3;
        gGlobalDraft_9ef5ec = 0;
        *(unsigned int*)(iVar3 + 0x2c) = 8;
        *(int*)(iVar3 + 0x24) = gGlobalDraft_c0fd74;
    }
    iVar3 = gGlobalDraft_9ef5e8;
    *(unsigned int*)(gGlobalDraft_9ef5e8 + 0x534) = 1;
    GlobalBulkCall_4de870((int)(*(int*)(iVar3 + 0x18)), (int)(*(int*)(iVar3 + 0x4d4)), (int)(3), (float)(gGlobalDraft_8a251c));
    if (gGlobalDraft_8a1e20 < *(float*)(param_1 + 0x18)) {
        if (gGlobalDraft_9ef5e8 != 0) {
            GlobalBulkCall_4de870((int)(*(int*)(gGlobalDraft_9ef5e8 + 0x18)), (int)(0), (int)(0x93), (float)(gGlobalDraft_8a251c));
        }
        gGlobalDraft_9ef5e8 = 0;
        return;
    }
    gGlobalDraft_9ef5e8 = 0;
    return;
}

#include <string.h>

class CMathBulkView_44a000 {
public:
    void Func_450670(unsigned int param_2, unsigned int param_3, char* param_4, unsigned short param_5);
};

// 0x450670
void CMathBulkView_44a000::Func_450670(unsigned int param_2, unsigned int param_3, char* param_4, unsigned short param_5) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;

    puVar1 = (unsigned int*)(param_1 + 0x40 + (unsigned int)param_5 * 0x44);
    if (*(int*)(param_1 + 0x40 + (unsigned int)param_5 * 0x44) == 0) {
        *puVar1 = param_2;
        puVar1[1] = param_3;
        if (param_4 != (char*)0x0) {
            strncpy((char*)((char*)(puVar1 + 2)), (const char*)(param_4), (size_t)(10));
        } else {
            *(unsigned char*)(puVar1 + 2) = 0;
        }
        *(unsigned short*)((intptr_t)puVar1 + 0x12) = 2;
        *(unsigned char*)((intptr_t)puVar1 + 0x3f) = 1;
    }
    return;
}

class CNextBulkCall_6f55a0 {
public:
    void Call(int); // 0x6f55a0
};
class CNextBulkCall_6f55c0 {
public:
    int Call(); // 0x6f55c0
};
extern float gNextDraft_8a2450; // 0x8a2450

// 0x44b770
void Func_44b770(int param_1) {
    void* pvVar1;
    float fVar2;
    unsigned int uVar3;
    int iVar4;

    *(float*)(param_1 + 0x8e4) = 0.0f;
    fVar2 = 3e+02f;
    if (*(float*)(param_1 + 0x4c0) > 3e+02f) {
        fVar2 = *(float*)(param_1 + 0x4c0);
    }
    pvVar1 = (void*)(param_1 + 0x5a0);
    *(float*)(param_1 + 0x4c0) = fVar2;
    uVar3 = ((CNextBulkCall_6f55c0*)(pvVar1))->Call();
    if (uVar3 < 0x113) {
        ((CNextBulkCall_6f55a0*)(pvVar1))->Call((int)(0x113));
        return;
    }
    iVar4 = ((CNextBulkCall_6f55c0*)(pvVar1))->Call();
    ((CNextBulkCall_6f55a0*)(pvVar1))->Call((int)(iVar4));
    return;
}

extern char gLayoutDraft_9e3b0d;            // 0x9e3b0d
extern unsigned char gLayoutAddress_9e653d; // 0x9e653d
extern unsigned int gLayoutDraft_9e3aac;    // 0x9e3aac
extern unsigned int gLayoutDraft_9e3ab0;    // 0x9e3ab0

// 0x44d000
void Func_44d000() {
    unsigned char* p = (unsigned char*)&gLayoutDraft_9e3b0d;
    do {
        if (p[-1] != 0) {
            switch (p[-1]) {
                case 2:
                case 3:
                case 4:
                case 5:
                case 13:
                    if ((*p == 0) || ((unsigned char)(*p - 2U) <= 1)) {
                        *p = 3;
                    }
                    break;
                case 1:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 14:
                case 15:
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                case 23:
                case 24:
                case 25:
                case 26:
                case 27:
                case 28:
                case 29:
                case 30:
                case 31:
                case 32:
                case 33:
                case 34:
                case 35:
                case 36:
                case 37:
                case 38:
                case 39:
                case 40:
                case 41:
                case 42:
                case 43:
                case 44:
                case 45:
                    if ((unsigned char)(*p - 1U) <= 2) {
                        *p = 2;
                    }
            }
        }
        p += 0xd8;
    } while ((intptr_t)p < (intptr_t)&gLayoutAddress_9e653d);
    gLayoutDraft_9e3aac = 0;
    gLayoutDraft_9e3ab0 = 0;
}

class CBranchBulkCall_5b3380 {
public:
    void Call(); // 0x5b3380
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern double gBranchDraft_8a1ed8;        // 0x8a1ed8
extern double gBranchDraft_8a1fa8;        // 0x8a1fa8
extern double gBranchDraft_8a2b68;        // 0x8a2b68
extern unsigned char gBranchDraft_9e3b0d; // 0x9e3b0d
extern unsigned int gBranchDraft_9e3b00;  // 0x9e3b00
extern unsigned int gBranchDraft_9ef5dc;  // 0x9ef5dc

class CBranchBulkView_44a000 {
public:
    long double Func_453e30(unsigned int param_2);
    unsigned int* Func_455060(unsigned int* param_2, float param_3, float param_4, float param_5, float param_6, float param_7, float param_8);
};

struct CRefHolder_44a000 {
    void RegisterReference(char** ref); // 0x568e60
};

// 0x44ab30
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_44ab30(short param_1, int param_2) {
    int iVar1;

    if (param_2 == 0) {
        (&gBranchDraft_9e3b00)[param_1 * 0x36] = param_2;
        return;
    }
    iVar1 = param_1 * 0xd8;
    (&gBranchDraft_9e3b00)[param_1 * 0x36] = param_2;
    ((CRefHolder_44a000*)param_2)->RegisterReference((char**)&(&gBranchDraft_9e3b00)[param_1 * 0x36]);
    if ((&gBranchDraft_9e3b0d)[iVar1] == '\x05') {
        (&gBranchDraft_9e3b0d)[iVar1] = 0;
    }
    return;
}

// 0x453e30
// Partial reconstruction. Unwritten call paths stop at their original addresses.
long double CBranchBulkView_44a000::Func_453e30(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    unsigned char bVar3;
    float fVar4;
    unsigned int uVar5;
    unsigned int uVar6;
    unsigned int uVar7;
    int iVar8;
    unsigned short* puVar9;
    long double fVar10;
    float local_1c;
    float local_18;
    unsigned int local_14;
    int local_10;
    int local_c;
    int local_8;

    uVar6 = param_2 & 0xffff;
    if (*(int*)(param_1 + 0x804 + uVar6 * 4) == 0) {
        return (long double)0;
    }
    local_8 = *(int*)(param_1 + 0x804 + uVar6 * 4) + (param_2 >> 0x10) * 0x1c;
    if ((*(unsigned char*)(local_8 + 0x18) & 0xf) != 0) {
        iVar8 = (*(unsigned char*)(local_8 + 0x18) & 0xf) - 1;
        local_c = 0;
        if (0 < iVar8) {
            puVar9 = (unsigned short*)(*(int*)(param_1 + 0xda4 + uVar6 * 4) + *(short*)(local_8 + 0x10) * 2);
            do {
                uVar7 = (unsigned int)(*puVar9 >> 10);
                if (*(int*)(param_1 + 0x804 + uVar7 * 4) != 0) {
                    uVar5 = *puVar9 & 0x3ff;
                    iVar2 = *(int*)(param_1 + 0x924 + uVar7 * 4);
                    iVar1 = iVar2 + uVar5 * 0xe;
                    if ((*(short*)(iVar2 + 4 + uVar5 * 0xe) == (short)param_2) &&
                        (*(short*)(iVar1 + 6) == (*(unsigned short*)((char*)&param_2 + 2)))) {
                        bVar3 = *(unsigned char*)(iVar1 + 0xb) & 0x38;
                    } else {
                        bVar3 = *(unsigned char*)(iVar1 + 0xb) & 7;
                    }
                    if (bVar3 != 0) break;
                }
                local_c = local_c + 1;
                puVar9 = puVar9 + 1;
            } while (local_c < iVar8);
        }
        uVar6 = *(unsigned int*)(*(int*)(param_1 + 0xa44 + uVar6 * 4) +
                                 (*(short*)(local_8 + 0x10) + local_c) * 4);
        iVar8 = *(int*)(param_1 + 0x804 + (uVar6 & 0xffff) * 4);
        if (iVar8 != 0) {
            iVar8 = iVar8 + (uVar6 >> 0x10) * 0x1c;
            fVar4 = (float)gBranchDraft_8a1ed8;
            local_10 = (int)*(short*)(iVar8 + 0xc);
            local_1c = (float)(int)*(short*)(iVar8 + 8) * fVar4 -
                       (float)(int)*(short*)(local_8 + 8) * fVar4;
            local_18 = (float)(int)*(short*)(iVar8 + 10) * fVar4 -
                       (float)(int)*(short*)(local_8 + 10) * fVar4;
            local_14 = 0;
            ((CBranchBulkCall_5b3380*)(&local_1c))->Call();
            fVar10 = (long double)(gta_missing_at(0x453fd4, "unwritten call in bulk reconstruction"), (double)0);
            return (long double)(((float)fVar10 * (float)gBranchDraft_8a2b68) / (float)gBranchDraft_8a1fa8);
        }
    }
    return (long double)0;
}

// 0x455060
// Partial reconstruction. Unwritten call paths stop at their original addresses.
unsigned int* CBranchBulkView_44a000::Func_455060(unsigned int* param_2, float param_3, float param_4, float param_5, float param_6, float param_7, float param_8) {
    int param_1 = (intptr_t)this;
    float fVar1;
    float fVar2;
    bool bVar3;
    unsigned int* puVar4;
    int iVar5;
    int iVar6;
    int iVar7;
    unsigned char local_48[12];
    unsigned char local_3c[12];
    unsigned int local_30;
    unsigned int local_2c;
    unsigned int local_28;
    unsigned int local_24;
    unsigned int local_20;
    unsigned int local_1c;
    float local_18;
    int local_14;
    int* local_10;
    int local_c;
    char local_5;

    fVar2 = (float)gBranchDraft_8a1ed8;
    iVar5 = 0;
    bVar3 = false;
    local_10 = (int*)(param_1 + 0x804);
    local_c = 0;
    local_5 = '\0';
    local_14 = 0x40;
    do {
        iVar6 = *local_10;
        if ((iVar6 != 0) && (iVar7 = local_10[0x230], 0 < iVar7)) {
            do {
                fVar1 = (float)(int)*(short*)(iVar6 + 8) * fVar2;
                if (((param_3 < fVar1) &&
                     (((fVar1 < param_4 &&
                        (fVar1 = (float)(int)*(short*)(iVar6 + 10) * fVar2, param_5 < fVar1)) &&
                       (fVar1 < param_6)))) &&
                    (((local_18 = (float)(int)*(short*)(iVar6 + 0xc) * fVar2, param_7 < local_18 &&
                                                                                  (local_18 < param_8)) &&
                      ((*(unsigned char*)(iVar6 + 0x1a) & 0xf0) == 0x20)))) {
                    if (iVar5 == 0) {
                        puVar4 = (unsigned int*)(gta_missing_at(0x455179, "unwritten call in bulk reconstruction"), (unsigned int*)0);
                        fVar2 = (float)gBranchDraft_8a1ed8;
                        local_2c = puVar4[1];
                        local_30 = *puVar4;
                        local_28 = puVar4[2];
                        bVar3 = true;
                        iVar5 = local_c;
                    }
                    if (iVar5 == gBranchDraft_9ef5dc) {
                        puVar4 = (unsigned int*)(gta_missing_at(0x455179, "unwritten call in bulk reconstruction"), (unsigned int*)0);
                        fVar2 = (float)gBranchDraft_8a1ed8;
                        local_24 = *puVar4;
                        local_20 = puVar4[1];
                        local_1c = puVar4[2];
                        local_5 = '\x01';
                        iVar5 = local_c;
                    }
                    iVar5 = iVar5 + 1;
                    local_c = iVar5;
                }
                iVar6 = iVar6 + 0x1c;
                iVar7 = iVar7 + -1;
            } while (iVar7 != 0);
        }
        local_10 = local_10 + 1;
        local_14 = local_14 + -1;
    } while (local_14 != 0);
    gBranchDraft_9ef5dc = gBranchDraft_9ef5dc + 1;
    if (iVar5 <= gBranchDraft_9ef5dc) {
        gBranchDraft_9ef5dc = 0;
    }
    if (bVar3) {
        if (local_5 == '\0') {
            *param_2 = local_30;
            param_2[1] = local_2c;
            param_2[2] = local_28;
            return param_2;
        }
        *param_2 = local_24;
        param_2[1] = local_20;
        param_2[2] = local_1c;
        return param_2;
    }
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
    return param_2;
}

extern unsigned char gCastDraft_9ef5ec;  // 0x9ef5ec
extern unsigned char gCastDraft_9ef5ed;  // 0x9ef5ed
extern unsigned int gCastDraft_9ef5e8;   // 0x9ef5e8
extern unsigned int gCastDraft_9ef5f0;   // 0x9ef5f0
extern unsigned int gCastDraft_c018b0;   // 0xc018b0
extern unsigned short gCastDraft_93fde8; // 0x93fde8

class CCastBulkView_44a000 {
public:
    void Func_458560();
};

// 0x458560
void CCastBulkView_44a000::Func_458560() {
    int* param_1 = (int*)this;
    int iVar1;
    int* piVar2;
    int iVar3;
    int iVar4;
    int* piVar5;
    int iVar6;

    *param_1 = 0;
    piVar2 = reinterpret_cast<int*>(gCastDraft_c018b0);
    param_1[1] = 0;
    iVar6 = piVar2[2];
    gCastDraft_9ef5ed = 0;
    gCastDraft_9ef5f0 = 0;
    gCastDraft_9ef5ec = 0;
    gCastDraft_9ef5e8 = 0;
    if (iVar6 != 0) {
        iVar3 = iVar6 * 0x38;
        do {
            iVar6 = iVar6 + -1;
            iVar3 = iVar3 + -0x38;
            if ((((*(unsigned char*)(iVar6 + piVar2[1]) & 0x80) == 0) && (iVar4 = *piVar2 + iVar3, iVar4 != 0)) &&
                ((int)*(short*)(iVar4 + 0x22) == (unsigned int)gCastDraft_93fde8)) {
                param_1[(*param_1 + 1) * 0xd] = 0;
                iVar1 = *(int*)(iVar4 + 0x14);
                piVar5 = (int*)(iVar1 + 0x30);
                if (iVar1 == 0) {
                    piVar5 = (int*)(iVar4 + 4);
                }
                iVar1 = *param_1;
                param_1[iVar1 * 0xd + 2] = *piVar5;
                param_1[iVar1 * 0xd + 3] = piVar5[1];
                param_1[iVar1 * 0xd + 4] = piVar5[2];
                param_1[*param_1 * 0xd + 0xc] = iVar4;
                *param_1 = *param_1 + 1;
            }
        } while (iVar6 != 0);
    }
    return;
}

#include "Unk_unit_44a000.h"

extern int* gD44a_c018a8;             // 0xc018a8
extern double gD44a_8a1dd0;           // 0x8a1dd0
extern double gD44a_8a2238;           // 0x8a2238
extern float gD44a_8a1e10;            // 0x8a1e10
extern char gD44a_9e3b0c[];           // 0x9e3b0c
extern char gD44a_9e2668[];           // 0x9e2668
extern float gD44a_8a2488;            // 0x8a2488
extern unsigned int gD44a_9e3ab4;     // 0x9e3ab4
extern unsigned int gD44a_9e3ac0[];   // 0x9e3ac0
extern unsigned short gD44a_9e267a[]; // 0x9e267a
extern short gD44a_9e26ba[];          // 0x9e26ba
extern char gD44a_9e26fa[];           // 0x9e26fa
extern char gD44a_9e26a8[];           // 0x9e26a8
extern char gD44a_9e26e8[];           // 0x9e26e8
extern char gD44a_ac12d0[];           // 0xac12d0
extern float gD44a_c0fd50;            // 0xc0fd50
extern double gD44a_8a1d38;           // 0x8a1d38
extern double gD44a_8a1ee0;           // 0x8a1ee0
extern char gD44a_bfc485;             // 0xbfc485
extern int gD44a_9e7294[];            // 0x9e7294
extern int gD44a_9e74d4[];            // 0x9e74d4
extern int gD44a_9e7834[];            // 0x9e7834
extern char gD44a_9e6520[];           // 0x9e6520
extern int gD44a_9e651c;              // 0x9e651c
extern double gD44a_8a1ed8;           // 0x8a1ed8
extern float gD44a_8a1fdc;            // 0x8a1fdc
extern double gD44a_8a1b28;           // 0x8a1b28
extern double gD44a_8a32c0;           // 0x8a32c0
extern double gD44a_8a1f70;           // 0x8a1f70
extern float gD44a_8a1d44;            // 0x8a1d44
extern float gD44a_8a2014;            // 0x8a2014
extern double gD44a_8a2220;           // 0x8a2220
extern float gD44a_8a23c0;            // 0x8a23c0
extern double gD44a_8a32d0;           // 0x8a32d0
extern double gD44a_8a32c8;           // 0x8a32c8
extern double gD44a_8a1dd8;           // 0x8a1dd8
extern unsigned int gD44a_9e68e0[];   // 0x9e68e0
extern unsigned char gD44a_9e66a0[];  // 0x9e66a0
extern unsigned int gD44a_9e67e0[];   // 0x9e67e0
extern unsigned int gD44a_9e66e0[];   // 0x9e66e0
extern int gD44a_9e69e0;              // 0x9e69e0
extern unsigned int gD44a_9e69e4;     // 0x9e69e4
extern int gD44a_9e75d4[];            // 0x9e75d4
extern int gD44a_9e76f4[];            // 0x9e76f4
extern int gD44a_9e7814[];            // 0x9e7814
extern int gD44a_9e7394[];            // 0x9e7394
extern float gD44a_8a32dc;            // 0x8a32dc
extern double gD44a_8a3248;           // 0x8a3248
extern short gD44a_9e6a68;            // 0x9e6a68
extern float gD44a_8a1f30;            // 0x8a1f30
extern float gD44a_8a24c8;            // 0x8a24c8
extern unsigned int gD44a_914840;     // 0x914840
extern double gD44a_8a2228;           // 0x8a2228
extern int gD44a_9e6518;              // 0x9e6518
extern unsigned short gD44a_9ef5be;   // 0x9ef5be
extern char gD44a_9e6521[];           // 0x9e6521
extern char gD44a_9e6a88;             // 0x9e6a88
extern char gD44a_bfe9b0[];           // 0xbfe9b0
extern double gD44a_8a2248;           // 0x8a2248
extern int gD44a_b12818[];            // 0xb12818
extern double gD44a_8a3318;           // 0x8a3318
extern double gD44a_8a2270;           // 0x8a2270
extern unsigned short gD44a_c100c0;   // 0xc100c0
extern float gD44a_8a3320;            // 0x8a3320
extern double gD44a_8a2580;           // 0x8a2580
extern double gD44a_8a1d30;           // 0x8a1d30
extern unsigned int gD44a_c2c5f0[];   // 0xc2c5f0
extern unsigned int gD44a_c2c5f8[];   // 0xc2c5f8
extern float gD44a_8a24f0;            // 0x8a24f0
extern int gD44a_9ef628[];            // 0x9ef628
extern char gD44a_9ef5ed;             // 0x9ef5ed
extern unsigned int gD44a_9ef5f4;     // 0x9ef5f4
extern unsigned int gD44a_c0fd74;     // 0xc0fd74
extern int gD44a_9ef5f0;              // 0x9ef5f0
extern float gD44a_8a1e20;            // 0x8a1e20
extern float gD44a_8a251c;            // 0x8a251c
extern unsigned int gD44a_c0fd40;     // 0xc0fd40
extern int gD44a_bfc45c;              // 0xbfc45c
extern float gD44a_bfc44c[];          // 0xbfc44c
extern double gD44a_8a3330;           // 0x8a3330
extern char gD44a_9ef5ec;             // 0x9ef5ec
extern double gD44a_8a3340;           // 0x8a3340
extern double gD44a_8a1dc0;           // 0x8a1dc0
extern double gD44a_8a3338;           // 0x8a3338
extern double gD44a_8a2448;           // 0x8a2448
extern double gD44a_8a1fb0;           // 0x8a1fb0
extern double gD44a_8a2b68;           // 0x8a2b68
extern double gD44a_8a1fa8;           // 0x8a1fa8
extern float gD44a_8a24b8;            // 0x8a24b8
extern int gD44a_9ef5e8;              // 0x9ef5e8

extern unsigned int* FuncD44a_5b3320(void* a0, unsigned int a1, int a2);    // 0x5b3320
extern unsigned int FuncD44a_560da0(unsigned int a0, int a1);               // 0x560da0
extern unsigned int FuncD44a_560ee0(unsigned int a0);                       // 0x560ee0
extern int FuncD44a_44b9c0(char a0, int a1);                                // 0x44b9c0
extern int FuncD44a_44b9c0_1(char a0);                                      // 0x44b9c0
extern void FuncD44a_44c9c0(void* a0, unsigned int a1);                     // 0x44c9c0
extern void FuncD44a_44c720();                                              // 0x44c720
extern void FuncD44a_404b30();                                              // 0x404b30
extern void FuncD44a_44c810(unsigned int a0);                               // 0x44c810
extern void FuncD44a_512f80(int a0, int a1, int a2);                        // 0x512f80
extern unsigned int FuncD44a_853e30();                                      // 0x853e30
extern void FuncD44a_778680(unsigned int a0);                               // 0x778680
extern int FuncD44a_853e0c();                                               // 0x853e0c
extern float FuncD44a_582a50(float a0, float a1, float a2, int a3, int a4); // 0x582a50
struct CPathFind_44a {
    unsigned* Func_453020(unsigned* out, float x, float y, float z, int type, float maxDist, int a, int b, int c, int d, int e); // 0x453020 (thiscall on the path finder, this of the callers)
};
extern float FuncD44a_8547ea();                                        // 0x8547ea
extern void FuncD44a_454630(int a0);                                   // 0x454630
extern unsigned int FuncD44a_778660(int a0, int a1);                   // 0x778660
void FuncD44a_57a7e0();                                                // 0x57a7e0
extern unsigned int FuncD44a_821700(int a0, int a1, char* a2);         // 0x821700
extern void FuncD44a_821630(unsigned int a0, int a1);                  // 0x821630
void FuncD44a_57a810();                                                // 0x57a810
void FuncD44a_57c660();                                                // 0x57c660
extern double FuncD44a_853c10(double a0);                              // 0x853c10
extern void FuncD44a_456e00(void* a0, int a1, void* a2);               // 0x456e00
extern int FuncD44a_4e07c0(unsigned int a0, int a1);                   // 0x4e07c0
extern int FuncD44a_550530(int a0);                                    // 0x550530
extern int FuncD44a_4de870(unsigned int a0, int a1, int a2, float a3); // 0x4de870
extern void FuncD44a_458260();                                         // 0x458260
extern void FuncD44a_458160();                                         // 0x458160
extern float FuncD44a_54cbd0(float a0, float a1);                      // 0x54cbd0
struct CCameraFn_44a {
    void Func_5188d0(); // 0x5188d0
    void Func_5188c0(); // 0x5188c0
}; // (thiscall on the camera)
extern CCameraFn_44a gCam_44a; // 0xbfc448
struct CAnimAssoc_44a {
    void Func_4d8e10(void* cb, int data); // 0x4d8e10 (this = the anim association)
};
struct CVector2D_44a_mag {
    float x, y;
    float Magnitude(); // 0x4219e0
};

// 0x44c480
unsigned int CUnk_unit_44a000::Func_44c480(int param_2) {
    short* psVar1;
    char cVar2;
    int iVar3;
    unsigned int* puVar4;
    int iVar5;
    int iVar6;
    int iVar7;
    int* piVar8;
    unsigned long long uVar9;
    unsigned char local_28[12];
    int local_1c;
    int local_18;
    int local_14;
    int* local_10;
    int local_c;

    iVar6 = gD44a_c018a8[2];
    local_10 = gD44a_c018a8;
    if (iVar6 != 0) {
        local_14 = iVar6 * 0x7c4;
        piVar8 = gD44a_c018a8;
        do {
            iVar6 = iVar6 - 1;
            local_14 = local_14 - 0x7c4;
            if ((((*(unsigned char*)(iVar6 + piVar8[1]) & 0x80) == 0) &&
                 (iVar5 = *piVar8 + local_14, iVar5 != 0)) &&
                (iVar5 != param_2) &&
                (local_1c = iVar6, local_18 = iVar5, cVar2 = ((CGarage_44b*)this)->Func_44bf80((char*)(intptr_t)iVar5), cVar2 != '\0')) {
                iVar3 = (int)(intptr_t)((CEntity*)(intptr_t)iVar5)->GetColModel();
                psVar1 = *(short**)(iVar3 + 0x2c);
                local_c = 0;
                piVar8 = local_10;
                if (0 < *psVar1) {
                    iVar3 = *(int*)(psVar1 + 4);
                    iVar7 = 0;
                    do {
                        puVar4 = FuncD44a_5b3320(local_28, *(unsigned int*)(iVar5 + 0x14), *(int*)(psVar1 + 4) + iVar7);
                        if (((CGarage_44b*)this)->IsPointInsideGarage(*(CVector*)puVar4, *(float*)(iVar7 + 0xc + *(int*)(psVar1 + 4)))) {
                            return 1;
                        }
                        local_c = local_c + 1;
                        iVar7 = iVar7 + 0x14;
                        iVar5 = local_18;
                        iVar6 = local_1c;
                        piVar8 = local_10;
                    } while (local_c < *psVar1);
                }
            }
        } while (iVar6 != 0);
    }
    return 0;
}

// 0x44d0a0
void CGarage_44b::Func_44d0a0(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    float fVar2;
    char cVar3;
    unsigned int uVar4;
    float* pfVar5;
    unsigned int* puVar6;
    int iVar7;
    float fVar8;
    unsigned int local_28[3];
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    uVar4 = FuncD44a_560da0(0xffffffff, 0);
    cVar3 = ((CGarage_44b*)this)->Func_44c1b0((char*)(intptr_t)uVar4);
    if (cVar3 == '\0') {
        uVar4 = FuncD44a_560ee0(0xffffffff);
        cVar3 = (char)((CUnk_unit_44a000*)this)->Func_44c480((int)uVar4);
        if (cVar3 == '\0') {
            iVar1 = *(int*)(param_2 + 0x14);
            puVar6 = (unsigned int*)(iVar1 + 0x30);
            if (iVar1 == 0) {
                puVar6 = (unsigned int*)(param_2 + 4);
            }
            local_28[0] = *puVar6;
            local_28[1] = puVar6[1];
            local_28[2] = puVar6[2];
            local_10 = (this->f[11] + this->f[10]) * (float)gD44a_8a1dd0;
            local_c = (this->f[13] + this->f[12]) * (float)gD44a_8a1dd0;
            iVar7 = iVar1 + 0x30;
            if (iVar1 == 0) {
                iVar7 = param_2 + 4;
            }
            local_8 = *(float*)(iVar7 + 8);
            if (iVar1 == 0) {
                pfVar5 = (float*)(param_2 + 4);
            } else {
                pfVar5 = (float*)(iVar1 + 0x30);
            }
            local_1c = local_10 - *pfVar5;
            local_18 = local_c - pfVar5[1];
            local_14 = local_8 - pfVar5[2];
            fVar8 = sqrtf(local_1c * local_1c + local_18 * local_18 + local_14 * local_14);
            iVar1 = *(int*)(param_2 + 0x14);
            if ((float)gD44a_8a2238 <= fVar8) {
                fVar2 = (float)gD44a_8a2238 / fVar8;
                *(float*)(iVar1 + 0x30) = local_1c * fVar2 + *(float*)(iVar1 + 0x30);
                *(float*)(*(int*)(param_2 + 0x14) + 0x34) =
                    fVar2 * local_18 + *(float*)(*(int*)(param_2 + 0x14) + 0x34);
            } else {
                *(float*)(iVar1 + 0x30) = local_10;
                *(float*)(*(int*)(param_2 + 0x14) + 0x34) = local_c;
            }
            cVar3 = ((CGarage_44b*)this)->IsEntityEntirelyInside3D((CEntity*)(intptr_t)param_2, gD44a_8a1e10);
            if (cVar3 == '\0') {
                ((CPlaceable*)(intptr_t)param_2)->SetPosnV((CVector*)local_28);
            }
        }
    }
}

// 0x44d3c0
void Func_44d3c0() {
    char* pcVar3 = gD44a_9e3b0c;
    do {
        char cVar1 = *pcVar3;
        if (((cVar1 == 0x10) || (cVar1 == 0x11) || (cVar1 == 0x12) ||
             (cVar1 == 0x18) || (cVar1 == 0x19) || (cVar1 == 0x1a) ||
             (cVar1 == 0x1b) || (cVar1 == 0x1c) || (cVar1 == 0x1d) ||
             (cVar1 == 0x1e) || (cVar1 == 0x1f) || (cVar1 == 0x20) ||
             (cVar1 == 0x27) || (cVar1 == 0x28) || (cVar1 == 0x29) ||
             (cVar1 == 0x2a) || (cVar1 == 0x2d)) &&
            (pcVar3[1] != '\0')) {
            pcVar3[1] = '\0';
            ((CGarage_44b*)(pcVar3 - 0x4c))->Func_44c9c0(gD44a_9e2668 + StoredCarsIndex_44b9c0((unsigned char)cVar1) * 0x100, 4);
            ((CGarage_44b*)(pcVar3 - 0x4c))->Func_44c720();
        }
        *(float*)(pcVar3 - 0x14) = 0.0f;
        pcVar3 = pcVar3 + 0xd8;
    } while ((intptr_t)pcVar3 < 0x9e653c);
}

struct CStoredRec_44d {
    unsigned int d[16];
}; // one 0x40-byte stored car record
CVector* __fastcall Func_404b30(unsigned int p); // 0x404b30
// 0x44d740
void Func_44d740(unsigned int param_1) {
    float best = gD44a_8a2488;
    int nearest = -1;
    for (unsigned int i = 0; i < gNumGarages_9e3ab4; i++) {
        char* g = gGarages_9e3ac0[i];
        if ((unsigned char)(g[0x4c] - 0x21) < 3) {
            float x0 = ((float*)g)[0];
            float y0 = ((float*)g)[1];
            CVector* p = Func_404b30(param_1);
            float dx = p->x - x0;
            float dy = p->y - y0;
            float d2 = dx * dx + dy * dy;
            float dist = (float)sqrt(d2);
            if (dist < best) {
                best = dist;
                nearest = i;
            }
        }
    }
    if (nearest < 0)
        return;
    char* g = gGarages_9e3ac0[nearest];
    char* slot = gStoredCars[StoredCarsIndex_44b9c0((unsigned char)g[0x4c])];
    int n = 0;
    if (*(unsigned short*)(slot + 0x12) > 0)
        n = 1;
    if (*(unsigned short*)(slot + 0x52) > 0)
        n++;
    if (*(unsigned short*)(slot + 0x92) > 0)
        n++;
    int k = n;
    if (n == 3) {
        *(CStoredRec_44d*)slot = *(CStoredRec_44d*)(slot + 0x40);
        *(CStoredRec_44d*)(slot + 0x40) = *(CStoredRec_44d*)(slot + 0x80);
        k = 2;
    }
    ((CStoredCar_44b*)(slot + k * 0x40))->StoreCar((char*)param_1);
}

// 0x450200
void CUnk_unit_44a000::Func_450200(unsigned int param_2) {
    int* param_1 = (int*)this;
    int val = *(int*)(gD44a_ac12d0 + *param_1);
    unsigned int uVar1 = (val < 0) ? 0u : (unsigned int)val;
    unsigned short hw = (unsigned short)param_2;
    unsigned int uVar2;
    if (hw == 2) {
        uVar2 = *(unsigned int*)(gD44a_ac12d0 + param_1[1]);
    } else {
        uVar2 = param_2;
    }
    int w = hw;
    if (w < 0) return;
    if (w > 1) {
        if (w == 2) sprintf((char*)(param_1 + 5), "%d / %d", uVar1, uVar2);
    } else {
        sprintf((char*)(param_1 + 5), "%d", uVar1);
    }
}

struct CAudio_44a {
    void ReportFrontendAudioEvent(int ev, float a, float b); // 0x512f80
};
extern CAudio_44a gAudio_44a; // 0x93c998

// 0x450280
void COnscreenTimerEntry_450::Process() {
    int* param_1 = (int*)this;
    int iVar1 = *param_1;
    if (iVar1 != 0) {
        int iVar2 = *(int*)(gD44a_ac12d0 + iVar1);
        int local_10 = (int)(long long)(gD44a_c0fd50 / gD44a_8a1d38 * gD44a_8a1ee0);
        if (*(char*)((intptr_t)param_1 + 0x39) == '\0') {
            *(int*)(gD44a_ac12d0 + iVar1) = iVar2 + local_10;
        } else {
            *(int*)(gD44a_ac12d0 + iVar1) = iVar2 - local_10;
            if (*(int*)(gD44a_ac12d0 + *param_1) < 0) {
                *(unsigned int*)(gD44a_ac12d0 + *param_1) = 0;
                *param_1 = 0;
                (*(unsigned char*)&this->m_szDescriptionTextKey[0]) = 0;
                (*(unsigned char*)&this->m_szDisplayedText[0]) = 0;
                return;
            }
            if (((unsigned int)(iVar2 / 1000) < (unsigned int)param_1[0xf]) && (gD44a_bfc485 == '\0')) {
                gAudio_44a.ReportFrontendAudioEvent(0x21, 0.0f, 1.0f);
                return;
            }
        }
    }
}

// 0x450b10
bool __stdcall Func_450b10(unsigned int param_1, unsigned int param_2) {
    unsigned short idx = (unsigned short)param_1;
    int iVar1 = gD44a_9e7294[idx] + (param_1 >> 16) * 0x1c;
    int iVar4 = 0;
    int cnt = *(unsigned char*)(iVar1 + 0x18) & 0xf;
    if (cnt > 0) {
        short* psVar3 = (short*)(gD44a_9e74d4[idx] + *(short*)(iVar1 + 0x10) * 4);
        unsigned short* pw = (unsigned short*)&param_2;
        do {
            if ((*psVar3 == (short)pw[0]) && (psVar3[1] == (short)pw[1])) {
                return true;
            }
            iVar4 = iVar4 + 1;
            psVar3 = psVar3 + 2;
        } while (iVar4 < cnt);
    }
    return false;
}

// 0x451190
int __stdcall Func_451190(float x, float y) {
    int column = ClampPathCoordinate_4511(x);
    return column + ClampPathCoordinate_4511(y) * 8;
}

// 0x451980
void __stdcall Func_451980(int param_1, int param_2) {
    int iVar2 = 0;
    int iVar3 = param_1 * 6;
    char cVar1 = gD44a_9e6520[iVar3];
    while ((cVar1 >= 0) && (iVar2 < 6)) {
        iVar2 = iVar2 + 1;
        cVar1 = gD44a_9e6520[iVar2 + iVar3];
    }
    gD44a_9e6520[iVar2 + iVar3] = (char)param_2;
    iVar3 = 0;
    int idx2 = param_2 * 6;
    cVar1 = gD44a_9e6520[idx2];
    while ((cVar1 >= 0) && (iVar3 < 6)) {
        iVar3 = iVar3 + 1;
        cVar1 = gD44a_9e6520[iVar3 + idx2];
    }
    gD44a_9e6520[iVar3 + idx2] = (char)param_1;
}

// 0x451a10
void __stdcall Func_451a10(int param_1) {
    int iVar1 = gD44a_9e651c;
    int iVar4 = 0;
    if (0 < iVar1) {
        do {
            int iVar2 = 0;
            do {
                if ((iVar4 == param_1) || ((int)gD44a_9e6520[iVar4 * 6 + iVar2] == param_1)) {
                    gD44a_9e6520[iVar4 * 6 + iVar2] = (char)0xff;
                }
                iVar2 = iVar2 + 1;
            } while (iVar2 < 6);
            iVar4 = iVar4 + 1;
        } while (iVar4 < iVar1);
    }
}

// 0x451c30
void CUnk_unit_44a000::Func_451c30(int param_2) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar11 = (unsigned int*)(param_1 + 0x904);
    int local_14 = 0;
    do {
        if ((int)puVar11[0xb11] == param_2) {
            int* local_10 = (int*)(param_1 + 0x2544);
            puVar11[0xb11] = 0xffffffff;
            int local_c = 0x551;
            int* piVar10 = (int*)(param_1 + 0x804);
            do {
                if ((*piVar10 != 0) && (piVar10[0x230] < piVar10[0x1e8])) {
                    int local_20 = piVar10[0x230];
                    int iVar7 = local_20 * 0x1c;
                    do {
                        int iVar5 = *piVar10 + iVar7;
                        if (piVar10[0x308] <= (int)*(short*)(*piVar10 + 0x10 + iVar7)) {
                            bool bVar3 = false;
                            bool bVar4 = false;
                            int local_18 = 0;
                            if ((*(unsigned char*)(iVar5 + 0x18) & 0xf) != 0) {
                                do {
                                    unsigned int uVar2 = *(unsigned int*)(piVar10[0x90] + (*(short*)(iVar5 + 0x10) + local_18) * 4);
                                    if ((uVar2 & 0xffff) == (unsigned int)(local_14 + 0x40)) {
                                        int iVar6 = local_18;
                                        if (local_18 < (int)((*(unsigned char*)(iVar5 + 0x18) & 0xf) - 1)) {
                                            do {
                                                int iVar8 = *(short*)(iVar5 + 0x10) + iVar6;
                                                *(unsigned int*)(param_1 + 0xa44 + iVar8 * 4) =
                                                    *(unsigned int*)(param_1 + 0xa48 + iVar8 * 4);
                                                iVar6 = iVar6 + 1;
                                            } while (iVar6 < (int)((*(unsigned char*)(iVar5 + 0x18) & 0xf) - 1));
                                        }
                                        unsigned char bVar1 = *(unsigned char*)(iVar5 + 0x18);
                                        bVar3 = true;
                                        *(unsigned char*)(iVar5 + 0x18) = ((bVar1 - 1) ^ bVar1) & 0xf ^ bVar1;
                                        local_18 = local_18 - 1;
                                    } else {
                                        unsigned short local_2c = (unsigned short)uVar2;
                                        if (0x3f < local_2c) {
                                            bVar4 = true;
                                        }
                                    }
                                    local_18 = local_18 + 1;
                                } while (local_18 < (int)(*(unsigned char*)(iVar5 + 0x18) & 0xf));
                                if (bVar3 && !bVar4) {
                                    int iVar6 = 0;
                                    do {
                                        int base = *(short*)(iVar5 + 0x10) + iVar6;
                                        *(unsigned short*)(piVar10[0x90] + base * 4) = 0xffff;
                                        *(unsigned short*)(piVar10[0x90] + 4 + base * 4) = 0xffff;
                                        *(unsigned short*)(piVar10[0x90] + 8 + base * 4) = 0xffff;
                                        *(unsigned short*)(piVar10[0x90] + 0xc + base * 4) = 0xffff;
                                        *(unsigned short*)(piVar10[0x90] + 0x10 + base * 4) = 0xffff;
                                        *(unsigned short*)(piVar10[0x90] + 0x14 + base * 4) = 0xffff;
                                        iVar6 = iVar6 + 6;
                                    } while (iVar6 < 0xc);
                                    iVar6 = 0;
                                    int* piVar9 = local_10;
                                    do {
                                        if (*piVar9 == (int)*(short*)(iVar5 + 0x10)) {
                                            *(unsigned short*)(iVar5 + 0x10) = *(unsigned short*)(param_1 + (local_c + iVar6) * 4);
                                            *(unsigned int*)(param_1 + (local_c + iVar6) * 4) = 0xffffffff;
                                            *(unsigned int*)(param_1 + 0x1000 + (local_c + iVar6) * 4) = 0xffffffff;
                                            break;
                                        }
                                        iVar6 = iVar6 + 1;
                                        piVar9 = piVar9 + 1;
                                    } while (iVar6 < 0x10);
                                }
                            }
                        }
                        local_20 = local_20 + 1;
                        iVar7 = iVar7 + 0x1c;
                    } while (local_20 < piVar10[0x1e8]);
                }
                local_10 = local_10 + 0x10;
                local_c = local_c + 0x10;
                piVar10 = piVar10 + 1;
            } while (local_c < 0x951);
            FuncD44a_778680(*puVar11);
            *puVar11 = 0;
            FuncD44a_778680(puVar11[0x90]);
            puVar11[0x90] = 0;
            FuncD44a_778680(puVar11[0xd8]);
            puVar11[0xd8] = 0;
            FuncD44a_778680(puVar11[0x120]);
            puVar11[0x120] = 0;
            puVar11[0x1e8] = 0;
            puVar11[0x230] = 0;
            puVar11[0x278] = 0;
            puVar11[0x2c0] = 0;
            puVar11[0x308] = 0;
        }
        local_14 = local_14 + 1;
        puVar11 = puVar11 + 1;
    } while (local_14 <= 7);
}

// 0x4520f0
void CUnk_unit_44a000::Func_4520f0(char param_2) {
    int local_10 = 0x40;
    int param_1 = (intptr_t)this;
    int iVar9 = 0x40;
    int* piVar11 = (int*)(param_1 + 0x10c4);
    int iVar7 = 0;
    do {
        if (param_2 == '\0') {
            iVar9 = *piVar11;
            iVar7 = 0;
        } else if (param_2 == '\x01') {
            iVar7 = *piVar11;
            iVar9 = piVar11[-0x48];
        }
        if (iVar7 < iVar9) {
            int iVar4 = iVar7 * 0x1c;
            int iVar8 = iVar9 - iVar7;
            do {
                *(unsigned char*)(iVar4 + 0x17 + piVar11[-0x230]) = 0;
                iVar4 = iVar4 + 0x1c;
                iVar8 = iVar8 - 1;
            } while (iVar8 != 0);
        }
        piVar11 = piVar11 + 1;
        local_10 = local_10 - 1;
    } while (local_10 != 0);

    char cVar2 = '\0';
    local_10 = iVar9;
    int local_c = iVar7;
    do {
        cVar2 = cVar2 + 1;
        int local_18 = 0;
        piVar11 = (int*)(param_1 + 0x10c4);
        unsigned int* puVar5 = 0;
        while (true) {
            if (param_2 == '\0') {
                iVar9 = *piVar11;
                iVar7 = 0;
                local_10 = iVar9;
                local_c = iVar7;
            } else if (param_2 == '\x01') {
                iVar7 = *piVar11;
                iVar9 = piVar11[-0x48];
                local_10 = iVar9;
                local_c = iVar7;
            }
            if (iVar7 < iVar9) {
                puVar5 = (unsigned int*)(piVar11[-0x230] + iVar7 * 0x1c);
                int iVar4 = iVar7;
                while (*(char*)((intptr_t)puVar5 + 0x17) != '\0') {
                    iVar4 = iVar4 + 1;
                    puVar5 = puVar5 + 7;
                    if (iVar9 <= iVar4) {
                        puVar5 = 0;
                        break;
                    }
                }
                if (puVar5 != 0) break;
            }
            local_18 = local_18 + 1;
            piVar11 = piVar11 + 1;
            if (0x3f < local_18) {
                return;
            }
        }
        *puVar5 = 0;
        *(char*)((intptr_t)puVar5 + 0x17) = cVar2;
        do {
            unsigned int* puVar12 = (unsigned int*)*puVar5;
            short sVar10 = 0;
            if ((*(unsigned char*)(puVar5 + 6) & 0xf) != 0) {
                int iVar4 = 0;
                do {
                    unsigned int uVar3 = *(unsigned int*)(*(int*)(param_1 + 0xa44 + (unsigned int)*(unsigned short*)((intptr_t)puVar5 + 0x12) * 4) +
                                                          (*(short*)(puVar5 + 4) + iVar4) * 4);
                    unsigned int uVar6 = uVar3 >> 16;
                    int nodeBase = *(int*)(param_1 + 0x804 + (uVar3 & 0xffff) * 4);
                    unsigned int* puVar1 = (unsigned int*)(nodeBase + uVar6 * 0x1c);
                    if (*(char*)(nodeBase + 0x17 + uVar6 * 0x1c) == '\0') {
                        *(char*)((intptr_t)puVar1 + 0x17) = cVar2;
                        if (cVar2 == '\0') {
                            *(unsigned char*)((intptr_t)puVar1 + 0x17) = 0x80;
                        }
                        *puVar1 = (uintptr_t)puVar12;
                        puVar12 = puVar1;
                    }
                    sVar10 = sVar10 + 1;
                    iVar4 = (int)sVar10;
                    iVar7 = local_c;
                    iVar9 = local_10;
                } while (iVar4 < (int)(*(unsigned char*)(puVar5 + 6) & 0xf));
            }
            puVar5 = puVar12;
        } while (puVar5 != 0);
    } while (true);
}

// 0x4527c0
unsigned int CUnk_unit_44a000::Func_4527c0(float param_2, float param_3, float* param_4, unsigned int param_5, unsigned int param_6, float* param_7) {
    int param_1 = (intptr_t)this;
    (void)param_5;
    (void)param_6;
    unsigned int local_14 = 0;
    int uVar16 = (int)FuncD44a_853e30();
    if (uVar16 < 0) uVar16 = 0;
    if (6 < uVar16) uVar16 = 7;
    int uVar17 = (int)FuncD44a_853e30();
    if (uVar17 < 0) uVar17 = 0;
    if (6 < uVar17) uVar17 = 7;
    int iVar1 = uVar16 + uVar17 * 8;
    float* pfVar14 = param_4;
    do {
        if ((*(int*)(param_1 + 0x804 + iVar1 * 4) != 0) &&
            (*(int*)(param_1 + 0x11e4 + iVar1 * 4) != 0)) {
            int iVar18 = FuncD44a_853e0c();
            int iVar7 = *(int*)(param_1 + 0x804 + iVar1 * 4);
            int iVar19 = ((iVar18 >> 6) % *(int*)(param_1 + 0x11e4 + iVar1 * 4)) +
                         *(int*)(param_1 + 0x10c4 + iVar1 * 4);
            iVar18 = iVar7 + iVar19 * 0x1c;
            float fVar13 = (float)gD44a_8a1ed8;
            float fVar11 = (float)(int)*(short*)(iVar7 + 8 + iVar19 * 0x1c) * fVar13 - param_2;
            float fVar12 = (float)(int)*(short*)(iVar18 + 10) * fVar13 - param_3;
            if ((fVar12 * fVar12 + fVar11 * fVar11 < gD44a_8a1fdc) &&
                ((float)gD44a_8a1b28 < (float)(int)*(short*)(iVar18 + 0xc) * fVar13)) {
                unsigned char bVar2 = *(unsigned char*)(iVar18 + 0x18);
                if ((bVar2 & 0xf) != 0) {
                    int local_c = 0;
                    do {
                        unsigned int link = *(unsigned int*)(*(int*)(param_1 + 0xa44 + iVar1 * 4) +
                                                             (*(short*)(iVar18 + 0x10) + local_c) * 4);
                        if (((unsigned short)link < 0x40) && (*(int*)(param_1 + 0x804 + (link & 0xffff) * 4) != 0)) {
                            iVar7 = *(int*)(param_1 + 0x804 + (link & 0xffff) * 4) + (link >> 16) * 0x1c;
                            int local_8 = 0;
                            do {
                                unsigned char bVar15 = (unsigned char)FuncD44a_853e0c();
                                fVar12 = (float)bVar15 * (float)gD44a_8a32c0;
                                *param_7 = fVar12;
                                short sVar3 = *(short*)(iVar7 + 10);
                                short sVar4 = *(short*)(iVar7 + 0xc);
                                fVar13 = (float)gD44a_8a1ed8;
                                short sVar5 = *(short*)(iVar18 + 10);
                                short sVar6 = *(short*)(iVar18 + 0xc);
                                fVar11 = 1.0f - fVar12;
                                *pfVar14 = fVar11 * (float)(int)*(short*)(iVar18 + 8) * fVar13 +
                                           fVar12 * (float)(int)*(short*)(iVar7 + 8) * fVar13;
                                pfVar14[1] = (float)(int)sVar5 * fVar13 * fVar11 +
                                             (float)(int)sVar3 * fVar13 * fVar12;
                                pfVar14[2] = fVar11 * (float)(int)sVar6 * fVar13 +
                                             fVar12 * (float)(int)sVar4 * fVar13;
                                char found = 0;
                                float fVar20 = FuncD44a_582a50(*pfVar14, pfVar14[1], pfVar14[2] + (float)gD44a_8a1f70, (intptr_t)&found, 0);
                                if (found != '\0') {
                                    fVar11 = fabsf(fVar20 - pfVar14[2]);
                                    if (fVar11 < gD44a_8a1d44) {
                                        pfVar14[2] = fVar20;
                                        return 1;
                                    }
                                }
                                local_8 = local_8 + 1;
                            } while (local_8 < 5);
                        }
                        local_c = local_c + 1;
                    } while (local_c < (int)(bVar2 & 0xf));
                }
            }
        }
        local_14 = local_14 + 1;
    } while ((int)local_14 < 200);
    return 0;
}

// 0x4533f0
unsigned int* CUnk_unit_44a000::Func_4533f0(unsigned int* param_2, float param_3, float param_4, float param_5, unsigned int param_6, float param_7, unsigned int param_8, unsigned int param_9, int param_10, unsigned int param_11, unsigned int param_12, unsigned int* param_13) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar2 = (unsigned int*)(param_1 + 0x10c4);
    int local_c = 0x48;
    unsigned int uVar5 = param_6;
    unsigned int uVar6 = param_6;
    int iVar3 = param_10;
    do {
        if (puVar2[-0x230] != 0) {
            if ((param_6 & 0xff) == 0) {
                uVar5 = *puVar2;
                uVar6 = 0;
            } else if ((param_6 & 0xff) == 1) {
                uVar6 = *puVar2;
                uVar5 = puVar2[-0x48];
            }
            if ((int)uVar6 < (int)uVar5) {
                int off = uVar6 * 0x1c;
                int iVar4 = uVar5 - uVar6;
                do {
                    unsigned char* pbVar1 = (unsigned char*)(puVar2[-0x230] + 0x19 + off);
                    *pbVar1 = *pbVar1 & 0xfd;
                    off = off + 0x1c;
                    iVar4 = iVar4 - 1;
                } while (iVar4 != 0);
            }
        }
        puVar2 = puVar2 + 1;
        local_c = local_c - 1;
    } while (local_c != 0);
    while (true) {
        if (iVar3 < 1) {
            ((CPathFind_44a*)this)->Func_453020(param_2, param_3, param_4, param_5, param_6, param_7, param_8, param_9, 1, param_11, 0);
            return param_2;
        }
        unsigned int tmp = 0;
        puVar2 = ((CPathFind_44a*)this)->Func_453020(&tmp, param_3, param_4, param_5, param_6, param_7, param_8, param_9, 1, param_11, param_12);
        uVar6 = *puVar2;
        if (param_13 != 0) {
            *param_13 = uVar6;
        }
        if ((short)uVar6 == -1) break;
        unsigned char* pbVar1 = (unsigned char*)(*(int*)(param_1 + 0x804 + (uVar6 & 0xffff) * 4) + 0x19 + (uVar6 >> 16) * 0x1c);
        *pbVar1 = *pbVar1 | 2;
        iVar3 = iVar3 - 1;
    }
    *param_2 = uVar6;
    return param_2;
}

// 0x453650
int CUnk_unit_44a000::Func_453650(float* param_2, float param_3, char param_4, int param_5, int param_6, char param_7, unsigned int param_8, char param_9, unsigned int param_10, int) {
    int param_1 = (intptr_t)this;
    (void)param_8;
    float fVar5 = param_3;
    unsigned char bVar6 = (unsigned char)(param_10 & 0xff);
    float fVar4 = (float)0.125;
    int iVar9 = 0;
    int* piVar8 = (int*)(param_1 + 0x10c4);
    int local_8 = 0;
    int startIdx = 0;
    int endIdx = 0;
    do {
        if (piVar8[-0x230] != 0) {
            if (param_4 == '\0') {
                endIdx = *piVar8;
                startIdx = 0;
            } else if (param_4 == '\x01') {
                startIdx = *piVar8;
                endIdx = piVar8[-0x48];
            }
            if (startIdx < endIdx) {
                int iVar11 = startIdx * 0x1c;
                int idx = startIdx;
                do {
                    int iVar7 = piVar8[-0x230] + iVar11;
                    if (((param_7 == '\0') || ((*(unsigned char*)(iVar7 + 0x18) & 0x20) == 0)) &&
                        ((param_9 == '\0') || ((*(unsigned char*)(iVar7 + 0x19) & 2) == 0)) &&
                        (bVar6 == (*(unsigned char*)(iVar7 + 0x18) >> 7))) {
                        float fVar1 = *param_2 - (float)(int)*(short*)(iVar7 + 8) * fVar4;
                        float fVar2 = param_2[1] - (float)(int)*(short*)(iVar7 + 10) * fVar4;
                        float fVar3 = param_2[2] - (float)(int)*(short*)(iVar7 + 0xc) * fVar4;
                        if (fVar3 * fVar3 + fVar2 * fVar2 + fVar1 * fVar1 < fVar5 * fVar5) {
                            *(unsigned short*)(param_6 + iVar9 * 4) = (unsigned short)local_8;
                            *(short*)(param_6 + 2 + iVar9 * 4) = (short)idx;
                            iVar9 = iVar9 + 1;
                        }
                        if (iVar9 == param_5) {
                            return iVar9;
                        }
                    }
                    idx = idx + 1;
                    iVar11 = iVar11 + 0x1c;
                } while (idx < endIdx);
            }
        }
        local_8 = local_8 + 1;
        piVar8 = piVar8 + 1;
    } while (local_8 <= 0x47);
    return iVar9;
}

// 0x453a60
void CUnk_unit_44a000::Func_453a60(float param_2, float param_3, float param_4, char param_5, unsigned int* param_6, unsigned int* param_7, float* param_8, float param_9, float param_10, char param_11, unsigned int param_12, unsigned char param_13) {
    int param_1 = (intptr_t)this;
    (void)param_12;
    float local_20 = 1e+04f;
    double fVar4 = 0.125;
    int* piVar7 = (int*)(param_1 + 0x10c4);
    unsigned int local_8 = 0xffff;
    unsigned int local_24 = 0xffff;
    int local_18 = 0;
    int local_14 = 0;
    int local_10 = 0;
    do {
        if (piVar7[-0x230] != 0) {
            if (param_5 == '\0') {
                local_14 = *piVar7;
                local_10 = 0;
            } else if (param_5 == '\x01') {
                local_10 = *piVar7;
                local_14 = piVar7[-0x48];
            }
            if (local_10 < local_14) {
                unsigned char* pbVar6 = (unsigned char*)(piVar7[-0x230] + 0x18 + local_10 * 0x1c);
                int iVar8 = local_10;
                do {
                    unsigned char bVar2 = *pbVar6;
                    if (((param_11 == '\0') || ((bVar2 & 0x20) == 0)) && (param_13 == (bVar2 >> 7))) {
                        float fA = (float)(int)*(short*)(pbVar6 - 0xe) * fVar4;
                        float fB = (float)(int)*(short*)(pbVar6 - 0x10) * fVar4;
                        float fC = (float)(int)*(short*)(pbVar6 - 0xc) * fVar4;
                        float fVar5 = (fabsf(fB - param_2) + fabsf(fA - param_3)) + fabsf(fC - param_4) * 3.0;
                        unsigned int local_38 = bVar2 & 0xf;
                        if ((fVar5 < local_20) && (local_38 != 0)) {
                            unsigned int* puVar9 = (unsigned int*)(piVar7[-0x1a0] + *(short*)(pbVar6 - 8) * 4);
                            do {
                                unsigned int uVar3 = *puVar9;
                                if (*(int*)(param_1 + 0x804 + (uVar3 & 0xffff) * 4) != 0) {
                                    int iVar1 = *(int*)(param_1 + 0x804 + (uVar3 & 0xffff) * 4) + (uVar3 >> 16) * 0x1c;
                                    if (((param_11 == '\0') || ((*(unsigned char*)(iVar1 + 0x18) & 0x20) == 0)) &&
                                        (param_13 == (*(unsigned char*)(iVar1 + 0x18) >> 7))) {
                                        float dx = fB - (float)(int)*(short*)(iVar1 + 8) * fVar4;
                                        float dy = fA - (float)(int)*(short*)(iVar1 + 10) * fVar4;
                                        float dz = fC - (float)(int)*(short*)(iVar1 + 12) * fVar4;
                                        float s = (dx * dx + dy * dy) + dz * dz;
                                        float fVar10 = (float)sqrt(s);
                                        if (param_9 < fVar10) {
                                            local_8 = ((unsigned int)(unsigned short)iVar8 << 16) | (unsigned short)local_18;
                                            local_24 = uVar3;
                                            local_20 = fVar5;
                                        }
                                        fVar4 = 0.125;
                                    }
                                }
                                puVar9 = puVar9 + 1;
                                local_38 = local_38 - 1;
                            } while (local_38 != 0);
                        }
                    }
                    iVar8 = iVar8 + 1;
                    pbVar6 = pbVar6 + 0x1c;
                } while (iVar8 < local_14);
            }
        }
        local_18 = local_18 + 1;
        piVar7 = piVar7 + 1;
    } while (local_18 < 0x48);
    if (param_10 <= local_20) {
        *(unsigned short*)param_6 = 0xffff;
        *(unsigned short*)param_7 = 0xffff;
        *param_8 = 0.0f;
        return;
    }
    *param_6 = local_8;
    *param_7 = local_24;
    // the heading from the second picked node to the first (nodes: x, y, z as shorts at +8, 1/8 m)
    char* n8 = (char*)(intptr_t)*(int*)(param_1 + 0x804 + (local_8 & 0xffff) * 4) + (local_8 >> 16) * 0x1c;
    char* n24 = (char*)(intptr_t)*(int*)(param_1 + 0x804 + (local_24 & 0xffff) * 4) + (local_24 >> 16) * 0x1c;
    float p24x = (float)(*(short*)(n24 + 8) * fVar4);
    float p24y = (float)(*(short*)(n24 + 0xa) * fVar4);
    float p24z = (float)(*(short*)(n24 + 0xc) * fVar4);
    float p8x = (float)(*(short*)(n8 + 8) * fVar4);
    float p8y = (float)(*(short*)(n8 + 0xa) * fVar4);
    float p8z = (float)(*(short*)(n8 + 0xc) * fVar4);
    CVector hv = {p8x - p24x, p8y - p24y, p8z - p24z};
    hv.z = 0.0f;
    hv.Normalise();
    float ang = (float)atan2(-hv.x, hv.y);
    *param_8 = (float)(ang * gD44a_8a2b68 / gD44a_8a1fa8);
}

// 0x454080
unsigned int CUnk_unit_44a000::Func_454080(unsigned int param_2, unsigned int param_3, unsigned int param_4) {
    int param_1 = (intptr_t)this;
    // the three float arguments are read as floats; the result is written over the first one (the out pointer)
    CVector pos = {*(float*)&param_2, *(float*)&param_3, *(float*)&param_4};
    ((CPathFind*)this)->FindNodeClosestToCoors((unsigned int*)&param_2, pos, 0, gD44a_8a23c0, false, false, false, false, false);
    if ((unsigned short)param_2 != 0xffff) {
        int iVar2 = *(int*)(param_1 + 0x804 + (param_2 & 0xffff) * 4);
        unsigned char* pbVar1 = (unsigned char*)(iVar2 + 0x19 + (param_2 >> 16) * 0x1c);
        *pbVar1 = *pbVar1 | 4;
        param_2 = (uintptr_t)pbVar1;
    }
    return param_2;
}

struct CPathNode_44a {
    CVector GetPos(); // 0x421b80 (this = the node; the position by hidden pointer)
};
struct CVector2D_44a {
    float x, y;
    void Normalise(); // 0x451f20
};

// 0x454110
// The point beside a path node on the carriageway edge: the node's position moved sideways (width byte +0x16,
// 0.0625 m per unit plus 2.7) along the normal of the link to its first neighbour; *flag tells whether the node exists.
float* CUnk_unit_44a000::Func_454110(float* param_2, unsigned int param_3, unsigned char* param_4) {
    int pf = (intptr_t)this;
    unsigned area = param_3 & 0xffff;
    if ((unsigned short)param_3 == 0xffff || *(int*)(pf + 0x804 + area * 4) == 0) {
        if (param_4 != 0)
            *param_4 = 0;
        param_2[0] = 0.0f;
        param_2[1] = 0.0f;
        param_2[2] = 0.0f;
        return param_2;
    }
    if (param_4 != 0)
        *param_4 = 1;
    unsigned idx = param_3 >> 16;
    char* node = (char*)(intptr_t)*(int*)(pf + 0x804 + area * 4) + idx * 0x1c;
    unsigned char width = *(unsigned char*)(node + 0x16);
    if (width != 0 && (*(unsigned char*)(node + 0x18) & 0xf) != 0) {
        int sh = *(short*)((char*)(intptr_t)gD44a_9e7294[area] + idx * 0x1c + 0x10);
        unsigned link = *(unsigned*)((char*)(intptr_t)*(int*)(pf + 0xa44 + area * 4) + sh * 4);
        if (*(int*)(pf + 0x804 + (link & 0xffff) * 4) != 0) {
            char* node2 = (char*)(intptr_t)*(int*)(pf + 0x804 + (link & 0xffff) * 4) + (link >> 16) * 0x1c;
            CVector2D_44a d;
            d.x = ((CPathNode_44a*)node2)->GetPos().x - ((CPathNode_44a*)node)->GetPos().x;
            d.y = ((CPathNode_44a*)node2)->GetPos().y - ((CPathNode_44a*)node)->GetPos().y;
            d.Normalise();
            if (d.x < 0.0f) {
                d.x = -d.x;
                d.y = -d.y;
            }
            float ox = -d.y;
            float scale = (float)(width * gD44a_8a32d0 + gD44a_8a32c8);
            ox = ox * scale;
            float oy = d.x * scale;
            float oz = (float)(scale * gD44a_8a1dd8);
            CVector p = ((CPathNode_44a*)node)->GetPos();
            param_2[0] = p.x + ox;
            param_2[1] = p.y + oy;
            param_2[2] = p.z + oz;
            return param_2;
        }
    }
    *(CVector*)param_2 = ((CPathNode_44a*)node)->GetPos();
    return param_2;
}

// 0x4542d0
// The same for the link from node param_3 to node param_4: *param_5 gets the link's heading in degrees; the point is
// beside the first node (just its position when that has no width).
float* CUnk_unit_44a000::Func_4542d0(float* param_2, unsigned int param_3, unsigned int param_4, float* param_5, unsigned char* param_6) {
    int pf = (intptr_t)this;
    if ((unsigned short)param_3 == 0xffff || (unsigned short)param_4 == 0xffff ||
        *(int*)(pf + 0x804 + (param_3 & 0xffff) * 4) == 0 || *(int*)(pf + 0x804 + (param_4 & 0xffff) * 4) == 0) {
        if (param_6 != 0)
            *param_6 = 0;
        param_2[0] = 0.0f;
        param_2[1] = 0.0f;
        param_2[2] = 0.0f;
        return param_2;
    }
    if (param_6 != 0)
        *param_6 = 1;
    char* node1 = (char*)(intptr_t)*(int*)(pf + 0x804 + (param_3 & 0xffff) * 4) + (param_3 >> 16) * 0x1c;
    char* node2 = (char*)(intptr_t)*(int*)(pf + 0x804 + (param_4 & 0xffff) * 4) + (param_4 >> 16) * 0x1c;
    float dx = -(((CPathNode_44a*)node2)->GetPos().x - ((CPathNode_44a*)node1)->GetPos().x);
    float dy = ((CPathNode_44a*)node2)->GetPos().y - ((CPathNode_44a*)node1)->GetPos().y;
    float ang = (float)atan2(dx, dy);
    *param_5 = (float)(ang * gD44a_8a2b68 / gD44a_8a1fa8);
    unsigned char width = *(unsigned char*)(node1 + 0x16);
    if (width == 0) {
        *(CVector*)param_2 = ((CPathNode_44a*)node1)->GetPos();
        return param_2;
    }
    CVector n; // sic: the original normalises with an uninitialised z
    n.x = ((CPathNode_44a*)node2)->GetPos().x - ((CPathNode_44a*)node1)->GetPos().x;
    n.y = ((CPathNode_44a*)node2)->GetPos().y - ((CPathNode_44a*)node1)->GetPos().y;
    n.Normalise();
    float nx = -n.x;
    float scale = (float)(width * gD44a_8a32d0 + gD44a_8a32c8);
    float ox = scale * n.y;
    float oy = nx * scale;
    float oz = (float)(scale * gD44a_8a1dd8);
    CVector p = ((CPathNode_44a*)node1)->GetPos();
    param_2[0] = ox + p.x;
    param_2[1] = p.y + oy;
    param_2[2] = p.z + oz;
    return param_2;
}

struct CObj_44a000_454 {
    void Func_454630(int a); // 0x454630
};

// 0x454930
void CPathFind::Func_454930(float param_2, float param_3, float param_4, float param_5) {
    int param_1 = (intptr_t)this;
    this->m_loadAreaRequestMinX = param_2;
    (*(unsigned char*)&this->m_loadAreaRequestPending) = 1;
    this->m_loadAreaRequestMaxX = param_3;
    this->m_loadAreaRequestMinY = param_4;
    this->m_loadAreaRequestMaxY = param_5;
    ((CObj_44a000_454*)this)->Func_454630(1);
}

// 0x454a80
void __stdcall Func_454a80(short* param_1, float param_2, float param_3, float param_4,
                           unsigned char param_5, unsigned char param_6, unsigned char param_7, unsigned char param_8,
                           unsigned char param_9, unsigned char param_10, unsigned char param_11) {
    ((float*)gD44a_9e68e0)[gD44a_9e651c] = param_2;
    gD44a_9e66a0[gD44a_9e651c] = param_5;
    ((float*)gD44a_9e67e0)[gD44a_9e651c] = param_3;
    gD44a_9e6520[gD44a_9e651c * 6] = (char)param_6;
    ((float*)gD44a_9e66e0)[gD44a_9e651c] = param_4;
    gD44a_9e6521[gD44a_9e651c * 6] = (char)param_7;
    gD44a_9e6521[gD44a_9e651c * 6 + 1] = (char)param_8;
    gD44a_9e6521[gD44a_9e651c * 6 + 2] = (char)param_9;
    gD44a_9e6521[gD44a_9e651c * 6 + 3] = (char)param_10;
    gD44a_9e6521[gD44a_9e651c * 6 + 4] = (char)param_11;
    param_1[1] = (short)gD44a_9e651c;
    *param_1 = (short)(gD44a_9e69e0 + 0x40);
    gD44a_9e651c = gD44a_9e651c + 1;
}

// 0x454b10
unsigned int __stdcall Func_454b10(unsigned int param_1, int param_2) {
    CVector pos;
    pos.x = ((float*)gD44a_9e68e0)[param_2];
    pos.y = ((float*)gD44a_9e67e0)[param_2];
    pos.z = ((float*)gD44a_9e66e0)[param_2];
    gPaths.FindNodeClosestToCoors((unsigned int*)param_1, pos, 1, gD44a_8a1d44, 0, 0, 0, 0, 1);
    return param_1;
}

// 0x454b80
void Func_454b80(unsigned int param_1, char param_2, unsigned short param_3, unsigned short param_4, int param_5, int* param_6) {
    (void)param_1;
    unsigned short* puVar1 = (unsigned short*)(gD44a_9e75d4[param_5] + *param_6 * 4);
    *puVar1 = param_3;
    puVar1[1] = param_4;
    float fVar5 = sqrtf(0.0f);
    float fVar4 = gD44a_8a32dc;
    if (fVar5 <= (float)gD44a_8a3248) {
        fVar4 = fVar5;
    }
    char len = (char)(int)floorf(fVar4 + 0.5f);
    if (len == '\0') {
        len = 1;
    }
    *(char*)(gD44a_9e76f4[param_5] + *param_6) = len;
    *(unsigned char*)(gD44a_9e7814[param_5] + *param_6) = 0;
    unsigned char* pbVar2 = (unsigned char*)(gD44a_9e7394[param_5] + 0x18 + param_2 * 0x1c);
    unsigned char bVar3 = *pbVar2;
    *pbVar2 = ((bVar3 + 1) ^ bVar3) & 0xf ^ bVar3;
    *param_6 = *param_6 + 1;
}

// 0x454fc0
void CUnk_unit_44a000::Func_454fc0(unsigned short* param_2, unsigned int param_3, unsigned int param_4) {
    int param_1 = (intptr_t)this;
    *param_2 = 0xffff;
    unsigned int uVar2 = param_3 & 0xffff;
    // param_4 is read as two words in memory (the original does the same)
    unsigned short* w4 = (unsigned short*)&param_4;
    if ((*(int*)(param_1 + 0x804 + uVar2 * 4) != 0) &&
        (*(int*)(param_1 + 0x804 + w4[0] * 4) != 0)) {
        int iVar3 = 0;
        while (true) {
            short* psVar1 = (short*)(gD44a_9e74d4[uVar2] +
                                     (*(short*)(gD44a_9e7294[uVar2] + 0x10 + (param_3 >> 16) * 0x1c) + iVar3) * 4);
            if ((*psVar1 == (short)w4[0]) && (psVar1[1] == (short)w4[1])) break;
            iVar3 = iVar3 + 1;
        }
        *param_2 = *(unsigned short*)(gD44a_9e7834[uVar2] +
                                      (*(short*)(gD44a_9e7294[uVar2] + 0x10 + (param_3 >> 16) * 0x1c) + iVar3) * 2);
    }
}

// 0x455d20
// thiscall on the path finder (this goes straight on to 0x455230): whether the path from a to b is shorter than
// gD44a_8a2228; the type slot (+0x14) receives the distance (a union here)
int __fastcall Func_455d20(CPathFind* self, int, float ax, float ay, float az, int type, float bx, float by, float bz) {
    union {
        int i;
        float f;
    } td;
    td.i = type;
    CVector a = {ax, ay, az};
    CVector b = {bx, by, bz};
    self->DoPathSearch(td.i, a, 0xffff, b, 0, &gD44a_9e6a68, 0, &td.f, gD44a_8a1f30, 0, gD44a_8a24c8, 0, gD44a_914840, 0, 0);
    return td.f < gD44a_8a2228;
}

// 0x455ff0
void CUnk_unit_44a000::Func_455ff0(unsigned short* param_2) {
    int param_1 = (intptr_t)this;
    if (param_2 != 0) {
        *param_2 = 0xffff;
    }
    if (gD44a_9e651c != 0) {
        char cVar7 = (char)gD44a_9e69e0 + 'd';
        if (0 < gD44a_9e6518) {
            cVar7 = *(char*)(*(int*)(param_1 + 0x804 + (unsigned int)gS_9ef5bc[0].field_0 * 4) + 0x17 +
                             (unsigned int)gD44a_9ef5be * 0x1c);
        }
        *(unsigned int*)(param_1 + 0x3548 + gD44a_9e69e0 * 4) = gD44a_9e69e4;
        unsigned int uVar4 = FuncD44a_778660(gD44a_9e651c * 0x1c, 0);
        *(unsigned int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) = uVar4;
        int iVar8 = 0;
        if (0 < gD44a_9e651c) {
            int iVar9 = 0;
            do {
                float fVar1 = ((float*)gD44a_9e67e0)[iVar8];
                float fVar2 = ((float*)gD44a_9e66e0)[iVar8];
                CUnk_44a000_e1c* ent = (CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9);
                ent->field_8 = (unsigned short)(int)(((float*)gD44a_9e68e0)[iVar8] * gD44a_8a24b0);
                ent->field_a = (unsigned short)(int)(fVar1 * gD44a_8a24b0);
                ent->field_c = (unsigned short)(int)(fVar2 * gD44a_8a24b0);
                int iVar2 = gD44a_9e69e0;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->field_14 = (short)iVar8;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->field_12 = (short)iVar2 + 0x40;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->field_16 = 0;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->field_17 = cVar7;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f18_4 = 0;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f18_5 = 1;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f19_0 = 1;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f18_6 = 0;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f18_7 = 0;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f19_1 = 0;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f19_2 = gD44a_9e66a0[iVar8];
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f19_3 = 1;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f19_45 = 0;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f1a_lo = 0xf;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->f1a_hi = 0;
                ((CUnk_44a000_e1c*)(*(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4) + iVar9))->field_e = 0x7ffe;
                iVar8 = iVar8 + 1;
                iVar9 = iVar9 + 0x1c;
            } while (iVar8 < gD44a_9e651c);
        }
        iVar8 = gD44a_9e651c;
        int iVar9 = 0;
        if (0 < iVar8) {
            param_2 = (unsigned short*)gD44a_9e6520; // the dead parameter slot holds linkPtr in the original
            do {
                int iVar10 = 0;
                do {
                    if (-1 < ((char*)param_2)[iVar10]) {
                        int iVar5 = 0;
                        int iVar2 = ((char*)param_2)[iVar10] * 6;
                        bool found = false;
                        do {
                            if (gD44a_9e6520[iVar5 + iVar2] == (char)iVar9) {
                                found = true;
                                break;
                            }
                            iVar5 = iVar5 + 1;
                        } while (iVar5 < 6);
                        if (!found) {
                            iVar5 = 0;
                            do {
                                if (gD44a_9e6520[iVar5 + iVar2] < '\0') {
                                    gD44a_9e6520[iVar5 + iVar2] = (char)iVar9;
                                    break;
                                }
                                iVar5 = iVar5 + 1;
                            } while (iVar5 < 6);
                        }
                    }
                    iVar10 = iVar10 + 1;
                } while (iVar10 < 6);
                param_2 = (unsigned short*)((char*)param_2 + 6);
                iVar9 = iVar9 + 1;
            } while (iVar9 < iVar8);
        }
        iVar9 = 0;
        int local_14 = 0;
        if (0 < iVar8) {
            char* pcVar6 = gD44a_9e6521;
            do {
                if (-1 < pcVar6[-1]) iVar9++;
                if (-1 < pcVar6[0]) iVar9++;
                if (-1 < pcVar6[1]) iVar9++;
                if (-1 < pcVar6[2]) iVar9++;
                if (-1 < pcVar6[3]) iVar9++;
                if (-1 < pcVar6[4]) iVar9++;
                pcVar6 = pcVar6 + 6;
                iVar8 = iVar8 - 1;
                local_14 = iVar9;
            } while (iVar8 != 0);
        }
        iVar8 = local_14 + 0xc0;
        *(unsigned int*)(param_1 + 0xb44 + gD44a_9e69e0 * 4) = FuncD44a_778660(iVar8 * 4, 0);
        *(unsigned int*)(param_1 + 0xc64 + gD44a_9e69e0 * 4) = FuncD44a_778660(iVar8, 0);
        *(unsigned int*)(param_1 + 0xd84 + gD44a_9e69e0 * 4) = FuncD44a_778660(iVar8, 0);
        int local_8 = 0;
        int local_c = 0;
        if (0 < gD44a_9e651c) {
            int local_10 = 0;
            param_2 = (unsigned short*)gD44a_9e6520; // the dead parameter slot holds linkPtr in the original
            do {
                int base = *(int*)(param_1 + 0x904 + gD44a_9e69e0 * 4);
                *(unsigned short*)(base + 0x10 + local_10) = (unsigned short)local_8;
                unsigned char* pbVar1 = (unsigned char*)(base + 0x18 + local_10);
                *pbVar1 = *pbVar1 & 0xf0;
                iVar8 = 0;
                do {
                    if (-1 < ((char*)param_2)[iVar8]) {
                        Func_454b80((unsigned int)(gD44a_9e69e0 + 0x40), (char)local_c,
                                    (unsigned short)(gD44a_9e69e0 + 0x40), (unsigned short)((char*)param_2)[iVar8],
                                    gD44a_9e69e0, &local_8);
                    }
                    iVar8 = iVar8 + 1;
                } while (iVar8 < 6);
                param_2 = (unsigned short*)((char*)param_2 + 6);
                local_c = local_c + 1;
                local_10 = local_10 + 0x1c;
            } while (local_c < gD44a_9e651c);
        }
        for (iVar8 = local_14; iVar8 < local_14 + 0xc0; iVar8 = iVar8 + 1) {
            *(unsigned short*)(*(int*)(param_1 + 0xb44 + gD44a_9e69e0 * 4) + iVar8 * 4) = 0xffff;
        }
        *(int*)(param_1 + 0x10a4 + gD44a_9e69e0 * 4) = gD44a_9e651c;
        *(unsigned int*)(param_1 + 0x11c4 + gD44a_9e69e0 * 4) = 0;
        *(int*)(param_1 + 0x12e4 + gD44a_9e69e0 * 4) = gD44a_9e651c;
        *(unsigned int*)(param_1 + 0x1404 + gD44a_9e69e0 * 4) = 0;
        *(int*)(param_1 + 0x1524 + gD44a_9e69e0 * 4) = local_14;
        iVar8 = 0;
        if (0 < gD44a_9e6518) {
            do {
                unsigned int uVarA = *(unsigned int*)&gS_9ef5bc[iVar8];
                unsigned int uVarB = ((unsigned int)(unsigned short)g_9e64f8[iVar8] << 16) | (unsigned short)(gD44a_9e69e0 + 0x40);
                ((CBulkView_44a000*)this)->Func_451aa0(uVarB, uVarA);
                ((CBulkView_44a000*)this)->Func_451aa0(uVarA, uVarB);
                iVar8 = iVar8 + 1;
            } while (iVar8 < gD44a_9e6518);
        }
    }
    gD44a_9e6a88 = 0;
}

// 0x456d30
void CPathFind::Func_456d30(int area) {
    FuncD44a_57a7e0();
    sprintf(gD44a_bfe9b0, "data\\paths\\nodes%d.dat", area);
    unsigned int uVar1 = FuncD44a_821700(2, 1, gD44a_bfe9b0);
    LoadNodes((void*)uVar1, area);
    FuncD44a_821630(uVar1, 0);
    FuncD44a_57a810();
}

// 0x456e70
void Func_456e70(int param_1, char* param_2, float* param_3) {
    unsigned char local_44[12];
    int iVar5 = (int)(intptr_t)((CEntity*)(intptr_t)param_1)->GetColModel();
    float local_1c = *(float*)(iVar5 + 0x10) + (float)0.30000001192092896;
    iVar5 = (int)(intptr_t)((CEntity*)(intptr_t)param_1)->GetColModel();
    float local_20 = *(float*)(iVar5 + 4) - (float)0.30000001192092896;
    iVar5 = (int)(intptr_t)((CEntity*)(intptr_t)param_1)->GetColModel();
    float local_18 = *(float*)(iVar5 + 0xc) + (float)0.30000001192092896;
    if (*(int*)(param_1 + 0x14) == 0) {
        ((CPlaceable*)(intptr_t)param_1)->AllocateMatrix();
        ((CPlaceable*)(intptr_t)param_1)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)param_1)->m_matrix);
    }
    float* mat = *(float**)(param_1 + 0x14);
    float local_38 = mat[4];
    float local_34 = mat[5];
    float local_2c = mat[0];
    float local_28 = mat[1];
    float local_c = *param_3 - mat[12];
    float local_10 = param_3[1] - mat[13];
    float fVar1 = *(float*)(*(int*)(gD44a_b12818[*(short*)(param_1 + 0x22)] + 0x14) + 0x24);
    float* pfVar6 = ((float*)((CEntity*)(intptr_t)param_1)->GetBoundCentre((CVector*)local_44));
    if ((*param_3 <= *pfVar6 + fVar1) &&
        (param_3[1] <= pfVar6[1] + fVar1) &&
        (*pfVar6 - fVar1 <= *param_3 + (float)28.0) &&
        (pfVar6[1] - fVar1 <= param_3[1] + (float)28.0)) {
        float step = (float)0.699999988079071;
        for (int ix = 0; ix < 0x28; ix++) {
            for (int iy = 0; iy < 0x28; iy++) {
                if (*param_2 == '\0') {
                    float fVar3 = (float)ix * step + local_c;
                    float fVar4 = (float)iy * step + local_10;
                    float fVar2 = fabsf(fVar3 * local_2c + fVar4 * local_28);
                    if (fVar2 < local_18) {
                        fVar2 = fVar3 * local_38 + local_34 * fVar4;
                        if ((fVar2 < local_1c) && (local_20 < fVar2)) {
                            *param_2 = '\x01';
                        }
                    }
                }
                param_2 = param_2 + 0x10;
            }
        }
    }
}

// 0x457140
void Func_457140(unsigned int* param_1, char* param_2, float* param_3) {
    unsigned char local_4c[12];
    int* local_10 = (int*)*param_1;
    while (local_10 != 0) {
        CEntity* iVar6 = (CEntity*)(intptr_t)(*local_10);
        local_10 = (int*)local_10[1];
        if ((*(unsigned short*)(((int)(intptr_t)iVar6) + 0x2c) != gD44a_c100c0) && ((*(unsigned char*)(((int)(intptr_t)iVar6) + 0x1c) & 1) != 0)) {
            *(unsigned short*)(((int)(intptr_t)iVar6) + 0x2c) = gD44a_c100c0;
            int iVar4 = (intptr_t)((CEntity*)((int)(intptr_t)iVar6))->GetColModel();
            float local_24 = *(float*)(iVar4 + 0x10) + gD44a_8a2248;
            iVar4 = (intptr_t)((CEntity*)((int)(intptr_t)iVar6))->GetColModel();
            float local_28 = *(float*)(iVar4 + 4) - gD44a_8a2248;
            iVar4 = (intptr_t)((CEntity*)((int)(intptr_t)iVar6))->GetColModel();
            float local_20 = *(float*)(iVar4 + 0xc) + gD44a_8a2248;
            if (*(int*)(((int)(intptr_t)iVar6) + 0x14) == 0) {
                ((CPlaceable*)iVar6)->AllocateMatrix();
                ((CPlaceable*)iVar6)->m_placement.UpdateMatrix(((CPlaceable*)iVar6)->m_matrix);
            }
            float* mat = *(float**)(((int)(intptr_t)iVar6) + 0x14);
            float local_40 = mat[4];
            float local_3c = mat[5];
            float local_34 = mat[0];
            float local_30 = mat[1];
            float local_14 = *param_3 - mat[12];
            float local_18 = param_3[1] - mat[13];
            float fVar1 = *(float*)(*(int*)(gD44a_b12818[*(short*)(((int)(intptr_t)iVar6) + 0x22)] + 0x14) + 0x24);
            float* pfVar5 = ((float*)((CEntity*)iVar6)->GetBoundCentre((CVector*)local_4c));
            if ((*param_3 <= *pfVar5 + fVar1) &&
                (param_3[1] <= pfVar5[1] + fVar1) &&
                (*pfVar5 - fVar1 <= *param_3 + gD44a_8a3318) &&
                (pfVar5[1] - fVar1 <= param_3[1] + gD44a_8a3318)) {
                float step = (float)gD44a_8a2270;
                char* pcVar7 = param_2;
                for (int ix = 0; ix < 0x28; ix++) {
                    for (int iy = 0; iy < 0x28; iy++) {
                        if (*pcVar7 == '\0') {
                            float fVar2 = (float)ix * step + local_14;
                            float fVar3 = (float)iy * step + local_18;
                            float local_c = fabsf(fVar2 * local_34 + fVar3 * local_30);
                            if (local_c < local_20) {
                                float local_1c = fVar2 * local_40 + local_3c * fVar3;
                                if ((local_1c < local_24) && (local_28 < local_1c)) {
                                    *pcVar7 = '\x01';
                                }
                            }
                        }
                        pcVar7 = pcVar7 + 0x10;
                    }
                }
            }
        }
    }
}

// the body of the 0x457140 loop for one entity (param_1); starting from the entity's own col model
// 0x457450
void Func_457450(int param_1, char* param_2, float* param_3) {
    unsigned char local_48[12];
    float local_3c, local_38, local_30, local_2c, local_24, local_20, local_1c, local_14, local_10;
    if ((*(unsigned char*)(param_1 + 0x36) & 7) == 1) {
        int iVar4 = (intptr_t)((CEntity*)param_1)->GetColModel();
        local_20 = *(float*)(iVar4 + 0x10) + gD44a_8a2248;
        iVar4 = (intptr_t)((CEntity*)param_1)->GetColModel();
        local_24 = *(float*)(iVar4 + 4) - gD44a_8a2248;
        iVar4 = (intptr_t)((CEntity*)param_1)->GetColModel();
        local_1c = *(float*)(iVar4 + 0xc) + gD44a_8a2248;
        if (*(int*)(param_1 + 0x14) == 0) {
            ((CPlaceable*)param_1)->AllocateMatrix();
            ((CPlaceable*)param_1)->m_placement.UpdateMatrix(((CPlaceable*)param_1)->m_matrix);
        }
        local_3c = *(float*)(*(int*)(param_1 + 0x14) + 0x10);
        if (*(int*)(param_1 + 0x14) == 0) {
            ((CPlaceable*)param_1)->AllocateMatrix();
            ((CPlaceable*)param_1)->m_placement.UpdateMatrix(((CPlaceable*)param_1)->m_matrix);
        }
        local_38 = *(float*)(*(int*)(param_1 + 0x14) + 0x14);
        if (*(int*)(param_1 + 0x14) == 0) {
            ((CPlaceable*)param_1)->AllocateMatrix();
            ((CPlaceable*)param_1)->m_placement.UpdateMatrix(((CPlaceable*)param_1)->m_matrix);
        }
        local_30 = **(float**)(param_1 + 0x14);
        if (*(float**)(param_1 + 0x14) == 0) {
            ((CPlaceable*)param_1)->AllocateMatrix();
            ((CPlaceable*)param_1)->m_placement.UpdateMatrix(((CPlaceable*)param_1)->m_matrix);
        }
        local_2c = *(float*)(*(int*)(param_1 + 0x14) + 4);
        if (*(int*)(param_1 + 0x14) == 0) {
            ((CPlaceable*)param_1)->AllocateMatrix();
            ((CPlaceable*)param_1)->m_placement.UpdateMatrix(((CPlaceable*)param_1)->m_matrix);
        }
        local_10 = *param_3 - *(float*)(*(int*)(param_1 + 0x14) + 0x30);
        if (*(int*)(param_1 + 0x14) == 0) {
            ((CPlaceable*)param_1)->AllocateMatrix();
            ((CPlaceable*)param_1)->m_placement.UpdateMatrix(((CPlaceable*)param_1)->m_matrix);
        }
        local_14 = param_3[1] - *(float*)(*(int*)(param_1 + 0x14) + 0x34);
        float fVar1 = *(float*)(*(int*)(gD44a_b12818[*(short*)(param_1 + 0x22)] + 0x14) + 0x24);
        float* pfVar6 = ((float*)((CEntity*)(intptr_t)param_1)->GetBoundCentre((CVector*)local_48));
        if ((*param_3 <= *pfVar6 + fVar1) &&
            (fVar1 = *(float*)(*(int*)(gD44a_b12818[*(short*)(param_1 + 0x22)] + 0x14) + 0x24),
             param_3[1] <= ((float*)((CEntity*)(intptr_t)param_1)->GetBoundCentre((CVector*)local_48))[1] + fVar1) &&
            (fVar1 = *(float*)(*(int*)(gD44a_b12818[*(short*)(param_1 + 0x22)] + 0x14) + 0x24),
             *((float*)((CEntity*)(intptr_t)param_1)->GetBoundCentre((CVector*)local_48)) - fVar1 <= *param_3 + gD44a_8a3318) &&
            (fVar1 = *(float*)(*(int*)(gD44a_b12818[*(short*)(param_1 + 0x22)] + 0x14) + 0x24),
             ((float*)((CEntity*)(intptr_t)param_1)->GetBoundCentre((CVector*)local_48))[1] - fVar1 <= param_3[1] + gD44a_8a3318)) {
            int ix = 0;
            float step = (float)gD44a_8a2270;
            int outer = 0x28;
            do {
                param_1 = 0;
                int inner = 0x28;
                do {
                    if (*param_2 == '\0') {
                        float fVar3 = (float)ix * step + local_10;
                        float fVar4 = (float)param_1 * step + local_14;
                        float fVar2 = fVar3 * local_30 + fVar4 * local_2c;
                        if (fVar2 < 0.0f)
                            fVar2 = -fVar2;
                        if ((fVar2 < local_1c) && ((fVar2 = fVar3 * local_3c + local_38 * fVar4), fVar2 < local_20) &&
                            (local_24 < fVar2)) {
                            *param_2 = '\x01';
                        }
                    }
                    param_1++;
                    param_2 += 0x10;
                    inner--;
                } while (inner != 0);
                ix++;
                outer--;
            } while (outer != 0);
        }
    }
}

// 0x457720
void Func_457720(unsigned int* param_1, char* param_2, float* param_3) {
    unsigned char local_4c[12];
    int* local_10 = (int*)*param_1;
    while (local_10 != 0) {
        CEntity* iVar6 = (CEntity*)(intptr_t)(*local_10);
        local_10 = (int*)local_10[1];
        if ((*(unsigned short*)(((int)(intptr_t)iVar6) + 0x2c) != gD44a_c100c0) && ((*(unsigned char*)(((int)(intptr_t)iVar6) + 0x1c) & 1) != 0)) {
            *(unsigned short*)(((int)(intptr_t)iVar6) + 0x2c) = gD44a_c100c0;
            if ((*(unsigned char*)(((int)(intptr_t)iVar6) + 0x36) & 7) == 1) {
                int iVar4 = (intptr_t)((CEntity*)((int)(intptr_t)iVar6))->GetColModel();
                float local_24 = *(float*)(iVar4 + 0x10) + 0.30000001192092896;
                iVar4 = (intptr_t)((CEntity*)((int)(intptr_t)iVar6))->GetColModel();
                float local_28 = *(float*)(iVar4 + 4) - 0.30000001192092896;
                iVar4 = (intptr_t)((CEntity*)((int)(intptr_t)iVar6))->GetColModel();
                float local_20 = *(float*)(iVar4 + 0xc) + 0.30000001192092896;
                if (*(int*)(((int)(intptr_t)iVar6) + 0x14) == 0) {
                    ((CPlaceable*)iVar6)->AllocateMatrix();
                    ((CPlaceable*)iVar6)->m_placement.UpdateMatrix(((CPlaceable*)iVar6)->m_matrix);
                }
                float* mat = *(float**)(((int)(intptr_t)iVar6) + 0x14);
                float local_40 = mat[4];
                float local_3c = mat[5];
                float local_34 = mat[0];
                float local_30 = mat[1];
                float local_14 = *param_3 - mat[12];
                float local_18 = param_3[1] - mat[13];
                float fVar1 = *(float*)(*(int*)(gD44a_b12818[*(short*)(((int)(intptr_t)iVar6) + 0x22)] + 0x14) + 0x24);
                float* pfVar5 = ((float*)((CEntity*)iVar6)->GetBoundCentre((CVector*)local_4c));
                if ((*param_3 <= *pfVar5 + fVar1) &&
                    (param_3[1] <= pfVar5[1] + fVar1) &&
                    (*pfVar5 - fVar1 <= *param_3 + 28.0) &&
                    (pfVar5[1] - fVar1 <= param_3[1] + 28.0)) {
                    float step = (float)0.699999988079071;
                    char* pcVar7 = param_2;
                    for (int ix = 0; ix < 0x28; ix++) {
                        for (int iy = 0; iy < 0x28; iy++) {
                            if (*pcVar7 == '\0') {
                                float fVar2 = (float)ix * step + local_14;
                                float fVar3 = (float)iy * step + local_18;
                                float local_c = fabsf(fVar2 * local_34 + fVar3 * local_30);
                                if (local_c < local_20) {
                                    float local_1c = fVar2 * local_40 + local_3c * fVar3;
                                    if ((local_1c < local_24) && (local_28 < local_1c)) {
                                        *pcVar7 = '\x01';
                                    }
                                }
                            }
                            pcVar7 = pcVar7 + 0x10;
                        }
                    }
                }
            }
        }
    }
}

// 0x457a40
unsigned int Func_457a40(char param_1, float param_2, float param_3, float param_4, float param_5, float param_6,
                         float param_7, int param_8, short* param_9, short param_10) {
    unsigned char grid[0x28 * 0x28 * 0x10];
    unsigned char buckets[0x1a0 * 16 + 8];
    unsigned char** bucketPtrs = (unsigned char**)(buckets + 8);
    float origin[3];

    float d1 = param_5 - param_2;
    *param_9 = 0;
    float d2 = param_6 - param_3;
    float d3 = param_7 - param_4;
    float fVar3 = d1 < 0 ? -d1 : d1;
    float fVar4 = d2 < 0 ? -d2 : d2;
    float dz = d3 < 0 ? -d3 : d3;
    if ((fVar3 <= 23.800001f) && (fVar4 <= 23.800001f) && (dz <= 23.800001f)) {
        float half = (float)0.5;
        origin[0] = (param_5 + param_2) * half - (float)14.0;
        origin[1] = (param_6 + param_3) * half - (float)14.0;
        origin[2] = (param_4 + param_7) * half - (float)0.0;
        float maxX = origin[0] + (float)28.0;
        float maxY = origin[1] + (float)28.0;
        unsigned short uVar5 = (unsigned short)FuncD44a_853e30();
        unsigned short uVar6 = (unsigned short)FuncD44a_853e30();
        unsigned short uVar7 = (unsigned short)FuncD44a_853e30();
        unsigned short uVar8 = (unsigned short)FuncD44a_853e30();
        if ((uVar5 != uVar7) || (uVar6 != uVar8)) {
            for (short sVar15 = 0; sVar15 < 0x28; sVar15++) {
                for (short sVar14 = 0; sVar14 < 0x28; sVar14++) {
                    unsigned char* cell = grid + (sVar15 * 0x28 + sVar14) * 0x10;
                    cell[0] = 0;
                    cell[1] = (unsigned char)sVar15;
                    cell[2] = (unsigned char)sVar14;
                    *(unsigned short*)(cell + 4) = 0x7fff;
                }
            }
            if (gD44a_c100c0 < 0xffff) {
                gD44a_c100c0 = gD44a_c100c0 + 1;
            } else {
                FuncD44a_57c660();
                gD44a_c100c0 = 1;
            }
            FuncD44a_853c10((double)(origin[0] / (float)50.0 + (float)60.0));
            int minSecX = (int)FuncD44a_853e30();
            if (minSecX < 0) minSecX = 0;
            FuncD44a_853c10((double)(origin[1] / (float)50.0 + (float)60.0));
            int minSecY = (int)FuncD44a_853e30();
            if (minSecY < 0) minSecY = 0;
            FuncD44a_853c10((double)(maxX / (float)50.0 + (float)60.0));
            int maxSecX = (int)FuncD44a_853e30();
            if (0x76 < maxSecX) maxSecX = 0x77;
            FuncD44a_853c10((double)(maxY / (float)50.0 + (float)60.0));
            int maxSecY = (int)FuncD44a_853e30();
            if (0x76 < maxSecY) maxSecY = 0x77;
            if (param_1 != '\x01') {
                for (int sy = minSecY; sy <= maxSecY; sy++) {
                    for (int sx = minSecX; sx <= maxSecX; sx++) {
                        int iVar11 = (sx & 0xf) + (sy & 0xf) * 0x10;
                        Func_457140(gD44a_c2c5f0 + iVar11 * 3, (char*)grid, origin);
                        Func_457140(gD44a_c2c5f8 + iVar11 * 3, (char*)grid, origin);
                    }
                }
            }
            for (int i = 0; i < 0x1a0; i++) {
                bucketPtrs[i * 4] = 0;
                bucketPtrs[i * 4 + 1] = 0;
            }
            unsigned char* startCell = grid + ((int)(short)uVar6 + (short)uVar5 * 0x28) * 0x10;
            int endIdx = (int)(short)uVar8 + (short)uVar7 * 0x28;
            unsigned char* endCell = grid + endIdx * 0x10;
            *endCell = 0;
            *(unsigned short*)(endCell + 4) = 0;
            bucketPtrs[0] = endCell;
            *(int*)(endCell + 8) = 0;
            *(int*)(endCell + 12) = (intptr_t)buckets;
            int distIdx = 0;
            int cost = 5;
            while (true) {
                for (unsigned char* puVar2 = bucketPtrs[distIdx * 4]; puVar2 != 0; puVar2 = *(unsigned char**)(puVar2 + 8)) {
                    if (puVar2 == startCell) {
                        *param_9 = 0;
                        if (startCell == endCell) {
                            return 1;
                        }
                        float step = (float)0.699999988079071;
                        unsigned char* cur = startCell;
                        while (*param_9 < param_10) {
                            unsigned char* next = 0;
                            short curCost = *(short*)(cur + 4);
                            if ((0 < (char)cur[1]) && (*(short*)(cur - 0x27c) + 5 == (int)curCost)) {
                                next = cur - 0x280;
                            } else if (((char)cur[1] < 0x27) && (*(short*)(cur + 0x284) + 5 == (int)curCost)) {
                                next = cur + 0x280;
                            } else if ((0 < (char)cur[2]) && (*(short*)(cur - 0xc) + 5 == (int)curCost)) {
                                next = cur - 0x10;
                            } else if (((char)cur[2] < 0x27) && (*(short*)(cur + 0x14) + 5 == (int)curCost)) {
                                next = cur + 0x10;
                            } else if ((0 < (char)cur[1]) && (0 < (char)cur[2]) && (*(short*)(cur - 0x28c) + 7 == (int)curCost)) {
                                next = cur - 0x290;
                            } else if ((0 < (char)cur[1]) && ((char)cur[2] < 0x27) && (*(short*)(cur - 0x26c) + 7 == (int)curCost)) {
                                next = cur - 0x270;
                            } else if (((char)cur[1] < 0x27) && (0 < (char)cur[2]) && (*(short*)(cur + 0x274) + 7 == (int)curCost)) {
                                next = cur + 0x270;
                            } else if (((char)cur[1] < 0x27) && ((char)cur[2] < 0x27) && (*(short*)(cur + 0x294) + 7 == (int)curCost)) {
                                next = cur + 0x290;
                            }
                            if (next == 0) break;
                            int outIdx = (int)*param_9;
                            *(float*)(param_8 + outIdx * 0xc) = origin[0] + (float)(int)(char)next[1] * step;
                            *(float*)(param_8 + outIdx * 0xc + 4) = origin[1] + (float)(int)(char)next[2] * step;
                            *(float*)(param_8 + outIdx * 0xc + 8) = origin[2];
                            *param_9 = *param_9 + 1;
                            cur = next;
                            if (cur == endCell) {
                                return 1;
                            }
                        }
                        return 1;
                    }
                    if ('\0' < (char)puVar2[1]) {
                        FuncD44a_456e00(puVar2 - 0x280, cost, buckets);
                        if ('\0' < (char)puVar2[2]) FuncD44a_456e00(puVar2 - 0x290, cost + 2, buckets);
                        if ((char)puVar2[2] < 0x27) FuncD44a_456e00(puVar2 - 0x270, cost + 2, buckets);
                    }
                    if ((char)puVar2[1] < 0x27) {
                        FuncD44a_456e00(puVar2 + 0x280, cost, buckets);
                        if ('\0' < (char)puVar2[2]) FuncD44a_456e00(puVar2 + 0x270, cost + 2, buckets);
                        if ((char)puVar2[2] < 0x27) FuncD44a_456e00(puVar2 + 0x290, cost + 2, buckets);
                    }
                    if ('\0' < (char)puVar2[2]) FuncD44a_456e00(puVar2 - 0x10, cost, buckets);
                    if ((char)puVar2[2] < 0x27) FuncD44a_456e00(puVar2 + 0x10, cost, buckets);
                }
                if ((short)cost == 0x1a3) break;
                distIdx = distIdx + 1;
                cost = cost + 1;
            }
        }
        return 0;
    }
    return 0;
}

// 0x4582f0
bool CUnk_unit_44a000::Func_4582f0(float param_2, float param_3, float) {
    int* param_1 = (int*)this;
    int iVar3 = 0;
    if (0 < *param_1) {
        float* pfVar2 = (float*)(param_1 + 3);
        do {
            if ((param_2 == pfVar2[-1]) && (param_3 == *pfVar2)) {
                return 1;
            }
            iVar3 = iVar3 + 1;
            pfVar2 = pfVar2 + 0xd;
        } while (iVar3 < *param_1);
    }
    return 0;
}

struct Row13_458340 {
    int v[13];
}; // 0x34-byte record swapped by Func_458340

// 0x458340
int CUnk_unit_44a000::Func_458340(float param_2, float param_3) {
    int* param_1 = (int*)this;
    float local_c = gD44a_8a24c8;
    int iVar2 = param_1[1];
    int iVar4 = -1;
    if (iVar2 < *param_1) {
        float* local_8 = (float*)(param_1 + iVar2 * 0xd + 3);
        do {
            float dx = local_8[-1] - param_2;
            float dy = *local_8 - param_3;
            float dist = sqrtf(dx * dx + dy * dy);
            if (dist < local_c) {
                local_c = dist;
                iVar4 = iVar2;
            }
            local_8 = local_8 + 0xd;
            iVar2 = iVar2 + 1;
        } while (iVar2 < *param_1);
    }
    param_1[iVar4 * 0xd + 0xd] = 3;
    iVar2 = param_1[1];
    Row13_458340 tmp = *(Row13_458340*)(param_1 + iVar2 * 0xd + 2);
    *(Row13_458340*)(param_1 + iVar2 * 0xd + 2) = *(Row13_458340*)(param_1 + iVar4 * 0xd + 2);
    *(Row13_458340*)(param_1 + iVar4 * 0xd + 2) = tmp;
    param_1[1] = param_1[1] + 1;
    return param_1[1] - 1;
}

// 0x458620
int CUnk_unit_44a000::Func_458620(const float* pos) {
    int* param_1 = (int*)this;
    int iVar1 = *param_1;
    float local_8 = gD44a_8a24f0;
    int iVar4 = 0;
    int local_c = -1;
    if (0 < iVar1) {
        float* piVar3 = (float*)(param_1 + 3);
        do {
            if (*(int*)(((intptr_t)gD44a_9ef628 - (intptr_t)param_1) + (intptr_t)piVar3) == 0) {
                float d[3];
                d[0] = piVar3[-1] - pos[0];
                d[1] = piVar3[0] - pos[1];
                d[2] = 0.0f;
                float fVar5 = sqrt(d[1] * d[1] + d[0] * d[0] + d[2] * d[2]);
                if (fVar5 < local_8) {
                    local_c = iVar4;
                    local_8 = fVar5;
                }
            }
            iVar4 = iVar4 + 1;
            piVar3 = piVar3 + 0xd;
        } while (iVar4 < iVar1);
    }
    return local_c;
}

// 0x4586d0
void CUnk_unit_44a000::Func_4586d0() {
    int iVar8 = (int)FuncD44a_560ee0(0xffffffff);
    CPlayerInfo* curPlayer = (CPlayerInfo*)gPlayers[gPlayerIndex_44c9];
    if ((gD44a_9ef5ed != '\0') && (gD44a_9ef5f4 < gD44a_c0fd74)) {
        curPlayer->Func_561590(0, 1e+04f);
        gCam_44a.Func_5188d0();
        gD44a_9ef5ed = '\0';
        gD44a_9ef5f0 = 0;
        int iVar9 = FuncD44a_4e07c0(*(unsigned int*)(iVar8 + 0x18), 0x93);
        if ((iVar9 == 0) || (*(float*)(iVar9 + 0x18) <= 0.5f)) {
            iVar9 = FuncD44a_550530(0);
            *(unsigned short*)(iVar9 + 0x10e) = *(unsigned short*)(iVar9 + 0x10e) & 0xffbf;
            if (*(int*)(iVar8 + 0x530) == 0x13) {
                ((CPed*)(intptr_t)iVar8)->SetPedState(1);
            }
        } else {
            iVar9 = FuncD44a_4de870(*(unsigned int*)(iVar8 + 0x18), 0, 0x92, 8.0f);
            *(unsigned short*)(iVar9 + 0x2e) = *(unsigned short*)(iVar9 + 0x2e) & 0xfffb;
            ((CAnimAssoc_44a*)(intptr_t)iVar9)->Func_4d8e10((void*)FuncD44a_458260, iVar8);
        }
    }
    int iVar9 = (int)FuncD44a_560da0(0xffffffff, 0);
    bool bVar6;
    float local_10;
    float fVar1;
    if (iVar9 == 0) {
        bVar6 = true;
        int mat = *(int*)(iVar8 + 0x14);
        float* pos = (mat == 0) ? (float*)(iVar8 + 4) : (float*)(mat + 0x30);
        local_10 = pos[0];
        fVar1 = pos[1];
    } else {
        bVar6 = false;
        int mat = *(int*)(iVar9 + 0x14);
        float* pos = (mat == 0) ? (float*)(iVar9 + 4) : (float*)(mat + 0x30);
        local_10 = pos[0];
        fVar1 = pos[1];
    }
    int local_1c = 0;
    if (0 < this->field_4) {
        int* piVar12 = (int*)((intptr_t)this + 0x30);
        do {
            if ((char)piVar12[2] == '\0') {
                if (((unsigned int)*(unsigned short*)(*piVar12 + 0x20) + gD44a_c0fd40 & 0xf) == 0) {
                    float* pfVar11 = (gD44a_bfc45c == 0) ? gD44a_bfc44c : (float*)(gD44a_bfc45c + 0x30);
                    float dx = pfVar11[0] - *(float*)&piVar12[-10];
                    float dy = pfVar11[1] - *(float*)&piVar12[-9];
                    if (dx * dx + dy * dy < (float)6400.0) {
                        *(unsigned char*)(piVar12 + 2) = 1;
                    }
                }
            } else {
                switch (piVar12[1]) {
                    case 4:
                    case 5:
                    case 6: {
                        if ((gD44a_9ef5ec == '\0') && (((gD44a_c0fd74 / 0x758) & 1) != 0)) {
                            unsigned int uStack_14 = (unsigned int)FuncD44a_853e0c() & 0x3ff;
                            int obj = *piVar12;
                            if (*(int*)(obj + 0x14) == 0) {
                                ((CPlaceable*)(intptr_t)obj)->AllocateMatrix();
                                ((CPlaceable*)(intptr_t)obj)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)obj)->m_matrix);
                            }
                            *(float*)(*(int*)(obj + 0x14) + 0x28) =
                                (float)uStack_14 / (float)16000.0 + (float)1.0;
                        } else {
                            int obj = *piVar12;
                            if (*(int*)(obj + 0x14) == 0) {
                                ((CPlaceable*)(intptr_t)obj)->AllocateMatrix();
                                ((CPlaceable*)(intptr_t)obj)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)obj)->m_matrix);
                            }
                            *(float*)(*(int*)(obj + 0x14) + 0x28) = 1.0f;
                        }
                        int rwObj = *(int*)(*piVar12 + 0x18);
                        if (rwObj != 0) {
                            int frame = *(int*)(rwObj + 4) + 0x10;
                            CPlaceable* po = (CPlaceable*)(intptr_t)*piVar12;
                            if (po->m_matrix == 0) {
                                po->m_placement.UpdateRwMatrix((float*)(intptr_t)frame);
                            } else {
                                po->m_matrix->UpdateRwMatrix((float*)(intptr_t)frame);
                            }
                        }
                        ((CEntity*)(intptr_t)*piVar12)->UpdateRwFrame();
                        if (bVar6 && (gD44a_9ef5ec == '\0') && (((CPed*)(intptr_t)iVar8)->Func_5ff670() != '\0')) {
                            float fVar4 = local_10 - *(float*)&piVar12[-10];
                            if (fabsf(fVar4) < 1.0f) {
                                float fVar5 = fVar1 - *(float*)&piVar12[-9];
                                if (fabsf(fVar5) < 1.0f) {
                                    int c1 = (int)(intptr_t)((CPlaceable*)(intptr_t)*piVar12)->GetMatrix();
                                    int c2 = (int)(intptr_t)((CPlaceable*)(intptr_t)*piVar12)->GetMatrix();
                                    float fVar2 = *(float*)(c2 + 0x14);
                                    float fVar3 = *(float*)(c1 + 0x10);
                                    CVector2D_44a_mag mv = {fVar4, fVar5};
                                    float fVar13 = mv.Magnitude();
                                    if ((fVar3 * fVar4 + fVar2 * fVar5) / fVar13 < (float)-0.8500000238418579) {
                                        int obj = *piVar12;
                                        int mat = *(int*)(obj + 0x14);
                                        float* pos = (mat == 0) ? (float*)(obj + 4) : (float*)(mat + 0x30);
                                        float ang = FuncD44a_54cbd0(local_10 - pos[0], fVar1 - pos[1]) + (float)1.5707963705062866;
                                        if ((float)6.2831854820251465 < ang) {
                                            ang = ang - (float)6.2831854820251465;
                                        }
                                        *(float*)(iVar8 + 0x558) = ang;
                                        *(float*)(iVar8 + 0x55c) = ang;
                                        ((CPlaceable*)(intptr_t)iVar8)->SetHeading(ang);
                                        ((CPed*)(intptr_t)iVar8)->SetPedState(0x13);
                                        int pad = FuncD44a_550530(0);
                                        *(unsigned short*)(pad + 0x10e) = *(unsigned short*)(pad + 0x10e) | 0x40;
                                        gCam_44a.Func_5188c0();
                                        curPlayer->Func_561590(1, 1e+04f);
                                        int assoc = FuncD44a_4de870(*(unsigned int*)(iVar8 + 0x18), 0, 0x91, 4.0f);
                                        ((CAnimAssoc_44a*)(intptr_t)assoc)->Func_4d8e10((void*)FuncD44a_458160, (int)(intptr_t)(piVar12 - 10));
                                        gD44a_9ef5ec = '\x01';
                                        gD44a_9ef5e8 = iVar8;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    case 8:
                        if (60000 < gD44a_c0fd74 - (unsigned int)piVar12[-1]) {
                            piVar12[1] = 6;
                        }
                        break;
                    case 9: {
                        if (((gD44a_c0fd74 / 0x758) & 1) == 0) {
                            int obj = *piVar12;
                            if (*(int*)(obj + 0x14) == 0) {
                                ((CPlaceable*)(intptr_t)obj)->AllocateMatrix();
                                ((CPlaceable*)(intptr_t)obj)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)obj)->m_matrix);
                            }
                            *(float*)(*(int*)(obj + 0x14) + 0x28) = 1.0f;
                        } else {
                            unsigned int uStack_14 = (unsigned int)FuncD44a_853e0c() & 0x3ff;
                            int obj = *piVar12;
                            if (*(int*)(obj + 0x14) == 0) {
                                ((CPlaceable*)(intptr_t)obj)->AllocateMatrix();
                                ((CPlaceable*)(intptr_t)obj)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)obj)->m_matrix);
                            }
                            *(float*)(*(int*)(obj + 0x14) + 0x28) =
                                (float)uStack_14 / (float)16000.0 + (float)1.0;
                        }
                        int rwObj = *(int*)(*piVar12 + 0x18);
                        if (rwObj != 0) {
                            int frame = *(int*)(rwObj + 4) + 0x10;
                            CPlaceable* po = (CPlaceable*)(intptr_t)*piVar12;
                            if (po->m_matrix != 0) {
                                po->m_matrix->UpdateRwMatrix((float*)(intptr_t)frame);
                                ((CEntity*)(intptr_t)*piVar12)->UpdateRwFrame();
                                break;
                            }
                            po->m_placement.UpdateRwMatrix((float*)(intptr_t)frame);
                        }
                        ((CEntity*)(intptr_t)*piVar12)->UpdateRwFrame();
                        break;
                    }
                }
                float* pfVar11 = (gD44a_bfc45c == 0) ? gD44a_bfc44c : (float*)(gD44a_bfc45c + 0x30);
                float dx = pfVar11[0] - *(float*)&piVar12[-10];
                float dy = pfVar11[1] - *(float*)&piVar12[-9];
                if (1e+04f < dx * dx + dy * dy) {
                    *(unsigned char*)(piVar12 + 2) = 0;
                }
            }
            local_1c = local_1c + 1;
            piVar12 = piVar12 + 0xd;
        } while (local_1c < this->field_4);
    }
}
