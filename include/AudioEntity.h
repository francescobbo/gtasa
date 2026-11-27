#pragma once
// CAudioEntity: shared class of the units' copies CAudioEntity_50e, CAudioEntity_75b, CAudioEntity_75d (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAudioEntity {
public:
    void Func_50e410();     // 0x50e410  (from unit_7587d0.cpp)
    void Init(void* owner); // 0x50e570  (from unit_7587d0.cpp)
    void Service();         // 0x50e5f0  (from unit_7587d0.cpp)
    void Func_510a00(); // 0x510a00  (from unit_7587d0.cpp)
    void Func_511fc0(int ev); // 0x511fc0  (from unit_7587d0.cpp)
};
