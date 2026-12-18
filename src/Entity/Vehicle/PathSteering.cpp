// Boundary: unproven: objmap low confidence (0x427520-0x439140 object); steering avoidance, GenerateRandomCars, SetCarCoordinates, SteerAlongPath, bike/bmx AI (theme name).

#include "Common.h"
#include "WeaponProjectiles.h"
#include "Maths.h"
#include "Automobile.h"
#include "tasks/TaskComplexClasses.h"
#include "DataGlobals.h"
#include "PathNode.h"
#include "PathFind.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "CarCounts.h"
#include "Bike.h"
#include "Bmx.h"
#include "Ped.h"
#include "Matrix.h"
#include "Pool.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "VehicleModelInfo.h"
#include "Vector.h"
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
#include "Conversations.h"
#include "World.h"
#include "Task.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "PathSteering.h"
#include "CollisionTests.h"
#include "TheScripts.h"
#include "SimpleBikeAI.h"
#include "AEAudioGameState.h"

// ---- file-local helpers ----
static CCarPathLink* CarPathLinkByAddress(unsigned short l);
static float* PosArrayOfPlaceable(CPlaceable* e);
static CVector* PosOfPlaceable(CPlaceable* e);
static float WrapAnglePi(float a);
static float WrapSteeringAngle(float angle);
static const float* ModelColBounds(CEntity* entity);

// Forced inline: the original has no call to any of these file-local helpers (the bodies are expanded
// at every site). MSVC 16 does not inline them on its own at this size.
__forceinline static CCarPathLink* CarPathLinkByAddress(unsigned short l) { return &gPaths.m_pNaviNodes[l >> 10][l & 0x3ff]; }
static float* PosArrayOfPlaceable(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}
static CVector* PosOfPlaceable(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
static float WrapAnglePi(float a) {
    while (a > (float)3.1415927410125732) a -= (float)6.2831854820251465;
    while (a < (float)-3.1415927410125732) a += (float)6.2831854820251465;
    return a;
}
// Defined before its callers and forced inline: the original has the wrap loops inlined at every
// call site (the helper itself is never called). Plain `static`/`inline` is not enough here, MSVC 16
// refuses to inline a body with loops.
static __forceinline float WrapSteeringAngle(float angle) {
    const double halfTurn = PI;
    const double fullTurn = TWO_PI;
    while (angle < -halfTurn)
        angle = (float)(angle + fullTurn);
    while (angle > halfTurn)
        angle = (float)(angle - fullTurn);
    return angle;
}


// 0x4347f0
// name: Android CCarCtrl::FindAngleToWeaveThroughTraffic
float AvoidSteeringObstacles(CPlaceable* vehicleParam, CEntity* ignore, float heading, float currentHeading, float scale) {
    // the vehicle stays in a register; the compiler reuses its dead argument slot for the radius
    CVehicle* vehicle = (CVehicle*)vehicleParam;
    float radius = vehicle->m_vecMoveSpeed.x * vehicle->m_vecMoveSpeed.x +
                   vehicle->m_vecMoveSpeed.y * vehicle->m_vecMoveSpeed.y;
    radius = sqrt(radius);
    radius = radius / 0.4f + 1.0f;
    if (!(radius < 2.0f))
        radius = 2.0f;
    float x1 = PosOfPlaceable(vehicle)->x - radius * 12.0 * scale;
    float x2 = PosOfPlaceable(vehicle)->x + radius * 12.0 * scale;
    float y1 = PosOfPlaceable(vehicle)->y - radius * 12.0 * scale;
    float y2 = PosOfPlaceable(vehicle)->y + radius * 12.0 * scale;
    int minX = (int)floor((float)(x1 / 50.0 + 60.0));
    minX = minX <= 0 ? 0 : minX;
    int minY = (int)floor((float)(y1 / 50.0 + 60.0));
    minY = minY <= 0 ? 0 : minY;
    int maxX = (int)floor((float)(x2 / 50.0 + 60.0));
    maxX = maxX < 119 ? maxX : 119;
    int maxY = (int)floor((float)(y2 / 50.0 + 60.0));
    maxY = maxY < 119 ? maxY : 119;

    if (gScanCode < 0xffff)
        ++gScanCode;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }

    float left = heading;
    float right = heading;
    float prevLeft = -9999.9f;
    float prevRight = -9999.9f;
    while (left != prevLeft || right != prevRight) {
        prevLeft = left;
        prevRight = right;
        for (int y = minY; y <= maxY; ++y) {
            for (int x = minX; x <= maxX; ++x) {
                CPtrNode** sector = (CPtrNode**)gRepeatSectors[(x & 15) + (y & 15) * 16].lists;
                WeaveThroughCarsSectorList(sector, vehicle, ignore, x1, y1, x2, y2, &left, &right);
                if ((char)vehicle->m_autoPilot.m_nCarDrivingStyle != 6)
                    WeaveThroughPedsSectorList(sector + 1, vehicle, ignore, x1, y1, x2, y2, &left, &right);
                WeaveThroughObjectsSectorList(sector + 2, vehicle, x1, y1, x2, y2, &left, &right);
                WeaveThroughCarsSectorList(sector, vehicle, ignore, x1, y1, x2, y2, &left, &right);
            }
        }
    }

    float middle = WrapSteeringAngle((float)(WrapSteeringAngle(currentHeading - heading) * 0.5 + heading));
    float leftError = WrapSteeringAngle(left - middle);
    leftError = leftError < 0.0f ? -leftError : leftError;
    float rightError = WrapSteeringAngle(right - middle);
    rightError = rightError < 0.0f ? -rightError : rightError;
    if (HALF_PI < leftError && HALF_PI < rightError)
        return middle;
    float errorDifference = leftError - rightError;
    errorDifference = errorDifference < 0.0f ? -errorDifference : errorDifference;
    if (0.07999999821186066 <= errorDifference && leftError < rightError)
        return left;
    return right;
}

// the autopilot reaches its next node: the node's speed limit (+0x3d1; 0xff on node types 8 / 9), then by
// mission (+0x3ba) a route to the player (2 / 4 / 0x2b), to the target entity (+0x41c), 0x429140 (8 / 12)
// or a random next node
// 0x434cd0
// name: Android CCarCtrl::PickNextNodeAccordingStrategy
bool PickNextNodeAccordingStrategy(CVehicle* v_) {
    CVehicle* v = v_;
    unsigned nodeRef = v->m_autoPilot.m_startingRouteNode.Raw();
    unsigned short lo = (unsigned short)nodeRef;
    unsigned hi = nodeRef >> 16;
    CPathNode* n = &gPaths.m_pPathNodes[lo][hi];
    v->m_autoPilot.field_41 = n->f19_45;
    if ((unsigned char)(n->f1a_hi - 8) < 2)
        v->m_autoPilot.field_41 = (char)0xff;
    switch ((char)v->m_autoPilot.m_nCarMission) {
        case 2:
        case 4:
        case 0x2b: {
            CVector p;
            CVector t1;
            CVector* a = FindPlayerCoors(&t1, -1);
            CVehicle* e = FindPlayerVehicle(-1, false);
            CVector t2;
            p.z = FindPlayerCoors(&t2, -1)->z;
            CVector t3;
            p.y = FindPlayerCoors(&t3, -1)->y;
            p.x = a->x;
            return PickNextNodeToChaseCar(v, p.x, p.y, p.z, e);
        }
        case 8:
        case 12:
            return PickNextNodeToFollowPath(v);
        case 0xf:
        case 0x11:
        case 0x34:
        case 0x36:
        case 0x3d:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44: {
            CEntity* e = v->m_autoPilot.m_TargetEntity;
            CVector p = *PosOfPlaceable((CPlaceable*)e);
            return PickNextNodeToChaseCar(v, p.x, p.y, p.z, e);
        }
    }
    PickNextNodeRandomly(v);
    return false;
}

// The vehicle type getter is inlined in each arm of the mission switch.
static inline int GetVehicleType(CVehicle* v) { return v->m_nVehicleSubType; }

