// Boundary: unproven: objmap low confidence (0x427520-0x439140 object); car AI steering helpers, path draft and obstacle scans (theme name, address run 0x4288a0-0x42b4a0).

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

// defined in src/Entity/Vehicle/CarCtrl.cpp (0x422c80); declared here
// copied from the original unit: file-local helpers used by the functions of this file
// prototypes of the file-local helpers below
static CCarPathLink* CarLink_42f(unsigned short l);
static float* EntityPos_427520(CPlaceable* e);
static CPathNode* Node_42f(unsigned a);
static float WrapAngle_427520(float a);
static short FirstLink_42d(unsigned a);
static unsigned PackNode(const CAutoPilotNodeAddress& a);
static void UnpackNode(CAutoPilotNodeAddress& a, unsigned v);
static int NumLinks_42d(unsigned a);
static CVector LinkNodePosition_42d(const CPathNode* node);

static CCarPathLink* CarLink_42f(unsigned short l) { return &gPaths.m_pNaviNodes[l >> 10][l & 0x3ff]; }
static float* EntityPos_427520(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}
static CPathNode* Node_42f(unsigned a) { return &gPaths.m_pPathNodes[a & 0xffff][a >> 16]; }
static float WrapAngle_427520(float a) {
    while (a > (float)3.1415927410125732) a -= (float)6.2831854820251465;
    while (a < (float)-3.1415927410125732) a += (float)6.2831854820251465;
    return a;
}

bool TestForThisAngle(float heading, const CVector* originX, const CVector* axisX,
                                        const CVector* originY, const CVector* axisY, const CVector* obstacleOriginX, const CVector* obstacleAxisX,
                                        const CVector* obstacleOriginY, const CVector* obstacleAxisY, float vx, float vy, float speed,
                                        bool obstacleWider);

// resolved from the original unit (declarations of names used by this file)
extern short gWeatherRegion;              // 0xd0d064
unsigned int gForbiddenNode = 65535; // 0x914840

// .rdata float/double constants

// External helper functions
float DistToLine_411380(const CVector* a, const CVector* b, const CVector* p); // 0x411380
void Func_41cf00_436(CVehicle* v);                                         // 0x41cf00
void Func_41cf20_41b(CVehicle* v, bool flag);                                 // 0x41cf20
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

bool CheckRouteNodesLoaded(CVehicle* vehicle); // 0x4239c0
void Func_436c40(CVehicle* v);               // 0x436c40
bool Func_434cd0(CVehicle* v);               // 0x434cd0
void DragCarToPoint(CVehicle* v, CVector* pos); // 0x430be0


float GetATanOfXY(float x, float y);

float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
static CCarPathLink* CarLink_42f(unsigned short l);

CVehicle* SlowVehicleAtPathNode(CVehicle* p0); // 0x425790

bool PickNextNodeToFollowPath(CVehicle* vehicle_);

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

void FlyAIPlaneInCertainDirection(CVehicle* v);                     // 0x424610
void Draft_42aeb0(CVehicle* veh, CVehicle* other);                // 0x42aeb0
void Draft_42b0f0(CVehicle* veh, CEntity* target);                // 0x42b0f0
void Draft_42b1d0(CVehicle* veh, CEntity* target);                // 0x42b1d0
void FlyAIHeliInCertainDirection(CHeli* veh, float targetAngle, float dist, char flag); // 0x42b6c0

void Func_42b390(CVehicle* param_1);

