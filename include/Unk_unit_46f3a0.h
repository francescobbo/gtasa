#pragma once
#include "Vector.h"

// An animation name and an animation block name (the script's patrol point, CPatrolRoute::PointInfo
// in gta-reversed; 0x28 bytes: the 8-entry array of CAnimPosList_470290 is at +0x4 and the positions at +0x144).
struct CNamePairEntry_470290 {
    CNamePairEntry_470290(const char* first, const char* second); // 0x46f270
    void CopyFrom(const CNamePairEntry_470290* source);           // 0x46f2d0

    char name[0x18];  // +0x0
    char name2[0x10]; // +0x18
};
typedef char CNamePairEntry_470290_size_check[sizeof(CNamePairEntry_470290) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

struct CAnimPosList_470290 {
    int count;                      // +0x0
    CNamePairEntry_470290 names[8]; // +0x4
    CVector positions[8];           // +0x144

    bool Add(const CVector* pos, const CNamePairEntry_470290* namesIn); // 0x470290
};
