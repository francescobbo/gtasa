// Boundary: unproven: objmap low confidence; split by game-logic helpers by address (0x443e60-0x445920); name is a theme, not gta-reversed-confirmed. gta-reversed addresses and names were not used as proof.
#include "Common.h"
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
#include "VehiclePoolSlot.h"
#include "Weapon.h"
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
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Automobile.h"
#include "Bike.h"
#include "Fire.h"
#include "Wanted.h"
#include "Clothes.h"
#include "Timer.h"
#include "Zone.h"
#include "PedGroup.h"
#include "PathFind.h"
#include "PathNode.h"
#include "ZoneInfo.h"
#include "DataGlobalsC.h"
#include "RwCamera.h"
#include "World.h"
#include "Task.h"
#include "Pickups.h"
#include "Brains.h"
#include "RunningScript.h"
#include "BuildingSwaps.h"
#include "UpsideDownCarCheck.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "StuckCarCheck.h"
#include "FireMgr.h"
#include "AEAudioPlatform.h"
#include "DecisionMakers.h"
#include "Fx.h"
#include "Vector.h"
#include "AEAudioGameState.h"
#include "PedScriptedTaskRecord.h"
#include "ScriptModelList.h"
#include "StreamedScripts.h"
#include "WaitingForBrain.h"    // gWaitingEntities (0xabf020): entity, short brain index
#include "GameLogic.h"
// Ownership inferred from monotone .bss order between surrounding globals.
int gNumAfterDeathStartPoints; // 0x9e230c restart count; name: Android CGameLogic::NumAfterDeathStartPoints
int gAfterDeathStartPointOrientations[16]; // 0x9e2310 name: Android CGameLogic::AfterDeathStartPointOrientations (same Save/Load order)
char g_9e2366_562; // 0x9e2366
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
int _ftol2_sse();                                                                                       // 0x853e30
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

// units.txt row 0x46ad39-0x46f3a0: trivial functions (generated by build/lowhang/).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#define B_(a) (*(char*)(a))

extern int gPedTypeCounts[21]; // 0xc9bf78
// script engine state is a large set of globals; they are addressed by original address here
// (each is an extern array starting at the given address)
extern int gMissionLocals[0x400];                              // 0xac02d0
extern tUsedObject gUsedObjects[395];                          // 0xabc4e0 (395 of 0x1c, to 0xabf014; the loop bound 0xabf02c is the end pointer + 0x18)
extern int gMissionOffsets[200];                               // 0xabbe48
extern tScriptSphere gScriptSpheres[16];                       // 0xb08bc0 (0x18 each)
extern CEntity* gObjects[20];                                  // 0xabc350 invisible entities
extern char gHelpFlag;                                         // 0xabb9fa
extern unsigned gLastMissionPassedTime;                                      // 0xabf018
extern unsigned short gScriptTextIndex;                        // 0xabc4d8 (declared the same in Font.cpp)
extern unsigned short gNumUsedObjects;                         // 0xabc4dc
extern unsigned short gScriptRectIndex;                        // 0xabc4cc
extern unsigned char gMissionPackGame;                                 // 0xbffbe0
extern char gStatNameBuf[356];                                 // 0xbfe9b0
extern CStreamedScripts gStreamedScripts;                      // 0xabf4d0
extern CText gText;                                            // 0x949960 (the GXT text table; CText::Load 0x6cdba0)
extern CSprite2d gScriptSprites[0x80];                         // 0xb0c4c0
void SetUserFilesWorkDir();                                    // 0x548800
void SetWorkDir(const char* dir);                              // 0x548760
FILE* FileOpen(const char* name, const char* mode);            // 0x5488a0
int FileRead(FILE* f, void* buf, int n);                       // 0x5488f0
int FileClose(FILE* f);                                        // 0x548970
int FindTxdSlot(const char* name);                             // 0x765ea0
void RemoveTxd(int slot);                                      // 0x7664d0
void ReadUsedObjects();                                        // 0x48bc30
void ResolveUsedObjects();                                     // 0x48bc80
void ReadMissionInfo();                                        // 0x48bcd0
int ClearAllSuppressedCarModels();                                             // 0x46f730
int ClearAllVehicleModelsBlockedByScript();                                             // 0x46f860
void InitScriptPairs();                                        // 0x476180
void InitScriptRecords();                                      // 0x479fe0
void InitScriptEffects();                                      // 0x729e50
void InitTaskSequences();                                            // 0x655130
void InitScriptMarkers();                                      // 0x6174c0
void Func_4ba430();                                            // 0x4ba430
void Func_4ba560();                                            // 0x4ba560
extern int gMissionLocals[0x400];                              // 0xac02d0
extern CRunningScript* gActiveScripts;                         // 0xb02d98
extern CRunningScript* gIdleScripts;                           // 0xac02cc
CRunningScript* StartNewScript_469cb0(char* ip);               // 0x469cb0 (script space address)
void RequestSpecialModel(int id, const char* name, int flags); // 0x40a1a0
void LoadAllRequestedModels(bool onlyPriority);         // 0x40fc00
void SetupPlayerPed(int idx);                                  // 0x62aca0
void DeactivatePlayerPed(int idx);                             // 0x6260a0
void ReactivatePlayerPed(int idx);                             // 0x6260c0
float FindGroundZFor2DCoord(float x, float y);                 // 0x5829f0
void Func_517000(CCamera* camera, float strength);             // 0x517000 (cdecl)
CTask* SetScriptedBrainTask(CPed* ped, void* task);            // 0x657c60
typedef char CSequence_46ad_size_check[sizeof(CTaskComplexSequence) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
extern int gOpenSequence; // 0x946bb8

void SetTimeOfDay(unsigned char hours, unsigned char minutes, char dayOfWeek);   // 0x53b260 (Camera.cpp)
void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int a, char b); // 0x4367a0
extern CText gText;                                                              // 0x949960
extern float gTimeStep;                                                          // 0xc0fd50
float FindGroundZFor2DCoord(float x, float y);                                   // 0x5829f0
extern tUsedObject gUsedObjects[395];                                            // 0xabc4e0
CObject* CreateObject(int model, bool unused);                                   // 0x5b9160 (Object.cpp; the callers push 0 as a 2nd argument)
typedef CVector CVec_46e2;
extern CText gText;                                                                        // 0x949960
void PrintMessage(char* text, unsigned duration, short flag, char addToBrief);             // 0x6ccbd0
void ClearPrints(bool keep);                                                               // 0x6cb810
int GetMinutesToTimeOfDay(unsigned char h, unsigned char m);                               // 0x53afb0
extern unsigned char gClockHours;                                                          // 0xbfd4c7
extern unsigned char gClockMinutes;                                                        // 0xbfd4c6
CVehicle* CreateCar(int model, CVec_46e2 pos, bool missionCleanup);                        // 0x434170
void RemoveThisPed(CPed* ped_);                                                            // 0x48b780
void WorldRemove(class CEntity* e);                                                        // 0x57c480
void RemoveReferencesToDeletedObject(CEntity* e);                                          // 0x57e7e0
void HighlightImportantArea(intptr_t id, float x1, float y1, float x2, float y2, float z); // 0x48b370
void WorldAdd(class CEntity* e);                                                           // 0x57c410
float FindGroundZFor2DCoord(float x, float y);                                             // 0x5829f0
// commands 100-199; written lazily: a command not written yet stops at its original case label
char Func_4317b0_41e(CEntity* v, CVector* destination, int, int water); // 0x4317b0
void JoinCarWithRoadSystem(CVehicle* v);                                // 0x4314d0
class CBoat;