// 0x4288a0
// name: Android CCarCtrl::PickNextNodeToChaseCar(vehicle, x, y, z, car we chase)
bool PickNextNodeToChaseCar(CVehicle* veh_, float tx, float ty, float tz, CEntity* target) {
    CVehicle* veh = veh_;
    float maxDist = 999999.9f;
    unsigned nextNode = 0xffff;
    CAutoPilotNodeAddress nodes[2] = {{0xffff, 0}, {0xffff, 0}};
    if (veh->m_nForcedRandomRouteSeed != 0)
        srand(veh->m_nForcedRandomRouteSeed);
    unsigned oldNode = veh->m_autoPilot.m_currentAddress.Raw();
    unsigned curNode = veh->m_autoPilot.m_startingRouteNode.Raw();
    if (gWeatherRegion == 0 || gWeatherRegion == 4)
        maxDist = 5e+01f;
    unsigned area = curNode & 0xffff;
    CPathNode* curPtr = &gPaths.m_pPathNodes[area][curNode >> 16];
    float scale = (float)0.125;
    short count = 0;
    float pathDist = 0.0f;
    CVector nodePos = CVector(curPtr->field_8 * scale, curPtr->field_a * scale, curPtr->field_c * scale);
    CVector targetPos = CVector(tx, ty, tz);
    gPaths.DoPathSearch(
        0, nodePos, curNode, targetPos,
        nodes, &count, 2, &pathDist, maxDist, 0, 999999.9f,
        false, gForbiddenNode, veh->m_modelIndex == 0x21b, false);
    if (gWeatherRegion == 0 || gWeatherRegion == 4) {
        if (count == 0)
            return 1;
        float* vp = EntityPos_427520(veh);
        float d2 = (tx - vp[0]) * (tx - vp[0]) + (ty - vp[1]) * (ty - vp[1]);
        if (sqrt(d2) * (float)3.0 < pathDist)
            return 1;
    }
    short linkIdx = 0;
    bool found = false;
    if (count == 1 || count == 2) {
        if (nodes[0].Raw() != curNode) {
            nextNode = nodes[0].Raw();
            int base = curPtr->field_10;
            linkIdx = 0;
            while (gPaths.m_pNodeLinks[area][base + linkIdx].Raw() != nodes[0].Raw())
                linkIdx++;
            found = true;
        } else if (count == 2 && nodes[1].Raw() != curNode) {
            nextNode = nodes[1].Raw();
            int base = curPtr->field_10;
            linkIdx = 0;
            while (gPaths.m_pNodeLinks[area][base + linkIdx].Raw() != nodes[1].Raw())
                linkIdx++;
            found = true;
        }
    }
    if (!found) {
        float* vp = EntityPos_427520(veh);
        float targetHeading = GetATanOfXY(tx - vp[0], ty - vp[1]);
        int numLinks = curPtr->m_nNumLinks;
        float bestDiff = 1e+01f;
        nextNode = 0xffff;
        linkIdx = 0;
        for (int i = 0; i < numLinks; ++i) {
            unsigned cand = gPaths.m_pNodeLinks[area][curPtr->field_10 + i].Raw();
            if ((cand != oldNode || numLinks < 2) && gPaths.m_pPathNodes[cand & 0xffff]) {
                CPathNode* np = &gPaths.m_pPathNodes[cand & 0xffff][cand >> 16];
                float dx = np->field_8 * scale - curPtr->field_8 * scale;
                float dy = np->field_a * scale - curPtr->field_a * scale;
                float diff = WrapAngle_427520(GetATanOfXY(dx, dy) - targetHeading);
                if (diff < 0.0f) diff = -diff;
                if (diff <= bestDiff) {
                    linkIdx = (short)i;
                    bestDiff = diff;
                    nextNode = cand;
                }
            }
        }
    }
    veh->m_autoPilot.m_endingRouteNode = veh->m_autoPilot.m_currentAddress;
    veh->m_autoPilot.m_currentAddress = veh->m_autoPilot.m_startingRouteNode;
    veh->m_autoPilot.m_startingRouteNode.SetRaw(nextNode);
    veh->m_autoPilot.field_c += veh->m_autoPilot.field_10;
    veh->m_autoPilot.m_nPreviousPathNodeInfo = veh->m_autoPilot.m_nCurrentPathNodeInfo;
    veh->m_autoPilot.field_24 = veh->m_autoPilot.field_25;
    veh->m_autoPilot.m_nCurrentPathNodeInfo = veh->m_autoPilot.m_nNextPathNodeInfo;
    veh->m_autoPilot.field_25 = veh->m_autoPilot.field_26;
    veh->m_autoPilot.m_nCurrentLane = veh->m_autoPilot.m_nNextLane;
    veh->m_autoPilot.m_nNextPathNodeInfo = gPaths.m_pNaviLinks[area][curPtr->field_10 + linkIdx];
    if (CheckRouteNodesLoaded(veh))
        return 1;
    unsigned short newLink = veh->m_autoPilot.m_nNextPathNodeInfo;
    unsigned char lanes;
    if ((unsigned short)curNode < veh->m_autoPilot.m_startingRouteNode.m_wAreaId ||
        ((unsigned short)curNode == veh->m_autoPilot.m_startingRouteNode.m_wAreaId &&
         (unsigned short)(curNode >> 16) < veh->m_autoPilot.m_startingRouteNode.m_wNodeId)) {
        veh->m_autoPilot.field_26 = -1;
        lanes = gPaths.m_pNaviNodes[newLink >> 10][newLink & 0x3ff].field_b & 7;
    } else {
        veh->m_autoPilot.field_26 = 1;
        lanes = (gPaths.m_pNaviNodes[newLink >> 10][newLink & 0x3ff].field_b >> 3) & 7;
    }
    unsigned short prevLink = veh->m_autoPilot.m_nCurrentPathNodeInfo;
    CCarPathLink* la = &gPaths.m_pNaviNodes[prevLink >> 10][prevLink & 0x3ff];
    CCarPathLink* lb = &gPaths.m_pNaviNodes[newLink >> 10][newLink & 0x3ff];
    float lx = lb->x * scale - la->x * scale;
    float ly = lb->y * scale - la->y * scale;
    char mission = veh->m_autoPilot.m_nCarMission;
    if (lx * lx + ly * ly > (float)256.0 &&
        mission != 2 && mission != 4 && mission != 0xf && mission != 0x34 &&
        mission != 0x11 && mission != 0x36 && mission != 0x2b && mission != 0x3d) {
        if (--veh->m_autoPilot.field_50 == 0) {
            veh->m_autoPilot.field_50 = (char)((rand() & 3) + 4);
            if (rand() < 0x3fff)
                veh->m_autoPilot.m_nNextLane++;
            else
                veh->m_autoPilot.m_nNextLane--;
        }
    }
    int lane = veh->m_autoPilot.m_nNextLane;
    if (lane > (int)lanes - 1) lane = (int)lanes - 1;
    if (lane < 0) lane = 0;
    veh->m_autoPilot.m_nNextLane = (char)lane;
    if (veh->m_autoPilot.m_nCarCtrlFlags & 8) {
        veh->m_autoPilot.m_nNextLane = 0;
    } else if ((veh->m_autoPilot.m_nCarCtrlFlags & 0x10) || veh->m_nVehicleSubType == 10) {
        int last = (int)lanes - 1;
        veh->m_autoPilot.m_nNextLane = last < 0 ? 0 : (char)last;
    }
    la->OneWayLaneOffset();
    lb->OneWayLaneOffset();
    return 0;
}

