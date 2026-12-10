#pragma once
// CValueHolder: moved from src/Core/ValueHolder.cpp (the only unit that uses it; no caller in the exe).
// name inferred: 0x6a34f0 sets +0x18 and +0x1c to one value (current/target), 0x6a3530 a byte at +0x25.
class CValueHolder {
public:
    void Func_6a3530(char a0);
    char Func_6a3540();
    char Func_6a3550();
    int Func_6a3560();
    char Func_6a3570();
    char Func_6a3580();
    void Func_6a35a0();
    int Func_6a35c0();
    void Func_6a34f0(int a0);
    void Func_6a3500(); // sets +0xe
    char Func_6a3510(); // tests +0xe, returns AL
    unsigned Func_6a3520(); // reads +0x38
    char pad_0[0xc];
    union {
        unsigned word_c; // +0xc dword cleared by 0x6a35a0
        struct {
            char field_c; // +0xc byte read by 0x6a3570
            char pad_d;
            char field_e; // +0xe flag
            char pad_f;
        };
    };
    float field_10; // +0x10
    char pad_14[4];
    int field_18; // +0x18
    int field_1c; // +0x1c
    char field_20[1]; // +0x20
    char field_21; // +0x21
    char field_22[1];
    char field_23; // +0x23
    char field_24[1];
    char field_25; // +0x25
    char pad_26[0x12];
    unsigned field_38; // +0x38
};
