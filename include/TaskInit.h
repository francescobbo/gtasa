#pragma once
struct CVector;
class CPed;
class CEntity;
// CTaskInit: shared class of the units' copies CTaskInit_43d, CTaskInit_46e2, CTaskInit_61d, CTaskInit_630, CTaskInit_632, CTaskInit_653, CTaskInit_665, CTaskInit_669, CTaskInit_689, CTaskInit_68b, CTaskInit_6b26 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTaskInit {
public:
    void* Func_651550(int time, bool a, bool b, float r);                                                     // 0x651550  (from unit_46ad39.cpp)
    void* Func_465600(int moveState, unsigned char dir);                                                      // 0x465600 CTaskComplexWanderCop (0x50)  (from unit_62d160.cpp)
    void* Func_493f00(int moveState, unsigned char dir, bool b);                                              // 0x493f00 (0x38)  (from unit_62d160.cpp)
    void* Func_6542a0(CEntity* towel, unsigned char b);                                                       // 0x6542a0 CTaskComplexSunbathe (0x38)  (from unit_62d160.cpp)
    void* Func_6afbb0(CPed* partner, char a, char b, char c, float r);                                        // 0x6afbb0 (0x20)  (from unit_62d160.cpp)
    void* Func_6bf5a0(CEntity* e, CVector* offset, char bone, char flags, int animId, int animGroup, bool b); // 0x6bf5a0 CTaskSimpleHoldEntity (0x3c)  (from unit_62d160.cpp)
    void* Func_46fe80(void* veh, int a);                                                                      // 0x46fe80 CTaskSimpleCarDriveTimed (0x70)  (from unit_664260.cpp)
    void* Func_651c20(int a, int b, float c, float d);                                                        // 0x651c20 CTaskSimpleDie (0x28)  (from unit_664260.cpp)
    void* Func_66b500(void* veh, int door, void* a);                                                          // 0x66b500 CTaskSimpleCarCloseDoorFromOutside (0x1c)  (from unit_664260.cpp)
    void* Func_66ba00(void* veh, int a);                                                                      // 0x66ba00 CTaskSimpleCarWaitToSlowDown (0x14)  (from unit_664260.cpp)
    void* Func_66bc00(void* veh, int door, int a);                                                            // 0x66bc00 CTaskSimpleCarWaitForDoorNotToBeInUse (0x14)  (from unit_664260.cpp)
    void* Func_66c290(void* veh, int door, void* a);                                                          // 0x66c290 CTaskSimpleCarGetOut (0x20)  (from unit_664260.cpp)
    void* Func_66c800(void* veh, int door);                                                                   // 0x66c800 CTaskSimpleCarForcePedOut (0x10)  (from unit_664260.cpp)
    void* Func_66d570(void* veh, int door, int a);                                                            // 0x66d570 CTaskComplexCarSlowBeDraggedOut (0x1c)  (from unit_664260.cpp)
    void* Func_63bcc0(CEntity* target, int mode, int time);                                                   // 0x63bcc0 (0x28)  (from TaskSimplePlayerOnFoot.cpp)
    void* Func_63d9a0(CEntity* target, CVector v, char a, short b, char c);                                   // 0x63d9a0 (0x3c)  (from TaskSimplePlayerOnFoot.cpp)
    void* Func_63f260(int a, CVector v);                                                                      // 0x63f260 (0x24)  (from TaskSimplePlayerOnFoot.cpp)
    void* Func_6425b0(char a, CEntity* target, int group);                                                    // 0x6425b0 (0x20)  (from TaskSimplePlayerOnFoot.cpp)
    void* Func_6573f0();                                                                                      // 0x6573f0 CTaskComplexUseGoggles (0xc)  (from TaskSimplePlayerOnFoot.cpp)
    void Func_66b580();                                                                                       // 0x66b580 its dtor  (from unit_664260.cpp)
    bool Func_670970(void* ped, int prio, void* ev);                                                          // 0x670970 its Vfunc6  (from unit_664260.cpp)
    void* Func_65fb50(void* veh, int a1, int a2);                                                             // 0x65fb50 CTaskSimpleCarDrive (0x60)  (from unit_61bb76.cpp)
};
