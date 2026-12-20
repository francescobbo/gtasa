// Boundary: unproven: objmap low confidence; split by gang war and zone control by address (0x446750-0x449e50); name is a theme. gta-reversed addresses and names were not used as proof.
#include "Common.h"
#include <stdlib.h>
#include "rw_min.h"
#include "Maths.h"
#include "PlayerPed.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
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
#include "Camera.h"
#include "AudioZones.h"
#include "AudioEngine.h"
#include "PedIntelligence.h"
#include "Acquaintance.h"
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
#include "PathNode.h"
#include "ZoneInfo.h"
#include "PopCycleGroups.h"
#include "DataGlobalsC.h"
#include "RwCamera.h"
#include "Pools.h"
#include "World.h"
#include "Task.h"
#include "Pickups.h"
#include "GameLogic.h"
#include "TheScripts.h"
#include "GangWars.h"
extern char gCheatActive[0x5c]; // 0x9e0c58

// Unit 0x443e60-0x44a000 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): game-logic
// state (0x4441f0) and more.
CVector* FindPlayerCoors(CVector* out, int player);           // 0x560ce0
extern char gScriptCoopGameGoingOn;       // 0x9e2306
extern int gNumAfterDeathStartPoints;        // 0x9e230c


extern int gGameLogicState;  // 0x9e2358

extern char gbLARiots;                                                                                // 0xbffc14
bool TestSegments2D(float px, float py, float dx, float dy, float qx, float qy, float ex, float ey); // 0x412340

float GetStatValue(unsigned short stat); // 0x56f540
// game logic per frame (CGameLogic::Update-like; name unproven): two-player distance warnings, player
// wasted (state 1) / busted (state 2) / too far apart (3) / 4, then the respawn after the fade
extern char gCutsceneProcessing;                                                  // 0xbd6f3e
extern char gByte;                                                     // 0x9146a0 wasted costs money
extern char gPenaltyForArrestApplies;                                              // 0x9146a1 busted costs money
extern char gLimitPlayerDistance;                                                  // 0x9146a2
extern char gFadeInAfterNextDeath;                                                  // 0xababfa
extern char gFadeInAfterNextArrest;                                                  // 0xababf9
extern unsigned char gPlayerIndex;                                     // 0xc100bc
extern float g2PlayerStartHeading;                                                 // 0x9e2300 restart heading (radians)
extern CVector g2PlayerStartLocation;                                               // 0x9e244c restart position
extern char gCountDownToCarsAtStart;                                                  // 0x9e0c00
extern char gCountDownToPedsAtStart;                                                  // 0xc9bd1f
extern CText gText;                                                    // 0x949960
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
void PrintBig(const char* text, unsigned time, unsigned short style); // 0x6ccc90
void Func_572640(int a);                                               // 0x572640
void Func_572980();                                                    // 0x572980
void UpdateSkip();                                              // 0x445230 (defined below)
void Func_775fc0_445();                                                // 0x775fc0
int RandomRange(int lo, int hi);                                       // 0x407320
void ClearPrints(bool keep);                                           // 0x6cb810
void Func_4256c0();                                                    // 0x4256c0
void Func_44d3c0();                                                // 0x44d3c0
void ClearArea(CVector* centre, float radius, bool a3);              // 0x583470
void Func_465160(CVector pos, CVector* outPos, float* outHeading); // 0x465160
void Func_465390(CVector pos, CVector* outPos, float* outHeading); // 0x465390
void RestorePedsWeapons(CPlayerPed* ped);                                       // 0x444ac0
void Remove2ndPlayerIfPresent();                                                // 0x444030
void CGameLogic_PassTime(int a);                                           // 0x444150
void RestorePlayerStuffDuringResurrection(CPlayerPed* ped, float x, float y, float z, float heading); // 0x444e10
void SortOutStreamingAndMemory(CVector* pos, float heading);                     // 0x4440c0
void Func_443ef0(int param_1, float param_2, float param_3, float param_4); // 0x443ef0
void Func_568dc0();                                                // 0x568dc0

// whether the ped may move in dir under the two-player distance limit 0x9146a2 (from the asm): not the
// follow-player and off screen / out of sight -> false; within the limit -> true; else only when dir
// points towards the other player
extern float gTwoPlayerMaxDistance;                                                                               // 0x9146a4 two-player max distance
extern CPlayerInfo gPlayerInfos[2];                                                                  // 0xc100d0
bool SkipCanBeActivated();                                          // 0x444250
void ClearSpaceForMissionEntity(const CVector* pos, CEntity* e); // 0x48bfe0
void SuspendCounter();                                           // 0x57a7e0
void ResumeCounter();                                            // 0x57a810
void LoadSceneCollision(CVector* pos);                              // 0x40ff50
void StreamingLoadScene(float* pos);                               // 0x40fd60
float FindGroundZFor2DCoord(float x, float y);                   // 0x5829f0
void SetHudMessage(const char* s);                       // 0x595090
void SetStatValue(unsigned short stat, float value); // 0x570900

void Func_585ee0(bool off); // 0x585ee0

void ClearBlip(unsigned type, int entity); // 0x5a52d0
CTask* GetWanderTaskByPedType(CPed* ped); // 0x69ece0

extern int gGangWarsState;                                    // 0x9e2604
extern float gGangWarsProvocation;                                  // 0x9e25fc
unsigned CalculateTimeTillNextAttack();                             // 0x446c80
int ReleasePedsInAttackWave(char blips, char wander); // 0x448b40 (count of peds released; defined above)
void MakeEnemyGainInfluenceInZone(int gang, int amount); // 0x448ed0
void Func_585ee0(bool off);                             // 0x585ee0
extern short gWeatherRegion;                                                                      // 0xd0d064 weather region
extern float gTimeStep;                                                                           // 0xc0fd50
void UpdateTerritoryUnderControlPercentage();                                                                          // 0x446ce0
void StartOffensiveGangWar();                                                                          // 0x448f50
bool CreateAttackWave(int wave, int n);                                                           // 0x4476d0
bool AttackWaveOvercome();                                                                          // 0x448a30
bool MakePlayerGainInfluenceInZone(float f);                                                                   // 0x448d70
void DoStuffWhenPlayerVictorious();                                                                          // 0x449300
void StartDefensiveGangWar();                                                                          // 0x447220
bool CreateDefendingGroup(int unused);                                                            // 0x448290 (the callers push an argument it never reads)
void StrengthenPlayerInfluenceInZone(int a);                                                                     // 0x448e50
void DecrementStat(unsigned short stat, float v);                                                            // 0x570810
unsigned GetTimeElapsedInMilliseconds();                                                                  // 0x41cbe0 the frame time in ms
void ChangeBlipDisplay(int handle, int display);                                              // 0x5a0f00
void ClearBlipByHandle(int blip);                                                                       // 0x5a5520
void StreamGangs(CVector*);                                                                            // 0x40b630
void PrintMessageNow(const char* text, int time, short style, char brief);                          // 0x6ccaa0
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890

extern unsigned gCarColours[128]; // 0xbc5bc0 (RGBA)

extern float gGangWarsProvocation;          // 0x9e25fc
extern unsigned char gPlayerIndex;  // 0xc100bc

extern float gGangWarsProvocation;           // 0x9e25fc
extern char gCanTriggerGangWarWhenOnAMission;            // 0x9e2633

extern float gGangWarsTimeTillNextAttack;         // 0x9e25e8
unsigned int CalculateTimeTillNextAttack();     // 0x446c80
void EndGangWar(char);         // 0x4493d0

// ============================================================================
// Drafted functions (25 functions)
// ============================================================================

extern unsigned char gClockHours;      // 0xbfd4c7
extern unsigned char gClockMinutes;    // 0xbfd4c6
extern unsigned char gClockDayOfWeek;        // 0xbfd4c3
extern int gEntryExitStackPosn;                          // 0x9e22a0
extern int gPedTypeGroups[30];                        // 0x945d98
extern short gGroupCounts[60];                      // 0xc9c018


