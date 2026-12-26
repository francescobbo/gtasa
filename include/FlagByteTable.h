#pragma once
// name inferred: 0x20-byte element, only its first byte is written (by 0x4682d0)
class CFlagByteEntry { // size 0x20
public:
    char field_0; // +0x0
    char pad_1[0x1f];
};

// name inferred: array of CFlagByteEntry at +4; Func_4682d0 sets the byte of entry a0
class CFlagByteTable {
public:
    void Func_4682d0(int a0, char a1); // 0x4682d0
    char pad_0[0x4];
    CFlagByteEntry field_4[1]; // +0x4
};
