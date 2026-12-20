#pragma once
// Moved from Tasks/TaskTypes/TaskSimpleIdle.cpp (name kept: no address in it). "name inferred": the two setters of the ints at
// +0x14 / +0x1c have no caller in the exe and no proved owner; the name is a placeholder, not evidence.
class CTaskIntFieldSetters {
public:
    void DeadCode_4941c0(int a0); // 0x4941c0 stores a0 at +0x14
    void DeadCode_4941d0(int a0); // 0x4941d0 stores a0 at +0x1c
    char pad_0[0x14];
    int field_14; // +0x14
    char pad_18[0x4];
    int field_1c; // +0x1c
};