void WorldRemove(class CEntity* e);                                                   // 0x57c480
void RebuildPlayerClothes(CPed* ped, char keepFatMuscle);                                            // 0x5bc1d0
void StreamingDisableTimer();                                                        // 0x57a8b0
float Func_57a4c0(CVector pos);                                            // 0x57a4c0
RwCamera* RwCameraSetFarClipPlane(RwCamera* camera, float farClip);                                // 0x822ab0
void RemoveRequestedModels();                                                        // 0x40f6e0
void DeleteRwObjectsAwayFrom(float* pos);                                              // 0x409580
void UpdateMemoryUsed();                                                        // 0x407d60
void Func_54c670(int);                                                     // 0x54c670
void RequestObjectsInDirection(CVector* pos, float heading, int unused);                 // 0x56be00 (every caller pushes a third int)
void StreamingEnableTimer();                                                        // 0x57a920
void IncrementStat(unsigned short stat, float v);                                              // 0x572cd0
void SetTimeOfDay(unsigned char hours, unsigned char minutes, char dayOfWeek); // 0x53b260
// GetWeaponInfo (0x7771e0) is declared in Weapon.h                                        // 0x7771e0
void __stdcall Func_573df0();                                                // 0x573df0 (never reads ecx: a plain stdcall)
void DeleteRwObjectsNotInArea(int);                                                     // 0x409870
void Func_44d000();                                                        // 0x44d000
void RemoveLoadedShopPrices();                                                        // 0x4a0db0
void WorldAdd(class CEntity* e);                                                   // 0x57c410
void ResetWastedText();                                                        // 0x5951b0
void StreamZonePeds(CVector*);                                                   // 0x40b0e0
void Func_578940(char);                                                    // 0x578940
void ScriptResetForEffects();                                                        // 0x740290
void Func_5bc2b0(CPed* ped);                                               // 0x5bc2b0
void FindNearestWaterAndItsFlow();                                                        // 0x724300
void InitRandomOrder(int);                                                     // 0x422900
int GetRandomOrderItem(int);                                                      // 0x422930
float Func_586140(CZone* a, CZone* b);                                           // 0x586140
int _ftol2_sse();                                                         // 0x853e30
int SetCoordBlip(unsigned char type, CVector pos, int unused, int display, const char* name); // 0x5a09f0 (the original pushes a 5th argument here, the script name; the callee never reads it)
void SetBlipSprite(int handle, int v);                                                // 0x5a0f50
void RequestModel(int id, int flags);                                                                                          // 0x408b00
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out, CNodeAddress* nodeA,
                    CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                                           // 0x582a50
float RandomFloat(float, float);                                                                                     // 0x41cc40
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName);                                                           // 0x5a0b70
void ChangeBlipScale(int, int);                                                                                          // 0x5a0ea0
void ChangeBlipColour(unsigned handle, int colour);                                                                      // 0x5a0c80
int PickGangCar(int);                                                                                                // 0x632290
CAutomobile* GenerateOneEmergencyServicesCar(int modelIndex, CVector target);                                                                                             // 0x42d630
char JoinCarWithRoadSystemGotoCoors(CEntity*, CVector*, int, bool);                                                                       // 0x4317b0
void SetUpCarOccupants(CVehicle*, int, int, int, int, int);                                                                      // 0x422980
int GetPedTypeBit(int a0);                                                                                              // 0x6251d0
CVehicle* CreateCar(int model, CVector pos, bool missionCleanup);                                                      // 0x434170
CZoneInfo* GetZoneInfo(float* pos, CZone** zone);                                                                     // 0x585e90

void Func_73b830(); // 0x73b830
unsigned short gModel_93fe48 = 65535; // 0x93fe48
unsigned short gModel_93fe50 = 65535; // 0x93fe50
unsigned char gGangWarsActive; // 0x9e2630 name: Android CGangWars::bGangWarsActive
char g_9e2632; // 0x9e2632
int gGangWarsNumSpecificZones; // 0x9e2634 name: Android CGangWars::NumSpecificZones
int gGangWarsState2; // 0x9e25ec name: Android CGangWars::State2
float gGangWarsProvocation; // 0x9e25fc name: Android CGangWars::Provocation
int gGangWarsState; // 0x9e2604 name: Android CGangWars::State
char gGangWarsPlayerOnAMission; // 0x9e2640 name: Android CGangWars::bIsPlayerOnAMission

CVector gAttackPos_9e2654; // 0x9e2654 a position, the gang war attack target (x, y, z)
int gGangIndex; // 0x9e2624 a gang index
char gGangWarsTrainingMission; // 0x9e2631 name: Android CGangWars::bTrainingMission
int g_9147a8 = -1; // 0x9147a8
int gGangZoneIndices[6]; // 0x9e2608 zone indices
int gTerritoryCounts_446[3]; // 0x9e25cc
int gTerritoryFactions_446[3]; // 0x9e25d8
float CGangWars::TerritoryUnderControlPercentage; // 0x9e263c
float gGangWarsTimeTillNextAttack; // 0x9e25e8 name: Android CGangWars::TimeTillNextAttack
unsigned g_9e2600; // 0x9e2600
unsigned gGangZoneLastSeen; // 0x9e25f4 last time the player was in the zone
CZone* gGangZone; // 0x9e2628 the zone
int gGangBlip; // 0x9e2638 blip
int g_9e25e4; // 0x9e25e4
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_GangWars1 = 0.0004f; // 0x914698
// 0x8992f0 target: ??__EgGameAccelerationConstX10_GangWars1@@YAXXZ
float gGameAccelerationConstX10_GangWars1 = gGameAccelerationConst_GangWars1 * 10.0; // 0x9e22bc
float gGameAccelerationConst_GangWars2 = 0.0004f; // 0x9146b8
// 0x899310 target: ??__EgGameAccelerationConstX10_GangWars2@@YAXXZ
float gGameAccelerationConstX10_GangWars2 = gGameAccelerationConst_GangWars2 * 10.0; // 0x9e2370
char gCanTriggerGangWarWhenOnAMission; // 0x9e2633 name: Android CGangWars::bCanTriggerGangWarWhenOnAMission
int g_9e2660_d; // 0x9e2660
unsigned char* g_9e262c; // 0x9e262c
float g_9e2620; // 0x9e2620
unsigned char gGangColR[12] = {200, 70, 255, 0, 255, 200, 240, 0, 255, 255}; // 0x944164
unsigned char gGangColG[12] = {0, 200, 200, 0, 220, 200, 140, 200, 255, 255}; // 0x944170
unsigned char gGangColB[12] = {200, 0, 0, 200, 190, 200, 240, 255, 255, 255}; // 0x94417c
int g_9e25f0; // 0x9e25f0
CVehicle* g_9e25c8_d; // 0x9e25c8 the vehicle 0x42d630 makes from a car model (SetUpCarOccupants fills its driver / passengers)
CVector gOffensiveStartPos; // 0x9e2648 the player's position when the offensive gang war started (0x448f50)

// gang wars (CGangWars::Update-like; name unproven): state 0x9e2604 (attack waves 1..6 against the zone
// 0x9e2628), 0x9e25ec (the player's own attack: 1 driving there, 2 fighting), timers 0x9e2600 / 0x9e25f4 /
// 0x9e25e4 / 0x9e25e8, the zone blip 0x9e2638
int gGangWaveBase; // 0x9e25f8 wave base

static CVector* PosOf_445(CPed* e) {
    CMatrixLink* m = e->m_matrix;
    return m ? &m->pos : e->m_placement.GetPos();
}

// a message both shown now and added to the brief (the brief gets `brief`)
static void GangMessage_4495(const char* key, const char* brief) {
    PrintMessageNow(gText.Get(key), 4500, 1, 1);
    AddToBrief(gText.Get(brief), -1, -1, -1, -1, -1, -1, 0);
}

// 0x446750
void CPed::SetShootingAccuracy(char a0) { m_nWeaponAccuracy = a0; }

