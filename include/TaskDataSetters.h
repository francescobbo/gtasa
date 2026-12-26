#pragma once
// name inferred: two setters (0x6becd0, 0x6bed00) with no caller in the exe
class CTaskDataSetters {
public:
    void DeadCode_6bed00(float a0);
    void DeadCode_6becd0(int a0, int a1, int a2);
    char pad_0[0x3c];
    float field_3c; // +0x3c
    int field_40;   // +0x40
    int field_44;   // +0x44
    int field_48;   // +0x48
};
typedef char CTaskDataSetters_size_check[sizeof(CTaskDataSetters) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
