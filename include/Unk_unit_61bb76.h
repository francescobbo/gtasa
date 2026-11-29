#pragma once

class CPed;
class CEntity;
class CTask;
class CVector;
class CMatrix;

// Unit-specific views and helpers for src/unit_61bb76.cpp.
class CIntelView_61bb76 {
public:
    CTask* Func_61d350();
    void Func_61d5d0(int param_2);
    void Func_61d740();
    bool Func_61e200(CPed* ped, char flag);
    void Func_61e620(CEntity* ent);
    bool Func_61e690(CEntity* ent);
    bool Func_61e750();
};

class CRemarkMgrView_61bb76 {
public:
    void Func_61edc0();
    void Func_621ff0();
};

class CEventEscalatorView_61bb76 {
public:
    void* Func_61efb0();
};

class CTaskCtor_61bb76 {
public:
    CTask* Func_6c0290(int a0, int a1, int a2); // 0x6c0290
    void Func_63dcc0(CPed* ped);                // 0x63dcc0
};

class CPedHelper_61bb76 {
public:
    void Func_5faca0(int a0);                                 // 0x5faca0
    void Func_600510(CVector* out, int boneId, int a2);       // 0x600510
};

class CEventRaw_61bb76 {
public:
    void Func_4b3720(); // 0x4b3720
};
