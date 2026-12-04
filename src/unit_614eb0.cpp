// Group event responses in the 0x614eb0–0x617381 range.
#include "PedGroup.h"
#include "Ped.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
#include <stdlib.h>
#include <math.h>
#include "PedIntelligence.h"
#include "Vehicle.h"
#include "Fx.h"
#include "Unk_6c7ba2.h"
#include "TaskAllocator.h"
#include "events/EventClasses.h"

static const CVector& GroupPedPosition_6159(CPed* ped) {
    return ped->m_matrix ? ped->m_matrix->pos : *(CVector*)&ped->m_placement;
}

int RandomRange(int lo, int hi); // 0x407320
extern int g_8ba7a4;             // 0x8ba7a4
extern int g_8ba7a8;             // 0x8ba7a8
extern float g_9484d4;           // 0x9484d4
extern float g_8a250c;           // 0x8a250c
// the members leave their vehicles (the leader's, or the one of their enter task): bikes and the
// like (handling class 0xf / 0x10) by waiting as passenger, others by leaving with a delay of
// 500 ms per member; with the vehicle's fx still playing they then flee from it
// 0x614eb0
CTaskAllocator* Func_614eb0(CEvent* e, CPedGroup* group, CPed*) {
    CPedGroupIntelligence* intel = &group->intel;
    CPed** slot = group->membership.members;
    for (int delay = 0; delay < 3500; delay += 500, slot++) {
        CPed* m = *slot;
        if (!m)
            continue;
        CVehicle* v = (CVehicle*)m->field_58c;
        if (!v || !(m->field_46c & 0x100) || v != (CVehicle*)group->membership.leader->field_58c) {
            CTask* t = m->GetIntelligence()->Func_61d280(0x2ce);
            if (!t || !(v = (CVehicle*)((CTaskComplexEnterCarAsPassengerWait*)t)->field_c) /* 0x2ce */) {
                t = m->GetIntelligence()->Func_61d280(0x2bc);
                if (!t)
                    continue;
                v = (CVehicle*)((CTaskComplexEnterCar*)t)->field_c; // 0x2bc: as passenger
            }
        }
        if (!v)
            continue;
        int cls = v->m_pHandlingData[0xde] + 0x58;
        if (cls == 0x67 || cls == 0x68) {
            if (v->m_pFireParticle && !v->m_pFireParticle->GetPlayStatus()) {
                CTaskComplexSequence seq;
                seq.AddTask(new CTaskComplexLeaveCarAsPassengerWait((CReferenced*)v));
                seq.AddTask(new CTaskComplexSmartFleeEntity((CReferenced*)v, 0, g_8a250c, g_8ba7a4, g_8ba7a8, g_9484d4));
                CTaskSimpleNone unused;
                intel->SetTask_612fe0(m, &seq, intel->pairs_c, -1, false);
            } else {
                CTaskComplexLeaveCarAsPassengerWait task((CReferenced*)v);
                CTaskSimpleNone unused;
                intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
            }
        } else if (v->m_pFireParticle && !v->m_pFireParticle->GetPlayStatus()) {
            int d = RandomRange(-250, 250) + delay + 500;
            CTaskComplexSequence seq;
            seq.AddTask(new CTaskComplexLeaveCar((intptr_t)v, 0, d, 0, 0));
            seq.AddTask(new CTaskComplexSmartFleeEntity((CReferenced*)v, 0, g_8a250c, g_8ba7a4, g_8ba7a8, g_9484d4));
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(m, &seq, intel->pairs_c, -1, false);
        } else {
            float f = (float)((unsigned short)rand() * 3.0517578125e-05);
            CTaskComplexLeaveCar task((intptr_t)v, 0, delay - (int)(f * -500.0) + 250, 0, 0);
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
        }
    }
    return 0;
}

// the members leave their vehicles: theirs at once, or the one of their enter task after 250 ms
// plus a random up to 500 ms and 500 ms per member
// 0x6152d0
CTaskAllocator* Func_6152d0(CEvent* e, CPedGroup* group, CPed*) {
    CPedGroupIntelligence* intel = &group->intel;
    CPed** slot = group->membership.members;
    for (int delay = 0; delay < 3500; delay += 500, slot++) {
        CPed* m = *slot;
        if (!m)
            continue;
        if ((m->field_46c & 0x100) && m->field_58c) {
            CTaskComplexLeaveCar task(((intptr_t)m->field_58c), 0, delay, 1, 0);
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
            continue;
        }
        CTask* t = m->GetIntelligence()->Func_61d280(0x2ce);
        int v;
        if (!t || !(v = (int)((CTaskComplexEnterCarAsPassengerWait*)t)->field_c)) {
            t = m->GetIntelligence()->Func_61d280(0x2bc);
            if (!t || !(v = (int)((CTaskComplexEnterCar*)t)->field_c))
                continue;
        }
        float f = (float)((unsigned short)rand() * 3.0517578125e-05);
        CTaskComplexLeaveCar task(v, 0, delay - (int)(f * -500.0) + 250, 0, 0);
        CTaskSimpleNone unused;
        intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
    }
    return 0;
}

