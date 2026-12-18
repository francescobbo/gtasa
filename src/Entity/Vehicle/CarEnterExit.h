#pragma once
// The free functions of CarEnterExit.cpp (units.txt 0x6749a5-0x6793c0), one prototype per address.
#include "Vector.h"
class CEntity;
class CPed;
class CVehicle;
class CTask;
class CLineUp;

char Func_674cd0(int a0);                                                       // 0x674cd0
int Func_674d30(CVehicle* veh, int door, bool b);                               // 0x674d30 the anim flags of a door
float Func_674ca0(int group, int anim);                                         // 0x674ca0
unsigned int Func_674df0(CVehicle* veh, unsigned int door, char b);             // 0x674df0
unsigned char Func_674eb0(CVehicle* veh, char a, char b);                       // 0x674eb0
CVector* Func_674f20(CVector* result, CVehicle* vehicle, int door);            // 0x674f20 the door's world position (returns result)
bool Func_6753b0(CVehicle* veh, int doorA, int doorB);                          // 0x6753b0 either door marked in use
bool Func_6754b0(CVehicle* veh, int door);                                      // 0x6754b0
bool Func_6754f0(CVehicle* veh, int door);                                      // 0x6754f0
bool CarHasDoorToClose(CVehicle* veh, int door);                                      // 0x675530
char Func_675570(CVehicle* veh, int door, CPed* ped);                           // 0x675570
bool Func_675590(CVehicle* veh, int door);                                      // 0x675590
bool Func_6755e0(CEntity* veh);                                                 // 0x6755e0
int Func_675600(CPed* ped);                                                     // 0x675600
bool IsCarQuickJackPossible(CVehicle* veh, int door, CPed* ped);                           // 0x675620
bool Func_675680(CVehicle* veh, int door, CPed* unused);                        // 0x675680 (the ped: not read)
CPed* GetLeftDoorOccupant(CVehicle* veh, int door);                                     // 0x675750
CPed* Func_675780(CVehicle* veh, int door);                                     // 0x675780
void Func_66bd80(CVehicle* veh, int door, char* a, char* b);                    // 0x66bd80
int ComputeTargetDoorToExit(CVehicle* veh, CPed* ped);                                     // 0x675820
int ComputeTargetDoorToEnterAsPassenger(CVehicle* veh, int i);                                          // 0x6758b0
int ComputePassengerIndexFromCarDoor(CVehicle* veh, int door);                                       // 0x675900
bool Func_675960(CPed* ped, CVehicle* vehicle, unsigned startTime, CTask* sub); // 0x675960
void Func_675c90(CVehicle* veh, CPed* ped, CPed* entering);                     // 0x675c90
void Func_675d50(CEntity* a, CEntity* b);                                       // 0x675d50
void Func_675dc0(CPed* ped);                                                    // 0x675dc0
void Func_675e30(CPed* ped);                                                    // 0x675e30
void Func_675e70(CVehicle* veh, CPed* ped, bool inside);                        // 0x675e70
void InitInteriorAnimOffsets();                                                 // 0x675fc0
void Func_6767e0(CPed* ped, CVehicle* veh, int type, bool b);                   // 0x6767e0
bool PutPedIntoVehicle(CPed* ped, CVehicle* veh, int door, bool driver);              // 0x676970
bool Func_676ba0(CVehicle* veh, int door, CVector* offset);                     // 0x676ba0
bool Func_677030(CVehicle* veh);                                                // 0x677030
unsigned char Func_6771e0(CPed* ped, CVehicle* veh, float* pos, unsigned int* door, char a, char b, char c); // 0x6771e0
bool Func_6776b0(CVehicle* veh, CPed* ped);                                     // 0x6776b0
bool Func_6777f0(CPed* ped, CEntity* entity, CVector* point);                   // 0x6777f0
bool GetNearestCarDoor(CPed* ped, CVehicle* vehicle, CVector* outPos, int* outDoor);  // 0x678d90
