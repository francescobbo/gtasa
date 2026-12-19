// Boundary: unproven: objmap low confidence (0x427520-0x439140 object); heli AI (CHeli drafts, class run 0x42b4a0-0x42d290 by address).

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
#include "CollisionTests.h"
// prototypes of the file-local helpers below
static float* EntityPosPtr(CPlaceable* e);
static CVector* EntityPosVec(CPlaceable* e);
static float WrapAngleToPi(float a);

// 0x42b4a0
void GetAIPlaneToDoDogFight(CHeli* veh) {
    CPhysical* target = (CPhysical*)veh->m_autoPilot.m_TargetEntity;
    double lead = 50.0;
    float ax = target->m_vecMoveSpeed.x * lead;
    float ay = target->m_vecMoveSpeed.y * lead;
    float az = target->m_vecMoveSpeed.z * lead;
    float* tp = EntityPosPtr(target);
    float tx = tp[0] + ax;
    float ty = tp[1] + ay;
    float tz = tp[2] + az;
    float* vp = EntityPosPtr(veh);
    if (veh->m_autoPilot.m_bPlaneDogfightSomething == 1) {
        veh->field_9b4 = GetATanOfXY(veh->m_autoPilot.m_vecDestinationCoors.x - vp[0], veh->m_autoPilot.m_vecDestinationCoors.y - vp[1]);
        veh->m_fMaxAltitude = veh->m_autoPilot.m_vecDestinationCoors.z;
        float dx = veh->m_autoPilot.m_vecDestinationCoors.x - vp[0];
        float dy = veh->m_autoPilot.m_vecDestinationCoors.y - vp[1];
        if (sqrt(dx * dx + dy * dy) < (float)50.0)
            veh->m_autoPilot.m_bPlaneDogfightSomething = 0;
    } else {
        veh->field_9b4 = GetATanOfXY(tx - vp[0], ty - vp[1]);
        veh->m_fMaxAltitude = tz;
        if ((rand() & 0x3ff) == 500) {
            veh->m_autoPilot.m_bPlaneDogfightSomething = 1;
            veh->m_autoPilot.m_vecDestinationCoors.x = ((float)rand() / (float)32767.0) * (float)600.0 - (float)300.0 + tx;
            veh->m_autoPilot.m_vecDestinationCoors.y = ((float)rand() / (float)32767.0) * (float)600.0 - (float)300.0 + ty;
            veh->m_autoPilot.m_vecDestinationCoors.z = tz + (float)50.0;
        }
    }
    FlyAIPlaneInCertainDirection((CVehicle*)veh);
    TestWhetherToFirePlaneGuns(veh, target);
    PossiblyFireHSMissile(veh, target);
}

