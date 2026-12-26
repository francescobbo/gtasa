// 0x65d940-0x65da26: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from this Clone, not inlined
#define CEVENT_DTOR_OUT_OF_LINE // deleting destructor calls 0x4b3770
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x65d940
CEventLeaderQuitEnteringCarAsDriver::CEventLeaderQuitEnteringCarAsDriver() {}

// 0x65d970
int CEventLeaderQuitEnteringCarAsDriver::GetEventType() { return 57; }

// 0x65d980
int CEventLeaderQuitEnteringCarAsDriver::GetLifeTime() { return 0; }

// 0x65d990
CEvent* CEventLeaderQuitEnteringCarAsDriver::Clone() { return new CEventLeaderQuitEnteringCarAsDriver(); }

// 0x65d9e0
bool CEventLeaderQuitEnteringCarAsDriver::AffectsPed(void* p) { return false; }

// 0x65d9f0 target: ??_GCEventLeaderQuitEnteringCarAsDriver@@UAEPAXI@Z

// 0x65da20
int CEventLeaderQuitEnteringCarAsDriver::GetEventPriority() { return 48; }
