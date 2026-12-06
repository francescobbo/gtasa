// units.txt row 0x661d07-0x664120: CTaskComplexEnterCar's subtask factory (and, later, its other
// big slots). Class names from RTTI; slot names are placeholders (see the base headers).
// Bring-up code (behavioural, by raw offsets).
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
#include "tasks/TaskSimpleClasses.h"
#include "LineUp.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "events/EventClasses.h"
#include "PointRoute.h"
#include "DamageMgr.h"

extern unsigned char gPlayerIndex_661;                                              // 0xc100bc
void Func_66ca90(CPed* ped, CVehicle* veh, int door);                               // 0x66ca90
extern char gJackHelpShown_661;                                                     // 0xc98f99 the "JCK_HLP" help was shown
extern CText gText;                                                                 // 0x949960
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
CEventGroup* GetEventGlobalGroup();                                                 // 0x4b31c0

// 0x661d10
CPointRoute& CPointRoute::CopyFrom_661d10(const CPointRoute& source) {
    count = source.count;
    for (int i = 0; i < count; ++i)
        points[i] = source.points[i];
    return *this;
}

// for src/Tasks/TaskTypes/unit_661d07.cpp (needs Placeable.h for CVehicle::ClearGettingInFlags)
// the vehicle reference dropped (its +0x485 count down by +0x28, then 0x70d1d0(+0x44)), the +0x38
// object deleted
// 0x661d60
CTaskComplexEnterCar::~CTaskComplexEnterCar() {
    if (m_Car)
        m_Car->CleanUpOldReference((CEntity**)&m_Car);
    CDriveTarget* t = (CDriveTarget*)field_38;
    if (t) {
        delete t;
    }
    if (m_Car) {
        *((char*)m_Car + 0x485) -= (char)field_28;
        ((CVehicle*)m_Car)->ClearGettingInFlags(m_DoorFlagsSet);
    }
}

// 0x668350 target: ??_GCTaskComplexEnterCar@@UAEPAXI@Z

