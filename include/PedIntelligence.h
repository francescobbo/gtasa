#pragma once
// The ped's intelligence (CPed +0x47c, 0x294 bytes, pool at 0xc018d8; ctor 0x6236b0). Kept under
// its placeholder name: no RTTI. Task manager at +0x4 (unit_6ac4b8.cpp), see unit_61bb76.cpp.
#include "TaskManager.h"
#include "Timer.h"
#include "Vector.h"
#include "EventScanner.h"
#include "EntityScanner.h"
#include "MentalState.h"
#include "CollisionEventScanner.h"
#include "PedStuckChecker.h"
class CTask;
class CPed;

// Name: RTTI-less; size 0x294 and ctor 0x6236b0 match gta-reversed's CPedIntelligence (pooled at 0xc018d8).
class CPedIntelligence {
public:
    void* GetEventOfType(int type);              // 0x43cc60 the event group's (+0x68) GetEventOfType
    void ProcessFirst();                      // 0x623990 stuck counter, stuck check and collision events (name from gta-reversed, same behaviour)
    void Process();                              // 0x624900 the scanners, the event handler and the task manager each frame (name from gta-reversed)
    void Func_6513a0(char a0, char a1, char a2); // 0x6513a0
    void Func_422240(char a);                    // 0x422240 the +0x174 block's 0x4221e0
    void FlushImmediately();                     // 0x61e1a0 tasks, events and scanners reset at once
    CTask* Func_468400(int type);                // 0x468400
    void Func_6355b0(CTask* t);                  // 0x6355b0 the task manager's (+4) secondary slot 5
    CTask* FindTaskByType_410760(int type);      // 0x410760 the task manager's (+4) FindTaskByType
    void SetSecondaryTask0(CTask* task);         // 0x46f350
    void SetSecondaryTask4(CTask* task);         // 0x46f370
    void Func_5fabb0(CTask* task);               // 0x5fabb0 the secondary task slot 3
    void Func_5fabd0(CTask* task, int slot);     // 0x5fabd0 the secondary task of a slot
    CPedIntelligence* Func_5fac20(unsigned char flags); // 0x5fac20 the dtor, then the delete when bit 0 is set
    int Func_61dcb0();
    void Func_61ced0(int a0);
    void Func_61cf00(float a0);
    void Func_61cf10(float a0);
    void Func_61dcc0(int a0);
    void Func_61cee0();
    void Func_61ce70(int a0);
    bool Func_61e490(int a0);
    CTask* GetTaskSwim();               // 0x61d410 the active simple task if it has type 0x518
    CTask* GetTaskJetPack();            // 0x61d4b0 the same with type 0x517, players only
    CTask* Func_61d4f0();               // 0x61d4f0 the same with type 0xf1
    bool Func_61d150(int type);         // 0x61d150 0x4c1bc0 on the event handler (+0x38)
    void Func_61d160(CTask* t, int a);  // 0x61d160 primary slot 0
    void Func_61d180(CTask* t, int a);  // 0x61d180 primary slot 1
    void Func_61d1a0(CTask* t, int a);  // 0x61d1a0 primary slot 2
    void Func_61d1c0(CTask* t, bool b); // 0x61d1c0 the task as a script command (a group member's through the group)
    CTask* Func_61d280(int type);       // 0x61d280 in primary slots 4, 3, 1, 2
    int Func_61e0c0();                  // 0x61e0c0
    CTask* Func_61d2d0();               // 0x61d2d0 primary slot 0 if type 0x3f8
    CTask* Func_4c1580();               // 0x4c1580 the first non-null of primary[0], [1], [2], else primary[2]
    CTask* Func_61d310();               // 0x61d310 primary slot 0 if type 0x3f9
    CTask* Func_61d390(char a);         // 0x61d390
    CTask* Func_61d350();               // 0x61d350
    void Func_4c1560(class CEvent* e);  // 0x4c1560 slot 5 on every primary task (the task manager's Func_6adb60)
    void Func_4c15f0(class CEvent* e);  // 0x4c15f0 the event group's Remove
    void Func_4c1610(bool onlyScript);  // 0x4c1610 the event group's RemoveInvalidEvents
    void Func_61d740();                 // 0x61d740
    void Func_61e620(class CEntity* e); // 0x61e620
    bool Func_61e690(class CEntity* e); // 0x61e690
    bool Func_61e750();                 // 0x61e750
    void Func_61d5d0(int a0);           // 0x61d5d0
    bool Func_61e200(class CEntity* e, bool b); // 0x61e200
    bool Func_61cfb0(CVector* p);         // 0x61cfb0
    bool Func_61cf20(CVector* p);         // 0x61cf20 p within the range at +0xbc of the ped
    unsigned Func_621900(int entity);     // 0x621900 (draft)
    CTask* Func_61d440(char a);         // 0x61d440
    CTask* Func_61d520();               // 0x61d520 the active simple task if type 0xfe
    int Func_61e170();                  // 0x61e170
    void Func_61e440(int a, int b);     // 0x61e440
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
    void Func_61dfa0();         // 0x61dfa0 the event handler (+0x34) handles events                   // 0x61dd90 after the pre-render: task position fix-ups, the held weapon's fx matrix                   // 0x61d070 a ped of a type the ped hates is among the scanned ones (+0x130) within field_c8
    int field_0;                // +0x0
    CTaskManager m_taskManager; // +0x4 (0x30 bytes, ctor 0x6ad840)
    char pad_34[0x18];
    int field_4c; // +0x4c
    char pad_50[0x64];
    int field_b4;           // +0xb4
    int field_b8;           // +0xb8
    float field_bc;         // +0xbc
    float field_c0;         // +0xc0
    int field_c4;           // +0xc4
    float field_c8;         // +0xc8
    float field_cc;         // +0xcc 30.0f from the ctor 0x6236b0
    signed char field_d0;   // +0xd0 -1 (0xff) from the ctor; read signed by 0x4ca1c0's response switch (the sequence index)
    char field_d1;          // +0xd1 0x61e440
    unsigned char field_d2; // +0xd2 0x61e440
    char pad_d3;
    CVehicleScanner m_vehicleScanner; // +0xd4 (0x50; RTTI CVehicleScanner, entities at +0xe0, the closest at +0x120)
    CPedScanner m_pedScanner;         // +0x124 (0x50; RTTI CPedScanner, entities at +0x130, the closest at +0x170)
    CMentalState m_mentalState;                 // +0x174 (0x14; 0x422240; the ctor 0x6236b0 sets it up)
    char field_188;                             // +0x188 zeroed by the ctor 0x6236b0
    CEventScanner m_eventScanner;               // +0x18c (0xd4)
    CCollisionEventScanner m_collisionScanner;  // +0x260 (1 byte, zeroed by the ctor 0x6236b0)
    char pad_261[3];
    CPedStuckChecker m_pedStuckChecker;         // +0x264 (0x10, ends at +0x274; zeroed by the ctor 0x6236b0)
    int field_274;                                                                                         // +0x274 the stuck counter (0x621bd0)
    unsigned field_278;                                                                                     // +0x278 checks since the last position (0x621bd0)
    CVector field_27c;                                                                                      // +0x27c the last position (0x621bd0)
    int field_288[1];                                                                                       // +0x288
    int field_28c;                                                                                          // +0x28c zeroed by the ctor 0x6236b0
    int field_290;                                                                                          // +0x290 zeroed by the ctor
    void Func_651390(int a0);                                                                               // 0x651390 GetTaskSecondary(a0) on the task manager (+0x4)
    void Func_41cd50(void* task, int a);                                                                    // 0x41cd50 the task manager's SetTask(task, 3, a)
    void Func_41cd70(void* task, int a);                                                                    // 0x41cd70 the task manager's SetTask(task, 4, a)
    void Func_41cda0(void* event, bool a);                                                                  // 0x41cda0 the event group's Add(event, a)
    CPedIntelligence(CPed* ped);                                                                            // 0x6236b0
    static void* operator new(size_t size);                                                                 // 0x623a90 takes the next slot of the pool (0xc018d8), the size is ignored
    ~CPedIntelligence();                                                                                    // 0x6238f0
    CEventScanner* GetSub18c() { return &m_eventScanner; }                                                  // ctor 0x6236b0 passes +0x18c to 0x6217d0
    CTaskManager* GetTaskManager() { return &m_taskManager; }                                               // the task manager at +0x4
    class CEventGroup* GetEventGroup() { return (class CEventGroup*)((char*)this + 0x68); }                 // the event group at +0x68 (inside pad_50)
    struct CEventHandler* GetEventHandler() { return (struct CEventHandler*)((char*)this + 0x34); }         // the event handler at +0x34 (EventHandler.h), size 0x34
    float Func_4b35f0();                                                                                    // 0x4b35f0 the larger of +0xbc and +0xc0
    float Func_621a80(class CEntity* e, int b);                                                             // 0x621a80 (> 0: e can be seen / heard)
};
typedef char CPedIntelligence_size_check[sizeof(CPedIntelligence) == 0x294 || sizeof(void*) != 4 ? 1 : -1];
