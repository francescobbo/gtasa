#pragma once
#include "Automobile.h"

class CTrailer : public CAutomobile { // vtable 0x8bd3ec
public:
    CTrailer(int model, int createdBy); // 0x7054c0
    void Func_6d06e0();                 // 0x6d06e0
    void Vfunc67();
    virtual void ProcessControl();                             // 0x703db0 (slot 11; was CTypedBulkView_703db0::Func_703db0)
    virtual void PreRender();                                  // 0x704c30 (slot 18; was CBranchBulkView_703db0::Func_704c30)
    virtual bool Vfunc66(int* flags);                          // 0x7046e0 (slot 66; was CBranchBulkView_703db0::Func_7046e0)
    bool Func_703f90(CVector* out, char flag, CEntity* other); // 0x703f90
    bool Func_704090();                                        // 0x704090
    void Func_704290();                                        // 0x704290
    void Func_704800();                                        // 0x704800
    bool Func_704fa0(CEntity* other, char flag);               // 0x704fa0
    int Func_705160(CEntity* other, int param3);               // 0x705160
    int Func_70a910(short a0);                                 // 0x70a910 (unit_70a21d.cpp)
    bool Func_70a950();                                        // 0x70a950 (unit_70a21d.cpp)
    // CAutomobile (0x988 bytes) covers +0x4c4, +0x594 and +0x898: those are reached through this + offset
    char pad_988[0x58];
    float field_9e0; // +0x9e0
    float field_9e4; // +0x9e4
    char pad_9e8[0x4];
    float field_9ec; // +0x9ec
    float field_9f0; // +0x9f0
};
