#pragma once
#include "tasks/TaskTimer.h"
#include <stddef.h>
#include "Timer.h"
#include "Pool.h"
// Class family CTaskAllocator (RTTI; build/classes.tsv):
// Argument counts from `ret imm`, return types from trivial overrides
// (void where no trivial override shows one). Args are `int` placeholders. No fields known yet.

class CPedGroupIntelligence;
class CTaskAllocator;
class CTaskAllocator { // vtable 0x8bc180
public:
    virtual ~CTaskAllocator(); // slot 0: scalar deleting dtor 0x6cb5a0
    virtual void AllocateTasks(CPedGroupIntelligence* a0) = 0;
    virtual CTaskAllocator* ProcessGroup(CPedGroupIntelligence* a0); // 0x6c9560
    virtual bool IsFinished(CPedGroupIntelligence* a0);  // 0x6c9d70
    virtual void Abort();             // 0x611fc0
    virtual int GetType() = 0;
    static void* operator new(size_t size); // 0x6cb350
    static void operator delete(void* obj); // 0x6cb360
};

class CPed;
class CPedGroup;
class CPedGroupIntelligence;
// 0x20 on 32-bit (CTaskAllocatorPlayerCommandAttack); on 64-bit the largest allocator is
// CTaskAllocatorPlayerCommandAttack 0x38 (clang's x86_64 layout; tools/layout64.py checks it)
struct CTaskAllocatorPoolSlot {
    char data[sizeof(void*) == 4 ? 0x20 : 0x38];
};
typedef char CTaskAllocatorPoolSlot_size_check[sizeof(CTaskAllocatorPoolSlot) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

// kills target on foot: each group member gets a kill-ped sequence (0xc bytes)
class CTaskAllocatorKillOnFoot : public CTaskAllocator { // vtable 0x8bc19c
public:
    CTaskAllocatorKillOnFoot(CPed* target, int group); // 0x6c9590
    ~CTaskAllocatorKillOnFoot();                       // 0x6c9600
    void AllocateTasks(CPedGroupIntelligence* a0);                        // 0x6c96c0 (a0: CPedGroupIntelligence*)
    int GetType();                                     // 0x6c95f0
    CPed* target;                                      // +0x4 (referenced)
    int m_GroupTargetID;                                       // +0x8 a ped group index (-1: none) (by use)
};

class CTaskAllocatorAttack : public CTaskAllocator { // vtable 0x8bc1b8
public:
    CTaskAllocatorAttack(CPed* target, int group, CPed* ped); // 0x6c9be0
    virtual ~CTaskAllocatorAttack();                          // 0x6c9c70 (0x6caab0 the same)
    virtual void AllocateTasks(CPedGroupIntelligence* a0);                       // 0x6c9da0
    virtual CTaskAllocator* ProcessGroup(CPedGroupIntelligence* a0);                         // 0x6cab20
    virtual int GetType();                                    // 0x6c9c60
    CPed* target;                                             // +0x4 (referenced)
    int m_GroupTargetID;                                              // +0x8 a ped group index (by use)
    CPed* m_Originator;                                            // +0xc (referenced) (by use)
    CTaskTimerData timer;                                             // +0x10
};

class CTaskAllocatorPlayerCommandAttack : public CTaskAllocatorAttack { // vtable 0x8bc1d4
public:
    CTaskAllocatorPlayerCommandAttack(CPed* target, int group, int pedType); // 0x6c9e50
    void AllocateTasks(CPedGroupIntelligence* a0);                                              // 0x6c9ef0
    CTaskAllocator* ProcessGroup(CPedGroupIntelligence* a0);                                                // 0x6cab70
    int GetType();                                                           // 0x6c9ee0
    int m_PedTypeToAttack;                                                            // +0x1c a ped type (-1: attack target instead) (by use)
};
typedef char CTaskAllocatorPlayerCommandAttack_size_check[sizeof(CTaskAllocatorPlayerCommandAttack) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CTaskAllocatorKillThreatsBasic : public CTaskAllocator { // vtable 0x8bc1f0
public:
    explicit CTaskAllocatorKillThreatsBasic(CPed* target); // 0x6ca120
    virtual ~CTaskAllocatorKillThreatsBasic();             // 0x6ca190
    virtual void AllocateTasks(CPedGroupIntelligence* a0);                    // 0x6cabd0
    virtual CTaskAllocator* ProcessGroup(CPedGroupIntelligence* a0);                      // 0x6ca1f0
    virtual int GetType();                                 // 0x6ca180
    CPed* target;                                          // +0x4 (referenced)
    CTaskTimer timer;                                          // +0x8
};
typedef char CTaskAllocatorKillThreatsBasic_size_check[sizeof(CTaskAllocatorKillThreatsBasic) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
bool IsKillOrAttackTaskType(int taskType);                           // 0x6c9660 a kill / attack task type
void ComputeClosestPeds(CPedGroup* a, CPedGroup* b, CPed** out); // 0x6ca260 each member of a: the nearest free member of b

class CTaskAllocatorKillThreatsBasicRandomGroup : public CTaskAllocatorKillThreatsBasic { // vtable 0x8b74c4
public:
    CTaskAllocatorKillThreatsBasicRandomGroup(CPed* target); // 0x611fa0
    ~CTaskAllocatorKillThreatsBasicRandomGroup() {}          // declared: the ??_G stores the vtable
    int GetType();                                           // 0x611fe0
    void AllocateTasks(CPedGroupIntelligence* a0);                              // 0x6caea0
};

class CPed;
class CTaskAllocatorKillThreatsDriveby : public CTaskAllocator { // vtable 0x8bc20c
public:
    explicit CTaskAllocatorKillThreatsDriveby(CPed* target); // 0x6ca530
    virtual ~CTaskAllocatorKillThreatsDriveby();             // 0x6ca5a0
    virtual void AllocateTasks(CPedGroupIntelligence* a0);                      // 0x6ca670
    virtual CTaskAllocator* ProcessGroup(CPedGroupIntelligence* a0);                        // 0x6ca600
    virtual int GetType();                                   // 0x6ca590
private:
    CPed* target;     // +0x4
    CTaskTimer timer; // +0x8
};
typedef char CTaskAllocatorKillThreatsDriveby_size_check[sizeof(CTaskAllocatorKillThreatsDriveby) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

// declared for the units that call them (tools/declhome.py --move)
extern ObjectPool<CTaskAllocatorPoolSlot>* gTaskAllocatorPool; // 0xc018d4
