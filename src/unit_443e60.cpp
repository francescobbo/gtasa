#include "Placeable.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"

// Unit 0x443e60-0x44a000 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): game-logic
// state (0x4441f0) and more.
extern int g_c100d0; // 0xc100d0
extern int g_c10260; // 0xc10260
extern char g_916448; // 0x916448
extern char g_916449; // 0x916449
extern int g_9e25ec; // 0x9e25ec
extern float g_9e25fc; // 0x9e25fc
extern int g_9e2604; // 0x9e2604
extern char g_9e2630; // 0x9e2630
extern int g_9e2634; // 0x9e2634
extern char g_9e2640; // 0x9e2640
extern char g_9e2306; // 0x9e2306
extern char g_9e2307; // 0x9e2307
extern int g_9e230c; // 0x9e230c
extern int g_9e2358; // 0x9e2358
extern int g_9e2360; // 0x9e2360
extern char g_9e2364; // 0x9e2364
extern int g_9e2368; // 0x9e2368
extern int g_9e236c; // 0x9e236c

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

extern int  gCurrArea_4449;  // 0xbffbe4
extern char g_9e0c9d_4449;   // 0x9e0c9d
extern char g_bffc14_4449;   // 0xbffc14
CVector* FindPlayerCoors_4449(CVector* out, int player); // 0x560ce0
bool TestSegments2D_444(float px, float py, float dx, float dy, float qx, float qy, float ex, float ey); // 0x412340
// the 2D point is inside the polygon (n vertices of 3 floats): odd number of crossings of a ray along x
// 0x444360
int IsPointInPolygon_444360(const float* v, int n, float x, float y, float) {
    int hits = 0;
    for (int i = 0, k = 1; i < n; i++, k++) {
        const float* a = v + i * 3;
        const float* b = v + (k % n) * 3;
        float dy = b[1] - a[1];
        float dx = b[0] - a[0];
        if (TestSegments2D_444(x, y, 1000000.0f, 0.0f, a[0], a[1], dx, dy))
            hits++;
    }
    return hits & 1;
}

extern unsigned gFrameCounter_4444; // 0xc0fd40
struct CPedIntelligence_4444 { int Func_61d410(); };  // 0x61d410
struct CPed_4444 { void Func_626b30(int level); };    // 0x626b30
float GetStatValue_4444(unsigned short stat);          // 0x56f540
char* FindPlayerPed_4444(int player);                  // 0x560ee0
char* FindPlayerWanted_4444(int player);               // 0x560f00
extern float gArea1_914730[10][3]; // 0x914730
extern float gArea2_9146c0[9][3];  // 0x9146c0
// (forced, or every 32 frames) a player below 950 m, not busy (0x61d410) and with a wanted level under 4
// gets wanted level 4 inside polygon 0x914730 while stat 0xb5 < 1, inside 0x9146c0 while it is <= 0
// 0x444410
void CheckRestrictedAreas_444410(char force) {
    if (!force && (gFrameCounter_4444 & 0x1f) != 0x12)
        return;
    CVector t;
    if (!(FindPlayerCoors_4449(&t, -1)->z <= 950.0))
        return;
    if (((CPedIntelligence_4444*)*(char**)(FindPlayerPed_4444(-1) + 0x47c))->Func_61d410())
        return;
    char* pd = FindPlayerPed_4444(-1);
    char* w = *(char***)(pd + 0x480) ? **(char***)(pd + 0x480) : 0;
    if (*(int*)(w + 0x2c) >= 4)
        return;
    if (GetStatValue_4444(0xb5) < 1.0f) {
        CVector* p = FindPlayerCoors_4449(&t, -1);
        if (IsPointInPolygon_444360(&gArea1_914730[0][0], 10, p->x, p->y, p->z)) {
            ((CPed_4444*)FindPlayerPed_4444(-1))->Func_626b30(4);
            if (force)
                *(int*)(FindPlayerWanted_4444(-1) + 0xc) = 0;
        }
    }
    if (GetStatValue_4444(0xb5) <= 0.0f) {
        CVector* p = FindPlayerCoors_4449(&t, -1);
        if (IsPointInPolygon_444360(&gArea2_9146c0[0][0], 9, p->x, p->y, p->z)) {
            ((CPed_4444*)FindPlayerPed_4444(-1))->Func_626b30(4);
            if (force)
                *(int*)(FindPlayerWanted_4444(-1) + 0xc) = 0;
        }
    }
}

// the player is outside, not above 950 m, and either 0x9e0c9d is set or (with 0xbffc14) he is in one of
// two rectangles (1620..2824 x -2178..-1067, 157..1630 x -1950..-1192)
// 0x4449a0
bool IsPlayerInSpecialArea_4449a0() {
    CVector t;
    if (!(FindPlayerCoors_4449(&t, -1)->z <= 950.0) || gCurrArea_4449)
        return false;
    if (g_9e0c9d_4449)
        return true;
    if (!g_bffc14_4449)
        return false;
    CVector p;
    FindPlayerCoors_4449(&p, -1);
    if (1620.0 < p.x && p.x < 2824.0f && -2178.0f < p.y && p.y < -1067.0f)
        return true;
    if (157.0f < p.x && p.x < 1630.0 && p.y > -1950.0 && p.y < -1192.0f)
        return true;
    return false;
}

