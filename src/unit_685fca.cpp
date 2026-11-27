// units.txt row 0x685fca-0x686050 (class unknown).
#include "Placeable.h"

// the two vectors passed on to 0x553a40 (thiscall: this is the physical, e.g. a vehicle from 0x70b4e0)
// 0x685fd0
void CPhysical::Func_685fd0(CVector f, CVector point) { ApplyTurnForce(f, point); }
