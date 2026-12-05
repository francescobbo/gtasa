#pragma once
// CTrainNode: the 10-byte train track node; copies of the 0x70556b accessors live at 0x6f3ec0 / 0x6f3f20
// (src/unit_6f3e47.cpp). NOTE: rewritten by the agent of include/TrainNode_705.h (w4_00), who overwrote this
// name by mistake; the owner of unit_6f3e47.cpp should check it. The class of the units 0x70556b / 0x41b0e0 is CTrainNode_705.
struct CTrainNode {
    float GetZ();       // 0x6f3ec0
    void SetZ(float v); // 0x6f3f20
    short field_0;      // +0x0
    short field_2;      // +0x2
    short field_4;      // +0x4
    unsigned short field_6; // +0x6
};
