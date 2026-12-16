#pragma once
// Declarations of PedPopulation.cpp's free functions that other units call.
class CPed;
struct CVector;

bool Func_62eac0(int model, const char* name);                  // 0x62eac0
CPed* AddPed(int type, int model, CVector* pos, bool tasks);    // 0x6301e0

// Defined in PedPopulation.cpp
class CEntity;
class CVehicle;
bool IsModelInGroupOfType(int model, int type); // 0x62dbf0
void RemovePedFromWorld(CEntity* ped); // 0x62e8f0
void PedStatsInit(CPed* ped, char remove); // 0x62ef40
CPed* AddPedInCar(CVehicle* vehicle, bool driver, int pedType, int seat, bool cops, bool mission); // 0x631570 (creates a driver)
extern int g_c9d010_604; // 0xc9d010 (peds with flag 0x470 bit 16)
extern char gZoneGangStrengthSum; // 0xc98fcc
