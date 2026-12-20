#define CEVENT_CTOR_OUT_OF_LINE
// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/EnterCarSubtaskFactory.cpp) kept whole; named by content. Restored after the class split lost matches.
// big slots). Class names from RTTI; slot names are placeholders (see the base headers).
#include <intrin.h>
#include "Common.h"
#include <stddef.h>
#include "Task.h"
#include "IkMgr.h"
#include "DriveTarget.h"
#include "PlayerInfo.h"
#include "Text.h"
#include "EventGroup.h"
#include "Pad.h"
#include "DamageMgr.h"
#include <stdlib.h>
#include <math.h>
#include "tasks/TaskComplexClasses.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "tasks/TaskSimpleClasses.h"
#include "LineUp.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "events/EventClasses.h"
#include "PointRoute.h"
#include "DamageMgr.h"
#include "events/EventGlobalGroup.h"
#include "CarEnterExit.h"

extern const float gEnterCarMaxDragSpeed;        // 0x8ba1cc 0.1f
extern const float gEnterCarPlayerMaxDragSpeed;  // 0x8ba1d0 0.2f
extern unsigned char gPlayerIndex;                                              // 0xc100bc
extern char gJackHelpShown_661;                                                     // 0xc98f99 the "JCK_HLP" help was shown
extern CText gText;                                                                 // 0x949960
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0

// 0x661d10
CPointRoute& CPointRoute::CopyFrom_661d10(const CPointRoute& source) {
    count = source.count;
    for (int i = 0; i < count; ++i)
        points[i] = source.points[i];
    return *this;
}

// the subtask of the given type for the current step (+0x14 door, +0x38 seat / anim index, +0x2c the
// door position, flags +0x10 bit 0 as driver, 1 / 2 ...); 0x516 (done): the leftovers of an
// abandoned entry are undone (cop car stolen / leader quit events, the vehicle's +0x3d0 from +0x48)

extern const float gEnterCarTargetRadius;       // 0x8b9c7c 0.5f
extern const float gEnterCarSlowDownDistance;   // 0x8b9c80 4.0f
extern const float gEnterCarMaxSeekDistance;    // 0x8b9c84 50.0f
extern const int gEnterCarMaxSeekTime;          // 0x8b9c88 30000

inline CEventLeaderQuitEnteringCarAsDriver::CEventLeaderQuitEnteringCarAsDriver() {}

