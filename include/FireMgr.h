#pragma once
// CFireMgr: shared class of the units' copies CFireMgr_75c, CFireMgr_768, CFireMgr_76d (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CFireMgr {
public:
    void StartFire(char* e, char* creator, float size, int a, int time, int b); // 0x549da0  (from unit_768cb0.cpp)
};
