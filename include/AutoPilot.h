#pragma once
// CAutoPilot: shared class of the units' copies CAutoPilot_41c7, CAutoPilot_42f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAutoPilot {
public:
    void AdvanceRoute(); // 0x41c7a0  (from unit_41b0e0.cpp)
    void ModifySpeed(float s); // 0x41c7d0  (from unit_41b0e0.cpp)
};
