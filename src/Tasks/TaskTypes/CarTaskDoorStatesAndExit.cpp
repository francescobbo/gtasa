// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "Common.h"
#include <stdlib.h>
#include "Task.h"
#include "Pools.h"
#include "StreamingInfo_407.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include <math.h>
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "LineUp.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "ColModel.h"
#include "PedGroup.h"
#include "VehicleAnimGroup.h"
#include "DamageMgr.h"
#include "AnimBlendAssoc.h"
#include "UpsideDownCarCheck.h"
#include "DriveTarget.h"
#include "Pad.h"
#include "PathFind.h"
#include "Camera.h"
#include "MissionCleanup.h"
#include "Pool.h"
#include "Matrix.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "World.h"
#include "PedIntelligence.h"
#include "Automobile.h"
#include "Bike.h"
#include "VehicleModelInfo.h"
#include "events/EventGlobalGroup.h"
#include "CarEnterExit.h"
#include "Garages.h"
#include "PedPlacement.h"
extern char gCheatActive[0x5c]; // 0x9e0c58

// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void ReportCrime(int type, CEntity* victim, CPed* by); // 0x541920
int ComputePassengerIndexFromCarDoor(CVehicle* v, int a1);           // 0x675900 seat index or -1
int ComputeTargetDoorToExit(CVehicle* v, CPed* p);          // 0x675820
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)
CEntity* TestSphereAgainstWorld(CVector pos, float radius, CEntity* ignore, bool a3, bool a4, bool a5, bool a6, bool a7, bool a8); // 0x5831a0 first entity in a sphere
// the ped set out of the car: off the vehicle's seat (driver: +0x10 says whether to keep the engine,
// the car becomes a plain physical, a model-5 state 1; a cop leaves the siren off), the door / seat
// counts undone, its speed cleared unless warping, a stationary bike flagged; then its default task
// (player on foot, a stand-still for mission peds, else its wander) and +0x474 |= 8
CTask* GetWanderTaskByPedType(CPed* ped); // 0x69ece0
float LimitAngle(float a);  // 0x54ca40
extern float gTimeStep;     // 0xc0fd50 time step
// ---- car align / pick up bike / get in / set ped in as driver: slots outside their own rows ----
void AlignAnimFinished(CAnimBlendAssociation* assoc, void* task);                                 // 0x66adc0
void PickUpAnimFinished(CAnimBlendAssociation* assoc, void* task);                                // 0x66b2f0
void GetInAnimFinished(CAnimBlendAssociation* assoc, void* task);                                 // 0x66b830
float gBmxPushoffForceMult = 0.01f; // 0x9479ac (0.01) name: Android BMX_PUSHOFF_FORCE_MULT
float gBmxPushoffStartFrame = 10.0f; // 0x9479b0 (10.0) name: Android BMX_PUSHOFF_START_FRAME
extern float gTimeStep;                                                          // 0xc0fd50
// ---- bulk pass (helper A): the rest of the row ----
float gSeatOffset_ca6418[3]; // 0xca6418
void JoinCarWithRoadSystem(CVehicle* v);                                                                      // 0x4314d0
CVehicle* CreateCar(int model, CVector pos, bool missionCleanup);                                      // 0x434170
void CleanUpThisVehicle(CVehicle* veh);                                                                       // 0x48bba0
void RequestModel(int id, int flags);                                                                  // 0x408b00
bool IsPositionClearForPed(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects); // 0x624980
float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2);                             // 0x54cae0
CAnimBlendAssociation* AddAnimation(void* clump, int group, int id);                                        // 0x4ddc10
void SlowDragAnimFinished_66d250(CAnimBlendAssociation* assoc, void* p1);                               // 0x66d250
void FallOutAnimFinished_66e0b0(CAnimBlendAssociation* assoc, void* p1);                                       // 0x66e0b0
void OpenLockedDoorAnimFinished(CAnimBlendAssociation* assoc, void* task);                           // 0x66b190
void CloseDoorInAnimFinished_66b4a0(CAnimBlendAssociation* assoc, void* task);                               // 0x66b4a0
void ShuffleAnimFinished(CAnimBlendAssociation* assoc, void* task);                                          // 0x66b9d0
void ShuffleAnimFinished(CAnimBlendAssociation*, void*); // 0x66b9d0 anim finish callback

static inline CTask* FindTask_66c(CPedIntelligence* ai, int type) {
    return ai->GetTaskManager()->FindActiveTaskByType(type);
}

// This unit inlines the ctor (0x66aab0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleCarAlign::CTaskSimpleCarAlign(CVehicle* veh, CVector* doorPos, int door, CLineUp* a) {
    anim_finished = 0;
    this->m_anim = 0;
    m_veh = veh;
    m_doorPos = *doorPos;
    this->m_door = door;
    this->m_lineUpTask = a;
    if (veh)
        veh->RegisterReference((CEntity**)&m_veh);
}

// This unit inlines the ctor (0x66ade0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleCarOpenDoorFromOutside::CTaskSimpleCarOpenDoorFromOutside(CVehicle* veh, int door, CLineUp* a, bool b) {
    this->m_doorOpenAngleRatio = 0.0f;
    this->m_finished = 0;
    this->m_anim = 0;
    this->m_veh = veh;
    this->m_door = door;
    this->m_disallowPlayerDriverToExitCar = b;
    this->m_hasSetPlayerCanExitCarFlag = 0;
    this->m_lineUpTask = a;
    if (veh)
        veh->RegisterReference((CEntity**)&m_veh);
}

// This unit inlines the dtor (0x66b0d0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleCarOpenLockedDoorFromOutside::~CTaskSimpleCarOpenLockedDoorFromOutside() {
    if (m_veh)
        m_veh->CleanUpOldReference((CEntity**)&m_veh);
    if (m_anim)
        m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}

// This unit inlines the dtor (0x66b390 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleCarCloseDoorFromInside::~CTaskSimpleCarCloseDoorFromInside() {
    if (field_10) {
        field_10->CleanUpOldReference((CEntity**)&field_10);
    }
    if (field_c) {
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        return;
    }
}

// Clone (0x66ee00) inlines this constructor. The enter and leave tasks call 0x66b500.
inline CTaskSimpleCarCloseDoorFromOutside::CTaskSimpleCarCloseDoorFromOutside(CVehicle* vehicle, int door, CLineUp* lineUp)
    : m_animHasFinished(0), m_anim(0), m_veh(vehicle), m_door(door), m_lineUpTask(lineUp) {
    if (m_veh)
        m_veh->RegisterReference((CEntity**)&m_veh);
}

// This unit inlines the dtor (0x66b580 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleCarCloseDoorFromOutside::~CTaskSimpleCarCloseDoorFromOutside() {
    if (m_veh) {
        m_veh->CleanUpOldReference((CEntity**)&m_veh);
    }
    if (m_anim) {
        m_anim->SetFinishCallback(DefaultAnimCB, 0);
        return;
    }
}

// This unit inlines the dtor (0x66b8e0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleCarShuffle::~CTaskSimpleCarShuffle() {
    if (m_Car)
        m_Car->CleanUpOldReference((CEntity**)&m_Car);
    if (m_Anim)
        m_Anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}

// This unit inlines the dtor (0x66ba70 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleCarWaitToSlowDown::~CTaskSimpleCarWaitToSlowDown() {
    if (m_TargetVehicle) {
        m_TargetVehicle->CleanUpOldReference((CEntity**)&m_TargetVehicle);
        return;
    }
}

// 0x66c0b0
CTaskSimpleCarSetPedInAsPassenger::CTaskSimpleCarSetPedInAsPassenger(CVehicle* veh, int a1, CLineUp* a2)
    : field_8(0), m_Anim(0), m_TargetVehicle(veh), m_TargetDoor(a1), m_Utility(a2), m_WarpingInToCar(0), m_DoorFlagsToClear(0), m_NumGettingInToClear(0) {
    if (m_TargetVehicle)
        m_TargetVehicle->RegisterReference((CEntity**)&m_TargetVehicle);
}

// 0x66c120
int CTaskSimpleCarSetPedInAsPassenger::GetTaskType() { return 811; }

// 0x66c130
bool CTaskSimpleCarSetPedInAsPassenger::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x66c140
CTaskSimpleCarSetPedInAsPassenger::~CTaskSimpleCarSetPedInAsPassenger() {
    if (m_TargetVehicle) {
        m_TargetVehicle->CleanUpOldReference((CEntity**)&m_TargetVehicle);
        return;
    }
}

// 0x66c1a0
CTaskSimpleCarSetPedInAsDriver::CTaskSimpleCarSetPedInAsDriver(CVehicle* veh, CLineUp* a1)
    : field_8(0), m_pAnim(0), m_pTargetVehicle(veh), m_pUtility(a1), m_bWarpingInToCar(0), m_nDoorFlagsToClear(0), m_nNumGettingInToClear(0) {
    if (m_pTargetVehicle)
        m_pTargetVehicle->RegisterReference((CEntity**)&m_pTargetVehicle);
}

// 0x66c210
int CTaskSimpleCarSetPedInAsDriver::GetTaskType() { return 812; }

// 0x66c220
bool CTaskSimpleCarSetPedInAsDriver::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x66c230
CTaskSimpleCarSetPedInAsDriver::~CTaskSimpleCarSetPedInAsDriver() {
    if (m_pTargetVehicle) {
        m_pTargetVehicle->CleanUpOldReference((CEntity**)&m_pTargetVehicle);
        return;
    }
}

// 0x66c300
int CTaskSimpleCarGetOut::GetTaskType() { return 813; }

// 0x66c380
bool CTaskSimpleCarGetOut::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (a1 == 2) {
        if (field_c) {
            field_c->blendDelta = -1000.0f;
        }
        return true;
    }
    return false;
}

// 0x66c530
// anim finish callback of CTaskSimpleCarGetOut (p1 = the task)
void CTaskSimpleCarGetOut::FinishAnimCarGetOutCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleCarGetOut* t = (CTaskSimpleCarGetOut*)p1;
    t->field_c = 0;
    t->anim_finished = 1;
}

// 0x66c550
CTaskSimpleCarJumpOut::~CTaskSimpleCarJumpOut() {
    if (field_10) {
        field_10->CleanUpOldReference((CEntity**)&field_10);
    }
    if (field_c) {
        field_c->SetFinishCallback((AnimCallback)DefaultAnimCB, 0);
        return;
    }
}

// 0x66c5c0
int CTaskSimpleCarJumpOut::GetTaskType() { return 814; }

// in a vehicle: 0x600090; during the jump-out anims (0x180 / 0x181) the ped is raised towards a
// free position (0x624a40) by the anim's progress

// 0x66c660
bool CTaskSimpleCarJumpOut::SetPedPosition(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->m_nPedFlags & 0x100) {
        ped->SetPositionInVehicle();
        if (field_c) {
            CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            CVector pos = *pp;
            CWorld::pIgnoreEntity = field_10;
            CPedPlacement::FindZCoorForPed(&pos);
            CWorld::pIgnoreEntity = 0;
            float k = 0.07f;
            if (field_10->m_nVehicleType == 9 || field_10->m_nVehicleSubType == 2)
                k = 0.27f;
            CAnimBlendAssociation* a = field_c;
            if (a && (a->animId == 0x180 || a->animId == 0x181)) {
                CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                if (pos.z > q->z) {
                    ped->m_matrix->pos.z += (pos.z - ped->m_matrix->pos.z) * (a->currentTime / k);
                }
            }
        }
        return true;
    }
    return false;
}

// 0x66c770
void CTaskSimpleCarJumpOut::ComputeAnimID(int* group, int* anim) {
    switch (m_door) {
        case 10:
        case 11:
            *anim = 0x180;
            break;
        case 8:
        case 9:
            *anim = 0x181;
            break;
    }
    int animID = *anim;
    unsigned char g = field_10->m_pHandling->m_nAnimGroup;
    *group = gVehicleAnimGroups[g].GetDoorAnimIndex(animID);
}

// 0x66c7e0
// anim finish callback of CTaskSimpleCarJumpOut
void CTaskSimpleCarJumpOut::FinishAnimCarJumpOutCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleCarJumpOut* t = (CTaskSimpleCarJumpOut*)p1;
    t->field_c = 0;
    t->m_finishedAnim = 1;
}

// 0x66c860
int CTaskSimpleCarForcePedOut::GetTaskType() { return 815; }

// 0x66c870
bool CTaskSimpleCarForcePedOut::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x66c880
CTaskSimpleCarForcePedOut::~CTaskSimpleCarForcePedOut() {
    if (m_Veh) {
        m_Veh->CleanUpOldReference((CEntity**)&m_Veh);
        return;
    }
}

// 0x66c9a0
CTaskSimpleCarSetPedOut::CTaskSimpleCarSetPedOut(CVehicle* veh, int a1, char a2) {
    field_8 = veh;
    field_c = a1;
    field_10 = a2;
    field_11 = 0;
    field_12 = 0;
    field_13 = 0;
    field_14 = 0;
    field_15 = 0;
    if (veh)
        veh->RegisterReference((CEntity**)&field_8);
}

// 0x66ca10
int CTaskSimpleCarSetPedOut::GetTaskType() { return 816; }

// 0x66ca20
bool CTaskSimpleCarSetPedOut::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x66ca30
CTaskSimpleCarSetPedOut::~CTaskSimpleCarSetPedOut() {
    if (field_8) {
        field_8->CleanUpOldReference((CEntity**)&field_8);
        return;
    }
}

// the ped placed beside the vehicle (or its current one): heading from the vehicle; a boat (type 5)
// tries the ped's position (0.3 up / down) through slot 13, else the ped falls with the boat's speed;
// otherwise 0x5fc570 unless the spot is clear (sphere tests 0.2 below / above, line of sight)

