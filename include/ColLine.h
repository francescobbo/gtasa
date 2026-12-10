#pragma once
#include "Vector.h"
// A collision line: start +0x0, end +0x10 (0x20 bytes; built by 0x4100f0, tested by 0x415ae0).
// Name from behaviour. Collision/CollisionTests.cpp has a local copy (CBox_4100c0) to fold in.
class CColLine {
public:
    CColLine() {} // empty: ProcessColModels' static CColLine array takes an init-guard bit (0x9e0538) and no code
    __declspec(noinline) CColLine(const CVector& start, const CVector& end); // 0x4100f0
    void Set(const CVector& start, const CVector& end); // 0x4100c0
    CVector* GetStart();                                   // 0x4103d0 returns the +0 start vector
    void Func_4103b0(CColLine* p0);                     // 0x4103b0 (start = p0->start)
    void Func_4103e0(CColLine* p0);                     // 0x4103e0 (end = p0->start)
    CVector start;                                      // +0x0
    float pad_c;
    CVector end; // +0x10
    float pad_1c;
};
typedef char CColLine_size_check[sizeof(CColLine) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
