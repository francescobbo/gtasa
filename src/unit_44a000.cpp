#include "StaticObjects.h"
#include "Placeable.h"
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
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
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
// The path finder at 0x9e6a90 (fields by offset, per area 0..63: nodes +0x804, +0x924, +0xa44, +0xb64,
// +0xc84, +0xda4; counts: nodes +0xfa4, vehicle nodes +0x10c4, +0x11e4, +0x1304, links +0x1424).
// Node: 0x1c bytes, compressed position (shorts, 1/8 m) at +8, flags +0x18 (bit 5) / +0x19 (bit 0).
struct CPathNode_456 { CVector GetPos(); }; // 0x421b80 (out of line in the pending 421b80.cpp: CPathNode_421)
// a node address (area, node index); returned through a hidden pointer, so not POD (user ctor)
struct CNodeAddress_456 {
    CNodeAddress_456() {}
    unsigned short area, node;
};
struct CPathFind_456 {
    void UnloadAll();
    void SwitchNodesInBox(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int area, int c); // 0x4565b0
    void LoadNodes(void* stream, int area);                                // 0x456780
    void UpdateStreaming(char force);                                      // 0x454630
    void AddLaneOffset(unsigned a, unsigned b, short lanes, float* x, float* y); // 0x451390
    CVector* GetNodePositionWithLane(CVector* out, unsigned addr, short lanes);  // 0x454540
    float DistToNodeLinks(const char* node, CVector pos);                        // 0x452d50
    void FindNodeClosestInArea(unsigned short* out, unsigned short area, CVector pos, unsigned char type, float* best, char a, char b, unsigned char c, int unused); // 0x452e80
    CNodeAddress_456 FindNodeClosestToCoors(CVector pos, unsigned char type, float maxDist, bool a, bool unused, bool b, bool c, bool noInteriors); // 0x453020
    void FindNthNodesClosestToCoors(CVector pos, unsigned char type, int n, unsigned* out, float maxDist, char a, int unused, unsigned char c, char noInteriors); // 0x453540
    void SwitchRoadsInArea(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int c); // 0x456a60
    bool Func_450ce0(char* node);                                          // 0x450ce0
    void FindNodePairClosestToCoors(float x, float y, float z, unsigned* first, unsigned* second, char a); // 0x455dc0
    float CalcRoadDensity(float x, float y); // 0x452b10
    void DoPathSearch(int type, CVector a, unsigned aNode, CVector b, unsigned* outNodes, short* outCount, int maxNodes, float* outDist, float maxDist, unsigned* bNode, float maxSteps, char checkLanes, unsigned forbidden, char anyDir, char water); // 0x455230
    void ComputeRoute(int type, CVector* a, CVector* b, unsigned* aNode, int* route); // 0x4564e0
    void TrimRouteStart(CVector position, unsigned* route, short* count);
    void UnLoadNodes(int area); // 0x4509e0
    bool Func_4549a0(CVector pos, float radius); // 0x4549a0
    bool LinkFlag2_450d70(unsigned a, unsigned b); // 0x450d70
    bool LinkFlag1_4510d0(unsigned a, unsigned b); // 0x4510d0
    void FindNextNodeWandering(unsigned type, float x, float y, float z, unsigned* cur, unsigned* next, unsigned char heading, char* dir); // 0x4557c0
    bool GeneratePedCreationCoors(float px, float py, float minR, float maxR, float minOff, float maxOff, CVector* out, int* nodeA, int* nodeB, float* t, bool anyNodes, int cam); // 0x452280
    void Func_455ef0(char* node, char** next1, char** next2, int off, int restore); // 0x455ef0
    int  Func_454000(char* node); // 0x454000
    CNodeAddress_456 FindNodeClosestToCoorsFavourDirection(CVector pos, int type, float dirX, float dirY); // 0x4537e0
    char* NodesOf(int area) { return *(char**)((char*)this + 0x804 + area * 4); }
    int& Count(int off, int area) { return *(int*)((char*)this + off + area * 4); }
};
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
    bool IsEntityEntirelyInside3D(CEntity* e, float margin);  // 0x44bc40
    bool IsStaticPlayerCarEntirelyInside();                   // 0x44dbe0
    void Update(int index);                                   // 0x44dfa0
    bool IsPointInside(CVector p);                            // 0x44b600
    void RemoveWreckedOrTippedCarsInside();                   // 0x44cdf0
    void RemoveWreckedCarsInside();                           // 0x44cec0
    void Func_44b210(char* storedCars);                       // 0x44b210
    bool Func_44b420(char* storedCars);                       // 0x44b420
    bool Func_44b490(char* storedCars);                       // 0x44b490
    bool Func_44bf80(char* v);                                // 0x44bf80
    bool IsCarTooBig(char* v, float margin);                  // 0x44c100
    bool Func_44c1b0(char* except);                           // 0x44c1b0
    void Func_44c2d0(char* v);                                // 0x44c2d0
    bool Func_44c590();                                       // 0x44c590
    int  Func_44c690(char* v);                                // 0x44c690
    void Func_44c720();                                       // 0x44c720
    void Func_44c9c0(char* storedCars, int a);                // 0x44c9c0
    void Func_44cb10(char* storedCars, int a);                // 0x44cb10
    void Func_44d210(char** car1, char** car2);               // 0x44d210
    bool Func_44da00();                                       // 0x44da00
    bool Func_44daf0();                                       // 0x44daf0
    bool Func_44dd90();                                       // 0x44dd90
    float f[0x36];
};
static inline CVector* PosOf_44b(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
struct CEntityCol_44b { char* GetColModel(); }; // 0x545010
char* FindPlayerVehicle_44b(int player, bool remote); // 0x560da0
CEntity* FindPlayerPed_44b(int player);                // 0x560ee0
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

struct CVehicle_44a8 { bool Func_70c4c0(); }; // 0x70c4c0
extern char gMsg_44a6[];          // 0x9e3aa4
extern unsigned gMsgStart_44a6;     // 0x9e3ab0
extern unsigned gMsgEnd_44a6;       // 0x9e3aac
extern int gMsgNum1_44a6;           // 0x9e3aa0
extern int gMsgNum2_44a6;           // 0x9e3a9c
extern unsigned gTimeInMs_44a6;     // 0xc0fd74
extern int gScreenWidth_44a6, gScreenHeight_44a6; // 0xca3db0, 0xca3db4
extern unsigned short gGxtBuf_44a6[]; // 0xca7c48
struct CText_44a6 { unsigned short* Get(const char* key); }; // 0x6cda20
extern CText_44a6 gText_44a6;       // 0x949960
struct CRGBA_72f340 { unsigned char r, g, b, a; CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a); }; // 0x72f340
struct CHudColours_44a6 { CRGBA_72f340* GetRGBA(CRGBA_72f340* out, unsigned char i); }; // 0x59c7a0
extern CHudColours_44a6 gHudColours_44a6; // 0xc3633c
void FontSetScale_44a6(float w, float h); // 0x736c00
void Font_736e80_44a6(int a);       // 0x736e80
void Font_736e90_44a6(int a, int b); // 0x736e90
void Font_736d80_44a6(float a);     // 0x736d80
void Font_736ef0_44a6(int a);       // 0x736ef0
void Font_736d30_44a6(int a);       // 0x736d30
void FontSetColor_44a6(CRGBA_72f340 c); // 0x736ca0
void Font_736e60_44a6(int a);       // 0x736e60
void Font_736db0_44a6(CRGBA_72f340 c); // 0x736db0
void InsertNumbersInString_44a6(const unsigned short* s, int a, int b, int c, int d, int e, int f, unsigned short* out); // 0x6cb9c0
void FontPrintString_44a6(float x, float y, const unsigned short* s); // 0x738180
// draws the current garage message (with up to two numbers) while it is due, else clears it
// 0x44a660
void PrintGarageMessages_44a660() {
    if (gTimeInMs_44a6 < gMsgStart_44a6 || gTimeInMs_44a6 >= gMsgEnd_44a6) {
        gMsg_44a6[0] = 0;
        return;
    }
    FontSetScale_44a6((float)((float)gScreenWidth_44a6 / 640.0 * 0.5), (float)((float)gScreenHeight_44a6 / 448.0 * 1.399999976158142));
    Font_736e80_44a6(1);
    Font_736e90_44a6(0, 0);
    Font_736d80_44a6((float)((float)gScreenWidth_44a6 - (float)gScreenWidth_44a6 / 640.0 * 230.0));
    Font_736ef0_44a6(0);
    Font_736d30_44a6(2);
    CRGBA_72f340 c(0, 0, 0, 0);
    FontSetColor_44a6(*gHudColours_44a6.GetRGBA(&c, 3));
    Font_736e60_44a6(2);
    Font_736db0_44a6(CRGBA_72f340(0, 0, 0, 0xff));
    const unsigned short* s;
    if (gMsgNum2_44a6 >= 0) {
        InsertNumbersInString_44a6(gText_44a6.Get(gMsg_44a6), gMsgNum1_44a6, gMsgNum2_44a6, -1, -1, -1, -1, gGxtBuf_44a6);
        s = gGxtBuf_44a6;
    } else if (gMsgNum1_44a6 >= 0) {
        InsertNumbersInString_44a6(gText_44a6.Get(gMsg_44a6), gMsgNum1_44a6, -1, -1, -1, -1, -1, gGxtBuf_44a6);
        s = gGxtBuf_44a6;
    } else
        s = gText_44a6.Get(gMsg_44a6);
    FontPrintString_44a6((float)(gScreenWidth_44a6 / 2), (float)((float)gScreenHeight_44a6 / 448.0 * 155.0), s);
}

