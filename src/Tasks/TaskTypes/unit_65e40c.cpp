// Unit 0x65e40c-0x65e5f0 (no RTTI of its own): CTaskComplexEnterCar helpers (by the callers in
// 0x662780). Bring-up code (behavioural, by raw offsets).
#include "CarEnterExit.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "PedIntelligence.h"
#include "DriveTarget.h"


// 0x65e410
int CTaskComplexEnterCar::ComputeTargetDoorOppositeToFlag() { return flag_10_0 && m_TargetDoor == 8 ? 10 : 0; }

// 0x65e430
void CTaskComplexEnterCar::SetVehicleFlags(CPed* ped) {
    unsigned char f = (unsigned char)Func_674d30(m_Car, m_TargetDoor, true);
    m_Car->SetGettingInFlags(f);
    m_DoorFlagsSet = f;
    field_28 = 1;
    m_Car->m_nNumGettingIn++;
    if (field_18) {
        unsigned char g = (unsigned char)Func_674d30(m_Car, field_18, true);
        if (g != f) {
            m_Car->SetGettingInFlags(g);
            m_DoorFlagsSet |= g;
        }
    }
}

// 0x65e4a0
void CTaskComplexEnterCar::PrepareVehicleForPedEnter(CPed* ped) {
    unsigned char v = m_Car->m_autoPilot.m_nCruiseSpeed;
    if (v)
        m_CruiseSpeed = (float)v;
    if (!ped->IsPlayer() || !Func_6754f0(m_Car, m_TargetDoor) || Func_675570(m_Car, m_TargetDoor, ped))
        m_Car->m_autoPilot.m_nCruiseSpeed = 0;
}

// 0x65e510
void CTaskComplexEnterCar::PreparePedForVehicleEnter(CPed* ped) {
    ped->m_flags &= ~1u;
    CPedIntelligence* intel = ped->m_intelligence;
    if (intel->GetTaskDuck(1))
        (ped->m_intelligence)->GetTaskDuck(1)->MakeAbortable(ped, 1, 0);
}

// 0x65e550
void CTaskComplexEnterCar::CreateTaskUtilityLineUpPedWithCar(CPed* ped) {
    CVector* p = ped->GetPosition();
    CVector door;
    Func_674f20(&door, m_Car, m_TargetDoor);
    CVector d;
    d.x = door.x - p->x;
    d.y = door.y - p->y;
    d.z = door.z - p->z;
    field_38 = (CLineUp*)new CDriveTarget(&d, 600, 0, m_TargetDoor); // same object as CLineUp (LineUp.h)
}
