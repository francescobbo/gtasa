#pragma once

// Defined in SimpleBikeAI.cpp
// The functions of the original's CCarAI (names from the Android source) and the simple bike AI.
struct CVector;
class CEntity;
class CPhysical;
class CVehicle;
class CAutomobile;
long double FindSwitchDistanceClose(CVehicle* vehicle);                // 0x41ce10 (no caller)
long double FindSwitchDistanceFar(CVehicle* vehicle);                  // 0x41ce30
void BackToCruisingIfNoWantedLevel(CVehicle* vehicle);                 // 0x41ce70
void CarHasReasonToStop(CVehicle* vehicle);                            // 0x41cf00
void AddPoliceCarOccupants(CVehicle* vehicle, bool alwaysCreatePassenger); // 0x41cf20
void AddAmbulanceOccupants(CAutomobile* vehicle);                      // 0x41d350
void AddFiretruckOccupants(CAutomobile* vehicle);                      // 0x41d4b0
void TellOccupantsToLeaveCar(CVehicle* vehicle);                       // 0x41d610
void TellCarToRamOtherCar(CVehicle* ourVehicle, CVehicle* targetVehicle);   // 0x41d740
void TellCarToBlockOtherCar(CVehicle* ourVehicle, CVehicle* targetVehicle); // 0x41d7a0
void TellCarToFollowOtherCar(CVehicle* ourVehicle, CVehicle* targetVehicle, float followDistance); // 0x41d800
unsigned char FindPoliceCarMissionForWantedLevel();                    // 0x41d880
unsigned char FindPoliceBikeMissionForWantedLevel();                   // 0x41d8f0
unsigned char FindPoliceBoatMissionForWantedLevel();                   // 0x41d900
int FindPoliceCarSpeedForWantedLevel(CVehicle* vehicle);               // 0x41d940
void MellowOutChaseSpeedBoat(CVehicle* vehicle);                       // 0x41da40
char EntitiesGoHeadOn(CPhysical* entity1, CVehicle* entity2);          // 0x41dc50
float GetCarToGoToCoors(CEntity* vehicle, CVector* targetCoors, int drivingStyle, int setCruiseSpeed);             // 0x41dd60
float GetCarToGoToCoorsStraightLine(CEntity* vehicle, CVector* targetCoors, int drivingStyle, int setCruiseSpeed); // 0x41df00
float GetCarToGoToCoorsAccurate(CEntity* vehicle, CVector* targetCoors, int drivingStyle, int setCruiseSpeed);     // 0x41e040
float GetCarToGoToCoorsRacing(CEntity* vehicle, CVector* targetCoors, int drivingStyle, int setCruiseSpeed);       // 0x41e180
float GetCarToParkAtCoors(CVehicle* v, CVector* p); // 0x41e2d0 (Collision/ColStore.cpp)
void MellowOutChaseSpeed(CVehicle* vehicle);                           // 0x41e360
void UpdateSimpleBikeAI(CVehicle* v); // 0x41ea40
void MakeWayForCarWithSiren(CVehicle* v); // 0x41e650
