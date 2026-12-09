// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/DragPedFromCarTasks.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "CarEnterExit.h"
#include "Task.h"
#include "ColPoint.h"
#include "VecMag.h"
#include <new>
#include "Event.h"
#include "tasks/TaskComplexClasses.h"
#include "DriveTarget.h"
#include "Ped.h"
#include "Vehicle.h"
#include "DamageMgr.h"
#include "Automobile.h"
#include "Weapon.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroup.h"
#include "AEAudioEntity.h"
#include "events/EventClasses.h"
#include "World.h"

// 0x664260
CTaskComplexDragPedFromCar::CTaskComplexDragPedFromCar(CPed* ped, int a) : CTaskComplexEnterCar(0, false, false, true, false) {
    dragged_ped = ped;
    if (ped)
        ped->RegisterReference((CEntity**)&dragged_ped);
    field_20 = a;
}

// 0x664320
int CTaskComplexDragPedFromCar::GetTaskType() { return 703; }

// 0x664330
CTaskComplexDragPedFromCar::~CTaskComplexDragPedFromCar() {
    if (dragged_ped)
        dragged_ped->CleanUpOldReference((CEntity**)&dragged_ped);
}

// 0x668650 target: ??_GCTaskComplexDragPedFromCar@@UAEPAXI@Z

// while the dragged ped is still out of a car (+0x46c bit 0x100 clear) and the subtask aborts,
// a 200 (0xc8) subtask; else the base

// 0x664390
CTask* CTaskComplexDragPedFromCar::ControlSubTask(CPed* p) {
    if (!(char)field_28 && dragged_ped && !(dragged_ped->m_nPedFlags & 0x100) && m_pSubTask->MakeAbortable(p, 1, 0))
        return CreateSubTask(200, p);
    return CTaskComplexEnterCar::ControlSubTask(p);
}

extern "C" int __cdecl printf(const char*, ...);
// subtask constructors called on raw task memory (placeholder views; their classes are in tasks/TaskSimpleClasses.h)
void Func_66bd80(CVehicle* veh, int door, char* a, char* b); // 0x66bd80

// aborting: urgently (2) the subtask is aborted, a ped in the car closes the door and is set out
// (+0x18 warp), and the door use undone; on an event (1) only for some subtasks: the get-out
// (0xd4, unless the subtask is 0x2cf), a damage event (9, 0x4b33e0) on 0x329 / 0xce, 0x2cf; the
// 0x32e jump-out on events 0x21 / 0x42 blends anim 0x7d (8 or 16) instead of aborting

// 0x6652b0
bool CTaskComplexLeaveCar::MakeAbortable(CPed* pp, int prio, CEvent* ev) {
    CPed* ped = pp;
    if (!m_pTargetVehicle)
        return true;
    CTask* sub = m_pSubTask;
    if (prio == 2) {
        sub->MakeAbortable(ped, 2, ev);
        if (ped->m_nPedFlags & 0x100) {
            if (!m_nTargetDoor)
                m_nTargetDoor = Func_675820(m_pTargetVehicle, ped);
            CTaskSimpleCarCloseDoorFromOutside close(m_pTargetVehicle, m_nTargetDoor, 0);
            close.MakeAbortable(ped, 2, ev);
            {
                CTaskSimpleCarSetPedOut out(m_pTargetVehicle, m_nTargetDoor, m_bSensibleLeaveCar != 0);
                out.ProcessPed(ped);
            }
        }
        m_pTargetVehicle->ClearGettingOutFlags(m_nDoorFlagsSet);
        m_nDoorFlagsSet = 0;
        m_pTargetVehicle->m_nNumGettingIn -= m_nNumGettingInSet;
        m_nNumGettingInSet = 0;
        return true;
    }
    if (prio != 1)
        return false;
    CEvent* e = ev;
    bool abort;
    if (sub->GetTaskType() == 0xd4) {
        if (sub->GetTaskType() == 0x2cf)
            return false;
        abort = true;
    } else
        abort = (sub->GetTaskType() == 0x329 && e && e->GetEventType() == 9 && ((CEventDamage*)e)->Func_4b33e0()) || (sub->GetTaskType() == 0xce && e && e->GetEventType() == 9 && ((CEventDamage*)e)->Func_4b33e0());
    if (abort) {
        bool r = sub->MakeAbortable(ped, 1, e);
        if (r) {
            m_pTargetVehicle->ClearGettingOutFlags(m_nDoorFlagsSet);
            m_nDoorFlagsSet = 0;
            m_pTargetVehicle->m_nNumGettingIn -= m_nNumGettingInSet;
            m_nNumGettingInSet = 0;
        }
        return r;
    }
    if (sub->GetTaskType() == 0x32e) {
        if (!e)
            return false;
        if (e->GetEventType() == 0x21 || e->GetEventType() == 0x42) {
            if (e->GetEventType() == 0x21)
                field_30 = 1;
            if (!sub->MakeAbortable(ped, 1, e))
                return false;
            float delta;
            CWeapon* slot = &ped->m_weapons[ped->m_currentWeaponSlot];
            if (slot->type == 0x2e && e->GetEventType() == 0x21) {
                if (m_pTargetVehicle->GetNumContactWheels())
                    goto other;
                CVehicle* veh = m_pTargetVehicle;
                if (!(veh->m_nVehicleSubType == 4 && veh->m_vecMoveSpeed.Magnitude() > 0.2)) {
                    if (!ped->IsPlayer())
                        return false;
                    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                    CColPoint cp;
                    CEntity* hit;
                    if (ProcessVerticalLine(pos, -10.0f, &cp, &hit, true, false, false, false, true, false, 0))
                        return false;
                }
                delta = 8.0f;
            } else {
            other:
                if (e->GetEventType() != 0x42 || !(-0.3f > ped->m_vecMoveSpeed.z))
                    return false;
                delta = 16.0f;
            }
            CAnimManager::BlendAnimation(ped->m_rwObject,0, 0x7d, delta);
            return false;
        }
    }
    if (!e)
        return false;
    if (sub->GetTaskType() != 0x2cf)
        return false;
    return sub->MakeAbortable(ped, 1, e);
}

