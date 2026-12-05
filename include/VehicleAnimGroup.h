#pragma once
// CVehicleAnimGroup: shared class of the units' copies CVehicleAnimGroup_6749, CVehicleAnimGroup_71e (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVehicleAnimGroup {
public:
    int Func_71e250(int animation);                 // 0x71e250 the anim's group
    float GetAnimTime_71e3d0(int animation);        // 0x71e3d0
    struct CVector GetEntryPoint_71e460(int index); // 0x71e460
    signed char group[2];                           // +0x0
    char pad_2[2];
    int groupMask;      // +0x4
    unsigned int flags; // +0x8 bit 3: read by 0x65d810; bits 0, 1, 6: door anims (0x673d40 ..)
    char pad_c[0x8];
    char field_14; // +0x14 (0x66a5e0 sets it)
    char field_15; // +0x15 (0x66a5f0 sets it)
    char pad_16[0xa];
    float field_20;    // +0x20 (0x673d40: the open-door anim time where the door starts to move)
    char pad_24[0xc];  // +0x24 (0x66a530 indexes field_20 as float[4])
    float field_30[4]; // +0x30 (0x66a530)
    char pad_40[0x54];
    void Func_66a5e0(char a0);                        // 0x66a5e0
    void Func_66a5f0(char a0);                        // 0x66a5f0
    float* Func_66a4b0(int a0, float* p1, float* p2); // 0x66a4b0 (*p1 = field_20[a0], *p2 = field_30[a0])
};
typedef char CVehicleAnimGroup_size_check[sizeof(CVehicleAnimGroup) == 0x94 || sizeof(void*) != 4 ? 1 : -1]; // imul 0x94 at 0xcb9468
extern CVehicleAnimGroup gVehicleAnimGroups[];                                                               // 0xcb9468 (index: handling +0xde)
