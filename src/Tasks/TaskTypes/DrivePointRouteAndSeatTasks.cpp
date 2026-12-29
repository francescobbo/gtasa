// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/DrivePointRouteAndSeatTasks.cpp) kept whole; named by content. Restored after the class split lost matches.
#include <new>
#include <float.h>
#include <stdlib.h>
#include "Common.h"
#include "DataGlobals.h"
#include "AudioEngine.h"
#include "Task.h"
#include "AnimManager.h"
#include "PointRoute.h"
#include "Sequence.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "IkMgr.h"
#include "EventGroup.h"
#include "Event.h"
#include "Pad.h"
#include "tasks/TaskComplexClasses.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Train.h"
#include "Automobile.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedIntelligence.h"
#include "DamageMgr.h"
#include "Door.h"
#include "UpsideDownCarCheck.h"
#include "PedGroup.h"
#include "events/EventClasses.h"
#include "Camera.h"
#include "events/EventGlobalGroup.h"
#include "CarEnterExit.h"
#include "GameLogic.h"
#include "TheScripts.h"
#include "VehicleAnimGroup.h"
#include "AutoPilot.h"
#include "PedPopulation.h"
#include "Streaming.h"
#include "tasks/TaskPlaceholders.h"

// ---- 0x669290 CTaskSimpleCarDrive::ProcessPed (process)

// This unit inlines the ctor (0x494050 is its out-of-line copy, in TaskSimplePause.cpp): it saw an inline definition.
inline CTaskSimplePause::CTaskSimplePause(int duration) : m_PauseIntervalMs(duration) {}

// This unit inlines the ctor (0x6609d0 is its out-of-line copy, in CarDriveEnterLeaveTasks.cpp): it saw an inline definition.
inline CTaskComplexEnterAnyCarAsDriver::CTaskComplexEnterAnyCarAsDriver() {}

// This unit inlines the ctors below (0x65da60, 0x664120, 0x664170 are their out-of-line copies, in other units): it saw inline definitions.
inline CTaskComplexEnterCar::CTaskComplexEnterCar(CVehicle* veh, bool a, bool b, bool c, bool d) : m_Car(veh) {
    flag_10_0 = a;
    flag_10_1 = b;
    flag_10_2 = c;
    flag_10_3 = d;
    m_TargetDoor = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    m_MoveState = 6;
    field_28 = 0;
    camera_steer_mode = 0;
    line_up = 0;
    m_bAborting = 0;
    field_40 = (CPed*)(intptr_t)0;
    m_DoorFlagsSet = 0;
    m_CruiseSpeed = -1.0f;
    if (m_Car)
        m_Car->RegisterReference((CEntity**)&m_Car);
}

inline CTaskComplexEnterCarAsDriver::CTaskComplexEnterCarAsDriver(CVehicle* veh) : CTaskComplexEnterCar(veh, true, false, false, false) {}

inline CTaskComplexEnterCarAsPassenger::CTaskComplexEnterCarAsPassenger(CVehicle* veh, int a1, bool a2)
    : CTaskComplexEnterCar(veh, false, false, false, a2) {
    field_1c = a1;
}

// 0x660870 target: ??_GCPointRoute@@QAEPAXI@Z

static inline CVector* RoutePoint(CPointRoute* r, int i) { return &r->points[i]; }

// the next point of the route, 0 at its end
// 0x660890
CTask* CTaskComplexDrivePointRoute::CreateNextSubTask(CPed* p) {
    if (++current_point == m_route->count)
        return 0;
    return new CTaskComplexDriveToPoint(m_veh, RoutePoint(m_route, current_point), m_cruiseSpeed, m_mode, m_desiredCarModel, m_targetRadius, m_drivingStyle);
}

// 0x660930
CTask* CTaskComplexDrivePointRoute::CreateFirstSubTask(CPed* p) {
    return new CTaskComplexDriveToPoint(m_veh, RoutePoint(m_route, current_point), m_cruiseSpeed, m_mode, m_desiredCarModel, m_targetRadius, m_drivingStyle);
}

// 0x6609c0
CTask* CTaskComplexDrivePointRoute::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x667c00
CTaskComplexDrivePointRoute::CTaskComplexDrivePointRoute(CVehicle* a0, CPointRoute* list, float f0, int a1, int a2, float f1, int a3) {
    m_veh = a0;
    CPointRoute* block = (CPointRoute*)CPointRoute::operator new(sizeof(CPointRoute));
    if (block) {
        block->count = list->count;
        for (int i = 0; i < block->count; i++)
            block->points[i] = list->points[i];
    } else {
        block = 0;
    }
    m_cruiseSpeed = f0;
    m_route = block;
    m_mode = a1;
    m_desiredCarModel = a2;
    m_targetRadius = f1;
    m_drivingStyle = a3;
    current_point = 0;
}

// 0x667cc0
int CTaskComplexDrivePointRoute::GetTaskType() { return 721; }

