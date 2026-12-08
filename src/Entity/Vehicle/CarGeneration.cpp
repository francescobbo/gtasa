// Boundary: unproven: objmap low confidence (0x427520-0x439140 object); random car generation (GenerateOneRandomCar), CreateCar, RemoveCarsIfThePoolGetsFull, steering scan (theme name).

#include "Common.h"
#include "WeaponProjectiles.h"
#include "ZoneInfo.h"
#include "NodeAddress.h"
#include "Maths.h"
#include "Automobile.h"
#include "tasks/TaskComplexClasses.h"
#include "SteeringFootprint.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "Heli.h"
#include "DraftArg.h"
#include "PathNode.h"
#include "PathFind.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "CarCounts.h"
#include "MissionCleanup.h"
#include "IdList.h"
#include "Bike.h"
#include "Boat.h"
#include "Train.h"
#include "Bmx.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Matrix.h"
#include "Pool.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColSphere.h"
#include "ColPoint.h"
#include "StoredCollPoly.h"
#include "VehicleModelInfo.h"
#include "Vector.h"
#include "Vector2D.h"
#include "Entity.h"
#include "Camera.h"
#include "StuckCarCheck.h"
#include "PedIntelligence.h"
#include "Physical.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "AccidentManager.h"
#include "FireMgr.h"
#include <math.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include "Timer.h"
#include "Sector.h"
#include "PtrNode.h"
#include "Zone.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "ControllerCameraDrafts.h"
#include "KeptCars.h"
#include "Wanted.h"
#include "VehicleRecording.h"
#include "Cheats.h"
#include "Conversations.h"
#include "World.h"
#include "Task.h"
// definitions of globals that the original unit defined in its preamble
int gLastCopCar_9e0bf8; // 0x9e0bf8
struct CZone* gPlayerZone; // 0xc98fd4


// defined in src/Entity/Vehicle/CarCtrl.cpp (0x422c80); declared here
// copied from the original unit: file-local helpers used by the functions of this file
// prototypes of the file-local helpers below
// prototypes of the file-local helpers below
static CCarPathLink* CarLink_431(unsigned short l);
static void Delete_431(CVehicle* v);
static CPathNode* NodeOf_431(const CAutoPilotNodeAddress& a);
static CVector* PosOf_431(CPlaceable* e);
static float VehHeight_431(CVehicle* v);
static void SetPosnInline_434(CBoat* v, float x, float y, float z);

static CCarPathLink* CarLink_431(unsigned short l);
static void Delete_431(CVehicle* v);
static CPathNode* NodeOf_431(const CAutoPilotNodeAddress& a);
static CVector* PosOf_431(CPlaceable* e);
static float VehHeight_431(CVehicle* v);
static void SetPosnInline_434(CBoat* v, float x, float y, float z);

