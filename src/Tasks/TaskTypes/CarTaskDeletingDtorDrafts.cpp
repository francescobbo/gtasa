// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskDeletingDtorDrafts.cpp) kept whole; named by content. Restored after the class split lost matches.
// tasks, the boat and steal-car tasks. Class names from RTTI; slot names are placeholders.
#include "Task.h"
#include "Ped.h"
#include "Vehicle.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "Matrix.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include <stdlib.h>
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Timer.h"

bool NearestObjectOutlinePointToPed(CEntity* ped, CEntity* entity, CVector* out); // 0x60f9f0
int ComputeTargetDoorToEnterAsPassenger(CVehicle* veh, int i);                                            // 0x6758b0 the door of passenger i

// This unit inlines the ctors (0x664120 and 0x664170 are their out-of-line copies, in other units): it saw inline definitions.
inline CTaskComplexEnterCarAsDriver::CTaskComplexEnterCarAsDriver(CVehicle* veh) : CTaskComplexEnterCar(veh, true, false, false, false) {}
inline CTaskComplexEnterCarAsPassenger::CTaskComplexEnterCarAsPassenger(CVehicle* veh, int a1, bool a2)
    : CTaskComplexEnterCar(veh, false, false, false, a2) {
    field_1c = a1;
}
// (0x494050 is the out-of-line copy, in TaskSimplePause.cpp: this unit inlines it too)
inline CTaskSimplePause::CTaskSimplePause(int duration) : m_PauseIntervalMs(duration) {}

// the timer started when there is a time limit; the enter task gets +0x14 as its +0x24

// 0x664460
CTask* CTaskComplexEnterCarAsDriverTimed::CreateFirstSubTask(CPed* p) {
    if (m_enterMaxInterval >= 0) {
        field_18.start = gTimeMs;
        field_18.length = m_enterMaxInterval;
        field_18.set = true;
    }
    CTaskComplexEnterCarAsDriver* t = new CTaskComplexEnterCarAsDriver(field_c);
    t->m_MoveState = m_moveState; // sic: no null check
    return t;
}

// 0x664560
CTask* CTaskComplexEnterCarAsPassengerTimed::CreateFirstSubTask(CPed* p) {
    if (!m_TargetCar)
        return 0;
    if (m_Time >= 0) {
        m_Timer.start = gTimeMs;
        m_Timer.length = m_Time;
        m_Timer.set = true;
    }
    CTaskComplexEnterCarAsPassenger* t = new CTaskComplexEnterCarAsPassenger(m_TargetCar, field_14, m_ShouldCarryOnAfterFallingOff);
    t->m_MoveState = m_MoveState; // sic: no null check
    return t;
}

// the ped says 0x23 (waiting for the player +0x10) or 0x28 (for its group's player leader) once
// the leader is entering a car (task 0x327); a go-to-point subtask (0x387) follows the vehicle

// 0x664690
CTask* CTaskComplexEnterCarAsPassengerWait::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!field_20) {
        if (m_WaitForPed && m_WaitForPed->IsPlayer()) {
            if (ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x327)) {
                field_20 = true;
                ped->Say(0x23, 0, 1.0f, 0, 0, 0);
            }
        } else if (!field_20 && !m_WaitForPed) {
            CPedGroup* g = FindPedGroupOf(ped);
            if (g) {
                CPed* leader = g->membership.GetLeader();
                if (leader && leader->IsPlayer() && ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x327)) {
                    field_20 = true;
                    ped->Say(0x28, 0, 1.0f, 0, 0, 0);
                }
            }
        }
    }
    if (m_Car && m_pSubTask->GetTaskType() == 0x387) {
        CVector pt;
        bool hit = NearestObjectOutlinePointToPed((CEntity*)ped, (CEntity*)m_Car, &pt);
        CTaskComplexGoToPointAndStandStill* go = (CTaskComplexGoToPointAndStandStill*)m_pSubTask;
        CVector* tgt = &go->m_vecTargetPoint; // its target
        float dx = pt.x - tgt->x;
        float dy = pt.y - tgt->y;
        float dz = pt.z - tgt->z;
        float d = dy * dy + dx * dx + dz * dz;
        if (hit) {
            if (d > 0.025f)
                go->SetTarget(&pt, 1.5f, 2.0f, 0);
        } else if (d > 0.025f) {
            CEntity* veh = (CEntity*)m_Car;
            float r = gModelInfos[veh->m_modelIndex]->m_pColModel->m_boundSphere.m_radius + 1.5;
            CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
            go->SetTarget(pos, r, 2.0f, 0);
        }
    }
    return m_pSubTask;
}

