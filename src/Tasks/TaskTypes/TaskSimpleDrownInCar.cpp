// 0x652200-0x65230a: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Vehicle.h"
#include "Common.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "Stats.h"

// 0x652200
CTaskSimpleDrownInCar::CTaskSimpleDrownInCar() {}

// 0x652220
int CTaskSimpleDrownInCar::GetTaskType() { return 216; }

// 0x652230
bool CTaskSimpleDrownInCar::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x65a560 target: ??_GCTaskSimpleDrownInCar@@UAEPAXI@Z

// the ped drowns: state 0x36, flag 0x200 off, a stat for the player, the player's vehicle flagged, a death event
// 0x652250
bool CTaskSimpleDrownInCar::ProcessPed(CPed* p) {
    CPed* ped = p;
    ped->SetPedState(0x36);
    ped->m_nPedFlags &= ~0x200u;
    if (ped == (CPed*)FindPlayerPed(-1))
        IncrementStat(0xaa, 1.0f);
    if (ped == (CPed*)FindPlayerPed(-1)) {
        CVehicle* veh = ped->m_pVehicle;
        veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x48;
    }
    CEventDeath ev(true);
    ped->GetIntelligence()->GetEventGroup()->Add(&ev, false);
    return true;
}
