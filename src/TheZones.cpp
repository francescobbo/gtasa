#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x585a10-0x586ad0 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): zones.
extern short g_c004d8; // 0xc004d8
extern short g_c00748; // 0xc00748
extern char g_c007b9;  // 0xc007b9
extern char g_c007cd;  // 0xc007cd
class CUnk_56061a;
extern int gSaveSlotState[]; // 0xca3c54
extern float g_940130;       // 0x940130

// Zones (0x20): name +0, text label +8, box as shorts +0x10 (x1 y1 z1 x2 y2 z2), +0x1c, type +0x1e.
struct CZone_586 {
    char name[8];
    char label[8];
    short x1, y1, z1, x2, y2, z2;
    short field_1c;
    char type;  // +0x1e
    char level; // +0x1f
};
struct CZoneInfo_586 {
    char b[0xf];
    unsigned char flags0f;
    unsigned char flags10;
}; // 0x11 bytes
extern CZone_586 gNavZones_c309a0[380];     // 0xc309a0
extern CZoneInfo_586 gZoneInfo_c2eff8[380]; // 0xc2eff8
extern CZone_586 gMapZones_c2eb10[39];      // 0xc2eb10
extern short g_c30934_586;                  // 0xc30934: nav zones in use
extern short g_c2eff0;                      // 0xc2eff0: zone infos in use
extern int g_c2eff4;                        // 0xc2eff4
extern char g_c30938_586[100];              // 0xc30938
extern int g_c3099c;                        // 0xc3099c
extern short g_c2eb08_586;                  // 0xc2eb08: map zones in use
class CUnk_585a10 {                         // placeholder: class unknown (row 0x585a10)
public:
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    char pad_c[0x4];
    short field_10; // +0x10
    short field_12; // +0x12
    short field_14; // +0x14
    short field_16; // +0x16
    short field_18; // +0x18
    short field_1a; // +0x1a
};

// zone infos reset: flag bits +0xf (bits 0, 2 set; 3, 4 cleared; 5-7 cleared), +0x10 low nibble set,
// gang densities +0..+9 and +0xa cleared
// 0x585a10
void Func_585a10() {
    for (char* b = (char*)gZoneInfo_c2eff8; b < (char*)(gZoneInfo_c2eff8 + 380); b += 0x11) {
        b[0x10] |= 0xf;
        b[0xf] = b[0xf] & 0xe5 | 5;
        b[0xa] = 0;
        *(int*)b = 0;
        *(int*)(b + 4) = 0;
        *(short*)(b + 8) = 0;
        b[0xf] &= 0x1f;
    }
}

// whether the 600-unit map square of (x, y) has been visited (0xc30938, 10x10, rows from the top)
// 0x585a70
bool Func_585a70(float x, float y) {
    return g_c30938_586[(unsigned char)((x + 3000.0) / 600.0) * 10 - (unsigned char)((3000.0 + y) / 600.0) + 9] != 0;
}

// the zone's info index (+0x1c): shared with an earlier zone of the same name, else a new one
// 0x585ae0
void AssignZoneInfo_585ae0(unsigned short z) {
    for (unsigned short i = 0; i < (unsigned short)g_c30934_586; i++) {
        if (i == z)
            continue;
        if (*(int*)gNavZones_c309a0[i].name == *(int*)gNavZones_c309a0[z].name &&
            *(int*)(gNavZones_c309a0[i].name + 4) == *(int*)(gNavZones_c309a0[z].name + 4)) {
            gNavZones_c309a0[z].field_1c = gNavZones_c309a0[i].field_1c;
            return;
        }
    }
    gNavZones_c309a0[z].field_1c = g_c2eff0++;
}

// 0x585b90
bool Func_585b90(CUnk_56061a* p0, CUnk_56061a* p1) {
    if (p0->field_10 >= p1->field_10 && p0->field_16 <= p1->field_16 && p0->field_12 >= p1->field_12 && p0->field_18 <= p1->field_18 && p0->field_14 >= p1->field_14 && p0->field_1a <= p1->field_1a) {
        return true;
    }
    return false;
}

