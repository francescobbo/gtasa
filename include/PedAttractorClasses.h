#pragma once
#include "PedAttractor.h"
// The ped attractor classes of units 0x609d40..0x60a5d0 (RTTI names; CPedShelterAttractor is in PedShelterAttractor.h).
class CEntity;
class CPedAtmAttractor : public CPedAttractor { // vtable 0x8b71b8
public:
    __declspec(noinline) CPedAtmAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x609d40
    ~CPedAtmAttractor() {}                                               // declared: the ??_G stores the vtable before the base dtor
    int GetType();
};

class CPedLookAtAttractor : public CPedAttractor { // vtable 0x8b7264
public:
    CPedLookAtAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x60a2b0
    ~CPedLookAtAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
};

class CPedParkAttractor : public CPedAttractor { // vtable 0x8b729c
public:
    CPedParkAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x60a470
    ~CPedParkAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
};

class CPedPizzaAttractor : public CPedAttractor { // vtable 0x8b720c
public:
    CPedPizzaAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x609ff0
    ~CPedPizzaAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
    virtual float GetHeadOfQueueWaitTime(); // 0x60a060 slot 6, Android CPedPizzaAttractor
};

class CPedScriptedAttractor : public CPedAttractor { // vtable 0x8b7280
public:
    CPedScriptedAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x60a390
    ~CPedScriptedAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
};

class CPedSeatAttractor : public CPedAttractor { // vtable 0x8b71d4
public:
    CPedSeatAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x609e30
    ~CPedSeatAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
};

class CPedStepAttractor : public CPedAttractor { // vtable 0x8b72b8
public:
    CPedStepAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x60a550
    ~CPedStepAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
};

class CPedStopAttractor : public CPedAttractor { // vtable 0x8b71f0
public:
    CPedStopAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x609f10
    ~CPedStopAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
};

class CPedTriggerScriptAttractor : public CPedAttractor { // vtable 0x8b7248
public:
    CPedTriggerScriptAttractor(C2dEffectAttractor* fx, CEntity* e, int a3); // 0x60a1d0
    ~CPedTriggerScriptAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
};