// the followers on foot wait until their area code is the leader's (or are flagged when it is)
// 0x615490
CTaskAllocator* Func_615490(CEvent* e, CPedGroup* group, CPed*) {
    CPedGroupIntelligence* intel = &group->intel;
    CPed* leader = group->membership.leader;
    if (!leader)
        return 0;
    for (int i = 0; i < 7; i++) {
        CPed* m = group->membership.members[i];
        if (!m || (m->field_46c & 0x100))
            continue;
        CTaskSimpleWaitUntilLeaderAreaCodesMatch task(leader);
        if (task.ProcessPed(m)) {
            m->m_flags |= 1;
        } else {
            m->GetIntelligence()->Func_61da30(true);
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
        }
    }
    return 0;
}

char* FindPlayerPed(int player); // 0x560ee0
// the event's ped (+0xc), when a member: leaves any car, joins (0x689fa0) and, in the player's group,
// goes to the player
// 0x6155a0
CTaskAllocator* Func_6155a0(CEvent* e, CPedGroup* group, CPed*) {
    CPedGroupIntelligence* intel = &group->intel;
    CPed* p = (CPed*)((CEventNewGangMember*)e)->field_c;
    if (!p)
        return 0;
    int i;
    for (i = 0; i < 7; i++)
        if (group->membership.members[i] == p)
            break;
    if (i == 7 && group->membership.leader != p)
        return 0;
    CTaskComplexSequence seq;
    seq.AddTask(new CTaskComplexLeaveAnyCar(0, false, true));
    seq.AddTask(new CTaskComplexGangJoinRespond(1));
    if (group->membership.leader == (CPed*)FindPlayerPed(0)) {
        CPed* player = (CPed*)FindPlayerPed(0);
        CVector* pos = player->m_matrix ? &player->m_matrix->pos : (CVector*)&player->m_placement;
        seq.AddTask(new CTaskSimpleGoToPoint(6, pos, 3.0f, true, false));
    }
    CTaskSimpleNone unused;
    intel->SetTask_612fe0(p, &seq, intel->pairs_c, -1, false);
    return 0;
}

// every follower seeks p (50 s, retarget each 1 s, radius 7.5); the original also builds an unused
// CTaskSimpleNone each time (sic)
// 0x615730
CTaskAllocator* Func_615730(CEvent* e, CPedGroup* group, CPed* p) {
    CPedGroupIntelligence* intel = &group->intel;
    for (int i = 0; i < 7; ++i) {
        CPed* member = group->membership.members[i];
        if (member) {
            CTaskComplexSeekEntityStandard task(p, 50000, 1000, 7.5f, 2.0f, 2.0f, true, true);
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(member, &task, intel->pairs_c, -1, false);
        }
    }
    return 0;
}

// 0x615940
CTaskAllocator* Func_615940(CPedGroup* group, CPed* target, CPed*, int time, int variation) {
    CPed* leader = group->membership.leader;
    if (!target || !leader)
        return 0;
    const CVector& lead = GroupPedPosition_6159(leader);
    const CVector& other = GroupPedPosition_6159(target);
    float dx = other.x - lead.x;
    float dy = other.y - lead.y;
    float dz = other.z - lead.z;
    float distanceSquared = dy * dy + dx * dx + dz * dz;
    if (distanceSquared > 64.0f)
        return 0;

    for (int i = 0; i < 8; ++i) {
        CPed* member = i < 7 ? group->membership.members[i] : group->membership.leader;
        if (!member)
            continue;
        float random = (float)((unsigned short)rand() * 0.000030517578125);
        int duration = (int)(random * (variation * 2)) - variation + time;
        CTaskComplexStareAtPed task(group, target, duration);
        CTaskSimpleNone unused;
        group->intel.SetTask_612fe0(member, &task, group->intel.pairs_c, -1, false);
    }
    return 0;
}