// 0x446760
void CPed::SetDesiredHeading(float a0) { m_fAimingRotation = a0; }

// 0x446770
void CPed::SetCurrentHeading(float a0) { m_fCurrentRotation = a0; }

// name: Android CGangWars::InitAtStartOfGame
// 0x446780
void InitGangWarsAtStartOfGame() {
    gGangWarsProvocation = 0.0f;
    gGangWarsActive = 0;
    gGangWarsState = 0;
    gGangWarsState2 = 0;
    gGangWarsNumSpecificZones = 0;
    gGangWarsPlayerOnAMission = 0;
}

// 0x4467b0
void Func_4467b0(int param_1) {
    bool bVar1;
    int iVar2;

    if (((gCanTriggerGangWarWhenOnAMission != '\0') || (bVar1 = CTheScripts::IsPlayerOnAMission(), !bVar1)) &&
        (param_1 == 7 || (param_1 == 9))) {
        int count = gGangWarsNumSpecificZones;
        if (count != 0) {
            iVar2 = 0;
            if (0 < count) {
                do {
                    if (gZoneInfos[(unsigned short)gNavigationZoneArray[gGangZoneIndices[iVar2]].m_ZoneInfoIndex].GangStrength[param_1 - 7] > 0) { // ped types 7.. are the gangs
                        gGangWarsProvocation = gGangWarsProvocation + 1.0;
                        return;
                    }
                    iVar2 = iVar2 + 1;
                } while (iVar2 < count);
            }
        } else {
            gGangWarsProvocation = gGangWarsProvocation + 1.0;
            return;
        }
    }
    return;
}

// 0x446840
bool DontCreateCivilians() { return gGangWarsState != 0; }

// 0x446850
bool PedStreamedInForThisGang(int gang) {
    int group = gPedTypeGroups[gang * 3];
    int count = gGroupCounts[group];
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
    int group = gPedTypeGroups[gang * 3];
    int count = (int)gGroupCounts[group];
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
            group = gPedTypeGroups[gang * 3];
            count = (int)gGroupCounts[group];
            i++;
        } while (i < count);
        g_9e2660_d = cur;
    }
    return false;
}

// 0x446930
int Func_446930() {
    if (!gGangWarsState && !gGangWarsState2) {
        return 0;
    }
    return 1;
}

// 0x446950
int GangWarFightingGoingOn() {
    if (!gGangWarsState && gGangWarsState2 != 2) {
        return 0;
    }
    return 1;
}
// 0x446970
char DoesPlayerControlThisZone(const unsigned char* fields) {
    int count = fields[1];
    if (count && count >= fields[2] + fields[0])
        return 1;
    return 0;
}

