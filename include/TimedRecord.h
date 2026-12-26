#pragma once
// CTimedRecord: name inferred (dead object, see src/Core/TimedRecord.cpp): 0x682ea0 stamps the game time (gTimeMs) and a
// value, 0x682ec0 sets an int at +0x30. Was CTimedRecord_682ea0 (named after its address).
class CTimedRecord {
public:
    void Func_682ec0(int a0);
    void Func_682ea0(int a0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    char field_8; // +0x8
    char pad_9[0x27];
    int field_30; // +0x30
};
