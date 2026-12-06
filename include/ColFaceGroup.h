#pragma once
#include "Vector.h"

// CColFaceGroup: a triangle section of collision data (name from CColData::GetNumFaceGroups; src/Collision/unit_40ff50.cpp
// 0x417140: "triangle sections (0x1c: box, first +0x18, last +0x1a) stored backwards before the triangles").
// Record k starts 0x20 + k * 0x1c bytes before m_pTriangles (the dword before the triangles is the count).
struct CColFaceGroup {
    CVector m_min;          // +0x0 box minimum (CColBox::m_min)
    CVector m_max;          // +0xc box maximum (CColBox::m_max)
    short m_nFirstTriangle; // +0x18 triangles first..last, inclusive
    short m_nLastTriangle;  // +0x1a
};
typedef char CColFaceGroup_size_check[sizeof(CColFaceGroup) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