// 0x667cd0
CTaskComplexDrivePointRoute::~CTaskComplexDrivePointRoute() {
    if (m_route) {
        delete m_route;
        return;
    }
}

// 0x66a1e0 target: ??_GCTaskComplexDrivePointRoute@@UAEPAXI@Z


// draft: the ped's vehicle scanner (16 entities) and its closest vehicle give the nearest
// car the ped can use (0x6776b0); none gives a CTaskSimpleNone

// 0x667d60
CTask* CTaskComplexEnterAnyCarAsDriver::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    CEntity* veh = ped->GetIntelligence()->m_vehicleScanner.GetClosestVehicleInRange();
    if (veh && CCarEnterExit::IsVehicleStealable((CVehicle*)veh, p)) {
        return new CTaskComplexEnterCarAsDriver((CVehicle*)veh);
    }
    CPedIntelligence* intel = ped->GetIntelligence();
    float best = FLT_MAX;
    CEntity* best_veh = 0;
    for (int i = 0; i < 0x10; i++) {
        CEntity* v = intel->m_vehicleScanner.m_apEntities[i];
        if (!v)
            continue;
        float* vp = v->m_matrix ? &v->m_matrix->pos.x : &v->m_placement.x;
        CVector* pp = ((CPlaceable*)p)->GetPosition();
        float d = (pp->z - vp[2]) * (pp->z - vp[2]) + (pp->x - vp[0]) * (pp->x - vp[0]) + (pp->y - vp[1]) * (pp->y - vp[1]);
        if (d < best && CCarEnterExit::IsVehicleStealable((CVehicle*)v, p)) {
            best = d;
            best_veh = v;
        }
    }
    if (!best_veh) {
        return new CTaskSimpleNone;
    }
    return new CTaskComplexEnterCarAsDriver((CVehicle*)best_veh);
}

// 0x667f30 target: ??_GCTaskComplexShuffleSeats@@UAEPAXI@Z

// The original inlines CreateSubTask (0x660b50) here: the EH states of its four `new`s reserve
// 4 states per expansion, and the live 0x328 case uses state 4 (after an earlier 0x516 call).
static inline CTask* CreateSubTask_667fc0(CTaskComplexShuffleSeats* t, int type, CPed* ped) {
    CVehicle* veh = t->m_Veh;
    switch (type) {
        case 0x328:
            return new CTaskSimpleCarShuffle(t->m_Veh, t->ped_door, (CLineUp*)(intptr_t)t->field_24);
        case 0x32b:
            if (veh->m_driver == ped)
                veh->RemoveDriver(1);
            else
                veh->RemovePassenger(ped);
            return new CTaskSimpleCarSetPedInAsPassenger(t->m_Veh, t->target_door, (CLineUp*)(intptr_t)t->field_24);
        case 0x32c:
            veh->RemovePassenger(ped);
            return new CTaskSimpleCarSetPedInAsDriver(t->m_Veh, (CLineUp*)(intptr_t)t->field_24);
        case 0x330: {
            int door = ComputeTargetDoorToExit(ped->m_pVehicle, ped);
            return new CTaskSimpleCarSetPedOut(ped->m_pVehicle, door, true);
        }
        case 0x516:
            if (ped && !(ped->m_nPedFlags & 0x100))
                ped->m_flags |= 1;
            return 0;
    }
    return 0;
}

// 0x667fc0
CTask* CTaskComplexShuffleSeats::CreateFirstSubTask(CPed* p) {
    if (!(m_Veh && CCarEnterExit::IsVehicleHealthy(m_Veh) && (unsigned char)CCarEnterExit::IsPedHealthy(p)))
        return CreateSubTask_667fc0(this, 0, p);
    CreateTaskUtilityLineUpPedWithCar(p);
    return CreateSubTask_667fc0(this, 0x328, p);
}

// 0x6682d0
CTask* CTaskComplexDrivePointRoute::Clone() { return new CTaskComplexDrivePointRoute(m_veh, m_route, m_cruiseSpeed, m_mode, m_desiredCarModel, m_targetRadius, m_drivingStyle); }

// 0x668090
CTask* CTaskComplexEnterCarAsDriver::Clone() {
    CTaskComplexEnterCarAsDriver* t = new CTaskComplexEnterCarAsDriver(m_Car);
    t->m_MoveState = m_MoveState; // sic: written even when the allocation failed
    return t;
}

// 0x668100
CTask* CTaskComplexEnterCarAsPassenger::Clone() {
    CTaskComplexEnterCarAsPassenger* t = new CTaskComplexEnterCarAsPassenger(m_Car, field_1c, flag_10_3);
    t->m_MoveState = m_MoveState; // sic: written even when the allocation failed
    return t;
}

