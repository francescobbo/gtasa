#pragma once
// An entity's particle system (0x10 bytes), kept in the effects front end's list (CFx_b125e0::m_entityFx at 0xb12624).
// Name from gta-reversed (FxEntitySystem, "original name unknown"). The inline ctor/dtor call the base's out of line,
// which gives the original's register use.
#include "Fx.h"

struct FxEntitySystem : CFxListItem {
    FxEntitySystem() {}                                  // out-of-line copy 0x4a5020
    ~FxEntitySystem() {}
    FxEntitySystem* DeleteSelf(char flags);              // 0x4a7a40 ~FxEntitySystem, then operator delete when bit 0 is set (the scalar deleting form)
    CFxSystem* m_System;                                 // +0x8
    void* m_Entity;                                      // +0xc (CEntity* in gta-reversed)
};
typedef char FxEntitySystem_size_check[sizeof(FxEntitySystem) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