// 0x444b40
float CPlaceable::GetHeading() {
    if (m_matrix)
        return atan2(-m_matrix->up.x, m_matrix->up.y);
    return m_placement.heading;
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

// 0x444ba0
CWeapon::CWeapon() {
    field_14 = 0;
    field_18 = 0;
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

extern float g_9e2654_446, g_9e2658_446; // 0x9e2654, 0x9e2658: a position (x, y)
extern int   g_9e2624_446;              // 0x9e2624: a gang index
CVector* FindPlayerCoors_446(CVector* out, int player); // 0x560ce0
// with 0x9e25ec set and the player within 150 m (2D) of 0x9e2654, the gang 0x9e2624 joins the mask
// 0x446c00
void AddGangNearPosition_446c00(unsigned* mask) {
    if (!g_9e25ec)
        return;
    CVector t;
    CVector* p = FindPlayerCoors_446(&t, -1);
    float dx = p->x - g_9e2654_446;
    float dy = p->y - g_9e2658_446;
    if (sqrt(dy * dy + dx * dx) < 150.0f)
        *mask |= 1 << (g_9e2624_446 & 0x1f);
}

struct CPool_4489 { char* objects; signed char* flags; int size; };
extern CPool_4489* gVehiclePool_4489; // 0xc018ac (0xa18)
struct CVehicle_4489 { void Func_70ffe0(int a); }; // 0x70ffe0
extern char g_9e2631_446;          // 0x9e2631
extern int  g_9147a8_446;          // 0x9147a8
extern char gZoneInfos_c2eff8[][0x11]; // 0xc2eff8
extern int  g_9e2634_446;          // 0x9e2634: count
extern int  g_9e2608_446[];        // 0x9e2608: zone indices
extern char gZones_c309bc[][0x20]; // 0xc309bc (+0: zone info index, word)
// the zone info is one of the listed zones' (or the single one at 0x9147a8 with 0x9e2631); true when none
// is listed
// 0x446e80
bool IsZoneInfoListed_446e80(char* zi) {
    if (g_9e2631_446)
        return zi == gZoneInfos_c2eff8[g_9147a8_446];
    if (!g_9e2634_446)
        return true;
    for (int i = 0; i < g_9e2634_446; i++)
        if (zi == gZoneInfos_c2eff8[*(unsigned short*)gZones_c309bc[g_9e2608_446[i]]])
            return true;
    return false;
}

// every vehicle with flag 8 of +0x42d loses it and gets 0x70ffe0(1)
// 0x448d10
void Func_448d10() {
    CPool_4489* p = gVehiclePool_4489;
    for (int i = p->size; i;) {
        i--;
        char* v = p->objects + i * 0xa18;
        if (!(p->flags[i] & 0x80) && v && (v[0x42d] & 8)) {
            v[0x42d] &= 0xf7;
            ((CVehicle_4489*)v)->Func_70ffe0(1);
        }
    }
}

extern int   g_9e2604_449;  // 0x9e2604
extern float g_9e25e8_449;  // 0x9e25e8
extern float g_9e25fc_449;  // 0x9e25fc
unsigned Func_446c80_449(); // 0x446c80
int  Func_448b40_449(char a, char b); // 0x448b40 (count of peds cleared)
void Func_448ed0_449(int gang, int amount); // 0x448ed0
void Func_585ee0_449(int a);  // 0x585ee0
// ends the 0x9e25ec state: an active one stores 0x446c80 as a float and gives gang 0x9e2624
// three times the cleared count; then the war peds / vehicles are released (0x448b40, 0x448d10)
// 0x4493d0
void Func_4493d0(char b) {
    g_9e2604_449 = 0;
    if (g_9e25ec) {
        g_9e25ec = 0;
        g_9e25e8_449 = (float)Func_446c80_449();
        Func_448ed0_449(g_9e2624_446, Func_448b40_449(1, 0) * 3);
    }
    g_9e25fc_449 = 0.0f;
    Func_585ee0_449(0);
    Func_448b40_449(1, b);
    Func_448d10();
}

// the rw frame matrix from the entity's matrix (or placement)
// 0x449e50
void CEntity::UpdateRW() {
    if (!m_rwObject)
        return;
    float* rw = (float*)(*(char**)((char*)m_rwObject + 4) + 0x10);
    if (m_matrix)
        m_matrix->UpdateRwMatrix(rw);
    else
        m_placement.UpdateRwMatrix(rw);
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

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914698; // 0x914698
// 0x8992f0 target: ??__Eg_9e22bc@@YAXXZ
float g_9e22bc = g_914698 * 10.0; // 0x9e22bc
extern float g_9146b8; // 0x9146b8
// 0x899310 target: ??__Eg_9e2370@@YAXXZ
float g_9e2370 = g_9146b8 * 10.0; // 0x9e2370

#include "StaticObjects.h"
// 0x899330 target: ??__Eg_9e2458@@YAXXZ
// 0x89d260 target: ??__Fg_9e2458@@YAXXZ
CStatic_444ba0 g_9e2458[13]; // 0x9e2458
