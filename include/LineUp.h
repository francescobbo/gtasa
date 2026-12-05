#pragma once
#include <stdint.h>
class CReferenced;
class CPed;
// CLineUp: shared class of the units' copies CLineUp_66a, CLineUp_66b2, CLineUp_66b7, CLineUp_6749 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CLineUp {
public:
    void Func_677940(CPed* ped, CReferenced* veh, void* assoc); // 0x677940  (from TaskSimpleCarAlign.cpp)
    // compat for a unit that still passes (void*, int, int) (TaskSimpleCarOpenDoorFromOutside.cpp, not ours to edit): inline, no address of its own
    void Func_677940(void* ped, int veh, int assoc) { Func_677940((CPed*)ped, (CReferenced*)(intptr_t)veh, (void*)(intptr_t)assoc); }
    char pad_0[0x14];
    int field_14; // +0x14 the mode (0, 1, 2; CLineUp_6749 in CarEnterExit.cpp)
};