// 0x429140
// name: Android CCarCtrl::PickNextNodeToFollowPath
bool PickNextNodeToFollowPath(CVehicle* vehicle_) {
    CVehicle* vehicle = vehicle_;
    unsigned short seed = (unsigned short)vehicle->m_nForcedRandomRouteSeed;
    if (seed)
        srand(seed);
    CAutoPilotNodeAddress& previousNode = vehicle->m_autoPilot.m_endingRouteNode; // +0x398
    CAutoPilotNodeAddress& currentNode = vehicle->m_autoPilot.m_currentAddress;   // +0x390
    CAutoPilotNodeAddress& nextNode = vehicle->m_autoPilot.m_startingRouteNode;   // +0x394
    unsigned previousNextNode = nextNode.Raw();
    CAutoPilotNodeAddress* route = vehicle->m_autoPilot.m_aPathFindNodesInfo; // +0x3f8
    short& count = vehicle->m_autoPilot.m_nPathFindNodesCount;
    CAutoPilot* pilot = &vehicle->m_autoPilot;
    if (count <= 0) {
        CEntity* entity = (CEntity*)vehicle;
        gPaths.DoPathSearch(0, *PLACEABLE_POS(entity), nextNode.Raw(), vehicle->m_autoPilot.m_vecDestinationCoors,
                                     route, &count, 8, 0, 999999.875f, 0, 999999.875f, (vehicle->m_autoPilot.m_nCarCtrlFlags >> 6) & 1,
                                     gForbiddenNode, entity->m_modelIndex == 0x21b, 0);
        if (count <= 1)
            return true;
        if (route->Raw() == nextNode.Raw())
            pilot->AdvanceRoute();
        if (route->Raw() == nextNode.Raw())
            pilot->AdvanceRoute();
        if (count <= 0)
            return true;
    }
    previousNode = currentNode;
    currentNode = nextNode;
    nextNode.SetRaw(route->Raw());
    pilot->AdvanceRoute();
    int& segmentTime = vehicle->m_autoPilot.field_10;
    vehicle->m_autoPilot.field_c += segmentTime;
    unsigned short& currentLink = vehicle->m_autoPilot.m_nCurrentPathNodeInfo;
    unsigned short& nextLink = vehicle->m_autoPilot.m_nNextPathNodeInfo;
    vehicle->m_autoPilot.m_nPreviousPathNodeInfo = currentLink;
    currentLink = nextLink;
    vehicle->m_autoPilot.m_nCurrentLane = vehicle->m_autoPilot.m_nNextLane;
    vehicle->m_autoPilot.field_24 = vehicle->m_autoPilot.field_25;
    vehicle->m_autoPilot.field_25 = vehicle->m_autoPilot.field_26;

    unsigned area = currentNode.m_wAreaId;
    short linkIndex = Node_42f(currentNode.Raw())->field_10;
    for (short i = 0;; ++i) {
        if (gPaths.m_pNodeLinks[area][linkIndex + i].Raw() == nextNode.Raw()) {
            nextLink = gPaths.m_pNaviLinks[area][linkIndex + i];
            break;
        }
    }
    CCarPathLink* current = CarLink_42f(currentLink);
    CCarPathLink* next = CarLink_42f(nextLink);
    unsigned char laneCount = (unsigned char)(char)next->field_b;
    if ((unsigned short)previousNextNode < nextNode.m_wAreaId ||
        ((unsigned short)previousNextNode == nextNode.m_wAreaId && (previousNextNode >> 16) < nextNode.m_wNodeId)) {
        vehicle->m_autoPilot.field_26 = -1;
        laneCount >>= 3;
    } else
        vehicle->m_autoPilot.field_26 = 1;
    const float directionScale = 0.01f;
    const float nodeScale = 0.125f;
    float currentDx = (char)current->dirX * directionScale * vehicle->m_autoPilot.field_25;
    float currentDy = (char)current->dirY * directionScale * vehicle->m_autoPilot.field_25;
    float nextDx = (char)next->dirX * directionScale * vehicle->m_autoPilot.field_26;
    float nextDy = vehicle->m_autoPilot.field_26 * (char)next->dirY * directionScale;
    float currentX = current->x * nodeScale;
    float currentY = current->y * nodeScale;
    float nextX = next->x * nodeScale;
    float nextY = next->y * nodeScale;
    float dx = nextX - currentX;
    float dy = nextY - currentY;
    if (dx * dx + dy * dy > 256.0 && (rand() & 0x600) == 0) {
        if (rand() < 0x3fff)
            ++vehicle->m_autoPilot.m_nNextLane;
        else
            --vehicle->m_autoPilot.m_nNextLane;
    }
    int maxLane = (laneCount & 7) - 1;
    if (vehicle->m_autoPilot.m_nNextLane > maxLane)
        vehicle->m_autoPilot.m_nNextLane = (char)maxLane;
    if (vehicle->m_autoPilot.m_nNextLane < 1 || (vehicle->m_autoPilot.m_nCarCtrlFlags & 8))
        vehicle->m_autoPilot.m_nNextLane = 0;
    if (!(vehicle->m_autoPilot.m_nCarCtrlFlags & 8) && (vehicle->m_autoPilot.m_nCarCtrlFlags & 0x10))
        vehicle->m_autoPilot.m_nNextLane = maxLane < 0 ? 0 : (char)maxLane;

    float offsetA = (float)(((char)vehicle->m_autoPilot.m_nCurrentLane + current->OneWayLaneOffset()) * (double)5.4f);
    float offsetB = (float)((vehicle->m_autoPilot.m_nNextLane + next->OneWayLaneOffset()) * (double)5.4f);
    const float pointA[3] = {offsetA * currentDy + currentX, currentY - offsetA * currentDx, 0.0f};
    const float pointB[3] = {offsetB * nextDy + nextX, nextY - offsetB * nextDx, 0.0f};
    float length = PathLengthEstimate(pointA, pointB, currentDx, currentDy, nextDx, nextDy);
    segmentTime = (int)(1000.0 / vehicle->m_autoPilot.m_speed * length);
    if (segmentTime < 11)
        segmentTime = 10;
    if (gPaths.m_pPathNodes[nextNode.m_wAreaId] && Node_42f(nextNode.Raw())->f1a_hi == 2) {
        SlowVehicleAtPathNode(vehicle);
        vehicle->m_autoPilot.m_nCarMission = 0x2d;
    }
    return false;
}

