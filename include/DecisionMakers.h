#pragma once
// CDecisionMakers: the decision maker table (gDecisionMakers, 0xc97e78). Layout from the per-unit copy
// CDecisionMakers_5dcab0 in Entity/Ped/PotentialCollisionScanner.cpp (its accesses only; the size is not checked): field_0 = count,
// makers[20] at +0x4 (0x99c each), eventMap[96] at +0xc034, defaults[5] at +0xc1b4 (defaults[1] at +0xcb50,
// defaults[4] at +0xe824).
// Members: what tools/mergetype.py folded in from the copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.

// 0x3c bytes: 6 responses
struct CDecision {
    CDecision(); // 0x6205d0
    void Reset();
    void FromArrays(const int* tasks, const float* probs, const int* flags, const float* unused); // 0x61c860
    void Set(const CDecision* src); // 0x61c9a0
    CDecision& operator=(const CDecision& src); // 0x5d7430 Set(&src), returns this
    void Func_61c8f0(int task, const float* p, const int* f); // 0x61c8f0 the response into the first unused slot
    void MakeDecision(int column, char inVehicle, int ex1, int ex2, int ex3, int preferred, short* type, short* out2); // 0x620600
    int types[6];                                                                                                           // +0x0
    unsigned char probs[6][4];                                                                                              // +0x18
    unsigned char flags[6][2];                                                                                              // +0x30
};

// 41 decisions (0x99c bytes)
struct CDecisionMaker {
    CDecisionMaker(); // 0x46a130
    ~CDecisionMaker(); // 0x4683c0
    void Reset(); // 0x4683d0
    void ClearDecision(int i);                                                             // 0x61ef00 decision i cleared
    bool Func_61ef70(int i);                                                             // 0x61ef70 decision i has a response
    void SetDecision(int event, const CDecision* source);                         // 0x61eee0
    void AddDecisionResponse(int event, int task, const float* probs, const int* flags); // 0x61ef40
    void MakeDecision(int param_2, int param_3, char param_4, int param_5, int param_6, int param_7, unsigned int param_8, unsigned short* param_9, unsigned short* param_10); // 0x6225d0 decisions[param_2].MakeDecision (this + param_2 * 0x3c)
    CDecision decisions[41];
    CDecisionMaker* Func_5dab40(const CDecisionMaker* src); // 0x5dab40 Set of every decision, returns this (an operator= by behaviour)
};

// A decision maker whose 41 decisions CDecisionMakers::CDecisionMakers builds inline (the original's constructor
// has no destructor call and no unwinding for them, so they are not CDecisionMaker members).
struct CDecisionMakerDefaults {
    CDecisionMakerDefaults() {
        for (int i = 0; i < 41; i++)
            decisions[i].Reset();
    }
    CDecision decisions[41];
    void Func_5d7450(const CDecisionMakerDefaults* src); // 0x5d7450 Set of every decision
};

class CPed;
class CDecisionMakers {
public:
    CDecisionMakers(); // 0x46a180 (the defaults are built inline)
    void LoadEventMap(int* map, const char* name);                                                                                   // 0x5d8ea0
    int Func_61ae00(int a0);                                                                                                         // 0x61ae00 eventMap[a0]
    void Func_61cb60();                                                                                                              // 0x61cb60
    bool HasResponse(class CPed* ped, int* events, int n); // 0x6207d0
    void Func_5dab80(const CDecisionMakerDefaults* src); // 0x5dab80 default0 = *src (Set of every decision)
    void Func_5dabb0(const CDecisionMakerDefaults* src); // 0x5dabb0 default1 = *src
    void Func_5dabe0(const CDecisionMakerDefaults* src); // 0x5dabe0 default2 = *src
    void Func_5dac10(const CDecisionMakerDefaults* src); // 0x5dac10 default3 = *src
    void Func_5dac40(const CDecisionMakerDefaults* src); // 0x5dac40 default4 = *src
    void Remove(int i);                                                                                                              // 0x6208d0
    int Add(const CDecision* src, unsigned char type, unsigned char group);                                                   // 0x6235b0  (from Entity/Ped/PotentialCollisionScanner.cpp)
    int Func_623650(int a0, int a1, int a2);                                                                                         // 0x623650  (from Scripts/StreamedScripts.cpp)
    short MakeGroupDecision(void* group, int type, int rel, bool inVehicle, int t0, int t1, int t2, int t3);                               // 0x6234f0  (from Events/CEvent.cpp)
    void MakeDecision(CPed* ped, int type, int rel, bool inVehicle, int t0, int t1, int t2, int t3, int a, short* out1, short* out2); // 0x6233e0  (from Events/CEvent.cpp)
    void ClearEventResponse(int index, int a);                                                                                              // 0x6209c0  (from Scripts/Brains.cpp)
    void Func_620a10(int index, int a, int b, float* chances, int* tasks);                                                           // 0x620a10  (from Scripts/Brains.cpp)
    int field_0;                                                                                                                     // +0x0: count
    CDecisionMaker makers[20];                                                                                                // +0x4
    int eventMap[96];                                                                                                                // +0xc034: event -> decision index (PedEvent.txt)
    // +0xc1b4: RANDOM.ped, m_norm.ped, m_plyr.ped, RANDOM.grp, MISSION.grp; five members, not an array: the original
    // expands the inline construction once per member (an array would be one loop)
    CDecisionMakerDefaults default0, default1, default2, default3, default4;
    CDecisionMakerDefaults& Default(int i) { return (&default0)[i]; }
};
extern CDecisionMakers* gDecisionMakers; // 0xc97e78
