#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) in CEventInteriorUseInfo::Clone
#define CEVENT_DTOR_OUT_OF_LINE // the 0x6a0200 destructor tail-calls the out-of-line CEvent dtor at 0x4b3770
// 0x6a01d0-0x6a02f6: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x6a01d0
CEventInteriorUseInfo::CEventInteriorUseInfo(InteriorInfo_t* a, Interior_c* b, unsigned c, bool d)
    : m_InteriorInfo(a), m_Interior(b), m_ActionAnimTime(c), m_LoopAction(d) {}

// 0x6a0200
CEventInteriorUseInfo::~CEventInteriorUseInfo() {}

// 0x6a0210
int CEventInteriorUseInfo::GetEventType() { return 81; }

// 0x6a0220
int CEventInteriorUseInfo::GetLifeTime() { return 0; }

// 0x6a0230
CEvent* CEventInteriorUseInfo::Clone() { return new CEventInteriorUseInfo(m_InteriorInfo, m_Interior, m_ActionAnimTime, m_LoopAction); }

// 0x6a02b0
bool CEventInteriorUseInfo::AffectsPed(void* p) { return true; }

// 0x6a02c0 target: ??_GCEventInteriorUseInfo@@UAEPAXI@Z

// 0x6a02f0
int CEventInteriorUseInfo::GetEventPriority() { return 9; }
