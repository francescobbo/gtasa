#pragma once
#include "Vector.h"
class CPed;
class CEventGroup;
// The ped intelligence's stuck checker (CPedIntelligence +0x264, 0x10 bytes; its default ctor is inline: both shorts 0).
// Name and layout from gta-reversed (CPedStuckChecker: m_lastNonStuckPoint, m_FramesInAir, m_state), same behaviour as 0x61f030.
// A ped that has hardly moved for a while (on the ground: put back onto it; on a building: pushed sideways towards the
// lower side) raises a CEventStuckInAir, unless one with +0xc over 1 is pending.
class CPedStuckChecker {
public:
    bool TestPedStuck(CPed* ped, CEventGroup* events); // 0x61f030
    CVector lastPos;                                   // +0x0
    unsigned short count;                              // +0xc frames since lastPos
    unsigned short state;                              // +0xe 1 stuck on the ground, 2 stuck on a building
};
typedef char CPedStuckChecker_size_check[sizeof(CPedStuckChecker) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
