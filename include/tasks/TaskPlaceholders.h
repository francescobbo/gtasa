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
    void Func_4b1a10(); // 0x4b1a10
};

class CUnk_4d8050 { // placeholder: class unknown
public:
    void Func_4d8df0(int, int); // 0x4d8df0
    void Func_4d8e10(int, int); // 0x4d8e10
};

class CUnk_6749a5 { // placeholder: class unknown
public:
    void Func_677940(void*, int, int); // 0x677940
};
