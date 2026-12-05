#include "PlayerPed.h"
#include "DraftArg.h"
#include "EntryExit.h"
#include "PlayerInfo.h"
#include "Intel.h"
#include "Vehicle.h"
#include "TaskMgr.h"
#include "Text.h"
#include "EventGroup.h"
#include "Pad.h"
#include "Camera.h"
#include "events/EventClasses.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"
#include "Unk_unit_443e60.h"
#include "StaticObjects.h"

// Unit 0x443e60-0x44a000 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): game-logic
// state (0x4441f0) and more.
extern int gPlayers;        // 0xc100d0
extern int g_c10260;        // 0xc10260
extern char g_916448;       // 0x916448
extern char g_916449;       // 0x916449
extern int g_9e25ec;        // 0x9e25ec
extern float g_9e25fc;      // 0x9e25fc
extern int g_9e2604;        // 0x9e2604
extern char g_9e2630;       // 0x9e2630
extern int g_9e2634;        // 0x9e2634
extern char g_9e2640;       // 0x9e2640
extern char g_9e2306;       // 0x9e2306
extern char g_9e2307;       // 0x9e2307
extern int g_9e230c;        // 0x9e230c
extern int gGameLogicState; // 0x9e2358
extern int g_9e2360;        // 0x9e2360
extern char g_9e2364;       // 0x9e2364
extern int g_9e2368;        // 0x9e2368
extern int g_9e236c;        // 0x9e236c

class CUnk_443e60 { // placeholder: class unknown (row 0x443e60)
public:
    void Func_449f00(float a0);
    char pad_0[0x4b0];
    float field_4b0; // +0x4b0
};

// 0x443e60
void Func_443e60() {
    g_9e2364 = 1;
    gGameLogicState = 0;
    g_9e230c = 0;
    g_9e2307 = 0;
    g_9e2360 = 0;
    g_9e2368 = 0;
    g_9e236c = 0;
    g_9e2306 = 0;
}

__declspec(noinline) int Func_444000(); // the original calls it (not inlined)
// 0x444000
int Func_444000() {
    if (gPlayers && g_c10260) {
        return 1;
    }
    return 0;
}

extern CCamera gCamera_444;  // 0xbfc448
extern int gGameLogicState;  // 0x9e2358
extern const float g_8a1e20; // 0x8a1e20 (0.5; a separate constant from the 0.5 at 0x8bae28)
char* GetPad(int i);         // 0x550530
// leaves the game-logic state (2: restores the camera with a fade-in) unless keep and state 4
// 0x4441f0
void ResetGameLogicState(char keep) {
    if (keep && gGameLogicState == 4)
        return;
    if (gGameLogicState == 2) {
        gCamera_444.RestoreWithJumpCut(0, 0, 0);
        gCamera_444.Fade(g_8a1e20, 1);
    }
    gGameLogicState = 0;
    *(unsigned short*)(GetPad(0) + 0x10e) &= 0xfeff;
}

extern int gCurrArea_4442;                             // 0xbffbe4
extern char g_bfc499_4442;                             // 0xbfc499
extern char* gSkipVehicle_9e2350_4442;                 // 0x9e2350 (0: any)
char* FindPlayerVehicle_4442(int player, bool remote); // 0x560da0
char* FindPlayerPed_4442(int player);                  // 0x560ee0
// the "skip" prompt may show: outside, in game-logic state 1 or 4, in a car / bike / boat-like vehicle
// (kinds 9, 0, 1, 2, 10; the given one if set), or in state 4 with the player's intelligence 0x61d410 task
// 0x444250
bool Func_444250() {
    if (gCurrArea_4442 || g_bfc499_4442)
        return false;
    int s = gGameLogicState;
    if (s != 1 && s != 4)
        return false;
    // the original looks the vehicle up again for each kind test (no cached local)
    if (FindPlayerVehicle_4442(-1, false) && (*(int*)(FindPlayerVehicle_4442(-1, false) + 0x594) == 9 || *(int*)(FindPlayerVehicle_4442(-1, false) + 0x594) == 0 || *(int*)(FindPlayerVehicle_4442(-1, false) + 0x594) == 1 || *(int*)(FindPlayerVehicle_4442(-1, false) + 0x594) == 2 || *(int*)(FindPlayerVehicle_4442(-1, false) + 0x594) == 10)) {
        if (!gSkipVehicle_9e2350_4442 || gSkipVehicle_9e2350_4442 == FindPlayerVehicle_4442(-1, false))
            return true;
    }
    if (gGameLogicState == 4 && ((CIntel*)*(char**)(FindPlayerPed_4442(-1) + 0x47c))->GetTaskSwim())
        return true;
    return false;
}

// 0x444340
bool Func_444340() {
    if (gGameLogicState == 5) {
        gGameLogicState = 0;
        return true;
    }
    return false;
}

extern int gCurrArea_4449;                                                                           // 0xbffbe4
extern char g_9e0c9d_4449;                                                                           // 0x9e0c9d
extern char g_bffc14;                                                                                // 0xbffc14
CVector* FindPlayerCoors_4449(CVector* out, int player);                                             // 0x560ce0
bool TestSegments2D(float px, float py, float dx, float dy, float qx, float qy, float ex, float ey); // 0x412340
// the 2D point is inside the polygon (n vertices of 3 floats): odd number of crossings of a ray along x
// 0x444360
int IsPointInPolygon_444360(const float* v, int n, float x, float y, float) {
    int hits = 0;
    if (n > 0) {
        const float* a = v;
        int k = 1;
        int left = n;
        do {
            const float* b = v + (k % n) * 3;
            if (TestSegments2D(x, y, 1000000.0f, 0.0f, a[0], a[1], b[0] - a[0], b[1] - a[1]))
                hits++;
            k++;
            a += 3;
        } while (--left);
    }
    return hits & 1;
}

extern unsigned gFrameCounter; // 0xc0fd40
struct CPedIntelligence_4444 {
    int GetTaskSwim(); // 0x61d410
};
float GetStatValue(unsigned short stat); // 0x56f540
char* FindPlayerPed_4444(int player);    // 0x560ee0
char* FindPlayerWanted(int player);      // 0x560f00
extern float gArea1_914730[10][3];       // 0x914730
extern float gArea2_9146c0[9][3];        // 0x9146c0
// (forced, or every 32 frames) a player below 950 m, not busy (0x61d410) and with a wanted level under 4
// gets wanted level 4 inside polygon 0x914730 while stat 0xb5 < 1, inside 0x9146c0 while it is <= 0
// 0x444410
void CheckRestrictedAreas(char force) {
    if (!force && (gFrameCounter & 0x1f) != 0x12)
        return;
    CVector t;
    if (!(FindPlayerCoors_4449(&t, -1)->z <= 950.0))
        return;
    if (((CPedIntelligence_4444*)*(char**)(FindPlayerPed_4444(-1) + 0x47c))->GetTaskSwim())
        return;
    char* pd = FindPlayerPed_4444(-1);
    char* w = *(char***)(pd + 0x480) ? **(char***)(pd + 0x480) : 0;
    if (*(int*)(w + 0x2c) >= 4)
        return;
    if (GetStatValue(0xb5) < 1.0f) {
        CVector* p = FindPlayerCoors_4449(&t, -1);
        if (IsPointInPolygon_444360(&gArea1_914730[0][0], 10, p->x, p->y, p->z)) {
            ((CPed*)FindPlayerPed_4444(-1))->SetWantedLevel(4);
            if (force)
                *(int*)(FindPlayerWanted(-1) + 0xc) = 0;
        }
    }
    if (GetStatValue(0xb5) <= 0.0f) {
        CVector* p = FindPlayerCoors_4449(&t, -1);
        if (IsPointInPolygon_444360(&gArea2_9146c0[0][0], 9, p->x, p->y, p->z)) {
            ((CPed*)FindPlayerPed_4444(-1))->SetWantedLevel(4);
            if (force)
                *(int*)(FindPlayerWanted(-1) + 0xc) = 0;
        }
    }
}

static __forceinline void ConsiderTrainRestriction_444(double x, double y, const CVector& position, const CVector& velocity,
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
    if (GetStatValue(0xb5) == 0.0f)
        ConsiderTrainRestriction_444(82.0, -1021.0, position, velocity, bothDirections, out, closest);
    if (GetStatValue(0xb5) == 1.0f)
        ConsiderTrainRestriction_444(-1568.0, 537.0, position, velocity, bothDirections, out, closest);
    if (GetStatValue(0xb5) <= 1.0f)
        ConsiderTrainRestriction_444(2770.0, 277.0, position, velocity, bothDirections, out, closest);
    return closest;
}

// the player is outside, not above 950 m, and either 0x9e0c9d is set or (with 0xbffc14) he is in one of
// two rectangles (1620..2824 x -2178..-1067, 157..1630 x -1950..-1192)
// 0x4448b0
// a2 is a scratch slot of the caller's (the original stores the third distance into it)
int Func_4448b0(float a0, float a1, float a2) {
    float d1;
    float d2;
    struct {
        float x, y, z;
    } v;
    int r;
    v.x = (float)(a0 - -1810.0);
    v.y = (float)(a1 - 884.0);
    d1 = v.x * v.x + v.y * v.y;
    d1 = (float)sqrt(d1);
    r = 1;
    v.x = (float)(a0 - 2161.0);
    v.y = (float)(a1 - 2140.0);
    d2 = v.x * v.x + v.y * v.y;
    d2 = (float)sqrt(d2);
    if (d2 < d1) {
        r = 3;
        d1 = d2;
    }
    v.x = (float)(a0 - 1670.0);
    v.y = (float)(a1 - -1137.0);
    float d3 = (float)(v.x * v.x + v.y * v.y);
    a2 = (float)sqrt(d3);
    if (a2 < d1)
        return 2;
    return r;
}

