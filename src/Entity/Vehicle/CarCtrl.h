#pragma once
// Declarations of CarCtrl.cpp's free functions that other units call.
class CVehicle;

CVehicle* SlowVehicleAtPathNode(CVehicle* veh); // 0x425790 the vehicle back to path-node driving (status bits 24, temp action cleared, timers from now)

class CEntity;
float FindGhostRoadHeight(CEntity* e); // 0x423730 a height for status-12 vehicles (cdecl)

// Defined in CarCtrl.cpp
bool MapCouldMoveInThisArea(float x, float y); // 0x4258f0
extern int gCarCounts[7]; // 0x9e0bd4
void UpdateCarCount(CVehicle* vehicle, char remove); // 0x4257d0

// CCarCtrl statics (defined in CarCtrl.cpp)
extern float gCarDensityMultiplier;           // 0x9141a4 CCarCtrl::CarDensityMultiplier
extern int gMaxNumberOfCarsInUse;             // 0x9141a8 CCarCtrl::MaxNumberOfCarsInUse
extern float gTimeNextMadDriverChaseCreated;  // 0x9e0bfc CCarCtrl::TimeNextMadDriverChaseCreated, a countdown in seconds
extern char gCarIsBeingCreated;               // 0x9e0c02 CCarCtrl::bCarIsBeingCreated
CVehicle* CreateVehicleForModel(int model, int createdBy);                                     // 0x422640
void SetUpCarOccupants(CVehicle* vehicle, int pedType, int minPassengers, int mustBeMale, int criminal, int maxPassengers); // 0x422980 CCarCtrl::SetUpDriverAndPassengersForVehicle
int ChoosePoliceCarModel(int noFifth);                                                         // 0x422b70 CCarCtrl::ChoosePoliceCarModel
float GetFactor(char v);                                                                       // 0x425920
int ChooseCarModelToLoad(int* type);                                                           // 0x4266d0 CCarCtrl::ChooseCarModelToLoad

// Used by PathSteering.cpp
class CBmx;
class CPtrListDouble;
class CPtrNode;
extern char gCountDownToCarsAtStart;                                                           // 0x9e0c00 CCarCtrl::CountDownToCarsAtStart: frames until the initial burst of cars
float FindSpeedMultiplier(float angle, float start, float end, float minimum);                 // 0x4238e0 CCarCtrl::FindSpeedMultiplier
float FindPercDependingOnDistToLink(CBmx* v, unsigned short link);                             // 0x423a40
void FindIntersection2Lines(float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2, float dy2, float* ox, float* oy); // 0x423b60
void ClipTargetOrientationToLink(CBmx* v, unsigned short link, char dir, float* angle, float x, float y); // 0x423bf0
bool CheckRouteNodesLoaded(CVehicle* vehicle);                                                 // 0x4239c0
void SlowCarDownForPeds(CPtrListDouble* list, CVehicle* vehicle, float x1, float y1, float x2, float y2, float* speed, float cruise); // 0x426e70
void SlowCarDownForCarsSectorList(CPtrNode** list, CEntity* v, float x1, float y1, float x2, float y2, float* speed, float cruise); // 0x434630
float FindMaxSteerAngle(CVehicle* v);                                                          // 0x429a70
unsigned short DealWithBend_Racing(CBmx* veh, unsigned short link1, unsigned short link2, unsigned short link3,
                                   unsigned short link4, char dir1, char dir2, char dir3, char dir4,
                                   float speed, float* outAngle, float* outSpeedFactor, float* outTurnAngle,
                                   float* outDist, float* outCorner); // 0x429af0
bool PickNextNodeToChaseCar(CVehicle* v, float tx, float ty, float tz, CEntity* target);       // 0x4288a0 (route to a target; the entity argument is unused)
bool PickNextNodeToFollowPath(CVehicle* vehicle);                                              // 0x429140
void GenerateOneRandomCar();                                                                   // 0x431fb0
char ShouldCarStopForBridge(CVehicle* v);                                                      // 0x4a38e0 CTrafficLights::ShouldCarStopForBridge
char ShouldCarStopForLight(CVehicle* v, char force);                                           // 0x4a3b60 CTrafficLights::ShouldCarStopForLight
void StopPlaybackRecordedCarInSlot(int slot);                                                  // 0x45dd00 (a playback slot's vehicle released)
bool DontCreateCivilians();                                                                    // 0x446840 CGangWars::DontCreateCivilians
bool IsPlayerInSpecialArea();                                                                  // 0x4449a0
void TrainGeneration();                                                                        // 0x707c20
void PlaneGeneration();                                                                        // 0x702200
int ChooseCarModelFromGroup(int group);                                                        // 0x422ae0

// Used by CarRoadLinks.cpp
struct CVector;
struct CNodeAddress;
extern char gAllowEmergencyServicesToBeCreated;                                                // 0x9141ac CCarCtrl::bAllowEmergencyServicesToBeCreated
extern unsigned gLastTimeAmbulanceCreated;                                                     // 0x9e0bf0 CCarCtrl::LastTimeAmbulanceCreated
extern unsigned gLastTimeFireTruckCreated;                                                     // 0x9e0bf4 CCarCtrl::LastTimeFireTruckCreated
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60 CCarCtrl::GenerateCarCreationCoors2
void RemoveDistantCar(CVehicle* v);                                                            // 0x426990
void InitRandomOrder(int n);                                                                   // 0x422900 CCarCtrl::InitSequence
int GetRandomOrderItem(int i);                                                                 // 0x422930 CCarCtrl::FindSequenceElement
char FindPathDirection(unsigned a, unsigned b, unsigned c, bool* sharp);                       // 0x423410 CCarCtrl::FindPathDirection
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00

// declared for the units that call them (tools/declhome.py --move)
class CHeli;
class CPhysical;
class CPlane;
extern float gGameAccelerationConst_Cheats; // 0x9141bc
extern char g_9e0c01; // 0x9e0c01
void Func_4224e0(); // 0x4224e0
void Func_423fc0(CPhysical* p1, unsigned* out0, float* out1, float* out2, char* out3); // 0x423fc0
void Func_424f10(CVehicle* param_1); // 0x424f10
void Func_4255a0(CVehicle* veh);                                                       // 0x4255a0
void Func_4256c0();                                                                                   // 0x4256c0
void InitCarCtrl();                        // 0x4225b0
char IsKeptCar(CVehicle* v);                // 0x425660
void RemoveKeptCar(CEntity* v); // 0x425690
void SetPlaneHeadingToDestination(CVehicle* param_1); // 0x424ea0
bool TestForThisAngle(float heading, const CVector* originX, const CVector* axisX,
                                        const CVector* originY, const CVector* axisY, const CVector* obstacleOriginX, const CVector* obstacleAxisX,
                                        const CVector* obstacleOriginY, const CVector* obstacleAxisY, float vx, float vy, float speed,
                                        bool obstacleWider);
void UpdateVehicleRoadCollision_423650(CVehicle* vehicle); // 0x423650
void Update_4256d0();                           // 0x4256d0

// declared for the units that call them (tools/declhome.py --move)
void Func_424fb0(CPlane* p0); // 0x424fb0
void Func_425020(CHeli* p0); // 0x425020