// 0x66ca90
void CTaskSimpleCarSetPedOut::PositionPedOutOfCollision(CPed* ped, CVehicle* veh, int door) {
    if (!veh) {
        veh = ped->m_pVehicle;
        if (!veh)
            return;
    }
    float h;
    if (veh->m_matrix)
        h = atan2(-veh->m_matrix->up.x, veh->m_matrix->up.y);
    else
        h = veh->m_placement.heading;
    ped->m_fAimingRotation = h;
    ped->m_fCurrentRotation = h;
    if (ped->m_matrix)
        ped->m_matrix->SetRotateZOnly(h);
    else
        ped->m_placement.heading = h;
    if (veh->m_nVehicleType == 5) {
        if (veh->m_pHandling->m_nModelFlags & 0x400) {
            CVector* at = &veh->m_matrix->at;
            float x = at->x * 0.5;
            float y = at->y * 0.5;
            float z = at->z * 0.5;
            CMatrixLink* m = ped->m_matrix;
            m->pos.x += x;
            m->pos.y += y;
            m->pos.z += z;
        }
        if (ped->TestCollision(0)) {
            CMatrixLink* m = ped->m_matrix;
            if (veh->m_vehicleFlagBytes[3] & 0x40) {
                m->pos.z -= 0.3f;
                if (!ped->TestCollision(0))
                    return;
                ped->m_matrix->pos.z += 0.3f;
                ped->PlaceClearOfVehicle(door, veh, true);
                return;
            }
            float x = m->up.x * 0.3f, y = m->up.y * 0.3f, z = m->up.z * 0.3f;
            m->pos.x -= x;
            m->pos.y -= y;
            m->pos.z -= z;
            if (ped->TestCollision(0)) {
                m = ped->m_matrix;
                x = m->up.x * 0.3f, y = m->up.y * 0.3f, z = m->up.z * 0.3f;
                m->pos.x += x;
                m->pos.y += y;
                m->pos.z += z;
                ped->PlaceClearOfVehicle(door, veh, true);
                return;
            }
        }
        ped->m_vecMoveSpeed.x = veh->m_vecMoveSpeed.x * 0.9f;
        ped->m_vecMoveSpeed.y = veh->m_vecMoveSpeed.y * 0.9f;
        ped->m_vecMoveSpeed.z = veh->m_vecMoveSpeed.z * 0.9f;
        ped->m_nPedFlags |= 1;
        ped->m_vecMoveSpeed.z -= 0.1f;
        if (!ped->m_standingOnEntity) {
            ped->m_standingOnEntity = veh;
            veh->RegisterReference((CEntity**)&ped->m_standingOnEntity);
        }
        return;
    }
    CWorld::pIgnoreEntity = (CEntity*)veh;
    bool blocked = false;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CEntity* e = TestSphereAgainstWorld(CVector(p->x - 0.0f, p->y - 0.0f, (float)(p->z - 0.2f)), 0.4f, veh,
                                        true, true, false, false, false, false);
    if (e && e != veh->m_attachedTo)
        blocked = true;
    p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    e = TestSphereAgainstWorld(CVector(p->x + 0.0f, p->y + 0.0f, (float)(p->z + 0.2f)), 0.4f, veh,
                               true, true, false, false, false, false);
    if (e && e != veh->m_attachedTo)
        blocked = true;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    if (!IsLineOfSightClear(vp, pp, 1, 0, 0, 1, 0, 0, 0) || blocked)
        ped->PlaceClearOfVehicle(door, veh, true);
    CWorld::pIgnoreEntity = 0;
}

// 0x66cdf0
bool CTaskSimpleCarSetPedOut::ProcessPed(CPed* pp) {
    CPed* ped = pp;
    ped->m_nPedFlags &= ~0x100u;
    ped->m_flags |= 1;
    ped->UpdateStatLeavingVehicle();
    if (!field_13)
        CTaskSimpleCarSetPedOut::PositionPedOutOfCollision(ped, 0, field_c);
    CCarEnterExit::RemoveCarSitAnim(ped);
    ped->RestartNonPartialAnims();
    if (!field_13 && !field_12 && field_8->m_nVehicleSubType != 5) {
        CVector zero(0.0f, 0.0f, 0.0f); // the original stages the zero vector then copies it
        ped->m_vecMoveSpeed = zero;
    }
    if (ped->m_pVehicle) {
        if (field_14)
            field_8->ClearGettingOutFlags(field_14);
        if (field_15)
            field_8->m_nNumGettingIn -= field_15;
        CVehicle* veh = ped->m_pVehicle;
        if (veh->m_driver == ped) {
            veh->RemoveDriver(!field_10);
            veh = ped->m_pVehicle;
            veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x20;
            if (ped->m_pVehicle->m_nDoorLock == 5)
                ped->m_pVehicle->m_nDoorLock = 1;
            if (ped->m_pedType == 6 && ped->m_pVehicle->IsLawEnforcementVehicle())
                ped->m_pVehicle->ChangeLawEnforcerState(0);
        } else
            veh->RemovePassenger(ped);
        CVector pos = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
        if (CGarages::IsPointWithinAnyGarage(&pos)) {
            ped->m_pVehicle->m_bombFlags &= 0xe7;
            ped->m_pVehicle->m_vehicleFlagBytes[0] &= 0xbf;
        }
    }
    if (!field_12 && !field_13) {
        CVehicle* veh = ped->m_pVehicle;
        if (veh && veh->m_nVehicleType == 9 && 0.1 > fabs(veh->m_vecMoveSpeed.x) && fabs(veh->m_vecMoveSpeed.y) < 0.1)
            ((CBike*)veh)->m_bikeFlags |= 0x10;
    }
    // the original writes SetTask in the branches (the first two merge into one call site)
    CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
    if (ped->IsPlayer()) {
        tm->SetTask(new CTaskSimplePlayerOnFoot, 4, 0);
    } else if (ped->m_createdBy == 2) {
        tm->SetTask(new CTaskSimpleStandStill(999999, true, false, 8.0f), 4, 0);
    } else
        tm->SetTask(GetWanderTaskByPedType(ped), 4, 0);
    ped->RestoreSavedWeapon();
    ped->m_nThirdPedFlags |= 8;
    ped->m_pedState = 1;
    if (field_8 && (field_8->m_physicalFlags & 0x8000000))
        ped->m_physicalFlags |= 0x8000000;
    return true;
}

// 0x66d0c0
CTaskSimpleCarSlowDragPedOut::CTaskSimpleCarSlowDragPedOut(CVehicle* veh, int door, CLineUp* a, bool b) {
    m_bAnimFinished = 0;
    this->m_AnimAssoc = nullptr;
    this->m_Vehicle = veh;
    this->m_TargetDoor = door;
    this->field_18 = a;
    m_bWasPedStatic = b;
    if (veh)
        veh->RegisterReference((CEntity**)&m_Vehicle);
}

// 0x66d130
int CTaskSimpleCarSlowDragPedOut::GetTaskType() { return 820; }

// 0x66d140
CTaskSimpleCarSlowDragPedOut::~CTaskSimpleCarSlowDragPedOut() {
    if (m_Vehicle) {
        m_Vehicle->CleanUpOldReference((CEntity**)&m_Vehicle);
    }
    if (m_AnimAssoc) {
        m_AnimAssoc->SetFinishCallback((AnimCallback)DefaultAnimCB, 0);
        return;
    }
}

// 0x66d1b0
bool CTaskSimpleCarSlowDragPedOut::SetPedPosition(void* p0) {
    field_18->ProcessPed((CPed*)p0, m_Vehicle, m_AnimAssoc);
    return true;
}

// 0x66d380
int CTaskSimpleCarSlowBeDraggedOut::GetTaskType() { return 821; }

// 0x66d390
CTaskSimpleCarSlowBeDraggedOut::~CTaskSimpleCarSlowBeDraggedOut() {
    if (field_10) {
        field_10->CleanUpOldReference((CEntity**)&field_10);
    }
    if (field_c) {
        field_c->SetFinishCallback((AnimCallback)DefaultAnimCB, 0);
        return;
    }
}

// 0x66d470
// anim finish callback of CTaskSimpleCarSlowBeDraggedOut
void CTaskSimpleCarSlowBeDraggedOut::FinishAnimCarSlowBeDraggedOutCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleCarSlowBeDraggedOut* t = (CTaskSimpleCarSlowBeDraggedOut*)p1;
    t->anim_finished = 1;
    t->field_c = 0;
}

// 0x66d4f0
int CTaskSimpleCarSetPedSlowDraggedOut::GetTaskType() { return 822; }

// 0x66d500
bool CTaskSimpleCarSetPedSlowDraggedOut::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x66d510
CTaskSimpleCarSetPedSlowDraggedOut::~CTaskSimpleCarSetPedSlowDraggedOut() {
    if (field_8) {
        field_8->CleanUpOldReference((CEntity**)&field_8);
        return;
    }
}

// 0x66d5e0
int CTaskComplexCarSlowBeDraggedOut::GetTaskType() { return 823; }

// 0x66d5f0
CTask* CTaskComplexCarSlowBeDraggedOut::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x66d760
CTaskComplexCarSlowBeDraggedOutAndStandUp::CTaskComplexCarSlowBeDraggedOutAndStandUp(CVehicle* veh, int door)
    : field_c(veh), field_10(door) {
    if (field_c)
        field_c->RegisterReference((CEntity**)&field_c);
}

// 0x66d7c0
int CTaskComplexCarSlowBeDraggedOutAndStandUp::GetTaskType() { return 824; }

// 0x66d7d0
CTaskComplexCarSlowBeDraggedOutAndStandUp::~CTaskComplexCarSlowBeDraggedOutAndStandUp() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x66d830
bool CTaskComplexCarSlowBeDraggedOutAndStandUp::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2)
        return m_pSubTask->MakeAbortable(a, 2, c);
    return false;
}

// 0x66dd40
CTask* CTaskComplexCarSlowBeDraggedOutAndStandUp::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x66dd50
CTaskSimpleBikeJacked::CTaskSimpleBikeJacked(CVehicle* veh, int door, int a2, CPed* ped, bool a4)
    : m_animWasPlayed(0), field_c(0), m_secondAnimId(0xbf), m_vehicle(veh), m_door(door),
      m_time(a2), m_jacker(ped), m_isVictimDriver(a4), m_taskUtilityLineUpPedWithCar(0) {
    if (veh)
        veh->RegisterReference((CEntity**)&m_vehicle);
    if (m_jacker)
        m_jacker->RegisterReference((CEntity**)&m_jacker);
}

// 0x66dde0
int CTaskSimpleBikeJacked::GetTaskType() { return 826; }

// 0x66de90
bool CTaskSimpleBikeJacked::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (a1 == 2) {
        if (field_c) {
            field_c->blendDelta = -1000.0f;
        }
        return true;
    }
    return false;
}

// 0x66def0
// anim finish callback of CTaskSimpleBikeJacked
void CTaskSimpleBikeJacked::FinishAnimBikeHitCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleBikeJacked* t = (CTaskSimpleBikeJacked*)p1;
    t->field_c = 0;
    t->m_animWasPlayed = 1;
    if (t->m_door != 10 && t->m_door != 8) {
        t->m_secondAnimId = 106;
    } else {
        t->m_secondAnimId = 105;
    }
}

// 0x66df90
int CTaskSimpleCarFallOut::GetTaskType() { return 834; }

// 0x66dfa0
CTaskSimpleCarFallOut::~CTaskSimpleCarFallOut() {
    if (field_10) {
        field_10->CleanUpOldReference((CEntity**)&field_10);
        return;
    }
}

// 0x66e170
int CTaskSimpleSetPedAsAutoDriver::GetTaskType() { return 827; }

// 0x66e180
bool CTaskSimpleSetPedAsAutoDriver::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x66e2b0
int CTaskComplexGoToBoatSteeringWheel::GetTaskType() { return 830; }

// 0x66e2c0
CTaskComplexGoToBoatSteeringWheel::~CTaskComplexGoToBoatSteeringWheel() {
    if (m_Vehicle) {
        m_Vehicle->CleanUpOldReference((CEntity**)&m_Vehicle);
        return;
    }
}

// 0x66e420
int CTaskComplexGetOnBoatSeat::GetTaskType() { return 831; }

// 0x66e430
CTaskComplexGetOnBoatSeat::~CTaskComplexGetOnBoatSeat() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x66e490
bool CTaskComplexGetOnBoatSeat::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2)
        return m_pSubTask->MakeAbortable(a, 2, c);
    return false;
}

// 0x66e4c0
CTask* CTaskComplexGetOnBoatSeat::CreateNextSubTask(CPed* p) { return 0; }

// 0x66e590
CTask* CTaskComplexGetOnBoatSeat::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x66e5f0
int CTaskSimpleCreateCarAndGetIn::GetTaskType() { return 832; }

// 0x66e600
bool CTaskSimpleCreateCarAndGetIn::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x66e610
CTaskSimpleWaitUntilPedIsOutCar::CTaskSimpleWaitUntilPedIsOutCar(CPed* ped, CVector* pos) {
    m_PedToWaitFor = ped;
    field_c = 1;
    this->m_Pos = *pos;
    if (ped)
        ped->RegisterReference((CEntity**)&m_PedToWaitFor);
}

// 0x66e680
int CTaskSimpleWaitUntilPedIsOutCar::GetTaskType() { return 829; }

// 0x66e690
bool CTaskSimpleWaitUntilPedIsOutCar::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x66e6a0
CTaskSimpleWaitUntilPedIsOutCar::~CTaskSimpleWaitUntilPedIsOutCar() {
    if (m_PedToWaitFor) {
        m_PedToWaitFor->CleanUpOldReference((CEntity**)&m_PedToWaitFor);
        return;
    }
}

// 0x66e840
int CTaskSimpleWaitUntilPedIsInCar::GetTaskType() { return 833; }

// 0x66e850
bool CTaskSimpleWaitUntilPedIsInCar::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x66e860
CTaskSimpleWaitUntilPedIsInCar::~CTaskSimpleWaitUntilPedIsInCar() {
    if (m_pedToWaitFor) {
        m_pedToWaitFor->CleanUpOldReference((CEntity**)&m_pedToWaitFor);
        return;
    }
}