void Func_42ef00_434(CEntity* other, CEntity* veh, float* speed, float cruise);

// 0x429a70
float Func_429a70_41e(CVehicle* v) {
    CVector* velocity = &v->m_vecMoveSpeed;
    float speed = sqrt(velocity->MagnitudeSqr());
    float angle = speed > 0.7f ? 0.2f : (float)((double)0.9f - speed);
    return 0.7f < angle ? 0.7f : angle;
}

float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
static short FirstLink_42d(unsigned a) { return gPaths.m_pPathNodes[a & 0xffff][a >> 16].field_10; }
static unsigned PackNode(const CAutoPilotNodeAddress& a) { return a.Raw(); }
static void UnpackNode(CAutoPilotNodeAddress& a, unsigned v) { a.m_wAreaId = (unsigned short)v; a.m_wNodeId = (unsigned short)(v >> 16); } // (SetRaw scores lower in 0x431b80)
static int NumLinks_42d(unsigned a) { return gPaths.m_pPathNodes[a & 0xffff][a >> 16].m_nNumLinks; }

static CVector LinkNodePosition_42d(const CPathNode* node) {
    CVector position = CVector((float)(node->field_8 * 0.125), (float)(node->field_a * 0.125), (float)(node->field_c * 0.125));
    return position;
}