static CCarPathLink* CarLink_431(unsigned short l) { return gPaths.m_pNaviNodes[l >> 10] + (l & 0x3ff); }
static void Delete_431(CVehicle* v) { delete v; }
static CPathNode* NodeOf_431(const CAutoPilotNodeAddress& a) { return gPaths.m_pPathNodes[a.m_wAreaId] + a.m_wNodeId; }
static CVector* PosOf_431(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static float VehHeight_431(CVehicle* v) { return v->GetHeightAboveRoad(); }

bool SteeringFootprintsIntersect_422c80(float heading, const CVector* originX, const CVector* axisX,
                                        const CVector* originY, const CVector* axisY, const CVector* obstacleOriginX, const CVector* obstacleAxisX,
                                        const CVector* obstacleOriginY, const CVector* obstacleAxisY, float vx, float vy, float speed,
                                        bool obstacleWider);

// resolved from the original unit (declarations of names used by this file)
CVector* FindPlayerCoors_560f20(int player); // 0x560f20
extern unsigned char gPlayerIndex;          // 0xc100bc
bool Func_465b80(CVehicle* param_1, int param_2, int param_3); // 0x465b80
// every vehicle: distant ones removed; those with flag 0x10 of +0x42a within 54.5 m (2D) of the player get
// resolved from the original unit (declarations of names used by this file)
float DistAlongLine2D(float px, float py, float dx, float dy, float x, float y); // 0x4114d0
void Draft_427bc0(CEntity* obj, CEntity* veh, float* speed, float cruise);          // 0x427bc0
void Func_427d40(CEntity* obstacle, CVehicle* vehicle, float* left, float* right);

void Func_42ef00_434(CEntity* other, CEntity* veh, float* speed, float cruise); // 0x42ef00

// 0x465b80 (6 or 7 by 0x70c4c0) and lose the flag
void RemoveDistantCars();

extern float g_9141a4;                   // 0x9141a4
extern int g_9141a8; // 0x9141a8
CVector* FindPlayerCoors_560ce0(CVector* out, int player);     // 0x560ce0
extern char gFlag_9141ac;                                      // 0x9141ac
extern int g_c3099c;                                           // 0xc3099c
extern unsigned g_9e0bf0; // 0x9e0bf0
extern unsigned g_9e0bf4; // 0x9e0bf4
int GangWarFightingGoingOn(); // 0x446950
bool StreamCopModels_40a780(char load);                        // 0x40a780
bool StreamCopModels2_40ac30(char load);                       // 0x40ac30
int Func_407fd0();                                             // 0x407fd0
int Func_408070();                                             // 0x408070
CAutomobile* Draft_42d630(int modelIndex, CVector target); // 0x42d630

void Func_431910();

bool Func_7608a0(); // 0x7608a0
float Func_62f560();                                  // 0x62f560
int GangWarFightingGoingOn(); // 0x446950
int ChoosePoliceCarModel(int noFifth);                // 0x422b70
int ChooseCarModelToLoad_4266d0(int* type);                           // 0x4266d0
bool IsPlayerInSpecialArea();                         // 0x4449a0
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

extern int g_9141a8; // 0x9141a8
CVector* FindPlayerCoors_560ce0(CVector* out, int player);     // 0x560ce0
extern char gFlag_9141ac;                                      // 0x9141ac
extern int g_c3099c;                                           // 0xc3099c
extern unsigned g_9e0bf0; // 0x9e0bf0
extern unsigned g_9e0bf4; // 0x9e0bf4
int GangWarFightingGoingOn(); // 0x446950
bool StreamCopModels_40a780(char load);                        // 0x40a780
bool StreamCopModels2_40ac30(char load);                       // 0x40ac30
int Func_407fd0();                                             // 0x407fd0
int Func_408070();                                             // 0x408070
CAutomobile* Draft_42d630(int modelIndex, CVector target); // 0x42d630

void Func_431910();

float Func_62f560();                                  // 0x62f560
int GangWarFightingGoingOn(); // 0x446950
int ChoosePoliceCarModel(int noFifth);                // 0x422b70
int ChooseCarModelToLoad_4266d0(int* type);                           // 0x4266d0
bool IsPlayerInSpecialArea();                         // 0x4449a0
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

extern float g_c98fa8; // 0xc98fa8
extern float g_c98fac; // 0xc98fac
void GenerateOneRandomCar_431fb0();

extern float g_c98fac; // 0xc98fac
void GenerateOneRandomCar_431fb0();

extern float g_c98fa4; // 0xc98fa4
extern float g_c98fa8; // 0xc98fa8
extern float g_c98fac; // 0xc98fac
void GenerateOneRandomCar_431fb0();

int GangWarFightingGoingOn(); // 0x446950
bool StreamCopModels_40a780(char load);                        // 0x40a780
bool StreamCopModels2_40ac30(char load);                       // 0x40ac30
int Func_407fd0();                                             // 0x407fd0
int Func_408070();                                             // 0x408070
CAutomobile* Draft_42d630(int modelIndex, CVector target); // 0x42d630

void Func_431910();

int ChoosePoliceCarModel(int noFifth);                // 0x422b70
int ChooseCarModelToLoad_4266d0(int* type);                           // 0x4266d0
bool IsPlayerInSpecialArea();                         // 0x4449a0
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

int ChooseCarModelToLoad_4266d0(int* type);                           // 0x4266d0
bool IsPlayerInSpecialArea();                         // 0x4449a0
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

extern char g_bffc15; // 0xbffc15
extern char g_bffc14; // 0xbffc14
extern char g_9e0c02; // 0x9e0c02
CVector* FindPlayerCoors_560f20(int player);     // 0x560f20
CVector* FindPlayerSpeed(int player);                 // 0x560d60
bool Func_7608a0(); // 0x7608a0
float Func_62f560();                                  // 0x62f560
int GangWarFightingGoingOn(); // 0x446950
int ChoosePoliceCarModel(int noFifth);                // 0x422b70
int ChooseCarModelToLoad_4266d0(int* type);                           // 0x4266d0
bool IsPlayerInSpecialArea();                         // 0x4449a0
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

bool IsPlayerInSpecialArea();                     // 0x4449a0
float RandomFloat(float lo, float hi);            // 0x41cc40
void GenerateOneRandomCar_431fb0();               // 0x431fb0
void TrainGeneration();                           // 0x707c20
void PlaneGeneration();                           // 0x702200
void Func_431910();                           // 0x431910
void RemoveDistantCar(CVehicle* v);                   // 0x426990
CVector* FindPlayerCoors_560f20(int player); // 0x560f20
extern unsigned char gPlayerIndex;          // 0xc100bc
bool Func_465b80(CVehicle* param_1, int param_2, int param_3); // 0x465b80
// every vehicle: distant ones removed; those with flag 0x10 of +0x42a within 54.5 m (2D) of the player get
// 0x465b80 (6 or 7 by 0x70c4c0) and lose the flag
void RemoveDistantCars();

char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
static CPathNode* Node_42f(unsigned a);

CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

extern int g_c98fdc; // 0xc98fdc
void Draft_42b6c0(CHeli* veh, float targetAngle, float dist, char flag); // 0x42b6c0

// Unit 0x427520-0x439140 (start: low objmap boundary, cut by affinity): car generation (behaviour; names ours).

float Func_429a70_41e(CVehicle* v);

CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

float RandomFloat(float lo, float hi);            // 0x41cc40
void GenerateOneRandomCar_431fb0();               // 0x431fb0
void TrainGeneration();                           // 0x707c20
void PlaneGeneration();                           // 0x702200
void Func_431910();                           // 0x431910
void RemoveDistantCar(CVehicle* v);                   // 0x426990
CVector* FindPlayerCoors_560f20(int player); // 0x560f20
extern unsigned char gPlayerIndex;          // 0xc100bc
bool Func_465b80(CVehicle* param_1, int param_2, int param_3); // 0x465b80
// every vehicle: distant ones removed; those with flag 0x10 of +0x42a within 54.5 m (2D) of the player get
// 0x465b80 (6 or 7 by 0x70c4c0) and lose the flag
void RemoveDistantCars();

int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

void Func_42fcf0(CVehicle* v_); // 0x42fcf0

float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
static CCarPathLink* CarLink_42f(unsigned short l);

bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

extern float g_9e0bfc; // 0x9e0bfc a countdown in seconds
extern float gTimeStep;                           // 0xc0fd50
extern unsigned gPrevTimeInMs; // 0xc0fd6c
extern unsigned gTimeMs; // 0xc0fd74
bool DontCreateCivilians(); // 0x446840
bool IsPlayerInSpecialArea();                     // 0x4449a0
float RandomFloat(float lo, float hi);            // 0x41cc40
void GenerateOneRandomCar_431fb0();               // 0x431fb0
void TrainGeneration();                           // 0x707c20
void PlaneGeneration();                           // 0x702200
void Func_431910();                           // 0x431910
void RemoveDistantCar(CVehicle* v);                   // 0x426990
CVector* FindPlayerCoors_560f20(int player); // 0x560f20
extern unsigned char gPlayerIndex;          // 0xc100bc
bool Func_465b80(CVehicle* param_1, int param_2, int param_3); // 0x465b80
// every vehicle: distant ones removed; those with flag 0x10 of +0x42a within 54.5 m (2D) of the player get
// 0x465b80 (6 or 7 by 0x70c4c0) and lose the flag
void RemoveDistantCars();

int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

extern char g_bffc14; // 0xbffc14
extern char g_9e0c02; // 0x9e0c02
CVector* FindPlayerCoors_560f20(int player);     // 0x560f20
CVector* FindPlayerSpeed(int player);                 // 0x560d60
bool Func_7608a0(); // 0x7608a0
float Func_62f560();                                  // 0x62f560
int GangWarFightingGoingOn(); // 0x446950
int ChoosePoliceCarModel(int noFifth);                // 0x422b70
int ChooseCarModelToLoad_4266d0(int* type);                           // 0x4266d0
bool IsPlayerInSpecialArea();                         // 0x4449a0
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

extern char g_9e0c02; // 0x9e0c02
CVector* FindPlayerCoors_560f20(int player);     // 0x560f20
CVector* FindPlayerSpeed(int player);                 // 0x560d60
bool Func_7608a0(); // 0x7608a0
float Func_62f560();                                  // 0x62f560
int GangWarFightingGoingOn(); // 0x446950
int ChoosePoliceCarModel(int noFifth);                // 0x422b70
int ChooseCarModelToLoad_4266d0(int* type);                           // 0x4266d0
bool IsPlayerInSpecialArea();                         // 0x4449a0
char FindSpawnPoint(CVector pos, float dx, float dy, float angle, int flag, float dist, float range, CVector* out,
                    CNodeAddress* nodeA, CNodeAddress* nodeB, float* t, bool cars, int noClosest); // 0x425a60
void RequestModel_408b00(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90
CVehicle* CreateVehicleForModel(int model, int createdBy);                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
int Func_41d940(CVehicle* veh);                                                                        // 0x41d940
unsigned char Func_41d8f0();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v);

// 0x431fb0
void GenerateOneRandomCar_431fb0() {
    CAutoPilotNodeAddress nodeA, nodeB;
    nodeA.m_wAreaId = 0xffff;
    nodeB.m_wAreaId = 0xffff;
    char lookingDown = 0, startMoving = 0, gangZone = 0;
    CVector pc = *FindPlayerCoors_560f20(gPlayerIndex);
    CVector ps = *FindPlayerSpeed(-1);
    float density = g_9141a4;
    int total = gCarCounts[6] + gCarCounts[5] + gCarCounts[2] + gCarCounts[1] + gCarCounts[0];
    if (Func_7608a0())
        density = (float)(density * 0.6000000238418579);
    float ftotal = (float)total;
    if (Func_62f560() * (g_9141a8 * density) <= ftotal)
        return;
    if ((g_c98fa8 + g_c98fac + g_c98fa4 + g_c98fa0) * (Func_62f560() * density) <= ftotal)
        return;
    int model, type;
    CWanted* w = FindPlayerWanted(-1);
    if (w->m_WantedLevel > 1 && gCarCounts[1] < (unsigned char)(char)(FindPlayerWanted(-1))->field_1a && (unsigned char)(char)(FindPlayerWanted(-1))->m_NumCopsInPursuit < (unsigned char)(char)(FindPlayerWanted(-1))->m_MaxCopsInPursuit && !gCurrArea && !GangWarFightingGoingOn() && ((FindPlayerWanted(-1))->m_WantedLevel > 3 || ((FindPlayerWanted(-1))->m_WantedLevel > 2 && gTimeMs > gLastCopCar_9e0bf8 + 5000) || gTimeMs > gLastCopCar_9e0bf8 + 8000)) {
        model = ChoosePoliceCarModel(0);
        type = 0xd;
    } else {
        model = ChooseCarModelToLoad_4266d0(&type);
        if (model == -1)
            return;
        if ((type == 0xd || type == 0x18) && (FindPlayerWanted(-1))->m_WantedLevel >= 1)
            return;
    }
    if (IsPlayerInSpecialArea() && !g_bffc15 && (char)(rand() & 0x7f) < 0x37) {
        model = ChoosePoliceCarModel(0);
        type = 0xd;
    }
    // spawn direction (dx, dy), the cone (angle) and whether behind counts (flag)
    float dx, dy, angle;
    int flag = 0;
    if (gCamera.field_974.up.z < -0.9) {
        lookingDown = 1;
        dx = dy = 0.707f;
        angle = -1.0f;
        flag = 1;
    } else {
        CVehicle* v = FindPlayerVehicle(-1, false);
        float sx = 0.0f, sy = 0.0f, len = 0.0f;
        if (v) {
            sx = v->m_moveSpeed[0];
            sy = v->m_moveSpeed[1];
            len = sqrt(sy * sy + sx * sx);
        }
        if (v && len > 0.4) {
            dx = sx / len;
            dy = sy / len;
            switch (gFrameCounter & 3) {
                case 0:
                case 1:
                    angle = 0.85f;
                    flag = 1;
                    break;
                case 2:
                    angle = 0.707f;
                    flag = 1;
                    break;
                default:
                    angle = 0.707f;
                    flag = 0;
                    break;
            }
        } else if (v && len > 0.1) {
            dx = sx / len;
            dy = sy / len;
            switch (gFrameCounter & 3) {
                case 0:
                    angle = 0.85f;
                    flag = 1;
                    break;
                case 1:
                    angle = 0.707f;
                    flag = 1;
                    break;
                default:
                    angle = 0.707f;
                    flag = 0;
                    break;
            }
        } else {
            dx = gCamera.field_dc;
            dy = gCamera.field_e0;
            angle = 0.707f;
            flag = (gFrameCounter & 1) ? 0 : 1;
        }
    }
    bool notCopWanted = !(type == 0xd && (FindPlayerWanted(-1))->m_WantedLevel >= 1);
    CVector pos;
    float t = dy;
    if (!FindSpawnPoint(pc, dx, dy, angle, flag, (float)(gCamera.field_f4 * 160.0), 38.0f, &pos, (CNodeAddress*)&nodeA, (CNodeAddress*)&nodeB, &t,
                               notCopWanted, 0))
        return;
    CPathNode* na = NodeOf_431(nodeA);
    CPathNode* nb = NodeOf_431(nodeB);
    unsigned char dens = na->f1a_lo;
    if (nb->f1a_lo <= dens)
        dens = nb->f1a_lo;
    char boat = 0;
    if ((unsigned)(rand() & 0xf) > dens)
        return;
    float clearRange = 8.0f;
    if (na->f18_7) {
        boat = 1;
        if (type == 0xd) {
            model = 0x1ae;
            type = 0x18;
            if (gStreamingInfo[0x1ae].loadState != 1) {
                RequestModel_408b00(0x1ae, 8);
                return;
            }
        } else {
            model = gSpecialCars.Func_62f910(1);
            if (model == -1 || gStreamingInfo[model].loadState != 1)
                return;
        }
        clearRange = 40.0f;
    }
    short cnt;
    FindObjectsInRange(&pos, clearRange, true, &cnt, 2, 0, false, true, true, false, false);
    if (cnt)
        return;
    // the car path link from A towards B and its lanes in that direction
    int nlinks = na->m_nNumLinks;
    short k = 0;
    for (; k < nlinks; k++) {
        CAutoPilotNodeAddress* l = gPaths.m_pNodeLinks[nodeA.m_wAreaId] + na->field_10 + k;
        if (l->m_wAreaId == nodeB.m_wAreaId && l->m_wNodeId == nodeB.m_wNodeId)
            break;
    }
    unsigned short link = gPaths.m_pNaviLinks[nodeA.m_wAreaId][(na->field_10) + k];
    CCarPathLink* cl = gPaths.m_pNaviNodes[(link) >> 10] + ((link) & 0x3ff);
    int lanes = (&cl->node)->IsEqual(&nodeB) ? cl->field_b & 7 : ((unsigned char)cl->field_b >> 3) & 7;
    if ((short)lanes > 1) {
        if (((CVehicleModelInfo*)gModelInfos[model])->m_nVehicleType == 10)
            return;
    } else if (model == 0x1b5 || model == 0x1af)
        return;
    if (!(short)lanes)
        return;
    if (gPlayerZone) {
        int zt = GetZoneInfo(&pos.x, 0)->m_popFlags & 0x1f;
        if (zt >= 0x11 && zt <= 0x13) {
            if (zt != g_c98fdc)
                return;
            gangZone = 1;
        }
    }
    CVehicle* v = CreateVehicleForModel(model, 1);
    v->m_autoPilot.m_endingRouteNode.m_wAreaId = 0xffff;
    v->m_autoPilot.m_currentAddress = nodeA;
    v->m_autoPilot.m_startingRouteNode = nodeB;
    unsigned char& cruise = v->m_autoPilot.m_nCruiseSpeed;
    if (type == 0xd) {
        v->m_autoPilot.m_nTempAction = 0;
        if ((FindPlayerWanted(-1))->m_WantedLevel == 0) {
            float r = RandomFloat(18.0f, 24.0f);
            v->m_autoPilot.m_nCarDrivingStyle = 0;
            v->m_autoPilot.m_nCarMission = 1;
            cruise = (unsigned char)(int)r;
        } else {
            cruise = Func_41d940(v);
            v->m_autoPilot.m_nCarMission = v->Func_70b040() == 2 ? Func_41d8f0() : Func_41d880();
            v->m_autoPilot.m_nCarDrivingStyle = 2;
        }
        if (model == 0x1ea)
            v->m_nPrimaryColor = 0, v->m_nSecondaryColor = 0;
        v->m_vehicleLowerFlagBytes[0] |= 1;
    } else if (type == 0x18) {
        v->m_autoPilot.m_nTempAction = 0;
        float r = RandomFloat(14.0f, 18.0f);
        v->m_autoPilot.m_nCarDrivingStyle = 2;
        cruise = (unsigned char)(int)r;
        v->m_autoPilot.m_nCarMission = Func_41d900();
        v->m_vehicleLowerFlagBytes[0] |= 1;
    } else {
        cruise = (unsigned char)(int)RandomFloat(13.0f, 21.0f);
        if (type == 3)
            cruise = (unsigned char)(int)RandomFloat(18.0f, 27.0f);
        else if (type == 1)
            cruise = (unsigned char)(int)RandomFloat(10.0f, 15.0f);
        CColModel* cm = gModelInfos[v->m_modelIndex]->m_pColModel;
        if (cm->m_vecMax.y - cm->m_vecMin.y > 10.0 || type == 5)
            cruise = (unsigned char)((int)(cruise * 3) / 4);
        if (boat) {
            short m = v->m_modelIndex;
            if (m == 0x1be || m == 0x1c4 || m == 0x1ed)
                cruise = (unsigned char)(int)RandomFloat(25.0f, 35.0f);
            else
                cruise = (unsigned char)(int)RandomFloat(15.0f, 24.0f);
        }
        v->m_autoPilot.m_nCarMission = 1;
        v->m_autoPilot.m_nTempAction = 0;
        v->m_autoPilot.m_nCarDrivingStyle = 0;
    }
    if (v->m_modelIndex == 0x1a7)
        v->m_vehicleLowerFlagBytes[1] |= 0x80;
    v->m_autoPilot.m_nNextPathNodeInfo = link;
    char lane = (char)(rand() % (short)lanes);
    v->m_autoPilot.m_nCurrentLane = lane;
    v->m_autoPilot.m_nNextLane = lane;
    int chance;
    if (IsPlayerInSpecialArea())
        chance = 0x50;
    else {
        int vt = v->Func_70b040();
        chance = vt == 2 ? 0x32 : vt == 4 ? 10
                                          : 200;
    }
    if (!boat && type != 0xd && !gangZone && (RandomRange(0, chance) == 0 || gCheatActive[31])) {
        startMoving = 1;
        t = 1.0f;
    }
    // keep the car at least half its length from both nodes
    CColModel* cm = gModelInfos[v->m_modelIndex]->m_pColModel;
    float half = (float)(cm->m_vecMax.y - cm->m_vecMin.y);
    half = (float)(half * 0.5 + 1.0);
    {
        CVector a = na->GetPos(), b = nb->GetPos();
        double ddy = (double)a.y - b.y;
        double ddx = (double)a.x - b.x;
        float d = sqrt((float)(ddx * ddx + ddy * ddy));
        if (half > d * 0.5)
            t = 0.5f;
        else {
            float q = half / d;
            float m = t <= q ? q : t;
            t = 1.0f - q;
            if (m < t)
                t = m;
        }
    }
    v->m_autoPilot.field_26 = (&nodeA)->IsLess(&nodeB) ? (char)0xff : 1;
    if (na->m_nNumLinks == 1) {
        Delete_431(v);
        return;
    }
    unsigned short next;
    short kk;
    do {
        kk = (short)(rand() % na->m_nNumLinks);
        next = gPaths.m_pNaviLinks[nodeA.m_wAreaId][(na->field_10) + kk];
    } while (next == v->m_autoPilot.m_nNextPathNodeInfo);
    v->m_autoPilot.m_nCurrentPathNodeInfo = next;
    if (!gPaths.m_pPathNodes[next >> 10]) {
        Delete_431(v);
        return;
    }
    v->m_autoPilot.field_25 = (gPaths.m_pNodeLinks[nodeA.m_wAreaId] + na->field_10 + kk)->IsLess(&nodeA) ? (char)0xff : 1;
    // orientation along A -> B
    {
        CVector a = na->GetPos(), b = nb->GetPos();
        CVector d;
        d.x = b.x - a.x;
        d.y = b.y - a.y;
        d.z = b.z - a.z;
        float rx = d.x, ry = d.y;
        float l2 = sqrt(d.y * d.y + d.x * d.x);
        if (l2 == 0.0f)
            rx = 1.0f;
        else {
            rx = d.x / l2;
            ry = d.y / l2;
        }
        d.Normalise();
        CMatrixLink* m = ((CPlaceable*)v)->m_matrix;
        m->up = d;
        m->right.x = ry;
        m->right.y = -rx;
        m->right.z = 0.0f;
        m->at.x = 0.0f;
        m->at.y = 0.0f;
        m->at.z = 1.0f;
    }
    // progress p along the curve between the old and the new car path link
    float p;
    {
        CAutoPilotNodeAddress n0 = v->m_autoPilot.m_currentAddress, n1 = v->m_autoPilot.m_startingRouteNode;
        CVector lo, t1;
        ((CAutoPilotNodeAddress*)gPaths.m_pNaviNodes[(v->m_autoPilot.m_nNextPathNodeInfo) >> 10] + ((v->m_autoPilot.m_nNextPathNodeInfo) & 0x3ff))->ToVector(&lo);
        CVector p0 = NodeOf_431(n0)->GetPos();
        CVector u;
        u.x = lo.x - p0.x;
        u.y = lo.y - p0.y;
        u.z = lo.z - p0.z;
        float d1 = u.Magnitude2D();
        CVector p1 = NodeOf_431(n1)->GetPos();
        CVector u2;
        u2.x = lo.x - p1.x;
        u2.y = lo.y - p1.y;
        u2.z = lo.z - p1.z;
        float f = (float)(d1 / (u2.Magnitude2D() + d1));
        CVector ln;
        if (f > t) {
            ((CAutoPilotNodeAddress*)gPaths.m_pNaviNodes[(v->m_autoPilot.m_nCurrentPathNodeInfo) >> 10] + ((v->m_autoPilot.m_nCurrentPathNodeInfo) & 0x3ff))->ToVector(&ln);
            p0 = NodeOf_431(n0)->GetPos();
            CVector e;
            e.x = ln.x - p0.x;
            e.y = ln.y - p0.y;
            e.z = ln.z - p0.z;
            float el = e.Magnitude2D();
            CVector g;
            p0 = NodeOf_431(n0)->GetPos();
            g.x = pos.x - p0.x;
            g.y = pos.y - p0.y;
            g.z = pos.z - p0.z;
            p = (float)((g.Magnitude2D() + el) / (el + d1));
        } else {
            Func_42fcf0(v);
            n0 = v->m_autoPilot.m_currentAddress;
            p0 = NodeOf_431(n0)->GetPos();
            ((CAutoPilotNodeAddress*)gPaths.m_pNaviNodes[(v->m_autoPilot.m_nNextPathNodeInfo) >> 10] + ((v->m_autoPilot.m_nNextPathNodeInfo) & 0x3ff))->ToVector(&lo);
            CVector uu;
            uu.x = lo.x - p0.x;
            uu.y = lo.y - p0.y;
            uu.z = lo.z - p0.z;
            ((CAutoPilotNodeAddress*)gPaths.m_pNaviNodes[(v->m_autoPilot.m_nCurrentPathNodeInfo) >> 10] + ((v->m_autoPilot.m_nCurrentPathNodeInfo) & 0x3ff))->ToVector(&ln);
            CVector e;
            e.x = ln.x - p0.x;
            e.y = ln.y - p0.y;
            e.z = ln.z - p0.z;
            float el = e.Magnitude2D();
            p0 = NodeOf_431(n0)->GetPos();
            CVector g;
            g.x = pos.x - p0.x;
            g.y = pos.y - p0.y;
            g.z = pos.z - p0.z;
            double num = el - (double)g.Magnitude2D();
            p = (float)(num / (uu.Magnitude2D() + el));
        }
        if (p > 1.0)
            p = 1.0f;
        else if (0.0f > p)
            p = 0.0f;
    }
    // link directions, lane offsets and the two lane end points
    CCarPathLink* cOld = gPaths.m_pNaviNodes[(v->m_autoPilot.m_nNextPathNodeInfo) >> 10] + ((v->m_autoPilot.m_nNextPathNodeInfo) & 0x3ff);
    CCarPathLink* cNew = gPaths.m_pNaviNodes[(v->m_autoPilot.m_nCurrentPathNodeInfo) >> 10] + ((v->m_autoPilot.m_nCurrentPathNodeInfo) & 0x3ff);
    float nxNew = (float)((char)cNew->dirX * 0.009999999776482582 * v->m_autoPilot.field_25);
    float nyNew = (float)((char)cNew->dirY * 0.009999999776482582 * v->m_autoPilot.field_25);
    float nxOld = (float)((char)cOld->dirX * 0.009999999776482582 * v->m_autoPilot.field_26);
    float nyOld = (float)((char)cOld->dirY * 0.009999999776482582 * v->m_autoPilot.field_26);
    float laneNew = (float)((cNew->OneWayLaneOffset() + v->m_autoPilot.m_nCurrentLane) * 5.400000095367432);
    float laneOld = (float)((cOld->OneWayLaneOffset() + v->m_autoPilot.m_nNextLane) * 5.400000095367432);
    if (v->m_nVehicleSubType == 10) {
        laneNew = (float)(laneNew + 1.4580000638961792);
        laneOld = (float)(1.4580000638961792 + laneOld);
    }
    v->m_autoPilot.field_41 = NodeOf_431(v->m_autoPilot.m_startingRouteNode)->f19_45;
    float fac = GetFactor(v->m_autoPilot.field_41);
    v->m_autoPilot.m_SpeedMult = fac;
    v->m_autoPilot.m_speed = fac * cruise;
    CVector A, B;
    A.x = (float)(cOld->x * 0.125) + laneOld * nyOld;
    A.y = (float)(cOld->y * 0.125) - laneOld * nxOld;
    A.z = 0.0f;
    B.x = (float)(cNew->x * 0.125) + laneNew * nyNew;
    B.y = (float)(cNew->y * 0.125) - laneNew * nxNew;
    B.z = 0.0f;
    float curve = PathLengthEstimate(&B.x, &A.x, (float)((char)cNew->dirX * 0.01 * v->m_autoPilot.field_25), (float)((char)cNew->dirY * 0.01 * v->m_autoPilot.field_25),
                                  (float)((char)cOld->dirX * 0.01 * v->m_autoPilot.field_26), (float)((char)cOld->dirY * 0.01 * v->m_autoPilot.field_26));
    int time = (int)(1000.0 / v->m_autoPilot.m_speed * curve);
    v->m_autoPilot.field_10 = time;
    int start = (int)((float)gTimeMs - p * (float)time);
    v->m_autoPilot.field_c = start;
    CVector dOld, dNew;
    dOld.x = nxOld;
    dOld.y = nyOld;
    dOld.z = 0.0f;
    dNew.x = nxNew;
    dNew.y = nyNew;
    dNew.z = 0.0f;
    CVector speed;
    PathPositionAndSpeed(&B, &A, &dNew, &dOld, (float)((float)(unsigned)(gTimeMs - start) / (float)time), time, &pos, &speed);
    // a probe 2 m towards A, on the ground (or the water) at the node heights
    CVector pr;
    {
        CVector pb = nb->GetPos(), pa = na->GetPos();
        CVector d;
        d.x = pa.x - pb.x;
        d.y = pa.y - pb.y;
        d.z = pa.z - pb.z;
        float s = (float)(2.0 / d.Magnitude());
        pr.x = pos.x + d.x * s;
        pr.y = s * d.y + pos.y;
        pr.z = d.z * s + pos.z;
        double za = (1.0 - t) * na->GetPos().z;
        pr.z = (float)(nb->GetPos().z * t + za);
    }
    float ground = 1000000000.0f;
    if (boat) {
        float wz;
        if (!GetWaterLevel(pr.x, pr.y, pr.z, &wz, true, 0)) {
            Delete_431(v);
            return;
        }
        ground = wz;
    } else {
        CColPoint cp;
        CEntity* ent;
        if (ProcessVerticalLine(&pr, 1000.0f, &cp, &ent, true, false, false, false, true, false, 0))
            ground = cp.point.z;
        if (ProcessVerticalLine(&pr, -1000.0f, &cp, &ent, true, false, false, false, true, false, 0)) {
            float z2 = cp.point.z;
            if (fabs(z2 - pr.z) < fabs(ground - pr.z))
                ground = z2;
        }
    }
    if (ground == 1000000000.0 || fabs(ground - pr.z) > 7.0) {
        Delete_431(v);
        return;
    }
    if (IsBoatModel(v->m_modelIndex)) {
        pr.z = ground;
        v->m_nExtendedRemovalRange = 0xff;
    } else
        pr.z = VehHeight_431(v) + ground;
    ((CPlaceable*)v)->SetPosnV(&pr);
    v->m_moveSpeed[0] = 0.0f;
    v->m_moveSpeed[1] = 0.0f;
    v->m_moveSpeed[2] = 0.0f;
    CVector sp;
    DivideVector(&sp, &speed, 60.0f);
    float rvx = sp.x - ps.x, rvy = sp.y - ps.y;
    float rpx = pos.x - pc.x, rpy = pos.y - pc.y;
    unsigned char& st = v->m_typeStatus;
    if (type == 0xd)
        st = (st & 7) | (v->m_autoPilot.m_nCarMission == 1 ? 0x10 : 0x18);
    else if (type == 0x18 || boat)
        st = (st & 7) | 0x18;
    else if ((st & 0xf8) != 0x18)
        st = (st & 7) | 0x10;
    SetClumpPluginInt(v->m_rwObject, 0);
    if (gCheatActive[70] && v->m_nVehicleType == 0)
        (v)->Func_71d740(gModel);
    // visibility: seen cars between 150 and the limit (scaled), unseen ones not too far
    CMatrixLink* m = ((CPlaceable*)v)->m_matrix;
    CVector* vp = m ? &m->pos : ((CPlaceable*)v)->m_placement.GetPos();
    if (((CEntity*)v)->IsOnScreen()) {
        CVector d;
        d.x = pc.x - vp->x;
        d.y = pc.y - vp->y;
        d.z = pc.z - vp->z;
        float dist = d.Magnitude2D();
        float lim = (float)v->m_nExtendedRemovalRange;
        if (!(lim < 170.0))
            lim = 170.0f;
        if (gCamera.field_f4 * lim < dist || gCamera.field_f4 * 150.0 > dist) {
            Delete_431(v);
            return;
        }
        CVector* cp = PosOf_431(&gCamera);
        CVector c;
        c.x = cp->x - vp->x;
        c.y = cp->y - vp->y;
        c.z = cp->z - vp->z;
        if (gCamera.field_f4 * 120.0 > c.Magnitude2D() || lookingDown || v->m_modelIndex == 0x1e4) {
            Delete_431(v);
            return;
        }
    } else {
        CVector d;
        d.x = pc.x - vp->x;
        d.y = pc.y - vp->y;
        d.z = pc.z - vp->z;
        float lim = (float)v->m_nExtendedRemovalRange;
        float r = lim > 170.0f ? lim : 170.0f;
        if (r / 170.0 * 45.0 < d.Magnitude2D() && !lookingDown) {
            Delete_431(v);
            return;
        }
    }
    float rad = gModelInfos[v->m_modelIndex]->m_pColModel->m_boundSphereRadius;
    FindObjectsInRange(m ? &m->pos : ((CPlaceable*)v)->m_placement.GetPos(), rad, true, &cnt, 2, 0, false, true, true, false, false);
    if (cnt || !(rvy * rpy + rvx * rpx < 0.0)) {
        Delete_431(v);
        return;
    }
    ((CVehicleModelInfo*)gModelInfos[v->m_modelIndex])->ChooseVehicleColour((char*)&v->m_nPrimaryColor, (char*)&v->m_nSecondaryColor, (char*)&v->m_nTertiaryColor, (char*)&v->m_nQuaternaryColor, 1);
    WorldAdd((CEntity*)v);
    if (v->m_modelIndex == 0x213 || v->m_modelIndex == 0x214 || v->m_nVehicleSubType == 10)
        cruise = cruise / 3;
    if (IsPlayerInSpecialArea())
        v->m_fHealth = (float)(rand() % 1000);
    if (type == 0xd)
        gLastCopCar_9e0bf8 = gTimeMs;
    if (v->m_modelIndex == 0x1c9) {
        st = (st & 7) | 0x18;
        v->m_autoPilot.m_nCarDrivingStyle = 2;
    }
    if (v->m_nVehicleType == 0 && (unsigned)type <= 0x17) {
        static const unsigned char kind[24] = {0, 1, 2, 2, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
        if (kind[type] == 0) {
            if (RandomRange(0, 20) == 0)
                ((CAutomobile*)v)->SetRandomDamage(0);
        } else if (kind[type] == 1) {
            if (RandomRange(0, 8) == 0)
                ((CAutomobile*)v)->SetRandomDamage(1);
        }
    }
    if (v->m_nVehicleSubType == 9 && v->m_autoPilot.m_nCarDrivingStyle == 0) {
        st = (st & 7) | 0x18;
        v->m_autoPilot.m_nCarDrivingStyle = 6;
    }
    if (!boat && type != 0xd && !((CPed*)FindPlayerPed(-1))->GetWantedLevel() && (gCheatActive[31] || !(0.0f < g_9e0bfc)) && !gangZone && Draft_42e0f0(v, type, nodeA.Raw())) {
        if (IsPlayerInSpecialArea())
            g_9e0bfc = RandomFloat(240.0f, 480.0f);
        else
            g_9e0bfc = RandomFloat(600.0f, 1200.0f);
    } else if (startMoving) {
        short mm = v->m_modelIndex;
        if ((mm == 0x1cf || mm == 0x1cd || mm == 0x209 || mm == 0x20a || mm == 0x245 || mm == 0x24a) && !g_bffc14 && RandomRange(0, 7) == 0 && Draft_42e580(v, type))
            SetUpCarOccupants(v, type, 1, 1, 0, 0x63);
        else {
            SetUpCarOccupants(v, type, 1, 1, 0, 0x63);
            unsigned char c2 = (unsigned char)(int)(cruise + 10.0f);
            st = (st & 7) | 0x18;
            v->m_autoPilot.m_nCarDrivingStyle = 2;
            cruise = c2;
            float cs = (float)c2;
            CVector f;
            CVector* fw = v->GetForward(&f);
            CVector s;
            s.x = fw->x * cs;
            s.y = fw->y * cs;
            s.z = cs * fw->z;
            v->m_moveSpeed[0] = (float)(s.x * 0.019999999552965164);
            v->m_moveSpeed[1] = (float)(s.y * 0.019999999552965164);
            v->m_moveSpeed[2] = (float)(0.019999999552965164 * s.z);
            if ((IsPlayerInSpecialArea() || gCheatActive[31]) && (v->m_driver))
                v->m_driver->field_478 |= 0x800;
            v->m_vehicleLowerFlagBytes[2] |= 8;
        }
    } else if (type != 0xd && type != 0x18) {
        g_9e0c02 = 1;
        SetUpCarOccupants(v, type, 0, 0, 0, 0x63);
        g_9e0c02 = 0;
    } else
        Func_41cf20_41b(v, 0);
    if (type == 0xd || type == 0x18)
        (v)->ChangeLawEnforcerState(1);
    MaybeSetModelDeletable(v->m_modelIndex);
    ((CVehicleModelInfo*)gModelInfos[v->m_modelIndex])->Func_422310();
}

float FindGroundZFor2DCoord(float x, float y); // 0x5829f0
void ClearSpaceForMissionEntity_48bfe0(const CVector* pos, CEntity* e); // 0x48bfe0
void JoinCarWithRoadSystem(CVehicle* v);                               // 0x4314d0
void WorldAdd(CEntity* e);                                   // 0x57c410
// a script vehicle of model at pos (z <= -100: on the ground), added to the world; mission cleanup
// registers it when missionCleanup
// CPlaceable::SetPosn (0x421d10) inlined: the matrix's position when there is one (+0x14), else the placement's (+4)
static void SetPosnInline_434(CBoat* v, float x, float y, float z) {
    if (v->m_matrix) {
        v->m_matrix->pos.x = x;
        v->m_matrix->pos.y = y;
        v->m_matrix->pos.z = z;
    } else {
        v->m_placement.x = x;
        v->m_placement.y = y;
        v->m_placement.z = z;
    }
}

// 0x434170
CVehicle* CreateCar(int model, CVector pos, bool missionCleanup) {
    CBoat* v;
    if (IsBoatModel(model)) {
        v = new CBoat(model, 2);
        if (pos.z <= -100.0)
            pos.z = FindGroundZFor2DCoord(pos.x, pos.y);
        pos.z += ((CEntity*)v)->GetDistanceFromCentreOfMassToBase();
        SetPosnInline_434(v, pos.x, pos.y, pos.z);
        ClearSpaceForMissionEntity_48bfe0(&pos, (CEntity*)v);
        v->m_typeStatus = v->m_typeStatus & 7 | 0x20;
        v->m_vehicleFlagBytes[0] = v->m_vehicleFlagBytes[0] & 0xef | 8;
        JoinCarWithRoadSystem(v);
        v->m_autoPilot.m_speed = 20.0f;
        v->m_autoPilot.m_nCarMission = 0; // the draft's short store at +0x3ba: m_nCarMission and m_nTempAction (+0x3bb)
        v->m_autoPilot.m_nTempAction = 0;
        v->m_autoPilot.m_nCruiseSpeed = 0x14;
        if (missionCleanup)
            v->m_flags |= 0x40000;
        v->m_autoPilot.m_nMovementFlags |= 1;
        WorldAdd((CEntity*)v);
        if (missionCleanup) {
            MissionCleanUp.Add(gVehiclePool->GetRef((CVehiclePoolSlot*)v), 1);
        }
        return v;
    }
    v = (CBoat*)CreateVehicleForModel(model, 2); // CVehicle* -> CBoat*: the type-6 slot of the vehicle types is a boat (model type 5 only in the caller)
    if (pos.z <= -100.0)
        pos.z = FindGroundZFor2DCoord(pos.x, pos.y);
    pos.z += ((CEntity*)v)->GetDistanceFromCentreOfMassToBase();
    SetPosnInline_434(v, pos.x, pos.y, pos.z);
    if (!missionCleanup) {
        int t = v->m_nVehicleType;
        if (t != 0) {
            if (t == 9)
                ((CBike*)v)->PlaceOnRoadProperly();
        } else
            ((CAutomobile*)v)->AutomobileSetup();
    }
    if (v->m_nVehicleType == 6)
        ((CTrain*)v)->field_5b9 |= 1;
    ClearSpaceForMissionEntity_48bfe0(&pos, (CEntity*)v);
    v->m_vehicleFlagBytes[0] |= 8;
    v->m_typeStatus = v->m_typeStatus & 7 | 0x20;
    JoinCarWithRoadSystem(v);
    v->m_vehicleFlagBytes[0] &= 0xef;
    v->m_autoPilot.m_speed = 13.0f;
    v->m_vehicleFlagBytes[2] |= 2;
    v->m_autoPilot.m_nCarMission = 0; // the draft's short store at +0x3ba: m_nCarMission and m_nTempAction (+0x3bb)
    v->m_autoPilot.m_nTempAction = 0;
    v->m_autoPilot.m_nCarDrivingStyle = 0;
    v->m_autoPilot.m_nCruiseSpeed = 0xd;
    v->m_autoPilot.m_nCurrentLane = 0; // the draft's short store at +0x3b7: m_nCurrentLane and m_nNextLane (+0x3b8)
    v->m_autoPilot.m_nNextLane = 0;
    if (missionCleanup)
        v->m_flags |= 0x40000;
    WorldAdd((CEntity*)v);
    if (missionCleanup) {
        MissionCleanUp.Add(gVehiclePool->GetRef((CVehiclePoolSlot*)v), 1);
    }
    int st = v->m_nVehicleSubType;
    if (st != 3 && st != 4 && st != 6)
        v->m_autoPilot.m_nMovementFlags |= 1;
    return v;
}

bool Func_6f5300(CVehicle* v);     // 0x6f5300
void WorldRemove(class CEntity* e);      // 0x57c480

// every 8 frames, when fewer than 8 vehicle slots are free, the deletable random car nearest the camera
// (not one of the two kept ones) is removed
// 0x4344a0
void RemoveCarsIfThePoolGetsFull() {
    if ((gFrameCounter & 7) != 3)
        return;
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    int used = 0;
    for (int i = 0; i < p->size; i++)
        if (!p->flags[i].free)
            used++;
    if (p->size - used >= 8)
        return;
    float best = 10000000.0f;
    CVehicle* found = 0;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i].free)
            continue;
        CVehicle* v = &p->objects[i];
        if (!v)
            continue;
        short k = 0;
        for (;;) {
            if (g_9e0bc4[k] == v)
                break;
            if (++k >= 2)
                break;
        }
        if (k < 2 || (v->m_vehicleFlagBytes[0] & 8) || !v->CanBeDeleted() || Func_6f5300(v))
            continue;
        CVector* q = v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos();
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        CVector diff;
        diff.x = c->x - q->x;
        diff.y = c->y - q->y;
        diff.z = c->z - q->z;
        float d = (float)sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (d < best) {
            best = d;
            found = v;
        }
    }
    if (found) {
        WorldRemove((CEntity*)(found));
        delete (CEntity*)found;
    }
}

CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
bool Func_4288a0_434(CVehicle* v, float tx, float ty, float tz, CEntity* target); // 0x4288a0 (route to a target; the entity argument is unused)
CVehicle* SlowVehicleAtPathNode(CVehicle* p0); // 0x425790

// other vehicles (using collision, flag 1 of +0x1c) in the box, within 10 m in height and 3 m of the
// vehicle's forward slope, slow the vehicle down (0x42ef00)
// 0x434630
void Func_434630(CPtrNode** list, CEntity* v, float x1, float y1, float x2, float y2, float* speed, float cruise) {
    // the node pointer lives in the list parameter's slot (the original reuses it as the loop variable)
    for (list = (CPtrNode**)*list; list;) {
        CPtrNode* n = (CPtrNode*)list;
        CEntity* o = (CEntity*)n->item;
        list = (CPtrNode**)n->next;
        if (o == v || o->m_ScanCode == gScanCode || !o->m_flagBits.bit0)
            continue;
        o->m_ScanCode = gScanCode;
        CVector c;
        o->GetBoundCentre(&c);
        if (!(c.x > x1) || !(c.x < x2) || !(c.y > y1) || !(c.y < y2))
            continue;
        double cz = c.z;
        double h = cz - v->GetPosition()->z;
        if (!(0.0 <= h))
            h = -(cz - v->GetPosition()->z);
        if (!(h < 10.0))
            continue;
        CMatrix* m14 = v->m_matrix;
        CVector* vp = v->GetPosition();
        // the original calls GetPosition here again for x (6 calls in all): matching only, vp is not used after this
        float d = DistAlongLine2D(v->GetPosition()->x, v->GetPosition()->y, m14->up.x, m14->up.y, c.x, c.y);
        CVector f;
        double dz = v->GetForward(&f)->z * d;
        float z = (float)(v->GetPosition()->z + dz);
        float e = c.z - z;
        if (!(0.0f <= e))
            e = -e;
        if (!(e < 3.0))
            continue;
        Func_42ef00_434(o, v, speed, cruise);
    }
}
