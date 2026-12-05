#pragma once
struct CVector;
class CPed;
class CEntity;
// CTaskInit: shared class of the units' copies CTaskInit_43d, CTaskInit_46e2, CTaskInit_61d, CTaskInit_630, CTaskInit_632, CTaskInit_653, CTaskInit_665, CTaskInit_669, CTaskInit_689, CTaskInit_68b, CTaskInit_6b26 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTaskInit {
public:
    void* Func_465600(int moveState, unsigned char dir);                                                      // 0x465600 CTaskComplexWanderCop (0x50)  (from unit_62d160.cpp)
    void* Func_46fe80(void* veh, int a);                                                                      // 0x46fe80 CTaskSimpleCarDriveTimed (0x70)  (from unit_664260.cpp)
    void* Func_66b500(void* veh, int door, void* a);                                                          // 0x66b500 CTaskSimpleCarCloseDoorFromOutside (0x1c)  (from unit_664260.cpp)
    void* Func_66ba00(void* veh, int a);                                                                      // 0x66ba00 CTaskSimpleCarWaitToSlowDown (0x14)  (from unit_664260.cpp)
    void* Func_66bc00(void* veh, int door, int a);                                                            // 0x66bc00 CTaskSimpleCarWaitForDoorNotToBeInUse (0x14)  (from unit_664260.cpp)
    void* Func_6573f0();                                                                                      // 0x6573f0 CTaskComplexUseGoggles (0xc)  (from TaskSimplePlayerOnFoot.cpp)
    void Func_66b580();                                                                                       // 0x66b580 its dtor  (from unit_664260.cpp)
};
