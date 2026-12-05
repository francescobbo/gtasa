#pragma once
#include "Ped.h"

class CCopPed : public CPed { // vtable 0x8b6d04
public:
    CCopPed(int copType);
    virtual ~CCopPed();
    virtual void ProcessControl();
    void Func_5fa030();                       // 0x5fa030
    void Func_5f9e50(CCopPed* partner);       // 0x5f9e50
    int Func_5f9e80(CPed* ped);               // 0x5f9e80
    void Func_5fa000(CPed* unused, int slot); // 0x5fa000
};
