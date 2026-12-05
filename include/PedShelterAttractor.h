#pragma once
#include "PedAttractor.h"
// CPedShelterAttractor (RTTI; build/classes.tsv), vtable 0x8b722c.
class CPedShelterAttractor : public CPedAttractor { // vtable 0x8b722c
public:
    CPedShelterAttractor(void* fx, CEntity* e, int a3); // 0x60a0e0
    ~CPedShelterAttractor() {}                          // declared: the ??_G stores the vtable before the base dtor
    int GetType();
    bool IsAtHeadOfQueue(int a0);               // 0x605bc0
    void ComputeAttractPos(int a0, int a1);     // 0x60ba00
    void ComputeAttractHeading(int a0, int a1); // 0x605bd0
    bool BroadcastDeparture(int a0);            // 0x60b350
};