// 0x4449a0
bool IsPlayerInSpecialArea() {
    CVector t;
    if (FindPlayerCoors_4449(&t, -1)->z > 950.0 || gCurrArea_4449)
        return false;
    if (g_9e0c9d_4449)
        return true;
    if (!g_bffc14)
        return false;
    CVector p;
    FindPlayerCoors_4449(&p, -1);
    if (p.x > 1620.0 && p.x < 2824.0f && p.y > -2178.0f && p.y < -1067.0f)
        return true;
    if (p.x > 157.0f && p.x < 1630.0 && p.y > -1950.0 && p.y < -1192.0f)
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
extern int g_c10260_444; // 0xc10260 the second player's ped
extern char g_9146a2;    // 0x9146a2
// game logic per frame (CGameLogic::Update-like; name unproven): two-player distance warnings, player
// wasted (state 1) / busted (state 2) / too far apart (3) / 4, then the respawn after the fade
extern char g_bd6f3e;                                                  // 0xbd6f3e
extern unsigned gTimeInMs_445;                                         // 0xc0fd74
extern unsigned gPrevTimeInMs;                                         // 0xc0fd6c
extern float g_8a3040_445;                                             // 0x8a3040 85.0f: loaded into a register once for both compares, so a variable, not a literal
extern float g_9e25c4_445;                                             // 0x9e25c4 last two-player distance
extern float g_9146a4_445;                                             // 0x9146a4 two-player max distance (20)
extern int g_9146a8;                                                   // 0x9146a8
extern char gByte;                                                     // 0x9146a0 wasted costs money
extern char gByte_9146a1;                                              // 0x9146a1 busted costs money
extern char g_9146a2;                                                  // 0x9146a2
extern char g_bfc499_445;                                              // 0xbfc499
extern char g_c35ee8;                                                  // 0xc35ee8
extern char g_ababfa;                                                  // 0xababfa
extern char g_ababf9;                                                  // 0xababf9
extern unsigned char gPlayerIndex;                                     // 0xc100bc
extern float g_9e2300;                                                 // 0x9e2300 restart heading (radians)
extern CVector g_9e244c;                                               // 0x9e244c restart position
extern float g_bfc574;                                                 // 0xbfc574
extern char g_9e0c00;                                                  // 0x9e0c00
extern char g_c9bd1f;                                                  // 0xc9bd1f
extern CText gText;                                                    // 0x949960
void SetHelpMessage(const char* text, int a, int b, int c);            // 0x594cb0
void PrintBig(const char* text, int time, int style);                  // 0x6ccc90
void Func_572640(int a);                                               // 0x572640
void Func_572980();                                                    // 0x572980
void UpdateSkip_445230();                                              // 0x445230 (defined below)
void Func_775fc0_445();                                                // 0x775fc0
bool Func_469de0();                                                    // 0x469de0
int RandomRange(int lo, int hi);                                       // 0x407320
void ClearPrints(bool keep);                                           // 0x6cb810
void Func_4256c0();                                                    // 0x4256c0
void Func_44d3c0_445();                                                // 0x44d3c0
void Func_583470(CVector* centre, float radius, bool a3);              // 0x583470
void Func_465160_445(CVector pos, CVector* outPos, float* outHeading); // 0x465160
void Func_465390_445(CVector pos, CVector* outPos, float* outHeading); // 0x465390
char* FindPlayerPed_445(int player);                                   // 0x560ee0
void Func_444ac0_445(char* ped);                                       // 0x444ac0
void Func_444030_445();                                                // 0x444030
void Func_444150_445(int a);                                           // 0x444150
void Func_444e10_445(char* ped, CVector pos, float heading);           // 0x444e10
void Func_4440c0_445(CVector* pos, float heading);                     // 0x4440c0
void Func_443ef0_445(int player, CVector dir);                         // 0x443ef0
void Func_568dc0_445();                                                // 0x568dc0
struct CRefEntity_445 {
    void CleanUpOldReference(void** slot); // 0x568cf0
};
struct CHeading_445 {
    float GetHeading(); // 0x444b40 (declared apart from the definition below so it stays a call)
};
extern CCamera gCamera_445; // 0xbfc448

static CVector* PosOf_445(char* e) {
    char* m = *(char**)(e + 0x14);
    return m ? (CVector*)(m + 0x30) : (CVector*)(e + 4);
}
// the same with the matrix pointer read twice (a different inlined GetPosition in the original)
static CVector* PosOfD_445(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}

// whether the ped may move in dir under the two-player distance limit 0x9146a2 (from the asm): not the
// follow-player and off screen / out of sight -> false; within the limit -> true; else only when dir
// points towards the other player
extern float g_8a23c4_444;              // 0x8a23c4
extern float g_9146a4_444;              // 0x9146a4 two-player max distance
extern CPlayerInfo gPlayerInfo_444b[2]; // 0xc100d0
struct CCamPos_444b {
    CVector* GetPosition(); // 0x517570
};
bool IsLineOfSightClear(CVector* a, CVector* b, char c, char d, char e, char f, char g, char h, char i); // 0x583820
// 0x444bb0
bool Func_444bb0(CPed* ped, CVector dir, float f) {
    if (!gPlayerInfo_444b[0].m_ped || !gPlayerInfo_444b[1].m_ped || !g_9146a2)
        return true;
    if ((unsigned)g_9146a8 < 2) {
        if ((CPlayerPed*)ped == gPlayerInfo_444b[g_9146a8].m_ped)
            return true;
        CVector head;
        head.x = 0.0f;
        head.y = 0.0f;
        head.z = g_8a23c4_444;
        ped->GetTransformedBonePosition(&head, 5, false);
        if (!((CEntity*)ped)->IsOnScreen())
            return false;
        if (!IsLineOfSightClear(((CCamPos_444b*)&gCamera_445)->GetPosition(), &head, 1, 0, 0, 0, 0, 1, 0))
            return false;
    }
    char* p1 = (char*)gPlayerInfo_444b[0].m_ped;
    char* p2 = (char*)gPlayerInfo_444b[1].m_ped;
    float dist = (float)sqrt((PosOf_445(p1)->y - PosOf_445(p2)->y) * (PosOf_445(p1)->y - PosOf_445(p2)->y) +
                             (PosOf_445(p1)->x - PosOf_445(p2)->x) * (PosOf_445(p1)->x - PosOf_445(p2)->x));
    if (dist < g_9146a4_444 + f)
        return true;
    CVector* a = PosOf_445(p1);
    CVector* b = PosOf_445(p2);
    CVector d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    float dot = dir.y * d.y + d.x * dir.x + dir.z * d.z;
    if ((char*)ped == p1)
        return dot < 0.0f;
    return dot <= 0.0f;
}

// the "SKIP" trip (one player; state 0x9e2358, timer 0x9e2354, destination 0x9e2374 with heading
// 0x449f00
void CUnk_443e60::Func_449f00(float a0) { field_4b0 = a0; }

// vftable 0x8a3178 (CAEDoorAudioEntity's); fields +0x10, +0x7c, +0x80, +0x84 zeroed (name unproven)
class CUnk_449f10 {
public:
    void* vftable;
    char pad_4[0xc];
    int field_10;
    char pad_14[0x68];
    int field_7c;
    int field_80;
    float field_84;
    void Func_449f10();
};
extern void* gVtbl_CAEDoorAudioEntity_8a3178[]; // 0x8a3178
// 0x449f10
void CUnk_449f10::Func_449f10() {
    CUnk_449f10* self = this;
    self->field_84 = 0.0f;
    int zero = 0;
    self->field_10 = zero;
    self->vftable = gVtbl_CAEDoorAudioEntity_8a3178;
    self->field_7c = zero;
    self->field_80 = zero;
}

// 0x9e235c in degrees): offered (1 / 4) until 25 m from the destination or 35 s; on the skip button the
// screen fades (2), the player (or their vehicle) is moved there (3: fade in; 5 when 0x9e2305)
extern unsigned gSkipTimer_9e2354;                               // 0x9e2354
extern CVector gSkipPos_9e2374;                                  // 0x9e2374
extern float gSkipHeading_9e235c;                                // 0x9e235c
extern char g_9e2305_445;                                        // 0x9e2305
extern unsigned char gActiveCam;                                 // 0xbfc4a1
extern char gCams_bfc678[][0x238];                               // 0xbfc678 (TheCamera's cams, a heading at +0)
bool Func_444250_445();                                          // 0x444250
CVector* FindPlayerCoors_4452(CVector* out, int player);         // 0x560ce0
char* FindPlayerVehicle_4452(int player, bool b);                // 0x560da0
void ClearSpaceForMissionEntity(const CVector* pos, CEntity* e); // 0x48bfe0
void SuspendCounter();                                           // 0x57a7e0
void ResumeCounter();                                            // 0x57a810
void Func_40ff50_445(CVector* pos);                              // 0x40ff50
void LoadScene_40fd60(CVector* pos);                             // 0x40fd60
float FindGroundZFor2DCoord(float x, float y);                   // 0x5829f0
void SetHelpMessage_595090(const char* s);                       // 0x595090
// 0x444dd0
char IsOtherPlayerPed(const CPed* ped) {
    if (gPlayers && g_c10260) {
        if (g_9146a8 == 2)
            return 1;
        return ped != (const CPed*)*(int*)((char*)&gPlayers + g_9146a8 * 0x190);
    }
    return 0;
}

// 0x445230
void UpdateSkip_445230() {
    int st = gGameLogicState;
    if (st == 1) {
        CVector t;
        CVector* p = FindPlayerCoors_4452(&t, -1);
        float dx = p->x - gSkipPos_9e2374.x, dy = p->y - gSkipPos_9e2374.y;
        float d = (float)sqrt(dx * dx + dy * dy);
        if (d < 25.0) {
            gGameLogicState = st = 0;
            goto sw;
        }
        st = gGameLogicState;
    }
    if ((st == 4 || st == 1) && gTimeInMs_445 > gSkipTimer_9e2354 + 35000)
        gGameLogicState = st = 0;
sw:
    switch (st) {
        case 1:
        case 4: {
            if (!Func_444250_445())
                return;
            char* pad = GetPad(0);
            if (!*(short*)(pad + 0x16) || *(short*)(pad + 0x46))
                return;
            char* ped = FindPlayerPed_445(-1);
            if (((CTaskMgr*)(*(char**)(ped + 0x47c) + 4))->FindTaskByType(0x2c0))
                return;
            gGameLogicState = 2;
            *(unsigned short*)(GetPad(0) + 0x10e) |= 0x100;
            gCamera_444.RestoreWithJumpCut(0, 0, 0);
            gCamera_444.Fade(2.5f, 0);
            gSkipTimer_9e2354 = gTimeInMs_445 + 3000;
            PrintBig(gText.Get("SKIP"), 4500, 1);
            return;
        }
        case 2: {
            if (gTimeInMs_445 <= gSkipTimer_9e2354)
                return;
            SuspendCounter();
            Func_40ff50_445(&gSkipPos_9e2374);
            LoadScene_40fd60(&gSkipPos_9e2374);
            CVector t;
            CVector* p = FindPlayerCoors_4452(&t, -1);
            float dx = gSkipPos_9e2374.x - p->x, dy = gSkipPos_9e2374.y - p->y;
            float d = (float)sqrt(dx * dx + dy * dy);
            if (FindPlayerVehicle_4452(-1, false)) {
                ClearSpaceForMissionEntity(&gSkipPos_9e2374, (CEntity*)FindPlayerVehicle_4452(-1, false));
                char* v = FindPlayerVehicle_4452(-1, false);
                ((void(__thiscall*)(char*, CVector, int))(*(void***)v)[0x38 / 4])(v, gSkipPos_9e2374, 0);
                float h = (float)(gSkipHeading_9e235c * 3.1415927410125732 / 180.0);
                ((CPlaceable*)FindPlayerVehicle_4452(-1, false))->SetHeading(h);
                if (*(int*)(FindPlayerVehicle_4452(-1, false) + 0x590) == 9)
                    ((CVehicle*)FindPlayerVehicle_4452(-1, false))->BikeSetup();
                else if (*(int*)(FindPlayerVehicle_4452(-1, false) + 0x590) == 0)
                    ((CVehicle*)FindPlayerVehicle_4452(-1, false))->AutomobileSetup();
                char* m = *(char**)(FindPlayerVehicle_4452(-1, false) + 0x14);
                CVector sp;
                sp.x = *(float*)(m + 0x10) * 0.4000000059604645;
                sp.y = *(float*)(m + 0x14) * 0.4000000059604645;
                sp.z = 0.4000000059604645 * *(float*)(m + 0x18);
                *(CVector*)(FindPlayerVehicle_4452(-1, false) + 0x44) = sp;
                *(float*)gCams_bfc678[gActiveCam] =
                    (float)(((CPlaceable*)FindPlayerVehicle_4452(-1, false))->GetHeading() - 1.5707963705062866);
            } else {
                ClearSpaceForMissionEntity(&gSkipPos_9e2374, (CEntity*)FindPlayerPed_445(-1));
                char* e = FindPlayerPed_445(-1);
                ((void(__thiscall*)(char*, CVector, int))(*(void***)e)[0x38 / 4])(e, gSkipPos_9e2374, 0);
                CVector* q = PosOf_445(FindPlayerPed_445(-1));
                q->z = (float)(FindGroundZFor2DCoord(gSkipPos_9e2374.x, gSkipPos_9e2374.y) + 1.0);
            }
            gSkipTimer_9e2354 = gTimeInMs_445 + 1500;
            SetHelpMessage_595090(0);
            ResumeCounter();
            Func_444150_445((int)(d / 20.0 + 23.0));
            if (g_9e2305_445) {
                gGameLogicState = 5;
                *(unsigned short*)(GetPad(0) + 0x10e) &= 0xfeff;
                return;
            }
            gCamera_444.RestoreWithJumpCut(0, 0, 0);
            gCamera_444.Fade(1.5f, 1);
            gGameLogicState = 3;
            return;
        }
        case 3:
            if (gTimeInMs_445 > gSkipTimer_9e2354) {
                gGameLogicState = 0;
                *(unsigned short*)(GetPad(0) + 0x10e) &= 0xfeff;
            }
            return;
    }
}

// the respawn: out of the vehicle, help cleared (kind 1/2), the restart point (0x465160 for kind 1, else
// 0x465390; the two-player restart point when both play), placed, camera and pads reset
// a reference slot released: the old target cleans it up
static __forceinline void ClearRef_445(CRefEntity_445** ref) {
    if (*ref)
        (*ref)->CleanUpOldReference((void**)ref);
}

static __forceinline void RestartPlayer_445(int kind, CVector& t, CVector& pos, CVector& rp, float& heading) {
    char* ped = (char*)gPlayers;
    if ((*(unsigned*)(ped + 0x46c) & 0x100) && *(char**)(ped + 0x58c)) {
        CVehicle* veh = ((CVehicle*)(*(char**)(ped + 0x58c)));
        if ((*(char**)&veh->m_driver) == ped) {
            ClearRef_445((CRefEntity_445**)((char*)veh + 0x460));
            *(char**)(*(char**)((char*)gPlayers + 0x58c) + 0x460) = 0;
            CEntity* ve = (CEntity*)*(char**)((char*)gPlayers + 0x58c);
            if (ve->m_status != 5)
                ve->m_status = 4;
        } else
            ((CVehicle*)(char*)veh)->RemovePassenger(ped);
    }
    ClearPrints(false);
    if (kind != 3)
        SetHelpMessage(0, 1, 0, 0);
    Func_4256c0();
    Func_44d3c0_445();
    Func_583470(((CPlayerInfo*)&gPlayers)->GetPos(&t), 4000.0f, true);
    ped = (char*)gPlayers;
    pos = *PosOf_445(ped);
    if (*(char**)(ped + 0x78c))
        ((CEntryExit*)*(char**)(ped + 0x78c))->Func_441440(&pos);
    if (kind == 1)
        Func_465160_445(pos, &rp, &heading);
    else
        Func_465390_445(pos, &rp, &heading);
    if (gPlayers && g_c10260) {
        heading = g_9e2300 * 180.0 / 3.1415927410125732;
        rp = g_9e244c;
        Func_444ac0_445(FindPlayerPed_445(0));
    }
    Func_444030_445();
    if (kind != 3)
        Func_444150_445(0x2d0);
    if (kind == 1)
        *(short*)((char*)&gPlayers + gPlayerIndex * 0x190 + 0x144) = 0;
    Func_444e10_445((char*)gPlayers, rp, heading);
    ped = (char*)gPlayers;
    CVector* p = PosOf_445(ped);
    Func_4440c0_445(p, ((CHeading_445*)ped)->GetHeading());
    g_bfc574 = 0.0f;
    gCamera_445.Func_5186d0(0, 0, 0, 0, 0);
    ((CPad*)GetPad(0))->Func_550510(0);
    Func_568dc0_445();
    g_9e0c00 = 10;
    g_c9bd1f = 10;
    *(short*)(GetPad(gPlayerIndex) + 0x10e) = 0;
}

// wasted / busted cost: money (+0xb8) down by fine, not below 0 (skipped once when +0x151/+0x152 is set)
static __forceinline void TakeMoney_445(int fine) {
    int* money = (int*)((char*)&gPlayers + 0xb8);
    if (*money > 0) {
        int m = *money - fine;
        *money = m < 0 ? 0 : m;
    }
    ((CPlayerPed*)gPlayers)->RemoveAllWeapons();
}

// operator- inlined (0x410240 is the out-of-line one); the result temporary is the original's
static __forceinline CVector Sub_445(const CVector& a, const CVector& b) {
    CVector r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static __forceinline CVector Neg_445(const CVector& a) {
    CVector r;
    r.x = -a.x;
    r.y = -a.y;
    r.z = -a.z;
    return r;
}

// 0x445920
void UpdateGameLogic_445920() {
    float heading;
    CVector pos, rp;
    Func_572640(0);
    Func_572980();
    CheckRestrictedAreas(0);
    if (g_bd6f3e)
        return;
    // sic: a bool local (an inlined helper in the original) keeps `||` layout: skip block first
    bool noPair = !gPlayers || !g_c10260;
    if (noPair) {
        UpdateSkip_445230();
    } else {
        CVector* a = PosOfD_445((char*)g_c10260);
        CVector* b = PosOfD_445((char*)gPlayers);
        CVector df = Sub_445(*b, *a);
        float d = (float)sqrt(df.x * df.x + df.y * df.y);
        if (d > 100.0) {
            if (g_9e2307 != 3) {
                g_9e2307 = 3;
                g_9e2360 = gTimeInMs_445;
            }
        } else if (g_8a3040_445 < d && g_9e25c4_445 <= g_8a3040_445)
            SetHelpMessage(gText.Get("WRN_2P"), 0, 0, 0);
        else if (g_9146a4_445 < d && (unsigned)g_9e236c < 5) {
            if (g_9e25c4_445 <= g_9146a4_445) {
                if (gTimeInMs_445 > (unsigned)g_9e2368) {
                    SetHelpMessage(gText.Get("WRN1_2P"), 0, 0, 0);
                    g_9e2368 = gTimeInMs_445 + 15000;
                    g_9e236c += 1;
                }
            } else if (gTimeInMs_445 > (unsigned)g_9e2368) {
                SetHelpMessage(gText.Get("WRN2_2P"), 0, 0, 0);
                g_9e2368 = gTimeInMs_445 + 60000;
                g_9e236c += 1;
            }
        }
        if (g_9146a8 != 2 && (unsigned)g_9e2368 > 0)
            g_9e2368 = gTimeInMs_445 + 30000;
        g_9e25c4_445 = d;
    }
    for (int i = 0; i < 2; i++) {
        char* pi = (char*)&gPlayers + i * 0x190;
        char* ped = *(char**)pi;
        if (!ped || pi[0xdc])
            continue;
        ((CTaskMgr*)(*(char**)(ped + 0x47c) + 4))->GetSimplestActiveTask();
        ped = *(char**)pi;
        int st = *(int*)(ped + 0x530);
        if (st == 0x37 || (st == 0x36 && (ped[0x478] & 0x20))) {
            ((CPlayerPed*)ped)->Func_626cd0();
            ((CPlayerInfo*)pi)->Func_561280();
            g_9e2307 = 1;
            g_9e2360 = gTimeInMs_445;
        }
        ped = *(char**)pi;
        st = *(int*)(ped + 0x530);
        if (st == 0x3f) {
            ((CPlayerPed*)ped)->Func_626cd0();
            ((CPlayerInfo*)pi)->Func_5612d0();
            ((CPed*)*(char**)pi)->Say(0xf, 0x8fc, 1.0f, 1, 1, 1);
            g_9e2307 = 2;
            g_9e2360 = gTimeInMs_445;
            if (i == 1 && !g_c35ee8) {
                const char* busted = gText.Get("BUSTED");
                PrintBig(busted, 5000, 2);
            }
        }
    }
    char* pi = (char*)&gPlayers;
    switch ((unsigned char)g_9e2307) {
        CVector t1, t2, t3;
        unsigned el1;
        case 1:
            Func_775fc0_445();
            el1 = gTimeInMs_445 - g_9e2360;
            if (el1 <= 3000)
                break;
            if (gPrevTimeInMs - g_9e2360 <= 3000) {
                gCamera_444.RestoreWithJumpCut(0, 0, 0);
                gCamera_444.Fade(2.0f, 0);
            }
            if (g_bfc499_445)
                break;
            if ((!gPlayers || !g_c10260) && gByte) {
                if (pi[0x152])
                    pi[0x152] = 0;
                else
                    TakeMoney_445(100);
            }
            pi[0xdc] = 0;
            g_9e2307 = 0;
            RestartPlayer_445(1, t1, pos, rp, heading);
            if (!g_ababfa)
                g_ababfa = 1;
            else {
                gCamera_444.RestoreWithJumpCut(0, 0, 0);
                gCamera_444.Fade(3.0f, 1);
            }
            break;
        case 2: {
            Func_775fc0_445();
            unsigned el = gTimeInMs_445 - g_9e2360;
            if (el > 3000 && gPrevTimeInMs - g_9e2360 <= 3000) {
                gCamera_444.RestoreWithJumpCut(0, 0, 0);
                gCamera_444.Fade(2.0f, 0);
            }
            if (!Func_469de0() && !pi[0x154]) {
                if (RandomRange(0, 4) == 0) {
                    pi[0x154] = 1;
                    *(unsigned short*)(pi + 0x156) = *(unsigned short*)(pi + 0x156) % 28 + 1;
                } else
                    pi[0x154] = 2;
            }
            if (el < 4000 || g_bfc499_445)
                break;
            pi[0xdc] = 0;
            g_9e2307 = 0;
            if (!gPlayers || !g_c10260) {
                int fine;
                switch (*(int*)(*(char**)(pi + 4) + 0x2c)) {
                    case 2: fine = 200; break;
                    case 3: fine = 400; break;
                    case 4: fine = 600; break;
                    case 5: fine = 900; break;
                    case 6: fine = 1500; break;
                    default: fine = 100; break;
                }
                if (gByte_9146a1) {
                    if (pi[0x151])
                        pi[0x151] = 0;
                    else
                        TakeMoney_445(fine);
                }
            }
            RestartPlayer_445(2, t2, pos, rp, heading);
            if (!g_ababf9)
                g_ababf9 = 1;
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
            if (gPrevTimeInMs - g_9e2360 <= 3000) {
                gCamera_444.RestoreWithJumpCut(0, 0, 0);
                gCamera_444.Fade(2.0f, 0);
            }
            if (g_bfc499_445)
                break;
            pi[0xdc] = 0;
            g_9e2307 = 0;
            RestartPlayer_445(3, t3, pos, rp, heading);
            gCamera_444.RestoreWithJumpCut(0, 0, 0);
            gCamera_444.Fade(3.0f, 1);
            break;
    }
    if (g_9146a2 && gPlayers && g_c10260) {
        float d = (float)sqrt((PosOf_445((char*)gPlayers)->y - PosOfD_445((char*)g_c10260)->y) * (PosOf_445((char*)gPlayers)->y - PosOfD_445((char*)g_c10260)->y) +
                              (PosOf_445((char*)gPlayers)->x - PosOfD_445((char*)g_c10260)->x) * (PosOf_445((char*)gPlayers)->x - PosOfD_445((char*)g_c10260)->x));
        if (d > g_9146a4_445) {
            CVector* p = PosOf_445((char*)gPlayers);
            CVector* q = PosOfD_445((char*)g_c10260);
            CVector dir = Sub_445(*q, *p);
            dir.Normalise();
            Func_443ef0_445(0, dir);
            dir = Neg_445(dir);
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
void Func_446780() {
    g_9e25fc = 0.0f;
    g_9e2630 = 0;
    g_9e2604 = 0;
    g_9e25ec = 0;
    g_9e2634 = 0;
    g_9e2640 = 0;
}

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

extern float g_9e2654_446, g_9e2658;                    // 0x9e2654, 0x9e2658: a position (x, y)
extern int g_9e2624_446;                                // 0x9e2624: a gang index
CVector* FindPlayerCoors_446(CVector* out, int player); // 0x560ce0
// with 0x9e25ec set and the player within 150 m (2D) of 0x9e2654, the gang 0x9e2624 joins the mask
// 0x446c00
void AddGangNearPosition(unsigned* mask) {
    if (!g_9e25ec)
        return;
    CVector t;
    CVector* p = FindPlayerCoors_446(&t, -1);
    float dx = p->x - g_9e2654_446;
    float dy = p->y - g_9e2658;
    if (sqrt(dy * dy + dx * dx) < 150.0f)
        *mask |= 1 << g_9e2624_446;
}

struct CPool_4489 {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_4489* gVehiclePool; // 0xc018ac (0xa18)
extern char g_9e2631;            // 0x9e2631
// 0x446970
char Func_446970(const unsigned char* fields) {
    int count = fields[1];
    if (count && count >= fields[2] + fields[0])
        return 1;
    return 0;
}

extern int g_9147a8_446;        // 0x9147a8
extern char gZoneInfos[][0x11]; // 0xc2eff8
extern int g_9e2634;            // 0x9e2634: count
extern int g_9e2608_446[];      // 0x9e2608: zone indices
extern char gZones[][0x20];     // 0xc309bc (+0: zone info index, word)

extern unsigned short g_c30934;                      // 0xc30934
extern int gTerritoryCounts_446[3];                  // 0x9e25cc
extern int gTerritoryFactions_446[3];                // 0x9e25d8
extern float g_9e263c;                               // 0x9e263c
void SetStatValue(unsigned short stat, float value); // 0x570900

// 0x446ce0
void Func_446ce0_4495() {
    int counts[3] = {0, 0, 0};
    int factions[3] = {1, 0, 2};
    for (int zone = 0; zone < g_c30934; ++zone) {
        unsigned index = *(unsigned short*)gZones[zone];
        if (!index)
            continue;
        const unsigned char* strengths = (unsigned char*)gZoneInfos[index];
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
    SetStatValue(0xec, held);
    SetStatValue(0xed, GetStatValue(0xed) < held ? held : GetStatValue(0xed));

    int total = counts[0] + counts[1] + counts[2];
    g_9e263c = total ? held / total : 0.0f;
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
bool IsZoneInfoListed(char* zi) {
    if (g_9e2631)
        return zi == gZoneInfos[g_9147a8_446];
    int n = g_9e2634;
    if (n) {
        int i = 0;
        if (n > 0) {
            do {
                if (zi == gZoneInfos[*(unsigned short*)gZones[g_9e2608_446[i]]])
                    return true;
                i++;
            } while (i < n);
        }
        return false;
    }
    return true;
}

void Func_585ee0_446f(bool off); // 0x585ee0
// the zone list emptied
// 0x446f00
void Func_446f00() {
    g_9e2634 = 0;
    Func_585ee0_446f(0);
}

// 0x446f20
void AddGangWarZone(int zone) {
    g_9e2608_446[g_9e2634++] = zone;
    Func_585ee0_446f(false);
}

struct CPool_448 {
    char* objects;
    unsigned char* flags;
    int size;
};
extern CPool_448* gPedPool;               // 0xc018a8
void ClearBlip(int type, int handle);     // 0x5a52d0
CTask* GetWanderTaskByPedType(char* ped); // 0x69ece0
int GetPedDecisionMaker(int pedType);     // 0x625370 (address of 0x14 bytes)
// mission peds (+0x474 bit 12) become random peds (blip removed; with wander, a wander task and their type's
// decision maker); with blips, the blips of flagged (bit 13) peds go too; returns the count
// 0x448b40
int ReleaseMissionPeds_448b40(char blips, char wander) {
    CPool_448* pool = gPedPool;
    int count = 0;
    for (int i = pool->size; i;) {
        i--;
        char* p = 0;
        if (!(pool->flags[i] & 0x80)) {
            p = pool->objects + i * 0x7c4;
            if (p && (*(unsigned*)(p + 0x474) & 0x1000)) {
                *(unsigned*)(p + 0x474) &= ~0x1000u;
                ((CPed*)p)->SetCharCreatedBy(1);
                count++;
                int idx = (int)(p - gPedPool->objects) / 0x7c4;
                ClearBlip(2, gPedPool->flags[idx] + (idx << 8));
                *(unsigned*)(p + 0x474) &= ~0x2000u;
                if (wander) {
                    CEventScriptCommand ev(3, GetWanderTaskByPedType(p), false);
                    ((CEventGroup*)(*(char**)(p + 0x47c) + 0x68))->Add(&ev, 0);
                    char* dm = (char*)GetPedDecisionMaker(*(int*)(p + 0x598));
                    memcpy(p + 0x4e0, dm, 0x14);
                }
            }
        }
        if (blips && p && (*(unsigned*)(p + 0x474) & 0x2000)) {
            int idx = (int)(p - gPedPool->objects) / 0x7c4;
            ClearBlip(2, gPedPool->flags[idx] + (idx << 8));
            *(unsigned*)(p + 0x474) &= ~0x2000u;
        }
    }
    return count;
}

// every vehicle with flag 8 of +0x42d loses it and gets 0x70ffe0(1)
// 0x448d10
void Func_448d10() {
    CPool_4489* p = gVehiclePool;
    int i = p->size;
    if (i) {
        int off = i * 0xa18;
        do {
            i--;
            off -= 0xa18;
            if (!(p->flags[i] & 0x80)) {
                char* v = p->objects + off;
                if (v && (v[0x42d] & 8)) {
                    v[0x42d] &= 0xf7;
                    ((CVehicle*)v)->Func_70ffe0(1);
                }
            }
        } while (i);
    }
}

extern int g_9e2604;                                    // 0x9e2604
extern float g_9e25e8_449;                              // 0x9e25e8
extern float g_9e25fc;                                  // 0x9e25fc
unsigned Func_446c80_449();                             // 0x446c80
int ReleaseMissionPeds_448b40(char blips, char wander); // 0x448b40 (count of peds released; defined above)
void Func_448ed0_449(int gang, int amount);             // 0x448ed0
void Func_585ee0_449(unsigned char a);                  // 0x585ee0
// ends the 0x9e25ec state: an active one stores 0x446c80 as a float and gives gang 0x9e2624
// three times the cleared count; then the war peds / vehicles are released (0x448b40, 0x448d10)
// 0x4493d0
void Func_4493d0(char b) {
    g_9e2604 = 0;
    if (g_9e25ec) {
        g_9e25ec = 0;
        g_9e25e8_449 = (float)Func_446c80_449();
        Func_448ed0_449(g_9e2624_446, ReleaseMissionPeds_448b40(1, 0) * 3);
    }
    g_9e25fc = 0.0f;
    Func_585ee0_449(0);
    ReleaseMissionPeds_448b40(1, b);
    Func_448d10();
}

// gang wars (CGangWars::Update-like; name unproven): state 0x9e2604 (attack waves 1..6 against the zone
// 0x9e2628), 0x9e25ec (the player's own attack: 1 driving there, 2 fighting), timers 0x9e2600 / 0x9e25f4 /
// 0x9e25e4 / 0x9e25e8, the zone blip 0x9e2638
extern float g_9e2654_4495;                                                                       // 0x9e2654 attack target x
extern float g_9e2658;                                                                            // 0x9e2658 attack target y
extern int g_9e25f8_4495;                                                                         // 0x9e25f8 wave base
extern unsigned g_9e2600_4495;                                                                    // 0x9e2600
extern unsigned g_9e25f4_4495;                                                                    // 0x9e25f4 last time the player was in the zone
extern char* g_9e2628_4495;                                                                       // 0x9e2628 the zone
extern int g_9e2638_4495;                                                                         // 0x9e2638 blip
extern char g_9e2632_4495;                                                                        // 0x9e2632
extern int g_9e25e4_4495;                                                                         // 0x9e25e4
extern short gWeatherRegion;                                                                      // 0xd0d064 weather region
extern float gTimeStep;                                                                           // 0xc0fd50
CVector* FindPlayerCoors_4495(CVector* out, int player);                                          // 0x560ce0
void Func_446ce0_4495();                                                                          // 0x446ce0
void Func_448f50_4495();                                                                          // 0x448f50
bool Func_4476d0_4495(int wave, int n);                                                           // 0x4476d0
bool Func_448a30_4495();                                                                          // 0x448a30
bool Func_448d70_4495(float f);                                                                   // 0x448d70
void Func_449300_4495();                                                                          // 0x449300
void Func_447220_4495();                                                                          // 0x447220
bool Func_448290_4495(int a);                                                                     // 0x448290
void Func_448e50_4495(int a);                                                                     // 0x448e50
void DecrementStat(int stat, float v);                                                            // 0x570810
unsigned DrivingStatFrameTime();                                                                  // 0x41cbe0 the frame time in ms
void Func_5a0f00(int blip, int a);                                                                // 0x5a0f00
void Func_5a5520(int blip);                                                                       // 0x5a5520
void StreamGangs(int);                                                                            // 0x40b630
void PrintMessageNow(const char* t, int time, int a, int b);                                      // 0x6ccaa0
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890

// a message both shown now and added to the brief (the brief gets `brief`)
static void GangMessage_4495(const char* key, const char* brief) {
    PrintMessageNow(gText.Get(key), 4500, 1, 1);
    AddToBrief(gText.Get(brief), -1, -1, -1, -1, -1, -1, 0);
}

// 0x449510
void UpdateGangWars_449510() {
    CVector c1, c2, c3, c4; // four separate stack slots, as in the original (ebp-0x10..-0x34)
    if (Func_469de0() && !g_9e2640 && !g_9e2634)
        Func_4493d0(1);
    g_9e2640 = Func_469de0();
    if (g_bd6f3e)
        return;
    if ((char)gFrameCounter == 0x38)
        Func_446ce0_4495();
    if (!g_9e2630 || Func_444000())
        return;
    double f = g_9e25fc - gTimeStep * 0.0005000000237487257;
    g_9e25fc = (float)(0.0 <= f ? f : 0.0);
    switch (g_9e2604) {
        case 0:
            if (2.1f < g_9e25fc)
                Func_448f50_4495();
            break;
        case 1:
            if (gTimeInMs_445 > g_9e2600_4495 + 10000 && Func_4476d0_4495(g_9e25f8_4495 < 0 ? 0 : g_9e25f8_4495, 0)) {
                g_9e2604 = 2;
                g_9e2600_4495 = gTimeInMs_445;
            }
            break;
        case 2:
            if (!Func_448a30_4495())
                break;
            ReleaseMissionPeds_448b40(0, 0);
            Func_448d10();
            if (Func_448d70_4495(0.3f)) {
                Func_449300_4495();
                break;
            }
            GangMessage_4495("GW_CLR1", "GW_CLR1");
            g_9e2604 = 3;
            g_9e2600_4495 = gTimeInMs_445;
            break;
        case 3:
            if (gTimeInMs_445 > g_9e2600_4495 + 10000 && Func_4476d0_4495(g_9e25f8_4495 + 1 < 0 ? 0 : g_9e25f8_4495 + 1, 1)) {
                g_9e2604 = 4;
                g_9e2600_4495 = gTimeInMs_445;
            }
            break;
        case 4:
            if (!Func_448a30_4495())
                break;
            ReleaseMissionPeds_448b40(0, 0);
            Func_448d10();
            if (Func_448d70_4495(0.3f)) {
                Func_449300_4495();
                break;
            }
            GangMessage_4495("GW_CLR2", "GW_CLR2");
            g_9e2604 = 5;
            g_9e2600_4495 = gTimeInMs_445;
            break;
        case 5:
            if (gTimeInMs_445 > g_9e2600_4495 + 10000 && Func_4476d0_4495(g_9e25f8_4495 + 2 < 0 ? 0 : g_9e25f8_4495 + 2, 2)) {
                g_9e2604 = 6;
                g_9e2600_4495 = gTimeInMs_445;
            }
            break;
        case 6:
            if (Func_448a30_4495()) {
                Func_448d70_4495(1.0f);
                Func_449300_4495();
            }
            break;
    }
    if (g_9e2604 != 0) {
        // the player stays within 50 m of the zone rectangle (or indoors)
        bool inside = true;
        if ((double)*(short*)(g_9e2628_4495 + 0x10) - 50.0 > FindPlayerCoors_4495(&c1, -1)->x)
            inside = false;
        else if ((double)*(short*)(g_9e2628_4495 + 0x16) + 50.0 < FindPlayerCoors_4495(&c2, -1)->x)
            inside = false;
        else if ((double)*(short*)(g_9e2628_4495 + 0x12) - 50.0 > FindPlayerCoors_4495(&c3, -1)->y)
            inside = false;
        else if ((double)*(short*)(g_9e2628_4495 + 0x18) + 50.0 < FindPlayerCoors_4495(&c4, -1)->y)
            inside = false;
        if (gCurrArea_4449 != 0 || inside)
            g_9e25f4_4495 = gTimeInMs_445;
        else {
            unsigned away = gTimeInMs_445 - g_9e25f4_4495;
            unsigned prevAway = gPrevTimeInMs - g_9e25f4_4495;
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
    }
    bool clamp = true;
    if (g_9e2604 == 0 && !Func_469de0() && FindPlayerCoors_4495(&c4, -1)->z <= 950.0)
        clamp = false;
    if (clamp && g_9e25e8_449 <= 30000.0)
        g_9e25e8_449 = 30000.0f;
    switch (g_9e25ec) {
        case 0:
            if (Func_469de0() || g_9e2631)
                break;
            if (FindPlayerVehicle_4452(-1, false) && (*(int*)(FindPlayerVehicle_4452(-1, false) + 0x594) == 3 || *(int*)(FindPlayerVehicle_4452(-1, false) + 0x594) == 4))
                break;
            if (g_9e2604 == 0) {
                double e = g_9e25e8_449;
                if (gWeatherRegion == 1)
                    g_9e25e8_449 = (float)(e - (double)DrivingStatFrameTime());
                else
                    g_9e25e8_449 = (float)(e - (double)DrivingStatFrameTime() * 0.05999999865889549);
            }
            if (!(0.0f <= g_9e25e8_449))
                Func_447220_4495();
            break;
        case 1: {
            CVector* p = FindPlayerCoors_4495(&c4, -1);
            float dx = p->x - g_9e2654_4495, dy = p->y - g_9e2658;
            if ((float)sqrt(dy * dy + dx * dx) < 70.0f) {
                if (Func_448290_4495(0)) {
                    g_9e25e4_4495 += 30000;
                    g_9e25ec = 2;
                }
                break;
            }
            g_9e25e4_4495 -= DrivingStatFrameTime();
            if (g_9e25e4_4495 >= 0)
                break;
            GangMessage_4495("GW_NOSH", "GW_NOSH");
            g_9e25ec = 0;
            Func_448ed0_449(g_9e2624_446, 30);
            Func_585ee0_449(0);
            g_9e25e8_449 = (float)Func_446c80_449();
            DecrementStat(0x44, 30.0f);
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
            g_9e25e4_4495 -= DrivingStatFrameTime();
            if (g_9e25e4_4495 >= 0)
                break;
            g_9e25ec = 0;
            g_9e25e8_449 = (float)Func_446c80_449();
            GangMessage_4495("GW_SLOW", "GW_SLOW");
            Func_448ed0_449(g_9e2624_446, ReleaseMissionPeds_448b40(1, 0) * 3);
            Func_585ee0_449(0);
            DecrementStat(0x44, 30.0f);
            break;
    }
    if (g_9e2638_4495) {
        if (g_9e25ec == 0 || g_9e25ec == 2) {
            Func_5a5520(g_9e2638_4495);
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
            Func_5a0f00(g_9e2638_4495, (gTimeInMs_445 >> sh) & 1 ? 0 : 2);
        }
    }
    if (!g_9e25ec)
        return;
    CVector* p = FindPlayerCoors_4495(&c4, -1);
    float dx = p->x - g_9e2654_4495, dy = p->y - g_9e2658;
    if (!((float)sqrt(dx * dx + dy * dy) < 150.0f))
        g_9e2632_4495 = 0;
    else if (!g_9e2632_4495) {
        StreamGangs((intptr_t)FindPlayerCoors_4495(&c4, -1));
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
int CUnk_4437ab::Func_449ea0(unsigned char a0) { return a0 * 224 + (intptr_t)this + 20; }

// 0x449f40
void CUnk_4437ab::Func_449f40(char a0) { field_4d = a0; }

extern char gCarColours[]; // 0xbc5bc0
// 0x449f70
int Func_449f70(int a0) { return a0 * 4 + (intptr_t)gCarColours; }

// 0x449f80
void Func_449f80(char a0, char a1) {
    g_916448 = a0;
    g_916449 = a1;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914698; // 0x914698
// 0x8992f0 target: ??__Eg_9e22bc@@YAXXZ
float g_9e22bc = g_914698 * 10.0; // 0x9e22bc
extern float g_9146b8;            // 0x9146b8
// 0x899310 target: ??__Eg_9e2370@@YAXXZ
float g_9e2370 = g_9146b8 * 10.0; // 0x9e2370

// 0x899330 target: ??__Eg_9e2458@@YAXXZ
// 0x89d260 target: ??__Fg_9e2458@@YAXXZ
CStatic_444ba0 g_9e2458[13]; // 0x9e2458

// Field offsets follow the original object layout.
class CBulkView_443e60 {
public:
    int Func_4471f0(int param_2);
};

// 0x4471f0
int CBulkView_443e60::Func_4471f0(int param_2) {
    int* param_1 = (int*)this;
    int iVar1;

    iVar1 = (param_2 - *param_1) / 0x7c4;
    return (unsigned int)*(unsigned char*)(param_1[1] + iVar1) + iVar1 * 0x100;
}

extern unsigned int gMoreDraft_c100d0; // 0xc100d0

class CGlobalBulkCall_5172f0 {
public:
    void Call(float, short); // 0x5172f0
};
class CGlobalBulkCall_518690 {
public:
    void Call(char, char, char); // 0x518690
};
extern double gGlobalDraft_8a1dc0;         // 0x8a1dc0
extern float gGlobalDraft_8a24b8;          // 0x8a24b8
extern float gGlobalDraft_9e25fc;          // 0x9e25fc
extern char gBulkAddress_bfc448;           // 0xbfc448
extern unsigned char gGlobalDraft_9e2307;  // 0x9e2307
extern unsigned char gGlobalDraft_9e2633;  // 0x9e2633
extern unsigned char gGlobalDraft_c100bc;  // 0xc100bc
extern unsigned char gGlobalDraft_c101ac;  // 0xc101ac
extern unsigned int gGlobalDraft_9e2360;   // 0x9e2360
extern unsigned int gGlobalDraft_9e2608;   // 0x9e2608
extern unsigned int gGlobalDraft_9e2634;   // 0x9e2634
extern unsigned int gGlobalDraft_c0fd74;   // 0xc0fd74
extern unsigned short gGlobalDraft_c309bc; // 0xc309bc

// 0x443e90
void Func_443e90() {
    int iVar1;

    iVar1 = gGlobalDraft_c0fd74;
    (&gGlobalDraft_c101ac)[(unsigned int)gGlobalDraft_c100bc * 400] = 1;
    gGlobalDraft_9e2307 = 1;
    gGlobalDraft_9e2360 = iVar1 + -0xbb9;
    ((CGlobalBulkCall_518690*)(((uintptr_t)&gBulkAddress_bfc448)))->Call((char)('\0'), (char)('\0'), (char)('\0'));
    ((CGlobalBulkCall_5172f0*)(((uintptr_t)&gBulkAddress_bfc448)))->Call((float)(gGlobalDraft_8a24b8), (short)(0));
    return;
}

bool NextBulkCall_469de0(); // 0x469de0
class CNextBulkCall_61d4b0 {
public:
    int* Call(); // 0x61d4b0
};
extern double gNextDraft_8a1dc0;          // 0x8a1dc0
extern float gNextDraft_9e25fc;           // 0x9e25fc
extern unsigned char gNextDraft_9e2633;   // 0x9e2633
extern unsigned int gNextDraft_9e2608;    // 0x9e2608
extern unsigned int gNextDraft_9e2634;    // 0x9e2634
extern unsigned int gNextDraft_c100d0;    // 0xc100d0
extern unsigned short gNextDraft_c309bc;  // 0xc309bc
extern unsigned char gNextDraft_c2eff1[]; // 0xc2eff1

// 0x443ef0
void Func_443ef0(int param_1, float param_2, float param_3, float param_4) {
    int iVar1;
    float fVar2;
    void* pvVar3;
    int iVar4;
    CVector local;

    iVar1 = (&gNextDraft_c100d0)[param_1 * 100];
    if (((((*(unsigned int*)(iVar1 + 0x46c) & 0x100) != 0) &&
          (iVar4 = *(int*)(iVar1 + 0x58c), *(int*)(iVar1 + 0x58c) != 0)) ||
         (iVar4 = iVar1, (*(unsigned char*)(iVar1 + 0x46c) & 1) != 0)) ||
        (pvVar3 = ((CNextBulkCall_61d4b0*)(*(void**)(iVar1 + 0x47c)))->Call(), pvVar3 != (void*)0x0)) {
        if (param_4 < 0.0f) {
            param_4 = 0.0;
        }
        local = *(CVector*)(iVar4 + 0x44);
        fVar2 = param_2 * local.x + param_3 * local.y + param_4 * local.z;
        if (fVar2 < 0.0f) {
            CVector t;
            t.x = fVar2 * param_2;
            t.y = fVar2 * param_3;
            t.z = fVar2 * param_4;
            local.x = local.x - t.x;
            local.y = local.y - t.y;
            local.z = local.z - t.z;
        }
        *(CVector*)(iVar4 + 0x44) = local;
    }
    return;
}

// 0x4467b0
void Func_4467b0(int param_1) {
    bool bVar1;
    int iVar2;

    if (((gNextDraft_9e2633 != '\0') || (bVar1 = NextBulkCall_469de0(), !bVar1)) &&
        ((param_1 == 7 || (param_1 == 9)))) {
        int count = gNextDraft_9e2634;
        if (count != 0) {
            iVar2 = 0;
            if (0 < count) {
                do {
                    if (gNextDraft_c2eff1[(unsigned int)(unsigned short)(&gNextDraft_c309bc)[(&gNextDraft_9e2608)[iVar2] * 0x10] * 0x11 + param_1] > 0) {
                        gNextDraft_9e25fc = gNextDraft_9e25fc + gNextDraft_8a1dc0;
                        return;
                    }
                    iVar2 = iVar2 + 1;
                } while (iVar2 < count);
            }
        } else {
            gNextDraft_9e25fc = gNextDraft_9e25fc + gNextDraft_8a1dc0;
            return;
        }
    }
    return;
}

class CLayoutBulkCall_602450 {
public:
    int Call(int, int, int); // 0x602450
};
class CLayoutBulkCall_626390 {
public:
    void Call(); // 0x626390
};
extern float gLayoutAddress_9e25c4;      // 0x9e25c4
extern unsigned int gLayoutDraft_9e2458; // 0x9e2458
void* LayoutBulkCall_560ee0(int);        // 0x560ee0

struct Block7_444a90 {
    unsigned int w[7];
}; // 28-byte block copy (rep movsd)

// 0x444a90
void Func_444a90(int param_1) {
    char* dst = (char*)&gLayoutDraft_9e2458;
    char* src = (char*)(param_1 + 0x5a0);
    do {
        *(Block7_444a90*)dst = *(Block7_444a90*)src;
        dst += 0x1c;
        src += 0x1c;
    } while ((intptr_t)dst < (intptr_t)&gLayoutAddress_9e25c4);
}

// 0x4456e0
void Func_4456e0(char param_1) {
    void* pvVar1;
    unsigned int* puVar2;
    int iVar3;
    unsigned int* puVar4;
    unsigned int* puVar5;
    unsigned int* puVar6;
    int iVar7;
    int iVar8;
    int iVar9;

    pvVar1 = LayoutBulkCall_560ee0((int)(0));
    puVar2 = (unsigned int*)((intptr_t)pvVar1 + 0x5a0);
    puVar4 = &gLayoutDraft_9e2458;
    do {
        puVar5 = puVar4 + 7;
        memcpy(puVar4, puVar2, 7 * sizeof(unsigned int));
        puVar2 = puVar2 + 7;
        puVar4 = puVar5;
    } while ((intptr_t)puVar5 < ((uintptr_t)&gLayoutAddress_9e25c4));
    if (param_1 != '\0') {
        iVar3 = 0;
        do {
            pvVar1 = LayoutBulkCall_560ee0((int)(0));
            if (*(int*)((intptr_t)pvVar1 + iVar3 + 0x5a0) != 0) {
                iVar9 = 1;
                pvVar1 = LayoutBulkCall_560ee0((int)(0));
                iVar8 = *(int*)((intptr_t)pvVar1 + iVar3 + 0x5ac);
                pvVar1 = LayoutBulkCall_560ee0((int)(0));
                iVar7 = *(int*)((intptr_t)pvVar1 + iVar3 + 0x5a0);
                pvVar1 = LayoutBulkCall_560ee0((int)(1));
                ((CLayoutBulkCall_602450*)(pvVar1))->Call((int)(iVar9), (int)(iVar7), (int)(iVar8));
            }
            iVar3 = iVar3 + 0x1c;
        } while (iVar3 < 0x16c);
        pvVar1 = LayoutBulkCall_560ee0((int)(0));
        ((CLayoutBulkCall_626390*)(pvVar1))->Call();
        pvVar1 = LayoutBulkCall_560ee0((int)(0));
        iVar3 = *(int*)((intptr_t)pvVar1 + 0x480);
        pvVar1 = LayoutBulkCall_560ee0((int)(1));
        unsigned char* dst = (unsigned char*)*(int*)((intptr_t)pvVar1 + 0x480);
        dst[0x20] = *(unsigned char*)(iVar3 + 0x20);
    }
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern float gBranchDraft_8a1ef8;         // 0x8a1ef8
extern float gBranchDraft_9e25e8;         // 0x9e25e8
extern unsigned char gBranchDraft_9e2630; // 0x9e2630
unsigned int BranchBulkCall_446c80();     // 0x446c80
void BranchBulkCall_4493d0(char);         // 0x4493d0

// 0x449450
void Func_449450(char param_1) {
    if (param_1 != g_9e2630) {
        Func_585ee0_449(param_1 == 0);
        g_9e25e8_449 = (float)Func_446c80_449();
        if (param_1 == 0) Func_4493d0(0);
    }
    g_9e2630 = param_1;
}

// 0x4494b0
void Func_4494b0() {
    char b = g_9e2630 == 0;
    if (b != g_9e2630) {
        unsigned char n = !b;
        Func_585ee0_449(n);
        g_9e25e8_449 = (float)Func_446c80_449();
        if (!b) Func_4493d0(0);
    }
    g_9e2630 = b;
}

// ============================================================================
// Drafted functions (25 functions)
// ============================================================================

extern char gCamera_bfc448_d;                   // 0xbfc448
extern int gPathFind_9e7294_d[];                // 0x9e7294
extern int g_bfcd9c_d;                          // 0xbfcd9c
extern unsigned char gClockHours_bfd4c7_d;      // 0xbfd4c7
extern unsigned char gClockMinutes_bfd4c6_d;    // 0xbfd4c6
extern unsigned char gClockDay_bfd4c3_d;        // 0xbfd4c3
extern unsigned char gStreamingInfo_95c8b0_d[]; // 0x95c8b0
extern int g_9e22a0_d;                          // 0x9e22a0
extern unsigned char g_c9d00e_d;                // 0xc9d00e
extern unsigned char g_cdb201_d;                // 0xcdb201
extern float g_bfc52c_d;                        // 0xbfc52c
extern int g_945d98_d[];                        // 0x945d98
extern short g_c9c018_d[];                      // 0xc9c018
extern unsigned short g_c9c6b0_d[];             // 0xc9c6b0
extern int g_9e2660_d;                          // 0x9e2660
extern unsigned char* g_9e262c_d;               // 0x9e262c
extern int g_9e265c_d;                          // 0x9e265c
extern float g_9e2620_d;                        // 0x9e2620
extern unsigned char g_944164_d[];              // 0x944164
extern unsigned char g_944170_d[];              // 0x944170
extern unsigned char g_94417c_d[];              // 0x94417c
extern int g_9e25f0_d;                          // 0x9e25f0
extern int g_9e25c8_d;                          // 0x9e25c8
extern unsigned short g_93fe50_d;               // 0x93fe50
extern unsigned short g_93fe48_d;               // 0x93fe48
extern CVector g_9e2648_d;                      // 0x9e2648
extern char gZonesRaw_c309a0_d[];               // 0xc309a0
extern short gZonesCoords_c309b0_d[];           // 0xc309b0
extern void* gVtbl_CAEAudioEntity_8a3170[];     // 0x8a3170

extern double gConst_8a1dc0_d;     // 0x8a1dc0
extern float gConst_8a2014_d;      // 0x8a2014
extern double gConst_8a1fa8_d;     // 0x8a1fa8
extern double gConst_8a2b68_d;     // 0x8a2b68
extern float gConst_8a3010_d;      // 0x8a3010
extern float gConst_8a2488_d;      // 0x8a2488
extern double gConst_8a3058_d;     // 0x8a3058
extern double gConst_8a3050_d;     // 0x8a3050
extern float gConst_8a1f80_d;      // 0x8a1f80
extern double gConst_8a1dd0_d;     // 0x8a1dd0
extern double gConst_8a1d30_d;     // 0x8a1d30
extern double gConst_8a1f20_d;     // 0x8a1f20
extern double gConst_8a1e08_d;     // 0x8a1e08
extern double gConst_8a23c8_d;     // 0x8a23c8
extern double gConst_8a3060_d;     // 0x8a3060
extern float gConst_8bae28_d;      // 0x8bae28
extern double gConst_8a2310_d;     // 0x8a2310
extern double gConst_8a1d50_d;     // 0x8a1d50
extern float gConst_8a23c0_d;      // 0x8a23c0
extern float gConst_8a1dc8_d;      // 0x8a1dc8
extern float gConst_8a1f30_d;      // 0x8a1f30
extern float gConst_8a30e4_d;      // 0x8a30e4
extern double gConst_8a1d60_d;     // 0x8a1d60
extern double gConst_8a1f50_d;     // 0x8a1f50
extern double gConst_8a2220_d;     // 0x8a2220
extern double gConst_8a22b0_d;     // 0x8a22b0
extern double gConst_8a1f70_d;     // 0x8a1f70
extern double gConst_8a1f40_d;     // 0x8a1f40
extern float gConst_8a2230_d;      // 0x8a2230
extern float gConst_8a30e0_d;      // 0x8a30e0
extern double gConst_8a2458_d;     // 0x8a2458
extern double gConst_8a30d0_d;     // 0x8a30d0
extern float gConst_8a30c8_d;      // 0x8a30c8
extern double gConst_8a1de8_d;     // 0x8a1de8
extern double gConst_8a30c0_d;     // 0x8a30c0
extern float gConst_8a24c8_d;      // 0x8a24c8
extern float gConst_8a30f0_d;      // 0x8a30f0
extern double gConst_8a1ed8_d;     // 0x8a1ed8
extern float gConst_8a1bc4_d;      // 0x8a1bc4
extern double gConst_8a1fb0_d;     // 0x8a1fb0
extern double gConst_8a30e8_d;     // 0x8a30e8
extern float gConst_8a1fa0_d;      // 0x8a1fa0
extern float gConst_8a1d68_d;      // 0x8a1d68
extern double gConst_8a2238_d;     // 0x8a2238
extern double gConst_8a30a8_d;     // 0x8a30a8
extern double gConst_8a1c20_d;     // 0x8a1c20
extern const char gStr_8a30a0_d[]; // 0x8a30a0 "CODEGW1"
extern double gConst_8a3100_d;     // 0x8a3100
extern float gConst_8a30fc_d;      // 0x8a30fc

void Call_57c480_d(void*);                                                   // 0x57c480
void Call_5bc1d0_d(void*, int);                                              // 0x5bc1d0
void Call_57a8b0_d();                                                        // 0x57a8b0
float Call_57a4c0_d(CVector);                                                // 0x57a4c0
void* Call_822ab0_d(int, float);                                             // 0x822ab0
void Call_40f6e0_d();                                                        // 0x40f6e0
void Call_409580_d(void*);                                                   // 0x409580
void Call_407d60_d();                                                        // 0x407d60
void Call_54c670_d(int);                                                     // 0x54c670
void Call_56be00_d(void*, float, int);                                       // 0x56be00
void Call_57a920_d();                                                        // 0x57a920
void Call_572cd0_d(int, float);                                              // 0x572cd0
void Call_53b260_d(unsigned int, unsigned int, unsigned int);                // 0x53b260
void Call_459580_d(int);                                                     // 0x459580
int Call_7771e0_d(unsigned int, int);                                        // 0x7771e0
void __stdcall Call_573df0_d();                                              // 0x573df0 CBranchBulkView::Func_573df0 (never reads ecx: a plain stdcall)
void Call_409870_d(int);                                                     // 0x409870
void Call_44d000_d();                                                        // 0x44d000
void Call_4a0db0_d();                                                        // 0x4a0db0
void Call_57c410_d(void*);                                                   // 0x57c410
void Call_5951b0_d();                                                        // 0x5951b0
void Call_40b0e0_d(void*);                                                   // 0x40b0e0
void Call_578940_d(char);                                                    // 0x578940
void Call_740290_d();                                                        // 0x740290
void Call_5bc2b0_d(void*);                                                   // 0x5bc2b0
void Call_724300_d();                                                        // 0x724300
void Call_422900_d(int);                                                     // 0x422900
int Call_422930_d(int);                                                      // 0x422930
float Call_586140_d(void*, void*);                                           // 0x586140
int Call_853e0c_d();                                                         // 0x853e0c
int Call_853e30_d();                                                         // 0x853e30
int Call_5a09f0_d(int, float, float, float, unsigned int, int, const char*); // 0x5a09f0
int Call_5a09f0_v(int, CVector, int, unsigned int, const char*);             // 0x5a09f0 (the position passed by value)
extern CVector gAttackPos_9e2654;                                            // 0x9e2654: the x, y, z words of g_9e2654_4495, g_9e2658, g_9e265c_d
void Call_5a0f50_d(int, int);                                                // 0x5a0f50
void* Call_639c00_d(int);                                                    // 0x639c00
struct CPathFind_443e60 {
    char Func_451690(float x1, float x2, float y1, float y2); // 0x451690 (ret 0x10)
};
extern CPathFind_443e60 gPaths_443e60;                                                                                 // 0x9e6a90
void Call_408b00_d(int, int);                                                                                          // 0x408b00
char Call_425a60_d(float, float, float, float, float, float, int, float, float, void*, void*, void*, void*, int, int); // 0x425a60
struct CCameraSphere_443e60 {
    char Func_421f00(void* centre, float radius); // 0x421f00 (the camera, 0xbfc448)
};
extern CCameraSphere_443e60 gCamera_443e60;                                       // 0xbfc448
float Call_582a50_d(float, float, float, int, int);                               // 0x582a50
void* Call_600990_d(int);                                                         // 0x600990
float Call_41cc40_d(float, float);                                                // 0x41cc40
int Call_5a0b70_d(int, int, unsigned int, int, const char*);                      // 0x5a0b70
void Call_5a0ea0_d(int, int);                                                     // 0x5a0ea0
void Call_5a0c80_d(int, unsigned int);                                            // 0x5a0c80
void Call_45b650_d(float, float, float, unsigned short, int, int, int, int, int); // 0x45b650
int Call_632290_d(int);                                                           // 0x632290
int Call_42d630_d(int, float, float, float);                                      // 0x42d630
char Func_4317b0_41e(char*, CVector*, int, int);                                  // 0x4317b0
void Call_422980_d(int, int, int, int, int, int);                                 // 0x422980
void* Call_6251d0_d(int);                                                         // 0x6251d0
int Call_434170_d(int, float, float, float, int);                                 // 0x434170
unsigned char* Call_585e90_d(CVector*, char**);                                   // 0x585e90

// local views of the 0x6260e0 / 0x550510 thiscalls: the first returns the object the second is called on
struct CThis_444030_550510_0 {
    void Call(int); // 0x550510
};

// 0x444030
void Func_444030() {
    if (g_c10260 != 0) {
        ((CThis_444030_550510_0*)((CThis_444030_6260e0*)g_c10260)->Call())->Call(1); // one expression: the 1 is pushed before the first call
        Call_57c480_d((void*)g_c10260);
        if (g_c10260 != 0) {
            ((void(__thiscall*)(void*, int))(*(void***)g_c10260)[0])((void*)g_c10260, 1);
        }
        g_c10260 = 0;
        Call_5bc1d0_d((void*)gPlayers, 0);
        *(unsigned int*)(gPlayers + 0x474) &= 0xe7ffffffu;
    }
    g_9146a8 = 2;
}

// 0x4440c0
void Func_4440c0(CVector* pos, float heading) {
    Call_57a8b0_d();
    float f = Call_57a4c0_d(*pos);
    Call_822ab0_d(g_bfcd9c_d, f);
    Call_40f6e0_d();
    Call_409580_d(pos);
    Call_407d60_d();
    Call_54c670_d(1);
    Func_40ff50_445(pos);
    Call_56be00_d(pos, heading, 0x20);
    LoadScene_40fd60(pos);
    Call_57a920_d();
}

// 0x444150
void Func_444150(int minutes) {
    unsigned int hours = gClockHours_bfd4c7_d;
    unsigned int mins = (unsigned int)gClockMinutes_bfd4c6_d + minutes;
    unsigned int day = gClockDay_bfd4c3_d;
    if ((int)mins >= 60) {
        unsigned int addHours = mins / 60;
        mins -= addHours * 60;
        hours += addHours;
    }
    if ((int)hours >= 24) {
        unsigned int addDays = hours / 24;
        hours %= 24;
        do {
            day++;
            if ((int)day > 7) {
                day = 1;
            }
            Call_572cd0_d(0x86, 1.0f);
            addDays--;
        } while (addDays != 0);
    }
    Call_53b260_d(hours, mins, day);
    Call_459580_d(minutes * 1000);
}

// 0x444ac0
void Func_444ac0(char* ped) {
    ((CThis_444ac0_602710*)ped)->Call();
    unsigned int* slot = &gLayoutDraft_9e2458;
    do {
        int info1 = Call_7771e0_d(*slot, 1);
        int model1 = *(int*)(info1 + 0xc);
        int info2 = Call_7771e0_d(*slot, 1);
        int model2 = *(int*)(info2 + 0x10);
        if ((model1 == -1 || gStreamingInfo_95c8b0_d[model1 * 0x14] == 1) &&
            (model2 == -1 || gStreamingInfo_95c8b0_d[model1 * 0x14] == 1)) {
            ((CThis_444ac0_602450*)ped)->Call((int)*slot, (int)slot[3], 1);
        }
        slot += 7;
    } while ((intptr_t)slot < (intptr_t)&gLayoutAddress_9e25c4);
}

// 0x444e10
void Func_444e10(int* ped, float x, float y, float z, float heading) {
    if (gGameLogicState == 2) {
        ((CThis_444e10_518690*)&gCamera_bfc448_d)->Call(0, 0, 0);
        ((CThis_444e10_5172f0*)&gCamera_bfc448_d)->Call(0.5f, 1);
    }
    gGameLogicState = 0;
    *(unsigned short*)(GetPad(0) + 0x10e) &= 0xfeff;
    if (*(float*)&ped[0x150] <= 0.0f) {
        Call_573df0_d();
    }
    int info = ((CThis_444e10_626c50*)ped)->Call();
    unsigned char maxHealth = *(unsigned char*)(info + 0x14f);
    ped[7] |= 0x80;
    ped[0x11b] &= 0xefffffff;
    ped[0x10] &= 0xdfffffff;
    ped[0x1d4] = 0;
    *(float*)&ped[0x150] = (float)maxHealth;
    ped[0x152] = 0;
    *(unsigned char*)(ped[0x120] + 0x40) = 0;
    *(unsigned char*)(ped[0x120] + 0x41) = 0;
    ((CThis_444e10_73b830*)ped)->Call();
    *(unsigned char*)(ped[0x120] + 0x42) = 0;
    ((CThis_444e10_626cd0*)ped)->Call();
    ((CThis_444e10_6271c0*)ped)->Call();
    unsigned char* fire = (unsigned char*)ped[0x1cc];
    if (fire != 0) {
        *fire &= 0xfd;
        ((CThis_444e10_549220*)fire)->Call();
        ped[0x1cc] = 0;
    }
    ((CThis_444e10_4ed880*)ped)->Call();
    ped[0x11b] &= 0xfffffeff;
    if (ped[0x163] != 0) {
        ((CThis_444e10_568cf0*)ped[0x163])->Call(&ped[0x163]);
    }
    ped[0x163] = 0;
    ((CThis_444e10_57b490*)ped)->Call();
    ((CThis_444e10_5fadf0*)ped)->Call();
    ((CThis_444e10_561590*)ped)->Call(0, 1e+04f);
    ped[7] &= 0xfffff7ff;
    ((CThis_444e10_626880*)ped)->Call();
    ((CThis_444e10_629e50*)ped)->Call(0);
    int* dm = (int*)GetPedDecisionMaker(ped[0x166]);
    ped[0x138] = dm[0];
    ped[0x139] = dm[1];
    ped[0x13a] = dm[2];
    ped[0x13b] = dm[3];
    ped[0x13c] = dm[4];
    Func_4256c0();
    ((void(__thiscall*)(int*, float, float, float, int))(*(void***)ped)[0x38 / 4])(
        ped, x + 0.0f, y + 0.0f, z + (float)1.0, 0);
    ped[0x11] = 0;
    ped[0x12] = 0;
    ped[0x13] = 0;
    float rad = (heading * (float)3.1415927410125732) / (float)180.0;
    *(float*)&ped[0x156] = rad;
    *(float*)&ped[0x157] = rad;
    if (ped[5] == 0) {
        *(float*)&ped[4] = rad;
    } else {
        ((CThis_444e10_5b1f00*)ped[5])->Call(rad);
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    ClearSpaceForMissionEntity(&pos, (CEntity*)ped);
    Func_583470(&pos, 4e+03f, true);
    ((CThis_444e10_5fba40*)ped)->Call();
    *((unsigned char*)ped + 0x2f) = 0;
    ped[0x1e3] = 0;
    g_9e22a0_d = 0;
    gCurrArea_4442 = 0;
    g_c9d00e_d = 0;
    Call_409870_d(0);
    ((CThis_444e10_518480*)&gCamera_bfc448_d)->Call();
    ((CThis_444e10_518230*)&gCamera_bfc448_d)->Call();
    Func_568dc0_445();
    Call_44d000_d();
    SetStatValue(0xb0, 0.0f);
    Call_4a0db0_d();
    Call_57c480_d(ped);
    Call_57c410_d(ped);
    Call_5951b0_d();
    Call_40b0e0_d(&pos);
    g_cdb201_d = 0;
    Call_578940_d(0);
    Call_740290_d();
    if (*(int*)(*(int*)(ped[0x120] + 4) + 0x24) == 0) {
        Call_5bc2b0_d(ped);
    } else {
        ((CThis_444e10_5bbec0*)ped)->Call(0, 0, 0x11);
        Call_5bc1d0_d(ped, 0);
    }
    ((CThis_444e10_5146d0*)&gCamera_bfc448_d)->Call(1, x, y, z);
    ((CThis_444e10_513620*)&gCamera_bfc448_d)->Call(1);
    Call_724300_d();
    g_bfc52c_d = 99999.9f;
}

// 0x445170
void Func_445170(CVector pos, float heading, unsigned char flag, char* veh, char arg7) {
    if (gGameLogicState == 2) {
        ((CThis_444e10_518690*)&gCamera_bfc448_d)->Call(0, 0, 0);
        ((CThis_444e10_5172f0*)&gCamera_bfc448_d)->Call(g_8a1e20, 1);
    }
    gGameLogicState = 0;
    *(unsigned short*)(GetPad(0) + 0x10e) &= 0xfeff;
    gSkipHeading_9e235c = heading;
    gGameLogicState = flag ? 4 : 1;
    gSkipPos_9e2374 = pos;
    gSkipTimer_9e2354 = gTimeInMs_445;
    gSkipVehicle_9e2350_4442 = veh;
    if (veh != 0) {
        ((CThis_445170_568e60*)veh)->Call(&gSkipVehicle_9e2350_4442);
    }
    g_9e2305_445 = arg7;
}

// 0x4457c0
void Func_4457c0() {
    unsigned int idx = gPlayerIndex;
    CPlayerInfo* me = (CPlayerInfo*)((char*)&gPlayers + idx * 0x190);
    ClearPrints(false);
    Func_4256c0();
    CVector tmp;
    Func_583470(me->GetPos(&tmp), gConst_8a3010_d, true);
    Func_444150(0x2d0);
    int ped = *(int*)me;
    CVector* p = PosOf_445((char*)ped);
    float headingDeg = *(float*)(ped + 0x558) * gConst_8a2b68_d / gConst_8a1fa8_d;
    CVector pos = *p;
    Func_444e10_445((char*)ped, pos, headingDeg);
    int ped2 = *(int*)me;
    float h = ((CPlaceable*)ped2)->GetHeading();
    CVector* p2 = PosOf_445((char*)ped2);
    Func_4440c0(p2, h);
    g_bfc574 = 0.0f;
    ((CThis_4457c0_5186d0*)&gCamera_bfc448_d)->Call(0, 0, 0, 0, 0);
    ((CThis_444030_550510*)GetPad(0))->Call(0);
    Func_568dc0_445();
    g_9e0c00 = 10;
    g_c9bd1f = 10;
    *(unsigned short*)(GetPad(gPlayerIndex) + 0x10e) = 0;
    ((CThis_444ac0_602710*)ped2)->Call();
    g_9e2307 = 0;
    g_9e2360 = 0;
}

// 0x446850
bool Func_446850(int gang) {
    int group = g_945d98_d[gang * 3];
    int count = g_c9c018_d[group];
    int i = 0;
    if (count > 0) {
        unsigned short* models = &g_c9c6b0_d[group * 0x15];
        do {
            if (gStreamingInfo_95c8b0_d[*models * 0x14] == 1) {
                return true;
            }
            i++;
            models++;
        } while (i < count);
    }
    return false;
}

// 0x4468b0
bool Func_4468b0(int gang, unsigned int* outModel) {
    int group = g_945d98_d[gang * 3];
    int count = (int)g_c9c018_d[group];
    int i = 0;
    if (count > 0) {
        int cur = g_9e2660_d;
        do {
            cur = (cur + 1) % count;
            unsigned int model = g_c9c6b0_d[group * 0x15 + cur];
            *outModel = model;
            if (gStreamingInfo_95c8b0_d[model * 0x14] == 1) {
                g_9e2660_d = cur;
                return true;
            }
            group = g_945d98_d[gang * 3];
            count = (int)g_c9c018_d[group];
            i++;
        } while (i < count);
        g_9e2660_d = cur;
    }
    return false;
}

// 0x4469a0
bool Func_4469a0() {
    Call_422900_d(g_c30934);
    for (int i = 0; i < (int)g_c30934; i++) {
        int zoneIdx = Call_422930_d(i);
        unsigned short zi = *(unsigned short*)gZones[zoneIdx];
        if (zi != 0) {
            unsigned char* info = (unsigned char*)gZoneInfos[zi];
            int rivalSum = info[2] + info[0];
            if (rivalSum > 19) {
                for (int j = 0; j < (int)g_c30934; j++) {
                    short* coords = &gZonesCoords_c309b0_d[j * 16];
                    if (coords[6] != 0) {
                        bool outsideBox =
                            (double)(int)coords[0] > 2500.0 ||
                            (double)(int)coords[3] < 2500.0 ||
                            (double)(int)coords[1] > -1666.0 ||
                            (double)(int)coords[4] < -1666.0;
                        if (outsideBox) {
                            unsigned char* targetInfo = (unsigned char*)gZoneInfos[(unsigned short)coords[6]];
                            if (targetInfo[1] > 15) {
                                float distZones = Call_586140_d(gZonesRaw_c309a0_d + zoneIdx * 0x20, coords - 8);
                                if (distZones < 1e+01f) {
                                    g_9e262c_d = targetInfo;
                                    g_9e2624_446 = (info[2] < info[0]) ? 0 : 2;
                                    g_9e2628_4495 = (char*)(coords - 8);
                                    g_9e2654_4495 = (float)((int)coords[3] + (int)coords[0]) * (float)0.5;
                                    g_9e2658 = (float)((int)coords[4] + (int)coords[1]) * (float)0.5;
                                    g_9e265c_d = 1e+01f;
                                    CVector tmp;
                                    CVector* p = FindPlayerCoors_4495(&tmp, -1);
                                    float dx = g_9e2654_4495 - p->x;
                                    float dy = g_9e2658 - p->y;
                                    float d = (float)sqrt(dx * dx + dy * dy);
                                    if (d > (float)60.0) {
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

// 0x446c80
unsigned int Func_446c80() {
    int r = Call_853e0c_d();
    float f = (float)(r / gConst_8a1f20_d);
    f = (float)(f * gConst_8a1e08_d + gConst_8a23c8_d);
    double v = f * gConst_8a3060_d;
    return (unsigned int)v;
}

extern char gPedGroups_c96780[8][0x2d4]; // 0xc96780

// 0x446f50
void Func_446f50() {
    int flag = 0;
    char* ped = FindPlayerPed_445(-1);
    // the ped's group record (ped->m_playerData->group index) gives the out-param ped
    ((CThis_446f50_616ae0*)gPedGroups_c96780[*(int*)(*(char**)(ped + 0x480) + 0x38)])->Call(&flag);
    if (flag != 0) {
        if (_stricmp(g_9e2628_4495, "CHC") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd0, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "LFL") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd1, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "EBE") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd2, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "ELS") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd3, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "JEF") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd4, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "GLN") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd5, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "IWD") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd6, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "GAN") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd7, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "LMEX") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd8, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "LIND") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xd9, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "PLS") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xda, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495, "SUN") == 0) {
            ((CThis_446f50_60bd00*)flag)->Call(0xdb, 0, 1.0f, 0, 0, 0);
        }
    }
}

// 0x447220
void Func_447220() {
    if (Func_4469a0()) {
        g_9e2620_d = g_9e263c;
        SetHelpMessage(gText.Get("GW_ATK"), 1, 0, 1);
        g_9e25ec = 1;
        CVector tmp;
        CVector* p = FindPlayerCoors_4495(&tmp, -1);
        CVector d; // 12 bytes in the original frame (z unused)
        d.x = p->x - g_9e2654_4495;
        d.y = p->y - g_9e2658;
        float dist = d.x * d.x + d.y * d.y;
        dist = (float)sqrt(dist);
        g_9e25e4_4495 = (int)(dist * gConst_8a1c20_d + gConst_8a30a8_d);
        unsigned int color =
            (((unsigned int)g_944164_d[g_9e2624_446] << 24) |
             ((unsigned int)g_944170_d[g_9e2624_446] << 16) |
             ((unsigned int)g_94417c_d[g_9e2624_446] << 8) |
             0xffu);
        g_9e2638_4495 = Call_5a09f0_v(4, gAttackPos_9e2654, 2, color, gStr_8a30a0_d);
        int sprite;
        switch (g_9e2624_446) {
            case 0: sprite = 0x3b; break;
            case 2:
            case 4: sprite = 0x3c; break;
            case 3: sprite = 0x3a; break;
            default: sprite = 0x13; break;
        }
        Call_5a0f50_d(g_9e2638_4495, sprite);
        g_9e2632_4495 = 0;
        g_9e262c_d[0xf] = (g_9e262c_d[0xf] & 0xdf) | 0x40;
        g_9e262c_d[0xb] = 0xff;
        g_9e262c_d[0xc] = 0;
        g_9e262c_d[0xd] = 0;
        g_9e262c_d[0xe] = 0xa0;
        return;
    }
    int t = (int)Func_446c80();
    g_9e25e8_449 = (float)t;
    if (t < 0) {
        g_9e25e8_449 += gBranchDraft_8a1ef8;
    }
}

// 0x4473c0
void Func_4473c0() {
    CPool_448* pool = gPedPool;
    int i = pool->size;
    while (i != 0) {
        i--;
        if (!(pool->flags[i] & 0x80)) {
            char* ped = pool->objects + i * 0x7c4;
            if (ped && !((CThis_4473c0_5fb9a0*)ped)->Call()) {
                int pedType = *(int*)(ped + 0x598);
                if (pedType == 4 || pedType == 5) {
                    int task = ((CThis_4473c0_6ad8f0*)(*(char**)(ped + 0x47c) + 4))->Call(0x390);
                    if (task != 0) {
                        *(int*)(task + 0xc) = 7;
                    }
                }
            }
        }
    }
}

// 0x447440
void Func_447440(int mode) {
    CPool_448* pool = gPedPool;
    int i = pool->size;
    while (i != 0) {
        i--;
        if (!(pool->flags[i] & 0x80)) {
            char* ped = pool->objects + i * 0x7c4;
            if (ped && !((CThis_4473c0_5fb9a0*)ped)->Call()) {
                int pedType = *(int*)(ped + 0x598);
                if (pedType < 7 || pedType > 0x10 || pedType == 8) {
                    continue;
                }
                if (mode == 0) {
                    char* player = FindPlayerPed_445(-1);
                    void* mem = Call_639c00_d(0x38);
                    void* task = mem ? ((CThis_447440_640c70*)mem)->Call(player, -1, 0, 0, 0, 2) : 0;
                    CEventScriptCommand ev(3, (CTask*)task, false);
                    ((CEventGroup*)(*(char**)(ped + 0x47c) + 0x68))->Add(&ev, 0);
                } else if (mode == 1) {
                    if ((*(unsigned int*)(ped + 0x46c) & 0x100) != 0) {
                        char* veh = *(char**)(ped + 0x58c);
                        if (((CThis_447440_70bcd0*)veh)->Call(ped)) {
                            void* mem = Call_639c00_d(0x24);
                            void* task = mem ? ((CThis_447440_660310*)mem)->Call(veh, 0, gConst_8a1f80_d) : 0;
                            CEventScriptCommand ev(3, (CTask*)task, false);
                            ((CEventGroup*)(*(char**)(ped + 0x47c) + 0x68))->Add(&ev, 0);
                            continue;
                        }
                        if ((*(unsigned int*)(ped + 0x46c) & 0x100) != 0) {
                            void* mem = Call_639c00_d(0x60);
                            void* task = mem ? ((CThis_447440_65fb50*)mem)->Call(veh, 0, 0) : 0;
                            CEventScriptCommand ev(3, (CTask*)task, false);
                            ((CEventGroup*)(*(char**)(ped + 0x47c) + 0x68))->Add(&ev, 0);
                            continue;
                        }
                    }
                    void* mem = Call_639c00_d(0x38);
                    void* task = 0;
                    if (mem) {
                        task = ((CThis_447440_699640*)mem)->Call(4, RandomRange(0, 8), 5000, 1, gConst_8bae28_d);
                    }
                    CEventScriptCommand ev(3, (CTask*)task, false);
                    ((CEventGroup*)(*(char**)(ped + 0x47c) + 0x68))->Add(&ev, 0);
                }
            }
        }
    }
}

// 0x4476d0
bool Func_4476d0(int difficulty, int wave) {
    CVector playerPos;
    FindPlayerCoors_4495(&playerPos, -1);
    char* playerPed = FindPlayerPed_445(-1);
    if (gCurrArea_4442 != 0 || playerPos.z > (float)950.0) {
        return false;
    }
    float margin = (float)20.0;
    if (!gPaths_443e60.Func_451690(playerPos.x - margin, playerPos.x + margin, playerPos.y - margin, playerPos.y + margin)) {
        return false;
    }
    int gang1 = g_9e2624_446;
    if (!Func_446850(gang1)) {
        Call_408b00_d(g_c9c6b0_d[g_945d98_d[gang1 * 3] * 0x15], 8);
        gang1 = g_9e2624_446;
    }
    int gang2 = g_9e25f0_d;
    if (gang1 != gang2 && !Func_446850(gang2)) {
        Call_408b00_d(g_c9c6b0_d[g_945d98_d[gang2 * 3] * 0x15], 8);
    }
    int weap1 = 0, weap2 = 0;
    int model1 = 0, model2 = 0;
    switch (difficulty) {
        case 0:
            weap1 = 5;
            weap2 = 0x16;
            model1 = 0x150;
            model2 = 0x15a;
            break;
        case 1:
            weap1 = 0x16;
            weap2 = 0x1c;
            model1 = 0x15a;
            model2 = 0x160;
            break;
        case 2:
            weap1 = 0x1c;
            weap2 = 0x1d;
            model1 = 0x160;
            model2 = 0x161;
            break;
        case 3:
            weap1 = 0x1d;
            weap2 = 0x1e;
            model1 = 0x161;
            model2 = 0x163;
            break;
        case 4:
            weap1 = 0x1e;
            weap2 = 0x1e;
            model1 = 0x163;
            model2 = 0x163;
            break;
        case 5:
            weap1 = 0x18;
            weap2 = 0x1e;
            model1 = 0x15c;
            model2 = 0x163;
            break;
    }
    if (g_9e2631 != 0) {
        if (difficulty == 0) {
            model1 = model2 = 0x150;
            weap1 = weap2 = 5;
        } else if (difficulty == 1) {
            model1 = model2 = 0x15a;
            weap1 = weap2 = 0x16;
        } else {
            model1 = model2 = 0x174;
            weap1 = weap2 = 0x20;
        }
    }
    if (gStreamingInfo_95c8b0_d[model1 * 0x14] != 1 || gStreamingInfo_95c8b0_d[model2 * 0x14] != 1) {
        Call_408b00_d(model1, 0);
        Call_408b00_d(model2, 0);
        return false;
    }
    if (!Func_446850(g_9e2624_446) || !Func_446850(g_9e25f0_d)) {
        return false;
    }

    bool spawnedAny = false;
    CVector prevSpawn = {999999.9f, 999999.9f, 999999.9f};
    int curGang = g_9e2624_446;

    for (int side = 0; side < 2; side++) {
        bool foundNode = false;
        curGang = (side == 0) ? g_9e2624_446 : g_9e25f0_d;
        CVector spawnPos = {0.0f, 0.0f, 0.0f};
        for (int tries = 0; tries < 20; tries++) {
            unsigned short nodeA[2] = {0xffff, 0};
            unsigned short nodeB[2] = {0xffff, 0};
            int tmpNode = 0;
            CVector cand;
            if (Call_425a60_d(playerPos.x, playerPos.y, playerPos.z, 1.0f, 0, -1.0f, 1,
                              5e+01f, 5e+01f, &cand, nodeA, nodeB, &tmpNode, 0, 1)) {
                if (!gCamera_443e60.Func_421f00(&cand, 7.0f)) {
                    spawnPos = cand;
                    foundNode = true;
                    float dx = prevSpawn.x - cand.x;
                    float dy = prevSpawn.y - cand.y;
                    float dz = prevSpawn.z - cand.z;
                    if ((float)sqrt(dx * dx + dy * dy + dz * dz) > (float)15.0) {
                        break;
                    }
                } else if (!foundNode) {
                    spawnPos = cand;
                    foundNode = true;
                }
            }
        }
        if (foundNode) {
            prevSpawn = spawnPos;
            CVector perp = {playerPos.y - spawnPos.y, spawnPos.x - playerPos.x, 0.0f};
            ((CThis_4476d0_5b3380*)&perp)->Call();
            float step = (float)1.2000000476837158;
            perp.x *= step;
            perp.y *= step;
            perp.z *= step;
            int count = Call_853e30_d();
            if (g_9e2631 != 0) count = 2;
            if (difficulty == 5) count = 10;
            if (count > 0) {
                int offset = (count / 2) * -2;
                for (int k = 0; k < count; k++, offset += 2) {
                    CVector pos;
                    pos.x = (float)offset * perp.x + spawnPos.x +
                            (((float)Call_853e0c_d() / (float)32767.0) * (float)3.0 - (float)1.5);
                    pos.y = (float)offset * perp.y + spawnPos.y +
                            (((float)Call_853e0c_d() / (float)32767.0) * (float)3.0 - (float)1.5);
                    pos.z = (float)offset * perp.z + spawnPos.z;
                    unsigned int pedModel = 0;
                    if (Func_4468b0(curGang, &pedModel)) {
                        pos.z = Call_582a50_d(pos.x, pos.y, pos.z + (float)2.0, 0, 0) + (float)1.2999999523162842;
                        void* mem = Call_600990_d(0x79c);
                        char* newPed = mem ? (char*)((CThis_4476d0_5f9b50*)mem)->Call(g_9e2624_446 + 7, pedModel) : 0;
                        ((CThis_4476d0_4259e0*)newPed)->Call(&pos);
                        ((CThis_4476d0_600a80*)newPed)->Call(2);
                        Call_57c410_d(newPed);
                        void* taskMem = Call_639c00_d(0x38);
                        void* task = taskMem ? ((CThis_447440_640c70*)taskMem)->Call(playerPed, -1, 0, 0, 0, 2) : 0;
                        char evBuf[24];
                        ((CThis_447440_4b82d0*)evBuf)->Call(3, task, 0);
                        ((CThis_447440_4b2b30*)(*(char**)(newPed + 0x47c) + 0x68))->Call(evBuf, 0);
                        int chosenWeap = (Call_41cc40_d(-0.3f, 1.3f) <= g_9e2620_d) ? weap2 : weap1;
                        ((CThis_444ac0_602450*)newPed)->Call(chosenWeap, 5000, 0);
                        ((CThis_4476d0_602660*)newPed)->Call(chosenWeap);
                        *(unsigned int*)(newPed + 0x474) |= 0x3000u;
                        *(unsigned char*)(newPed + 0x71a) = (unsigned char)(int)(g_9e2620_d * (float)25.0 + (float)70.0);
                        *(float*)(newPed + 0x544) = 1.2e+02f;
                        *(float*)(newPed + 0x540) = 1.2e+02f;
                        int poolIdx = (int)(newPed - gPedPool->objects) / 0x7c4;
                        unsigned int color =
                            (((unsigned int)g_944164_d[curGang] << 24) |
                             ((unsigned int)g_944170_d[curGang] << 16) |
                             ((unsigned int)g_94417c_d[curGang] << 8) |
                             0xffu);
                        int blip = Call_5a0b70_d(2, (int)gPedPool->flags[poolIdx] + (poolIdx << 8), color, 2, "CODEGW2");
                        Call_5a0ea0_d(blip, 2);
                        Call_5a0c80_d(blip, color);
                        spawnedAny = true;
                        ((CThis_447440_4b8320*)evBuf)->Call();
                    }
                }
            }
            CVector pickupPos = spawnPos;
            pickupPos.x += ((float)Call_853e0c_d() / (float)32767.0) * (float)4.0 - (float)2.0;
            pickupPos.y += ((float)Call_853e0c_d() / (float)32767.0) * (float)4.0 - (float)2.0;
            pickupPos.z = Call_582a50_d(pickupPos.x, pickupPos.y, pickupPos.z + (float)1.0, 0, 0) + (float)0.75;
            if ((wave == 0 || wave == 1) && side == 0) {
                unsigned short pickupModel = (wave == 0) ? g_93fe50_d : g_93fe48_d;
                Call_45b650_d(pickupPos.x, pickupPos.y, pickupPos.z, pickupModel, 5, 0, 0, 0, 0);
            } else if (wave == 2) {
                unsigned short pickupModel = (side == 0) ? g_93fe50_d : g_93fe48_d;
                Call_45b650_d(pickupPos.x, pickupPos.y, pickupPos.z, pickupModel, 5, 0, 0, 0, 0);
            }
        }
    }

    if (spawnedAny) {
        if (g_9e2631 == 0 && g_9e25c8_d == 0) {
            int carModel = Call_632290_d(g_9e2624_446);
            if (carModel >= 0 && gStreamingInfo_95c8b0_d[carModel * 0x14] == 1) {
                CVector p;
                FindPlayerCoors_4495(&p, -1);
                g_9e25c8_d = Call_42d630_d(carModel, p.x, p.y, p.z);
                if (g_9e25c8_d != 0) {
                    ((CThis_445170_568e60*)g_9e25c8_d)->Call(&g_9e25c8_d);
                    CVector p2;
                    // sic: the original pushes only these two of the four arguments (the callee reads the other two off the caller's stack)
                    Func_4317b0_41e((char*)(intptr_t)g_9e25c8_d, FindPlayerCoors_4495(&p2, -1), 0, 0);
                    *(unsigned char*)(g_9e25c8_d + 0x42d) |= 8;
                    *(unsigned char*)(g_9e25c8_d + 0x3ba) = 0x3d;
                    *(unsigned char*)(g_9e25c8_d + 0x3d0) = 10;
                    *(char**)(g_9e25c8_d + 0x41c) = FindPlayerPed_445(-1);
                    *(unsigned char*)(g_9e25c8_d + 0x3b9) = 2;
                    *(unsigned char*)(g_9e25c8_d + 0x36) = (*(unsigned char*)(g_9e25c8_d + 0x36) & 7) | 0x18;
                    *(unsigned char*)(g_9e25c8_d + 0x42c) |= 0x40;
                    *(unsigned char*)(g_9e25c8_d + 0x3dd) = 0x1e;
                    Call_422980_d(g_9e25c8_d, g_9e2624_446 + 0xe, 1, 0, 0, 1);
                    if (*(int*)(g_9e25c8_d + 0x460) != 0) {
                        ((CThis_4476d0_61ce70*)*(int*)(g_9e25c8_d + 0x460))->Call(-1);
                    }
                    for (int seat = 0; seat < 8; seat++) {
                        char* pass = *(char**)(g_9e25c8_d + 0x464 + seat * 4);
                        if (pass != 0) {
                            ((CThis_4476d0_604eb0*)pass)->Call(0x1c, 0x5dc);
                            ((CThis_4476d0_602660*)pass)->Call(0x1c);
                            void* taskMem = Call_639c00_d(0x44);
                            void* task = taskMem ? ((CThis_4476d0_641740*)taskMem)->Call(FindPlayerPed_445(-1), 0, 1e+02f, 0x32, 8, (unsigned int)(~seat & 1)) : 0;
                            char evBuf[24];
                            ((CThis_447440_4b82d0*)evBuf)->Call(3, task, 0);
                            ((CThis_447440_4b2b30*)(*(char**)(pass + 0x47c) + 0x68))->Call(evBuf, 0);
                            ((CThis_447440_4b8320*)evBuf)->Call();
                        }
                    }
                    char* driver = *(char**)(g_9e25c8_d + 0x460);
                    int poolIdx = (int)(driver - gPedPool->objects) / 0x7c4;
                    unsigned int color =
                        (((unsigned int)g_944164_d[curGang] << 24) |
                         ((unsigned int)g_944170_d[curGang] << 16) |
                         ((unsigned int)g_94417c_d[curGang] << 8) |
                         0xffu);
                    int blip = Call_5a0b70_d(2, (int)gPedPool->flags[poolIdx] + (poolIdx << 8), color, 2, "CODEGW3");
                    Call_5a0ea0_d(blip, 3);
                    Call_5a0c80_d(blip, color);
                    *(unsigned int*)(driver + 0x474) |= 0x2000u;
                }
            }
        }
        return true;
    }
    return false;
}

// 0x448290
bool Func_448290() {
    int gang = g_9e2624_446;
    if (!Func_446850(gang)) {
        Call_408b00_d(g_c9c6b0_d[g_945d98_d[gang * 3] * 0x15], 8);
        return false;
    }
    if (!gPaths_443e60.Func_451690(g_9e2654_4495, g_9e2654_4495, g_9e2658, g_9e2658)) {
        return false;
    }
    unsigned int nodeAddr = 0;
    unsigned int* res = ((CThis_448290_453020*)gPathFind_9e7294_d)->Call(&nodeAddr, g_9e2654_4495, g_9e2658, g_9e265c_d, 0, 4e+02f, 0, 0, 0, 0, 1);
    unsigned int packed = *res;
    if ((short)packed == -1) {
        return false;
    }
    int nodePtr = gPathFind_9e7294_d[packed & 0xffff] + (int)(packed >> 16) * 0x1c;
    float scale = (float)0.125;
    CVector nodePos;
    nodePos.x = (float)(int)*(short*)(nodePtr + 8) * scale;
    nodePos.y = (float)(int)*(short*)(nodePtr + 10) * scale;
    nodePos.z = (float)(int)*(short*)(nodePtr + 12) * scale;

    CVector playerPos;
    FindPlayerCoors_4495(&playerPos, -1);
    float dx = nodePos.x - playerPos.x;
    float dy = nodePos.y - playerPos.y;
    if ((float)sqrt(dx * dx + dy * dy) <= 4e+01f) {
        return false;
    }

    int count = Call_853e30_d();
    for (int i = 0; i < count; i++) {
        unsigned int pedModel = 0;
        if (Func_4468b0(g_9e2624_446, &pedModel)) {
            float angle = ((float)i * (float)6.2831854820251465) / (float)count;
            float rx = ((float)Call_853e0c_d() / (float)32767.0) * (float)3.0 + (float)2.0;
            float ry = ((float)Call_853e0c_d() / (float)32767.0) * (float)3.0 + (float)2.0;
            CVector pos;
            pos.x = rx * (float)sin((double)angle) + nodePos.x;
            pos.y = ry * (float)cos((double)angle) + nodePos.y;
            pos.z = Call_582a50_d(pos.x, pos.y, nodePos.z + (float)2.0, 0, 0) + (float)1.0;
            void* mem = Call_600990_d(0x79c);
            char* newPed = mem ? (char*)((CThis_4476d0_5f9b50*)mem)->Call(g_9e2624_446 + 7, pedModel) : 0;
            ((CThis_4476d0_4259e0*)newPed)->Call(&pos);
            *(float*)(newPed + 0x55c) = angle;
            *(float*)(newPed + 0x558) = angle;
            if (*(int*)(newPed + 0x14) == 0) {
                *(float*)(newPed + 0x10) = angle;
            } else {
                ((CThis_444e10_5b1f00*)*(int*)(newPed + 0x14))->Call(angle);
            }
            ((CThis_4476d0_600a80*)newPed)->Call(2);
            Call_57c410_d(newPed);
            void* taskMem = Call_639c00_d(0x38);
            void* task = taskMem ? ((CThis_447440_640c70*)taskMem)->Call(FindPlayerPed_445(-1), -1, 0, 0, 0, 2) : 0;
            char evBuf[24];
            ((CThis_447440_4b82d0*)evBuf)->Call(3, task, 0);
            ((CThis_447440_4b2b30*)(*(char**)(newPed + 0x47c) + 0x68))->Call(evBuf, 0);
            *(unsigned char*)(newPed + 0x71a) = (unsigned char)(int)((float)90.0 - g_9e2620_d * (float)60.0);
            void* dm = Call_6251d0_d(0);
            ((CThis_448290_625800*)(newPed + 0x4e0))->Call(4, dm);
            int weap = 0x16;
            switch (i & 3) {
                case 0: weap = 0x16; break;
                case 1: weap = 0x1c; break;
                case 2: weap = 0x19; break;
                case 3: weap = 0x1d; break;
            }
            ((CThis_4476d0_604eb0*)newPed)->Call(weap, 5000);
            ((CThis_4476d0_602660*)newPed)->Call(weap);
            *(unsigned int*)(newPed + 0x474) |= 0x3000u;
            int poolIdx = (int)(newPed - gPedPool->objects) / 0x7c4;
            unsigned int color =
                (((unsigned int)g_944164_d[g_9e2624_446] << 24) |
                 ((unsigned int)g_944170_d[g_9e2624_446] << 16) |
                 ((unsigned int)g_94417c_d[g_9e2624_446] << 8) |
                 0xffu);
            int blip = Call_5a0b70_d(2, (int)gPedPool->flags[poolIdx] + (poolIdx << 8), color, 2, "CODEGW3");
            Call_5a0ea0_d(blip, 2);
            Call_5a0c80_d(blip, color);
            ((CThis_447440_4b8320*)evBuf)->Call();
        }
    }

    for (int k = 1; k <= 3; k++) {
        unsigned int carNode = 0;
        ((CThis_448290_4533f0*)gPathFind_9e7294_d)->Call(&carNode, g_9e2654_4495, g_9e2658, g_9e265c_d, 0, 1e+02f, 0, 0, k, 0, 1, 0);
        int cNodePtr = gPathFind_9e7294_d[carNode & 0xffff] + (int)(carNode >> 16) * 0x1c;
        CVector cPos;
        cPos.x = (float)(int)*(short*)(cNodePtr + 8) * scale;
        cPos.y = (float)(int)*(short*)(cNodePtr + 10) * scale;
        cPos.z = (float)(int)*(short*)(cNodePtr + 12) * scale;
        CVector p;
        FindPlayerCoors_4495(&p, -1);
        float cdx = p.x - cPos.x;
        float cdy = p.y - cPos.y;
        if ((float)sqrt(cdx * cdx + cdy * cdy) > (float)25.0) {
            int carModel = Call_632290_d(g_9e2624_446);
            if (carModel >= 0 && gStreamingInfo_95c8b0_d[carModel * 0x14] == 1) {
                CVector dir = {cPos.y - nodePos.y, nodePos.x - cPos.x, 0.0f};
                ((CThis_4476d0_5b3380*)&dir)->Call();
                int veh = Call_434170_d(carModel, cPos.x, cPos.y, cPos.z, 0);
                float* mat = *(float**)(veh + 0x14);
                mat[4] = dir.x;
                mat[5] = dir.y;
                mat[6] = dir.z;
                mat[0] = dir.y;
                mat[1] = -dir.x;
                mat[2] = 0.0f;
                ((CThis_448290_6ddb50*)veh)->Call();
                *(unsigned char*)(veh + 0x428) &= 0xf7;
                ((CThis_448290_70ffe0*)veh)->Call(2);
                *(unsigned char*)(veh + 0x42d) |= 8;
            }
        }
    }

    CVector pickupPos = nodePos;
    pickupPos.x += ((float)Call_853e0c_d() / (float)32767.0) * (float)4.0 - (float)2.0;
    pickupPos.y += ((float)Call_853e0c_d() / (float)32767.0) * (float)4.0 - (float)2.0;
    pickupPos.z = Call_582a50_d(pickupPos.x, pickupPos.y, pickupPos.z + (float)1.0, 0, 0) + (float)0.75;
    unsigned short pickupModel = (Call_853e0c_d() & 1) ? g_93fe50_d : g_93fe48_d;
    Call_45b650_d(pickupPos.x, pickupPos.y, pickupPos.z, pickupModel, 5, 0, 0, 0, 0);
    return true;
}

// 0x448a30
bool Func_448a30() {
    CPool_448* pool = gPedPool;
    int i = pool->size;
    int alive = 0;
    int nearCount = 0;
    while (i != 0) {
        i--;
        if (!(pool->flags[i] & 0x80)) {
            char* ped = pool->objects + i * 0x7c4;
            if (ped && (*(unsigned int*)(ped + 0x474) & 0x1000)) {
                int state = *(int*)(ped + 0x530);
                if (state == 0x37 || state == 0x36) {
                    *(unsigned int*)(ped + 0x474) &= 0xffffefffu;
                    ((CThis_4476d0_600a80*)ped)->Call(1);
                } else {
                    alive++;
                    CVector* pPos = PosOf_445(ped);
                    CVector playerPos;
                    CVector* pp = FindPlayerCoors_4495(&playerPos, -1);
                    float dist, dx, dy;
                    dx = pPos->x - pp->x;
                    dy = pPos->y - pp->y;
                    dist = dx * dx + dy * dy;
                    dist = (float)sqrt(dist);
                    if (dist < 45.0f) {
                        nearCount++;
                    }
                }
            }
        }
    }
    return !(alive > 1 || nearCount != 0);
}

// 0x448d70
bool Func_448d70(float factor) {
    bool wasOurs;
    if (g_9e262c_d[1] != 0)
        wasOurs = (int)g_9e262c_d[1] >= (int)g_9e262c_d[2] + (int)g_9e262c_d[0];
    else
        wasOurs = false;
    int remaining = 0;
    for (int i = 0; i < 10; i++) {
        if (i != 1) {
            int prev = g_9e262c_d[i];
            g_9e262c_d[i] = (unsigned char)((1.0f - factor) * prev);
            if (g_9e262c_d[i] < 4)
                g_9e262c_d[i] = 0;
            g_9e262c_d[1] += prev - g_9e262c_d[i];
            remaining += g_9e262c_d[i];
        }
    }
    if (!wasOurs && g_9e262c_d[1] != 0 && (int)g_9e262c_d[1] >= (int)g_9e262c_d[2] + (int)g_9e262c_d[0])
        Call_572cd0_d(0xea, 1.0f);
    return remaining == 0;
}

// 0x448e50
void Func_448e50(int amount) {
    unsigned char cur = g_9e262c_d[1];
    int c = cur;
    bool wasOurs = cur != 0 && c >= (int)g_9e262c_d[2] + (int)g_9e262c_d[0];
    if (cur < 0x37) {
        c += amount;
        if (c >= 0x37)
            c = 0x37;
        g_9e262c_d[1] = (unsigned char)c;
    }
    if (!wasOurs) {
        int now = g_9e262c_d[1];
        if (now != 0 && now >= (int)g_9e262c_d[2] + (int)g_9e262c_d[0])
            Call_572cd0_d(0xea, 1.0f);
    }
}

// 0x448ed0
void Func_448ed0(int gang, char amount) {
    unsigned char* z = g_9e262c_d;
    int ours = z[1];
    bool wasOurs = ours != 0 && ours >= z[2] + z[0];
    if (z[0] + (z[2] + ours) != 0) {
        g_9e262c_d[gang] += amount;
        g_9e262c_d[1] = g_9e262c_d[1]; // sic: self-assign in the original
        if (wasOurs) {
            int n = g_9e262c_d[1];
            if (n == 0 || n < g_9e262c_d[2] + g_9e262c_d[0])
                Call_572cd0_d(0xeb, 1.0f);
        }
    }
}

// 0x448f50
void Func_448f50() {
    CVector tmp;
    CVector* p = FindPlayerCoors_4495(&tmp, -1);
    g_9e2648_d = *p;
    unsigned char* info = Call_585e90_d(&g_9e2648_d, &g_9e2628_4495);
    g_9e2620_d = g_9e263c;
    g_9e262c_d = info;
    if (!IsZoneInfoListed((char*)info)) {
        g_9e25fc = 0.0f;
        return;
    }
    int totalRival = 0;
    unsigned int best1 = 0;
    unsigned int best2 = 0;
    for (int i = 0; i < 10; i++) {
        if (i != 1) {
            unsigned int val = info[i];
            totalRival += (int)val;
            if (val > best1) {
                g_9e25f0_d = g_9e2624_446;
                best2 = best1;
                best1 = val;
                g_9e2624_446 = i;
            } else if (val > best2) {
                best2 = val;
                g_9e25f0_d = i;
            }
        }
    }
    g_9e25fc = 0.0f;
    if (totalRival > 0 && (g_9e2624_446 == 0 || g_9e2624_446 == 2) && g_9e25ec == 0) {
        GangMessage_4495("GW_PROV", "GW_PROV");
        g_9e2600_4495 = gTimeInMs_445;
        g_9e2604 = 1;
        Func_4473c0();
        g_9e25f8_4495 = (totalRival / 15 < 3) ? (totalRival / 15) : 2;
        if (GetStatValue(0xb5) < gConst_8a1d68_d) {
            if (g_9e263c < (float)gConst_8a2238_d) {
                g_9e25f8_4495 = 0;
            } else if (g_9e263c >= g_8a1e20) {
                g_9e25f8_4495 = 5;
            }
        }
        if (g_9e2631 != 0) {
            g_9e25f8_4495 = 0;
        }
        if (best2 / 3 < best1) {
            g_9e25f0_d = g_9e2624_446;
        }
        Func_447440(0);
        info[0xf] = (info[0xf] & 0xdf) | 0x40;
        info[0xb] = 0xff;
        info[0xc] = 0;
        info[0xd] = 0;
        info[0xe] = 0xa0;
        g_9e25c8_d = 0;
    }
}

// 0x449300
void Func_449300() {
    ReleaseMissionPeds_448b40(1, 0);
    Func_448d10();
    Func_446f50();
    g_9e2604 = 0;
    GangMessage_4495("GW_YRS", "GW_YRS");
    g_9e25fc = 0.0f;
    Func_447440(1);
    Call_572cd0_d(0x44, 45.0f);
    Func_585ee0_449(0);
    float nextTime = g_9e25e8_449 - (float)240000.0;
    if (nextTime <= (float)30000.0) {
        nextTime = 3e+04f;
    }
    g_9e25e8_449 = nextTime;
}

// 0x449ee0
void CUnk_449ee0::Func_449ee0() {
    vftable = gVtbl_CAEAudioEntity_8a3170;
    ((CThis_449ee0_4fb500*)this)->Call();
}

// 0x449f30
void CUnk_449f30::Func_449f30() {
    vftable = gVtbl_CAEAudioEntity_8a3170;
    ((CThis_449ee0_4fb500*)this)->Call();
}