// Both helpers are inlined at their three/two sites in 0x669290 (the original has no calls to them:
// it calls CEventScriptCommand's ctor/dtor and CPad's getters directly from ProcessPed).
static __forceinline void AddScriptCommand_669(CPed* ped, CTask* t) {
    CEventScriptCommand ev(3, t, false);
    ped->GetIntelligence()->AddEvent(&ev, false);
}
static __forceinline bool PadIdle_669(CPad* pad) {
    return !pad || (0.0f == (float)pad->GetAccelerate() && 0.0f == (float)pad->GetSteeringLeftRight() && 0.0f == (float)pad->GetBrake());
}

// first subtask: 0x516 when the vehicle can't be entered (none, +0x490 set, 0x6755e0 / 0x675600, not
// as driver without +0x488, a train with +0x5b9 bit 0); a group leader entering as driver tells the
// group; in a vehicle 0x2cf (this one) / 0x2c0; boats 0x2cb; else 0x320, which for models 0x1cc /
// 0x21b / 0x1bf / 0x1a1 (ped flag +0x40 0x100, not +0x46c bit 0) gets the door from 0x678d90

// 0x668380
CTask* CTaskComplexEnterCar::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    this->m_EnterCarStartTime = gTimeMs;
    CVehicle* veh = m_Car;
    if (!veh || veh->m_pFire || !CCarEnterExit::IsVehicleHealthy(veh) || !CCarEnterExit::IsPedHealthy(ped) || (!flag_10_0 && !veh->m_nMaxPassengers))
        return CreateSubTask(0x516, ped);
    veh = m_Car;
    if (veh->m_nVehicleType == 6 && (((CTrain*)veh)->field_5b9 & 1))
        return CreateSubTask(0x516, ped);
    CPedGroup* g = FindPedGroupOf(ped);
    if (flag_10_0 && !flag_10_1 && !flag_10_2 && g && g->membership.IsLeader(ped)) {
        void* m = CEvent::operator new(sizeof(CEventLeaderEnteredCarAsDriver)); // `new` (the original's EH form) scores lower here for now
        CEvent* lev = m ? ::new (m) CEventLeaderEnteredCarAsDriver(m_Car) : 0;
        CEventGroupEvent ge(ped, lev);
        g->intel.AddEvent((CEvent*)&ge);
    }
    if (ped->m_nPedFlags & 0x100)
        return CreateSubTask(ped->m_pVehicle == m_Car ? 0x2cf : 0x2c0, ped);
    if (m_Car->m_nVehicleType == 5)
        return CreateSubTask(0x2cb, ped);
    CTask* st = CreateSubTask(0x320, ped);
    if (st && (ped->m_physicalFlags & 0x100) && !(ped->m_nPedFlags & 1)) {
        short model = ((CEntity*)m_Car)->m_modelIndex;
        if ((model == 0x1cc || model == 0x21b || model == 0x1bf || model == 0x1a1) && GetNearestCarDoor(ped, m_Car, &m_TargetDoorPos, &m_TargetDoor)) {
            CTaskComplexGoToCarDoorAndStandStill* gd = (CTaskComplexGoToCarDoorAndStandStill*)st; // the 0x320 subtask
            gd->m_TargetDoor = m_TargetDoor;
            gd->m_TargetPt = this->m_TargetDoorPos;
            gd->field_48 = 1;
        }
    }
    return st;
}

// draft: the dragged ped's car (+0x50 -> +0x58c) becomes the enter car at +0xc; flags at +0x10; else subtask 200

// 0x6686c0
CTask* CTaskComplexDragPedFromCar::CreateFirstSubTask(CPed* p) {
    CPed* target = this->dragged_ped;
    if (target && target->m_pVehicle && (target->m_nPedFlags & 0x100) && (target->m_pVehicle->IsPassenger(target) || target->m_pVehicle->IsDriver(target))) {
        if (m_Car)
            ((CEntity*)m_Car)->CleanUpOldReference((CEntity**)&m_Car);
        m_Car = target->m_pVehicle;
        ((CEntity*)m_Car)->RegisterReference((CEntity**)&m_Car);
        CVehicle* veh = m_Car;
        if (veh->m_driver == target)
            flag_10_0 = 1;
        else
            flag_10_0 = 0;
        flag_10_1 = 0;
        flag_10_2 = 1;
        if (veh) {
            if ((veh->m_pHandling->m_nModelFlags & 0x200) == 0 && veh->m_nVehicleType != 9 && veh->m_nVehicleSubType != 2) {
                this->field_1c = ComputeTargetDoorToExit(veh, target);
                return CTaskComplexEnterCar::CreateFirstSubTask(p);
            }
            this->field_1c = 0;
        }
        return CTaskComplexEnterCar::CreateFirstSubTask(p);
    }
    return CreateSubTask(200, p);
}

// draft: the subtask type comes from the event object at +8 (vtable slot 4); 0x387 builds a
// CTask::operator new(0x10) object that takes +0x10 (0x66e7e0 is its ctor, owner not shown)

