#pragma once
// 0x5f3b70 tests the char at +0x10 of an unidentified object against 120 (no caller).
// Name inferred from that test only.
class CPipeObjectKind {
public:
    char pad_0[0x10];
    char field_10; // +0x10
};
