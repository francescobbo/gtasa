#pragma once
// Bases of the AI task classes (RTTI: CTask, CTaskSimple, CTaskComplex). The base unit is
// 0x6399c0-0x639d37 (src/tasks/Task.cpp): out-of-line ctors/dtors, CTaskComplex slot 7,
// the task pool instances and CTask::operator new/delete (derived ??_G call 0x639c10).
// Slot names: Vfunc<N> placeholders except these, named from behaviour (all overrides in
// build/classes.tsv, 2026-11 refactor survey):
//   1 Clone:       306 overrides, every one builds `new X(fields)` of its own class
//   2 GetSubTask:  CTaskSimple returns NULL, CTaskComplex returns its owned field_8
//   4 GetTaskType: 283 overrides, each `mov eax,<const>; ret`, unique per class
//   CTaskComplex 7 SetSubTask: 0x639ab0 replaces field_8 and sets the new child's +0x4 = this,
//   so +0x4 is the parent task (field `parent`).
// Signatures of the other slots come from the trivial overrides (ret imm = args, al = bool,
// eax = int/pointer, fld = float).
#include "Pool.h"

struct CTaskPoolSlot { char data[0x80]; };      // index = offset >> 7 (0x639be0)
extern ObjectPool<CTaskPoolSlot>* g_taskPool;  // 0xc018c0

class CTask {
public:
    CTask() : parent(0) {}
    virtual ~CTask();                  // 0x6399c0
    virtual CTask* Clone() = 0;        // overrides build a new task of their own class from their fields
    virtual CTask* GetSubTask() = 0;   // CTaskComplex: field_8, CTaskSimple: NULL
    virtual bool   IsSimple() = 0;     // CTaskSimple: true, CTaskComplex: false (0x440cf0, 0x422390)
    virtual int    GetTaskType() = 0;  // a per-class constant
    virtual void   Vfunc5(void* p) {}  // 0x422370
    virtual bool   Vfunc6(void* a, int b, void* c) = 0;

    static void* operator new(unsigned int size); // 0x639c00
    static void operator delete(void* p);         // 0x639c10

    CTask* parent; // +0x4, set by CTaskComplex::SetSubTask (0x639ab0)
};

class CTaskSimple : public CTask {
public:
    CTaskSimple();                     // 0x639a10
    ~CTaskSimple();                    // 0x639a20
    CTask* GetSubTask() { return 0; }  // 0x440ce0
    bool   IsSimple() { return true; } // 0x440cf0
    virtual bool Vfunc7(void* p) = 0;
    virtual bool Vfunc8(void* p) { return false; } // 0x440d00
};

class CTaskComplex : public CTask {
public:
    CTaskComplex();                     // 0x639a30
    ~CTaskComplex();                    // 0x639a50
    CTask* GetSubTask() { return field_8; } // 0x422380
    bool   IsSimple() { return false; } // 0x422390
    bool   Vfunc6(void* a, int b, void* c) { return field_8->Vfunc6(a, b, c); } // 0x4223a0
    virtual void  SetSubTask(CTask* t); // 0x639ab0: replaces (deletes) field_8, sets t->parent
    virtual void* Vfunc8(void* p) = 0;
    virtual void* Vfunc9(void* p) = 0;
    virtual void* Vfunc10(void* p) = 0;

    CTask* field_8; // +0x8, owned (deleted by the dtor and SetSubTask)
};