// the subtask of the given type for the current step (+0x14 door, +0x38 seat / anim index, +0x2c the
// door position, flags +0x10 bit 0 as driver, 1 / 2 ...); 0x516 (done): the leftovers of an
// abandoned entry are undone (cop car stolen / leader quit events, the vehicle's +0x3d0 from +0x48)
// 0x661df0
CTask* CTaskComplexEnterCar::CreateSubTask(int type, CPed* ped) {
    CTask* sub = 0;
    switch (type) {
        case 0xd0: { // fall out of the doorway
            if (m_TargetDoor == 10 || m_TargetDoor == 0xb)
                sub = new CTaskComplexFallAndGetUp(0x1b, 0, 2000);
            else
                sub = new CTaskComplexFallAndGetUp(0x19, 0, 2000);
            if ((CPed*)FindPlayerPed(-1) == ped)
                gPlayerInfos[gPlayerIndex_661].SetLastTargetVehicle((CVehicle*)m_Car);
            if (ped && !(ped->m_nPedFlags & 0x100))
                ped->m_flags |= 1;
            if (m_Car)
                Func_66ca90(ped, (CVehicle*)m_Car, m_TargetDoor);
            CVehicle* veh = m_Car;
            if (!veh)
                break;
            ((char*)veh)[0x485] -= (char)field_28;
            field_28 = 0;
            ((CVehicle*)m_Car)->ClearGettingInFlags(m_DoorFlagsSet);
            m_DoorFlagsSet = 0;
            if (((CVehicle*)m_Car)->IsDoorMissingU32(m_TargetDoor) || ((CVehicle*)m_Car)->m_nVehicleType != 0)
                break;
            CDamageManager* doors = (CDamageManager*)((char*)m_Car + 0x5a0);
            int state = doors->GetDoorStatus_Component(m_TargetDoor);
            if (state && ((CDamageManager*)((char*)m_Car + 0x5a0))->GetDoorStatus_Component(m_TargetDoor) != 2)
                break;
            doors = (CDamageManager*)((char*)m_Car + 0x5a0);
            doors->SetDoorStatus_Component(m_TargetDoor, doors->GetDoorStatus_Component(m_TargetDoor) + 1);
            break;
        }
        case 0xcb:
            sub = new CTaskSimpleStandStill(0, false, false, 8.0f);
            break;
        case 0xc8:
            sub = new CTaskSimpleNone;
            break;
        case 0x2c0:
            sub = new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
            break;
        case 0x2cf:
            sub = new CTaskSimpleCarDriveTimed(m_Car, -1);
            break;
        case 0x320:
            sub = new CTaskComplexGoToCarDoorAndStandStill(m_Car, m_MoveState, flag_10_0, field_1c, 0.5f, 4.0f,
                                                           50.0f, 30000);
            break;
        case 0x32a:
            sub = new CTaskSimpleCarWaitForDoorNotToBeInUse(m_Car, m_TargetDoor, field_18);
            break;
        case 0x321:
            sub = new CTaskSimpleCarAlign(m_Car, &m_TargetDoorPos, m_TargetDoor, field_38);
            break;
        case 0x322:
            sub = new CTaskSimpleCarOpenDoorFromOutside(m_Car, m_TargetDoor, field_38, flag_10_1);
            break;
        case 0x323:
            sub = new CTaskSimpleCarOpenLockedDoorFromOutside(m_Car, m_TargetDoor, field_38);
            break;
        case 0x324:
            sub = new CTaskSimplePickUpBike(m_Car, m_TargetDoor, field_38);
            break;
        case 0x334:
            if (ped && ped->IsPlayer() && !gJackHelpShown_661) {
                gJackHelpShown_661 = 1;
                SetHelpMessage(gText.Get("JCK_HLP"), 0, 0, 0);
            }
            sub = new CTaskSimpleCarSlowDragPedOut(m_Car, m_TargetDoor, field_38, flag_10_2);
            break;
        case 0x327:
            sub = new CTaskSimpleCarGetIn(m_Car, m_TargetDoor, field_38);
            break;
        case 0x325:
            sub = new CTaskSimpleCarCloseDoorFromInside(m_Car, m_TargetDoor, (CLineUp*)field_38);
            break;
        case 0x328:
            sub = new CTaskSimpleCarShuffle(m_Car, m_TargetDoor, (CLineUp*)field_38);
            break;
        case 0x32c:
            sub = new CTaskSimpleCarSetPedInAsDriver(m_Car, field_38);
            break;
        case 0x32b:
            sub = new CTaskSimpleCarSetPedInAsPassenger(m_Car, m_TargetDoor, field_38);
            break;
        case 0x330:
            sub = new CTaskSimpleCarSetPedOut(m_Car, m_TargetDoor, true);
            break;
        case 0x2cb:
            sub = new CTaskComplexEnterBoatAsDriver(m_Car);
            break;
        case 0x33d: {
            CVector side = ((CVehicle*)m_Car)->m_matrix->right;
            if ((unsigned)(m_TargetDoor - 10) <= 1) {
                side.x = (float)(side.x * -1.0);
                side.y = (float)(side.y * -1.0);
                side.z = (float)(side.z * -1.0);
            }
            sub = new CTaskSimpleWaitUntilPedIsOutCar((CPed*)field_40, &side);
            break;
        }
        case 0x326:
            sub = new CTaskSimpleCarCloseDoorFromOutside(m_Car, m_TargetDoor, (CLineUp*)field_38);
            break;
        case 0x516: {
            if (!ped)
                break;
            if (!(ped->m_nPedFlags & 0x100) && !(ped->m_flags & 1)) {
                ped->m_flags |= 1;
                if (m_Car && m_TargetDoor)
                    Func_66ca90(ped, (CVehicle*)m_Car, m_TargetDoor);
            }
            if (ped->IsPlayer() && m_Car && ((CVehicle*)m_Car)->IsLawEnforcementVehicle() && flag_10_0 && !flag_10_1 && !flag_10_2 && m_DoorFlagsSet) {
                CEventCopCarBeingStolen ev(ped, (CVehicle*)m_Car);
                GetEventGlobalGroup()->Add(&ev, 0);
            }
            if (!(ped->m_nPedFlags & 0x100) && flag_10_0 && !flag_10_1 && !flag_10_2) {
                CPedGroup* g = FindPedGroupOf(ped);
                if (g && g->membership.IsLeader(ped)) {
                    CEventGroupEvent ge(ped, new CEventLeaderQuitEnteringCarAsDriver);
                    g->intel.AddEvent(&ge);
                }
            }
            if (ped->IsPlayer() && !(ped->m_nPedFlags & 0x100) && m_Car && (intptr_t)((CVehicle*)m_Car)->m_driver && !flag_10_1) {
                if (0.0f <= m_CruiseSpeed)
                    *((char*)m_Car + 0x3d0) = (char)(int)m_CruiseSpeed;
            } else if (!ped->IsPlayer() && (ped->m_nPedFlags & 0x100) && m_Car && 0.0f <= m_CruiseSpeed)
                *((char*)m_Car + 0x3d0) = (char)(int)m_CruiseSpeed;
            break;
        }
    }
    return sub;
}

