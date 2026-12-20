#pragma once

// Owner unknown: an int setter at 0x679510 (stores its argument at +0x20), between the hit-wall and
// hit-head tasks; no caller in the exe. Name inferred from its position; only the proved field is declared.
class CTaskSimpleHitData {
public:
    void DeadCode_679510(int a0); // 0x679510
    char pad_0[0x20];
    int field_20; // +0x20
};