// mission cleanup (0x4b entries of type, handle): the game state a mission may have changed reset
// (fade back in, wanted / traffic / camera / hud / pad / player state), then every registered
// entity released by type, and the ped-type relationships 24..31 cleared
extern CAudioEngine AudioEngine;                               // 0x93c998
extern CFireMgr gFireManager;                                  // 0xbff250
void Func_706060(char a0);                                     // 0x706060
void Func_706e20();                                            // 0x706e20
void Func_701af0(char on);                                     // 0x701af0
void Func_585ee0(bool off);                                    // 0x585ee0
void ClearSpecificZonesToTriggerGangWar();                     // 0x446f00
void Func_44bb30(char a0);                                     // 0x44bb30
void Func_4658a0();                                            // 0x4658a0
void DisableCopBikes(char a0);                                     // 0x407fb0
void Func_45e7a0();                                            // 0x45e7a0
void ScriptResetForEffects();                                            // 0x740290
void Func_578940(char a0);                                     // 0x578940
void ReleaseWeather();                                         // 0x75cb70
void SetSpecialCharDeletable(int slot);                        // 0x40c440
void Func_74ec70(char a0);                                     // 0x74ec70
void ResetGameLogicState(char keep);                           // 0x4441f0
void Func_465150();                                            // 0x465150
void CleanUpThisVehicle(CVehicle* veh);                        // 0x48bba0
void CleanUpThisPed(CPed* ped);                                // 0x48b840
void ReleaseMissionObject(CObject* o);                         // 0x48bbe0
int GetActualScriptThingIndex(int handle, unsigned char type); // 0x488d00
void Func_498980(int handle);                                  // 0x498980
void RemoveDecisionMaker(int i);                               // 0x624030
void RemoveGroup(int group);                                   // 0x617430
void RemoveScriptSearchLight(int h);                           // 0x498b20
void RemoveScriptCheckpoint(int h);                            // 0x4990c0
void ReleaseScriptTxd();                                       // 0x46ab90
int GetPedTypeBit(int a0);                                     // 0x6251d0
void Func_6253e0(int a, int b);                                // 0x6253e0
extern char gGangWarsTrainingMission;                                          // 0x9e2631
extern float gPedDensityMultiplier;                                         // 0x945cb0
extern float gCarDensityMultiplier;                                         // 0x9141a4
extern int gAllRandomPedsThisType;                                           // 0x945cb4
extern char gDontCreateRandomCops;                                          // 0xc9d00c
extern char gNoResprays;                                          // 0x9e3a75
extern char gMilitaryZonesDisabled;                                          // 0xd13785
extern float gCurDistForCam;                                         // 0x93f200
extern char gAllowScriptedFixedCameraCollision;                                          // 0xbfc061
extern int gDrawCrossHair;                                           // 0xabbe14
extern char gLiftCam;                                          // 0xce94ea
extern char gEntryExitsDisabled;                                          // 0x9e2212
extern char gIplLoadingDisabled;                               // 0x95c796
extern short gFlashItem;                                       // 0xc36300
extern float gCameraHeadingWhenPlayerIsAttached;                                         // 0xabbe1c
extern float gCameraHeadingStepWhenPlayerIsAttached;                                         // 0xabbe18
extern char gDisplayHud;                                          // 0xabbe20
extern char gChainUp;                                          // 0xabb9ff
extern char gChainDown;                                        // 0xabb9fe
extern char gMissionActive;                                    // 0xabbe2a
extern char gUsingAMultiScriptFile;                                          // 0xabbe2b
extern int gMainScriptSize;                             // 0xabbe40
extern int gLargestMissionScriptSize;                             // 0xabbe3c
extern short gNumberOfMissionScripts;                              // 0xabbe38
extern short gNumExclusive;                                    // 0xabbe34
extern int gLargestNumberOfMissionScriptLocalVariables;                           // 0xabbe30
extern char gDisplayNonMiniGameHelpMessages;                                          // 0xabbe27
extern char gShowUpdateStats;                                          // 0x940296
extern float gHearingRangeOverride;                            // 0x9158a4
extern char gForceVehicleLightsOff;                                          // 0xcb92e8
extern float gHelpBoxWidth;                                         // 0x9409e8
extern char gFlag;                                             // 0xabbe28
extern unsigned char gPlayerIndex;                             // 0xc100bc
extern float gTimeStepNonClipped;                                 // 0xc0fd4c
void DrawScriptSpheres();                                      // 0x486570
void ProcessAllSearchLights();                                 // 0x4994b0
void ProcessWaitingForScriptBrain();                           // 0x472670
void LoadingScreenStep();                                      // 0x59d660
bool IsSkipPressed();                                          // 0x4dfea0
void ResetCommandState();                                      // 0x475b50
// ProcessCommandsNtoN+99 member functions, one per hundred opcodes (data at 0x914bb0)
typedef char (CRunningScript::*CommandFn_46e)(int command);