// 0x42b6c0
// name: Android CCarCtrl::FlyAIHeliInCertainDirection(heli, orientation, distance, slowDownAtTarget)
void FlyAIHeliInCertainDirection(CHeli* heli, float targetAngle, float dist, char slowDownAtTarget) {
    CHeli* veh = heli;
    bool slowNear = false;
    if (veh->m_autoPilot.m_nCarMission == 0x29 && dist < (float)veh->m_autoPilot.m_ucHeliTargetDist2) {
        float spd = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                                veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y);
        if (spd < 0.01f) {
            slowNear = true;
            targetAngle += (float)1.5707963705062866;
        }
    }
    unsigned id = veh->m_randomSeed;
    if ((gTimeMs + id) % 500 < (gPrevTimeInMs + id) % 500) {
        veh->field_9ac = veh->m_fMaxAltitude;
        float lead = (float)50.0;
        CVector* vp = EntityPosVec(veh);
        CVector p0 = CVector(
            vp->x + veh->m_vecMoveSpeed.x * lead,
            vp->y + veh->m_vecMoveSpeed.y * lead,
            vp->z + veh->m_vecMoveSpeed.z * lead);
        float sx = cos(targetAngle) /* _CIcos */;
        float sy = sin(targetAngle);
        CVector dir = CVector(sx, sy, -1.0f);
        dir.Normalise();
        float probe = (float)60.0;
        CVector p1 = CVector(p0.x + dir.x * probe, p0.y + dir.y * probe, p0.z + dir.z * probe);
        CColPoint hitPos;
        CEntity* hitEnt = 0;
        if (ProcessLineOfSight(&p0, &p1, &hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
            float clearance = veh->m_fMinAltitude;
            if (slowNear) clearance *= (float)0.5;
            float newZ = clearance + hitPos.point.z;
            if (newZ > veh->field_9ac)
                veh->field_9ac = newZ;
        }
        float spd = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                                veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y);
        float lookAhead = spd * (float)100.0 + (float)((veh->m_vehicleLowerFlagBytes[0] & 0x80) ? 5.0 : 30.0);
        veh->field_9b8 = 1;
        p1.x = p0.x + sx * lookAhead;
        p1.y = p0.y + sy * lookAhead;
        p1.z = p0.z + (float)0.0 * lookAhead;
        if (!ProcessLineOfSight(&p0, &p1, &hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
            veh->field_9b8 = 0;
            veh->field_994 = 0.0f;
        } else {
            CMatrix* m = veh->m_matrix;
            CVector right = CVector(m->right.x, m->right.y, 0.0f);
            right.Normalise();
            float sideDist = (float)10.0;
            float leftClear = 1000.0f, rightClear = 1000.0f;
            vp = EntityPosVec(veh);
            CVector sp = CVector(vp->x + right.x * sideDist, vp->y + right.y * sideDist, vp->z + right.z * sideDist);
            CVector ep = CVector(sp.x + sx * lookAhead, sp.y + sy * lookAhead, sp.z);
            if (ProcessLineOfSight(vp, &sp, &hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
                rightClear = 0.0f;
            } else if (ProcessLineOfSight(&sp, &ep, &hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
                float dx = hitPos.point.x - sp.x, dy = hitPos.point.y - sp.y, dz = hitPos.point.z - sp.z;
                rightClear = sqrt(dx * dx + dy * dy + dz * dz);
            }
            sp.x = vp->x - right.x * sideDist;
            sp.y = vp->y - right.y * sideDist;
            sp.z = vp->z - right.z * sideDist;
            ep.x = sp.x + sx * lookAhead;
            ep.y = sp.y + sy * lookAhead;
            ep.z = sp.z;
            if (ProcessLineOfSight(vp, &sp, &hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
                leftClear = 0.0f;
            } else if (ProcessLineOfSight(&sp, &ep, &hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
                float dx = hitPos.point.x - sp.x, dy = hitPos.point.y - sp.y, dz = hitPos.point.z - sp.z;
                leftClear = sqrt(dx * dx + dy * dy + dz * dz);
            }
            veh->field_994 = (leftClear <= rightClear) ? -0.5f : 0.5f;
        }
    }
    if (veh->m_autoPilot.m_nCarMission == 0x30) {
        veh->field_9b8 = 0;
        veh->field_994 = 0.0f;
    }
    CMatrix* m = veh->m_matrix;
    float curAngle = GetATanOfXY(m->up.x, m->up.y);
    float* vp = EntityPosPtr(veh);
    float zDiff = veh->field_9ac - (veh->m_vecMoveSpeed.z * (float)100.0 + vp[2]);
    float zScale = (float)(zDiff > 0.0f ? 10.0 : 5.0);
    float thrust = zDiff / zScale + (float)0.0;
    thrust += ((float)(rand() & 0xf) - (float)7.0) * (float)0.0020000000949949026;
    float climbExcess = thrust - (float)0.5;
    if (thrust > 1.0f) thrust = 1.0f;
    if (thrust < (float)-0.30000001192092896) thrust = -0.3f;
    veh->m_fAccelerationBreakStatus = thrust;
    float yaw = WrapAngleToPi(targetAngle - curAngle) * (float)-2.0;
    if (yaw > 1.0f) yaw = 1.0f;
    if (yaw < (float)-1.0) yaw = -1.0f;
    veh->field_98c = yaw;
    if (dist > (float)60.0 || !slowDownAtTarget) {
        veh->field_990 = -0.8f;
    } else {
        float px = vp[0] + veh->m_vecMoveSpeed.x * (float)50.0 - veh->m_autoPilot.m_vecDestinationCoors.x;
        float py = vp[1] + veh->m_vecMoveSpeed.y * (float)50.0 - veh->m_autoPilot.m_vecDestinationCoors.y;
        float d = sqrt(px * px + py * py) - (float)veh->m_autoPilot.m_ucHeliTargetDist2;
        if (d >= 0.0f) {
            veh->field_990 = (float)((d * -0.800000011920929) / (30.0 - (float)veh->m_autoPilot.m_ucHeliTargetDist2));
        }
    }
    if (veh->field_990 < 0.0f) {
        float ad = fabs(WrapAngleToPi(curAngle - targetAngle));
        float k = 1.0f - ad / (float)0.4712389409542084;
        if (k < 0.0f) k = 0.0f;
        veh->field_990 *= k;
        if (ad > (float)1.5707963705062866) {
            float fwdSpd = veh->m_vecMoveSpeed.x * m->up.x + veh->m_vecMoveSpeed.y * m->up.y + veh->m_vecMoveSpeed.z * m->up.z;
            if (fwdSpd > 0.0f)
                veh->field_990 = 0.3f;
        }
    }
    if (climbExcess > 0.0f) {
        float c = climbExcess > 1.0f ? 1.0f : climbExcess;
        veh->field_990 *= (1.0f - c);
    }
    if (veh->field_990 < 0.0f) {
        float fwdSpd = veh->m_vecMoveSpeed.x * m->up.x + veh->m_vecMoveSpeed.y * m->up.y + veh->m_vecMoveSpeed.z * m->up.z;
        float f = ((float)veh->m_autoPilot.m_nCruiseSpeed - fwdSpd * (float)60.0) / (float)10.0;
        if (f < 0.0f) f = 0.0f;
        else if (f > 1.0f) f = 1.0f;
        if (-f > veh->field_990)
            veh->field_990 = -f;
        if (veh->m_autoPilot.m_ucHeliSpeedMult != 0 && veh->field_990 < (float)-0.20000000298023224 && (char)veh->field_9b8 == 0) {
            float boost = (float)veh->m_autoPilot.m_ucHeliSpeedMult * (float)0.0010000000474974513 * gTimeStep;
            veh->m_vecMoveSpeed.x += boost * m->up.x;
            veh->m_vecMoveSpeed.y += boost * m->up.y;
            veh->m_vecMoveSpeed.z += boost * m->up.z; // the original adds all three (0x42c20a..0x42c219)
        }
    }
    if ((char)veh->field_9b8 != 0) {
        CVector f = CVector(m->up.x, m->up.y, 0.0f);
        f.Normalise();
        float dot = veh->m_vecMoveSpeed.x * f.x + veh->m_vecMoveSpeed.y * f.y + veh->m_vecMoveSpeed.z * f.z;
        veh->field_990 = dot + dot;
    }
    float pitch = veh->field_990;
    if (pitch > 1.0f) pitch = 1.0f;
    if (pitch < (float)-1.0) pitch = -1.0f;
    veh->field_990 = pitch;
}

// 0x42c2f0
void SteerAIHeliTowardsTargetCoors(CHeli* veh) {
    float f = veh->m_fForcedOrientation;
    if (f >= 0.0f) {
        CVector pos = veh->m_autoPilot.m_vecDestinationCoors;
        FlyAIHeliToTarget_FixedOrientation(veh, f, pos, 1);
        return;
    }
    float* vp = EntityPosPtr(veh);
    float dx = veh->m_autoPilot.m_vecDestinationCoors.x - vp[0];
    float dy = veh->m_autoPilot.m_vecDestinationCoors.y - vp[1];
    FlyAIHeliInCertainDirection(veh,GetATanOfXY(dx, dy), sqrt(dx * dx + dy * dy), 1);
}

// the vehicle's car path links from its old (+0x390) / new (+0x394) nodes: +0x3a6 the link between them,
// +0x3a4 the link onwards from the old node (the one passing nearest the vehicle, unless it is a dead
// end), +0x3b5 / +0x3b6 the directions; srand with +0x45e first when set
// 0x42c410
void GetAIHeliToFlyInDirection(CHeli* heli) { FlyAIHeliInCertainDirection(heli, heli->field_9b4, 1000.0f, 0); }

// 0x42c440
void SteerAIHeliToFollowEntity(CHeli* veh) {
    CEntity* target = veh->m_autoPilot.m_TargetEntity;
    float* tp = EntityPosPtr(target);
    veh->m_autoPilot.m_vecDestinationCoors = *(CVector*)tp;
    if (veh->m_autoPilot.field_4a != 0) {
        if (!target->m_matrix) {
            ((CPlaceable*)target)->AllocateMatrix();
            ((CPlaceable*)target)->m_placement.UpdateMatrix(((CPlaceable*)target)->m_matrix);
        }
        CMatrix* tm = target->m_matrix;
        float off = (float)veh->m_autoPilot.field_4a;
        veh->m_autoPilot.m_vecDestinationCoors.x += off * tm->up.x;
        veh->m_autoPilot.m_vecDestinationCoors.y += off * tm->up.y;
        veh->m_autoPilot.m_vecDestinationCoors.z += off * (float)0.0;
    }
    float* vp = EntityPosPtr(veh);
    float dx = veh->m_autoPilot.m_vecDestinationCoors.x - vp[0];
    float dy = veh->m_autoPilot.m_vecDestinationCoors.y - vp[1];
    float angle = GetATanOfXY(dx, dy);
    float dist = sqrt(dx * dx + dy * dy);
    target = veh->m_autoPilot.m_TargetEntity;
    tp = EntityPosPtr(target);
    float z = tp[2] > 6.0f ? tp[2] : 6.0f;
    veh->m_fMaxAltitude = z;
    if (dist > (float)50.0) {
        if (z <= (float)25.0) z = 25.0f;
        veh->m_fMaxAltitude = z;
    }
    if (veh->m_fForcedOrientation > 0.0f) {
        CVector tpos = CVector(tp[0], tp[1], tp[2]);
        FlyAIHeliToTarget_FixedOrientation(veh, veh->m_fForcedOrientation, tpos, 1);
    } else {
        FlyAIHeliInCertainDirection(veh,angle, dist, 1);
    }
    if (veh->m_autoPilot.m_nCarCtrlFlags & 0x20) {
        target = veh->m_autoPilot.m_TargetEntity;
        tp = EntityPosPtr(target);
        float d2 = (tp[0] - vp[0]) * (tp[0] - vp[0]) + (tp[1] - vp[1]) * (tp[1] - vp[1]);
        if (sqrt(d2) < (float)25.0) {
            unsigned char type = (char)target->m_typeStatus & 7;
            if (type == 2) {
                unsigned char status = (unsigned char)(char)target->m_typeStatus >> 3;
                if (status == 2 || status == 3) {
                    ((CVehicle*)target)->m_autoPilot.m_nCruiseSpeed = 100;
                    ((CVehicle*)target)->m_autoPilot.m_nCarDrivingStyle = 2; // 0x102 as one short: +0x29 = 2, +0x2a = 1
                    ((CVehicle*)target)->m_autoPilot.m_nCarMission = 1;
                    target->m_typeStatus = ((char)target->m_typeStatus & 7) | 0x18;
                }
            } else if (type == 3) {
                CTask* task = ((CPed*)target)->GetIntelligence()->GetTaskManager()->GetActiveTask();
                if (task && task->GetTaskType() == 0x390)
                    ((CTaskComplexWander*)task)->m_nMoveState = 7; // +0xc (task type 0x390 is CTaskComplexWander)
            }
            veh->m_autoPilot.m_nCarCtrlFlags &= 0xdf;
        }
    }
    if ((signed char)veh->m_autoPilot.m_nCarCtrlFlags < 0 && veh->m_nCreationTime + 50000u < gTimeMs) {
        veh->m_autoPilot.m_nCarCtrlFlags &= 0x7f;
        veh->m_autoPilot.m_nCarMission = 0x2a;
    }
    if (veh->m_autoPilot.m_nCarMission == 0x29 && veh->m_fHealth < 300.0f) {
        veh->m_autoPilot.m_nCarMission = 0x2a;
    }
}

// 0x42c820
void SteerAIHeliAsPoliceHeli(CHeli* veh) {
    float angle = GetATanOfXY(EntityPosPtr(veh->m_autoPilot.m_TargetEntity)[0] - EntityPosPtr(veh)[0],
                             EntityPosPtr(veh->m_autoPilot.m_TargetEntity)[1] - EntityPosPtr(veh)[1]);
    float dist = sqrt((EntityPosPtr(veh->m_autoPilot.m_TargetEntity)[1] - EntityPosPtr(veh)[1]) *
                                 (EntityPosPtr(veh->m_autoPilot.m_TargetEntity)[1] - EntityPosPtr(veh)[1]) +
                             (EntityPosPtr(veh->m_autoPilot.m_TargetEntity)[0] - EntityPosPtr(veh)[0]) *
                                 (EntityPosPtr(veh->m_autoPilot.m_TargetEntity)[0] - EntityPosPtr(veh)[0]));
    float* tp = EntityPosPtr(veh->m_autoPilot.m_TargetEntity);
    float z = tp[2] > 6.0f ? tp[2] : 6.0f;
    veh->m_fMaxAltitude = z;
    if (dist > (float)50.0) {
        if (z <= (float)25.0) z = 25.0f;
        veh->m_fMaxAltitude = z;
    }
    veh->m_autoPilot.m_vecDestinationCoors.x = tp[0];
    veh->m_autoPilot.m_vecDestinationCoors.y = tp[1];
    veh->m_autoPilot.m_vecDestinationCoors.z = tp[2];
    FlyAIHeliInCertainDirection(veh,angle, dist, 1);
    if (veh->m_fHealth < (float)230.0)
        veh->m_autoPilot.m_nCarMission = 0x2a;
}

// 0x42ca30
void SteerAIHeliFlyingAwayFromPlayer(CVehicle* heli) {
    CMatrixLink* iVar1;
    CVehicle* iVar2;
    CVector* pfVar3;
    CVector* pvVar4;
    float* pfVar5;
    long double fVar6;
    CVector local_c;
    CVector local_18;

    iVar2 = heli;
    iVar1 = heli->m_matrix;
    pfVar5 = &iVar1->pos.x;
    if (iVar1 == 0) {
        pfVar5 = &iVar2->m_placement.x;
    }
    // pfVar5 + 1 is the y of the position in both cases (the matrix pos or the placement), read below
    pfVar3 = FindPlayerCoors(&local_c, -1);
    pvVar4 = FindPlayerCoors(&local_18, -1);
    fVar6 = (long double)GetATanOfXY((pfVar3->x - *pfVar5), (pvVar4->y - pfVar5[1]));
    FlyAIHeliInCertainDirection((CHeli*)iVar2,(float)(fVar6 + (long double)3.1415927410125732), 1000.0f, '\0');
    return;
}

static float* EntityPosPtr(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
}

static CVector* EntityPosVec(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}

static float WrapAngleToPi(float a) {
    while (a > (float)3.1415927410125732) a -= (float)6.2831854820251465;
    while (a < (float)-3.1415927410125732) a += (float)6.2831854820251465;
    return a;
}

// 0x42cad0
void SteerAIHeliToLand(CHeli* veh) {
    float angle = GetATanOfXY(veh->m_autoPilot.m_vecDestinationCoors.x - EntityPosPtr(veh)[0],
                             veh->m_autoPilot.m_vecDestinationCoors.y - EntityPosPtr(veh)[1]);
    float dist = sqrt((veh->m_autoPilot.m_vecDestinationCoors.y - EntityPosPtr(veh)[1]) *
                                 (veh->m_autoPilot.m_vecDestinationCoors.y - EntityPosPtr(veh)[1]) +
                             (veh->m_autoPilot.m_vecDestinationCoors.x - EntityPosPtr(veh)[0]) *
                                 (veh->m_autoPilot.m_vecDestinationCoors.x - EntityPosPtr(veh)[0]));
    FlyAIHeliInCertainDirection(veh,angle, dist, 1);
    float spd = sqrt(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x +
                            veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y);
    if (1e+01f > dist && spd < 0.05000000074505806) {
        veh->m_fMinAltitude = 0.0f;
        veh->m_fMaxAltitude = 0.0f;
        if (veh->m_fWheelsSuspensionCompression[0] < 1.0f || veh->m_fWheelsSuspensionCompression[1] < 1.0f ||
            veh->m_fWheelsSuspensionCompression[2] < 1.0f || veh->m_fWheelsSuspensionCompression[3] < 1.0f) {
            veh->m_fAccelerationBreakStatus = 0.0f;
            veh->field_98c = 0.0f;
            veh->field_990 = 0.0f;
            veh->field_994 = 0.0f;
        }
    }
}

// 0x42cc60
void SteerAIHeliToKeepEntityInView(CHeli* veh) {
    CEntity* target = veh->m_autoPilot.m_TargetEntity;
    float* tp = EntityPosPtr(target);
    float* vp = EntityPosPtr(veh);
    float dx = tp[0] - vp[0], dy = tp[1] - vp[1];
    float angle = GetATanOfXY(dx, dy);
    float dist = sqrt(dx * dx + dy * dy);
    float radius = (float)veh->m_autoPilot.m_ucHeliTargetDist;
    if (dist > radius + radius) {
        SteerAIHeliToFollowEntity(veh);
        return;
    }
    CMatrix* m = veh->m_matrix;
    float curAngle = GetATanOfXY(m->up.x, m->up.y);
    float yaw = WrapAngleToPi((angle + (float)HALF_PI) - curAngle) * (float)-1.0;
    if (yaw > 1.0f) yaw = 1.0f;
    if (yaw < (float)-1.0) yaw = -1.0f;
    veh->field_98c = yaw;
    veh->m_fMaxAltitude = tp[2] + (float)15.0;
    veh->field_9ac = veh->m_fMaxAltitude;
    veh->m_autoPilot.m_vecDestinationCoors.x = tp[0];
    veh->m_autoPilot.m_vecDestinationCoors.y = tp[1];
    veh->m_autoPilot.m_vecDestinationCoors.z = tp[2];
    float zDiff = veh->m_fMaxAltitude - (veh->m_vecMoveSpeed.z * (float)100.0 + vp[2]);
    float zScale = (float)(zDiff > 0.0f ? 10.0 : 5.0);
    float thrust = zDiff / zScale + (float)0.30000001192092896;
    thrust += ((float)(rand() & 0xf) - (float)7.0) * (float)0.0020000000949949026;
    if (thrust > 1.0f) thrust = 1.0f;
    if (thrust < (float)0.0) thrust = 0.0f;
    veh->m_fAccelerationBreakStatus = thrust;
    float roll = 0.5f;
    if (dist >= radius * (float)0.5) {
        if (dist <= radius)
            roll = veh->m_vecMoveSpeed.x * m->right.x + veh->m_vecMoveSpeed.y * m->right.y + veh->m_vecMoveSpeed.z * m->right.z;
        else
            roll = -0.5f;
    }
    veh->field_994 = roll;
    veh->field_990 = 0.0f;
    if (dist < radius * (float)1.5) {
        veh->field_990 = veh->m_vecMoveSpeed.x * m->up.x + veh->m_vecMoveSpeed.y * m->up.y + veh->m_vecMoveSpeed.z * m->up.z;
    }
}

// 0x42d070
void FireHeliRocketsAtTarget(CHeli* veh, CEntity* target) {
    unsigned char b = (unsigned char)(char)veh->m_nVehicleWeaponInUse;
    if ((b != 4 && b != 0) || gPrevTimeInMs / 250 == gTimeMs / 250)
        return;
    float* tp = EntityPosPtr(target);
    float* vp = EntityPosPtr(veh);
    float dx = vp[0] - tp[0], dy = vp[1] - tp[1], dz = vp[2] - tp[2];
    if (sqrt(dx * dx + dy * dy + dz * dz) >= 8e+01f)
        return;
    CMatrix* m = veh->m_matrix;
    float p2[3] = {vp[0] + m->up.x, vp[1] + m->up.y, vp[2] + m->up.z};
    if (DistToInfiniteLine((const CVector*)vp, (const CVector*)p2, (const CVector*)tp) < (float)7.0) {
        float side = (float)1.5;
        float ox = m->right.x * side, oy = m->right.y * side, oz = m->right.z * side;
        if ((gTimeMs / 250) & 1) {
            ox = -ox;
            oy = -oy;
            oz = -oz;
        }
        float fwd = (float)4.0;
        CVector at;
        at.x = vp[0] + ox + m->up.x * fwd;
        at.y = vp[1] + oy + m->up.y * fwd;
        at.z = vp[2] + oz + m->up.z * fwd;
        AddProjectile(veh, 0x13, at, 1.0f, &m->up, 0);
    }
}