// 0x661df0
CTask* CTaskComplexEnterCar::CreateSubTask(int type, CPed* ped) {
    CTask* sub = 0;
    switch (type) {
        case 0x2cf:
            sub = new CTaskSimpleCarDriveTimed(m_Car, -1);
            break;
        case 0x2c0:
            sub = new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
            break;
        case 0x320:
            sub = new CTaskComplexGoToCarDoorAndStandStill(m_Car, m_MoveState, flag_10_0, field_1c,
                                                           gEnterCarTargetRadius, gEnterCarSlowDownDistance,
                                                           gEnterCarMaxSeekDistance, gEnterCarMaxSeekTime);
            break;
        case 0xcb:
            sub = new CTaskSimpleStandStill(0, false, false, 8.0f);
            break;
        case 0x32a:
            sub = new CTaskSimpleCarWaitForDoorNotToBeInUse(m_Car, m_TargetDoor, field_18);
            break;
        case 0x321:
            sub = new CTaskSimpleCarAlign(m_Car, &m_TargetDoorPos, m_TargetDoor, line_up);
            break;
        case 0x322:
            sub = new CTaskSimpleCarOpenDoorFromOutside(m_Car, m_TargetDoor, line_up, flag_10_1);
            break;
        case 0x323:
            sub = new CTaskSimpleCarOpenLockedDoorFromOutside(m_Car, m_TargetDoor, (CDriveTarget*)line_up);
            break;
        case 0x324:
            sub = new CTaskSimplePickUpBike(m_Car, m_TargetDoor, line_up);
            break;
        case 0x334:
            if (ped && ped->IsPlayer() && !gJackHelpShown_661) {
                gJackHelpShown_661 = 1;
                SetHelpMessage(gText.Get("JCK_HLP"), 0, 0, 0);
            }
            sub = new CTaskSimpleCarSlowDragPedOut(m_Car, m_TargetDoor, line_up, flag_10_2);
            break;
        case 0x327:
            sub = new CTaskSimpleCarGetIn(m_Car, m_TargetDoor, line_up);
            break;
        case 0x325:
            sub = new CTaskSimpleCarCloseDoorFromInside(m_Car, m_TargetDoor, line_up);
            break;
        case 0x328:
            sub = new CTaskSimpleCarShuffle(m_Car, m_TargetDoor, line_up);
            break;
        case 0x32c:
            sub = new CTaskSimpleCarSetPedInAsDriver(m_Car, line_up);
            break;
        case 0x32b:
            sub = new CTaskSimpleCarSetPedInAsPassenger(m_Car, m_TargetDoor, line_up);
            break;
        case 0x330:
            sub = new CTaskSimpleCarSetPedOut(m_Car, m_TargetDoor, true);
            break;
        case 0x2cb:
            sub = new CTaskComplexEnterBoatAsDriver(m_Car);
            break;
        case 0xd0: {
            if (m_TargetDoor == 10 || m_TargetDoor == 11)
                sub = new CTaskComplexFallAndGetUp(0x1b, 0, 2000);
            else
                sub = new CTaskComplexFallAndGetUp(0x19, 0, 2000);
            if (FindPlayerPed(-1) == ped)
                gPlayerInfos[gPlayerIndex].SetLastTargetVehicle(m_Car);
            if (ped && !(ped->m_nPedFlags & 0x100))
                ped->m_flags |= 1;
            if (m_Car)
                CTaskSimpleCarSetPedOut::PositionPedOutOfCollision(ped, m_Car, m_TargetDoor);
            if (m_Car) {
                m_Car->m_nNumGettingIn -= field_28;
                field_28 = 0;
                m_Car->ClearGettingInFlags(m_DoorFlagsSet);
                m_DoorFlagsSet = 0;
                if (!m_Car->IsDoorMissingU32(m_TargetDoor) && m_Car->m_nVehicleType == 0) {
                    if (((CAutomobile*)m_Car)->m_damageManager.GetDoorStatus_Component(m_TargetDoor) == 0 ||
                        ((CAutomobile*)m_Car)->m_damageManager.GetDoorStatus_Component(m_TargetDoor) == 2) {
                        int status = ((CAutomobile*)m_Car)->m_damageManager.GetDoorStatus_Component(m_TargetDoor) + 1;
                        ((CAutomobile*)m_Car)->m_damageManager.SetDoorStatus_Component(m_TargetDoor, status);
                    }
                }
            }
            break;
        }
        case 0x33d: {
            CVector side = m_Car->m_matrix->right;
            int door = m_TargetDoor;
            if ((unsigned)(door - 10) <= 1)
                side *= -1.0f;
            sub = new CTaskSimpleWaitUntilPedIsOutCar(field_40, &side);
            break;
        }
        case 0x326:
            sub = new CTaskSimpleCarCloseDoorFromOutside(m_Car, m_TargetDoor, line_up);
            break;
        case 0x516: {
            sub = 0;
            if (ped) {
                if (!(ped->m_nPedFlags & 0x100) && !(ped->m_flags & 1)) {
                    _ReadWriteBarrier();
                    ped->m_flags |= 1;
                    if (m_Car && m_TargetDoor)
                        CTaskSimpleCarSetPedOut::PositionPedOutOfCollision(ped, m_Car, m_TargetDoor);
                }
                if (ped->IsPlayer() && m_Car && m_Car->IsLawEnforcementVehicle() && flag_10_0 && !flag_10_1 && !flag_10_2 && m_DoorFlagsSet) {
                    CEventCopCarBeingStolen ev(ped, m_Car);
                    GetEventGlobalGroup()->Add(&ev, false);
                }
                if (!(ped->m_nPedFlags & 0x100) && flag_10_0 && !flag_10_1 && !flag_10_2) {
                    CPedGroup* g = FindPedGroupOf(ped);
                    if (g && (char)g->membership.IsLeader(ped)) {
                        CEvent* e = new CEventLeaderQuitEnteringCarAsDriver;
                        CEventGroupEvent ge(ped, e);
                        g->intel.AddEvent(&ge);
                    }
                }
                if (ped->IsPlayer() && !(ped->m_nPedFlags & 0x100) && m_Car && (intptr_t)m_Car->m_driver && !flag_10_1) {
                    if (m_CruiseSpeed >= 0.0f)
                        m_Car->m_autoPilot.m_nCruiseSpeed = (char)(int)m_CruiseSpeed;
                } else if (!ped->IsPlayer() && (ped->m_nPedFlags & 0x100) && m_Car && m_CruiseSpeed >= 0.0f)
                    m_Car->m_autoPilot.m_nCruiseSpeed = (char)(int)m_CruiseSpeed;
            }
            break;
        }
        case 0xc8:
            sub = new CTaskSimpleNone;
            break;
    }
    return sub;
}

