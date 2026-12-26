// 0x614135-0x614eb0: ped group intelligence (group + 0x30), see include/PedGroup.h.
#include "Common.h"
#include "Wanted.h"
#include "PedGroup.h"
#include "Ped.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Task.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroupDefaultTaskAllocator.h"
#include "TaskAllocator.h" // complete type: delete of a CTaskAllocator* is the virtual deleting dtor, not a direct operator delete
#include "DataGlobalsC.h"
#include "PedGroupIntelligence.h"

// draft stand-ins for the original's thiscall callees (ecx = this): free functions until their classes are named
int CountFollowers(void* self);                                                          // 0x6121a0 (CountFollowers, stand-in)
int Vcall_614(void* obj, int slot);                                                       // virtual call at slot*4 of obj (stand-in)
void Vcall_614_void(void* obj, int slot, int arg);                                        // virtual call, one int argument (stand-in)

// the task of p's pair in one of the 8-pair lists (0 when p has none)
static inline CTask* FindTask_614(CPedTaskPair* pairs, CPed* p) {
    CTask* t = 0;
    for (int i = 0; i < 8; i++)
        if (pairs[i].ped == p) {
            t = pairs[i].task;
            break;
        }
    return t;
}

// field_8 of p's pair (-1 when p has none)
static inline int FindField8_614(CPedTaskPair* pairs, CPed* p) {
    int r = -1;
    for (int i = 0; i < 8; i++)
        if (pairs[i].ped == p) {
            r = pairs[i].field_8;
            break;
        }
    return r;
}

// 0x614150
void CPedGroupIntelligence::SetTask_614150(CPed* p, bool setC, CTask* t, bool setAc, CTask* t2, int slot2) {
    if (setC)
        SetTask_612fe0(p, t, pairs_c, -1, false);
    if (setAc)
        SetTask_612fe0(p, t2, pairs_ac, slot2, false);
}

// 0x6141a0
void CPedGroupIntelligence::SetScriptCommandTask(CPed* p, CTask* t) { SetTask_612fe0(p, t, pairs_14c, -1, true); }

// 0x6141c0
void CPedGroupIntelligence::SetDefaultTask(CPed* p, CTask* t) { SetTask_612fe0(p, t, pairs_1ec, -1, false); }

// p's task: from the +0x14c pairs, else +0xc, else the default (+0x1ec) pairs
// 0x6141e0
CTask* CPedGroupIntelligence::GetTaskMain(CPed* p) {
    CTask* t = FindTask_614(pairs_14c, p);
    if (t)
        return t;
    t = FindTask_614(pairs_c, p);
    if (t)
        return t;
    return FindTask_614(pairs_1ec, p);
}

// 0x614270
CTask* CPedGroupIntelligence::GetTaskSecondary(CPed* p) { return FindTask_614(pairs_ac, p); }

// 0x6142b0
int CPedGroupIntelligence::GetTaskSecondarySlot(CPed* p) {
    return FindField8_614(pairs_ac, p);
}

// 0x6142f0
CTask* CPedGroupIntelligence::GetTaskScriptCommand(CPed* pPed) {
    CTask* pTask = NULL;
    const CPedTaskPair* pairs = pairs_14c;
    for (int i = 0; i < 8; i++) {
        if (pairs[i].ped == pPed) {
            pTask = pairs[i].task;
            break;
        }
    }
    return pTask;
}

// 0x614330
CTask* CPedGroupIntelligence::GetDefaultTask(CPed* p) {
    CPedTaskPair* pairs = pairs_1ec; // the body of GetPairTask (0x613110, another unit) with this array: the base stays in a register
    CTask* result = 0;
    for (int i = 0; i < 8; i++) {
        if (pairs[i].ped == p) {
            result = pairs[i].task;
            break;
        }
    }
    return result;
}

