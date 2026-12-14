#include "AEDoorAudioEntity.h"
// Boundary: unproven: objmap low confidence; split by CGarage / CStoredCar functions by address (0x449e50-0x450200); name is a theme. gta-reversed addresses and names were not used as proof.
#include "Common.h"
#include <stdlib.h>
#include "rw_min.h"
#include "Maths.h"
#include "PlayerPed.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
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
#include "AEAudioEntity.h"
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
#include "NodeAddress.h"
#include "PathIntersectionInfo.h"
#include "PhoneBooth.h"
#include "HandlingData.h"
#include "VehicleModelInfo.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
#include "Vector2D.h"
#include "Pickup.h"
#include "Bmx.h"
#include "Boat.h"
#include "Heli.h"
#include "Plane.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "Fx.h"
#include "FxManager.h"
#include "HudColours.h"
#include "PointRoute.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "StoredCar.h"
#include "Ped.h"
#include "Object.h"
#include <stddef.h>
#include "RGBA.h"
#include "DamageMgr.h"
#include "Entity.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "Sector.h"
#include "AEAudioGameState.h"
#include "Pool.h"
#include "Building.h"
#include "OnscreenTimer.h"
#include "SearchGridCell.h"
#include "CIntList8.h"
#include "rw_api.h"
#include "CPathSearchLink.h"
#include "RunningScript.h"
#include "Font.h"
#include "GameLogic.h"
// Ownership inferred from monotone .bss order between surrounding globals.
// names (here and gNumGarages, gGarageLastTimeHelpMessage, gCamShouldBeOutside, gNoResprays below): Android
// CGarages statics (same CGarages::Init/Save order; SET_FREE_RESPRAYS 0x335, SET_NO_RESPRAYS 0xa14)
char gRespraysAreFree; // 0x9e3a76
int gCarTypesCollected[4]; // 0x9e3a7c
int gPoliceCarsCollected; // 0x9e3a8c
int gBankVansCollected; // 0x9e3a90
int gCarsCollected; // 0x9e3a94
extern char gCheatActive[0x5c]; // 0x9e0c58

// Unit 0x443e60-0x44a000 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): game-logic
// state (0x4441f0) and more.
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
extern char gScriptCoopGameGoingOn;                                      // 0x9e2306
extern int gNumAfterDeathStartPoints;                                       // 0x9e230c


extern int gGameLogicState; // 0x9e2358

extern char gbLARiots;                                                                                // 0xbffc14
bool TestSegments2D(float px, float py, float dx, float dy, float qx, float qy, float ex, float ey); // 0x412340

float Func_56f540(unsigned short stat); // 0x56f540
// game logic per frame (CGameLogic::Update-like; name unproven): two-player distance warnings, player
// wasted (state 1) / busted (state 2) / too far apart (3) / 4, then the respawn after the fade
extern char gCutsceneProcessing;                                                                                 // 0xbd6f3e
extern char gByte;                                                                                    // 0x9146a0 wasted costs money
extern char gPenaltyForArrestApplies;                                                                             // 0x9146a1 busted costs money
extern char gLimitPlayerDistance;                                                                                 // 0x9146a2
extern char gFadeInAfterNextDeath;                                                                                 // 0xababfa
extern char gFadeInAfterNextArrest;                                                                                 // 0xababf9
extern unsigned char gPlayerIndex;                                                                    // 0xc100bc
extern float g2PlayerStartHeading;                                                                                // 0x9e2300 restart heading (radians)
extern CVector g2PlayerStartLocation;                                                                              // 0x9e244c restart position
extern char gCountDownToCarsAtStart;                                                                                 // 0x9e0c00
extern char gCountDownToPedsAtStart;                                                                                 // 0xc9bd1f
extern CText gText;                                                                                   // 0x949960
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief);                   // 0x594cb0
void PrintBig(const char* text, unsigned time, unsigned short style);                                 // 0x6ccc90
void Func_572640(int a);                                                                              // 0x572640
void Func_572980();                                                                                   // 0x572980
void UpdateSkip();                                                                                    // 0x445230 (defined below)
void Func_775fc0_445();                                                                               // 0x775fc0
bool Func_469de0();                                                                                   // 0x469de0
int RandomRange(int lo, int hi);                                                                      // 0x407320
void ClearPrints(bool keep);                                                                          // 0x6cb810
void Func_4256c0();                                                                                   // 0x4256c0
void Func_44d3c0();                                                                                   // 0x44d3c0
void ClearArea(CVector* centre, float radius, bool a3);                                               // 0x583470
void Func_465160(CVector pos, CVector* outPos, float* outHeading);                                    // 0x465160
void Func_465390(CVector pos, CVector* outPos, float* outHeading);                                    // 0x465390
void RestorePedsWeapons(CPlayerPed* ped);                                                             // 0x444ac0
void Remove2ndPlayerIfPresent();                                                                      // 0x444030
void CGameLogic_PassTime(int a);                                                                      // 0x444150
void RestorePlayerStuffDuringResurrection(CPlayerPed* ped, float x, float y, float z, float heading); // 0x444e10
void SortOutStreamingAndMemory(CVector* pos, float heading);                                          // 0x4440c0
void Func_443ef0(int param_1, float param_2, float param_3, float param_4);                           // 0x443ef0
void Func_568dc0();                                                                                   // 0x568dc0

// whether the ped may move in dir under the two-player distance limit 0x9146a2 (from the asm): not the
// follow-player and off screen / out of sight -> false; within the limit -> true; else only when dir
// points towards the other player
extern float gTwoPlayerMaxDistance;                                     // 0x9146a4 two-player max distance
extern CPlayerInfo gPlayerInfos[2];                                     // 0xc100d0
bool SkipCanBeActivated();                                              // 0x444250
void ClearSpaceForMissionEntity_48bfe0(const CVector* pos, CEntity* e); // 0x48bfe0
void SuspendCounter();                                                  // 0x57a7e0
void ResumeCounter();                                                   // 0x57a810
void LoadSceneCollision(CVector* pos);                                  // 0x40ff50
void StreamingLoadScene(float* pos);                                      // 0x40fd60
float FindGroundZFor2DCoord(float x, float y);                          // 0x5829f0
void SetHelpMessage_595090(const char* s);                              // 0x595090
void SetStatValue(unsigned short stat, float value);                    // 0x570900

void Func_585ee0(bool off); // 0x585ee0

void ClearBlip(unsigned type, int entity); // 0x5a52d0
CTask* GetWanderTaskByPedType(CPed* ped);  // 0x69ece0

extern int gGangWarsState;                                                                              // 0x9e2604
extern float gGangWarsProvocation;                                                                            // 0x9e25fc
unsigned CalculateTimeTillNextAttack();                                                           // 0x446c80
int ReleasePedsInAttackWave(char blips, char wander);                                             // 0x448b40 (count of peds released; defined above)
void MakeEnemyGainInfluenceInZone(int gang, int amount);                                          // 0x448ed0
void Func_585ee0(bool off);                                                                       // 0x585ee0
extern short gWeatherRegion;                                                                      // 0xd0d064 weather region
extern float gTimeStep;                                                                           // 0xc0fd50
void UpdateTerritoryUnderControlPercentage();                                                     // 0x446ce0
void StartOffensiveGangWar();                                                                     // 0x448f50
bool CreateAttackWave(int wave, int n);                                                           // 0x4476d0
bool AttackWaveOvercome();                                                                        // 0x448a30
bool MakePlayerGainInfluenceInZone(float f);                                                      // 0x448d70
void DoStuffWhenPlayerVictorious();                                                               // 0x449300
void StartDefensiveGangWar();                                                                     // 0x447220
bool CreateDefendingGroup(int unused);                                                            // 0x448290 (the callers push an argument it never reads)
void StrengthenPlayerInfluenceInZone(int a);                                                      // 0x448e50
void DecrementStat(unsigned short stat, float v);                                                            // 0x570810
unsigned Func_41cbe0();                                                                           // 0x41cbe0 the frame time in ms
void ChangeBlipDisplay(int handle, unsigned char display);                                        // 0x5a0f00
void Func_5a5520(int blip);                                                                       // 0x5a5520
void StreamGangs(CVector*);                                                                       // 0x40b630
void PrintMessageNow(const char* text, int time, short style, char brief);                        // 0x6ccaa0
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890

extern unsigned gCarColours[128]; // 0xbc5bc0 (RGBA)

extern float gGangWarsProvocation;             // 0x9e25fc
extern unsigned char gPlayerIndex; // 0xc100bc

bool Func_469de0();    // 0x469de0
extern float gGangWarsProvocation; // 0x9e25fc
extern char gCanTriggerGangWarWhenOnAMission;  // 0x9e2633

extern float gGangWarsTimeTillNextAttack;                      // 0x9e25e8
unsigned int CalculateTimeTillNextAttack(); // 0x446c80
void EndGangWar(char);                      // 0x4493d0

// ============================================================================
// Drafted functions (25 functions)
// ============================================================================

extern unsigned char gClockHours;     // 0xbfd4c7
extern unsigned char gClockMinutes;   // 0xbfd4c6
extern unsigned char gClockDayOfWeek; // 0xbfd4c3
extern int gEntryExitStackPosn;                  // 0x9e22a0
extern int gPedTypeGroups[30];        // 0x945d98
extern short gGroupCounts[60];        // 0xc9c018

void WorldRemove(class CEntity* e);                                            // 0x57c480
void Func_5bc1d0(CPed* ped, char keepFatMuscle);                               // 0x5bc1d0
void StreamingDisableTimer();                                                  // 0x57a8b0
float Func_57a4c0(CVector pos);                                                // 0x57a4c0
RwCamera* RwCameraSetFarClipPlane(RwCamera* camera, float farClip);            // 0x822ab0
void RemoveRequestedModels();                                                  // 0x40f6e0
void DeleteRwObjectsAwayFrom(float* pos);                                      // 0x409580
void Func_407d60();                                                            // 0x407d60
void Func_54c670(int);                                                         // 0x54c670
void Func_56be00(CVector* pos, float heading, int unused);                     // 0x56be00 (every caller pushes a third int)
void StreamingEnableTimer();                                                   // 0x57a920
void IncrementStat_572cd0(unsigned short stat, float v);                       // 0x572cd0
void SetTimeOfDay(unsigned char hours, unsigned char minutes, char dayOfWeek); // 0x53b260
// GetWeaponInfo_7771e0 (0x7771e0) is declared in Weapon.h                                        // 0x7771e0
void __stdcall Func_573df0();                                                                           // 0x573df0 (never reads ecx: a plain stdcall)
void DeleteRwObjectsNotInArea(int);                                                                     // 0x409870
void Func_44d000();                                                                                     // 0x44d000
void Func_4a0db0();                                                                                     // 0x4a0db0
void WorldAdd(class CEntity* e);                                                                        // 0x57c410
void Func_5951b0();                                                                                     // 0x5951b0
void StreamZonePeds(CVector*);                                                                          // 0x40b0e0
void Func_578940(char);                                                                                 // 0x578940
void ScriptResetForEffects();                                                                                     // 0x740290
void Func_5bc2b0(CPed* ped);                                                                            // 0x5bc2b0
void Func_724300();                                                                                     // 0x724300
void InitRandomOrder(int);                                                                              // 0x422900
int GetRandomOrderItem(int);                                                                            // 0x422930
float Func_586140(CZone* a, CZone* b);                                                                  // 0x586140
int SetCoordBlip(unsigned char type, CVector pos, int unused, unsigned char display, const char* name); // 0x5a09f0 (the original pushes a 5th argument here, the script name; the callee never reads it)
void SetBlipSprite(int handle, char v);                                                                 // 0x5a0f50
void RequestModel_408b00(int id, int flags);                                                            // 0x408b00
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out, CNodeAddress* nodeA,
                    CNodeAddress* nodeB, float* t, bool cars, int noClosest);             // 0x425a60
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                     // 0x582a50
float RandomFloat(float, float);                                                          // 0x41cc40
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName); // 0x5a0b70
void ChangeBlipScale(int, int);                                                           // 0x5a0ea0
void ChangeBlipColour(unsigned handle, int colour);                                       // 0x5a0c80
int Func_632290(int);                                                                     // 0x632290
CAutomobile* Draft_42d630(int modelIndex, CVector target);                                // 0x42d630
char Func_4317b0_41e(CEntity*, CVector*, int, int);                                       // 0x4317b0
void SetUpCarOccupants(CVehicle*, int, int, int, int, int);                               // 0x422980
int GetPedTypeBit(int a0);                                                                // 0x6251d0
CVehicle* CreateCar(int model, CVector pos, bool missionCleanup);                         // 0x434170
CZoneInfo* GetZoneInfo(float* pos, CZone** zone);                                         // 0x585e90

void Func_73b830(); // 0x73b830

extern int gScreenW;                                                                    // 0xca3db0
extern int gScreenH;                                                                    // 0xca3db4
extern CNodeAddress gS_9ef5bc[8];                                                       // 0x9ef5bc (defined below); also read as dwords
extern int gCarsCollected;                                                                // 0x9e3a94
extern int gBankVansCollected;                                                                // 0x9e3a90
extern int gPoliceCarsCollected;                                                                // 0x9e3a8c
extern int gCarTypesCollected[4];                                                             // 0x9e3a7c
extern CStoredCar gStoredCars[20][4];                                                   // 0x9e2668 (defined below)
extern unsigned gGarageMsgStart;                                                        // 0x9e3ab0
extern unsigned gGarageMsgEnd;                                                          // 0x9e3aac
extern CText gText;                                                                     // 0x949960
void FontSetScale(float w, float h);                                                    // 0x736c00
void FontSetCentreSize(float a);                                                              // 0x736d80
void FontSetColor(CRGBA c);                                                             // 0x736ca0
void FontSetDropColor(CRGBA c);                                                              // 0x736db0
void InsertNumbers(const char* s, int a, int b, int c, int d, int e, int f, char* out); // 0x6cb9c0
void PrintString(float x, float y, const char* s);                                      // 0x738180

