#pragma once
#include <stddef.h>
// CDummy, CDummyObject (split out of Placeable.h). Conventions: see Placeable.h.
#include "Entity.h"

class CDummy : public CEntity { // vtable 0x8ae44c
public:
    CDummy();                               // 0x541e50
    virtual ~CDummy();                      // 0x541e70 (slot 0: 0x542070)
    static void* operator new(size_t size); // 0x541fe0 a slot of the dummy pool (0xc018b8)
    static void operator delete(void* p);   // 0x541ff0 back to the dummy pool
};
class CDummyObject : public CDummy { // vtable 0x8b1cf4
public:
    CDummyObject();                    // 0x5b58f0
    class CObject* Func_5b59b0();      // 0x5b59b0 the real object for this dummy (0 when none), takes over the lod
    void Func_5b5a60(CEntity* object); // 0x5b5a60 takes the streamed-out object's render and LOD state
    ~CDummyObject() {}                 // declared: ??_GCDummyObject (0x5b5a30) stores the vtable before ~CDummy
};