// 0x6687d0
CTask* CTaskComplexEnterCarAsPassengerWait::CreateNextSubTask(CPed* p) {
    if (!this->m_Car)
        return 0;
    CTask* ev_obj = this->m_pSubTask;
    int ev = ev_obj->GetTaskType();
    if (ev < 0x2d0) {
        if (ev == 0x2cf)
            return 0;
        if (ev != 0xf4) {
            if (ev != 0x2c8)
                return 0;
            if (p->m_nPedFlags & 0x100)
                return 0;
            this->field_14 += 1;
            if (this->field_14 > 0xf)
                return 0;
            if (!this->m_Car)
                return 0;
            return CreateSubTask(0xf4, p);
        }
    } else if (ev != 0x341) {
        if (ev != 0x387)
            return 0;
        if (!this->m_WaitForPed)
            return 0;
        return new CTaskSimpleWaitUntilPedIsInCar(this->m_WaitForPed);
    }
    if (!this->m_Car)
        return 0;
    return CreateSubTask(0x2c8, p);
}

// 0x668920
CTask* CTaskComplexEnterCarAsPassengerWait::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle &&
        ped->m_pVehicle == this->m_Car && ped->m_pVehicle->IsPassenger(ped)) {
        return new CTaskSimpleCarDriveTimed(this->m_Car, 0);
    }
    if (this->m_WaitForPed == 0 && this->m_Car) {
        CVehicle* veh = this->m_Car;
        CTaskComplexEnterCarAsPassengerTimed* r;
        if (this->field_18) {
            int door = ComputeTargetDoorToEnterAsPassenger(veh, 0);
            r = new CTaskComplexEnterCarAsPassengerTimed(veh, door, -1, true);
        } else {
            r = new CTaskComplexEnterCarAsPassengerTimed(veh, 0, -1, true);
        }
        if (!r)
            return 0;
        r->m_MoveState = this->field_1c;
        return r;
    }
    if (!this->m_Car)
        return 0;
    return CreateSubTask(0x387, p);
}