// ---- 0x662780 CTaskComplexEnterCar::CreateNextSubTask (CreateNextSubTask), for src/Tasks/TaskTypes/unit_661d07.cpp ----
// (needs "Task.h", "tasks/TaskComplexClasses.h", "Placeable.h", "PedIntelligence.h", "PedGroup.h",
// "events/EventClasses.h")
bool Func_6755e0(void* veh);                           // 0x6755e0
int Func_675600(void* ped);                            // 0x675600
extern unsigned char gPlayerIndex_6627;                // 0xc100bc
bool Func_6753b0(void* veh, int doorA, int doorB);     // 0x6753b0 either door marked in use
bool Func_6754b0(CVehicle* veh, int door);             // 0x6754b0
bool Func_675590(CVehicle* veh, int door);             // 0x675590
bool Func_675530(CVehicle* veh, int door);            // 0x675530 the door is usable
bool Func_675680(void* veh, int door, CPed* ped);      // 0x675680 the seat behind the door is taken (ped unused)
CPed* Func_675780(CVehicle* veh, int door);           // 0x675780 the ped in that seat
int Func_675820(CVehicle* veh, CPed* ped);             // 0x675820 the ped's seat
int Func_675900(CVehicle* veh, int door);         // 0x675900 seat index for the door
void Func_675c90(void* veh, void* exclude, CPed* ped); // 0x675c90 tells the passengers
extern int gGameLogicState; // 0x9e2358

static inline CPedIntelligence* Intel_6627(void* ped) { return (CPedIntelligence*)((CPed*)ped)->m_intelligence; }
static inline CEventGroup* Events_6627(void* ped) {
    return (CEventGroup*)((char*)((CPed*)ped)->m_intelligence + 0x68);
}

