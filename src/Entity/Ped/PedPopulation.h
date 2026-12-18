#pragma once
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
bool Func_469de0(); // 0x469de0 (ScriptManager.cpp)
class CTask;
CTask* GetWanderTaskByPedType(CPed* ped); // 0x69ece0 (TaskComplexWander.cpp)
class CEntity;
bool IsPositionClearForPed(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects); // 0x624980 (PedIntelligenceProcess.cpp)
struct C2dEffectAttractor;
void Func_607180(C2dEffectAttractor* fx, CEntity* e, CPed* ped, float f); // 0x607180 registers the ped at the attractor (PedAttractor.cpp)
extern float gPopCycleNumGangsCars; // 0xc98fa8
