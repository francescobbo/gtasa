#pragma once
#include "Vector.h"

struct CNamePairEntry_470290 {
    char name[0x18];  // +0x0
    char name2[0x10]; // +0x18
};

struct CAnimPosList_470290 {
    int count;                      // +0x0
    CNamePairEntry_470290 names[8]; // +0x4
    CVector positions[8];           // +0x144

    bool Add(const CVector* pos, const CNamePairEntry_470290* namesIn); // 0x470290
};
