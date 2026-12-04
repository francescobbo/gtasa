#pragma once
// The ped's intelligence (CPed +0x47c, 0x294 bytes, pool at 0xc018d8; ctor 0x6236b0). Kept under
// its placeholder name: no RTTI. Task manager at +0x4 (unit_6ac4b8.cpp), see unit_61bb76.cpp.
class CTask;
class CPed;

// the task manager at CPedIntelligence +0x4 (unit_6ac4b8.cpp)
class CUnk_6ac4b8_2 {
public:
    int Func_6ad8d0();                               // 0x6ad8d0 the first non-null primary task
    int GetTaskSecondary(int a0);                    // 0x6ad9d0 field_14[a0]
    CTask* Func_6adb90();                            // 0x6adb90 the innermost sub task of the first primary task
    void SetTask(CTask* t, int slot, int a);         // 0x6add10 primary slot
    CTask* FindTaskByTypeInSlot(int slot, int type); // 0x6ad990
    CTask* Func_6adbc0(int slot);                    // 0x6adbc0 the simplest task in a primary slot
    void SetTaskSecondary(CTask* t, int slot);       // 0x6adda0
    CTask* FindTaskByType(int type);                 // 0x6ad8f0 in the first primary chain, else the secondaries
};

// the +0x18c sub-object of CPedIntelligence (ctor 0x6217d0 called by 0x6236b0; gta-reversed has CEventScanner there)
class CUnk_6217d0 {
public:
    void Construct();                   // 0x6217d0
    void Func_6218b0(CPed* ped, int a); // 0x6218b0 a == 0: the timer at +0x4 restarted, the attractors of the 16 scanned objects looked at
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4];
    int field_4;   // +0x4
    int field_8;   // +0x8
    short field_c; // +0xc
    char pad_e[0x2];
    int field_10;   // +0x10
    int field_14;   // +0x14
    short field_18; // +0x18
    char pad_1a[0x6];
    int field_20;   // +0x20
    int field_24;   // +0x24
    short field_28; // +0x28
    char pad_2a[0x2];
    int field_2c; // +0x2c
    int field_30; // +0x30
    char pad_34[0x78];
    int field_ac;   // +0xac
    int field_b0;   // +0xb0
    short field_b4; // +0xb4
    char pad_b6[0x2];
    short field_b8; // +0xb8
    char pad_ba[0x2];
    int field_bc;   // +0xbc
    int field_c0;   // +0xc0
    short field_c4; // +0xc4
    char pad_c6[0x2];
    int field_c8;   // +0xc8
    int field_cc;   // +0xcc
    short field_d0; // +0xd0
};

