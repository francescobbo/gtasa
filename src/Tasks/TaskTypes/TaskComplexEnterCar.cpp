#define CEVENT_CTOR_OUT_OF_LINE
// units.txt row 0x65da60-0x65e40c: CTaskComplexEnterCar (class name from RTTI; slot names are placeholders)
#include "CarEnterExit.h"
#include <math.h>
#include "Maths.h"
#include "Pad.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Ped.h"
#include "Entity.h"
#include "Vehicle.h"
#include "PedGroup.h"
#include "ColModel.h"
#include "events/EventClasses.h"

// big slots). Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include <stddef.h>
#include "IkMgr.h"
#include "DriveTarget.h"
#include "PlayerInfo.h"
#include "Text.h"
#include "EventGroup.h"
#include "DamageMgr.h"
#include <stdlib.h>
#include "PlayerPed.h"
#include "Automobile.h"
#include "Bike.h"
#include "LineUp.h"
#include "PedIntelligence.h"
#include "PointRoute.h"
#include "events/EventGlobalGroup.h"
#include <new>
#include <float.h>
#include "DataGlobals.h"
#include "AudioEngine.h"
#include "AnimManager.h"
#include "Sequence.h"
#include "Timer.h"
#include "Event.h"
#include "Train.h"
#include "Door.h"
#include "UpsideDownCarCheck.h"
#include "Camera.h"
extern unsigned char gPlayerIndex;                                                  // 0xc100bc
extern char gJackHelpShown_661;                                                     // 0xc98f99 the "JCK_HLP" help was shown
extern CText gText;                                                                 // 0x949960
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
extern char gCheatActive[0x5c];                                                     // 0x9e0c58

extern const float gEnterCarCamStep_8b9644[3] = {0.1f, 0.2f, 0.2f}; // 0x8b9644 per +0x29 mode
extern const float gEnterCarCamMax_8b9650[3] = {0.1f, 0.2f, 0.2f};  // 0x8b9650 per +0x29 mode
float gEnterCarCamPitch_9475fc = -0.17453294f;                      // 0x9475fc (-0.1745 = -10 degrees)
bool IsGroupLeader(CPed* p); // 0x6139b0

