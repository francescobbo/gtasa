// Boundary: unproven: objmap low confidence (0x427520-0x439140 object); road links, directed link search, car creation (0x42d630), distant-car removal, steering scans, road system join (theme name).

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
extern float g_c98fa8; // 0xc98fa8

// copied from the original unit: file-local helpers used by the functions of this file
// prototypes of the file-local helpers below
// prototypes of the file-local helpers below
static float* EntityPos_427520(CPlaceable* e);
static short FirstLink_42d(unsigned a);
static CVector LinkNodePosition_42d(const CPathNode* node);
static int NumLinks_42d(unsigned a);
static unsigned PackNode(const CAutoPilotNodeAddress& a);
static const float* SteeringBounds_428(CEntity* entity);
static __forceinline CVector TrafficForward2D(const CMatrix* matrix);
static void UnpackNode(CAutoPilotNodeAddress& a, unsigned v);
static CVector* Pos_42f(CPlaceable* e);
static CPathNode* Node_42f(unsigned a);
static bool HasTrafficScanFlag_42f(CEntity* entity);
static __forceinline double TrafficObstacleHeight_42f(CEntity* entity, CVehicle* vehicle);
static __forceinline double VehicleObstacleHeight_42f(CEntity* entity, CEntity* veh);
static CVector* VehiclePos_42d(CVehicle* v);
static SteeringFootprint BuildSteeringFootprint(CEntity* entity, float dx, float dy, bool obstacle);
static CCarPathLink* CarLink_42f(unsigned short l);
static __forceinline float GroundHeight_430(CVehicle* v, float x, float y, float z, float margin, CStoredCollPoly* tri, float prev);
static float VehHeight_431(CVehicle* v);
static CPathNode* NodeOf_431(const CAutoPilotNodeAddress& a);
static CCarPathLink* CarLink_431(unsigned short l);
static void Delete_431(CVehicle* v);
static CVector* PosOf_431(CPlaceable* e);

static float* EntityPos_427520(CPlaceable* e);
static short FirstLink_42d(unsigned a);
static CVector LinkNodePosition_42d(const CPathNode* node);
static int NumLinks_42d(unsigned a);
static unsigned PackNode(const CAutoPilotNodeAddress& a);
static const float* SteeringBounds_428(CEntity* entity);
static __forceinline CVector TrafficForward2D(const CMatrix* matrix);
static void UnpackNode(CAutoPilotNodeAddress& a, unsigned v);
static CVector* Pos_42f(CPlaceable* e);
static CPathNode* Node_42f(unsigned a);
static bool HasTrafficScanFlag_42f(CEntity* entity);
static __forceinline double TrafficObstacleHeight_42f(CEntity* entity, CVehicle* vehicle);
static __forceinline double VehicleObstacleHeight_42f(CEntity* entity, CEntity* veh);
static CVector* VehiclePos_42d(CVehicle* v);
static SteeringFootprint BuildSteeringFootprint(CEntity* entity, float dx, float dy, bool obstacle);
static CCarPathLink* CarLink_42f(unsigned short l);
static __forceinline float GroundHeight_430(CVehicle* v, float x, float y, float z, float margin, CStoredCollPoly* tri, float prev);
static float VehHeight_431(CVehicle* v);
static CPathNode* NodeOf_431(const CAutoPilotNodeAddress& a);
static CCarPathLink* CarLink_431(unsigned short l);
static void Delete_431(CVehicle* v);
static CVector* PosOf_431(CPlaceable* e);

static float* EntityPos_427520(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}
static short FirstLink_42d(unsigned a) { return gPaths.m_pPathNodes[a & 0xffff][a >> 16].field_10; }
static CVector LinkNodePosition_42d(const CPathNode* node) {
    CVector position = CVector((float)(node->field_8 * 0.125), (float)(node->field_a * 0.125), (float)(node->field_c * 0.125));
    return position;
}
static int NumLinks_42d(unsigned a) { return gPaths.m_pPathNodes[a & 0xffff][a >> 16].m_nNumLinks; }
static unsigned PackNode(const CAutoPilotNodeAddress& a) { return a.Raw(); }
static const float* SteeringBounds_428(CEntity* entity) {
    return &gModelInfos[entity->m_modelIndex]->m_pColModel->m_vecMin.x; // the six floats of m_vecMin, m_vecMax
}
static __forceinline CVector TrafficForward2D(const CMatrix* matrix) {
    CVector forward = CVector(matrix->up.x, matrix->up.y, 0.0f);
    volatile float lengthSquared = forward.x * forward.x + forward.y * forward.y;
    float length = (float)sqrt((double)lengthSquared);
    if (length == 0.0f) {
        forward.x = 1.0f;
    } else {
        forward.x /= length;
        forward.y /= length;
    }
    return forward;
}
static void UnpackNode(CAutoPilotNodeAddress& a, unsigned v) { a.m_wAreaId = (unsigned short)v; a.m_wNodeId = (unsigned short)(v >> 16); } // (SetRaw scores lower in 0x431b80)

// resolved from the original unit (declarations of names used by this file)
float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
static short FirstLink_42d(unsigned a);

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
unsigned char FindPoliceBoatMissionForWantedLevel();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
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

void Func_41d4b0_41b(CAutomobile* v);                                         // 0x41d4b0
void Func_41d610_41e(CVehicle* v);                                         // 0x41d610
// (CVector2D::Magnitude is a member, called as ((CVector2D*)v)->Magnitude())                       // 0x4219e0 CVector2D::Magnitude
void SetUpCarOccupants(CVehicle* veh, int pedType, int minPass, int a, int b, int maxPass);                                                                                    // 0x422980
int ChoosePoliceCarModel(int a1);                                                                                                                                                                     // 0x422b70
bool CheckRouteNodesLoaded(CVehicle* vehicle); // 0x4239c0
float Ext_423a40(CBmx* v, unsigned short link);                                                                                                                                             // 0x423a40
void Func_423b60(float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2, float dy2, float* ox, float* oy);                                                                  // 0x423b60
void Ext_423bf0(CBmx* v, unsigned short link, char dir, float* angle, float x, float y);                                                                                                    // 0x423bf0
void FlyAIPlaneInCertainDirection(CVehicle* v);                                                                                                                                                                   // 0x424610
void Func_425080(CHeli* vehicle, float a2, CVector target, int a5); // 0x425080
char Func_4317b0_41e(CEntity* v, CVector* destination, int a3, int a4);                                                                                                                                    // 0x4317b0
float AvoidSteeringObstacles(CPlaceable* v, CEntity* a2, float targetAngle, float curAngle, float weight);                                                                                                         // 0x4347f0
void SteerTowardDestination(CVehicle* v, CEntity* a2, float x, float y, float* steer, float* gas, float* brake, char* handbrake);                                                                                // 0x435500
void StopPlayback_45dd00(int slot);                                                                                                                                                                   // 0x45dd00
char Func_4a38e0(CVehicle* v);                                                                                                                                                                   // 0x4a38e0
float GetATanOfXY(float x, float y);                                                                                                                                                         // 0x54cbd0
CVector* FindPlayerCoors_560ce0(CVector* out, int player);                                                                                                                                                  // 0x560ce0
CPhysical* Func_560df0_41e(int player);                                                                                                                                                              // 0x560df0
CVector* FindPlayerCoors_560f20(int player);                                                                                                                                                              // 0x560f20
void WorldAdd(void* ent);                                                                                                                                                                 // 0x57c410
CVector* MultiplyMatrixWithVector(CVector* p0, CMatrix* p1, CVector* p2); // 0x5b3320

static float* EntityPos_427520(CPlaceable* e);

void Func_41d350_41b(CAutomobile* v);                                         // 0x41d350
void Func_41d4b0_41b(CAutomobile* v);                                         // 0x41d4b0
void Func_41d610_41e(CVehicle* v);                                         // 0x41d610
// (CVector2D::Magnitude is a member, called as ((CVector2D*)v)->Magnitude())                       // 0x4219e0 CVector2D::Magnitude
void SetUpCarOccupants(CVehicle* veh, int pedType, int minPass, int a, int b, int maxPass);                                                                                    // 0x422980
int ChoosePoliceCarModel(int a1);                                                                                                                                                                     // 0x422b70
bool CheckRouteNodesLoaded(CVehicle* vehicle); // 0x4239c0
float Ext_423a40(CBmx* v, unsigned short link);                                                                                                                                             // 0x423a40
void Func_423b60(float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2, float dy2, float* ox, float* oy);                                                                  // 0x423b60
void Ext_423bf0(CBmx* v, unsigned short link, char dir, float* angle, float x, float y);                                                                                                    // 0x423bf0
void FlyAIPlaneInCertainDirection(CVehicle* v);                                                                                                                                                                   // 0x424610
void Func_425080(CHeli* vehicle, float a2, CVector target, int a5); // 0x425080
char Func_4317b0_41e(CEntity* v, CVector* destination, int a3, int a4);                                                                                                                                    // 0x4317b0
float AvoidSteeringObstacles(CPlaceable* v, CEntity* a2, float targetAngle, float curAngle, float weight);                                                                                                         // 0x4347f0
void SteerTowardDestination(CVehicle* v, CEntity* a2, float x, float y, float* steer, float* gas, float* brake, char* handbrake);                                                                                // 0x435500
void StopPlayback_45dd00(int slot);                                                                                                                                                                   // 0x45dd00
char Func_4a38e0(CVehicle* v);                                                                                                                                                                   // 0x4a38e0
float GetATanOfXY(float x, float y);                                                                                                                                                         // 0x54cbd0
CVector* FindPlayerCoors_560ce0(CVector* out, int player);                                                                                                                                                  // 0x560ce0
CPhysical* Func_560df0_41e(int player);                                                                                                                                                              // 0x560df0
CVector* FindPlayerCoors_560f20(int player);                                                                                                                                                              // 0x560f20
void WorldAdd(void* ent);                                                                                                                                                                 // 0x57c410
CVector* MultiplyMatrixWithVector(CVector* p0, CMatrix* p1, CVector* p2); // 0x5b3320

static float* EntityPos_427520(CPlaceable* e);

float TrafficFrontEdgeCrossing_4278e0(CEntity* moving, CEntity* target, float dx, float dy,
                                      const CVector* targetForward, const CVector* movingForward); // 0x4278e0

float TrafficCornerEntry_427520(CEntity* moving, CEntity* target, float dx, float dy,
                                const CVector* targetForward, const CVector* movingForward); // 0x427520

CVehicle* SlowVehicleAtPathNode(CVehicle* p0); // 0x425790

bool PickNextNodeToFollowPath(CVehicle* vehicle_);

void Draft_42b4a0(CHeli* veh);                  // 0x42b4a0

void Func_431280(CVehicle* param_1);

void Draft_42d070(CHeli* veh, CEntity* target);                             // 0x42d070
CAutomobile* Draft_42d630(int modelIndex, CVector target);                        // 0x42d630
unsigned short DealWithBend_Racing(CBmx* veh, unsigned short link1, unsigned short link2, unsigned short link3,
                            unsigned short link4, char dir1, char dir2, char dir3, char dir4,
                            float speed, float* outAngle, float* outSpeedFactor, float* outTurnAngle,
                            float* outDist, float* outCorner); // 0x429af0