// 0x429af0
// name: Android CCarCtrl::DealWithBend_Racing (4 links, 4 invert flags, speed, 5 outputs)
unsigned short DealWithBend_Racing(CBmx* veh, unsigned short link1, unsigned short link2, unsigned short link3,
                            unsigned short link4, char dir1, char dir2, char dir3, char dir4,
                            float speed, float* outAngle, float* outSpeedFactor, float* outTurnAngle,
                            float* outDist, float* outCorner) {
    if (link1 == 0xffff || link2 == 0xffff)
        return 0;
    float minAngle, slowDist, wideAngle;
    if (veh->m_nVehicleSubType == 10) {
        minAngle = 0.34906584f;
        slowDist = 5e+01f;
        wideAngle = 0.6981317f;
    } else {
        minAngle = (PI / 6.0f);
        slowDist = 4e+01f;
        wideAngle = (PI / 3.0f);
    }
    *outSpeedFactor = 1.0f;
    if (!gPaths.m_pPathNodes[link1 >> 10] || !gPaths.m_pPathNodes[link2 >> 10])
        return 0;
    CCarPathLink* l1 = gPaths.m_pNaviNodes[link1 >> 10] + (link1 & 0x3ff);
    CCarPathLink* l2 = gPaths.m_pNaviNodes[link2 >> 10] + (link2 & 0x3ff);
    float scale = (float)0.125;
    float x1 = l1->x * scale;
    float y1 = l1->y * scale;
    float* vp = EntityPos_427520(veh);
    float dist = sqrt((x1 - vp[0]) * (x1 - vp[0]) + (y1 - vp[1]) * (y1 - vp[1]));
    *outDist = dist;
    if (dist > (float)60.0)
        return 0;
    if (link3 != 0xffff) {
        CCarPathLink* l3 = gPaths.m_pNaviNodes[link3 >> 10] + (link3 & 0x3ff);
        float dx = l2->x * scale - l3->x * scale;
        float dy = l2->y * scale - l3->y * scale;
        if (dx * dx + dy * dy < (float)100.0) {
            l2 = l3;
            dir2 = dir3;
        }
        if (link4 != 0xffff) {
            CCarPathLink* l4 = gPaths.m_pNaviNodes[link4 >> 10] + (link4 & 0x3ff);
            dx = l2->x * scale - l4->x * scale;
            dy = l2->y * scale - l4->y * scale;
            if (dx * dx + dy * dy < (float)100.0) {
                l2 = l4;
                dir2 = dir4;
            }
        }
    }
    float x2 = l2->x * scale;
    float y2 = l2->y * scale;
    float dscale = (float)0.009999999776482582;
    float dx1 = (char)l1->dirX * dscale * dir1;
    float dy1 = (char)l1->dirY * dscale * dir1;
    float dx2 = l2->dirX * dscale * dir2;
    float dy2 = l2->dirY * dscale * dir2;
    CMatrix* m = veh->m_matrix;
    float turn = GetATanOfXY(m->up.x, m->up.y) - GetATanOfXY(dx2, dy2);
    while (turn > (float)3.1415927410125732) turn -= (float)6.2831854820251465; // WrapAngle inlined
    while (turn < (float)-3.1415927410125732) turn += (float)6.2831854820251465;
    float absTurn = turn < 0.0f ? -turn : turn;
    if (absTurn < minAngle)
        return 0;
    unsigned char l2b = l2->field_b;
    unsigned char l1b = (unsigned char)(char)l1->field_b;
    if (((l2b >> 3 & 7) + (l2b & 7)) > 3 && ((l1b >> 3 & 7) + (l1b & 7)) > 3) {
        if (absTurn < wideAngle)
            return 0;
    }
    *outTurnAngle = turn;
    // the original calls OneWayLaneOffset once per use (4 + 4 calls)
    float ax = (float)((float)(((l1b & 7) - 1.0) + l1->OneWayLaneOffset()) * dy1 * 5.400000095367432 + x1);
    float ay = (float)(y1 - (float)(((l1b & 7) - 1.0) + l1->OneWayLaneOffset()) * dx1 * 5.400000095367432);
    float bx = (float)(x1 - (float)(((l1b >> 3 & 7) - 1.0) + l1->OneWayLaneOffset()) * dy1 * 5.400000095367432);
    float by = (float)((float)(((l1b >> 3 & 7) - 1.0) + l1->OneWayLaneOffset()) * dx1 * 5.400000095367432 + y1);
    float innerX = bx, innerY = by, outerX = ax, outerY = ay;
    if ((ax - x2) * (ax - x2) + (ay - y2) * (ay - y2) < (bx - x2) * (bx - x2) + (by - y2) * (by - y2)) {
        innerX = ax;
        innerY = ay;
        outerX = bx;
        outerY = by;
    }
    float d2[2] = {outerX - innerX, outerY - innerY};
    float w = ((CVector2D*)d2)->Magnitude();
    if (w > 11.0f) {
        float k = (float)11.0 / w;
        outerX = (outerX - innerX) * k + innerX;
        outerY = (outerY - innerY) * k + innerY;
    }
    float cx = (float)((float)(((l2b & 7) - 1.0) + l2->OneWayLaneOffset()) * dy2 * 5.400000095367432 + x2);
    float cy = (float)(y2 - (float)(((l2b & 7) - 1.0) + l2->OneWayLaneOffset()) * dx2 * 5.400000095367432);
    float ex = (float)(x2 - (float)(((l2b >> 3 & 7) - 1.0) + l2->OneWayLaneOffset()) * dy2 * 5.400000095367432);
    float ey = (float)((float)(((l2b >> 3 & 7) - 1.0) + l2->OneWayLaneOffset()) * dx2 * 5.400000095367432 + y2);
    if ((cx - x1) * (cx - x1) + (cy - y1) * (cy - y1) < (ex - x1) * (ex - x1) + (ey - y1) * (ey - y1)) {
        ex = cx;
        ey = cy;
    }
    if (fabs(dx1 - dx2) < 0.1f && fabs(dy1 - dy2) != 0.0) {
        outCorner[0] = innerX;
        outCorner[1] = innerY;
    } else {
        Func_423b60(innerX, innerY, dx1, dy1, ex, ey, dx2, dy2, &outCorner[0], &outCorner[1]);
    }
    float kTurn = fabs(turn * (float)2.0 / (float)PI);
    if (kTurn > 1.0f) kTurn = 1.0f;
    if (*outDist < slowDist) {
        *outSpeedFactor = 1.0f - (kTurn * (float)0.6000000238418579 * (slowDist - *outDist)) / slowDist;
    }
    float sp = speed / (float)30.0;
    if (sp > 1.0f) sp = 1.0f;
    else if (sp < (float)0.20000000298023224) sp = (float)0.20000000298023224;
    vp = EntityPos_427520(veh);
    if (*outDist < kTurn * (float)20.0 * sp) {
        *outAngle = GetATanOfXY(outCorner[0] - vp[0], outCorner[1] - vp[1]);
        return 1;
    }
    *outAngle = GetATanOfXY(outerX - vp[0], outerY - vp[1]);
    return 1;
}

