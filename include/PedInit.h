#pragma once
// CPedInit: shared class of the units' copies CPedInit_46e2, CPedInit_630, CPedInit_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPedInit {
public:
    void* Func_5f9b50(int type, int model);   // 0x5f9b50 CCivilianPed ctor  (from unit_62d160.cpp)
    void* Func_5f9c50(int model);             // 0x5f9c50 CCopPed ctor  (from unit_62d160.cpp)
    void* Func_5fa300(int type, int model);   // 0x5fa300 (emergency ped ctor)  (from unit_62d160.cpp)
};
