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
    class CObject* GetRealObject();      // 0x5b59b0 the real object for this dummy (0 when none), takes over the lod
    CDummyObject* InitFromEntity(CEntity* param_2); // 0x5b5910 builds the dummy from a record (model +0x22, rw object +0x18, flags +0x2e/+0x2f), returns this
    void UpdateFromObject(CEntity* object); // 0x5b5a60 takes the streamed-out object's render and LOD state (gta-reversed, by behaviour)
    ~CDummyObject() {}                 // declared: ??_GCDummyObject (0x5b5a30) stores the vtable before ~CDummy
};

// declared for the units that call them (tools/declhome.py --move)
bool IsValidPoolDummy_542030(CEntity* entity);  // 0x542030
