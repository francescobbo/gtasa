#include "Placeable.h"
#include "events/EventClasses.h"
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

extern int  gCurrArea_4442;          // 0xbffbe4
extern char g_bfc499_4442;           // 0xbfc499
extern char* gSkipVehicle_9e2350_4442; // 0x9e2350 (0: any)
char* FindPlayerVehicle_4442(int player, bool remote); // 0x560da0
char* FindPlayerPed_4442(int player);  // 0x560ee0
struct CIntel_4442 { void* Func_61d410(); }; // 0x61d410
// the "skip" prompt may show: outside, in game-logic state 1 or 4, in a car / bike / boat-like vehicle
// (kinds 9, 0, 1, 2, 10; the given one if set), or in state 4 with the player's intelligence 0x61d410 task
// 0x444250
bool Func_444250() {
    if (gCurrArea_4442 || g_bfc499_4442)
        return false;
    int s = gGameLogicState_9e2358;
    if (s != 1 && s != 4)
        return false;
    if (FindPlayerVehicle_4442(-1, false)) {
        int k = *(int*)(FindPlayerVehicle_4442(-1, false) + 0x594);
        if (k == 9 || k == 0 || k == 1 || k == 2 || k == 10) {
            if (!gSkipVehicle_9e2350_4442 || gSkipVehicle_9e2350_4442 == FindPlayerVehicle_4442(-1, false))
                return true;
        }
    }
    if (gGameLogicState_9e2358 == 4
        && ((CIntel_4442*)*(char**)(FindPlayerPed_4442(-1) + 0x47c))->Func_61d410())
        return true;
    return false;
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

static void ConsiderTrainRestriction_444(double x, double y, const CVector& position, const CVector& velocity,
                                         char bothDirections, CVector* out, float& closest) {
    CVector offset = {(float)(x - position.x), (float)(y - position.y), 0.0f - position.z};
    float projection = velocity.x * offset.x + velocity.y * offset.y + velocity.z * offset.z;
    if (!(0.0f < projection) && !bothDirections)
        return;
    float distance = sqrtf(offset.x * offset.x + offset.y * offset.y);
    if (distance < closest) {
        *out = offset;
        closest = distance;
    }
}

// Horizontal distance and three-dimensional displacement to the nearest currently restricted point.
// 0x444580
float TrainScriptProximity_444580(CVector position, CVector velocity, char bothDirections, CVector* out) {
    float closest = 100000.0f;
    if (GetStatValue_4444(0xb5) == 0.0f)
        ConsiderTrainRestriction_444(82.0, -1021.0, position, velocity, bothDirections, out, closest);
    if (GetStatValue_4444(0xb5) == 1.0f)
        ConsiderTrainRestriction_444(-1568.0, 537.0, position, velocity, bothDirections, out, closest);
    if (GetStatValue_4444(0xb5) <= 1.0f)
        ConsiderTrainRestriction_444(2770.0, 277.0, position, velocity, bothDirections, out, closest);
    return closest;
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

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern int g_c10260_444;  // 0xc10260 the second player's ped
extern char g_9146a2_444; // 0x9146a2
// whether the ped may move in dir: true unless both players exist and 0x9146a2 is set (the two-player
// distance limit, not written yet)
// 0x444bb0
bool Func_444bb0(CPed* ped, CVector dir, float f) {
    if (!g_c100d0 || !g_c10260_444 || !g_9146a2_444)
        return true;
    gta_missing_at(0x444be0, "two-player movement limit");
}

// game logic per frame (CGameLogic::Update-like; name unproven): two-player distance warnings, player
// wasted (state 1) / busted (state 2) / too far apart (3) / 4, then the respawn after the fade
extern char     g_bd6f3e_445;   // 0xbd6f3e
extern unsigned gTimeInMs_445;  // 0xc0fd74
extern unsigned gPrevTimeInMs_445; // 0xc0fd6c
extern float    g_9e25c4_445;   // 0x9e25c4 last two-player distance
extern float    g_9146a4_445;   // 0x9146a4 two-player max distance (20)
extern int      g_9146a8_445;   // 0x9146a8
extern char     g_9146a0_445;   // 0x9146a0 wasted costs money
extern char     g_9146a1_445;   // 0x9146a1 busted costs money
extern char     g_9146a2_445;   // 0x9146a2
extern char     g_bfc499_445;   // 0xbfc499
extern char     g_c35ee8_445;   // 0xc35ee8
extern char     g_ababfa_445;   // 0xababfa
extern char     g_ababf9_445;   // 0xababf9
extern unsigned char gPlayerIndex_445; // 0xc100bc
extern float    g_9e2300_445;   // 0x9e2300 restart heading (radians)
extern CVector  g_9e244c_445;   // 0x9e244c restart position
extern float    g_bfc574_445;   // 0xbfc574
extern char     g_9e0c00_445;   // 0x9e0c00
extern char     g_c9bd1f_445;   // 0xc9bd1f
struct CText_445 { char* Get(const char* key); }; // 0x6cda20
extern CText_445 gText_445;     // 0x949960
void SetHelpMessage_445(const char* text, int a, int b, int c); // 0x594cb0
void PrintBig_445(const char* text, int time, int style);        // 0x6ccc90
void Func_572640_445(int a);    // 0x572640
void Func_572980_445();         // 0x572980
void UpdateSkip_445230();       // 0x445230 (defined below)
void Func_775fc0_445();         // 0x775fc0
bool Func_469de0_445();         // 0x469de0
int  RandomRange_445(int lo, int hi); // 0x407320
void Func_6cb810_445(bool keep);      // 0x6cb810
void Func_4256c0_445();         // 0x4256c0
void Func_44d3c0_445();         // 0x44d3c0
void Func_583470_445(CVector* centre, float radius, bool a3); // 0x583470
void Func_465160_445(CVector pos, CVector* outPos, float* outHeading); // 0x465160
void Func_465390_445(CVector pos, CVector* outPos, float* outHeading); // 0x465390
char* FindPlayerPed_445(int player); // 0x560ee0
void Func_444ac0_445(char* ped); // 0x444ac0
void Func_444030_445();          // 0x444030
void Func_444150_445(int a);     // 0x444150
void Func_444e10_445(char* ped, CVector pos, float heading); // 0x444e10
void Func_4440c0_445(CVector* pos, float heading);           // 0x4440c0
void Func_443ef0_445(int player, CVector dir);               // 0x443ef0
void Func_568dc0_445();          // 0x568dc0
struct CPlayerInfo_445 {
    void Func_561280();          // 0x561280
    void Func_5612d0();          // 0x5612d0
    CVector* GetPos(CVector* out); // 0x560c80
};
struct CTaskMgr_445 { void* Func_6adb90(); };            // 0x6adb90
struct CPlayerPed_445 { void Func_602710(); };           // 0x602710
struct CRefEntity_445 { void CleanUpOldReference(void** slot); }; // 0x568cf0
struct CVehicle_445 { void RemovePassenger(char* ped); }; // 0x70b630
struct CEntryExit_445 { void Func_441440(CVector* pos); }; // 0x441440
struct CCamera_445 { void Func_5186d0(int a, int b, int c, int d, int e); }; // 0x5186d0
extern CCamera_445 gCamera_445; // 0xbfc448
struct CPad_445 { void Func_550510(int a); };            // 0x550510

static CVector* PosOf_445(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}

// the "SKIP" trip (one player; state 0x9e2358, timer 0x9e2354, destination 0x9e2374 with heading
// 0x9e235c in degrees): offered (1 / 4) until 25 m from the destination or 35 s; on the skip button the
// screen fades (2), the player (or their vehicle) is moved there (3: fade in; 5 when 0x9e2305)
extern unsigned gSkipTimer_9e2354;  // 0x9e2354
extern CVector  gSkipPos_9e2374;    // 0x9e2374
extern float    gSkipHeading_9e235c; // 0x9e235c
extern char     g_9e2305_445;       // 0x9e2305
extern unsigned char gActiveCam_bfc4a1; // 0xbfc4a1
extern char     gCams_bfc678[][0x238]; // 0xbfc678 (TheCamera's cams, a heading at +0)
bool  Func_444250_445();            // 0x444250
CVector* FindPlayerCoors_4452(CVector* out, int player); // 0x560ce0
char* FindPlayerVehicle_4452(int player, bool b);        // 0x560da0
void  ClearSpaceForMissionEntity_48bfe0(const CVector* pos, CEntity* e); // 0x48bfe0
void  Func_57a7e0_445();            // 0x57a7e0
void  Func_57a810_445();            // 0x57a810
void  Func_40ff50_445(CVector* pos); // 0x40ff50
void  LoadScene_4452(CVector* pos);  // 0x40fd60
float FindGroundZFor2DCoord_4452(float x, float y); // 0x5829f0
void  SetHelpMessage_4452(const char* s); // 0x595090
struct CTaskMgr_4452 { void* FindTaskByType(int type); }; // 0x6ad8f0
struct CVehicle_4452 { void Func_6edb00(); void Func_6ddb50(); }; // 0x6edb00 (type 9), 0x6ddb50 (type 0)
// 0x445230
void UpdateSkip_445230() {
    int st = gGameLogicState_9e2358;
    if (st == 1) {
        CVector t;
        CVector* p = FindPlayerCoors_4452(&t, -1);
        float dx = p->x - gSkipPos_9e2374.x, dy = p->y - gSkipPos_9e2374.y;
        float d = (float)sqrt(dx * dx + dy * dy);
        if (d < 25.0) {
            gGameLogicState_9e2358 = st = 0;
            goto sw;
        }
        st = gGameLogicState_9e2358;
    }
    if ((st == 4 || st == 1) && gTimeInMs_445 > gSkipTimer_9e2354 + 35000)
        gGameLogicState_9e2358 = st = 0;
sw:
    switch (st) {
    case 1:
    case 4: {
        if (!Func_444250_445())
            return;
        char* pad = GetPad_444(0);
        if (!*(short*)(pad + 0x16) || *(short*)(pad + 0x46))
            return;
        char* ped = FindPlayerPed_445(-1);
        if (((CTaskMgr_4452*)(*(char**)(ped + 0x47c) + 4))->FindTaskByType(0x2c0))
            return;
        gGameLogicState_9e2358 = 2;
        *(unsigned short*)(GetPad_444(0) + 0x10e) |= 0x100;
        gCamera_444.RestoreWithJumpCut(0, 0, 0);
        gCamera_444.Fade(2.5f, 0);
        gSkipTimer_9e2354 = gTimeInMs_445 + 3000;
        PrintBig_445(gText_445.Get("SKIP"), 4500, 1);
        return;
    }
    case 2: {
        if (gTimeInMs_445 <= gSkipTimer_9e2354)
            return;
        Func_57a7e0_445();
        Func_40ff50_445(&gSkipPos_9e2374);
        LoadScene_4452(&gSkipPos_9e2374);
        CVector t;
        CVector* p = FindPlayerCoors_4452(&t, -1);
        float dx = gSkipPos_9e2374.x - p->x, dy = gSkipPos_9e2374.y - p->y;
        float d = (float)sqrt(dx * dx + dy * dy);
        if (FindPlayerVehicle_4452(-1, false)) {
            ClearSpaceForMissionEntity_48bfe0(&gSkipPos_9e2374, (CEntity*)FindPlayerVehicle_4452(-1, false));
            char* v = FindPlayerVehicle_4452(-1, false);
            ((void (__thiscall*)(char*, CVector, int))(*(void***)v)[0x38 / 4])(v, gSkipPos_9e2374, 0);
            float h = (float)(gSkipHeading_9e235c * 3.1415927410125732 / 180.0);
            ((CPlaceable*)FindPlayerVehicle_4452(-1, false))->SetHeading(h);
            if (*(int*)(FindPlayerVehicle_4452(-1, false) + 0x590) == 9)
                ((CVehicle_4452*)FindPlayerVehicle_4452(-1, false))->Func_6edb00();
            else if (*(int*)(FindPlayerVehicle_4452(-1, false) + 0x590) == 0)
                ((CVehicle_4452*)FindPlayerVehicle_4452(-1, false))->Func_6ddb50();
            char* m = *(char**)(FindPlayerVehicle_4452(-1, false) + 0x14);
            CVector sp;
            sp.x = *(float*)(m + 0x10) * 0.4000000059604645;
            sp.y = *(float*)(m + 0x14) * 0.4000000059604645;
            sp.z = 0.4000000059604645 * *(float*)(m + 0x18);
            *(CVector*)(FindPlayerVehicle_4452(-1, false) + 0x44) = sp;
            *(float*)gCams_bfc678[gActiveCam_bfc4a1] =
                (float)(((CPlaceable*)FindPlayerVehicle_4452(-1, false))->GetHeading() - 1.5707963705062866);
        } else {
            ClearSpaceForMissionEntity_48bfe0(&gSkipPos_9e2374, (CEntity*)FindPlayerPed_445(-1));
            char* e = FindPlayerPed_445(-1);
            ((void (__thiscall*)(char*, CVector, int))(*(void***)e)[0x38 / 4])(e, gSkipPos_9e2374, 0);
            CVector* q = PosOf_445(FindPlayerPed_445(-1));
            q->z = (float)(FindGroundZFor2DCoord_4452(gSkipPos_9e2374.x, gSkipPos_9e2374.y) + 1.0);
        }
        gSkipTimer_9e2354 = gTimeInMs_445 + 1500;
        SetHelpMessage_4452(0);
        Func_57a810_445();
        Func_444150_445((int)(d / 20.0 + 23.0));
        if (g_9e2305_445) {
            gGameLogicState_9e2358 = 5;
            *(unsigned short*)(GetPad_444(0) + 0x10e) &= 0xfeff;
            return;
        }
        gCamera_444.RestoreWithJumpCut(0, 0, 0);
        gCamera_444.Fade(1.5f, 1);
        gGameLogicState_9e2358 = 3;
        return;
    }
    case 3:
        if (gTimeInMs_445 > gSkipTimer_9e2354) {
            gGameLogicState_9e2358 = 0;
            *(unsigned short*)(GetPad_444(0) + 0x10e) &= 0xfeff;
        }
        return;
    }
}

// the respawn: out of the vehicle, help cleared (kind 1/2), the restart point (0x465160 for kind 1, else
// 0x465390; the two-player restart point when both play), placed, camera and pads reset
static void RestartPlayer_445(int kind) {
    char* ped = (char*)g_c100d0;
    if ((*(unsigned*)(ped + 0x46c) & 0x100) && *(char**)(ped + 0x58c)) {
        char* veh = *(char**)(ped + 0x58c);
        if (*(char**)(veh + 0x460) == ped) {
            if (*(char**)(veh + 0x460))
                ((CRefEntity_445*)*(char**)(veh + 0x460))->CleanUpOldReference((void**)(veh + 0x460));
            *(char**)(*(char**)((char*)g_c100d0 + 0x58c) + 0x460) = 0;
            veh = *(char**)((char*)g_c100d0 + 0x58c);
            if ((veh[0x36] & 0xf8) != 0x28)
                veh[0x36] = (veh[0x36] & 7) | 0x20;
        } else
            ((CVehicle_445*)veh)->RemovePassenger(ped);
    }
    Func_6cb810_445(false);
    if (kind != 3)
        SetHelpMessage_445(0, 1, 0, 0);
    Func_4256c0_445();
    Func_44d3c0_445();
    CVector t;
    Func_583470_445(((CPlayerInfo_445*)&g_c100d0)->GetPos(&t), 4000.0f, true);
    ped = (char*)g_c100d0;
    CVector pos = *PosOf_445(ped);
    if (*(char**)(ped + 0x78c))
        ((CEntryExit_445*)*(char**)(ped + 0x78c))->Func_441440(&pos);
    CVector rp;
    float heading;
    if (kind == 1)
        Func_465160_445(pos, &rp, &heading);
    else
        Func_465390_445(pos, &rp, &heading);
    if (g_c100d0 && g_c10260) {
        heading = g_9e2300_445 * 180.0 / 3.1415927410125732;
        rp = g_9e244c_445;
        Func_444ac0_445(FindPlayerPed_445(0));
    }
    Func_444030_445();
    if (kind != 3)
        Func_444150_445(0x2d0);
    if (kind == 1)
        *(short*)((char*)&g_c100d0 + gPlayerIndex_445 * 0x190 + 0x144) = 0;
    Func_444e10_445((char*)g_c100d0, rp, heading);
    ped = (char*)g_c100d0;
    CVector* p = PosOf_445(ped);
    Func_4440c0_445(p, ((CPlaceable*)ped)->GetHeading());
    g_bfc574_445 = 0.0f;
    gCamera_445.Func_5186d0(0, 0, 0, 0, 0);
    ((CPad_445*)GetPad_444(0))->Func_550510(0);
    Func_568dc0_445();
    g_9e0c00_445 = 10;
    g_c9bd1f_445 = 10;
    *(short*)(GetPad_444(gPlayerIndex_445) + 0x10e) = 0;
}

// wasted / busted cost: money (+0xb8) down by fine, not below 0 (skipped once when +0x151/+0x152 is set)
static void TakeMoney_445(int fine) {
    int* money = (int*)((char*)&g_c100d0 + 0xb8);
    if (*money > 0) {
        int m = *money - fine;
        *money = m < 0 ? 0 : m;
    }
    ((CPlayerPed_445*)g_c100d0)->Func_602710();
}

// 0x445920
void UpdateGameLogic_445920() {
    Func_572640_445(0);
    Func_572980_445();
    CheckRestrictedAreas_444410(0);
    if (g_bd6f3e_445)
        return;
    if (!g_c100d0 || !g_c10260)
        UpdateSkip_445230();
    else {
        CVector* a = PosOf_445((char*)g_c10260);
        CVector* b = PosOf_445((char*)g_c100d0);
        float dx = b->x - a->x, dy = b->y - a->y;
        float d = (float)sqrt(dx * dx + dy * dy);
        if (d > 100.0) {
            if (g_9e2307 != 3) {
                g_9e2307 = 3;
                g_9e2360 = gTimeInMs_445;
            }
        } else if (85.0f < d && !(g_9e25c4_445 > 85.0f))
            SetHelpMessage_445(gText_445.Get("WRN_2P"), 0, 0, 0);
        else if (g_9146a4_445 < d && (unsigned)g_9e236c < 5) {
            if (!(g_9e25c4_445 > g_9146a4_445)) {
                if (gTimeInMs_445 > (unsigned)g_9e2368) {
                    SetHelpMessage_445(gText_445.Get("WRN1_2P"), 0, 0, 0);
                    g_9e236c += 1;
                    g_9e2368 = gTimeInMs_445 + 15000;
                }
            } else if (gTimeInMs_445 > (unsigned)g_9e2368) {
                SetHelpMessage_445(gText_445.Get("WRN2_2P"), 0, 0, 0);
                g_9e236c += 1;
                g_9e2368 = gTimeInMs_445 + 60000;
            }
        }
        if (g_9146a8_445 != 2 && (unsigned)g_9e2368 > 0)
            g_9e2368 = gTimeInMs_445 + 30000;
        g_9e25c4_445 = d;
    }
    for (int i = 0; i < 2; i++) {
        char* pi = (char*)&g_c100d0 + i * 0x190;
        char* ped = *(char**)pi;
        if (!ped || pi[0xdc])
            continue;
        ((CTaskMgr_445*)(*(char**)(ped + 0x47c) + 4))->Func_6adb90();
        ped = *(char**)pi;
        int st = *(int*)(ped + 0x530);
        if (st == 0x37 || (st == 0x36 && (ped[0x478] & 0x20))) {
            ((CPlayerPed*)ped)->Func_626cd0();
            ((CPlayerInfo_445*)pi)->Func_561280();
            g_9e2307 = 1;
            g_9e2360 = gTimeInMs_445;
        }
        ped = *(char**)pi;
        if (*(int*)(ped + 0x530) == 0x3f) {
            ((CPlayerPed*)ped)->Func_626cd0();
            ((CPlayerInfo_445*)pi)->Func_5612d0();
            ((CPed*)*(char**)pi)->Func_60bd00(0xf, 0x8fc, 1.0f, 1, 1, 1);
            g_9e2307 = 2;
            g_9e2360 = gTimeInMs_445;
            if (i == 1 && !g_c35ee8_445)
                PrintBig_445(gText_445.Get("BUSTED"), 5000, 2);
        }
    }
    char* pi = (char*)&g_c100d0;
    switch ((unsigned char)g_9e2307) {
    case 1:
        Func_775fc0_445();
        if (gTimeInMs_445 - g_9e2360 <= 3000)
            break;
        if (gPrevTimeInMs_445 - g_9e2360 <= 3000) {
            gCamera_444.RestoreWithJumpCut(0, 0, 0);
            gCamera_444.Fade(2.0f, 0);
        }
        if (g_bfc499_445)
            break;
        if ((!g_c100d0 || !g_c10260) && g_9146a0_445) {
            if (pi[0x152])
                pi[0x152] = 0;
            else
                TakeMoney_445(100);
        }
        pi[0xdc] = 0;
        g_9e2307 = 0;
        RestartPlayer_445(1);
        if (!g_ababfa_445)
            g_ababfa_445 = 1;
        else {
            gCamera_444.RestoreWithJumpCut(0, 0, 0);
            gCamera_444.Fade(3.0f, 1);
        }
        break;
    case 2: {
        Func_775fc0_445();
        unsigned el = gTimeInMs_445 - g_9e2360;
        if (el > 3000 && gPrevTimeInMs_445 - g_9e2360 <= 3000) {
            gCamera_444.RestoreWithJumpCut(0, 0, 0);
            gCamera_444.Fade(2.0f, 0);
        }
        if (!Func_469de0_445() && !pi[0x154]) {
            if (RandomRange_445(0, 4) == 0) {
                pi[0x154] = 1;
                *(unsigned short*)(pi + 0x156) = *(unsigned short*)(pi + 0x156) % 28 + 1;
            } else
                pi[0x154] = 2;
        }
        if (el < 4000 || g_bfc499_445)
            break;
        pi[0xdc] = 0;
        g_9e2307 = 0;
        if (!g_c100d0 || !g_c10260) {
            int fine;
            switch (*(int*)(*(char**)(pi + 4) + 0x2c)) {
            case 2: fine = 200; break;
            case 3: fine = 400; break;
            case 4: fine = 600; break;
            case 5: fine = 900; break;
            case 6: fine = 1500; break;
            default: fine = 100; break;
            }
            if (g_9146a1_445) {
                if (pi[0x151])
                    pi[0x151] = 0;
                else
                    TakeMoney_445(fine);
            }
        }
        RestartPlayer_445(2);
        if (!g_ababf9_445)
            g_ababf9_445 = 1;
        else {
            gCamera_444.RestoreWithJumpCut(0, 0, 0);
            gCamera_444.Fade(3.0f, 1);
        }
        break;
    }
    case 3:
    case 4:
        if (gTimeInMs_445 - g_9e2360 <= 3000)
            break;
        if (gPrevTimeInMs_445 - g_9e2360 <= 3000) {
            gCamera_444.RestoreWithJumpCut(0, 0, 0);
            gCamera_444.Fade(2.0f, 0);
        }
        if (g_bfc499_445)
            break;
        pi[0xdc] = 0;
        g_9e2307 = 0;
        RestartPlayer_445(3);
        gCamera_444.RestoreWithJumpCut(0, 0, 0);
        gCamera_444.Fade(3.0f, 1);
        break;
    }
    if (g_9146a2_445 && g_c100d0 && g_c10260) {
        CVector* a = PosOf_445((char*)g_c100d0);
        CVector* b = PosOf_445((char*)g_c10260);
        float d = (float)sqrt((a->y - b->y) * (a->y - b->y) + (a->x - b->x) * (a->x - b->x));
        if (g_9146a4_445 < d) {
            CVector* p = PosOf_445((char*)g_c100d0);
            CVector* q = PosOf_445((char*)g_c10260);
            CVector dir;
            dir.x = q->x - p->x;
            dir.y = q->y - p->y;
            dir.z = q->z - p->z;
            dir.Normalise();
            Func_443ef0_445(0, dir);
            dir.x = -dir.x;
            dir.y = -dir.y;
            dir.z = -dir.z;
            Func_443ef0_445(1, dir);
        }
    }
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

extern unsigned short gTerritoryZoneCount_446; // 0xc30934
extern int gTerritoryCounts_446[3]; // 0x9e25cc
extern int gTerritoryFactions_446[3]; // 0x9e25d8
extern float gTerritoryShare_446; // 0x9e263c
void SetTerritoryStat_446(unsigned short stat, float value); // 0x570900

// 0x446ce0
void Func_446ce0_4495() {
    int counts[3] = {0, 0, 0};
    int factions[3] = {1, 0, 2};
    for (int zone = 0; zone < gTerritoryZoneCount_446; ++zone) {
        unsigned index = *(unsigned short*)gZones_c309bc[zone];
        if (!index)
            continue;
        const unsigned char* strengths = (unsigned char*)gZoneInfos_c2eff8[index];
        int rivals = strengths[0] + strengths[2];
        if (!rivals && !strengths[1])
            continue;
        if (rivals <= strengths[1])
            ++counts[0];
        else if (strengths[2] < strengths[0])
            ++counts[1];
        else
            ++counts[2];
    }
    float held = (float)counts[0];
    SetTerritoryStat_446(0xec, held);
    SetTerritoryStat_446(0xed, GetStatValue_4444(0xed) < held ? held : GetStatValue_4444(0xed));

    int total = counts[0] + counts[1] + counts[2];
    gTerritoryShare_446 = total ? held / total : 0.0f;
    if (!total)
        return;
    for (int pass = 0; pass < 2; ++pass) {
        for (int i = 0; i < 2; ++i) {
            if (counts[i] < counts[i + 1]) {
                int count = counts[i];
                int faction = factions[i];
                counts[i] = counts[i + 1];
                factions[i] = factions[i + 1];
                counts[i + 1] = count;
                factions[i + 1] = faction;
            }
        }
    }
    for (int i = 0; i < 3; ++i) {
        gTerritoryCounts_446[i] = counts[i];
        gTerritoryFactions_446[i] = factions[i];
    }
}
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

void Func_585ee0_446f(bool off); // 0x585ee0
// the zone list emptied
// 0x446f00
void Func_446f00() {
    g_9e2634_446 = 0;
    Func_585ee0_446f(0);
}

struct CPool_448 { char* objects; unsigned char* flags; int size; };
extern CPool_448* gPedPool_448;     // 0xc018a8
struct CPed_448 { void SetCharCreatedBy(int by); }; // 0x600a80
void RemoveBlip_448(int type, int handle);           // 0x5a52d0
CTask* GetWanderTaskByPedType_448(char* ped);        // 0x69ece0
int GetPedDecisionMaker_448(int pedType);            // 0x625370 (address of 0x14 bytes)
struct CEventGroup_448 { void Add(void* ev, int b); }; // 0x4b2b30
// mission peds (+0x474 bit 12) become random peds (blip removed; with wander, a wander task and their type's
// decision maker); with blips, the blips of flagged (bit 13) peds go too; returns the count
// 0x448b40
int ReleaseMissionPeds_448b40(char blips, char wander) {
    CPool_448* pool = gPedPool_448;
    int count = 0;
    for (int i = pool->size; i;) {
        i--;
        char* p = 0;
        if (!(pool->flags[i] & 0x80)) {
            p = pool->objects + i * 0x7c4;
            if (p && (*(unsigned*)(p + 0x474) & 0x1000)) {
                *(unsigned*)(p + 0x474) &= ~0x1000u;
                ((CPed_448*)p)->SetCharCreatedBy(1);
                count++;
                int idx = (int)(p - gPedPool_448->objects) / 0x7c4;
                RemoveBlip_448(2, gPedPool_448->flags[idx] + (idx << 8));
                *(unsigned*)(p + 0x474) &= ~0x2000u;
                if (wander) {
                    CEventScriptCommand ev(3, GetWanderTaskByPedType_448(p), false);
                    ((CEventGroup_448*)(*(char**)(p + 0x47c) + 0x68))->Add(&ev, 0);
                    char* dm = (char*)GetPedDecisionMaker_448(*(int*)(p + 0x598));
                    memcpy(p + 0x4e0, dm, 0x14);
                }
            }
        }
        if (blips && p && (*(unsigned*)(p + 0x474) & 0x2000)) {
            int idx = (int)(p - gPedPool_448->objects) / 0x7c4;
            RemoveBlip_448(2, gPedPool_448->flags[idx] + (idx << 8));
            *(unsigned*)(p + 0x474) &= ~0x2000u;
        }
    }
    return count;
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
int  ReleaseMissionPeds_448b40(char blips, char wander); // 0x448b40 (count of peds released; defined above)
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
        Func_448ed0_449(g_9e2624_446, ReleaseMissionPeds_448b40(1, 0) * 3);
    }
    g_9e25fc_449 = 0.0f;
    Func_585ee0_449(0);
    ReleaseMissionPeds_448b40(1, b);
    Func_448d10();
}

// gang wars (CGangWars::Update-like; name unproven): state 0x9e2604 (attack waves 1..6 against the zone
// 0x9e2628), 0x9e25ec (the player's own attack: 1 driving there, 2 fighting), timers 0x9e2600 / 0x9e25f4 /
// 0x9e25e4 / 0x9e25e8, the zone blip 0x9e2638
extern float    g_9e2654_4495;     // 0x9e2654 attack target x
extern float    g_9e2658_4495;     // 0x9e2658 attack target y
extern int      g_9e25f8_4495;     // 0x9e25f8 wave base
extern unsigned g_9e2600_4495;     // 0x9e2600
extern unsigned g_9e25f4_4495;     // 0x9e25f4 last time the player was in the zone
extern char*    g_9e2628_4495;     // 0x9e2628 the zone
extern int      g_9e2638_4495;     // 0x9e2638 blip
extern char     g_9e2632_4495;     // 0x9e2632
extern int      g_9e25e4_4495;     // 0x9e25e4
extern short    g_d0d064_4495;     // 0xd0d064 weather region
extern float    gTimeStep_4495;    // 0xc0fd50
CVector* FindPlayerCoors_4495(CVector* out, int player); // 0x560ce0
void  Func_446ce0_4495();          // 0x446ce0
void  Func_448f50_4495();          // 0x448f50
bool  Func_4476d0_4495(int wave, int n); // 0x4476d0
bool  Func_448a30_4495();          // 0x448a30
bool  Func_448d70_4495(float f);   // 0x448d70
void  Func_449300_4495();          // 0x449300
void  Func_447220_4495();          // 0x447220
bool  Func_448290_4495(int a);     // 0x448290
void  Func_448e50_4495(int a);     // 0x448e50
void  Func_570810_4495(int stat, float v); // 0x570810
unsigned Func_41cbe0_4495();       // 0x41cbe0 the frame time in ms
void  Func_5a0f00_4495(int blip, int a); // 0x5a0f00
void  Func_5a5520_4495(int blip);  // 0x5a5520
void  StreamGangs_4495(int unused); // 0x40b630
void  PrintMessageNow_4495(const char* t, int time, int a, int b); // 0x6ccaa0
void  AddToBrief_4495(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890

// a message both shown now and added to the brief (the brief gets `brief`)
static void GangMessage_4495(const char* key, const char* brief) {
    PrintMessageNow_4495(gText_445.Get(key), 4500, 1, 1);
    AddToBrief_4495(gText_445.Get(brief), -1, -1, -1, -1, -1, -1, 0);
}

// 0x449510
void UpdateGangWars_449510() {
    if (Func_469de0_445() && !g_9e2640 && !g_9e2634)
        Func_4493d0(1);
    g_9e2640 = Func_469de0_445();
    if (g_bd6f3e_445)
        return;
    if ((char)gFrameCounter_4444 == 0x38)
        Func_446ce0_4495();
    if (!g_9e2630 || Func_444000())
        return;
    float f = g_9e25fc - gTimeStep_4495 * 0.0005000000237487257;
    g_9e25fc = 0.0f <= f ? f : 0.0f;
    switch (g_9e2604) {
    case 0:
        if (2.1f < g_9e25fc)
            Func_448f50_4495();
        break;
    case 1:
    case 3:
    case 5: {
        int wave = (g_9e2604 - 1) / 2;
        if (gTimeInMs_445 <= g_9e2600_4495 + 10000)
            break;
        int base = g_9e25f8_4495 + wave;
        if (!Func_4476d0_4495(base < 0 ? 0 : base, wave))
            break;
        g_9e2604 += 1;
        g_9e2600_4495 = gTimeInMs_445;
        goto zone;
    }
    case 2:
    case 4:
        if (!Func_448a30_4495())
            break;
        ReleaseMissionPeds_448b40(0, 0);
        Func_448d10();
        if (Func_448d70_4495(0.3f)) {
            Func_449300_4495();
            break;
        }
        GangMessage_4495(g_9e2604 == 2 ? "GW_CLR1" : "GW_CLR2", g_9e2604 == 2 ? "GW_CLR1" : "GW_CLR2");
        g_9e2604 += 1;
        g_9e2600_4495 = gTimeInMs_445;
        goto zone;
    case 6:
        if (Func_448a30_4495()) {
            Func_448d70_4495(1.0f);
            Func_449300_4495();
        }
        break;
    }
    if (g_9e2604 == 0)
        goto idle;
zone: {
        // the player stays within 50 m of the zone rectangle (or indoors)
        CVector t;
        bool inside = false;
        char* z = g_9e2628_4495;
        if (!((float)*(short*)(z + 0x10) - 50.0 > FindPlayerCoors_4495(&t, -1)->x)
            && !((float)*(short*)(z + 0x16) + 50.0 < FindPlayerCoors_4495(&t, -1)->x)
            && !((float)*(short*)(z + 0x12) - 50.0 > FindPlayerCoors_4495(&t, -1)->y)
            && !((float)*(short*)(z + 0x18) + 50.0 < FindPlayerCoors_4495(&t, -1)->y))
            inside = true;
        if (gCurrArea_4449 || inside)
            g_9e25f4_4495 = gTimeInMs_445;
        else {
            unsigned away = gTimeInMs_445 - g_9e25f4_4495, prevAway = gPrevTimeInMs_445 - g_9e25f4_4495;
            if (away > 30000) {
                g_9e25fc = 0.0f;
                g_9e2604 = 0;
                ReleaseMissionPeds_448b40(1, 0);
                Func_448d10();
                Func_585ee0_449(0);
                GangMessage_4495("GW_FLEE", "GW_WARN"); // sic: the brief gets the warning
            } else if (away > 10000 && prevAway <= 10000)
                GangMessage_4495("GW_WARN", "GW_WARN");
        }
        if (g_9e2604 != 0)
            goto clamp;
    }
idle: {
        CVector t;
        if (!Func_469de0_445() && !(FindPlayerCoors_4495(&t, -1)->z > 950.0))
            goto attack;
    }
clamp:
    if (g_9e25e8_449 <= 30000.0)
        g_9e25e8_449 = 30000.0f;
attack:
    switch (g_9e25ec) {
    case 0:
        if (Func_469de0_445() || g_9e2631_446)
            break;
        if (FindPlayerVehicle_4452(-1, false) && (*(int*)(FindPlayerVehicle_4452(-1, false) + 0x594) == 3
                                                  || *(int*)(FindPlayerVehicle_4452(-1, false) + 0x594) == 4))
            break;
        if (g_9e2604 == 0) {
            double e = g_9e25e8_449;
            if (g_d0d064_4495 == 1)
                g_9e25e8_449 = (float)(e - (double)Func_41cbe0_4495());
            else
                g_9e25e8_449 = (float)(e - (double)Func_41cbe0_4495() * 0.05999999865889549);
        }
        if (!(0.0f <= g_9e25e8_449))
            Func_447220_4495();
        break;
    case 1: {
        CVector t;
        CVector* p = FindPlayerCoors_4495(&t, -1);
        float dx = p->x - g_9e2654_4495, dy = p->y - g_9e2658_4495;
        if ((float)sqrt(dy * dy + dx * dx) < 70.0f) {
            if (Func_448290_4495(0)) {
                g_9e25e4_4495 += 30000;
                g_9e25ec = 2;
            }
            break;
        }
        g_9e25e4_4495 -= Func_41cbe0_4495();
        if (g_9e25e4_4495 >= 0)
            break;
        GangMessage_4495("GW_NOSH", "GW_NOSH");
        g_9e25ec = 0;
        Func_448ed0_449(g_9e2624_446, 30);
        Func_585ee0_449(0);
        g_9e25e8_449 = (float)Func_446c80_449();
        Func_570810_4495(0x44, 30.0f);
        break;
    }
    case 2:
        if (Func_448a30_4495()) {
            g_9e25ec = 0;
            g_9e25e8_449 = (float)Func_446c80_449();
            GangMessage_4495("GW_WON", "GW_WON");
            Func_448e50_4495(10);
            Func_585ee0_449(0);
            ReleaseMissionPeds_448b40(1, 0);
            break;
        }
        g_9e25e4_4495 -= Func_41cbe0_4495();
        if (g_9e25e4_4495 >= 0)
            break;
        g_9e25ec = 0;
        g_9e25e8_449 = (float)Func_446c80_449();
        GangMessage_4495("GW_SLOW", "GW_SLOW");
        Func_448ed0_449(g_9e2624_446, ReleaseMissionPeds_448b40(1, 0) * 3);
        Func_585ee0_449(0);
        Func_570810_4495(0x44, 30.0f);
        break;
    }
    if (g_9e2638_4495) {
        if (g_9e25ec == 0 || g_9e25ec == 2) {
            Func_5a5520_4495(g_9e2638_4495);
            g_9e2638_4495 = 0;
        } else {
            // the blip flashes faster as the time runs out
            int sh = 7;
            if (g_9e25e4_4495 > 120000)
                sh = 10;
            else if (g_9e25e4_4495 > 60000)
                sh = 9;
            else if (g_9e25e4_4495 > 30000)
                sh = 8;
            Func_5a0f00_4495(g_9e2638_4495, (gTimeInMs_445 >> sh) & 1 ? 0 : 2);
        }
    }
    if (!g_9e25ec)
        return;
    CVector t;
    CVector* p = FindPlayerCoors_4495(&t, -1);
    float dx = p->x - g_9e2654_4495, dy = p->y - g_9e2658_4495;
    if (!((float)sqrt(dx * dx + dy * dy) < 150.0f))
        g_9e2632_4495 = 0;
    else if (!g_9e2632_4495) {
        StreamGangs_4495((int)FindPlayerCoors_4495(&t, -1));
        g_9e2632_4495 = 1;
    }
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
