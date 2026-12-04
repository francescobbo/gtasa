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
    char pad_c[0x14];
    float field_20;    // +0x20 (0x673d40: the open-door anim time where the door starts to move)
    char pad_24[0xc];  // +0x24 (0x66a530 indexes field_20 as float[4])
    float field_30[4]; // +0x30 (0x66a530)
    char pad_40[0x54];
};
typedef char CVehicleAnimGroup_size_check[sizeof(CVehicleAnimGroup) == 0x94 || sizeof(void*) != 4 ? 1 : -1]; // imul 0x94 at 0xcb9468
extern CVehicleAnimGroup gVehicleAnimGroups[];                                                               // 0xcb9468 (index: handling +0xde)