// 0x66ea60
CTask* CTaskComplexGoToCarDoorAndStandStill::Clone() { return new CTaskComplexGoToCarDoorAndStandStill(m_Vehicle, m_MoveState, m_bIsDriver, m_TargetSeat, m_TargetRadius, m_SlowDownDist, m_MaxSeekDist, m_MaxSeekTime); }

// 0x66eba0
// Clone reads the object's own fields by offset: the shared header's layout for this class is not the one the copy uses.
CTask* CTaskSimpleCarOpenDoorFromOutside::Clone() {
    return new CTaskSimpleCarOpenDoorFromOutside(this->m_veh, this->m_door, this->m_lineUpTask,this->m_disallowPlayerDriverToExitCar);
}

// 0x66ec50
CTask* CTaskSimpleCarOpenLockedDoorFromOutside::Clone() { return new CTaskSimpleCarOpenLockedDoorFromOutside(m_veh, m_door, (CDriveTarget*)line_up); }

// 0x66ece0
CTask* CTaskSimplePickUpBike::Clone() { return new CTaskSimplePickUpBike(m_veh, m_targetDoor, m_lineUpUtil); }

// 0x66ed70
CTask* CTaskSimpleCarCloseDoorFromInside::Clone() { return new CTaskSimpleCarCloseDoorFromInside(field_10, field_14, field_18); }

// 0x66ee00
CTask* CTaskSimpleCarCloseDoorFromOutside::Clone() { return new CTaskSimpleCarCloseDoorFromOutside(m_veh, m_door, m_lineUpTask); }

// 0x66ee90
CTask* CTaskSimpleCarGetIn::Clone() { return new CTaskSimpleCarGetIn(m_veh, m_door, m_lineUpTask); }

// 0x66ef20
CTask* CTaskSimpleCarShuffle::Clone() { return new CTaskSimpleCarShuffle(m_Car, m_TargetDoor, m_LineUpUtility); }

// 0x66efc0
CTask* CTaskSimpleCarWaitToSlowDown::Clone() { return new CTaskSimpleCarWaitToSlowDown(m_TargetVehicle, m_SlowType); }

// 0x66ba00 target: ??0CTaskSimpleCarWaitToSlowDown@@QAE@PAVCVehicle@@H@Z

// 0x66f040
CTask* CTaskSimpleCarWaitForDoorNotToBeInUse::Clone() { return new CTaskSimpleCarWaitForDoorNotToBeInUse(field_8, field_c, field_10); }

// 0x66f0d0
CTask* CTaskSimpleCarSetPedInAsPassenger::Clone() {
    CTaskSimpleCarSetPedInAsPassenger* p = new CTaskSimpleCarSetPedInAsPassenger(m_TargetVehicle, m_TargetDoor, m_Utility);
    p->m_WarpingInToCar = m_WarpingInToCar; // sic: no null check
    p->m_DoorFlagsToClear = m_DoorFlagsToClear;
    p->m_NumGettingInToClear = m_NumGettingInToClear;
    return p;
}

// 0x66f240
CTask* CTaskSimpleCarGetOut::Clone() { return new CTaskSimpleCarGetOut(m_veh, m_door, m_taskLineUp); }

// 0x66f2f0
CTask* CTaskSimpleCarForcePedOut::Clone() { return new CTaskSimpleCarForcePedOut(m_Veh, m_Door); }

// 0x66f370
CTask* CTaskSimpleCarSetPedOut::Clone() {
    CTaskSimpleCarSetPedOut* n = new CTaskSimpleCarSetPedOut(field_8, field_c, field_10);
    n->field_11 = field_11;
    n->field_12 = field_12;
    n->field_13 = field_13;
    n->field_14 = field_14;
    n->field_15 = field_15;
    return n;
}

// 0x66f430
CTask* CTaskSimpleCarSlowDragPedOut::Clone() { return new CTaskSimpleCarSlowDragPedOut(m_Vehicle, m_TargetDoor, field_18, *(bool*)&m_bWasPedStatic); }

// 0x66f4d0
CTask* CTaskSimpleCarSlowBeDraggedOut::Clone() { return new CTaskSimpleCarSlowBeDraggedOut(field_10, m_Door, m_LineUpUtility, false); }

// 0x66f580
CTask* CTaskSimpleCarSetPedSlowDraggedOut::Clone() { return new CTaskSimpleCarSetPedSlowDraggedOut(field_8, field_c); }

// 0x66f600
CTask* CTaskComplexCarSlowBeDraggedOut::Clone() { return new CTaskComplexCarSlowBeDraggedOut(m_Vehicle, m_Door, m_IsDraggedBySelf); }

// 0x670e60 target: ??_GCTaskSimpleCarWaitToSlowDown@@UAEPAXI@Z

// 0x6710e0 target: ??_GCTaskSimpleCarSetPedInAsPassenger@@UAEPAXI@Z

// 0x671150
bool CTaskSimpleCarSetPedInAsPassenger::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (ped->m_nPedFlags & 0x100) {
        CTask* parent = m_Parent;
        if (parent)
            parent->GetTaskType();
    }
    CEntity** veh = (CEntity**)&ped->m_pVehicle;
    if (*veh)
        (*veh)->CleanUpOldReference(veh);
    CEntity* target = (CEntity*)m_TargetVehicle;
    *veh = target;
    target->RegisterReference(veh);
    ped->m_nPedFlags |= 0x100;
    float h = ped->m_fCurrentRotation;
    ped->m_fAimingRotation = h;
    if (ped->IsPlayer()) {
        ped->m_playerData->m_bPlayersGangActive = 1;
        ((CPlayerPed*)ped)->ClearAdrenaline();
    }
    if (ped->IsPlayer() && !(m_TargetVehicle->m_vehicleFlagBytes[2] & 2)) {
        m_TargetVehicle->m_vehicleFlagBytes[2] |= 2;
        ReportCrime(6, m_TargetVehicle, (CPed*)FindPlayerPed(-1));
    }
    int seat;
    if ((char)m_TargetVehicle->m_vehicleFlagBytes[1] & 2) {
        seat = -1;
    } else {
        seat = ComputePassengerIndexFromCarDoor(m_TargetVehicle, m_TargetDoor);
        if (seat != -1) {
            CPed* other = m_TargetVehicle->m_passengers[seat];
            if (other != ped && other &&
                !FindTask_66c(other->m_intelligence, 0x2c0) &&
                !FindTask_66c(m_TargetVehicle->m_passengers[seat]->m_intelligence, 0x338) &&
                !FindTask_66c(m_TargetVehicle->m_passengers[seat]->m_intelligence, 0x2c1) &&
                !FindTask_66c(m_TargetVehicle->m_passengers[seat]->m_intelligence, 0x33a)) {
                CTaskSimpleCarSetPedOut out(m_TargetVehicle, ComputeTargetDoorToExit(m_TargetVehicle, m_TargetVehicle->m_passengers[seat]), true);
                out.field_11 = 1;
                out.ProcessPed(m_TargetVehicle->m_passengers[seat]);
            }
        }
    }
    if (m_WarpingInToCar) {
        CEntity* e = (CEntity*)m_TargetVehicle;
        CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        float x = pos->x, y = pos->y, z = pos->z;
        if (ped->m_matrix) {
            ped->m_matrix->pos.x = x;
            ped->m_matrix->pos.y = y;
            ped->m_matrix->pos.z = z;
        } else {
            ped->m_placement.x = x;
            ped->m_placement.y = y;
            ped->m_placement.z = z;
        }
    }
    if (seat != -1)
        m_TargetVehicle->ApplyPedBoardingForceAtSeat(ped, seat);
    else
        m_TargetVehicle->ApplyPedBoardingForce(ped);
    ped->UpdateStatEnteringVehicle();
    ped->SetMoveState(0);
    ped->SetMoveAnim();
    ped->m_flags &= ~1u;
    if (m_TargetVehicle->m_nAlarmState == 0xffff)
        m_TargetVehicle->m_nAlarmState = 15000;
    ped->SetPedState(50);
    if (m_DoorFlagsToClear)
        m_TargetVehicle->ClearGettingInFlags(m_DoorFlagsToClear);
    if (m_NumGettingInToClear)
        m_TargetVehicle->m_nNumGettingIn -= m_NumGettingInToClear;
    ped->RemoveWeaponWhenEnteringVehicle(0);
    if ((char)m_TargetVehicle->m_vehicleFlagBytes[1] & 2)
        ped->m_nPedFlags &= ~0x2000u;
    else
        ped->m_nPedFlags |= 0x2000;
    CCarEnterExit::RemoveGetInAnims(ped);
    CCarEnterExit::AddInCarAnim(m_TargetVehicle, ped, 0);
    if (!m_WarpingInToCar)
        m_Utility->ProcessPed(ped, m_TargetVehicle, 0);
    (&ped->m_intelligence->m_TaskMgr)->SetTask(new CTaskSimpleCarDrive(m_TargetVehicle, m_Utility, 0), 4, 0);
    return true;
}

// 0x6714c0 target: ??_GCTaskSimpleCarSetPedInAsDriver@@UAEPAXI@Z

// 0x671530
bool CTaskSimpleCarSetPedInAsDriver::ProcessPed(CPed* p) {
    CPed* ped = p;
    CEntity** veh = (CEntity**)&ped->m_pVehicle;
    if (*veh)
        (*veh)->CleanUpOldReference(veh);
    *veh = (CEntity*)m_pTargetVehicle;
    ((CEntity*)m_pTargetVehicle)->RegisterReference(veh);
    CPed* driver = m_pTargetVehicle->m_driver;
    if (driver != ped && driver && !(&driver->m_intelligence->m_TaskMgr)->FindActiveTaskByType(704) && !(&m_pTargetVehicle->m_driver->m_intelligence->m_TaskMgr)->FindActiveTaskByType(824) && !(&m_pTargetVehicle->m_driver->m_intelligence->m_TaskMgr)->FindActiveTaskByType(705) && !(&m_pTargetVehicle->m_driver->m_intelligence->m_TaskMgr)->FindActiveTaskByType(826)) {
        CTaskSimpleCarSetPedOut out(m_pTargetVehicle, ComputeTargetDoorToExit(m_pTargetVehicle, m_pTargetVehicle->m_driver), true);
        out.field_11 = 1;
        out.ProcessPed(m_pTargetVehicle->m_driver);
    }
    float h = ped->m_fCurrentRotation;
    ped->m_fAimingRotation = h;
    if (m_bWarpingInToCar) {
        CEntity* e = (CEntity*)m_pTargetVehicle;
        CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        float x = pos->x, y = pos->y, z = pos->z;
        if (ped->m_matrix) {
            ped->m_matrix->pos.x = x;
            ped->m_matrix->pos.y = y;
            ped->m_matrix->pos.z = z;
        } else {
            ped->m_placement.x = x;
            ped->m_placement.y = y;
            ped->m_placement.z = z;
        }
    }
    CPedGroup* g = FindPedGroupOf(ped);
    if (g && g->membership.IsLeader(ped) && !g->intel.m_CurrentEvent) {
        CEvent* lev = new CEventLeaderEnteredCarAsDriver(m_pTargetVehicle);
        CEventGroupEvent ge(ped, lev);
        g->intel.AddEvent(&ge);
    }
    m_pTargetVehicle->SetDriver(ped);
    ped->m_nPedFlags |= 0x100;
    if (ped->IsPlayer()) {
        ped->m_playerData->m_bPlayersGangActive = 1;
        ((CPlayerPed*)ped)->ClearAdrenaline();
    }
    CVehicle* v = m_pTargetVehicle;
    if (ped->IsPlayer() && !((char)v->m_vehicleFlagBytes[2] & 2)) {
        v->m_vehicleFlagBytes[2] |= 2;
        ReportCrime(6, m_pTargetVehicle, (CPed*)FindPlayerPed(-1));
    }
    ped->UpdateStatEnteringVehicle();
    ped->SetMoveState(0);
    ped->SetMoveAnim();
    ped->m_flags &= ~1u;
    if (m_pTargetVehicle->m_nAlarmState == 0xffff)
        m_pTargetVehicle->m_nAlarmState = 15000;
    v = m_pTargetVehicle;
    if (!((char)v->m_vehicleLowerFlagBytes[1] & 2))
        v->m_vehicleFlagBytes[0] |= 0x10;
    else
        v->m_vehicleFlagBytes[0] &= ~0x10;
    ped->SetPedState(50);
    CEntity* ve = (CEntity*)m_pTargetVehicle;
    if (ped->IsPlayer()) {
        ve->m_status = 0;
    } else if ((ve->m_typeStatus & 0xf8) != 0x10 || ped->m_createdBy == 2) {
        if (((CVehicle*)ve)->m_nVehicleSubType == 6)
            ve->m_status = 7;
        else
            ve->m_status = 3;
    }
    if (m_nDoorFlagsToClear)
        m_pTargetVehicle->ClearGettingInFlags(m_nDoorFlagsToClear);
    if (m_nNumGettingInToClear)
        m_pTargetVehicle->m_nNumGettingIn -= m_nNumGettingInToClear;
    CCarEnterExit::RemoveGetInAnims(ped);
    CCarEnterExit::AddInCarAnim(m_pTargetVehicle, ped, 1);
    ped->RemoveWeaponWhenEnteringVehicle(0);
    if (!((char)m_pTargetVehicle->m_vehicleFlagBytes[1] & 2) || ((CEntity*)m_pTargetVehicle)->m_modelIndex == 431)
        ped->m_nPedFlags |= 0x2000;
    else
        ped->m_nPedFlags &= ~0x2000u;
    CTask* drive;
    if (!m_bWarpingInToCar)
        drive = new CTaskSimpleCarDrive(m_pTargetVehicle, m_pUtility, 0);
    else
        drive = new CTaskSimpleCarDrive(m_pTargetVehicle, 0, 0);
    (&ped->m_intelligence->m_TaskMgr)->SetTask(drive, 4, 0);
    if (ped->IsPlayer() && m_pTargetVehicle && m_pTargetVehicle->IsLawEnforcementVehicle()) {
        CEventCopCarBeingStolen ev(ped, m_pTargetVehicle);
        GetEventGlobalGroup()->Add(&ev, 0);
    }
    return true;
}

