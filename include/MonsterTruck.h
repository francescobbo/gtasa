#pragma once
#include "Automobile.h"

class CMonsterTruck : public CAutomobile { // vtable 0x8bcf44
public:
    bool SetUpWheelColModel(int a0);
    bool BurstTyre(int a0, int a1);
    void Func_6d06e0(); // 0x6d06e0
    void Vfunc67();
    void Func_6d05d0(int a0);                   // 0x6d05d0
    void Func_6fc6f0();                         // 0x6fc6f0
    void Func_6fc8a0();                         // 0x6fc8a0
    virtual void ProcessControl();              // 0x6fcd50 (slot 11; was CTypedBulkView_6fc670::Func_6fcd50)
    void Func_6fca90();                         // 0x6fca90
    void Func_6fcf60(int a1);                   // 0x6fcf60
    void Vfunc70();                             // 0x6fd070 (vtable slot 70)
    int Func_6fd550(CEntity* other, int flags); // 0x6fd550 (vtable slot 22)
    CMonsterTruck(int model, int createdBy);    // 0x6fd7a0
    // own fields start at +0x988, the end of CAutomobile (the offsets below are absolute)
    float field_988; // +0x988
    float field_98c; // +0x98c
    float field_990; // +0x990
    float field_994; // +0x994
    float field_998; // +0x998
};