void Draft_427bc0(CEntity* obj, CEntity* veh, float* speed, float cruise);

// 0x42d290
void Func_42d290(CVehicle* v_) {
    CVehicle* v = v_;
    if ((unsigned short)v->m_nForcedRandomRouteSeed)
        srand(((unsigned short)v->m_nForcedRandomRouteSeed));
    unsigned cur = v->m_autoPilot.m_currentAddress.Raw();
    CPathNode* nodes = gPaths.m_pPathNodes[cur & 0xffff];
    short k = 0;
    do {
        unsigned short ni = (unsigned short)(cur >> 16);
        short first = nodes[ni].field_10;
        CAutoPilotNodeAddress* l = gPaths.m_pNodeLinks[cur & 0xffff] + first + k;
        if ((short)l->m_wAreaId == (short)v->m_autoPilot.m_startingRouteNode.m_wAreaId && (short)l->m_wNodeId == (short)v->m_autoPilot.m_startingRouteNode.m_wNodeId)
            break;
        k++;
    } while (k < 0xc);
    v->m_autoPilot.m_nNextPathNodeInfo = gPaths.m_pNaviLinks[cur & 0xffff][FirstLink_42d(cur) + k];
    unsigned short ca = (unsigned short)cur, cn = v->m_autoPilot.m_currentAddress.m_wNodeId;
    unsigned short na = v->m_autoPilot.m_startingRouteNode.m_wAreaId, nn = v->m_autoPilot.m_startingRouteNode.m_wNodeId;
    v->m_autoPilot.field_26 = ca < na || ca == na && cn < nn ? (char)-1 : 1;
    int best = 0;
    if (NumLinks_42d(cur) != 1) {
        float bestDist = 999999.875f;
        best = -1;
        for (int i = 0; i < NumLinks_42d(v->m_autoPilot.m_currentAddress.Raw()); i++) {
            unsigned c = v->m_autoPilot.m_currentAddress.Raw();
            unsigned o = gPaths.m_pNodeLinks[c & 0xffff][FirstLink_42d(c) + i].Raw();
            if ((short)o == (short)v->m_autoPilot.m_startingRouteNode.m_wAreaId && (short)(o >> 16) == (short)v->m_autoPilot.m_startingRouteNode.m_wNodeId)
                continue;
            if (!gPaths.m_pPathNodes[o & 0xffff])
                continue;
            CPathNode* p1 = &gPaths.m_pPathNodes[c & 0xffff][c >> 16];
            CPathNode* p2 = &gPaths.m_pPathNodes[o & 0xffff][o >> 16];
            CVector a, b;
            a.x = (float)(p1->field_8 * 0.125);
            a.y = (float)(p1->field_a * 0.125);
            a.z = (float)(p1->field_c * 0.125);
            b.x = (float)(p2->field_8 * 0.125);
            b.y = (float)(p2->field_a * 0.125);
            b.z = (float)(p2->field_c * 0.125);
            float d = DistToLine(&a, &b, ((CPlaceable*)v)->GetPosition());
            if (d < bestDist) {
                best = i;
                bestDist = d;
            }
        }
        if (best < 0)
            best = 0;
        cur = v->m_autoPilot.m_currentAddress.Raw();
    }
    int li = FirstLink_42d(cur) + best;
    v->m_autoPilot.m_nCurrentPathNodeInfo = gPaths.m_pNaviLinks[cur & 0xffff][li];
    CAutoPilotNodeAddress* to = gPaths.m_pNodeLinks[cur & 0xffff] + li;
    unsigned short oa = v->m_autoPilot.m_currentAddress.m_wAreaId, on = v->m_autoPilot.m_currentAddress.m_wNodeId;
    v->m_autoPilot.field_25 = oa <= to->m_wAreaId && (to->m_wAreaId != oa || on <= to->m_wNodeId) ? 1 : (char)-1;
}

extern char gCutsceneRunning;                             // 0xbd6f3d
extern char gCountDownToCarsAtStart; // 0x9e0c00 frames until the initial burst of cars
extern float g_9e0bfc; // 0x9e0bfc a countdown in seconds
extern float gTimeStep;                           // 0xc0fd50
unsigned gPrevTimeInMs; // 0xc0fd6c
extern unsigned gTimeMs; // 0xc0fd74
bool DontCreateCivilians(); // 0x446840
bool IsPlayerInSpecialArea();                     // 0x4449a0
float RandomFloat(float lo, float hi);            // 0x41cc40
void GenerateOneRandomCar();               // 0x431fb0
void TrainGeneration();                           // 0x707c20
void PlaneGeneration();                           // 0x702200
void Func_431910();                           // 0x431910
void RemoveDistantCar(CVehicle* v);                   // 0x426990
CVector* FindPlayerCoors_560f20(int player); // 0x560f20
extern unsigned char gPlayerIndex;          // 0xc100bc
bool GenerateRoadBlockPedsForCar(CVehicle* param_1, int param_2, int param_3); // 0x465b80

// 0x42d630
CAutomobile* Draft_42d630(int modelIndex, CVector target) {
    unsigned node1 = 0xffff, node2 = 0xffff;
    CVector pc = *FindPlayerCoors_560f20(gPlayerIndex);
    CVector spawnPos;
    float t = 0.0f;
    short tries = 0;
    bool ok = false;
    while (!ok) {
        if (tries > 4)
            return 0;
        if (FindSpawnPoint(pc, 0.707f, 0.707f, -1.0f, 1,
                       160.0f, 160.0f, &spawnPos, (CNodeAddress*)&node1, (CNodeAddress*)&node2, &t, 0, 0)) {
            if (!gPaths.m_pPathNodes[node1 & 0xffff][node1 >> 16].f18_7) {
                short count = 0;
                FindObjectsInRange(&spawnPos, 10.0f, 1, &count, 2, 0, 0, 1, 1, 0, 0);
                if (count == 0)
                    ok = true;
            }
        }
        tries++;
    }
    if (tries > 4)
        return 0;
    CAutomobile* veh = new CAutomobile(modelIndex, 1, true);
    float* vp = EntityPos_427520(veh);
    vp[0] = spawnPos.x;
    vp[1] = spawnPos.y;
    vp[2] = spawnPos.z;
    float dx = target.x - spawnPos.x, dy = target.y - spawnPos.y;
    float len = sqrt(dx * dx + dy * dy);
    if (len == 0.0f) {
        dx = 1.0f;
    } else {
        dx /= len;
        dy /= len;
    }
    CMatrix* m = veh->m_matrix;
    m->up.x = dx;
    m->up.y = dy;
    m->up.z = 0.0f;
    m->right.x = dy;
    m->right.y = -dx;
    m->right.z = 0.0f;
    m->at.x = 0.0f;
    m->at.y = 0.0f;
    m->at.z = 1.0f;
    float scale = (float)0.125;
    float z1 = gPaths.m_pPathNodes[node1 & 0xffff][node1 >> 16].field_c * scale;
    float z2 = gPaths.m_pPathNodes[node2 & 0xffff][node2 >> 16].field_c * scale;
    spawnPos.z = (1.0f - t) * z1 + t * z2;
    float bestZ = 1000000000.0f;
    CColPoint cp;
    CEntity* hit = 0;
    if (ProcessVerticalLine(&spawnPos, 1000.0f, &cp, &hit, 1, 0, 0, 0, 1, 0, 0))
        bestZ = cp.point.z;
    if (ProcessVerticalLine(&spawnPos, -1000.0f, &cp, &hit, 1, 0, 0, 0, 1, 0, 0)) {
        float cz = cp.point.z;
        if (fabs(cz - spawnPos.z) < fabs(bestZ - spawnPos.z))
            bestZ = cz;
    }
    if (bestZ != (float)1000000000.0) {
        spawnPos.z = ((CEntity*)veh)->GetDistanceFromCentreOfMassToBase() + bestZ;
        ((CPlaceable*)veh)->SetPosnV(&spawnPos);
        float v0 = (float)(0.01666666753590107 * 0.0);
        veh->m_vecMoveSpeed.x = v0;
        veh->m_vecMoveSpeed.y = v0;
        veh->m_vecMoveSpeed.z = v0;
        veh->AutomobileSetup();
        WorldAdd(veh);
        switch (modelIndex) {
            case 0x197:
                veh->m_vehicleFlagBytes[0] |= 4;
                gCarCounts[6]++;
                Func_41d4b0_41b(veh);
                veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                return veh;
            case 0x1a0:
                veh->m_vehicleFlagBytes[0] |= 2;
                gCarCounts[5]++;
                Func_41d350_41b(veh);
                veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                return veh;
            case 0x1ab:
            case 0x20b:
            case 0x254:
            case 0x255:
            case 0x256:
            case 599:
                Func_41cf20_41b((CVehicle*)veh, 0);
                veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                break;
        }
        return veh;
    }
    delete veh;
    return 0;
}

// Find the nearest directed road link, favoring links aligned with the vehicle's forward axis.
// 0x42dbc0
void FindNearbyDirectedRoadLink_42dbc0(CVehicle* vehicle, unsigned* from, unsigned* to) {
    int column = gPaths.ColumnFromCoordinate(VehiclePos_42d(vehicle)->x);
    int row = gPaths.RowFromCoordinate(VehiclePos_42d(vehicle)->y);
    float offsetX = VehiclePos_42d(vehicle)->x - gPaths.ColumnMin(column);
    float offsetY = VehiclePos_42d(vehicle)->y - gPaths.RowMin(row);
    int firstColumn = column - (offsetX < 200.0);
    int firstRow = row - (offsetY < 200.0);
    int lastColumn = column + (550.0f < offsetX);
    int lastRow = row + (550.0f < offsetY);
    if (firstColumn < 0)
        firstColumn = 0;
    if (firstRow < 0)
        firstRow = 0;
    if (lastColumn > 7)
        lastColumn = 7;
    if (lastRow > 7)
        lastRow = 7;

    unsigned bestFrom = 0xffff;
    unsigned bestTo = 0xffff;
    float best = 99999.9f;
    // scaledPosition is built per link below (the original calls GetPosition there)
    for (int x = firstColumn; x <= lastColumn; ++x) {
        for (int y = firstRow; y <= lastRow; ++y) {
            unsigned area = x + y * 8;
            CPathNode* nodes = gPaths.m_pPathNodes[area];
            if (!nodes)
                continue;
            for (int i = 0; i < gPaths.m_anNumVehicleNodes[area]; ++i) {
                CPathNode* node = &nodes[i];
                CVector start = LinkNodePosition_42d(node);
                CVector* pos = vehicle->GetPosition(); // the original calls GetPosition here
                CVector difference = CVector(start.x - pos->x, start.y - pos->y, start.z - pos->z);
                if (!(sqrtf(difference.MagnitudeSqr()) < 150.0f))
                    continue;
                int linkStart = node->field_10;
                int links = node->m_nNumLinks;
                CVector scaledStart = CVector(start.x, start.y, start.z * 3.0f);
                for (int j = 0; j < links; ++j) {
                    unsigned other = gPaths.m_pNodeLinks[area][linkStart + j].Raw();
                    CPathNode* otherNodes = gPaths.m_pPathNodes[other & 0xffff];
                    if (!otherNodes)
                        continue;
                    CVector end = LinkNodePosition_42d(&otherNodes[other >> 16]);
                    CVector scaledEnd = CVector(end.x, end.y, end.z * 3.0f);
                    CVector* p = vehicle->GetPosition();
                    CVector scaledPosition = CVector(p->x, p->y, p->z * 3.0f);
                    float distance = DistToLine(&scaledStart, &scaledEnd, &scaledPosition);
                    CVector direction = CVector(end.x - start.x, end.y - start.y, end.z - start.z);
                    direction.Normalise();
                    const CVector& up = vehicle->m_matrix->up; // DotProduct inlined, as the original does
                    float facing = direction.x * up.x + direction.y * up.y + direction.z * up.z;
                    float score = (float)((1.0 - facing) * 5.0 + distance);
                    if (score < best) {
                        best = score;
                        bestFrom = area | (unsigned)i << 16;
                        bestTo = other;
                    }
                }
            }
        }
    }
    *from = bestFrom;
    *to = bestTo;
}

