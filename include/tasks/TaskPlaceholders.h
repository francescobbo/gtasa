#pragma once
// Placeholder classes (owner unknown) whose members the task units call; names are addresses.
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.

// The object at +0xc of the car door/seat tasks: their Vfunc6 sets its +0x1c to -1000.0f.
class CUnk_66b050 {
public:
    char pad_0[0x1c];
    float field_1c; // +0x1c
};

// The object at +0x10 of CTaskSimplePickUpBike (a CReferenced): Vfunc6 reads its +0x614.
class CUnk_66b1b0 {
public:
    char pad_0[0x614];
    unsigned char field_614; // +0x614
};

class CUnk_4b155f { // placeholder: class unknown
public:
    void Kill();        // 0x4b1a10
    void Func_4b1f40(); // 0x4b1f40
    void Func_4b1910(); // 0x4b1910
};

class CUnk_4d8050 { // placeholder: class unknown
public:
    void Func_4d8df0(int, int); // 0x4d8df0
    void Func_4d8e10(int, int); // 0x4d8e10
    void Func_4d8c70(float t);  // 0x4d8c70 (SetCurrentTime elsewhere)
    void Func_4d8d90(float t);  // 0x4d8d90 flag 1, then 0x4d8c70
    // fields as the land anim queries read them (0x6a4720, 0x6a4760; an anim association?)
    char pad_0[0x14];
    struct CUnk_4d8050_14 {
        char pad_0[0x10];
        float field_10;
    }* field_14;             // +0x14 (0x6ac750: its +0x10 vs the current time)
    float field_18;          // +0x18 (0x6ac750 compares it with 1.0)
    float field_1c;          // +0x1c
    float field_20;          // +0x20 current time
    float field_24;          // +0x24 speed
    float field_28;          // +0x28 last time step
    short field_2c;          // +0x2c anim id
    unsigned short field_2e; // +0x2e flags
    int field_30;            // +0x30 callback kind (0x4d8e10 sets 1)
    int field_34;            // +0x34 callback function (0x4d8e10 stores its 1st argument)
    int field_38;            // +0x38 callback data (0x4d8e10 stores its 2nd argument)
};
CUnk_4d8050* Func_4de870(void* clump, int group, int id, float delta); // 0x4de870 blend in an anim
CUnk_4d8050* Func_4e07c0(void* clump, int id);                         // 0x4e07c0 the clump's anim by id

class CUnk_6749a5 { // placeholder: class unknown
public:
    void Func_677940(void*, int, int); // 0x677940
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
};
