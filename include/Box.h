#pragma once
#include "Vector.h"
// CBox: shared class of the units' copies CBox_40ffa0, CBox_4100c0, CBox_4a2, CBox_4ba, CBox_5d2b, CBox_5f8 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CBox {
public:
    CBox(); // 0x41a870 an empty box: min (1, 1, 1) above max (-1, -1, -1)

    CVector min; // +0x0 (layout of CBox_40ffa0)
    CVector max; // +0xc
};
typedef char CBox_size_check[sizeof(CBox) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
