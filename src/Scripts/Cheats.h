#pragma once
// Vehicle spawn cheats (src/Scripts/Cheats.cpp): each one spawns one model with SpawnVehicleCheat_43c620 (0x43c620).
void TankCheat(); // 0x43ca20
void StockCarCheat(); // 0x43ca30
void StockCar2Cheat(); // 0x43ca40
void StockCar3Cheat(); // 0x43ca50
void StockCar4Cheat(); // 0x43ca60
void HearseCheat(); // 0x43ca70
void LovefistCheat(); // 0x43ca80
void TrashmasterCheat(); // 0x43ca90
void GolfcartCheat(); // 0x43caa0
void FlyboyCheat(); // 0x43cab0
void VortexCheat(); // 0x43cac0
void ApacheCheat(); // 0x43cad0
void QuadCheat(); // 0x43cae0
void TankerCheat(); // 0x43caf0
void DozerCheat(); // 0x43cbf0
void StuntPlaneCheat(); // 0x43cc00
void MonsterTruckCheat(); // 0x43cc10

// declared for the units that call them (tools/declhome.py --move)
extern char gCheated;                 // 0x9e0cb4
void BeachPartyCheat();
void CountrysideInvasionCheat();
void DoCheats();                                // 0x43bf50
void EverybodyAttacksPlayerCheat();             // 0x43c1f0
void FunhouseCheat();
void MoreBulkCall_43b160();                     // 0x43b160
void NinjaCheat();
void ResetCheats();             // 0x43a850
void ToggleCheat(int a);        // 0x43a770
void VillagePeopleCheat();
extern unsigned gCheatHashes_914448[0x5c];
extern char gCheatString[30];
extern void (*gCheatFunctions[0x5c])(); // 0x9142d8
