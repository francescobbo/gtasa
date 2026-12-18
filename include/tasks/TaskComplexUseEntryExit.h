#pragma once
#include "Task.h"
#include "EntryExit.h"
class CPed;
class CTaskSimpleGoToPoint;
// A task that takes a ped through an entry/exit (CEntryExit): walk to the entrance (or open its door), then put
// the ped at the linked exit's position with its angle and area code. The name is from this behaviour (the
// original has no RTTI for it: the code is not reachable from any vtable and has no caller except 0x69b5c0
// -> 0x695ca0); the layout is proved by the four methods below (sub-task +0x8 is CTaskComplex's).
class CTaskComplexUseEntryExit : public CTaskComplex {
public:
    CTaskSimpleGoToPoint* CreateGoToPointTask(void* unused); // 0x695bb0 the GoToPoint task to the middle of the entrance (radius 0.5f); one stack arg (ret 4), never read
    bool MakeAbortable(CPed* a, int b, CEvent* c);       // 0x695c70 only priority 2 reaches the sub-task's MakeAbortable
    void PutPedAtExit(CPed* ped);                     // 0x695ca0 puts the ped at the exit (position, heading, area code, ped +0x78c = the entry/exit), re-adds it to the world
    CTask* DeadCode_69b5c0(CPed* ped);                   // 0x69b5c0 first call: picks the linked exit and the door task; later calls: Func_695ca0
    CEntryExit* entryExit; // +0xc
    CEntryExit* exit;      // +0x10 the linked entry/exit (m_link) when there is one, else entryExit itself
    unsigned char flags;   // +0x14 bit 0: the exit was picked
};