// p's task of t's type deleted from the +0x14c pairs, else from +0xc, else from +0xac and the default
// pairs (sic: then the +0xc result, false, is returned)
// 0x614370
bool CPedGroupIntelligence::ReportFinishedTask(CPed* p, CTask* t) {
    bool r = Func_613190(p, t, pairs_14c);
    if (!r) {
        r = Func_613190(p, t, pairs_c);
        if (!r) {
            Func_613190(p, t, pairs_ac);
            Func_613190(p, t, pairs_1ec);
        }
    }
    return r;
}

// 0x614450
void CPedGroupIntelligence::FlushTasks_614450() {
    for (int i = 0; i < 8; i++) {
        if (pairs_c[i].task) {
            delete pairs_c[i].task;
            pairs_c[i].task = 0;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (pairs_ac[i].task) {
            delete pairs_ac[i].task;
            pairs_ac[i].task = 0;
        }
    }
}

// the event, its response and the +0xc / +0xac tasks dropped when the player can command the
// group: its leader is the player, or the event's source is in a group the player leads
// 0x6144b0
void CPedGroupIntelligence::ProcessIgnorePlayerGroup() {
    if (!(FindPlayerWanted(-1)->m_Flags & 4)) // +0x1e flags
        return;
    CPedGroup* g = group;
    if (m_CurrentEvent && ((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent->GetEventType() == 0x4d)
        return;
    if (m_CurrentEvent && ((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent->GetEventType() == 0x36)
        return;
    if (g->membership.leader != FindPlayerPed(-1)) {
        if (!m_CurrentEvent)
            return;
        CEntity* src = ((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent->GetSourceEntity();
        if (!src || src->m_type != 3)
            return;
        CPedGroup* other = FindPedGroupOf((CPed*)src);
        if (!other)
            return;
        if (other->membership.leader != FindPlayerPed(-1))
            return;
    }
    if (!m_CurrentEvent)
        return;
    delete m_CurrentEvent;
    m_CurrentEvent = 0;
    if (m_EventResponseTaskAllocator)
        delete m_EventResponseTaskAllocator;
    m_EventResponseTaskAllocator = 0;
    for (int i = 0; i < 8; i++) {
        if (pairs_c[i].task)
            delete pairs_c[i].task;
        pairs_c[i].task = 0;
    }
    for (int i = 0; i < 8; i++) {
        if (pairs_ac[i].task)
            delete pairs_ac[i].task;
        pairs_ac[i].task = 0;
    }
}

// 0x6145e0
void CPedGroupIntelligence::ComputeDefaultTasks(CPed* p) {
    for (int i = 0; i < 8; i++)
        if (!p || pairs_1ec[i].ped == p) {
            if (pairs_1ec[i].task)
                delete pairs_1ec[i].task;
            pairs_1ec[i].task = 0;
        }
    defaultAllocator->AllocateDefaultTasks(group, p);
}

static inline unsigned char PedFlag484_614(CPed* p) { return (unsigned char)p->m_createdBy; }

// p's pair in pairs: the task replaced by a clone of task when the types differ (the old one deleted), a
// clone stored when it had none (what 0x612fe0 does with force clear and slot -1; the original inlines it
// at these sites except the first one)
static inline void SetTaskInline_614(CPedTaskPair* pairs, CPed* p, CTask* task) {
    for (int i = 0; i < 8; i++) {
        if (pairs[i].ped == p) {
            if (pairs[i].task) {
                CTask* old = pairs[i].task;
                int a = old->GetTaskType();
                int b = task->GetTaskType();
                if (a != b) {
                    pairs[i].task = task->Clone();
                    pairs[i].field_8 = -1;
                    if (old)
                        delete old;
                    break;
                }
            }
            if (!pairs[i].task) {
                pairs[i].task = task->Clone();
                pairs[i].field_8 = -1;
            }
            break;
        }
    }
}

// the event e's (leader entered a car as driver) response: the members enter it as passengers (a sequence
// per member when the car's mission sequence is set), the leader and the members then drive; always 0
// name: event type 0x36 = CEventLeaderEnteredCarAsDriver (RTTI class cast in the body)
// 0x614640
CTaskAllocator* ComputeResponseLeaderEnteredCarAsDriver(CEvent* e, CPedGroup* g, CPed* p) {
    (void)p;
    CPedGroupMembership* m = &g->membership;
    CPedGroupIntelligence* in = &g->intel;
    int evType = ((CEventEditableResponse*)e)->field_e;
    CVehicle* veh = (CVehicle*)((CEventLeaderEnteredCarAsDriver*)e)->m_vehicle;
    CPed* leader = m->leader;
    if (!leader || !veh)
        return 0;

    unsigned maxN = veh->m_nMaxPassengers;
    int fieldWord = in->m_iSequenceTaskID;

    // members[0..6] whose 0x484 flag is 2 first, then the others
    CPed* cand[7] = {0, 0, 0, 0, 0, 0, 0};
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (m->members[i] && PedFlag484_614(m->members[i]) == 2)
            cand[n++] = m->members[i];
    for (int i = 0; i < 7; i++)
        if (m->members[i] && PedFlag484_614(m->members[i]) != 2)
            cand[n++] = m->members[i];

    unsigned count = 0;
    CPed* prev = leader;
    for (int k = 0; k < 7; k++) {
        CPed* t = cand[k];
        if (!t)
            continue;
        if ((int)count < (int)maxN) {
            // the per-type table row for 0x5e9 events
            bool seqMode = evType == 0x5e9 && (unsigned)fieldWord < 0x40 && gSequences[fieldWord].tasks[0] != 0;
            unsigned flag = 0;
            if (m->CountFollowers() == 1 && veh->m_nVehicleType != 9 && veh->m_nVehicleSubType != 2) {
                CPed* pc = veh->m_passengers[0];
                flag = 1;
                if (pc && pc != t) {
                    bool found = false;
                    for (int i = 0; i < 7; i++)
                        if (m->members[i] == pc) {
                            found = true;
                            break;
                        }
                    if (found || m->leader == pc || (pc->m_nPedFlags & 0x20000000))
                        flag = 0;
                }
            }
            if (seqMode) {
                CTaskComplexSequence seq; // the temp sequence of the original
                seq.AddTask(new CTaskComplexEnterCarAsPassengerWait(veh, prev, flag != 0, 6));
                seq.AddTask(new CTaskComplexUseSequence(fieldWord));
                CTaskSimpleNone none; // the temp of the original (its ctor and dtor are inlined around the call)
                in->SetTask_612fe0(t, (CTask*)&seq, in->pairs_c, -1, false);
            } else {
                CTaskComplexEnterCarAsPassengerWait wait(veh, prev, flag != 0, 6);
                {
                    CTaskSimpleNone none;
                    SetTaskInline_614(in->pairs_c, t, &wait);
                }
                if ((t->m_nThirdPedFlags & 0x2000000) == 0) {
                    t->m_nThirdPedFlags |= 0x2000000;
                    CTaskComplexSequence seq2;
                    seq2.AddTask(new CTaskSimpleCarDrive(veh, 0, 1));
                    // then t's default task: the sequence drives first, the old default follows
                    CTask* oldDefault = FindTask_614(in->pairs_1ec, t);
                    if (oldDefault)
                        seq2.AddTask(oldDefault->Clone());
                    SetTaskInline_614(in->pairs_1ec, t, &seq2);
                }
            }
            count++;
            prev = t;
        } else {
            // the count is full: the member's +0xc pair is cleared out of the way
            CTaskComplexLeaveAnyCar leave(0, true, false);
            {
                CTaskSimpleNone none;
                SetTaskInline_614(in->pairs_c, t, &leave);
            }
        }
    }

    // the leader's own response: its default task drives, then the old default
    if (!leader->IsPlayer() && (leader->m_nThirdPedFlags & 0x2000000) == 0) {
        leader->m_nThirdPedFlags |= 0x2000000;
        CTaskComplexSequence seq3;
        seq3.AddTask(new CTaskSimpleCarDrive(veh, 0, 1));
        CTask* oldDefault = FindTask_614(in->pairs_1ec, leader);
        if (oldDefault)
            seq3.AddTask(oldDefault->Clone());
        SetTaskInline_614(in->pairs_1ec, leader, &seq3);
    }
    return 0;
}
