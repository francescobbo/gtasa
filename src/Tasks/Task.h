#pragma once
#include <stddef.h>
#include "Pool.h"
struct CVector;
class CEntity;
class CPed;
// Bases of the AI task classes (RTTI: CTask, CTaskSimple, CTaskComplex). The base unit is
// 0x6399c0-0x639d37 (src/Tasks/Task.cpp): out-of-line ctors/dtors, CTaskComplex slot 7,
// the task pool instances and CTask::operator new/delete (derived ??_G call 0x639c10).
// Slot names inferred from behaviour (all overrides in
// build/classes.tsv, 2026-11 refactor survey):
//   1 Clone:       306 overrides, every one builds `new X(fields)` of its own class
//   2 GetSubTask:  CTaskSimple returns NULL, CTaskComplex returns its owned m_pSubTask
//   4 GetTaskType: 283 overrides, each `mov eax,<const>; ret`, unique per class
//   CTaskComplex 7 SetSubTask: 0x639ab0 replaces m_pSubTask and sets the new child's +0x4 = this,
//   so +0x4 is the parent task (field `parent`).
// Signatures of the other slots come from the trivial overrides (ret imm = args, al = bool,
// eax = int/pointer, fld = float).

// 0x80 on 32-bit, the size of the largest task (CTaskSimpleSlideToCoord). On 64-bit ten task classes are larger
// (CTaskSimpleSlideToCoord 0xa0, the partner tasks 0x88-0x90, measured with clang's x86_64 layout), so the slot is
// that maximum there (tools/layout64.py checks it); every user takes the size from sizeof(CTaskPoolSlot) (GamePool,
// include/PoolClasses.h).
struct CTaskPoolSlot {
    char data[sizeof(void*) == 4 ? 0x80 : 0xa0];
}; // index = offset >> 7 (0x639be0)
typedef char CTaskPoolSlot_size_check[sizeof(CTaskPoolSlot) == 0x80 || sizeof(void*) != 4 ? 1 : -1];
extern ObjectPool<CTaskPoolSlot>* g_taskPool; // 0xc018c0

class CEvent;
class CTask {
public:
    void SetParent(CTask* a0); // 0x639990 sets m_Parent (no caller)
    CTask() : m_Parent(0) {}
    virtual ~CTask();                  // 0x6399c0
    virtual CTask* Clone() = 0;        // overrides build a new task of their own class from their fields
    virtual CTask* GetSubTask() = 0;   // CTaskComplex: m_pSubTask, CTaskSimple: NULL
    virtual bool IsSimple() = 0;       // CTaskSimple: true, CTaskComplex: false (see CTaskSimple::IsSimple and CTaskComplex::IsSimple)
    virtual int GetTaskType() = 0;     // a per-class constant
    virtual void StopTimer(CEvent* p) {} // 0x422370
    virtual bool MakeAbortable(CPed* a, int b, CEvent* c) = 0;

    static void* operator new(size_t size); // 0x639c00
    static void operator delete(void* p);   // 0x639c10

    CTask* m_Parent; // +0x4, set by CTaskComplex::SetSubTask (0x639ab0)
public:
    static bool IsGoToTask(CTask* t); // 0x6399d0 type 900 or 926
};

class CTaskSimple : public CTask {
public:
    CTaskSimple();                    // 0x639a10
    ~CTaskSimple();                   // 0x639a20
    CTask* GetSubTask() { return 0; } // 0x440ce0
    bool IsSimple() { return true; }  // 0x440cf0
    virtual bool ProcessPed(CPed* p) = 0;
    virtual bool SetPedPosition(void* p) { return false; } // 0x440d00
};

class CTaskComplex : public CTask {
public:
    CTaskComplex();                                                                            // 0x639a30
    ~CTaskComplex();                                                                           // 0x639a50
    CTask* GetSubTask() { return m_pSubTask; }                                                 // 0x422380
    bool IsSimple() { return false; }                                                          // 0x422390
    bool MakeAbortable(CPed* a, int b, CEvent* c) { return m_pSubTask->MakeAbortable((CPed*)((void*)a), b, (CEvent*)((void*)c)); } // 0x4223a0
    virtual void SetSubTask(CTask* t);                                                         // 0x639ab0: replaces (deletes) m_pSubTask, sets t->parent
    virtual CTask* CreateNextSubTask(CPed* p) = 0;
    virtual CTask* CreateFirstSubTask(CPed* p) = 0;
    virtual CTask* ControlSubTask(CPed* p) = 0;

    CTask* m_pSubTask; // +0x8, owned (deleted by the dtor and SetSubTask)
};

// declared for the units that call them (tools/declhome.py --move)
bool IsInTaskPool(CTask* p); // 0x639b30
