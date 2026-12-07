#pragma once
// Declarations of unit_43c620.cpp's functions that other units call.
struct CVector;
class CPed;

void PathPositionAndSpeed(const CVector* a, const CVector* b, const CVector* da, const CVector* db, float t, int time,
                          CVector* pos, CVector* speed); // 0x43f0b0
bool IsConversationAtNode(char* nodeName, CPed* ped); // 0x43d630 (upper-cases nodeName in place)

// the cheat functions of the table 0x9142d8 (unit_439140.cpp): each spawns one vehicle model with 0x43c620
void SpawnVehicleCheat_43ca20(); // 0x43ca20
void SpawnVehicleCheat_43ca30(); // 0x43ca30
void SpawnVehicleCheat_43ca40(); // 0x43ca40
void SpawnVehicleCheat_43ca50(); // 0x43ca50
void SpawnVehicleCheat_43ca60(); // 0x43ca60
void SpawnVehicleCheat_43ca70(); // 0x43ca70
void SpawnVehicleCheat_43ca80(); // 0x43ca80
void SpawnVehicleCheat_43ca90(); // 0x43ca90
void SpawnVehicleCheat_43caa0(); // 0x43caa0
void SpawnVehicleCheat_43cab0(); // 0x43cab0
void SpawnVehicleCheat_43cac0(); // 0x43cac0
void SpawnVehicleCheat_43cad0(); // 0x43cad0
void SpawnVehicleCheat_43cae0(); // 0x43cae0
void SpawnTankerAndTrailerCheat_43caf0(); // 0x43caf0
void SpawnVehicleCheat_43cbf0(); // 0x43cbf0
void SpawnVehicleCheat_43cc00(); // 0x43cc00
void SpawnVehicleCheat_43cc10(); // 0x43cc10
