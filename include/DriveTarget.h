#pragma once
#include "Vector.h"
// CDriveTarget: shared class of the units' copies CDriveTarget_65e, CDriveTarget_65f, CDriveTarget_661d, CDriveTarget_676 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CDriveTarget {
public:
    CDriveTarget(struct CVector* pos, int time, int a, int b); // 0x676300 (0x1c: pos, radius unset, end time, a, b)
    ~CDriveTarget();                                           // 0x676340 (empty, out of line)
    CDriveTarget* Func_65db20(char a0);                        // 0x65db20 the scalar deleting form: calls 0x676340, deletes this when a0 bit 0 is set
    CVector pos;                                                            // +0x0
    float radius;                                                           // +0xc
    unsigned until;                                                         // +0x10 end time
    int field_14;                                                           // +0x14 ctor argument a
    int field_18;                                                           // +0x18 ctor argument b
};
typedef char CDriveTarget_size_check[sizeof(CDriveTarget) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