// 0x434e70
// name: Android CCarCtrl::JoinCarWithRoadAccordingToMission
void JoinCarWithRoadAccordingToMission(CVehicle* v) {
    CVector position;
    switch ((signed char)v->m_autoPilot.m_nCarMission) {
        case 0:
        case 1:
        case 7:
        case 10:
        case 0xb:
        case 0x22:
        case 0x2d:
        case 0x2e:
        case 0x31:
        case 0x32:
            JoinCarWithRoadSystem(v);
            return;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 0x15:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x2b:
        case 0x2c:
        case 0x40:
            JoinCarWithRoadSystemGotoCoors(v, FindPlayerCoors(&position, -1), 1, GetVehicleType(v) == 5);
            return;
        case 8:
        case 9:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0x21:
            JoinCarWithRoadSystemGotoCoors(v, &v->m_autoPilot.m_vecDestinationCoors, 1, GetVehicleType(v) == 5);
            return;
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x3c:
        case 0x3d:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44: {
            CEntity* target = v->m_autoPilot.m_TargetEntity;
            if (!target)
                return;
            // CPlaceable::GetPosition (0x404b30) inlined by the original: no call
            JoinCarWithRoadSystemGotoCoors(v, PosOfPlaceable(target), 1, GetVehicleType(v) == 5);
            return;
        }
        default:
            return;
    }
}

// 0x434f80
// name: Android CCarCtrl::SteerAICarWithPhysicsFollowPreRecordedPath (mission 0x22)
void SteerAICarWithPhysicsFollowPreRecordedPath(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake) {
    CVehicle* veh = veh_;
    int idx = veh->m_autoPilot.m_vehicleRecordingId;
    if (idx < 0 || gPlaybackBuffer[idx] == 0) {
        *brake = 0.0f;
        *gas = 0.0f;
        *steer = 0.0f;
        *handbrake = 0;
        veh->m_autoPilot.m_nCarMission = 0xb;
        return;
    }
    if (gPlaybackPaused[idx] != 0) {
        *gas = 0.0f;
        *steer = 0.0f;
        *brake = 0.5f;
        *handbrake = 0;
        return;
    }
    unsigned& off = gPlaybackIndex[idx];
    CVehicleStateEachFrame* r = gPlaybackBuffer[idx] + off / sizeof(CVehicleStateEachFrame);
    // Position of the vehicle, inlined here (CPlaceable::GetPosition is not called on this path).
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    // First pair of distances, from the record at off (3D, vp - record).
    float dx1 = vp->x - r->pos.x, dy1 = vp->y - r->pos.y, dz1 = vp->z - r->pos.z;
    float d1 = sqrt(dx1 * dx1 + dy1 * dy1 + dz1 * dz1);
    float dx2 = vp->x - r[1].pos.x, dy2 = vp->y - r[1].pos.y, dz2 = vp->z - r[1].pos.z;
    float d2 = sqrt(dx2 * dx2 + dy2 * dy2 + dz2 * dz2);
    for (;;) {
        if (d1 >= 1e+01f && d1 <= d2)
            break;
        off += sizeof(CVehicleStateEachFrame);
        if (off >= gPlaybackBufferSize[idx] - sizeof(CVehicleStateEachFrame)) {
            StopPlaybackRecordedCarInSlot(idx);
            veh->m_autoPilot.m_vehicleRecordingId = -1;
            *brake = 0.0f;
            *gas = 0.0f;
            *steer = 0.0f;
            *handbrake = 0;
            veh->m_autoPilot.m_nCarMission = 0xb;
            return;
        }
        // The original keeps the new record in a register only: it recomputes the two
        // distances from it, each with its own GetPosition call (0x404b30).
        CVehicleStateEachFrame* rn = gPlaybackBuffer[idx] + off / sizeof(CVehicleStateEachFrame);
        CVector* p1 = ((CPlaceable*)veh)->GetPosition();
        float ex1 = p1->x - rn->pos.x, ey1 = p1->y - rn->pos.y, ez1 = p1->z - rn->pos.z;
        d1 = sqrt(ex1 * ex1 + ey1 * ey1 + ez1 * ez1);
        CVector* p2 = ((CPlaceable*)veh)->GetPosition();
        float ex2 = p2->x - rn[1].pos.x, ey2 = p2->y - rn[1].pos.y, ez2 = p2->z - rn[1].pos.z;
        d2 = sqrt(ex2 * ex2 + ey2 * ey2 + ez2 * ez2);
    }
    CMatrix* m = veh->m_matrix;
    float curAngle = GetATanOfXY(m->up.x, m->up.y);
    // sic: after the loop the original reads the FIRST record (r), not the one the loop stopped on:
    // the loop only ever writes its new offset to a register.
    float targetAngle = GetATanOfXY(r->pos.x - vp->x, r->pos.y - vp->y);
    float desired = AvoidSteeringObstacles((CPlaceable*)veh, 0, targetAngle, curAngle, 2.0f);
    // WrapAngle (0x427520) inlined by the original.
    float st = desired - curAngle;
    while (st > (float)3.1415927410125732) st -= (float)6.2831854820251465;
    while (st < (float)-3.1415927410125732) st += (float)6.2831854820251465;
    float maxSt = FindMaxSteerAngle(veh);
    if (st < -maxSt) st = -maxSt;
    if (st > maxSt) st = maxSt;
    float recVy = (float)(r->velocity[1] / 16383.5);
    float recVx = (float)(r->velocity[0] / 16383.5);
    float recSpd = sqrt(recVy * recVy + recVx * recVx);
    float wantSpd = gPlaybackSpeed[idx] * (float)60.0 * recSpd;
    if (off < 0x321 && wantSpd <= 5.0f)
        wantSpd = 5.0f;
    float curSpd = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                               veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y) *
                   (float)60.0;
    float diff = wantSpd - curSpd;
    *brake = 0.0f;
    if (diff <= 0.0f) {
        *gas = 0.0f;
        float br = -diff / (float)20.0;
        if (br > (float)0.5) br = (float)0.5;
        *brake = br;
    } else if (curSpd < 2.0f) {
        float g = diff * (float)0.25;
        *gas = g > 1.0f ? 1.0f : g;
    } else {
        float g = diff * (float)0.125;
        *gas = g > 1.0f ? 1.0f : g;
    }
    *steer = st;
    *handbrake = 0;
}

// 0x435500
// name: Android CCarCtrl::SteerAICarWithPhysicsHeadingForTarget
void SteerTowardDestination(CVehicle* vehicle, CEntity* ignore, float x, float y,
                                   float* steer, float* gas, float* brake, char* handbrake) {
    *handbrake = 0;
    CMatrix* matrix = (CMatrix*)vehicle->m_matrix;
    float forwardX = matrix->up.x;
    float forwardY = matrix->up.y;
    float forwardSq = forwardX * forwardX + forwardY * forwardY;
    float forwardMagnitude = sqrt(forwardSq);
    if (forwardMagnitude != 0.0f) {
        forwardX /= forwardMagnitude;
        forwardY /= forwardMagnitude;
    } else {
        forwardX = 1.0f;
    }
    float wantedHeading = GetATanOfXY(x - PosOfPlaceable(vehicle)->x, y - PosOfPlaceable(vehicle)->y);
    float heading = GetATanOfXY(forwardX, forwardY);
    char mode = (char)vehicle->m_autoPilot.m_nCarDrivingStyle;
    if (mode == 2 || mode == 5 || mode == 6)
        wantedHeading = AvoidSteeringObstacles((CPlaceable*)vehicle, ignore, wantedHeading, heading, 1.0f);
    // the original inlines the wrap here (MSVC 16 refuses to inline the loop body into this large
    // function through the __forceinline helper, and the helper has no out-of-line copy in the binary)
    float steering = wantedHeading - heading;
    {
        const double halfTurn = PI;
        const double fullTurn = TWO_PI;
        while (steering < -halfTurn) steering = (float)(steering + fullTurn);
        while (steering > halfTurn) steering = (float)(steering - fullTurn);
    }
    CVector& velocity = vehicle->m_vecMoveSpeed;
    if (velocity.Magnitude() > 0.3f && (steering < 0.0f ? -steering : steering) > 0.7f)
        *handbrake = 1;
    float limit = FindMaxSteerAngle(vehicle);
    if (steering < -limit)
        steering = -limit;
    if (limit < steering)
        steering = limit;

    float headingSpeed = FindSpeedMultiplier(GetATanOfXY(x - PosOfPlaceable(vehicle)->x, y - PosOfPlaceable(vehicle)->y) - heading,
        0.4f, 1.2f, 0.4f);
    float requested = headingSpeed * vehicle->m_autoPilot.m_nCruiseSpeed;
    CVector speedVector = vehicle->m_vecMoveSpeed;
    float speed = (float)(speedVector.Magnitude() * 60.0);
    float speedError = requested - speed;
    *brake = 0.0f;
    if (speedError > 0.0f) {
        if (speed < 25.0f)
            *gas = speedError / 10.0 > 1.0 ? 1.0 : speedError / 10.0;
        else
            *gas = 1.0f;
        if (vehicle->m_nVehicleSubType == 10 && speedError > 3.0f && ((CBmx*)vehicle)->m_fControlPedaling <= 0.0f)
            ((CBmx*)vehicle)->m_fControlPedaling = 10.0f;
    } else {
        *gas = 0.0f;
        *brake = -speedError / 20.0 > 0.5 ? 0.5 : -speedError / 20.0;
    }
    *steer = steering;
}

