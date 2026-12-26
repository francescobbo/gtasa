#pragma once

// name inferred: count at +0 and room for 8 ints at +4; 0x4508f0 appends one when not full (no caller)
class CIntList8 {
public:
    bool Func_4508f0(CIntList8* p0);
    int field_0;    // +0x0
    int field_4[1]; // +0x4
};