extern char gMsg[8];             // 0x9e3aa4 key
extern unsigned gGarageMsgStart; // 0x9e3ab0
extern unsigned gGarageMsgEnd;   // 0x9e3aac
extern int gMsgNum1;             // 0x9e3aa0
extern int gMsgNum2;             // 0x9e3a9c

void WorldAdd(class CEntity* e);               // 0x57c410
void RequestModel_408b00(int id, int flags);   // 0x408b00
void RequestVehicleUpgrade(int id, int flags); // 0x409010
bool HasVehicleUpgradeLoaded(int id);          // 0x407a30

extern char gNoResprays; // 0x9e3a75

extern float gTimeStep; // 0xc0fd50

extern unsigned char gPlayerIndex; // 0xc100bc

int FindGarageForObject_44d5a0(CEntity* obj); // 0x44d5a0 (alias against same-unit inlining)

// CGarage::Update (0x44dfa0) and what it uses. Garage fields by offset: door position +0x38, timer +0x3c,
// target vehicle +0x40, type +0x4c, state +0x4d, flags +0x4e
extern char gCamShouldBeOutside;                                                                  // 0x9e3a74
extern char gNoBombCharge;                                                             // 0x9e3a77 (bomb shops don't charge)
extern char gRespraysAreFree;                                                   // 0x9e3a76 (resprays don't charge)
extern char gNoResprays;                                                                  // 0x9e3a75
extern int gLastResprayGarage;                                                         // 0x9e3a6c
extern unsigned char gPlayerIndex;                                                     // 0xc100bc
extern unsigned gCarColours[128];                                                      // 0xbc5bc0 (RGBA)
CVector* FindPlayerCoors_560ce0(CVector* out, int player);                             // 0x560ce0
void IncrementStat_572cd0(unsigned short stat, float v);                               // 0x572cd0
float Func_56f540(unsigned short stat);                                                // 0x56f540
void SetStatValue(unsigned short stat, float v);                                       // 0x570900
void RequestModel_408b00(int id, int flags);                                           // 0x408b00
float RandomFloat(float lo, float hi);                                                 // 0x41cc40
void Func_57fcb0(float x0, float y0, float x1, float y1);                              // 0x57fcb0
void DraftFunc_70ad60_70c3a0(CVehicle* v);                                             // 0x70c3a0
bool CanBeResprayed_44a890(CVehicle* v);                                               // 0x44a890
void ShowGarageMessage_44aa80(const char* key, short a, unsigned short time, short b); // 0x44aa80
void GiveDetonator_44b530();                                                           // 0x44b530
int StoredCarsIndex_44b9c0(int type);                                                  // 0x44b9c0
int Func_44d460(char type);                                                            // 0x44d460

void FindObjectsIntersectingCube(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool buildings, bool vehicles,
                                 bool peds, bool objects, bool dummies); // 0x582110 (World.cpp)

extern char gCamShouldBeOutside;               // 0x9e3a74

extern float gTimeStep; // 0xc0fd50

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
void RequestModel_408b00(int id, int flags); // 0x408b00
static int ClampPathCoordinate_4511(float coordinate);

void StreamingRemoveModel(int id);                                                // 0x408cd0
extern char g_9e6a6f;                                                           // 0x9e6a6f: extra position pending
extern unsigned gPrevTimeInMs;                                                  // 0xc0fd6c
extern unsigned gTimeMs;                                                        // 0xc0fd74
CVector* FindPlayerCoors_560ce0(CVector* out, int player);                      // 0x560ce0
void RequestModel_408b00(int id, int flags);                                    // 0x408b00
void StreamingRemoveModel(int id);                                                // 0x408cd0
float DistSqPointSegment(const CVector& a, const CVector& b, const CVector& p); // 0x411230
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);           // 0x582a50 (World.cpp)

extern CNodeAddress g_9ea710[5000];                                        // 0x9ea710 (defined below) nodes whose distance (+0xe) to reset to 0x7ffe
void PrintMessageNow(const char* text, int time, short style, char brief); // 0x6ccaa0

extern unsigned int gGarageMsgEnd;   // 0x9e3aac
extern unsigned int gGarageMsgStart; // 0x9e3ab0

extern ObjectPool<CBuilding>* gBuildingPool; // 0xc018b0 (0x38-byte slots; include/Pools.h declares it with the other pools)
extern unsigned int g_9e69e4;                // 0x9e69e4
extern char gStatNameBuf[356];               // 0xbfe9b0
extern unsigned int g_9ef5f4;                // 0x9ef5f4

extern unsigned int _ftol2_sse();                               // 0x853e30
extern float __CIatan2();                                       // 0x8547ea
void SuspendCounter();                                          // 0x57a7e0
void ResumeCounter();                                           // 0x57a810
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
void PhoneAnimFinishCB(CAnimBlendAssociation* param_1, void* data);   // 0x458260
void Func_458160(CAnimBlendAssociation* param_1, void* data);   // 0x458160
extern float GetATanOfXY(float a0, float a1);                   // 0x54cbd0
extern char gReplayMode;
CGarage* gPrevGarageInside;      // 0x9e3a68
int gGarageLastTimeHelpMessage;                // 0x9e3a70
unsigned int gNumGarages; // 0x9e3ab4
char gCamShouldBeOutside;                   // 0x9e3a74

unsigned int gGarageMsgEnd;   // 0x9e3aac
unsigned int gGarageMsgStart; // 0x9e3ab0
char g_9e3a98_44a;            // 0x9e3a98
char gNoBombCharge;           // 0x9e3a77
int g_9e3a78_44a;             // 0x9e3a78
int gLastResprayGarage;       // 0x9e3a6c
char gNoResprays;                // 0x9e3a75

// Garages (0xd8 each at 0x9e3ac0, count 0x9e3ab4): base corner, two edge directions (normalised)
// and lengths, top z, xy bounds, name, type, flags. Fields by offset.
// The path finder at 0x9e6a90 (fields by offset, per area 0..63: nodes +0x804, +0x924, +0xa44, +0xb64,
// +0xc84, +0xda4; counts: nodes +0xfa4, vehicle nodes +0x10c4, +0x11e4, +0x1304, links +0x1424).
// Node: 0x1c bytes, compressed position (shorts, 1/8 m) at +8, flags +0x18 (bit 5) / +0x19 (bit 0).
// (CGarage: include/Garage.h)
static inline CVector* PosOf_44b(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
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

char gMsg[8]; // 0x9e3aa4
int gMsgNum1; // 0x9e3aa0
int gMsgNum2; // 0x9e3a9c

static CMatrix* MatrixOf_44a(CPlaceable* p) {
    if (!p->m_matrix) {
        p->AllocateMatrix();
        p->m_placement.UpdateMatrix((CMatrix*)p->m_matrix);
    }
    return (CMatrix*)p->m_matrix;
}

CStoredCar gStoredCars[20][4]; // 0x9e2668 (4 records of 0x40 per garage type; 20 types: StoredCarsIndex_44b9c0 returns 0..19)

static __forceinline float DistFromCentreSq_44d(CGarage* g) {
    CVector p;
    float dy = FindPlayerCoors_560ce0(&p, -1)->y - (g->m_fBackCoord + g->m_fFrontCoord) * 0.5;
    float ddy = (FindPlayerCoors_560ce0(&p, -1)->y - (g->m_fBackCoord + g->m_fFrontCoord) * 0.5) * dy;
    float dx = FindPlayerCoors_560ce0(&p, -1)->x - (g->m_fLeftCoord + g->m_fRightCoord) * 0.5;
    return (FindPlayerCoors_560ce0(&p, -1)->x - (g->m_fLeftCoord + g->m_fRightCoord) * 0.5) * dx + ddy;
}
static __forceinline void ClearAround_44d(CGarage* g) {
    Func_57fcb0(g->m_fLeftCoord - 10.0, g->m_fFrontCoord - 10.0, g->m_fRightCoord + 10.0, g->m_fBackCoord + 10.0);
}
static __forceinline float VehDistSq_44d(CGarage* g) {
    CVector* p = PosOf_44b((CEntity*)FindPlayerVehicle(-1, false));
    return g->CalcDistToGarageRectangleSquared(PosOf_44b((CEntity*)FindPlayerVehicle(-1, false))->x, p->y);
}
// a macro: the original evaluates both entity expressions (FindPlayerVehicle) in each of the four reads
#define Dist2DSq_44d(a, b) \
    ((PosOf_44b(a)->x - PosOf_44b(b)->x) * (PosOf_44b(a)->x - PosOf_44b(b)->x) + (PosOf_44b(a)->y - PosOf_44b(b)->y) * (PosOf_44b(a)->y - PosOf_44b(b)->y))
static __forceinline void TakeMoney_44d(int amount) {
    int& m = gPlayerInfos[gPlayerIndex].m_nMoney;
    if (m > 0) {
        int v = m - amount;
        m = v < 0 ? 0 : v;
    }
}
unsigned gGarageCheckedThisFrame; // 0x9e64f0 garage checked this frame
// 0x8993a0 target: ??__EgGarages@@YAXXZ
// 0x89d280 target: ??__FgGarages@@YAXXZ
CGarage gGarages[50]; // 0x9e3ac0

// the rw frame matrix from the entity's matrix (or placement)
// 0x449e50
void CEntity::UpdateRW() {
    if (!m_rwObject)
        return;
    RwMatrix* rw = &m_rwObject->parent->modelling;
    if (m_matrix)
        m_matrix->UpdateRwMatrix(rw);
    else
        m_placement.UpdateRwMatrix(rw);
}

// 0x449ea0
tHandlingData* CHandlingMgr::Func_449ea0(unsigned char id) { return &m_aVehicleHandling[id]; }

// 0x449ee0
void CAEAudioEntity::Func_449ee0() { this->~CAEAudioEntity(); }

// the "SKIP" trip (one player; state 0x9e2358, timer 0x9e2354, destination 0x9e2374 with heading
// 0x449f00
void CVehicle::SetDirtLevel(float v) { m_fDirtLevel = v; }

// 0x449f10
CAEDoorAudioEntity* CAEDoorAudioEntity::Func_449f10() {
    this->CAEDoorAudioEntity::CAEDoorAudioEntity();
    return this;
}

// 0x449f30
void CAEAudioEntity::Func_449f30() { this->~CAEAudioEntity(); }

// 0x449f40
void CGarage::Func_449f40(unsigned char a0) { m_nDoorState = a0; }

// 0x449f50
unsigned char CGarage::Func_449f50() { return m_nDoorState; }
// 0x449f70
unsigned* Func_449f70(int a0) { return &gCarColours[a0]; }

// 0x449f80
void Func_449f80(char a0, char a1) {
    g_916448 = a0;
    g_916449 = a1;
}

// 0x449fc0
CGarage::CGarage() {}

// 0x449ff0
CGarage::~CGarage() {}
// 0x44a000
void Func_44a000() {
    gNumGarages = 0;
    gGarageMsgEnd = 0;
    gGarageMsgStart = 0;
    g_9e3a98_44a = 0;
    gNoBombCharge = 0;
    gCarsCollected = 0;
    gBankVansCollected = 0;
    gPoliceCarsCollected = 0;
    for (int i = 0; i < 4; i++)
        gCarTypesCollected[i] = 0;
    g_9e3a78_44a = -1;
    gGarageLastTimeHelpMessage = 0;
    gLastResprayGarage = -1;
    gNoResprays = 0;
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 20; i++)
            gStoredCars[i][j].m_wModelIndex = 0;
}

// 0x44a090
void InitialiseGarageAudio() {
    gNumGarages = 0;
    for (int i = 0; i < 50; i++)
        gGarages[i].m_GarageAudio.Reset();
}

// adds a garage (corner p1, neighbours p2 and p3, top z); returns its index
// 0x44a0c0
unsigned short AddGarage_44a0c0(float x1, float y1, float z1, float x2, float y2, float x3, float y3, float ztop,
                                char type, int, const char* name, unsigned char flags) {
    unsigned n = gNumGarages;
    CGarage* g = &gGarages[n];
    g->m_fLeftCoord = Min4_44a(x1, x2, x3, x2 + x3 - x1);
    g->m_fRightCoord = Max4_44a(x1, x2, x3, x2 + x3 - x1);
    g->m_fFrontCoord = Min4_44a(y1, y2, y3, y2 + y3 - y1);
    g->m_fBackCoord = Max4_44a(y1, y2, y3, y2 + y3 - y1);
    g->m_vPosn.x = x1;
    g->m_vPosn.y = y1;
    g->m_vPosn.z = z1;
    g->m_vDirectionA.x = x2 - x1;
    g->m_vDirectionA.y = y2 - y1;
    g->m_vDirectionB.x = x3 - x1;
    g->m_vDirectionB.y = y3 - y1;
    g->m_fTopZ = ztop;
    g->m_fWidth = sqrtf(g->m_vDirectionA.x * g->m_vDirectionA.x + g->m_vDirectionA.y * g->m_vDirectionA.y);
    g->m_vDirectionA.x /= g->m_fWidth;
    g->m_vDirectionA.y /= g->m_fWidth;
    g->m_fHeight = sqrtf(g->m_vDirectionB.x * g->m_vDirectionB.x + g->m_vDirectionB.y * g->m_vDirectionB.y);
    g->m_vDirectionB.x /= g->m_fHeight;
    g->m_vDirectionB.y /= g->m_fHeight;
    g->m_nType = type;
    g->m_nOriginalType = type;
    strncpy(g->m_anName, name, 7);
    unsigned char& b = g->m_nFlags;
    if (flags & 1) b |= 8;
    else b &= 0xf7;
    if (flags & 2) b |= 0x10;
    else b &= 0xef;
    if (flags & 4) b |= 0x20;
    else b &= 0xdf;
    gNumGarages = n + 1;
    return (unsigned short)n;
}

