#pragma once
#include "Vector.h"
// CPanel: shared class of the units' copies CPanel_6d8, CPanel_6df (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPanel {
public:
    void Func_6f6460();                                                                                                     // 0x6f6460: sets the short at +0 to -1
    void Func_6f6470(unsigned short param_2, unsigned short param_3, float param_4);                                      // 0x6f6470
    void Func_6f64d0(CAutomobile* a2, struct RwFrame* a3, CVector va, CVector vv, float a8, float a9); // 0x6f64d0
    short field_0;                                                                                                        // +0x0
    short field_2;                                                                                                        // +0x2 mode: which rows of the frame matrix take the angles below (0, 1, 2)
    float field_4;                                                                                                        // +0x4
    float field_8;                                                                                                        // +0x8 angles, integrated from +0x14..+0x1c
    float field_c;                                                                                                        // +0xc
    float field_10;                                                                                                       // +0x10
    float field_14; // +0x14 read by 0x6f64d0 (field_8 += gTimeStep * field_14), zeroed by 0x6f6470; stride 0x20 = panel array at vehicle+0x6ac
    float field_18; // +0x18 read by 0x6f64d0 (same shape as field_14), zeroed by 0x6f6470
    float field_1c; // +0x1c read by 0x6f64d0 (same shape as field_14), zeroed by 0x6f6470
};
typedef char CPanel_size_check[sizeof(CPanel) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
