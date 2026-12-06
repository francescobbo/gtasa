// units.txt row 0x65da60-0x65e40c: CTaskComplexEnterCar (class name from RTTI; slot names are placeholders)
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
#include "events/EventClasses.h"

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
    field_38 = 0;
    m_bAborting = 0;
    field_40 = (CPed*)(intptr_t)(0);
    m_DoorFlagsSet = 0;
    m_CruiseSpeed = -1.0f;
    if (m_Car)
        m_Car->RegisterReference((CEntity**)&m_Car);
}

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

extern float gEnterCarCamStep_8b9644[3]; // 0x8b9644 per +0x29 mode
extern float gEnterCarCamMax_8b9650[3];  // 0x8b9650 per +0x29 mode
extern float gEnterCarCamAngle_8b9660;   // 0x8b9660 (0.1396 = 8 degrees)
extern float gEnterCarCamAngle_8b96f0;   // 0x8b96f0 (-0.1396)
extern float gEnterCarCamPitch_9475fc;   // 0x9475fc (-0.1745 = -10 degrees)
// Camera steering while the ped (pad 1 for ped type 1, else pad 0) gets on (subtasks 0x322 (sic: tested
// twice), 0x324, 0x334, 0x327, 0x328) a vehicle with +0x594 != 3: mode +0x29 = 3 when a stick is beyond 20,
// else 2 / 1 from the pad's 0x550e10 / 0x550a90. Modes 1 and 2 turn *lr towards the vehicle's heading
// (offset by the ped's side, by pi for mode 1), clamped to the mode's maximum, and lower *ud above the pitch limit.
// 0x65dbc0
void CTaskComplexEnterCar::Func_65dbc0(CPed* ped, float dist, float* pitch, float* heading, float* ud, float* lr) {
    if (!m_Car || m_Car->m_nVehicleSubType == 3)
        return;
    CPad* pad = CPad::GetPad(0);
    if (ped->m_pedType == 1)
        pad = CPad::GetPad(1);
    if (!GetSubTask())
        return;
    if (GetSubTask()->GetTaskType() != 0x322 && GetSubTask()->GetTaskType() != 0x322 && GetSubTask()->GetTaskType() != 0x324 && GetSubTask()->GetTaskType() != 0x334 && GetSubTask()->GetTaskType() != 0x327 && GetSubTask()->GetTaskType() != 0x328)
        return;
    if (fabs((float)pad->AimWeaponLeftRight(ped)) > 20.0f || fabs((float)pad->Func_551b10(ped)) > 20.0f)
        field_29 = 3;
    else if (pad->GetAccelerate())
        field_29 = 2;
    else if (pad->GetBrake())
        field_29 = 1;
    if (field_29 == 3)
        return;
    CPlaceable* veh = (CPlaceable*)m_Car;
    float a;
    float h = veh->GetHeading() - HALF_PI;
    float* right = (float*)veh->m_matrix;
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    CPlaceable* p = (CPlaceable*)ped;
    CVector* pp = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
    CVector d;
    d.x = pp->x - vp->x;
    d.y = pp->y - vp->y;
    d.z = pp->z - vp->z;
    float side = d.y * right[1] + d.x * right[0] + d.z * right[2];
    a = atan2(side, dist);
    a *= 0.7f;
    if (-((CVector*)((CEntity*)veh)->GetColModel())->y > dist) {
        if (a > 0.0f)
            a = gEnterCarCamAngle_8b96f0;
        else
            a = gEnterCarCamAngle_8b9660;
    }
    unsigned char mode = field_29;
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
        *ud -= gEnterCarCamStep_8b9644[(unsigned char)field_29] * gEnterCarCamMax_8b9650[(unsigned char)field_29];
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

bool Func_675530(void* veh, int door); // 0x675530 the door is usable

// urgent (priority 2): the subtask aborts urgently and the ped is put out at the door (stand still,
// 0x66c9a0 set out, the door closed when usable); otherwise only a 0x320 subtask decides
// 0x65dfd0
bool CTaskComplexEnterCar::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (!m_Car)
        return true;
    if (priority == 2) {
        m_pSubTask->MakeAbortable((CPed*)((void*)ped), 2, (CEvent*)((void*)event));
        CTaskSimpleStandStill still(-1, false, false, 8.0f);
        still.ProcessPed((CPed*)((void*)ped));
        if (m_TargetDoor) {
            CTaskSimpleCarSetPedOut out(m_Car, m_TargetDoor, false);
            out.ProcessPed((CPed*)((void*)ped));
        }
        if (m_TargetDoor && Func_675530(m_Car, m_TargetDoor)) {
            CTaskSimpleCarCloseDoorFromOutside close(m_Car, m_TargetDoor, 0);
            close.MakeAbortable((CPed*)((void*)ped), 2, (CEvent*)((void*)event));
        }
        return true;
    }
    if (m_pSubTask->GetTaskType() == 0x320)
        return m_pSubTask->MakeAbortable((CPed*)((void*)ped), priority, (CEvent*)((void*)event));
    return false;
}

