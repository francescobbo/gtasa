// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskSteeringAndGroupHelpers.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "Vector.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include <math.h>
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "VehicleAnimGroup.h"
#include "Timer.h"
#include "DataGlobalsC.h"

float GetCarToGoToCoors(CEntity* veh, CVector* target, int style, int a3); // 0x41dd60 (steering, one per mode)
float GetCarToGoToCoorsStraightLine(CEntity* veh, CVector* target, int style, int a3); // 0x41df00
float GetCarToGoToCoorsAccurate(CEntity* veh, CVector* target, int style, int a3); // 0x41e040
float GetCarToGoToCoorsRacing(CEntity* veh, CVector* target, int style, int a3); // 0x41e180

// 0x66a250
bool CTaskSimpleCarSetTempAction::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!m_pVehicle) {
        m_pVehicle = ped->m_pVehicle;
        if (m_pVehicle)
            m_pVehicle->RegisterReference((CEntity**)&m_pVehicle);
    }
    if (CTaskSimpleCarDrive::ProcessPed(ped) && m_pVehicle) {
        m_pVehicle->m_autoPilot.m_nTempAction = 0;
        m_pVehicle->m_autoPilot.m_nTempActionTime = gTimeMs;
        return true;
    }
    if (m_pVehicle) {
        if (m_TempAct) {
            m_pVehicle->m_autoPilot.m_nTempAction = (unsigned char)m_TempAct;
            m_pVehicle->m_autoPilot.m_nTempActionTime = m_DurMs + gTimeMs;
            m_TempAct = 0;
            return false;
        }
    }
    if (m_pVehicle && !m_pVehicle->m_autoPilot.m_nTempAction)
        return true;
    return false;
}

// 0x66a300
CTask* CTaskComplexDriveToPoint::Drive(CPed* ped) {
    CTask* ret = m_pSubTask;
    CVehicle* veh = m_Veh;
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement.x;
    CVector* target = &m_Point;
    float x = target->x - vp->x;
    float y = target->y - vp->y;
    float z = target->z - vp->z;
    float dist = sqrtf(y * y + x * x + z * z);
    if (this->m_Radius > dist) {
        veh->m_autoPilot.m_nCarMission = 0; // vehicle byte +0x3ba
        field_38 = 1;
        return 0;
    }
    if (dist < 3.0f && !veh->m_autoPilot.m_nCarMission) {
        field_38 = 1;
        return 0;
    }
    if (!veh->m_autoPilot.m_nCruiseSpeed)
        veh->m_autoPilot.m_nCruiseSpeed = (unsigned char)(int)m_CruiseSpeed; // vehicle byte +0x3d0
    if (IsWayBlocked(ped)) {
        field_38 = 1;
        return 0;
    }
    switch (this->field_30) {
        case 0: GetCarToGoToCoors(veh, target, m_CarDrivingStyle, 0); break;
        // The jump table at 0x66a498 orders these two cases opposite to their code addresses.
        case 1: GetCarToGoToCoorsAccurate(veh, target, m_CarDrivingStyle, 0); break;
        case 2: GetCarToGoToCoorsStraightLine(veh, target, m_CarDrivingStyle, 0); break;
        case 3: GetCarToGoToCoorsRacing(veh, target, m_CarDrivingStyle, 0); break;
    }
    return ret;
}

// 0x66a4b0
float* CVehicleAnimGroup::ComputeProcessDoorTimes(int a0, float* p1, float* p2) {
    *p1 = m_processDoorStartTimes[a0];
    *p2 = m_processDoorStopTimes[a0];
    return p2;
}

// the entry point of a vehicle anim group

// 0x66a500
CVector CVehicleAnimGroupData::ComputeAnimDoorOffsets(int group, int index) { return gVehicleAnimGroups[group].GetDoorEntryPoint(index); }

// 0x66a530
void GetVehicleAnimTimings(int group, int i, float* start, float* end) {
    CVehicleAnimGroup& anim = gVehicleAnimGroups[group];
    *start = anim.m_processDoorStartTimes[i];
    *end = anim.m_processDoorStopTimes[i];
}

// 0x66a560
int CVehicleAnimGroupData::DoCloseDoorAfterGettingOut(int a0) { return ~gVehicleAnimGroups[a0].flags & 1; }

// 0x66a5a0
int CVehicleAnimGroupData::DoOpenDoorBeforeGettingIn(int a0) { return ~(gVehicleAnimGroups[a0].flags >> 6) & 1; }

// 0x66a580
int CVehicleAnimGroupData::DoCloseDoorAfterGettingIn(int a0) { return ~(gVehicleAnimGroups[a0].flags >> 1) & 1; }

// 0x66a5e0
void CVehicleAnimGroup::DeadCode_66a5e0(char a0) { ((char*)generalTiming)[8] = a0; } // sic: a byte of the float at +0x14

// 0x66a5f0
void CVehicleAnimGroup::DeadCode_66a5f0(char a0) { ((char*)generalTiming)[9] = a0; } // sic: a byte of the float at +0x14

// sets the point and radius when forced or changed

// 0x66a600
void CTaskSimpleGoTo::SetTargetAndRadius(CVector* p, float r, bool force) {
    if (force || m_vecTargetPoint.x != p->x || m_vecTargetPoint.y != p->y || m_vecTargetPoint.z != p->z || field_18 != r) {
        m_vecTargetPoint = *p;
        field_18 = r;
        m_GoToFlags = (m_GoToFlags & 0xf0) | 0x20;
    }
}