// ---- 0x662780 CTaskComplexEnterCar::CreateNextSubTask (CreateNextSubTask), for Tasks/TaskTypes/EnterCarSubtaskFactory.cpp ----
// (needs "Task.h", "tasks/TaskComplexClasses.h", "Placeable.h", "PedIntelligence.h", "PedGroup.h",
// "events/EventClasses.h")
extern unsigned char gPlayerIndex;                // 0xc100bc
bool CarHasDoorToClose(CVehicle* veh, int door);            // 0x675530 the door is usable
int ComputeTargetDoorToExit(CVehicle* veh, CPed* ped);             // 0x675820 the ped's seat
int ComputePassengerIndexFromCarDoor(CVehicle* veh, int door);         // 0x675900 seat index for the door
extern int gGameLogicState; // 0x9e2358

static inline CPedIntelligence* Intel_6627(CPed* ped) { return ped->m_intelligence; }
static inline CEventGroup* Events_6627(CPed* ped) {
    return ped->m_intelligence->GetEventGroup();
}

// next subtask after the finished one (field_8): quitting (+0x3c) ends through 0x516 / 0x330; else
// 0x320 (at the door) -> 0x32a (door in use, wait) or the door marked in use and 0x321 (bikes and
// quads: CreateNextSubTask_AfterSimpleCarAlign); 0x322 / 0x324 (open door) -> too fast (0xd0 / 0x516), the occupant dragged out
// (0x334), 0x326 / 0x327; 0x327 -> 0x325 (door usable) / 0x328 / 0x32c / 0x32b; 0x325 -> 0x328 /
// 0x32c / 0x32b; 0x334 -> 0x33d / 0x327; 0x331 -> 0x32c; 0x323 -> 0xcb; 0x328 -> 0x32c; the rest 0x516