// 0x4358d0
// name: Android CCarCtrl::SteerAICarWithPhysicsTryingToBlockTarget
void SteerAICarWithPhysicsTryingToBlockTarget(CVehicle* veh, CEntity* target, float tx, float ty, float vx, float vy,
                  float* steer, float* gas, float* brake, char* handbrake) { // target: unused (the original ignores its second argument)
    float vlen = sqrt(vx * vx + vy * vy);
    if (0.13f < vlen) {
        double k = 0.12999999523162842 / vlen;
        vx = (float)(vx * k);
        vy = (float)(vy * k);
    }
    tx = (float)(tx + vx * 60.0);
    float ny = (float)(ty + vy * 60.0);
    veh->m_autoPilot.m_nCarDrivingStyle = 2;
    SteerTowardDestination(veh, 0, tx, ny, steer, gas, brake, handbrake);
    float dist = (ny - PosOfPlaceable(veh)->y) * (ny - PosOfPlaceable(veh)->y) + (tx - PosOfPlaceable(veh)->x) * (tx - PosOfPlaceable(veh)->x);
    if (dist < 25.0) {
        veh->m_autoPilot.m_nCarMission = (veh->m_autoPilot.m_nCarMission == 0x12) ? 0x13 : 6;
    }
}

// 0x4359f0
// name: Android CCarCtrl::SteerAICarTowardsPointInEscort
void SteerAICarTowardsPointInEscort(CVehicle* veh, CPhysical* target, float offX, float offY,
                  float* steer, float* gas, float* brake, char* handbrake) {
    float localOff[3] = {offX, offY, 0.0f};
    float worldOff[3];
    MultiplyMatrixWithVector((CVector*)worldOff, target->m_matrix, (CVector*)localOff);
    float tx = worldOff[0] + target->m_vecMoveSpeed.x;
    float ty = worldOff[1] + target->m_vecMoveSpeed.y;
    *handbrake = 0;
    CMatrixLink* m = veh->m_matrix;
    float fx = m->up.x, fy = m->up.y;
    float flen = sqrt(fx * fx + fy * fy);
    if (flen == 0.0f) {
        fx = 1.0f;
    } else {
        fx /= flen;
        fy /= flen;
    }
    CMatrixLink* tm = target->m_matrix;
    float aimX = tx + tm->up.x * (float)3.0;
    float aimY = ty + tm->up.y * (float)3.0;
    float* vp = PosArrayOfPlaceable(veh);
    float curAngle = GetATanOfXY(fx, fy);
    float targetAngle = GetATanOfXY(aimX - vp[0], aimY - vp[1]);
    float desired = AvoidSteeringObstacles(veh, 0, targetAngle, curAngle, 1.0f);
    float st = WrapAnglePi(desired - curAngle);
    float maxSt = FindMaxSteerAngle(veh);
    if (st < -maxSt) st = -maxSt;
    if (st > maxSt) st = maxSt;
    GetATanOfXY(tx - vp[0], ty - vp[1]);
    float fwdDist = (tx - vp[0]) * fx + (ty - vp[1]) * fy;
    float dist = sqrt((tx - vp[0]) * (tx - vp[0]) + (ty - vp[1]) * (ty - vp[1]));
    float wantSpd;
    if (fwdDist <= 0.5f) {
        if (dist < (float)15.0) {
            *steer = 0.0f;
            *gas = 0.0f;
            *brake = (fwdDist >= -3.0f) ? 0.1f : 1.0f;
            return;
        }
        wantSpd = 8.0f;
    } else {
        float tSpd = sqrt(target->m_vecMoveSpeed.x * target->m_vecMoveSpeed.x +
                                 target->m_vecMoveSpeed.y * target->m_vecMoveSpeed.y) *
                     (float)60.0;
        if (dist >= (float)15.0) {
            wantSpd = 3e+02f;
        } else {
            float extra = (fwdDist - (float)0.5) - (float)0.1f;
            if (extra > (float)4.0) extra = (float)4.0;
            wantSpd = dist * (float)3.5;
            if (wantSpd < tSpd + extra)
                wantSpd = tSpd + extra;
        }
        if (wantSpd > tSpd + (float)10.0)
            wantSpd = tSpd + (float)10.0;
    }
    float curSpd = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                               veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y) *
                   (float)60.0;
    float diff = wantSpd - curSpd;
    *brake = 0.0f;
    if (diff <= 0.0f) {
        *gas = 0.0f;
        float br = -diff / (float)20.0;
        *brake = br > (float)0.5 ? (float)0.5 : br;
        *steer = st;
        return;
    }
    if (curSpd >= (float)25.0) {
        *gas = 1.0f;
    } else {
        float g = diff / (float)10.0;
        *gas = g > 1.0f ? 1.0f : g;
    }
    *steer = st;
}

// 0x435f40
// name: Android CCarCtrl::SteerAICarParkParallel (missions 0x2e / 0x32)
void SteerAICarParkParallel(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake) {
    CVehicle* veh = veh_;
    unsigned n1 = veh->m_autoPilot.m_startingRouteNode.Raw();
    unsigned n0 = veh->m_autoPilot.m_currentAddress.Raw();
    if (!gPaths.m_pPathNodes[n1 & 0xffff] || !gPaths.m_pPathNodes[n0 & 0xffff]) {
        veh->m_autoPilot.m_nCarMission = 0xb;
        *brake = 0.0f;
        *gas = 0.0f;
        *steer = 0.0f;
        return;
    }
    CPathNode* p1 = &gPaths.m_pPathNodes[n1 & 0xffff][n1 >> 16];
    CPathNode* p0 = &gPaths.m_pPathNodes[n0 & 0xffff][n0 >> 16];
    float scale = (float)0.125;
    float tx, ty;
    if (veh->m_autoPilot.m_nCarMission == 0x2e) {
        CVector d = CVector(
            p1->field_8 * scale - p0->field_8 * scale,
            p1->field_a * scale - p0->field_a * scale,
            0.0f);
        d.Normalise();
        tx = p1->field_8 * scale + d.x;
        ty = p1->field_a * scale + d.y;
    } else {
        tx = p1->field_8 * scale;
        ty = p1->field_a * scale;
    }
    SteerTowardDestination(veh, 0, tx, ty, steer, gas, brake, handbrake);
    if (veh->m_autoPilot.m_nCruiseSpeed > 7)
        veh->m_autoPilot.m_nCruiseSpeed = 8;
    float* vp = PosArrayOfPlaceable(veh);
    float dist = sqrt((tx - vp[0]) * (tx - vp[0]) + (ty - vp[1]) * (ty - vp[1]));
    if (veh->m_autoPilot.m_nCarMission == 0x2e) {
        if (dist < 4.0f)
            veh->m_autoPilot.m_nCarMission = 0x32;
    } else if (dist < 2.0f) {
        veh->m_vehicleFlagBytes[0] &= 0xaf;
        veh->m_autoPilot.m_nCarMission = 0xb;
        CPed* drv = veh->m_driver;
        if (drv) {
            CTaskComplexLeaveAnyCar* t = new CTaskComplexLeaveAnyCar(0, true, false);
            drv->GetIntelligence()->GetTaskManager()->SetTask((CTask*)t, 3, false);
        }
        for (int i = 0; i < 8; ++i) {
            CPed* pass = veh->m_passengers[i];
            if (pass) {
                CTaskComplexLeaveAnyCar* tm = new CTaskComplexLeaveAnyCar(0, true, false);
                pass->GetIntelligence()->GetTaskManager()->SetTask((CTask*)tm, 3, false);
            }
        }
    }
}

// This unit inlines the ctor (0x422340 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexLeaveAnyCar::CTaskComplexLeaveAnyCar(int delay, bool a, bool b) : m_nDelayTime(delay), m_sensibleLeaveCar(a), m_forceGetOut(b) {}

