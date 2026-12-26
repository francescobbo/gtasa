// 0x654dc0-0x654e95: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "PedIntelligence.h"
#include "Timer.h"

// 0x654dc0
CTaskSimpleWaitForBus::CTaskSimpleWaitForBus() { m_bus = 0; }

// 0x654de0
int CTaskSimpleWaitForBus::GetTaskType() { return 238; }

// 0x654df0
bool CTaskSimpleWaitForBus::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }


// done (and field_8 = the vehicle) once one of the 16 vehicles the ped's intelligence (+0xe0) lists is
// scanned (+0x429 bit 1), nearly stopped and has a passenger seat free
// 0x654e10
bool CTaskSimpleWaitForBus::ProcessPed(CPed* p) {
    CPedIntelligence* intel = p->GetIntelligence();
    int i = 0;
    do {
        CVehicle* veh = (CVehicle*)intel->m_vehicleScanner.m_apEntities[i]; // the vehicle scanner finds vehicles
        if (veh && (veh->m_vehicleFlagBytes[1] & 2)) {
            float* mv = (&veh->m_vecMoveSpeed.x);
            float sq = mv[1] * mv[1] + mv[0] * mv[0] + mv[2] * mv[2];
            if (sq < 0.000025f && veh->m_nNumPassengers < (int)veh->m_nMaxPassengers - 1) {
                m_bus = veh;
                return true;
            }
        }
        i++;
    } while (i < 16);
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65ba70 target: ??_GCTaskSimpleWaitForBus@@UAEPAXI@Z
