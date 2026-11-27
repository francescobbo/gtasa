#pragma once
class CEvent;
// CPedGroupIntel: shared class of the units' copies CPedGroupIntel_4b3, CPedGroupIntel_616, CPedGroupIntel_622, CPedGroupIntel_629e, CPedGroupIntel_62a (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPedGroupIntel {
public:
    int AddEvent(CEvent* e); // 0x612ef0  (from unit_4b3370.cpp)
};
