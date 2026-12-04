#pragma once
// CVehCtor: shared class of the units' copies CVehCtor_4226, CVehCtor_44ad, CVehCtor_6f4 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVehCtor {
public:
    char* CtorDefault(int model, int createdBy, int a); // 0x6def80  (from CarCtrl.cpp)
    char* Ctor9(int model, int createdBy);              // 0x6ee0a0  (from CarCtrl.cpp)
    char* Ctor10(int model, int createdBy);             // 0x6ee540  (from CarCtrl.cpp)
    char* Ctor5(int model, int createdBy);              // 0x6f3a90  (from CarCtrl.cpp)
    char* Ctor3(int model, int createdBy);              // 0x6f8a10  (from CarCtrl.cpp)
    char* Ctor1(int model, int createdBy);              // 0x6fd7a0  (from CarCtrl.cpp)
    char* Ctor4(int model, int createdBy);              // 0x6fdb00  (from CarCtrl.cpp)
    char* Ctor2(int model, int createdBy);              // 0x7032e0  (from CarCtrl.cpp)
    char* Ctor11(int model, int createdBy);             // 0x7054c0  (from CarCtrl.cpp)
    char* Ctor6(int model, int createdBy);              // 0x706300  (from CarCtrl.cpp)
};