// 0x665650
CTask* CTaskComplexLeaveCar::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2cc:
            return new CTaskComplexLeaveBoat(m_pTargetVehicle, 0);
        case 0xca:
            return new CTaskSimplePause(-1);
        case 0xce:
            return new CTaskComplexGetUpAndStandStill;
        case 0xd4:
            return new CTaskSimpleDie(0, m_nDieAnimID, m_fDieAnimBlendDelta, m_fDieAnimSpeed);
        case 0x329:
            // one ctor call per branch, as in the original (not one shared call with a computed argument)
            if (m_bDie)
                return new CTaskSimpleCarWaitToSlowDown(m_pTargetVehicle, 2);
            if (!m_bSensibleLeaveCar)
                return new CTaskSimpleCarWaitToSlowDown(m_pTargetVehicle, 2);
            if (ped->IsPlayer())
                return new CTaskSimpleCarWaitToSlowDown(m_pTargetVehicle, 0);
            return new CTaskSimpleCarWaitToSlowDown(m_pTargetVehicle, 1);
        case 0x2cf:
            return new CTaskSimpleCarDriveTimed(m_pTargetVehicle, m_nDelayTime);
        case 0x326: {
            return new CTaskSimpleCarCloseDoorFromOutside(m_pTargetVehicle, m_nTargetDoor, (CLineUp*)field_1c);
        }
        case 0x32d:
            return new CTaskSimpleCarGetOut(m_pTargetVehicle, m_nTargetDoor, (CLineUp*)field_1c);
        case 0x32a: {
            return new CTaskSimpleCarWaitForDoorNotToBeInUse(m_pTargetVehicle, m_nTargetDoor, 0);
        }
        case 0x330:
            return new CTaskSimpleCarSetPedOut(m_pTargetVehicle, m_nTargetDoor, m_bSensibleLeaveCar != 0);
        case 0x32e:
            return new CTaskSimpleCarJumpOut(m_pTargetVehicle,m_nTargetDoor, field_1c);
        case 0x32f:
            return new CTaskSimpleCarForcePedOut(m_pTargetVehicle, m_nTargetDoor);
        case 0x337:
            return new CTaskComplexCarSlowBeDraggedOut(m_pTargetVehicle, m_nTargetDoor, 1);
    }
    return 0;
}

// slot 8: the next subtask after the finished one (field_8)