extern float g_8a3258; // 0x8a3258
extern float g_8b7340; // 0x8b7340
// every member (leader too) flees from target when the leader is near it
// 0x615e70
CTaskAllocator* Func_615e70(CPedGroup* group, CPed* target, CPed*, int) {
    if (!target)
        return 0;
    CPedGroupIntelligence* intel = &group->intel;
    CPed* leader = group->membership.leader;
    if (!leader)
        return 0;
    const CVector& a = GroupPedPosition_6159(leader);
    const CVector& b = GroupPedPosition_6159(target);
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float dz = b.z - a.z;
    if (dy * dy + dx * dx + dz * dz > 64.0f)
        return 0;
    CPed** slot = group->membership.members;
    for (int i = 8; i; i--, slot++) {
        CPed* m = *slot;
        if (!m)
            continue;
        rand(); // sic: unused
        CTaskComplexSmartFleeEntity task((CReferenced*)target, 0, 6e+01f, 10000, g_8ba7a8, g_9484d4);
        CTaskSimpleNone unused;
        intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
    }
    return 0;
}

extern float g_8a4448; // 0x8a4448
extern float g_8a1f80; // 0x8a1f80
// the follower nearest to target walks alongside it; the group remembers target (+0x0)
// 0x6165d0
CTaskAllocator* Func_6165d0(CPedGroup* group, CEntity* target) {
    if (!target)
        return 0;
    float best = g_8a4448;
    CPed* found = 0;
    CPed** slot = group->membership.members;
    for (int i = 7; i; i--, slot++) {
        CPed* m = *slot;
        if (!m)
            continue;
        CVector* pos = m->m_matrix ? &m->m_matrix->pos : (CVector*)&m->m_placement;
        CVector* t = target->GetPosition();
        float dx = t->x - pos->x;
        float dy = t->y - pos->y;
        float dz = t->z - pos->z;
        float d = dy * dy + dx * dx + dz * dz;
        if (best > d) {
            best = d;
            found = m;
        }
    }
    if (found) {
        CTaskComplexWalkAlongsidePed task((CReferenced*)target, g_8a1f80);
        CTaskSimpleNone unused;
        group->intel.SetTask_612fe0(found, &task, group->intel.pairs_c, -1, false);
        group->field_0 = (intptr_t)target;
    }
    return 0;
}

CTask* ComputeResponseTask_4ce1c0(char* ped, CEvent* e); // 0x4ce1c0
// each living member responds to a copy of the event on its own
// 0x616720
CTaskAllocator* Func_616720(CEvent* e, CPedGroup* group, CPed*) {
    CPedGroupIntelligence* intel = &group->intel;
    CEvent* c = e->Clone();
    CPed** slot = group->membership.members;
    for (int i = 8; i; i--, slot++) {
        CPed* m = *slot;
        if (!m || !m->IsAlive())
            continue;
        if (c->HasEditableResponse()) {
            ((CEventEditableResponse*)c)->field_e = 200;
            ((CEventEditableResponse*)c)->Func_4bd470(m, 1);
        }
        CTask* t = ComputeResponseTask_4ce1c0((char*)m, c);
        if (t) {
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(m, t, intel->pairs_c, -1, false);
            delete t;
        }
    }
    if (c)
        delete c;
    return 0;
}

void Func_6c8750(CUnk_6c7ba2_4* list, int vehicle); // 0x6c8750
void Func_6c85e0(CUnk_6c7ba2_4* list, CPed* p);     // 0x6c85e0
void Func_6c8ad0(CUnk_6c7ba2_4* list);              // 0x6c8ad0
bool Func_6c7ef0(CPed* p, CVector* out);            // 0x6c7ef0
extern float g_8a37f8;                              // 0x8a37f8
// the members (those 0x61e0c0 gives no vehicle) are spread over points around p or p's vehicle
// (0x6c8750 / 0x6c85e0) and walk there
// 0x616820
void CPedGroup::Func_616820(CPed* p) {
    CPedGroupMembership* m = &membership;
    CPedGroupIntelligence* in = &intel;
    CUnk_6c7ba2_4 list;
    list.Func_6c7cd0();
    list.Func_6c8230(m);
    if (p->GetIntelligence()->Func_61e0c0() && p->field_58c)
        Func_6c8750(&list, ((intptr_t)p->field_58c));
    else
        Func_6c85e0(&list, p);
    Func_6c8ad0(&list);
    for (int i = 0; i < list.count; i++) {
        CPed* q = list.peds[i];
        CVector pt;
        if (Func_6c7ef0(q, &pt)) {
            CTaskSimpleGoToPoint task(7, &pt, g_8a37f8, true, false);
            CTaskSimpleNone unused;
            in->SetTask_612fe0(q, &task, in->pairs_c, -1, false);
        }
    }
}

