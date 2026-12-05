#pragma once
#include "Vector.h"
class CEntity;
class CPed;
// CCoverPoint (name and layout from gta-reversed's CoverPoint.h, paired by size, offsets and use): a record of the
// table at 0xca3e08 (100 of 0x1c; gta-reversed CCover::m_Points): a type (non-zero = in use; 3 = a point on the map, the
// others tie it to an entity: the code here takes 1 for a vehicle and 2 for an object where gta-reversed has
// them the other way round, see 0x638aa0), a usage byte, a direction byte, a position and an entity, then the two
// peds it covers (+0x14, +0x18). The ped's +0x788 (gta-reversed m_pCoverPoint) points at one; 0x638830 clears the
// record's two ped references that hold the ped.
struct CCoverPoint {
    void Func_638830(CPed* ped); // 0x638830 (gta-reversed ReleaseCoverPointForPed)
    void Func_6387f0(CPed* ped); // 0x6387f0 (partial: the ped into +0x14 / +0x18, or the unwritten path)
    char used;                   // +0x0 the type (gta-reversed m_Type), 0 = free
    char field_1;                // +0x1 (gta-reversed m_Usage)
    unsigned char field_2;       // +0x2 (gta-reversed m_Dir: the heading byte for type 3)
    char pad_3;
    CVector pos;     // +0x4 (gta-reversed m_PointOnMap)
    CEntity* entity; // +0x10 registered reference (gta-reversed m_CoverEntity)
    int field_14;    // +0x14 (gta-reversed m_CoveredPeds[0])
    int field_18;    // +0x18 (gta-reversed m_CoveredPeds[1])
};
typedef char CCoverPoint_size_check[sizeof(CCoverPoint) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
