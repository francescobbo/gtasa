// Boundary: unproven: objmap low confidence (0x427520-0x439140 object); traffic corner / front-edge crossing and obstacle left/right tests (theme name).

#include "Common.h"
#include "WeaponProjectiles.h"
#include "ZoneInfo.h"
#include "NodeAddress.h"
#include "Maths.h"
#include "Automobile.h"
#include "tasks/TaskComplexClasses.h"
#include "SteeringFootprint.h"
#include "ModelIndices.h"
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
static SteeringFootprint BuildSteeringFootprint(CEntity* entity, float dx, float dy, bool obstacle);
static float* EntityPos_427520(CPlaceable* e);
static CVector* Pos_42f(CPlaceable* e);
static const float* SteeringBounds_428(CEntity* entity);
static float WrapSteeringAngle_434(float angle);
static CVector TrafficForward2D(const CMatrix* matrix);
static void WidenObstacleAngles_428(float heading, float halfArc, float* left, float* right);
static CMatrix* ObstacleMatrix_428(CPlaceable* obstacle);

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
static float* EntityPos_427520(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}
static CVector* Pos_42f(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}
static const float* SteeringBounds_428(CEntity* entity) {
    return &gModelInfos[entity->m_modelIndex]->m_pColModel->m_vecMin.x; // the six floats of m_vecMin, m_vecMax
}
static __forceinline void SweepTrafficSlab(float position, float velocity, float low, float high,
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
static float WrapSteeringAngle_434(float angle) {
    const double halfTurn = PI;
    const double fullTurn = TWO_PI;
    while (angle < -halfTurn)
        angle = (float)(angle + fullTurn);
    while (angle > halfTurn)
        angle = (float)(angle - fullTurn);
    return angle;
}

bool TestForThisAngle(float heading, const CVector* originX, const CVector* axisX,
                                        const CVector* originY, const CVector* axisY, const CVector* obstacleOriginX, const CVector* obstacleAxisX,
                                        const CVector* obstacleOriginY, const CVector* obstacleAxisY, float vx, float vy, float speed,
                                        bool obstacleWider);

// 0x427520
float TestCollisionBetween2MovingRects(CEntity* moving, CEntity* target, float dx, float dy,
                                const CVector* targetForward, const CVector* movingForward) {
    const CVector& a = *Pos_42f(moving);
    const CVector& b = *Pos_42f(target);
    const float* bounds = SteeringBounds_428(target);
    const float* movingBounds = SteeringBounds_428(moving);
    const float vx = dx * targetForward->y - dy * targetForward->x;
    const float vy = dx * targetForward->x + dy * targetForward->y;
    float earliest = 1.0f;
    const float relX = a.x - b.x;
    const float relY = a.y - b.y;
    for (int corner = 0; corner < 2; ++corner) {
        float width = corner == 0 ? movingBounds[3] : -movingBounds[3];
        float x = movingForward->x * movingBounds[4] + relX + movingForward->y * width;
        float y = relY + movingForward->y * movingBounds[4] - movingForward->x * width;
        float entryX, exitX, entryY, exitY;
        SweepTrafficSlab(targetForward->y * x - targetForward->x * y, vx, -bounds[3], bounds[3],
                         entryX, exitX);
        SweepTrafficSlab(targetForward->x * x + targetForward->y * y, vy, bounds[1], bounds[4],
                         entryY, exitY);
        float entry = entryY < entryX ? entryX : entryY;
        if (entry < exitX && entry < exitY && entry <= earliest)
            earliest = entry;
    }
    return earliest;
}

// 0x4278e0
float TestCollisionBetween2MovingRects_OnlyFrontBumper(CEntity* moving, CEntity* target, float dx, float dy,
                                      const CVector* targetForward, const CVector* movingForward) {
    const CVector& a = *Pos_42f(moving);
    const CVector& b = *Pos_42f(target);
    const float* bounds = SteeringBounds_428(target);
    const float* movingBounds = SteeringBounds_428(moving);
    const float edgeX = b.x + bounds[4] * targetForward->x;
    const float edgeY = b.y + bounds[4] * targetForward->y;
    const float edgeWidthX = bounds[3] * targetForward->y;
    const float edgeWidthY = bounds[3] * targetForward->x;
    const float rightX = edgeX + edgeWidthX;
    const float rightY = edgeY - edgeWidthY;
    const float leftX = edgeX - edgeWidthX;
    const float leftY = edgeY + edgeWidthY;
    float earliest = 1.0f;
    for (int corner = 0; corner < 4; ++corner) {
        // corner order and expression grouping as in the original's switch (case 0..3)
        float x, y;
        float fz = -movingBounds[1];
        switch (corner) {
            case 0:
                x = movingForward->y * movingBounds[3] + a.x + movingForward->x * movingBounds[4];
                y = movingForward->y * movingBounds[4] + a.y - movingForward->x * movingBounds[3];
                break;
            case 1:
                x = a.x + movingForward->x * movingBounds[4] - movingForward->y * movingBounds[3];
                y = movingForward->x * movingBounds[3] + movingForward->y * movingBounds[4] + a.y;
                break;
            case 2:
                x = movingForward->y * movingBounds[3] + (a.x - movingForward->x * fz);
                y = (a.y - movingForward->y * fz) - movingForward->x * movingBounds[3];
                break;
            default:
                x = (a.x - movingForward->x * fz) - movingForward->y * movingBounds[3];
                y = movingForward->x * movingBounds[3] + (a.y - movingForward->y * fz);
                break;
        }
        float before = (x - rightX) * targetForward->x + (y - rightY) * targetForward->y;
        float after = (x + dx - rightX) * targetForward->x + (y + dy - rightY) * targetForward->y;
        if (before > 0.0f && after < 0.0f) {
            float left = (leftX - x) * dy - dx * (leftY - y);
            float right = (rightX - x) * dy - dx * (rightY - y);
            if (left * right < 0.0f) {
                float time = before / (before - after);
                if (time <= earliest)
                    earliest = time;
            }
        }
    }
    return earliest;
}

static CVector TrafficForward2D(const CMatrix* matrix) {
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

// 0x427bc0
void SlowCarDownForObject(CEntity* obj, CEntity* veh, float* speed, float cruise) {
    CMatrix* m = veh->m_matrix;
    float* vp = m ? &m->pos.x : &veh->m_placement.x;
    float* op = EntityPos_427520(obj);
    float dx = op[0] - vp[0];
    float dy = op[1] - vp[1];
    float dz = op[2] - vp[2];
    float fwd = dy * m->up.y + dx * m->up.x + dz * m->up.z;
    if (fwd <= 0.0f || 2e+01f <= fwd)
        return;
    float side = fabs(dy * m->right.y + dx * m->right.x + dz * m->right.z);
    float vehW = gModelInfos[veh->m_modelIndex]->m_pColModel->m_vecMax.x;
    float objR = gModelInfos[obj->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    if (vehW + objR <= side)
        return;
    if (fwd < (float)7.0) {
        *speed = 0.0f;
        return;
    }
    float s = (1.0f - (fwd - (float)7.0) / (float)13.0) * cruise;
    if (s < *speed)
        *speed = s;
}

// 0x427d40
void WeaveForOtherCar(CEntity* obstacle, CVehicle* vehicle, float* left, float* right) {
    if ((char)vehicle->m_autoPilot.m_nCarMission == 3 && obstacle == FindPlayerVehicle(-1, false))
        return;
    char mission = (char)vehicle->m_autoPilot.m_nCarMission;
    CEntity* target = vehicle->m_autoPilot.m_TargetEntity;
    unsigned type = (char)obstacle->m_typeStatus & 7;
    if ((mission == 0x10 && obstacle == target) || (mission == 0x35 && (obstacle == target || (type == 2 && (((CVehicle*)obstacle)->m_vehicleFlagBytes[3] & 8)))) || (mission == 0x37 && type == 3 && (((CPed*)obstacle)->m_nPedFlags & 0x100) && ((CPed*)obstacle)->m_pVehicle == target))
        return;
    unsigned otherMission = ((CVehicle*)obstacle)->m_autoPilot.m_nCarMission;
    if (0x1b <= otherMission && otherMission <= 0x20 && ((CVehicle*)obstacle)->m_autoPilot.m_TargetEntity == vehicle)
        return;
    float dx = Pos_42f(obstacle)->x - Pos_42f(vehicle)->x;
    float dy = Pos_42f(obstacle)->y - Pos_42f(vehicle)->y;
    CMatrix* matrix = (CMatrix*)vehicle->m_matrix;
    if (!(0.0 <= dx * matrix->up.x + dy * matrix->up.y))
        return;
    SteeringFootprint own = BuildSteeringFootprint((CEntity*)vehicle, dx, dy, false);
    SteeringFootprint other = BuildSteeringFootprint(obstacle, dx, dy, true);
    bool obstacleWider = SteeringBounds_428((CEntity*)vehicle)[3] < SteeringBounds_428(obstacle)[3];
    float vx = vehicle->m_vecMoveSpeed.x;
    float vy = vehicle->m_vecMoveSpeed.y;
    float speed = sqrtf(vx * vx + vy * vy);
    vx = ((CPhysical*)obstacle)->m_vecMoveSpeed.x;
    vy = ((CPhysical*)obstacle)->m_vecMoveSpeed.y;
    const double fullTurn = TWO_PI;
    const double step = (PI * 6.0f / 180.0f);
    for (int i = 0; i < 8; ++i) {
        if (!TestForThisAngle(*left, &own.horizontalOrigin, &own.horizontalAxis,
                                                &own.verticalOrigin, &own.verticalAxis, &other.horizontalOrigin, &other.horizontalAxis,
                                                &other.verticalOrigin, &other.verticalAxis, vx, vy, speed, obstacleWider))
            break;
        *left = (float)(*left - step);
        if (*left < 0.0f)
            *left = (float)(*left + fullTurn);
    }
    for (int i = 0; i < 8; ++i) {
        if (!TestForThisAngle(*right, &own.horizontalOrigin, &own.horizontalAxis,
                                                &own.verticalOrigin, &own.verticalAxis, &other.horizontalOrigin, &other.horizontalAxis,
                                                &other.verticalOrigin, &other.verticalAxis, vx, vy, speed, obstacleWider))
            break;
        *right = (float)(*right + step);
        if (fullTurn < *right)
            *right = (float)(*right - fullTurn);
    }
}

static void WidenObstacleAngles_428(float heading, float halfArc, float* left, float* right) {
    const double halfTurn = PI;
    const double fullTurn = TWO_PI;
    if (fabsf(WrapSteeringAngle_434(heading - *left)) < halfArc) {
        *left = heading - halfArc;
        while (*left < -halfTurn)
            *left = (float)(*left + fullTurn);
    }
    if (fabsf(WrapSteeringAngle_434(heading - *right)) < halfArc) {
        *right = heading + halfArc;
        while (*right > halfTurn)
            *right = (float)(*right - fullTurn);
    }
}

// 0x428310
void WeaveForPed(CEntity* obstacle, CVehicle* vehicle, float* left, float* right) {
    if (((char)vehicle->m_autoPilot.m_nCarMission == 3 && obstacle == FindPlayerPed(-1)) || ((char)vehicle->m_autoPilot.m_nCarMission == 0x37 && obstacle == vehicle->m_autoPilot.m_TargetEntity))
        return;
    const CVector* origin = Pos_42f(vehicle);
    const CVector* position = Pos_42f(obstacle);
    float dx = position->x - origin->x;
    float dy = position->y - origin->y;
    float heading = GetATanOfXY(dx, dy);
    float distance = sqrtf(dx * dx + dy * dy);
    if (distance >= 1.0f) {
        float width = (float)(SteeringBounds_428((CEntity*)vehicle)[3] * 2.4000000953674316 + 0.800000011920929);
        WidenObstacleAngles_428(heading, (float)(width / distance * 0.5), left, right);
    }
}


// the obstacle's matrix, allocated on first use (the original re-reads it at every access)
static CMatrix* ObstacleMatrix_428(CPlaceable* obstacle) {
    CMatrixLink*& matrix = obstacle->m_matrix;
    if (!matrix) {
        obstacle->AllocateMatrix();
        (&obstacle->m_placement)->UpdateMatrix(matrix);
    }
    return matrix;
}

// 0x428560
void WeaveForObject(CEntity* obstacle, CVehicle* vehicle, float* left, float* right) {
    int model = obstacle->m_modelIndex;
    float rightOffset;
    float forwardOffset;
    if (model == MI_TRAFFICLIGHTS) {
        rightOffset = 2.957f;
        forwardOffset = 0.147f;
    } else if (model == MI_SINGLESTREETLIGHTS1) {
        rightOffset = 0.744f;
        forwardOffset = 0.0f;
    } else if (model == MI_SINGLESTREETLIGHTS2) {
        rightOffset = 0.043f;
        forwardOffset = 0.0f;
    } else if (model == MI_SINGLESTREETLIGHTS3) {
        rightOffset = 1.143f;
        forwardOffset = 0.145f;
    } else if (model == g_93fdac) {
        rightOffset = 0.0f;
        forwardOffset = -0.048f;
    } else {
        if (!((CAtomicModelInfo*)gModelInfos[model])->Func_4224b0())
            return;
        rightOffset = 0.0f;
        forwardOffset = 0.0f;
    }
    CVector position = *Pos_42f(obstacle);
    position.x += ObstacleMatrix_428((CPlaceable*)obstacle)->right.x * rightOffset + ObstacleMatrix_428((CPlaceable*)obstacle)->up.x * forwardOffset;
    position.y += ObstacleMatrix_428((CPlaceable*)obstacle)->right.y * rightOffset + ObstacleMatrix_428((CPlaceable*)obstacle)->up.y * forwardOffset;
    const CVector* origin = Pos_42f(vehicle);
    float dx = position.x - origin->x;
    float dy = position.y - origin->y;
    float heading = GetATanOfXY(dx, dy);
    float width = (float)(SteeringBounds_428((CEntity*)vehicle)[3] * 2.4000000953674316 + 0.30000001192092896);
    float distance = sqrtf(dx * dx + dy * dy);
    WidenObstacleAngles_428(heading, (float)(width / distance * 0.5), left, right);
}