// 0x665b20
CTask* CTaskComplexLeaveCar::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CVehicle* veh = m_pTargetVehicle;
    switch (m_pSubTask->GetTaskType()) {
        case 0xca:
        case 0xd4:
            return CreateSubTask(0x516, ped);
        case 0x2cc:
            if (m_bDie)
                return CreateSubTask(0xd4, ped);
            return CreateSubTask(0x516, ped);
        case 0xce:
            if (!(ped->m_nPedFlags & 0x100))
                return 0;
            return new CTaskSimpleCarSetPedOut(m_pTargetVehicle, m_nTargetDoor, m_bSensibleLeaveCar != 0);
        case 0x2cf: {
            if (!(ped->m_nPedFlags & 0x100))
                return 0;
            CVehicle* v = ped->m_pVehicle;
            if (!v->IsPassenger(ped) && !(ped->m_pVehicle)->IsDriver(ped)) {
                ped->m_nPedFlags &= ~0x100u;
                return 0;
            }
            this->ComputeTargetDoor(ped);
            char a = 0, b = 0;
            Func_66bd80(m_pTargetVehicle, m_nTargetDoor, &a, &b);
            if (!m_bForceGetOut) {
                if (b) {
                    return new CTaskSimpleCarWaitForDoorNotToBeInUse(m_pTargetVehicle, m_nTargetDoor, 0);
                }
                if (a)
                    return 0;
            }
            return CreateSubTask(0x329, ped);
        }
        case 0x326:
            m_nDieAnimID = 0xf;
            return CreateSubTask(0x330, ped);
        case 0x32a:
            return CreateSubTask(0x329, ped);
        case 0x329: {
            if (!m_pTargetVehicle->CanPedStepOutCar(0)) {
                OpenDoorForPed(ped);
                ped->SetPedState(0);
                return new CTaskSimpleCarJumpOut(m_pTargetVehicle,m_nTargetDoor, field_1c);
            }
            if (!Func_676ba0(m_pTargetVehicle, m_nTargetDoor, 0)) {
                int door = 0;
                veh = m_pTargetVehicle;
                switch (m_nTargetDoor) {
                    case 8:
                        if (veh->m_driver || (veh->m_nGettingInFlags & 1))
                            goto force;
                        door = 10;
                        break;
                    case 9:
                        if (veh->m_passengers[1] || (veh->m_nGettingInFlags & 2))
                            goto force;
                        door = 11;
                        break;
                    case 10:
                        if (veh->m_nVehicleType != 9 && !((veh->m_pHandling->m_nModelFlags >> 9) & 1) && (veh->m_passengers[0] || (veh->m_nGettingInFlags & 4)))
                            goto force;
                        door = 8;
                        break;
                    case 11:
                        if (veh->m_nVehicleType != 9 && !((veh->m_pHandling->m_nModelFlags >> 9) & 1) && (veh->m_passengers[2] || (veh->m_nGettingInFlags & 8)))
                            goto force;
                        door = 9;
                        break;
                }
                if (!Func_676ba0(m_pTargetVehicle, door, 0))
                    goto force;
                veh = m_pTargetVehicle;
                if ((veh->m_pHandling->m_nModelFlags & 0x8000) && veh->m_nVehicleType == 0 && ((CAutomobile*)veh)->m_aCarNodes[door] == 0) {
                    OpenDoorForPed(ped);
                    ped->SetPedState(0);
                    this->SetDriveTarget(ped);
                    return new CTaskSimpleCarForcePedOut(m_pTargetVehicle, m_nTargetDoor);
                }
                m_nTargetDoor = door;
            }
            OpenDoorForPed(ped);
            ped->SetPedState(0);
            if (m_bDie)
                return new CTaskComplexCarSlowBeDraggedOut(m_pTargetVehicle, m_nTargetDoor, 1);
            this->SetDriveTarget(ped);
            return new CTaskSimpleCarGetOut(m_pTargetVehicle, m_nTargetDoor, (CLineUp*)field_1c);
        force:
            OpenDoorForPed(ped);
            ped->SetPedState(0);
            this->SetDriveTarget(ped);
            return new CTaskSimpleCarForcePedOut(m_pTargetVehicle, m_nTargetDoor);
        }
        case 0x32d: {
            field_1c->field_14 = 2;
            if (!(m_bForceGetOut && m_pTargetVehicle->m_nDoorLock == 1) && Func_675530(m_pTargetVehicle, m_nTargetDoor)) {
                return new CTaskSimpleCarCloseDoorFromOutside(m_pTargetVehicle, m_nTargetDoor, (CLineUp*)field_1c);
            }
            if (m_pTargetVehicle->m_nVehicleType == 0 && Func_675530(m_pTargetVehicle, m_nTargetDoor)) {
                CDamageManager* d = &((CAutomobile*)m_pTargetVehicle)->m_damageManager; // m_nVehicleType == 0: an automobile
                if (d->GetDoorStatus_Component(m_nTargetDoor) == 0 || d->GetDoorStatus_Component(m_nTargetDoor) == 2)
                    d->SetDoorStatus_Component(m_nTargetDoor, d->GetDoorStatus_Component(m_nTargetDoor) + 1);
            }
            return new CTaskSimpleCarSetPedOut(m_pTargetVehicle, m_nTargetDoor, m_bSensibleLeaveCar != 0);
        }
        case 0x32e: {
            if (m_bDie) {
                m_fDieAnimBlendDelta = 1000.0f;
                m_nDieAnimID = 0xf;
                m_fDieAnimSpeed = 0.5f;
                return new CTaskSimpleDie(0, m_nDieAnimID, m_fDieAnimBlendDelta, m_fDieAnimSpeed);
            }
            veh = m_pTargetVehicle;
            if (!veh || veh->m_nVehicleType == 9 || veh->m_nVehicleSubType == 2)
                return 0;
            if (field_30)
                return new CTaskSimpleCarSetPedOut(m_pTargetVehicle, m_nTargetDoor, m_bSensibleLeaveCar != 0);
            if (ped->m_nSecondPedFlags & 0x80000)
                return new CTaskSimpleCarSetPedOut(m_pTargetVehicle, m_nTargetDoor, m_bSensibleLeaveCar != 0);
            veh->ClearGettingOutFlags(m_nDoorFlagsSet);
            unsigned char n = m_nNumGettingInSet;
            m_nDoorFlagsSet = 0;
            m_pTargetVehicle->m_nNumGettingIn -= n;
            m_nNumGettingInSet = 0;
            return new CTaskComplexGetUpAndStandStill;
        }
        case 0x32f:
            return new CTaskSimpleCarSetPedOut(m_pTargetVehicle, m_nTargetDoor, m_bSensibleLeaveCar != 0);
        case 0x330:
            if (!m_bDie)
                return CreateSubTask(0x516, ped);
            return CreateSubTask(0xd4, ped);
        case 0x337:
            m_fDieAnimBlendDelta = 1000.0f;
            m_nDieAnimID = 0x24;
            m_fDieAnimSpeed = 0.5f;
            if (veh && veh->m_nDoorLock == 5)
                veh->m_nDoorLock = 1;
            return CreateSubTask(0xd4, ped);
    }
    return 0;
}

