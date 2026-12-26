// 0x654c80-0x654db6: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "Vehicle.h"

// 0x654c80
CTaskComplexWaitForBus::CTaskComplexWaitForBus() { m_BusToWaitFor = nullptr; }

// 0x654ca0
int CTaskComplexWaitForBus::GetTaskType() { return 237; }

// 0x654cc0
CTask* CTaskComplexWaitForBus::CreateNextSubTask(CPed* p) {
    CPlayerPed* player = 0;
    int type = m_pSubTask->GetTaskType();
    if (type == 238) {
        m_BusToWaitFor = (CVehicle*)((CTaskComplex*)m_pSubTask)->m_pSubTask; // sic: the sub-sub-task slot holds the vehicle
        return new CTaskComplexEnterCarAsPassenger(m_BusToWaitFor, 0, false);
    } else if (type == 700) {
        p->m_nPedFlags |= 0x20000000;
        p->m_flags |= 0x800;
        player = FindPlayerPed(-1);
        if ((player && m_BusToWaitFor->IsPassenger((CPed*)player)) || m_BusToWaitFor->IsDriver((CPed*)player)) {
            (*(int*)&((CPed*)player)->m_playerData->m_nBusFaresCollected) += 5; // +0x80 of the player data
        }
    }
    return 0;
}

// 0x654db0
CTask* CTaskComplexWaitForBus::ControlSubTask(CPed* p) { return m_pSubTask; }

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65b9d0 target: ??_GCTaskComplexWaitForBus@@UAEPAXI@Z