bool Func_675960(CPed* ped, CVehicle* veh, unsigned startTime, CTask* sub); // 0x675960 (player gave up entering)
CPed* Func_675780(CVehicle* veh, int door);                                  // 0x675780 the ped at the door's seat
bool IsGroupLeader(CPed* p);                                              // 0x6139b0
bool Func_6755e0(void* veh);                                              // 0x6755e0
int Func_675600(void* ped);                                               // 0x675600
// the group of a leader entering as driver hears that the leader quit (CEventLeaderQuitEnteringCarAsDriver)
static __forceinline void TellGroupLeaderQuit_65e(CPed* ped) {
    CPedGroup* g = FindPedGroupOf(ped);
    if (g && g->membership.IsLeader(ped)) {
        CEventGroupEvent ge(ped, new CEventLeaderQuitEnteringCarAsDriver);
        g->intel.AddEvent(&ge);
    }
}
// a player giving up (0x675960): the group is told (as leader entering as driver), then flag 2 when
// the door's seat holds a ped with +0x46c bit 29, else flag 4. Vehicle unusable: the subtask is
// aborted (+0x3c set); a player giving up during 0x320 / 0xc8 / 0x2cb / 0x32a ends the task. A 0x320
// subtask's door position (+0x38, when +0x34) is copied to +0x2c.
// 0x65e130
CTask* CTaskComplexEnterCar::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* result = m_pSubTask;
    if (ped->IsPlayer() && !flag_10_2 && m_Car && Func_675960(ped, m_Car, this->m_EnterCarStartTime, m_pSubTask)) {
        if (flag_10_0 && !flag_10_1 && !flag_10_2 && IsGroupLeader(ped) && m_pSubTask->GetTaskType() != 0x327)
            TellGroupLeaderQuit_65e(ped);
        CPed* occupant;
        if (m_TargetDoor > 0 && (occupant = Func_675780(m_Car, m_TargetDoor)) != 0 && (occupant->m_nPedFlags & 0x20000000))
            flag_10_1 = 1;
        else
            flag_10_2 = 1;
    }
    if (!m_Car || !Func_6755e0(m_Car) || !Func_675600(ped)) {
        m_bAborting = 1;
        m_pSubTask->MakeAbortable(ped, 0, 0);
    } else if (flag_10_0 || ped->IsPlayer()) {
        int type = m_pSubTask->GetTaskType();
        if ((type == 0x320 || type == 0xc8 || type == 0x2cb || type == 0x32a) && ped->IsPlayer() && Func_675960(ped, m_Car, this->m_EnterCarStartTime, m_pSubTask)) {
            if (flag_10_0 && !flag_10_1 && !flag_10_2 && IsGroupLeader(ped))
                TellGroupLeaderQuit_65e(ped);
            result = 0;
        }
    }
    if (m_pSubTask->GetTaskType() == 0x320 && ((CTaskComplexGoToCarDoorAndStandStill*)m_pSubTask)->m_TargetDoor)
        m_TargetDoorPos = ((CTaskComplexGoToCarDoorAndStandStill*)m_pSubTask)->m_TargetPt;
    return result;
}
