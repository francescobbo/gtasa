#pragma once
// What is left of the unidentified setters' object (never called or referenced in the exe, so no real name):
// 0x5ec2f0 (int at +0), 0x5da460 (int at +0x24), and the wrapper 0x5dab00 (calls 0x5d7270, returns this).
// The model-info setters moved to CBaseModelInfo (flag word +0x12), CVehicleModelInfo (+0x3c, +0x40.., +0x4a..),
// CPedModelInfo (0x5cdcb0..0x5cdd70) and CTimeInfo (0x5cdb30, 0x5cdb50).
class CAnimGroupSlotWrapper {
public:
    void Func_5ec2f0(int a0);
    void Func_5da460(int a0);
    void Func_5d7270(int); // 0x5d7270 (really CVehicleAnimGroup::CopyAnimGroup, unit_5d7270.cpp; declared here by address only so that MSVC cannot see the callee in 0x5dab00)
    CAnimGroupSlotWrapper* Func_5dab00(int a0); // 0x5dab00 an operator= of CVehicleAnimGroup by behaviour
    int field_0; // +0x0
    char pad_4[0x20];
    int field_24; // +0x24
};
