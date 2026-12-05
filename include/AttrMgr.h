#pragma once
class CPed;
class CPedAttractor;
class CEntity;
// CAttrMgr: shared class of the units' copies CAttrMgr_61c, CAttrMgr_631, CAttrMgr_654, CAttrMgr_654a, CAttrMgr_65b (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAttrMgr {
public:
    bool Func_607cf0(char* fx);                                         // 0x607cf0  (called by 0x729710 on removing a script effect)
    bool HasSpace(char* fx, CEntity* e);                                // 0x607dd0  (from unit_61bb76.cpp)
    bool Func_607e90(char* fx, CEntity* e);                             // 0x607e90  (from unit_62d160.cpp)
    CPedAttractor* Func_608260(void* ped, char* fx, CEntity* e);        // 0x608260 the ped's attractor  (from TaskComplexUseEffect.cpp)
    void Func_60a630(void* ped, CPedAttractor* a);                      // 0x60a630 deregisters it  (from TaskComplexUseEffect.cpp)
    CPedAttractor* Func_60ba50(void* ped, char* fx, CEntity* e, int a); // 0x60ba50 registers the ped  (from TaskComplexUseEffect.cpp)
    void Func_608fa0(CPed* ped, void* attractor);                       // 0x608fa0  (from TaskComplexUseAttractor.cpp)
    CPed* Func_608160(char* fx, CEntity* e);                            // 0x608160 a ped at the effect's attractor  (from unit_656b20.cpp)
    bool Func_607fa0(char* ped);                                        // 0x607fa0
    void Func_60bb30(CPed* ped, void* attractor);                       // 0x60bb30
};
