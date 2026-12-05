#include "Common.h"
#include "PlayerPed.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "DraftArg.h"
#include "EntryExit.h"
#include "PlayerInfo.h"
#include "Vehicle.h"
#include "TaskManager.h"
#include "Text.h"
#include "EventGroup.h"
#include "Pad.h"
#include "Weapon.h"
#include "HandlingMgr.h"
#include "Garage.h"
#include "AEAudioEntity.h"
#include "Camera.h"
#include "AudioZones.h"
#include "AudioEngine.h"
#include "PedIntelligence.h"
#include "events/EventClasses.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "HashSlotAccessors.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Automobile.h"
#include "Bike.h"
#include "CivilianPed.h"
#include <new>
#include "Fire.h"
#include "Wanted.h"
#include "Clothes.h"
#include "Matrix.h"
#include "StaticObjects.h"
#include "Timer.h"
#include "Zone.h"
#include "PedGroup.h"
#include "PathFind.h"
#include "ZoneInfo.h"
#include "PopCycleGroups.h"
#include "DataGlobalsC.h"
#include "RwCamera.h"
#include "Pools.h"

// Unit 0x443e60-0x44a000 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): game-logic
// state (0x4441f0) and more.
float* FindPlayerCoors_560ce0(float* out, int player);           // 0x560ce0
extern int g_9e25ec;        // 0x9e25ec
extern float g_9e25fc;      // 0x9e25fc
extern int g_9e2604;        // 0x9e2604
extern char g_9e2640;       // 0x9e2640
extern char g_9e2306;       // 0x9e2306
extern int g_9e230c;        // 0x9e230c
extern int gGameLogicState; // 0x9e2358
extern char g_9e2364;       // 0x9e2364

// 0x443e60
void InitAtStartOfGame() {
    g_9e2364 = 1;
    gGameLogicState = 0;
    g_9e230c = 0;
    g_9e2307 = 0;
    g_9e2360 = 0;
    g_9e2368 = 0;
    g_9e236c = 0;
    g_9e2306 = 0;
}

__declspec(noinline) int CGameLogic_IsCoopGameGoingOn(); // the original calls it (not inlined)
// 0x444000
int CGameLogic_IsCoopGameGoingOn() {
    if (gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        return 1;
    }
    return 0;
}

extern int gGameLogicState;  // 0x9e2358
// leaves the game-logic state (2: restores the camera with a fade-in) unless keep and state 4
// 0x4441f0
void ResetGameLogicState(char keep) {
    if (keep && gGameLogicState == 4)
        return;
    if (gGameLogicState == 2) {
        gCamera.RestoreWithJumpCut(0, 0, 0);
        gCamera.Fade(g_8a1e20, 1);
    }
    gGameLogicState = 0;
    *(unsigned short*)((char*)CPad::GetPad(0) + 0x10e) &= 0xfeff;
}

extern char g_bfc499_4442;                             // 0xbfc499
extern CEntity* gSkipVehicle_9e2350_4442;              // 0x9e2350 (0: any)
// the "skip" prompt may show: outside, in game-logic state 1 or 4, in a car / bike / boat-like vehicle
// (kinds 9, 0, 1, 2, 10; the given one if set), or in state 4 with the player's intelligence 0x61d410 task
// 0x444250
bool SkipCanBeActivated() {
    if (gCurrArea || g_bfc499_4442)
        return false;
    int s = gGameLogicState;
    if (s != 1 && s != 4)
        return false;
    // the original looks the vehicle up again for each kind test (no cached local)
    if ((char*)FindPlayerVehicle(-1, false) && (*(int*)((char*)FindPlayerVehicle(-1, false) + 0x594) == 9 || *(int*)((char*)FindPlayerVehicle(-1, false) + 0x594) == 0 || *(int*)((char*)FindPlayerVehicle(-1, false) + 0x594) == 1 || *(int*)((char*)FindPlayerVehicle(-1, false) + 0x594) == 2 || *(int*)((char*)FindPlayerVehicle(-1, false) + 0x594) == 10)) {
        if (!gSkipVehicle_9e2350_4442 || gSkipVehicle_9e2350_4442 == FindPlayerVehicle(-1, false))
            return true;
    }
    if (gGameLogicState == 4 && ((CPedIntelligence*)*(char**)((char*)FindPlayerPed(-1) + 0x47c))->GetTaskSwim())
        return true;
    return false;
}

// 0x444340
bool IsSkipWaitingForScriptToFadeIn() {
    if (gGameLogicState == 5) {
        gGameLogicState = 0;
        return true;
    }
    return false;
}

extern char g_9e0c9d_4449;                                                                           // 0x9e0c9d
extern char g_bffc14;                                                                                // 0xbffc14
bool TestSegments2D(float px, float py, float dx, float dy, float qx, float qy, float ex, float ey); // 0x412340
// the 2D point is inside the polygon (n vertices of 3 floats): odd number of crossings of a ray along x
// 0x444360
int IsPointWithinLineArea(const float* v, int n, float x, float y, float) {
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

float Func_56f540(unsigned short stat); // 0x56f540
extern float gArea1_914730[10][3];       // 0x914730
extern float gArea2_9146c0[9][3];        // 0x9146c0
// (forced, or every 32 frames) a player below 950 m, not busy (0x61d410) and with a wanted level under 4
// gets wanted level 4 inside polygon 0x914730 while stat 0xb5 < 1, inside 0x9146c0 while it is <= 0
// 0x444410
void CheckRestrictedAreas(char force) {
    if (!force && (gFrameCounter & 0x1f) != 0x12)
        return;
    CVector t;
    if (!(((CVector*)FindPlayerCoors_560ce0((float*)&t, -1))->z <= 950.0))
        return;
    if (((CPedIntelligence*)*(char**)((char*)FindPlayerPed(-1) + 0x47c))->GetTaskSwim())
        return;
    char* pd = (char*)FindPlayerPed(-1);
    char* w = *(char***)(pd + 0x480) ? **(char***)(pd + 0x480) : 0;
    if (*(int*)(w + 0x2c) >= 4)
        return;
    if (Func_56f540(0xb5) < 1.0f) {
        CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&t, -1));
        if (IsPointWithinLineArea(&gArea1_914730[0][0], 10, p->x, p->y, p->z)) {
            ((CPed*)(char*)FindPlayerPed(-1))->SetWantedLevel(4);
            if (force)
                *(int*)((char*)FindPlayerWanted(-1) + 0xc) = 0;
        }
    }
    if (Func_56f540(0xb5) <= 0.0f) {
        CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&t, -1));
        if (IsPointWithinLineArea(&gArea2_9146c0[0][0], 9, p->x, p->y, p->z)) {
            ((CPed*)(char*)FindPlayerPed(-1))->SetWantedLevel(4);
            if (force)
                *(int*)((char*)FindPlayerWanted(-1) + 0xc) = 0;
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
    if (Func_56f540(0xb5) == 0.0f)
        ConsiderTrainRestriction_444(82.0, -1021.0, position, velocity, bothDirections, out, closest);
    if (Func_56f540(0xb5) == 1.0f)
        ConsiderTrainRestriction_444(-1568.0, 537.0, position, velocity, bothDirections, out, closest);
    if (Func_56f540(0xb5) <= 1.0f)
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
    if (((CVector*)FindPlayerCoors_560ce0((float*)&t, -1))->z > 950.0 || gCurrArea)
        return false;
    if (g_9e0c9d_4449)
        return true;
    if (!g_bffc14)
        return false;
    CVector p;
    ((CVector*)FindPlayerCoors_560ce0((float*)&p, -1));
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

// CPlaceable::GetHeading is noinline in Placeable.h (0x445920 calls 0x444b40 three times); 0x4457c0 has it
// inlined, so that one site spells the same body out
static __forceinline float HeadingInline_445(CPlaceable* p) {
    if (p->m_matrix)
        return atan2(-p->m_matrix->up.x, p->m_matrix->up.y);
    return p->m_placement.heading;
}

// 0x444b70
CWeapon* CWeapon::Func_444b70(CWeapon* p0) {
    type = p0->type;
    state = p0->state;
    inClip = p0->inClip;
    total = p0->total;
    field_10 = p0->field_10;
    return this;
}

// 0x444ba0
CWeapon::CWeapon() {
    field_14 = 0;
    field_18 = 0;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern char g_9146a2;    // 0x9146a2
// game logic per frame (CGameLogic::Update-like; name unproven): two-player distance warnings, player
// wasted (state 1) / busted (state 2) / too far apart (3) / 4, then the respawn after the fade
extern char g_bd6f3e;                                                  // 0xbd6f3e
extern float g_8a3040_445;                                             // 0x8a3040 85.0f: loaded into a register once for both compares, so a variable, not a literal
extern float g_9e25c4_445;                                             // 0x9e25c4 last two-player distance
extern float g_9146a4_445;                                             // 0x9146a4 two-player max distance (20)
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
void UpdateSkip();                                              // 0x445230 (defined below)
void Func_775fc0_445();                                                // 0x775fc0
bool Func_469de0();                                                    // 0x469de0
int RandomRange(int lo, int hi);                                       // 0x407320
void ClearPrints(bool keep);                                           // 0x6cb810
void Func_4256c0();                                                    // 0x4256c0
void Func_44d3c0();                                                // 0x44d3c0
void Func_583470(CVector* centre, float radius, bool a3);              // 0x583470
void Func_465160(CVector pos, CVector* outPos, float* outHeading); // 0x465160
void Func_465390(CVector pos, CVector* outPos, float* outHeading); // 0x465390
void RestorePedsWeapons(char* ped);                                       // 0x444ac0
void Remove2ndPlayerIfPresent();                                                // 0x444030
void CGameLogic_PassTime(int a);                                           // 0x444150
void RestorePlayerStuffDuringResurrection(int* ped, float x, float y, float z, float heading); // 0x444e10
void SortOutStreamingAndMemory(CVector* pos, float heading);                     // 0x4440c0
void Func_443ef0(int param_1, float param_2, float param_3, float param_4); // 0x443ef0
void Func_568dc0();                                                // 0x568dc0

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
extern float g_8a23c4_444;                                                                               // 0x8a23c4
extern float g_9146a4_444;                                                                               // 0x9146a4 two-player max distance
extern CPlayerInfo gPlayerInfo_444b[2];                                                                  // 0xc100d0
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
        if (!IsLineOfSightClear(gCamera.Func_517570(), &head, 1, 0, 0, 0, 0, 1, 0))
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
void CVehicle::Func_449f00(float v) { m_fDirtLevel = v; }

// 0x449f10
CAEDoorAudioEntity* CAEDoorAudioEntity::Func_449f10() {
    this->CAEDoorAudioEntity::CAEDoorAudioEntity();
    return this;
}

// 0x9e235c in degrees): offered (1 / 4) until 25 m from the destination or 35 s; on the skip button the
// screen fades (2), the player (or their vehicle) is moved there (3: fade in; 5 when 0x9e2305)
extern unsigned gSkipTimer_9e2354;                               // 0x9e2354
extern CVector gSkipPos_9e2374;                                  // 0x9e2374
extern float gSkipHeading_9e235c;                                // 0x9e235c
extern char g_9e2305_445;                                        // 0x9e2305
extern unsigned char gActiveCam;                                 // 0xbfc4a1
extern char gCams_bfc678[][0x238];                               // 0xbfc678 (TheCamera's cams, a heading at +0)
bool SkipCanBeActivated();                                          // 0x444250
void ClearSpaceForMissionEntity_48bfe0(const CVector* pos, CEntity* e); // 0x48bfe0
void SuspendCounter();                                           // 0x57a7e0
void ResumeCounter();                                            // 0x57a810
void LoadSceneCollision(CVector* pos);                              // 0x40ff50
void LoadScene_40fd60(CVector* pos);                             // 0x40fd60
float FindGroundZFor2DCoord(float x, float y);                   // 0x5829f0
void SetHelpMessage_595090(const char* s);                       // 0x595090
// 0x444dd0
char IsOtherPlayerPed(const CPed* ped) {
    if (gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        if (g_9146a8 == 2)
            return 1;
        return ped != (const CPed*)gPlayerInfos[g_9146a8].m_ped;
    }
    return 0;
}

// 0x445230
void UpdateSkip() {
    int st = gGameLogicState;
    if (st == 1) {
        CVector t;
        CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&t, -1));
        float dx = p->x - gSkipPos_9e2374.x, dy = p->y - gSkipPos_9e2374.y;
        float d = (float)sqrt(dx * dx + dy * dy);
        if (d < 25.0) {
            gGameLogicState = st = 0;
            goto sw;
        }
        st = gGameLogicState;
    }
    if ((st == 4 || st == 1) && gTimeMs > gSkipTimer_9e2354 + 35000)
        gGameLogicState = st = 0;
sw:
    switch (st) {
        case 1:
        case 4: {
            if (!SkipCanBeActivated())
                return;
            char* pad = (char*)CPad::GetPad(0);
            if (!*(short*)(pad + 0x16) || *(short*)(pad + 0x46))
                return;
            char* ped = (char*)FindPlayerPed(-1);
            if (((CTaskManager*)(*(char**)(ped + 0x47c) + 4))->FindActiveTaskByType(0x2c0))
                return;
            gGameLogicState = 2;
            *(unsigned short*)((char*)CPad::GetPad(0) + 0x10e) |= 0x100;
            gCamera.RestoreWithJumpCut(0, 0, 0);
            gCamera.Fade(2.5f, 0);
            gSkipTimer_9e2354 = gTimeMs + 3000;
            PrintBig(gText.Get("SKIP"), 4500, 1);
            return;
        }
        case 2: {
            if (gTimeMs <= gSkipTimer_9e2354)
                return;
            SuspendCounter();
            LoadSceneCollision(&gSkipPos_9e2374);
            LoadScene_40fd60(&gSkipPos_9e2374);
            CVector t;
            CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&t, -1));
            float dx = gSkipPos_9e2374.x - p->x, dy = gSkipPos_9e2374.y - p->y;
            float d = (float)sqrt(dx * dx + dy * dy);
            if ((char*)FindPlayerVehicle(-1, false)) {
                ClearSpaceForMissionEntity_48bfe0(&gSkipPos_9e2374, (CEntity*)(char*)FindPlayerVehicle(-1, false));
                char* v = (char*)FindPlayerVehicle(-1, false);
                ((void(__thiscall*)(char*, CVector, int))(*(void***)v)[0x38 / 4])(v, gSkipPos_9e2374, 0);
                float h = (float)(gSkipHeading_9e235c * 3.1415927410125732 / 180.0);
                ((CPlaceable*)(char*)FindPlayerVehicle(-1, false))->SetHeading(h);
                if (*(int*)((char*)FindPlayerVehicle(-1, false) + 0x590) == 9)
                    ((CBike*)(char*)FindPlayerVehicle(-1, false))->PlaceOnRoadProperly();
                else if (*(int*)((char*)FindPlayerVehicle(-1, false) + 0x590) == 0)
                    ((CAutomobile*)(char*)FindPlayerVehicle(-1, false))->AutomobileSetup();
                char* m = *(char**)((char*)FindPlayerVehicle(-1, false) + 0x14);
                CVector sp;
                sp.x = *(float*)(m + 0x10) * 0.4000000059604645;
                sp.y = *(float*)(m + 0x14) * 0.4000000059604645;
                sp.z = 0.4000000059604645 * *(float*)(m + 0x18);
                *(CVector*)((char*)FindPlayerVehicle(-1, false) + 0x44) = sp;
                *(float*)gCams_bfc678[gActiveCam] =
                    (float)(((CPlaceable*)(char*)FindPlayerVehicle(-1, false))->GetHeading() - 1.5707963705062866);
            } else {
                ClearSpaceForMissionEntity_48bfe0(&gSkipPos_9e2374, (CEntity*)(char*)FindPlayerPed(-1));
                char* e = (char*)FindPlayerPed(-1);
                ((void(__thiscall*)(char*, CVector, int))(*(void***)e)[0x38 / 4])(e, gSkipPos_9e2374, 0);
                CVector* q = PosOf_445((char*)FindPlayerPed(-1));
                q->z = (float)(FindGroundZFor2DCoord(gSkipPos_9e2374.x, gSkipPos_9e2374.y) + 1.0);
            }
            gSkipTimer_9e2354 = gTimeMs + 1500;
            SetHelpMessage_595090(0);
            ResumeCounter();
            CGameLogic_PassTime((int)(d / 20.0 + 23.0));
            if (g_9e2305_445) {
                gGameLogicState = 5;
                *(unsigned short*)((char*)CPad::GetPad(0) + 0x10e) &= 0xfeff;
                return;
            }
            gCamera.RestoreWithJumpCut(0, 0, 0);
            gCamera.Fade(1.5f, 1);
            gGameLogicState = 3;
            return;
        }
        case 3:
            if (gTimeMs > gSkipTimer_9e2354) {
                gGameLogicState = 0;
                *(unsigned short*)((char*)CPad::GetPad(0) + 0x10e) &= 0xfeff;
            }
            return;
    }
}