// garage by name (+0x44), -1 if none
// 0x44a550
short FindGarageIndex(const char* name) {
    for (short i = 0; (unsigned)i < gNumGarages; i++)
        if (!_stricmp(name, gGarages[i].m_anName))
            return i;
    return -1;
}

// garage type (+0x4c); types 2..5 open (door +0x4d, door position +0x38 = 1), 0x2b keeps the door
// 0x44a5a0
void SetGarageType(short i, unsigned char type) {
    CGarage* g = &gGarages[i];
    g->m_nType = type;
    if (type < 2 || (type > 5 && type != 0x2b)) {
        g->m_nDoorState = 0;
        g->m_fDoorPosition = 0.0f;
    } else if (type <= 5) {
        if (g->m_nDoorState)
            return;
        g->m_nDoorState = 1;
        g->m_fDoorPosition = 1.0f;
    }
}

// a respray garage ('$' / '%' / '&' types) takes the vehicle by its handling flags (0x2000000, 0x4000000,
// neither)
// 0x44a5f0
bool CGarage::RightModTypeForThisGarage(CVehicle* v) {
    if (!v)
        return false;
    tHandlingData* h = &gHandlingMgr.m_aVehicleHandling[(unsigned char)((CVehicleModelInfo*)gModelInfos[v->m_modelIndex])->m_nHandlingId];
    switch (m_nType) {
        case '$':
            if (h->m_nHandlingFlags & 0x2000000)
                return true;
            break;
        case '%':
            if (h->m_nHandlingFlags & 0x4000000)
                return true;
            break;
        case '&':
            if (!(h->m_nHandlingFlags & 0x6000000))
                return true;
            break;
    }
    return false;
}
// draws the current garage message (with up to two numbers) while it is due, else clears it
// 0x44a660
void PrintGarageMessages() {
    if (gTimeMs < gGarageMsgStart || gTimeMs >= gGarageMsgEnd) {
        gMsg[0] = 0;
        return;
    }
    CRGBA c;
    FontSetScale((float)((float)gScreenW / 640.0 * 0.5), (float)((float)gScreenH / 448.0 * 1.399999976158142));
    FontSetProportional(1);
    FontSetBackground(0, 0);
    FontSetCentreSize((float)((float)gScreenW - (float)gScreenW / 640.0 * 230.0));
    FontSetOrientation(0);
    FontSetFontStyle(2);
    FontSetColor(*gHudColours.GetRGBA(&c, 3));
    FontSetEdge(2);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    // the original repeats the PrintString call (with its float arguments) in each branch
    if (gMsgNum2 >= 0) {
        const char* text = gText.Get(gMsg);
        InsertNumbers(text, gMsgNum1, gMsgNum2, -1, -1, -1, -1, gGxtBuf);
        PrintString((float)(gScreenW / 2), (float)((float)gScreenH / 448.0 * 155.0), gGxtBuf);
    } else if (gMsgNum1 >= 0) {
        const char* text = gText.Get(gMsg);
        InsertNumbers(text, gMsgNum1, -1, -1, -1, -1, -1, gGxtBuf);
        PrintString((float)(gScreenW / 2), (float)((float)gScreenH / 448.0 * 155.0), gGxtBuf);
    } else
        PrintString((float)(gScreenW / 2), (float)((float)gScreenH / 448.0 * 155.0), gText.Get(gMsg));
}

