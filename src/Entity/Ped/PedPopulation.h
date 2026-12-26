#pragma once
#include "TheScripts.h"
// Declarations of PedPopulation.cpp's free functions that other units call.
class CPed;
struct CVector;

bool PedMICanBeCreatedAtThisAttractor(int model, const char* name);                  // 0x62eac0
CPed* AddPed(int type, int model, CVector* pos, bool tasks);    // 0x6301e0

// Defined in PedPopulation.cpp
class CEntity;
class CVehicle;
bool IsModelInGroupOfType(int model, int type); // 0x62dbf0
void RemovePedFromWorld(CEntity* ped); // 0x62e8f0
void PedStatsInit(CPed* ped, char remove); // 0x62ef40
CPed* AddPedInCar(CVehicle* vehicle, bool driver, int pedType, int seat, bool cops, bool mission); // 0x631570 (creates a driver)
extern int gNumMiamiViceCops; // 0xc9d010 (peds with flag 0x470 bit 16)
extern char gZoneGangStrengthSum; // 0xc98fcc
void RemoveAllRandomPeds(); // 0x62fd70
int ChoosePolicePedOccupation(); // 0x62e920 a cop model (always 0)
int ChooseGangOccupation(short type); // 0x62ef20 a model for the ped type
bool ArePedStatsCompatible(int pedStat1, int pedStat2); // 0x62e930
bool PedIsAcceptableInCurrentZone(int model); // 0x62e100

// Declared here until their units have a header of their own:
extern int gAllRandomPedsThisType; // 0x945cb4 (PlacedSlotParams.cpp)
void LoadPedGroups(); // 0x5da5e0 (GameStartup.cpp)
void LoadCarGroups(); // 0x5da7b0 (GameStartup.cpp)
int GangWarFightingGoingOn(); // 0x446950 (GangWars.cpp)
class CTask;
CTask* GetWanderTaskByPedType(CPed* ped); // 0x69ece0 (TaskComplexWander.cpp)
class CEntity;
bool IsPositionClearForPed(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects); // 0x624980 (PedIntelligenceProcess.cpp)
struct C2dEffectAttractor;
void Func_607180(C2dEffectAttractor* fx, CEntity* e, CPed* ped, float f); // 0x607180 registers the ped at the attractor (PedAttractor.cpp)
extern float gPopCycleNumGangsCars; // 0xc98fa8

// declared for the units that call them (tools/declhome.py --move)
extern float g_93f8ac; // 0x93f8ac
extern float gPedDensityMultiplier;                      // 0x945cb0
extern int gMaxNumberOfPedsInUse;       // 0x945cb8
extern int gNumberOfPedsInUseInterior;                 // 0x945cbc
extern int gTranslationArray[54];                   // 0x945cc0
extern float gPopCycleNumCopsCars;                          // 0xc98fa4
extern float gPopCycleNumDealersCars; // 0xc98fac
extern int gPopCycleCurrentZoneType;  // 0xc98fdc
extern int gPopCycleCurrentTimeIndex;                                  // 0xc98fe4
extern unsigned char gPopCyclePercCops[12][2][20];       // 0xc9b388
extern unsigned char gPopCyclePercGang[12][2][20];       // 0xc9b568
extern unsigned char gPopCyclePercDealers[12][2][20];       // 0xc9b748
extern unsigned char gPopCycle[12][2][20];       // 0xc9b928
extern unsigned char gPopCyc[12][2][20];              // 0xc9bb08
extern float gPopCycleNumDealersPeds; // 0xc9bce8
extern char gCountDownToPedsAtStart;                                                                                 // 0xc9bd1f
extern char gDontCreateRandomCops;                       // 0xc9d00c
extern char gPlayerNearBigRoad;                                                        // 0xc9d00d (the player is near a big road)
extern int gCurrentWorldZone;                             // 0xc9d014
void AddToAppropriateCars(int id); // 0x62f1e0
int ChooseCarGroup(); // 0x62ddf0
int ChooseCivilianModel(char a0, char a1, int a2, int a3, int a4, char a5, char a6, char a7, char* name); // 0x630b50
int ChoosePedModel(); // 0x62d9c0
void ConvertAllObjectsToDummyObjects();                    // 0x634370
void ConvertToDummyObject(CEntity* obj);                  // 0x632470 the object turned back into its dummy
void CreatePopulationAround();                                           // 0x633fc0
void CreateWaitingCoppers(CVector pos, float param_4);           // 0x630f60 (the vector is copied as three dwords)
void DeadCode_62d150();                          // 0x62d150
float FindCarMultiplierMotorway();  // 0x62f560
void InitPopulation();                     // 0x62e7d0
bool IsPedAppropriateForCurrentZone(int model); // 0x62db30
float PedCreationDistMultiplier();                                                                                          // 0x62f090
int PickGangCar(int);             // 0x632290
int PickGangToCreateMembersOf();                // 0x62d160
int PickRiotRoadBlockCar();                                      // 0x6322b0
void PlayerKilledADealer();                                                  // 0x62de70
void PopulateInterior(int count, CVector pos);               // 0x6343d0 (the vector is copied as three dwords: the original takes a CVector by value)
void ReleaseVehiclePedModels(int id); // 0x62f3d0
void UpdatePopCycle();                             // 0x62e5a0
void UpdatePopulation(char generate);                // 0x6345c0

// declared for the units that call them (tools/declhome.py --move)
bool IsSunbather(int model); // 0x62f140 the model swims (Entity/Ped/PedPopulation.cpp)