// CreateSubTask (0x664c00) is inlined here in the original: its three `new`s reserve 3 EH states
// per expansion, so the first expansion uses state 0 and the second uses state 3 + 1 = 4.
static inline CTask* CreateSubTask_668b00(CTaskComplexLeaveCarAsPassengerWait* t, int type, CPed* ped) {
    switch (type) {
        case 0x2c0:
            t->SetPedInZerothPassengerSeat(ped);
            return new CTaskComplexLeaveCar(t->field_c, 0, 0, 1, 0);
        case 0x2c5:
            return new CTaskSimpleCarDrive(t->field_c, 0, 0);
        case 0x384: {
            CEntity* veh = (CEntity*)t->field_c;
            CMatrix* m = (CMatrix*)veh->m_matrix;
            CVector up = m->up;
            CVector right = m->right;
            float f = (float)rand() / 32767.0 + 1.0;
            float s = (1.0f - 0.0f) * ((float)rand() / 32767.0) + 0.0f;
            f *= s > 0.5f ? 1.0f : -1.0f;
            float g = (float)rand() / 32767.0 + 1.0;
            veh = (CEntity*)t->field_c;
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

// 0x668b00
CTask* CTaskComplexLeaveCarAsPassengerWait::CreateFirstSubTask(CPed* p) {
    if (!field_c)
        return 0;
    if (GetNextPassengerToLeave() == p)
        return CreateSubTask_668b00(this, 0x2c0, p);
    return CreateSubTask_668b00(this, 0x2c5, p);
}

// 0x668bc0
CTask* CTaskComplexLeaveCarAsPassengerWait::ControlSubTask(CPed* p) {
    CTask* sub = m_pSubTask;
    if (sub->GetTaskType() == 0x2c5 && GetNextPassengerToLeave() == p && sub->MakeAbortable(p, 1, 0)) {
        SetPedInZerothPassengerSeat(p);
        return new CTaskComplexLeaveCar(field_c, 0, 0, 1, 0);
    }
    return sub;
}

// 0x668c90
CTask* CTaskComplexStealCar::CreateNextSubTask(CPed* p) {
    if (!field_c)
        return 0;
    CTask* sub = m_pSubTask;
    int ev = sub->GetTaskType();
    CPed* ped = p;
    CTask* r = 0;
    if (ev > 0x2d6) {
        if (ev != 0x33b)
            return 0;
        r = new CTaskComplexCarDriveMissionFleeScene(field_c);
        if (ped->m_pedType == 0x14)
            ped->m_nFourthPedFlags |= 0x800;
        if (ped->m_pedType == 0x14) {
            CVehicle* veh = ped->m_pVehicle;
            veh->m_vehicleLowerFlagBytes[2] |= 8;
        }
        return r;
    }
    if (ev == 0x2d6) {
        if (ped->m_nPedFlags & 0x100) {
            CVehicle* v = ped->m_pVehicle;
            v->m_autoPilot.m_nCarMission = 1;
            v = ped->m_pVehicle;
            v->m_autoPilot.m_nCruiseSpeed = 0xa;
        }
        return 0;
    }
    if (ev == 0xca)
        return 0;
    if (ev != 0x2bd)
        return 0;
    if (!ped->m_pVehicle || !(ped->m_nPedFlags & 0x100))
        return 0;
    r = new CTaskSimpleSetPedAsAutoDriver(field_c);
    if (ped->m_pedType == 0x14) {
        p->Say(0x92, 0, 1.0f, 0, 0, 0);
    }
    CPed* thief = this->field_1c;
    if (!thief || thief->IsPlayer())
        return r;
    thief->Say(0x91, 0, 1.0f, 0, 0, 0);
    return r;
}

// 0x668e40
CTask* CTaskComplexStealCar::CreateFirstSubTask(CPed* p) {
    if (!field_c) {
        return new CTaskSimplePause(0);
    }
    this->m_enterTimer.start = gTimeMs;
    this->m_enterTimer.length = 0x2710;
    this->m_enterTimer.set = true;
    CPed** slot = &field_1c;
    if (*slot)
        (*slot)->CleanUpOldReference((CEntity**)slot);
    CPed* ref = 0;
    if (field_c) {
        ref = field_c->m_driver;
        if (ref) {
            *slot = ref;
            ref->RegisterReference((CEntity**)slot);
        }
    }
    return new CTaskComplexEnterCarAsDriver(field_c);
}

// 0x668f60
CTask* CTaskComplexStealCar::ControlSubTask(CPed* p) {
    CTask* sub = m_pSubTask;
    if (sub->GetTaskType() != 0x2bd || !m_enterTimer.set)
        return sub;
    if (m_enterTimer.reset) {
        m_enterTimer.start = gTimeMs;
        m_enterTimer.reset = false;
    }
    if (!(m_enterTimer.start + m_enterTimer.length <= gTimeMs) || !sub->MakeAbortable(p, 1, 0))
        return sub;
    return new CTaskSimplePause(0);
}


// 0x6690c0
CTask* CTaskComplexScreamInCarThenLeave::CreateFirstSubTask(CPed* p) {
    if (CTheScripts::IsPlayerOnAMission())
        return CreateSubTask(0x2c2, p);
    field_14.start = gTimeMs;
    field_14.length = 5000;
    field_14.set = true;
    return new CTaskSimpleCarDrive(field_c, 0, 0);
}

// the timer (+0x14) runs out: a car driven by the sub-task (0x2c5) with the ped still able to see
// it gets the ped's next task (0x2c2) unless the ped's car checks pass; otherwise the ped says 0xe3
// or 0x15b and the sub-task is returned

// 0x669170
CTask* CTaskComplexScreamInCarThenLeave::ControlSubTask(CPed* p) {
    bool expired = false;
    if (field_14.set) {
        if (field_14.reset) {
            field_14.start = gTimeMs;
            field_14.reset = false;
        }
        expired = field_14.start + field_14.length <= gTimeMs;
    }
    if (expired && m_pSubTask->GetTaskType() == 0x2c5 && field_c) {
        if ((intptr_t)field_c->m_driver == 0)
            return CreateSubTask(0x2c2, p);
        if (field_c->CanPedStepOutCar(0))
            return CreateSubTask(0x2c2, p);
        if (field_c->CanPedJumpOutCar(p))
            return CreateSubTask(0x2c2, p);
        p->Say(0x15b, 0, 1.0f, 0, 0, 0);
        return m_pSubTask;
    }
    if (m_pSubTask->GetTaskType() == 0x2c5)
        p->Say(0xe3, 0, 1.0f, 0, 0, 0);
    return m_pSubTask;
}

// drives: keeps the vehicle (flag 4 follows the ped's vehicle); out of it: done (IK cleared).
// Upside down for 2 s: CEventCarUpsideDown; a player driving a cop car: CEventCopCarBeingStolen
// to all; then the driver's / passenger's anims and handling, the cigarette remark, the head
// look, random peds kicked out of a car without a driver by a passenger, and the occasional
// driver speech about the speed

// 0x669290
bool CTaskSimpleCarDrive::ProcessPed(CPed* p) {
    CPed* ped = p;
    CVehicle** veh = &m_pVehicle;
    unsigned char audio = 0;
    if (*veh && !(*veh)->m_nVehicleSubType)
        audio = AudioEngine.HasRadioRetuneJustStarted();
    if ((field_5c & 4) && (ped->m_nPedFlags & 0x100) && ped->m_pVehicle && ped->m_pVehicle != *veh) {
        if (*veh)
            (*veh)->CleanUpOldReference((CEntity**)veh);
        *veh = ped->m_pVehicle;
        if (*veh)
            (*veh)->RegisterReference((CEntity**)veh);
    }
    if (!m_pVehicle || !(ped->m_nPedFlags & 0x100)) {
        ped->m_nPedFlags &= ~0x100;
        if (gIkMgr.IsLooking(ped))
            gIkMgr.AbortLookAt(ped, 0xfa);
        return true;
    }
    CPedGroup* group = FindPedGroupOf(ped);
    if (gScrB.IsCarUpsideDown(*veh)) {
        CPlayerPed* pl = FindPlayerPed(-1);
        if (ped != pl && (FindPlayerPed(-1)->m_nPedFlags & 0x100) && ((intptr_t)FindPlayerPed(-1)->m_pVehicle) == (intptr_t)*veh)
            ped->Say(0x22, 0, 1.0f, 0, 0, 0);
        if (!group || (unsigned char)group->membership.IsLeader(ped)) {
            m_nTimePassedSinceCarUpSideDown += GetTimeElapsedInMilliseconds();
            if ((unsigned)m_nTimePassedSinceCarUpSideDown > 2000) {
                CEventCarUpsideDown ev(*veh);
                ped->GetIntelligence()->AddEvent(&ev, false);
            }
        }
    } else
        m_nTimePassedSinceCarUpSideDown = 0;
    if (ped->IsPlayer() && (*veh)->IsLawEnforcementVehicle() && (!*(char*)&field_58 || ((CTaskTimerData*)&field_50)->IsOutOfTime())) {
        field_50 = gTimeMs;
        field_54 = 2000;
        *(char*)&field_58 = 1;
        CEventCopCarBeingStolen ev(ped, *veh);
        GetEventGlobalGroup()->Add(&ev, 0);
    }
    if ((*veh)->m_nVehicleType == 9 || (*veh)->m_nVehicleSubType == 2 || (*veh)->m_modelIndex == 0x213)
        ped->m_nFourthPedFlags |= 0x100000;
    if (ped->IsPlayer() && (*veh)->m_driver == ped) {
        CPad* pad = ((CPlayerPed*)ped)->GetPad();
        if (gCheatActive[73] && ped->m_weapons[4].type && ped->m_weapons[4].total > 0 && (*veh)->CanPedLeanOut(ped)) {
            CTask* t = new CTaskSimpleGangDriveBy(0, 0, 100.0f, 100, 8, 0);
            AddScriptCommand_669(ped, t);
        }
        CVehicle* pv = ped->m_pVehicle;
        if (pv->m_modelIndex != 0x23a && pv->m_nVehicleType == 6 && !((CTrain*)pv)->m_aDoors[2].IsClosed()) {
            if (PadIdle_669(pad)) {
                int a = CVehicleAnimGroupData::GetAnimGroup((*veh)->m_pHandling->m_nAnimGroup, 0x182);
                ped->m_pVehicle->ProcessOpenDoor(ped, 10, a, 0x182, 1.0f);
            }
        } else if (ped->m_pVehicle->m_nVehicleType != 0 || ((CAutomobile*)ped->m_pVehicle)->m_damageManager.GetDoorStatus(2) != 1) {
            (*veh)->ProcessDrivingAnims(ped, audio);
            ProcessBopping(ped, true);
        } else if (!ped->m_pVehicle->IsDoorMissing(2)) {
            CAnimBlendAssociation* anim = GetAssociation(ped->m_rwObject, 0x182);
            CVehicle* cv = ped->m_pVehicle;
            bool doorAnim = (cv->m_nGettingOutFlags & 1) || (cv->m_nGettingInFlags & 1);
            if (!doorAnim && !anim) {
                if (PadIdle_669(pad)) {
                    ped->m_pVehicle->SetGettingOutFlags(1);
                    field_5c |= 0x20;
                    StartAnimDoorCloseRolling(ped);
                    return false;
                }
            } else if (anim) {
                int id = anim->animId;
                int a = CVehicleAnimGroupData::GetAnimGroup((*veh)->m_pHandling->m_nAnimGroup, id);
                float blend = anim->currentTime;
                ped->m_pVehicle->ProcessOpenDoor(ped, 10, a, 0x182, blend);
            }
            ProcessBopping(ped, false);
        }
    } else if ((*veh)->m_driver == ped) {
        (*veh)->ProcessDrivingAnims(ped, audio);
        ProcessBopping(ped, true);
    } else if ((*veh)->IsPassenger(ped)) {
        if (!(field_5c & 0x18)) {
            if ((*veh)->GetRideAnimData()) {
                int* g = (int*)(*veh)->GetRideAnimData();
                CAnimManager::BlendAnimation(ped->m_rwObject, *g, 0xcd, 8.0f);
            }
            field_5c |= 0x10;
        }
        ProcessBopping(ped, true);
        if (ped->IsPlayer() && (unsigned char)CGameLogic::IsCoopGameGoingOn() && ped->m_weapons[4].type && ped->m_weapons[4].total > 0 && (*veh)->CanPedLeanOut(ped) && gCamera.m_cams[gCamera.m_nActiveCam].GetMode() == 0x31) {
            char notRear = 1;
            if ((*veh)->m_passengers[1] == ped)
                notRear = 0;
            CTask* t = new CTaskSimpleGangDriveBy(0, 0, 100.0f, 100, 8, notRear);
            AddScriptCommand_669(ped, t);
        }
    }
    CEntity* held = ped->GetHeldEntity();
#ifdef GTA_PORT
    // Port: the drink-anim chance was rolled every frame (docs/fps T11). It rolls on 30 fps ticks only (every frame
    // at 30 fps); no RandomRange call on the other frames.
    if (held && held->m_modelIndex == gModelId && !gIkMgr.IsLooking(ped) && Port30Tick() &&
        RandomRange(0, 0x3c) == 0xf) {
#else
    if (held && held->m_modelIndex == gModelId && !gIkMgr.IsLooking(ped) && RandomRange(0, 0x3c) == 0xf) {
#endif
        CTask* f = ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x133);
        if (f) {
            if ((*veh)->IsPassenger(ped))
                ((CTaskSimpleHoldEntity*)f)->PlayAnim(0xaa, 0);
            else
                ((CTaskSimpleHoldEntity*)f)->PlayAnim(0xa9, 0);
        }
    }
    if (GetAssociation(ped->m_rwObject, 0xa9)) {
        if (gIkMgr.IsLooking(ped))
            gIkMgr.AbortLookAt(ped, 0xfa);
        if (m_nBoppingStartTime != -1)
            m_nBoppingStartTime = -1;
    } else
        TriggerIK(ped);
    if (ped->m_createdBy == 1 && !FindPedGroupOf(ped)) {
        CVehicle* cv = *veh;
        if (!cv->m_driver && cv->m_passengers[0] == ped) {
            if (!*(char*)&timer_set) {
                timer_start = gTimeMs;
                timer_length = 4000;
                *(char*)&timer_set = 1;
            }
            if (((CTaskTimerData*)&timer_start)->IsOutOfTime()) {
                CTaskComplexSequence* seq = new CTaskComplexSequence;
                seq->AddTask(new CTaskComplexLeaveCar(*veh, 0, 0, 1, 0));
                seq->AddTask(new CTaskComplexCarDriveWander(*veh, 0, 10.0f));
                AddScriptCommand_669(ped, (CTask*)seq);
            }
        } else
            *(char*)&timer_set = 0;
    }
#ifdef GTA_PORT
    // Port: the passenger remarks came every 0x4000 frames, 5.5x more often at 165 fps (docs/fps T9). They count
    // the frames of a 30 fps game instead (m_FrameCounter itself at 30 fps) and test on 30 fps ticks only. Statics,
    // as the frame counter is global: updated once per frame, for every passenger processed in that frame.
    static unsigned s_remarkFrame30;
    static unsigned s_remarkLastFrame = ~0u;
    if (CTimer::m_FrameCounter != s_remarkLastFrame) {
        s_remarkLastFrame = CTimer::m_FrameCounter;
        if (PortK() == 1.0f)
            s_remarkFrame30 = CTimer::m_FrameCounter;
        else if (Port30Tick())
            ++s_remarkFrame30;
    }
    if (Port30Tick() && !((ped->m_randomSeed + s_remarkFrame30) & 0x3fff)) {
#else
    if (!((ped->m_randomSeed + CTimer::m_FrameCounter) & 0x3fff)) {
#endif
        CPed* drv = (*veh)->m_driver;
        if (drv && drv != ped && drv->IsPlayer()) {
            if ((*veh)->m_vecMoveSpeed.Magnitude2D() > 0.7f)
                ped->Say(0x20, 0, 1.0f, 0, 0, 0);
            if ((*veh)->m_vecMoveSpeed.Magnitude2D() < (double)0.1f) // sic: the original compares in double with (double)0.1f (0x8a1d10 = 0x3fb99999a0000000)
                ped->Say(0x27, 0, 1.0f, 0, 0, 0);
            ped->Say(0x29, 0, 1.0f, 0, 0, 0);
        }
    }
    return false;
}

// the next subtask after the subtask (by its type) ended: drive once in a vehicle, else get in
// again, any car as driver, or the slot-12 task

// 0x669c50
CTask* CTaskComplexCarDrive::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CEntity** veh = (CEntity**)&m_Veh;
    char asDriver = field_1c;
    void* m;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2c5:
            return CreateFirstSubTask(p);
        case 0x2bd:
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                return CreateSubTask(0x2c5, ped);
            goto any_car;
        case 0x2bc:
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                return CreateSubTask(0x2c5, ped);
            return 0;
        case 0x2ca:
            if (!*veh) {
                if (!asDriver)
                    return 0;
                goto any_car;
            }
            return CreateSubTask(asDriver ? 0x2bd : 0x2bc, ped);
        case 0x2cd:
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
                if (*veh)
                    (*veh)->CleanUpOldReference(veh);
                *veh = (CEntity*)ped->m_pVehicle;
                (*veh)->RegisterReference(veh);
                return CreateSubTask(0x2c5, ped);
            }
            if (this->m_DesiredCarModel >= 0)
                return CreateSubTask(0x340, ped);
            return CreateSubTaskCannotGetInCar(p);
        case 0x340:
            if (ped->m_pVehicle && (ped->m_nPedFlags & 0x100)) {
                *veh = (CEntity*)ped->m_pVehicle;
                (*veh)->RegisterReference(veh);
                return CreateSubTask(0x2c5, ped);
            }
            return CreateSubTaskCannotGetInCar(p);
        default:
            return 0;
    }
any_car:
    return new CTaskComplexEnterAnyCarAsDriver;
}

// the first subtask: drive (0x2c5) when the ped sits in the task's vehicle, else get in (0x2bd as
// driver / 0x2bc as passenger, 0x2ca to leave another vehicle), or any car as driver

// The two any-car-as-driver allocations are inlined CreateSubTask (0x667710) calls with case 0x2cd:
// its six EH states reserve 6 per expansion, so the first uses state 0 + 3 and the second 6 + 3.
static inline CTask* CreateSubTask_669f60(CTaskComplexCarDrive* t, int type, CPed* ped) {
    CVehicle* veh = t->m_Veh;
    switch (type) {
        case 0x2c5:
            t->SetUpCar();
            return new CTaskSimpleCarDrive(t->m_Veh, 0, 0);
        case 0x2bc:
            return new CTaskComplexEnterCarAsPassenger(veh, 0, false);
        case 0x2bd:
            return new CTaskComplexEnterCarAsDriver(veh);
        case 0x2cd:
            return new CTaskComplexEnterAnyCarAsDriver();
        case 0x2ca:
            return new CTaskComplexLeaveAnyCar(0, 1, 0);
        case 0x60d: {
            CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            return new CTaskSimpleCreateCarAndGetIn(p, t->m_DesiredCarModel);
        }
        case 0x65d:
            return GetWanderTaskByPedType(ped);
    }
    return 0;
}

// 0x669f60
CTask* CTaskComplexCarDrive::CreateFirstSubTask(CPed* p) {
    CTask* first = 0;
    if (!m_Veh) {
        if (p->m_pVehicle && (p->m_nPedFlags & 0x100)) {
            m_Veh = p->m_pVehicle;
            m_Veh->RegisterReference((CEntity**)&m_Veh);
            first = CreateSubTask(0x2c5, p);
        } else if (field_1c)
            first = CreateSubTask_669f60(this, 0x2cd, p);
    } else {
        if (p->m_pVehicle && (p->m_nPedFlags & 0x100)) {
            if (p->m_pVehicle == m_Veh)
                first = CreateSubTask(0x2c5, p);
            else
                first = CreateSubTask(0x2ca, p);
        } else if (m_Veh->m_nVehicleType == 9) {
            if (field_1c)
                first = CreateSubTask(0x2bd, p);
            else
                first = CreateSubTask(0x2bc, p);
        } else {
            CUpsideDownCarCheck check;
            if (check.IsCarUpsideDown(m_Veh)) {
                if (field_1c)
                    first = CreateSubTask_669f60(this, 0x2cd, p);
            } else
                first = field_1c ? CreateSubTask(0x2bd, p) : CreateSubTask(0x2bc, p);
        }
    }
    return first;
}

// in the vehicle: on from driving (0x2c5) through slot 13, or after a 0x396 the vehicle is taken
// over and driven

// 0x66a0a0
CTask* CTaskComplexCarDrive::ControlSubTask(CPed* p) {
    CTask* ret = m_pSubTask;
    if (p->m_pVehicle && (p->m_nPedFlags & 0x100)) {
        switch (ret->GetTaskType()) {
        case 0x2c5:
            ret = Drive(p);
            break;
        case 0x396:
            if (p->m_pVehicle && (p->m_nPedFlags & 0x100)) {
                CEntity** veh = (CEntity**)&m_Veh;
                *veh = (CEntity*)p->m_pVehicle;
                (*veh)->RegisterReference(veh);
                ret = CreateSubTask(0x2c5, p);
            }
            break;
        }
        return ret;
    }
    return ret;
}

// 0x66a130
bool CTaskComplexDriveToPoint::IsWayBlocked(CPed* p) {
    CPed* ped = p;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float x = pp->x - this->m_Point.x;
    float y = pp->y - this->m_Point.y;
    float z = pp->z - this->m_Point.z;
    float d2 = x * x + y * y + z * z;
    if (d2 > 36.0f)
        return false;
    CPedIntelligence* in = ped->m_intelligence;
    if (FindEntityNearTarget(ped, &in->m_pedScanner.m_apEntities[0], 16))
        return true;
    return FindEntityNearTarget(ped, &in->m_vehicleScanner.m_apEntities[0], 16) != 0;
}

// the deleting dtors 0x668060, 0x668590, 0x6685c0, 0x6685f0, 0x668620, 0x668650 are annotated in their classes'
// units (ctor units; the deleting dtor inlines the class's own dtor, so the dtor's unit has the annotation)
