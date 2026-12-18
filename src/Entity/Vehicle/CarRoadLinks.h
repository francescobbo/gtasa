#pragma once

// Defined in CarRoadLinks.cpp
class CVehicle;
void ScanForPedDanger(CVehicle* v); // 0x42ecb0
void ReconsiderRoute(CVehicle* v); // 0x431b80
class CEntity;
class CPtrNode;
struct CVector;
void SlowCarDownForObjectsSectorList(CPtrNode** list, CEntity* v, float x1, float y1, float x2, float y2, float* speed, float cruise); // 0x42f300
void WeaveThroughCarsSectorList(CPtrNode** list, CVehicle* vehicle, CEntity* ignore,
                                float x1, float y1, float x2, float y2, float* left, float* right); // 0x42f4b0
void WeaveThroughPedsSectorList(CPtrNode** list, CVehicle* vehicle, CEntity* ignore,
                                float x1, float y1, float x2, float y2, float* left, float* right); // 0x42f610
void WeaveThroughObjectsSectorList(CPtrNode** list, CVehicle* vehicle,
                                   float x1, float y1, float x2, float y2, float* left, float* right); // 0x42f780
void PickNextNodeRandomly(CVehicle* vehicle); // 0x42fcf0 CCarCtrl::PickNextNodeRandomly
void JoinCarWithRoadSystem(CVehicle* vehicle); // 0x4314d0
char JoinCarWithRoadSystemGotoCoors(CEntity* vehicle, CVector* destination, int useClosestLane, bool isBoat); // 0x4317b0
void DragCarToPoint(CVehicle* v, CVector* pos); // 0x430be0
void GenerateEmergencyServicesCar(); // 0x431910

// Defined in CarRoadLinks.cpp (names from the Android CCarCtrl; addresses on the definitions)
class CHeli;
class CAutomobile;
void FindLinksToGoWithTheseNodes(CVehicle* vehicle);                                           // 0x42d290
CAutomobile* GenerateOneEmergencyServicesCar(int modelIndex, CVector target);                  // 0x42d630
void FindNodesThisCarIsNearestTo(CVehicle* vehicle, unsigned* from, unsigned* to);             // 0x42dbc0
bool IsAnyoneParking();                                                                        // 0x42e090
int CreatePoliceChase(CVehicle* leader, int carRating, unsigned nodeAddress);                  // 0x42e0f0
char CreateConvoy(CVehicle* leader, int carRating);                                            // 0x42e580
bool IsPoliceVehicleInPursuit(int maxDist);                                                    // 0x42ea20
void RemoveDistantCars();                                                                      // 0x42eb80
void SlowCarDownForOtherCar(CEntity* other, CEntity* vehicle, float* speed, float cruise);     // 0x42ef00
bool IsThisAnAppropriateNode(CVehicle* vehicle, unsigned veryOldNode, unsigned oldNode, unsigned candidateNode,
                             char goingAgainstTraffic, char goingDownOneWayStreet);            // 0x42f900
void GetAIPlaneToDoDogFightAgainstPlayer(CVehicle* vehicle);                                   // 0x431280
void GetAIHeliToAttackPlayer(CHeli* heli);                                                     // 0x4312e0
bool ScriptGenerateOneEmergencyServicesCar(int modelIndex, CVector pos);                       // 0x431b00
