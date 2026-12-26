// Boundary: unproven: the original calls 0x45d980 (CPed::CreateDeadPedPickupCoors) from 0x45d9e0 (CPed::CreateDeadPedWeaponPickups); it is a separate object from Pickups.cpp (found by inlining trial).
#include "Common.h"
#include "Ped.h"
#include "Pickups.h"
#include "Vector.h"
#include "Matrix.h"

// 0x45d980
void CPed::CreateDeadPedPickupCoors(float* x, float* y, float* z) {
    CPickups::CreatePickupCoorsCloseToCoors(PLACEABLE_POS(this)->x, PLACEABLE_POS(this)->y, PLACEABLE_POS(this)->z,
                                            x, y, z);
}