// Name: RTTI-less; size 0x294 and ctor 0x6236b0 match gta-reversed's CPedIntelligence (pooled at 0xc018d8).
class CUnk_61bb76 { // = CPedIntelligence (typedef below; the class keeps its old name because ./match finds functions by mangled name)
public:
    void FlushImmediately();                // 0x61e1a0 tasks, events and scanners reset at once
    CTask* Func_468400(int type);           // 0x468400
    CTask* FindTaskByType_410760(int type); // 0x410760 the task manager's (+4) FindTaskByType
    void SetSecondaryTask0(CTask* task);    // 0x46f350
    void SetSecondaryTask4(CTask* task);    // 0x46f370
    int Func_61c120();
    int Func_61c160();
    int Func_61dcb0();
    void Func_61ced0(int a0);
    void Func_61cf00(float a0);
    void Func_61cf10(float a0);
    void Func_61dcc0(int a0);
    void Func_61c7d0(int a0);
    void Func_61cee0();
    void Func_61ce70(int a0);
    bool Func_61e490(int a0);
    CTask* GetTaskSwim();               // 0x61d410 the active simple task if it has type 0x518
    CTask* GetTaskJetPack();            // 0x61d4b0 the same with type 0x517, players only
    CTask* Func_61d4f0();               // 0x61d4f0 the same with type 0xf1
    bool Func_61d150(int type);         // 0x61d150 0x4c1bc0 on the event handler (+0x38)
    void Func_61bc40(int a0, CPed* p);  // 0x61bc40
    void Func_61c130(CPed* p);          // 0x61c130 scans repeat-sector list 1
    void Func_61c170(CPed* p);          // 0x61c170
    void Func_61d160(CTask* t, int a);  // 0x61d160 primary slot 0
    void Func_61d180(CTask* t, int a);  // 0x61d180 primary slot 1
    void Func_61d1a0(CTask* t, int a);  // 0x61d1a0 primary slot 2
    void Func_61d1c0(CTask* t, bool b); // 0x61d1c0 the task as a script command (a group member's through the group)
    CTask* Func_61d280(int type);       // 0x61d280 in primary slots 4, 3, 1, 2
    int Func_61e0c0();                  // 0x61e0c0
    CTask* Func_61d2d0();               // 0x61d2d0 primary slot 0 if type 0x3f8
    CTask* Func_61d310();               // 0x61d310 primary slot 0 if type 0x3f9
    CTask* Func_61d390(char a);         // 0x61d390
    CTask* Func_61d440(char a);         // 0x61d440
    CTask* Func_61d520();               // 0x61d520 the active simple task if type 0xfe
    int Func_61e170();                  // 0x61e170
    void Func_61e440(int a, int b);     // 0x61e440
    void Func_61c0a0(CPed* p);          // 0x61c0a0
    void Func_621bd0();                 // 0x621bd0 stuck check
    void Func_61dcd0();                 // 0x61dcd0 the active simple task's Vfunc8
    void Func_61e4c0();                 // 0x61e4c0 looks at interesting entities
    bool GetUsingParachute();           // 0x61d550 the ped holds a parachute with a parachute anim playing
    int Func_61dfb0(CPed* p);           // 0x61dfb0 respects / likes p (or same ped type)
    bool Func_61e080(CPed* p);          // 0x61e080 the ped's acquaintances (0) include p's ped type
    void Func_61ae40(CTask* t);         // 0x61ae40 secondary task slot 1
    CTask* Func_61ae60(int type);       // 0x61ae60 a task of the type in secondary slot 1, else 2
    CTask* Func_61ae90(int type);       // 0x61ae90 a task of the type in secondary slot 4
    bool Func_61aeb0(class CEvent* e);  // 0x61aeb0 0x4b2d00 on the event group (+0x68)
    int Func_61e020(CPed* p);           // 0x61e020 dislikes / hates p
    bool Func_61d070();
    void Func_61d810(bool primary, bool secondary); // 0x61d810 clears the tasks (script)
    void Func_61da30(bool setDefault);              // 0x61da30 flushes tasks and events at once
    void Func_61dd90();
    void Func_61dfa0(); // 0x61dfa0 the event handler (+0x34) handles events                   // 0x61dd90 after the pre-render: task position fix-ups, the held weapon's fx matrix                   // 0x61d070 a ped of a type the ped hates is among the scanned ones (+0x130) within field_c8
    int field_0;        // +0x0
    int field_4;        // +0x4
    char field_8;       // +0x8
    char pad_9[7];
    CTask* field_10; // +0x10
    CTask* field_14; // +0x14 the task manager's primary slot 4 (0x683a00)
    char pad_18[0x34];
    int field_4c; // +0x4c
    char pad_50[0x64];
    int field_b4;   // +0xb4
    int field_b8;   // +0xb8
    float field_bc; // +0xbc
    float field_c0; // +0xc0
    int field_c4;   // +0xc4
    float field_c8; // +0xc8
    char pad_cc[0x14];
    CPed* field_e0[16]; // +0xe0 peds (0x682570 scans them for one at a point)
    char pad_120[0x98];
    int field_1b8; // +0x1b8
    char pad_1bc[0xcc];
    int field_288[1];                                                                                       // +0x288
    int field_28c;                                                                                          // +0x28c zeroed by the ctor 0x6236b0
    int field_290;                                                                                          // +0x290 zeroed by the ctor
    char* Construct(void* ped);                                                                             // 0x6236b0
    void Destruct();                                                                                        // 0x6238f0
    CUnk_6217d0* GetSub18c() { return (CUnk_6217d0*)((char*)this + 0x18c); }                                // ctor 0x6236b0 passes +0x18c to 0x6217d0
    CUnk_6ac4b8_2* GetTaskManager() { return (CUnk_6ac4b8_2*)&field_4; }                                    // the task manager at +0x4
    class CEventGroup* GetEventGroup() { return (class CEventGroup*)((char*)this + 0x68); }                 // the event group at +0x68 (inside pad_50)
    struct CEventHandler_4cd* GetEventHandler() { return (struct CEventHandler_4cd*)((char*)this + 0x34); } // the event handler at +0x34 (events/EventHandler_4cd.h)
    struct CEventHistory_4cd* GetEventHistory() { return (struct CEventHistory_4cd*)((char*)this + 0x38); } // its history (handler +0x4)
    float Func_4b35f0();                                                                                    // 0x4b35f0 the larger of +0xbc and +0xc0
    float Func_621a80(class CEntity* e, int b);                                                             // 0x621a80 (> 0: e can be seen / heard)
};
typedef char CPedIntelligence_size_check[sizeof(CUnk_61bb76) == 0x294 || sizeof(void*) != 4 ? 1 : -1];
typedef CUnk_61bb76 CPedIntelligence;
