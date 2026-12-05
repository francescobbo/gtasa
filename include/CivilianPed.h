#pragma once
#include "Ped.h"

class CCivilianPed : public CPed { // vtable 0x8b6c8c
public:
    CCivilianPed(int pedType, int model); // 0x5f9b50
    virtual ~CCivilianPed() {}
    virtual void ProcessControl();
};
