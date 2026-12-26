#pragma once
// The free functions of CarEnterExit.cpp (0x6749a5-0x6793c0), one prototype per address.
#include "Vector.h"
#include "tasks/TaskSimpleClasses.h"
class CEntity;
class CPed;
class CVehicle;
class CTask;
class CLineUp;

char Func_674cd0(int a0);                                                       // 0x674cd0
float Func_674ca0(int group, int anim);                                         // 0x674ca0
unsigned char Func_674eb0(CVehicle* veh, char a, char b);                       // 0x674eb0
bool CarHasDoorToClose(CVehicle* veh, int door);                                      // 0x675530
bool IsCarQuickJackPossible(CVehicle* veh, int door, CPed* ped);                           // 0x675620
CPed* GetLeftDoorOccupant(CVehicle* veh, int door);                                     // 0x675750
int ComputeTargetDoorToExit(CVehicle* veh, CPed* ped);                                     // 0x675820
int ComputeTargetDoorToEnterAsPassenger(CVehicle* veh, int i);                                          // 0x6758b0
int ComputePassengerIndexFromCarDoor(CVehicle* veh, int door);                                       // 0x675900
void Func_675d50(CEntity* a, CEntity* b);                                       // 0x675d50
void InitInteriorAnimOffsets();                                                 // 0x675fc0
void Func_6767e0(CPed* ped, CVehicle* veh, int type, bool b);                   // 0x6767e0
bool PutPedIntoVehicle(CPed* ped, CVehicle* veh, int door, bool driver);              // 0x676970
bool Func_677030(CVehicle* veh);                                                // 0x677030
bool GetNearestCarDoor(CPed* ped, CVehicle* vehicle, CVector* outPos, int* outDoor);  // 0x678d90

class CCarEnterExit {
public:
    static const float ms_fMaxSpeed_CanDragPedOut;       // 0x8ba1cc
    static const float ms_fMaxSpeed_PlayerCanDragPedOut; // 0x8ba1d0
    static int ComputeDoorFlag(CVehicle* veh, int door, bool b); // 0x674d30 the anim flags of a door
    static unsigned int ComputeOppositeDoorFlag(CVehicle* param_1, unsigned int param_2, char param_3); // 0x674df0
    static __declspec(noinline) CVector* GetPositionToOpenCarDoor(CVector* result, CVehicle* vehicle, int door); // 0x674f20 the door's world position (returns result)
    static bool IsCarDoorInUse(CVehicle* veh, int doorA, int doorB); // 0x6753b0 either door marked in use
    static bool IsCarDoorReady(CVehicle* veh, int door); // 0x6754b0
    static bool CarHasDoorToOpen(CVehicle* veh, int door); // 0x6754f0 the door is free
    static char CarHasOpenableDoor(CVehicle* p0, int a1, CPed* a2); // 0x675570
    static bool CarHasPartiallyOpenDoor(CVehicle* veh, int door); // 0x675590
    static bool IsVehicleHealthy(CEntity* veh); // 0x6755e0
    static int IsPedHealthy(CPed* ped); // 0x675600
    static bool IsCarSlowJackRequired(CVehicle* veh, int door, CPed* unused); // 0x675680 (the ped: not read)
    static CPed* ComputeSlowJackedPed(CVehicle* veh, int door); // 0x675780 the ped in the door's seat
    static bool IsPlayerToQuitCarEnter(CPed* ped, CVehicle* vehicle, unsigned startTime, CTask* sub); // 0x675960
    static void MakeUndraggedPassengerPedsLeaveCar(CVehicle* veh, CPed* ped, CPed* entering); // 0x675c90
    static void RemoveCarSitAnim(CPed* ped); // 0x675dc0
    static void RemoveGetInAnims(CPed* ped); // 0x675e30
    static void AddInCarAnim(CVehicle* veh, CPed* ped, bool inside); // 0x675e70
    static bool IsRoomForPedToLeaveCar(CVehicle* veh, int door, CVector* offset); // 0x676ba0
    static unsigned char GetNearestCarPassengerDoor(CPed* ped, CVehicle* veh, float* pos, unsigned int* door, char a, char b, char c); // 0x6771e0
    static bool IsVehicleStealable(CVehicle* veh, CPed* ped); // 0x6776b0 the ped can use this car (CarEnterExit.cpp)
    static bool IsPathToDoorBlockedByVehicleCollisionModel(CPed* ped, CEntity* entity, CVector* point); // 0x6777f0
};

// declared for the units that call them (tools/declhome.py --move)
extern float g_947f40; // 0x947f40
extern float gAnimOffsets_ca6430[4][3];         // 0xca6430
