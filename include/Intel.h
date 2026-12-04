#pragma once
class CTask;
// CIntel: shared class of the units' copies CIntel_41e, CIntel_4442, CIntel_4b3, CIntel_4c, CIntel_4c6, CIntel_4f1, CIntel_519, CIntel_5197, CIntel_536, CIntel_5512, CIntel_600b, CIntel_61e1a0, CIntel_623, CIntel_626, CIntel_629e, CIntel_631, CIntel_633, CIntel_68a (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CIntel {
public:
    int GetTaskSwim();            // 0x61d410  (from unit_41b0e0.cpp)
    void* Func_61d310();          // 0x61d310  (from unit_5483f0.cpp)
    void Func_61ce70(int dm);     // 0x61ce70  (from Ped.cpp)
    void Func_623990();           // 0x623990  (from unit_623985.cpp)
    void Func_624900();           // 0x624900  (from unit_623985.cpp)
    CTask* GetTaskJetPack();      // 0x61d4b0  (from PlayerPed.cpp)
    void Func_61e1a0();           // 0x61e1a0  (from unit_627771.cpp)
    CTask* Func_61d390(char a);   // 0x61d390  (from unit_62d160.cpp)
    CTask* Func_61d280(int type); // 0x61d280  (from unit_688710.cpp)
    float Func_4b35f0();          // 0x4b35f0  (from EventHandler.cpp)
    void* Func_61d440(char a);    // 0x61d440  (from EventHandler.cpp)
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xd0];
    signed char field_d0; // +0xd0
};