// 0x671a70
CTaskSimpleCarJumpOut::CTaskSimpleCarJumpOut(CVehicle* veh, int door, CDriveTarget* a3)
    : m_finishedAnim(0), field_c(0), field_10(veh), m_initialVehSpeed(0.0f), m_door(door) {
    // The Android source's two adjacent byte flags (door flags and getting-in count) are one
    // short in the shared header; separate byte stores give the original zero-register choice.
    *(char*)&field_1c = 0;
    *((char*)&field_1c + 1) = 0;
    field_20 = a3;
    if (field_10) {
        field_10->RegisterReference((CEntity**)&field_10);
        m_initialVehSpeed = field_10->m_vecMoveSpeed.Magnitude();
    }
}

// 0x671b10 target: ??_GCTaskSimpleCarJumpOut@@UAEPAXI@Z

// 0x671b90
void CTaskSimpleCarJumpOut::StartJumpOutAnim(CPed* p) {
    CPed* ped = p;
    int anim; // sic: no value for another door (the original reads whatever is there)
    switch (m_door) {
        case 10:
        case 11:
            anim = 0x180;
            break;
        case 8:
        case 9:
            anim = 0x181;
            break;
        default:
            break;
    }
    unsigned char g = field_10->m_pHandling->m_nAnimGroup;
    int group = gVehicleAnimGroups[g].GetDoorAnimIndex(anim);
    field_c = CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 8.0f);
    field_c->SetFinishCallback(CTaskSimpleCarJumpOut::FinishAnimCarJumpOutCB, this);
}

// 0x671c20 target: ??_GCTaskSimpleCarForcePedOut@@UAEPAXI@Z

// 0x671c90 target: ??_GCTaskSimpleCarSetPedOut@@UAEPAXI@Z

// 0x671d00 target: ??_GCTaskSimpleCarSlowDragPedOut@@UAEPAXI@Z

// 0x671ea0 target: ??_GCTaskSimpleCarSlowBeDraggedOut@@UAEPAXI@Z

// 0x6720f0 target: ??_GCTaskSimpleCarSetPedSlowDraggedOut@@UAEPAXI@Z

// 0x6729e0 target: ??_GCTaskComplexCarSlowBeDraggedOutAndStandUp@@UAEPAXI@Z

// 0x672a50 target: ??_GCTaskSimpleBikeJacked@@UAEPAXI@Z

// 0x672d60 target: ??_GCTaskSimpleCarFallOut@@UAEPAXI@Z

// 0x672f40 target: ??_GCTaskComplexGoToBoatSteeringWheel@@UAEPAXI@Z

// 0x6730a0 target: ??_GCTaskComplexGetOnBoatSeat@@UAEPAXI@Z

// 0x673460 target: ??_GCTaskSimpleWaitUntilPedIsOutCar@@UAEPAXI@Z

// 0x6734d0 target: ??_GCTaskSimpleWaitUntilPedIsInCar@@UAEPAXI@Z

// 0x673540
CTask* CTaskSimpleCarJumpOut::Clone() { return new CTaskSimpleCarJumpOut(field_10, m_door, field_20); }

// the jump out: the ped's +0x4dc slides by the decaying start speed until the anim is far enough;
// in the vehicle: the anim started (0x671b90), and past the anim time for the vehicle kind the ped is
// set out (heading from the vehicle, flipped when upside down; its speed; an automobile's door one
// state further), else (automobile) slot 28 with the anim; out of it: the jump-out flags of an automobile

// 0x6743e0
bool CTaskSimpleCarJumpOut::ProcessPed(CPed* p) {
    if (m_finishedAnim || !field_10)
        return true;
    CPed* ped = p;
    CVehicle* veh = field_10;
    CAnimBlendAssociation* a = field_c;
    if (!a || (a->currentTime < 0.73333335f && (veh->m_nVehicleType == 9 || veh->m_nVehicleSubType == 2)) || (a->currentTime < 0.44999998807907104 && veh->m_nVehicleType == 0)) {
        float k = (float)pow(0.9599999785423279, (double)gTimeStep);
        m_initialVehSpeed = k * m_initialVehSpeed;
        ped->m_fAnimMovingShiftLocalY += m_initialVehSpeed * gTimeStep;
    }
    if (!(ped->m_nPedFlags & 0x100)) {
        veh = field_10;
        if (veh && veh->m_nVehicleType == 0) {
            ped->m_pedIK.m_flags |= 8;
            ped->m_nThirdPedFlags |= 0x100000;
        }
        return field_c == 0;
    }
    a = field_c;
    if (!a) {
        StartJumpOutAnim(ped);
        return false;
    }
    veh = field_10;
    int type = veh->m_nVehicleType;
    float k = 0.07f;
    if (type == 9 || veh->m_nVehicleSubType == 2)
        k = 0.35f;
    else if (veh->m_nVehicleSubType == 4)
        k = 0.15f;
    float t = a->currentTime;
    if (k < t) {
        CTaskSimpleCarSetPedOut out(veh, m_door, true);
        out.field_14 = ((char*)&field_1c)[0];
        out.field_15 = ((char*)&field_1c)[1];
        out.ProcessPed(ped);
        CCarEnterExit::RemoveCarSitAnim(ped);
        CVehicle* v = field_10;
        float h;
        if (v->m_matrix->at.z < 0.0f)
            h = LimitAngle((float)(v->GetHeading() + 3.1415927410125732));
        else
            h = v->GetHeading();
        ped->m_fAimingRotation = h;
        ped->SetHeading(ped->m_fCurrentRotation = ped->m_fAimingRotation);
        v = field_10;
        ((int*)(&ped->m_vecMoveSpeed.x))[0] = ((int*)(&v->m_vecMoveSpeed.x))[0];
        ((int*)(&ped->m_vecMoveSpeed.x))[1] = ((int*)(&v->m_vecMoveSpeed.x))[1];
        ((int*)(&ped->m_vecMoveSpeed.x))[2] = ((int*)(&v->m_vecMoveSpeed.x))[2];
        ped->m_nSecondPedFlags |= 0x80000000;
        ped->m_ignoredCollisionEntity = (CEntity*)(intptr_t)field_10;
        veh = field_10;
        if (veh->m_nVehicleType == 0) {
            CDamageManager* dm = &((CAutomobile*)veh)->m_damageManager;
            int st = dm->GetDoorStatus_Component(m_door);
            if (!st || (&((CAutomobile*)field_10)->m_damageManager)->GetDoorStatus_Component(m_door) == 2) {
                st = (&((CAutomobile*)field_10)->m_damageManager)->GetDoorStatus_Component(m_door);
                (&((CAutomobile*)field_10)->m_damageManager)->SetDoorStatus_Component(m_door, st + 1);
            }
        }
        return false;
    }
    if (type == 0) {
        int group, anim;
        ComputeAnimID(&group, &anim);
        float at = field_c->currentTime;
        field_10->ProcessOpenDoor(ped, m_door, group, anim, at);
    }
    return false;
}

// aborted urgently (priority 2): its anim (+0xc) blends out at -1000 and the vehicle (slot 28) gets
// the close-door anim for the door at full progress

// 0x670970
bool CTaskSimpleCarCloseDoorFromOutside::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (priority == 2) {
        if (m_anim)
            m_anim->blendDelta = -1000.0f;
        if (m_veh) {
            int group;
            GetAnimIds_66b610(&group, &priority);
            m_veh->ProcessOpenDoor(ped, m_door, group, priority, 1.0f);
        }
        return true;
    }
    return false;
}

// 0x66eaf0
CTask* CTaskSimpleCarAlign::Clone() {
    return new CTaskSimpleCarAlign(m_veh, &m_doorPos, this->m_door,
                                   this->m_lineUpTask);
}

// the align anim: 0x15f / 0x161 at doors 10 / 11, 0x160 / 0x162 at the others, the second when the door
// is more than 4.4 above the ped (blend 4.0); its end calls 0x66adc0

// 0x670300
void CTaskSimpleCarAlign::StartAnim_670300(CPed* ped) {
    CVector door;
    CCarEnterExit::GetPositionToOpenCarDoor(&door, m_veh, m_door);
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dz = door.z - pos->z;
    if (dz < 0.0f)
        dz = 0.0f;
    int anim;
    if (m_door == 10 || m_door == 0xb) {
        if (dz > 4.4f)
            anim = 0x161;
        else
            anim = 0x15f;
    } else {
        if (dz > 4.4f)
            anim = 0x162;
        else
            anim = 0x160;
    }
    int group = gVehicleAnimGroups[m_veh->m_pHandlingData[0xde]].GetDoorAnimIndex(anim);
    m_anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 4.0f);
    m_anim->SetFinishCallback(AlignAnimFinished, this);
}

// the pick-up anim: doors 10 / 11 0x15f (bike leaning right.z > 0) else 0x161; others 0x162
// (right.z >= 0) else 0x160 (blend 8.0); its end calls 0x66b2f0

// 0x6706d0
void CTaskSimplePickUpBike::StartAnim_6706d0(CPed* ped) {
    int animGroup;
    int animID;
    if (m_targetDoor == 10 || m_targetDoor == 0xb) {
        if (m_veh->m_matrix->right.z > 0.0f)
            animID = 0x15f;
        else
            animID = 0x161;
    } else {
        if (m_veh->m_matrix->right.z < 0.0f)
            animID = 0x160;
        else
            animID = 0x162;
    }
    animGroup = gVehicleAnimGroups[m_veh->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(animID);
    CAnimBlendAssociation* a = CAnimManager::BlendAnimation(ped->m_rwObject, animGroup, animID, 8.0f);
    m_anim = a;
    a->SetFinishCallback(PickUpAnimFinished, this);
}

static inline int AnimGroupIndex_670c(CVehicle* veh) {
    return veh->m_pHandlingData[0xde];
}

// the get-in anim by door (8: 0x168, 9: 0x16a, 10: 0x167, 11: 0x169, 0x12: 0x16b); group 0x6b at door
// 10 becomes 0x58 when slot 37 (door 10) or not slot 35 (door); blend 4.0, its end calls 0x66b830

// 0x670c80
void CTaskSimpleCarGetIn::StartAnim_670c80(CPed* ped) {
    int animID;
    int animGroup = 0;
    switch (m_door) {
        case 10: animID = 0x167; break;
        case 0xb: animID = 0x169; break;
        case 8: animID = 0x168; break;
        case 9: animID = 0x16a; break;
        case 0x12: animID = 0x16b; break;
        default: break;
    }
    animGroup = gVehicleAnimGroups[AnimGroupIndex_670c(m_veh)].GetDoorAnimIndex(animID);
    if (animGroup == 0x6b && m_door == 10) {
        if (m_veh->IsDoorMissingU32(10) || !m_veh->IsDoorClosedU32(m_door))
            animGroup = 0x58;
    }
    m_anim = CAnimManager::BlendAnimation(ped->m_rwObject, animGroup, animID, 4.0f);
    m_anim->SetFinishCallback(GetInAnimFinished, this);
}

// a copy; the three flags copied even when the allocation failed (sic)

// 0x66f190
CTask* CTaskSimpleCarSetPedInAsDriver::Clone() {
    CTaskSimpleCarSetPedInAsDriver* t = new CTaskSimpleCarSetPedInAsDriver(m_pTargetVehicle, m_pUtility);
    t->m_bWarpingInToCar = m_bWarpingInToCar;
    t->m_nDoorFlagsToClear = m_nDoorFlagsToClear;
    t->m_nNumGettingInToClear = m_nNumGettingInToClear;
    return t;
}

// done when the anim finished (+0x8) or the vehicle is gone; first call: the ped turned and the anim
// started

// 0x673d00
bool CTaskSimpleCarAlign::ProcessPed(CPed* p) {
    if (anim_finished)
        return true;
    if (!m_veh)
        return true;
    if (!this->m_anim) {
        TurnPed_66ac30(p);
        StartAnim_670300(p);
    }
    return false;
}

// done when the anim finished or the bike is gone; the anim started on the first call; past 0.4667 s
// into anims 0x15f..0x162 the bike gets +0x614 bit 3 (picked up), unless it has it already

// 0x673f40
bool CTaskSimplePickUpBike::ProcessPed(CPed* p) {
    if (m_hasAnimFinished)
        return true;
    if (!m_veh)
        return true;
    if (!m_anim)
        StartAnim_6706d0(p);
    CVehicle* veh = m_veh;
    if (((CBike*)veh)->m_bikeFlags & 8)
        return false;
    CAnimBlendAssociation* a = m_anim;
    if (!a)
        return false;
    short id = a->animId;
    if (id == 0x15f || id == 0x160) {
        if (a->currentTime > 0.4667f) {
            ((CBike*)m_veh)->m_bikeFlags |= 8;
            return false;
        }
    }
    if (id == 0x161 || id == 0x162) {
        if (a->currentTime > 0.4667f)
            ((CBike*)m_veh)->m_bikeFlags |= 8;
    }
    return false;
}

// done when the vehicle is gone, or when the anim finished: 0x602760(0) on the ped, and with cheat
// 0x9e0c8c a player's vehicle gets +0x40 bits 0x800000 / 0x40000 and loses +0x42a bit 5; the anim
// started on the first call; a BMX (subtype 10) is pushed along its up vector (mass * 0.01 * time
// step) during anims 0x167..0x16a after 1/3 s

// 0x674180
bool CTaskSimpleCarGetIn::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!m_veh)
        return true;
    if (m_finished) {
        ped->RemoveWeaponWhenEnteringVehicle(0);
        if (gCheatActive[52] && ped->IsPlayer() && m_veh) {
            m_veh->m_physicalFlags |= 0x800000; // m_veh: the car
            m_veh->m_physicalFlags |= 0x40000;
            m_veh->m_vehicleFlagBytes[2] &= 0xdf;
        }
        return true;
    }
    if (!m_anim)
        StartAnim_670c80(ped);
    if (m_veh->m_nVehicleSubType == 10 && m_anim && (m_anim->flags & 1)) {
        short id = m_anim->animId;
        if ((id == 0x167 || id == 0x168 || id == 0x169 || id == 0x16a) && m_anim->currentTime > gBmxPushoffStartFrame / 30.0) {
            float f = m_veh->m_mass * gBmxPushoffForceMult * gTimeStep;
            CMatrix* m = m_veh->m_matrix;
            CVector force;
            force.x = m->up.x * f;
            force.y = m->up.y * f;
            force.z = m->up.z * f;
            ((CPhysical*)m_veh)->ApplyMoveForce(force);
        }
    }
    return false;
}

