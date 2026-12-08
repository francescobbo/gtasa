#pragma once
#include "Task.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
// Placeholder classes (owner unknown) whose members the task units call; names are addresses.
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.

// An animation callback as the exe stores it (CAnimBlendAssociation +0x34): called with the association and the data pointer.
typedef void (*AnimCallback)(CAnimBlendAssociation*, void*);
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id);                      // 0x4e07c0 the clump's anim by id

// 0x655c00 (Tasks/TaskTypes/TaskSendEvent.cpp): adds the event at +0x8 of its receiver to the ped's event group and returns true.
// The receiver is not CTaskSimplePlayerOnFire (+0x8 there is a timer start) and no caller or vtable slot names it;
// a task is assumed from the neighbouring units (CTask header: vtable, parent), the class name is the address.
class CEvent;
class CPed;
class CTask_655c00 : public CTaskSimple {
public:
    bool Func_655c00(CPed* ped); // 0x655c00
    CEvent* field_8;             // +0x8 the event (unsure: the asm reads it only here)
};