// the largest distance of a follower from the leader
// 0x616a20
float CPedGroupMembership::Func_616a20() {
    float best = 0.0f;
    CPed* l = leader;
    if (!l)
        return best;
    for (int i = 0; i < 7; i++) {
        CPed* m = members[i];
        if (!m)
            continue;
        CVector* pos = m->m_matrix ? &m->m_matrix->pos : (CVector*)&m->m_placement;
        CVector* lp = l->GetPosition();
        float dx = pos->x - lp->x;
        float dy = pos->y - lp->y;
        float dz = pos->z - lp->z;
        float d = (float)sqrt(dy * dy + dx * dx + dz * dz);
        if (!(d < best))
            best = d;
    }
    return best;
}

// 0x616bb0
CPedGroupMembership* CPedGroupMembership::CopyFrom_616bb0(const CPedGroupMembership& o) {
    Assign_613b80(o);
    return this;
}

// the followers removed (with keepMission, not the mission peds)
// 0x616c90
void CPedGroupMembership::RemoveFollowers_616c90(bool keepMission) {
    for (int i = 0; i < 8; i++) {
        CPed* m = members[i];
        if (m && i != 7 && (!keepMission || m->m_createdBy != 2))
            RemoveMember(i);
    }
}

// up to n followers removed (not the mission peds)
// 0x616ce0
void CPedGroupMembership::RemoveFollowers_616ce0(int n) {
    for (int i = 0; i < 7; i++) {
        CPed* m = members[i];
        if (m && n > 0 && m->m_createdBy != 2) {
            RemoveMember(i);
            n--;
        }
    }
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
// a player command to the group: 0 attack the target (+0x18), 2 seek the player (0x615730)
// 0x617090
CTaskAllocator* Func_617090(CEvent* e, CPedGroup* group, CPed* p) {
    CEventPlayerCommandToGroup* c = (CEventPlayerCommandToGroup*)e;
    CPed* target = (CPed*)c->field_18;
    switch (c->field_14) {
        case 2:
            return Func_615730(e, group, p);
        case 0:
            if (target) {
                int idx = -1;
                CPedGroup* tg = FindPedGroupOf(target);
                if (tg)
                    idx = GetPedGroupIndex(tg);
                // new CTaskAllocatorPlayerCommandAttack(target, idx, target->m_pedType) (0x6c9e50; the class
                // is only declared in unit_6c9550.cpp)
                gta_missing_at(0x6170fe, "CTaskAllocatorPlayerCommandAttack");
            }
            break;
    }
    return 0;
}

// a damage-like event from a ped (+0x28 slot entity, response 0x5e1): flee from it
// 0x617150
CTaskAllocator* Func_617150(CEvent* e, CPedGroup* group, CPed* p) {
    CEntity* src = (CEntity*)e->GetSourceEntity();
    if (src && (src->m_type & 7) == 3 && ((CEventEditableResponse*)e)->field_e == 0x5e1)
        return Func_615e70(group, (CPed*)src, p, 0);
    return 0;
}

// attack target (kill threats, random per member unless +0x2d0) when the group can, else flee
// 0x6171a0
CTaskAllocator* Func_6171a0(CPedGroup* group, CPed* target, CPed* p, int) {
    if (Func_6135b0(group, target)) {
        if (!group->field_2d0)
            return new CTaskAllocatorKillThreatsBasicRandomGroup(target);
        return new CTaskAllocatorKillThreatsBasic(target);
    }
    return Func_615e70(group, target, p, 0);
}

// every member kills target on foot when the group can, else they flee
// 0x617280
CTaskAllocator* Func_617280(CPedGroup* group, CPed* target, CPed* p) {
    if (!target)
        return 0;
    if (!Func_6135b0(group, target))
        return Func_615e70(group, target, p, 0);
    CPedGroupIntelligence* intel = &group->intel;
    CPed** slot = group->membership.members;
    for (int i = 8; i; i--, slot++) {
        CPed* m = *slot;
        if (!m)
            continue;
        CTaskComplexKillPedOnFoot task((CReferenced*)target, -1, 0, 0, 0, 1);
        CTaskSimpleNone unused;
        intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
    }
    return 0;
}