// 0x4362e0
// name: Android CCarCtrl::SteerAICarParkPerpendicular (missions 0x2d / 0x31)
void SteerAICarParkPerpendicular(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake) {
    CVehicle* veh = veh_;
    unsigned n1 = veh->m_autoPilot.m_startingRouteNode.Raw();
    unsigned n0 = veh->m_autoPilot.m_currentAddress.Raw();
    if (!gPaths.m_pPathNodes[n1 & 0xffff] || !gPaths.m_pPathNodes[n0 & 0xffff]) {
        veh->m_autoPilot.m_nCarMission = 0xb;
        *brake = 0.0f;
        *gas = 0.0f;
        *steer = 0.0f;
        return;
    }
    float scale = (float)0.125;
    CPathNode* p1 = &gPaths.m_pPathNodes[n1 & 0xffff][n1 >> 16];
    CPathNode* p0 = &gPaths.m_pPathNodes[n0 & 0xffff][n0 >> 16];
    if (veh->m_autoPilot.m_nCarMission == 0x2d) {
        float a[3] = {p1->field_8 * scale, p1->field_a * scale, 0.0f};
        float b[3] = {p0->field_8 * scale, p0->field_a * scale, 0.0f};
        float* vp = PosArrayOfPlaceable(veh);
        float c[3] = {vp[0], vp[1], 0.0f};
        if (DistToInfiniteLine((const CVector*)a, (const CVector*)b, (const CVector*)c) < 6.0f)
            veh->m_autoPilot.m_nCarMission = 0x31;
    }
    CPathNode* tgt = (veh->m_autoPilot.m_nCarMission == 0x2d) ? p0 : p1;
    float tx = tgt->field_8 * scale;
    float ty = tgt->field_a * scale;
    SteerTowardDestination(veh, 0, tx, ty, steer, gas, brake, handbrake);
    if (veh->m_autoPilot.m_nCruiseSpeed > 7)
        veh->m_autoPilot.m_nCruiseSpeed = 8;
    float* vp = PosArrayOfPlaceable(veh);
    float dx = p1->field_8 * scale - vp[0];
    float dy = p1->field_a * scale - vp[1];
    if (sqrt(dx * dx + dy * dy) < 2.0f) {
        veh->m_autoPilot.m_nMovementFlags |= 2;
        veh->m_vehicleFlagBytes[0] &= 0xaf;
        veh->m_autoPilot.m_nCarMission = 0xb;
        CPed* drv = veh->m_driver;
        if (drv) {
            CTaskComplexLeaveAnyCar* tm = new CTaskComplexLeaveAnyCar(0, true, false);
            drv->GetIntelligence()->GetTaskManager()->SetTask((CTask*)tm, 3, false);
        }
        for (int i = 0; i < 8; ++i) {
            CPed* pass = veh->m_passengers[i];
            if (pass) {
                CTaskComplexLeaveAnyCar* tm = new CTaskComplexLeaveAnyCar(0, true, false);
                pass->GetIntelligence()->GetTaskManager()->SetTask((CTask*)tm, 3, false);
            }
        }
    }
}

// 0x4366a0
void GenerateRandomCars() {
    if (gCutsceneRunning) {
        gCountDownToCarsAtStart = 2;
        return;
    }
    if (DontCreateCivilians() || gCurrArea)
        return;
    if (IsPlayerInSpecialArea() && gTimeNextMadDriverChaseCreated > 480.0)
        gTimeNextMadDriverChaseCreated = RandomFloat(240.0f, 480.0f);
    gTimeNextMadDriverChaseCreated = gTimeNextMadDriverChaseCreated - (float)(gTimeStep / 50.0);
    if (gCarCounts[0] < 0x2d) {
        if (!gCountDownToCarsAtStart) {
            GenerateOneRandomCar();
            GenerateOneRandomCar();
        } else if (!--gCountDownToCarsAtStart) {
            for (int i = 100; i; i--)
                GenerateOneRandomCar();
            gGeneratorsForced = 0x14;
        }
    }
    TrainGeneration();
    PlaneGeneration();
    if ((gPrevTimeInMs ^ gTimeMs) & ~0xfffu)
        GenerateEmergencyServicesCar();
}


// a vehicle teleported to (x, y, z) (ground when z <= -100; with addHeight raised by its centre of mass
// height): its upside-down check dropped, the space cleared, cars / bikes set on their wheels
// 0x4367a0
// name: Android CCarCtrl::SetCoordsOfScriptCar
void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int clearOrientation, char addHeight) {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    int i = (CVehiclePoolSlot*)veh - pool->objects;
    int handle = (i << 8) + pool->GetFlagsByte(i);
    if (z <= -100.0)
        z = FindGroundZFor2DCoord(x, y);
    if (addHeight)
        z = ((CEntity*)veh)->GetDistanceFromCentreOfMassToBase() + z;
    veh->SetIsStatic(0);
    gStuckCars.ClearStuckFlagForCar(handle);
    {
        if (veh->m_nVehicleType == 5) {
            CVector q = CVector(x, y, z);
            veh->Teleport(q, clearOrientation);
            ClearSpaceForMissionEntity(&q, (CEntity*)veh);
            veh->m_autoPilot.m_nTempAction = 0;
            return;
        }
        CVector q = CVector(x, y, z);
        veh->Teleport(q, clearOrientation);
    }
    int type = veh->m_nVehicleType;
    switch (type) {
        case 0:
        case 0xb:
            ((CAutomobile*)veh)->AutomobileSetup();
            break;
        case 9:
            ((CBike*)veh)->PlaceOnRoadProperly();
            break;
    }
    {
        CVector q = CVector(x, y, z);
        ClearSpaceForMissionEntity(&q, (CEntity*)veh);
    }
    JoinCarWithRoadAccordingToMission(veh);
    veh->m_autoPilot.m_nTempAction = 0;
}




static const float* ModelColBounds(CEntity* entity) {
    return &gModelInfos[entity->m_modelIndex]->m_pColModel->m_vecMin.x; // the six floats of m_vecMin, m_vecMax
}

// The time interval in [0, 1] when a moving coordinate is inside one side of the footprint.
static void SweepTrafficSlab(float position, float velocity, float low, float high,
                             float& entry, float& exit) {
    entry = 0.0f;
    exit = 1.0f;
    if (position < low) {
        if (velocity > 0.0f) {
            entry = (low - position) / velocity;
            if (entry < 1.0f) {
                float farSide = entry + (high - low) / velocity;
                if (farSide < 1.0f)
                    exit = farSide;
                return;
            }
        }
        entry = 1.0f;
    } else if (position > high) {
        if (velocity < 0.0f) {
            entry = (high - position) / velocity;
            if (entry < 1.0f) {
                float farSide = entry - (high - low) / velocity;
                if (farSide < 1.0f)
                    exit = farSide;
                return;
            }
        }
        entry = 1.0f;
    } else if (velocity < 0.0f) {
        exit = (low - position) / velocity;
    } else if (velocity > 0.0f) {
        exit = (high - position) / velocity;
    }
}

// the speed the vehicle wants: its cruise speed (+0x3d0 x +0x3d4) slowed for the vehicles (not mission 6),
// peds and objects within 14 m; missions 2 / 3 / 5 skip that, others than 0 / 4 average it with the cruise
// 0x4368f0
// name: Android CCarCtrl::FindMaximumSpeedForThisCarInTraffic
float FindMaximumSpeedForThisCarInTraffic(CVehicle* v) {
    char m = (char)v->m_autoPilot.m_nCarDrivingStyle;
    if (m == 2 || m == 3 || m == 5)
        return (unsigned char)(char)v->m_autoPilot.m_nCruiseSpeed * v->m_autoPilot.m_SpeedMult;
    float r = 14.0f;
    float x1 = PosOfPlaceable(v)->x - r, x2 = PosOfPlaceable(v)->x + r, y1 = PosOfPlaceable(v)->y - r, y2 = r + PosOfPlaceable(v)->y;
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
    float speed = (unsigned char)(char)v->m_autoPilot.m_nCruiseSpeed * v->m_autoPilot.m_SpeedMult;
    for (int y = sy1; y <= sy2; y++)
        for (int x = sx1; x <= sx2; x++) {
            CPtrListDouble* s = gRepeatSectors[(x & 0xf) + (y & 0xf) * 16].lists;
            if ((char)v->m_autoPilot.m_nCarDrivingStyle != 6)
                SlowCarDownForCarsSectorList((CPtrNode**)s, v, x1, y1, x2, y2, &speed,
                                (unsigned char)(char)v->m_autoPilot.m_nCruiseSpeed * v->m_autoPilot.m_SpeedMult);
            SlowCarDownForPeds(s + 1, v, x1, y1, x2, y2, &speed,
                               (unsigned char)(char)v->m_autoPilot.m_nCruiseSpeed * v->m_autoPilot.m_SpeedMult);
            SlowCarDownForObjectsSectorList((CPtrNode**)&s[2], v, x1, y1, x2, y2, &speed,
                            (unsigned char)(char)v->m_autoPilot.m_nCruiseSpeed * v->m_autoPilot.m_SpeedMult);
        }
    v->m_vehicleFlagBytes[1] |= 0x20;
    if ((char)v->m_autoPilot.m_nCarDrivingStyle != 0 && (char)v->m_autoPilot.m_nCarDrivingStyle != 4)
        return ((unsigned char)(char)v->m_autoPilot.m_nCruiseSpeed * v->m_autoPilot.m_SpeedMult + speed) * 0.5f;
    return speed;
}


