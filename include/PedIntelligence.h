#pragma once
// The ped's intelligence (CPed +0x47c, 0x294 bytes, pool at 0xc018d8; ctor 0x6236b0). Kept under
// its placeholder name: no RTTI. Task manager at +0x4 (unit_6ac4b8.cpp), see Entity/Ped/PedIntelligenceCore.cpp.
#include "TaskManager.h"
#include "Timer.h"
#include "Vector.h"
#include "EventScanner.h"
#include "EntityScanner.h"
#include "MentalState.h"
#include "CollisionEventScanner.h"
#include "PedStuckChecker.h"
#include "EventHandler.h"
#include "EventGroup.h"
class CTask;
class CPed;
class CVehicle;

// Name: RTTI-less; size 0x294 and ctor 0x6236b0 match gta-reversed's CPedIntelligence (pooled at 0xc018d8).
// names from gta-reversed: members and methods, each checked against the body (same field offsets, same callees,
// same task / event type constants). FindTaskByType (0x61d280) is FindTaskInAnySlot here: the plain name is taken by other classes.
class CPedIntelligence {
public:
    static const int ms_iStaticCounterStuckCount; // 0x8b764c (name: Android CPedIntelligence::ms_iStaticCounterStuckCount)
    CEvent* GetEventOfType(int type);              // 0x43cc60 the event group's (+0x68) GetEventOfType
    void SetFollowNodeThresholdDistance(float d);  // 0x498680 m_FollowNodeThresholdDistance = d (name from the Android source: PedIntelligence.h)
    void ProcessFirst();                      // 0x623990 stuck counter, stuck check and collision events (name from gta-reversed, same behaviour)
    void Process();                              // 0x624900 the scanners, the event handler and the task manager each frame (name from gta-reversed)
    void Func_6513a0(char a0, char a1, char a2); // 0x6513a0
    void IncrementAngerAtPlayer(char a);                    // 0x422240 the +0x174 block's 0x4221e0 (gta-reversed, by behaviour)
    void FlushIntelligence();                     // 0x61e1a0 tasks, events and scanners reset at once
    CTask* FindTaskPrimaryByType(int type);                // 0x468400
    void Func_6355b0(CTask* t);                  // 0x6355b0 the task manager's (+4) secondary slot 5
    void Func_624c90(CTask* t);                   // 0x624c90 the task manager's (+4) HasTaskSecondary of the argument
    void Func_624ca0(CEvent* e);                     // 0x624ca0 the event group's (+0x68) HasEvent of the argument
    CTask* FindTaskByType_410760(int type);      // 0x410760 the task manager's (+4) FindTaskByType
    void SetSecondaryTask0(CTask* task);         // 0x46f350
    void SetSecondaryTask4(CTask* task);         // 0x46f370
    void Func_5fabb0(CTask* task);               // 0x5fabb0 the secondary task slot 3
    void Func_5fabd0(CTask* task, int slot);     // 0x5fabd0 the secondary task of a slot
    CPedIntelligence* Func_5fac20(unsigned char flags); // 0x5fac20 the dtor, then the delete when bit 0 is set
    char* GetEffectInUse();                                                  // 0x61dcb0
    void SetPedDecisionMakerTypeInGroup(int type);
    void SetHearingRange(float range); // 0x61cf00
    void SetSeeingRange(float range); // 0x61cf10
    void SetEffectInUse(char* effect);                                           // 0x61dcc0
    void RestorePedDecisionMakerType();
    void SetPedDecisionMakerType(int type); // 0x61ce70
    bool IsInterestingEntity(CEntity* entity); // 0x61e490 (name from gta-reversed)
    CTask* GetTaskSwim();               // 0x61d410 the active simple task if it has type 0x518
    CTask* GetTaskJetPack();            // 0x61d4b0 the same with type 0x517, players only
    CTask* GetTaskInAir();               // 0x61d4f0 the same with type 0xf1
    bool IsRespondingToEvent(int type);         // 0x61d150 0x4c1bc0 on the event handler (+0x38)
    void AddTaskPhysResponse(CTask* t, int a);  // 0x61d160 primary slot 0
    void AddTaskEventResponseTemp(CTask* t, int a);  // 0x61d180 primary slot 1
    void AddTaskEventResponseNonTemp(CTask* t, int a);  // 0x61d1a0 primary slot 2
    void AddTaskPrimaryMaybeInGroup(CTask* t, bool b); // 0x61d1c0 the task as a script command (a group member's through the group)
    CTask* FindTaskInAnySlot(int type);       // 0x61d280 in primary slots 4, 3, 1, 2
    CVehicle* IsInACarOrEnteringOne();            // 0x61e0c0 the vehicle of the enter-car / car-drive task (NULL: none)
    CTask* GetTaskFighting();               // 0x61d2d0 primary slot 0 if type 0x3f8
    CTask* GetActivePrimaryTask();               // 0x4c1580 the first non-null of primary[0], [1], [2], else primary[2]
    CTask* GetTaskUseGun();               // 0x61d310 primary slot 0 if type 0x3f9
    CTask* GetTaskHold(char a);         // 0x61d390
    CTask* GetTaskThrow();               // 0x61d350
    void StopTimers(class CEvent* e);  // 0x4c1560 slot 5 on every primary task (the task manager's StopTimers)
    void RemoveEvent(class CEvent* e);  // 0x4c15f0 the event group's Remove
    void RemoveInvalidEvents(bool onlyScript);  // 0x4c1610 the event group's RemoveInvalidEvents
    void ClearTaskDuckSecondary();                 // 0x61d740
    void AddInterestingEntity(class CEntity* e); // 0x61e620
    bool RemoveInterestingEntity(class CEntity* e); // 0x61e690
    bool IsPedGoingForCarDoor();                 // 0x61e750
    void SetTaskDuckSecondary(int a0);           // 0x61d5d0
    bool TestForStealthKill(class CEntity* e, bool b); // 0x61e200
    bool IsInSeeingRange(CVector* p);         // 0x61cfb0
    bool IsInHearingRange(CVector* p);         // 0x61cf20 p within the range at +0xbc of the ped
    bool Func_621900(CEntity* entity);        // 0x621900 (draft)
    CTask* GetTaskDuck(char a);         // 0x61d440
    CTask* GetTaskClimb();               // 0x61d520 the active simple task if type 0xfe
    int GetMoveStateFromGoToTask();                  // 0x61e170
    void RecordEventForScript(int eventId, int priority);     // 0x61e440
    void ProcessStaticCounter();                 // 0x621bd0 stuck check
    void ProcessAfterProcCol();                 // 0x61dcd0 the active simple task's SetPedPosition
    void LookAtInterestingEntities();                 // 0x61e4c0 looks at interesting entities
    bool GetUsingParachute();           // 0x61d550 the ped holds a parachute with a parachute anim playing
    int IsFriendlyWith(CPed* p);           // 0x61dfb0 respects / likes p (or same ped type)
    bool Respects(CPed* p);          // 0x61e080 the ped's acquaintances (0) include p's ped type
    void Func_61ae40(CTask* t);         // 0x61ae40 secondary task slot 1
    CTask* Func_61ae60(int type);       // 0x61ae60 a task of the type in secondary slot 1, else 2
    CTask* Func_61ae90(int type);       // 0x61ae90 a task of the type in secondary slot 4
    bool Func_61aeb0(class CEvent* e);  // 0x61aeb0 0x4b2d00 on the event group (+0x68)
    int IsThreatenedBy(CPed* p);           // 0x61e020 dislikes / hates p
    bool FindRespectedFriendInInformRange();
    void ClearTasks(bool primary, bool secondary); // 0x61d810 clears the tasks (script)
    void FlushImmediately(bool setDefault);              // 0x61da30 flushes tasks and events at once
    void AddTaskSecondarySay(unsigned int* param_2); // 0x494030 SetTaskSecondary(param_2, 2) on m_TaskMgr (+0x4); no caller in the exe
    void ProcessAfterPreRender();
    void ProcessEventHandler();         // 0x61dfa0 the event handler (+0x34) handles events                   // 0x61dd90 after the pre-render: task position fix-ups, the held weapon's fx matrix                   // 0x61d070 a ped of a type the ped hates is among the scanned ones (+0x130) within field_c8
    CPed* m_pPed;              // +0x0
    CTaskManager m_TaskMgr; // +0x4 (0x30 bytes, ctor 0x6ad840)
    CEventHandler m_eventHandler;       // +0x34 (0x34; EventHandler.h; the ctor 0x4cde70 zeroes +0x4..+0x34)
    CEventGroup m_eventGroup;           // +0x68 (0x4c: vtable, ped, count, 16 events; the ctor 0x4b2a30)
    int m_nDecisionMakerType;           // +0xb4
    int m_nDecisionMakerTypeInGroup;           // +0xb8
    float m_fHearingRange;         // +0xbc
    float m_fSeeingRange;         // +0xc0
    int m_nDmNumPedsToScan;           // +0xc4
    float m_fDmRadius;         // +0xc8
    float m_FollowNodeThresholdDistance;         // +0xcc 30.0f from the ctor 0x6236b0
    signed char m_NextEventResponseSequence;   // +0xd0 -1 (0xff) from the ctor; read signed by 0x4ca1c0's response switch (the sequence index)
    char m_nEventId;          // +0xd1 0x61e440
    unsigned char m_nEventPriority; // +0xd2 0x61e440
    char pad_d3;
    CVehicleScanner m_vehicleScanner; // +0xd4 (0x50; RTTI CVehicleScanner, entities at +0xe0, the closest at +0x120)
    CPedScanner m_pedScanner;         // +0x124 (0x50; RTTI CPedScanner, entities at +0x130, the closest at +0x170)
    CMentalState m_mentalState;                 // +0x174 (0x14; 0x422240; the ctor 0x6236b0 sets it up)
    char field_188;                             // +0x188 zeroed by the ctor 0x6236b0
    CEventScanner m_eventScanner;               // +0x18c (0xd4)
    CCollisionEventScanner m_collisionScanner;  // +0x260 (1 byte, zeroed by the ctor 0x6236b0)
    char pad_261[3];
    CPedStuckChecker m_pedStuckChecker;         // +0x264 (0x10, ends at +0x274; zeroed by the ctor 0x6236b0)
    int m_AnotherStaticCounter;                                                                                         // +0x274 the stuck counter (0x621bd0)
    unsigned m_StaticCounter;                                                                                     // +0x278 checks since the last position (0x621bd0)
    CVector m_vecLastPedPosDuringDamageEntity;                                                                                      // +0x27c the last position (0x621bd0)
    CEntity* m_apInterestingEntities[3];                                                                    // +0x288 (name from gta-reversed; zeroed by the ctor 0x6236b0)
    void Func_651390(int a0);                                                                               // 0x651390 GetTaskSecondary(a0) on the task manager (+0x4)
    void AddTaskPrimary(CTask* task, int force);  // 0x41cd50 the task manager's SetTask(task, 3, force)
    void AddTaskDefault(CTask* task, int force);  // 0x41cd70 the task manager's SetTask(task, 4, force)
#ifdef CEVENT_ADD_EVENT_OUT_OF_LINE
    CEvent* AddEvent(CEvent* event, bool forcePersistence);  // 0x41cda0 the event group's Add(event, forcePersistence)
#else
    CEvent* AddEvent(CEvent* event, bool forcePersistence) { return GetEventGroup()->Add(event, forcePersistence); }  // 0x41cda0 inline in the original callers
#endif
    CPedIntelligence(CPed* ped);                                                                            // 0x6236b0
    static void* operator new(size_t size);                                                                 // 0x623a90 takes the next slot of the pool (0xc018d8), the size is ignored
    ~CPedIntelligence();                                                                                    // 0x6238f0
    CEventScanner* GetSub18c() { return &m_eventScanner; }                                                  // ctor 0x6236b0 passes +0x18c to 0x6217d0
    CTask* GetTaskSecondaryAttack() { return m_TaskMgr.GetTaskSecondary(0); }                             // inline (Android name); gives `lea ecx,[ecx+4]` after the push (0x63f5d0)
    CTaskManager* GetTaskManager() { return &m_TaskMgr; }                                               // the task manager at +0x4
    CEventGroup* GetEventGroup() { return &m_eventGroup; }                 // the event group at +0x68
    CEventHandler* GetEventHandler() { return &m_eventHandler; }           // the event handler at +0x34 (EventHandler.h), size 0x34
    float GetPedFOVRange();                                                                                    // 0x4b35f0 the larger of +0xbc and +0xc0
    float CanSeeEntityWithLights(class CEntity* e, int b);                                                             // 0x621a80 (> 0: e can be seen / heard)
};
typedef char CPedIntelligence_size_check[sizeof(CPedIntelligence) == 0x294 || sizeof(void*) != 4 ? 1 : -1];

// Defined in PedIntelligenceProcess.cpp
void PedIntelligenceDelete(CPedIntelligence* p); // 0x623b00