static inline CVehicleAnimGroup* VehAnimGroup_66c(CVehicle* veh) {
    return &gVehicleAnimGroups[veh->m_pHandlingData[0xde]];
}
// the vehicle's door anim (slot 28): ped, door, group, anim, progress
static inline void DoorAnim_66c(CVehicle* veh, CPed* ped, int door, int group, int anim, float t) {
    veh->ProcessOpenDoor(ped, door, group, anim, t);
}
// an automobile's door one state further when closed (0) or shut (2)
static inline void NextDoorState_66c(CVehicle* veh, int door) {
    CDamageManager* dm = &((CAutomobile*)veh)->m_damageManager;
    if (!dm->GetDoorStatus_Component(door) || dm->GetDoorStatus_Component(door) == 2)
        dm->SetDoorStatus_Component(door, dm->GetDoorStatus_Component(door) + 1);
}

// 0x66c290
CTaskSimpleCarGetOut::CTaskSimpleCarGetOut(CVehicle* veh, int door, CLineUp* a) {
    anim_finished = 0;
    field_9 = 0;
    field_c = 0;
    upside_down = 0;
    m_veh = veh;
    m_door = door;
    m_taskLineUp = a;
    if (veh)
        veh->RegisterReference((CEntity**)&m_veh);
}

// 0x66c310
CTaskSimpleCarGetOut::~CTaskSimpleCarGetOut() {
    if (m_veh)
        m_veh->CleanUpOldReference((CEntity**)&m_veh);
    if (field_c)
        field_c->SetFinishCallback((AnimCallback)DefaultAnimCB, 0);
}

// in the vehicle until the anim blends in; then lined up with the vehicle (0x677940)

// 0x66c3b0
bool CTaskSimpleCarGetOut::SetPedPosition(void* p) {
    CAnimBlendAssociation* a = field_c;
    if (a && a->blendAmount != 0.0f) {
        m_taskLineUp->ProcessPed((CPed*)p, m_veh, (void*)a);
        return true;
    }
    ((CPed*)p)->SetPositionInVehicle();
    return true;
}

// the get-out anim: an upside-down automobile (+0x10, unless the vehicle's right.z is past +-0.5 for
// the door's side) uses 0x6c (doors 10/11) / 0x6d (8/9) of group 0; else 0x175..0x178 by door

// 0x66c3f0
void CTaskSimpleCarGetOut::GetAnimIds_66c3f0(int* group, int* anim) {
    if (m_veh->m_nVehicleType == 0) {
        CUpsideDownCarCheck check;
        upside_down = check.IsCarUpsideDown(m_veh) != 0;
    }
    if (upside_down) {
        if (m_door == 10 || m_door == 11) {
            if (((CEntity*)m_veh)->m_matrix->right.z < -0.5f)
                upside_down = 0;
        } else if (((CEntity*)m_veh)->m_matrix->right.z > 0.5f)
            upside_down = 0;
    }
    if (upside_down) {
        int* g = group;
        int* a = anim;
        switch (m_door) {
            case 10:
            case 11:
                *a = 0x6c;
                *g = 0;
                return;
            case 8:
            case 9:
                *a = 0x6d;
                break;
        }
        *g = 0;
        return;
    }
    int* pAnim = anim;
    switch (m_door) {
        case 10: *pAnim = 0x175; break;
        case 11: *pAnim = 0x177; break;
        case 8: *pAnim = 0x176; break;
        case 9: *pAnim = 0x178; break;
    }
    int animID = *pAnim;
    CVehicle* v = m_veh;
    *group = VehAnimGroup_66c(v)->GetDoorAnimIndex(animID);
}

// done when the vehicle is gone, or when the anim finished (with cheat 0x9e0c8c a player's vehicle
// loses +0x40 bits 0x800000 / 0x40000 and gets +0x42a bit 5: the reverse of CTaskSimpleCarGetIn's);
// the first call starts the anim, places the ped in its seat, restores its weapon and records
// whether the door was shut (0x6754f0); then the ped gets +0x46c bit 0x2000 once the anim is fully
// blended in, and the vehicle's slot 28 follows the door anim unless the vehicle is upside down

// 0x6742f0
bool CTaskSimpleCarGetOut::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!m_veh)
        return true;
    if (anim_finished) {
        if (gCheatActive[52] && ped->IsPlayer() && m_veh) {
            m_veh->m_physicalFlags &= ~0x800000u; // m_veh: the vehicle
            m_veh->m_physicalFlags &= ~0x40000u;
            m_veh->m_vehicleFlagBytes[2] |= 0x20;
        }
        return true;
    }
    if (!field_c) {
        StartAnim_671a10(ped);
        ped->SetPositionInVehicle();
        ped->RestoreSavedWeapon();
        field_9 = CCarEnterExit::CarHasDoorToOpen(m_veh, m_door);
        return false;
    }
    if (field_c->blendAmount == 1.0f)
        ped->m_nPedFlags |= 0x2000;
    if (field_9 && !upside_down) {
        int anim, group;
        GetAnimIds_66c3f0(&group, &anim);
        m_veh->ProcessOpenDoor(ped, m_door, group, field_c->animId, field_c->currentTime);
    }
    return false;
}

// aborted urgently: the anim blends out at -1000; on events 0x21 / 0x42 while out of the vehicle
// with an anim: blend out at -2 and finished

// 0x66c5d0
bool CTaskSimpleCarJumpOut::MakeAbortable(CPed* p, int priority, CEvent* e) {
    if (priority == 2) {
        if (field_c)
            field_c->blendDelta = -1000.0f;
        return true;
    }
    CEvent* ev = e;
    if (priority == 1 && ev && (ev->GetEventType() == 0x21 || ev->GetEventType() == 0x42) && field_c && !(p->m_nPedFlags & 0x100)) {
        field_c->blendDelta = -2.0f;
        m_finishedAnim = 1;
        return true;
    }
    return false;
}

// 0x66c800
CTaskSimpleCarForcePedOut::CTaskSimpleCarForcePedOut(CVehicle* veh, int door) {
    m_Veh = veh;
    m_Door = door;
    if (veh)
        veh->RegisterReference((CEntity**)&m_Veh);
}

// the ped placed clear of the vehicle unless someone still sits on the door's seats

// 0x66c8e0
bool CTaskSimpleCarForcePedOut::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!m_Veh)
        return true;
    if (m_Veh->IsDriver(ped)) {
        ped->PlaceClearOfVehicle(m_Door, m_Veh, true);
        return true;
    }
    unsigned char mask = CCarEnterExit::ComputeOppositeDoorFlag(m_Veh, m_Door, false);
    CVehicle* veh = m_Veh;
    CPed* waitForPed = 0;
    if (veh->m_nGettingOutFlags & mask) {
        if (veh->m_driver)
            waitForPed = veh->m_driver;
        else {
            int n = ComputePassengerIndexFromCarDoor(veh, m_Door);
            for (int i = 0; i < n; i++) {
                if (m_Veh->m_passengers[i]) {
                    waitForPed = m_Veh->m_passengers[i];
                    break;
                }
            }
        }
        if (waitForPed != 0)
            return false;
    }
    ped->PlaceClearOfVehicle(m_Door, m_Veh, true);
    return true;
}

// 0x66d1d0
void CTaskSimpleCarSlowDragPedOut::GetAnimIds_66d1d0(int* group, int* anim) {
    switch (m_TargetDoor) {
        case 10:
        case 11: *anim = 0x16c; break;
        case 8:
        case 9: *anim = 0x16d; break;
        case 0x12: *anim = 0x16e; break;
    }
    int animID = *anim;
    *group = gVehicleAnimGroups[m_Vehicle->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(animID);
}

// the drag anim finished: the door anim at its end, an automobile's door one state further

// 0x66d250
void SlowDragAnimFinished_66d250(CAnimBlendAssociation* assoc, void* p1) {
    CTaskSimpleCarSlowDragPedOut* t = (CTaskSimpleCarSlowDragPedOut*)p1;
    t->m_bAnimFinished = 1;
    t->m_AnimAssoc = 0;
    if (t->m_Vehicle) {
        int group, anim;
        t->GetAnimIds_66d1d0(&group, &anim);
        DoorAnim_66c(t->m_Vehicle, 0, t->m_TargetDoor, group, anim, 1.0f);
    }
    if (t->m_Vehicle && t->m_Vehicle->m_nVehicleType == 0) {
        if (!((CAutomobile*)t->m_Vehicle)->m_damageManager.GetDoorStatus_Component(t->m_TargetDoor) ||
            ((CAutomobile*)t->m_Vehicle)->m_damageManager.GetDoorStatus_Component(t->m_TargetDoor) == 2)
            ((CAutomobile*)t->m_Vehicle)->m_damageManager.SetDoorStatus_Component(
                t->m_TargetDoor, ((CAutomobile*)t->m_Vehicle)->m_damageManager.GetDoorStatus_Component(t->m_TargetDoor) + 1);
    }
}

// 0x66d300
CTaskSimpleCarSlowBeDraggedOut::CTaskSimpleCarSlowBeDraggedOut(CVehicle* veh, int door, CLineUp* a, bool b) {
    anim_finished = 0;
    field_c = 0;
    field_10 = veh;
    m_Door = door;
    m_IsDraggedBySelf = b;
    field_19 = 0;
    m_LineUpUtility = a;
    if (veh)
        veh->RegisterReference((CEntity**)&field_10);
}

// 0x66d400
void CTaskSimpleCarSlowBeDraggedOut::GetAnimIds_66d400(int* group, int* anim) {
    switch (m_Door) {
        case 10:
        case 11: *anim = 0x17a; break;
        case 8:
        case 9: *anim = 0x17b; break;
    }
    *group = gVehicleAnimGroups[field_10->m_pHandlingData[0xde]].GetDoorAnimIndex(*anim);
}

// 0x66d490
__forceinline CTaskSimpleCarSetPedSlowDraggedOut::CTaskSimpleCarSetPedSlowDraggedOut(CVehicle* veh, int door) {
    field_8 = veh;
    field_c = door;
    if (veh)
        veh->RegisterReference((CEntity**)&field_8);
}

// 0x66d570
CTaskComplexCarSlowBeDraggedOut::CTaskComplexCarSlowBeDraggedOut(CVehicle* a0, int a1, char a2) {
    m_Vehicle = a0;
    m_Door = a1;
    m_IsDraggedBySelf = a2;
    field_18 = 0;
    if (m_Vehicle)
        m_Vehicle->RegisterReference((CEntity**)&m_Vehicle);
}

// 0x66d600 target: ?SetDriveTarget@CTaskComplexCarSlowBeDraggedOut@@QAEXPAVCPed@@@Z
__declspec(noinline) void CTaskComplexCarSlowBeDraggedOut::SetDriveTarget(CPed* ped) {
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    field_18 = new CDriveTarget(&zero, 0, 0, m_Door);
}

// the driver's door: status 9 (+0x36) for a player's vehicle, else 4

// 0x66d680 target: ?PrepareVehicleForPedExit@CTaskComplexCarSlowBeDraggedOut@@QAEXPAVCPed@@@Z
__declspec(noinline) void CTaskComplexCarSlowBeDraggedOut::PrepareVehicleForPedExit(CPed* ped) {
    if (m_Door == 10) {
        if (m_Vehicle->m_driver && m_Vehicle->m_driver->IsPlayer())
            m_Vehicle->m_status = 9;
        else
            m_Vehicle->m_status = 4;
    }
}

// 0x66d6d0 target: ?PreparePedForVehicleExit@CTaskComplexCarSlowBeDraggedOut@@QAEXPAVCPed@@@Z
__declspec(noinline) void CTaskComplexCarSlowBeDraggedOut::PreparePedForVehicleExit(CPed* ped) {
    // heading as the original does it: SetRotateXYZ(0, 0, h) zeroes the matrix's position, which is added back
    float heading = ped->m_fCurrentRotation;
    if (ped->m_matrix) {
        CVector keep = ped->m_matrix->pos;
        ped->m_matrix->SetRotateXYZ(0.0f, 0.0f, heading);
        CVector& pos = ped->m_matrix->pos;
        pos.x += keep.x;
        pos.y += keep.y;
        pos.z = keep.z + pos.z;
    } else
        ped->m_placement.heading = heading;
    ped->SetPedState(0);
}

// the subtask of a type: leave the car by the anim group's door (0x2c0), get up (0xce), set out
// (0x330), be dragged out (0x337); none for the others

// 0x66d860
CTask* CTaskComplexCarSlowBeDraggedOutAndStandUp::CreateSubTask_66d860(int type, CPed* ped) {
    CTask* result = 0;
    switch (type) {
        case 0x337:
            result = new CTaskComplexCarSlowBeDraggedOut(field_c, field_10, 0);
            break;
        case 0xce:
            result = new CTaskComplexGetUpAndStandStill;
            break;
        case 0x2c0: {
            int g = field_c->m_pHandlingData[0xde] + 88;
            if (g == 0x67)
                result = new CTaskComplexLeaveCar(ped->m_pVehicle, 8, 0, 0, 1);
            else if (g == 0x70)
                result = new CTaskComplexLeaveCar(ped->m_pVehicle, 10, 0, 0, 1);
            else if (field_10 == 8 && g == 0x68)
                result = new CTaskComplexLeaveCar(ped->m_pVehicle, 8, 0, 0, 1);
            break;
        }
        case 0x330:
            result = new CTaskSimpleCarSetPedOut(ped->m_pVehicle, field_10, true);
            break;
        case 0x516:
            return 0;
    }
    return result;
}

// after being dragged out: get up while alive (health > 0), else a death event

// 0x66da30
CTask* CTaskComplexCarSlowBeDraggedOutAndStandUp::CreateNextSubTask(CPed* p) {
    CTask* result = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x337:
            if (!p->IsAlive() || p->m_fHealth <= 0.0f) {
                CEventDeath ev(false);
                p->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
                result = CreateSubTask_66d860(0x516, p);
            } else {
                result = CreateSubTask_66d860(0xce, p);
            }
            break;
        case 0xce:
            p->IsPlayer();
            result = CreateSubTask_66d860(0x516, p);
            break;
        case 0x330:
            result = CreateSubTask_66d860(0x516, p);
            break;
        case 0x2c0:
            result = CreateSubTask_66d860(0x516, p);
            break;
    }
    return result;
}

