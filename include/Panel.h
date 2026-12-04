#pragma once
// CPanel: shared class of the units' copies CPanel_6d8, CPanel_6df (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPanel {
public:
    void Func_6f6470(unsigned short param_2, unsigned short param_3, float param_4);                                      // 0x6f6470
    void Func_6f64d0(void* a2, void* a3, float a4, float a5, float a6, float vx, float vy, float vz, float a8, float a9); // 0x6f64d0
    short field_0;                                                                                                        // +0x0
    short field_2;                                                                                                        // +0x2 mode: which rows of the frame matrix take the angles below (0, 1, 2)
    float field_4;                                                                                                        // +0x4
    float field_8;                                                                                                        // +0x8 angles, integrated from +0x14..+0x1c
    float field_c;                                                                                                        // +0xc
    float field_10;                                                                                                       // +0x10
    char pad_14[0xc];                                                                                                     // +0x14..+0x1c read by 0x6f64d0, zeroed by 0x6f6470; stride 0x20 = panel array at vehicle+0x6ac
};
typedef char CPanel_size_check[sizeof(CPanel) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