// commands 200-299; written lazily: a command not written yet stops at its original case label
void RemoveKeptCar(CEntity* v); // 0x425690
void Func_44d000();
void Func_44d3c0();
bool Func_469de0();
extern CWeapon gSavedWeapons[13];
extern int gEntryExitStackPosn;
unsigned char gGameLogicGameState; // 0x9e2307 name: Android CGameLogic::GameState (InitAtStartOfGame order)
int gTimeOfLastEvent;           // 0x9e2360 name: Android CGameLogic::TimeOfLastEvent
unsigned int gPrintFocusHelpTimer;  // 0x9e2368 name: Android CGameLogic::nPrintFocusHelpTimer
unsigned int gPrintFocusHelpCounter;  // 0x9e236c name: Android CGameLogic::nPrintFocusHelpCounter
int gGameLogicState;    // 0x9e2358
char gActivePlayers;          // 0x9e2364 name: Android CGameLogic::ActivePlayers

CEntity* gSkipVehicle;                                                                                                                                                                                                                                     // 0x9e2350 (0: any) name: Android CGameLogic::SkipVehicle
float gAreaLasVegas[10][3] = {3000.0f, 535.0f, 0.0f, 1759.0f, 576.0f, 0.0f, 989.0f, 693.0f, 0.0f, -128.0f, 490.0f, 0.0f, -845.0f, 707.0f, 0.0f, -1477.0f, 1677.0f, 0.0f, -2154.0f, 2497.0f, 0.0f, -2971.0f, 2180.0f, 0.0f, -3000.0f, 3000.0f, 0.0f, 3000.0f, 3000.0f}; // 0x914730 name: Android gamelogic.cpp static AreaLasVegas[10]
float gAreaSanFran[9][3] = {28.0f, -3000.0f, 0.0f, -30.0f, -1280.0f, 0.0f, -148.0f, -911.0f, 0.0f, -487.0f, -372.0f, 0.0f, -1028.0f, -424.0f, 0.0f, -1145.0f, 479.0f, 0.0f, -1461.0f, 1488.0f, 0.0f, -3000.0f, 1668.0f, 0.0f, -3000.0f, -3000.0f};                    // 0x9146c0 name: Android gamelogic.cpp static AreaSanFran[9]

static __forceinline void ConsiderTrainRestriction_444(double x, double y, const CVector& position, const CVector& velocity,
                                                       char bothDirections, CVector* out, float& closest) {
    CVector offset = CVector((float)(x - position.x), (float)(y - position.y), 0.0f - position.z);
    float projection = velocity.x * offset.x + velocity.y * offset.y + velocity.z * offset.z;
    if (!(0.0f < projection) && !bothDirections)
        return;
    float distance = sqrtf(offset.x * offset.x + offset.y * offset.y);
    if (distance < closest) {
        *out = offset;
        closest = distance;
    }
}

// CPlaceable::GetHeading is noinline in Placeable.h (0x445920 calls 0x444b40 three times); 0x4457c0 has it
// inlined, so that one site spells the same body out
static __forceinline float HeadingInline_445(CPlaceable* p) {
    if (p->m_matrix)
        return atan2(-p->m_matrix->up.x, p->m_matrix->up.y);
    return p->m_placement.heading;
}

char gLimitPlayerDistance = 1;                   // 0x9146a2 name: Android CGameLogic::bLimitPlayerDistance
float gLastTwoPlayerDistance;        // 0x9e25c4 last two-player distance
float gTwoPlayerMaxDistance = 20.0f; // 0x9146a4 two-player max distance (20)

static CVector* PosOf_445(CPed* e) {
    CMatrixLink* m = e->m_matrix;
    return m ? &m->pos : e->m_placement.GetPos();
}
// the same with the matrix pointer read twice (a different inlined GetPosition in the original)
static CVector* PosOfD_445(CPlayerPed* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}

// 0x9e235c in degrees): offered (1 / 4) until 25 m from the destination or 35 s; on the skip button the
// screen fades (2), the player (or their vehicle) is moved there (3: fade in; 5 when 0x9e2305)
unsigned gSkipTimer_9e2354; // 0x9e2354
CVector gSkipPos_9e2374;    // 0x9e2374
float gSkipHeading_9e235c;  // 0x9e235c
char g_9e2305_445;          // 0x9e2305

// the respawn: out of the vehicle, help cleared (kind 1/2), the restart point (0x465160 for kind 1, else
// 0x465390; the two-player restart point when both play), placed, camera and pads reset
// a reference slot released: the old target cleans it up
static __forceinline void ClearRef_445(CEntity** ref) {
    if (*ref)
        (*ref)->CleanUpOldReference(ref);
}

static __forceinline void RestartPlayer_445(int kind, CVector& t, CVector& pos, CVector& rp, float& heading) {
    CPlayerPed* ped = gPlayerInfos[0].m_ped;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
        CVehicle* veh = ped->m_pVehicle;
        if (veh->m_driver == ped) {
            ClearRef_445((CEntity**)&veh->m_driver);
            gPlayerInfos[0].m_ped->m_pVehicle->m_driver = 0;
            CEntity* ve = gPlayerInfos[0].m_ped->m_pVehicle;
            if (ve->m_status != 5)
                ve->m_status = 4;
        } else
            veh->RemovePassenger((CPed*)ped);
    }
    ClearPrints(false);
    if (kind != 3)
        SetHelpMessage(0, 1, 0, 0);
    Func_4256c0();
    Func_44d3c0();
    ClearArea(gPlayerInfos[0].GetPos(&t), 4000.0f, true);
    ped = gPlayerInfos[0].m_ped;
    pos = *PosOf_445((CPed*)ped);
    if (ped->m_pEnex)
        ((CEntryExit*)ped->m_pEnex)->Func_441440(&pos);
    if (kind == 1)
        Func_465160(pos, &rp, &heading);
    else
        Func_465390(pos, &rp, &heading);
    if (gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        heading = g2PlayerStartHeading * 180.0 / PI;
        rp = g2PlayerStartLocation;
        RestorePedsWeapons(FindPlayerPed(0));
    }
    Remove2ndPlayerIfPresent();
    if (kind != 3)
        CGameLogic_PassTime(0x2d0);
    if (kind == 1)
        gPlayerInfos[gPlayerIndex].m_nNumHoursDidntEat = 0;
    RestorePlayerStuffDuringResurrection(gPlayerInfos[0].m_ped, rp.x, rp.y, rp.z, heading);
    ped = gPlayerInfos[0].m_ped;
    CVector* p = PosOf_445((CPed*)ped);
    SortOutStreamingAndMemory(p, ((CPlaceable*)ped)->GetHeading());
    gCamera.m_fCamShakeForce = 0.0f;
    gCamera.SetMotionBlur(0, 0, 0, 0, 0);
    CPad::GetPad(0)->StopShaking(0);
    Func_568dc0();
    gCountDownToCarsAtStart = 10;
    gCountDownToPedsAtStart = 10;
    (*(short*)&CPad::GetPad(gPlayerIndex)->DisablePlayerControls) = 0;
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
char gScriptCoopGameGoingOn; // 0x9e2306 name: Android CGameLogic::bScriptCoopGameGoingOn