// 0x42a420
void Draft_42a420(CVehicle* veh_, float tx, float ty, float vx, float vy,
                  float* steer, float* gas, float* brake, char* handbrake) {
    CVehicle* veh = veh_;
    *steer = 0.0f;
    *gas = 0.0f;
    *brake = 1.0f;
    *handbrake = 1;
    float d2 = (EntityPos_427520(veh)[0] - tx) * (EntityPos_427520(veh)[0] - tx) + (EntityPos_427520(veh)[1] - ty) * (EntityPos_427520(veh)[1] - ty);
    if (d2 > 100.0) {
        veh->m_autoPilot.m_nCarMission = (veh->m_autoPilot.m_nCarMission == 0x13) ? 0x12 : 5;
        return;
    }
    if (veh->m_autoPilot.m_nCarMission == 0x13) {
        CPed* driver = veh->m_driver;
        if (driver) {
            CTask* task = driver->GetIntelligence()->GetTaskManager()->Func_6ad8d0();
            if (task && task->GetTaskType() == 0x451)
                return;
        }
        float v2 = veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x + veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y;
        if (v2 >= 9.999999747378752e-05)
            return;
        if (vx * vx + vy * vy >= 0.00039999998989515007)
            return;
        if (!(veh->m_vehicleFlagBytes[0] & 1))
            return;
        Func_41d610_41e(veh);
        veh->m_autoPilot.m_nCarMission = 0;
        veh->m_autoPilot.m_nCruiseSpeed = 0;
        return;
    }
    // Each reference to the player vehicle is its own call in the original (five calls here, 0x560da0 x5):
    // the lookup for the speed is repeated inside the non-null branch, and the two later uses are fresh lookups too.
    CVehicle* pv = FindPlayerVehicle(-1, false);
    if (!pv) {
        veh->m_nCopsInCarTimer = 0;
    } else {
        pv = FindPlayerVehicle(-1, false);
        float pvSpd = sqrt(pv->m_vecMoveSpeed.x * pv->m_vecMoveSpeed.x +
                                  pv->m_vecMoveSpeed.y * pv->m_vecMoveSpeed.y +
                                  pv->m_vecMoveSpeed.z * pv->m_vecMoveSpeed.z);
        if (pvSpd >= (float)0.05000000074505806) {
            veh->m_nCopsInCarTimer = 0;
        } else {
            veh->m_nCopsInCarTimer = (unsigned short)(int)((float)veh->m_nCopsInCarTimer + gTimeStep * (float)16.66666603088379);
        }
    }
    if (FindPlayerVehicle(-1, false)) {
        CVehicle* pvUpright = FindPlayerVehicle(-1, false);
        if (!pvUpright->IsUpsideDown()) {
            CVehicle* pvMoving = FindPlayerVehicle(-1, false);
            if (((CPhysical*)pvMoving)->m_vecMoveSpeed.Magnitude() >= (float)0.05000000074505806)
                return;
            if (veh->m_nCopsInCarTimer < 0x9c5)
                return;
        }
    }
    if (!(veh->m_vehicleFlagBytes[0] & 1) || d2 >= (float)100.0)
        return;
    Func_41d610_41e(veh);
    veh->m_autoPilot.m_nCarMission = 0;
    veh->m_autoPilot.m_nCruiseSpeed = 0;
}

// 0x42a680
void Draft_42a680(CVehicle* veh_, float tx, float ty, float* steer, float* gas, float* brake) {
    CVehicle* veh = veh_;
    float fx = veh->m_matrix->up.x, fy = veh->m_matrix->up.y;
    float len = sqrt(fx * fx + fy * fy);
    if (len != 0.0f) {
        fx /= len;
        fy /= len;
    } else {
        fx = 1.0f;
    }
    float* vp = EntityPos_427520(veh);
    float a1 = GetATanOfXY(tx - vp[0], ty - vp[1]);
    double d1 = a1;
    float diff = (float)(d1 - GetATanOfXY(fx, fy));
    while (diff < (float)-3.1415927410125732) diff += (float)6.2831854820251465;
    while (diff > (float)3.1415927410125732) diff -= (float)6.2831854820251465;
    if (diff < -0.5f) diff = -0.5f;
    else if (diff > 0.5f) diff = 0.5f;
    double cruise = veh->m_autoPilot.m_nCruiseSpeed;
    float spd = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                            veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y);
    float sc = (float)(spd * 60.0);
    float delta = (float)(cruise - sc);
    if (delta <= 0.0f) {
        *gas = -0.1f;
        if (delta < -5.0f) *gas = -0.2f;
        *brake = 0.0f;
        float s = diff * -1.0;
        *steer = s;
        return;
    }
    float ratio = (float)(delta / cruise);
    if (ratio > 0.25f) {
        *gas = 1.0f;
        *brake = 0.0f;
        *steer = diff;
        return;
    }
    *gas = 1.0f - (0.25 - ratio) * 4.0;
    *brake = 0.0f;
    *steer = diff;
}

