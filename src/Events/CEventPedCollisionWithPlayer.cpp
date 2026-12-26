// 0x61aec0-0x61afc7: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x61aec0
CEventPedCollisionWithPlayer::CEventPedCollisionWithPlayer(short a, float b, CPed* ped, CVector* v1, CVector* v2, int c, int d)
    : CEventPedCollisionWithPed(a, b, ped, v1, v2, c, d) {}

// 0x61af10
int CEventPedCollisionWithPlayer::GetEventType() { return 3; }

// 0x61af00
CEventPedCollisionWithPlayer::~CEventPedCollisionWithPlayer() {}

// 0x61af20
CEvent* CEventPedCollisionWithPlayer::Clone() { return new CEventPedCollisionWithPlayer(m_pieceType, m_damageIntensity, m_victim, &m_collisionImpactVelocity, &m_collisionPos, m_movestate, m_victimMoveState); }

// 0x61afa0 target: ??_GCEventPedCollisionWithPlayer@@UAEPAXI@Z