// every 4 frames the wanted speed (+0x3cc: 0 at lights / 0x4a38e0), then the cruise speed (+0x3c8) eases to
// it (up 0.05, down 0.7 per time step; below 0.1 straight to 0)
// 0x436c40
// name: Android CCarCtrl::SlowCarOnRailsDownForTrafficAndLights
void SlowCarOnRailsDownForTrafficAndLights(CVehicle* v_) {
    CVehicle* v = v_;
    if (((v->m_randomSeed + CTimer::m_FrameCounter) & 3) == 0) {
        if (ShouldCarStopForLight(v, 0) || ShouldCarStopForBridge(v)) {
            CarHasReasonToStop(v);
            v->m_autoPilot.m_fMaxTrafficSpeed = 0.0f;
        } else
            v->m_autoPilot.m_fMaxTrafficSpeed = FindMaximumSpeedForThisCarInTraffic(v);
    }
    float want = v->m_autoPilot.m_fMaxTrafficSpeed;
    if (want >= v->m_autoPilot.m_speed) {
        if (want > v->m_autoPilot.m_speed) {
            float s = (float)(gTimeStep * 0.05000000074505806 + v->m_autoPilot.m_speed);
            (&v->m_autoPilot)->ModifySpeed(s < want ? s : want);
        }
    } else if (v->m_autoPilot.m_speed != 0.0f) {
        if (0.1f <= v->m_autoPilot.m_speed) {
            float s = (float)(v->m_autoPilot.m_speed - gTimeStep * 0.699999988079071);
            (&v->m_autoPilot)->ModifySpeed(want < s ? s : want);
        } else if (v->m_autoPilot.m_speed != 0.0f)
            (&v->m_autoPilot)->ModifySpeed(0.0f);
    }
}

static inline float LinkX(const CCarPathLink* link) { return (float)(link->x * 0.125); }
static inline float LinkY(const CCarPathLink* link) { return (float)(link->y * 0.125); }

