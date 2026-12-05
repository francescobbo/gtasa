#pragma once
// CDecisionMakers: the decision maker table (gDecisionMakers, 0xc97e78). Layout from the per-unit copy
// CDecisionMakers_5dcab0 in unit_622500.cpp (its accesses only; the size is not checked): field_0 = count,
// makers[20] at +0x4 (0x99c each), eventMap[96] at +0xc034, defaults[5] at +0xc1b4 (defaults[1] at +0xcb50,
// defaults[4] at +0xe824).
// Members: what tools/mergetype.py folded in from the copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.

// 0x3c bytes: 6 responses
struct CDecision_5dcab0 {
    CDecision_5dcab0();
    void Reset();
    void FromArrays(const int* tasks, const float* probs, const int* flags, const float* unused);
    void Set(const CDecision_5dcab0* src);
    void Func_61c8f0(int task, const float* p, const int* f); // 0x61c8f0 the response into the first unused slot
    void Func_620600(int column, bool inVehicle, float ex1, float ex2, float ex3, int preferred, short* type, short* out2); // 0x620600
    int types[6];                                                                                                           // +0x0
    unsigned char probs[6][4];                                                                                              // +0x18
    unsigned char flags[6][2];                                                                                              // +0x30
};

// 41 decisions (0x99c bytes)
struct CDecisionMaker_46a130 {
    CDecisionMaker_46a130();
    ~CDecisionMaker_46a130();
    void Reset(); // 0x4683d0
    void Func_61ef00(int i);                                                             // 0x61ef00 decision i cleared
    bool Func_61ef70(int i);                                                             // 0x61ef70 decision i has a response
    void SetDecision(int event, const CDecision_5dcab0* source);                         // 0x61eee0
    void AddDecisionResponse(int event, int task, const float* probs, const int* flags); // 0x61ef40
    CDecision_5dcab0 decisions[41];
};

class CDecisionMakers {
public:
    CDecisionMakers(); // 0x46a180 (unit_468550.cpp defines it as CDecisionMakers_5dcab0 with the defaults built inline)
    void LoadEventMap(int* map, const char* name);                                                                                   // 0x5d8ea0
    int Func_61ae00(int a0);                                                                                                         // 0x61ae00 eventMap[a0]
    void Func_61cb60();                                                                                                              // 0x61cb60
    bool HasResponse(class CPed* ped, int* events, int n); // 0x6207d0
    void Remove(int i);                                                                                                              // 0x6208d0
    int Add(const CDecision_5dcab0* src, unsigned char type, unsigned char group);                                                   // 0x6235b0  (from unit_622500.cpp)
    int Func_623650(int a0, int a1, int a2);                                                                                         // 0x623650  (from unit_4756df.cpp)
    short Func_6234f0(void* group, int type, int rel, bool inVehicle, int t0, int t1, int t2, int t3);                               // 0x6234f0  (from unit_4b3370.cpp)
    void Func_6233e0(void* ped, int type, int rel, bool inVehicle, int t0, int t1, int t2, int t3, int a, short* out1, short* out2); // 0x6233e0  (from unit_4b3370.cpp)
    void Func_6209c0(int index, int a);                                                                                              // 0x6209c0  (from unit_4724f0.cpp)
    void Func_620a10(int index, int a, int b, float* chances, int* tasks);                                                           // 0x620a10  (from unit_4724f0.cpp)
    int field_0;                                                                                                                     // +0x0: count
    CDecisionMaker_46a130 makers[20];                                                                                                // +0x4
    int eventMap[96];                                                                                                                // +0xc034: event -> decision index (PedEvent.txt)
    CDecisionMaker_46a130 defaults[5];                                                                                               // +0xc1b4
};
extern CDecisionMakers* gDecisionMakers; // 0xc97e78