// 0x42e090
bool Func_42e090_42f() {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    int index = pool->size;
    if (index) {
        PoolFlags* flags = pool->flags;
        do {
            --index;
            if (!flags[index].free) {
                const CVehicle* vehicle = &pool->objects[index];
                if (vehicle) {
                    const unsigned char mission = vehicle->m_autoPilot.m_nCarMission;
                    if (mission == 0x2d || mission == 0x2e || mission == 0x31 || mission == 0x32)
                        return true;
                }
            }
        } while (index);
    }
    return false;
}
float DotProduct(const CVector& a, const CVector& b); // 0x410150
static CVector* Pos_42f(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
static CPathNode* Node_42f(unsigned a) { return &gPaths.m_pPathNodes[a & 0xffff][a >> 16]; }
static CVector* Pos_42f(char* e) { return Pos_42f((CPlaceable*)e); }
float DistAlongLine2D(float px, float py, float dx, float dy, float x, float y); // 0x4114d0
void Draft_427bc0(CEntity* obj, CEntity* veh, float* speed, float cruise);          // 0x427bc0
void Func_427d40(CEntity* obstacle, CVehicle* vehicle, float* left, float* right);
void Func_428310(CEntity* obstacle, CVehicle* vehicle, float* left, float* right); // 0x428310
void Func_428560(CEntity* obstacle, CVehicle* vehicle, float* left, float* right); // 0x428560

static bool HasTrafficScanFlag_42f(CEntity* entity) {
    return entity->m_ScanCode != gScanCode && (entity->m_flags & 1);
}

// the original's ABS form evaluates the difference twice, so GetPosition is called three times per
// site and the entity's position pointer is rebuilt for each read (the caller compares 4.0 / 8.0 double)
static __forceinline double TrafficObstacleHeight_42f(CEntity* entity, CVehicle* vehicle) {
    double z = Pos_42f(entity)->z;
    if (z - vehicle->GetPosition()->z < 0.0)
        return -((double)Pos_42f(entity)->z - vehicle->GetPosition()->z);
    return (double)Pos_42f(entity)->z - vehicle->GetPosition()->z;
}
static __forceinline double VehicleObstacleHeight_42f(CEntity* entity, CEntity* veh) {
    CMatrix* matrix = entity->m_matrix;
#define POSZ_42f ((matrix ? &matrix->pos : entity->m_placement.GetPos())->z)
    double z = POSZ_42f;
    if (z - veh->GetPosition()->z < 0.0)
        return -((double)POSZ_42f - veh->GetPosition()->z);
    return (double)POSZ_42f - veh->GetPosition()->z;
#undef POSZ_42f
}

// 0x42e0f0
int Draft_42e0f0(CVehicle* veh_, int a2, unsigned nodeAddress) { // nodeAddress: the third argument ([ebp+0x10] 0x42e194), which the draft left out
    CVehicle* veh = veh_;
    if (g_c98fa8 != 0.0f && (a2 < 0xe || a2 > 0x17)) {
        float rr = (float)((unsigned short)rand() * 0.000030517578125);
        if ((int)(rr * 4.0) != 0) // 0x853e30 = _ftol
            return 0;
    }
    int model = ChoosePoliceCarModel(1);
    if (model < 0 || gStreamingInfo[model].loadState != 1)
        return 0;
    CVehicle* police = CreateVehicleForModel(model, 1);
    if (!police)
        return 0;
    CVector spawnPos = gPaths.m_pPathNodes[nodeAddress & 0xffff][nodeAddress >> 16].GetPos();
    CVector pos = CVector(spawnPos.x, spawnPos.y, spawnPos.z);
    float bestZ = 1000000000.0f;
    CColPoint cp;
    CEntity* hit = 0;
    if (ProcessVerticalLine(&pos, 1000.0f, &cp, &hit, 1, 0, 0, 0, 1, 0, 0))
        bestZ = cp.point.z;
    if (ProcessVerticalLine(&pos, -1000.0f, &cp, &hit, 1, 0, 0, 0, 1, 0, 0)) {
        float cz = cp.point.z;
        if (fabs(cz - pos.z) < fabs(bestZ - pos.z))
            bestZ = cz;
    }
    if (bestZ <= (float)1000000000.0) {
        pos.z = police->GetHeightAboveRoad() + bestZ; // the vtable slot 0x35 of CVehicle (0x6f21c0)
        float rad = gModelInfos[police->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        short count = 1;
        if (((CEntity*)police)->IsOnScreen() || !gCamera.IsSphereVisible(&pos, rad)) {
            FindObjectsInRange(&pos, rad, 1, &count, 2, 0, 0, 1, 1, 0, 0);
        }
        if (count == 0) {
            veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
            veh->m_autoPilot.m_nCarDrivingStyle = 2;
            veh->m_vehicleLowerFlagBytes[2] |= 8;
            unsigned char spd = (unsigned char)(int)((float)veh->m_autoPilot.m_nCruiseSpeed + 10.0f);
            veh->m_autoPilot.m_nCruiseSpeed = (char)spd;
            float fwd[3];
            ((CPlaceable*)veh)->GetForward((CVector*)fwd);
            float k = (float)spd * (float)0.019999999552965164;
            veh->m_vecMoveSpeed.x = fwd[0] * k;
            veh->m_vecMoveSpeed.y = fwd[1] * k;
            veh->m_vecMoveSpeed.z = fwd[2] * k;
            SetUpCarOccupants(veh, a2, 2, 1, 1, 99);
            *((CPlaceable*)police)->m_matrix = *((CPlaceable*)veh)->m_matrix; // 0x42e412: ecx = police's matrix (the draft passed police itself)
            ((CPlaceable*)police)->SetPosnV(&pos);
            police->m_vecMoveSpeed.x = veh->m_vecMoveSpeed.x;
            police->m_vecMoveSpeed.y = veh->m_vecMoveSpeed.y;
            police->m_vecMoveSpeed.z = veh->m_vecMoveSpeed.z;
            police->m_vehicleLowerFlagBytes[0] |= 1;
            police->m_typeStatus = (police->m_typeStatus & 7) | 0x18;
            police->ChangeLawEnforcerState(1);
            WorldAdd(police);
            if (police->m_nVehicleType == 9)
                ((CBike*)police)->PlaceOnRoadProperly();
            else
                ((CAutomobile*)police)->AutomobileSetup();
            Func_41cf20_41b(police, 1);
            veh->m_driver->m_nFourthPedFlags |= 0x800;
            for (int i = 0; i < veh->m_nMaxPassengers; ++i) {
                CPed* pass = veh->m_passengers[i];
                if (pass)
                    pass->m_nFourthPedFlags |= 0x800;
            }
            CTaskComplexCarDriveWander* task = new CTaskComplexCarDriveWander(police, 0, 10.0f);
            CPed* pdrv = police->m_driver;
            pdrv->GetIntelligence()->GetTaskManager()->SetTask((CTask*)task, 4, false);
            CEventAcquaintancePedHate ev(veh->m_driver);
            ev.field_e = 0x451;
            pdrv->GetIntelligence()->GetEventGroup()->Add(&ev, false); // +0x68 in the asm (the draft had +0x20)
            police->m_vehicleLowerFlagBytes[0] |= 0x40;
            police->m_nExtendedRemovalRange = 0xff;
            return 1;
        }
    }
    delete police;
    return 0;
}

// 0x42e580
char Draft_42e580(CVehicle* veh_, int a2) {
    CVehicle* veh = veh_;
    char spawnedAny = 0;
    float rr = (float)((unsigned short)rand() * 0.000030517578125);
    int r = (int)(rr * 100.0); // 0x853e30 = _ftol
    float rad = gModelInfos[veh->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    veh->m_nForcedRandomRouteSeed = (short)veh->m_randomSeed;
    int num = (r > 0x32 ? 1 : 0) + 2;
    CVehicle* prev = veh;
    for (int i = 0; i < num; ++i) {
        CVehicle* car = CreateVehicleForModel(veh->m_modelIndex, 1);
        if (!car)
            continue;
        CMatrixLink* m = veh->m_matrix;
        float spacing = (rad + rad + (float)2.5) * (float)(i + 1);
        CVector* vp = ((CPlaceable*)veh)->GetPosition();
        CVector pos = CVector(
            vp->x - spacing * m->up.x,
            vp->y - spacing * m->up.y,
            vp->z - spacing * m->up.z);
        float bestZ = 1000000000.0f;
        CColPoint cp;
        CEntity* hit = 0;
        if (ProcessVerticalLine(&pos, 1000.0f, &cp, &hit, 1, 0, 0, 0, 1, 0, 0))
            bestZ = cp.point.z;
        if (ProcessVerticalLine(&pos, -1000.0f, &cp, &hit, 1, 0, 0, 0, 1, 0, 0)) {
            float cz = cp.point.z;
            if (fabs(cz - pos.z) < fabs(bestZ - pos.z))
                bestZ = cz;
        }
        if (bestZ <= (float)1000000000.0) {
            pos.z = car->GetHeightAboveRoad() + bestZ;
            short count = 0;
            FindObjectsInRange(&pos, rad, 1, &count, 2, 0, 0, 1, 1, 0, 0);
            if (count == 0) {
                if (!spawnedAny) {
                    float spd = (float)veh->m_autoPilot.m_nCruiseSpeed;
                    veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
                    veh->m_autoPilot.m_nCarDrivingStyle = 2;
                    float fwd[3];
                    ((CPlaceable*)veh)->GetForward((CVector*)fwd);
                    float k = spd * (float)0.019999999552965164;
                    veh->m_vecMoveSpeed.x = fwd[0] * k;
                    veh->m_vecMoveSpeed.y = fwd[1] * k;
                    veh->m_vecMoveSpeed.z = fwd[2] * k;
                }
                *((CPlaceable*)car)->m_matrix = *((CPlaceable*)veh)->m_matrix; // the draft passed car itself as the destination (this) of 0x5b1e10
                float* cp2 = EntityPos_427520((CPlaceable*)car);
                cp2[0] = pos.x;
                cp2[1] = pos.y;
                cp2[2] = pos.z;
                car->m_vecMoveSpeed.x = veh->m_vecMoveSpeed.x;
                car->m_vecMoveSpeed.y = veh->m_vecMoveSpeed.y;
                car->m_vecMoveSpeed.z = veh->m_vecMoveSpeed.z;
                car->m_vehicleFlagBytes[3] |= 8;
                car->m_typeStatus = (veh->m_typeStatus & 0xf8) | (car->m_typeStatus & 7);
                WorldAdd(car);
                if (car->m_nVehicleType == 9)
                    ((CBike*)car)->PlaceOnRoadProperly();
                else if (car->m_nVehicleType == 0)
                    ((CAutomobile*)car)->AutomobileSetup();
                SetUpCarOccupants(car, a2, 0, 1, 0, 99);
                CTaskComplexCarDriveWander* task = new CTaskComplexCarDriveWander(car, 0, 10.0f);
                CPed* cdrv = car->m_driver;
                cdrv->GetIntelligence()->GetTaskManager()->SetTask((CTask*)task, 4, false);
                car->m_autoPilot.m_nCruiseSpeed = veh->m_autoPilot.m_nCruiseSpeed;
                float f = veh->m_autoPilot.m_speed - (float)i;
                car->m_autoPilot.m_speed = f < 0.0f ? 0.0f : f;
                car->m_autoPilot.m_nCarDrivingStyle = veh->m_autoPilot.m_nCarDrivingStyle;
                car->m_autoPilot.m_nCarMission = veh->m_autoPilot.m_nCarMission;
                car->m_randomSeed = veh->m_randomSeed;
                car->m_nForcedRandomRouteSeed = veh->m_nForcedRandomRouteSeed;
                car->m_autoPilot.m_TargetEntity = prev;
                ((CEntity*)prev)->RegisterReference(&car->m_autoPilot.m_TargetEntity);
                spawnedAny = 1;
                prev = car;
                continue;
            }
        }
        delete car;
    }
    return spawnedAny;
}

// 0x42ea20
bool Draft_42ea20(int maxDist) {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i != 0;) {
        --i;
        if (pool->flags[i].free)
            continue;
        CVehicle* v = &pool->objects[i];
        if (!v || !(v->m_vehicleFlagBytes[0] & 1))
            continue;
        switch ((char)v->m_autoPilot.m_nCarMission) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 0x15:
            case 0x17:
            case 0x1a:
            case 0x23:
            case 0x28:
            case 0x2b:
            case 0x2c:
            case 0x3b:
            case 0x40: {
                CVector* vp = (CVector*)EntityPos_427520(v);
                CVector ppos;
                CVector* pp = FindPlayerCoors_560ce0(&ppos, -1);
                CVector diff = *pp - *vp;
                float distance = diff.Magnitude();
                if (distance <= maxDist)
                    return true;
                break;
            }
        }
    }
    return false;
}

// every vehicle: distant ones removed; those with flag 0x10 of +0x42a within 54.5 m (2D) of the player get
// 0x465b80 (6 or 7 by 0x70c4c0) and lose the flag
// 0x42eb80
void RemoveDistantCars() {
    ObjectPool<CVehiclePoolSlot>* p = gVehiclePool;
    for (int i = p->size; i;) {
        i--;
        CVehicle* v = &p->objects[i];
        if (p->flags[i].free || !v)
            continue;
        RemoveDistantCar(v);
        if (!((char)v->m_vehicleFlagBytes[2] & 0x10))
            continue;
        CVector c = *FindPlayerCoors_560f20(gPlayerIndex);
        CVector* q = v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos();
        float d = sqrt((q->y - c.y) * (q->y - c.y) + (q->x - c.x) * (q->x - c.x));
        if (d < 54.5) {
            GenerateRoadBlockPedsForCar(v,v->m_nPedsPositionForRoadBlock, v->IsLawEnforcementVehicle() ? 6 : 7);
            v->m_vehicleFlagBytes[2] &= 0xef;
        }
    }
}

extern unsigned short gScanCode;                      // 0xc100c0
void ClearScanCodes();                                // 0x57c660
void SlowCarDownForPeds(CPtrListDouble* list, CVehicle* vehicle, float x1, float y1, float x2, float y2, float* speed,
                        float cruise); // 0x426e70

// the vehicle slows down for peds in the repeat sectors around it (11 m, the player's 44 m); bit 1 of
// +0x3db is kept
// name: gta-reversed CCarCtrl::ScanForPedDanger(CVehicle*) (called from the vehicles' ProcessControl, sets m_scannedForPeds)
// 0x42ecb0
void ScanForPedDanger(CVehicle* veh) {
    float r = veh == FindPlayerVehicle(-1, false) ? 44.0f : 11.0f;
    unsigned char keep = veh->m_autoPilot.m_nCarCtrlFlags >> 1 & 1;
    float x1 = PLACEABLE_POS(veh)->x - r;
    float x2 = PLACEABLE_POS(veh)->x + r;
    float y1 = PLACEABLE_POS(veh)->y - r;
    float y2 = PLACEABLE_POS(veh)->y + r;
    int sx1 = (int)floor((float)(x1 / 50.0 + 60.0));
    sx1 = sx1 <= 0 ? 0 : sx1;
    int sy1 = (int)floor((float)(y1 / 50.0 + 60.0));
    sy1 = sy1 <= 0 ? 0 : sy1;
    int sx2 = (int)floor((float)(x2 / 50.0 + 60.0));
    if (sx2 >= 0x77)
        sx2 = 0x77;
    int sy2 = (int)floor((float)(y2 / 50.0 + 60.0));
    if (sy2 >= 0x77)
        sy2 = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    float speed = (float)veh->m_autoPilot.m_nCruiseSpeed;
    for (int y = sy1; y <= sy2; y++)
        for (int x = sx1; x <= sx2; x++)
            SlowCarDownForPeds(&gRepeatSectors[(x & 0xf) + (y & 0xf) * 16].lists[1], veh, x1, y1,
                               x2, y2, &speed, (float)veh->m_autoPilot.m_nCruiseSpeed);
    veh->m_vehicleFlagBytes[1] |= 0x20;
    // the original computes the bit-1 change in a temporary and XORs it into the field; the single
    // statement `flags ^= (keep << 1 ^ flags) & 2` makes the compiler fold it into one load
    unsigned char flip = (keep << 1) ^ veh->m_autoPilot.m_nCarCtrlFlags;
    flip &= 2;
    veh->m_autoPilot.m_nCarCtrlFlags ^= flip;
}

static CVector* VehiclePos_42d(CVehicle* v) { return v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement; }

// 0x42ef00
void Func_42ef00_434(CEntity* other, CEntity* vehicle, float* speed, float cruise) {
    CEntity* obstacle = other;
    CEntity* car = vehicle;
    CVector forward = TrafficForward2D(car->m_matrix);
    const CVector& a = *Pos_42f(other);
    const CVector& b = *Pos_42f(vehicle);
    if ((a.y - b.y) * forward.y + (a.x - b.x) * forward.x < 0.0)
        return;

    volatile float vx = (float)(60.0 * ((CPhysical*)other)->m_vecMoveSpeed.x);
    volatile float vy = (float)(60.0 * ((CPhysical*)other)->m_vecMoveSpeed.y);
    float cruiseX = cruise * forward.x;
    float cruiseY = cruise * forward.y;
    if (!obstacle->m_matrix) {
        obstacle->AllocateMatrix();
        obstacle->m_placement.UpdateMatrix(obstacle->m_matrix);
    }
    // sic: the original guards the same object twice in a row (two AllocateMatrix/UpdateMatrix pairs)
    if (!obstacle->m_matrix) {
        obstacle->AllocateMatrix();
        obstacle->m_placement.UpdateMatrix(obstacle->m_matrix);
    }
    CVector obstacleForward = TrafficForward2D(obstacle->m_matrix);
    float dx = vx - cruiseX;
    float dy = vy - cruiseY;
    float time = TrafficFrontEdgeCrossing_4278e0(other, vehicle, dx, dy, &forward, &obstacleForward);
    float reverse = TrafficCornerEntry_427520(vehicle, other, -dx, -dy, &obstacleForward, &forward);
    if (reverse <= time)
        time = reverse;
    if (!(time > 0.0f))
        return;

    if (time < 1.5f) {
        ((CVehicle*)vehicle)->m_autoPilot.m_nCarCtrlFlags |= 1;
        void** avoided = &((CVehicle*)vehicle)->m_autoPilot.m_ObstructingEntity;
        *avoided = obstacle;
        obstacle->RegisterReference((CEntity**)avoided);
        if (time < 1.0 / cruise) {
            *speed = 0.0f;
        } else if (time < 3.0 / cruise) {
            *speed = *speed < 1.0f ? *speed : 1.0f;
        } else {
            time = (float)((time - 0.20000000298023224) * 0.7692307829856873);
            if (time < 0.0f)
                time = 0.0f;
            *speed = *speed < time * cruise ? *speed : time * cruise;
        }
    }

    if (!(time > 0.0f && time < 0.5f) || ((char)other->m_typeStatus & 7) != 2 || gTimeMs - ((CVehicle*)vehicle)->m_autoPilot.m_nTimeSwitchedToRealPhysics <= 15000 || gTimeMs - ((CVehicle*)other)->m_autoPilot.m_nTimeSwitchedToRealPhysics <= 15000)
        return;

    float dot = car->m_matrix->up.y * obstacle->GetMatrix()->up.y + car->m_matrix->up.x * obstacle->GetMatrix()->up.x;
    if (other != FindPlayerVehicle(-1, false) && dot < -0.5f && (uintptr_t)vehicle < (uintptr_t)other) {
        float minimum = (float)(cruise * 0.20000000298023224);
        if (minimum < *speed)
            minimum = *speed;
        *speed = minimum;
        if (((char)vehicle->m_typeStatus & 0xf8) == 0x10)
            SlowVehicleAtPathNode((CVehicle*)car);
        ((CVehicle*)vehicle)->m_autoPilot.m_nCarDrivingStyle = 2;
        ((CVehicle*)vehicle)->m_autoPilot.m_nTempActionTime = gTimeMs + 1000;
    }
}


static SteeringFootprint BuildSteeringFootprint(CEntity* entity, float dx, float dy, bool obstacle) {
    SteeringFootprint footprint;
    CMatrix* matrix = (CMatrix*)entity->m_matrix;
    const float* bounds = SteeringBounds_428(entity);
    const double margin = 0.20000000298023224;
    float dotUp = dx * matrix->up.x + dy * matrix->up.y;
    float dotRight = dx * matrix->right.x + dy * matrix->right.y;
    bool minY = obstacle ? 0.0f <= dotUp : dotUp <= 0.0f;
    bool minX = obstacle ? 0.0f <= dotRight : dotRight <= 0.0f;
    CVector horizontalOrigin = CVector((float)(bounds[0] - margin),
                                (float)(minY ? bounds[1] - margin : bounds[4] + margin), 0.0f);
    CVector horizontalAxis = CVector((float)((bounds[3] + margin) - bounds[0] - margin), 0.0f, 0.0f);
    CVector verticalOrigin = CVector((float)(minX ? bounds[0] - margin : bounds[3] + margin),
                              (float)(bounds[1] - margin), 0.0f);
    CVector verticalAxis = CVector(0.0f, (float)((bounds[4] + margin) - bounds[1] - margin), 0.0f);
    MultiplyMatrixWithVector(&footprint.horizontalOrigin, matrix, &horizontalOrigin);
    Multiply3x3_MV(&footprint.horizontalAxis, matrix, &horizontalAxis);
    MultiplyMatrixWithVector(&footprint.verticalOrigin, matrix, &verticalOrigin);
    Multiply3x3_MV(&footprint.verticalAxis, matrix, &verticalAxis);
    return footprint;
}

// defined in src/Entity/Vehicle/CarCtrl.cpp (0x422c80); declared here
bool TestForThisAngle(float heading, const CVector* originX, const CVector* axisX,
                                        const CVector* originY, const CVector* axisY, const CVector* obstacleOriginX, const CVector* obstacleAxisX,
                                        const CVector* obstacleOriginY, const CVector* obstacleAxisY, float vx, float vy, float speed,
                                        bool obstacleWider);

// the vehicle's forward slope, slow the vehicle down (0x427bc0)
// 0x42f300
void Func_42f300(CPtrNode** list, CEntity* v, float x1, float y1, float x2, float y2, float* speed, float cruise) {
    // the node pointer lives in the list parameter's slot (the original reuses it as the loop variable)
    for (list = (CPtrNode**)*list; list;) {
        CPtrNode* n = (CPtrNode*)list;
        CEntity* o = (CEntity*)n->item;
        list = (CPtrNode**)n->next;
        if (o->m_ScanCode == gScanCode)
            continue;
        o->m_ScanCode = gScanCode;
        int m = o->m_modelIndex;
        if (m != g_93fe04 && m != g_93fe08 && m != g_93fe0c)
            continue;
        CVector c;
        o->GetBoundCentre(&c);
        if (!(c.x > x1) || !(c.x < x2) || !(c.y > y1) || !(c.y < y2))
            continue;
        if (!(fabs(c.z - v->GetPosition()->z) < 10.0f))
            continue;
        CMatrix* m14 = v->m_matrix;
        CVector* vp = v->GetPosition();
        float d = DistAlongLine2D(vp->x, v->GetPosition()->y, m14->up.x, m14->up.y, c.x, c.y);
        CVector f;
        double dz = v->GetForward(&f)->z * d;
        float z = (float)(v->GetPosition()->z + dz);
        float e = c.z - z;
        if (!(0.0f <= e))
            e = -e;
        if (!(e < 3.0))
            continue;
        Draft_427bc0(o, v, speed, cruise);
    }
}

// 0x42f4b0
void ScanSteeringVehicles_42f(CPtrNode** list, CVehicle* vehicle, CEntity* ignore,
                              float x1, float y1, float x2, float y2, float* left, float* right) {
    // the node pointer lives in the list parameter's slot (the original reuses it as the loop variable)
    for (list = (CPtrNode**)*list; list;) {
        CPtrNode* n = (CPtrNode*)list;
        CEntity* entity = (CEntity*)n->item;
        list = (CPtrNode**)n->next;
        if (!HasTrafficScanFlag_42f(entity) || entity == ignore)
            continue;
        entity->m_ScanCode = gScanCode;
        CVector centre;
        entity->GetBoundCentre(&centre);
        if (centre.x > x1 && centre.x < x2 && centre.y > y1 && centre.y < y2 && VehicleObstacleHeight_42f(entity, vehicle) < 8.0 && entity != vehicle && (!((char)vehicle->m_vehicleFlagBytes[3] & 8) || !(((CVehicle*)entity)->m_vehicleFlagBytes[3] & 8)))
            Func_427d40(entity, vehicle, left, right);
    }
}

// 0x42f610
void ScanSteeringPeds_42f(CPtrNode** list, CVehicle* vehicle, CEntity* ignore,
                          float x1, float y1, float x2, float y2, float* left, float* right) {
    // the node pointer lives in the list parameter's slot (the original reuses it as the loop variable)
    for (list = (CPtrNode**)*list; list;) {
        CPtrNode* node = (CPtrNode*)list;
        CPed* entity = (CPed*)node->item; // the ped list
        list = (CPtrNode**)node->next;
        if (!HasTrafficScanFlag_42f(entity) || entity == ignore)
            continue;
        entity->m_ScanCode = gScanCode;
        if (Pos_42f(entity)->x > x1 && Pos_42f(entity)->x < x2 && Pos_42f(entity)->y > y1 && Pos_42f(entity)->y < y2 && TrafficObstacleHeight_42f(entity, vehicle) < 4.0 && entity->m_pContactEntity != vehicle && entity->m_attachedTo != vehicle)
            Func_428310(entity, vehicle, left, right);
    }
}

// 0x42f780
void ScanSteeringObjects_42f(CPtrNode** list, CVehicle* vehicle,
                             float x1, float y1, float x2, float y2, float* left, float* right) {
    for (list = (CPtrNode**)*list; list;) {
        CPtrNode* node = (CPtrNode*)list;
        CEntity* entity = (CEntity*)node->item;
        list = (CPtrNode**)node->next;
        if (!HasTrafficScanFlag_42f(entity))
            continue;
        entity->m_ScanCode = gScanCode;
        if (!(Pos_42f(entity)->x > x1 && Pos_42f(entity)->x < x2 && Pos_42f(entity)->y > y1 && Pos_42f(entity)->y < y2 && TrafficObstacleHeight_42f(entity, vehicle) < 8.0))
            continue;
        CMatrixLink*& matrix = entity->m_matrix;
        if (!matrix) {
            entity->AllocateMatrix();
            entity->m_placement.UpdateMatrix(matrix);
        }
        if (0.8999999761581421 < matrix->at.z)
            Func_428560(entity, vehicle, left, right);
    }
}

// a vehicle at cur (coming from prev) may take next: not back to prev, same water flag (0x80; or model
// 0x21b), the node's turn rule (type +0x1a >> 4: 1 / 2 turns on the right side and free of vehicles,
// 5 / 10 / 8 / 9 size limits) and the highway / 0x10 / 0x20 flags; blocked (bool 1) refuses most
// 0x42f900
bool Func_42f900(CVehicle* v, unsigned prev, unsigned cur, unsigned next, char blocked, char unused) {
    CVehicle* v_t = v;
    CPathNode* nb = gPaths.m_pPathNodes[next & 0xffff];
    if (!nb || ((unsigned short)prev == (unsigned short)next && prev >> 16 == next >> 16))
        return false;
    CPathNode* c = Node_42f(cur);
    CPathNode* n = &nb[next >> 16];
    if ((n->f18_7 ^ c->f18_7) && v_t->m_modelIndex != 0x21b) // the sign bit of the two +0x18 bytes differs
        return false;
    CBaseModelInfo* mi = gModelInfos[v_t->m_modelIndex];
    switch (n->f1a_hi) {
        case 1:
        case 2: {
            if (v_t->m_nCreatedBy == 2)
                return false;
            CPed* drv = v_t->m_driver;
            if (drv && drv->m_createdBy == 2)
                return false;
            if (n->f1a_hi == 1) {
                if (((CVehicleModelInfo*)mi)->m_nVehicleClass == 5)
                    return false;
                if (!blocked) {
                    CVector* vp = Pos_42f(v_t);
                    CVector np = n->GetPos();
                    CVector d1 = CVector(np.x - vp->x, np.y - vp->y, np.z - vp->z);
                    CVector cp = c->GetPos();
                    np = n->GetPos();
                    CVector d2 = CVector(np.x - cp.x, np.y - cp.y, np.z - cp.z);
                    CVector x;
                    if (!(0.0f <= (x = CrossProduct(d2, d1)).z))
                        return false;
                }
            } else if (!blocked) {
                CVector* vp = Pos_42f(v_t);
                CVector np = n->GetPos();
                CVector d = CVector(np.x - vp->x, np.y - vp->y, np.z - vp->z);
                CVector r = v_t->GetRight(); // 0x41db90 is CPlaceable::GetRight (by value)
                if (!(DotProduct(r, d) >= 0.0f))
                    return false;
            }
            if (v_t->IsLawEnforcementVehicle())
                return false;
            if (((CVehicleModelInfo*)gModelInfos[v_t->m_modelIndex])->m_nVehicleClass == 5)
                return false;
            drv = v_t->m_driver;
            if (drv && drv->m_pedType == 0x14)
                return false;
            if (Func_42e090_42f())
                return false;
            short count;
            CVector np = n->GetPos();
            FindObjectsInRange(&np, 5.0f, true, &count, 2, 0, false, true, false, false, false);
            return count == 0;
        }
        case 5:
        case 10:
            if (blocked)
                return false;
            if (mi->m_pColModel->m_vecMax.z < 2.0f)
                return false;
            break;
        case 8:
        case 9: {
            if (blocked)
                return false;
            CColModel* cm = mi->m_pColModel;
            if (1.5f < cm->m_vecMax.z || 2.0f < cm->m_vecMax.x || 4.0f < cm->m_vecMax.y)
                return false;
            break;
        }
    }
    if (v_t->m_nCreatedBy == 2 && (char)v_t->m_autoPilot.m_nCarMission == 1 && n->f19_2 && !c->f19_2)
        return false;
    if (n->f18_4 && !c->f18_4)
        return false;
    if (n->f18_5 && !c->f18_5)
        return false;
    return blocked == 0;
}

void InitRandomOrder(int n);                                                                          // 0x422900
int GetRandomOrderItem(int i);                                                                        // 0x422930
char FindPathDirection(unsigned a, unsigned b, unsigned c, bool* sharp);                              // 0x423410
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
static CCarPathLink* CarLink_42f(unsigned short l) { return &gPaths.m_pNaviNodes[l >> 10][l & 0x3ff]; }

// the vehicle's autopilot (+0x390) moves on to a random next node: first one the vehicle may take in the
// lane's turn direction, then any not back and not into a 0x20 area, then any with lanes our way, else
// back; node types 1 / 2 / 10 / 9 set temp actions, then lanes, directions and the time to the node
// 0x42fcf0
// name: Android CCarCtrl::PickNextNodeRandomly; it is the default branch of the node strategy switch (0x434cd0)
void PickNextNodeRandomly(CVehicle* v_) {
    CVehicle* v = v_;
    char oneWay = 0;
    if ((unsigned short)v->m_nForcedRandomRouteSeed)
        srand(((unsigned short)v->m_nForcedRandomRouteSeed));
    if (!gPaths.m_pPathNodes[(unsigned short)v->m_autoPilot.m_currentAddress.Raw()])
        return;
    unsigned nxt = v->m_autoPilot.m_startingRouteNode.Raw();
    if (!gPaths.m_pPathNodes[(unsigned short)nxt])
        return;
    unsigned short nl = v->m_autoPilot.m_nNextPathNodeInfo;
    if (!gPaths.m_pPathNodes[nl >> 10])
        return;
    CPathNode* nNode = Node_42f(nxt);
    int numLinks = nNode->m_nNumLinks;
    unsigned area = nxt & 0xffff;
    CCarPathLink* lk = CarLink_42f(nl);
    unsigned char lanes, other;
    if (lk->node.m_wAreaId == (unsigned short)nxt && lk->node.m_wNodeId == (unsigned short)(nxt >> 16)) {
        lanes = lk->field_b;
        other = lk->field_b & 0x38;
    } else {
        lanes = lk->field_b >> 3;
        other = lk->field_b & 7;
    }
    if (!other)
        oneWay = 1;
    unsigned char mask = 0;
    if (v->m_autoPilot.m_nNextLane == 0)
        mask = 4;
    if (v->m_autoPilot.m_nNextLane == (lanes & 7) - 1)
        mask |= 2;
    if ((lanes & 7) < 3 || mask == 0)
        mask |= 1;
    unsigned cur = v->m_autoPilot.m_currentAddress.Raw();
    v->m_autoPilot.m_endingRouteNode.SetRaw(cur);
    v->m_autoPilot.m_currentAddress = v->m_autoPilot.m_startingRouteNode;
    switch (v->m_modelIndex) {
        case 0x193:
        case 0x196:
        case 0x1af:
        case 0x1b5:
        case 0x1bb:
        case 0x1c7:
        case 0x202:
        case 0x203:
        case 0x20c:
            mask = 1;
            break;
    }
    InitRandomOrder(numLinks);
    unsigned short newLink;
    int i;
    for (i = 0; i < numLinks; i++) {
        int li = nNode->field_10 + GetRandomOrderItem(i);
        unsigned cand = gPaths.m_pNodeLinks[area][li].Raw();
        v->m_autoPilot.m_startingRouteNode.SetRaw(cand);
        if (!gPaths.m_pPathNodes[cand & 0xffff])
            continue;
        bool sharp;
        char dir = FindPathDirection(cur, v->m_autoPilot.m_currentAddress.Raw(), cand, &sharp);
        newLink = gPaths.m_pNaviLinks[area][li];
        char b1 = 0, b2 = 0;
        if (!gPaths.m_pPathNodes[newLink >> 10] || ((v->m_typeStatus & 0xf8) == 0x10 && sharp))
            continue;
        CCarPathLink* l = CarLink_42f(newLink);
        unsigned char there;
        if (l->node.m_wAreaId == (unsigned short)nxt && l->node.m_wNodeId == (unsigned short)(nxt >> 16)) {
            if (!(l->field_b & 0x38))
                b1 = 1;
            there = l->field_b & 7;
        } else {
            if (!(l->field_b & 7))
                b1 = 1;
            there = l->field_b & 0x38;
        }
        if (!there)
            b2 = 1;
        if (Func_42f900(v, cur, nxt, cand, b1, b2) && (dir & mask) && (!oneWay || !b2))
            goto found;
    }
    for (int pass = 0; pass < 2; pass++)
        for (i = 0; i < numLinks; i++) {
            int li = nNode->field_10 + GetRandomOrderItem(i);
            unsigned cand = gPaths.m_pNodeLinks[area][li].Raw();
            v->m_autoPilot.m_startingRouteNode.SetRaw(cand);
            if (!gPaths.m_pPathNodes[cand & 0xffff])
                continue;
            newLink = gPaths.m_pNaviLinks[area][li];
            if (!gPaths.m_pPathNodes[newLink >> 10])
                continue;
            CCarPathLink* l = CarLink_42f(newLink);
            unsigned char there;
            if (l->node.m_wAreaId == (unsigned short)nxt && l->node.m_wNodeId == (unsigned short)(nxt >> 16))
                there = l->field_b & 0x38;
            else
                there = l->field_b & 7;
            if (cand == cur)
                continue;
            if (pass == 0) {
                if (there && (!Node_42f(cand)->f18_5 || Node_42f(cur)->f18_5))
                    goto found;
            } else if (there)
                goto found;
        }
    v->m_autoPilot.m_startingRouteNode.SetRaw(cur);
    newLink = v->m_autoPilot.m_nNextPathNodeInfo;
found:
    if (v->m_autoPilot.m_startingRouteNode.Raw() == cur && (v->m_typeStatus & 0xf8) != 0x18) {
        v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
        v->m_autoPilot.m_nTempAction = 0;
        v->m_autoPilot.m_nTimeToStartMission = gTimeMs + 2000;
        v->m_autoPilot.m_nTimeSwitchedToRealPhysics = gTimeMs;
        v->m_restFrames = 0;
    }
    unsigned char type = Node_42f(v->m_autoPilot.m_startingRouteNode.Raw())->f1a_hi;
    if (type == 1 || type == 2) {
        v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
        v->m_autoPilot.m_nTempAction = 0;
        v->m_autoPilot.m_nTimeToStartMission = gTimeMs + 2000;
        // the original's 16-bit store at +0x3b9: low byte m_nCarDrivingStyle (0), high byte m_nCarMission
        v->m_autoPilot.m_nCarDrivingStyle = 0;
        v->m_autoPilot.m_nCarMission = type == 1 ? 0x2e : 0x2d;
        v->m_restFrames = 0;
        v->m_autoPilot.m_nTimeSwitchedToRealPhysics = gTimeMs;
    } else if (type == 10) {
        v->m_autoPilot.m_nTempAction = 1;
        v->m_autoPilot.m_nTempActionTime = gTimeMs + 10000;
        if ((v->m_typeStatus & 0xf8) == 0x10)
            (&v->m_autoPilot)->ModifySpeed(0.0f);
    }
    if (Node_42f(v->m_autoPilot.m_currentAddress.Raw())->f1a_hi == 9 && v->m_nCreatedBy != 2) {
        v->m_autoPilot.m_nTempAction = 1;
        v->m_autoPilot.m_nTempActionTime = gTimeMs + 4500;
        if ((v->m_typeStatus & 0xf8) == 0x10)
            (&v->m_autoPilot)->ModifySpeed(0.0f);
    }
    v->m_autoPilot.field_c += v->m_autoPilot.field_10;
    char oldDir = v->m_autoPilot.field_25;
    v->m_autoPilot.m_nPreviousPathNodeInfo = v->m_autoPilot.m_nCurrentPathNodeInfo;
    v->m_autoPilot.m_nCurrentPathNodeInfo = v->m_autoPilot.m_nNextPathNodeInfo;
    v->m_autoPilot.field_25 = v->m_autoPilot.field_26;
    v->m_autoPilot.m_nCurrentLane = v->m_autoPilot.m_nNextLane;
    v->m_autoPilot.field_24 = oldDir;
    v->m_autoPilot.m_nNextPathNodeInfo = newLink;
    unsigned nn = v->m_autoPilot.m_startingRouteNode.Raw();
    int numLanes;
    if ((unsigned short)nxt < (unsigned short)nn || ((unsigned short)nxt == (unsigned short)nn && (unsigned short)(nxt >> 16) < (unsigned short)(nn >> 16))) {
        v->m_autoPilot.field_26 = -1;
        numLanes = gPaths.m_pPathNodes[newLink >> 10] ? CarLink_42f(newLink)->field_b >> 3 & 7 : 1;
    } else {
        v->m_autoPilot.field_26 = 1;
        numLanes = gPaths.m_pPathNodes[newLink >> 10] ? CarLink_42f(newLink)->field_b & 7 : 1;
    }
    CCarPathLink* la = CarLink_42f(v->m_autoPilot.m_nCurrentPathNodeInfo);
    CCarPathLink* lb = CarLink_42f(newLink);
    float k = (float)0.009999999776482582;
    float dxA = (char)la->dirX * k * v->m_autoPilot.field_25, dyA = (char)la->dirY * k * v->m_autoPilot.field_25;
    float dxB = (char)lb->dirX * k * v->m_autoPilot.field_26, dyB = v->m_autoPilot.field_26 * (char)lb->dirY * k;
    CPathNode* pc = Node_42f(v->m_autoPilot.m_currentAddress.Raw());
    CPathNode* pn = Node_42f(v->m_autoPilot.m_startingRouteNode.Raw());
    float ex = pn->field_8 * 0.125f - pc->field_8 * 0.125f;
    float ey = pn->field_a * 0.125f - pc->field_a * 0.125f;
    if (256.0f < ex * ex + ey * ey && --v->m_autoPilot.field_50 == 0) {
        v->m_autoPilot.field_50 = (rand() & 3) + 4;
        if (rand() < 0x3fff)
            v->m_autoPilot.m_nNextLane++;
        else
            v->m_autoPilot.m_nNextLane--;
    }
    int lane = v->m_autoPilot.m_nNextLane;
    if (numLanes - 1 <= lane)
        lane = numLanes - 1;
    v->m_autoPilot.m_nNextLane = (char)lane < 1 ? 0 : (char)lane;
    if (v->m_autoPilot.m_nCarCtrlFlags & 8)
        v->m_autoPilot.m_nNextLane = 0;
    else if (v->m_autoPilot.m_nCarCtrlFlags & 0x10)
        v->m_autoPilot.m_nNextLane = numLanes - 1 < 0 ? 0 : (char)(numLanes - 1);
    if ((v->m_typeStatus & 0xf8) != 0x10)
        return;
    float offA = (float)((v->m_autoPilot.m_nCurrentLane + la->OneWayLaneOffset()) * 5.400000095367432);
    float offB = (float)((v->m_autoPilot.m_nNextLane + lb->OneWayLaneOffset()) * 5.400000095367432);
    float p2[3] = {offB * dyB + lb->x * 0.125f, lb->y * 0.125f - dxB * offB, 0.0f};
    float p1[3] = {offA * dyA + la->x * 0.125f, la->y * 0.125f - dxA * offA, 0.0f};
    float len = PathLengthEstimate(p1, p2, v->m_autoPilot.field_25 * (char)la->dirX * k, (char)la->dirY * k * v->m_autoPilot.field_25, (char)lb->dirX * k * v->m_autoPilot.field_26,
                                       (char)lb->dirY * k * v->m_autoPilot.field_26);
    int t = (int)(1000.0 / v->m_autoPilot.m_speed * len);
    v->m_autoPilot.field_10 = t <= 10 ? 10 : t;
}

bool ProcessLineSphere(const float* line, const float* sphere, CColPoint* cp, float* minT); // 0x411500
bool ProcessVerticalLineStoredTri(const float* pos, float z, CVector* out, float* tri);     // 0x4165f0
// the ground height under (x, y) from z: the vehicle's stored triangle, else a vertical line from 1.5 above
// to 2 below, else from +margin to -margin; a hit records the ground entity (+0x48c, flags 0x40000000 /
// 0x80000000 of +0x1c) and resets +0x3e1; no hit keeps the previous height
static __forceinline float GroundHeight_430(CVehicle* v, float x, float y, float z, float margin, CStoredCollPoly* tri, float prev) {
    CColPoint cp;
    CVector p = CVector(x, y, z + margin);
    if (ProcessVerticalLineStoredTri(&p.x, z - margin, &cp.point, &tri->verts[0].x))
        return cp.point.z;
    CEntity* ent;
    p.z = (float)(z + 1.5);
    if (!ProcessVerticalLine(&p, (float)(z - 2.0), &cp, &ent, true, false, false, false, false, false, tri)) {
        p.z = z + margin;
        if (!ProcessVerticalLine(&p, z - margin, &cp, &ent, true, false, false, false, false, false, tri))
            return prev;
    }
    v->m_pEntityWeAreOn = ent;
    v->m_flags ^= (v->m_flags ^ ent->m_flags) & 0x40000000;
    v->m_autoPilot.field_51 = 0;
    v->m_flags = ((ent->m_flags ^ v->m_flags) & 0x7fffffff) ^ ent->m_flags;
    return cp.point.z;
}

// drags a vehicle on rails to target (x, y): its rear point slides on to the circle of the vehicle's
// length (0.95 of its bounding box) around the target, both ends on the ground, the matrix rebuilt from
// them, the position above the road, the turn speed from the heading change (clamped to +-0.5)
// 0x430be0
// name: Android CCarCtrl::DragCarToPoint(vehicle, coors): 0.95 of the model length, line/sphere test, FramesFloating > 16 widens the height range
void DragCarToPoint(CVehicle* v, CVector* target) {
    CVehicle* v_t = v;
    CColModel* cm = gModelInfos[v_t->m_modelIndex]->m_pColModel;
    float len = (float)((cm->m_vecMax.y - cm->m_vecMin.y) * 0.949999988079071);
    float margin = v_t->m_autoPilot.field_51 > 0x10 ? 100.0f : 3.0f;
    CMatrix* m = v_t->m_matrix;
    CVector oldFwd = CVector(m->up.x, m->up.y, m->up.z);
    CVector fwd = CVector(m->up.x, m->up.y, m->up.z);
    CVector* pos = Pos_42f(v_t);
    float rx = pos->x - len * fwd.x * 0.5;
    float ry = Pos_42f(v_t)->y - fwd.y * len * 0.5;
    float tx = target->x, ty = target->y;
    float line[8] = {rx, ry, 0.0f, 0.0f, (float)(fwd.x * 1.5 + rx), (float)(ry + fwd.y * 1.5), (float)(0.0 * 1.5 + 0.0), 0.0f};
    CColSphere sphere; // 0x14 bytes: the callee reads the surface at +0x10 (left unset, as in the original)
    sphere.m_center.x = tx;
    sphere.m_center.y = ty;
    sphere.m_center.z = 0.0f;
    sphere.m_radius = len;
    float minT = 1.0f;
    CColPoint cp;
    float bx, by;
    if (ProcessLineSphere(line, &sphere.m_center.x, &cp, &minT)) {
        bx = cp.point.x;
        by = cp.point.y;
    } else {
        float d = sqrt((ty - ry) * (ty - ry) + (tx - rx) * (tx - rx));
        float k = len / d;
        bx = tx + (rx - tx) * k;
        by = ty + (ry - ty) * k;
    }
    double dz = fwd.z * len * 0.5;
    v_t->m_autoPilot.field_51++;
    float zf = GroundHeight_430(v_t, tx, ty, (float)(dz + Pos_42f(v_t)->z), margin, &v_t->m_FrontCollPoly, v_t->m_fVehicleFrontGroundZ);
    v_t->m_fVehicleFrontGroundZ = zf;
    float zr = GroundHeight_430(v_t, bx, by, (float)(Pos_42f(v_t)->z - dz), margin, &v_t->m_RearCollPoly, v_t->m_fVehicleRearGroundZ);
    v_t->m_fVehicleRearGroundZ = zr;
    float a = atan((zf - zr) / len);
    float c = cos(a);
    m = v_t->m_matrix;
    m->right.x = (ty - by) / len;
    m->right.y = -((tx - bx) / len);
    m->right.z = 0.0f;
    m->up.x = -c * m->right.y;
    m->up.y = c * m->right.x;
    m->up.z = sin(a);
    CVector up;
    up = CrossProduct(m->right, m->up);
    m->at.x = up.x;
    m->at.y = up.y;
    m->at.z = up.z;
    CVector p;
    p.x = (tx + bx) * 0.5;
    p.y = (ty + by) * 0.5;
    float mz = (zr + zf) * 0.5;
    p.z = v_t->GetHeightAboveRoad() + mz;
    v_t->UpdateLightingFromStoredPolys();
    if (v_t->m_matrix)
        v_t->m_matrix->pos = p;
    else
        *v_t->m_placement.GetPos() = p;
    CVector t;
    t = CrossProduct(v_t->m_matrix->up, oldFwd);
    float turn = (float)(t.z * -10.0);
    if (!(turn < 0.5f))
        turn = 0.5f;
    else if (turn <= -0.5f)
        turn = -0.5f;
    v_t->m_steerAngle = turn;
}

// 0x431280
void Func_431280(CVehicle* param_1) {
    CEntity* v;
    if (FindPlayerVehicle(-1, false) != 0)
        v = FindPlayerVehicle(-1, false);
    else
        v = FindPlayerPed(-1);
    param_1->m_autoPilot.m_TargetEntity = v;
    Draft_42b4a0((CHeli*)param_1);
}

float GetATanOfXY(float, float);           // 0x54cbd0
CVector* FindPlayerCoors_560ce0(CVector* out, int player);     // 0x560ce0
void FlyAIPlaneInCertainDirection(CVehicle* v);                     // 0x424610
void Draft_42aeb0(CVehicle* veh, CVehicle* other);                // 0x42aeb0
void Draft_42b0f0(CVehicle* veh, CEntity* target);                // 0x42b0f0
void Draft_42b1d0(CVehicle* veh, CEntity* target);                // 0x42b1d0
void FlyAIHeliInCertainDirection(CHeli* veh, float targetAngle, float dist, char flag); // 0x42b6c0

// 0x4312e0
void Draft_4312e0(CHeli* veh) {
    float* vp = EntityPos_427520(veh);
    // The original asks the player position again for every term (8 FindPlayerCoors calls, in this order).
    CVector ppos1, ppos2, ppos3, ppos4, ppos5, ppos6, ppos7, ppos8;
    CVector* pa = FindPlayerCoors_560ce0(&ppos1, -1);
    CVector* pb = FindPlayerCoors_560ce0(&ppos2, -1);
    float dy = pb->y - vp[1];
    float dx = pa->x - vp[0];
    float angle = GetATanOfXY(dx, dy);
    CVector* pc = FindPlayerCoors_560ce0(&ppos3, -1);
    double dyc = pc->y - vp[1];
    CVector* pe = FindPlayerCoors_560ce0(&ppos4, -1);
    double term1 = (pe->y - vp[1]) * dyc;
    CVector* pf = FindPlayerCoors_560ce0(&ppos5, -1);
    double dxf = pf->x - vp[0];
    CVector* pg = FindPlayerCoors_560ce0(&ppos6, -1);
    float sum = (float)(dxf * (pg->x - vp[0]) + term1);
    float dist = sqrt(sum);
    CVector* ph = FindPlayerCoors_560ce0(&ppos7, -1);
    veh->m_fMaxAltitude = ph->z;
    CVector* pq = FindPlayerCoors_560ce0(&ppos8, -1);
    veh->m_autoPilot.m_vecDestinationCoors.x = pq->x;
    veh->m_autoPilot.m_vecDestinationCoors.y = pq->y;
    veh->m_autoPilot.m_vecDestinationCoors.z = pq->z;
    if (veh->m_autoPilot.m_nCarMission == 0x17) {
        if (dist < (float)15.0)
            veh->m_autoPilot.m_nCarMission = 0x38;
        dist += (float)50.0;
    } else if (veh->m_autoPilot.m_nCarMission == 0x38) {
        if (dist > 18.0f)
            veh->m_autoPilot.m_nCarMission = 0x17;
        angle += (float)PI;
    }
    FlyAIHeliInCertainDirection(veh,angle, dist, 0);
    CEntity* pv = (CEntity*)Func_560df0_41e(-1);
    Draft_42b0f0(veh, pv);
    CEntity* pv2 = (CEntity*)Func_560df0_41e(-1);
    Draft_42d070(veh, pv2);
}

// (name from behaviour) puts the vehicle on the road network: the car node nearest it along its heading
// (+0x14 matrix up), then of that node's links the one nearest it; old / new node +0x390 / +0x394
// (swapped when the vehicle faces the other way), then 0x42d290
// 0x4314d0
void JoinCarWithRoadSystem(CVehicle* v) {
    unsigned best = 0xffff;
    v->m_autoPilot.m_endingRouteNode.m_wAreaId = 0xffff;
    v->m_autoPilot.m_nCurrentPathNodeInfo = 0xffff;
    v->m_autoPilot.m_startingRouteNode.m_wAreaId = (unsigned short)best;
    v->m_autoPilot.m_nPathFindNodesCount = 0;
    v->m_autoPilot.m_currentAddress.m_wAreaId = 0xffff;
    v->m_autoPilot.m_nNextPathNodeInfo = 0xffff;     // +0x3a6 and +0x3a8: the two link shorts of the old -1 int store
    v->m_autoPilot.m_nPreviousPathNodeInfo = 0xffff;
    CMatrixLink* m = v->m_matrix;
    CNodeAddress r = gPaths.FindNodeClosestToCoorsFavourDirection(m ? m->pos : *v->m_placement.GetPos(), 0, m->up.x, m->up.y);
    unsigned near = r.Raw();
    if ((short)near == -1 || !gPaths.m_pPathNodes[near & 0xffff])
        return;
    CPathNode* nn = &gPaths.m_pPathNodes[near & 0xffff][near >> 16];
    int links = nn->m_nNumLinks;
    float bestDist = 999999.875f;
    best = 0xffff;
    for (int i = 0; i < links; i++) {
        unsigned o = gPaths.m_pNodeLinks[near & 0xffff][nn->field_10 + i].Raw();
        CPathNode* on = gPaths.m_pPathNodes[o & 0xffff];
        if (!on)
            continue;
        CPathNode* qn = &on[o >> 16];
        float dx = (float)(qn->field_8 * 0.125) - (float)(nn->field_8 * 0.125);
        float dy = (float)(qn->field_a * 0.125) - (float)(nn->field_a * 0.125);
        float d = sqrt(dx * dx + dy * dy);
        if (d < bestDist) {
            bestDist = d;
            best = o;
        }
    }
    if ((unsigned short)best == 0xffff)
        return;
    float fx = m->up.x, fy = m->up.y;
    if (fx == 0.0f && fy == 0.0f)
        fx = 1.0f;
    CPathNode* bn = &gPaths.m_pPathNodes[best & 0xffff][best >> 16];
    float bx = (float)(bn->field_8 * 0.125), by = (float)(bn->field_a * 0.125);
    unsigned oldN = best, newN = near;
    if (((float)(nn->field_a * 0.125) - by) * fy + fx * ((float)(nn->field_8 * 0.125) - bx) < 0.0) {
        oldN = near;
        newN = best;
    }
    v->m_autoPilot.m_currentAddress.SetRaw(oldN);
    v->m_autoPilot.m_endingRouteNode.m_wAreaId = 0xffff;
    v->m_autoPilot.m_startingRouteNode.SetRaw(newN);
    Func_42d290(v);
    v->m_autoPilot.m_nCurrentLane = 0;
    v->m_autoPilot.m_nNextLane = 0;
}

// the per-frame car generation: (outside, not blocked by 0x446840) two cars a frame below 45 random cars,
// 100 at once when the start countdown (0x9e0c00) runs out; then 0x707c20, 0x702200 and every 4096 ms

// 0x4317b0
char Func_4317b0_41e(CEntity* v_, CVector* destination, int, int water) {
    CVehicle* v = (CVehicle*)v_;
    CEntity* vehicle = (CEntity*)v;
    v->m_autoPilot.m_vecDestinationCoors = *destination;
    short* count = &v->m_autoPilot.m_nPathFindNodesCount;
    CAutoPilotNodeAddress* route = v->m_autoPilot.m_aPathFindNodesInfo;
    gPaths.DoPathSearch(0, *(v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos()),
                                 gForbiddenNode, *destination,
                                 route, count, 8, 0, 999999.875f, 0, 999999.875f,
                                 (v->m_autoPilot.m_nCarCtrlFlags >> 6) & 1, gForbiddenNode,
                                 vehicle->m_modelIndex == 0x21b, (char)water);
    gPaths.TrimRouteStart(*vehicle->GetPosition(), route, count);
    if (*count <= 1) {
        JoinCarWithRoadSystem(v);
        *count = 0;
        return 1;
    }
    CAutoPilot* pilot = &v->m_autoPilot;
    v->m_autoPilot.m_endingRouteNode.m_wAreaId = 0xffff;
    v->m_autoPilot.m_currentAddress.SetRaw(route[0].Raw());
    pilot->AdvanceRoute();
    v->m_autoPilot.m_startingRouteNode.SetRaw(route[0].Raw());
    pilot->AdvanceRoute();
    Func_42d290(v);
    v->m_autoPilot.m_nCurrentLane = 0;   // +0x3b7 and +0x3b8: the two lane bytes of the old 2-byte store
    v->m_autoPilot.m_nNextLane = 0;
    return 0;
}

// --- 0x431fb0 and what it calls (declarations by address; conventions from the call sites)
extern unsigned char gPlayerIndex; // 0xc100bc
extern float gCarDensityMultiplier;                   // 0x9141a4
extern int g_9141a8; // 0x9141a8
CVector* FindPlayerCoors_560ce0(CVector* out, int player);     // 0x560ce0
extern char gAllowEmergencyServicesToBeCreated;                                      // 0x9141ac
extern int gZonesCurrLevel;                                           // 0xc3099c
extern unsigned g_9e0bf0; // 0x9e0bf0
extern unsigned g_9e0bf4; // 0x9e0bf4
int GangWarFightingGoingOn(); // 0x446950
bool StreamCopModels_40a780(char load);                        // 0x40a780
bool StreamCopModels2_40ac30(char load);                       // 0x40ac30
int Func_407fd0();                                             // 0x407fd0
int Func_408070();                                             // 0x408070
CAutomobile* Draft_42d630(int modelIndex, CVector target); // 0x42d630

// 0x431910
void Func_431910() {
    if (!gAllowEmergencyServicesToBeCreated || GangWarFightingGoingOn())
        return;

    CPed* playerPed = (CPed*)FindPlayerPed(-1);
    CPlayerPedData* wantedPtr = playerPed->m_playerData;
    CWanted* wanted = wantedPtr ? wantedPtr->m_pWanted : 0;
    if (wanted->m_WantedLevel > 3 || gCurrArea != 0 || gZonesCurrLevel == 0)
        return;
    if (gCarCounts[6] + gCarCounts[5] + gCarCounts[3] + gCarCounts[2] + gCarCounts[1] + gCarCounts[0] > g_9141a8)
        return;

    if (gCarCounts[5] == 0) {
        if (CAccidentManager::GetInstance()->GetNumberOfFreeAccidents() < 2) {
            StreamCopModels_40a780(0);
        } else {
            CVector playerPos;
            CVector* pos = FindPlayerCoors_560ce0(&playerPos, -1);
            CAccident* entry = CAccidentManager::GetInstance()->GetNearestFreeAccident(pos, false);
            if (entry) {
                if (StreamCopModels_40a780(1) && g_9e0bf0 + 30000 < gTimeMs) {
                    CPlaceable* ped = (CPlaceable*)entry->m_pPed;
                    CVector* pedPos = ped->GetPosition();
                    if (Draft_42d630(Func_407fd0(), *pedPos))
                        g_9e0bf0 = gTimeMs;
                }
            }
        }
    }

    if (gCarCounts[6] == 0) {
        if ((unsigned short)gFireManager.CountActiveUnmarkedFires() < 3) {
            StreamCopModels2_40ac30(0);
        } else {
            CVector playerPos;
            CVector* pos = FindPlayerCoors_560ce0(&playerPos, -1);
            CFire* fire = gFireManager.Func_548eb0(pos, true, true);
            if (fire) {
                if (StreamCopModels2_40ac30(1) && g_9e0bf4 + 35000 < gTimeMs) {
                    if (Draft_42d630(Func_408070(), fire->pos))
                        g_9e0bf4 = gTimeMs;
                }
            }
        }
    }
}

// 0x431b00
bool Draft_431b00(int modelIndex, CVector pos) {
    if (gStreamingInfo[modelIndex].loadState == 1) {
        CAutomobile* veh = Draft_42d630(modelIndex, pos);
        if (veh) {
            veh->m_autoPilot.m_vecDestinationCoors = pos;
            veh->m_autoPilot.m_nCarMission = Func_4317b0_41e((CEntity*)veh, &pos, 0, 0) ? 9 : 8;
            return true;
        }
    }
    return false;
}

// 0x431b80
void Func_431b80(CVehicle* vehicle) {
    CVehicle* v = vehicle;
    unsigned seed = vehicle->m_randomSeed;
    if ((seed + gTimeMs) / 2000 == (seed + gPrevTimeInMs) / 2000)
        return;
    unsigned char mission = v->m_autoPilot.m_nCarMission;
    switch (mission) {
        case 2:
        case 4:
        case 8:
        case 0xf:
        case 0x11:
        case 0x2b:
        case 0x34:
        case 0x36:
        case 0x3d:
            break;
        default:
            v->m_autoPilot.m_ucCarMissionModeCounter = 0;
            return;
    }

    unsigned from, to;
    FindNearbyDirectedRoadLink_42dbc0(vehicle, &from, &to);
    if ((unsigned short)from == 0xffff)
        return;
    CAutoPilotNodeAddress& cur = vehicle->m_autoPilot.m_currentAddress;      // +0x390
    CAutoPilotNodeAddress& start = vehicle->m_autoPilot.m_startingRouteNode; // +0x394
    CAutoPilotNodeAddress& end = vehicle->m_autoPilot.m_endingRouteNode;     // +0x398
    unsigned current = PackNode(cur);
    // The original's chain of IsEqual calls (0x421a90), in its order. A raw short compare guards
    // some of them; the calls on the end and current node are made whether or not the test before them held.
    bool onRoute = false;
    if (cur.m_wAreaId == (unsigned short)from && cur.m_wNodeId == (unsigned short)(from >> 16) && start.IsEqual(&to))
        onRoute = true;
    else if (cur.m_wAreaId == (unsigned short)to && cur.m_wNodeId == (unsigned short)(to >> 16) && start.IsEqual(&from))
        onRoute = true;
    else if (end.m_wAreaId == (unsigned short)from && end.m_wNodeId == (unsigned short)(from >> 16) && cur.IsEqual(&to))
        onRoute = true;
    else {
        bool endIsTo = end.IsEqual(&to);
        if (endIsTo && cur.IsEqual(&from))
            onRoute = true;
        else if (cur.IsEqual(&to) || endIsTo)
            onRoute = true;
    }
    if (onRoute) {
        v->m_autoPilot.m_ucCarMissionModeCounter = 0;
        return;
    }
    unsigned char& misses = vehicle->m_autoPilot.m_ucCarMissionModeCounter;
    if (++misses < 5)
        return;

    CVector destination;
    if (mission == 2 || mission == 4 || mission == 0x2b) {
        CVector playerPosition;
        destination = *FindPlayerCoors_560ce0(&playerPosition, -1);
    } else if (mission == 8) {
        destination = vehicle->m_autoPilot.m_vecDestinationCoors;
    } else {
        destination = *Pos_42f(vehicle->m_autoPilot.m_TargetEntity);
    }
    short count;
    float distance;
    gPaths.DoPathSearch(0, *VehiclePos_42d(vehicle), to, destination, 0, &count, 0, &distance,
                                 999999.875f, 0, 999999.875f, (v->m_autoPilot.m_nCarCtrlFlags >> 6) & 1, current,
                                 vehicle->m_modelIndex == 0x21b, 0);
    // A probe without a node buffer leaves count zero in the original, sic.
    if (count > 1 && distance < 90000.0f) {
        current = from;
        UnpackNode(vehicle->m_autoPilot.m_currentAddress, from);
        UnpackNode(vehicle->m_autoPilot.m_startingRouteNode, to);
        Func_42d290(v);
        CAutoPilotNodeAddress* route = v->m_autoPilot.m_aPathFindNodesInfo; // +0x3f8
        short* routeCount = &v->m_autoPilot.m_nPathFindNodesCount;
        gPaths.DoPathSearch(0, *VehiclePos_42d(vehicle), to, destination, route, routeCount, 8, 0,
                                     999999.875f, 0, 999999.875f, (v->m_autoPilot.m_nCarCtrlFlags >> 6) & 1, current,
                                     vehicle->m_modelIndex == 0x21b, 0);
        (&v->m_autoPilot)->AdvanceRoute();
    }
    v->m_autoPilot.m_ucCarMissionModeCounter = 0;
}
extern char gbLARiots_NoPoliceCars; // 0xbffc15
extern char gbLARiots; // 0xbffc14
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
unsigned char FindPoliceBoatMissionForWantedLevel();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
bool IsBoatModel(int id);                                                // 0x4cfad0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd(class CEntity* e);                                              // 0x57c410
int Draft_42e0f0(CVehicle* veh, int a2, unsigned nodeAddress);               // 0x42e0f0
char Draft_42e580(CVehicle* veh, int type);                               // 0x42e580
void SetUpCarOccupants(CVehicle* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20_41b(CVehicle* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
// the vehicle's virtual at vtable +0xd4 (slot 53 = CVehicle::GetHeightAboveRoad, 0x6f21c0): a height above its base
static float VehHeight_431(CVehicle* v) { return v->GetHeightAboveRoad(); }
static CPathNode* NodeOf_431(const CAutoPilotNodeAddress& a) { return gPaths.m_pPathNodes[a.m_wAreaId] + a.m_wNodeId; }
static CCarPathLink* CarLink_431(unsigned short l) { return gPaths.m_pNaviNodes[l >> 10] + (l & 0x3ff); }
static void Delete_431(CVehicle* v) { delete v; }
static CVector* PosOf_431(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// one random car: under the density / budget limits a model (cop car with a wanted level) is chosen and a
// spawn point on a car path found ahead of the player (0x425a60); the car is placed on the link between
// the two nodes, oriented along it, given cruise speed, lane, colours and its route, and kept only if it
// is out of sight (or far enough), on the ground and coming towards the player
extern float g_c98fa4; // 0xc98fa4
extern float g_c98fac; // 0xc98fac
