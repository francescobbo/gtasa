#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Zone.h"
#include "PS2Keyboard.h"
#include "Timer.h"
#include "ZoneInfo.h"
#include "DataGlobalsC.h"
#include "Pad.h"
#include "KeyboardState.h"
#include "TheZones.h"
#include "MouseState.h"
extern char gHideAllFrontEndMapBlips; // 0xabbe21
extern char gRadarShowBlipOnAllLevels; // 0xabbe22
extern char gRadarZoomValue; // 0xabbe23
extern char gPlayerIsOffTheMap; // 0xabbe24
extern char gRiotIntensity; // 0xabbe25
extern char gPlayerHasMetDebbieHarry; // 0xabbe26
CZone gMapZoneArray[39]; // 0xc2eb10 name: Android CTheZones::MapZoneArray (and the zone statics below)
CZoneInfo gZoneInfos[380]; // 0xc2eff8
CZone gNavigationZoneArray[380]; // 0xc309a0 name: Android CTheZones::NavigationZoneArray
unsigned short gTotalNumberOfZoneInfos; // 0xc2eff0 zone infos in use (AssignZoneInfo_585ae0 hands out the next); name: Android CTheZones::TotalNumberOfZoneInfos
unsigned int gZonesRevealed; // 0xc2eff4 name: Android CTheZones::ZonesRevealed
unsigned short gTotalNumberOfNavigationZones; // 0xc30934 name: Android CTheZones::TotalNumberOfNavigationZones
char gZonesVisited[100]; // 0xc30938 name: Android CTheZones::ZonesVisited

// Unit 0x585a10-0x586ad0 (split from FindPlayer.cpp; start: low objmap boundary, behaviour agrees): zones.
extern float gLodDistScale;       // 0x940130

extern int gZonesCurrLevel;                        // 0xc3099c
// zone infos reset: flag bits +0xf (bits 0, 2 set; 3, 4 cleared; 5-7 cleared), +0x10 low nibble set,
// gang densities +0..+9 and +0xa cleared
// CZoneInfo with its last two bytes as the original's bitfields (names from the Android source's zones.h); the shared
// header has them as plain bytes. All members are bytes: same layout.
struct CZoneInfoBits_585a10 {
    unsigned char aGangStrengths[10];        // +0x0
    unsigned char DealerStrength;            // +0xa
    unsigned char ZoneColor[4];              // +0xb
    unsigned char ZonePopulationType : 5;    // +0xf
    unsigned char RadarMode : 2;
    unsigned char bNoCops : 1;
    unsigned char ZonePopulationRace : 4;    // +0x10
};
typedef char CZoneInfoBits_585a10_size_check[sizeof(CZoneInfoBits_585a10) == sizeof(CZoneInfo) ? 1 : -1];
// 0x585a10
void ResetZonePopulation() {
    CZoneInfoBits_585a10* infos = (CZoneInfoBits_585a10*)gZoneInfos;
    for (int i = 0; i < 380; i++) {
        infos[i].ZonePopulationType = 5;
        infos[i].ZonePopulationRace = 0xf;
        infos[i].DealerStrength = 0;
        for (int c = 0; c < 10; c++)
            infos[i].aGangStrengths[c] = 0;
        infos[i].RadarMode = 0;
        infos[i].bNoCops = 0;
    }
}

// whether the 600-unit map square of (x, y) has been visited (0xc30938, 10x10, rows from the top)
// 0x585a70
bool Func_585a70(float x, float y) {
    return gZonesVisited[(unsigned char)((x + 3000.0) / 600.0) * 10 - (unsigned char)((3000.0 + y) / 600.0) + 9] != 0;
}

// the zone's info index (+0x1c): shared with an earlier zone of the same name, else a new one
// 0x585ae0
void AssignZoneInfo_585ae0(unsigned short z) {
    for (unsigned short i = 0; i < gTotalNumberOfNavigationZones; i++) {
        if (i == z)
            continue;
        if (gNavigationZoneArray[i].nameWords[0] == gNavigationZoneArray[z].nameWords[0] &&
            gNavigationZoneArray[i].nameWords[1] == gNavigationZoneArray[z].nameWords[1]) {
            gNavigationZoneArray[z].m_ZoneInfoIndex = gNavigationZoneArray[i].m_ZoneInfoIndex;
            return;
        }
    }
    gNavigationZoneArray[z].m_ZoneInfoIndex = gTotalNumberOfZoneInfos++;
}