// 0x664860
CTask* CTaskComplexEnterCarAsPassengerWait::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2cf:
            return new CTaskSimpleCarDriveTimed(m_Car, 0);
        case 0x2c8: {
            CTaskComplexEnterCarAsPassengerTimed* t;
            if (field_18)
                t = new CTaskComplexEnterCarAsPassengerTimed(m_Car, ComputeTargetDoorToEnterAsPassenger(m_Car, 0), -1, true);
            else
                t = new CTaskComplexEnterCarAsPassengerTimed(m_Car, 0, -1, true);
            t->m_MoveState = field_1c; // sic: no null check
            return t;
        }
        case 0xf4: {
            CTaskComplexSequence* seq = new CTaskComplexSequence();
            seq->AddTask(new CTaskComplexTurnToFaceEntityOrCoord((CEntity*)m_Car, 0.5f, 0.2f));
            seq->AddTask(new CTaskSimpleStandStill(1000, false, false, 8.0f));
            return seq;
        }
        case 0x341:
            return new CTaskSimpleWaitUntilPedIsInCar(m_WaitForPed);
        case 0x387: {
            CVector pt;
            if (NearestObjectOutlinePointToPed((CEntity*)ped, (CEntity*)m_Car, &pt))
                return new CTaskComplexGoToPointAndStandStill(field_1c, &pt, 1.5f, 2.0f, 0, 0);
            CEntity* veh = (CEntity*)m_Car;
            float r = gModelInfos[veh->m_modelIndex]->m_pColModel->m_boundSphere.m_radius + 1.5;
            CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
            return new CTaskComplexGoToPointAndStandStill(field_1c, pos, r, 2.0f, 0, 0);
        }
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x664c00
CTask* CTaskComplexLeaveCarAsPassengerWait::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2c5:
            return new CTaskSimpleCarDrive(field_c, 0, 0);
        case 0x2c0:
            SetPedInZerothPassengerSeat(ped);
            return new CTaskComplexLeaveCar(field_c, 0, 0, 1, 0);
        case 0x384: {
            // a random point beside the vehicle: 1..2 along its up row (either side), 1..2 along its right row
            CEntity* veh = (CEntity*)field_c;
            CMatrix* m = (CMatrix*)veh->m_matrix; // sic: no null check
            CVector up = m->up;
            CVector right = m->right;
            float f = (float)rand() / 32767.0 + 1.0;
            float s = (1.0f - 0.0f) * ((float)rand() / 32767.0) + 0.0f;
            f *= s > 0.5f ? 1.0f : -1.0f;
            float g = (float)rand() / 32767.0 + 1.0;
            veh = (CEntity*)field_c;
            up.x *= f;
            up.y *= f;
            up.z *= f;
            right.x *= g;
            right.y *= g;
            right.z *= g;
            CVector pt;
            pt.x = right.x + up.x;
            pt.y = right.y + up.y;
            pt.z = right.z + up.z;
            CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
            pt.x += pos->x;
            pt.y += pos->y;
            pt.z += pos->z;
            return new CTaskSimpleGoToPoint(4, &pt, 1.5f, false, false);
        }
        case 0x516:
            return 0;
    }
    return 0;
}

// the steering wheel reached (+0x1c of the 0x33e subtask): onto the seat (0x33f), then set in as
// driver (0x32c), then done

// The out-of-line copy is 0x65eee0. Both virtual methods inline the task switch.
inline CTask* CTaskComplexEnterBoatAsDriver::CreateSubTask(int type) {
    switch (type) {
        case 0x32c:
            return new CTaskSimpleCarSetPedInAsDriver(m_EnterInto, 0);
        case 0x33e:
            return new CTaskComplexGoToBoatSteeringWheel(m_EnterInto);
        case 0x33f:
            return new CTaskComplexGetOnBoatSeat(m_EnterInto);
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x664ed0
CTask* CTaskComplexEnterBoatAsDriver::CreateNextSubTask(CPed* p) {
    // Four inlined CreateSubTask calls, in this order: the EH states of the two allocations (8 and 9 = third
    // call's third case, fourth call's first case) give the order, so the finished path of the steering-wheel
    // case comes before its seat path.
    CTask* r = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x32c:
            r = CreateSubTask(0x516);
            break;
        case 0x33e:
            if (!((CTaskComplexGoToBoatSteeringWheel*)m_pSubTask)->m_bAchievedPoint)
                r = CreateSubTask(0x516);
            else
                r = CreateSubTask(0x33f);
            break;
        case 0x33f:
            r = CreateSubTask(0x32c);
            break;
    }
    return r;
}

// only for the boat the ped is in (+0x584) or about to use (+0x568)

// 0x664fb0
CTask* CTaskComplexEnterBoatAsDriver::CreateFirstSubTask(CPed* ped) {
    if (ped->m_pContactEntity != m_EnterInto && ped->m_standingOnEntity != m_EnterInto)
        return CreateSubTask(0x516);
    return CreateSubTask(0x33e);
}

// 0x6650b0
CTask* CTaskComplexStealCar::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2bd: {
            if (field_1c)
                field_1c->CleanUpOldReference((CEntity**)&field_1c);
            CVehicle* veh = field_c;
            if (veh && veh->m_driver) {
                field_1c = veh->m_driver;
                field_1c->RegisterReference((CEntity**)&field_1c);
            }
            return new CTaskComplexEnterCarAsDriver(field_c);
        }
        case 0xca:
            return new CTaskSimplePause(0);
        case 0x2d6:
            return new CTaskComplexCarDriveMissionFleeScene(field_c);
        case 0x33b:
            return new CTaskSimpleSetPedAsAutoDriver(field_c);
        case 0x516:
            if (ped && !(ped->m_nPedFlags & 0x100))
                ped->m_flags |= 1;
            return 0;
    }
    return 0;
}
