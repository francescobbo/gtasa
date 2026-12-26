// 0x61afe0-0x61b0e7: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x61afe0
CEventPlayerCollisionWithPed::CEventPlayerCollisionWithPed(short a, float b, CPed* ped, CVector* v1, CVector* v2, int c, int d)
    : CEventPedCollisionWithPed(a, b, ped, v1, v2, c, d) {}

// 0x61b030
int CEventPlayerCollisionWithPed::GetEventType() { return 4; }

// 0x61b020
CEventPlayerCollisionWithPed::~CEventPlayerCollisionWithPed() {}

// 0x61b040
CEvent* CEventPlayerCollisionWithPed::Clone() { return new CEventPlayerCollisionWithPed(m_pieceType, m_damageIntensity, m_victim, &m_collisionImpactVelocity, &m_collisionPos, m_movestate, m_victimMoveState); }

// 0x61b0c0 target: ??_GCEventPlayerCollisionWithPed@@UAEPAXI@Z