// a respray garage takes the vehicle: not 0x70c4c0, not vehicle type 10 and not one of the models 0x197,
// 0x1a0, 0x1af, 0x1b5 (and -2)
// 0x44a890
bool CanBeResprayed_44a890(char* v) {
    if (((CVehicle_44a8*)v)->Func_70c4c0() || *(int*)(v + 0x594) == 10)
        return false;
    switch ((unsigned)*(short*)(v + 0x22)) {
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
    float a = (float)(-f * 1.5707963705062866);
    float s = sin(a);
    float c = cos(a);
    float* up = (float*)MatrixOf_44a(door) + 4;
    CVector at;
    at.y = s * up[0];
    at.x = -s * ((float*)MatrixOf_44a(door))[5];
    at.z = c;
    CVector r;
    CrossProduct_5b3220(&r, (CVector*)((float*)MatrixOf_44a(door) + 4), &at);
    float* m = (float*)MatrixOf_44a(door);
    m[0] = r.x;
    ((float*)MatrixOf_44a(door))[1] = r.y;
    ((float*)MatrixOf_44a(door))[2] = r.z;
    ((float*)MatrixOf_44a(door))[8] = at.x;
    ((float*)MatrixOf_44a(door))[9] = at.y;
    ((float*)MatrixOf_44a(door))[10] = at.z;
}

extern char     gGarageMsg_9e3aa4[]; // 0x9e3aa4 key
extern unsigned gGarageMsgStart_9e3ab0; // 0x9e3ab0
extern unsigned gGarageMsgEnd_9e3aac;   // 0x9e3aac
extern int      gGarageMsgNum1_9e3aa0; // 0x9e3aa0
extern int      gGarageMsgNum2_9e3a9c; // 0x9e3a9c
extern unsigned gTimeInMs_44aa;     // 0xc0fd74
// shows a garage message for time ms; the same message while it shows only keeps showing (restarted 500 ms
// back once older than that)
// 0x44aa80
void ShowGarageMessage_44aa80(const char* key, short num1, unsigned short time, short num2) {
    unsigned now = gTimeInMs_44aa;
    if (!strcmp(key, gGarageMsg_9e3aa4) && now >= gGarageMsgStart_9e3ab0 && now <= gGarageMsgEnd_9e3aac) {
        if (now - gGarageMsgStart_9e3ab0 <= 500)
            return;
        gGarageMsgStart_9e3ab0 = now - 500;
    } else {
        strcpy(gGarageMsg_9e3aa4, key);
        gGarageMsgStart_9e3ab0 = now;
    }
    gGarageMsgNum2_9e3a9c = num2;
    gGarageMsgNum1_9e3aa0 = num1;
    gGarageMsgEnd_9e3aac = gGarageMsgStart_9e3ab0 + time;
}

// 0x44ab80
bool Func_44ab80(short a0) { return g_9e3b0d[a0].field_0 == 5; }

// 0x44aba0
void SetGarageFlag2_44aba0(short i) { gGarages_9e3ac0[i][0x4e] |= 2; }

// flag 2 cleared; a type 0xb garage with its door state 0 gets state 3
// 0x44abc0
void ClearGarageFlag2_44abc0(short i) {
    char* g = gGarages_9e3ac0[i];
    g[0x4e] &= 0xfd;
    if (g[0x4c] == 0xb && g[0x4d] == 0)
        g[0x4d] = 3;
}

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

struct CStoredCar_44b { char* RestoreCar(); void StoreCar(char* v); }; // 0x44ad30, 0x44c810
void WorldAdd_44b(void* e);                    // 0x57c410
void  RequestModel_44ad(int id, int flags);    // 0x408b00
void  RequestVehicleUpgrade_44ad(int id, int flags); // 0x409010
bool  HasVehicleUpgradeLoaded_44ad(int id);    // 0x407a30
extern char gStreamingInfo_44ad[][0x14];       // 0x95c8a0 (+0x10 load state)
extern char g_916448_44ad, g_916449_44ad;      // 0x916448, 0x916449 (the next vehicle's colours)
extern char* gModelInfos_44ad[];               // 0xb12818
void* VehicleNew_44ad(unsigned size);          // 0x71d270
struct CVehCtor_44ad {
    char* Ctor_6fd7a0(int m, int c);     // 0x6fd7a0
    char* Ctor_7032e0(int m, int c);     // 0x7032e0
    char* Ctor_6f8a10(int m, int c);     // 0x6f8a10
    char* Ctor_6fdb00(int m, int c);     // 0x6fdb00
    char* Ctor_7054c0(int m, int c);     // 0x7054c0
    char* Ctor_6f3a90(int m, int c);     // 0x6f3a90
    char* Ctor_6ee0a0(int m, int c);     // 0x6ee0a0
    char* Ctor_6ee540(int m, int c);     // 0x6ee540
    char* Ctor_6def80(int m, int c, int a); // 0x6def80 (the default)
};
struct CVehicle_44ad { void Func_71d8c0(); void Func_70aa60(int a); }; // 0x71d8c0, 0x70aa60
// a stored car back as a vehicle once its model and upgrades are loaded (else requested, 0 returned): type
// by the model's vehicle type, position, forward, flags, upgrades and colours from the record
// 0x44ad30
char* CStoredCar_44b::RestoreCar() {
    char* r = (char*)this;
    RequestModel_44ad(*(unsigned short*)(r + 0x12), 8);
    for (int i = 0; i < 15; i++) {
        short u = *(short*)(r + 0x14 + i * 2);
        if ((unsigned short)u != 0xffff)
            RequestVehicleUpgrade_44ad(u, 0);
    }
    if (gStreamingInfo_44ad[*(unsigned short*)(r + 0x12)][0x10] != 1)
        return 0;
    for (int i = 0; i < 15; i++) {
        short u = *(short*)(r + 0x14 + i * 2);
        if ((unsigned short)u != 0xffff && !HasVehicleUpgradeLoaded_44ad(u))
            return 0;
    }
    g_916449_44ad = r[0x38];
    g_916448_44ad = r[0x37];
    int model = *(unsigned short*)(r + 0x12);
    void* m;
    char* v;
    switch (*(int*)(gModelInfos_44ad[model] + 0x3c)) {
    case 1:
        m = VehicleNew_44ad(0x99c);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_6fd7a0(model, 1) : 0;
        break;
    case 2:
        m = VehicleNew_44ad(0x9bc);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_7032e0(model, 1) : 0;
        break;
    case 3:
        m = VehicleNew_44ad(0xa18);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_6f8a10(model, 1) : 0;
        break;
    case 4:
        m = VehicleNew_44ad(0xa04);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_6fdb00(model, 1) : 0;
        break;
    case 5:
        m = VehicleNew_44ad(0x7e8);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_6f3a90(model, 1) : 0;
        break;
    case 9:
        m = VehicleNew_44ad(0x814);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_6ee0a0(model, 1) : 0;
        v[0x614] |= 0x10; // also through NULL, sic
        break;
    case 10:
        m = VehicleNew_44ad(0x838);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_6ee540(model, 1) : 0;
        v[0x614] |= 0x10;
        break;
    case 11:
        m = VehicleNew_44ad(0x9f4);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_7054c0(model, 1) : 0;
        break;
    default:
        m = VehicleNew_44ad(0x988);
        v = m ? ((CVehCtor_44ad*)m)->Ctor_6def80(model, 1, 1) : 0;
        break;
    }
    float px = *(float*)r, py = *(float*)(r + 4), pz = *(float*)(r + 8);
    float* mat = *(float**)(v + 0x14);
    if (mat) {
        mat[12] = px;
        (*(float**)(v + 0x14))[13] = py;
        (*(float**)(v + 0x14))[14] = pz;
    } else {
        *(float*)(v + 4) = px;
        *(float*)(v + 8) = py;
        *(float*)(v + 0xc) = pz;
    }
    float fx = (float)((signed char)r[0x3c] / 100.0), fy = (float)((signed char)r[0x3d] / 100.0),
          fz = (float)((signed char)r[0x3e] / 100.0);
    (*(float**)(v + 0x14))[4] = fx;
    (*(float**)(v + 0x14))[5] = fy;
    (*(float**)(v + 0x14))[6] = fz;
    (*(float**)(v + 0x14))[0] = fy;
    (*(float**)(v + 0x14))[1] = -fx;
    (*(float**)(v + 0x14))[2] = 0.0f;
    v[0x36] = (v[0x36] & 7) | 0x20;
    (*(float**)(v + 0x14))[8] = 0.0f;
    (*(float**)(v + 0x14))[9] = 0.0f;
    (*(float**)(v + 0x14))[10] = 1.0f;
    *(int*)(v + 0x460) = 0;
    v[0x1d2] = r[0x36];
    v[0x428] &= 0x7f;
    v[0x42a] |= 2;
    *(int*)(v + 0x38c) = *(int*)(r + 0xc);
    *(int*)(v + 0x4f8) = 1;
    if (*(int*)(v + 0x590) == 0)
        v[0x4a8] ^= (r[0x39] ^ v[0x4a8]) & 7;
    unsigned char f = r[0x10];
    if (f & 1)
        *(unsigned*)(v + 0x40) |= 0x40000;
    if (r[0x10] & 2)
        *(unsigned*)(v + 0x40) |= 0x80000;
    if (r[0x10] & 4)
        *(unsigned*)(v + 0x40) |= 0x800000;
    if (r[0x10] & 8)
        *(unsigned*)(v + 0x40) |= 0x100000;
    if (r[0x10] & 0x10)
        *(unsigned*)(v + 0x40) |= 0x200000;
    if (r[0x10] & 0x20) {
        v[0x42e] |= 0x10;
        v[0x1be] = 1;
    }
    if (r[0x10] & 0x40)
        *(unsigned*)(v + 0x38c) |= 0x20000;
    if (r[0x10] & 0x80)
        *(unsigned*)(v + 0x38c) |= 0x80000;
    for (int i = 0; i < 15; i++)
        *(short*)(v + 0x43a + i * 2) = *(short*)(r + 0x14 + i * 2);
    ((CVehicle_44ad*)v)->Func_71d8c0();
    ((CVehicle_44ad*)v)->Func_70aa60((signed char)r[0x3a]);
    v[0x428] &= 0xef;
    v[0x48a] = r[0x3b];
    v[0x434] = r[0x32];
    v[0x435] = r[0x33];
    v[0x436] = r[0x34];
    v[0x42f] |= 4;
    v[0x437] = r[0x35];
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
    for (int k = 0; k < 3 && *(short*)(sc + k * 0x40 + 0x12); k++) {
        char* r = sc + k * 0x40;
        float f = (float)k;
        *(float*)r = f * d.x + c.x;
        *(float*)(r + 4) = f * d.y + c.y;
        *(float*)(r + 8) = f * d.z + c.z;
        r[0x3c] = (char)(int)(fx * 100.0);
        r[0x3d] = (char)(int)(fy * 100.0);
        r[0x3e] = (char)(int)(0.0f * 100.0);
    }
}

// the stored cars (4 records of 0x40; model short at +0x12) are put back into the world; true when none is
// left
// 0x44b420
bool CGarage_44b::Func_44b420(char* sc) {
    for (int i = 0; i < 4; i++) {
        char* r = sc + i * 0x40;
        if (!*(short*)(r + 0x12))
            continue;
        char* v = ((CStoredCar_44b*)r)->RestoreCar();
        if (!v)
            continue;
        v[0x42d] &= 0xdf;
        WorldAdd_44b(v);
        *(short*)(r + 0x12) = 0;
    }
    for (int i = 0; i < 4; i++)
        if (*(short*)(sc + i * 0x40 + 0x12))
            return false;
    return true;
}

struct CVehicle_44b4 { void Func_6ddb50(); void Func_6edb00(); }; // 0x6ddb50 (type 0), 0x6edb00 (type 9)
// the three stored cars (0x40 each) back into the world, flagged (+0x42d bit 0x20) and set down; true when
// none is left
// 0x44b490
bool CGarage_44b::Func_44b490(char* sc) {
    for (int i = 0; i < 3; i++) {
        char* r = sc + i * 0x40;
        if (!*(short*)(r + 0x12))
            continue;
        char* v = ((CStoredCar_44b*)r)->RestoreCar();
        if (!v)
            continue;
        v[0x42d] |= 0x20;
        WorldAdd_44b(v);
        if (*(int*)(v + 0x594) == 0)
            ((CVehicle_44b4*)v)->Func_6ddb50();
        else if (*(int*)(v + 0x594) == 9)
            ((CVehicle_44b4*)v)->Func_6edb00();
        *(short*)(r + 0x12) = 0;
    }
    for (int i = 0; i < 3; i++)
        if (*(short*)(sc + i * 0x40 + 0x12))
            return false;
    return true;
}

// 0x44b520
char Func_44b520() { return g_9e3a74; }

struct CPed_44b5 { int GiveWeapon(int type, int ammo, int unused); }; // 0x602450
char* GetWeaponInfo_44b(int type, int skill);  // 0x7771e0
// the player gets a detonator (weapon 0x28) and switches to it
// 0x44b530
void GiveDetonator_44b530() {
    char* ped = (char*)FindPlayerPed_44b(-1);
    int slot = *(int*)(GetWeaponInfo_44b(0x28, 1) + 0x14);
    ((CPed_44b5*)ped)->GiveWeapon(0x28, 1, 1);
    *(int*)(ped + 0x5a4 + slot * 0x1c) = 0;
    (*(char**)(ped + 0x480))[0x20] = (char)slot;
    if (*(int*)(ped + 0x70c) != 0x37)
        *(int*)(ped + 0x70c) = 0x28;
}

// p inside the garage box: base +0..+8, z up to +0x1c, edge directions +0xc / +0x14 with lengths +0x20 / +0x24
// 0x44b600
bool CGarage_44b::IsPointInside(CVector p) {
    float* g = (float*)this;
    if (!(g[2] <= p.z) || !(g[7] >= p.z))
        return false;
    float a = g[4] * (p.y - g[1]) + g[3] * (p.x - g[0]);
    if (!(a >= 0.0f) || g[8] < a)
        return false;
    float b = g[5] * (p.x - g[0]) + g[6] * (p.y - g[1]);
    if (!(b >= 0.0f) || !(g[9] >= b))
        return false;
    return true;
}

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
extern CGarage_44b gGarages_44b7[50]; // 0x9e3ac0
// p inside a garage of one of the car storing / tuning types
// 0x44b7e0
bool IsPointInsideAnyStorageGarage_44b7e0(const CVector* p) {
    for (int i = 0; i < 50; i++) {
        float* g = (float*)&gGarages_44b7[i];
        switch (((unsigned char*)g)[0x4c]) {
        case 0x10: case 0x11: case 0x12: case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d:
        case 0x1e: case 0x1f: case 0x20: case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2d:
            if (g[2] <= p->z && g[7] >= p->z) {
                float a = g[4] * (p->y - g[1]) + g[3] * (p->x - g[0]);
                if (a >= 0.0f && g[8] >= a) {
                    float b = (p->x - g[0]) * g[5] + g[6] * (p->y - g[1]);
                    if (b >= 0.0f && g[9] >= b)
                        return true;
                }
            }
            break;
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

// the entity's position is inside the garage's bounds (xy rect, z bottom..top) and every col sphere is
// inside the garage shrunk by its radius (all grown by margin)
// 0x44bc40
bool CGarage_44b::IsEntityEntirelyInside3D(CEntity* e, float margin) {
    if (!(f[10] - margin <= PosOf_44b(e)->x) || !(PosOf_44b(e)->x <= f[11] + margin)
        || !(f[12] - margin <= PosOf_44b(e)->y) || !(PosOf_44b(e)->y <= f[13] + margin)
        || !(f[2] - margin <= PosOf_44b(e)->z) || !(PosOf_44b(e)->z <= f[7] + margin))
        return false;
    char* data = *(char**)(((CEntityCol_44b*)e)->GetColModel() + 0x2c);
    if (data)
        for (short i = 0; i < *(short*)data; i++) {
            CVector t;
            CVector* p = Func_5b3320(&t, e->GetMatrix(), (CVector*)(*(char**)(data + 8) + i * 0x14));
            if (!IsPointInsideGarage(p->x, p->y, p->z, margin - *(float*)(*(char**)(data + 8) + 0xc + i * 0x14)))
                return false;
        }
    return true;
}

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

// the player (his vehicle if any) is outside the garage
// 0x44bee0
bool CGarage_44b::IsPlayerOutsideGarage(float margin) {
    if (FindPlayerVehicle_44b(-1, false))
        return IsEntityEntirelyOutside((CEntity*)FindPlayerVehicle_44b(-1, false), margin);
    return IsEntityEntirelyOutside(FindPlayerPed_44b(-1), margin);
}

struct CPool_44c { char* objects; signed char* flags; int size; };
extern CPool_44c* gVehiclePool_44c;  // 0xc018ac
extern char* gModelInfos_44bf[]; // 0xb12818
// the entity's bounding sphere reaches the garage's box (+0x28 / +0x2c x, +0x30 / +0x34 y, +8 / +0x1c z)
// and one of its col spheres is inside the garage
// 0x44bf80
bool CGarage_44b::Func_44bf80(char* v) {
    float* g = (float*)this;
    float r = *(float*)(*(char**)(gModelInfos_44bf[*(short*)(v + 0x22)] + 0x14) + 0x24);
    CVector* p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
    if (p->x < g[10] - r || g[11] + r < p->x || g[12] - r > p->y || g[13] + r < p->y || g[2] - r > p->z
        || p->z > g[7] + r)
        return false;
    char* data = *(char**)(((CEntityCol_44b*)v)->GetColModel() + 0x2c);
    for (int i = 0; i < *(short*)data; i++) {
        char* s = *(char**)(data + 8) + i * 0x14;
        CPlaceable* e = (CPlaceable*)v;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix((CMatrix*)e->m_matrix);
        }
        CVector t;
        CVector* c = Func_5b3320(&t, (CMatrix*)e->m_matrix, (CVector*)s);
        if (IsPointInsideGarage(c->x, c->y, c->z, *(float*)(*(char**)(data + 8) + i * 0x14 + 0xc)))
            return true;
    }
    return false;
}

// a col sphere of the vehicle (radius + margin) is not inside the garage
// 0x44c100
bool CGarage_44b::IsCarTooBig(char* v, float margin) {
    char* data = *(char**)(((CEntityCol_44b*)v)->GetColModel() + 0x2c);
    for (int i = 0; i < *(short*)data; i++) {
        char* s = *(char**)(data + 8) + i * 0x14;
        CPlaceable* e = (CPlaceable*)v;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix((CMatrix*)e->m_matrix);
        }
        CVector t;
        CVector* c = Func_5b3320(&t, (CMatrix*)e->m_matrix, (CVector*)s);
        float r = *(float*)(*(char**)(data + 8) + i * 0x14 + 0xc) + margin;
        if (!IsPointInsideGarage(c->x, c->y, c->z, r))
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
        char* v = p->objects + i * 0xa18;
        if (!v || v == except || (v[0x36] & 0xf8) == 0x28 || !Func_44bf80(v))
            continue;
        char* data = *(char**)(((CEntityCol_44b*)v)->GetColModel() + 0x2c);
        for (int k = 0; k < *(short*)data; k++) {
            CVector t;
            CVector* c = Func_5b3320(&t, *(CMatrix**)(v + 0x14), (CVector*)(*(char**)(data + 8) + k * 0x14));
            if (IsPointInsideGarage(c->x, c->y, c->z, *(float*)(*(char**)(data + 8) + k * 0x14 + 0xc)))
                return true;
        }
    }
    return false;
}

extern float gTimeStep_44c2; // 0xc0fd50
// vehicles (other than except) touching the garage with a col sphere outside it are pushed away from its
// centre (speed += dir * 0.02 * timestep)
// 0x44c2d0
void CGarage_44b::Func_44c2d0(char* except) {
    float* g = (float*)this;
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        char* v = p->objects + i * 0xa18;
        if (!v || v == except || !Func_44bf80(v))
            continue;
        char* data = *(char**)(((CEntityCol_44b*)v)->GetColModel() + 0x2c);
        for (int k = 0; k < *(short*)data; k++) {
            CVector t;
            CVector* c = Func_5b3320(&t, *(CMatrix**)(v + 0x14), (CVector*)(*(char**)(data + 8) + k * 0x14));
            if (IsPointInsideGarage(c->x, c->y, c->z, 0.0f))
                continue;
            CVector d;
            d.x = ((CPlaceable*)v)->GetPosition()->x - (float)((g[11] + g[10]) * 0.5);
            d.y = ((CPlaceable*)v)->GetPosition()->y - (float)((g[13] + g[12]) * 0.5);
            d.z = 0.0f;
            d.Normalise();
            float s = (float)0.019999999552965164;
            CVector a;
            a.x = d.x * s;
            a.y = d.y * s;
            a.z = s * d.z;
            float* sp = (float*)(v + 0x44);
            sp[0] = sp[0] + gTimeStep_44c2 * a.x;
            sp[1] = sp[1] + gTimeStep_44c2 * a.y;
            sp[2] = sp[2] + gTimeStep_44c2 * a.z;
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
        char* v = p->objects + i * 0xa18;
        if (!v || !Func_44bf80(v))
            continue;
        char* data = *(char**)(((CEntityCol_44b*)v)->GetColModel() + 0x2c);
        for (int k = 0; k < *(short*)data; k++) {
            CVector t;
            CVector* c = Func_5b3320(&t, *(CMatrix**)(v + 0x14), (CVector*)(*(char**)(data + 8) + k * 0x14));
            if (!IsPointInsideGarage(c->x, c->y, c->z, *(float*)(*(char**)(data + 8) + k * 0x14 + 0xc)))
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
struct CVehicle_44c7 { bool CanBeDeleted(); }; // 0x70b150
// the first deletable non-mission vehicle in the garage's way (touching, but its position outside) is removed
// 0x44c720
void CGarage_44b::Func_44c720() {
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        char* v = p->objects + i * 0xa18;
        if (!v || !Func_44bf80(v))
            continue;
        CVector* q = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
        if (IsPointInside(*q) || (v[0x428] & 8) || !((CVehicle_44c7*)v)->CanBeDeleted())
            continue;
        WorldRemove_44c7(v);
        ((void (__thiscall*)(char*, int))(**(void***)v))(v, 1);
        return;
    }
}

struct CPlayerInfo_44c9 { void Func_561580(char* v); }; // 0x561580
extern char gPlayers_44c9[][0x190];                  // 0xc100d0
extern unsigned char gPlayerIndex_44c9;              // 0xc100bc
void WorldRemove_44c9(char* e);                      // 0x57c480
struct CVehicle_44c8 { int Func_70a9c0(); }; // 0x70a9c0
// a stored car record (0x40): position +0, the vehicle's +0x38c flags +0xc, packed flags +0x10, model
// +0x12, the upgrades (+0x43a, 15 shorts) +0x14, colours / extras +0x32..+0x3b, forward x/y/z * 100 +0x3c
// 0x44c810
void CStoredCar_44b::StoreCar(char* v) {
    char* r = (char*)this;
    *(short*)(r + 0x12) = *(short*)(v + 0x22);
    CVector* p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
    *(float*)r = p->x;
    p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
    *(float*)(r + 4) = p->y;
    p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
    *(float*)(r + 8) = p->z;
    float* m = *(float**)(v + 0x14);
    r[0x3c] = (char)(int)(m[4] * 100.0);
    r[0x3d] = (char)(int)(m[5] * 100.0);
    r[0x3e] = (char)(int)(m[6] * 100.0);
    r[0x32] = v[0x434];
    r[0x33] = v[0x435];
    r[0x34] = v[0x436];
    r[0x35] = v[0x437];
    r[0x36] = v[0x1d2];
    *(int*)(r + 0xc) = *(int*)(v + 0x38c);
    r[0x37] = v[0x438];
    r[0x38] = v[0x439];
    unsigned short& fl = *(unsigned short*)(r + 0x10);
    unsigned f40 = *(unsigned*)(v + 0x40);
    fl = 0;
    if (f40 & 0x40000)
        fl = 1;
    if (*(unsigned*)(v + 0x40) & 0x80000)
        fl |= 2;
    if (*(unsigned*)(v + 0x40) & 0x800000)
        fl |= 4;
    if (*(unsigned*)(v + 0x40) & 0x100000)
        fl |= 8;
    if (*(unsigned*)(v + 0x40) & 0x200000)
        fl |= 0x10;
    if (v[0x42e] & 0x10)
        fl |= 0x20;
    if (*(unsigned*)(v + 0x38c) & 0x20000)
        fl |= 0x40;
    if (*(unsigned*)(v + 0x38c) & 0x80000)
        fl |= 0x80;
    if (*(int*)(v + 0x590) == 0 || *(int*)(v + 0x590) == 9)
        r[0x39] = v[0x4a8] & 7;
    for (int i = 0; i < 15; i++)
        *(short*)(r + 0x14 + i * 2) = *(short*)(v + 0x43a + i * 2);
    r[0x3a] = (char)((CVehicle_44c8*)v)->Func_70a9c0();
    r[0x3b] = v[0x48a];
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
        ((CPlayerInfo_44c9*)gPlayers_44c9[gPlayerIndex_44c9])->Func_561580(v);
        WorldRemove_44c9(v);
        ((void (__thiscall*)(char*, int))(**(void***)v))(v, 1);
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
        ((CPlayerInfo_44c9*)gPlayers_44c9[gPlayerIndex_44c9])->Func_561580(v);
        WorldRemove_44c9(v);
        ((void (__thiscall*)(char*, int))(**(void***)v))(v, 1);
    }
    for (; n < 4; n++)
        *(short*)(sc + n * 0x40 + 0x12) = 0;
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

struct CTaskManager_44d { void* FindActiveTaskByType(int type); }; // 0x6ad8f0
void WorldRemove_44c(char* e); // 0x57c480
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
        ((void (__thiscall*)(char*, int))(**(void***)v))(v, 1);
    }
}

// wrecked vehicles (types 0 / 9) fully inside are removed; with +0x4d only those with a col sphere
// sticking out of the garage
// 0x44cec0
void CGarage_44b::RemoveWreckedCarsInside() {
    CPool_44c* p = gVehiclePool_44c;
    for (int i = p->size - 1; i; i--) {
        if (p->flags[i] & 0x80)
            continue;
        char* v = p->objects + i * 0xa18;
        if (!v || (*(int*)(v + 0x590) != 0 && *(int*)(v + 0x590) != 9))
            continue;
        if ((v[0x36] & 0xf8) != 0x28 || !Func_44bf80(v))
            continue;
        if (((char*)this)[0x4d]) {
            char out = 0;
            char* data = *(char**)(((CEntityCol_44b*)v)->GetColModel() + 0x2c);
            if (*(short*)data <= 0)
                continue;
            for (int k = 0; k < *(short*)data; k++) {
                CVector t;
                CVector* c = Func_5b3320(&t, *(CMatrix**)(v + 0x14), (CVector*)(*(char**)(data + 8) + k * 0x14));
                if (!IsPointInsideGarage(c->x, c->y, c->z, *(float*)(*(char**)(data + 8) + k * 0x14 + 0xc)))
                    out = 1;
            }
            if (!out)
                continue;
        }
        WorldRemove_44c(v);
        ((void (__thiscall*)(char*, int))(**(void***)v))(v, 1);
    }
}

extern CGarage_44b gGarages_44d[50]; // 0x9e3ac0
struct CPlaceable_44d5 { CVector* GetPosition(); }; // 0x404b30
struct CObjPool_44d { char* objects; signed char* flags; int size; };
extern CObjPool_44d* gObjectPool_44d; // 0xc018b4 (0x19c)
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
    CObjPool_44d* p = gObjectPool_44d;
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

extern char gStoredCars_44d4[][0x100]; // 0x9e2668 (4 records of 0x40 per garage type)
// the number of cars stored for a garage type
// 0x44d460
int Func_44d460(char type) {
    int n = 0;
    for (int k = 0; k < 4; k++)
        if (*(short*)(gStoredCars_44d4[StoredCarsIndex_44b9c0((unsigned char)type)] + k * 0x40 + 0x12))
            n++;
    return n;
}

// the garage (index, -1 for none) whose area (7 m margin) holds the object, nearest to its centre
// 0x44d5a0
int FindGarageForObject_44d5a0(char* obj) {
    float best = 99999.8984375f;
    int found = -1;
    for (unsigned i = 0; i < gNumGarages_9e3ab4; i++) {
        float* g = (float*)&gGarages_44d[i];
        CVector* p = ((CPlaceable_44d5*)obj)->GetPosition();
        if (!gGarages_44d[i].IsPointInsideGarage(p->x, p->y, p->z, 7.0f))
            continue;
        float a = (float)(g[8] * 0.5), b = (float)(g[9] * 0.5);
        CVector c;
        c.x = g[0] + g[3] * a;
        c.y = g[1] + g[4] * a;
        c.z = g[2] + a * 0.0f;
        c.x = g[5] * b + c.x;
        c.y = g[6] * b + c.y;
        c.z = b * 0.0f + c.z;
        p = ((CPlaceable_44d5*)obj)->GetPosition();
        float dx = p->x - c.x, dy = p->y - c.y, dz = p->z - c.z;
        float d = (float)sqrt(dx * dx + dy * dy + dz * dz);
        if (best > d) {
            best = d;
            found = i;
        }
    }
    return found;
}

extern char* gModelInfos_44d8[]; // 0xb12818
int FindGarageForObject_44d8(char* obj); // 0x44d5a0 (alias against same-unit inlining)
struct CGarageDoor_44d { void Update(); }; // 0x44d860
// a garage door object follows its garage's door position (+0x38): raised by the door height, slid sideways
// (type 0x2d), or tilted (flag 8; 0x10 the other way); +0x147 caches the garage, +0x170 the closed door
// 0x44d860
void CGarageDoor_44d::Update() {
    char* obj = (char*)this;
    if (obj[0x147] < 0)
        obj[0x147] = (char)FindGarageForObject_44d8(obj);
    if (obj[0x147] < 0)
        return;
    char* base = *(char**)(obj + 0x170);
    CVector* bp = *(char**)(base + 0x14) ? (CVector*)(*(char**)(base + 0x14) + 0x30) : (CVector*)(base + 4);
    float bx = bp->x, bz = bp->z;
    char* g = (char*)&gGarages_44d[obj[0x147]];
    char* bbox = *(char**)(gModelInfos_44d8[*(short*)(obj + 0x22)] + 0x14);
    float h = (float)((*(float*)(bbox + 0x14) - *(float*)(bbox + 8)) - 0.10000000149011612);
    float door = *(float*)(g + 0x38);
    float* m = *(float**)(obj + 0x14);
    if (!(g[0x4e] & 8)) {
        if ((unsigned char)g[0x4c] == 0x2c)
            m[14] = bz - door * h;
        else if ((unsigned char)g[0x4c] == 0x2d)
            m[12] = (float)(bx - door * m[0] * 14.0);
        else
            m[14] = (float)(door * h / 1.100000023841858 + bz);
    } else {
        m[14] = (float)(door * h * 0.47999998927116394 + bz);
        float a = *(float*)((char*)&gGarages_44d[obj[0x147]] + 0x38);
        if (((char*)&gGarages_44d[obj[0x147]])[0x4e] & 0x10)
            a = -a;
        TiltDoor_44a8e0((CPlaceable*)obj, a);
    }
    *(unsigned*)(obj + 0x1c) ^= ((unsigned)((unsigned char)((char*)&gGarages_44d[obj[0x147]])[0x4e] >> 6) ^ *(unsigned*)(obj + 0x1c)) & 1;
    char* rw = *(char**)(obj + 0x18);
    if (rw) {
        float* frame = (float*)(*(char**)(rw + 4) + 0x10);
        if (*(char**)(obj + 0x14))
            ((CMatrix*)*(char**)(obj + 0x14))->UpdateRwMatrix(frame);
        else
            ((CPlaceable*)obj)->m_placement.UpdateRwMatrix(frame);
    }
    ((CEntity*)obj)->UpdateRwFrame();
}

extern float gTimeStep_44da; // 0xc0fd50
struct CAEDoorAudio_44d { void AddAudioEvent(int id, CVector* pos, float vol, float speed); }; // 0x4e7310 (garage +0x50)
// the door opens a step (slower for the sliding / lift types 0x2c, 0x2d); true once fully open, with
// the open / opening sound on the nearest door
// 0x44da00
bool CGarage_44b::Func_44da00() {
    char* g = (char*)this;
    float k = ((unsigned char)g[0x4c] == 0x2c || (unsigned char)g[0x4c] == 0x2d) ? 0.0010999999940395355f : 0.010999999940395355f;
    *(float*)(g + 0x38) = gTimeStep_44da * k + *(float*)(g + 0x38);
    char* d1 = 0;
    char* d2 = 0;
    bool done = !(1.0f > *(float*)(g + 0x38));
    if (done)
        *(float*)(g + 0x38) = 1.0f;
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
    float k = ((unsigned char)g[0x4c] == 0x2c || (unsigned char)g[0x4c] == 0x2d) ? 0.0013000000035390258f : 0.013000000268220901f;
    *(float*)(g + 0x38) = *(float*)(g + 0x38) - gTimeStep_44da * k;
    char* d1 = 0;
    char* d2 = 0;
    bool done = !(0.0f < *(float*)(g + 0x38));
    if (done)
        *(float*)(g + 0x38) = 0.0f;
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
    if (!FindPlayerVehicle_44b(-1, false))
        return false;
    if (*(int*)(FindPlayerVehicle_44b(-1, false) + 0x590) != 0 && *(int*)(FindPlayerVehicle_44b(-1, false) + 0x590) != 9)
        return false;
    char* ped = (char*)FindPlayerPed_44b(-1);
    if (((CTaskManager_44d*)(*(char**)(ped + 0x47c) + 4))->FindActiveTaskByType(0x2c0))
        return false;
    CEntity* v = (CEntity*)FindPlayerVehicle_44b(-1, false);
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
extern char  gPlayerInGarage_9e3a74;   // 0x9e3a74
extern char  gNoBombCharge_9e3a77;     // 0x9e3a77 (bomb shops don't charge)
extern char  gNoResprayCharge_9e3a76;  // 0x9e3a76 (resprays don't charge)
extern char  gResprayClosed_9e3a75;    // 0x9e3a75
extern int   gLastResprayGarage_9e3a6c; // 0x9e3a6c
extern unsigned gLastFullMsgTime_9e3a70; // 0x9e3a70
extern char* gGarageInside_bfcc64;     // 0xbfcc64
extern char* gGarageNotOutside_bfcc68; // 0xbfcc68
extern unsigned gTimeInMs_44d;         // 0xc0fd74
extern unsigned gFrameCounter_44d;     // 0xc0fd40
extern unsigned char gCurrentPlayer_44d; // 0xc100bc
extern int   gPlayerMoney_c10188[];    // 0xc10188 (player info stride 0x190)
extern char  gModel16cLoadState_95e520; // 0x95e520 (streaming info of model 0x16c, load state)
extern char  gStoredCars_9e2668[][0x100]; // 0x9e2668
extern unsigned gCarColours_bc5bc0[];  // 0xbc5bc0 (RGBA)
extern char* gModelInfos_44d[];        // 0xb12818
struct CFxPrtMult_44d { float r, g, b, a, size, f5, life; CFxPrtMult_44d* Init(float r, float g, float b, float a, float size, float f5, float life); }; // 0x4b2990
struct CFxSystem_44d { void AddParticle(CVector* p, CVector* vel, float t, CFxPrtMult_44d* mult, float a, float b, float c, int d); }; // 0x4b1a90
extern CFxSystem_44d* gFxSystem_b12600; // 0xb12600
struct CAudioFront_44d { void ReportFrontendAudioEvent(int ev, float a, float b); }; // 0x512f80
extern CAudioFront_44d gAudioFront_93c998; // 0x93c998
struct CText_44d { const char* Get(const char* key); }; // 0x6cda20
extern CText_44d gText_949960;         // 0x949960
struct CWanted_44d { void Func_57b6c0(); }; // 0x57b6c0
struct CVehicle_44d {
    int  Func_70a9c0();                // 0x70a9c0
    void Func_70aa60(int a);           // 0x70aa60
    int  Func_70b040();                // 0x70b040
};
struct CModelInfo_44d { void ChooseVehicleColour(char* c1, char* c2, char* c3, char* c4, int a); }; // 0x4d2800
struct CPlaceable_44d { CVector* GetPosition(); }; // 0x404b30
CVector* FindPlayerCoors_44d(CVector* out, int player); // 0x560ce0
char* FindPlayerWanted_44d(int player);                 // 0x560f00 (+0x1e flags, +0x2c level)
char* GetPad_44d(int i);                                // 0x550530
void IncrementStat_44d(unsigned short stat, float v);   // 0x572cd0
float GetStatValue_44d(unsigned short stat);            // 0x56f540
void SetStatValue_44d(unsigned short stat, float v);    // 0x570900
void RequestModel_44d(int id, int flags);               // 0x408b00
void SetHelpMessage_44d(const char* text, int a, int b, int c); // 0x594cb0
float GetRandomNumberInRange_44d(float lo, float hi);   // 0x41cc40
void Func_57fcb0_44d(float x0, float y0, float x1, float y1); // 0x57fcb0
void Func_70c3a0_44d(char* v);                          // 0x70c3a0
bool CanBeResprayed_44a890(char* v);                    // 0x44a890
void ShowGarageMessage_44d(const char* key, short a, unsigned short time, short b); // 0x44aa80
void GiveDetonator_44b530();                            // 0x44b530
int  StoredCarsIndex_44b9c0(int type);                  // 0x44b9c0
int  Func_44d460(char type);                            // 0x44d460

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
    CVector* p = PosOf_44b((CEntity*)FindPlayerVehicle_44b(-1, false));
    return g->CalcDistToGarageRectangleSquared(PosOf_44b((CEntity*)FindPlayerVehicle_44b(-1, false))->x, p->y);
}
static float Dist2DSq_44d(CEntity* a, CEntity* b) {
    CVector* p = PosOf_44b(a);
    CVector* q = PosOf_44b(b);
    return (p->x - q->x) * (p->x - q->x) + (p->y - q->y) * (p->y - q->y);
}
static void TakeMoney_44d(int amount) {
    int& m = gPlayerMoney_c10188[gCurrentPlayer_44d * 100];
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
    CVector mx, mn;
    mx.x = g[11];
    mx.y = g[13];
    mx.z = g[7];
    mn.x = g[10];
    mn.y = g[12];
    mn.z = g[2];
    char* list[16];
    short count;
    FindObjectsIntersectingCube_44dd(&mn, &mx, &count, 16, list, false, true, true, false, false);
    for (short i = 0; i < count; i++)
        if (Func_44bf80(list[i]))
            return false;
    return true;
}

// one frame of the garage: tracks whether the player is inside, then runs the door state machine of its type
// (1 mission, 2-4 bomb shops, 5 respray, 0xb, 0xe/0x15, 0xf, stored-car garages, 0x13, 0x14, 0x17,
// 0x21-0x23, 0x24-0x26 respray variants, 0x2b)
// 0x44dfa0
void CGarage_44b::Update(int index) {
    char* g = (char*)this;
    unsigned char& state = *(unsigned char*)(g + 0x4d);
    unsigned char& flags = *(unsigned char*)(g + 0x4e);
    char*& target = *(char**)(g + 0x40);
    unsigned& timer = *(unsigned*)(g + 0x3c);
    CVector tmp;
    char c;
    if (g[0x4c] != 0xd && state < 6 && FindPlayerPed_44b(-1) && !(flags & 0x20)) {
        char* veh = FindPlayerVehicle_44b(-1, false);
        char* e = (char*)FindPlayerPed_44b(-1);
        if ((*(unsigned*)((char*)FindPlayerPed_44b(-1) + 0x46c) & 0x100) && *(char**)((char*)FindPlayerPed_44b(-1) + 0x58c)
            && *(short*)(*(char**)((char*)FindPlayerPed_44b(-1) + 0x58c) + 0x22) == 0x23b)
            e = *(char**)((char*)FindPlayerPed_44b(-1) + 0x58c);
        if (IsEntityEntirelyInside3D((CEntity*)e, 0.25f) == true) {
            gPlayerInGarage_9e3a74 = 1;
            gGarageInside_bfcc64 = g;
        }
        if (veh) {
            if (!IsEntityEntirelyOutside((CEntity*)veh, 0.0f))
                gGarageNotOutside_bfcc68 = g;
            if (*(short*)(veh + 0x22) == 0x1a7) {
                CVector* p = PosOf_44b((CEntity*)veh);
                float x = p->x, y = p->y;
                float m = 0.5;
                if (f[10] - m < x && x < f[11] + m && f[12] - m < y && y < f[13] + m) {
                    gPlayerInGarage_9e3a74 = 1;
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
            if (FindPlayerVehicle_44b(-1, false) != target || !target)
                return;
            goto near64;
        case 1:
            if (DistFromCentreSq_44d(this) <= 900.0) {
                char* tv = target;
                if (FindPlayerVehicle_44b(-1, false) == tv || !tv)
                    return;
                if (!IsEntityEntirelyInside3D((CEntity*)tv, 0.0f))
                    return;
                CEntity* e = FindPlayerVehicle_44b(-1, false) ? (CEntity*)FindPlayerVehicle_44b(-1, false) : FindPlayerPed_44b(-1);
                if (!IsEntityEntirelyOutside(e, 2.0f))
                    return;
                goto closeWithPlayer;
            }
            if (gFrameCounter_44d & 0x1f)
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
            if (!gNoBombCharge_9e3a77)
                TakeMoney_44d(500);
            if (FindPlayerVehicle_44b(-1, false) && (*(int*)(FindPlayerVehicle_44b(-1, false) + 0x590) == 0
                                                     || *(int*)(FindPlayerVehicle_44b(-1, false) + 0x590) == 9)) {
                char* v = FindPlayerVehicle_44b(-1, false);
                v[0x4a8] = (v[0x4a8] & 0xf8) | ((g[0x4c] - 1) & 7);
                char* ped = (char*)FindPlayerPed_44b(-1);
                *(char**)(FindPlayerVehicle_44b(-1, false) + 0x4cc) = ped;
                if (g[0x4c] == 4)
                    GiveDetonator_44b530();
                IncrementStat_44d(0x7f, 10.0f);
            }
            const char* key;
            type = g[0x4c];
            if (type == 2) {
                if (*(unsigned short*)(GetPad_44d(0) + 0x10a) < 3)
                    key = "GA_6";
                else if (*(unsigned short*)(GetPad_44d(0) + 0x10a) == 3)
                    key = "GA_6B";
                else
                    return;
            } else if (type == 3) {
                if (*(unsigned short*)(GetPad_44d(0) + 0x10a) < 3)
                    key = "GA_7";
                else if (*(unsigned short*)(GetPad_44d(0) + 0x10a) == 3)
                    key = "GA_7B";
                else
                    return;
            } else if (type == 4)
                key = "GA_8";
            else
                return;
            SetHelpMessage_44d(gText_949960.Get(key), 0, 0, 1);
            return;
        }
        case 1:
            if (!IsStaticPlayerCarEntirelyInside())
                return;
            if (!FindPlayerVehicle_44b(-1, false))
                return;
            if (*(int*)(FindPlayerVehicle_44b(-1, false) + 0x594) == 9)
                return;
            if (*(int*)(FindPlayerVehicle_44b(-1, false) + 0x594) == 10)
                return;
            if (FindPlayerVehicle_44b(-1, false)[0x4a8] & 7) {
                ShowGarageMessage_44d("GA_5", -1, 4000, -1);
                state = 4;
                gAudioFront_93c998.ReportFrontendAudioEvent(0x11, 0.0f, 1.0f);
                return;
            }
            if (!gNoBombCharge_9e3a77 && gPlayerMoney_c10188[gCurrentPlayer_44d * 100] < 500) {
                ShowGarageMessage_44d("GA_4", -1, 4000, -1);
                state = 4;
                gAudioFront_93c998.ReportFrontendAudioEvent(0xe, 0.0f, 1.0f);
                return;
            }
            state = 2;
            *(unsigned short*)(GetPad_44d(0) + 0x10e) |= 4;
            FindPlayerWanted_44d(-1)[0x1e] |= 2;
            return;
        case 2:
            if (FindPlayerVehicle_44b(-1, false))
                Func_44c2d0(FindPlayerVehicle_44b(-1, false));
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
            *(unsigned short*)(GetPad_44d(0) + 0x10e) &= 0xfffb;
            FindPlayerWanted_44d(-1)[0x1e] &= 0xfd;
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
            if (gResprayClosed_9e3a75)
                return;
            if (gTimeInMs_44d <= timer)
                goto clearArea;
            state = 3;
            bool repaired = false;
            bool hadWanted = *(int*)(FindPlayerWanted_44d(-1) + 0x2c) != 0;
            if (hadWanted) {
                repaired = true;
                ((CWanted_44d*)FindPlayerWanted_44d(-1))->Func_57b6c0();
            }
            char changed = 0; // the original leaves this unset (stack garbage) when there is no vehicle
            if (FindPlayerVehicle_44b(-1, false) && (*(int*)(FindPlayerVehicle_44b(-1, false) + 0x590) == 0
                                                     || *(int*)(FindPlayerVehicle_44b(-1, false) + 0x590) == 9)) {
                if (*(float*)(FindPlayerVehicle_44b(-1, false) + 0x4c0) < 970.0)
                    repaired = true;
                float h = *(float*)(FindPlayerVehicle_44b(-1, false) + 0x4c0);
                if (h < 1000.0)
                    h = 1000.0f;
                *(float*)(FindPlayerVehicle_44b(-1, false) + 0x4c0) = h;
                if (*(int*)(FindPlayerVehicle_44b(-1, false) + 0x590) == 0)
                    *(int*)(FindPlayerVehicle_44b(-1, false) + 0x8e4) = 0;
                else
                    *(int*)(FindPlayerVehicle_44b(-1, false) + 0x7bc) = 0;
                char* fv = FindPlayerVehicle_44b(-1, false);
                ((void (__thiscall*)(char*))(*(void***)fv)[0xc8 / 4])(fv);
                IncrementStat_44d(0x8a, 1.0f);
                if (*(float*)(*(char**)(FindPlayerVehicle_44b(-1, false) + 0x14) + 0x28) < 0.0f) {
                    for (int k = 0x20; k <= 0x28; k += 4) {
                        float* src = (float*)(*(char**)(FindPlayerVehicle_44b(-1, false) + 0x14) + k);
                        *(float*)(*(char**)(FindPlayerVehicle_44b(-1, false) + 0x14) + k) = -*src;
                    }
                    for (int k = 0; k <= 8; k += 4) {
                        float* src = (float*)(*(char**)(FindPlayerVehicle_44b(-1, false) + 0x14) + k);
                        *(float*)(*(char**)(FindPlayerVehicle_44b(-1, false) + 0x14) + k) = -*src;
                    }
                }
                changed = 0;
                char* v = FindPlayerVehicle_44b(-1, false);
                if (!(v[0x868] & 2) && ((CVehicle_44d*)v)->Func_70a9c0() < 0) {
                    char c1, c2, c3, c4;
                    ((CModelInfo_44d*)gModelInfos_44d[*(short*)(v + 0x22)])->ChooseVehicleColour(&c1, &c2, &c3, &c4, 1);
                    if (v[0x434] != c1 || v[0x435] != c2 || v[0x436] != c3 || v[0x437] != c4)
                        changed = 1;
                    v[0x434] = c1;
                    v[0x435] = c2;
                    v[0x436] = c3;
                    v[0x437] = c4;
                    ((CVehicle_44d*)v)->Func_70aa60(-1);
                    if (changed) {
                        CFxPrtMult_44d prt;
                        prt.Init(1.0f, 0.0f, 0.0f, 0.6f, 0.7f, 1.0f, 0.4f);
                        unsigned col = gCarColours_bc5bc0[(unsigned char)v[0x434]];
                        float s = 255.0;
                        prt.r = (int)(col & 0xff) / s;
                        prt.g = (int)(col >> 8 & 0xff) / s;
                        prt.b = (int)(col >> 16 & 0xff) / s;
                        CVector vel;
                        vel.x = 0.0f;
                        vel.y = 0.0f;
                        vel.z = 0.0f;
                        for (int n = 10; n; n--) {
                            CVector pos = *((CPlaceable_44d*)v)->GetPosition();
                            pos.x = GetRandomNumberInRange_44d(-3.0f, 3.0f) + pos.x;
                            pos.y = GetRandomNumberInRange_44d(-3.0f, 3.0f) + pos.y;
                            vel.z = GetRandomNumberInRange_44d(0.0f, 0.05f);
                            gFxSystem_b12600->AddParticle(&pos, &vel, 0.0f, &prt, -1.0f, 1.2f, 0.6f, 0);
                        }
                    }
                }
                v[0x42e] &= 0x7f;
                *(int*)(v + 0x4b0) = 0;
            }
            const char* key;
            if (!(flags & 0x80)) {
                if (repaired && !gNoResprayCharge_9e3a76) {
                    TakeMoney_44d(100);
                    IncrementStat_44d(0x10, 100.0f);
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
            if (FindPlayerVehicle_44b(-1, false))
                FindPlayerVehicle_44b(-1, false)[0x42f] |= 1;
            goto clearArea;
        }
        case 1: {
            if (gResprayClosed_9e3a75)
                return;
            if (!IsStaticPlayerCarEntirelyInside()) {
                if (!IsPlayerOutsideGarage(0.0f)) {
                    FindPlayerWanted_44d(-1)[0x1e] |= 2;
                    gLastResprayGarage_9e3a6c = index;
                } else if (index == gLastResprayGarage_9e3a6c)
                    FindPlayerWanted_44d(-1)[0x1e] &= 0xfd;
                goto nearClear;
            }
            int ev;
            if (!CanBeResprayed_44a890(FindPlayerVehicle_44b(-1, false))) {
                ShowGarageMessage_44d(*(int*)(FindPlayerVehicle_44b(-1, false) + 0x594) == 10 ? "GA_1B" : "GA_1", -1, 4000, -1);
                ev = 0xf;
            reject:
                state = 4;
                gAudioFront_93c998.ReportFrontendAudioEvent(ev, 0.0f, 1.0f);
            } else {
                if (gPlayerMoney_c10188[gCurrentPlayer_44d * 100] < 100 && !gNoResprayCharge_9e3a76) {
                    ShowGarageMessage_44d("GA_3", -1, 4000, -1);
                    ev = 0xe;
                    goto reject;
                }
                state = 2;
                *(unsigned short*)(GetPad_44d(0) + 0x10e) |= 4;
                *(int*)(FindPlayerVehicle_44b(-1, false) + 0x4b0) = 0;
            }
            FindPlayerWanted_44d(-1)[0x1e] |= 2;
            gLastResprayGarage_9e3a6c = index;
        nearClear:
            if (!FindPlayerVehicle_44b(-1, false))
                return;
            if (VehDistSq_44d(this) >= 64.0f)
                return;
            goto clearArea;
        }
        case 2:
            if (FindPlayerVehicle_44b(-1, false))
                Func_44c2d0(FindPlayerVehicle_44b(-1, false));
            if (Func_44daf0()) {
                state = 0;
                gAudioFront_93c998.ReportFrontendAudioEvent(0x10, 0.0f, 1.0f);
                timer = gTimeInMs_44d + 2000;
                IncrementStat_44d(0xb1, GetStatValue_44d(0xb0));
                SetStatValue_44d(0xb0, 0.0f);
            }
            if (FindPlayerVehicle_44b(-1, false)) {
                *(int*)(FindPlayerVehicle_44b(-1, false) + 0x8e4) = 0;
                FindPlayerVehicle_44b(-1, false)[0x42e] |= 0x80;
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
            if (FindPlayerVehicle_44b(-1, false) != target || !target)
                return;
            if (VehDistSq_44d(this) >= 289.0f)
                return;
            state = 3;
            return;
        case 1:
            if (DistFromCentreSq_44d(this) <= 900.0 && target) {
                if (target != FindPlayerVehicle_44b(-1, false))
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
    case 0x10: case 0x11: case 0x12: case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d:
    case 0x1e: case 0x1f: case 0x20: case 0x27: case 0x28: case 0x29: case 0x2a: case 0x2c: case 0x2d:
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
                if (!FindPlayerVehicle_44b(-1, false))
                    return;
                if (*(int*)(FindPlayerVehicle_44b(-1, false) + 0x594) == 10)
                    return;
            }
            if (!FindPlayerVehicle_44b(-1, false) || g[0x4c] == 0x2c
                || Func_44d460(g[0x4c]) < (g[0x4c] != 0x10) * 2 + 2) {
                if (g[0x4c] != 0x2c && !Func_44b420(gStoredCars_9e2668[StoredCarsIndex_44b9c0(g[0x4c])]))
                    return;
                state = 3;
                return;
            }
            char* car1;
            char* car2;
            Func_44d210(&car1, &car2);
            if (!(car1 && Dist2DSq_44d((CEntity*)car1, (CEntity*)FindPlayerVehicle_44b(-1, false)) < 25.0)) {
                if (!car2)
                    return;
                if (Dist2DSq_44d((CEntity*)car2, (CEntity*)FindPlayerVehicle_44b(-1, false)) >= 25.0)
                    return;
            }
            if (gTimeInMs_44d - gLastFullMsgTime_9e3a70 <= 18000)
                return;
            if (((CVehicle_44d*)FindPlayerVehicle_44b(-1, false))->Func_70b040() == 3)
                return;
            if (((CVehicle_44d*)FindPlayerVehicle_44b(-1, false))->Func_70b040() == 5)
                return;
            SetHelpMessage_44d(gText_949960.Get("GA_21"), 0, 0, 1);
            gLastFullMsgTime_9e3a70 = gTimeInMs_44d;
            return;
        }
        case 1: {
            CVector* px = FindPlayerCoors_44d(&tmp, -1);
            CVector py;
            float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_44d(&py, -1)->y);
            if ((d > 225.0 || (d > 16.0f && (!FindPlayerVehicle_44b(-1, false)
                                             || *(int*)(FindPlayerVehicle_44b(-1, false) + 0x594) == 10)))
                && !Func_44c590())
                goto toState2;
            if (FindPlayerVehicle_44b(-1, false)) {
                int cap = (g[0x4c] != 0x10) * 2 + 2;
                if (Func_44c690(FindPlayerVehicle_44b(-1, false)) >= cap && IsPlayerOutsideGarage(0.25f))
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
            Func_44c9c0(gStoredCars_9e2668[StoredCarsIndex_44b9c0(g[0x4c])], 4);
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
            if (FindPlayerVehicle_44b(-1, false) != target || !target)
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
            *(unsigned short*)(GetPad_44d(0) + 0x10e) |= 4;
            flags &= 0xfe;
            state = 2;
            return;
        }
        if (state == 2) {
            if (!Func_44daf0())
                return;
            state = 0;
            *(unsigned short*)(GetPad_44d(0) + 0x10e) &= 0xfffb;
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
            Func_44cb10(gStoredCars_9e2668[StoredCarsIndex_44b9c0(g[0x4c])], 3);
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
        Func_44b210(gStoredCars_9e2668[StoredCarsIndex_44b9c0(g[0x4c])]);
        c = Func_44b490(gStoredCars_9e2668[StoredCarsIndex_44b9c0(g[0x4c])]);
        break;
    }
    case 0x24:
    case 0x25:
    case 0x26:
        switch (state) {
        case 0:
            if (!IsVehicleAccepted(FindPlayerVehicle_44b(-1, false)))
                return;
            goto near64;
        case 1:
            if (DistFromCentreSq_44d(this) <= 900.0)
                return;
            if (gFrameCounter_44d & 0x1f)
                return;
            if (IsVehicleAccepted(FindPlayerVehicle_44b(-1, false)) && Func_44bf80(FindPlayerVehicle_44b(-1, false)))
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
    *(unsigned short*)(GetPad_44d(0) + 0x10e) |= 4;
    FindPlayerWanted_44d(-1)[0x1e] |= 2;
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
    *(unsigned short*)(GetPad_44d(0) + 0x10e) &= 0xfffb;
    FindPlayerWanted_44d(-1)[0x1e] &= 0xfd;
    return;
closePlayerCar:
    if (FindPlayerVehicle_44b(-1, false))
        Func_44c2d0(FindPlayerVehicle_44b(-1, false));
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

int  Func_444000_450();             // 0x444000 two players
extern char  g_abaa48_450;          // 0xabaa48 replay mode
extern int   g_9e3a68_450;          // 0x9e3a68
extern int   g_bfcc64_450;          // 0xbfcc64
extern int   g_bfcc68_450;          // 0xbfcc68
extern char  g_9e3a74_450;          // 0x9e3a74
extern unsigned g_9e64f0_450;       // 0x9e64f0 garage checked this frame
extern CGarage_44b gGarages_450[50]; // 0x9e3ac0
extern char* gCamMatrix_bfc45c;     // 0xbfc45c
extern CVector gCamPos_bfc44c;      // 0xbfc44c
// every active garage updates; every 16 frames one garage clears wrecked cars (all of them inside when the
// camera is within 40 m, else the wrecked / tipped ones)
// 0x450010
void UpdateGarages_450010() {
    if (g_abaa48_450 == 1 || Func_444000_450())
        return;
    g_9e3a74_450 = 0;
    g_9e3a68_450 = g_bfcc64_450;
    g_bfcc64_450 = 0;
    g_bfcc68_450 = 0;
    for (int i = 0; i < 50; i++)
        if (((char*)&gGarages_450[i])[0x4c])
            gGarages_450[i].Update(i);
    if ((gFrameCounter_44d & 0xf) != 0xc)
        return;
    if (++g_9e64f0_450 >= 50)
        g_9e64f0_450 = 0;
    CGarage_44b* g = &gGarages_450[g_9e64f0_450];
    char* gb = (char*)g;
    if (!gb[0x4c])
        return;
    CVector* cam = gCamMatrix_bfc45c ? (CVector*)(gCamMatrix_bfc45c + 0x30) : &gCamPos_bfc44c;
    float dx = cam->x - *(float*)(gb + 0x28);
    if (!(0.0f <= dx))
        dx = -dx;
    if (!(40.0 < dx)) {
        float dy = cam->y - *(float*)(gb + 0x30);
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
extern char gHudOn_c3552a;        // 0xc3552a
extern char gScriptSpace_4503[];  // 0xac12d0
// the on-screen timer / counters (0xc0fd80): the timer's text ("mm:ss" of its script variable +0, text +0xe,
// shown +0x38) and 4 counters (0x44 each from +0x40: variable +0, second variable +4, type +0x12, text
// +0x14, shown +0x3e); +0x150 something is shown
struct COnscreenDisplay_450 { void Process(); }; // 0x4503a0
// 0x4503a0
void COnscreenDisplay_450::Process() {
    char* t = (char*)this;
    if (!gHudOn_c3552a)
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
    for (int n = 4; n; n--, c += 0x44) {
        c[0x3e] = 0;
        if (!*(int*)c)
            continue;
        int v = *(int*)(gScriptSpace_4503 + *(int*)c);
        v = v < 0 ? 0 : v;
        unsigned short type = *(unsigned short*)(c + 0x12);
        int max;
        if (type == 2)
            max = *(int*)(gScriptSpace_4503 + *(int*)(c + 4));
        if (type < 2)
            sprintf(c + 0x14, "%d", v);
        else if (type == 2)
            sprintf(c + 0x14, "%d / %d", v, max);
        c[0x3e] = 1;
        t[0x150] = 1;
    }
}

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

// the on-screen timer / counters' script commands (0xc0fd80; layout as for 0x4503a0)
struct COnscreenCmds_450 {
    void Func_4505c0(int var, const char* label, bool down);
    void Func_450610(int var, int type, const char* label, int slot);
    void Func_4506e0(int var);
    void Func_450700(int var);
};
// the timer (one) on script variable var with a text label, counting down when down; nothing if one is on
// 0x4505c0
void COnscreenCmds_450::Func_4505c0(int var, const char* label, bool down) {
    char* t = (char*)this;
    for (unsigned short i = 0; i < 1; i++, t += 0x40) {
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
    *(short*)(c + 0x3f) = 0x301;
}

// the timer on var cleared
// 0x4506e0
void COnscreenCmds_450::Func_4506e0(int var) {
    char* t = (char*)this;
    if (*(int*)t != var)
        return;
    *(int*)t = 0;
    t[4] = 0;
    *(short*)(t + 0x38) = 0x100;
}

// every counter on var cleared
// 0x450700
void COnscreenCmds_450::Func_450700(int var) {
    char* c = (char*)this + 0x40;
    for (int n = 4; n; n--, c += 0x44) {
        if (*(int*)c != var)
            continue;
        *(int*)c = 0;
        *(int*)(c + 4) = 0;
        c[8] = 0;
        *(short*)(c + 0x12) = 0;
        c[0x3e] = 0;
    }
}

// 0x4507d0
void CUnk_44a000::Func_4507d0(float a0, float a1, float a2) { field_8 = (int)(a0 * 8.0); field_a = (int)(a1 * 8.0); field_c = (int)(8.0 * a2); }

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

void Free_4509(void* p); // 0x778680
// frees an area's node data (nodes +0x804, navi nodes +0x924, links +0xa44, navi links +0xda4, link lengths
// +0xb64, link flags +0xc84)
// 0x4509e0
void CPathFind_456::UnLoadNodes(int area) {
    char* s = (char*)this;
    static const int offs[6] = { 0x804, 0x924, 0xa44, 0xda4, 0xb64, 0xc84 };
    for (int k = 0; k < 6; k++)
        if (*(void**)(s + offs[k] + area * 4))
            Free_4509(*(void**)(s + offs[k] + area * 4));
    for (int k = 0; k < 6; k++)
        *(void**)(s + offs[k] + area * 4) = 0;
}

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
bool CPathFind_456::LinkFlag2_450d70(unsigned a, unsigned b) {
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
bool CPathFind_456::LinkFlag1_4510d0(unsigned a, unsigned b) {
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

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
static int PathAreaD_4514(double v) {
    int a = (int)v;
    a = a > 0 ? a : 0;
    return a >= 7 ? 7 : a;
}
// moves (x, y) sideways by the lane offsets packed in `lanes` (low / high nibble - 7), scaled by the
// narrower width (+0x16) of the two nodes (addresses: area | node << 16)
// 0x451390
void CPathFind_456::AddLaneOffset(unsigned a, unsigned b, short lanes, float* x, float* y) {
    if ((short)a == -1 || !NodesOf(a & 0xffff) || (short)b == -1 || !NodesOf(b & 0xffff))
        return;
    unsigned char* na = (unsigned char*)NodesOf(a & 0xffff) + (a >> 16) * 0x1c;
    unsigned char* nb = (unsigned char*)NodesOf(b & 0xffff) + (b >> 16) * 0x1c;
    unsigned char w = na[0x16] < nb[0x16] ? na[0x16] : nb[0x16];
    *x = *x + (int)(((lanes & 0xfu) - 7) * w) * 0.00775f;
    w = nb[0x16] <= na[0x16] ? nb[0x16] : na[0x16];
    *y = 0.00775f * (int)((((lanes >> 4) & 0xfu) - 7) * w) + *y;
}

// a car path link's lane width from its lane counts (+0xb bits 0-2 / 3-5) or its width byte (+0xa)
struct CCarPathLink_451 { float GetLaneOffset(); };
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
void CUnk_4437ab::Func_451650(CUnk_4437ab* p0) { g_9ef5b0 = p0->field_0; g_9ef5b4 = p0->field_4; g_9ef5b8 = p0->field_8; g_9e6a6f = 1; }

// 0x451680
void CUnk_4437ab::Func_451680() { field_3c6c = 0; }

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
void RequestModel_451(int id, int flags);    // 0x408b00
static int PathArea_451(float v) {
    int a = (int)v;
    return a < 0 ? 0 : a > 6 ? 7 : a;
}
struct CPathLoadCheck_451 {
    bool ArePathsLoaded(float minX, float maxX, float minY, float maxY);
};

static int PathAreaFromCoordinate_4516(float coordinate) {
    int index = (int)((coordinate + 3000.0) / 750.0);
    return index < 0 ? 0 : index > 7 ? 7 : index;
}

// 0x451690
bool CPathLoadCheck_451::ArePathsLoaded(float minX, float maxX, float minY, float maxY) {
    int firstX = PathAreaFromCoordinate_4516(minX);
    int firstY = PathAreaFromCoordinate_4516(minY);
    int lastX = PathAreaFromCoordinate_4516(maxX);
    int lastY = PathAreaFromCoordinate_4516(maxY);
    void** nodes = (void**)((char*)this + 0x804);
    for (int x = firstX; x <= lastX; ++x) {
        for (int y = firstY; y <= lastY; ++y) {
            if (!nodes[x + y * 8])
                return false;
        }
    }
    return true;
}

extern char* gPathNodes_450[]; // 0x9e7294
extern char* gCarPathLinks_450[]; // 0x9e73b4
extern unsigned* gPathLinks_450[]; // 0x9e74d4
extern unsigned short* gPathCarLinks_450[]; // 0x9e7834

static bool HasTrafficLightOnPathLink_450(unsigned from, unsigned to) {
    unsigned area = from & 0xffff;
    const char* node = gPathNodes_450[area] + (from >> 16) * 0x1c;
    int firstLink = *(const short*)(node + 0x10);
    int linkCount = node[0x18] & 0xf;
    for (int i = 0; i < linkCount; ++i) {
        int link = firstLink + i;
        if (gPathLinks_450[area][link] == to) {
            unsigned carLink = gPathCarLinks_450[area][link];
            unsigned carArea = carLink >> 10;
            if (gPathNodes_450[carArea]
                && (gCarPathLinks_450[carArea][(carLink & 0x3ff) * 0xe + 0xc] & 3))
                return true;
        }
    }
    return false;
}

// 0x450e40
bool CVehicle::Func_450e40() {
    if (m_status != 2 && m_status != 3)
        return false;

    unsigned current = *(unsigned*)((char*)this + 0x390);
    unsigned next = *(unsigned*)((char*)this + 0x394);
    if (!gPathNodes_450[current & 0xffff] || !gPathNodes_450[next & 0xffff])
        return false;
    if (HasTrafficLightOnPathLink_450(current, next))
        return true;

    unsigned previous = *(unsigned*)((char*)this + 0x398);
    unsigned area = previous & 0xffff;
    return area != 0xffff && gPathNodes_450[area]
        && HasTrafficLightOnPathLink_450(previous, current);
}

struct CPathFind_451 {
    int ColumnFromCoordinate(float x);
    int RowFromCoordinate(float y);
    void LoadSceneForPathNodes(float x, float y, float z);
};

extern double gPathAreaOrigin_8a32a8; // 0x8a32a8

static int ClampPathCoordinate_4511(float coordinate) {
    int index = (int)((coordinate - gPathAreaOrigin_8a32a8) / 750.0);
    index &= (index <= 0) - 1;
    return index < 7 ? index : 7;
}

// 0x4511f0
int CPathFind_451::ColumnFromCoordinate(float x) {
    return ClampPathCoordinate_4511(x);
}

// 0x451220
int CPathFind_451::RowFromCoordinate(float y) {
    return ClampPathCoordinate_4511(y);
}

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

struct CVector2D_451 { float x, y; void Normalise(); }; // (unit_5fc40e.cpp calls it CVector2D_5fd)
// to unit length; (1, y) when zero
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

// 0x451fa0
void CUnk_4437ab::Func_451fa0() { field_3c6c = 0; field_3568 = 0; }

// 0x451fb0
void CPathFind_456::TrimRouteStart(CVector position, unsigned* route, short* count) {
    if (*count <= 1)
        return;
    char** areas = (char**)((char*)this + 0x804);
    char* a = areas[route[0] & 0xffff];
    char* b = areas[route[1] & 0xffff];
    if (!a || !b)
        return;
    short* first = (short*)(a + (route[0] >> 16) * 0x1c + 8);
    short* second = (short*)(b + (route[1] >> 16) * 0x1c + 8);
    float ax = (float)(first[0] * 0.125 - position.x);
    float ay = (float)(first[1] * 0.125 - position.y);
    float bx = (float)(second[0] * 0.125 - position.x);
    float by = (float)(second[1] * 0.125 - position.y);
    if (ax * bx + ay * by < 0.0f) {
        --*count;
        for (short i = 0; i < *count; ++i)
            route[i] = route[i + 1];
    }
}

void* RwMalloc_456(int size, int hint);                     // 0x778660
unsigned RwStreamRead_456(void* stream, void* buf, unsigned len); // 0x8211e0 (RenderWare)
extern char gPathAreaPriority_9e69e8[8][8]; // 0x9e69e8
extern char g_9e6a6f_454;                   // 0x9e6a6f: extra position pending
extern float gPathExtraPos_9ef5b0[3];       // 0x9ef5b0
extern unsigned gPrevTimeInMs_c0fd6c, gTimeInMs_454; // 0xc0fd6c, 0xc0fd74
struct CPool_454 { char* objects; signed char* flags; int size; };
extern CPool_454* gVehiclePool_454;          // 0xc018ac
char* FindPlayerPed_454(int player);         // 0x560ee0
CVector* FindPlayerCoors_454(CVector* out, int player); // 0x560ce0
void RequestModel_454(int id, int flags);    // 0x408b00
void RemoveModel_454(int id);                // 0x408cd0
float DistSqPointSegment_4528(const CVector& a, const CVector& b, const CVector& p); // 0x411230
struct CCamera_452 {
    bool IsSphereVisible(CVector* c, float r);           // 0x421f00
    bool IsSphereVisibleM(CVector* c, float r, void* m); // 0x421df0 (own name: overloads with two addresses resolve to neither)
};
extern CCamera_452 gCamera_452; // 0xbfc448
float FindGroundZFor3DCoord_452(float x, float y, float z, bool* found, void* e); // 0x582a50
// a ped spawn point on a random link of a random node of the area around (px, py): up to 300 nodes
// (spawn rate above a random density), 5 points on each link; a visible point lies between minR and maxR,
// an unseen one (half the time) between minOff and maxOff; then placed on the ground (within 3 m)
// 0x452280
bool CPathFind_456::GeneratePedCreationCoors(float px, float py, float minR, float maxR, float minOff,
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
            char* other = nodes[la & 0xffff] + (la >> 16) * 0x1c;
            if (((node[0x18] & 0x20) || (other[0x18] & 0x20)) && !anyNodes)
                continue;
            if ((int)(other[0x1a] & 0xf) <= density)
                continue;
            float d1 = (float)sqrt(dSq);
            double oy = ((CPathNode_456*)other)->GetPos().y - py;
            double sy = (((CPathNode_456*)other)->GetPos().y - py) * oy;
            double ox = ((CPathNode_456*)other)->GetPos().x - px;
            float d2Sq = (float)((((CPathNode_456*)other)->GetPos().x - px) * ox + sy);
            if (!(maxR > d1) && !((float)sqrt(d2Sq) < maxR))
                continue;
            for (int n = 0; n < 5; n++) {
                float f = (float)((rand() & 0xff) * 0.00390625);
                *t = f;
                CVector a, b;
                a.x = (float)(*(short*)(other + 8) * 0.125);
                a.y = (float)(*(short*)(other + 10) * 0.125);
                a.z = (float)(*(short*)(other + 12) * 0.125);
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
                bool vis = cam ? gCamera_452.IsSphereVisibleM(&p, 2.0f, (void*)cam) : gCamera_452.IsSphereVisible(&p, 2.0f);
                if (vis) {
                    if (!(minR < d) || !(maxR > d))
                        continue;
                } else if (!(minOff < d) || !(maxOff > d) || !(rand() & 1))
                    continue;
                *nodeA = *(int*)(node + 0x12);
                *nodeB = *(int*)(other + 0x12);
                *out = p;
                bool found;
                float gz = FindGroundZFor3DCoord_452(p.x, p.y, (float)(p.z + 2.0), &found, 0);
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
float CPathFind_456::CalcRoadDensity(float x, float y) {
    char* self = (char*)this;
    float sum = 0.0f;
    for (int area = 0; area < 0x40; area++) {
        char* nodes = *(char**)(self + 0x804 + area * 4);
        int count = *(int*)(self + 0x10c4 + area * 4);
        if (!nodes || count <= 0)
            continue;
        for (int i = 0; i < count; i++) {
            char* n = nodes + i * 0x1c;
            float nx = (float)(*(short*)(n + 8) * 0.125), ny = (float)(*(short*)(n + 10) * 0.125);
            if (!(fabs(nx - x) < 80.0f) || !(fabs(ny - y) < 80.0f))
                continue;
            int links = n[0x18] & 0xf;
            short base = *(short*)(n + 0x10);
            for (int k = 0; k < links; k++) {
                unsigned la = (*(unsigned**)(self + 0xa44 + area * 4))[base + k];
                char* on = *(char**)(self + 0x804 + (la & 0xffff) * 4);
                if (!on)
                    continue;
                char* o = on + (la >> 16) * 0x1c;
                float dx = (float)(*(short*)(n + 8) * 0.125) - (float)(*(short*)(o + 8) * 0.125);
                float dy = (float)(*(short*)(n + 10) * 0.125) - (float)(*(short*)(o + 10) * 0.125);
                float d = (float)sqrt(dx * dx + dy * dy);
                unsigned short navi = (*(unsigned short**)(self + 0xda4 + area * 4))[base + k];
                unsigned na = navi >> 10;
                if (*(char**)(self + 0x804 + na * 4)) {
                    unsigned char lanes = *(unsigned char*)(*(char**)(self + 0x924 + na * 4) + 0xb + (navi & 0x3ff) * 0xe);
                    sum = sum + d * (float)(lanes & 7) + (float)(lanes >> 3 & 7) * d;
                }
            }
        }
    }
    return (float)(sum / 2500.0);
}

// distance of pos from the nearest of the node's links (segments to the linked nodes, link addresses at
// +0xa44[area] from index +0x10, count +0x18 bits 0-3); links into unloaded areas are skipped
// 0x452d50
float CPathFind_456::DistToNodeLinks(const char* node, CVector pos) {
    float best = 999999.875f;
    for (int i = 0; i < (node[0x18] & 0xf); i++) {
        unsigned l = (*(unsigned**)((char*)this + 0xa44 + *(unsigned short*)(node + 0x12) * 4))[*(short*)(node + 0x10) + i];
        if (!NodesOf(l & 0xffff))
            continue;
        const char* n2 = NodesOf(l & 0xffff) + (l >> 16) * 0x1c;
        CVector a, b;
        a.x = *(short*)(node + 8) * 0.125f;
        a.y = *(short*)(node + 0xa) * 0.125f;
        a.z = *(short*)(node + 0xc) * 0.125f;
        b.y = *(short*)(n2 + 0xa) * 0.125f;
        b.z = *(short*)(n2 + 0xc) * 0.125f;
        b.x = *(short*)(n2 + 8) * 0.125f;
        float d = DistSqPointSegment_4528(a, b, pos);
        if (d <= best)
            best = d;
    }
    return sqrt(best);
}

// the area's nodes of the type (0 vehicle, 1 ped) are scored by distance (z counts 3 times; scaled 0.3) plus
// 0.2 * their distance to their links; the best under *best goes to out. a skips switched-off nodes
// (+0x18 bit 5), b nodes marked by 0x453540 (+0x19 bit 1), c must equal +0x18 bit 7
// 0x452e80
void CPathFind_456::FindNodeClosestInArea(unsigned short* out, unsigned short area, CVector pos, unsigned char type, float* best, char a, char b, unsigned char c, int) {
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
CNodeAddress_456 CPathFind_456::FindNodeClosestToCoors(CVector pos, unsigned char type, float maxDist, bool a, bool, bool b, bool c, bool noInteriors) {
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
void CPathFind_456::FindNthNodesClosestToCoors(CVector pos, unsigned char type, int n, unsigned* out, float maxDist, char a, int unused, unsigned char c, char noInteriors) {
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
CNodeAddress_456 CPathFind_456::FindNodeClosestToCoorsFavourDirection(CVector pos, int type, float dirX, float dirY) {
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
            float d = (float)fabs(n[0] * 0.125 - pos.x) + (float)fabs(n[1] * 0.125 - pos.y)
                      + (float)(fabs(n[2] * 0.125 - pos.z) * 3.0);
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
int CPathFind_456::Func_454000(char* node) {
    char* self = (char*)this;
    int n = 0;
    int cnt = node[0x18] & 0xf;
    unsigned* l = &(*(unsigned**)(self + 0xa44 + *(unsigned short*)(node + 0x12) * 4))[*(short*)(node + 0x10)];
    for (int k = 0; k < cnt; k++, l++) {
        char* a = *(char**)(self + 0x804 + (*l & 0xffff) * 4);
        if (!a)
            continue;
        unsigned char t = (unsigned char)a[(*l >> 16) * 0x1c + 0x1a] >> 4;
        if (t != 1 && t != 2)
            n++;
    }
    return n;
}

// the node's position (1/8 units) moved sideways by the lane offsets packed in `lanes`, scaled by its
// width (+0x16); 0 for no node
// 0x454540
CVector* CPathFind_456::GetNodePositionWithLane(CVector* out, unsigned addr, short lanes) {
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
void CPathFind_456::UnloadAll() {
    void** nodes = (void**)((char*)this + 0x804);
    for (int x = 0; x < 8; ++x) {
        for (int y = 0; y < 8; ++y) {
            int area = y * 8 + x;
            if (nodes[area])
                RemoveModel_454(0x63a7 + area);
        }
    }
}

// 0x454630
void CPathFind_456::UpdateStreaming(char force) {
    if (!force && !g_9e6a6f_454 && !((gPrevTimeInMs_c0fd6c ^ gTimeInMs_454) & ~0x1ffu))
        return;
    memset(gPathAreaRequested_9e6a28, 0, 0x40);
    memset(gPathAreaPriority_9e69e8, 0, 0x40);
    if (FindPlayerPed_454(-1)) {
        CVector t;
        CVector* p = FindPlayerCoors_454(&t, -1);
        MarkRegionsForCoors_4514f0(p->x, p->y, p->z, 350.0f);
    }
    if (g_9e6a6f_454) {
        MarkRegionsForCoors_4514f0(gPathExtraPos_9ef5b0[0], gPathExtraPos_9ef5b0[1], gPathExtraPos_9ef5b0[2], 300.0f);
        g_9e6a6f_454 = 0;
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
                    RemoveModel_454(id);
            } else if (!NodesOf(x + y * 8))
                RequestModel_454(id, gPathAreaPriority_9e69e8[x][y] ? 4 : 8);
        }
}

extern CPathFind_456 gPaths_455; // 0x9e6a90
// a vehicle node with flag 0x80 (+0x18) within radius (2D) of pos
// 0x4549a0
bool CPathFind_456::Func_4549a0(CVector pos, float radius) {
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
            float dx = pos.x - (float)(*(short*)(n + 8) * 0.125), dy = pos.y - (float)(*(short*)(n + 10) * 0.125);
            if (radius > (float)sqrt(dx * dx + dy * dy))
                return true;
        }
    }
    return false;
}

extern unsigned gForbiddenNode_914840; // 0x914840
extern unsigned gPathVisited_9ea710[5000]; // 0x9ea710 nodes whose distance (+0xe) to reset to 0x7ffe
// the path between the nodes of a and b (closest ones when not given or not loaded; same group +0x17):
// a bucket search (0x200 distance buckets at +4, count +0x3544) out from b's node until a's node is
// reached, then a's node and the chain back towards b into outNodes (at most maxNodes); outDist the
// distance (100000 when there is no path); checkLanes skips links without lanes that way, forbidden
// a node, anyDir allows links whose +0x18 bit 7 differs
// 0x455230
void CPathFind_456::DoPathSearch(int type, CVector a, unsigned aNode, CVector b, unsigned* outNodes,
                                 short* outCount, int maxNodes, float* outDist, float maxDist, unsigned* bNode,
                                 float maxSteps, char checkLanes, unsigned forbidden, char anyDir, char water) {
    char* self = (char*)this;
    char** nodes = (char**)(self + 0x804);
    char** buckets = (char**)(self + 4);
    int& count = *(int*)(self + 0x3544);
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
                                if (*(short*)(t + 0xe) - *(unsigned char*)(*(char**)(self + 0xb64 + area * 4) + li)
                                    == *(short*)(o + 0xe)) {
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
void CPathFind_456::FindNextNodeWandering(unsigned type, float x, float y, float z, unsigned* cur, unsigned* next,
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
    if ((short)*next == (short)orig && *((short*)next + 1) == (short)(orig >> 16) && (short)orig != -1
        && nodes[orig & 0xffff]) {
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
void CPathFind_456::FindNodePairClosestToCoors(float x, float y, float z, unsigned* first, unsigned* second, char a) {
    unsigned n[4];
    *(unsigned short*)&n[0] = 0xffff;
    *(unsigned short*)&n[2] = 0xffff;
    *(unsigned short*)&n[1] = 0xffff;
    *(unsigned short*)&n[3] = 0xffff;
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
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
void CPathFind_456::Func_455ef0(char* node, char** next1, char** next2, int off, int restore) {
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
void CPathFind_456::ComputeRoute(int type, CVector* a, CVector* b, unsigned* aNode, int* route) {
    unsigned n[8];
    for (int i = 0; i < 8; i++)
        *(unsigned short*)&n[i] = 0xffff;
    short cnt = 0;
    DoPathSearch(type, *a, *aNode, *b, n, &cnt, 8, 0, 999999.875f, 0, 999999.875f, 0, gForbiddenNode_914840, 0, 0);
    route[0] = 0;
    for (int i = 0; i < cnt; i++)
        if (route[0] < 8)
            route[++route[0]] = n[i];
}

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
        if (z1 < ((CPathNode_456*)n)->GetPos().z || !Func_450ce0(n))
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

// switches nodes in the box in all 64 areas; stored boxes inside it are dropped (sic: only the next
// record moves down, the original's copy loop does not advance), and unless c the box is stored (64 max)
// for areas loaded later (0x456780)
// 0x456a60
void CPathFind_456::SwitchRoadsInArea(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int c) {
    for (int a = 0; a < 0x40; a++)
        SwitchNodesInBox(x0, x1, y0, y1, z0, z1, off, vehicleNodes, a, c);
    int& n = *(int*)((char*)this + 0x3568);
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

// 0x458120
unsigned short CUnk_4437ab::Func_458120(unsigned short a0) { field_2e |= a0; return a0; }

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

// a pickup's position (shorts at +0x10, 1/8 units)
struct CPickupPos_458 {
    CVector* GetPosn(CVector* out);
};
// 0x458d10
void CUnk_44a000::Func_458d10(float a0, float a1, float a2) { field_10 = (int)(a0 * 8.0); field_12 = (int)(a1 * 8.0); field_14 = (int)(8.0 * a2); }

// 0x458d50
CVector* CPickupPos_458::GetPosn(CVector* out) {
    short* p = (short*)((char*)this + 0x10);
    out->x = (float)p[0] * 0.125f;
    out->y = (float)p[1] * 0.125f;
    out->z = (float)p[2] * 0.125f;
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

// 0x4582d0
CStatic_4582c0::~CStatic_4582c0() {}