// 0x585b90
bool Func_585b90(CZone* p0, CZone* p1) {
    if (p0->x1 >= p1->x1 && p0->x2 <= p1->x2 && p0->y1 >= p1->y1 && p0->y2 <= p1->y2 && p0->z1 >= p1->z1 && p0->z2 <= p1->z2) {
        return true;
    }
    return false;
}

// the map level (country / LS / SF / LV) of pos: the first level zone containing it, else zone 0's
// 0x585be0
bool Func_585be0(CVector* p0, CZone* p1) {
    if (p0->x >= p1->x1) {
        if (p0->x <= p1->x2) {
            if (p0->y >= p1->y1) {
                if (p0->y <= p1->y2) {
                    if (p0->z >= p1->z1) {
                        if (p0->z <= p1->z2) {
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

// name: Android CTheZones::GetLevelFromPosition
// 0x585c80
// returns the level zero-extended (movzx eax): callers use all of eax
int GetLevelFromPosition(float* pos) {
    for (unsigned short i = 1; i < gNumLevelZones; i++) {
        CZone* z = &gMapZoneArray[i];
        if ((float)z->x1 <= pos[0] && pos[0] <= (float)z->x2 && (float)z->y1 <= pos[1] && pos[1] <= (float)z->y2 && (float)z->z1 <= pos[2] && pos[2] <= (float)z->z2)
            return (unsigned char)z->level;
    }
    return (unsigned char)gMapZoneArray[0].level;
}

// the smallest navigation zone containing pos (zone 0 if none); skipFlagged ignores flagged zones
// 0x585d70
CZone* FindSmallestZone(float* pos, char skipFlagged) {
    CZone* z0 = &gNavigationZoneArray[0];
    unsigned best = z0->x2 - z0->x1 - z0->y1 + z0->y2;
    CZone* res = &gNavigationZoneArray[0];
    for (unsigned i = 1; i < gTotalNumberOfNavigationZones; i++) {
        CZone* r = &gNavigationZoneArray[i];
        CZone* z = r;
        if ((!skipFlagged || !r->type) && (float)z->x1 <= pos[0] && pos[0] <= (float)z->x2 && (float)z->y1 <= pos[1] && pos[1] <= (float)z->y2 && (float)z->z1 <= pos[2] && pos[2] <= (float)z->z2) {
            unsigned size = z->y2 - z->y1 - z->x1 + z->x2;
            if (size < best) {
                res = r;
                best = size;
            }
        }
    }
    return res;
}
// the zone info of pos (and the zone)
// 0x585e90
CZoneInfo* GetZoneInfo(float* pos, CZone** zone) {
    CZone* z = FindSmallestZone(pos, 0);
    CZoneInfo* info;
    if (z) {
        if (zone)
            *zone = z;
        info = &gZoneInfos[(unsigned short)z->m_ZoneInfoIndex];
        return info;
    }
    if (zone) {
        CZone* first = &gNavigationZoneArray[0];
        *zone = first;
    }
    info = &gZoneInfos[0];
    return info;
}

extern unsigned char gGangColR[12]; // 0x944164
extern unsigned char gGangColG[12]; // 0x944170
extern unsigned char gGangColB[12]; // 0x94417c
bool IsZoneInfoListed(CZoneInfo* info);      // 0x446e80
// zone infos' radar colour from their gang densities (the first three gangs): weighted average colour
// (+0xb..+0xd), alpha +0xe = 3 * total clamped to 55..120, flag bit 5 of +0xf when shown
// 0x585ee0
void Func_585ee0(bool off) {
    for (int k = 0; k < gTotalNumberOfZoneInfos; k++) {
        CZoneInfo* info = &gZoneInfos[k];
        int r = 0, g = 0, b = 0, total = 0;
        for (int i = 0; i < 10; i++)
            if (i == 1 || i == 0 || i == 2) {
                unsigned u = info->GangStrength[i];
                r += gGangColR[i] * u;
                g += gGangColG[i] * u;
                total += u;
                b += gGangColB[i] * u;
            }
        if (total && !off && IsZoneInfoListed(info))
            info->m_popFlags = info->m_popFlags & 0xbf | 0x20;
        else
            info->m_popFlags &= 0x9f;
        int a = total * 3;
        if (a > 120)
            a = 120;
        info->ZoneColor[3] = (unsigned char)a;
        if (total) {
            unsigned char c = (unsigned char)a;
            if (c <= 0x37)
                c = 0x37;
            info->ZoneColor[3] = c;
        }
        if (total <= 1)
            total = 1;
        info->ZoneColor[0] = (unsigned char)(r / total);
        info->ZoneColor[1] = (unsigned char)(g / total);
        info->ZoneColor[2] = (unsigned char)(b / total);
    }
}

// 0x586120
CZone* Func_586120(unsigned short a0) { return &gMapZoneArray[a0]; }

static void ClearZone_586(CZone& z, char type) {
    memset(z.name, 0, 16);
    z.x1 = z.y1 = z.z1 = z.x2 = z.y2 = z.z2 = 0;
    z.type = type;
    z.m_ZoneInfoIndex = 0;
}
static void SetWholeMap_586(CZone& z, const char* name) {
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
        ClearZone_586(gNavigationZoneArray[i], 0);
    for (int i = 0; i < 380; i++) {
        CZoneInfo& z = gZoneInfos[i];
        z.PopRaces |= 0xf;
        z.m_popFlags = (z.m_popFlags & 0xe5) | 5;
        z.DealerStrength = 0;
        memset(z.GangStrength, 0, 10);
        z.m_popFlags &= 0x1f;
    }
    gTotalNumberOfNavigationZones = 1;
    gTotalNumberOfZoneInfos = 1;
    gZonesRevealed = 0;
    memset(gZonesVisited, 0, 100);
    SetWholeMap_586(gNavigationZoneArray[0], "SAN_AND");
    CZone* whole = &gNavigationZoneArray[0];
    whole->type = 0;
    whole->level = 0;
    gZonesCurrLevel = 0;
    for (int i = 0; i < 39; i++)
        ClearZone_586(gMapZoneArray[i], 3);
    gNumLevelZones = 1;
    gMapZoneArray[0].level = 0;
    SetWholeMap_586(gMapZoneArray[0], "THEMAP");
}

static void UpperZoneName_586(char* s) {
    for (unsigned short n = (unsigned short)strlen(s); n; n--, s++)
        if ((unsigned char)*s > 0x60 && (unsigned char)*s < 0x7b)
            *s -= 0x20;
}
// a zone from an IPL zone line: types 0/1 are navigation zones, 3 map zones (names upper-cased, 7 chars)
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
// the player's level (0xc3099c); outside interiors the map square under the player becomes visited
// 0x5863a0
void Func_5863a0() {
    CVector pos;
    FindPlayerCoors_560ce0(&pos, -1);
    gZonesCurrLevel = GetLevelFromPosition(&pos.x);
    if (gPlayerIsOffTheMap || gCurrArea || Func_585a70(pos.x, pos.y))
        return;
    float x = pos.x < 2999.0f ? pos.x : 2999.0f;
    float y = pos.y < 2999.0f ? pos.y : 2999.0f;
    x = x > -2999.0f ? x : -2999.0f;
    y = y > -2999.0f ? y : -2999.0f;
    char row = (char)((y + 3000.0) / 600.0);
    gZonesRevealed++;
    gZonesVisited[(unsigned char)((3000.0 + x) / 600.0) * 10 + (unsigned char)(9 - row)] = 1;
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
    CZone* z;
    if (type < 0)
        return;
    if (type < 2) {
        unsigned short i = gTotalNumberOfNavigationZones;
        z = &gNavigationZoneArray[i];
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
        gTotalNumberOfNavigationZones = i + 1;
    } else if (type == 3) {
        z = &gMapZoneArray[gNumLevelZones];
        strcpy(z->name, n);
        strcpy(z->label, t);
        z->type = 3;
        z->x1 = (short)x1;
        z->y1 = (short)y1;
        z->z1 = (short)z1;
        z->x2 = (short)x2;
        z->y2 = (short)y2;
        gNumLevelZones++;
        z->z2 = (short)z2;
        z->level = level;
    }
}

// 0x586780
void AddParticles() {}

// index of the navigation zone named name (only for type 2), -1 otherwise
// 0x586840
int GetNavZoneIndexByName(const char* name, int type) {
    int key[2] = {0, 0};
    strcpy((char*)key, name);
    if (type == 2)
        for (unsigned short i = 0; i < gTotalNumberOfNavigationZones; i++)
            if (gNavigationZoneArray[i].nameWords[0] == key[0] && gNavigationZoneArray[i].nameWords[1] == key[1])
                return i;
    return -1;
}

// every 5 s outside interiors: 0x5863a0
// 0x586900
void Func_586900() {
    static unsigned last = gTimeMs - 5000;
    // `!gCurrArea` first: that is the direction whose early block the original keeps out of line
    if (!gCurrArea) {
        if (gTimeMs - last > 5000) {
            Func_5863a0();
            last = gTimeMs;
        }
    } else {
        last = gTimeMs;
    }
}

// 0x586990
void CZoneByteSetter::Func_586990(char a0) { field_1 = a0; }

// name: Android CPad::GetEscapeJustDown (Esc, key code 1000, just pressed)
// 0x5869a0
bool CPad::GetEscapeJustDown() {
    if (gNewKeyState.extended[0] && !gOldKeyState.extended[0]) {
        return true;
    }
    return false;
}

// 0x586a90
bool Func_586a90() {
    if (gMouseCur.rmb && !gMouseOld.rmb) {
        return true;
    }
    return false;
}

// 0x586ab0
void Func_586ab0(float a0) { gLodDistScale = a0; }

// 0x586ac0
int Func_586ac0(int a0) { return gSaveSlotState[a0]; }

// bulk pass (agent 5)
// name: Android CTheZones::ResetZonesRevealed (same body)
// 0x585a50
void ResetZonesRevealed() {
    gZonesRevealed = 0;
    memset(gZonesVisited, 0, 100);
}

// the nav zone's record
// 0x586100
CZone* Func_586100(unsigned short i) { return &gNavigationZoneArray[i]; }

// distance between two zones' boxes (per axis the gap when they don't overlap)
// 0x586140
float Func_586140(CZone* a, CZone* b) {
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

bool Func_585be0(CVector* p0, CZone* p1); // 0x585be0
// pos in a nav zone of that name (type 0: the label +8, type 2: the name +0; 8 bytes compared)
// 0x586790
bool Func_586790(CVector* pos, CZoneName name, int type) {
    if (type == 0) {
        unsigned short n = gTotalNumberOfNavigationZones;
        for (unsigned short i = 0; i < n; i++) {
            CZone* z = &gNavigationZoneArray[i];
            if (z->labelWords[0] == name.words[0] && z->labelWords[1] == name.words[1] && Func_585be0(pos, z))
                return true;
        }
    } else if (type == 2) {
        unsigned short n = gTotalNumberOfNavigationZones;
        for (unsigned short i = 0; i < n; i++) {
            CZone* z = &gNavigationZoneArray[i];
            if (z->nameWords[0] == name.words[0] && z->nameWords[1] == name.words[1] && Func_585be0(pos, z))
                return true;
        }
    }
    return false;
}

// the zone's info: colour (r +0xb, g +0xc, b +0xd) and bits 5-6 of +0xf
// 0x5868c0
void SetZoneColour(unsigned short zone, char bits, unsigned char r, unsigned char g, unsigned char b) {
    CZoneInfo* info = &gZoneInfos[(unsigned short)gNavigationZoneArray[zone].m_ZoneInfoIndex];
    info->ZoneColor[0] = r;
    info->m_popFlags ^= ((bits << 5) ^ info->m_popFlags) & 0x60;
    info->ZoneColor[1] = g;
    info->ZoneColor[2] = b;
}