// next subtask after the finished one (field_8): quitting (+0x3c) ends through 0x516 / 0x330; else
// 0x320 (at the door) -> 0x32a (door in use, wait) or the door marked in use and 0x321 (bikes and
// quads: Vfunc11); 0x322 / 0x324 (open door) -> too fast (0xd0 / 0x516), the occupant dragged out
// (0x334), 0x326 / 0x327; 0x327 -> 0x325 (door usable) / 0x328 / 0x32c / 0x32b; 0x325 -> 0x328 /
// 0x32c / 0x32b; 0x334 -> 0x33d / 0x327; 0x331 -> 0x32c; 0x323 -> 0xcb; 0x328 -> 0x32c; the rest 0x516
// 0x662780
void* CTaskComplexEnterCar::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    char* veh;
    if (m_bAborting) {
        int type = m_pSubTask->GetTaskType();
        switch (type) {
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
                return CreateSubTask(0x516, ped);
            case 0x32b:
            case 0x32c:
                return CreateSubTask(0x330, ped);
        }
        return 0;
    }
    if (!m_Car || !Func_6755e0(m_Car))
        return CreateSubTask(0x516, ped);
    int type = m_pSubTask->GetTaskType();
    switch (type) {
        case 0xc8:
        case 0xcb:
            return CreateSubTask(0x516, ped);
        case 0xd0:
            if ((CPed*)FindPlayerPed(-1) == ped)
                gPlayerInfos[gPlayerIndex_6627].SetLastTargetVehicle(0);
            if (flag_10_3) {
                CreateSubTask(0x516, ped); // sic: dropped
                return CreateFirstSubTask(ped);
            }
            return CreateSubTask(0x516, ped);
        case 0x2c0:
            if (ped->m_nPedFlags & 0x100)
                return CreateSubTask(0x516, ped);
            if (flag_10_0 && ((CVehicle*)m_Car)->m_nVehicleType == 5)
                return CreateSubTask(0x2cb, ped);
            return CreateSubTask(0x320, ped);
        case 0x2cb:
        case 0x2cf:
        case 0x326:
        case 0x32b:
        case 0x32c:
        case 0x33d:
            return CreateSubTask(0x516, ped);
        case 0x320: {
            CTask* st = m_pSubTask;
            if (!((char*)st)[0x49])
                return CreateSubTask(0x516, ped);
            m_TargetDoor = *(int*)((char*)st + 0x34);
            this->m_TargetDoorPos = *(CVector*)((char*)st + 0x38);
            field_18 = ComputeTargetDoorOppositeToFlag();
            if (Func_6753b0(m_Car, m_TargetDoor, field_18)) {
                if (ped->IsPlayer()) {
                    ped->m_playerData->m_fMoveBlendRatio = 0.0f;
                    ped->SetMoveState(1);
                    ((CPlayerPed*)ped)->Func_627780();
                } else {
                    ped->SetMoveState(1);
                    ped->Vfunc23();
                }
                return CreateSubTask(0x32a, ped);
            }
            if (!Func_6754b0((CVehicle*)m_Car, m_TargetDoor) && !Func_675590((CVehicle*)m_Car, m_TargetDoor))
                return CreateSubTask(0x516, ped);
            SetVehicleFlags(ped);
            PrepareVehicleForPedEnter(ped);
            PreparePedForVehicleEnter(ped);
            CreateTaskUtilityLineUpPedWithCar(ped);
            veh = (char*)m_Car;
            if (*(int*)(veh + 0x590) == 9 || *(int*)(veh + 0x594) == 2)
                return CreateNextSubTask_AfterSimpleCarAlign(ped);
            return CreateSubTask(0x321, ped);
        }
        case 0x321:
            return CreateNextSubTask_AfterSimpleCarAlign(ped);
        case 0x32a:
            if (!Func_6754b0((CVehicle*)m_Car, m_TargetDoor) && !Func_675590((CVehicle*)m_Car, m_TargetDoor))
                return 0;
            SetVehicleFlags(ped);
            PrepareVehicleForPedEnter(ped);
            PreparePedForVehicleEnter(ped);
            CreateTaskUtilityLineUpPedWithCar(ped);
            veh = (char*)m_Car;
            if (*(int*)(veh + 0x590) == 9 || *(int*)(veh + 0x594) == 2)
                return CreateNextSubTask_AfterSimpleCarAlign(ped);
            return CreateSubTask(0x321, ped);
        case 0x323:
            if (m_Car && 0.0f <= m_CruiseSpeed)
                ((char*)m_Car)[0x3d0] = (char)(int)m_CruiseSpeed;
            return CreateSubTask(0xcb, ped);
        case 0x331:
            Func_675c90(m_Car, (void*)field_40, ped);
            return CreateSubTask(0x32c, ped);
        case 0x322:
        case 0x324: {
            float speed = ((CVector*)((char*)m_Car + 0x44))->Magnitude2D();
            bool tooFast;
            if (!ped->IsPlayer() && 0.1f < speed)
                tooFast = true;
            else
                tooFast = ped->IsPlayer() && 0.2f < ((CVector*)((char*)m_Car + 0x44))->Magnitude2D();
            if (tooFast) {
                ped->m_flags |= 1;
                if (!ped->IsPlayer())
                    return CreateSubTask(0xd0, ped);
                return CreateSubTask(0x516, ped);
            }
            if (flag_10_1) {
                flag_10_1 = 0;
                return CreateSubTask(0x516, ped);
            }
            if (!flag_10_2 && !Func_675680(m_Car, m_TargetDoor, ped))
                return CreateSubTask(0x327, ped);
            CPed** occupant = (CPed**)&field_40;
            *occupant = Func_675780((CVehicle*)m_Car, m_TargetDoor);
            if (*occupant)
                (*occupant)->RegisterReference((CEntity**)occupant);
            if (!flag_10_2) {
                CPed* o = *occupant;
                if (!o || PedsInSameGroup(o, ped) || (o->m_nPedFlags & 0x20000000)) {
                    if (*occupant && flag_10_0 && ((CVehicle*)m_Car)->IsDriver(*occupant)) {
                        if (Func_675530((CVehicle*)m_Car, m_TargetDoor))
                            return CreateSubTask(0x326, ped);
                        return CreateSubTask(0x516, ped);
                    }
                    if (*occupant && !flag_10_0) {
                        CVehicle* v = m_Car;
                        int i = Func_675900((CVehicle*)v, m_TargetDoor);
                        if (*occupant == ((CPed**)((char*)v + 0x464))[i]) {
                            if (Func_675530((CVehicle*)v, m_TargetDoor))
                                return CreateSubTask(0x326, ped);
                            return CreateSubTask(0x516, ped);
                        }
                    }
                    return CreateSubTask(0x327, ped);
                }
            }
            // 0x662e93: drag the occupant out
            if (*occupant && (*occupant)->IsPlayer() && gGameLogicState == 2) {
                CTask* t = CreateSubTask(0x516, ped);
                CPedGroup* g = FindPedGroupOf(*occupant);
                if (g && g->membership.IsLeader(*occupant)) {
                    CEvent* e = new CEventLeaderQuitEnteringCarAsDriver;
                    CEventGroupEvent ge(*occupant, e);
                    g->intel.AddEvent(&ge);
                }
                return t;
            }
            if (*occupant) {
                CTask* t = CreateSubTask(0x334, ped);
                CTask* st = new CTaskComplexCarSlowBeDraggedOutAndStandUp(m_Car, m_TargetDoor);
                Intel_6627(*occupant)->AddTaskPrimaryMaybeInGroup(st, true);
                CVehicle* v = m_Car;
                CEventDraggedOutCar ev(m_Car, (CEntity*)ped, v->m_driver == *occupant);
                Events_6627(*occupant)->Add(&ev, 1);
                if (((CVehicle*)m_Car)->m_driver == *occupant) {
                    CPedGroup* g = FindPedGroupOf(*occupant);
                    if (g && g->membership.IsLeader(*occupant)) {
                        CEvent* e = new CEventLeaderExitedCarAsDriver;
                        CEventGroupEvent ge(*occupant, e);
                        g->intel.AddEvent(&ge);
                    }
                }
                return t;
            }
            if (flag_10_2) {
                CVehicle* v = m_Car;
                if (v->m_nVehicleType == 0) {
                    CDamageManager* dm = (CDamageManager*)((char*)v + 0x5a0);
                    int s = dm->GetDoorStatus_Component(m_TargetDoor);
                    if (s == 0 || ((CDamageManager*)((char*)m_Car + 0x5a0))->GetDoorStatus_Component(m_TargetDoor) == 2)
                        ((CDamageManager*)((char*)m_Car + 0x5a0))->SetDoorStatus_Component(m_TargetDoor, ((CDamageManager*)((char*)m_Car + 0x5a0))->GetDoorStatus_Component(m_TargetDoor) + 1);
                }
                return CreateSubTask(0x516, ped);
            }
            return CreateSubTask(0x327, ped);
        }
        case 0x334:
            if (flag_10_2) {
                flag_10_2 = 0;
                if (!field_40)
                    return CreateSubTask(0x516, ped);
                return CreateSubTask(0x33d, ped);
            }
            return CreateSubTask(0x327, ped);
        case 0x327: {
            Func_675c90(m_Car, (void*)field_40, ped);
            bool pushed = false;
            veh = (char*)m_Car;
            if (flag_10_0 && ped->IsPlayer() && *(int*)(veh + 0x590) == 0 && *(int*)(veh + 0x594) != 4 && *(int*)(veh + 0x594) != 3 && (!((double)gPads[0].GetAccelerate() < 255.0) || !((double)gPads[0].GetBrake() < 255.0))) {
                CDamageManager* dm = (CDamageManager*)((char*)m_Car + 0x5a0);
                if ((dm->GetDoorStatus_Component(m_TargetDoor) == 0 || ((CDamageManager*)((char*)m_Car + 0x5a0))->GetDoorStatus_Component(m_TargetDoor) == 2) && Func_675530((CVehicle*)m_Car, m_TargetDoor))
                    ((CDamageManager*)((char*)m_Car + 0x5a0))->SetDoorStatus_Component(m_TargetDoor, ((CDamageManager*)((char*)m_Car + 0x5a0))->GetDoorStatus_Component(m_TargetDoor) + 1);
                pushed = true;
            }
            if (Func_675530((CVehicle*)m_Car, m_TargetDoor) && !pushed)
                return CreateSubTask(0x325, ped);
            if (!flag_10_0)
                return CreateSubTask(0x32b, ped);
            veh = (char*)m_Car;
            if (m_TargetDoor != 8 || *(int*)(veh + 0x590) != 0 || ((*(unsigned*)(*(char**)(veh + 0x384) + 0xcc) >> 9) & 1))
                return CreateSubTask(0x32c, ped);
            CPed* driver = *(CPed**)(veh + 0x460);
            if (driver) {
                CEventDraggedOutCar ev(m_Car, (CEntity*)ped, true);
                Events_6627(((CVehicle*)m_Car)->m_driver)->Add(&ev, 1);
                CTask* t;
                CPed* d = ((CVehicle*)m_Car)->m_driver;
                if (d->IsAlive())
                    t = new CTaskComplexLeaveCarAndDie((CVehicle*)m_Car, Func_675820((CVehicle*)m_Car, d), 0);
                else
                    t = new CTaskComplexLeaveCar((CVehicle*)m_Car, Func_675820((CVehicle*)m_Car, d), 0, 0, 1);
                Intel_6627(((CVehicle*)m_Car)->m_driver)->AddTaskPrimaryMaybeInGroup(t, true);
            }
            return CreateSubTask(0x328, ped);
        }
        case 0x325:
            if (!m_Car || !Func_6755e0(m_Car) || !Func_675600(ped))
                return CreateSubTask(0x516, ped);
            if (flag_10_0 && m_TargetDoor == 8) {
                veh = (char*)m_Car;
                if (*(int*)(veh + 0x460)) {
                    CEventDraggedOutCar ev(m_Car, (CEntity*)ped, true);
                    Events_6627(((CVehicle*)m_Car)->m_driver)->Add(&ev, 1);
                    CTask* t;
                    CPed* d = ((CVehicle*)m_Car)->m_driver;
                    if (d->IsAlive() && 0.0f < (((CVehicle*)m_Car)->m_driver)->m_fHealth)
                        t = new CTaskComplexLeaveCar((CVehicle*)m_Car,
                                                     Func_675820((CVehicle*)m_Car, ((CVehicle*)m_Car)->m_driver),
                                                     0, 0, 1);
                    else
                        t = new CTaskComplexLeaveCarAndDie((CVehicle*)m_Car,
                                                           Func_675820((CVehicle*)m_Car, ((CVehicle*)m_Car)->m_driver),
                                                           0);
                    Intel_6627(((CVehicle*)m_Car)->m_driver)->AddTaskPrimaryMaybeInGroup(t, true);
                }
                if ((*(unsigned*)((char*)((CVehicle*)m_Car)->m_pHandlingData + 0xcc) >> 9) & 1)
                    return CreateSubTask(0x32c, ped);
                return CreateSubTask(0x328, ped);
            }
            if (flag_10_0)
                return CreateSubTask(0x32c, ped);
            return CreateSubTask(0x32b, ped);
        case 0x328:
            return CreateSubTask(0x32c, ped);
    }
    return 0;
}

