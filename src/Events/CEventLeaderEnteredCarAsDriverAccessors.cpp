// 0x4936b0-0x4943b1: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_EDITABLE_DTOR_OUT_OF_LINE // 0x493a90 calls the base dtor at 0x4b3c80
#include "events/EventClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include <new>
#include "PointRoute.h"
#include "Vehicle.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "TaskManager.h"
#include "Timer.h"
#include "tasks/TaskIntFieldSetters.h"
// CTaskIntFieldSetters (include/tasks/TaskIntFieldSetters.h): the two setters of the ints at +0x14 / +0x1c.
// 0x493a30
CEventLeaderEnteredCarAsDriver::CEventLeaderEnteredCarAsDriver(CVehicle* v) {
    m_vehicle = v;
    if (v)
        v->RegisterReference(&m_vehicle);
}

// 0x493a90
CEventLeaderEnteredCarAsDriver::~CEventLeaderEnteredCarAsDriver() {
    if (m_vehicle != 0) {
        m_vehicle->CleanUpOldReference((CEntity**)&m_vehicle);
    }
}

// 0x493af0
int CEventLeaderEnteredCarAsDriver::GetEventType() { return 54; }

// 0x493b00
int CEventLeaderEnteredCarAsDriver::GetLifeTime() { return 0; }

// 0x493b10 target: ?CloneEditable@CEventLeaderEnteredCarAsDriver@@UAEPAVCEvent@@XZ
CEvent* CEventLeaderEnteredCarAsDriver::CloneEditable() {
    return new CEventLeaderEnteredCarAsDriver((CVehicle*)m_vehicle);
}

// 0x493b90
bool CEventLeaderEnteredCarAsDriver::AffectsPed(void* p) { return false; }

// 0x493ba0
bool CEventLeaderEnteredCarAsDriver::CanBeInterruptedBySameEvent() { return true; }

// 0x493bb0 target: ??_GCEventLeaderEnteredCarAsDriver@@UAEPAXI@Z

// 0x493c20
int CEventLeaderEnteredCarAsDriver::GetEventPriority() { return 46; }

// 0x493c30
void CPedGroup::Func_493c30(char a0) { field_2d0 = a0; }