// a respray garage takes the vehicle: not 0x70c4c0, not vehicle type 10 and not one of the models 0x197,
// 0x1a0, 0x1af, 0x1b5 (and -2)
// 0x44a890
bool CanBeResprayed_44a890(CVehicle* v_) {
    CVehicle* v = v_;
    if (v->IsLawEnforcementVehicle() || v->m_nVehicleSubType == 10)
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
// tips a garage door object: at = (-sin a * up.y, sin a * up.x, cos a) with a = -f * pi/2, right = up x at
// 0x44a8e0
void TiltDoor_44a8e0(CPlaceable* door, float f) {
    f = (-f * HALF_PI);
    float s = sin(f);
    f = cos(f); // the original keeps cos in the parameter's slot
    float c = f;
    MatrixOf_44a(door);
    CMatrix* mp = door->m_matrix; // sic: the original reuses this pointer after its null path
    if (!mp) {
        door->AllocateMatrix();
        door->m_placement.UpdateMatrix((CMatrix*)door->m_matrix);
    }
    CVector at;
    f = s * mp->up.x; // at.y goes through the parameter's slot
    at.y = f;
    at.x = -s * mp->up.y;
    at.z = c;
    CVector r;
    r = CrossProduct(mp->up, at);
    CMatrix* m = MatrixOf_44a(door);
    m->right.x = r.x;
    MatrixOf_44a(door)->right.y = r.y;
    MatrixOf_44a(door)->right.z = r.z;
    MatrixOf_44a(door)->at.x = at.x;
    MatrixOf_44a(door)->at.y = at.y;
    MatrixOf_44a(door)->at.z = at.z;
}
// shows a garage message for time ms; the same message while it shows only keeps showing (restarted 500 ms
// back once older than that)
// 0x44aa80
void ShowGarageMessage_44aa80(const char* key, short num1, unsigned short time, short num2) {
    bool same = strcmp(key, gMsg) == 0;
    unsigned now = gTimeMs;
    unsigned end;
    if (same && now >= gGarageMsgStart && now <= gGarageMsgEnd) {
        if (now - gGarageMsgStart <= 500)
            return;
        gGarageMsgStart = now - 500;
        end = gGarageMsgStart + time;
    } else {
        strcpy(gMsg, key);
        gGarageMsgStart = now;
        end = time + gGarageMsgStart;
    }
    gMsgNum2 = num2;
    gMsgNum1 = num1;
    gGarageMsgEnd = end;
}

// 0x44ab30
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_44ab30(short param_1, CVehiclePoolSlot* param_2) {
    if (param_2 == 0) {
        gGarages[param_1].m_pTargetCar = param_2;
        return;
    }
    gGarages[param_1].m_pTargetCar = param_2;
    CGarage* target = &gGarages[param_1];
    ((CEntity*)param_2)->RegisterReference((CEntity**)&target->m_pTargetCar);
    if (gGarages[param_1].m_nDoorState == '\x05') {
        gGarages[param_1].m_nDoorState = 0;
    }
    return;
}

// 0x44ab80
bool Func_44ab80(short a0) { return gGarages[a0].m_nDoorState == 5; }

// 0x44aba0
void SetGarageFlag2(short i) {
    CGarage* g = &gGarages[i];
    g->m_nFlags |= 2;
}

// flag 2 cleared; a type 0xb garage with its door state 0 gets state 3
// 0x44abc0
void ClearGarageFlag2(short i) {
    CGarage* g = &gGarages[i];
    g->m_nFlags &= 0xfd;
    if (g->m_nType == 0xb && g->m_nDoorState == 0)
        g->m_nDoorState = 3;
}

// the garage's door state (+0x4d) is 1 or 4
// 0x44abf0
bool IsGarageDoorState1Or4(short i) {
    CGarage* g = &gGarages[i];
    if (g->m_nDoorState == 1 || g->m_nDoorState == 4)
        return true;
    return false;
}

// 0x44ac20
bool IsField4dZero(short i) {
    if (gGarages[i].m_nDoorState)
        return false;
    return true;
}

// 0x44ac40
void CGarage::OpenThisGarage() {
    if (m_nDoorState) {
        if (m_nDoorState != 2) {
            if (m_nDoorState == 5) {
                m_nDoorState = 3;
            }
            return;
        }
    }
    m_nDoorState = 3;
}

// 0x44ac60
void CGarage::CloseThisGarage() {
    if (m_nDoorState != 1) {
        if (m_nDoorState == 3) {
            m_nDoorState = 2;
        }
        return;
    }
    m_nDoorState = 2;
}

// squared 2D distance from the garage's xy bounds (+0x28..+0x34)
// 0x44ac70
float CGarage::CalcDistToGarageRectangleSquared(float x, float y) {
    float dx, dy;
    if (x < m_fLeftCoord)
        dx = x - m_fLeftCoord;
    else if (m_fRightCoord < x)
        dx = x - m_fRightCoord;
    else
        dx = 0.0f;
    if (y < m_fFrontCoord)
        dy = y - m_fFrontCoord;
    else if (m_fBackCoord < y)
        dy = y - m_fBackCoord;
    else
        dy = 0.0f;
    return dx * dx + dy * dy;
}

// garage flag bit 2: read and cleared
// 0x44ad00
unsigned char Func_44ad00(short param_1) {
    unsigned char r = gGarages[param_1].m_nFlags >> 2 & 1;
    gGarages[param_1].m_nFlags &= ~4;
    return r;
}
// a stored car back as a vehicle once its model and upgrades are loaded (else requested, 0 returned): type
// by the model's vehicle type, position, forward, flags, upgrades and colours from the record
// 0x44ad30
CVehicle* CStoredCar::RestoreCar() {
    RequestModel_408b00(this->m_wModelIndex, 8);
    for (int i = 0; i < 15; i++) {
        short u = m_awCarMods[i];
        if ((unsigned short)u != 0xffff)
            RequestVehicleUpgrade(u, 0);
    }
    if (gStreamingInfo[this->m_wModelIndex].loadState != 1)
        return 0;
    for (int i = 0; i < 15; i++) {
        short u = m_awCarMods[i];
        if ((unsigned short)u != 0xffff && !HasVehicleUpgradeLoaded(u))
            return 0;
    }
    g_916449 = m_anCompsToUse[1];
    g_916448 = m_anCompsToUse[0];
    int model = this->m_wModelIndex;
    void* m;
    CVehicle* v;
    switch (((CVehicleModelInfo*)gModelInfos[model])->m_nVehicleType) { // a vehicle model: the cases make the vehicle class
        case 1:
            v = new CMonsterTruck(model, 1);
            break;
        case 2:
            v = new CQuadBike(model, 1);
            break;
        case 3:
            v = new CHeli(model, 1);
            break;
        case 4:
            v = new CPlane(model, 1);
            break;
        case 5:
            v = new CBoat(model, 1);
            break;
        case 9:
            v = new CBike(model, 1);
            ((CBike*)v)->m_bikeFlags |= 0x10; // also through NULL, sic
            break;
        case 10:
            v = new CBmx(model, 1);
            ((CBike*)v)->m_bikeFlags |= 0x10;
            break;
        case 11:
            v = new CTrailer(model, 1);
            break;
        default:
            v = new CAutomobile(model, 1, true);
            break;
    }
    float px = this->m_vPosn.x, py = this->m_vPosn.y, pz = this->m_vPosn.z;
    CMatrixLink* mat = v->m_matrix;
    if (mat) {
        mat->pos.x = px;
        mat->pos.y = py;
        mat->pos.z = pz;
    } else {
        v->m_placement.x = px;
        v->m_placement.y = py;
        v->m_placement.z = pz;
    }
    float fx = (float)((signed char)m_nPackedForwardX / 100.0), fy = (float)((signed char)m_nPackedForwardY / 100.0),
          fz = (float)((signed char)m_nPackedForwardZ / 100.0);
    v->m_matrix->up.x = fx;
    v->m_matrix->up.y = fy;
    v->m_matrix->up.z = fz;
    v->m_matrix->right.x = fy;
    v->m_matrix->right.y = -fx;
    v->m_matrix->right.z = 0.0f;
    v->m_typeStatus = (v->m_typeStatus & 7) | 0x20;
    v->m_matrix->at.x = 0.0f;
    v->m_matrix->at.y = 0.0f;
    v->m_matrix->at.z = 1.0f;
    v->m_driver = 0;
    v->m_vehicleAudio.m_AuSettings.RadioStation = m_nRadioStation;
    v->m_vehicleFlagBytes[0] &= 0x7f;
    v->m_vehicleFlagBytes[2] |= 2;
    v->m_nHandlingFlags = this->m_nHandlingFlags;
    v->m_nDoorLock = 1;
    if (v->m_nVehicleType == 0)
        v->m_bombFlags ^= (m_nBombType ^ (char)v->m_bombFlags) & 7;
    unsigned char f = m_nStoredCarFlags;
    if (f & 1)
        v->m_physicalFlags |= 0x40000;
    if (m_nStoredCarFlags & 2)
        v->m_physicalFlags |= 0x80000;
    if (m_nStoredCarFlags & 4)
        v->m_physicalFlags |= 0x800000;
    if (m_nStoredCarFlags & 8)
        v->m_physicalFlags |= 0x100000;
    if (m_nStoredCarFlags & 0x10)
        v->m_physicalFlags |= 0x200000;
    if (m_nStoredCarFlags & 0x20) {
        v->m_vehicleLowerFlagBytes[2] |= 0x10;
        v->m_vehicleAudio.m_AuSettings.BassSetting = 1;
    }
    if (m_nStoredCarFlags & 0x40)
        v->m_nHandlingFlags |= 0x20000;
    if (m_nStoredCarFlags & 0x80)
        v->m_nHandlingFlags |= 0x80000;
    for (int i = 0; i < 15; i++)
        v->m_anUpgrades[i] = m_awCarMods[i];
    v->Func_71d8c0();
    v->SetRemap((signed char)m_nPaintJob);
    v->m_vehicleFlagBytes[0] &= 0xef;
    v->m_nNitroBoosts = m_nNitroBoosts;
    v->m_nPrimaryColor = m_nPrimaryColor;
    v->m_nSecondaryColor = m_nSecondaryColor;
    v->m_nTertiaryColor = m_nTertiaryColor;
    v->m_vehicleFlagBytes[3] |= 4;
    v->m_nQuaternaryColor = m_nQuaternaryColor;
    (void)f;
    return v;
}

// lines the (up to 3) stored cars up across the garage: 4 m apart through the centre (0.5 m up) along the
// first edge, facing along the other edge
// 0x44b210
void CGarage::NeatlyLineUpStoredCars(CStoredCar* sc) {
    float half = 0.5f;
    CVector c;
    c.x = m_vPosn.x;
    c.y = m_vPosn.y;
    c.z = (float)(m_vPosn.z + 0.5);
    float l1 = m_fWidth;
    c.x = m_vDirectionA.x * l1 * half + c.x;
    c.y = m_vDirectionA.y * l1 * half + c.y;
    c.z = 0.0f * l1 * half + c.z;
    float l2 = m_fHeight;
    c.x = m_vDirectionB.x * l2 * half + c.x;
    c.y = m_vDirectionB.y * l2 * half + c.y;
    c.z = l2 * 0.0f * half + c.z;
    CVector d;
    d.x = m_vDirectionA.x;
    d.y = m_vDirectionA.y;
    d.z = 0.0f;
    d.Normalise();
    float fx = d.y, fy = -d.x;
    d.x = (float)(d.x * 4.0);
    d.y = (float)(d.y * 4.0);
    d.z = (float)(d.z * 4.0);
    c.x = c.x - d.x;
    c.y = c.y - d.y;
    c.z = c.z - d.z;
    for (int k = 0; k < 3 && sc[k].m_wModelIndex; k++) {
        float f = (float)k;
        sc[k].m_vPosn.x = f * d.x + c.x;
        sc[k].m_vPosn.y = f * d.y + c.y;
        sc[k].m_vPosn.z = f * d.z + c.z;
        sc[k].m_nPackedForwardX = (char)(int)(fx * 100.0);
        sc[k].m_nPackedForwardY = (char)(int)(fy * 100.0);
        sc[k].m_nPackedForwardZ = (char)(int)(0.0f * 100.0);
    }
}

// the stored cars (4 records of 0x40; model short at +0x12) are put back into the world; true when none is
// left
// 0x44b420
bool CGarage::RestoreCarsForThisHideOut(CStoredCar* sc) {
    for (int i = 0; i < 4; i++) {
        CStoredCar* r = &sc[i];
        if (!r->m_wModelIndex)
            continue;
        CVehicle* v = r->RestoreCar();
        if (!v)
            continue;
        v->m_vehicleLowerFlagBytes[1] &= 0xdf;
        WorldAdd(v);
        r->m_wModelIndex = 0;
    }
    for (int i = 0; i < 4; i++)
        if (sc[i].m_wModelIndex)
            return false;
    return true;
}

// the three stored cars (0x40 each) back into the world, flagged (+0x42d bit 0x20) and set down; true when
// none is left
// 0x44b490
bool CGarage::RestoreCarsForThisImpoundingGarage(CStoredCar* sc) {
    for (int i = 0; i < 3; i++) {
        CStoredCar* r = &sc[i];
        if (!r->m_wModelIndex)
            continue;
        CVehicle* v = r->RestoreCar();
        if (!v)
            continue;
        v->m_vehicleLowerFlagBytes[1] |= 0x20;
        WorldAdd(v);
        if (v->m_nVehicleSubType == 0)
            ((CAutomobile*)v)->AutomobileSetup();
        else if (v->m_nVehicleSubType == 9)
            ((CBike*)v)->PlaceOnRoadProperly();
        r->m_wModelIndex = 0;
    }
    for (int i = 0; i < 3; i++)
        if (sc[i].m_wModelIndex)
            return false;
    return true;
}

// 0x44b520
char Func_44b520() { return gCamShouldBeOutside; }

// the player gets a detonator (weapon 0x28) and switches to it
// 0x44b530
void GiveDetonator_44b530() {
    CPed* ped = (CPed*)FindPlayerPed(-1);
    int slot = GetWeaponInfo_7771e0(0x28, 1)->slot;
    ped->GiveWeapon(0x28, 1, 1);
    ped->m_weapons[slot].state = 0;
    ped->m_playerData->m_nChosenWeapon = (char)slot;
    if (ped->m_nSavedWeapon != 0x37)
        ped->m_nSavedWeapon = 0x28;
}

// p inside the garage box: base +0..+8, z up to +0x1c, edge directions +0xc / +0x14 with lengths +0x20 / +0x24
// 0x44b600
bool CGarage::IsPointInside(CVector p) {
    if (p.z < m_vPosn.z || m_fTopZ < p.z)
        return false;
    float a = m_vDirectionA.x * (p.x - m_vPosn.x) + m_vDirectionA.y * (p.y - m_vPosn.y);
    if (a < 0.0f || m_fWidth < a)
        return false;
    float b = m_vDirectionB.x * (p.x - m_vPosn.x) + m_vDirectionB.y * (p.y - m_vPosn.y);
    if (b < 0.0f || m_fHeight < b)
        return false;
    return true;
}

// the point is inside the garage box, grown by margin
// 0x44b6a0
bool CGarage::IsPointInsideGarage(CVector pos, float margin) {
    if (!(pos.z >= m_vPosn.z - margin) || !(m_fTopZ + margin >= pos.z))
        return false;
    float a = m_vDirectionA.y * (pos.y - m_vPosn.y) + m_vDirectionA.x * (pos.x - m_vPosn.x);
    float m = -margin;
    if (!(a >= m) || m_fWidth + margin < a)
        return false;
    a = m_vDirectionB.x * (pos.x - m_vPosn.x) + m_vDirectionB.y * (pos.y - m_vPosn.y);
    if (!(a >= m) || !(a <= m_fHeight + margin))
        return false;
    return true;
}

// The return selects 2 for type 0x10 and 4 for every other type.
// 0x44b760
int CGarage::Func_44b760() { return m_nType == 0x10 ? 2 : 4; }

// 0x44b770
void Func_44b770(CAutomobile* param_1) {
    CDamageManager* pvVar1;
    float fVar2;
    unsigned int uVar3;
    int iVar4;

    param_1->m_fBurnTimer = 0.0f;
    fVar2 = 3e+02f;
    if (param_1->m_fHealth > 3e+02f) {
        fVar2 = param_1->m_fHealth;
    }
    pvVar1 = &param_1->m_damageManager;
    param_1->m_fHealth = fVar2;
    uVar3 = pvVar1->GetEngineStatus();
    if (uVar3 < 0x113) {
        pvVar1->SetEngineStatus(0x113);
        return;
    }
    iVar4 = pvVar1->GetEngineStatus();
    pvVar1->SetEngineStatus(iVar4);
    return;
}

// p inside a garage of one of the car storing / tuning types
// 0x44b7e0
bool IsPointInsideAnyGarage(const CVector* p) {
    for (CGarage* g = gGarages; g < gGarages + 50; g++) {
        switch (g->m_nType) {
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
                if (q.z <= g->m_fTopZ && q.z >= g->m_vPosn.z) {
                    float a = g->m_vDirectionA.y * (q.y - g->m_vPosn.y) + g->m_vDirectionA.x * (q.x - g->m_vPosn.x);
                    if (a >= 0.0f && g->m_fWidth >= a) {
                        float b = (q.x - g->m_vPosn.x) * g->m_vDirectionB.x + g->m_vDirectionB.y * (q.y - g->m_vPosn.y);
                        if (b >= 0.0f && g->m_fHeight >= b)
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
        CGarage* garage = &gGarages[i];
        if (!garage->m_nType || garage->m_vPosn.z > position->z || garage->m_fTopZ < position->z)
            continue;
        float x = position->x - garage->m_vPosn.x;
        float y = position->y - garage->m_vPosn.y;
        float forward = garage->m_vDirectionA.x * x + garage->m_vDirectionA.y * y;
        if (forward < 0.0f || garage->m_fWidth < forward)
            continue;
        float side = garage->m_vDirectionB.x * x + garage->m_vDirectionB.y * y;
        if (!(side < 0.0f || garage->m_fHeight < side))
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
    CBaseModelInfo* mi;
    if (id >= 0 && (mi = gModelInfos[id]) && mi->AsAtomicModelInfoPtr() && (mi->AsAtomicModelInfoPtr()->m_nFlags & 0x7800) == 0x3800)
        return true;
    return false;
}

// 0x44bb30
void Func_44bb30(char a0) {
    if (gNumGarages) {
        unsigned i;
        for (i = 0; i < gNumGarages; i++) {
            if (gGarages[i].m_nType == 5) {
                gGarages[i].m_nDoorState = a0 != 0;
            }
        }
        return;
    }
}
// garages back to their initial state (types 2-5 start closed with a full door)
// 0x44bb60
void InitGarages() {
    CGarage* g = &gGarages[0];
    for (unsigned i = 0; i < gNumGarages; i++, g++) {
        // The reference keeps MSVC's store to the type byte before the flag updates.
        unsigned char& typeField = g->m_nType;
        typeField = g->m_nOriginalType;
        unsigned char flags = g->m_nFlags;
        g->m_nDoorState = 0;
        g->m_nTimeToOpen = 0;
        g->m_nFlags = (flags & 0x39) | 0x40;
        switch (g->m_nType) {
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
                g->m_nDoorState = 0;
                g->m_fDoorPosition = 0.0f;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                g->m_nDoorState = 1;
                g->m_fDoorPosition = 1.0f;
                break;
            default:
                break;
        }
        g->m_GarageAudio.Reset();
    }
    gNoResprays = 0;
    for (int k = 0; k < 4; k++)
        for (int j = 0; j < 0x14; j++)
            gStoredCars[j][k].m_wModelIndex = 0;
}

// the entity's position is inside the garage's bounds (xy rect, z bottom..top) and every col sphere is
// inside the garage shrunk by its radius (all grown by margin)
// 0x44bc40
bool CGarage::IsEntityEntirelyInside3D(CEntity* e, float margin) {
    if (!(m_fLeftCoord - margin <= PosOf_44b(e)->x) || !(PosOf_44b(e)->x <= m_fRightCoord + margin) || !(m_fFrontCoord - margin <= PosOf_44b(e)->y) || !(PosOf_44b(e)->y <= m_fBackCoord + margin) || !(m_vPosn.z - margin <= PosOf_44b(e)->z) || !(PosOf_44b(e)->z <= m_fTopZ + margin))
        return false;
    CColData* data = e->GetColModel()->m_pColData;
    if (data)
        for (short i = 0; i < (short)data->m_nNumSpheres; i++) {
            CVector t;
            CVector* p = MultiplyMatrixWithVector(&t, e->GetMatrix(), &data->m_pSpheres[i].m_center);
            if (!IsPointInsideGarage(*p, margin - data->m_pSpheres[i].m_radius))
                return false;
        }
    return true;
}

// the entity is outside the garage: its position outside the xy bounds and none of its col spheres
// inside the garage (both grown by margin)
// 0x44bd90
bool CGarage::IsEntityEntirelyOutside(CEntity* e, float margin) {
    if (m_fLeftCoord - margin < PosOf_44b(e)->x && PosOf_44b(e)->x < m_fRightCoord + margin && m_fFrontCoord - margin < PosOf_44b(e)->y && PosOf_44b(e)->y < m_fBackCoord + margin)
        return false;
    CColData* data = e->GetColModel()->m_pColData;
    if (data)
        for (short i = 0; i < (short)data->m_nNumSpheres; i++) {
            CColSphere* s = data->m_pSpheres;
            CVector t;
            CVector* p = MultiplyMatrixWithVector(&t, MatrixOf_44a((CPlaceable*)e), &s[i].m_center);
            if (IsPointInsideGarage(*p, data->m_pSpheres[i].m_radius + margin))
                return false;
        }
    return true;
}

// the player (his vehicle if any) is outside the garage
// 0x44bee0
bool CGarage::IsPlayerOutsideGarage(float margin) {
    if (FindPlayerVehicle(-1, false))
        return IsEntityEntirelyOutside((CEntity*)FindPlayerVehicle(-1, false), margin);
    return IsEntityEntirelyOutside((CEntity*)FindPlayerPed(-1), margin);
}

// the entity's bounding sphere reaches the garage's box (+0x28 / +0x2c x, +0x30 / +0x34 y, +8 / +0x1c z)
// and one of its col spheres is inside the garage
// 0x44bf80
bool CGarage::IsEntityTouching3D(CEntity* v) {
    float r = gModelInfos[v->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    CPlaceable* e = v;
    CVector* p = e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
    if (p->x < m_fLeftCoord - r || m_fRightCoord + r < p->x || m_fFrontCoord - r > p->y || m_fBackCoord + r < p->y || m_vPosn.z - r > p->z || p->z > m_fTopZ + r)
        return false;
    CColData* data = v->GetColModel()->m_pColData;
    for (int i = 0; i < data->m_nNumSpheres; i++) {
        CColSphere* s = data->m_pSpheres + i;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CVector t;
        CVector* c = MultiplyMatrixWithVector(&t, e->m_matrix, (CVector*)s);
        if (IsPointInsideGarage(*c, s->m_radius))
            return true;
    }
    return false;
}

// a col sphere of the vehicle (radius + margin) is not inside the garage
// 0x44c100
bool CGarage::EntityHasASphereWayOutsideGarage(CEntity* v, float margin) {
    // Typed form of the sphere walk (m_pSpheres[i]). The byte-offset form matched; this form does not.
    CColData* data = v->GetColModel()->m_pColData;
    for (int i = 0; i < (short)data->m_nNumSpheres; i++) {
        CColSphere* s = &data->m_pSpheres[i];
        CPlaceable* e = v;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix((CMatrix*)e->m_matrix);
        }
        CVector t;
        CMatrix* m = (CMatrix*)e->m_matrix;
        CVector* c = MultiplyMatrixWithVector(&t, m, &s->m_center);
        float r = s->m_radius + margin;
        if (!IsPointInsideGarage(*c, r))
            return true;
    }
    return false;
}

// another (not wrecked) vehicle than except has a col sphere inside the garage
// 0x44c1b0
bool CGarage::IsAnyOtherCarTouchingGarage(CPhysical* except) {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CEntity* v = &p->objects[i];
        if (!v || v == except || ((char)v->m_typeStatus & 0xf8) == 0x28 || !IsEntityTouching3D(v))
            continue;
        CColData* data = v->GetColModel()->m_pColData;
        for (int k = 0; k < (short)data->m_nNumSpheres; k++) {
            CVector t;
            CColSphere* sp = &data->m_pSpheres[k];
            CMatrix* m = v->m_matrix;
            CVector* c = MultiplyMatrixWithVector(&t, m, &sp->m_center);
            if (IsPointInsideGarage(*c, sp->m_radius))
                return true;
        }
    }
    return false;
}
// vehicles (other than except) touching the garage with a col sphere outside it are pushed away from its
// centre (speed += dir * 0.02 * timestep)
// 0x44c2d0
void CGarage::ThrowCarsNearDoorOutOfGarage(CVehicle* except) {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CVehicle* v = &p->objects[i];
        if (!v || v == except || !IsEntityTouching3D(v))
            continue;
        CColData* data = v->GetColModel()->m_pColData;
        for (int k = 0; k < data->m_nNumSpheres; k++) {
            CVector t;
            CVector* c = MultiplyMatrixWithVector(&t, v->m_matrix, (CVector*)(data->m_pSpheres + k));
            if (IsPointInsideGarage(*c, 0.0f))
                continue;
            CVector d;
            d.x = v->GetPosition()->x - (float)((m_fRightCoord + m_fLeftCoord) * 0.5);
            d.y = v->GetPosition()->y - (float)((m_fBackCoord + m_fFrontCoord) * 0.5);
            d.z = 0.0f;
            d.Normalise();
            float s = (float)0.019999999552965164;
            CVector a;
            a.x = d.x * s;
            a.y = d.y * s;
            a.z = s * d.z;
            CVector* sp = &v->m_vecMoveSpeed;
            sp->x = sp->x + gTimeStep * a.x;
            sp->y = sp->y + gTimeStep * a.y;
            sp->z = sp->z + gTimeStep * a.z;
            break;
        }
    }
}

// 0x44c480
unsigned int CGarage::IsAnyOtherPedTouchingGarage(CEntity* param_2) {
    ObjectPool<CPed>* pool = gPedPool;
    int iVar6 = pool->size;
    if (iVar6 != 0) {
        do {
            iVar6 = iVar6 - 1;
            CEntity* entity = ((CPed*)(&pool->objects[iVar6]));
            if (!pool->flags[iVar6].free && entity != 0 && entity != param_2 &&
                this->IsEntityTouching3D(entity)) {
                CColData* cd = entity->GetColModel()->m_pColData;
                if (0 < cd->m_nNumSpheres) {
                    CColSphere* sp = cd->m_pSpheres;
                    int k = 0;
                    do {
                        CVector tmp;
                        CVector* p = MultiplyMatrixWithVector(&tmp, entity->m_matrix, &sp->m_center);
                        if (this->IsPointInsideGarage(*p, sp->m_radius)) {
                            return 1;
                        }
                        k = k + 1;
                        sp++;
                    } while (k < cd->m_nNumSpheres);
                }
            }
        } while (iVar6 != 0);
    }
    return 0;
}

// a vehicle touching the garage has a col sphere outside it
// 0x44c590
bool CGarage::IsAnyCarBlockingDoor() {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CEntity* v = &p->objects[i];
        if (!v || !IsEntityTouching3D(v))
            continue;
        CColData* data = v->GetColModel()->m_pColData;
        for (int k = 0; k < (short)data->m_nNumSpheres; k++) {
            CVector t;
            CVector* c = MultiplyMatrixWithVector(&t, v->m_matrix, &data->m_pSpheres[k].m_center);
            if (!IsPointInsideGarage(*c, data->m_pSpheres[k].m_radius))
                return true;
        }
    }
    return false;
}

// the number of other vehicles whose position is inside the garage
// 0x44c690
int CGarage::CountCarsWithCenterPointWithinGarage(CVehicle* v) {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    int n = 0;
    for (int i = p->size; i;) {
        i--;
        CVehiclePoolSlot* o = &p->objects[i];
        if (p->flags[i].free || !o || o == v)
            continue;
        if (IsPointInside(*PosOf_44b(o)))
            n++;
    }
    return n;
}

// the first deletable non-mission vehicle in the garage's way (touching, but its position outside) is removed
// 0x44c720
void CGarage::RemoveCarsBlockingDoorNotInside() {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CVehicle* v = &p->objects[i];
        if (!v || !IsEntityTouching3D(v))
            continue;
        CVector* q = PosOf_44b(v);
        if (IsPointInside(*q) || (v->m_vehicleFlagBytes[0] & 8) || !v->CanBeDeleted())
            continue;
        WorldRemove((CEntity*)v);
        delete v;
        return;
    }
}
// 0x44c7e0
bool IsEntityEntirelyInsideGarage(short index, CEntity* entity) {
    return gGarages[index].IsEntityEntirelyInside3D(entity, 0.0f);
}

// a stored car record (0x40): position +0, the vehicle's +0x38c flags +0xc, packed flags +0x10, model
// +0x12, the upgrades (+0x43a, 15 shorts) +0x14, colours / extras +0x32..+0x3b, forward x/y/z * 100 +0x3c
// 0x44c810
void CStoredCar::StoreCar(CEntity* v_) {
    CVehicle* v = (CVehicle*)v_;
    this->m_wModelIndex = v->m_modelIndex;
    CVector* p = PosOf_44b(v);
    this->m_vPosn.x = p->x;
    p = PosOf_44b(v);
    this->m_vPosn.y = p->y;
    p = PosOf_44b(v);
    this->m_vPosn.z = p->z;
    m_nPackedForwardX = (char)(int)(v->m_matrix->up.x * 100.0);
    m_nPackedForwardY = (char)(int)(v->m_matrix->up.y * 100.0);
    m_nPackedForwardZ = (char)(int)(v->m_matrix->up.z * 100.0);
    m_nPrimaryColor = (char)v->m_nPrimaryColor;
    m_nSecondaryColor = (char)v->m_nSecondaryColor;
    m_nTertiaryColor = (char)v->m_nTertiaryColor;
    m_nQuaternaryColor = (char)v->m_nQuaternaryColor;
    m_nRadioStation = v->m_vehicleAudio.m_AuSettings.RadioStation;
    this->m_nHandlingFlags = v->m_nHandlingFlags;
    m_anCompsToUse[0] = (char)v->m_anExtras[0];
    m_anCompsToUse[1] = (char)v->m_anExtras[1];
    unsigned short& fl = this->m_nStoredCarFlags;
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
    if ((char)v->m_vehicleLowerFlagBytes[2] & 0x10)
        fl |= 0x20;
    if (v->m_nHandlingFlags & 0x20000)
        fl |= 0x40;
    if (v->m_nHandlingFlags & 0x80000)
        fl |= 0x80;
    if (v->m_nVehicleType == 0 || v->m_nVehicleType == 9)
        m_nBombType = (char)v->m_bombFlags & 7;
    for (int i = 0; i < 15; i++)
        m_awCarMods[i] = v->m_anUpgrades[i];
    m_nPaintJob = (char)v->GetRemapIndex();
    m_nNitroBoosts = (char)v->m_nNitroBoosts;
}

// stores up to max (at most 4) of the vehicles inside the garage (+0x4a4 != 2) in the records and removes
// every one of them from the world; the unused records are cleared
// 0x44c9c0
void CGarage::StoreAndRemoveCarsForThisHideOut(CStoredCar* sc, int max) {
    for (int k = 0; k < 4; k++)
        sc[k].m_wModelIndex = 0;
    int n = 0;
    CStoredCar* rec = sc;
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CVehicle* v = &p->objects[i];
        if (!v)
            continue;
        CVector* q = PosOf_44b(v);
        if (!IsPointInside(*q) || v->m_nCreatedBy == 2)
            continue;
        if (n < (max < 4 ? max : 4) && !EntityHasASphereWayOutsideGarage(v, 1.0f)) {
            rec->StoreCar(v);
            n++;
            rec++;
        }
        gPlayerInfos[gPlayerIndex].Func_561580(v);
        WorldRemove(v);
        delete v;
    }
    for (; n < 4; n++)
        sc[n].m_wModelIndex = 0;
}

