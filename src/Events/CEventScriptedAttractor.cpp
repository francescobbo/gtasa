#define CEVENTSCRIPTEDATTRACTOR_OUT_OF_LINE // 0x61b0f0/0x61b120 are the out-of-line ctor/dtor (the header inlines them elsewhere)
// 0x61b0f0-0x61b1c7: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x61b0f0
CEventScriptedAttractor::CEventScriptedAttractor(C2dEffect* effect, CEntity* entity) : CEventAttractor(effect, entity, false) {}

// 0x61b120
CEventScriptedAttractor::~CEventScriptedAttractor() {}

// 0x61b130
int CEventScriptedAttractor::GetEventType() { return 48; }

// 0x61b140
CEvent* CEventScriptedAttractor::CloneEditable() { return new CEventScriptedAttractor(m_2dEffect, m_entity); }

// 0x61b1a0 target: ??_GCEventScriptedAttractor@@UAEPAXI@Z