// 0x42a8e0
void Draft_42a8e0(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake) {
    CVehicle* veh = veh_;
    float* vp = EntityPos_427520(veh);
    CVector ppos;
    CVector* pp = FindPlayerCoors_560ce0(&ppos, -1);
    float dx = pp->x - vp[0], dy = pp->y - vp[1], dz = pp->z - vp[2];
    float dist = sqrt(dx * dx + dy * dy + dz * dz);
    float lead = (float)2.0;
    if (dist / 20.0 < lead)
        lead = dist / 20.0;
    CMatrix* m = veh->m_matrix;
    float fx = m->up.x, fy = m->up.y;
    float flen = sqrt(fx * fx + fy * fy);
    if (flen == 0.0f) {
        fx = 1.0f;
    } else {
        fx /= flen;
        fy /= flen;
    }
    float tx = FindPlayerCoors_560ce0(&ppos, -1)->x + FindPlayerSpeed(-1)->x * lead * 60.0;
    float ty = FindPlayerCoors_560ce0(&ppos, -1)->y + FindPlayerSpeed(-1)->y * lead * 60.0;
    vp = EntityPos_427520(veh);
    float angle = WrapAngle_427520(GetATanOfXY(tx - vp[0], ty - vp[1]) - GetATanOfXY(fx, fy));
    float cruise = (float)veh->m_autoPilot.m_nCruiseSpeed;
    float spd = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                            veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y);
    float delta = cruise - spd * (float)60.0;
    if (delta > 0.0f) {
        float ratio = delta / cruise;
        if (ratio <= 0.25f)
            *gas = 1.0f - ((float)0.25 - ratio) * (float)4.0;
        else
            *gas = 1.0f;
    } else {
        *gas = delta < -5.0f ? -0.2f : -0.1f;
    }
    *brake = 0.0f;
    *steer = angle;
    *handbrake = 0;
    if (veh->m_modelIndex == 0x1ae && dist < 4e+01f && angle < 0.15f) {
        veh->FireVehicleWeapon();
    }
}

// 0x42ac00
void Draft_42ac00(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake) {
    CVehicle* veh = veh_;
    float* vp = EntityPos_427520(veh);
    CVector ppos;
    CVector* pp = FindPlayerCoors_560ce0(&ppos, -1);
    float dyv = pp->y - vp[1];
    CVector dir;
    dir.x = pp->x - vp[0];
    dir.y = dyv;
    dir.z = 0.0f;
    dir.Normalise();
    float rx = dir.x; // rotate 90 degrees in place: (x, y) -> (y, -x)
    dir.x = dir.y;
    dir.y = -rx;
    double side = (veh->m_randomSeed & 1) ? -12.0 : 26.0; // the low byte of m_randomSeed (+0x20)
    dir.x = (float)(dir.x * side);
    dir.y = (float)(dir.y * side);
    dir.z = (float)(dir.z * side);
    CVector* pp2 = FindPlayerCoors_560ce0(&ppos, -1);
    float tx = pp2->x + dir.x;
    float ty = pp2->y + dir.y;
    float fx = veh->m_matrix->up.x, fy = veh->m_matrix->up.y;
    float flen = sqrt(fx * fx + fy * fy);
    if (flen != 0.0f) {
        fx /= flen;
        fy /= flen;
    } else {
        fx = 1.0f;
    }
    vp = EntityPos_427520(veh);
    float a1 = GetATanOfXY(tx - vp[0], ty - vp[1]);
    float a2 = GetATanOfXY(fx, fy);
    float angle = WrapAngle_427520((float)((double)a1 - a2));
    double cruise = veh->m_autoPilot.m_nCruiseSpeed;
    float spd = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                            veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y);
    float sc = (float)(spd * 60.0);
    float delta = (float)(cruise - sc);
    if (delta > 0.0f) {
        float ratio = (float)(delta / cruise);
        if (ratio > 0.25f)
            *gas = 1.0f;
        else
            *gas = 1.0f - (0.25 - ratio) * 4.0;
    } else {
        *gas = delta < -5.0f ? -0.2f : -0.1f;
    }
    *brake = 0.0f;
    *steer = angle;
    *handbrake = 0;
}

