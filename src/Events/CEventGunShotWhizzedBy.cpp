// Boundary: CEventGunShotWhizzedBy ctor 0x4b9910 and dtor 0x4b9a10 (0x4b9905, 0x4b9a06) merged here: same class, match holds.
// 0x4b99d0-0x4b9a06: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_EDITABLE_CTOR_INLINE // the original inlines the base ctors into 0x4b9910
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// Body of CEventGunShot::CEventGunShot (0x4b3e20), inlined by the original's ctor: defined inline here.
inline CEventGunShot::CEventGunShot(CEntity* e, CVector a, CVector b, bool c) {
    m_firedBy = e;
    m_startPoint = a;
    m_endPoint = b;
    m_bHasNoSound = c;
    if (e)
        m_firedBy->RegisterReference(&m_firedBy);
}
// 0x4b9910
CEventGunShotWhizzedBy::CEventGunShotWhizzedBy(CEntity* e, const CVector& a, const CVector& b, bool c)
    : CEventGunShot(e, a, b, c) {}

// 0x4b99d0
int CEventGunShotWhizzedBy::GetEventType() { return 49; }

// 0x4b99e0
int CEventGunShotWhizzedBy::GetLifeTime() { return 0; }

// 0x4b99f0
bool CEventGunShotWhizzedBy::CanBeInterruptedBySameEvent() { return true; }

// 0x4b9a00
int CEventGunShotWhizzedBy::GetEventPriority() { return 36; }

// Body of CEventGunShot::~CEventGunShot (0x4b3f40), inlined by the original's dtor: defined inline here.
#ifndef GTA_PORT // the port keeps one body: CEvent.cpp
inline CEventGunShot::~CEventGunShot() {
    if (m_firedBy) m_firedBy->CleanUpOldReference(&m_firedBy);
}
#endif

// 0x4b9a10
CEventGunShotWhizzedBy::~CEventGunShotWhizzedBy() {}