// 0x443e60
void InitAtStartOfGame() {
    gActivePlayers = 1;
    gGameLogicState = 0;
    gNumAfterDeathStartPoints = 0;
    gGameLogicGameState = 0;
    gTimeOfLastEvent = 0;
    gPrintFocusHelpTimer = 0;
    gPrintFocusHelpCounter = 0;
    gScriptCoopGameGoingOn = 0;
}

// 0x443e90
void Func_443e90() {
    int iVar1;

    iVar1 = gTimeMs;
    gPlayerInfos[gPlayerIndex].m_nPlayerState = 1;
    gGameLogicGameState = 1;
    gTimeOfLastEvent = iVar1 + -0xbb9;
    gCamera.RestoreWithJumpCut('\0', '\0', '\0');
    gCamera.Fade(4.0f, 0);
    return;
}

// 0x443ef0
void Func_443ef0(int param_1, float param_2, float param_3, float param_4) {
    CPlayerPed* iVar1;
    float fVar2;
    CTask* pvVar3;
    CPhysical* iVar4;
    CVector local;

    iVar1 = gPlayerInfos[param_1].m_ped;
    if (((((iVar1->m_nPedFlags & 0x100) != 0) &&
          (iVar4 = iVar1->m_pVehicle, iVar1->m_pVehicle != 0)) ||
         (iVar4 = iVar1, (iVar1->m_pedFlagBytes[0] & 1) != 0)) ||
        (pvVar3 = iVar1->m_intelligence->GetTaskJetPack(), pvVar3 != (void*)0x0)) {
        if (param_4 < 0.0f) {
            param_4 = 0.0;
        }
        local = iVar4->m_vecMoveSpeed;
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
        iVar4->m_vecMoveSpeed = local;
    }
    return;
}
// 0x444000
int CGameLogic::IsCoopGameGoingOn() {
    if (gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        return 1;
    }
    return 0;
}

// 0x444030
void Remove2ndPlayerIfPresent() {
    if (gPlayerInfos[1].m_ped != 0) {
        gPlayerInfos[1].m_ped->GetPad()->StopShaking(1); // one expression: the 1 is pushed before the first call
        WorldRemove((CEntity*)gPlayerInfos[1].m_ped);
        if (gPlayerInfos[1].m_ped != 0) {
            delete gPlayerInfos[1].m_ped;
        }
        gPlayerInfos[1].m_ped = 0;
        Func_5bc1d0(gPlayerInfos[0].m_ped, 0);
        gPlayerInfos[0].m_ped->m_nThirdPedFlags &= 0xe7ffffffu;
    }
    g_9146a8 = 2;
}

// 0x4440c0
void SortOutStreamingAndMemory(CVector* pos, float heading) {
    StreamingDisableTimer();
    float f = Func_57a4c0(*pos);
    RwCameraSetFarClipPlane(gCamera.m_pRwCamera, f);
    RemoveRequestedModels();
    DeleteRwObjectsAwayFrom(&pos->x);
    Func_407d60();
    Func_54c670(1);
    LoadSceneCollision(pos);
    Func_56be00(pos, heading, 0x20);
    StreamingLoadScene(&pos->x);
    StreamingEnableTimer();
}

