#pragma once
// CPedIntel: shared class of the units' copies CPedIntel_426, CPedIntel_43d, CPedIntel_497, CPedIntel_49a, CPedIntel_523, CPedIntel_530, CPedIntel_534, CPedIntel_581, CPedIntel_59a, CPedIntel_5fa, CPedIntel_5ff, CPedIntel_600, CPedIntel_6029, CPedIntel_604, CPedIntel_605, CPedIntel_6af, CPedIntel_6b1, CPedIntel_707, CPedIntel_770, CPedIntel_c7, CPedIntel_f, CPedIntel_lb8 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPedIntel {
public:
    void* GetEventOfType(int type);                 // 0x43cc60
    void* GetTaskJetPack();                         // 0x61d4b0  (from TheScripts.cpp)
    void Func_422240(int a);                        // 0x422240  (from CarCtrl.cpp)
    int Func_61d280(int type);                      // 0x61d280  (from unit_43c620.cpp)
    int Func_61d2d0();                              // 0x61d2d0  (from unit_43c620.cpp)
    void SetDecisionMaker(int dm);                  // 0x61ce70  (from unit_4943b1.cpp)
    void Func_61d810(bool primary, bool secondary); // 0x61d810  (from unit_4986a0.cpp)
    void Func_61dcd0();                             // 0x61dcd0  (from World.cpp)
    char* Func_61d520();                            // 0x61d520  (from Ped.cpp)
    char* Func_61d390(int a0);                      // 0x61d390  (from Ped.cpp)
    void Process();                                 // 0x623990  (from Ped.cpp)
    void Func_624900();                             // 0x624900  (from Ped.cpp)
    void* Func_61d310();                            // 0x61d310  (from unit_768cb0.cpp)
    void Func_61da30(bool setDefault);              // 0x61da30  (from TheScripts.cpp)
    void* GetTaskSwim();                            // 0x61d410  (from TheScripts.cpp)
    void SetHearingRange(float r);                  // 0x61cf00  (from Ped.cpp)
    void SetSeeingRange(float r);                   // 0x61cf10  (from Ped.cpp)
};
