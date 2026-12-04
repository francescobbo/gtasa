#pragma once
#include "Vector.h"
// CFireMgr: shared class of the units' copies CFireMgr_75c, CFireMgr_768, CFireMgr_76d (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CFireMgr {
public:
    void StartFire(char* e, char* creator, float size, int a, int time, int b);            // 0x549da0  (from unit_768cb0.cpp)
    void* Func_549640(CVector* pos, float radius);                                         // 0x549640 a fire within radius of pos (0: none)
    void StartFireAt(CVector pos, float size, int a, int creator, int time, int b, int c); // 0x549c30 a fire at a position
};
