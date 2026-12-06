// Unit 0x4b9b16-0x4b9b80: the CEventSeenPanickedPed dtor.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "Entity.h"
#include "Ped.h"

// 0x4b9b20
CEventSeenPanickedPed::~CEventSeenPanickedPed() {
    if (m_ped)
        m_ped->CleanUpOldReference((CEntity**)&m_ped);
}