// 0x662780
CTask* CTaskComplexEnterCar::CreateNextSubTask(CPed* ped) {
    CTask* pNextSubTask = 0;
    if (m_bAborting) {
        switch (m_pSubTask->GetTaskType()) {
            case 0x32b:
            case 0x32c:
                return pNextSubTask = CreateSubTask(0x330, ped);
            case 0xc8:
            case 0xcb:
            case 0xd0:
            case 0x2c0:
            case 0x2cb:
            case 0x2cf:
            case 0x320:
            case 0x321:
            case 0x322:
            case 0x323:
            case 0x324:
            case 0x325:
            case 0x326:
            case 0x327:
            case 0x328:
            case 0x32a:
            case 0x330:
            case 0x331:
            case 0x334:
            case 0x33d:
                return pNextSubTask = CreateSubTask(0x516, ped);
        }
    } else if (!m_Car || !CCarEnterExit::IsVehicleHealthy(m_Car)) {
        pNextSubTask = CreateSubTask(0x516, ped);
    } else {
        switch (m_pSubTask->GetTaskType()) {
            case 0x2c0:
                if (ped->m_nPedFlags & 0x100)
                    return pNextSubTask = CreateSubTask(0x516, ped);
                if (flag_10_0 && m_Car->m_nVehicleType == 5)
                    return pNextSubTask = CreateSubTask(0x2cb, ped);
                return pNextSubTask = CreateSubTask(0x320, ped);
            case 0x320: {
                CTaskComplexGoToCarDoorAndStandStill* p = (CTaskComplexGoToCarDoorAndStandStill*)m_pSubTask;
                if (!p->arrived) {
                    return pNextSubTask = CreateSubTask(0x516, ped);
                }
                m_TargetDoor = p->m_TargetDoor;
                m_TargetDoorPos = p->m_TargetPt;
                field_18 = ComputeTargetDoorOppositeToFlag();
                if (CCarEnterExit::IsCarDoorInUse(m_Car, m_TargetDoor, field_18)) {
                    if (ped->IsPlayer()) {
                        ped->m_playerData->m_fMoveBlendRatio = 0.0f;
                        ped->SetMoveState(1);
                        ((CPlayerPed*)ped)->SetRealMoveAnim();
                    } else {
                        ped->SetMoveState(1);
                        ped->SetMoveAnim();
                    }
                    return pNextSubTask = CreateSubTask(0x32a, ped);
                }
                if (!CCarEnterExit::IsCarDoorReady(m_Car, m_TargetDoor) && !CCarEnterExit::CarHasPartiallyOpenDoor(m_Car, m_TargetDoor)) {
                    return pNextSubTask = CreateSubTask(0x516, ped);
                }
                SetVehicleFlags(ped);
                PrepareVehicleForPedEnter(ped);
                PreparePedForVehicleEnter(ped);
                CreateTaskUtilityLineUpPedWithCar(ped);
                if (m_Car->m_nVehicleType == 9 || m_Car->m_nVehicleSubType == 2)
                    return pNextSubTask = CreateNextSubTask_AfterSimpleCarAlign(ped);
                return pNextSubTask = CreateSubTask(0x321, ped);
            }
            case 0x321:
                return pNextSubTask = CreateNextSubTask_AfterSimpleCarAlign(ped);
            case 0x32a:
                if (!CCarEnterExit::IsCarDoorReady(m_Car, m_TargetDoor) && !CCarEnterExit::CarHasPartiallyOpenDoor(m_Car, m_TargetDoor)) {
                    return pNextSubTask = 0;
                }
                SetVehicleFlags(ped);
                PrepareVehicleForPedEnter(ped);
                PreparePedForVehicleEnter(ped);
                CreateTaskUtilityLineUpPedWithCar(ped);
                if (m_Car->m_nVehicleType == 9 || m_Car->m_nVehicleSubType == 2)
                    return pNextSubTask = CreateNextSubTask_AfterSimpleCarAlign(ped);
                return pNextSubTask = CreateSubTask(0x321, ped);
            case 0x323:
                if (m_Car && m_CruiseSpeed >= 0.0f)
                    m_Car->m_autoPilot.m_nCruiseSpeed = (char)(int)m_CruiseSpeed;
                return pNextSubTask = CreateSubTask(0xcb, ped);
            case 0x331:
                CCarEnterExit::MakeUndraggedPassengerPedsLeaveCar(m_Car, field_40, ped);
                return pNextSubTask = CreateSubTask(0x32c, ped);
            case 0x322:
            case 0x324:
                if ((!ped->IsPlayer() && m_Car->m_vecMoveSpeed.Magnitude2D() > gEnterCarMaxDragSpeed) ||
                    (ped->IsPlayer() && m_Car->m_vecMoveSpeed.Magnitude2D() > gEnterCarPlayerMaxDragSpeed)) {
                    ped->m_flags |= 1;
                    if (!ped->IsPlayer())
                        return pNextSubTask = CreateSubTask(0xd0, ped);
                    return pNextSubTask = CreateSubTask(0x516, ped);
                }
                if (flag_10_1) {
                    flag_10_1 = 0;
                    return pNextSubTask = CreateSubTask(0x516, ped);
                }
                if (!flag_10_2 && !CCarEnterExit::IsCarSlowJackRequired(m_Car, m_TargetDoor, ped)) {
                    return pNextSubTask = CreateSubTask(0x327, ped);
                }
                field_40 = CCarEnterExit::ComputeSlowJackedPed(m_Car, m_TargetDoor);
                if (field_40)
                    field_40->RegisterReference((CEntity**)&field_40);
                if (!flag_10_2) {
                    CPed* occ = field_40;
                    if (!occ || PedsInSameGroup(occ, ped) || (occ->m_nPedFlags & 0x20000000)) {
                        if (occ && flag_10_0 && m_Car->IsDriver(occ)) {
                            if (CarHasDoorToClose(m_Car, m_TargetDoor))
                                return pNextSubTask = CreateSubTask(0x326, ped);
                            return pNextSubTask = CreateSubTask(0x516, ped);
                        }
                        if (occ && !flag_10_0) {
                            int seat = ComputePassengerIndexFromCarDoor(m_Car, m_TargetDoor);
                            if (occ == m_Car->m_passengers[seat]) {
                                if (CarHasDoorToClose(m_Car, m_TargetDoor))
                                    return pNextSubTask = CreateSubTask(0x326, ped);
                                return pNextSubTask = CreateSubTask(0x516, ped);
                            }
                        }
                        return pNextSubTask = CreateSubTask(0x327, ped);
                    }
                }
                if (field_40 && field_40->IsPlayer() && gGameLogicState == 2) {
                    CTask* t = CreateSubTask(0x516, ped);
                    CPedGroup* g = FindPedGroupOf(field_40);
                    if (g && (char)g->membership.IsLeader(field_40)) {
                        CEvent* e = new CEventLeaderQuitEnteringCarAsDriver;
                        CEventGroupEvent ge(field_40, e);
                        g->intel.AddEvent(&ge);
                    }
                    return pNextSubTask = t;
                }
                if (field_40) {
                    CTask* t = CreateSubTask(0x334, ped);
                    CTask* st = new CTaskComplexCarSlowBeDraggedOutAndStandUp(m_Car, m_TargetDoor);
                    field_40->m_intelligence->AddTaskPrimaryMaybeInGroup(st, true);
                    CEventDraggedOutCar ev(m_Car, (CEntity*)ped, m_Car->m_driver == field_40);
                    field_40->m_intelligence->GetEventGroup()->Add(&ev, true);
                    if (m_Car->m_driver == field_40) {
                        CPedGroup* g = FindPedGroupOf(field_40);
                        if (g && (char)g->membership.IsLeader(field_40)) {
                            CEvent* e = new CEventLeaderExitedCarAsDriver;
                            CEventGroupEvent ge(field_40, e);
                            g->intel.AddEvent(&ge);
                        }
                    }
                    return pNextSubTask = t;
                }
                if (flag_10_2) {
                    if (m_Car->m_nVehicleType == 0) {
                        CDamageManager* dm = &((CAutomobile*)m_Car)->m_damageManager;
                        int s = dm->GetDoorStatus_Component(m_TargetDoor);
                        if (s == 0 || ((CAutomobile*)m_Car)->m_damageManager.GetDoorStatus_Component(m_TargetDoor) == 2)
                            ((CAutomobile*)m_Car)->m_damageManager.SetDoorStatus_Component(m_TargetDoor,
                                ((CAutomobile*)m_Car)->m_damageManager.GetDoorStatus_Component(m_TargetDoor) + 1);
                    }
                    return pNextSubTask = CreateSubTask(0x516, ped);
                }
                return pNextSubTask = CreateSubTask(0x327, ped);
            case 0x334:
                if (flag_10_2) {
                    flag_10_2 = 0;
                    if (!field_40)
                        return pNextSubTask = CreateSubTask(0x516, ped);
                    return pNextSubTask = CreateSubTask(0x33d, ped);
                } else
                    return pNextSubTask = CreateSubTask(0x327, ped);
            case 0x327: {
                CCarEnterExit::MakeUndraggedPassengerPedsLeaveCar(m_Car, field_40, ped);
                bool pushed = false;
                if (flag_10_0 && ped->IsPlayer() && m_Car->m_nVehicleType == 0 &&
                    m_Car->m_nVehicleSubType != 4 && m_Car->m_nVehicleSubType != 3 &&
                    (gPads[0].GetAccelerate() >= 255 || gPads[0].GetBrake() >= 255)) {
                    CDamageManager* dm = &((CAutomobile*)m_Car)->m_damageManager;
                    if ((dm->GetDoorStatus_Component(m_TargetDoor) == 0 ||
                         ((CAutomobile*)m_Car)->m_damageManager.GetDoorStatus_Component(m_TargetDoor) == 2) &&
                        CarHasDoorToClose(m_Car, m_TargetDoor))
                        ((CAutomobile*)m_Car)->m_damageManager.SetDoorStatus_Component(m_TargetDoor,
                            ((CAutomobile*)m_Car)->m_damageManager.GetDoorStatus_Component(m_TargetDoor) + 1);
                    pushed = true;
                }
                if (CarHasDoorToClose(m_Car, m_TargetDoor) && !pushed) {
                    return pNextSubTask = CreateSubTask(0x325, ped);
                }
                if (!flag_10_0) {
                    return pNextSubTask = CreateSubTask(0x32b, ped);
                }
                if (m_TargetDoor != 8 || m_Car->m_nVehicleType != 0 ||
                    ((m_Car->m_pHandling->m_nModelFlags >> 9) & 1)) {
                    return pNextSubTask = CreateSubTask(0x32c, ped);
                }
                if (m_Car->m_driver) {
                    CEventDraggedOutCar ev(m_Car, (CEntity*)ped, true);
                    m_Car->m_driver->m_intelligence->GetEventGroup()->Add(&ev, true);
                    CPed* d = m_Car->m_driver;
                    CTask* t;
                    if (d->IsAlive())
                        t = new CTaskComplexLeaveCarAndDie(m_Car, ComputeTargetDoorToExit(m_Car, d), 0);
                    else
                        t = new CTaskComplexLeaveCar(m_Car, ComputeTargetDoorToExit(m_Car, d), 0, 0, 1);
                    m_Car->m_driver->m_intelligence->AddTaskPrimaryMaybeInGroup(t, true);
                }
                return pNextSubTask = CreateSubTask(0x328, ped);
            }
            case 0x325:
                if (!m_Car || !CCarEnterExit::IsVehicleHealthy(m_Car) || !CCarEnterExit::IsPedHealthy(ped)) {
                    return pNextSubTask = CreateSubTask(0x516, ped);
                }
                if (flag_10_0 && m_TargetDoor == 8) {
                    if (m_Car->m_driver) {
                        CEventDraggedOutCar ev(m_Car, (CEntity*)ped, true);
                        m_Car->m_driver->m_intelligence->GetEventGroup()->Add(&ev, true);
                        CPed* d = m_Car->m_driver;
                        CTask* t;
                        if (d->IsAlive() && m_Car->m_driver->m_fHealth > 0.0f)
                            t = new CTaskComplexLeaveCar(m_Car, ComputeTargetDoorToExit(m_Car, m_Car->m_driver), 0, 0, 1);
                        else
                            t = new CTaskComplexLeaveCarAndDie(m_Car, ComputeTargetDoorToExit(m_Car, m_Car->m_driver), 0);
                        m_Car->m_driver->m_intelligence->AddTaskPrimaryMaybeInGroup(t, true);
                    }
                    if ((m_Car->m_pHandling->m_nModelFlags >> 9) & 1)
                        return pNextSubTask = CreateSubTask(0x32c, ped);
                    return pNextSubTask = CreateSubTask(0x328, ped);
                }
                if (flag_10_0)
                    return pNextSubTask = CreateSubTask(0x32c, ped);
                return pNextSubTask = CreateSubTask(0x32b, ped);
            case 0x328:
                return pNextSubTask = CreateSubTask(0x32c, ped);
            case 0x2cb:
            case 0x2cf:
            case 0x326:
            case 0x32b:
            case 0x32c:
            case 0x33d:
            case 0xc8:
            case 0xcb:
            case 0xd0:
                return pNextSubTask = CreateSubTask(0x516, ped);
        }
    }
    return pNextSubTask;
}