// the same code a second time (another garage type's copy)
// 0x44cb10
void CGarage::StoreAndRemoveCarsForThisImpoundingGarage(CStoredCar* sc, int max) {
    for (int k = 0; k < 4; k++)
        sc[k].m_wModelIndex = 0;
    int n = 0;
    CStoredCar* rec = sc;
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CVehicle* v = &p->objects[i];
        if (!v)
            continue;
        CVector* q = PosOf_44b(v);
        if (!IsPointInside(*q) || v->m_nCreatedBy == 2)
            continue;
        if (n < (max < 4 ? max : 4) && !EntityHasASphereWayOutsideGarage(v, 1.0f)) {
            rec->StoreCar(v);
            n++;
            rec++;
        }
        gPlayerInfos[gPlayerIndex].Func_561580(v);
        WorldRemove(v);
        delete v;
    }
    for (; n < 4; n++)
        sc[n].m_wModelIndex = 0;
}

// the point is inside a garage: types 8, 9, 10 and 0x16 with fixed half-metre margins inlined, type 0
// ignored, the rest through 0x44b6a0 (margin 0.5)
// 0x44cc60
bool IsPointInsideAnyGarage_44cc60(CVector pt) {
    for (int i = 0; i < 50; i++) {
        switch (gGarages[i].m_nType) {
            case 0:
                continue;
            case 8:
            case 9:
            case 10:
            case 0x16:
                if (!(gGarages[i].m_vPosn.z - 0.5f > pt.z || gGarages[i].m_fTopZ + 0.5f < pt.z)) {
                    float a = gGarages[i].m_vDirectionA.x * (pt.x - gGarages[i].m_vPosn.x) + gGarages[i].m_vDirectionA.y * (pt.y - gGarages[i].m_vPosn.y);
                    if (!(a < -0.5f || gGarages[i].m_fWidth + 0.5f < a)) {
                        a = (pt.x - gGarages[i].m_vPosn.x) * gGarages[i].m_vDirectionB.x + gGarages[i].m_vDirectionB.y * (pt.y - gGarages[i].m_vPosn.y);
                        if (!(a < -0.5f || gGarages[i].m_fHeight + 0.5f < a))
                            return true;
                    }
                }
                break;
            default:
                if (gGarages[i].IsPointInsideGarage(pt, 0.5f))
                    return true;
                break;
        }
    }
    return false;
}

// 0x44cdc0
float GarageDoorTravel(int model) {
    CColModel* box = gModelInfos[model]->m_pColModel;
    return (float)((box->m_vecMax.z - box->m_vecMin.z) - (double)0.1f);
}

// vehicles (types 0 / 9) inside the garage that are wrecked or tipped over (up.z below 0.5) are removed
// 0x44cdf0
void CGarage::TidyUpGarage() {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size - 1; i; i--) {
        if (p->flags[i].free)
            continue;
        CVehicle* v = &p->objects[i];
        if (!v || (v->m_nVehicleType != 0 && v->m_nVehicleType != 9))
            continue;
        CMatrix* m = v->m_matrix;
        if (!IsPointInside(*(m ? &m->pos : (CVector*)&v->m_placement)))
            continue;
        if (((char)v->m_typeStatus & 0xf8) == 0x28 || m->at.z < 0.5f) {
            WorldRemove((CEntity*)v);
            delete v;
        }
    }
}

// wrecked vehicles (types 0 / 9) fully inside are removed; with +0x4d only those with a col sphere
// sticking out of the garage
// 0x44cec0
void CGarage::TidyUpGarageClose() {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size - 1; i; i--) {
        if (p->flags[i].free)
            continue;
        CVehiclePoolSlot* v = &p->objects[i];
        if (!v || (v->m_nVehicleType != 0 && v->m_nVehicleType != 9))
            continue;
        if ((v->m_typeStatus & 0xf8) != 0x28 || !IsEntityTouching3D((CEntity*)v))
            continue;
        char out = 0;
        if (m_nDoorState) {
            CColData* data = ((CEntity*)v)->GetColModel()->m_pColData;
            CVector t;
            for (int k = 0; k < data->m_nNumSpheres; k++) {
                CVector* c = MultiplyMatrixWithVector(&t, v->m_matrix, (CVector*)(data->m_pSpheres + k));
                if (!IsPointInsideGarage(*c, (data->m_pSpheres + k)->m_radius))
                    out = 1;
            }
            if (!out)
                continue;
        }
        WorldRemove((CEntity*)v);
        delete v;
    }
}