extern char g_lit_c2eb10[];                  // 0xc2eb10
extern unsigned short gNumLevelZones_c2eb08; // 0xc2eb08
extern char gLevelZones_c2eb20[][0x20];      // 0xc2eb20: shorts x1 y1 z1 x2 y2 z2, level +0xf
// the map level (country / LS / SF / LV) of pos: the first level zone containing it, else zone 0's
// 0x585be0
bool Func_585be0(CUnk_585a10* p0, CUnk_585a10* p1) {
    if (p0->field_0 >= p1->field_10) {
        if (p0->field_0 <= p1->field_16) {
            if (p0->field_4 >= p1->field_12) {
                if (p0->field_4 <= p1->field_18) {
                    if (p0->field_8 >= p1->field_14) {
                        if (p0->field_8 <= p1->field_1a) {
                            return true;
                        }
                        return false;
                    }
                }
            }
        }
    }
    return false;
}

// 0x585c80
// returns the level zero-extended (movzx eax): callers use all of eax
int GetLevelFromPosition_585c80(float* pos) {
    for (unsigned short i = 1; i < gNumLevelZones_c2eb08; i++) {
        short* z = (short*)gLevelZones_c2eb20[i];
        if ((float)z[0] <= pos[0] && pos[0] <= (float)z[3] && (float)z[1] <= pos[1] && pos[1] <= (float)z[4] && (float)z[2] <= pos[2] && pos[2] <= (float)z[5])
            return (unsigned char)gLevelZones_c2eb20[i][0xf];
    }
    return (unsigned char)gLevelZones_c2eb20[0][0xf];
}

extern unsigned short gNumNavigZones_c30934; // 0xc30934
extern char gNavigZones_c309a0[][0x20];      // 0xc309a0: shorts x1 y1 z1 x2 y2 z2 at +0x10, flag +0x1e
// the smallest navigation zone containing pos (zone 0 if none); skipFlagged ignores flagged zones
// 0x585d70
char* FindSmallestZone(float* pos, char skipFlagged) {
    short* z0 = (short*)(gNavigZones_c309a0[0] + 0x10);
    unsigned best = z0[3] - z0[0] - z0[1] + z0[4];
    char* res = gNavigZones_c309a0[0];
    for (unsigned i = 1; i < gNumNavigZones_c30934; i++) {
        char* r = gNavigZones_c309a0[i];
        short* z = (short*)(r + 0x10);
        if ((!skipFlagged || !r[0x1e]) && (float)z[0] <= pos[0] && pos[0] <= (float)z[3] && (float)z[1] <= pos[1] && pos[1] <= (float)z[4] && (float)z[2] <= pos[2] && pos[2] <= (float)z[5]) {
            unsigned size = z[4] - z[1] - z[0] + z[3];
            if (size < best) {
                res = r;
                best = size;
            }
        }
    }
    return res;
}
extern char gZoneInfos_c2eff8[][0x11]; // 0xc2eff8
// the zone info of pos (and the zone)
// 0x585e90
char* GetZoneInfo(float* pos, char** zone) {
    char* z = FindSmallestZone(pos, 0);
    if (z) {
        if (zone)
            *zone = z;
        return gZoneInfos_c2eff8[*(unsigned short*)(z + 0x1c)];
    }
    if (zone)
        *zone = gNavigZones_c309a0[0];
    return gZoneInfos_c2eff8[0];
}

extern unsigned char gGangColR_586[12]; // 0x944164
extern unsigned char gGangColG_586[12]; // 0x944170
extern unsigned char gGangColB_586[12]; // 0x94417c
bool IsZoneInfoListed(char* info);      // 0x446e80
// zone infos' radar colour from their gang densities (the first three gangs): weighted average colour
// (+0xb..+0xd), alpha +0xe = 3 * total clamped to 55..120, flag bit 5 of +0xf when shown
// 0x585ee0
void Func_585ee0(bool off) {
    for (int k = 0; k < (unsigned short)g_c2eff0; k++) {
        unsigned char* info = (unsigned char*)&gZoneInfo_c2eff8[k];
        int r = 0, g = 0, b = 0, total = 0;
        for (int i = 0; i < 10; i++)
            if (i == 1 || i == 0 || i == 2) {
                unsigned u = info[i];
                r += gGangColR_586[i] * u;
                g += gGangColG_586[i] * u;
                total += u;
                b += gGangColB_586[i] * u;
            }
        if (total && !off && IsZoneInfoListed((char*)info))
            info[0xf] = info[0xf] & 0xbf | 0x20;
        else
            info[0xf] &= 0x9f;
        int a = total * 3;
        if (a > 120)
            a = 120;
        info[0xe] = (unsigned char)a;
        if (total) {
            unsigned char c = (unsigned char)a;
            if (c <= 0x37)
                c = 0x37;
            info[0xe] = c;
        }
        if (total <= 1)
            total = 1;
        info[0xb] = (unsigned char)(r / total);
        info[0xc] = (unsigned char)(g / total);
        info[0xd] = (unsigned char)(b / total);
    }
}

