// Boundary: unproven: one object by the units.txt row 0x614eb0-0x617381 (no split evidence). Theme: group event
// responses (members leaving vehicles, gather and formation commands, the CPedGroup / CPedGroupMembership
// methods they call: CFormation, CPedGroupMembership and CPedGroup, no single dominant class).
#include "Common.h"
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
#include "Formation.h"
#include "PedList.h"
#include "TaskAllocator.h"
#include "events/EventClasses.h"

int RandomRange(int lo, int hi); // 0x407320
extern const int gSmartFleeEntityFleeTime;             // 0x8ba7a4
extern const int gSmartFleeEntityPosCheckPeriod;             // 0x8ba7a8
extern float gSmartFleeEntityPosChangeThreshold;           // 0x9484d4
CTask* ComputeEventResponseTask(CPed* ped, CEvent* e); // 0x4ce1c0

static const CVector& GroupPedPosition_6159(CPed* ped) {
    return ped->m_matrix ? ped->m_matrix->pos : *ped->m_placement.GetPos();
}

// the members leave their vehicles (the leader's, or the one of their enter task): bikes and the
// like (handling class 0xf / 0x10) by waiting as passenger, others by leaving with a delay of
// 500 ms per member; with the vehicle's fx still playing they then flee from it
// This unit inlines the ctor (0x422340 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexLeaveAnyCar::CTaskComplexLeaveAnyCar(int delay, bool a, bool b) : m_nDelayTime(delay), m_sensibleLeaveCar(a), m_forceGetOut(b) {}

// 0x614eb0
CTaskAllocator* Func_614eb0(CEvent* e, CPedGroup* group, CPed*) {
    CPedGroupIntelligence* intel = &group->intel;
    CPed** slot = group->membership.members;
    for (int delay = 0; delay < 3500; delay += 500, slot++) {
        CPed* m = *slot;
        if (!m)
            continue;
        CVehicle* v = m->m_pVehicle;
        if (!v || !(m->m_nPedFlags & 0x100) || v != group->membership.leader->m_pVehicle) {
            CTask* t = m->GetIntelligence()->FindTaskInAnySlot(0x2ce);
            if (!t || !(v = ((CTaskComplexEnterCarAsPassengerWait*)t)->m_Car) /* 0x2ce */) {
                t = m->GetIntelligence()->FindTaskInAnySlot(0x2bc);
                if (!t)
                    continue;
                v = ((CTaskComplexEnterCar*)t)->m_Car; // 0x2bc: as passenger
            }
        }
        if (!v)
            continue;
        int cls = v->m_pHandlingData[0xde] + 88;
        if (cls == 0x67 || cls == 0x68) {
            if (v->m_pFireParticle && !v->m_pFireParticle->GetPlayStatus()) {
                CTaskComplexSequence seq;
                seq.AddTask(new CTaskComplexLeaveCarAsPassengerWait(v));
                seq.AddTask(new CTaskComplexSmartFleeEntity((CEntity*)v, 0, 15.0f, gSmartFleeEntityFleeTime, gSmartFleeEntityPosCheckPeriod, gSmartFleeEntityPosChangeThreshold));
                CTaskSimpleNone unused;
                intel->SetTask_612fe0(m, &seq, intel->pairs_c, -1, false);
            } else {
                CTaskComplexLeaveCarAsPassengerWait task(v);
                CTaskSimpleNone unused;
                intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
            }
        } else if (v->m_pFireParticle && !v->m_pFireParticle->GetPlayStatus()) {
            int d = RandomRange(-250, 250) + delay + 500;
            CTaskComplexSequence seq;
            seq.AddTask(new CTaskComplexLeaveCar(v, 0, d, 0, 0));
            seq.AddTask(new CTaskComplexSmartFleeEntity((CEntity*)v, 0, 15.0f, gSmartFleeEntityFleeTime, gSmartFleeEntityPosCheckPeriod, gSmartFleeEntityPosChangeThreshold));
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(m, &seq, intel->pairs_c, -1, false);
        } else {
            float f = (float)((unsigned short)rand() * 3.0517578125e-05);
            CTaskComplexLeaveCar task(v, 0, delay - (int)(f * -500.0) + 250, 0, 0);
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
        if ((m->m_nPedFlags & 0x100) && m->m_pVehicle) {
            CTaskComplexLeaveCar task(m->m_pVehicle, 0, delay, 1, 0);
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
            continue;
        }
        CTask* t = m->GetIntelligence()->FindTaskInAnySlot(0x2ce);
        CVehicle* v;
        if (!t || !(v = ((CTaskComplexEnterCarAsPassengerWait*)t)->m_Car)) {
            t = m->GetIntelligence()->FindTaskInAnySlot(0x2bc);
            if (!t || !(v = ((CTaskComplexEnterCar*)t)->m_Car))
                continue;
        }
        float f = (float)((unsigned short)rand() * 3.0517578125e-05);
        CTaskComplexLeaveCar task((CVehicle*)(intptr_t)v, 0, delay - (int)(f * -500.0) + 250, 0, 0);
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
        if (!m || (m->m_nPedFlags & 0x100))
            continue;
        CTaskSimpleWaitUntilLeaderAreaCodesMatch task(leader);
        if (task.ProcessPed(m)) {
            m->m_flags |= 1;
        } else {
            m->GetIntelligence()->FlushImmediately(true);
            CTaskSimpleNone unused;
            intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
        }
    }
    return 0;
}

// the event's ped (+0xc), when a member: leaves any car, joins (0x689fa0) and, in the player's group,
// goes to the player
// 0x6155a0
CTaskAllocator* Func_6155a0(CEvent* e, CPedGroup* group, CPed*) {
    CPedGroupIntelligence* intel = &group->intel;
    CPed* p = (CPed*)((CEventNewGangMember*)e)->m_member;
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
        CTaskComplexSmartFleeEntity task((CEntity*)target, 0, 6e+01f, 10000, gSmartFleeEntityPosCheckPeriod, gSmartFleeEntityPosChangeThreshold);
        CTaskSimpleNone unused;
        intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
    }
    return 0;
}