// for Tasks/TaskTypes/EnterCarSubtaskFactory.cpp (headers as Tasks/TaskTypes/DrivePointRouteAndSeatTasks.cpp; also <stdlib.h>)
bool IsCarQuickJackPossible(CVehicle* veh, int door, CPed* ped); // 0x675620 (always false)
int ComputePassengerIndexFromCarDoor(CVehicle* veh, int door);    // 0x675900 seat index or -1
bool CarHasDoorToClose(CVehicle* veh, int door);       // 0x675530 the door is usable
extern int gGameLogicState;                       // 0x9e2358 game logic state (2: two players)
// the subtask after reaching the door: a moving vehicle (0.1 / 0.2 for players) ends it (0x516 /
// 0xd0); flag 2: open the door (0x322 / 0x323) while it is free; cars: open, or with the seat
// taken drag the occupant out (0x334, CTaskComplexCarSlowBeDraggedOutAndStandUp for the occupant,
// CEventDraggedOutCar) unless friendly (0x326 / 0x327 shuffle cases); bikes: an occupied bike is
// jacked (0x327 from behind (door 0x12) / 0x334, CTaskSimpleBikeJacked for the rider and passenger),
// a free one lying on its side is picked up (0x324), else get on (0x327; +0x614 bit 3 when upright
// but abandoned). Unless +0x429 bit 1, the occupants then look at the ped.