// slot 9: the first subtask: a pause for a player in states 0x3f / flag 0x40 or a ped not in the
// car; the driver's group told (leader exited) and the radio / ped audio; a boat leave or a timed drive

// 0x666370
CTask* CTaskComplexLeaveCar::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if ((ped->m_pedState == 0x3f || (ped->m_nThirdPedFlags & 0x40)) && ped->IsPlayer())
        return new CTaskSimplePause(-1);
    if (!(ped->m_nPedFlags & 0x100)) {
        printf("CTaskComplexLeaveCar - ped not in car");
        return new CTaskSimplePause(-1);
    }
    if (m_pTargetVehicle->m_driver == ped) {
        CPedGroup* g = FindPedGroupOf(ped);
        if (g && g->membership.IsLeader(ped)) {
            CEvent* ev = new CEventLeaderExitedCarAsDriver;
            CEventGroupEvent ge(ped, ev);
            g->intel.AddEvent(&ge);
        }
        if (!ped->IsPlayer())
            (ped)->Func_5fba70();
        else if (ped->m_pVehicle)
            ped->m_pVehicle->GetVehicleAudio().PlayerAboutToExitVehicleAsDriver();
    }
    if (m_pTargetVehicle->m_nVehicleType == 5)
        return new CTaskComplexLeaveBoat(m_pTargetVehicle, 0);
    return new CTaskSimpleCarDriveTimed(m_pTargetVehicle, m_nDelayTime);
}

// slot 10: out of the car (and no getting-out subtask: 0x330, 0x32e, 0xce, 0xd4) a set-ped-out; a
// 0x329 subtask is aborted unless +0x18

// 0x666580
CTask* CTaskComplexLeaveCar::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_pTargetVehicle)
        return 0;
    if (!(ped->m_nPedFlags & 0x100) && m_pSubTask->GetTaskType() != 0x330 && m_pSubTask->GetTaskType() != 0x32e && m_pSubTask->GetTaskType() != 0xce && m_pSubTask->GetTaskType() != 0xd4)
        return new CTaskSimpleCarSetPedOut(m_pTargetVehicle, m_nTargetDoor, m_bSensibleLeaveCar != 0);
    if (!m_bSensibleLeaveCar && m_pSubTask->GetTaskType() == 0x329)
        m_pSubTask->MakeAbortable(ped, 0, 0);
    return m_pSubTask;
}