// 0x444150
void CGameLogic_PassTime(int minutes) {
    unsigned int hours = gClockHours;
    unsigned int mins = (unsigned int)gClockMinutes + minutes;
    unsigned int day = gClockDayOfWeek;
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
    CPickups::PassTime(minutes * 1000);
}
// leaves the game-logic state (2: restores the camera with a fade-in) unless keep and state 4
// 0x4441f0
void ResetGameLogicState(char keep) {
    if (keep && gGameLogicState == 4)
        return;
    if (gGameLogicState == 2) {
        gCamera.RestoreWithJumpCut(0, 0, 0);
        gCamera.Fade(0.5f, 1);
    }
    gGameLogicState = 0;
    CPad::GetPad(0)->DisablePlayerControls &= 0xfeff;
}
// the "skip" prompt may show: outside, in game-logic state 1 or 4, in a car / bike / boat-like vehicle
// (kinds 9, 0, 1, 2, 10; the given one if set), or in state 4 with the player's intelligence 0x61d410 task
// 0x444250
bool SkipCanBeActivated() {
    if (gCurrArea || gCamera.m_bFading)
        return false;
    int s = gGameLogicState;
    if (s != 1 && s != 4)
        return false;
    // the original looks the vehicle up again for each kind test (no cached local)
    if (FindPlayerVehicle(-1, false) && (FindPlayerVehicle(-1, false)->m_nVehicleSubType == 9 || FindPlayerVehicle(-1, false)->m_nVehicleSubType == 0 || FindPlayerVehicle(-1, false)->m_nVehicleSubType == 1 || FindPlayerVehicle(-1, false)->m_nVehicleSubType == 2 || FindPlayerVehicle(-1, false)->m_nVehicleSubType == 10)) {
        if (!gSkipVehicle || gSkipVehicle == FindPlayerVehicle(-1, false))
            return true;
    }
    if (gGameLogicState == 4 && ((CPedIntelligence*)(*(char**)&FindPlayerPed(-1)->m_intelligence))->GetTaskSwim())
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
// (forced, or every 32 frames) a player below 950 m, not busy (0x61d410) and with a wanted level under 4
// gets wanted level 4 inside polygon 0x914730 while stat 0xb5 < 1, inside 0x9146c0 while it is <= 0
// 0x444410
void CheckRestrictedAreas(char force) {
    if (!force && (gFrameCounter & 0x1f) != 0x12)
        return;
    CVector t;
    if (!(FindPlayerCoors_560ce0(&t, -1)->z <= 950.0))
        return;
    if (((CPedIntelligence*)(*(char**)&FindPlayerPed(-1)->m_intelligence))->GetTaskSwim())
        return;
    CPlayerPed* pd = FindPlayerPed(-1);
    CWanted* w = pd->m_playerData ? pd->m_playerData->m_pWanted : 0;
    if (w->m_WantedLevel >= 4)
        return;
    if (Func_56f540(0xb5) < 1.0f) {
        CVector* p = FindPlayerCoors_560ce0(&t, -1);
        if (IsPointWithinLineArea(&gAreaLasVegas[0][0], 10, p->x, p->y, p->z)) {
            ((CPed*)FindPlayerPed(-1))->SetWantedLevel(4);
            if (force)
                FindPlayerWanted(-1)->m_LastTimeWantedLevelChanged = 0;
        }
    }
    if (Func_56f540(0xb5) <= 0.0f) {
        CVector* p = FindPlayerCoors_560ce0(&t, -1);
        if (IsPointWithinLineArea(&gAreaSanFran[0][0], 9, p->x, p->y, p->z)) {
            ((CPed*)FindPlayerPed(-1))->SetWantedLevel(4);
            if (force)
                FindPlayerWanted(-1)->m_LastTimeWantedLevelChanged = 0;
        }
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
// p.z is a scratch slot of the caller's (the original stores the third distance into it)
int Func_4448b0(CVector p) {
    float d1;
    float d2;
    struct {
        float x, y, z;
    } v;
    int r;
    v.x = (float)(p.x - 1670.0);
    v.y = (float)(p.y - -1137.0);
    d1 = v.x * v.x + v.y * v.y;
    d1 = sqrt(d1);
    r = 1;
    v.x = (float)(p.x - 2161.0);
    v.y = (float)(p.y - 2140.0);
    d2 = v.x * v.x + v.y * v.y;
    d2 = sqrt(d2);
    if (d2 < d1) {
        r = 3;
        d1 = d2;
    }
    v.x = (float)(p.x - -1810.0);
    v.y = (float)(p.y - 884.0);
    float& z = p.z;
    z = v.x * v.x + v.y * v.y;
    z = (float)sqrt((double)z);
    if (z < d1)
        return 2;
    return r;
}

// 0x4449a0
bool IsPlayerInSpecialArea() {
    CVector t;
    if (FindPlayerCoors_560ce0(&t, -1)->z > 950.0 || gCurrArea)
        return false;
    if (gCheatActive[69])
        return true;
    if (!gbLARiots)
        return false;
    CVector p;
    FindPlayerCoors_560ce0(&p, -1);
    if (p.x > 1620.0 && p.x < 2824.0f && p.y > -2178.0f && p.y < -1067.0f)
        return true;
    if (p.x > 157.0f && p.x < 1630.0 && p.y > -1950.0 && p.y < -1192.0f)
        return true;
    return false;
}

// 0x444a90
void Func_444a90(CPed* param_1) {
    CWeapon* dst = gSavedWeapons;
    CWeapon* src = ((CPed*)(intptr_t)param_1)->m_weapons;
    do {
        *dst = *src; // 28-byte block copy (rep movsd)
        dst++;
        src++;
    } while ((intptr_t)dst < (intptr_t)(gSavedWeapons + 13)); // signed, as the original
}

// 0x444ac0
void RestorePedsWeapons(CPlayerPed* ped) {
    ped->RemoveAllWeapons();
    CWeapon* slot = gSavedWeapons;
    do {
        CWeaponInfo* info1 = GetWeaponInfo_7771e0(slot->type, 1);
        int model1 = info1->model;
        CWeaponInfo* info2 = GetWeaponInfo_7771e0(slot->type, 1);
        int model2 = info2->model2;
        if ((model1 == -1 || gStreamingInfo[model1].loadState == 1) &&
            (model2 == -1 || gStreamingInfo[model1].loadState == 1)) {
            ((CPed*)ped)->GiveWeapon(slot->type, slot->total, 1);
        }
        slot++;
    } while ((intptr_t)slot < (intptr_t)(gSavedWeapons + 13));
}

// 0x444b40
float CPlaceable::GetHeading() {
    if (m_matrix)
        return atan2(-m_matrix->up.x, m_matrix->up.y);
    return m_placement.heading;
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
    m_pFxSystem = 0;
}
// 0x444bb0
bool Func_444bb0(CPed* ped, CVector dir, float f) {
    if (!gPlayerInfos[0].m_ped || !gPlayerInfos[1].m_ped || !gLimitPlayerDistance)
        return true;
    if ((unsigned)g_9146a8 < 2) {
        if ((CPlayerPed*)ped == gPlayerInfos[g_9146a8].m_ped)
            return true;
        CVector head;
        head.x = 0.0f;
        head.y = 0.0f;
        head.z = 0.2f;
        ped->GetTransformedBonePosition(&head, 5, false);
        if (!((CEntity*)ped)->IsOnScreen())
            return false;
        if (!IsLineOfSightClear(gCamera.Func_517570(), &head, 1, 0, 0, 0, 0, 1, 0))
            return false;
    }
    CPlayerPed* p1 = gPlayerInfos[0].m_ped;
    CPlayerPed* p2 = gPlayerInfos[1].m_ped;
    float dist = sqrt((PosOf_445(p1)->y - PosOf_445(p2)->y) * (PosOf_445(p1)->y - PosOf_445(p2)->y) +
                             (PosOf_445(p1)->x - PosOf_445(p2)->x) * (PosOf_445(p1)->x - PosOf_445(p2)->x));
    if (dist < gTwoPlayerMaxDistance + f)
        return true;
    CVector* a = PosOf_445(p1);
    CVector* b = PosOf_445(p2);
    CVector d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    float dot = dir.y * d.y + d.x * dir.x + dir.z * d.z;
    if (ped == p1)
        return dot < 0.0f;
    return dot <= 0.0f;
}
// 0x444dd0
char IsOtherPlayerPed(const CPed* ped) {
    if (gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        if (g_9146a8 == 2)
            return 1;
        return ped != (const CPed*)gPlayerInfos[g_9146a8].m_ped;
    }
    return 0;
}

// 0x444e10
void RestorePlayerStuffDuringResurrection(CPlayerPed* ped, float x, float y, float z, float heading) {
    if (gGameLogicState == 2) {
        gCamera.RestoreWithJumpCut(0, 0, 0);
        gCamera.Fade(0.5f, 1);
    }
    gGameLogicState = 0;
    CPad::GetPad(0)->DisablePlayerControls &= 0xfeff;
    if (ped->m_fHealth <= 0.0f) {
        Func_573df0();
    }
    CPlayerInfo* info = ped->GetPlayerInfoForThisPlayerPed();
    unsigned char maxHealth = info->m_nMaxHealth;
    ped->m_flags |= 0x80;
    ped->m_nPedFlags &= 0xefffffff;
    ped->m_physicalFlags &= 0xdfffffff;
    ped->m_nDeathTimeMS = 0;
    ped->m_fHealth = (float)maxHealth;
    ped->m_fArmour = 0;
    ped->m_playerData->m_nDrunkenness = 0;
    ped->m_playerData->m_nFadeDrunkenness = 0;
    Func_73b830(); // a free function (no this): the view only left the ped in ecx
    ped->m_playerData->m_nDrugLevel = 0;
    ped->ClearAdrenaline();
    ped->ResetSprintEnergy();
    CFire* fire = ped->m_pFire;
    if (fire != 0) {
        fire->m_flags &= 0xfd;
        fire->Extinguish();
        ped->m_pFire = 0;
    }
    ped->m_audio.TurnOffJetPack(); // this = ped + 0x138
    ped->m_nPedFlags &= 0xfffffeff;
    if (ped->m_pVehicle != 0) {
        ped->m_pVehicle->CleanUpOldReference((CEntity**)&ped->m_pVehicle);
    }
    ped->m_pVehicle = 0;
    // 0x57b510 (same code as 0x57b490) on the player data's wanted record, 0 without player data
    CPlayerPedData* playerData = ped->m_playerData;
    (playerData ? playerData->m_pWanted : 0)->Func_57b510();
    ped->Func_5fadf0();
    info->MakePlayerSafe(0, 1e+04f);
    ped->m_flags &= 0xfffff7ff;
    ped->ClearWeaponTarget();
    ped->SetInitialState(0);
    CAcquaintance* dm = GetPedDecisionMaker(ped->m_pedType);
    ped->m_acquaintance.m_bits[0] = dm->m_bits[0];
    ped->m_acquaintance.m_bits[1] = dm->m_bits[1];
    ped->m_acquaintance.m_bits[2] = dm->m_bits[2];
    ped->m_acquaintance.m_bits[3] = dm->m_bits[3];
    ped->m_acquaintance.m_bits[4] = dm->m_bits[4];
    Func_4256c0();
    CVector at = CVector(x + 0.0f, y + 0.0f, z + (float)1.0);
    ped->Teleport(at, 0);
    ped->m_vecMoveSpeed.x = 0;
    ped->m_vecMoveSpeed.y = 0;
    ped->m_vecMoveSpeed.z = 0;
    float rad = (heading * (float)PI) / (float)180.0;
    ped->m_fCurrentRotation = rad;
    ped->m_fAimingRotation = rad;
    if (ped->m_matrix == 0) {
        ped->m_placement.heading = rad;
    } else {
        ped->m_matrix->SetRotateZOnly(rad);
    }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    ClearSpaceForMissionEntity_48bfe0(&pos, ped);
    ClearArea(&pos, 4e+03f, true);
    ped->ResetTurnSpeed();
    ped->m_areaCode = 0;
    ped->m_pEnex = 0;
    gEntryExitStackPosn = 0;
    gCurrArea = 0;
    gInPoliceStation = 0;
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
    ScriptResetForEffects();
    if (ped->m_playerData->m_pPedClothesDesc->field_0[9] == 0) {
        Func_5bc2b0(ped);
    } else {
        ped->m_playerData->m_pPedClothesDesc->Func_5bbec0(0, 0, 0x11); // this = the player data's clothes (+0x4)
        Func_5bc1d0(ped, 0);
    }
    CAudioZones::Update(1, CVector(x, y, z));
    AudioEngine.StopPoliceScanner(1); // the original passes ecx = 0x93c998 (AudioEngine), not gCamera
    Func_724300();
    gCamera.m_fDistToWavyWater = 99999.9f;
}

// 0x445170
void SetUpSkip(CVector pos, float heading, unsigned char flag, CVehiclePoolSlot* veh, char arg7) {
    if (gGameLogicState == 2) {
        gCamera.RestoreWithJumpCut(0, 0, 0);
        gCamera.Fade(0.5f, 1);
    }
    gGameLogicState = 0;
    CPad::GetPad(0)->DisablePlayerControls &= 0xfeff;
    gSkipHeading_9e235c = heading;
    gGameLogicState = flag ? 4 : 1;
    gSkipPos_9e2374 = pos;
    gSkipTimer_9e2354 = gTimeMs;
    gSkipVehicle = (CEntity*)veh;
    if (veh != 0) {
        ((CEntity*)veh)->RegisterReference(&gSkipVehicle);
    }
    g_9e2305_445 = arg7;
}

// 0x445230
void UpdateSkip() {
    int st = gGameLogicState;
    if (st == 1) {
        CVector t;
        CVector* p = FindPlayerCoors_560ce0(&t, -1);
        float dx = p->x - gSkipPos_9e2374.x, dy = p->y - gSkipPos_9e2374.y;
        float d = sqrt(dx * dx + dy * dy);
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
            CPad* pad = CPad::GetPad(0);
            if (!pad->NewState.DPadRight || pad->OldState.DPadRight)
                return;
            CPlayerPed* ped = FindPlayerPed(-1);
            if (ped->m_intelligence->GetTaskManager()->FindActiveTaskByType(0x2c0))
                return;
            gGameLogicState = 2;
            CPad::GetPad(0)->DisablePlayerControls |= 0x100;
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
            StreamingLoadScene(&gSkipPos_9e2374.x);
            CVector t;
            CVector* p = FindPlayerCoors_560ce0(&t, -1);
            float dx = gSkipPos_9e2374.x - p->x, dy = gSkipPos_9e2374.y - p->y;
            float d = sqrt(dx * dx + dy * dy);
            if (FindPlayerVehicle(-1, false)) {
                ClearSpaceForMissionEntity_48bfe0(&gSkipPos_9e2374, (CEntity*)FindPlayerVehicle(-1, false));
                FindPlayerVehicle(-1, false)->Teleport(gSkipPos_9e2374, 0);
                float h = (float)(gSkipHeading_9e235c * PI / 180.0);
                ((CPlaceable*)FindPlayerVehicle(-1, false))->SetHeading(h);
                if (FindPlayerVehicle(-1, false)->m_nVehicleType == 9)
                    ((CBike*)FindPlayerVehicle(-1, false))->PlaceOnRoadProperly();
                else if (FindPlayerVehicle(-1, false)->m_nVehicleType == 0)
                    ((CAutomobile*)FindPlayerVehicle(-1, false))->AutomobileSetup();
                CMatrixLink* m = FindPlayerVehicle(-1, false)->m_matrix;
                CVector sp;
                sp.x = m->up.x * 0.4000000059604645;
                sp.y = m->up.y * 0.4000000059604645;
                sp.z = 0.4000000059604645 * m->up.z;
                FindPlayerVehicle(-1, false)->m_vecMoveSpeed = sp;
                gCamera.m_cams[gCamera.m_nActiveCam].m_fHorizontalAngle =
                    ((CPlaceable*)FindPlayerVehicle(-1, false))->GetHeading() - HALF_PI;
            } else {
                ClearSpaceForMissionEntity_48bfe0(&gSkipPos_9e2374, (CEntity*)FindPlayerPed(-1));
                FindPlayerPed(-1)->Teleport(gSkipPos_9e2374, 0);
                CVector* q = PosOf_445((CPed*)FindPlayerPed(-1));
                q->z = (float)(FindGroundZFor2DCoord(gSkipPos_9e2374.x, gSkipPos_9e2374.y) + 1.0);
            }
            gSkipTimer_9e2354 = gTimeMs + 1500;
            SetHelpMessage_595090(0);
            ResumeCounter();
            CGameLogic_PassTime((int)(d / 20.0 + 23.0));
            if (g_9e2305_445) {
                gGameLogicState = 5;
                CPad::GetPad(0)->DisablePlayerControls &= 0xfeff;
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
                CPad::GetPad(0)->DisablePlayerControls &= 0xfeff;
            }
            return;
    }
}

// 0x4456e0
void Func_4456e0(char param_1) {
    CPlayerPed* pvVar1;
    CWeapon* puVar2;
    int iVar3;
    CWeapon* puVar4;
    CWeapon* puVar5;
    unsigned int* puVar6;
    int iVar7;
    int iVar8;
    int iVar9;

    pvVar1 = FindPlayerPed(0);
    puVar2 = pvVar1->m_weapons;
    puVar4 = gSavedWeapons;
    do {
        puVar5 = puVar4 + 1;
        memcpy(puVar4, puVar2, sizeof(CWeapon));
        puVar2 = puVar2 + 1;
        puVar4 = puVar5;
    } while ((intptr_t)puVar5 < (intptr_t)(gSavedWeapons + 13));
    if (param_1 != '\0') {
        iVar3 = 0; // weapon slot 0..12 (CWeapon is 0x1c bytes; m_weapons at +0x5a0)
        do {
            pvVar1 = FindPlayerPed(0);
            if (pvVar1->m_weapons[iVar3].type != 0) {
                iVar9 = 1;
                pvVar1 = FindPlayerPed(0);
                iVar8 = pvVar1->m_weapons[iVar3].total;
                pvVar1 = FindPlayerPed(0);
                iVar7 = pvVar1->m_weapons[iVar3].type;
                pvVar1 = FindPlayerPed(1);
                pvVar1->GiveWeapon(iVar9, iVar7, iVar8);
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < 13);
        pvVar1 = FindPlayerPed(0);
        pvVar1->PickWeaponAllowedFor2Player();
        pvVar1 = FindPlayerPed(0);
        CPlayerPedData* src = pvVar1->m_playerData;
        pvVar1 = FindPlayerPed(1);
        CPlayerPedData* dst = pvVar1->m_playerData;
        dst->m_nChosenWeapon = src->m_nChosenWeapon;
    }
    return;
}

// 0x4457c0
void ResetStuffUponResurrection() {
    unsigned int idx = gPlayerIndex;
    CPlayerInfo* me = &gPlayerInfos[idx];
    ClearPrints(false);
    Func_4256c0();
    CVector tmp;
    ClearArea(me->GetPos(&tmp), 4000.0f, true);
    CGameLogic_PassTime(0x2d0);
    CPlayerPed* ped = me->m_ped;
    CVector* p = PosOf_445((CPed*)ped);
    float headingDeg = ped->m_fCurrentRotation * 180.0 / 3.1415927410125732;
    CVector pos = *p;
    RestorePlayerStuffDuringResurrection(ped, pos.x, pos.y, pos.z, headingDeg);
    CPlayerPed* ped2 = me->m_ped;
    float h = HeadingInline_445((CPlaceable*)ped2);
    CVector* p2 = PosOf_445((CPed*)ped2);
    SortOutStreamingAndMemory(p2, h);
    gCamera.m_fCamShakeForce = 0.0f;
    gCamera.SetMotionBlur(0, 0, 0, 0, 0);
    CPad::GetPad(0)->StopShaking(0);
    Func_568dc0();
    gCountDownToCarsAtStart = 10;
    gCountDownToPedsAtStart = 10;
    CPad::GetPad(gPlayerIndex)->DisablePlayerControls = 0;
    ped2->RemoveAllWeapons();
    gGameLogicGameState = 0;
    gTimeOfLastEvent = 0;
}

// 0x445920
void UpdateGameLogic() {
    float heading;
    CVector pos, rp;
    Func_572640(0);
    Func_572980();
    CheckRestrictedAreas(0);
    if (gCutsceneProcessing)
        return;
    // sic: a bool local (an inlined helper in the original) keeps `||` layout: skip block first
    bool noPair = !gPlayerInfos[0].m_ped || !gPlayerInfos[1].m_ped;
    if (noPair) {
        UpdateSkip();
    } else {
        CVector* a = PosOfD_445(gPlayerInfos[1].m_ped);
        CVector* b = PosOfD_445(gPlayerInfos[0].m_ped);
        CVector df = Sub_445(*b, *a);
        float d = sqrt(df.x * df.x + df.y * df.y);
        if (d > 100.0) {
            if (gGameLogicGameState != 3) {
                gGameLogicGameState = 3;
                gTimeOfLastEvent = gTimeMs;
            }
        } else if (85.0f < d && gLastTwoPlayerDistance <= 85.0f)
            SetHelpMessage(gText.Get("WRN_2P"), 0, 0, 0);
        else if (gTwoPlayerMaxDistance < d && gPrintFocusHelpCounter < 5) {
            if (gLastTwoPlayerDistance <= gTwoPlayerMaxDistance) {
                if (gTimeMs > gPrintFocusHelpTimer) {
                    SetHelpMessage(gText.Get("WRN1_2P"), 0, 0, 0);
                    gPrintFocusHelpTimer = gTimeMs + 15000;
                    gPrintFocusHelpCounter += 1;
                }
            } else if (gTimeMs > gPrintFocusHelpTimer) {
                SetHelpMessage(gText.Get("WRN2_2P"), 0, 0, 0);
                gPrintFocusHelpTimer = gTimeMs + 60000;
                gPrintFocusHelpCounter += 1;
            }
        }
        if (g_9146a8 != 2 && gPrintFocusHelpTimer > 0)
            gPrintFocusHelpTimer = gTimeMs + 30000;
        gLastTwoPlayerDistance = d;
    }
    for (int i = 0; i < 2; i++) {
        CPlayerInfo* pi = &gPlayerInfos[i];
        CPlayerPed* ped = pi->m_ped;
        if (!ped || pi->m_nPlayerState)
            continue;
        ped->m_intelligence->GetTaskManager()->GetSimplestActiveTask();
        ped = pi->m_ped;
        int st = ped->m_pedState;
        if (st == 0x37 || (st == 0x36 && (ped->m_nFourthPedFlags & 0x20))) {
            ped->ClearAdrenaline();
            pi->KillPlayer();
            gGameLogicGameState = 1;
            gTimeOfLastEvent = gTimeMs;
        }
        ped = pi->m_ped;
        st = ped->m_pedState;
        if (st == 0x3f) {
            ped->ClearAdrenaline();
            pi->ArrestPlayer();
            ((CPed*)pi->m_ped)->Say(0xf, 0x8fc, 1.0f, 1, 1, 1);
            gGameLogicGameState = 2;
            gTimeOfLastEvent = gTimeMs;
            if (i == 1 && !gBigMessage[2][0]) {
                const char* busted = gText.Get("BUSTED");
                PrintBig(busted, 5000, 2);
            }
        }
    }
    CPlayerInfo* pi = &gPlayerInfos[0];
    CVector t1, t2, t3;
    switch (gGameLogicGameState) {
        unsigned el1;
        case 1:
            Func_775fc0_445();
            el1 = gTimeMs - gTimeOfLastEvent;
            if (el1 <= 3000)
                break;
            if (gPrevTimeInMs - gTimeOfLastEvent <= 3000) {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(2.0f, 0);
            }
            if (gCamera.m_bFading)
                break;
            if ((!gPlayerInfos[0].m_ped || !gPlayerInfos[1].m_ped) && gByte) {
                if (pi->m_bFreeHealthCare)
                    pi->m_bFreeHealthCare = 0;
                else
                    TakeMoney_445(100);
            }
            pi->m_nPlayerState = 0;
            gGameLogicGameState = 0;
            RestartPlayer_445(1, t1, pos, rp, heading);
            if (!gFadeInAfterNextDeath)
                gFadeInAfterNextDeath = 1;
            else {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(3.0f, 1);
            }
            break;
        case 2: {
            Func_775fc0_445();
            unsigned el = gTimeMs - gTimeOfLastEvent;
            if (el > 3000 && gPrevTimeInMs - gTimeOfLastEvent <= 3000) {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(2.0f, 0);
            }
            if (!Func_469de0() && !pi->m_nBustedAudioStatus) {
                if (RandomRange(0, 4) == 0) {
                    pi->m_nBustedAudioStatus = 1;
                    pi->m_nLastBustMessageNumber = pi->m_nLastBustMessageNumber % 28 + 1;
                } else
                    pi->m_nBustedAudioStatus = 2;
            }
            if (el < 4000 || gCamera.m_bFading)
                break;
            pi->m_nPlayerState = 0;
            gGameLogicGameState = 0;
            if (!gPlayerInfos[0].m_ped || !gPlayerInfos[1].m_ped) {
                int fine;
                switch (pi->m_PlayerData.m_pWanted->m_WantedLevel) {
                    case 2: fine = 200; break;
                    case 3: fine = 400; break;
                    case 4: fine = 600; break;
                    case 5: fine = 900; break;
                    case 6: fine = 1500; break;
                    default: fine = 100; break;
                }
                if (gPenaltyForArrestApplies) {
                    if (pi->m_bGetOutOfJailFree)
                        pi->m_bGetOutOfJailFree = 0;
                    else
                        TakeMoney_445(fine);
                }
            }
            RestartPlayer_445(2, t2, pos, rp, heading);
            if (!gFadeInAfterNextArrest)
                gFadeInAfterNextArrest = 1;
            else {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(3.0f, 1);
            }
            break;
        }
        case 3:
        case 4:
            if (gTimeMs - gTimeOfLastEvent <= 3000)
                break;
            if (gPrevTimeInMs - gTimeOfLastEvent <= 3000) {
                gCamera.RestoreWithJumpCut(0, 0, 0);
                gCamera.Fade(2.0f, 0);
            }
            if (gCamera.m_bFading)
                break;
            pi->m_nPlayerState = 0;
            gGameLogicGameState = 0;
            RestartPlayer_445(3, t3, pos, rp, heading);
            gCamera.RestoreWithJumpCut(0, 0, 0);
            gCamera.Fade(3.0f, 1);
            break;
    }
    if (gLimitPlayerDistance && gPlayerInfos[0].m_ped && gPlayerInfos[1].m_ped) {
        float d = sqrt((PosOf_445((CPed*)gPlayerInfos[0].m_ped)->y - PosOfD_445(gPlayerInfos[1].m_ped)->y) * (PosOf_445((CPed*)gPlayerInfos[0].m_ped)->y - PosOfD_445(gPlayerInfos[1].m_ped)->y) +
                              (PosOf_445((CPed*)gPlayerInfos[0].m_ped)->x - PosOfD_445(gPlayerInfos[1].m_ped)->x) * (PosOf_445((CPed*)gPlayerInfos[0].m_ped)->x - PosOfD_445(gPlayerInfos[1].m_ped)->x));
        if (d > gTwoPlayerMaxDistance) {
            CVector* p = PosOf_445((CPed*)gPlayerInfos[0].m_ped);
            CVector* q = PosOfD_445(gPlayerInfos[1].m_ped);
            CVector dir = Sub_445(*q, *p);
            dir.Normalise();
            Func_443ef0(0, dir.x, dir.y, dir.z);
            dir = Neg_445(dir);
            Func_443ef0(1, dir.x, dir.y, dir.z);
        }
    }
}
