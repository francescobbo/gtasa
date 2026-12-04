#pragma once
class CPed;
// CMembership: shared class of the units' copies CMembership_4b3, CMembership_4c6, CMembership_6c4 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMembership {
public:
    CPed* GetMember(int i); // 0x6120c0  (from unit_627771.cpp)
    int Func_6121a0();      // 0x6121a0  (from unit_627771.cpp)
    void* GetLeader();      // 0x6120b0  (from EventHandler.cpp)
};
