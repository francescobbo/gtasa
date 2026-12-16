#pragma once
#include "Vector.h"
// CPanel: shared class of the units' copies CPanel_6d8, CPanel_6df (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPanel {
public:
    void Func_6f6460();                                                                                                     // 0x6f6460: sets the short at +0 to -1
    void InitialisePanel(unsigned short param_2, unsigned short param_3, float param_4);                                      // 0x6f6470
    void ProcessPanel(CAutomobile* a2, struct RwFrame* a3, CVector va, CVector vv, float a8, float a9); // 0x6f64d0
    short field_0;                                                                                                        // +0x0
    short field_2;                                                                                                        // +0x2 mode: which rows of the frame matrix take the angles below (0, 1, 2)
    float field_4;                                                                                                        // +0x4
    CVector rotation; // +0x8 applied to the frame axes in 0x6f64d0
    CVector angularVelocity; // +0x14 integrated into rotation each time step
};
typedef char CPanel_size_check[sizeof(CPanel) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