// 0x42aeb0
void Draft_42aeb0(CVehicle* veh, CVehicle* other) {
    if (veh->m_autoPilot.m_nTempAction != 0)
        return;
    float* op = EntityPos_427520(other);
    float* vp = EntityPos_427520(veh);
    CVector d;
    d.y = vp[1] - op[1];
    d.z = vp[2] - op[2];
    d.x = vp[0] - op[0];
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist >= 70.0f)
        return;
    d.Normalise();
    CMatrix* om = other->m_matrix;
    float dot = om->up.y * d.y + om->up.x * d.x + om->up.z * d.z;
    double dz = vp[2] - op[2];
    if (!(0.0 <= dz))
        dz = -(vp[2] - op[2]);
    if (dz >= 15.0)
        return;
    switch ((unsigned char)rand()) {
        case 0xc:
            if (dot > 0.0f) {
                veh->m_autoPilot.m_nTempAction = 0x10;
                veh->m_autoPilot.m_nTempActionTime =(rand() & 0x3ff) + 0x5dc + gTimeMs;
            }
            break;
        case 0xd:
            if (dot > 0.0f) {
                veh->m_autoPilot.m_nTempAction = 0x11;
                veh->m_autoPilot.m_nTempActionTime =(rand() & 0x1ff) + 700 + gTimeMs;
            }
            break;
        case 0xe:
            if (dot > 0.0f) {
                veh->m_autoPilot.m_nTempAction = 0x12;
                veh->m_autoPilot.m_nTempActionTime =(rand() & 0x1ff) + 700 + gTimeMs;
            }
            break;
        case 0xf:
            if (dot > 0.7f) {
                veh->m_autoPilot.m_nTempAction = 0xf;
                veh->m_autoPilot.m_nTempActionTime =(rand() & 0x7ff) + 3000 + gTimeMs;
            }
            break;
    }
}

// 0x42b0f0
void Draft_42b0f0(CVehicle* veh, CEntity* target) {
    veh->m_vehicleLowerFlagBytes[0] &= 0xef;
    if ((veh->m_nVehicleWeaponInUse != 0 && veh->m_nVehicleWeaponInUse != 1) || !target)
        return;
    float* vp = EntityPos_427520(veh);
    float* tp = EntityPos_427520(target);
    float dy = tp[1] - vp[1];
    float dz = tp[2] - vp[2];
    float dx = tp[0] - vp[0];
    CVector d;
    d.x = dx;
    d.y = dy;
    d.z = dz;
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (!(dist < 150.0f))
        return;
    d.Normalise();
    CMatrix* m = veh->m_matrix;
    float dot = m->up.y * d.y + m->up.x * d.x + m->up.z * d.z;
    if (dot > 0.800000011920929)
        veh->m_vehicleLowerFlagBytes[0] |= 0x10;
}

// 0x42b1d0
void Draft_42b1d0(CVehicle* veh, CEntity* target) {
    if (!target)
        return;
    float* vp = EntityPos_427520(veh);
    float* tp = EntityPos_427520(target);
    float dy = tp[1] - vp[1];
    float dz = tp[2] - vp[2];
    CVector d;
    d.x = tp[0] - vp[0];
    d.y = dy;
    d.z = dz;
    float dist = sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
    if (gTimeMs / 2000 != gPrevTimeInMs / 2000 &&
        160.0f > dist && dist > 30.0) {
        d.Normalise();
        CMatrix* m = veh->m_matrix;
        float dot = m->up.y * d.y + m->up.x * d.x + m->up.z * d.z;
        if (dot > 0.800000011920929) {
            float f1 = (float)3.0;
            float f2 = (float)4.0;
            float* p = m ? &m->pos.x : &veh->m_placement.x;
            CVector at;
            at.x = p[0] + m->up.x * f2 - m->at.x * f1;
            at.y = p[1] + m->up.y * f2 - m->at.y * f1;
            at.z = p[2] + m->up.z * f2 - m->at.z * f1;
            AddProjectile(veh, 0x14, at, 1.0f, &m->up, target);
        }
    }
}

// 0x42b390
void Func_42b390(CVehicle* param_1) {
    CVector* speed = FindPlayerSpeed(-1);
    CVector d;
    d.x = speed->x * 50.0;
    d.y = speed->y * 50.0;
    d.z = 50.0 * speed->z;
    CVector tmp;
    CVector* pc = FindPlayerCoors_560ce0(&tmp, -1);
    CVector p;
    p.x = pc->x + d.x;
    p.y = pc->y + d.y;
    p.z = pc->z + d.z;
    CMatrixLink* mat = param_1->m_matrix;
    CVector* pos = mat ? &mat->pos : param_1->m_placement.GetPos();
    ((CHeli*)param_1)->field_9b4 = GetATanOfXY(p.x - pos->x, p.y - pos->y); // CVehicle* in the other unit's declaration
    ((CHeli*)param_1)->m_fMaxAltitude = p.z;
    FlyAIPlaneInCertainDirection(param_1);
    CVehicle* pvVar3 = FindPlayerVehicle(-1, false);
    if (pvVar3 != 0) {
        pvVar3 = FindPlayerVehicle(-1, false);
        if (pvVar3->Func_70b040() == 5) {
            pvVar3 = FindPlayerVehicle(-1, false);
            Draft_42aeb0(param_1, pvVar3);
        }
    }
    pvVar3 = FindPlayerVehicle(-1, false);
    Draft_42b0f0(param_1, (CEntity*)pvVar3);
    pvVar3 = FindPlayerVehicle(-1, false);
    Draft_42b1d0(param_1, (CEntity*)pvVar3);
}
