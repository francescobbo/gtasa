// Boundary: unproven: the original calls 0x45d980 (CPed::CreateDeadPedPickupCoors) from 0x45d9e0 (CPed::DropWeapons_45d9e0); it is a separate object from Pickups.cpp (found by inlining trial).
#include "Common.h"
#include "Ped.h"
#include "Pickups.h"
#include "Vector.h"
#include "Matrix.h"

// 0x45d980
void CPed::CreateDeadPedPickupCoors(float* param_2, float* param_3, float* param_4) {
    // the matrix's position, or the placement's (the original loads the three floats as floats)
    CVector* pos = this->m_matrix ? &this->m_matrix->pos : (CVector*)&this->m_placement;
    CPickups::CreatePickupCoorsCloseToCoors(pos->x, pos->y, pos->z, (float*)(param_2), (float*)(param_3), (float*)(param_4));
    return;
}
