// Unit 0x4b9b16-0x4b9b80: the CEventSeenPanickedPed dtor.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x4b9b20
CEventSeenPanickedPed::~CEventSeenPanickedPed() {
    if (field_14)
        field_14->RemoveReference(&field_14);
}
