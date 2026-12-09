// units.txt row 0x614135-0x614eb0: ped group intelligence (group + 0x30), see include/PedGroup.h.
#include "Common.h"
#include "Wanted.h"
#include "PedGroup.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Task.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroupDefaultTaskAllocator.h"
#include "TaskAllocator.h" // complete type: delete of a CTaskAllocator* is the virtual deleting dtor, not a direct operator delete
#include "DataGlobalsC.h"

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
CTask* CPedGroupIntelligence::Func_614270(CPed* p) { return FindTask_614(pairs_ac, p); }

// 0x6142b0
int CPedGroupIntelligence::GetTaskSecondarySlot(CPed* p) {
    return FindField8_614(pairs_ac, p);
}

// 0x6142f0
CTask* CPedGroupIntelligence::GetTaskScriptCommand(CPed* p) {
    for (int i = 0; i < 8; i++)
        if (pairs_14c[i].ped == p)
            return pairs_14c[i].task;
    return 0;
}

// 0x614330
CTask* CPedGroupIntelligence::GetDefaultTask(CPed* p) {
    for (int i = 0; i < 8; i++)
        if (pairs_1ec[i].ped == p)
            return pairs_1ec[i].task;
    return 0;
}

// p's task of t's type deleted from the +0x14c pairs, else from +0xc, else from +0xac and the default
// pairs (sic: then the +0xc result, false, is returned)
// 0x614370
bool CPedGroupIntelligence::Func_614370(CPed* p, CTask* t) {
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
    if (m_CurrentEvent && (((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent)->GetEventType() == 0x4d)
        return;
    if (m_CurrentEvent && (((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent)->GetEventType() == 0x36)
        return;
    if (g->membership.leader != FindPlayerPed(-1)) {
        if (!m_CurrentEvent)
            return;
        CEntity* src = (((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent)->GetSourceEntity();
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

// draft stand-ins for the original's thiscall callees (ecx = this): free functions until their classes are named
int CountFollowers(void* self);                                                          // 0x6121a0 (CountFollowers, stand-in)
int Vcall_614(void* obj, int slot);                                                       // virtual call at slot*4 of obj (stand-in)
void Vcall_614_void(void* obj, int slot, int arg);                                        // virtual call, one int argument (stand-in)

static inline unsigned char PedFlag484_614(CPed* p) { return (unsigned char)p->m_createdBy; }

// the event e's task allocator for group g, from its source ped and the members
// 0x614640
CTaskAllocator* Func_614640(CEvent* e, CPedGroup* g, CPed* p) {
    (void)p;
    CPedGroupMembership* m = &g->membership;
    CPedGroupIntelligence* in = &g->intel;
    int evType = ((CEventEditableResponse*)e)->field_e;
    CPed* src = (CPed*)((CEventLeaderEnteredCarAsDriver*)e)->m_vehicle;
    CPed* leader = m->leader;
    if (!leader || !src)
        return 0;

    unsigned maxN = PedFlag484_614(src);
    int fieldWord = in->field_29c;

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
            if (evType == 0x5e9 && (unsigned)fieldWord < 0x40 && gSequences[fieldWord].tasks[0] != 0) {
                unsigned flag = 0;
                if (m->CountFollowers() == 1 && ((intptr_t)src->m_VehDeadInFrontOf) != 9 && src->field_594 != 2) {
                    CPed* pc = src->field_464;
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
                CTaskComplexSequence seq; // the temp sequence of the original
                seq.AddTask(new CTaskComplexEnterCarAsPassengerWait((CVehicle*)src, prev, flag != 0, 6));
                seq.AddTask(new CTaskComplexUseSequence(fieldWord));
                CTaskSimpleNone none; // the temp of the original (its ctor and dtor are inlined around the call)
                in->SetTask_612fe0(t, (CTask*)&seq, in->pairs_c, -1, false);
                count++;
                prev = t;
            } else {
                unsigned flag = 0;
                if (m->CountFollowers() == 1 && ((intptr_t)src->m_VehDeadInFrontOf) != 9 && src->field_594 != 2) {
                    CPed* pc = src->field_464;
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
                CTaskComplexEnterCarAsPassengerWait wait((CVehicle*)src, prev, flag != 0, 6);
                {
                CTaskSimpleNone none;
                // the matching pair of the +0xc list: its task replaced when the response differs
                for (int i = 0; i < 8; i++) {
                    if (in->pairs_c[i].ped == t) {
                        if (in->pairs_c[i].task) {
                            CTask* old = in->pairs_c[i].task;
                            int a = old->GetTaskType();
                            int b = wait.GetTaskType();
                            if (a != b) {
                                in->pairs_c[i].task = wait.Clone();
                                in->pairs_c[i].field_8 = -1;
                                if (old)
                                    delete old;
                                break;
                            }
                        }
                        if (!in->pairs_c[i].task) {
                            in->pairs_c[i].task = wait.Clone();
                            in->pairs_c[i].field_8 = -1;
                        }
                        break;
                    }
                }
                }
                if ((t->m_nThirdPedFlags & 0x2000000) == 0) {
                    t->m_nThirdPedFlags |= 0x2000000;
                    CTaskComplexSequence seq2;
                    seq2.AddTask(new CTaskSimpleCarDrive((CVehicle*)src, 0, 1));
                    // the +0x1ec default pair of t: its task replaced when the response differs
                    for (int i = 0; i < 8; i++) {
                        if (in->pairs_1ec[i].ped == t) {
                            if (in->pairs_1ec[i].task) {
                                int a = in->pairs_1ec[i].task->GetTaskType();
                                (void)a;
                            }
                            break;
                        }
                    }
                }
                count++;
                prev = t;
            }
        } else {
            // the count is full: the member's +0xc pair is cleared out of the way
            CTaskComplexLeaveAnyCar leave(0, true, false);
            {
                CTaskSimpleNone none;
                for (int i = 0; i < 8; i++) {
                    if (in->pairs_c[i].ped == t) {
                        if (in->pairs_c[i].task) {
                            CTask* old = in->pairs_c[i].task;
                            if (old->GetTaskType() != leave.GetTaskType()) {
                                in->pairs_c[i].task = leave.Clone();
                                in->pairs_c[i].field_8 = -1;
                                if (old)
                                    delete old;
                                break;
                            }
                        }
                        if (!in->pairs_c[i].task) {
                            in->pairs_c[i].task = leave.Clone();
                            in->pairs_c[i].field_8 = -1;
                        }
                        break;
                    }
                }
            }
        }
    }

    // the leader's own response, when the group is not held by the player's command
    if (!leader->IsPlayer() && (leader->m_nThirdPedFlags & 0x2000000) == 0) {
        leader->m_nThirdPedFlags |= 0x2000000;
        CTaskComplexSequence seq3;
        seq3.AddTask(new CTaskSimpleCarDrive((CVehicle*)src, 0, 1));
    }
    return 0;
}
