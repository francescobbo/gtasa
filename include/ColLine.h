#pragma once
#include "Vector.h"
// A collision line: start +0x0, end +0x10 (0x20 bytes; built by 0x4100f0, tested by 0x415ae0).
// Name from behaviour. src/Collision/unit_40ff50.cpp has a local copy (CBox_4100c0) to fold in.
class CColLine {
public:
    CColLine(const CVector& start, const CVector& end); // 0x4100f0
    CVector start;                                      // +0x0
    float pad_c;
    CVector end; // +0x10
    float pad_1c;
};
typedef char CColLine_size_check[sizeof(CColLine) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