// 0x436da0
// name: Android CCarCtrl::SteerAICarWithPhysicsFollowPath (node check first, lane offsets)
void SteerAICarWithPhysicsFollowPath(CVehicle* vehicle, float* steer, float* gas, float* brake, char* handbrake) {
    CVehicle* v = vehicle;
    if (CheckRouteNodesLoaded(v))
        return;

    CMatrix* matrix = vehicle->m_matrix;
    float forwardX = matrix->up.x;
    float forwardY = matrix->up.y;
    float forwardMagnitude = sqrtf(forwardX * forwardX + forwardY * forwardY);
    if (forwardMagnitude != 0.0f) {
        forwardX /= forwardMagnitude;
        forwardY /= forwardMagnitude;
    } else {
        forwardX = 1.0f;
    }

    if (!gPaths.m_pPathNodes[vehicle->m_autoPilot.m_nCurrentPathNodeInfo >> 10] ||
        !gPaths.m_pPathNodes[vehicle->m_autoPilot.m_nNextPathNodeInfo >> 10]) {
        *brake = 1.0f;
        *gas = *steer = 0.0f;
        *handbrake = 0;
        return;
    }
    float currentDirectionX = (float)(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)->dirX * (double)0.01f * v->m_autoPilot.field_25);
    float currentDirectionY = (float)(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)->dirY * (double)0.01f * v->m_autoPilot.field_25);
    float nextDirectionX = (float)(CarPathLinkByAddress(vehicle->m_autoPilot.m_nNextPathNodeInfo)->dirX * (double)0.01f * v->m_autoPilot.field_26);
    float nextDirectionY = (float)(CarPathLinkByAddress(vehicle->m_autoPilot.m_nNextPathNodeInfo)->dirY * (double)0.01f * v->m_autoPilot.field_26);
    float laneOffset = (float)((v->m_autoPilot.m_nCurrentLane + CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)->OneWayLaneOffset()) * (double)5.4f);
    float nextOffset = (float)((v->m_autoPilot.m_nNextLane + CarPathLinkByAddress(vehicle->m_autoPilot.m_nNextPathNodeInfo)->OneWayLaneOffset()) * (double)5.4f);
    if (vehicle->m_nVehicleSubType == 10) {
        laneOffset = (float)(laneOffset + 1.4580000638961792);
        nextOffset = (float)(nextOffset + 1.4580000638961792);
    }

    float targetX = LinkX(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) + laneOffset * currentDirectionY;
    float targetY = LinkY(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) - laneOffset * currentDirectionX;
    float nextTargetX = LinkX(CarPathLinkByAddress(vehicle->m_autoPilot.m_nNextPathNodeInfo)) + nextOffset * nextDirectionY;
    float nextTargetY = LinkY(CarPathLinkByAddress(vehicle->m_autoPilot.m_nNextPathNodeInfo)) - nextOffset * nextDirectionX;
    float x = PosOfPlaceable(v)->x - targetX;
    float y = PosOfPlaceable(v)->y - targetY;
    float distance = sqrtf(x * x + y * y);
    float nextX = nextTargetX - targetX;
    float nextY = nextTargetY - targetY;
    float linkDistance = sqrtf(nextX * nextX + nextY * nextY);
    float dot = nextX * x + nextY * y;
    if (distance < 5.0f || (dot > 0.0f && distance < 8.0f) ||
        dot / (distance * linkDistance) > (double)0.7f ||
        vehicle->m_autoPilot.m_nCurrentPathNodeInfo == vehicle->m_autoPilot.m_nNextPathNodeInfo) {
        if (PickNextNodeAccordingStrategy(v)) {
            // The mission is stored as a literal in every case, not as an increment: the original's case
            // bodies differ (3 / 5 / 0x2c / 9 / 0xd / 0x10 / 0x12), so the compiler keeps one
            // FindPlayerCoors / vector-copy block per case instead of merging the identical increments.
            // The three FindPlayerCoors cases each own their out-parameter (the original keeps three
            // distinct temps, whatever the frame packer would do with one shared local).
            CVector playerPosition2;
            CVector playerPosition4;
            CVector playerPosition2b;
            CVector destination;
            switch ((char)v->m_autoPilot.m_nCarMission) {
                case 8:
                    v->m_autoPilot.m_nCarMission = 9;
                    // the original reads the destination straight from the autopilot (no copy)
                    SteerTowardDestination(v, 0, v->m_autoPilot.m_vecDestinationCoors.x,
                                           v->m_autoPilot.m_vecDestinationCoors.y, steer, gas, brake, handbrake);
                    return;
                case 0xc:
                    v->m_autoPilot.m_nCarMission = 0xd;
                    SteerTowardDestination(v, 0, v->m_autoPilot.m_vecDestinationCoors.x,
                                           v->m_autoPilot.m_vecDestinationCoors.y, steer, gas, brake, handbrake);
                    return;
                case 4:
                    v->m_autoPilot.m_nCarMission = 5;
                    destination = *FindPlayerCoors(&playerPosition4, -1);
                    SteerTowardDestination(v, 0, destination.x, destination.y, steer, gas, brake, handbrake);
                    return;
                case 0x2b:
                    v->m_autoPilot.m_nCarMission = 0x2c;
                    destination = *FindPlayerCoors(&playerPosition2b, -1);
                    SteerTowardDestination(v, 0, destination.x, destination.y, steer, gas, brake, handbrake);
                    return;
                case 2:
                    v->m_autoPilot.m_nCarMission = 3;
                    destination = *FindPlayerCoors(&playerPosition2, -1);
                    SteerTowardDestination(v, 0, destination.x, destination.y, steer, gas, brake, handbrake);
                    return;
                case 0xf:
                    v->m_autoPilot.m_nCarMission = 0x10;
                    destination = *PosOfPlaceable(vehicle->m_autoPilot.m_TargetEntity);
                    SteerTowardDestination(v, 0, destination.x, destination.y, steer, gas, brake, handbrake);
                    return;
                case 0x11:
                    v->m_autoPilot.m_nCarMission = 0x12;
                    destination = *PosOfPlaceable(vehicle->m_autoPilot.m_TargetEntity);
                    SteerTowardDestination(v, 0, destination.x, destination.y, steer, gas, brake, handbrake);
                    return;
                case 0x41:
                case 0x42:
                case 0x43:
                case 0x44:
                    v->m_autoPilot.m_nCarMission -= 36;
                    destination = *PosOfPlaceable(vehicle->m_autoPilot.m_TargetEntity);
                    SteerTowardDestination(v, 0, destination.x, destination.y, steer, gas, brake, handbrake);
                    return;
                default:
                    break;
            }
        }
        if (!gPaths.m_pPathNodes[vehicle->m_autoPilot.m_nCurrentPathNodeInfo >> 10] ||
            !gPaths.m_pPathNodes[vehicle->m_autoPilot.m_nNextPathNodeInfo >> 10]) {
            *brake = 1.0f;
            *gas = *steer = 0.0f;
            *handbrake = 0;
            return;
        }
        laneOffset = (float)((v->m_autoPilot.m_nCurrentLane + CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)->OneWayLaneOffset()) * (double)5.4f);
        x = LinkX(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) + laneOffset * currentDirectionY - PosOfPlaceable(v)->x;
        y = LinkY(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) - laneOffset * currentDirectionX - PosOfPlaceable(v)->y;
        distance = sqrtf(x * x + y * y);
        currentDirectionX = (float)(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)->dirX * (double)0.01f * v->m_autoPilot.field_25);
        currentDirectionY = (float)(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)->dirY * (double)0.01f * v->m_autoPilot.field_25);
        nextDirectionX = (float)(CarPathLinkByAddress(vehicle->m_autoPilot.m_nNextPathNodeInfo)->dirX * (double)0.01f * v->m_autoPilot.field_26);
        nextDirectionY = (float)(CarPathLinkByAddress(vehicle->m_autoPilot.m_nNextPathNodeInfo)->dirY * (double)0.01f * v->m_autoPilot.field_26);
    }

    CVector aim;
    aim = CVector(LinkX(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) + laneOffset * currentDirectionY,
                  LinkY(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) - laneOffset * currentDirectionX, 0.0f);
    aim.x = (float)(aim.x - currentDirectionX * distance * (double)0.35f);
    aim.y = (float)(aim.y - currentDirectionY * distance * (double)0.35f);
    if (distance > 40.0f) {
        aim = CVector(LinkX(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) + laneOffset * currentDirectionY,
                      LinkY(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) - laneOffset * currentDirectionX, 0.0f);
    }
    float wantedHeading = GetATanOfXY(aim.x - PosOfPlaceable(v)->x, aim.y - PosOfPlaceable(v)->y);
    float heading = GetATanOfXY(forwardX, forwardY);
    char mode = v->m_autoPilot.m_nCarDrivingStyle;
    if (mode == 2 || mode == 5 || mode == 6)
        wantedHeading = AvoidSteeringObstacles((CPlaceable*)v, 0, wantedHeading, heading, 1.0f);
    float steering = wantedHeading - heading;
    while (steering < -PI)
        steering = (float)(steering + TWO_PI);
    while (steering > PI)
        steering = (float)(steering - TWO_PI);
    float steeringLimit = FindMaxSteerAngle(v);
    if (steering < -steeringLimit)
        steering = -steeringLimit;
    if (steeringLimit < steering)
        steering = steeringLimit;
    float speed = (float)(DotProduct(v->m_vecMoveSpeed, vehicle->m_matrix->up) * 60.0);
    float trafficSpeed;
    switch ((signed char)v->m_autoPilot.m_nCarDrivingStyle) {
        case 0:
        case 1:
        case 4:
        case 6:
            trafficSpeed = FindMaximumSpeedForThisCarInTraffic(v) / v->m_autoPilot.m_nCruiseSpeed;
            break;
        default:
            trafficSpeed = 1.0f;
            break;
    }
    switch ((signed char)v->m_autoPilot.m_nCarDrivingStyle) {
        case 0:
        case 1:
        case 5:
        case 6:
            if (ShouldCarStopForLight(v, 0)) {
                CarHasReasonToStop(v);
                trafficSpeed = 0.0f;
            }
            break;
    }
    if (ShouldCarStopForBridge(v)) {
        CarHasReasonToStop(v);
        trafficSpeed = 0.0f;
    }

    laneOffset = (float)((v->m_autoPilot.m_nCurrentLane + CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)->OneWayLaneOffset()) * (double)5.4f);
    float nodeHeading = GetATanOfXY(
        LinkX(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) + laneOffset * currentDirectionY - PosOfPlaceable(v)->x,
        LinkY(CarPathLinkByAddress(vehicle->m_autoPilot.m_nCurrentPathNodeInfo)) - laneOffset * currentDirectionX - PosOfPlaceable(v)->y);
    float headingSpeed = FindSpeedMultiplier(nodeHeading - heading, 0.4f, 1.2f, 0.4f);
    float oldHeading = GetATanOfXY(currentDirectionX, currentDirectionY);
    float newHeading = GetATanOfXY(nextDirectionX, nextDirectionY);
    float turnSpeed = FindSpeedMultiplier(oldHeading - newHeading, 0.1f, 1.2f, 0.4f);
    if (distance > 40.0f || v->m_autoPilot.m_nCruiseSpeed < 12)
        turnSpeed = 1.0f;
    else
        turnSpeed = (float)(1.0 - (1.0 - turnSpeed) * (1.0 - distance / 40.0));
    headingSpeed = (headingSpeed < turnSpeed ? headingSpeed : turnSpeed) < trafficSpeed
                       ? (headingSpeed < turnSpeed ? headingSpeed : turnSpeed) : trafficSpeed;

    float wantedSpeed = v->m_autoPilot.m_nCruiseSpeed * headingSpeed;
    float speedError = wantedSpeed - speed;
    *brake = 0.0f;
    if (wantedSpeed < 0.05000000074505806 && speedError < 0.029999999329447746) {
        *brake = 1.0f;
        *gas = 0.0f;
    } else if (speedError > 0.0f) {
        if (speed < 2.0f)
            *gas = speedError * 0.25 > 1.0 ? 1.0 : speedError * 0.25;
        else
            *gas = speedError * 0.125 > 1.0 ? 1.0 : speedError * 0.125;
        if (vehicle->m_nVehicleSubType == 10 && speedError > 3.0f && ((CBmx*)v)->m_fControlPedaling <= 0.0f)
            ((CBmx*)v)->m_fControlPedaling = 10.0f;
    } else {
        *gas = 0.0f;
        *brake = -speedError / 12.0 > 0.5 ? 0.5 : -speedError / 12.0;
    }
    *steer = steering;
    *handbrake = 0;
    if ((v->m_autoPilot.m_nCarMission == 8 || v->m_autoPilot.m_nCarMission == 0xc) && v->m_autoPilot.m_nTempAction == 0) {
        const CVector* position = PosOfPlaceable(v);
        const CVector* destination = &v->m_autoPilot.m_vecDestinationCoors;
        CVector difference = CVector(position->x - destination->x, position->y - destination->y, position->z - destination->z);
        float remaining = difference.MagnitudeCall();
        if (remaining < 8.0f) {
            // sic: the original projects the world position, even though the distance uses the destination.
            float forward = DotProduct(*PosOfPlaceable(v), vehicle->m_matrix->up);
            if ((forward < 0.0f ? -forward : forward) / remaining < (double)0.2f) {
                v->m_autoPilot.m_nTempAction = 3;
                vehicle->m_autoPilot.m_nTempActionTime = gTimeMs + 2000;
            }
        }
    }
}

