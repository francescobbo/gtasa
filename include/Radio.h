#pragma once
// CRadio: shared class of the units' copies CRadio_5140, CRadio_5141 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CRadio {
public:
    void Func_4f6df0(int a); // 0x4f6df0  (from unit_512cae.cpp)
    bool Func_4f3830();             // 0x4f3830  (from unit_512cae.cpp)
    char Func_4f38d0();             // 0x4f38d0: current radio station  (from unit_512cae.cpp)
    void Func_4f4ec0(int a, int b); // 0x4f4ec0  (from unit_512cae.cpp)
    void Func_4f72e0(int t);        // 0x4f72e0  (from unit_512cae.cpp)
    void Func_4f3810(int a);        // 0x4f3810
    void Func_4f3860(int a, int b); // 0x4f3860
    bool Func_4f4ea0();             // 0x4f4ea0 a retune request is pending
};
