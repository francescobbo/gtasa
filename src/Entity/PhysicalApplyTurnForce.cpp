// Boundary: unproven: one CPhysical method (0x685fd0) between the flee and event units; named by what it does.
// units.txt row 0x685fca-0x686050 (class unknown).
#include "Physical.h"

// the two vectors passed on to 0x553a40 (thiscall: this is the physical, e.g. a vehicle from 0x70b4e0)
// 0x685fd0
void CPhysical::ApplyTurnForceAtPoint(float xd, float yd, float zd, float xo, float yo, float zo) {
    ApplyTurnForce(CVector(xd, yd, zd), CVector(xo, yo, zo));
}