// 0x437e00
// name: Android CCarCtrl::SteerAICarWithPhysicsFollowPath_Racing (no lane offsets, DealWithBend_Racing; mission 0x21)
void SteerAICarWithPhysicsFollowPath_Racing(CBmx* veh_, float* steer, float* gas, float* brake, char* handbrake) {
    CBmx* veh = veh_;
    char clamped = 0;
    if (CheckRouteNodesLoaded((CVehicle*)veh))
        return;
    CMatrixLink* m = veh->m_matrix;
    float fwdSpd = (m->up.y * veh->m_vecMoveSpeed.y + m->up.x * veh->m_vecMoveSpeed.x + m->up.z * veh->m_vecMoveSpeed.z) * (float)60.0;
    float fx = m->up.x, fy = m->up.y;
    float flen = sqrt(fx * fx + fy * fy);
    if (flen == 0.0f) {
        fx = 1.0f;
    } else {
        fx /= flen;
        fy /= flen;
    }
    unsigned short linkA = veh->m_autoPilot.m_nCurrentPathNodeInfo;
    unsigned short linkB = veh->m_autoPilot.m_nNextPathNodeInfo;
    if (!gPaths.m_pPathNodes[linkA >> 10] || !gPaths.m_pPathNodes[linkB >> 10]) {
        *brake = 1.0f;
        *gas = 0.0f;
        *steer = 0.0f;
        *handbrake = 0;
        return;
    }
    float scale = (float)0.125;
    CCarPathLink* la = gPaths.m_pNaviNodes[linkA >> 10] + (linkA & 0x3ff);
    CCarPathLink* lb = gPaths.m_pNaviNodes[linkB >> 10] + (linkB & 0x3ff);
    float ax = la->x * scale, ay = la->y * scale;
    float bx = lb->x * scale, by = lb->y * scale;
    float* vp = PosArrayOfPlaceable(veh);
    float dx = vp[0] - ax, dy = vp[1] - ay;
    float distA = sqrt(dx * dx + dy * dy);
    float sx = bx - ax, sy = by - ay;
    float segLen = sqrt(sx * sx + sy * sy);
    float dot = sx * dx + sy * dy;
    if (distA < 8.0f || (dot > 0.0f && distA < 12.0f) ||
        dot / (segLen * distA) > (float)0.699999988079071 || linkB == linkA) {
        short* pathCount = &veh->m_autoPilot.m_nPathFindNodesCount;
        if (*pathCount < 4) {
            CVector vehPos = CVector(vp[0], vp[1], vp[2]);
            CVector routeEnd = CVector(veh->m_autoPilot.m_vecDestinationCoors.x, veh->m_autoPilot.m_vecDestinationCoors.y, veh->m_autoPilot.m_vecDestinationCoors.z);
            gPaths.DoPathSearch(
                0, vehPos, veh->m_autoPilot.m_startingRouteNode.Raw(), routeEnd,
                veh->m_autoPilot.m_aPathFindNodesInfo, pathCount, 8, 0, 999999.9f, 0, 999999.9f,
                (veh->m_autoPilot.m_nCarCtrlFlags >> 6) & 1, gForbiddenNode,
                veh->m_modelIndex == 0x21b, false);
            if (*pathCount > 0) {
                (&veh->m_autoPilot)->AdvanceRoute();
                if (*pathCount > 0 && (&veh->m_autoPilot.m_startingRouteNode)->IsEqual(&veh->m_autoPilot.m_aPathFindNodesInfo[0]))
                    (&veh->m_autoPilot)->AdvanceRoute();
            }
            if (*pathCount < 1) {
                veh->m_autoPilot.m_nCarMission = 9;
                SteerTowardDestination((CVehicle*)veh, 0, veh->m_autoPilot.m_vecDestinationCoors.x, veh->m_autoPilot.m_vecDestinationCoors.y, steer, gas, brake, handbrake);
                return;
            }
        }
        veh->m_autoPilot.m_endingRouteNode = veh->m_autoPilot.m_currentAddress;
        veh->m_autoPilot.m_currentAddress = veh->m_autoPilot.m_startingRouteNode;
        veh->m_autoPilot.m_startingRouteNode = veh->m_autoPilot.m_aPathFindNodesInfo[0];
        (&veh->m_autoPilot)->AdvanceRoute();
        veh->m_autoPilot.m_nPreviousPathNodeInfo = veh->m_autoPilot.m_nCurrentPathNodeInfo;
        veh->m_autoPilot.field_24 = veh->m_autoPilot.field_25;
        veh->m_autoPilot.field_25 = veh->m_autoPilot.field_26;
        veh->m_autoPilot.m_nCurrentPathNodeInfo = veh->m_autoPilot.m_nNextPathNodeInfo;
        veh->m_autoPilot.m_nCurrentLane = veh->m_autoPilot.m_nNextLane;
        unsigned cur = veh->m_autoPilot.m_currentAddress.Raw();
        unsigned area = cur & 0xffff;
        int base = gPaths.m_pPathNodes[area][cur >> 16].field_10;
        int k = 0;
        while (gPaths.m_pNodeLinks[area][base + k].Raw() != veh->m_autoPilot.m_startingRouteNode.Raw())
            k++;
        veh->m_autoPilot.m_nNextPathNodeInfo = gPaths.m_pNaviLinks[area][base + k];
        if (veh->m_autoPilot.m_currentAddress.m_wAreaId < veh->m_autoPilot.m_startingRouteNode.m_wAreaId ||
            (veh->m_autoPilot.m_currentAddress.m_wAreaId == veh->m_autoPilot.m_startingRouteNode.m_wAreaId &&
             veh->m_autoPilot.m_currentAddress.m_wNodeId < veh->m_autoPilot.m_startingRouteNode.m_wNodeId)) {
            veh->m_autoPilot.field_26 = -1;
        } else {
            veh->m_autoPilot.field_26 = 1;
        }
    }
    unsigned short links[8];
    char dirs[8];
    unsigned nodes[5];
    for (int i = 0; i < 8; ++i) {
        links[i] = 0xffff;
        dirs[i] = 1;
    }
    links[0] = veh->m_autoPilot.m_nCurrentPathNodeInfo;
    dirs[0] = veh->m_autoPilot.field_25;
    links[1] = veh->m_autoPilot.m_nNextPathNodeInfo;
    dirs[1] = veh->m_autoPilot.field_26;
    nodes[0] = veh->m_autoPilot.m_startingRouteNode.Raw();
    for (int i = 0; i < 4; ++i) {
        unsigned cand = veh->m_autoPilot.m_aPathFindNodesInfo[i].Raw();
        if (i < veh->m_autoPilot.m_nPathFindNodesCount && (short)cand != -1) {
            nodes[i + 1] = cand;
            unsigned short outL = 0xffff;
            gPaths.FindLinkBetweenNodes(&outL, nodes[i], cand);
            links[i + 2] = outL;
            unsigned a0 = nodes[i], a1 = cand;
            if ((unsigned short)a0 < (unsigned short)a1 ||
                ((unsigned short)a0 == (unsigned short)a1 && (unsigned short)(a0 >> 16) < (unsigned short)(a1 >> 16)))
                dirs[i + 2] = -1;
            else
                dirs[i + 2] = 1;
        } else {
            nodes[i + 1] = 0xffff;
            links[i + 2] = 0xffff;
        }
    }
    float speedFactor = 1.0f;
    float desiredAngle = 0.0f;
    float turnAngle = 0.0f, turnDist = 0.0f;
    float corner[3] = {0.0f, 0.0f, 0.0f};
    short turnLink = -1;
    for (int i = 0; i < 4; ++i) {
        if (DealWithBend_Racing(veh, links[i], links[i + 1], links[i + 2], links[i + 3],
                         dirs[i], dirs[i + 1], dirs[i + 2], dirs[i + 3],
                         fwdSpd, &desiredAngle, &speedFactor, &turnAngle, &turnDist, corner)) {
            turnLink = (short)links[i];
            break;
        }
    }
    float curAngle = GetATanOfXY(fx, fy);
    float px, py;
    if (turnLink == -1) {
        desiredAngle = curAngle;
        for (int i = 5; i >= 2; --i) {
            if (links[i] != 0xffff) {
                CCarPathLink* li = gPaths.m_pNaviNodes[links[i] >> 10] + (links[i] & 0x3ff);
                ClipTargetOrientationToLink(veh, links[i], dirs[i], &desiredAngle, li->x * scale, li->y * scale);
            }
        }
        unsigned short lb2 = veh->m_autoPilot.m_nNextPathNodeInfo;
        CCarPathLink* plb = gPaths.m_pNaviNodes[lb2 >> 10] + (lb2 & 0x3ff);
        ClipTargetOrientationToLink(veh, lb2, veh->m_autoPilot.field_26, &desiredAngle, plb->x * scale, plb->y * scale);
        float t = FindPercDependingOnDistToLink(veh, veh->m_autoPilot.m_nCurrentPathNodeInfo);
        unsigned short la2 = veh->m_autoPilot.m_nCurrentPathNodeInfo;
        CCarPathLink* pla = gPaths.m_pNaviNodes[la2 >> 10] + (la2 & 0x3ff);
        px = plb->x * scale * (1.0f - t) + pla->x * scale * t;
        py = plb->y * scale * (1.0f - t) + pla->y * scale * t;
    } else {
        if ((short)veh->m_autoPilot.m_nCurrentPathNodeInfo != turnLink) {
            unsigned short lb2 = veh->m_autoPilot.m_nNextPathNodeInfo;
            CCarPathLink* plb = gPaths.m_pNaviNodes[lb2 >> 10] + (lb2 & 0x3ff);
            ClipTargetOrientationToLink(veh, lb2, veh->m_autoPilot.field_26, &desiredAngle, plb->x * scale, plb->y * scale);
        }
        float t = (float)((FindPercDependingOnDistToLink(veh, veh->m_autoPilot.m_nCurrentPathNodeInfo) + 2.0) / 3.0);
        unsigned short la2 = veh->m_autoPilot.m_nCurrentPathNodeInfo;
        unsigned short lb2 = veh->m_autoPilot.m_nNextPathNodeInfo;
        CCarPathLink* pla = gPaths.m_pNaviNodes[la2 >> 10] + (la2 & 0x3ff);
        CCarPathLink* plb = gPaths.m_pNaviNodes[lb2 >> 10] + (lb2 & 0x3ff);
        px = plb->x * scale * (1.0f - t) + pla->x * scale * t;
        py = plb->y * scale * (1.0f - t) + pla->y * scale * t;
    }
    ClipTargetOrientationToLink(veh, veh->m_autoPilot.m_nCurrentPathNodeInfo, veh->m_autoPilot.field_25, &desiredAngle, px, py);
    desiredAngle = AvoidSteeringObstacles((CPlaceable*)veh, 0, desiredAngle, curAngle, 2.0f);
    float st = WrapAnglePi(desiredAngle - curAngle);
    float vmag = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                             veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y +
                             veh->m_vecMoveSpeed.z * veh->m_vecMoveSpeed.z);
    float maxSt = 0.2f;
    if (vmag <= 0.7f)
        maxSt = (float)0.8999999761581421 - vmag;
    if (maxSt > (float)0.699999988079071)
        maxSt = 0.7f;
    if (st < -maxSt) {
        clamped = 1;
        st = -maxSt;
    }
    if (st > maxSt) {
        clamped = 1;
        st = maxSt;
    }
    float stopFactor = 1.0f;
    if (ShouldCarStopForBridge((CVehicle*)veh)) {
        CarHasReasonToStop((CVehicle*)veh);
        stopFactor = 0.0f;
    }
    if (stopFactor < speedFactor) speedFactor = stopFactor;
    float targetSpd = (float)veh->m_autoPilot.m_nCruiseSpeed * speedFactor;
    float diff = targetSpd - fwdSpd;
    *brake = 0.0f;
    if (targetSpd < (float)0.05000000074505806 && diff < (float)0.029999999329447746) {
        *brake = 1.0f;
        *gas = 0.0f;
        *steer = st;
        *handbrake = 0;
        return;
    }
    if (diff > 0.0f) {
        if (clamped && fwdSpd > (float)7.0) {
            *gas = 0.0f;
            *steer = st;
            *handbrake = 0;
            return;
        }
        if (fwdSpd >= 2.0f) {
            float g = diff * (float)0.125;
            *gas = g > 1.0f ? 1.0f : g;
        } else {
            float g = diff * (float)0.25;
            *gas = g > 1.0f ? 1.0f : g;
        }
        if (veh->m_nVehicleSubType == 10 && diff > 3.0f && veh->m_fControlPedaling <= 0.0f) {
            veh->m_fControlPedaling = 15.0f;
        }
        *steer = st;
        *handbrake = 0;
        return;
    }
    *gas = 0.0f;
    float br;
    if (veh->m_nVehicleSubType == 10) {
        br = -diff / (float)15.0;
        if (br > 1.0f) br = 1.0f;
    } else {
        br = -diff / (float)20.0;
        if (br > (float)0.5) br = (float)0.5;
    }
    *brake = br;
    *steer = st;
    *handbrake = 0;
}

