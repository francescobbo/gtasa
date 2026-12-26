// 0x66ba00-0x66bbf6: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "events/EventClasses.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"

// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)


// 0x66ba60
int CTaskSimpleCarWaitToSlowDown::GetTaskType() { return 809; }

// 0x66ba70
CTaskSimpleCarWaitToSlowDown::~CTaskSimpleCarWaitToSlowDown() {
    if (m_TargetVehicle) {
        m_TargetVehicle->CleanUpOldReference((CEntity**)&m_TargetVehicle);
        return;
    }
}

// priority 2 (and 1 for an event of type 9 with +0x40 and +0xc set) aborts; else stops (+0x10 = 2)

// 0x66bad0
bool CTaskSimpleCarWaitToSlowDown::MakeAbortable(CPed* ped, int prio, CEvent* ev) {
    if (prio == 2)
        return true;
    if (prio == 1 && ev && ev->GetEventType() == 9 && ((CEventDamage*)ev)->response.field_8 && ((CEventDamage*)ev)->m_bAddToEventGroup)
        return true;
    m_SlowType = 2;
    return false;
}

// 0x66bb30
bool CTaskSimpleCarWaitToSlowDown::SetPedPosition(void* ped) {
    if (m_TargetVehicle)
        ((CPed*)ped)->SetPositionInVehicle();
    return true;
}

// 0x66bb50
bool CTaskSimpleCarWaitToSlowDown::ProcessPed(CPed* ped) {
    CVehicle* v = m_TargetVehicle;
    if (!v || m_SlowType == 2)
        return true;
    CPed* driver = v->m_driver;
    if (driver && !driver->IsPlayer() && ped == m_TargetVehicle->m_driver) {
        m_TargetVehicle->m_autoPilot.m_nCruiseSpeed = 0;
        m_TargetVehicle->m_autoPilot.m_nCarMission = 0;
    }
    switch (m_SlowType) {
        case 0:
            if (m_TargetVehicle->CanPedStepOutCar(0))
                return true;
            return m_TargetVehicle->CanPedJumpOutCar(ped);
        case 1:
            return m_TargetVehicle->CanPedStepOutCar(0);
    }
    return false;
}
