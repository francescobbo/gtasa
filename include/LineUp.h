#pragma once
#include <stdint.h>
#include "Vector.h"
class CVehicle;
class CPed;
class CAnimBlendAssociation;
// CLineUp: shared class of the units' copies CLineUp_66a, CLineUp_66b2, CLineUp_66b7, CLineUp_6749 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CLineUp {
public:
    void Func_677940(CPed* ped, CVehicle* veh, void* assoc); // 0x677940  (from TaskSimpleCarAlign.cpp)
    // compat for a unit that still passes (void*, int, int) (TaskSimpleCarOpenDoorFromOutside.cpp, not ours to edit): inline, no address of its own
    void Func_677940(void* ped, int veh, int assoc) { Func_677940((CPed*)ped, (CVehicle*)(intptr_t)veh, (void*)(intptr_t)assoc); }
    // Same object as CDriveTarget (DriveTarget.h: ctor 0x676300, same 0x1c layout, ctor arguments mode / door);
    // merging the two names is a tree-wide rename of the task headers (left).
    CVector Func_676350(CVehicle* veh, float scale, CAnimBlendAssociation* assoc); // 0x676350
    CVector Func_677100(CVehicle* veh, float scale, CAnimBlendAssociation* assoc); // 0x677100
    float x, y, z;  // +0x0 offset faded out over +0x10 (CDriveTarget::pos)
    float baseZ;    // +0xc (CDriveTarget::radius)
    unsigned until; // +0x10 time (ms) the offset fades to
    int mode;       // +0x14 0, 1 or 2 (2: from the ped's position)
    int door;       // +0x18
};
typedef char CLineUp_size_check[sizeof(CLineUp) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
