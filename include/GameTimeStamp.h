#pragma once
// name inferred: six ints compared for equality by 0x636bd0 in the save-file unit (a date/time record); no caller
// Used by src/save/unit_636ad0.cpp only (moved here from that unit: the class is real, the name is not from the binary).
class CGameTimeStamp {
public:
    bool Func_636bd0(CGameTimeStamp* p0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};