// the respawn: out of the vehicle, help cleared (kind 1/2), the restart point (0x465160 for kind 1, else
// 0x465390; the two-player restart point when both play), placed, camera and pads reset
// a reference slot released: the old target cleans it up
static __forceinline void ClearRef_445(CEntity** ref) {
    if (*ref)
        (*ref)->CleanUpOldReference((CEntity**)ref);
}

static __forceinline void RestartPlayer_445(int kind, CVector& t, CVector& pos, CVector& rp, float& heading) {
    char* ped = (char*)gPlayerInfos[0].m_ped;
    if ((*(unsigned*)(ped + 0x46c) & 0x100) && *(char**)(ped + 0x58c)) {
        CVehicle* veh = ((CVehicle*)(*(char**)(ped + 0x58c)));
        if ((*(char**)&veh->m_driver) == ped) {
            ClearRef_445((CEntity**)((char*)veh + 0x460));
            *(char**)(*(char**)((char*)gPlayerInfos[0].m_ped + 0x58c) + 0x460) = 0;
            CEntity* ve = (CEntity*)*(char**)((char*)gPlayerInfos[0].m_ped + 0x58c);
            if (ve->m_status != 5)
                ve->m_status = 4;
        } else
            ((CVehicle*)(char*)veh)->RemovePassenger(ped);
    }
    ClearPrints(false);
    if (kind != 3)
        SetHelpMessage(0, 1, 0, 0);
    Func_4256c0();
    Func_44d3c0();
    Func_583470(gPlayerInfos[0].GetPos(&t), 4000.0f, true);
    ped = (char*)gPlayerInfos[0].m_ped;
    pos = *PosOf_445(ped);
    if (*(char**)(ped + 0x78c))
        ((CEntryExit*)*(char**)(ped + 0x78c))->Func_441440(&pos);
    if (kind == 1)
        Func_465160(pos, &rp, &heading);
    else
        Func_465390(pos, &rp, &heading);
    if (gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        heading = g_9e2300 * 180.0 / 3.1415927410125732;
        rp = g_9e244c;
        RestorePedsWeapons((char*)FindPlayerPed(0));
    }
    Remove2ndPlayerIfPresent();
    if (kind != 3)
        CGameLogic_PassTime(0x2d0);
    if (kind == 1)
        gPlayerInfos[gPlayerIndex].m_nNumHoursDidntEat = 0;
    RestorePlayerStuffDuringResurrection((int*)gPlayerInfos[0].m_ped, rp.x, rp.y, rp.z, heading);
    ped = (char*)gPlayerInfos[0].m_ped;
    CVector* p = PosOf_445(ped);
    SortOutStreamingAndMemory(p, ((CPlaceable*)ped)->GetHeading());
    g_bfc574 = 0.0f;
    gCamera.Func_5186d0(0, 0, 0, 0, 0);
    ((CPad*)(char*)CPad::GetPad(0))->Func_550510(0);
    Func_568dc0();
    g_9e0c00 = 10;
    g_c9bd1f = 10;
    *(short*)((char*)CPad::GetPad(gPlayerIndex) + 0x10e) = 0;
}

