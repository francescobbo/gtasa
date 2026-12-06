#pragma once
#include "Vector.h"

// CColFaceGroup: a triangle section of collision data (name from CColData::GetNumFaceGroups; src/Collision/unit_40ff50.cpp
// 0x417140: "triangle sections (0x1c: box, first +0x18, last +0x1a) stored backwards before the triangles").
// The groups sit backwards right before the triangles, after them the count: [... group 1][group 0][count][triangles].
struct CColFaceGroup {
    CVector m_min;          // +0x0 box minimum (CColBox::m_min)
    CVector m_max;          // +0xc box maximum (CColBox::m_max)
    short m_nFirstTriangle; // +0x18 triangles first..last, inclusive
    short m_nLastTriangle;  // +0x1a
};
typedef char CColFaceGroup_size_check[sizeof(CColFaceGroup) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

struct CColFaceGroupTail { // the 0x20 bytes right before the triangles of a CColData with flag 2
    CColFaceGroup group0;    // -0x20 group 0; group k is k records further back
    int count;               // -0x4 the number of groups
};
typedef char CColFaceGroupTail_size_check[sizeof(CColFaceGroupTail) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