// 0x663770
CTask* CTaskComplexEnterCar::CreateNextSubTask_AfterSimpleCarAlign(CPed* ped) {
    CTask* res = 0;
    if ((!ped->IsPlayer() && m_Car->m_vecMoveSpeed.Magnitude2D() > gEnterCarMaxDragSpeed) ||
        (ped->IsPlayer() && m_Car->m_vecMoveSpeed.Magnitude2D() > gEnterCarPlayerMaxDragSpeed)) {
        ped->m_flags |= 1;
        if (ped->IsPlayer())
            res = CreateSubTask(0x516, ped);
        else
            res = CreateSubTask(0xd0, ped);
        goto tail;
    }
    if (flag_10_1) {
        if (CCarEnterExit::CarHasDoorToOpen(m_Car, m_TargetDoor)) {
            if (CCarEnterExit::CarHasOpenableDoor(m_Car, m_TargetDoor, ped))
                res = CreateSubTask(0x322, ped);
            else
                res = CreateSubTask(0x323, ped);
        } else {
            flag_10_1 = 0;
            res = CreateSubTask(0x516, ped);
        }
        goto tail;
    }
    if (!flag_10_2 && IsCarQuickJackPossible(m_Car, m_TargetDoor, ped))
        goto tail;
    int vt = m_Car->m_nVehicleType;
    if (vt == 9 || m_Car->m_nVehicleSubType == 2) {
        if (CCarEnterExit::IsCarSlowJackRequired(m_Car, m_TargetDoor, ped)) {
            field_40 = CCarEnterExit::ComputeSlowJackedPed(m_Car, m_TargetDoor);
            if (field_40)
                field_40->RegisterReference((CEntity**)&field_40);
            if (field_40 && field_40->IsPlayer() && gGameLogicState == 2) {
                res = CreateSubTask(0x516, ped);
                {
                    CPedGroup* g = FindPedGroupOf(field_40);
                    if (g && (char)g->membership.IsLeader(field_40)) {
                        CEvent* e = new CEventLeaderQuitEnteringCarAsDriver;
                        CEventGroupEvent ge(field_40, e);
                        g->intel.AddEvent(&ge);
                    }
                }
                return res; // sic: no look-at here
            }
            // Keep the two slow-drag cases separate to match the register allocation.
            if (flag_10_2)
                res = CreateSubTask(0x334, ped);
            else if (m_TargetDoor == 0x12)
                res = CreateSubTask(0x327, ped);
            else
                res = CreateSubTask(0x334, ped);
            int door;
            if (m_TargetDoor == 0x12 && !m_Car->m_passengers[0])
                door = 11;
            else
                door = 10;
            field_40->GetIntelligence()->AddTaskPrimaryMaybeInGroup(
                new CTaskSimpleBikeJacked(m_Car, door, field_20, ped, true), true);
            if (field_40 == m_Car->m_driver && m_Car->m_passengers[0]) {
                m_Car->m_passengers[0]->GetIntelligence()->AddTaskPrimaryMaybeInGroup(
                    new CTaskSimpleBikeJacked(m_Car, 11, field_20 + 200, ped, false), true);
                if (m_Car->m_driver == field_40) {
                    CPedGroup* g = FindPedGroupOf(field_40);
                    if (g && (char)g->membership.IsLeader(field_40)) {
                        CEvent* e = new CEventLeaderExitedCarAsDriver;
                        CEventGroupEvent ge(field_40, e);
                        g->intel.AddEvent(&ge);
                    }
                }
            }
            goto tail;
        }
        if (flag_10_2) {
            res = CreateSubTask(0x516, ped);
            goto tail;
        }
        if ((m_Car->m_typeStatus & 0xf8) == 0x20 && m_Car->m_nVehicleType == 9) {
            CMatrix* m = m_Car->m_matrix;
            if (m->right.z < 0.5f && m->right.z > -0.5f && m->at.z > 0.0f) {
                res = CreateSubTask(0x327, ped);
                ((CBike*)m_Car)->m_bikeFlags |= 8;
            } else
                res = CreateSubTask(0x324, ped);
            goto tail;
        }
        res = CreateSubTask(0x327, ped);
    } else {
        // cars
        if (CCarEnterExit::CarHasDoorToOpen(m_Car, m_TargetDoor)) {
            if (CCarEnterExit::CarHasOpenableDoor(m_Car, m_TargetDoor, ped)) {
                if (flag_10_1 || flag_10_2)
                    res = CreateSubTask(0x322, ped);
                else if (m_Car->m_pHandling->m_nAnimGroup + 0x58 == 0x6b && m_TargetDoor == 10 && !m_Car->m_driver)
                    res = CreateSubTask(0x327, ped);
                else
                    res = CreateSubTask(0x322, ped);
            } else {
                res = CreateSubTask(0x323, ped);
            }
            goto tail;
        }
        if (CCarEnterExit::IsCarSlowJackRequired(m_Car, m_TargetDoor, ped)) {
            field_40 = CCarEnterExit::ComputeSlowJackedPed(m_Car, m_TargetDoor);
            if (field_40)
                field_40->RegisterReference((CEntity**)&field_40);
            if (field_40 && field_40->IsPlayer() && gGameLogicState == 2) {
                res = CreateSubTask(0x516, ped);
                {
                    CPedGroup* g = FindPedGroupOf(field_40);
                    if (g && (char)g->membership.IsLeader(field_40)) {
                        CEvent* e = new CEventLeaderQuitEnteringCarAsDriver;
                        CEventGroupEvent ge(field_40, e);
                        g->intel.AddEvent(&ge);
                    }
                }
                goto tail;
            }
            if (!flag_10_2 && (!field_40 || PedsInSameGroup(field_40, ped) || (field_40->m_nPedFlags & 0x20000000))) {
                if (field_40 && flag_10_0 && m_Car->IsDriver(field_40)) {
                    if (CarHasDoorToClose(m_Car, m_TargetDoor))
                        res = CreateSubTask(0x326, ped);
                    else
                        res = CreateSubTask(0x516, ped);
                } else if (field_40 && !flag_10_0 &&
                           field_40 == m_Car->m_passengers[ComputePassengerIndexFromCarDoor(m_Car, m_TargetDoor)]) {
                    if (CarHasDoorToClose(m_Car, m_TargetDoor))
                        res = CreateSubTask(0x326, ped);
                    else
                        res = CreateSubTask(0x516, ped);
                } else
                    res = CreateSubTask(0x327, ped);
                goto tail;
            } else if (flag_10_2 && !field_40) {
                res = CreateSubTask(0x516, ped);
                goto tail;
            }
            // Drag the occupant out.
            res = CreateSubTask(0x334, ped);
            {
                field_40->GetIntelligence()->AddTaskPrimaryMaybeInGroup(
                    new CTaskComplexCarSlowBeDraggedOutAndStandUp(m_Car, m_TargetDoor), true);
                CEventDraggedOutCar ev(m_Car, (CEntity*)ped, m_Car->m_driver == field_40);
                field_40->GetIntelligence()->GetEventGroup()->Add(&ev, true);
                if (m_Car->m_driver == field_40) {
                    CPedGroup* g = FindPedGroupOf(field_40);
                    if (g && (char)g->membership.IsLeader(field_40)) {
                        CEvent* e = new CEventLeaderExitedCarAsDriver;
                        CEventGroupEvent ge(field_40, e);
                        g->intel.AddEvent(&ge);
                    }
                }
            }
            goto tail;
        } else if (flag_10_2) {
            res = CreateSubTask(0x516, ped);
        } else {
            res = CreateSubTask(0x327, ped);
        }
    }
tail:
    if (!(m_Car->m_vehicleFlagBytes[1] & 2)) {
        int time;
        for (int i = 0; i < 8; ++i)
            if (m_Car->m_passengers[i]) {
                if ((char)ped->GetIntelligence()->IsFriendlyWith(m_Car->m_passengers[i]) || PedsInSameGroup(ped, m_Car->m_passengers[i])) {
                    time = 2000 - (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -1000.0);
                } else {
                    time = 6000 - (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -2000.0);
                }
                gIkMgr.LookAt("TaskEnterCar", m_Car->m_passengers[i], ped, time, 5, 0, 0, 0.5f, 0x15e, 3, 0);
            }
        if (m_Car->m_driver) {
            if ((char)ped->GetIntelligence()->IsFriendlyWith(m_Car->m_driver) || PedsInSameGroup(ped, m_Car->m_driver)) {
                time = 2000 - (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -1000.0);
            } else {
                time = 6000 - (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -2000.0);
            }
            gIkMgr.LookAt("TaskEnterCar", m_Car->m_driver, ped, time, 5, 0, 0, 0.5f, 0x15e, 3, 0);
        }
    }
    return res;
}
