#pragma once
#include "BaseModelInfo.h"
class CWeaponModelInfo : public CClumpModelInfo { // vtable 0x8a591c
public:
    CWeaponModelInfo();               // 0x4cf7c0
    virtual ~CWeaponModelInfo();      // 0x4cf7f0 (scalar deleting dtor 0x4d0460)
    char GetModelType();              // 0x4cf7e0
    void Init();                      // 0x4d3c80 (src/Models/unit_4d3c7e.cpp)
    void SetClump(RpClump* clump);         // 0x4d3ca0 (src/Models/unit_4d3c7e.cpp)
    int m_weaponInfo; // +0x24 (gta-reversed name)
};
typedef char CWeaponModelInfo_size_check[sizeof(CWeaponModelInfo) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
