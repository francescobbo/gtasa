#pragma once
#include <stddef.h>
// CBuilding, CAnimatedBuilding (split out of Placeable.h). Conventions: see Placeable.h.
#include "Entity.h"

class CBuilding : public CEntity { // vtable 0x8a176c
public:
    CBuilding();                            // 0x403e00
    static void* operator new(size_t size); // 0x4040a0 a slot of the building pool (0xc018b0)
    static void operator delete(void* p);   // 0x4040b0 back to the building pool
};
class CAnimatedBuilding : public CBuilding { // vtable 0x8ae574
public:
    CAnimatedBuilding();             // 0x5479b0
    virtual void ProcessControl();   // 0x5479f0 (name from behaviour)
    virtual void ProcessCollision(); // 0x547a00 (name from behaviour)
    virtual void PreRender();        // 0x403f20 (name from behaviour)
};

// declared for the units that call them (tools/declhome.py --move)
bool IsBuildingPointerValid(CBuilding* p);      // 0x4040f0
