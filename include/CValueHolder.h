#pragma once
// CValueHolder: moved from src/Core/ValueHolder.cpp (the only unit that uses it; no caller in the exe).
// name inferred: 0x6a34f0 sets +0x18 and +0x1c to one value (current/target), 0x6a3530 a byte at +0x25.
class CValueHolder {
public:
    void Func_6a3530(char a0);
    void Func_6a34f0(int a0);
    char pad_0[0x18];
    int field_18; // +0x18
    int field_1c; // +0x1c
    char pad_20[0x5];
    char field_25; // +0x25
};
