// units.txt row 0x614135-0x614eb0: ped group intelligence (group + 0x30), see include/PedGroup.h.
#include "PedGroup.h"
#include "Ped.h"
#include "Task.h"
#include "events/EventClasses.h"

char* FindPlayerPed(int player); // 0x560ee0 the player's ped (-1: the current player)
char* FindPlayerWanted(int i); // 0x560f00 (+0x1e flags)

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
CTask* CPedGroupIntelligence::Func_6141e0(CPed* p) {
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
int CPedGroupIntelligence::Func_6142b0(CPed* p) {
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
void CPedGroupIntelligence::Func_6144b0() {
    if (!(FindPlayerWanted(-1)[0x1e] & 4))
        return;
    CPedGroup* g = group;
    if (field_4 && ((CEvent*)((CEventGroupEvent*)field_4)->field_10)->GetEventType() == 0x4d)
        return;
    if (field_4 && ((CEvent*)((CEventGroupEvent*)field_4)->field_10)->GetEventType() == 0x36)
        return;
    if ((char*)g->membership.leader != FindPlayerPed(-1)) {
        if (!field_4)
            return;
        CEntity* src = (CEntity*)((CEvent*)((CEventGroupEvent*)field_4)->field_10)->Vfunc10();
        if (!src || src->m_type != 3)
            return;
        CPedGroup* other = FindPedGroupOf((CPed*)src);
        if (!other)
            return;
        if ((char*)other->membership.leader != FindPlayerPed(-1))
            return;
    }
    if (!field_4)
        return;
    delete field_4;
    field_4 = 0;
    if (field_294)
        delete field_294;
    field_294 = 0;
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

#include "PedGroupDefaultTaskAllocator.h"
// 0x6145e0
void CPedGroupIntelligence::Func_6145e0(CPed* p) {
    for (int i = 0; i < 8; i++)
        if (!p || pairs_1ec[i].ped == p) {
            if (pairs_1ec[i].task)
                delete pairs_1ec[i].task;
            pairs_1ec[i].task = 0;
        }
    defaultAllocator->Vfunc0((int)group, (int)p);
}