// 0x4469a0
bool PickZoneToAttack() {
    InitRandomOrder(gTotalNumberOfNavigationZones);
    for (int i = 0; i < (int)gTotalNumberOfNavigationZones; i++) {
        int zoneIdx = GetRandomOrderItem(i);
        unsigned short zi = gNavigationZoneArray[zoneIdx].m_ZoneInfoIndex;
        if (zi != 0) {
            CZoneInfo* info = &gZoneInfos[zi];
            int rivalSum = info->GangStrength[2] + info->GangStrength[0];
            if (rivalSum > 19) {
                CZone* zone = gNavigationZoneArray;
                for (unsigned short j = 0; j < gTotalNumberOfNavigationZones; j++, zone++) {
                    if (zone->m_ZoneInfoIndex != 0) {
                        bool outsideBox =
                            (double)(int)zone->x1 > 2500.0 ||
                            (double)(int)zone->x2 < 2500.0 ||
                            (double)(int)zone->y1 > -1666.0 ||
                            (double)(int)zone->y2 < -1666.0;
                        if (outsideBox) {
                            CZoneInfo* targetInfo = &gZoneInfos[(unsigned short)zone->m_ZoneInfoIndex];
                            if (targetInfo->GangStrength[1] > 15) {
                                float distZones = Func_586140(&gNavigationZoneArray[zoneIdx], zone);
                                if (distZones < 1e+01f) {
                                    g_9e262c = targetInfo->GangStrength;
                                    gGangIndex = (info->GangStrength[2] < info->GangStrength[0]) ? 0 : 2;
                                    gGangZone = zone;
                                    gAttackPos_9e2654.x = (float)((int)zone->x2 + (int)zone->x1) * (float)0.5;
                                    gAttackPos_9e2654.y = (float)((int)zone->y2 + (int)zone->y1) * (float)0.5;
                                    gAttackPos_9e2654.z = 1e+01f;
                                    CVector tmp;
                                    CVector* p = FindPlayerCoors(&tmp, -1);
                                    float dx = gAttackPos_9e2654.x - p->x;
                                    float dy = gAttackPos_9e2654.y - p->y;
                                    float d = sqrt(dx * dx + dy * dy);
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
// with 0x9e25ec set and the player within 150 m (2D) of 0x9e2654, the gang 0x9e2624 joins the mask
// 0x446c00
void AddGangNearPosition(unsigned* mask) {
    if (!gGangWarsState2)
        return;
    CVector t;
    CVector* p = FindPlayerCoors(&t, -1);
    float dx = p->x - gAttackPos_9e2654.x;
    float dy = p->y - gAttackPos_9e2654.y;
    if (sqrt(dy * dy + dx * dx) < 150.0f)
        *mask |= 1 << gGangIndex;
}

// 0x446c80
unsigned int CalculateTimeTillNextAttack() {
    int r = rand();
    float f = (float)(r / 32767.0);
    f = (float)(f * 0.8999999761581421 + 0.6000000238418579);
    double v = f * 1080000.0;
    return (unsigned int)v;
}

// 0x446ce0
void UpdateTerritoryUnderControlPercentage() {
    int counts[3] = {0, 0, 0};
    int factions[3] = {1, 0, 2};
    for (int zone = 0; zone < gTotalNumberOfNavigationZones; ++zone) {
        unsigned index = (unsigned short)gNavigationZoneArray[zone].m_ZoneInfoIndex;
        if (!index)
            continue;
        const unsigned char* strengths = gZoneInfos[index].GangStrength;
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
    CGangWars::TerritoryUnderControlPercentage = total ? held / total : 0.0f;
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
bool IsZoneInfoListed(CZoneInfo* zi) {
    if (gGangWarsTrainingMission)
        return zi == &gZoneInfos[g_9147a8];
    int n = gGangWarsNumSpecificZones;
    if (n) {
        int i = 0;
        if (n > 0) {
            do {
                if (zi == &gZoneInfos[(unsigned short)gNavigationZoneArray[gGangZoneIndices[i]].m_ZoneInfoIndex])
                    return true;
                i++;
            } while (i < n);
        }
        return false;
    }
    return true;
}
// the zone list emptied
// 0x446f00
void ClearSpecificZonesToTriggerGangWar() {
    gGangWarsNumSpecificZones = 0;
    Func_585ee0(0);
}

// 0x446f20
void AddGangWarZone(int zone) {
    gGangZoneIndices[gGangWarsNumSpecificZones++] = zone;
    Func_585ee0(false);
}


// 0x446f50
void CheerVictory() {
    CPed* flag = 0;
    CPed* ped = (CPed*)FindPlayerPed(-1);
    // the ped's group record (ped->m_playerData->group index) gives the out-param ped
    gPedGroups[ped->m_playerData->m_nPlayerGroup].FindDistanceToNearestMember(&flag);
    if (flag != 0) {
        if (_stricmp(gGangZone->name, "CHC") == 0) {
            flag->Say(0xd0, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "LFL") == 0) {
            flag->Say(0xd1, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "EBE") == 0) {
            flag->Say(0xd2, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "ELS") == 0) {
            flag->Say(0xd3, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "JEF") == 0) {
            flag->Say(0xd4, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "GLN") == 0) {
            flag->Say(0xd5, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "IWD") == 0) {
            flag->Say(0xd6, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "GAN") == 0) {
            flag->Say(0xd7, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "LMEX") == 0) {
            flag->Say(0xd8, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "LIND") == 0) {
            flag->Say(0xd9, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "PLS") == 0) {
            flag->Say(0xda, 0, 1.0f, 0, 0, 0);
        } else if (_stricmp(gGangZone->name, "SUN") == 0) {
            flag->Say(0xdb, 0, 1.0f, 0, 0, 0);
        }
    }
}

// 0x4471f0 target: ?GetRef@?$ObjectPool@VCPed@@@@QAEHPAVCPed@@@Z
template int ObjectPool<CPed>::GetRef(CPed* p);

// 0x447220
void StartDefensiveGangWar() {
    if (PickZoneToAttack()) {
        g_9e2620 = CGangWars::TerritoryUnderControlPercentage;
        SetHelpMessage(gText.Get("GW_ATK"), 1, 0, 1);
        gGangWarsState2 = 1;
        CVector tmp;
        CVector* p = FindPlayerCoors(&tmp, -1);
        CVector d; // 12 bytes in the original frame (z unused)
        d.x = p->x - gAttackPos_9e2654.x;
        d.y = p->y - gAttackPos_9e2654.y;
        float dist = d.x * d.x + d.y * d.y;
        dist = sqrt(dist);
        g_9e25e4 = (int)(dist * 200.0 + 240000.0);
        unsigned int color =
            (((unsigned int)gGangColR[gGangIndex] << 24) |
             ((unsigned int)gGangColG[gGangIndex] << 16) |
             ((unsigned int)gGangColB[gGangIndex] << 8) |
             0xffu);
        gGangBlip = SetCoordBlip(4, gAttackPos_9e2654, 2, color, "CODEGW1");
        int sprite;
        switch (gGangIndex) {
            case 0: sprite = 0x3b; break;
            case 2:
            case 4: sprite = 0x3c; break;
            case 3: sprite = 0x3a; break;
            default: sprite = 0x13; break;
        }
        SetBlipSprite(gGangBlip, sprite);
        g_9e2632 = 0;
        g_9e262c[0xf] = (g_9e262c[0xf] & 0xdf) | 0x40;
        g_9e262c[0xb] = 0xff;
        g_9e262c[0xc] = 0;
        g_9e262c[0xd] = 0;
        g_9e262c[0xe] = 0xa0;
        return;
    }
    int t = (int)CalculateTimeTillNextAttack();
    gGangWarsTimeTillNextAttack = (float)t;
    if (t < 0) {
        gGangWarsTimeTillNextAttack += 4294967300.0f;
    }
}

// 0x4473c0
void Func_4473c0() {
    ObjectPool<CPed>* pool = gPedPool;
    int i = pool->size;
    while (i != 0) {
        i--;
        if (!pool->flags[i].free) {
            CPed* ped = ((CPed*)(&pool->objects[i]));
            if (ped && !ped->IsPlayer()) {
                int pedType = ped->m_pedType;
                if (pedType == 4 || pedType == 5) {
                    CTask* task = ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x390);
                    if (task != 0) {
                        ((CTaskComplexWander*)task)->m_nMoveState = 7;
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
        if (!pool->flags[i].free) {
            CPed* ped = ((CPed*)(&pool->objects[i]));
            if (ped && !ped->IsPlayer()) {
                int pedType = ped->m_pedType;
                if (pedType < 7 || pedType > 0x10 || pedType == 8) {
                    continue;
                }
                if (mode == 0) {
                    CPlayerPed* player = FindPlayerPed(-1);
                    CTask* task = new CTaskComplexKillPedOnFoot((CPed*)player, -1, 0, 0, 0, 2);
                    CEventScriptCommand ev(3, task, false);
                    ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
                } else if (mode == 1) {
                    if ((ped->m_nPedFlags & 0x100) != 0) {
                        CVehicle* veh = ped->m_pVehicle;
                        if (veh->IsDriver(ped)) {
                            CTask* task = new CTaskComplexCarDriveWander(veh, 0, 10.0f);
                            CEventScriptCommand ev(3, task, false);
                            ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
                            continue;
                        }
                        if ((ped->m_nPedFlags & 0x100) != 0) {
                            CTask* task = new CTaskSimpleCarDrive(veh, 0, 0);
                            CEventScriptCommand ev(3, task, false);
                            ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
                            continue;
                        }
                    }
                    CTask* task = new CTaskComplexWanderGang(4, (unsigned char)RandomRange(0, 8), 5000, 1, 0.5f);
                    CEventScriptCommand ev(3, task, false);
                    ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
                }
            }
        }
    }
}

// 0x4476d0
bool CreateAttackWave(int difficulty, int wave) {
    CVector playerPos;
    FindPlayerCoors(&playerPos, -1);
    CPlayerPed* playerPed = FindPlayerPed(-1);
    if (gCurrArea != 0 || playerPos.z > (float)950.0) {
        return false;
    }
    float margin = (float)20.0;
    if (!gPaths.ArePathsLoaded(playerPos.x - margin, playerPos.x + margin, playerPos.y - margin, playerPos.y + margin)) {
        return false;
    }
    int gang1 = gGangIndex;
    if (!PedStreamedInForThisGang(gang1)) {
        RequestModel(gPedGroupModels[gPedTypeGroups[gang1 * 3]][0], 8);
        gang1 = gGangIndex;
    }
    int gang2 = g_9e25f0;
    if (gang1 != gang2 && !PedStreamedInForThisGang(gang2)) {
        RequestModel(gPedGroupModels[gPedTypeGroups[gang2 * 3]][0], 8);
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
    if (gGangWarsTrainingMission != 0) {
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
        RequestModel(model1, 0);
        RequestModel(model2, 0);
        return false;
    }
    if (!PedStreamedInForThisGang(gGangIndex) || !PedStreamedInForThisGang(g_9e25f0)) {
        return false;
    }

    bool spawnedAny = false;
    CVector prevSpawn = CVector(999999.9f, 999999.9f, 999999.9f);
    int curGang = gGangIndex;

    for (int side = 0; side < 2; side++) {
        bool foundNode = false;
        curGang = (side == 0) ? gGangIndex : g_9e25f0;
        CVector spawnPos = CVector(0.0f, 0.0f, 0.0f);
        for (int tries = 0; tries < 20; tries++) {
            unsigned short nodeA[2] = {0xffff, 0};
            unsigned short nodeB[2] = {0xffff, 0};
            int tmpNode = 0;
            CVector cand;
            if (FindSpawnPoint(playerPos, 1.0f, 0.0f, -1.0f, 1, 5e+01f, 5e+01f, &cand, (CNodeAddress*)nodeA,
                               (CNodeAddress*)nodeB, (float*)&tmpNode, false, 1)) {
                if (!gCamera.IsSphereVisible(&cand, 7.0f)) {
                    spawnPos = cand;
                    foundNode = true;
                    float dx = prevSpawn.x - cand.x;
                    float dy = prevSpawn.y - cand.y;
                    float dz = prevSpawn.z - cand.z;
                    if (sqrt(dx * dx + dy * dy + dz * dz) > (float)15.0) {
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
            CVector perp = CVector(playerPos.y - spawnPos.y, spawnPos.x - playerPos.x, 0.0f);
            perp.Normalise();
            float step = (float)1.2000000476837158;
            perp.x *= step;
            perp.y *= step;
            perp.z *= step;
            int count = (int)((g_9e2620 * 0.30000001192092896 + 0.699999988079071) * (difficulty + 3));
            if (gGangWarsTrainingMission != 0) count = 2;
            if (difficulty == 5) count = 10;
            if (count > 0) {
                int offset = (count / 2) * -2;
                for (int k = 0; k < count; k++, offset += 2) {
                    CVector pos;
                    pos.x = (float)offset * perp.x + spawnPos.x +
                            (((float)rand() / (float)32767.0) * (float)3.0 - (float)1.5);
                    pos.y = (float)offset * perp.y + spawnPos.y +
                            (((float)rand() / (float)32767.0) * (float)3.0 - (float)1.5);
                    pos.z = (float)offset * perp.z + spawnPos.z;
                    unsigned int pedModel = 0;
                    if (PickStreamedInPedForThisGang(curGang, &pedModel)) {
                        pos.z = GroundZ(pos.x, pos.y, pos.z + (float)2.0, 0, 0) + (float)1.2999999523162842;
                        CCivilianPed* newPed = new CCivilianPed(gGangIndex + 7, pedModel); // CPed::operator new (0x600990)
                        ((CPed*)newPed)->SetPosnV(&pos);
                        ((CPed*)newPed)->SetCharCreatedBy(2);
                        WorldAdd((CEntity*)newPed);
                        CTask* task = new CTaskComplexKillPedOnFoot((CPed*)playerPed, -1, 0, 0, 0, 2);
                        CEventScriptCommand ev(3, task, false);
                        newPed->m_intelligence->GetEventGroup()->Add(&ev, false);
                        int chosenWeap = (RandomFloat(-0.3f, 1.3f) <= g_9e2620) ? weap2 : weap1;
                        ((CPed*)newPed)->GiveWeapon(chosenWeap, 5000, 0);
                        ((CPed*)newPed)->SetCurrentWeapon(chosenWeap);
                        newPed->m_nThirdPedFlags |= 0x3000u;
                        newPed->m_nWeaponAccuracy = (unsigned char)(int)(g_9e2620 * (float)25.0 + (float)70.0);
                        newPed->m_fMaxHealth = 1.2e+02f;
                        newPed->m_fHealth = 1.2e+02f;
                        int poolIdx = gPedPool->GetIndex(newPed);
                        unsigned int color =
                            (((unsigned int)gGangColR[curGang] << 24) |
                             ((unsigned int)gGangColG[curGang] << 16) |
                             ((unsigned int)gGangColB[curGang] << 8) |
                             0xffu);
                        int blip = SetEntityBlip(2, (int)gPedPool->GetFlagsByte(poolIdx) + (poolIdx << 8), color, 2, "CODEGW2");
                        ChangeBlipScale(blip, 2);
                        ChangeBlipColour(blip, color);
                        spawnedAny = true;
                    }
                }
            }
            CVector pickupPos = spawnPos;
            pickupPos.x += ((float)rand() / (float)32767.0) * (float)4.0 - (float)2.0;
            pickupPos.y += ((float)rand() / (float)32767.0) * (float)4.0 - (float)2.0;
            pickupPos.z = GroundZ(pickupPos.x, pickupPos.y, pickupPos.z + (float)1.0, 0, 0) + (float)0.75;
            if ((wave == 0 || wave == 1) && side == 0) {
                int pickupModel = (wave == 0) ? gModel_93fe50 : gModel_93fe48;
                CPickups::GenerateNewOne(pickupPos, pickupModel, 5, 0, 0, false, 0);
            } else if (wave == 2) {
                int pickupModel = (side == 0) ? gModel_93fe50 : gModel_93fe48;
                CPickups::GenerateNewOne(pickupPos, pickupModel, 5, 0, 0, false, 0);
            }
        }
    }

    if (spawnedAny) {
        if (gGangWarsTrainingMission == 0 && g_9e25c8_d == 0) {
            int carModel = PickGangCar(gGangIndex);
            if (carModel >= 0 && gStreamingInfo[carModel].loadState == 1) {
                CVector p;
                FindPlayerCoors(&p, -1);
                g_9e25c8_d = (CVehicle*)GenerateOneEmergencyServicesCar(carModel, p);
                if (g_9e25c8_d != 0) {
                    g_9e25c8_d->RegisterReference(&g_9e25c8_d);
                    CVector p2;
                    // sic: the original pushes only these two of the four arguments (the callee reads the other two off the caller's stack)
                    JoinCarWithRoadSystemGotoCoors((CEntity*)g_9e25c8_d, FindPlayerCoors(&p2, -1), 0, 0);
                    g_9e25c8_d->m_vehicleLowerFlagBytes[1] |= 8; // +0x42d
                    g_9e25c8_d->m_autoPilot.m_nCarMission = 0x3d;
                    g_9e25c8_d->m_autoPilot.m_nCruiseSpeed = 10;
                    g_9e25c8_d->m_autoPilot.m_TargetEntity = (CEntity*)FindPlayerPed(-1);
                    g_9e25c8_d->m_autoPilot.m_nCarDrivingStyle = 2;
                    g_9e25c8_d->m_typeStatus = (g_9e25c8_d->m_typeStatus & 7) | 0x18;
                    g_9e25c8_d->m_vehicleLowerFlagBytes[0] |= 0x40;
                    g_9e25c8_d->m_autoPilot.m_nStraightLineDistance = 0x1e;
                    SetUpCarOccupants(g_9e25c8_d, gGangIndex + 14, 1, 0, 0, 1);
                    if (g_9e25c8_d->m_driver != 0) {
                        ((CPedIntelligence*)g_9e25c8_d->m_driver)->SetPedDecisionMakerType(-1);
                    }
                    for (int seat = 0; seat < 8; seat++) {
                        CPed* pass = g_9e25c8_d->m_passengers[seat];
                        if (pass != 0) {
                            pass->SetPendingWeapon(0x1c, 0x5dc);
                            pass->SetCurrentWeapon(0x1c);
                            CTask* task = new CTaskSimpleGangDriveBy((CEntity*)FindPlayerPed(-1), 0, 1e+02f, 0x32, 8, (char)(~seat & 1));
                            CEventScriptCommand ev(3, task, false);
                            pass->m_intelligence->GetEventGroup()->Add(&ev, false);
                        }
                    }
                    CPed* driver = g_9e25c8_d->m_driver;
                    int poolIdx = gPedPool->GetIndex(driver);
                    unsigned int color =
                        (((unsigned int)gGangColR[curGang] << 24) |
                         ((unsigned int)gGangColG[curGang] << 16) |
                         ((unsigned int)gGangColB[curGang] << 8) |
                         0xffu);
                    int blip = SetEntityBlip(2, (int)gPedPool->GetFlagsByte(poolIdx) + (poolIdx << 8), color, 2, "CODEGW3");
                    ChangeBlipScale(blip, 3);
                    ChangeBlipColour(blip, color);
                    driver->m_nThirdPedFlags |= 0x2000u;
                }
            }
        }
        return true;
    }
    return false;
}

// 0x448290
bool CreateDefendingGroup(int unused) {
    int gang = gGangIndex;
    if (!PedStreamedInForThisGang(gang)) {
        RequestModel(gPedGroupModels[gPedTypeGroups[gang * 3]][0], 8);
        return false;
    }
    if (!gPaths.ArePathsLoaded(gAttackPos_9e2654.x, gAttackPos_9e2654.x, gAttackPos_9e2654.y, gAttackPos_9e2654.y)) {
        return false;
    }
    // this = gPaths (0x9e6a90; the view had the node table 0x9e7294 here)
    CNodeAddress node = gPaths.FindNodeClosestToCoors(gAttackPos_9e2654, 0, 4e+02f, false, false, false, false, true);
    unsigned int packed = node.Raw();
    if ((short)packed == -1) {
        return false;
    }
    CPathNode* nodePtr = gPaths.m_pPathNodes[packed & 0xffff] + (packed >> 16);
    float scale = (float)0.125;
    CVector nodePos;
    nodePos.x = (float)(int)nodePtr->field_8 * scale;
    nodePos.y = (float)(int)nodePtr->field_a * scale;
    nodePos.z = (float)(int)nodePtr->field_c * scale;

    CVector playerPos;
    FindPlayerCoors(&playerPos, -1);
    float dx = nodePos.x - playerPos.x;
    float dy = nodePos.y - playerPos.y;
    if (sqrt(dx * dx + dy * dy) <= 4e+01f) {
        return false;
    }

    int count = (int)((g_9e2620 * 0.4000000059604645 + 0.6000000238418579) * 10.0);
    for (int i = 0; i < count; i++) {
        unsigned int pedModel = 0;
        if (PickStreamedInPedForThisGang(gGangIndex, &pedModel)) {
            float angle = ((float)i * (float)TWO_PI) / (float)count;
            float rx = ((float)rand() / (float)32767.0) * (float)3.0 + (float)2.0;
            float ry = ((float)rand() / (float)32767.0) * (float)3.0 + (float)2.0;
            CVector pos;
            pos.x = rx * (float)sin((double)angle) + nodePos.x;
            pos.y = ry * (float)cos((double)angle) + nodePos.y;
            pos.z = GroundZ(pos.x, pos.y, nodePos.z + (float)2.0, 0, 0) + (float)1.0;
            CCivilianPed* newPed = new CCivilianPed(gGangIndex + 7, pedModel); // CPed::operator new (0x600990)
            ((CPed*)newPed)->SetPosnV(&pos);
            newPed->m_fAimingRotation = angle;
            newPed->m_fCurrentRotation = angle;
            if (newPed->m_matrix == 0) {
                newPed->m_placement.heading = angle;
            } else {
                newPed->m_matrix->SetRotateZOnly(angle);
            }
            ((CPed*)newPed)->SetCharCreatedBy(2);
            WorldAdd((CEntity*)newPed);
            CTask* task = new CTaskComplexKillPedOnFoot((CPed*)FindPlayerPed(-1), -1, 0, 0, 0, 2);
            CEventScriptCommand ev(3, task, false);
            newPed->m_intelligence->GetEventGroup()->Add(&ev, false);
            unsigned int acc = (unsigned int)(90.0 - g_9e2620 * 60.0);
            newPed->m_nWeaponAccuracy = (unsigned char)acc;
            unsigned dm = GetPedTypeBit(0);
            ((CPed*)newPed)->m_acquaintance.SetAsAcquaintance(4, dm);
            switch (i & 3) {
                case 0:
                    ((CPed*)newPed)->SetPendingWeapon(0x16, 5000);
                    ((CPed*)newPed)->SetCurrentWeapon(0x16);
                    break;
                case 1:
                    ((CPed*)newPed)->SetPendingWeapon(0x1c, 5000);
                    ((CPed*)newPed)->SetCurrentWeapon(0x1c);
                    break;
                case 2:
                    ((CPed*)newPed)->SetPendingWeapon(0x19, 5000);
                    ((CPed*)newPed)->SetCurrentWeapon(0x19);
                    break;
                case 3:
                    ((CPed*)newPed)->SetPendingWeapon(0x1d, 5000);
                    ((CPed*)newPed)->SetCurrentWeapon(0x1d);
                    break;
            }
            newPed->m_nThirdPedFlags |= 0x3000u;
            int poolIdx = gPedPool->GetIndex(newPed);
            unsigned int color =
                (((unsigned int)gGangColR[gGangIndex] << 24) |
                 ((unsigned int)gGangColG[gGangIndex] << 16) |
                 ((unsigned int)gGangColB[gGangIndex] << 8) |
                 0xffu);
            int blip = SetEntityBlip(2, (int)gPedPool->GetFlagsByte(poolIdx) + (poolIdx << 8), color, 2, "CODEGW3");
            ChangeBlipScale(blip, 2);
            ChangeBlipColour(blip, color);
        }
    }

    for (int k = 1; k <= 3; k++) {
        unsigned int carNode = 0;
        gPaths.Func_4533f0(&carNode, gAttackPos_9e2654, 0, 1e+02f, 0, 0, k, 0, 1, 0); // this = gPaths (the view had 0x9e7294)
        CPathNode* cNodePtr = gPaths.m_pPathNodes[carNode & 0xffff] + (carNode >> 16);
        CVector cPos;
        cPos.x = (float)(int)cNodePtr->field_8 * scale;
        cPos.y = (float)(int)cNodePtr->field_a * scale;
        cPos.z = (float)(int)cNodePtr->field_c * scale;
        CVector p;
        FindPlayerCoors(&p, -1);
        float cdx = p.x - cPos.x;
        float cdy = p.y - cPos.y;
        if (sqrt(cdx * cdx + cdy * cdy) > (float)25.0) {
            int carModel = PickGangCar(gGangIndex);
            if (carModel >= 0 && gStreamingInfo[carModel].loadState == 1) {
                CVector dir = CVector(cPos.y - nodePos.y, nodePos.x - cPos.x, 0.0f);
                dir.Normalise();
                CVehicle* veh = CreateCar(carModel, cPos, false);
                veh->m_matrix->up = dir;
                veh->m_matrix->right.x = dir.y;
                veh->m_matrix->right.y = -dir.x;
                veh->m_matrix->right.z = 0.0f;
                ((CAutomobile*)veh)->AutomobileSetup();
                veh->m_vehicleFlagBytes[0] &= 0xf7;
                veh->SetVehicleCreatedBy(2);
                veh->m_vehicleLowerFlagBytes[1] |= 8;
            }
        }
    }

    CVector pickupPos = nodePos;
    pickupPos.x += ((float)rand() / (float)32767.0) * (float)4.0 - (float)2.0;
    pickupPos.y += ((float)rand() / (float)32767.0) * (float)4.0 - (float)2.0;
    pickupPos.z = GroundZ(pickupPos.x, pickupPos.y, pickupPos.z + (float)1.0, 0, 0) + (float)0.75;
    unsigned short pickupModel = (rand() & 1) ? gModel_93fe50 : gModel_93fe48;
    CPickups::GenerateNewOne(pickupPos, pickupModel, 5, 0, 0, false, 0);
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
        if (!pool->flags[i].free) {
            CPed* ped = ((CPed*)(&pool->objects[i]));
            if (ped && (ped->m_nThirdPedFlags & 0x1000)) {
                int state = ped->m_pedState;
                if (state == 0x37 || state == 0x36) {
                    ped->m_nThirdPedFlags &= 0xffffefffu;
                    ped->SetCharCreatedBy(1);
                } else {
                    alive++;
                    CVector* pPos = PosOf_445(ped);
                    CVector playerPos;
                    CVector* pp = FindPlayerCoors(&playerPos, -1);
                    CVector delta; // only x and y contribute to the original 2D distance
                    delta.x = pPos->x - pp->x;
                    delta.y = pPos->y - pp->y;
                    float dist = sqrt(delta.x * delta.x + delta.y * delta.y);
                    if (dist < 45.0f) {
                        nearCount++;
                    }
                }
            }
        }
    }
    return !(alive > 1 || nearCount != 0);
}
// mission peds (+0x474 bit 12) become random peds (blip removed; with wander, a wander task and their type's
// decision maker); with blips, the blips of flagged (bit 13) peds go too; returns the count
// 0x448b40
int ReleasePedsInAttackWave(char blips, char wander) {
    ObjectPool<CPed>* pool = gPedPool;
    int count = 0;
    for (int i = pool->size; i;) {
        i--;
        CPed* p = 0;
        if (!pool->flags[i].free) {
            p = ((CPed*)(&pool->objects[i]));
            if (p && (p->m_nThirdPedFlags & 0x1000)) {
                p->m_nThirdPedFlags &= ~0x1000u;
                p->SetCharCreatedBy(1);
                count++;
                int idx = gPedPool->GetIndex(p);
                ClearBlip(2, gPedPool->GetFlagsByte(idx) + (idx << 8));
                p->m_nThirdPedFlags &= ~0x2000u;
                if (wander) {
                    CEventScriptCommand ev(3, GetWanderTaskByPedType(p), false);
                    p->m_intelligence->GetEventGroup()->Add(&ev, 0);
                    memcpy(&p->m_acquaintance, GetPedDecisionMaker(p->m_pedType), 0x14);
                }
            }
        }
        if (blips && p && (p->m_nThirdPedFlags & 0x2000)) {
            int idx = gPedPool->GetIndex(p);
            ClearBlip(2, gPedPool->GetFlagsByte(idx) + (idx << 8));
            p->m_nThirdPedFlags &= ~0x2000u;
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
        do {
            i--;
            if (!p->flags[i].free) {
                CVehiclePoolSlot* v = &p->objects[i];
                if (v && (v->m_vehicleLowerFlagBytes[1] & 8)) {
                    v->m_vehicleLowerFlagBytes[1] &= 0xf7;
                    v->SetVehicleCreatedBy(1);
                }
            }
        } while (i);
    }
}

// 0x448d70
bool MakePlayerGainInfluenceInZone(float factor) {
    bool wasOurs;
    if (g_9e262c[1] != 0)
        wasOurs = (int)g_9e262c[1] >= (int)g_9e262c[2] + (int)g_9e262c[0];
    else
        wasOurs = false;
    int remaining = 0;
    for (int i = 0; i < 10; i++) {
        if (i != 1) {
            int prev = g_9e262c[i];
            g_9e262c[i] = (unsigned char)((1.0f - factor) * prev);
            if (g_9e262c[i] < 4)
                g_9e262c[i] = 0;
            g_9e262c[1] += prev - g_9e262c[i];
            remaining += g_9e262c[i];
        }
    }
    if (!wasOurs && g_9e262c[1] != 0 && (int)g_9e262c[1] >= (int)g_9e262c[2] + (int)g_9e262c[0])
        IncrementStat(0xea, 1.0f);
    return remaining == 0;
}

// 0x448e50
void StrengthenPlayerInfluenceInZone(int amount) {
    unsigned char cur = g_9e262c[1];
    int c = cur;
    bool wasOurs = cur != 0 && c >= (int)g_9e262c[2] + (int)g_9e262c[0];
    if (cur < 0x37) {
        c += amount;
        if (c >= 0x37)
            c = 0x37;
        g_9e262c[1] = (unsigned char)c;
    }
    if (!wasOurs) {
        int now = g_9e262c[1];
        if (now != 0 && now >= (int)g_9e262c[2] + (int)g_9e262c[0])
            IncrementStat(0xea, 1.0f);
    }
}

// 0x448ed0
void MakeEnemyGainInfluenceInZone(int gang, int amount) {
    unsigned char* z = g_9e262c;
    int ours = z[1];
    bool wasOurs = ours != 0 && ours >= z[2] + z[0];
    if (z[0] + (z[2] + ours) != 0) {
        g_9e262c[gang] += amount;
        g_9e262c[1] = g_9e262c[1] < 0 ? 0 : g_9e262c[1]; // sic: clamps the player's entry (1), not the gang's, and an unsigned byte is never < 0
        if (wasOurs) {
            int n = g_9e262c[1];
            if (n == 0 || n < g_9e262c[2] + g_9e262c[0])
                IncrementStat(0xeb, 1.0f);
        }
    }
}

// 0x448f50
void StartOffensiveGangWar() {
    CVector tmp;
    CVector* p = FindPlayerCoors(&tmp, -1);
    gOffensiveStartPos = *p;
    CZoneInfo* info = GetZoneInfo(&gOffensiveStartPos.x, &gGangZone);
    g_9e2620 = CGangWars::TerritoryUnderControlPercentage;
    g_9e262c = info->GangStrength; // the record's bytes (the g_9e262c users index them up to 0xf)
    if (!IsZoneInfoListed(info)) {
        gGangWarsProvocation = 0.0f;
        return;
    }
    int totalRival = 0;
    unsigned int best1 = 0;
    unsigned int best2 = 0;
    for (int i = 0; i < 10; i++) {
        if (i != 1) {
            unsigned int val = info->GangStrength[i];
            totalRival += (int)val;
            if (val > best1) {
                g_9e25f0 = gGangIndex;
                best2 = best1;
                best1 = val;
                gGangIndex = i;
            } else if (val > best2) {
                best2 = val;
                g_9e25f0 = i;
            }
        }
    }
    gGangWarsProvocation = 0.0f;
    if (totalRival > 0 && (gGangIndex == 0 || gGangIndex == 2) && gGangWarsState2 == 0) {
        GangMessage_4495("GW_PROV", "GW_PROV");
        g_9e2600 = gTimeMs;
        gGangWarsState = 1;
        Func_4473c0();
        gGangWaveBase = (totalRival / 15 < 3) ? (totalRival / 15) : 2;
        if (GetStatValue(0xb5) < 0.0f) {
            if (CGangWars::TerritoryUnderControlPercentage < (float)0.4000000059604645) {
                gGangWaveBase = 0;
            } else if (CGangWars::TerritoryUnderControlPercentage >= 0.5f) {
                gGangWaveBase = 5;
            }
        }
        if (gGangWarsTrainingMission != 0) {
            gGangWaveBase = 0;
        }
        if (best2 / 3 < best1) {
            g_9e25f0 = gGangIndex;
        }
        TellGangMembersTo(0);
        info->m_popFlags = (info->m_popFlags & 0xdf) | 0x40;
        info->ZoneColor[0] = 0xff;
        info->ZoneColor[1] = 0;
        info->ZoneColor[2] = 0;
        info->ZoneColor[3] = 0xa0;
        g_9e25c8_d = 0;
    }
}

// 0x449300
void DoStuffWhenPlayerVictorious() {
    ReleasePedsInAttackWave(1, 0);
    ReleaseCarsInAttackWave();
    CheerVictory();
    gGangWarsState = 0;
    GangMessage_4495("GW_YRS", "GW_YRS");
    gGangWarsProvocation = 0.0f;
    TellGangMembersTo(1);
    IncrementStat(0x44, 45.0f);
    Func_585ee0(0);
    float nextTime = gGangWarsTimeTillNextAttack - (float)240000.0;
    if (nextTime > (float)30000.0)
        gGangWarsTimeTillNextAttack = nextTime;
    else
        gGangWarsTimeTillNextAttack = 3e+04f;
}
// ends the 0x9e25ec state: an active one stores 0x446c80 as a float and gives gang 0x9e2624
// three times the cleared count; then the war peds / vehicles are released (0x448b40, 0x448d10)
// 0x4493d0
void EndGangWar(char b) {
    gGangWarsState = 0;
    if (gGangWarsState2) {
        gGangWarsState2 = 0;
        gGangWarsTimeTillNextAttack = (float)CalculateTimeTillNextAttack();
        MakeEnemyGainInfluenceInZone(gGangIndex, ReleasePedsInAttackWave(1, 0) * 3);
    }
    gGangWarsProvocation = 0.0f;
    Func_585ee0(0);
    ReleasePedsInAttackWave(1, b);
    ReleaseCarsInAttackWave();
}

// 0x449450
void Func_449450(unsigned char param_1) {
    if (param_1 != gGangWarsActive) {
        Func_585ee0(param_1 == 0);
        gGangWarsTimeTillNextAttack = (float)CalculateTimeTillNextAttack();
        if (param_1 == 0) EndGangWar(0);
    }
    gGangWarsActive = param_1;
}

// 0x4494b0
void Func_4494b0() {
    unsigned char b = gGangWarsActive == 0;
    if (b != gGangWarsActive) {
        unsigned char n = !b;
        Func_585ee0(n);
        gGangWarsTimeTillNextAttack = (float)CalculateTimeTillNextAttack();
        if (!b) EndGangWar(0);
    }
    gGangWarsActive = b;
}

// 0x449510
void UpdateGangWars() {
    CVector c1, c2, c3, c4; // four separate stack slots, as in the original (ebp-0x10..-0x34)
    if (CTheScripts::IsPlayerOnAMission() && !gGangWarsPlayerOnAMission && !gGangWarsNumSpecificZones)
        EndGangWar(1);
    gGangWarsPlayerOnAMission = CTheScripts::IsPlayerOnAMission();
    if (gCutsceneProcessing)
        return;
    if ((char)CTimer::m_FrameCounter == 0x38)
        UpdateTerritoryUnderControlPercentage();
    if (!gGangWarsActive || CGameLogic::IsCoopGameGoingOn())
        return;
    double f = gGangWarsProvocation - gTimeStep * 0.0005000000237487257;
    gGangWarsProvocation = (float)(0.0 <= f ? f : 0.0);
    switch (gGangWarsState) {
        case 0:
            if (2.1f < gGangWarsProvocation)
                StartOffensiveGangWar();
            break;
        case 1:
            if (gTimeMs > g_9e2600 + 10000 && CreateAttackWave(gGangWaveBase < 0 ? 0 : gGangWaveBase, 0)) {
                gGangWarsState = 2;
                g_9e2600 = gTimeMs;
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
            PrintMessageNow(gText.Get("GW_CLR1"), 4500, 1, 1);
            AddToBrief(gText.Get("GW_CLR1"), -1, -1, -1, -1, -1, -1, 0);
            gGangWarsState = 3;
            g_9e2600 = gTimeMs;
            break;
        case 3:
            if (gTimeMs > g_9e2600 + 10000 && CreateAttackWave(gGangWaveBase + 1 < 0 ? 0 : gGangWaveBase + 1, 1)) {
                gGangWarsState = 4;
                g_9e2600 = gTimeMs;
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
            PrintMessageNow(gText.Get("GW_CLR2"), 4500, 1, 1);
            AddToBrief(gText.Get("GW_CLR2"), -1, -1, -1, -1, -1, -1, 0);
            gGangWarsState = 5;
            g_9e2600 = gTimeMs;
            break;
        case 5:
            if (gTimeMs > g_9e2600 + 10000 && CreateAttackWave(gGangWaveBase + 2 < 0 ? 0 : gGangWaveBase + 2, 2)) {
                gGangWarsState = 6;
                g_9e2600 = gTimeMs;
            }
            break;
        case 6:
            if (AttackWaveOvercome()) {
                MakePlayerGainInfluenceInZone(1.0f);
                DoStuffWhenPlayerVictorious();
            }
            break;
    }
    if (gGangWarsState != 0) {
        // the player stays within 50 m of the zone rectangle (or indoors)
        bool inside = true;
        if ((double)gGangZone->x1 - 50.0 > FindPlayerCoors(&c1, -1)->x)
            inside = false;
        else if ((double)gGangZone->x2 + 50.0 < FindPlayerCoors(&c2, -1)->x)
            inside = false;
        else if ((double)gGangZone->y1 - 50.0 > FindPlayerCoors(&c3, -1)->y)
            inside = false;
        else if ((double)gGangZone->y2 + 50.0 < FindPlayerCoors(&c4, -1)->y)
            inside = false;
        if (gCurrArea != 0 || inside)
            gGangZoneLastSeen = gTimeMs;
        else {
            unsigned away = gTimeMs - gGangZoneLastSeen;
            unsigned prevAway = gPrevTimeInMs - gGangZoneLastSeen;
            // both branches share one message tail in the original (0x449973): only the key differs
            const char* msgKey = 0;
            if (away > 30000) {
                gGangWarsProvocation = 0.0f;
                gGangWarsState = 0;
                ReleasePedsInAttackWave(1, 0);
                ReleaseCarsInAttackWave();
                Func_585ee0(0);
                msgKey = "GW_FLEE";
            } else if (away > 10000 && prevAway <= 10000)
                msgKey = "GW_WARN";
            if (msgKey) {
                // sic: the brief gets the warning
                PrintMessageNow(gText.Get(msgKey), 4500, 1, 1);
                AddToBrief(gText.Get("GW_WARN"), -1, -1, -1, -1, -1, -1, 0);
            }
        }
    }
    bool clamp = true;
    if (gGangWarsState == 0 && !CTheScripts::IsPlayerOnAMission() && FindPlayerCoors(&c4, -1)->z <= 950.0)
        clamp = false;
    if (clamp && gGangWarsTimeTillNextAttack <= 30000.0)
        gGangWarsTimeTillNextAttack = 30000.0f;
    switch (gGangWarsState2) {
        case 0:
            if (CTheScripts::IsPlayerOnAMission() || gGangWarsTrainingMission)
                break;
            if (FindPlayerVehicle(-1, false) && (FindPlayerVehicle(-1, false)->m_nVehicleSubType == 3 || FindPlayerVehicle(-1, false)->m_nVehicleSubType == 4))
                break;
            if (gGangWarsState == 0) {
                double e = gGangWarsTimeTillNextAttack;
                if (gWeatherRegion == 1)
                    gGangWarsTimeTillNextAttack = (float)(e - (double)GetTimeElapsedInMilliseconds());
                else
                    gGangWarsTimeTillNextAttack = (float)(e - (double)GetTimeElapsedInMilliseconds() * 0.05999999865889549);
            }
            if (!(0.0f <= gGangWarsTimeTillNextAttack))
                StartDefensiveGangWar();
            break;
        case 1: {
            CVector* p = FindPlayerCoors(&c4, -1);
            float dx = p->x - gAttackPos_9e2654.x, dy = p->y - gAttackPos_9e2654.y;
            if (sqrt(dy * dy + dx * dx) < 70.0f) {
                if (CreateDefendingGroup(0)) {
                    g_9e25e4 += 30000;
                    gGangWarsState2 = 2;
                }
                break;
            }
            g_9e25e4 -= GetTimeElapsedInMilliseconds();
            if (g_9e25e4 >= 0)
                break;
            PrintMessageNow(gText.Get("GW_NOSH"), 4500, 1, 1);
            AddToBrief(gText.Get("GW_NOSH"), -1, -1, -1, -1, -1, -1, 0);
            gGangWarsState2 = 0;
            MakeEnemyGainInfluenceInZone(gGangIndex, 30);
            Func_585ee0(0);
            gGangWarsTimeTillNextAttack = (float)CalculateTimeTillNextAttack();
            DecrementStat(0x44, 30.0f);
            break;
        }
        case 2:
            if (AttackWaveOvercome()) {
                gGangWarsState2 = 0;
                gGangWarsTimeTillNextAttack = (float)CalculateTimeTillNextAttack();
                PrintMessageNow(gText.Get("GW_WON"), 4500, 1, 1);
                AddToBrief(gText.Get("GW_WON"), -1, -1, -1, -1, -1, -1, 0);
                StrengthenPlayerInfluenceInZone(10);
                Func_585ee0(0);
                ReleasePedsInAttackWave(1, 0);
                break;
            }
            g_9e25e4 -= GetTimeElapsedInMilliseconds();
            if (g_9e25e4 >= 0)
                break;
            gGangWarsState2 = 0;
            gGangWarsTimeTillNextAttack = (float)CalculateTimeTillNextAttack();
            PrintMessageNow(gText.Get("GW_SLOW"), 4500, 1, 1);
            AddToBrief(gText.Get("GW_SLOW"), -1, -1, -1, -1, -1, -1, 0);
            MakeEnemyGainInfluenceInZone(gGangIndex, ReleasePedsInAttackWave(1, 0) * 3);
            Func_585ee0(0);
            DecrementStat(0x44, 30.0f);
            break;
    }
    if (gGangBlip) {
        if (gGangWarsState2 == 0 || gGangWarsState2 == 2) {
            ClearBlipByHandle(gGangBlip);
            gGangBlip = 0;
        } else {
            // the blip flashes faster as the time runs out
            int sh = 7;
            if (g_9e25e4 > 120000)
                sh = 10;
            else if (g_9e25e4 > 60000)
                sh = 9;
            else if (g_9e25e4 > 30000)
                sh = 8;
            if ((gTimeMs >> sh) & 1)
                ChangeBlipDisplay(gGangBlip, 0);
            else
                ChangeBlipDisplay(gGangBlip, 2);
        }
    }
    if (!gGangWarsState2)
        return;
    CVector* p = FindPlayerCoors(&c4, -1);
    float dx = p->x - gAttackPos_9e2654.x, dy = p->y - gAttackPos_9e2654.y;
    if (!(sqrt(dx * dx + dy * dy) < 150.0f))
        g_9e2632 = 0;
    else if (!g_9e2632) {
        StreamGangs(FindPlayerCoors(&c4, -1));
        g_9e2632 = 1;
    }
}