// the follower nearest to target walks alongside it; the group remembers target (+0x0)
// 0x6165d0
CTaskAllocator* Func_6165d0(CPedGroup* group, CEntity* target) {
    if (!target)
        return 0;
    float best = 999999.0f;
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
        CTaskComplexWalkAlongsidePed task((CPed*)target, 10.0f);
        CTaskSimpleNone unused;
        group->intel.SetTask_612fe0(found, &task, group->intel.pairs_c, -1, false);
        group->field_0 = (CPed*)target;
    }
    return 0;
}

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
            ((CEventEditableResponse*)c)->ComputeResponseTaskType(m, 1);
        }
        CTask* t = ComputeEventResponseTask(m, c);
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

// the members (those 0x61e0c0 gives no vehicle) are spread over points around p or p's vehicle
// (0x6c8750 / 0x6c85e0) and walk there
// 0x616820
void CPedGroup::PlayerGaveCommand_Gather(CPed* p) {
    CPedGroupMembership* m = &membership;
    CPedGroupIntelligence* in = &intel;
    CPedList list;
    list.BuildListFromGroup_NotInCar_NoLeader(m);
    if (p->GetIntelligence()->IsInACarOrEnteringOne() && p->m_pVehicle)
        CFormation::GenerateGatherDestinations_AroundCar(&list, (CEntity*)(intptr_t)p->m_pVehicle);
    else
        CFormation::GenerateGatherDestinations(&list, p);
    CFormation::DistributeDestinations(&list);
    for (int i = 0; i < list.count; i++) {
        CPed* q = list.peds[i];
        CVector pt;
        if (CFormation::ReturnDestinationForPed(q, &pt)) {
            CTaskSimpleGoToPoint task(7, &pt, 2.0f, true, false);
            CTaskSimpleNone unused;
            in->SetTask_612fe0(q, &task, in->pairs_c, -1, false);
        }
    }
}

// the largest distance of a follower from the leader
// 0x616a20
float CPedGroup::FindDistanceToFurthestMember() {
    float best = 0.0f;
    CPed* l = membership.leader;
    if (!l)
        return best;
    for (int i = 0; i < 7; i++) {
        CPed* m = membership.members[i];
        if (!m)
            continue;
        CVector* pos = m->m_matrix ? &m->m_matrix->pos : (CVector*)&m->m_placement;
        CVector* lp = l->GetPosition();
        float dx = pos->x - lp->x;
        float dy = pos->y - lp->y;
        float dz = pos->z - lp->z;
        float d = sqrt(dy * dy + dx * dx + dz * dz);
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

// a player command to the group: 0 attack the target (+0x18), 2 seek the player (0x615730)
// 0x617090
CTaskAllocator* Func_617090(CEvent* e, CPedGroup* group, CPed* p) {
    CEventPlayerCommandToGroup* c = (CEventPlayerCommandToGroup*)e;
    CPed* target = c->field_18;
    switch (c->field_14) {
        case 2:
            return Func_615730(e, group, p);
        case 0:
            if (target) {
                int idx = -1;
                CPedGroup* tg = FindPedGroupOf(target);
                if (tg)
                    idx = GetPedGroupIndex(tg);
                return new CTaskAllocatorPlayerCommandAttack(target, idx, target->m_pedType);
            }
            break;
    }
    return 0;
}

// a damage-like event from a ped (+0x28 slot entity, response 0x5e1): flee from it
// 0x617150
CTaskAllocator* ComputeResponseDanger(CEvent* e, CPedGroup* group, CPed* p) {
    CEntity* src = e->GetSourceEntity();
    if (!src || src->m_type != 3)
        return 0;
    CTaskAllocator* task = 0;
    switch (((CEventEditableResponse*)e)->field_e) {
    case 0x5e1:
        task = Func_615e70(group, (CPed*)src, p, 0);
        break;
    }
    return task;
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
CTaskAllocator* Func_617280(CPedGroup* group, CPed* target, CPed* p, int unused) { // the callers (0x617c5f, 0x617d2c) push a 4th argument (1)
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
        CTaskComplexKillPedOnFoot task(target, -1, 0, 0, 0, 1);
        CTaskSimpleNone unused;
        intel->SetTask_612fe0(m, &task, intel->pairs_c, -1, false);
    }
    return 0;
}