// 0x44d000
void Func_44d000() {
    CGarage* g = gGarages;
    do {
        if (g->m_nType != 0) {
            switch (g->m_nType) {
                case 2:
                case 3:
                case 4:
                case 5:
                case 13:
                    if ((g->m_nDoorState == 0) || ((unsigned char)(g->m_nDoorState - 2U) <= 1)) {
                        g->m_nDoorState = 3;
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
                    if ((unsigned char)(g->m_nDoorState - 1U) <= 2) {
                        g->m_nDoorState = 2;
                    }
            }
        }
        g++;
    } while (&g->m_nDoorState < &gGarages[50].m_nDoorState); // sic: the original bounds the loop by the end of the last door state byte
    gGarageMsgEnd = 0;
    gGarageMsgStart = 0;
}

// 0x44d0a0
void CGarage::CenterCarInGarage(CPlaceable* param_2) {
    CMatrixLink* iVar1;
    float fVar2;
    char cVar3;
    CVehicle* pVehicle;
    CPlayerPed* pPlayerPed;
    float* pfVar5;
    unsigned int* puVar6;
    int iVar7;
    float fVar8;
    unsigned int local_28[3];
    float local_1c;
    float local_93f578;
    float local_93f584;
    float local_10;
    float local_c;
    float local_8;

    pVehicle = FindPlayerVehicle(-1, false);
    cVar3 = this->IsAnyOtherCarTouchingGarage(pVehicle);
    if (cVar3 == '\0') {
        pPlayerPed = FindPlayerPed(-1);
        cVar3 = (char)this->IsAnyOtherPedTouchingGarage(pPlayerPed);
        if (cVar3 == '\0') {
            iVar1 = param_2->m_matrix;
            puVar6 = (unsigned int*)&param_2->m_placement.x;
            if (iVar1 != 0) {
                puVar6 = (unsigned int*)&iVar1->pos.x;
            }
            local_28[0] = *puVar6;
            local_28[1] = puVar6[1];
            local_28[2] = puVar6[2];
            local_10 = (this->m_fRightCoord + this->m_fLeftCoord) * (float)0.5;
            local_c = (this->m_fBackCoord + this->m_fFrontCoord) * (float)0.5;
            if (iVar1 == 0) {
                local_8 = param_2->m_placement.z;
            } else {
                local_8 = iVar1->pos.z;
            }
            if (iVar1 == 0) {
                pfVar5 = &param_2->m_placement.x;
            } else {
                pfVar5 = &iVar1->pos.x;
            }
            local_1c = local_10 - *pfVar5;
            local_93f578 = local_c - pfVar5[1];
            local_93f584 = local_8 - pfVar5[2];
            fVar8 = sqrtf(local_1c * local_1c + local_93f578 * local_93f578 + local_93f584 * local_93f584);
            iVar1 = param_2->m_matrix;
            if ((float)0.4000000059604645 <= fVar8) {
                fVar2 = (float)0.4000000059604645 / fVar8;
                iVar1->pos.x = local_1c * fVar2 + iVar1->pos.x;
                param_2->m_matrix->pos.y =
                    fVar2 * local_93f578 + param_2->m_matrix->pos.y;
            } else {
                iVar1->pos.x = local_10;
                param_2->m_matrix->pos.y = local_c;
            }
            cVar3 = this->IsEntityEntirelyInside3D((CEntity*)(intptr_t)param_2, 0.3f);
            if (cVar3 == '\0') {
                ((CPlaceable*)(intptr_t)param_2)->SetPosnV((CVector*)local_28);
            }
        }
    }
}

// the two door objects of this garage (+0x147 the garage index) nearest its centre (2D), 0 for none
// 0x44d210
void CGarage::FindDoorsWithGarage(CObject** door1, CObject** door2) {
    float best1 = 99999.9f, best2 = best1;
    *door2 = 0;
    *door1 = 0;
    char index = (char)(this - gGarages);
    float a = (float)(m_fWidth * 0.5), b = m_fHeight * 0.5f;
    float cx = m_vDirectionA.x * a + m_vPosn.x, cy = m_vDirectionA.y * a + m_vPosn.y;
    b = (float)(m_fHeight * 0.5);
    cx = m_vDirectionB.x * b + cx;
    cy = m_vDirectionB.y * b + cy;
    ObjectPool<CCutsceneObject>* p = gObjectPool;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CCutsceneObject* o = &p->objects[i];
        if (!o || o->m_garageIndex != index)
            continue;
        CVector* op = PosOf_44b(o);
        float dx = cx - op->x, dy = cy - op->y;
        float d = sqrt(dx * dx + dy * dy);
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

// 0x44d3c0
void Func_44d3c0() {
    CGarage* g = gGarages;
    do {
        char cVar1 = g->m_nType;
        if (((cVar1 == 0x10) || (cVar1 == 0x11) || (cVar1 == 0x12) ||
             (cVar1 == 0x18) || (cVar1 == 0x19) || (cVar1 == 0x1a) ||
             (cVar1 == 0x1b) || (cVar1 == 0x1c) || (cVar1 == 0x1d) ||
             (cVar1 == 0x1e) || (cVar1 == 0x1f) || (cVar1 == 0x20) ||
             (cVar1 == 0x27) || (cVar1 == 0x28) || (cVar1 == 0x29) ||
             (cVar1 == 0x2a) || (cVar1 == 0x2d)) &&
            (g->m_nDoorState != '\0')) {
            g->m_nDoorState = '\0';
            g->StoreAndRemoveCarsForThisHideOut(gStoredCars[StoredCarsIndex_44b9c0((unsigned char)cVar1)], 4);
            g->RemoveCarsBlockingDoorNotInside();
        }
        g->m_fDoorPosition = 0.0f;
        g++;
    } while (g < gGarages + 50);
}
// the number of cars stored for a garage type
// 0x44d460
int Func_44d460(char type) {
    int n = 0;
    for (int k = 0; k < 4; k++)
        if (gStoredCars[StoredCarsIndex_44b9c0((unsigned char)type)][k].m_wModelIndex)
            n++;
    return n;
}

// the garage (index, -1 for none) whose area (7 m margin) holds the object, nearest to its centre
// 0x44d5a0
int FindGarageForObject_44d5a0(CEntity* obj) {
    float best = 99999.9f;
    int found = -1;
    CGarage* gp = gGarages;
    for (unsigned i = 0; i < gNumGarages; i++, gp++) {
        CVector c0 = *((CPlaceable*)obj)->GetPosition();
        if (!gp->IsPointInsideGarage(c0, 7.0f))
            continue;
        float a = (float)(gp->m_fWidth * 0.5), b = (float)(gp->m_fHeight * 0.5);
        CVector c;
        c.x = gp->m_vPosn.x + gp->m_vDirectionA.x * a;
        c.y = gp->m_vPosn.y + gp->m_vDirectionA.y * a;
        c.z = gp->m_vPosn.z + a * 0.0f;
        c.x = gp->m_vDirectionB.x * b + c.x;
        c.y = gp->m_vDirectionB.y * b + c.y;
        c.z = b * 0.0f + c.z;
        CVector* p = ((CPlaceable*)obj)->GetPosition();
        float dx = p->x - c.x, dy = p->y - c.y, dz = p->z - c.z;
        float d = sqrt(dx * dx + dy * dy + dz * dz);
        if (best > d) {
            best = d;
            found = i;
        }
    }
    return found;
}

// 0x44d740
void Func_44d740(CVehicle* param_1) {
    float best = 99999.9f;
    int nearest = -1;
    for (unsigned int i = 0; i < gNumGarages; i++) {
        CGarage* g = &gGarages[i];
        if ((unsigned char)(g->m_nType - 0x21) < 3) {
            float x0 = g->m_vPosn.x;
            float y0 = g->m_vPosn.y;
            CVector* p = ((CPlaceable*)(intptr_t)param_1)->GetPosition();
            float dx = p->x - x0;
            float dy = p->y - y0;
            float d2 = dx * dx + dy * dy;
            float dist = sqrt(d2);
            if (dist < best) {
                best = dist;
                nearest = i;
            }
        }
    }
    if (nearest < 0)
        return;
    CGarage* g = &gGarages[nearest];
    CStoredCar* slot = gStoredCars[StoredCarsIndex_44b9c0(g->m_nType)];
    int n = 0;
    if (slot[0].m_wModelIndex > 0)
        n = 1;
    if (slot[1].m_wModelIndex > 0)
        n++;
    if (slot[2].m_wModelIndex > 0)
        n++;
    int k = n;
    if (n == 3) {
        slot[0] = slot[1];
        slot[1] = slot[2];
        k = 2;
    }
    slot[k].StoreCar((CEntity*)param_1);
}
// a garage door object follows its garage's door position (+0x38): raised by the door height, slid sideways
// (type 0x2d), or tilted (flag 8; 0x10 the other way); +0x147 caches the garage, +0x170 the closed door
// 0x44d860
void CObject::ProcessGarageDoorBehaviour() {
    CObject* obj = this;
    if ((signed char)obj->m_garageIndex < 0)
        obj->m_garageIndex = (char)FindGarageForObject_44d5a0(obj);
    signed char idx = (signed char)obj->m_garageIndex;
    if (idx < 0)
        return;
    CVector bpv = *this->m_pDummyObject->GetPosition();
    CGarage* g = &gGarages[idx];
    CColModel* bbox = gModelInfos[this->m_modelIndex]->m_pColModel;
    float h = (float)((bbox->m_vecMax.z - bbox->m_vecMin.z) - 0.1f);
    if (!(g->m_nFlags & 8)) {
        CMatrixLink* m = this->m_matrix;
        float door = g->m_fDoorPosition;
        if (g->m_nType == 0x2c)
            m->pos.z = bpv.z - door * h;
        else if (g->m_nType == 0x2d)
            m->pos.x = (float)(bpv.x - door * m->right.x * 14.0);
        else
            m->pos.z = (float)(door * h / 1.100000023841858 + bpv.z);
    } else {
        CMatrixLink* m = this->m_matrix;
        float door = g->m_fDoorPosition;
        m->pos.z = (float)(door * h * 0.47999998927116394 + bpv.z);
        float a = (&gGarages[(signed char)obj->m_garageIndex])->m_fDoorPosition;
        if ((&gGarages[(signed char)obj->m_garageIndex])->m_nFlags & 0x10)
            a = -a;
        TiltDoor_44a8e0((CPlaceable*)obj, a);
    }
    obj->m_flags ^= ((unsigned)((&gGarages[(signed char)obj->m_garageIndex])->m_nFlags >> 6) ^ obj->m_flags) & 1;
    RwObject* rw = this->m_rwObject;
    if (rw) {
        RwMatrix* frame = &rw->parent->modelling;
        if (this->m_matrix)
            this->m_matrix->UpdateRwMatrix(frame);
        else
            ((CPlaceable*)obj)->m_placement.UpdateRwMatrix(frame);
    }
    obj->UpdateRwFrame();
}
// the door opens a step (slower for the sliding / lift types 0x2c, 0x2d); true once fully open, with
// the open / opening sound on the nearest door
// 0x44da00
bool CGarage::SlideDoorOpen() {
    double step = gTimeStep;
    if (m_nType == 0x2c || m_nType == 0x2d)
        step = step * 0.0010999999940395355;
    else
        step = step * 0.010999999940395355;
    m_fDoorPosition = step + m_fDoorPosition;
    CObject* d1 = 0;
    CObject* d2 = 0;
    bool done = !(1.0f > m_fDoorPosition);
    if (done)
        m_fDoorPosition = 1.0f;
    FindDoorsWithGarage(&d1, &d2);
    if (d1) {
        CVector* p = PosOf_44b((CEntity*)d1);
        m_GarageAudio.AddAudioEvent_4e7310(done ? 0xa0 : 0x9f, p, 0.0f, 1.0f);
    }
    return done;
}

// the door closes a step; true once shut (shut / closing sound)
// 0x44daf0
bool CGarage::SlideDoorClosed() {
    double x = m_fDoorPosition;
    double step = gTimeStep;
    if (m_nType == 0x2c || m_nType == 0x2d)
        step = step * 0.0013000000035390258;
    else
        step = step * 0.013000000268220901;
    m_fDoorPosition = x - step;
    CObject* d1 = 0;
    CObject* d2 = 0;
    bool done = !(0.0f < m_fDoorPosition);
    if (done)
        m_fDoorPosition = 0.0f;
    FindDoorsWithGarage(&d1, &d2);
    if (d1) {
        CVector* p = PosOf_44b((CEntity*)d1);
        m_GarageAudio.AddAudioEvent_4e7310(done ? 0xa2 : 0xa1, p, 0.0f, 1.0f);
    }
    return done;
}

// the player's car (automobile or bike type 9), with no task 0x2c0 running, is in the garage's xy bounds,
// nearly still (each speed component and the squared speed small) and entirely inside
// 0x44dbe0
bool CGarage::IsStaticPlayerCarEntirelyInside() {
    if (!FindPlayerVehicle(-1, false))
        return false;
    if (FindPlayerVehicle(-1, false)->m_nVehicleType != 0 && FindPlayerVehicle(-1, false)->m_nVehicleType != 9)
        return false;
    CPlayerPed* ped = FindPlayerPed(-1);
    if (ped->m_intelligence->GetTaskManager()->FindActiveTaskByType(0x2c0))
        return false;
    CVehicle* v = FindPlayerVehicle(-1, false);
    CVector* p = PosOf_44b(v);
    if (!(m_fLeftCoord <= p->x) || !(m_fRightCoord >= p->x) || !(m_fFrontCoord <= p->y) || !(m_fBackCoord >= p->y))
        return false;
    float* sp = &v->m_vecMoveSpeed.x;
    float sx = fabs(sp[0]);
    if (!(sx <= 0.01f))
        return false;
    float sy = fabs(sp[1]);
    if (sy > 0.01f)
        return false;
    float sz = fabs(sp[2]);
    if (sz > 0.01f)
        return false;
    if (!(sx * sx + sy * sy + sz * sz <= 0.0001f))
        return false;
    return IsEntityEntirelyInside3D(v, 0.0f);
}
// no vehicle or ped (of up to 16 in the garage's box) has a col sphere inside the garage
// 0x44dd90
bool CGarage::IsGarageEmpty() {
    char* list[16];
    short count;
    CVector box[2];
    CVector& mn = box[0];
    CVector& mx = box[1];
    mx.x = m_fRightCoord;
    mx.y = m_fBackCoord;
    mx.z = m_fTopZ;
    mn.x = m_fLeftCoord;
    mn.y = m_fFrontCoord;
    mn.z = m_vPosn.z;
    FindObjectsIntersectingCube(&mn, &mx, &count, 16, (CEntity**)list, false, true, true, false, false);
    for (int i = 0; (short)i < count; i++) {
        CEntity* v = (CEntity*)list[(short)i];
        float r = gModelInfos[v->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        if (PosOf_44b(v)->x < m_fLeftCoord - r || PosOf_44b(v)->x > r + m_fRightCoord || PosOf_44b(v)->y < m_fFrontCoord - r || PosOf_44b(v)->y > m_fBackCoord + r || PosOf_44b(v)->z < m_vPosn.z - r || PosOf_44b(v)->z > m_fTopZ + r)
            continue;
        CColData* data = v->GetColModel()->m_pColData;
        for (int k = 0; k < (short)data->m_nNumSpheres; k++) {
            CColSphere* s = &data->m_pSpheres[k];
            CPlaceable* e = (CPlaceable*)v;
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix((CMatrix*)e->m_matrix);
            }
            CVector* c = MultiplyMatrixWithVector(&mn, (CMatrix*)e->m_matrix, &s->m_center);
            if (IsPointInsideGarage(*c, s->m_radius))
                return false;
        }
    }
    return true;
}

// one frame of the garage: tracks whether the player is inside, then runs the door state machine of its type
// (1 mission, 2-4 bomb shops, 5 respray, 0xb, 0xe/0x15, 0xf, stored-car garages, 0x13, 0x14, 0x17,
// 0x21-0x23, 0x24-0x26 respray variants, 0x2b)
// 0x44dfa0
void CGarage::Update(int index) {
    unsigned char& state = this->m_nDoorState;
    unsigned char& flags = this->m_nFlags;
    CVehicle*& target = this->m_pTargetCar;
    unsigned& timer = this->m_nTimeToOpen;
    CVector tmp;
    char c;
    if (m_nType != 0xd && state < 6 && FindPlayerPed(-1) && !(flags & 0x20)) {
        CVehicle* veh = FindPlayerVehicle(-1, false);
        CPhysical* e = (CPhysical*)FindPlayerPed(-1);
        if ((((CPed*)FindPlayerPed(-1))->m_nPedFlags & 0x100) && ((CPed*)FindPlayerPed(-1))->m_pVehicle && ((CPed*)FindPlayerPed(-1))->m_pVehicle->m_modelIndex == 0x23b)
            e = (CPhysical*)((CPed*)FindPlayerPed(-1))->m_pVehicle;
        if (IsEntityEntirelyInside3D((CEntity*)e, 0.25f) == true) {
            gCamShouldBeOutside = 1;
            gCamera.m_pToGarageWeAreIn = this;
        }
        if (veh) {
            if (!IsEntityEntirelyOutside((CEntity*)veh, 0.0f))
                gCamera.m_pToGarageWeAreInForHackAvoidFirstPerson = this;
            if (veh->m_modelIndex == 0x1a7) {
                CVector* p = PosOf_44b((CEntity*)veh);
                float x = p->x, y = p->y;
                float m = 0.5;
                if (m_fLeftCoord - m < x && x < m_fRightCoord + m && m_fFrontCoord - m < y && y < m_fBackCoord + m) {
                    gCamShouldBeOutside = 1;
                    gCamera.m_pToGarageWeAreIn = this;
                }
            }
        }
    }
    if ((flags & 2) && state == 0)
        return;
    if (flags & 8) {
        if ((state == 3 && m_fDoorPosition > 0.4f) || state == 1)
            flags &= 0xbf;
        else
            flags |= 0x40;
    }
    char type = m_nType;
    switch (type) {
        case 1:
            switch (state) {
                case 0:
                    if (FindPlayerVehicle(-1, false) != target || !target)
                        return;
                    goto near64;
                case 1:
                    if (DistFromCentreSq_44d(this) <= 900.0) {
                        CEntity* tv = (CEntity*)target;
                        if (FindPlayerVehicle(-1, false) == tv || !tv)
                            return;
                        if (!IsEntityEntirelyInside3D(tv, 0.0f))
                            return;
                        CEntity* e = FindPlayerVehicle(-1, false) ? (CEntity*)FindPlayerVehicle(-1, false) : (CEntity*)FindPlayerPed(-1);
                        if (!IsEntityEntirelyOutside(e, 2.0f))
                            return;
                        goto closeWithPlayer;
                    }
                    if (gFrameCounter & 0x1f)
                        return;
                    if (!target)
                        goto closeAndKeep;
                    c = IsEntityTouching3D(target);
                    goto closeUnless;
                case 2:
                    if (target)
                        ThrowCarsNearDoorOutOfGarage(target);
                    if (!SlideDoorClosed())
                        return;
                    if (flags & 1)
                        goto toState0;
                    if (target) {
                        state = 5;
                        DraftFunc_70ad60_70c3a0(target);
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
                    if (gTimeMs <= timer)
                        return;
                    if (type == 4 && gStreamingInfo[364].loadState != 1) {
                        RequestModel_408b00(0x16c, 2);
                        return;
                    }
                    if (type == 2)
                        AudioEngine.ReportFrontendAudioEvent(0x12, 0.0f, 1.0f);
                    else if (type == 3)
                        AudioEngine.ReportFrontendAudioEvent(0x13, 0.0f, 1.0f);
                    else if (type == 4)
                        AudioEngine.ReportFrontendAudioEvent(0x14, 0.0f, 1.0f);
                    state = 3;
                    if (!gNoBombCharge)
                        TakeMoney_44d(500);
                    if (FindPlayerVehicle(-1, false) && (FindPlayerVehicle(-1, false)->m_nVehicleType == 0 || FindPlayerVehicle(-1, false)->m_nVehicleType == 9)) {
                        CVehicle* v = FindPlayerVehicle(-1, false);
                        v->m_bombFlags = (v->m_bombFlags & 0xf8) | ((m_nType - 1) & 7);
                        CPlayerPed* ped = FindPlayerPed(-1);
                        FindPlayerVehicle(-1, false)->m_pWhoInstalledBombOnMe = (CEntity*)ped;
                        if (m_nType == 4)
                            GiveDetonator_44b530();
                        IncrementStat_572cd0(0x7f, 10.0f);
                    }
                    const char* key;
                    type = m_nType;
                    if (type == 2) {
                        if (CPad::GetPad(0)->Mode < 3)
                            key = "GA_6";
                        else if (CPad::GetPad(0)->Mode == 3)
                            key = "GA_6B";
                        else
                            return;
                    } else if (type == 3) {
                        if (CPad::GetPad(0)->Mode < 3)
                            key = "GA_7";
                        else if (CPad::GetPad(0)->Mode == 3)
                            key = "GA_7B";
                        else
                            return;
                    } else if (type == 4)
                        key = "GA_8";
                    else
                        return;
                    SetHelpMessage(gText.Get(key), 0, 0, 1);
                    return;
                }
                case 1:
                    if (!IsStaticPlayerCarEntirelyInside())
                        return;
                    if (!FindPlayerVehicle(-1, false))
                        return;
                    if (FindPlayerVehicle(-1, false)->m_nVehicleSubType == 9)
                        return;
                    if (FindPlayerVehicle(-1, false)->m_nVehicleSubType == 10)
                        return;
                    if ((char)FindPlayerVehicle(-1, false)->m_bombFlags & 7) {
                        ShowGarageMessage_44aa80("GA_5", -1, 4000, -1);
                        state = 4;
                        AudioEngine.ReportFrontendAudioEvent(0x11, 0.0f, 1.0f);
                        return;
                    }
                    if (!gNoBombCharge && gPlayerInfos[gPlayerIndex].m_nMoney < 500) {
                        ShowGarageMessage_44aa80("GA_4", -1, 4000, -1);
                        state = 4;
                        AudioEngine.ReportFrontendAudioEvent(0xe, 0.0f, 1.0f);
                        return;
                    }
                    state = 2;
                    CPad::GetPad(0)->DisablePlayerControls |= 4;
                    FindPlayerWanted(-1)->m_Flags |= 2;
                    return;
                case 2:
                    if (FindPlayerVehicle(-1, false))
                        ThrowCarsNearDoorOutOfGarage(FindPlayerVehicle(-1, false));
                    if (SlideDoorClosed()) {
                        state = 0;
                        timer = gTimeMs + 2000;
                    }
                    if (m_nType != 4)
                        return;
                    RequestModel_408b00(0x16c, 2);
                    return;
                case 3:
                    if (SlideDoorOpen())
                        state = 4;
                    if (m_fDoorPosition <= 0.5f)
                        return;
                    CPad::GetPad(0)->DisablePlayerControls &= 0xfffb;
                    FindPlayerWanted(-1)->m_Flags &= 0xfd;
                    return;
                case 4:
                    goto waitPlayerOut;
                default:
                    return;
            }
        case 5:
            if (950.0 <= FindPlayerCoors_560ce0(&tmp, -1)->z)
                return;
            switch (state) {
                case 0: {
                    if (gNoResprays)
                        return;
                    if (gTimeMs <= timer)
                        { ClearAround_44d(this); return; } // the original inlines ClearAround here (3 copies)
                    state = 3;
                    bool repaired = false;
                    bool hadWanted = FindPlayerWanted(-1)->m_WantedLevel != 0;
                    if (hadWanted) {
                        repaired = true;
                        FindPlayerWanted(-1)->ClearWantedLevelAndGoOnParole();
                    }
                    char changed = 0; // the original leaves this unset (stack garbage) when there is no vehicle
                    if (FindPlayerVehicle(-1, false) && (FindPlayerVehicle(-1, false)->m_nVehicleType == 0 || FindPlayerVehicle(-1, false)->m_nVehicleType == 9)) {
                        if (FindPlayerVehicle(-1, false)->m_fHealth < 970.0)
                            repaired = true;
                        float h = FindPlayerVehicle(-1, false)->m_fHealth;
                        if (h < 1000.0)
                            h = 1000.0f;
                        FindPlayerVehicle(-1, false)->m_fHealth = h;
                        if (FindPlayerVehicle(-1, false)->m_nVehicleType == 0)
                            ((CAutomobile*)FindPlayerVehicle(-1, false))->m_fBurnTimer = 0;
                        else
                            ((CBike*)FindPlayerVehicle(-1, false))->m_fireTimer = 0;
                        CVehicle* fv = FindPlayerVehicle(-1, false);
                        fv->Fix();
                        IncrementStat_572cd0(0x8a, 1.0f);
                        // the original calls FindPlayerVehicle again for every element
                        if (FindPlayerVehicle(-1, false)->m_matrix->at.z < 0.0f) {
                            FindPlayerVehicle(-1, false)->m_matrix->at.x = -FindPlayerVehicle(-1, false)->m_matrix->at.x;
                            FindPlayerVehicle(-1, false)->m_matrix->at.y = -FindPlayerVehicle(-1, false)->m_matrix->at.y;
                            FindPlayerVehicle(-1, false)->m_matrix->at.z = -FindPlayerVehicle(-1, false)->m_matrix->at.z;
                            FindPlayerVehicle(-1, false)->m_matrix->right.x = -FindPlayerVehicle(-1, false)->m_matrix->right.x;
                            FindPlayerVehicle(-1, false)->m_matrix->right.y = -FindPlayerVehicle(-1, false)->m_matrix->right.y;
                            FindPlayerVehicle(-1, false)->m_matrix->right.z = -FindPlayerVehicle(-1, false)->m_matrix->right.z;
                        }
                        changed = 0;
                        CVehicle* v = FindPlayerVehicle(-1, false);
                        if (!(((CAutomobile*)v)->m_autoFlags & 2) && v->GetRemapIndex() < 0) {
                            char c1, c2, c3, c4;
                            ((CVehicleModelInfo*)gModelInfos[v->m_modelIndex])->ChooseVehicleColour(&c1, &c2, &c3, &c4, 1);
                            if ((char)v->m_nPrimaryColor != c1 || (char)v->m_nSecondaryColor != c2 || (char)v->m_nTertiaryColor != c3 || (char)v->m_nQuaternaryColor != c4)
                                changed = 1;
                            v->m_nPrimaryColor = c1;
                            v->m_nSecondaryColor = c2;
                            v->m_nTertiaryColor = c3;
                            v->m_nQuaternaryColor = c4;
                            v->SetRemap(-1);
                            if (changed) {
                                CFxPrtMult prt(1.0f, 0.0f, 0.0f, 0.6f, 0.7f, 1.0f, 0.4f);
                                unsigned col = gCarColours[(unsigned char)(char)v->m_nPrimaryColor];
                                float s = 255.0;
                                prt.m_mult[0] = (int)(col & 0xff) / s;
                                prt.m_mult[1] = (int)(col >> 8 & 0xff) / s;
                                prt.m_mult[2] = (int)(col >> 16 & 0xff) / s;
                                CVector vel;
                                vel.x = 0.0f;
                                vel.y = 0.0f;
                                vel.z = 0.0f;
                                for (int n = 10; n; n--) {
                                    CVector pos = *((CPlaceable*)v)->GetPosition();
                                    pos.x = RandomFloat(-3.0f, 3.0f) + pos.x;
                                    pos.y = RandomFloat(-3.0f, 3.0f) + pos.y;
                                    vel.z = RandomFloat(0.0f, 0.05f);
                                    gFx.prt_smoke_huge->AddParticle(&pos, &vel, 0.0f, &prt, -1.0f, 1.2f, 0.6f, 0);
                                }
                            }
                        }
                        v->m_vehicleLowerFlagBytes[2] &= 0x7f;
                        v->m_fDirtLevel = 0.0f; // the float 0.0f (bits 0)
                    }
                    const char* key;
                    if (!(flags & 0x80)) {
                        if (repaired && !gRespraysAreFree) {
                            TakeMoney_44d(100);
                            IncrementStat_572cd0(0x10, 100.0f);
                            key = hadWanted ? "GA_2" : "GA_XX";
                        } else if (changed)
                            key = (rand() & 1) ? "GA_15" : "GA_16";
                        else
                            goto noMessage;
                    } else
                        key = "GA_22";
                    ShowGarageMessage_44aa80(key, -1, 4000, -1);
                noMessage:
                    flags |= 4;
                    if (FindPlayerVehicle(-1, false))
                        FindPlayerVehicle(-1, false)->m_vehicleLowerFlagBytes[3] |= 1;
                    { ClearAround_44d(this); return; } // the original inlines ClearAround here (3 copies)
                }
                case 1: {
                    if (gNoResprays)
                        return;
                    if (!IsStaticPlayerCarEntirelyInside()) {
                        if (!IsPlayerOutsideGarage(0.0f)) {
                            FindPlayerWanted(-1)->m_Flags |= 2;
                            gLastResprayGarage = index;
                        } else if (index == gLastResprayGarage)
                            FindPlayerWanted(-1)->m_Flags &= 0xfd;
                        goto nearClear;
                    }
                    int ev;
                    if (!CanBeResprayed_44a890(FindPlayerVehicle(-1, false))) {
                        ShowGarageMessage_44aa80(FindPlayerVehicle(-1, false)->m_nVehicleSubType == 10 ? "GA_1B" : "GA_1", -1, 4000, -1);
                        ev = 0xf;
                    reject:
                        state = 4;
                        AudioEngine.ReportFrontendAudioEvent(ev, 0.0f, 1.0f);
                    } else {
                        if (gPlayerInfos[gPlayerIndex].m_nMoney < 100 && !gRespraysAreFree) {
                            ShowGarageMessage_44aa80("GA_3", -1, 4000, -1);
                            ev = 0xe;
                            goto reject;
                        }
                        state = 2;
                        CPad::GetPad(0)->DisablePlayerControls |= 4;
                        (*(int*)&FindPlayerVehicle(-1, false)->m_fDirtLevel) = 0;
                    }
                    FindPlayerWanted(-1)->m_Flags |= 2;
                    gLastResprayGarage = index;
                nearClear:
                    if (!FindPlayerVehicle(-1, false))
                        return;
                    if (VehDistSq_44d(this) >= 64.0f)
                        return;
                    goto clearArea;
                }
                case 2:
                    if (FindPlayerVehicle(-1, false))
                        ThrowCarsNearDoorOutOfGarage(FindPlayerVehicle(-1, false));
                    if (SlideDoorClosed()) {
                        state = 0;
                        AudioEngine.ReportFrontendAudioEvent(0x10, 0.0f, 1.0f);
                        timer = gTimeMs + 2000;
                        IncrementStat_572cd0(0xb1, Func_56f540(0xb0));
                        SetStatValue(0xb0, 0.0f);
                    }
                    if (FindPlayerVehicle(-1, false)) {
                        ((CAutomobile*)FindPlayerVehicle(-1, false))->m_fBurnTimer = 0;
                        FindPlayerVehicle(-1, false)->m_vehicleLowerFlagBytes[2] |= 0x80;
                    }
                clearArea:
                    ClearAround_44d(this);
                    return;
                case 3:
                    if (SlideDoorOpen())
                        state = 4;
                    if (m_fDoorPosition <= 0.5f)
                        return;
                    CPad::GetPad(0)->DisablePlayerControls &= 0xfffb;
                    FindPlayerWanted(-1)->m_Flags &= 0xfd;
                    return;
                case 4:
                    goto waitPlayerOut;
                default:
                    return;
            }
        case 0xb:
            if (state == 1) {
                if (!IsGarageEmpty())
                    return;
                goto toState2;
            }
            if (state == 2) {
                if (SlideDoorClosed())
                    state = 0;
                if (IsGarageEmpty())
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
                    if (FindPlayerVehicle(-1, false) != target || !target)
                        return;
                    if (VehDistSq_44d(this) >= 289.0f)
                        return;
                    state = 3;
                    return;
                case 1:
                    if (DistFromCentreSq_44d(this) <= 900.0 && target) {
                        if (target != FindPlayerVehicle(-1, false))
                            return;
                        if (!IsStaticPlayerCarEntirelyInside())
                            return;
                        if (IsAnyCarBlockingDoor())
                            return;
                        goto closeWithPlayer;
                    }
                    goto closeAndKeep;
                case 2:
                    if (target)
                        ThrowCarsNearDoorOutOfGarage(target);
                    if (!SlideDoorClosed())
                        return;
                    if (flags & 1)
                        goto toState0;
                    if (target) {
                        state = 5;
                        timer = gTimeMs + 2000;
                        target = 0;
                        goto releasePlayer;
                    }
                    goto closedEmpty;
                case 3:
                    goto opening;
                case 5:
                    if (type != 0xe)
                        return;
                    if (gTimeMs <= timer)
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
                    if (950.0 <= FindPlayerCoors_560ce0(&tmp, -1)->z)
                        return;
                    CVector* px = FindPlayerCoors_560ce0(&tmp, -1);
                    CVector py;
                    float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_560ce0(&py, -1)->y);
                    if (d >= 12.25f) {
                        if (d >= 100.0)
                            return;
                        if (!FindPlayerVehicle(-1, false))
                            return;
                        if (FindPlayerVehicle(-1, false)->m_nVehicleSubType == 10)
                            return;
                    }
                    if (!FindPlayerVehicle(-1, false) || m_nType == 0x2c || Func_44d460(m_nType) < (m_nType != 0x10) * 2 + 2) {
                        if (m_nType != 0x2c && !RestoreCarsForThisHideOut(gStoredCars[StoredCarsIndex_44b9c0(m_nType)]))
                            return;
                        state = 3;
                        return;
                    }
                    CObject* car1;
                    CObject* car2;
                    FindDoorsWithGarage(&car1, &car2);
                    if (!(car1 && Dist2DSq_44d((CEntity*)car1, (CEntity*)(FindPlayerVehicle(-1, false))) < 25.0)) {
                        if (!car2)
                            return;
                        if (Dist2DSq_44d((CEntity*)car2, (CEntity*)(FindPlayerVehicle(-1, false))) >= 25.0)
                            return;
                    }
                    if (gTimeMs - gGarageLastTimeHelpMessage <= 18000)
                        return;
                    if (FindPlayerVehicle(-1, false)->Func_70b040() == 3)
                        return;
                    if (FindPlayerVehicle(-1, false)->Func_70b040() == 5)
                        return;
                    SetHelpMessage(gText.Get("GA_21"), 0, 0, 1);
                    gGarageLastTimeHelpMessage = gTimeMs;
                    return;
                }
                case 1: {
                    CVector* px = FindPlayerCoors_560ce0(&tmp, -1);
                    CVector py;
                    float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_560ce0(&py, -1)->y);
                    if ((d > 225.0 || (d > 16.0f && (!FindPlayerVehicle(-1, false) || FindPlayerVehicle(-1, false)->m_nVehicleSubType == 10))) && !IsAnyCarBlockingDoor())
                        goto toState2;
                    if (FindPlayerVehicle(-1, false)) {
                        int cap = (m_nType != 0x10) * 2 + 2;
                        if (CountCarsWithCenterPointWithinGarage(FindPlayerVehicle(-1, false)) >= cap && IsPlayerOutsideGarage(0.25f))
                            goto toState2;
                    }
                    if (d <= 4900.0f)
                        return;
                    state = 2;
                    RemoveCarsBlockingDoorNotInside();
                    return;
                }
                case 2:
                    SlideDoorClosed();
                    if (!IsPlayerOutsideGarage(0.0f))
                        goto toState3;
                    if (m_fDoorPosition != 0.0f)
                        return;
                    state = 0;
                    if (m_nType == 0x2c)
                        return;
                    StoreAndRemoveCarsForThisHideOut(gStoredCars[StoredCarsIndex_44b9c0(m_nType)], 4);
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
                    if (FindPlayerVehicle(-1, false) != target || !target)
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
                    ThrowCarsNearDoorOutOfGarage(target);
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
                if (IsAnyCarBlockingDoor())
                    return;
                if (!IsPlayerOutsideGarage(0.0f))
                    return;
                CPad::GetPad(0)->DisablePlayerControls |= 4;
                flags &= 0xfe;
                state = 2;
                return;
            }
            if (state == 2) {
                if (!SlideDoorClosed())
                    return;
                state = 0;
                CPad::GetPad(0)->DisablePlayerControls &= 0xfffb;
                return;
            }
            if (state != 3)
                return;
            c = SlideDoorOpen();
            break;
        case 0x21:
        case 0x22:
        case 0x23: {
            CVector* px;
            CVector py;
            if (state != 0) {
                if ((unsigned char)(state - 1) > 1)
                    return;
                px = FindPlayerCoors_560ce0(&tmp, -1);
                float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_560ce0(&py, -1)->y);
                bool inside = false;
                if (FindPlayerCoors_560ce0(&py, -1)->z < m_fTopZ - 2.0 && m_vPosn.z < FindPlayerCoors_560ce0(&py, -1)->z)
                    inside = true;
                if (d <= 4225.0f && inside && state != 2)
                    return;
                state = 0;
                StoreAndRemoveCarsForThisImpoundingGarage(gStoredCars[StoredCarsIndex_44b9c0(m_nType)], 3);
                return;
            }
            px = FindPlayerCoors_560ce0(&tmp, -1);
            float d = CalcDistToGarageRectangleSquared(px->x, FindPlayerCoors_560ce0(&py, -1)->y);
            bool inside = false;
            if (FindPlayerCoors_560ce0(&py, -1)->z < m_fTopZ - 2.0 && m_vPosn.z < FindPlayerCoors_560ce0(&py, -1)->z)
                inside = true;
            if (d >= 3600.0)
                return;
            if (!inside)
                return;
            NeatlyLineUpStoredCars(gStoredCars[StoredCarsIndex_44b9c0(m_nType)]);
            c = RestoreCarsForThisImpoundingGarage(gStoredCars[StoredCarsIndex_44b9c0(m_nType)]);
            break;
        }
        case 0x24:
        case 0x25:
        case 0x26:
            switch (state) {
                case 0:
                    if (!RightModTypeForThisGarage(FindPlayerVehicle(-1, false)))
                        return;
                    goto near64;
                case 1:
                    if (DistFromCentreSq_44d(this) <= 900.0)
                        return;
                    if (gFrameCounter & 0x1f)
                        return;
                    if (RightModTypeForThisGarage(FindPlayerVehicle(-1, false)) && IsEntityTouching3D(FindPlayerVehicle(-1, false)))
                        return;
                    c = IsAnyOtherCarTouchingGarage(0);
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
                if (IsAnyOtherCarTouchingGarage(0))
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
    CPad::GetPad(0)->DisablePlayerControls |= 4;
    FindPlayerWanted(-1)->m_Flags |= 2;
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
    CPad::GetPad(0)->DisablePlayerControls &= 0xfffb;
    FindPlayerWanted(-1)->m_Flags &= 0xfd;
    return;
closePlayerCar:
    if (FindPlayerVehicle(-1, false))
        ThrowCarsNearDoorOutOfGarage(FindPlayerVehicle(-1, false));
closeDone:
    if (!SlideDoorClosed())
        return;
toState0:
    state = 0;
    return;
waitPlayerOut:
    if (IsPlayerOutsideGarage(0.0f))
        state = 1;
    return;
opening:
    if (SlideDoorOpen())
        state = 1;
    return;
}
// every active garage updates; every 16 frames one garage clears wrecked cars (all of them inside when the
// camera is within 40 m, else the wrecked / tipped ones)
// 0x450010
void UpdateGarages_450010() {
    if (gReplayMode == 1 || CGameLogic::IsCoopGameGoingOn())
        return;
    gCamShouldBeOutside = 0;
    gPrevGarageInside = gCamera.m_pToGarageWeAreIn;
    gCamera.m_pToGarageWeAreIn = 0;
    gCamera.m_pToGarageWeAreInForHackAvoidFirstPerson = 0;
    for (int i = 0; i < 50; i++)
        if (gGarages[i].m_nType)
            gGarages[i].Update(i);
    if ((gFrameCounter & 0xf) != 0xc)
        return;
    if (++gGarageCheckedThisFrame >= 50)
        gGarageCheckedThisFrame = 0;
    CGarage* g = &gGarages[gGarageCheckedThisFrame];
    if (!g->m_nType)
        return;
    CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float dx = cam->x - g->m_fLeftCoord;
    if (!(0.0f <= dx))
        dx = -dx;
    if (!(40.0 < dx)) {
        float dy = cam->y - g->m_fFrontCoord;
        if (!(0.0f <= dy))
            dy = -dy;
        if (!(dy > 40.0)) {
            g->TidyUpGarageClose();
            return;
        }
    }
    g->TidyUpGarage();
}