// the player's vehicle sound / the driver's 0x5fba70; an anim group 0x67 / 0x70 (0x68 at door 8)
// leaves the car; else the vehicle's door sound and the drag

// 0x66db50
CTask* CTaskComplexCarSlowBeDraggedOutAndStandUp::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (ped == (CPed*)FindPlayerPed(0)) {
        if (ped->m_pVehicle)
            ped->m_pVehicle->GetVehicleAudio().PlayerAboutToExitVehicleAsDriver();
    } else if (ped->m_pVehicle->m_driver == ped)
        ped->SetRadioStation();
    if (ped->m_pVehicle && ped->m_pVehicle->m_pHandlingData[0xde] + 88 == 0x67)
        return CreateSubTask_66d860(0x2c0, ped);
    if (ped->m_pVehicle && ped->m_pVehicle->m_pHandlingData[0xde] + 88 == 0x70)
        return CreateSubTask_66d860(0x2c0, ped);
    if (ped->m_pVehicle && field_10 == 8 && ped->m_pVehicle->m_pHandlingData[0xde] + 88 == 0x68)
        return CreateSubTask_66d860(0x2c0, ped);
    switch (ped->m_pVehicle->m_pHandlingData[0xde]) {
        case 0:
        case 13:
        case 14:
        case 18:
        case 19:
        case 22:
        case 23:
        case 28:
            if (field_10 == 10)
                ped->m_audio.AddAudioEvent(0x45, 0.0f, 1.0f, 0, 0, 0, 0);
            else if (field_10 == 8)
                ped->m_audio.AddAudioEvent(0x46, 0.0f, 1.0f, 0, 0, 0, 0);
            break;
        case 1:
            ped->m_audio.AddAudioEvent(0x47, 0.0f, 1.0f, 0, 0, 0, 0);
            break;
        case 17:
            ped->m_audio.AddAudioEvent(0x49, 0.0f, 1.0f, 0, 0, 0, 0);
            break;
    }
    return CreateSubTask_66d860(0x337, ped);
}

// 0x66ddf0
CTaskSimpleBikeJacked::~CTaskSimpleBikeJacked() {
    if (m_vehicle)
        m_vehicle->CleanUpOldReference((CEntity**)&m_vehicle);
    if (m_jacker)
        m_jacker->CleanUpOldReference((CEntity**)&m_jacker);
    delete m_taskUtilityLineUpPedWithCar;
    if (field_c)
        field_c->SetFinishCallback((AnimCallback)DefaultAnimCB, 0);
}

// 0x66dec0
bool CTaskSimpleBikeJacked::SetPedPosition(void* p) {
    CPed* ped = (CPed*)p;
    if (ped->m_pVehicle && (ped->m_nPedFlags & 0x100))
        ped->SetPositionInVehicle();
    return true;
}

// 0x66df20
CTaskSimpleCarFallOut::CTaskSimpleCarFallOut(CVehicle* veh, int door, CLineUp* a) {
    m_HasFinished = 0;
    m_Anim = 0;
    field_10 = veh;
    m_Door = door;
    m_LineUpUtility = a;
    if (veh)
        veh->RegisterReference((CEntity**)&field_10);
}

// 0x66e000
bool CTaskSimpleCarFallOut::SetPedPosition(void* p) {
    if (field_10) {
        if (!m_HasFinished && (!m_Anim || m_Anim->blendAmount == 0.0f)) {
            ((CPed*)p)->SetPositionInVehicle();
            return true;
        }
        m_LineUpUtility->ProcessPed((CPed*)p, field_10, (void*)m_Anim);
    }
    return true;
}

// 0x66e050
void CTaskSimpleCarFallOut::GetAnimIds_66e050(int* group, int* anim) {
    if (m_Door == 10 || m_Door == 11)
        *anim = 0x183;
    else
        *anim = 0x184;
    *group = gVehicleAnimGroups[field_10->m_pHandlingData[0xde]].GetDoorAnimIndex(*anim);
}

// 0x66e0b0
void FallOutAnimFinished_66e0b0(CAnimBlendAssociation* assoc, void* p1) {
    CTaskSimpleCarFallOut* t = (CTaskSimpleCarFallOut*)p1;
    CVehicle* veh = t->field_10;
    t->m_HasFinished = 1;
    t->m_Anim = 0;
    if (veh && veh->m_nVehicleType == 0)
        NextDoorState_66c(veh, t->m_Door);
}

// 0x66e110
CTaskSimpleSetPedAsAutoDriver::CTaskSimpleSetPedAsAutoDriver(CVehicle* veh) {
    field_8 = veh;
    if (veh)
        veh->RegisterReference((CEntity**)&field_8);
}

// 0x66e190
CTaskSimpleSetPedAsAutoDriver::~CTaskSimpleSetPedAsAutoDriver() {
    if (field_8)
        field_8->CleanUpOldReference((CEntity**)&field_8);
}

// the vehicle joins the road system: status 3 (+0x36), +0x3ba = 1, +0x3d0 = 10, +0x428 bit 4 as
// !(+0x42d bit 1)

// 0x66e1f0
bool CTaskSimpleSetPedAsAutoDriver::ProcessPed(CPed* p) {
    JoinCarWithRoadSystem(field_8);
    CVehicle* v = field_8;
    v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
    field_8->m_autoPilot.m_nCarMission = 1;
    field_8->m_autoPilot.m_nCruiseSpeed = 10;
    v = field_8;
    if (!(v->m_vehicleLowerFlagBytes[1] & 2))
        v->m_vehicleFlagBytes[0] |= 0x10;
    else
        v->m_vehicleFlagBytes[0] &= 0xef;
    return true;
}

// 0x66e250
CTaskComplexGoToBoatSteeringWheel::CTaskComplexGoToBoatSteeringWheel(CVehicle* veh) {
    m_Vehicle = veh;
    m_bAchievedPoint = 0;
    m_FirstSubTaskStartTime = 0;
    if (veh)
        veh->RegisterReference((CEntity**)&m_Vehicle);
}

// the boat's seat position (model info +0x5c; +0x30 further for non-type-5 infos) in the world

// 0x66e320
void CTaskComplexGoToBoatSteeringWheel::GetWheelPosition() {
    CVehicle* veh = m_Vehicle;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[veh->m_modelIndex];
    CVector* seat = mi->m_nVehicleType == 5 ? mi->m_pVehicleStruct->m_avDummyPos : &mi->m_pVehicleStruct->m_avDummyPos[4];
    CVector r;
    CVector v = *seat;
    v = *Multiply3x3_MV(&r, ((CEntity*)m_Vehicle)->m_matrix, &v);
    CEntity* e = (CEntity*)m_Vehicle;
    CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    v.x = v.x + pos->x;
    v.y = pos->y + v.y;
    v.z = pos->z + v.z;
    m_TargetPos = v;
}

// 0x66e3c0
CTaskComplexGetOnBoatSeat::CTaskComplexGetOnBoatSeat(CVehicle* veh) {
    field_c = veh;
    if (veh)
        veh->RegisterReference((CEntity**)&field_c);
}

// the sit-down anim: 0x3c when the handling has +0xcc bit 10, else 0x51 (group 0)

// 0x66e4d0
CTask* CTaskComplexGetOnBoatSeat::CreateFirstSubTask(CPed* p) {
    if (field_c->m_pHandling->m_nModelFlags & 0x400)
        return new CTaskSimpleRunAnim(0, 0x3c, 1.0f, 0);
    return new CTaskSimpleRunAnim(0, 0x51, 1.0f, 0);
}

// 0x66e5a0
CTaskSimpleCreateCarAndGetIn::CTaskSimpleCreateCarAndGetIn(CVector* pos, int model)
    : m_Pos(*pos), m_nModel(model), m_CreatedVeh(0) {}

// done when the ped is out of its vehicle; first call: stand still once, heading to the position

// 0x66e700
bool CTaskSimpleWaitUntilPedIsOutCar::ProcessPed(CPed* p) {
    if (!m_PedToWaitFor)
        return true;
    if (field_c) {
        field_c = 0;
        CTaskSimpleStandStill stand(0, false, false, 8.0f);
        CPed* ped = p;
        stand.ProcessPed(ped);
        float heading = GetRadianAngleBetweenPoints(m_Pos.x, m_Pos.y, 0.0f, 0.0f);
        heading = LimitAngle(heading);
        ped->m_fAimingRotation = heading;
    }
    bool inVehicle = ((unsigned char)(~(m_PedToWaitFor->m_nPedFlags >> 8)) & 1) != 0;
    return inVehicle;
}

// 0x66e7e0
CTaskSimpleWaitUntilPedIsInCar::CTaskSimpleWaitUntilPedIsInCar(CPed* ped) {
    m_pedToWaitFor = ped;
    got_in = 0;
    if (ped)
        ped->RegisterReference((CEntity**)&m_pedToWaitFor);
}

// standing (move state 1) until the ped is in (task 0x320 seen, or it is in a vehicle); done when it
// is gone, or not getting in (0x327) and not a player with +0x478 bit 3

// 0x66e8c0
bool CTaskSimpleWaitUntilPedIsInCar::ProcessPed(CPed* p) {
    bool inVehicle;
    p->SetMoveState(1);
    if (!m_pedToWaitFor)
        return true;
    if (FindTask_66c(m_pedToWaitFor->m_intelligence, 0x320)) {
        got_in = 1;
        inVehicle = ((m_pedToWaitFor->m_nPedFlags >> 8) & 1) != 0;
        return inVehicle;
    }
    if (got_in)
        return true;
    if (FindTask_66c(m_pedToWaitFor->m_intelligence, 0x327))
        return true;
    if (!m_pedToWaitFor->IsPlayer() && (m_pedToWaitFor->m_nFourthPedFlags & 8))
        return true;
    inVehicle = ((m_pedToWaitFor->m_nPedFlags >> 8) & 1) != 0;
    return inVehicle;
}

// the ped's line for a vehicle by its sound category (0: 0x76, else 0x77); true when it said one

// 0x66e960
bool SayVehicleEntryLine(CPed* ped, CVehicle* veh, int a) {
    short result;
    if ((short)veh->GetVehicleAudio().GetVehicleSoundCategory() == 0)
        result = ped->Say(0x76, a, 1.0f, 0, 0, 0);
    else
        result = ped->Say(0x77, a, 1.0f, 0, 0, 0);
    bool ok = result != -1;
    return ok;
}

// likewise for the other ped's vehicle: category 1: 0x79; 0: 0x7a / 0x7b by the other's speech
// slot 7; others 0x7c

// 0x66e9c0
bool SayJacking(CPed* ped, CPed* other, CVehicle* veh, int a) {
    short result;
    if ((short)veh->GetVehicleAudio().GetVehicleSoundCategory() == 1)
        result = ped->Say(0x79, a, 1.0f, 0, 0, 0);
    else if ((short)veh->GetVehicleAudio().GetVehicleSoundCategory() == 0) {
        if (other->m_speechAudio.IsPedFemaleForAudio())
            result = ped->Say(0x7a, a, 1.0f, 0, 0, 0);
        else
            result = ped->Say(0x7b, a, 1.0f, 0, 0, 0);
    } else
        result = ped->Say(0x7c, a, 1.0f, 0, 0, 0);
    bool ok = result != -1;
    return ok;
}

// ---- ProcessPed of the drag / fall-out family ----

// the ped dragged out says its line (by the vehicle's sound category; the order of the two tries is
// random) unless the vehicle is of type 0xf / 0x18 (or 0x10 at the door 8); then the vehicle's door
// anim (slot 28) follows the anim's progress

// 0x6746e0
bool CTaskSimpleCarSlowDragPedOut::ProcessPed(CPed* p) {
    if (m_bAnimFinished)
        return true;
    if (!m_Vehicle)
        return true;
    int g = m_Vehicle->m_pHandlingData[0xde] + 88; // the vehicle's ped anim group
    if (g == 0x67)
        return true;
    if (g == 0x70)
        return true;
    if (m_TargetDoor == 8 && g == 0x68)
        return true;
    CPed* ped = p;
    if (!m_AnimAssoc) {
        StartAnim_671df0(ped);
        if (m_Vehicle) {
            CPed* other;
            if (m_TargetDoor == 10)
                other = m_Vehicle->m_driver;
            else
                other = m_Vehicle->m_passengers[ComputePassengerIndexFromCarDoor(m_Vehicle, m_TargetDoor)];
            if (other) {
                if ((rand() & 0x3ff) > 0x200) {
                    if (!SayJacking(ped, other, m_Vehicle, 0))
                        SayVehicleEntryLine(other, m_Vehicle, 0);
                } else {
                    if (!SayVehicleEntryLine(other, m_Vehicle, 0))
                        SayJacking(ped, other, m_Vehicle, 0);
                }
            }
        }
    }
    int group;
    int anim;
    GetAnimIds_66d1d0(&group, &anim);
    m_Vehicle->ProcessOpenDoor(ped, m_TargetDoor, group, anim, m_AnimAssoc->currentTime);
    return false;
}

// the ped's anim (+0xc) done: it starts (flag +0x19: anim 0x27 else 0x24, blended in at 1000) unless
// either already runs; once running and the ped is not mid-anim (+0x46c bit 8 set) the anim's
// progress > 1.7 marks the drag target (+0x1c) as 2 and the vehicle's door anim follows

