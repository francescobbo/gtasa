#pragma once
class CTask;
// CIntelView: shared class of the units' copies CIntelView_62a5, CIntelView_62c, CIntelView_651, CIntelView_687, CIntelView_6b26 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CIntelView {
public:
    char* Func_61d310();       // 0x61d310  (from unit_627771.cpp)
    CTask* GetTaskJetPack();   // 0x61d4b0  (from unit_627771.cpp)
    void* GetTaskSwim();       // 0x61d410  (from unit_627771.cpp)
    void* Func_61d440(char a); // 0x61d440  (from unit_6513d0.cpp)
    int Func_61e170();         // 0x61e170  (from TaskComplexGangFollower.cpp)
};
