// Boundary: unproven: named by content (CEventLeanOnVehicle and CEventPassObject, RTTI class names of the functions).
// 0x686050-0x686446: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from these
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Entity.h"
#include "Ped.h"
#include "Vehicle.h"

// 0x686050
CEventLeanOnVehicle::CEventLeanOnVehicle(CEntity* veh, int time) {
    m_vehicle = (CVehicle*)veh;
    m_leanAnimDurationInMs = time;
    if (veh)
        veh->RegisterReference((CEntity**)&m_vehicle);
}

// 0x6860b0
CEventLeanOnVehicle::~CEventLeanOnVehicle() {
    if (m_vehicle)
        m_vehicle->CleanUpOldReference((CEntity**)&m_vehicle);
}

// 0x686110
int CEventLeanOnVehicle::GetEventType() { return 92; }

// 0x686120
int CEventLeanOnVehicle::GetLifeTime() { return 0; }

// 0x686130
CEvent* CEventLeanOnVehicle::Clone() { return new CEventLeanOnVehicle(m_vehicle, m_leanAnimDurationInMs); }

// 0x6861b0
bool CEventLeanOnVehicle::AffectsPed(void* p) { return true; }

// 0x6861c0 target: ??_GCEventLeanOnVehicle@@UAEPAXI@Z

// 0x686230
CEventPassObject::CEventPassObject(CPed* e, bool b) {
    m_giver = e;
    if (e)
        e->RegisterReference((CEntity**)&m_giver);
    m_dontPassObject = b;
}

// 0x6862b0
CEventPassObject::~CEventPassObject() {
    if (m_giver)
        m_giver->CleanUpOldReference((CEntity**)&m_giver);
}

// 0x686310
int CEventPassObject::GetEventType() { return 89; }

// 0x686320
int CEventPassObject::GetLifeTime() { return 0; }

// 0x686330
CEvent* CEventPassObject::Clone() { return new CEventPassObject(m_giver, m_dontPassObject); }

// 0x6863b0
bool CEventPassObject::AffectsPed(void* p) { return true; }

// 0x6863c0 target: ??_GCEventPassObject@@UAEPAXI@Z

// 0x686430
int CEventLeanOnVehicle::GetEventPriority() { return 12; }

// 0x686440
int CEventPassObject::GetEventPriority() { return 11; }
