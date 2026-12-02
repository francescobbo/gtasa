// Unit 0x4b9905-0x4b99d0: the CEventGunShotWhizzedBy ctor.
#include "Event.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"

// 0x4b9910
CEventGunShotWhizzedBy::CEventGunShotWhizzedBy(CReferenced* e, const CVector& a, const CVector& b, bool c)
    : CEventGunShot(e, a, b, c) {}