// 0x586120
int Func_586120(unsigned short a0) { return (a0 << 5) + (intptr_t)g_lit_c2eb10; }

static void ClearZone_586(CZone_586& z, char type) {
    memset(z.name, 0, 16);
    z.x1 = z.y1 = z.z1 = z.x2 = z.y2 = z.z2 = 0;
    z.type = type;
    z.field_1c = 0;
}
static void SetWholeMap_586(CZone_586& z, const char* name) {
    strcpy(z.name, name);
    strcpy(z.label, name);
    z.x1 = -3000;
    z.y1 = -3000;
    z.z1 = -2000;
    z.x2 = 3000;
    z.y2 = 3000;
    z.z2 = 2000;
}
// zones: clears the tables; zone 0 of each list covers the whole map
// 0x586200
void Func_586200() {
    for (int i = 0; i < 380; i++)
        ClearZone_586(gNavZones_c309a0[i], 0);
    for (int i = 0; i < 380; i++) {
        CZoneInfo_586& z = gZoneInfo_c2eff8[i];
        z.flags10 |= 0xf;
        z.flags0f = (z.flags0f & 0xe5) | 5;
        z.b[0xa] = 0;
        memset(z.b, 0, 10);
        z.flags0f &= 0x1f;
    }
    g_c30934_586 = 1;
    g_c2eff0 = 1;
    g_c2eff4 = 0;
    memset(g_c30938_586, 0, 100);
    SetWholeMap_586(gNavZones_c309a0[0], "SAN_AND");
    *(short*)&gNavZones_c309a0[0].type = 0;
    g_c3099c = 0;
    for (int i = 0; i < 39; i++)
        ClearZone_586(gMapZones_c2eb10[i], 3);
    g_c2eb08_586 = 1;
    gMapZones_c2eb10[0].level = 0;
    SetWholeMap_586(gMapZones_c2eb10[0], "THEMAP");
}

static void UpperZoneName_586(char* s) {
    for (unsigned short n = (unsigned short)strlen(s); n; n--, s++)
        if ((unsigned char)*s > 0x60 && (unsigned char)*s < 0x7b)
            *s -= 0x20;
}
// a zone from an IPL zone line: types 0/1 are navigation zones, 3 map zones (names upper-cased, 7 chars)
float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
extern char g_abbe24;                                  // 0xabbe24
extern int gCurrArea;                                  // 0xbffbe4
// the player's level (0xc3099c); outside interiors the map square under the player becomes visited
// 0x5863a0
void Func_5863a0() {
    float pos[3];
    FindPlayerCoors_560ce0(pos, -1);
    g_c3099c = GetLevelFromPosition_585c80(pos);
    if (g_abbe24 || gCurrArea || Func_585a70(pos[0], pos[1]))
        return;
    float x = pos[0] < 2999.0f ? pos[0] : 2999.0f;
    float y = pos[1] < 2999.0f ? pos[1] : 2999.0f;
    x = x > -2999.0f ? x : -2999.0f;
    y = y > -2999.0f ? y : -2999.0f;
    char row = (char)((y + 3000.0) / 600.0);
    g_c2eff4++;
    g_c30938_586[(unsigned char)((3000.0 + x) / 600.0) * 10 + (unsigned char)(9 - row)] = 1;
}

// 0x5864d0
void CreateZone_5864d0(char* name, int type, float x1, float y1, float z1, float x2, float y2, float z2,
                       char level, char* text) {
    char n[8], t[8];
    UpperZoneName_586(name);
    strncpy(n, name, 7);
    n[7] = 0;
    UpperZoneName_586(text);
    strncpy(t, text, 7);
    t[7] = 0;
    CZone_586* z;
    if (type < 0)
        return;
    if (type < 2) {
        unsigned short i = (unsigned short)g_c30934_586;
        z = &gNavZones_c309a0[i];
        strcpy(z->name, n);
        strcpy(z->label, t);
        z->type = (char)type;
        z->x1 = (short)x1;
        z->y1 = (short)y1;
        z->z1 = (short)z1;
        z->x2 = (short)x2;
        z->y2 = (short)y2;
        z->z2 = (short)z2;
        z->level = level;
        AssignZoneInfo_585ae0(i);
        g_c30934_586 = i + 1;
    } else if (type == 3) {
        z = &gMapZones_c2eb10[g_c2eb08_586];
        strcpy(z->name, n);
        strcpy(z->label, t);
        z->type = 3;
        z->x1 = (short)x1;
        z->y1 = (short)y1;
        z->z1 = (short)z1;
        z->x2 = (short)x2;
        z->y2 = (short)y2;
        g_c2eb08_586++;
        z->z2 = (short)z2;
        z->level = level;
    }
}

