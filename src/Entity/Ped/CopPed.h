#pragma once
#include "Ped.h"

class CCopPed : public CPed { // vtable 0x8b6d04
public:
    CCopPed(int copType); // 0x5f9c50
    virtual ~CCopPed();
    virtual void ProcessControl();
    void ClearCriminalsToKill();                       // 0x5fa030 (gta-reversed, by behaviour)
    void SetPartner(CCopPed* partner);       // 0x5f9e50 (gta-reversed, by behaviour)
    int AddCriminalToKill(CPed* ped);               // 0x5f9e80 (gta-reversed, by behaviour)
    void RemoveCriminalToKill(CPed* unused, int slot); // 0x5fa000 (gta-reversed, by behaviour)
};