// 0x65da60
CTaskComplexEnterCar::CTaskComplexEnterCar(CVehicle* veh, bool a, bool b, bool c, bool d) : m_Car(veh) {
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

// 0x65db20 target: ??_GCDriveTarget@@QAEPAXI@Z

// 0x65db50
CVector CTaskComplexEnterCar::GetTargetPos() {
    CVector r;
    if (m_TargetDoor)
        r = m_TargetDoorPos;
    else if (m_pSubTask && m_pSubTask->GetTaskType() == 0x320)
        r = ((CTaskComplexGoToCarDoorAndStandStill*)m_pSubTask)->m_TargetPt;
    else {
        r.x = 0.0f;
        r.y = 0.0f;
        r.z = 0.0f;
    }
    return r;
}

// Camera steering while the ped (pad 1 for ped type 1, else pad 0) gets on (subtasks 0x322 (sic: tested
// twice), 0x324, 0x334, 0x327, 0x328) a vehicle with +0x594 != 3: mode +0x29 = 3 when a stick is beyond 20,
// else 2 / 1 from the pad's 0x550e10 / 0x550a90. Modes 1 and 2 turn *lr towards the vehicle's heading
// (offset by the ped's side, by pi for mode 1), clamped to the mode's maximum, and lower *ud above the pitch limit.

// 0x65dbc0
void CTaskComplexEnterCar::GetCameraStickModifier(CPed* ped, float dist, float* pitch, float* heading, float* ud, float* lr) {
    if (!m_Car || m_Car->m_nVehicleSubType == 3)
        return;
    CPad* pad = CPad::GetPad(0);
    if (ped->m_pedType == 1)
        pad = CPad::GetPad(1);
    if (!GetSubTask())
        return;
    if (GetSubTask()->GetTaskType() != 0x322 && GetSubTask()->GetTaskType() != 0x322 && GetSubTask()->GetTaskType() != 0x324 && GetSubTask()->GetTaskType() != 0x334 && GetSubTask()->GetTaskType() != 0x327 && GetSubTask()->GetTaskType() != 0x328)
        return;
    if (fabs((float)pad->AimWeaponLeftRight(ped)) > 20.0f || fabs((float)pad->AimWeaponUpDown(ped)) > 20.0f)
        camera_steer_mode = 3;
    else if (pad->GetAccelerate())
        camera_steer_mode = 2;
    else if (pad->GetBrake())
        camera_steer_mode = 1;
    if (camera_steer_mode == 3)
        return;
    CPlaceable* veh = (CPlaceable*)m_Car;
    float a;
    float h = veh->GetHeading() - HALF_PI;
    CMatrix* right = veh->m_matrix;
    CVector* vp = PLACEABLE_POS(m_Car);
    CVector* pp = PLACEABLE_POS(ped);
    CVector d;
    d.x = pp->x - vp->x;
    d.y = pp->y - vp->y;
    d.z = pp->z - vp->z;
    float side = d.y * right->right.y + d.x * right->right.x + d.z * right->right.z;
    a = atan2(side, dist);
    a *= 0.7f;
    if (-((CEntity*)veh)->GetColModel()->m_vecMin.y > dist) {
        if (a > 0.0f)
            a = -0.13962634f;
        else
            a = 0.13962634f;
    }
    unsigned char mode = camera_steer_mode;
    if (mode == 1) {
        h += PI;
        h += a;
    } else
        h -= a;
    if (h > *heading + PI)
        h -= TWO_PI;
    else if (h < *heading - PI)
        h += TWO_PI;
    h -= *heading;
    if (side > 0.0f) {
        if (mode == 1) {
            if (h <= -HALF_PI)
                h *= -1.0;
        } else {
            if (h >= HALF_PI)
                h *= -1.0;
        }
    } else {
        if (mode == 1) {
            if (h >= HALF_PI)
                h *= -1.0;
        } else {
            if (h <= -HALF_PI)
                h *= -1.0;
        }
    }
    if (h > gEnterCarCamMax_8b9650[mode])
        h = gEnterCarCamMax_8b9650[mode];
    else if (h < -gEnterCarCamMax_8b9650[mode])
        h = -gEnterCarCamMax_8b9650[mode];
    *lr += h * gEnterCarCamStep_8b9644[mode];
    if (*pitch > gEnterCarCamPitch_9475fc)
        *ud -= gEnterCarCamStep_8b9644[(unsigned char)camera_steer_mode] * gEnterCarCamMax_8b9650[(unsigned char)camera_steer_mode];
}

// the vehicle while the subtask is one of 0x2c0, 0x321..0x325, 0x327, 0x328, 0x32b, 0x32c, 0x330,
// types 0x331, 0x334, 0xcb, 0x2cb, 0x2cf; else 0

// 0x65df20
CVehicle* CTaskComplexEnterCar::GetCameraAvoidVehicle() {
    if (!m_Car)
        return 0;
    if (!GetSubTask())
        return 0;
    int type = GetSubTask()->GetTaskType();
    if (type == 0x2c0 || type == 0x322 || type == 0x323 || type == 0x324 || type == 0xcb || type == 0x331 || type == 0x334 || type == 0x330 || type == 0x2cb || type == 0x2cf || type == 0x327 || type == 0x325 || type == 0x328 || type == 0x321 || type == 0x32c || type == 0x32b)
        return m_Car;
    return 0;
}

// urgent (priority 2): the subtask aborts urgently and the ped is put out at the door (stand still,
// 0x66c9a0 set out, the door closed when usable); otherwise only a 0x320 subtask decides

// 0x65dfd0
bool CTaskComplexEnterCar::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (!m_Car)
        return true;
    if (priority == 2) {
        m_pSubTask->MakeAbortable(ped, 2, event);
        CTaskSimpleStandStill still(-1, false, false, 8.0f);
        still.ProcessPed(ped);
        if (m_TargetDoor) {
            CTaskSimpleCarSetPedOut out(m_Car, m_TargetDoor, false);
            out.ProcessPed(ped);
        }
        if (m_TargetDoor && CarHasDoorToClose(m_Car, m_TargetDoor)) {
            CTaskSimpleCarCloseDoorFromOutside close(m_Car, m_TargetDoor, 0);
            close.MakeAbortable(ped, 2, event);
        }
        return true;
    }
    bool bIsAbortable = false;
    if (m_pSubTask->GetTaskType() == 0x320)
        bIsAbortable = m_pSubTask->MakeAbortable(ped, priority, event);
    return bIsAbortable;
}