// 0x586780
void AddParticles() {}

// index of the navigation zone named name (only for type 2), -1 otherwise
// 0x586840
int Func_586840(const char* name, int type) {
    int key[2] = {0, 0};
    strcpy((char*)key, name);
    if (type == 2)
        for (unsigned short i = 0; i < gNumNavigZones_c30934; i++)
            if (*(int*)gNavigZones_c309a0[i] == key[0] && *(int*)(gNavigZones_c309a0[i] + 4) == key[1])
                return i;
    return -1;
}

extern unsigned gTimeMs; // 0xc0fd74
// every 5 s outside interiors: 0x5863a0
// 0x586900
void Func_586900() {
    static unsigned last = gTimeMs - 5000;
    if (gCurrArea) {
        last = gTimeMs;
        return;
    }
    if (gTimeMs - last > 5000) {
        Func_5863a0();
        last = gTimeMs;
    }
}

// 0x586990
void CUnk_56061a::Func_586990(char a0) { field_1 = a0; }

// 0x5869a0
bool Func_5869a0() {
    if (g_c00748 && !g_c004d8) {
        return true;
    }
    return false;
}

// 0x586a90
bool Func_586a90() {
    if (g_c007b9 && !g_c007cd) {
        return true;
    }
    return false;
}

// 0x586ab0
void Func_586ab0(float a0) { g_940130 = a0; }

// 0x586ac0
int Func_586ac0(int a0) { return gSaveSlotState[a0]; }

// bulk pass (agent 5)
// 0x585a50
void Func_585a50() {
    g_c2eff4 = 0;
    memset(g_c30938_586, 0, 100);
}

// the nav zone's record
// 0x586100
CZone_586* Func_586100(unsigned short i) { return &gNavZones_c309a0[i]; }

// distance between two zones' boxes (per axis the gap when they don't overlap)
// 0x586140
float Func_586140(CZone_586* a, CZone_586* b) {
    float dx = 0.0f;
    float dy = 0.0f;
    if (a->x1 > b->x2)
        dx = (float)(a->x1 - b->x2) + 0.0f;
    else if (a->x2 < b->x1)
        dx = (float)(b->x1 - a->x2) + 0.0f;
    if (a->y1 > b->y2)
        dy = 0.0f + (a->y1 - b->y2);
    else if (a->y2 < b->y1)
        dy = 0.0f + (b->y1 - a->y2);
    return sqrtf(dx * dx + dy * dy);
}

bool Func_585be0(CUnk_585a10* p0, CUnk_585a10* p1); // 0x585be0
// pos in a nav zone of that name (type 0: the label +8, type 2: the name +0; 8 bytes compared)
// 0x586790
bool Func_586790(CVector* pos, int nameLo, int nameHi, int type) {
    if (type == 0) {
        unsigned short n = (unsigned short)g_c30934_586;
        for (unsigned short i = 0; i < n; i++) {
            CZone_586* z = &gNavZones_c309a0[i];
            if (*(int*)z->label == nameLo && *(int*)(z->label + 4) == nameHi && Func_585be0((CUnk_585a10*)pos, (CUnk_585a10*)z))
                return true;
        }
    } else if (type == 2) {
        unsigned short n = (unsigned short)g_c30934_586;
        for (unsigned short i = 0; i < n; i++) {
            CZone_586* z = &gNavZones_c309a0[i];
            if (*(int*)z->name == nameLo && *(int*)(z->name + 4) == nameHi && Func_585be0((CUnk_585a10*)pos, (CUnk_585a10*)z))
                return true;
        }
    }
    return false;
}

// the zone's info: colour (r +0xb, g +0xc, b +0xd) and bits 5-6 of +0xf
// 0x5868c0
void Func_5868c0(unsigned short zone, char bits, unsigned char r, unsigned char g, unsigned char b) {
    CZoneInfo_586* info = &gZoneInfo_c2eff8[(unsigned short)gNavZones_c309a0[zone].field_1c];
    info->b[0xb] = r;
    info->flags0f ^= ((bits << 5) ^ info->flags0f) & 0x60;
    info->b[0xc] = g;
    info->b[0xd] = b;
}
