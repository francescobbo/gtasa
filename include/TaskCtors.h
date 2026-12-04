#pragma once
struct CVector;
// CTaskCtors: shared class of the units' copies CTaskCtors_4c6, CTaskCtors_4c8, CTaskCtors_4cd (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTaskCtors {
public:
    void Ctor_493c40(int a, int b);                                                   // 0x493c40 (0x1c bytes)  (from EventHandler.cpp)
    void Ctor_639a10();                                                               // 0x639a10 CTaskSimple ctor  (from EventHandler.cpp)
    void Ctor_654000(void* a);                                                        // 0x654000 (0x10 bytes)  (from EventHandler.cpp)
    void Ctor_6797b0(void* e, CVector* dir);                                          // 0x6797b0 CTaskComplexEvasiveStep  (from EventHandler.cpp)
    void Ctor_69bc90(int a, void* pts, int b, float c, float d, int e, int f, int g); // 0x69bc90 (0x3c bytes)  (from EventHandler.cpp)
    void Ctor_6a3e40(void* a, int b);                                                 // 0x6a3e40 (0x18 bytes)  (from EventHandler.cpp)
    void InAirAndLand_6a43f0(char a, char b);                                         // 0x6a43f0 CTaskComplexInAirAndLand ctor  (from EventHandler.cpp)
    void StuckInAir_6a7310();                                                         // 0x6a7310 CTaskComplexStuckInAir ctor  (from EventHandler.cpp)
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x18];
    short field_18; // +0x18
};
