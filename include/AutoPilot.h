#pragma once
// CAutoPilot: shared class of the units' copies CAutoPilot_41c7, CAutoPilot_42f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAutoPilot {
public:
    void AdvanceRoute(); // 0x41c7a0  (from unit_41b0e0.cpp)
    void ModifySpeed(float s); // 0x41c7d0  (from unit_41b0e0.cpp)
    // Layout: gta-reversed CAutoPilot (size 0x98 = vehicle +0x390..+0x428), offsets read by the two methods above.
    char pad_0[0xc];
    int field_c;                    // +0xc  link start time
    int field_10;                   // +0x10 link duration
    unsigned short field_14;        // +0x14 current path link
    unsigned short field_16;        // +0x16 next path link
    char pad_18[0xd];
    signed char field_25;           // +0x25
    signed char field_26;           // +0x26
    signed char field_27;           // +0x27 current lane
    signed char field_28;           // +0x28 next lane
    char pad_29[0xf];
    float field_38;                 // +0x38 cruise speed
    char pad_3c[0x2c];
    unsigned field_68[8];           // +0x68 route nodes
    short field_88;                 // +0x88 route node count
    char pad_8a[0xe];
};
typedef char CAutoPilot_size_check[sizeof(CAutoPilot) == 0x98 || sizeof(void*) != 4 ? 1 : -1];
