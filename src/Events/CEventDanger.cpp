// 0x4ba010-0x4ba135: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_EDITABLE_CTOR_INLINE // base initialization inlined in this unit
#include "Event.h"
#include "Vehicle.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Entity.h"

// 0x4ba080
int CEventDanger::GetEventType() { return 75; }

// 0x4ba090
int CEventDanger::GetLifeTime() { return 0; }

// 0x4ba0a0
int CEventDanger::GetEventPriority() { return 20; }

// 0x4ba010
CEventDanger::CEventDanger(CEntity* entity, float f) : m_dangerFrom(entity) {
    if (m_dangerFrom)
        m_dangerFrom->RegisterReference((&m_dangerFrom));
    m_dangerRadius = f;
}

// 0x4ba0b0
CEventDanger::~CEventDanger() {
    if (m_dangerFrom)
        m_dangerFrom->CleanUpOldReference((&m_dangerFrom));
}

// 0x4ba110
CEntity* CEventDanger::GetSourceEntity() {
    CEntity* e = m_dangerFrom;
    if (!e)
        return e;
    unsigned char t = e->m_typeStatus & 7;
    if (t != 3 && t == 2 && (CEntity*)((CVehicle*)e)->m_driver) // vehicle: its driver (+0x460)
        e = (CEntity*)((CVehicle*)e)->m_driver;
    return e;
}