// wasted / busted cost: money (+0xb8) down by fine, not below 0 (skipped once when +0x151/+0x152 is set)
static __forceinline void TakeMoney_445(int fine) {
    int* money = &gPlayerInfos[0].m_nMoney;
    if (*money > 0) {
        int m = *money - fine;
        *money = m < 0 ? 0 : m;
    }
    gPlayerInfos[0].m_ped->RemoveAllWeapons();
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
void UpdateGameLogic() {
    float heading;
    CVector pos, rp;
    Func_572640(0);
    Func_572980();
    CheckRestrictedAreas(0);
    if (g_bd6f3e)
        return;
    // sic: a bool local (an inlined helper in the original) keeps `||` layout: skip block first
    bool noPair = !gPlayerInfos[0].m_ped || !gPlayerInfos[1].m_ped;
    if (noPair) {
        UpdateSkip();
    } else {
        CVector* a = PosOfD_445((char*)gPlayerInfos[1].m_ped);
        CVector* b = PosOfD_445((char*)gPlayerInfos[0].m_ped);
        CVector df = Sub_445(*b, *a);
        float d = (float)sqrt(df.x * df.x + df.y * df.y);
        if (d > 100.0) {
            if (g_9e2307 != 3) {
                g_9e2307 = 3;
                g_9e2360 = gTimeMs;
            }
        } else if (g_8a3040_445 < d && g_9e25c4_445 <= g_8a3040_445)
            SetHelpMessage(gText.Get("WRN_2P"), 0, 0, 0);
        else if (g_9146a4_445 < d && (unsigned)g_9e236c < 5) {
            if (g_9e25c4_445 <= g_9146a4_445) {
                if (gTimeMs > (unsigned)g_9e2368) {
                    SetHelpMessage(gText.Get("WRN1_2P"), 0, 0, 0);
                    g_9e2368 = gTimeMs + 15000;
                    g_9e236c += 1;
                }
            } else if (gTimeMs > (unsigned)g_9e2368) {
                SetHelpMessage(gText.Get("WRN2_2P"), 0, 0, 0);
                g_9e2368 = gTimeMs + 60000;
                g_9e236c += 1;
            }
        }
        if (g_9146a8 != 2 && (unsigned)g_9e2368 > 0)
            g_9e2368 = gTimeMs + 30000;
        g_9e25c4_445 = d;
    }
    for (int i = 0; i < 2; i++) {
        CPlayerInfo* pi = &gPlayerInfos[i];
        char* ped = (char*)pi->m_ped;
        if (!ped || pi->m_nPlayerState)
            continue;
        ((CTaskManager*)(*(char**)(ped + 0x47c) + 4))->GetSimplestActiveTask();
        ped = (char*)pi->m_ped;
        int st = *(int*)(ped + 0x530);
        if (st == 0x37 || (st == 0x36 && (ped[0x478] & 0x20))) {
            ((CPlayerPed*)ped)->Func_626cd0();
            pi->Func_561280();
            g_9e2307 = 1;
            g_9e2360 = gTimeMs;
        }
        ped = (char*)pi->m_ped;
        st = *(int*)(ped + 0x530);
        if (st == 0x3f) {
            ((CPlayerPed*)ped)->Func_626cd0();
            pi->Func_5612d0();
            ((CPed*)pi->m_ped)->Say(0xf, 0x8fc, 1.0f, 1, 1, 1);
            g_9e2307 = 2;
            g_9e2360 = gTimeMs;
            if (i == 1 && !g_c35ee8) {
                const char* busted = gText.Get("BUSTED");
                PrintBig(busted, 5000, 2);
            }
        }
    }
    CPlayerInfo* pi = &gPlayerInfos[0];
    switch ((unsigned char)g_9e2307) {
        CVector t1, t2, t3;
        unsigned el1;
        case 1:
            Func_775fc0_445();
            el1 = gTimeMs - g_9e2360;
            if (el1 <= 3000)
                break;
            if (gPrevTimeInMs - g_9e2360 <= 3000) {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(2.0f, 0);
            }
            if (g_bfc499_445)
                break;
            if ((!gPlayerInfos[0].m_ped || !gPlayerInfos[1].m_ped) && gByte) {
                if (pi->m_bFreeHealthCare)
                    pi->m_bFreeHealthCare = 0;
                else
                    TakeMoney_445(100);
            }
            pi->m_nPlayerState = 0;
            g_9e2307 = 0;
            RestartPlayer_445(1, t1, pos, rp, heading);
            if (!g_ababfa)
                g_ababfa = 1;
            else {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(3.0f, 1);
            }
            break;
        case 2: {
            Func_775fc0_445();
            unsigned el = gTimeMs - g_9e2360;
            if (el > 3000 && gPrevTimeInMs - g_9e2360 <= 3000) {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(2.0f, 0);
            }
            if (!Func_469de0() && !pi->m_nBustedAudioStatus) {
                if (RandomRange(0, 4) == 0) {
                    pi->m_nBustedAudioStatus = 1;
                    *(unsigned short*)&pi->m_nLastBustMessageNumber = *(unsigned short*)&pi->m_nLastBustMessageNumber % 28 + 1;
                } else
                    pi->m_nBustedAudioStatus = 2;
            }
            if (el < 4000 || g_bfc499_445)
                break;
            pi->m_nPlayerState = 0;
            g_9e2307 = 0;
            if (!gPlayerInfos[0].m_ped || !gPlayerInfos[1].m_ped) {
                int fine;
                switch (*(int*)(*(char**)((char*)pi + 4) + 0x2c)) {
                    case 2: fine = 200; break;
                    case 3: fine = 400; break;
                    case 4: fine = 600; break;
                    case 5: fine = 900; break;
                    case 6: fine = 1500; break;
                    default: fine = 100; break;
                }
                if (gByte_9146a1) {
                    if (pi->m_bGetOutOfJailFree)
                        pi->m_bGetOutOfJailFree = 0;
                    else
                        TakeMoney_445(fine);
                }
            }
            RestartPlayer_445(2, t2, pos, rp, heading);
            if (!g_ababf9)
                g_ababf9 = 1;
            else {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(3.0f, 1);
            }
            break;
        }
        case 3:
        case 4:
            if (gTimeMs - g_9e2360 <= 3000)
                break;
            if (gPrevTimeInMs - g_9e2360 <= 3000) {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(2.0f, 0);
            }
            if (g_bfc499_445)
                break;
            pi->m_nPlayerState = 0;
            g_9e2307 = 0;
            RestartPlayer_445(3, t3, pos, rp, heading);
            gCamera.RestoreWithJumpCut(0, 0, 0);
            gCamera.Fade(3.0f, 1);
            break;
    }
    if (g_9146a2 && gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        float d = (float)sqrt((PosOf_445((char*)gPlayerInfos[0].m_ped)->y - PosOfD_445((char*)gPlayerInfos[1].m_ped)->y) * (PosOf_445((char*)gPlayerInfos[0].m_ped)->y - PosOfD_445((char*)gPlayerInfos[1].m_ped)->y) +
                              (PosOf_445((char*)gPlayerInfos[0].m_ped)->x - PosOfD_445((char*)gPlayerInfos[1].m_ped)->x) * (PosOf_445((char*)gPlayerInfos[0].m_ped)->x - PosOfD_445((char*)gPlayerInfos[1].m_ped)->x));
        if (d > g_9146a4_445) {
            CVector* p = PosOf_445((char*)gPlayerInfos[0].m_ped);
            CVector* q = PosOfD_445((char*)gPlayerInfos[1].m_ped);
            CVector dir = Sub_445(*q, *p);
            dir.Normalise();
            Func_443ef0(0, dir.x, dir.y, dir.z);
            dir = Neg_445(dir);
            Func_443ef0(1, dir.x, dir.y, dir.z);
        }
    }
}

// 0x446750
void CPed::Func_446750(char a0) { m_nWeaponAccuracy = a0; }

// 0x446760
void CPed::Func_446760(float a0) { m_fAimingRotation = a0; }

// 0x446770
void CPed::Func_446770(float a0) { m_fCurrentRotation = a0; }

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
bool DontCreateCivilians() { return g_9e2604 != 0; }

// 0x446930
int Func_446930() {
    if (!g_9e2604 && !g_9e25ec) {
        return 0;
    }
    return 1;
}

// 0x446950
int GangWarFightingGoingOn() {
    if (!g_9e2604 && g_9e25ec != 2) {
        return 0;
    }
    return 1;
}

extern CVector gAttackPos_9e2654;                      // 0x9e2654: a position, the gang war attack target (x, y, z)
extern int g_9e2624_446;                                // 0x9e2624: a gang index
// with 0x9e25ec set and the player within 150 m (2D) of 0x9e2654, the gang 0x9e2624 joins the mask
// 0x446c00
void AddGangNearPosition(unsigned* mask) {
    if (!g_9e25ec)
        return;
    CVector t;
    CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&t, -1));
    float dx = p->x - gAttackPos_9e2654.x;
    float dy = p->y - gAttackPos_9e2654.y;
    if (sqrt(dy * dy + dx * dx) < 150.0f)
        *mask |= 1 << g_9e2624_446;
}

extern char g_9e2631;            // 0x9e2631
// 0x446970
char DoesPlayerControlThisZone(const unsigned char* fields) {
    int count = fields[1];
    if (count && count >= fields[2] + fields[0])
        return 1;
    return 0;
}

extern int g_9147a8_446;        // 0x9147a8
extern int g_9e2608_446[];      // 0x9e2608: zone indices

extern int gTerritoryCounts_446[3];                  // 0x9e25cc
extern int gTerritoryFactions_446[3];                // 0x9e25d8
extern float g_9e263c;                               // 0x9e263c
void SetStatValue(unsigned short stat, float value); // 0x570900

