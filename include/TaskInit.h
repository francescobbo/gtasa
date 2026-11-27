#pragma once
struct CVector;
class CPed;
class CEntity;
// CTaskInit: shared class of the units' copies CTaskInit_43d, CTaskInit_46e2, CTaskInit_61d, CTaskInit_630, CTaskInit_632, CTaskInit_653, CTaskInit_665, CTaskInit_669, CTaskInit_689, CTaskInit_68b, CTaskInit_6b26 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTaskInit {
public:
    void* Func_651550(int time, bool a, bool b, float r); // 0x651550  (from unit_46ad39.cpp)
    void* Func_465600(int moveState, unsigned char dir);            // 0x465600 CTaskComplexWanderCop (0x50)  (from unit_62d160.cpp)
    void* Func_493f00(int moveState, unsigned char dir, bool b);                         // 0x493f00 (0x38)  (from unit_62d160.cpp)
    void* Func_6542a0(CEntity* towel, unsigned char b);                                  // 0x6542a0 CTaskComplexSunbathe (0x38)  (from unit_62d160.cpp)
    void* Func_6afbb0(CPed* partner, char a, char b, char c, float r);                  // 0x6afbb0 (0x20)  (from unit_62d160.cpp)
    void* Func_6bf5a0(CEntity* e, CVector* offset, char bone, char flags, int animId, int animGroup, bool b); // 0x6bf5a0 CTaskSimpleHoldEntity (0x3c)  (from unit_62d160.cpp)
};
