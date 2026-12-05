#pragma once
#include "BaseModelInfo.h"
class CWeaponModelInfo : public CClumpModelInfo { // vtable 0x8a591c
public:
    char GetModelType();
    int m_weaponInfo; // +0x24 (gta-reversed name)
};
typedef char CWeaponModelInfo_size_check[sizeof(CWeaponModelInfo) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
