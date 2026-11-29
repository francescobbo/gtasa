#pragma once
// CFire: shared class of the units' copies CFire_71c, CFire_738 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CFire {
public:
    void Func_549220(); // 0x549220  (from unit_70ad60.cpp)
    char pad_0[0x14];
    class CEntity* field_14; // +0x14 its creator (0x65c3c0 reports the damage to it)
};
