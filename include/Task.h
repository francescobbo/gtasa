#pragma once
// Bases of the AI task classes (RTTI: CTask, CTaskSimple, CTaskComplex). The base unit is
// 0x6399c0-0x639d37 (src/tasks/Task.cpp): out-of-line ctors/dtors, CTaskComplex slot 7,
// the task pool instances and CTask::operator new/delete (derived ??_G call 0x639c10).
// Slot names are placeholders except where behaviour names them; signatures from the trivial
// overrides (ret imm = args, al = bool, eax = int/pointer, fld = float).
// Slot evidence (all overrides in build/classes.tsv, 2026-11 refactor survey):
//   1: 306 overrides, every one builds `new X(fields)` of its own class   -> a Clone
//   2: CTaskSimple returns NULL, CTaskComplex returns its owned field_8  -> the sub task
//   4: 283 overrides, each `mov eax,<const>; ret`, unique per class     -> the task type id
//   CTaskComplex 7: replaces field_8 and sets the new child's field_4 = this -> SetSubTask,
//   so field_4 is the parent task.
// They keep their Vfunc<N> names for now: task classes are also declared in units outside
// src/tasks (owned elsewhere), which must be renamed in the same step (see
// build/refactor/refactor-tasks.md for the rename script).
#include "Pool.h"

struct CTaskPoolSlot { char data[0x80]; };      // index = offset >> 7 (0x639be0)
extern ObjectPool<CTaskPoolSlot>* g_taskPool;  // 0xc018c0

class CTask {
public:
    CTask() : field_4(0) {}
    virtual ~CTask();                  // 0x6399c0
    virtual CTask* Vfunc1() = 0;       // overrides build a new task of their own class from their fields
    virtual CTask* Vfunc2() = 0;       // CTaskComplex: field_8, CTaskSimple: NULL
    virtual bool   IsSimple() = 0;     // CTaskSimple: true, CTaskComplex: false (0x440cf0, 0x422390)
    virtual int    Vfunc4() = 0;       // a per-class constant
    virtual void   Vfunc5(void* p) {}  // 0x422370
    virtual bool   Vfunc6(void* a, int b, void* c) = 0;

    static void* operator new(unsigned int size); // 0x639c00
    static void operator delete(void* p);         // 0x639c10

    CTask* field_4; // +0x4, set to the owner by CTaskComplex::Vfunc7 (0x639ab0)
};

class CTaskSimple : public CTask {
public:
    CTaskSimple();                     // 0x639a10
    ~CTaskSimple();                    // 0x639a20
    CTask* Vfunc2() { return 0; }      // 0x440ce0
    bool   IsSimple() { return true; } // 0x440cf0
    virtual bool Vfunc7(void* p) = 0;
    virtual bool Vfunc8(void* p) { return false; } // 0x440d00
};

class CTaskComplex : public CTask {
public:
    CTaskComplex();                     // 0x639a30
    ~CTaskComplex();                    // 0x639a50
    CTask* Vfunc2() { return field_8; } // 0x422380
    bool   IsSimple() { return false; } // 0x422390
    bool   Vfunc6(void* a, int b, void* c) { return field_8->Vfunc6(a, b, c); } // 0x4223a0
    virtual void  Vfunc7(CTask* t);     // 0x639ab0: replaces (deletes) field_8, sets t->field_4
    virtual void* Vfunc8(void* p) = 0;
    virtual void* Vfunc9(void* p) = 0;
    virtual void* Vfunc10(void* p) = 0;

    CTask* field_8; // +0x8, owned (deleted by the dtor and Vfunc7)
};