// the group of a leader entering as driver hears that the leader quit (CEventLeaderQuitEnteringCarAsDriver)
inline CEventLeaderQuitEnteringCarAsDriver::CEventLeaderQuitEnteringCarAsDriver() {}
// a player giving up (0x675960): the group is told (as leader entering as driver), then flag 2 when
// the door's seat holds a ped with +0x46c bit 29, else flag 4. Vehicle unusable: the subtask is
// aborted (+0x3c set); a player giving up during 0x320 / 0xc8 / 0x2cb / 0x32a ends the task. A 0x320
// subtask's door position (+0x38, when +0x34) is copied to +0x2c.

// 0x65e130
CTask* CTaskComplexEnterCar::ControlSubTask(CPed* pPed) {
    CTask* pReturnSubTask = m_pSubTask;
    if (pPed->IsPlayer() && !flag_10_2 && m_Car &&
        CCarEnterExit::IsPlayerToQuitCarEnter(pPed, m_Car, this->m_EnterCarStartTime, m_pSubTask)) {
        if (flag_10_0 && !flag_10_1 && !flag_10_2 && IsGroupLeader(pPed) &&
            m_pSubTask->GetTaskType() != 0x327) {
            CPedGroup* pPedGroup = FindPedGroupOf(pPed);
            if (pPedGroup && (char)pPedGroup->membership.IsLeader(pPed)) {
                CEvent* pEvent = new CEventLeaderQuitEnteringCarAsDriver;
                CEventGroupEvent eventGroupEvent(pPed, pEvent);
                pPedGroup->intel.AddEvent(&eventGroupEvent);
            }
        }
        CPed* pTempDraggedPed = 0;
        if (m_TargetDoor > 0)
            pTempDraggedPed = CCarEnterExit::ComputeSlowJackedPed(m_Car, m_TargetDoor);
        if (pTempDraggedPed && (pTempDraggedPed->m_nPedFlags & 0x20000000))
            flag_10_1 = 1;
        else
            flag_10_2 = 1;
    }
    if (!m_Car || !CCarEnterExit::IsVehicleHealthy(m_Car) || !(char)CCarEnterExit::IsPedHealthy(pPed)) {
        m_bAborting = 1;
        m_pSubTask->MakeAbortable(pPed, 0, 0);
    } else if (flag_10_0 || pPed->IsPlayer()) {
        switch (m_pSubTask->GetTaskType()) {
            case 0xc8:
            case 0x2cb:
            case 0x320:
            case 0x32a:
                if (pPed->IsPlayer() && CCarEnterExit::IsPlayerToQuitCarEnter(pPed, m_Car, this->m_EnterCarStartTime, m_pSubTask)) {
                    if (flag_10_0 && !flag_10_1 && !flag_10_2 && IsGroupLeader(pPed)) {
                        CPedGroup* pPedGroup = FindPedGroupOf(pPed);
                        if (pPedGroup && (char)pPedGroup->membership.IsLeader(pPed)) {
                            CEvent* pEvent = new CEventLeaderQuitEnteringCarAsDriver;
                            CEventGroupEvent eventGroupEvent(pPed, pEvent);
                            pPedGroup->intel.AddEvent(&eventGroupEvent);
                        }
                    }
                    pReturnSubTask = 0;
                }
                break;
        }
    }
    if (m_pSubTask->GetTaskType() == 0x320) {
        CTaskComplexGoToCarDoorAndStandStill* p = (CTaskComplexGoToCarDoorAndStandStill*)m_pSubTask;
        if (p->m_TargetDoor)
            m_TargetDoorPos = p->m_TargetPt;
    }
    return pReturnSubTask;
}

// 0x661d60
CTaskComplexEnterCar::~CTaskComplexEnterCar() {
    if (m_Car)
        m_Car->CleanUpOldReference((CEntity**)&m_Car);
    CDriveTarget* t = (CDriveTarget*)line_up; // same object as CLineUp (LineUp.h)
    if (t) {
        delete t;
    }
    if (m_Car) {
        m_Car->m_nNumGettingIn -= field_28;
        m_Car->ClearGettingInFlags(m_DoorFlagsSet);
    }
}

// 0x668350 target: ??_GCTaskComplexEnterCar@@UAEPAXI@Z
