#pragma once
#include "Ped.h"
// CEmergencyPed (RTTI, vtable 0x8b6de4): paramedics / firemen.
class CEmergencyPed : public CPed { // vtable 0x8b6de4
public:
    CEmergencyPed(int pedType, int model); // 0x5fa300
    virtual ~CEmergencyPed() {}            // 0x5fa390 (deleting dtor)
    virtual void ProcessControl();         // 0x5fa3c0 (name from behaviour)
};

typedef char CEmergencyPed_size_check[sizeof(CEmergencyPed) == 0x79c || sizeof(void*) != 4 ? 1 : -1];