// a vehicle on rails along its autopilot route: stops for temp actions 1 / 0x18 (until +0x3bc) and 12,
// else moves on at the node time, places itself on the curve between the two car path links (lane
// offsets, a per-vehicle wobble in the directions) and takes its speed
// 0x438c50
void MoveSimpleBike(CVehicle* v_) {
    CVehicle* v = v_; // a copy: the parameter itself scores lower
    CheckRouteNodesLoaded(v);
    if ((char)v->m_autoPilot.m_nMovementFlags & 1)
        return;
    char ta = v->m_autoPilot.m_nTempAction;
    switch (ta) {
        case 1:
        case 0x18: {
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            v->m_vecMoveSpeed = zero;
            (&v->m_autoPilot)->ModifySpeed(0.0f);
            if (v->m_autoPilot.m_nTempActionTime < gTimeMs) {
                v->m_autoPilot.m_nTempAction = 0;
                v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
                v->m_autoPilot.m_nTimeSwitchedToRealPhysics = gTimeMs;
            }
            return;
        }
        case 12: {
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            v->m_vecMoveSpeed = zero;
            (&v->m_autoPilot)->ModifySpeed(0.0f);
            return;
        }
    }
    SlowCarOnRailsDownForTrafficAndLights(v);
    int end = (int)v->m_autoPilot.field_c;
    end += v->m_autoPilot.field_10;
    if ((__int64)gTimeMs >= (__int64)end)
        PickNextNodeAccordingStrategy(v);
    if ((v->m_typeStatus & 0xf8) == 0x18)
        return;
    float t = (float)(gTimeMs - v->m_autoPilot.field_c) / (float)v->m_autoPilot.field_10;
    CCarPathLink* la = CarPathLinkByAddress(v->m_autoPilot.m_nCurrentPathNodeInfo);
    CCarPathLink* lb = CarPathLinkByAddress(v->m_autoPilot.m_nNextPathNodeInfo);
    float k = (float)0.009999999776482582;
    float dxA = (char)la->dirX * k * v->m_autoPilot.field_25, dyA = (char)la->dirY * k * v->m_autoPilot.field_25;
    float dxB = (char)lb->dirX * k * v->m_autoPilot.field_26, dyB = v->m_autoPilot.field_26 * (char)lb->dirY * k;
    float offA = (float)((v->m_autoPilot.m_nCurrentLane + la->OneWayLaneOffset()) * 5.400000095367432);
    float offB = (float)((v->m_autoPilot.m_nNextLane + lb->OneWayLaneOffset()) * 5.400000095367432);
    if (v->m_nVehicleSubType == 10) {
        offA += 1.4580001f;
        offB += 1.4580001f;
    }
    unsigned seed = v->m_randomSeed;
    float w = (float)0.008999999612569809;
    unsigned short a4 = v->m_autoPilot.m_nCurrentPathNodeInfo, a6 = v->m_autoPilot.m_nNextPathNodeInfo;
    CVector da, db;
    da.x = (int)((seed + a4 & 7) - 3) * w + dxA;
    da.y = (int)(((a4 + seed) >> 3 & 7) - 3) * w + dyA;
    da.z = 0.0f;
    db.x = (int)((a6 + seed & 7) - 3) * w + dxB;
    db.y = w * (int)(((a6 + seed) >> 3 & 7) - 3) + dyB;
    db.z = 0.0f;
    da.Normalise();
    db.Normalise();
    CVector pb, pa;
    pb.x = offB * dyB + lb->x * 0.125f;
    pb.y = lb->y * 0.125f - dxB * offB;
    pb.z = 0.0f;
    pa.x = offA * dyA + la->x * 0.125f;
    pa.y = la->y * 0.125f - dxA * offA;
    pa.z = 0.0f;
    CVector pos, speed;
    PathPositionAndSpeed(&pa, &pb, &da, &db, t, v->m_autoPilot.field_10, &pos, &speed);
    pos.z = 15.0f;
    DragCarToPoint(v, &pos);
    float s = (float)0.01666666753590107;
    speed.x *= s;
    speed.y *= s;
    speed.z *= s;
    if ((short)v->m_autoPilot.m_nCurrentPathNodeInfo == (short)v->m_autoPilot.m_nNextPathNodeInfo)
        return;
    v->m_vecMoveSpeed = speed;
}