// 0x446ce0
void UpdateTerritoryUnderControlPercentage() {
    int counts[3] = {0, 0, 0};
    int factions[3] = {1, 0, 2};
    for (int zone = 0; zone < g_c30934; ++zone) {
        unsigned index = *(unsigned short*)gZones[zone];
        if (!index)
            continue;
        const unsigned char* strengths = (unsigned char*)((char(*)[0x11])&gZoneInfos)[index];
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
    SetStatValue(0xed, Func_56f540(0xed) < held ? held : Func_56f540(0xed));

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
        return zi == ((char(*)[0x11])&gZoneInfos)[g_9147a8_446];
    int n = g_9e2634;
    if (n) {
        int i = 0;
        if (n > 0) {
            do {
                if (zi == ((char(*)[0x11])&gZoneInfos)[*(unsigned short*)gZones[g_9e2608_446[i]]])
                    return true;
                i++;
            } while (i < n);
        }
        return false;
    }
    return true;
}

void Func_585ee0(bool off); // 0x585ee0
// the zone list emptied
// 0x446f00
void ClearSpecificZonesToTriggerGangWar() {
    g_9e2634 = 0;
    Func_585ee0(0);
}

// 0x446f20
void AddGangWarZone(int zone) {
    g_9e2608_446[g_9e2634++] = zone;
    Func_585ee0(false);
}

void ClearBlip(int type, int handle);     // 0x5a52d0
CTask* GetWanderTaskByPedType(char* ped); // 0x69ece0
int GetPedDecisionMaker(int pedType);     // 0x625370 (address of 0x14 bytes)
// mission peds (+0x474 bit 12) become random peds (blip removed; with wander, a wander task and their type's
// decision maker); with blips, the blips of flagged (bit 13) peds go too; returns the count
// 0x448b40
int ReleasePedsInAttackWave(char blips, char wander) {
    ObjectPool<CPed>* pool = gPedPool;
    int count = 0;
    for (int i = pool->size; i;) {
        i--;
        char* p = 0;
        if (!(((unsigned char*)pool->flags)[i] & 0x80)) {
            p = ((char*)pool->objects) + i * 0x7c4;
            if (p && (*(unsigned*)(p + 0x474) & 0x1000)) {
                *(unsigned*)(p + 0x474) &= ~0x1000u;
                ((CPed*)p)->SetCharCreatedBy(1);
                count++;
                int idx = (int)(p - ((char*)gPedPool->objects)) / 0x7c4;
                ClearBlip(2, ((unsigned char*)gPedPool->flags)[idx] + (idx << 8));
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
            int idx = (int)(p - ((char*)gPedPool->objects)) / 0x7c4;
            ClearBlip(2, ((unsigned char*)gPedPool->flags)[idx] + (idx << 8));
            *(unsigned*)(p + 0x474) &= ~0x2000u;
        }
    }
    return count;
}

// every vehicle with flag 8 of +0x42d loses it and gets 0x70ffe0(1)
// 0x448d10
void ReleaseCarsInAttackWave() {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    int i = p->size;
    if (i) {
        int off = i * 0xa18;
        do {
            i--;
            off -= 0xa18;
            if (!(((unsigned char*)p->flags)[i] & 0x80)) {
                char* v = ((char*)p->objects) + off;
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
unsigned CalculateTimeTillNextAttack();                             // 0x446c80
int ReleasePedsInAttackWave(char blips, char wander); // 0x448b40 (count of peds released; defined above)
void Func_448ed0_449(int gang, int amount);             // 0x448ed0 (alias: MakeEnemyGainInfluenceInZone is defined below in this unit; the original calls it with an int)
void Func_585ee0(bool off);                             // 0x585ee0
// ends the 0x9e25ec state: an active one stores 0x446c80 as a float and gives gang 0x9e2624
// three times the cleared count; then the war peds / vehicles are released (0x448b40, 0x448d10)
// 0x4493d0
void EndGangWar(char b) {
    g_9e2604 = 0;
    if (g_9e25ec) {
        g_9e25ec = 0;
        g_9e25e8_449 = (float)CalculateTimeTillNextAttack();
        Func_448ed0_449(g_9e2624_446, ReleasePedsInAttackWave(1, 0) * 3);
    }
    g_9e25fc = 0.0f;
    Func_585ee0(0);
    ReleasePedsInAttackWave(1, b);
    ReleaseCarsInAttackWave();
}

// gang wars (CGangWars::Update-like; name unproven): state 0x9e2604 (attack waves 1..6 against the zone
// 0x9e2628), 0x9e25ec (the player's own attack: 1 driving there, 2 fighting), timers 0x9e2600 / 0x9e25f4 /
// 0x9e25e4 / 0x9e25e8, the zone blip 0x9e2638
extern int g_9e25f8_4495;                                                                         // 0x9e25f8 wave base
extern unsigned g_9e2600_4495;                                                                    // 0x9e2600
extern unsigned g_9e25f4_4495;                                                                    // 0x9e25f4 last time the player was in the zone
extern CZone* g_9e2628_4495;                                                                      // 0x9e2628 the zone
extern int g_9e2638_4495;                                                                         // 0x9e2638 blip
extern int g_9e25e4_4495;                                                                         // 0x9e25e4
extern short gWeatherRegion;                                                                      // 0xd0d064 weather region
extern float gTimeStep;                                                                           // 0xc0fd50
void UpdateTerritoryUnderControlPercentage();                                                                          // 0x446ce0
void StartOffensiveGangWar();                                                                          // 0x448f50
bool CreateAttackWave(int wave, int n);                                                           // 0x4476d0
bool AttackWaveOvercome();                                                                          // 0x448a30
bool MakePlayerGainInfluenceInZone(float f);                                                                   // 0x448d70
void DoStuffWhenPlayerVictorious();                                                                          // 0x449300
void StartDefensiveGangWar();                                                                          // 0x447220
bool Func_448290_4495(int a);                                                                     // 0x448290 (alias: CreateDefendingGroup is defined below in this unit)
void StrengthenPlayerInfluenceInZone(int a);                                                                     // 0x448e50
void DecrementStat(int stat, float v);                                                            // 0x570810
unsigned Func_41cbe0();                                                                  // 0x41cbe0 the frame time in ms
void ChangeBlipDisplay(int blip, int a);                                                                // 0x5a0f00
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
void UpdateGangWars() {
    CVector c1, c2, c3, c4; // four separate stack slots, as in the original (ebp-0x10..-0x34)
    if (Func_469de0() && !g_9e2640 && !g_9e2634)
        EndGangWar(1);
    g_9e2640 = Func_469de0();
    if (g_bd6f3e)
        return;
    if ((char)gFrameCounter == 0x38)
        UpdateTerritoryUnderControlPercentage();
    if (!g_9e2630 || CGameLogic_IsCoopGameGoingOn())
        return;
    double f = g_9e25fc - gTimeStep * 0.0005000000237487257;
    g_9e25fc = (float)(0.0 <= f ? f : 0.0);
    switch (g_9e2604) {
        case 0:
            if (2.1f < g_9e25fc)
                StartOffensiveGangWar();
            break;
        case 1:
            if (gTimeMs > g_9e2600_4495 + 10000 && CreateAttackWave(g_9e25f8_4495 < 0 ? 0 : g_9e25f8_4495, 0)) {
                g_9e2604 = 2;
                g_9e2600_4495 = gTimeMs;
            }
            break;
        case 2:
            if (!AttackWaveOvercome())
                break;
            ReleasePedsInAttackWave(0, 0);
            ReleaseCarsInAttackWave();
            if (MakePlayerGainInfluenceInZone(0.3f)) {
                DoStuffWhenPlayerVictorious();
                break;
            }
            GangMessage_4495("GW_CLR1", "GW_CLR1");
            g_9e2604 = 3;
            g_9e2600_4495 = gTimeMs;
            break;
        case 3:
            if (gTimeMs > g_9e2600_4495 + 10000 && CreateAttackWave(g_9e25f8_4495 + 1 < 0 ? 0 : g_9e25f8_4495 + 1, 1)) {
                g_9e2604 = 4;
                g_9e2600_4495 = gTimeMs;
            }
            break;
        case 4:
            if (!AttackWaveOvercome())
                break;
            ReleasePedsInAttackWave(0, 0);
            ReleaseCarsInAttackWave();
            if (MakePlayerGainInfluenceInZone(0.3f)) {
                DoStuffWhenPlayerVictorious();
                break;
            }
            GangMessage_4495("GW_CLR2", "GW_CLR2");
            g_9e2604 = 5;
            g_9e2600_4495 = gTimeMs;
            break;
        case 5:
            if (gTimeMs > g_9e2600_4495 + 10000 && CreateAttackWave(g_9e25f8_4495 + 2 < 0 ? 0 : g_9e25f8_4495 + 2, 2)) {
                g_9e2604 = 6;
                g_9e2600_4495 = gTimeMs;
            }
            break;
        case 6:
            if (AttackWaveOvercome()) {
                MakePlayerGainInfluenceInZone(1.0f);
                DoStuffWhenPlayerVictorious();
            }
            break;
    }
    if (g_9e2604 != 0) {
        // the player stays within 50 m of the zone rectangle (or indoors)
        bool inside = true;
        if ((double)g_9e2628_4495->x1 - 50.0 > ((CVector*)FindPlayerCoors_560ce0((float*)&c1, -1))->x)
            inside = false;
        else if ((double)g_9e2628_4495->x2 + 50.0 < ((CVector*)FindPlayerCoors_560ce0((float*)&c2, -1))->x)
            inside = false;
        else if ((double)g_9e2628_4495->y1 - 50.0 > ((CVector*)FindPlayerCoors_560ce0((float*)&c3, -1))->y)
            inside = false;
        else if ((double)g_9e2628_4495->y2 + 50.0 < ((CVector*)FindPlayerCoors_560ce0((float*)&c4, -1))->y)
            inside = false;
        if (gCurrArea != 0 || inside)
            g_9e25f4_4495 = gTimeMs;
        else {
            unsigned away = gTimeMs - g_9e25f4_4495;
            unsigned prevAway = gPrevTimeInMs - g_9e25f4_4495;
            if (away > 30000) {
                g_9e25fc = 0.0f;
                g_9e2604 = 0;
                ReleasePedsInAttackWave(1, 0);
                ReleaseCarsInAttackWave();
                Func_585ee0(0);
                GangMessage_4495("GW_FLEE", "GW_WARN"); // sic: the brief gets the warning
            } else if (away > 10000 && prevAway <= 10000)
                GangMessage_4495("GW_WARN", "GW_WARN");
        }
    }
    bool clamp = true;
    if (g_9e2604 == 0 && !Func_469de0() && ((CVector*)FindPlayerCoors_560ce0((float*)&c4, -1))->z <= 950.0)
        clamp = false;
    if (clamp && g_9e25e8_449 <= 30000.0)
        g_9e25e8_449 = 30000.0f;
    switch (g_9e25ec) {
        case 0:
            if (Func_469de0() || g_9e2631)
                break;
            if ((char*)FindPlayerVehicle(-1, false) && (*(int*)((char*)FindPlayerVehicle(-1, false) + 0x594) == 3 || *(int*)((char*)FindPlayerVehicle(-1, false) + 0x594) == 4))
                break;
            if (g_9e2604 == 0) {
                double e = g_9e25e8_449;
                if (gWeatherRegion == 1)
                    g_9e25e8_449 = (float)(e - (double)Func_41cbe0());
                else
                    g_9e25e8_449 = (float)(e - (double)Func_41cbe0() * 0.05999999865889549);
            }
            if (!(0.0f <= g_9e25e8_449))
                StartDefensiveGangWar();
            break;
        case 1: {
            CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&c4, -1));
            float dx = p->x - gAttackPos_9e2654.x, dy = p->y - gAttackPos_9e2654.y;
            if ((float)sqrt(dy * dy + dx * dx) < 70.0f) {
                if (Func_448290_4495(0)) {
                    g_9e25e4_4495 += 30000;
                    g_9e25ec = 2;
                }
                break;
            }
            g_9e25e4_4495 -= Func_41cbe0();
            if (g_9e25e4_4495 >= 0)
                break;
            GangMessage_4495("GW_NOSH", "GW_NOSH");
            g_9e25ec = 0;
            Func_448ed0_449(g_9e2624_446, 30);
            Func_585ee0(0);
            g_9e25e8_449 = (float)CalculateTimeTillNextAttack();
            DecrementStat(0x44, 30.0f);
            break;
        }
        case 2:
            if (AttackWaveOvercome()) {
                g_9e25ec = 0;
                g_9e25e8_449 = (float)CalculateTimeTillNextAttack();
                GangMessage_4495("GW_WON", "GW_WON");
                StrengthenPlayerInfluenceInZone(10);
                Func_585ee0(0);
                ReleasePedsInAttackWave(1, 0);
                break;
            }
            g_9e25e4_4495 -= Func_41cbe0();
            if (g_9e25e4_4495 >= 0)
                break;
            g_9e25ec = 0;
            g_9e25e8_449 = (float)CalculateTimeTillNextAttack();
            GangMessage_4495("GW_SLOW", "GW_SLOW");
            Func_448ed0_449(g_9e2624_446, ReleasePedsInAttackWave(1, 0) * 3);
            Func_585ee0(0);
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
            ChangeBlipDisplay(g_9e2638_4495, (gTimeMs >> sh) & 1 ? 0 : 2);
        }
    }
    if (!g_9e25ec)
        return;
    CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&c4, -1));
    float dx = p->x - gAttackPos_9e2654.x, dy = p->y - gAttackPos_9e2654.y;
    if (!((float)sqrt(dx * dx + dy * dy) < 150.0f))
        g_9e2632 = 0;
    else if (!g_9e2632) {
        StreamGangs((intptr_t)((CVector*)FindPlayerCoors_560ce0((float*)&c4, -1)));
        g_9e2632 = 1;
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
tHandlingData* CHandlingMgr::Func_449ea0(unsigned char id) { return &m_aVehicleHandling[id]; }

// 0x449f40
void CGarage::Func_449f40(unsigned char a0) { m_nDoorState = a0; }

extern unsigned gCarColours[]; // 0xbc5bc0 (RGBA)
// 0x449f70
int Func_449f70(int a0) { return (intptr_t)&gCarColours[a0]; }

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

// the stored weapons of the player ped (StorePedsWeapons 0x444a90, RestorePedsWeapons 0x444ac0); name from gta-reversed's CGameLogic::SavedWeapons
// 0x899330 target: ??__EgSavedWeapons@@YAXXZ
// 0x89d260 target: ??__FgSavedWeapons@@YAXXZ
CWeapon gSavedWeapons[13]; // 0x9e2458

// 0x4471f0 target: ?GetRef@?$ObjectPool@VCPed@@@@QAEHPAVCPed@@@Z
template int ObjectPool<CPed>::GetRef(CPed* p);

extern float gGlobalDraft_8a24b8;          // 0x8a24b8
extern float gGlobalDraft_9e25fc;          // 0x9e25fc
extern char gGlobalDraft_9e2633;           // 0x9e2633
extern unsigned char gGlobalDraft_c100bc;  // 0xc100bc
extern char gGlobalDraft_c101ac;           // 0xc101ac

// 0x443e90
void Func_443e90() {
    int iVar1;

    iVar1 = gTimeMs;
    (&gGlobalDraft_c101ac)[(unsigned int)gGlobalDraft_c100bc * 400] = 1;
    g_9e2307 = 1;
    g_9e2360 = iVar1 + -0xbb9;
    gCamera.RestoreWithJumpCut((char)('\0'), (char)('\0'), (char)('\0'));
    gCamera.Fade((float)(gGlobalDraft_8a24b8), (short)(0));
    return;
}

bool Func_469de0();               // 0x469de0
extern float gNextDraft_9e25fc;           // 0x9e25fc
extern char gNextDraft_9e2633;            // 0x9e2633
extern unsigned char gNextDraft_c2eff1[]; // 0xc2eff1

// 0x443ef0
void Func_443ef0(int param_1, float param_2, float param_3, float param_4) {
    int iVar1;
    float fVar2;
    void* pvVar3;
    int iVar4;
    CVector local;

    iVar1 = (int)(intptr_t)gPlayerInfos[param_1].m_ped;
    if (((((*(unsigned int*)(iVar1 + 0x46c) & 0x100) != 0) &&
          (iVar4 = *(int*)(iVar1 + 0x58c), *(int*)(iVar1 + 0x58c) != 0)) ||
         (iVar4 = iVar1, (*(unsigned char*)(iVar1 + 0x46c) & 1) != 0)) ||
        (pvVar3 = ((CPedIntelligence*)(*(void**)(iVar1 + 0x47c)))->GetTaskJetPack(), pvVar3 != (void*)0x0)) {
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

    if (((gNextDraft_9e2633 != '\0') || (bVar1 = Func_469de0(), !bVar1)) &&
        ((param_1 == 7 || (param_1 == 9)))) {
        int count = g_9e2634;
        if (count != 0) {
            iVar2 = 0;
            if (0 < count) {
                do {
                    if (gNextDraft_c2eff1[(unsigned int)(unsigned short)*(unsigned short*)gZones[g_9e2608_446[iVar2]] * 0x11 + param_1] > 0) {
                        gNextDraft_9e25fc = gNextDraft_9e25fc + g_8a1dc0;
                        return;
                    }
                    iVar2 = iVar2 + 1;
                } while (iVar2 < count);
            }
        } else {
            gNextDraft_9e25fc = gNextDraft_9e25fc + g_8a1dc0;
            return;
        }
    }
    return;
}


// 0x444a90
void Func_444a90(int param_1) {
    CWeapon* dst = gSavedWeapons;
    CWeapon* src = ((CPed*)(intptr_t)param_1)->m_weapons;
    do {
        *dst = *src; // 28-byte block copy (rep movsd)
        dst++;
        src++;
    } while ((intptr_t)dst < (intptr_t)(gSavedWeapons + 13)); // signed, as the original
}

// 0x4456e0
void Func_4456e0(char param_1) {
    void* pvVar1;
    CWeapon* puVar2;
    int iVar3;
    CWeapon* puVar4;
    CWeapon* puVar5;
    unsigned int* puVar6;
    int iVar7;
    int iVar8;
    int iVar9;

    pvVar1 = (char*)FindPlayerPed((int)(0));
    puVar2 = ((CPed*)pvVar1)->m_weapons;
    puVar4 = gSavedWeapons;
    do {
        puVar5 = puVar4 + 1;
        memcpy(puVar4, puVar2, sizeof(CWeapon));
        puVar2 = puVar2 + 1;
        puVar4 = puVar5;
    } while ((intptr_t)puVar5 < (intptr_t)(gSavedWeapons + 13));
    if (param_1 != '\0') {
        iVar3 = 0;
        do {
            pvVar1 = (char*)FindPlayerPed((int)(0));
            if (*(int*)((intptr_t)pvVar1 + iVar3 + 0x5a0) != 0) {
                iVar9 = 1;
                pvVar1 = (char*)FindPlayerPed((int)(0));
                iVar8 = *(int*)((intptr_t)pvVar1 + iVar3 + 0x5ac);
                pvVar1 = (char*)FindPlayerPed((int)(0));
                iVar7 = *(int*)((intptr_t)pvVar1 + iVar3 + 0x5a0);
                pvVar1 = (char*)FindPlayerPed((int)(1));
                ((CPed*)(pvVar1))->GiveWeapon((int)(iVar9), (int)(iVar7), (int)(iVar8));
            }
            iVar3 = iVar3 + 0x1c;
        } while (iVar3 < 0x16c);
        pvVar1 = (char*)FindPlayerPed((int)(0));
        ((CPlayerPed*)(pvVar1))->Func_626390();
        pvVar1 = (char*)FindPlayerPed((int)(0));
        iVar3 = *(int*)((intptr_t)pvVar1 + 0x480);
        pvVar1 = (char*)FindPlayerPed((int)(1));
        unsigned char* dst = (unsigned char*)*(int*)((intptr_t)pvVar1 + 0x480);
        dst[0x20] = *(unsigned char*)(iVar3 + 0x20);
    }
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern float gBranchDraft_8a1ef8;         // 0x8a1ef8
extern float gBranchDraft_9e25e8;         // 0x9e25e8
unsigned int CalculateTimeTillNextAttack();     // 0x446c80
void EndGangWar(char);         // 0x4493d0

// 0x449450
void Func_449450(unsigned char param_1) {
    if (param_1 != g_9e2630) {
        Func_585ee0(param_1 == 0);
        g_9e25e8_449 = (float)CalculateTimeTillNextAttack();
        if (param_1 == 0) EndGangWar(0);
    }
    g_9e2630 = param_1;
}

// 0x4494b0
void Func_4494b0() {
    unsigned char b = g_9e2630 == 0;
    if (b != g_9e2630) {
        unsigned char n = !b;
        Func_585ee0(n);
        g_9e25e8_449 = (float)CalculateTimeTillNextAttack();
        if (!b) EndGangWar(0);
    }
    g_9e2630 = b;
}

// ============================================================================
// Drafted functions (25 functions)
// ============================================================================

extern char* gPathNodes[];                       // 0x9e7294 (ThePaths +0x804): 0x1c-byte nodes per area
extern unsigned char gClockHours_bfd4c7_d;      // 0xbfd4c7
extern unsigned char gClockMinutes_bfd4c6_d;    // 0xbfd4c6
extern unsigned char gClockDay_bfd4c3_d;        // 0xbfd4c3
extern int g_9e22a0_d;                          // 0x9e22a0
extern float g_bfc52c_d;                        // 0xbfc52c
extern int g_945d98_d[];                        // 0x945d98
extern short g_c9c018_d[];                      // 0xc9c018
extern int g_9e2660_d;                          // 0x9e2660
extern unsigned char* g_9e262c_d;               // 0x9e262c
extern float g_9e2620_d;                        // 0x9e2620
extern unsigned char g_944164_d[];              // 0x944164
extern unsigned char g_944170_d[];              // 0x944170
extern unsigned char g_94417c_d[];              // 0x94417c
extern int g_9e25f0_d;                          // 0x9e25f0
extern CEntity* g_9e25c8_d;                     // 0x9e25c8 the entity 0x42d630 makes from a car model (offsets: raw, see the use)
extern CVector g_9e2648_d;                      // 0x9e2648
extern short gZonesCoords_c309b0_d[];           // 0xc309b0

extern float gConst_8a2014_d;      // 0x8a2014
extern float gConst_8a3010_d;      // 0x8a3010
extern double gConst_8a3058_d;     // 0x8a3058
extern double gConst_8a3050_d;     // 0x8a3050
extern float gConst_8a1f80_d;      // 0x8a1f80
extern double gConst_8a1d30_d;     // 0x8a1d30
extern double gConst_8a1e08_d;     // 0x8a1e08
extern double gConst_8a3060_d;     // 0x8a3060
extern float gConst_8bae28_d;      // 0x8bae28
extern double gConst_8a2310_d;     // 0x8a2310
extern float gConst_8a23c0_d;      // 0x8a23c0
extern float gConst_8a1f30_d;      // 0x8a1f30
extern float gConst_8a30e4_d;      // 0x8a30e4
extern double gConst_8a22b0_d;     // 0x8a22b0
extern double gConst_8a1f40_d;     // 0x8a1f40
extern float gConst_8a2230_d;      // 0x8a2230
extern double gConst_8a30d0_d;     // 0x8a30d0
extern float gConst_8a30c8_d;      // 0x8a30c8
extern double gConst_8a30c0_d;     // 0x8a30c0
extern float gConst_8a24c8_d;      // 0x8a24c8
extern float gConst_8a30f0_d;      // 0x8a30f0
extern double gConst_8a1ed8_d;     // 0x8a1ed8
extern float gConst_8a1bc4_d;      // 0x8a1bc4
extern double gConst_8a30e8_d;     // 0x8a30e8
extern float gConst_8a1fa0_d;      // 0x8a1fa0
extern double gConst_8a30a8_d;     // 0x8a30a8
extern const char gStr_8a30a0_d[]; // 0x8a30a0 "CODEGW1"
extern double gConst_8a3100_d;     // 0x8a3100
extern float gConst_8a30fc_d;      // 0x8a30fc

void WorldRemove(void*);                                                   // 0x57c480
void Func_5bc1d0(int ped, char keepFatMuscle);                                              // 0x5bc1d0
void StreamingDisableTimer();                                                        // 0x57a8b0
float Func_57a4c0(CVector);                                                // 0x57a4c0
void* RwCameraSetFarClipPlane(int, float);                                             // 0x822ab0
void RemoveRequestedModels();                                                        // 0x40f6e0
void DeleteRwObjectsAwayFrom(void*);                                                   // 0x409580
void Func_407d60();                                                        // 0x407d60
void Func_54c670(int);                                                     // 0x54c670
void Func_56be00(void*, float, int);                                       // 0x56be00
void StreamingEnableTimer();                                                        // 0x57a920
void IncrementStat_572cd0(unsigned short stat, float v);                                              // 0x572cd0
void SetTimeOfDay(unsigned int, unsigned int, unsigned int);                // 0x53b260
void PassTime(int);                                                     // 0x459580
// GetWeaponInfo_7771e0 (0x7771e0) is declared in Weapon.h                                        // 0x7771e0
void __stdcall Call_573df0_d();                                              // 0x573df0 CBranchBulkView::Func_573df0 (never reads ecx: a plain stdcall)
void DeleteRwObjectsNotInArea(int);                                                     // 0x409870
void Func_44d000();                                                        // 0x44d000
void Func_4a0db0();                                                        // 0x4a0db0
void WorldAdd(void*);                                                   // 0x57c410
void Func_5951b0();                                                        // 0x5951b0
void StreamZonePeds(void*);                                                   // 0x40b0e0
void Func_578940(char);                                                    // 0x578940
void Func_740290();                                                        // 0x740290
void Func_5bc2b0(char* ped);                                                   // 0x5bc2b0
void Func_724300();                                                        // 0x724300
void InitRandomOrder(int);                                                     // 0x422900
int GetRandomOrderItem(int);                                                      // 0x422930
float Func_586140(CZone* a, CZone* b);                                           // 0x586140
int DraftCall_00853e0c();                                                         // 0x853e0c
int _ftol2_sse();                                                         // 0x853e30
int SetCoordBlip(unsigned char type, CVector pos, int unused, unsigned char display, const char* name); // 0x5a09f0 (the original pushes a 5th argument here, the script name; the callee never reads it)
void SetBlipSprite(int handle, char v);                                                // 0x5a0f50
void* Call_639c00_d(int);                                                    // 0x639c00
void RequestModel_408b00(int id, int flags);                                                                                          // 0x408b00
char FindSpawnPoint(float, float, float, float, float, float, int, float, float, void*, void*, void*, void*, int, int); // 0x425a60
float GroundZ(float, float, float, int, int);                                                                    // 0x582a50
float RandomFloat(float, float);                                                                                     // 0x41cc40
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName);                                                           // 0x5a0b70
void ChangeBlipScale(int, int);                                                                                          // 0x5a0ea0
void ChangeBlipColour(int, unsigned int);                                                                                 // 0x5a0c80
void GenerateNewOne(float, float, float, unsigned short, int, int, int, int, int);                                      // 0x45b650
int Func_632290(int);                                                                                                // 0x632290
void* Draft_42d630(int modelIndex, float x, float y, float z);                                                                           // 0x42d630
char Func_4317b0_41e(char*, CVector*, int, int);                                                                       // 0x4317b0
void SetUpCarOccupants(int, int, int, int, int, int);                                                                      // 0x422980
unsigned GetPedTypeBit(int);                                                                                           // 0x6251d0
int CreateCar(int, float, float, float, int);                                                                      // 0x434170
unsigned char* GetZoneInfo(CVector*, CZone**);                                                                        // 0x585e90

void Func_73b830(); // 0x73b830

// 0x444030
void Remove2ndPlayerIfPresent() {
    if (gPlayerInfos[1].m_ped != 0) {
        gPlayerInfos[1].m_ped->GetPad()->Func_550510(1); // one expression: the 1 is pushed before the first call
        WorldRemove((void*)gPlayerInfos[1].m_ped);
        if (gPlayerInfos[1].m_ped != 0) {
            ((void(__thiscall*)(void*, int))(*(void***)gPlayerInfos[1].m_ped)[0])((void*)gPlayerInfos[1].m_ped, 1);
        }
        gPlayerInfos[1].m_ped = 0;
        Func_5bc1d0((int)(intptr_t)gPlayerInfos[0].m_ped, 0);
        *(unsigned int*)((char*)gPlayerInfos[0].m_ped + 0x474) &= 0xe7ffffffu;
    }
    g_9146a8 = 2;
}

// 0x4440c0
void SortOutStreamingAndMemory(CVector* pos, float heading) {
    StreamingDisableTimer();
    float f = Func_57a4c0(*pos);
    RwCameraSetFarClipPlane(((int)(intptr_t)g_bfcd9c), f);
    RemoveRequestedModels();
    DeleteRwObjectsAwayFrom(pos);
    Func_407d60();
    Func_54c670(1);
    LoadSceneCollision(pos);
    Func_56be00(pos, heading, 0x20);
    LoadScene_40fd60(pos);
    StreamingEnableTimer();
}

// 0x444150
void CGameLogic_PassTime(int minutes) {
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
            IncrementStat_572cd0(0x86, 1.0f);
            addDays--;
        } while (addDays != 0);
    }
    SetTimeOfDay(hours, mins, day);
    PassTime(minutes * 1000);
}

// 0x444ac0
void RestorePedsWeapons(char* ped) {
    ((CPlayerPed*)ped)->RemoveAllWeapons();
    CWeapon* slot = gSavedWeapons;
    do {
        int info1 = (int)(intptr_t)GetWeaponInfo_7771e0(slot->type, 1);
        int model1 = *(int*)(info1 + 0xc);
        int info2 = (int)(intptr_t)GetWeaponInfo_7771e0(slot->type, 1);
        int model2 = *(int*)(info2 + 0x10);
        if ((model1 == -1 || gStreamingInfo[model1].loadState == 1) &&
            (model2 == -1 || gStreamingInfo[model1].loadState == 1)) {
            ((CPed*)ped)->GiveWeapon(slot->type, slot->total, 1);
        }
        slot++;
    } while ((intptr_t)slot < (intptr_t)(gSavedWeapons + 13));
}

// 0x444e10
void RestorePlayerStuffDuringResurrection(int* ped, float x, float y, float z, float heading) {
    if (gGameLogicState == 2) {
        gCamera.RestoreWithJumpCut(0, 0, 0);
        gCamera.Fade(0.5f, 1);
    }
    gGameLogicState = 0;
    *(unsigned short*)((char*)CPad::GetPad(0) + 0x10e) &= 0xfeff;
    if (*(float*)&ped[0x150] <= 0.0f) {
        Call_573df0_d();
    }
    CPlayerInfo* info = ((CPlayerPed*)ped)->Func_626c50();
    unsigned char maxHealth = info->m_nMaxHealth;
    ped[7] |= 0x80;
    ped[0x11b] &= 0xefffffff;
    ped[0x10] &= 0xdfffffff;
    ped[0x1d4] = 0;
    *(float*)&ped[0x150] = (float)maxHealth;
    ped[0x152] = 0;
    *(unsigned char*)(ped[0x120] + 0x40) = 0;
    *(unsigned char*)(ped[0x120] + 0x41) = 0;
    Func_73b830(); // a free function (no this): the view only left the ped in ecx
    *(unsigned char*)(ped[0x120] + 0x42) = 0;
    ((CPlayerPed*)ped)->Func_626cd0();
    ((CPlayerPed*)ped)->Func_6271c0();
    unsigned char* fire = (unsigned char*)ped[0x1cc];
    if (fire != 0) {
        *fire &= 0xfd;
        ((CFire*)fire)->Func_549220();
        ped[0x1cc] = 0;
    }
    ((CPed*)ped)->m_audio.TurnOffJetPack(); // this = ped + 0x138
    ped[0x11b] &= 0xfffffeff;
    if (ped[0x163] != 0) {
        ((CEntity*)(intptr_t)ped[0x163])->CleanUpOldReference((CEntity**)&ped[0x163]);
    }
    ped[0x163] = 0;
    // 0x57b510 (same code as 0x57b490) on the player data's wanted record, 0 without player data
    CPlayerPedData* playerData = ((CPed*)ped)->m_playerData;
    (playerData ? playerData->m_pWanted : 0)->Func_57b510();
    ((CPed*)ped)->Func_5fadf0();
    ((CPlayerInfo*)info)->Func_561590(0, 1e+04f);
    ped[7] &= 0xfffff7ff;
    ((CPlayerPed*)ped)->ClearWeaponTarget();
    ((CPlayerPed*)ped)->SetInitialState(0);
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
        ((CMatrix*)(intptr_t)ped[5])->SetRotateZOnly(rad);
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    ClearSpaceForMissionEntity_48bfe0(&pos, (CEntity*)ped);
    Func_583470(&pos, 4e+03f, true);
    ((CPed*)ped)->ResetTurnSpeed();
    *((unsigned char*)ped + 0x2f) = 0;
    ped[0x1e3] = 0;
    g_9e22a0_d = 0;
    gCurrArea = 0;
    g_c9d00e_d = 0;
    DeleteRwObjectsNotInArea(0);
    gCamera.SetCameraDirectlyBehindForFollowPed();
    gCamera.Func_518230();
    Func_568dc0();
    Func_44d000();
    SetStatValue(0xb0, 0.0f);
    Func_4a0db0();
    WorldRemove(ped);
    WorldAdd(ped);
    Func_5951b0();
    StreamZonePeds(&pos);
    g_cdb201_d = 0;
    Func_578940(0);
    Func_740290();
    if (*(int*)(*(int*)(ped[0x120] + 4) + 0x24) == 0) {
        Func_5bc2b0((char*)ped);
    } else {
        ((CClothes*)(intptr_t) * (int*)(ped[0x120] + 4))->Func_5bbec0(0, 0, 0x11); // this = the player data's clothes (+0x4)
        Func_5bc1d0((int)(intptr_t)ped, 0);
    }
    CAudioZones::Update(1, x, y, z);
    AudioEngine.StopPoliceScanner(1); // the original passes ecx = 0x93c998 (AudioEngine), not gCamera
    Func_724300();
    g_bfc52c_d = 99999.9f;
}

// 0x445170
void SetUpSkip(CVector pos, float heading, unsigned char flag, char* veh, char arg7) {
    if (gGameLogicState == 2) {
        gCamera.RestoreWithJumpCut(0, 0, 0);
        gCamera.Fade(g_8a1e20, 1);
    }
    gGameLogicState = 0;
    *(unsigned short*)((char*)CPad::GetPad(0) + 0x10e) &= 0xfeff;
    gSkipHeading_9e235c = heading;
    gGameLogicState = flag ? 4 : 1;
    gSkipPos_9e2374 = pos;
    gSkipTimer_9e2354 = gTimeMs;
    gSkipVehicle_9e2350_4442 = (CEntity*)veh;
    if (veh != 0) {
        ((CEntity*)veh)->RegisterReference(&gSkipVehicle_9e2350_4442);
    }
    g_9e2305_445 = arg7;
}

// 0x4457c0
void ResetStuffUponResurrection() {
    unsigned int idx = gPlayerIndex;
    CPlayerInfo* me = &gPlayerInfos[idx];
    ClearPrints(false);
    Func_4256c0();
    CVector tmp;
    Func_583470(me->GetPos(&tmp), gConst_8a3010_d, true);
    CGameLogic_PassTime(0x2d0);
    int ped = (int)(intptr_t)me->m_ped;
    CVector* p = PosOf_445((char*)ped);
    float headingDeg = *(float*)(ped + 0x558) * g_8a2b68 / g_8a1fa8;
    CVector pos = *p;
    RestorePlayerStuffDuringResurrection((int*)ped, pos.x, pos.y, pos.z, headingDeg);
    int ped2 = (int)(intptr_t)me->m_ped;
    float h = HeadingInline_445((CPlaceable*)ped2);
    CVector* p2 = PosOf_445((char*)ped2);
    SortOutStreamingAndMemory(p2, h);
    g_bfc574 = 0.0f;
    gCamera.Func_5186d0(0, 0, 0, 0, 0);
    ((CPad*)(char*)CPad::GetPad(0))->Func_550510(0);
    Func_568dc0();
    g_9e0c00 = 10;
    g_c9bd1f = 10;
    *(unsigned short*)((char*)CPad::GetPad(gPlayerIndex) + 0x10e) = 0;
    ((CPlayerPed*)ped2)->RemoveAllWeapons();
    g_9e2307 = 0;
    g_9e2360 = 0;
}

// 0x446850
bool PedStreamedInForThisGang(int gang) {
    int group = g_945d98_d[gang * 3];
    int count = g_c9c018_d[group];
    int i = 0;
    if (count > 0) {
        unsigned short* models = gPedGroupModels[group];
        do {
            if (gStreamingInfo[*models].loadState == 1) {
                return true;
            }
            i++;
            models++;
        } while (i < count);
    }
    return false;
}

// 0x4468b0
bool PickStreamedInPedForThisGang(int gang, unsigned int* outModel) {
    int group = g_945d98_d[gang * 3];
    int count = (int)g_c9c018_d[group];
    int i = 0;
    if (count > 0) {
        int cur = g_9e2660_d;
        do {
            cur = (cur + 1) % count;
            unsigned int model = gPedGroupModels[group][cur];
            *outModel = model;
            if (gStreamingInfo[model].loadState == 1) {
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
bool PickZoneToAttack() {
    InitRandomOrder(g_c30934);
    for (int i = 0; i < (int)g_c30934; i++) {
        int zoneIdx = GetRandomOrderItem(i);
        unsigned short zi = *(unsigned short*)gZones[zoneIdx];
        if (zi != 0) {
            unsigned char* info = (unsigned char*)((char(*)[0x11])&gZoneInfos)[zi];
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
                            unsigned char* targetInfo = (unsigned char*)((char(*)[0x11])&gZoneInfos)[(unsigned short)coords[6]];
                            if (targetInfo[1] > 15) {
                                float distZones = Func_586140(&gNavigZones_c309a0[zoneIdx], (CZone*)(coords - 8));
                                if (distZones < 1e+01f) {
                                    g_9e262c_d = targetInfo;
                                    g_9e2624_446 = (info[2] < info[0]) ? 0 : 2;
                                    g_9e2628_4495 = (CZone*)(coords - 8);
                                    gAttackPos_9e2654.x = (float)((int)coords[3] + (int)coords[0]) * (float)0.5;
                                    gAttackPos_9e2654.y = (float)((int)coords[4] + (int)coords[1]) * (float)0.5;
                                    gAttackPos_9e2654.z = 1e+01f;
                                    CVector tmp;
                                    CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&tmp, -1));
                                    float dx = gAttackPos_9e2654.x - p->x;
                                    float dy = gAttackPos_9e2654.y - p->y;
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
unsigned int CalculateTimeTillNextAttack() {
    int r = DraftCall_00853e0c();
    float f = (float)(r / g_8a1f20);
    f = (float)(f * gConst_8a1e08_d + g_8a23c8);
    double v = f * gConst_8a3060_d;
    return (unsigned int)v;
}


// 0x446f50
void CheerVictory() {
    CPed* flag = 0;
    CPed* ped = (CPed*)(char*)FindPlayerPed(-1);
    // the ped's group record (ped->m_playerData->group index) gives the out-param ped
    gPedGroups[ped->m_playerData->m_nPlayerGroup].Func_616ae0(&flag);
    if (flag != 0) {
        if (_stricmp(g_9e2628_4495->name, "CHC") == 0) {
            flag->Say(0xd0, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "LFL") == 0) {
            flag->Say(0xd1, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "EBE") == 0) {
            flag->Say(0xd2, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "ELS") == 0) {
            flag->Say(0xd3, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "JEF") == 0) {
            flag->Say(0xd4, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "GLN") == 0) {
            flag->Say(0xd5, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "IWD") == 0) {
            flag->Say(0xd6, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "GAN") == 0) {
            flag->Say(0xd7, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "LMEX") == 0) {
            flag->Say(0xd8, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "LIND") == 0) {
            flag->Say(0xd9, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "PLS") == 0) {
            flag->Say(0xda, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(g_9e2628_4495->name, "SUN") == 0) {
            flag->Say(0xdb, 0, 1.0f, 0, 0, 0);
        }
    }
}

// 0x447220
void StartDefensiveGangWar() {
    if (PickZoneToAttack()) {
        g_9e2620_d = g_9e263c;
        SetHelpMessage(gText.Get("GW_ATK"), 1, 0, 1);
        g_9e25ec = 1;
        CVector tmp;
        CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&tmp, -1));
        CVector d; // 12 bytes in the original frame (z unused)
        d.x = p->x - gAttackPos_9e2654.x;
        d.y = p->y - gAttackPos_9e2654.y;
        float dist = d.x * d.x + d.y * d.y;
        dist = (float)sqrt(dist);
        g_9e25e4_4495 = (int)(dist * g_8a1c20 + gConst_8a30a8_d);
        unsigned int color =
            (((unsigned int)g_944164_d[g_9e2624_446] << 24) |
             ((unsigned int)g_944170_d[g_9e2624_446] << 16) |
             ((unsigned int)g_94417c_d[g_9e2624_446] << 8) |
             0xffu);
        g_9e2638_4495 = SetCoordBlip(4, gAttackPos_9e2654, 2, color, gStr_8a30a0_d);
        int sprite;
        switch (g_9e2624_446) {
            case 0: sprite = 0x3b; break;
            case 2:
            case 4: sprite = 0x3c; break;
            case 3: sprite = 0x3a; break;
            default: sprite = 0x13; break;
        }
        SetBlipSprite(g_9e2638_4495, sprite);
        g_9e2632 = 0;
        g_9e262c_d[0xf] = (g_9e262c_d[0xf] & 0xdf) | 0x40;
        g_9e262c_d[0xb] = 0xff;
        g_9e262c_d[0xc] = 0;
        g_9e262c_d[0xd] = 0;
        g_9e262c_d[0xe] = 0xa0;
        return;
    }
    int t = (int)CalculateTimeTillNextAttack();
    g_9e25e8_449 = (float)t;
    if (t < 0) {
        g_9e25e8_449 += gBranchDraft_8a1ef8;
    }
}

// 0x4473c0
void Func_4473c0() {
    ObjectPool<CPed>* pool = gPedPool;
    int i = pool->size;
    while (i != 0) {
        i--;
        if (!(((unsigned char*)pool->flags)[i] & 0x80)) {
            char* ped = ((char*)pool->objects) + i * 0x7c4;
            if (ped && !((CPed*)ped)->IsPlayer()) {
                int pedType = *(int*)(ped + 0x598);
                if (pedType == 4 || pedType == 5) {
                    int task = (int)(intptr_t)((CPed*)ped)->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x390);
                    if (task != 0) {
                        *(int*)(task + 0xc) = 7;
                    }
                }
            }
        }
    }
}

// 0x447440
void TellGangMembersTo(int mode) {
    ObjectPool<CPed>* pool = gPedPool;
    int i = pool->size;
    while (i != 0) {
        i--;
        if (!(((unsigned char*)pool->flags)[i] & 0x80)) {
            char* ped = ((char*)pool->objects) + i * 0x7c4;
            if (ped && !((CPed*)ped)->IsPlayer()) {
                int pedType = *(int*)(ped + 0x598);
                if (pedType < 7 || pedType > 0x10 || pedType == 8) {
                    continue;
                }
                if (mode == 0) {
                    char* player = (char*)FindPlayerPed(-1);
                    CTask* task = new CTaskComplexKillPedOnFoot((CPed*)player, -1, 0, 0, 0, 2);
                    CEventScriptCommand ev(3, task, false);
                    ((CEventGroup*)(*(char**)(ped + 0x47c) + 0x68))->Add(&ev, 0);
                } else if (mode == 1) {
                    if ((*(unsigned int*)(ped + 0x46c) & 0x100) != 0) {
                        char* veh = *(char**)(ped + 0x58c);
                        if (((CVehicle*)veh)->Func_70bcd0((CPed*)ped)) {
                            CTask* task = new CTaskComplexCarDriveWander((CVehicle*)veh, 0, gConst_8a1f80_d);
                            CEventScriptCommand ev(3, task, false);
                            ((CEventGroup*)(*(char**)(ped + 0x47c) + 0x68))->Add(&ev, 0);
                            continue;
                        }
                        if ((*(unsigned int*)(ped + 0x46c) & 0x100) != 0) {
                            CTask* task = new CTaskSimpleCarDrive((CVehicle*)veh, 0, 0);
                            CEventScriptCommand ev(3, task, false);
                            ((CEventGroup*)(*(char**)(ped + 0x47c) + 0x68))->Add(&ev, 0);
                            continue;
                        }
                    }
                    CTask* task = new CTaskComplexWanderGang(4, (unsigned char)RandomRange(0, 8), 5000, 1, gConst_8bae28_d);
                    CEventScriptCommand ev(3, task, false);
                    ((CEventGroup*)(*(char**)(ped + 0x47c) + 0x68))->Add(&ev, 0);
                }
            }
        }
    }
}

// 0x4476d0
bool CreateAttackWave(int difficulty, int wave) {
    CVector playerPos;
    ((CVector*)FindPlayerCoors_560ce0((float*)&playerPos, -1));
    char* playerPed = (char*)FindPlayerPed(-1);
    if (gCurrArea != 0 || playerPos.z > (float)950.0) {
        return false;
    }
    float margin = (float)20.0;
    if (!gPaths.ArePathsLoaded(playerPos.x - margin, playerPos.x + margin, playerPos.y - margin, playerPos.y + margin)) {
        return false;
    }
    int gang1 = g_9e2624_446;
    if (!PedStreamedInForThisGang(gang1)) {
        RequestModel_408b00(gPedGroupModels[g_945d98_d[gang1 * 3]][0], 8);
        gang1 = g_9e2624_446;
    }
    int gang2 = g_9e25f0_d;
    if (gang1 != gang2 && !PedStreamedInForThisGang(gang2)) {
        RequestModel_408b00(gPedGroupModels[g_945d98_d[gang2 * 3]][0], 8);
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
    if (gStreamingInfo[model1].loadState != 1 || gStreamingInfo[model2].loadState != 1) {
        RequestModel_408b00(model1, 0);
        RequestModel_408b00(model2, 0);
        return false;
    }
    if (!PedStreamedInForThisGang(g_9e2624_446) || !PedStreamedInForThisGang(g_9e25f0_d)) {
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
            if (FindSpawnPoint(playerPos.x, playerPos.y, playerPos.z, 1.0f, 0, -1.0f, 1,
                              5e+01f, 5e+01f, &cand, nodeA, nodeB, &tmpNode, 0, 1)) {
                if (!gCamera.IsSphereVisible(&cand, 7.0f)) {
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
            perp.Normalise();
            float step = (float)1.2000000476837158;
            perp.x *= step;
            perp.y *= step;
            perp.z *= step;
            int count = _ftol2_sse();
            if (g_9e2631 != 0) count = 2;
            if (difficulty == 5) count = 10;
            if (count > 0) {
                int offset = (count / 2) * -2;
                for (int k = 0; k < count; k++, offset += 2) {
                    CVector pos;
                    pos.x = (float)offset * perp.x + spawnPos.x +
                            (((float)DraftCall_00853e0c() / (float)32767.0) * (float)3.0 - (float)1.5);
                    pos.y = (float)offset * perp.y + spawnPos.y +
                            (((float)DraftCall_00853e0c() / (float)32767.0) * (float)3.0 - (float)1.5);
                    pos.z = (float)offset * perp.z + spawnPos.z;
                    unsigned int pedModel = 0;
                    if (PickStreamedInPedForThisGang(curGang, &pedModel)) {
                        pos.z = GroundZ(pos.x, pos.y, pos.z + (float)2.0, 0, 0) + (float)1.2999999523162842;
                        char* newPed = (char*)new CCivilianPed(g_9e2624_446 + 7, pedModel); // CPed::operator new (0x600990)
                        ((CPed*)newPed)->SetPosnV(&pos);
                        ((CPed*)newPed)->SetCharCreatedBy(2);
                        WorldAdd(newPed);
                        CTask* task = new CTaskComplexKillPedOnFoot((CPed*)playerPed, -1, 0, 0, 0, 2);
                        CEventScriptCommand ev(3, task, false);
                        ((CEventGroup*)(*(char**)(newPed + 0x47c) + 0x68))->Add(&ev, false);
                        int chosenWeap = (RandomFloat(-0.3f, 1.3f) <= g_9e2620_d) ? weap2 : weap1;
                        ((CPed*)newPed)->GiveWeapon(chosenWeap, 5000, 0);
                        ((CPed*)newPed)->SetCurrentWeapon(chosenWeap);
                        *(unsigned int*)(newPed + 0x474) |= 0x3000u;
                        *(unsigned char*)(newPed + 0x71a) = (unsigned char)(int)(g_9e2620_d * (float)25.0 + (float)70.0);
                        *(float*)(newPed + 0x544) = 1.2e+02f;
                        *(float*)(newPed + 0x540) = 1.2e+02f;
                        int poolIdx = (int)(newPed - ((char*)gPedPool->objects)) / 0x7c4;
                        unsigned int color =
                            (((unsigned int)g_944164_d[curGang] << 24) |
                             ((unsigned int)g_944170_d[curGang] << 16) |
                             ((unsigned int)g_94417c_d[curGang] << 8) |
                             0xffu);
                        int blip = SetEntityBlip(2, (int)((unsigned char*)gPedPool->flags)[poolIdx] + (poolIdx << 8), color, 2, "CODEGW2");
                        ChangeBlipScale(blip, 2);
                        ChangeBlipColour(blip, color);
                        spawnedAny = true;
                    }
                }
            }
            CVector pickupPos = spawnPos;
            pickupPos.x += ((float)DraftCall_00853e0c() / (float)32767.0) * (float)4.0 - (float)2.0;
            pickupPos.y += ((float)DraftCall_00853e0c() / (float)32767.0) * (float)4.0 - (float)2.0;
            pickupPos.z = GroundZ(pickupPos.x, pickupPos.y, pickupPos.z + (float)1.0, 0, 0) + (float)0.75;
            if ((wave == 0 || wave == 1) && side == 0) {
                unsigned short pickupModel = (wave == 0) ? gModel_93fe50 : gModel_93fe48;
                GenerateNewOne(pickupPos.x, pickupPos.y, pickupPos.z, pickupModel, 5, 0, 0, 0, 0);
            } else if (wave == 2) {
                unsigned short pickupModel = (side == 0) ? gModel_93fe50 : gModel_93fe48;
                GenerateNewOne(pickupPos.x, pickupPos.y, pickupPos.z, pickupModel, 5, 0, 0, 0, 0);
            }
        }
    }

    if (spawnedAny) {
        if (g_9e2631 == 0 && g_9e25c8_d == 0) {
            int carModel = Func_632290(g_9e2624_446);
            if (carModel >= 0 && gStreamingInfo[carModel].loadState == 1) {
                CVector p;
                ((CVector*)FindPlayerCoors_560ce0((float*)&p, -1));
                g_9e25c8_d = (CEntity*)Draft_42d630(carModel, p.x, p.y, p.z);
                if (g_9e25c8_d != 0) {
                    g_9e25c8_d->RegisterReference(&g_9e25c8_d);
                    CVector p2;
                    // sic: the original pushes only these two of the four arguments (the callee reads the other two off the caller's stack)
                    Func_4317b0_41e((char*)g_9e25c8_d, ((CVector*)FindPlayerCoors_560ce0((float*)&p2, -1)), 0, 0);
                    *((unsigned char*)g_9e25c8_d + 0x42d) |= 8;
                    *((unsigned char*)g_9e25c8_d + 0x3ba) = 0x3d;
                    *((unsigned char*)g_9e25c8_d + 0x3d0) = 10;
                    *(char**)((char*)g_9e25c8_d + 0x41c) = (char*)FindPlayerPed(-1);
                    *((unsigned char*)g_9e25c8_d + 0x3b9) = 2;
                    *((unsigned char*)g_9e25c8_d + 0x36) = (*((unsigned char*)g_9e25c8_d + 0x36) & 7) | 0x18;
                    *((unsigned char*)g_9e25c8_d + 0x42c) |= 0x40;
                    *((unsigned char*)g_9e25c8_d + 0x3dd) = 0x1e;
                    SetUpCarOccupants((int)(intptr_t)g_9e25c8_d, g_9e2624_446 + 0xe, 1, 0, 0, 1);
                    if (*(int*)((char*)g_9e25c8_d + 0x460) != 0) {
                        ((CPedIntelligence*)(intptr_t) * (int*)((char*)g_9e25c8_d + 0x460))->SetPedDecisionMakerType(-1);
                    }
                    for (int seat = 0; seat < 8; seat++) {
                        char* pass = *(char**)((char*)g_9e25c8_d + 0x464 + seat * 4);
                        if (pass != 0) {
                            ((CPed*)pass)->SetPendingWeapon(0x1c, 0x5dc);
                            ((CPed*)pass)->SetCurrentWeapon(0x1c);
                            CTask* task = new CTaskSimpleGangDriveBy((CEntity*)(char*)FindPlayerPed(-1), 0, 1e+02f, 0x32, 8, (char)(~seat & 1));
                            CEventScriptCommand ev(3, task, false);
                            ((CEventGroup*)(*(char**)(pass + 0x47c) + 0x68))->Add(&ev, false);
                        }
                    }
                    char* driver = *(char**)((char*)g_9e25c8_d + 0x460);
                    int poolIdx = (int)(driver - ((char*)gPedPool->objects)) / 0x7c4;
                    unsigned int color =
                        (((unsigned int)g_944164_d[curGang] << 24) |
                         ((unsigned int)g_944170_d[curGang] << 16) |
                         ((unsigned int)g_94417c_d[curGang] << 8) |
                         0xffu);
                    int blip = SetEntityBlip(2, (int)((unsigned char*)gPedPool->flags)[poolIdx] + (poolIdx << 8), color, 2, "CODEGW3");
                    ChangeBlipScale(blip, 3);
                    ChangeBlipColour(blip, color);
                    *(unsigned int*)(driver + 0x474) |= 0x2000u;
                }
            }
        }
        return true;
    }
    return false;
}

// 0x448290
bool CreateDefendingGroup() {
    int gang = g_9e2624_446;
    if (!PedStreamedInForThisGang(gang)) {
        RequestModel_408b00(gPedGroupModels[g_945d98_d[gang * 3]][0], 8);
        return false;
    }
    if (!gPaths.ArePathsLoaded(gAttackPos_9e2654.x, gAttackPos_9e2654.x, gAttackPos_9e2654.y, gAttackPos_9e2654.y)) {
        return false;
    }
    unsigned int nodeAddr = 0;
    // this = gPaths (0x9e6a90; the view had the node table 0x9e7294 here)
    unsigned int* res = (unsigned int*)gPaths.FindNodeClosestToCoors((int*)&nodeAddr, gAttackPos_9e2654, 0, 4e+02f, 0, 0, 0, 0, 1);
    unsigned int packed = *res;
    if ((short)packed == -1) {
        return false;
    }
    int nodePtr = (int)(intptr_t)gPathNodes[packed & 0xffff] + (int)(packed >> 16) * 0x1c;
    float scale = (float)0.125;
    CVector nodePos;
    nodePos.x = (float)(int)*(short*)(nodePtr + 8) * scale;
    nodePos.y = (float)(int)*(short*)(nodePtr + 10) * scale;
    nodePos.z = (float)(int)*(short*)(nodePtr + 12) * scale;

    CVector playerPos;
    ((CVector*)FindPlayerCoors_560ce0((float*)&playerPos, -1));
    float dx = nodePos.x - playerPos.x;
    float dy = nodePos.y - playerPos.y;
    if ((float)sqrt(dx * dx + dy * dy) <= 4e+01f) {
        return false;
    }

    int count = _ftol2_sse();
    for (int i = 0; i < count; i++) {
        unsigned int pedModel = 0;
        if (PickStreamedInPedForThisGang(g_9e2624_446, &pedModel)) {
            float angle = ((float)i * (float)6.2831854820251465) / (float)count;
            float rx = ((float)DraftCall_00853e0c() / (float)32767.0) * (float)3.0 + (float)2.0;
            float ry = ((float)DraftCall_00853e0c() / (float)32767.0) * (float)3.0 + (float)2.0;
            CVector pos;
            pos.x = rx * (float)sin((double)angle) + nodePos.x;
            pos.y = ry * (float)cos((double)angle) + nodePos.y;
            pos.z = GroundZ(pos.x, pos.y, nodePos.z + (float)2.0, 0, 0) + (float)1.0;
            char* newPed = (char*)new CCivilianPed(g_9e2624_446 + 7, pedModel); // CPed::operator new (0x600990)
            ((CPed*)newPed)->SetPosnV(&pos);
            *(float*)(newPed + 0x55c) = angle;
            *(float*)(newPed + 0x558) = angle;
            if (*(int*)(newPed + 0x14) == 0) {
                *(float*)(newPed + 0x10) = angle;
            } else {
                ((CMatrix*)(intptr_t) * (int*)(newPed + 0x14))->SetRotateZOnly(angle);
            }
            ((CPed*)newPed)->SetCharCreatedBy(2);
            WorldAdd(newPed);
            CTask* task = new CTaskComplexKillPedOnFoot((CPed*)(char*)FindPlayerPed(-1), -1, 0, 0, 0, 2);
            CEventScriptCommand ev(3, task, false);
            ((CEventGroup*)(*(char**)(newPed + 0x47c) + 0x68))->Add(&ev, false);
            *(unsigned char*)(newPed + 0x71a) = (unsigned char)(int)((float)90.0 - g_9e2620_d * (float)60.0);
            unsigned dm = GetPedTypeBit(0);
            ((CPed*)newPed)->m_acquaintance.SetAsAcquaintance(4, dm);
            int weap = 0x16;
            switch (i & 3) {
                case 0: weap = 0x16; break;
                case 1: weap = 0x1c; break;
                case 2: weap = 0x19; break;
                case 3: weap = 0x1d; break;
            }
            ((CPed*)newPed)->SetPendingWeapon(weap, 5000);
            ((CPed*)newPed)->SetCurrentWeapon(weap);
            *(unsigned int*)(newPed + 0x474) |= 0x3000u;
            int poolIdx = (int)(newPed - ((char*)gPedPool->objects)) / 0x7c4;
            unsigned int color =
                (((unsigned int)g_944164_d[g_9e2624_446] << 24) |
                 ((unsigned int)g_944170_d[g_9e2624_446] << 16) |
                 ((unsigned int)g_94417c_d[g_9e2624_446] << 8) |
                 0xffu);
            int blip = SetEntityBlip(2, (int)((unsigned char*)gPedPool->flags)[poolIdx] + (poolIdx << 8), color, 2, "CODEGW3");
            ChangeBlipScale(blip, 2);
            ChangeBlipColour(blip, color);
        }
    }

    for (int k = 1; k <= 3; k++) {
        unsigned int carNode = 0;
        gPaths.Func_4533f0(&carNode, gAttackPos_9e2654, 0, 1e+02f, 0, 0, k, 0, 1, 0); // this = gPaths (the view had 0x9e7294)
        int cNodePtr = (int)(intptr_t)gPathNodes[carNode & 0xffff] + (int)(carNode >> 16) * 0x1c;
        CVector cPos;
        cPos.x = (float)(int)*(short*)(cNodePtr + 8) * scale;
        cPos.y = (float)(int)*(short*)(cNodePtr + 10) * scale;
        cPos.z = (float)(int)*(short*)(cNodePtr + 12) * scale;
        CVector p;
        ((CVector*)FindPlayerCoors_560ce0((float*)&p, -1));
        float cdx = p.x - cPos.x;
        float cdy = p.y - cPos.y;
        if ((float)sqrt(cdx * cdx + cdy * cdy) > (float)25.0) {
            int carModel = Func_632290(g_9e2624_446);
            if (carModel >= 0 && gStreamingInfo[carModel].loadState == 1) {
                CVector dir = {cPos.y - nodePos.y, nodePos.x - cPos.x, 0.0f};
                dir.Normalise();
                int veh = CreateCar(carModel, cPos.x, cPos.y, cPos.z, 0);
                float* mat = *(float**)(veh + 0x14);
                mat[4] = dir.x;
                mat[5] = dir.y;
                mat[6] = dir.z;
                mat[0] = dir.y;
                mat[1] = -dir.x;
                mat[2] = 0.0f;
                ((CAutomobile*)(intptr_t)veh)->AutomobileSetup();
                *(unsigned char*)(veh + 0x428) &= 0xf7;
                ((CVehicle*)(intptr_t)veh)->Func_70ffe0(2);
                *(unsigned char*)(veh + 0x42d) |= 8;
            }
        }
    }

    CVector pickupPos = nodePos;
    pickupPos.x += ((float)DraftCall_00853e0c() / (float)32767.0) * (float)4.0 - (float)2.0;
    pickupPos.y += ((float)DraftCall_00853e0c() / (float)32767.0) * (float)4.0 - (float)2.0;
    pickupPos.z = GroundZ(pickupPos.x, pickupPos.y, pickupPos.z + (float)1.0, 0, 0) + (float)0.75;
    unsigned short pickupModel = (DraftCall_00853e0c() & 1) ? gModel_93fe50 : gModel_93fe48;
    GenerateNewOne(pickupPos.x, pickupPos.y, pickupPos.z, pickupModel, 5, 0, 0, 0, 0);
    return true;
}

// 0x448a30
bool AttackWaveOvercome() {
    ObjectPool<CPed>* pool = gPedPool;
    int i = pool->size;
    int alive = 0;
    int nearCount = 0;
    while (i != 0) {
        i--;
        if (!(((unsigned char*)pool->flags)[i] & 0x80)) {
            char* ped = ((char*)pool->objects) + i * 0x7c4;
            if (ped && (*(unsigned int*)(ped + 0x474) & 0x1000)) {
                int state = *(int*)(ped + 0x530);
                if (state == 0x37 || state == 0x36) {
                    *(unsigned int*)(ped + 0x474) &= 0xffffefffu;
                    ((CPed*)ped)->SetCharCreatedBy(1);
                } else {
                    alive++;
                    CVector* pPos = PosOf_445(ped);
                    CVector playerPos;
                    CVector* pp = ((CVector*)FindPlayerCoors_560ce0((float*)&playerPos, -1));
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
bool MakePlayerGainInfluenceInZone(float factor) {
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
        IncrementStat_572cd0(0xea, 1.0f);
    return remaining == 0;
}

// 0x448e50
void StrengthenPlayerInfluenceInZone(int amount) {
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
            IncrementStat_572cd0(0xea, 1.0f);
    }
}

// 0x448ed0
void MakeEnemyGainInfluenceInZone(int gang, char amount) {
    unsigned char* z = g_9e262c_d;
    int ours = z[1];
    bool wasOurs = ours != 0 && ours >= z[2] + z[0];
    if (z[0] + (z[2] + ours) != 0) {
        g_9e262c_d[gang] += amount;
        g_9e262c_d[1] = g_9e262c_d[1]; // sic: self-assign in the original
        if (wasOurs) {
            int n = g_9e262c_d[1];
            if (n == 0 || n < g_9e262c_d[2] + g_9e262c_d[0])
                IncrementStat_572cd0(0xeb, 1.0f);
        }
    }
}

// 0x448f50
void StartOffensiveGangWar() {
    CVector tmp;
    CVector* p = ((CVector*)FindPlayerCoors_560ce0((float*)&tmp, -1));
    g_9e2648_d = *p;
    unsigned char* info = GetZoneInfo(&g_9e2648_d, &g_9e2628_4495);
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
        g_9e2600_4495 = gTimeMs;
        g_9e2604 = 1;
        Func_4473c0();
        g_9e25f8_4495 = (totalRival / 15 < 3) ? (totalRival / 15) : 2;
        if (Func_56f540(0xb5) < g_8a1d68) {
            if (g_9e263c < (float)g_8a2238) {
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
        TellGangMembersTo(0);
        info[0xf] = (info[0xf] & 0xdf) | 0x40;
        info[0xb] = 0xff;
        info[0xc] = 0;
        info[0xd] = 0;
        info[0xe] = 0xa0;
        g_9e25c8_d = 0;
    }
}

// 0x449300
void DoStuffWhenPlayerVictorious() {
    ReleasePedsInAttackWave(1, 0);
    ReleaseCarsInAttackWave();
    CheerVictory();
    g_9e2604 = 0;
    GangMessage_4495("GW_YRS", "GW_YRS");
    g_9e25fc = 0.0f;
    TellGangMembersTo(1);
    IncrementStat_572cd0(0x44, 45.0f);
    Func_585ee0(0);
    float nextTime = g_9e25e8_449 - (float)240000.0;
    if (nextTime <= (float)30000.0) {
        nextTime = 3e+04f;
    }
    g_9e25e8_449 = nextTime;
}

// 0x449ee0
void CAEAudioEntity::Func_449ee0() { this->~CAEAudioEntity(); }

// 0x449f30
void CAEAudioEntity::Func_449f30() { this->~CAEAudioEntity(); }
