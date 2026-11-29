#pragma once
// CDriveTarget: shared class of the units' copies CDriveTarget_65e, CDriveTarget_65f, CDriveTarget_661d, CDriveTarget_676 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CDriveTarget {
public:
    void Func_676340(); // 0x676340  (from unit_661d07.cpp)
    CDriveTarget* Func_676300(struct CVector* pos, int time, int a, int b); // 0x676300 ctor (0x1c: pos, radius unset, end time, a, b)
};
