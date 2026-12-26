// 0x4b9a70-0x4b9b16: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_EDITABLE_CTOR_INLINE // base initialization inlined in this unit
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Entity.h"
#include "Ped.h"

// 0x4b9a70
CEventSeenPanickedPed::CEventSeenPanickedPed(CEntity* ped) : m_ped((CPed*)ped) {
    if (m_ped)
        m_ped->RegisterReference((CEntity**)&m_ped);
}

// 0x4b9ae0
int CEventSeenPanickedPed::GetEventType() { return 65; }

// 0x4b9af0
int CEventSeenPanickedPed::GetLifeTime() { return 0; }

// 0x4b9b00
CEntity* CEventSeenPanickedPed::GetSourceEntity() { return m_ped; }

// 0x4b9b10
int CEventSeenPanickedPed::GetEventPriority() { return 13; }
