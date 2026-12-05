#pragma once
struct CVector;
class CPed;
// CIkMgr: shared class of the units' copies CIkMgr_61e, CIkMgr_669, CIkMgr_687, CIkMgr_691, CIkMgr_697, CIkMgr_6b0, CIkMgr_6b26 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CIkMgr {
public:
    bool Func_635f30(CPed* ped);                                                                                               // 0x635f30  (from unit_667c00.cpp)
    void Func_636020(CPed* ped, int t);                                                                                        // 0x636020  (from unit_667c00.cpp)
    bool Func_636060(int chain, CPed* ped);                                                                                    // 0x636060  (from unit_640540.cpp)
    void Func_636750(int a1, CPed* ped, int a3, int a4, int a5, CVector* pos, bool a7, float a8, int a9, int a10, char force); // 0x636750  (from TaskComplexGangFollower.cpp)
    int Func_635f70(CPed* ped);                                                                                                // 0x635f70  (from unit_691060.cpp)
    bool Func_635e00();                                                                                                        // 0x635e00  (from unit_5d7270.cpp)
    void Func_635ed0(void* chain);                                                                                             // 0x635ed0 releases an IK chain  (from unit_656b20.cpp)
    void* Func_6364f0(int a1, int a2, int a3, int a4, CVector v1, int a6, int a7, int a8, CVector v2, float f, int a10); // 0x6364f0 a chain from the free list (from unit_655e00.cpp; CVectors by value, the asm pushes them)
};