// 0x674800
bool CTaskSimpleCarSlowBeDraggedOut::ProcessPed(CPed* p) {
    if (!field_10)
        return true;
    if (anim_finished) {
        CPed* ped = p;
        if (GetAssociation(ped->m_rwObject, 0x27) || GetAssociation(ped->m_rwObject, 0x24))
            return true;
        if (field_19) {
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x27, 1000.0f);
            return false;
        }
        CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x24, 1000.0f);
        return false;
    }
    if (!field_c) {
        StartAnim_672040(p);
        return false;
    }
    if (p->m_nPedFlags & 0x100) {
        if (field_c->currentTime > 1.7000000476837158)
            m_LineUpUtility->mode = 2;
        if (m_IsDraggedBySelf) {
            int group;
            int anim;
            GetAnimIds_66d400(&group, &anim);
            field_10->ProcessOpenDoor(p, m_Door, group, anim, field_c->currentTime);
        }
        return false;
    }
    return true;
}

// 0x672e50
void CTaskSimpleCarFallOut::StartAnim_672e50(CPed* ped) {
    CCarEnterExit::RemoveCarSitAnim(ped);
    int anim = (m_Door == 10 || m_Door == 11) ? 0x183 : 0x184;
    unsigned char g = field_10->m_pHandling->m_nAnimGroup;
    int group = gVehicleAnimGroups[g].GetDoorAnimIndex(anim);
    m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 1000.0f);
    m_Anim->SetFinishCallback(FallOutAnimFinished_66e0b0, this);
}

// 0x672ed0 target: ??_GCTaskSimpleSetPedAsAutoDriver@@UAEPAXI@Z

// 0x6749b0
bool CTaskSimpleCarFallOut::ProcessPed(CPed* p) {
    if (!field_10)
        return true;
    if (m_HasFinished)
        return true;
    if (!m_Anim) {
        StartAnim_672e50(p);
        return false;
    }
    CPed* ped = p;
    if (ped->m_nPedFlags & 0x100) {
        int group;
        int anim;
        GetAnimIds_66e050(&group, &anim);
        field_10->ProcessOpenDoor(ped, m_Door, group, anim, m_Anim->currentTime);
        return false;
    }
    return true;
}

// the get-out anim blended in at 1000; its end calls 0x66c530

// 0x671a10
void CTaskSimpleCarGetOut::StartAnim_671a10(CPed* ped) {
    CPed* e = ped;
    CCarEnterExit::RemoveCarSitAnim(e);
    int group;
    int anim;
    GetAnimIds_66c3f0(&group, &anim);
    CAnimBlendAssociation* a = CAnimManager::BlendAnimation(e->m_rwObject, group, anim, 1000.0f);
    field_c = a;
    a->SetFinishCallback(CTaskSimpleCarGetOut::FinishAnimCarGetOutCB, this);
}


// the nearest path node's position to the task's where; none: wait out a 2 s timer (+0x28) and
// finish; else, unless the node is in sight of the camera / the ped, or nothing is near it, the
// model loads (0xc) and the vehicle is created there, the ped set in as its driver, then it is
// dropped again (finished) unless it is a boat / owned (+0x1c bits 4 / 0x40000)

// 0x6731a0
bool CTaskSimpleCreateCarAndGetIn::ProcessPed(CPed* p) {
    CPed* ped = p;
    CNodeAddress node = gPaths.FindNodeClosestToCoors(m_Pos, 0, 999999.9f, true, true, false, false, false);
    CVector pos;
    bool ok;
    gPaths.NodeCoors_454110(&pos, node.Raw(), &ok);
    if (!ok) {
        if (!m_WaitTimer.set) {
            m_WaitTimer.start = gTimeMs;
            m_WaitTimer.length = 2000;
            m_WaitTimer.set = 1;
        }
        if (m_WaitTimer.IsOutOfTime())
            return true;
        return false;
    }
    m_WaitTimer.set = 0;
    node_pos = pos;
    if (!m_CreatedVeh) {
        if (gCamera.IsSphereVisible(&node_pos, 3.0f))
            return true;
        float radius = gModelInfos[ped->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        if (gCamera.IsSphereVisible(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement, radius))
            return true;
        if (!IsPositionClearForPed(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement, 3.0f, -1, 0, true, true, true))
            return true;
    }
    CTaskSimpleStandStill stand(0, false, false, 8.0f);
    stand.ProcessPed(ped);
    if (gStreamingInfo[m_nModel].loadState != 1) {
        RequestModel(m_nModel, 0xc);
        return false;
    }
    if (!m_CreatedVeh) {
        CVehicle* veh = CreateCar(m_nModel, node_pos, true);
        m_CreatedVeh = veh;
        CTaskSimpleCarSetPedInAsDriver drv(veh, 0);
        drv.m_bWarpingInToCar = 1;
        drv.ProcessPed(ped);
    }
    unsigned fl = m_CreatedVeh->m_flags;
    if ((fl & 4) || (fl & 0x40000))
        return false;
    CleanUpThisVehicle(m_CreatedVeh);
    int idx = ((CVehiclePoolSlot*)m_CreatedVeh - gVehiclePool->objects);
    int flags = gVehiclePool->flags[idx].byte;
    int cleanupIndex = flags;
    cleanupIndex += idx * 256;
    MissionCleanUp.Remove(cleanupIndex, 1);
    m_CreatedVeh = nullptr;
    return true;
}

// the ped taken out of the vehicle (set off its seat; its default task: player on foot, a stand-still
// for mission peds, else its wander), placed by the door's entry point (rotated by its own matrix, then
// free of obstacles 0x624a40), heading from the vehicle, placed clear of it unless the door spot is ok

// 0x672160
bool CTaskSimpleCarSetPedSlowDraggedOut::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!ped->m_pVehicle)
        return true;
    if (!field_8)
        return true;
    CCarEnterExit::ComputeDoorFlag(field_8, field_c, true);
    if (field_8->m_driver == ped) {
        field_8->RemoveDriver(1);
        if (field_8->m_nDoorLock == 5)
            field_8->m_nDoorLock = 1;
        if (ped->m_pedType == 6 && field_8->IsLawEnforcementVehicle())
            field_8->ChangeLawEnforcerState(0);
    } else {
        for (int i = 0; i < field_8->m_nMaxPassengers; i++) {
            if (field_8->m_passengers[i] == ped)
                field_8->RemovePassenger(ped);
        }
    }
    ped->m_nPedFlags &= ~0x100u;
    CTask* t;
    if (ped->IsPlayer()) {
        t = new CTaskSimplePlayerOnFoot;
    } else if (ped->m_createdBy == 2) {
        t = new CTaskSimpleStandStill(999999, true, false, 8.0f);
    } else
        t = GetWanderTaskByPedType(ped);
    (&ped->m_intelligence->m_TaskMgr)->SetTask(t, 4, 0);
    ped->RestartNonPartialAnims();
    ped->m_flags |= 1;
    ped->UpdateStatLeavingVehicle();
    ped->RestoreSavedWeapon();
    CMatrix* pm = ped->m_matrix;
    CVector off;
    off.x = gSeatOffset_ca6418[0];
    off.y = gSeatOffset_ca6418[1];
    off.z = gSeatOffset_ca6418[2];
    CVector vecAnimPos;
    if (field_c == 8 || field_c == 9)
        vecAnimPos = gVehicleAnimGroups[field_8->m_pHandlingData[0xde]].GetDoorEntryPoint(6);
    else
        vecAnimPos = gVehicleAnimGroups[field_8->m_pHandlingData[0xde]].GetDoorEntryPoint(5);
    vecAnimPos -= off;
    vecAnimPos.z = 0.0f;
    CVector pos;
    Multiply3x3_MV(&pos, pm, &vecAnimPos);
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    pos.x = pp->x + pos.x;
    pos.y = pp->y + pos.y;
    pos.z = pp->z + pos.z;
    CPedPlacement::FindZCoorForPed(&pos);
    ped->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
    if (ped->m_matrix) {
        ped->m_matrix->pos.x = pos.x;
        ped->m_matrix->pos.y = pos.y;
        ped->m_matrix->pos.z = pos.z;
    } else {
        ped->m_placement.x = pos.x;
        ped->m_placement.y = pos.y;
        ped->m_placement.z = pos.z;
    }
    float h = field_8->m_matrix ? atan2(-field_8->m_matrix->up.x, field_8->m_matrix->up.y) : field_8->m_placement.heading; // GetHeading, inlined as in the original
    ped->m_fCurrentRotation = h;
    ped->m_fAimingRotation = h;
    ped->ApplyPedHeading();
    if (!CCarEnterExit::IsRoomForPedToLeaveCar(field_8, field_c, &vecAnimPos))
        ped->PlaceClearOfVehicle(field_c, field_8, true);
    ped->m_nThirdPedFlags |= 8;
    ped->m_pedState = 1;
    ped->m_nSwimmingMoveState = 1;
    ped->SetMoveAnim();
    return true;
}

// the bike's rider jacked: nothing while the vehicle is gone or (ped not in it and no anim); the
// anim finished: the anim (+0x10) blended out at 100 and a knock-off-bike event given to the ped
// (once: +0x10 = 0xbf); else the ped's / the vehicle's sound, the jacker (+0x20) and the ped say a
// line unless the jacker's anim (0x16d / 0x16c / 0x16b) is still early, the ped's anim (the vehicle's
// group, 0xc9) starts, and a drive target (+0x28) is created once

// 0x672a80
bool CTaskSimpleBikeJacked::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!m_vehicle)
        return true;
    if (!(ped->m_nPedFlags & 0x100) && !field_c)
        return true;
    if (m_animWasPlayed) {
        if (m_secondAnimId != 0xbf) {
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, m_secondAnimId, 100.0f);
            CEventKnockOffBike ev(m_vehicle, &m_vehicle->m_vecMoveSpeed, &m_vehicle->m_vecLastCollisionImpactVelocity,
                                  0.0f, 0.0f, 0x37, 0, m_time, m_jacker, *(bool*)&m_isVictimDriver, true);
            ev.field_35_b1 = 1;
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, true);
            m_secondAnimId = 0xbf;
            return false;
        }
        return true;
    }
    if (!ped->IsPlayer() && m_vehicle->IsDriver(ped))
        ped->SetRadioStation();
    if (ped->IsPlayer() && ped->m_pVehicle)
        ped->m_pVehicle->GetVehicleAudio().PlayerAboutToExitVehicleAsDriver();
    if (!field_c) {
        CAnimBlendAssociation* a = 0;
        if (m_jacker) {
            a = GetAssociation(m_jacker->m_rwObject, 0x16d);
            if (!a) {
                a = GetAssociation(m_jacker->m_rwObject, 0x16c);
                if (!a)
                    a = GetAssociation(m_jacker->m_rwObject, 0x16b);
            }
        }
        if (!m_jacker || !a || a->GetAnimTime() > 0.3f) {
            if (m_jacker) {
                if ((rand() & 0x3ff) > 0x200) {
                    if (!SayVehicleEntryLine(ped, m_vehicle, 0))
                        SayJacking(m_jacker, ped, m_vehicle, 0);
                } else {
                    if (!SayJacking(m_jacker, ped, m_vehicle, 0))
                        SayVehicleEntryLine(ped, m_vehicle, 0);
                }
            }
            field_c = CAnimManager::BlendAnimation(ped->m_rwObject, *(int*)m_vehicle->GetRideAnimData(), 0xc9, 8.0f);
            field_c->SetFinishCallback(CTaskSimpleBikeJacked::FinishAnimBikeHitCB, this);
            ped->m_audio.AddAudioEvent(0x48, 0.0f, 1.0f, 0, 0, 0, 0);
        }
    }
    if (!m_taskUtilityLineUpPedWithCar) {
        m_taskUtilityLineUpPedWithCar = new CDriveTarget(&CVector(0.0f, 0.0f, 0.0f), 0, 0, m_door);
    }
    return false;
}

// 0x66f690
CTask* CTaskComplexCarSlowBeDraggedOutAndStandUp::Clone() { return new CTaskComplexCarSlowBeDraggedOutAndStandUp(field_c, field_10); }

// 0x66f710
CTask* CTaskSimpleBikeJacked::Clone() { return new CTaskSimpleBikeJacked(m_vehicle, m_door, m_time, m_jacker, *(bool*)&m_isVictimDriver); }

// 0x66f780
CTask* CTaskSimpleCarFallOut::Clone() { return new CTaskSimpleCarFallOut(field_10, m_Door, m_LineUpUtility); }

// 0x66f810
CTask* CTaskSimpleSetPedAsAutoDriver::Clone() { return new CTaskSimpleSetPedAsAutoDriver(field_8); }

// 0x66f890
CTask* CTaskComplexGoToBoatSteeringWheel::Clone() { return new CTaskComplexGoToBoatSteeringWheel(m_Vehicle); }

// 0x66f920
CTask* CTaskComplexGetOnBoatSeat::Clone() { return new CTaskComplexGetOnBoatSeat(field_c); }

// 0x66f9a0
CTask* CTaskSimpleCreateCarAndGetIn::Clone() { return new CTaskSimpleCreateCarAndGetIn(&m_Pos, m_nModel); }

// 0x66fa40
CTask* CTaskSimpleWaitUntilPedIsOutCar::Clone() { return new CTaskSimpleWaitUntilPedIsOutCar(m_PedToWaitFor, &m_Pos); }

// 0x66fad0
CTask* CTaskSimpleWaitUntilPedIsInCar::Clone() { return new CTaskSimpleWaitUntilPedIsInCar(m_pedToWaitFor); }

// 0x670420
bool CTaskSimpleCarOpenDoorFromOutside::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) {
        if (m_anim)
            m_anim->blendDelta = -1000.0f;
        if (m_veh) {
            int group;
            GetAnimIds_66af20(&group, &b);
            m_veh->ProcessOpenDoor(a, m_door, group, b, 1.0f);
        }
        if (m_hasSetPlayerCanExitCarFlag) {
            m_hasSetPlayerCanExitCarFlag = 0;
            ((CPed*)FindPlayerPed(-1))->m_nThirdPedFlags |= 0x4000000u;
        }
        return true;
    }
    return false;
}

