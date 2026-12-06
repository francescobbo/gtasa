// Unit 0x65e40c-0x65e5f0 (no RTTI of its own): CTaskComplexEnterCar helpers (by the callers in
// 0x662780). Bring-up code (behavioural, by raw offsets).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "PedIntelligence.h"
#include "DriveTarget.h"

int Func_674d30(void* veh, int door, bool b);     // 0x674d30 the anim flags of a door
bool Func_6754f0(CVehicle* veh, int door);        // 0x6754f0
char Func_675570(void* veh, int door, CPed* ped); // 0x675570
CVector Func_674f20(CVehicle* veh, int door);     // 0x674f20 door position

// 0x65e410
int CTaskComplexEnterCar::ComputeTargetDoorOppositeToFlag() { return flag_10_0 && m_TargetDoor == 8 ? 10 : 0; }

// 0x65e430
void CTaskComplexEnterCar::SetVehicleFlags(CPed* ped) {
    char* t = (char*)this;
    unsigned char f = (unsigned char)Func_674d30(m_Car, m_TargetDoor, true);
    ((CVehicle*)m_Car)->SetGettingInFlags(f);
    m_DoorFlagsSet = f;
    t[0x28] = 1;
    ((unsigned char*)m_Car)[0x485]++;
    if (field_18) {
        unsigned char g = (unsigned char)Func_674d30(m_Car, field_18, true);
        if (g != f) {
            ((CVehicle*)m_Car)->SetGettingInFlags(g);
            m_DoorFlagsSet |= g;
        }
    }
}

// 0x65e4a0
void CTaskComplexEnterCar::PrepareVehicleForPedEnter(CPed* ped) {
    unsigned char v = ((unsigned char*)m_Car)[0x3d0];
    if (v)
        m_CruiseSpeed = (float)v;
    if (!ped->IsPlayer() || !Func_6754f0((CVehicle*)m_Car, m_TargetDoor) || Func_675570(m_Car, m_TargetDoor, ped))
        ((unsigned char*)m_Car)[0x3d0] = 0;
}

// 0x65e510
void CTaskComplexEnterCar::PreparePedForVehicleEnter(CPed* ped) {
    ped->m_flags &= ~1u;
    CPedIntelligence* intel = (CPedIntelligence*)ped->m_intelligence;
    if (intel->GetTaskDuck(1))
        ((CPedIntelligence*)ped->m_intelligence)->GetTaskDuck(1)->MakeAbortable(ped, 1, 0);
}

// 0x65e550
void CTaskComplexEnterCar::CreateTaskUtilityLineUpPedWithCar(CPed* ped) {
    CVector* p = ped->GetPosition();
    CVector door = Func_674f20((CVehicle*)m_Car, m_TargetDoor);
    CVector d;
    d.x = door.x - p->x;
    d.y = door.y - p->y;
    d.z = door.z - p->z;
    field_38 = (intptr_t) new CDriveTarget(&d, 600, 0, m_TargetDoor);
}
