#pragma once
// the effects object at 0xb125e0 (sparks and the like; placeholder name, its methods by address)
#include "Vector.h"
class CUnk_4a5630 {
public:
    void AddSparks_4a5630(CVector* pos, CVector* dir, float size, int n, CVector across, int a, float b, float c); // 0x4a5630
    void Func_4a7570(CVector* pos);                                                                                // 0x4a7570
    void AddBlood_4a50a0(CVector* pos, CVector* dir, int n, float light);                                          // 0x4a50a0
};
extern CUnk_4a5630 gFx; // 0xb125e0