// for src/Tasks/TaskTypes/unit_661d07.cpp (headers as src/Tasks/TaskTypes/unit_667c00.cpp; also <stdlib.h>)
bool Func_6754f0(void* veh, int door);            // 0x6754f0 the door is free
char Func_675570(void* veh, int door, CPed* ped); // 0x675570
bool Func_675620(void* veh, int door, CPed* ped); // 0x675620 (always false)
bool Func_675680(void* veh, int door, CPed* ped); // 0x675680 the door's seat is taken
CPed* Func_675780(CVehicle* veh, int door);      // 0x675780 the ped in the door's seat
int Func_675900(CVehicle* veh, int door);    // 0x675900 seat index or -1
bool Func_675530(CVehicle* veh, int door);       // 0x675530 the door is usable
extern int gGameLogicState;                       // 0x9e2358 game logic state (2: two players)
// the leader of the group of ped (entering as driver) tells it: quit (leaderQuit) or exited
static void TellGroup_6637(CPed* ped, bool leaderQuit) {
    CPedGroup* g = FindPedGroupOf(ped);
    if (g && g->membership.IsLeader(ped)) {
        CEvent* e = leaderQuit ? (CEvent*)new CEventLeaderQuitEnteringCarAsDriver : (CEvent*)new CEventLeaderExitedCarAsDriver;
        CEventGroupEvent ge(ped, e);
        g->intel.AddEvent(&ge);
    }
}
// occupants glance at the ped (look-at "TaskEnterCar", 2..4 s for friends, else 6..10 s)
static void LookAt_6637(CPed* occupant, CPed* ped) {
    int base, r;
    if (((CPedIntelligence*)ped->m_intelligence)->IsFriendlyWith(occupant) || PedsInSameGroup(ped, occupant)) {
        r = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -1000.0);
        base = 2000;
    } else {
        r = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -2000.0);
        base = 6000;
    }
    gIkMgr.Func_636750("TaskEnterCar", occupant, ped, base - r, 5, 0, 0, 0.5f, 0x15e, 3, 0);
}
// the subtask after reaching the door: a moving vehicle (0.1 / 0.2 for players) ends it (0x516 /
// 0xd0); flag 2: open the door (0x322 / 0x323) while it is free; cars: open, or with the seat
// taken drag the occupant out (0x334, CTaskComplexCarSlowBeDraggedOutAndStandUp for the occupant,
// CEventDraggedOutCar) unless friendly (0x326 / 0x327 shuffle cases); bikes: an occupied bike is
// jacked (0x327 from behind (door 0x12) / 0x334, CTaskSimpleBikeJacked for the rider and passenger),
// a free one lying on its side is picked up (0x324), else get on (0x327; +0x614 bit 3 when upright
// but abandoned). Unless +0x429 bit 1, the occupants then look at the ped.
// 0x663770
void* CTaskComplexEnterCar::CreateNextSubTask_AfterSimpleCarAlign(void* p) {
    CPed* ped = (CPed*)p;
    char* veh;
    CTask* res = 0;
    CPed*& occupant = (this->field_40);
    {
        float* ms = (float*)((char*)m_Car + 0x44);
        if ((!ped->IsPlayer() && 0.1f < (float)sqrt(ms[0] * ms[0] + ms[1] * ms[1])) || (ped->IsPlayer() && 0.2f < (float)sqrt(ms[0] * ms[0] + ms[1] * ms[1]))) {
            ped->m_flags |= 1;
            res = CreateSubTask(ped->IsPlayer() ? 0x516 : 0xd0, ped);
            goto tail;
        }
    }
    if (flag_10_1) {
        if (Func_6754f0(m_Car, m_TargetDoor))
            res = CreateSubTask(Func_675570(m_Car, m_TargetDoor, ped) ? 0x322 : 0x323, ped);
        else {
            flag_10_1 = 0;
            res = CreateSubTask(0x516, ped);
        }
        goto tail;
    }
    if (!flag_10_2 && Func_675620(m_Car, m_TargetDoor, ped))
        goto tail;
    veh = (char*)m_Car;
    if (*(int*)(veh + 0x590) != 9 && *(int*)(veh + 0x594) != 2) {
        // cars
        if (Func_6754f0(veh, m_TargetDoor)) {
            if (!Func_675570(m_Car, m_TargetDoor, ped))
                res = CreateSubTask(0x323, ped);
            else if (!flag_10_1 && !flag_10_2 && *(unsigned char*)((char*)((CVehicle*)m_Car)->m_pHandlingData + 0xde) + 0x58 == 0x6b && m_TargetDoor == 10 && !(intptr_t)((CVehicle*)m_Car)->m_driver)
                res = CreateSubTask(0x327, ped);
            else
                res = CreateSubTask(0x322, ped);
            goto tail;
        }
        if (!Func_675680(m_Car, m_TargetDoor, ped)) {
            res = CreateSubTask(flag_10_2 ? 0x516 : 0x327, ped);
            goto tail;
        }
        occupant = Func_675780((CVehicle*)m_Car, m_TargetDoor);
        if (occupant)
            ((CEntity*)occupant)->RegisterReference((CEntity**)&occupant);
        if (occupant && occupant->IsPlayer() && gGameLogicState == 2) {
            res = CreateSubTask(0x516, ped);
            TellGroup_6637(occupant, true);
            goto tail;
        }
        if (!flag_10_2) {
            if (!occupant || PedsInSameGroup(occupant, ped) || (occupant->m_nPedFlags & 0x20000000)) {
                if (occupant && flag_10_0 && ((CVehicle*)m_Car)->IsDriver(occupant)) {
                    res = CreateSubTask(Func_675530((CVehicle*)m_Car, m_TargetDoor) ? 0x326 : 0x516, ped);
                    goto tail;
                }
                if (!occupant || flag_10_0) {
                    res = CreateSubTask(0x327, ped);
                    goto tail;
                }
                veh = (char*)m_Car;
                int seat = Func_675900((CVehicle*)veh, m_TargetDoor);
                if (occupant != *(CPed**)(veh + seat * 4 + 0x464)) {
                    res = CreateSubTask(0x327, ped);
                    goto tail;
                }
                res = CreateSubTask(Func_675530((CVehicle*)veh, m_TargetDoor) ? 0x326 : 0x516, ped);
                goto tail;
            }
        } else if (!occupant) {
            res = CreateSubTask(0x516, ped);
            goto tail;
        }
        // drag the occupant out
        res = CreateSubTask(0x334, ped);
        {
            CTask* t = new CTaskComplexCarSlowBeDraggedOutAndStandUp(m_Car, m_TargetDoor);
            ((CPedIntelligence*)occupant->m_intelligence)->AddTaskPrimaryMaybeInGroup(t, true);
            CEventDraggedOutCar ev(m_Car, (CEntity*)ped, ((CVehicle*)m_Car)->m_driver == occupant);
            ((CEventGroup*)((char*)occupant->m_intelligence + 0x68))->Add(&ev, true);
            if (((CVehicle*)m_Car)->m_driver == occupant)
                TellGroup_6637(occupant, false);
        }
        goto tail;
    }
    // bikes and quads
    if (Func_675680(veh, m_TargetDoor, ped)) {
        occupant = Func_675780((CVehicle*)m_Car, m_TargetDoor);
        if (occupant)
            ((CEntity*)occupant)->RegisterReference((CEntity**)&occupant);
        if (occupant && occupant->IsPlayer() && gGameLogicState == 2) {
            res = CreateSubTask(0x516, ped);
            TellGroup_6637(occupant, true);
            return res; // sic: no look-at here
        }
        res = CreateSubTask(!flag_10_2 && m_TargetDoor == 0x12 ? 0x327 : 0x334, ped);
        int door = m_TargetDoor == 0x12 && !(intptr_t)((CVehicle*)m_Car)->m_passengers[0] ? 11 : 10;
        CTask* t = new CTaskSimpleBikeJacked(m_Car, door, field_20, (CPed*)ped, true);
        ((CPedIntelligence*)occupant->m_intelligence)->AddTaskPrimaryMaybeInGroup(t, true);
        veh = (char*)m_Car;
        if (occupant == *(CPed**)(veh + 0x460) && *(int*)(veh + 0x464)) {
            CTask* t2 = new CTaskSimpleBikeJacked(m_Car, 11, field_20 + 0xc8, (CPed*)ped, false);
            ((CPedIntelligence*)(((CVehicle*)m_Car)->m_passengers[0])->m_intelligence)->AddTaskPrimaryMaybeInGroup(t2, true);
            if (((CVehicle*)m_Car)->m_driver == occupant)
                TellGroup_6637(occupant, false);
        }
        goto tail;
    }
    if (flag_10_2) {
        res = CreateSubTask(0x516, ped);
        goto tail;
    }
    veh = (char*)m_Car;
    if ((*(unsigned char*)(veh + 0x36) & 0xf8) == 0x20 && *(int*)(veh + 0x590) == 9) {
        CMatrix* m = *(CMatrix**)(veh + 0x14);
        if (m->right.z < 0.5f && -0.5f < m->right.z && 0.0f < m->at.z) {
            res = CreateSubTask(0x327, ped);
            *((unsigned char*)m_Car + 0x614) |= 8;
        } else
            res = CreateSubTask(0x324, ped);
        goto tail;
    }
    res = CreateSubTask(0x327, ped);
tail:
    veh = (char*)m_Car;
    if (!(*(unsigned char*)(veh + 0x429) & 2)) {
        for (int off = 0x464; off < 0x484; off += 4)
            if (*(CPed**)((char*)m_Car + off))
                LookAt_6637(*(CPed**)((char*)m_Car + off), ped);
        if (((CVehicle*)m_Car)->m_driver)
            LookAt_6637(((CVehicle*)m_Car)->m_driver, ped);
    }
    return res;
}