// the open-door anim by door (8: 0x164, 9: 0x166, 10: 0x163, 0xb: 0x165); blend 4.0 (0x8a24b8), its end
// calls 0x66afb0

// 0x6704b0
void CTaskSimpleCarOpenDoorFromOutside::StartAnim_6704b0(CPed* ped) {
    int anim; // sic: no value for another door (the original reads whatever is there)
    switch (m_door) {
        case 10: anim = 0x163; break;
        case 0xb: anim = 0x165; break;
        case 8: anim = 0x164; break;
        case 9: anim = 0x166; break;
        default: break;
    }
    int group = gVehicleAnimGroups[m_veh->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(anim);
    m_anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 4.0f);
    m_anim->SetFinishCallback(CTaskSimpleCarOpenDoorFromOutside::FinishAnimCB_66afb0, this);
}

// 0x670550 target: ??_GCTaskSimpleCarOpenLockedDoorFromOutside@@UAEPAXI@Z

// 0x6705d0
void CTaskSimpleCarOpenLockedDoorFromOutside::StartAnim_6705d0(CPed* ped) {
    int anim = (m_door == 10 || m_door == 11) ? 0x185 : 0x186;
    int group = gVehicleAnimGroups[m_veh->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(anim);
    m_anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 4.0f);
    m_anim->SetFinishCallback(OpenLockedDoorAnimFinished, this);
}

// 0x670770 target: ??_GCTaskSimpleCarCloseDoorFromInside@@UAEPAXI@Z

// 0x6707f0
bool CTaskSimpleCarCloseDoorFromInside::MakeAbortable(CPed* a2, int a3, CEvent* a4) { // (ped, priority, event): ret 0xc, a4 unused
    (void)(void*)a4;
    if (a3 == 2) {
        if (field_c) {
            field_c->blendDelta = -1000.0f;
        }
        if (field_10) {
            int group;
            GetAnimIds_66b420(&group, &a3);
            // the vehicle's vtable slot 0x70 (gta-reversed: ProcessOpenDoor(ped, door, anim group, anim, progress))
            field_10->ProcessOpenDoor(a2, field_14, group, a3, 1.0f);
        }
    }
    return false;
}

// the close-door anim by door (8: 0x170, 9: 0x172, 10: 0x16f, 0xb: 0x171); blend 1000.0, its end calls 0x66b4a0

// 0x670850
void CTaskSimpleCarCloseDoorFromInside::StartAnim_670850(CPed* ped) {
    int anim; // sic: no value for another door (the original reads whatever is there)
    switch (field_14) {
        case 10: anim = 0x16f; break;
        case 0xb: anim = 0x171; break;
        case 8: anim = 0x170; break;
        case 9: anim = 0x172; break;
        default: break;
    }
    int group = gVehicleAnimGroups[field_10->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(anim);
    field_c = CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 1000.0f);
    field_c->SetFinishCallback(CloseDoorInAnimFinished_66b4a0, this);
}

// the deleting dtors: the class dtor (0x66b580 / 0x66b8e0, own units), then delete if flag bit 0 is set

// 0x6708f0 target: ??_GCTaskSimpleCarCloseDoorFromOutside@@UAEPAXI@Z

// 0x6709e0
void CTaskSimpleCarCloseDoorFromOutside::StartAnim_6709e0(CPed* ped) {
    CPed* p = ped;
    CVector* src = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float zOld = src->z;
    CVector pos = *src;
    CPedPlacement::FindZCoorForPed(&pos);
    src = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float zNow = (float)(src->z - 1.0);
    if (zOld < zNow) {
        m_animHasFinished = 1;
        return;
    }
    CVehicle* veh = m_veh;
    veh->m_restFrames = 0;
    float inc = (float)0.0010000000474974513;
    veh->m_vecMoveSpeed.x += inc;
    veh->m_vecMoveSpeed.y += inc;
    veh->m_vecMoveSpeed.z += inc;
    veh->m_vecTurnSpeed.x += inc;
    veh->m_vecTurnSpeed.y += inc;
    veh->m_vecTurnSpeed.z += inc;
    if (ped->IsPlayer()) {
        int sel = ped->m_pedType;
        CPad* padp = sel == 0 ? CPad::GetPad(0) : sel == 1 ? CPad::GetPad(1)
                                                     : (CPad*)p; // sic: draft, the asm reuses the parameter slot here
        unsigned char flagB = 0;
        if (veh->m_nVehicleType == 0 && (unsigned)((CAutomobile*)veh)->m_damageManager.GetEngineStatus() >= 0xe1)
            flagB = 1;
        bool stick = padp->NewState.LeftStickX != 0 || padp->NewState.LeftStickY != 0 || padp->NewState.DPadUp != 0 || padp->NewState.DPadDown != 0 || padp->NewState.DPadLeft != 0;
        bool c1 = padp->DisablePlayerControls == 0 && veh->m_nDoorLock != 6 &&
                  (padp->GetTarget() || stick || padp->NewState.DPadRight != 0);
        if (c1 || veh->m_pFire != 0 || flagB) {
            if (veh->m_nVehicleType == 0) {
                CDamageManager* h = &((CAutomobile*)veh)->m_damageManager;
                int s = h->GetDoorStatus_Component(m_door);
                if (s == 0 || s == 2)
                    h->SetDoorStatus_Component(m_door, h->GetDoorStatus_Component(m_door) + 1);
            }
            m_animHasFinished = 1;
            return;
        }
    }
    int group, anim;
    GetAnimIds_66b610(&group, &anim);
    CAnimBlendAssociation* assoc = CAnimManager::AddAnimation(ped->m_rwObject, group, anim);
    m_anim = assoc;
    assoc->SetFinishCallback(CTaskSimpleCarCloseDoorFromOutside::FinishAnimCarCloseDoorFromOutsideCB, this);
}

// 0x670d80 target: ??_GCTaskSimpleCarShuffle@@UAEPAXI@Z

// 0x670e00
void CTaskSimpleCarShuffle::StartAnim_670e00(CPed* ped) {
    int group = gVehicleAnimGroups[m_Car->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(0x174);
    m_Anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, 0x174, 1000.0f);
    m_Anim->SetFinishCallback(ShuffleAnimFinished, this);
}

// 0x670ed0 (CTaskSimpleCarWaitForDoorNotToBeInUse's deleting dtor inlines its dtor: annotated in TaskSimpleCarWaitForDoorNotToBeInUse.cpp)

// 0x671990 target: ??_GCTaskSimpleCarGetOut@@UAEPAXI@Z

// 0x671d80
bool CTaskSimpleCarSlowDragPedOut::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) {
        if (m_AnimAssoc)
            m_AnimAssoc->blendDelta = -1000.0f;
        if (m_Vehicle) {
            int group;
            GetAnimIds_66d1d0(&group, &b);
            DoorAnim_66c(m_Vehicle, a, m_TargetDoor, group, b, 1.0f);
        }
        return true;
    }
    return false;
}

// the slow-drag anim by door (8/9: 0x16d, 10/0xb: 0x16c, 0x12: 0x16e); blend 1000.0, its end calls 0x66d250

// 0x671df0
void CTaskSimpleCarSlowDragPedOut::StartAnim_671df0(CPed* ped) {
    int anim; // sic: no value for another door (the original reads whatever is there)
    switch (m_TargetDoor) {
        case 10:
        case 0xb: anim = 0x16c; break;
        case 8:
        case 9: anim = 0x16d; break;
        case 0x12: anim = 0x16e; break;
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
        default: break;
    }
    int group = gVehicleAnimGroups[m_Vehicle->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(anim);
    m_AnimAssoc = CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 1000.0f);
    m_AnimAssoc->SetFinishCallback(SlowDragAnimFinished_66d250, this);
}

// 0x671f20
bool CTaskSimpleCarSlowBeDraggedOut::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) {
        if (field_c)
            field_c->blendDelta = -1000.0f;
        if (field_10) {
            int group;
            GetAnimIds_66d400(&group, &b);
            DoorAnim_66c(field_10, a, m_Door, group, b, 1.0f);
        }
        return true;
    }
    return false;
}



// 0x671f90
bool CTaskSimpleCarSlowBeDraggedOut::SetPedPosition(void* p) {
    if (field_10) {
        CPed* ped = (CPed*)p;
        if (!anim_finished && (!field_c || field_c->blendAmount == 0.0f)) {
            ped->SetPositionInVehicle();
            return true;
        }
        if (field_c) {
            m_LineUpUtility->ProcessPed(ped, field_10, (void*)field_c);
            return true;
        }
        int group, anim;
        GetAnimIds_66d400(&group, &anim);
        field_c = GetAssociation(ped->m_rwObject, anim);
        if (field_c)
            m_LineUpUtility->ProcessPed(ped, field_10, (void*)field_c);
        field_c = 0;
    }
    return true;
}

// 0x672040
void CTaskSimpleCarSlowBeDraggedOut::StartAnim_672040(CPed* ped) {
    CCarEnterExit::RemoveCarSitAnim(ped);
    int anim; // sic: no value for another door (the original reads whatever is there)
    switch (m_Door) {
        case 10:
        case 11: anim = 0x17a; break;
        case 8:
        case 9: anim = 0x17b; break;
        default: break;
    }
    int group = gVehicleAnimGroups[field_10->m_pHandlingData[0xde]].GetDoorAnimIndex(anim);
    field_c = CAnimManager::BlendAnimation(ped->m_rwObject, group, anim, 1000.0f);
    field_c->SetFinishCallback(CTaskSimpleCarSlowBeDraggedOut::FinishAnimCarSlowBeDraggedOutCB, this);
    field_19 = (field_c->flags >> 11) & 1;
}

// 0x6724d0
CTaskComplexCarSlowBeDraggedOut::~CTaskComplexCarSlowBeDraggedOut() {
    if (m_Vehicle)
        m_Vehicle->CleanUpOldReference((CEntity**)&m_Vehicle);
    CDriveTarget* driveTarget = field_18;
    if (driveTarget) {
        driveTarget->~CDriveTarget();
        ::operator delete(driveTarget); // global delete (0x8534bd), not CTask::operator delete
    }
}

// 0x672550
bool CTaskComplexCarSlowBeDraggedOut::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) {
        m_pSubTask->MakeAbortable(a, 2, c);
        CTaskSimpleCarSetPedSlowDraggedOut tmp(m_Vehicle, m_Door);
        tmp.ProcessPed(a);
        return true;
    }
    return false;
}

// the factory body in this TU (the original object inlines it at some call sites)
static __forceinline CTaskSimple* CreateSubTask_672630_66c(CTaskComplexCarSlowBeDraggedOut* self, int type) {
    switch (type) {
        case 0x335: return new CTaskSimpleCarSlowBeDraggedOut(self->m_Vehicle, self->m_Door, (CLineUp*)self->field_18, *(bool*)&self->m_IsDraggedBySelf);
        case 0x342: return new CTaskSimpleCarFallOut(self->m_Vehicle, self->m_Door, (CLineUp*)self->field_18);
        case 0x336: return new CTaskSimpleCarSetPedSlowDraggedOut(self->m_Vehicle, self->m_Door);
        case 0x330: return new CTaskSimpleCarSetPedOut(self->m_Vehicle, self->m_Door, self->m_IsDraggedBySelf == 0);
    }
    return 0;
}

// 0x6727d0
CTask* CTaskComplexCarSlowBeDraggedOut::CreateNextSubTask(CPed* p) {
    CTask* result = 0;
    CPed* ped = p;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
        switch (m_pSubTask->GetTaskType()) {
            case 0x335:
                result = (CTask*)CreateSubTask_672630(0x336);
                break;
            case 0x342:
                result = CreateSubTask_672630_66c(this, 0x330);
                break;
            case 0x330:
            case 0x336:
                result = CreateSubTask_672630_66c(this, 0x516);
                break;
        }
    }
    return result;
}

// 0x6728f0
CTask* CTaskComplexCarSlowBeDraggedOut::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!((ped->m_nPedFlags & 0x100) && ped->m_pVehicle))
        return 0;
    PrepareVehicleForPedExit(ped);
    PreparePedForVehicleExit(ped);
    SetDriveTarget(ped);
    if (m_IsDraggedBySelf)
        return CreateSubTask_672630_66c(this, 0x342);
    return CreateSubTask_672630_66c(this, 0x335);
}

// 0x672dd0
bool CTaskSimpleCarFallOut::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) {
        if (m_Anim) {
            m_Anim->blendDelta = -1000.0f;
            m_Anim->SetFinishCallback((AnimCallback)DefaultAnimCB, 0);
            m_Anim = 0;
        }
        if (field_10) {
            int group;
            GetAnimIds_66e050(&group, &b);
            DoorAnim_66c(field_10, a, m_Door, group, b, 1.0f);
        }
        return true;
    }
    return false;
}

// 0x672fb0
CTask* CTaskComplexGoToBoatSteeringWheel::CreateSubTask_672fb0(int type) {
    CTask* result = 0;
    switch (type) {
        case 0xcb:
            result = new CTaskSimpleStandStill(-1, false, false, 8.0f);
            break;
        case 0x387:
            GetWheelPosition();
            result = new CTaskComplexGoToPointAndStandStill(4, &m_TargetPos, 0.5f, 2.0f, 0, 0);
            break;
        case 0x516:
            return 0;
    }
    return result;
}

// 0x673110
CTaskSimpleCreateCarAndGetIn::~CTaskSimpleCreateCarAndGetIn() {
    if (m_CreatedVeh) {
        CleanUpThisVehicle(m_CreatedVeh);
        int idx = (CVehiclePoolSlot*)m_CreatedVeh - gVehiclePool->objects;
        // the whole flag byte, not .id: the asm loads it unmasked
        int flags = gVehiclePool->flags[idx].byte;
        int cleanupIndex = flags;
        cleanupIndex += idx * 256;
        MissionCleanUp.Remove(cleanupIndex, 1);
    }
}

// 0x674920 target: ??_GCTaskComplexCarSlowBeDraggedOut@@UAEPAXI@Z
