// Boundary: unproven: one object by the 0x611790-0x614135 (no split evidence). Theme: ped group task
// allocation (CPedGroupIntelligence, the default task allocators, CPedGroupMembership) with the group events and
// tasks they hand out; dominant class CPedGroupIntelligence by function count.
// 0x611790-0x614135: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from these
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#include "Radar.h"
#include "CarEnterExit.h"
#include "events/EventClasses.h"
#include "DataGlobals.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "TaskAllocator.h"
#include "PedGroupDefaultTaskAllocator.h"
#include "EventEditableResponse.h"
#include "PedGroup.h"
#include "PedIntelligence.h"
#include "PedList.h"
#include "Pools.h"
#include "Ped.h"
#include "Vehicle.h"
#include <stdlib.h>
#include <new>
#include "GangFollowerOffsets.h"
#include "TaskAllocatorIntSlot.h"
#include "PedGroups.h"
#include "PedGroupTaskAllocation.h"
#include "PedIK.h"
// The six default task allocators (one object per type, each with its class's vtable). No constructor code in the
// original (the vtable pointers are static data); each registers a destructor that stores the base vtable (0x8b73e4).
// 0x89bb50 target: ??__EgDefaultAllocator_94564c@@YAXXZ
// 0x89dba0 target: ??__FgDefaultAllocator_94564c@@YAXXZ
CPedGroupDefaultTaskAllocatorFollowAnyMeans gDefaultAllocator_94564c; // 0x94564c
// 0x89bb60 target: ??__EgDefaultAllocator_945650@@YAXXZ
// 0x89dbb0 target: ??__FgDefaultAllocator_945650@@YAXXZ
CPedGroupDefaultTaskAllocatorFollowLimited gDefaultAllocator_945650; // 0x945650
// 0x89bb70 target: ??__EgPedGroupAllocStandStill_945654@@YAXXZ
// 0x89dbc0 target: ??__FgPedGroupAllocStandStill_945654@@YAXXZ
CPedGroupDefaultTaskAllocatorStandStill gPedGroupAllocStandStill_945654; // 0x945654
// 0x89bb80 target: ??__EgDefaultAllocator_945658@@YAXXZ
// 0x89dbd0 target: ??__FgDefaultAllocator_945658@@YAXXZ
CPedGroupDefaultTaskAllocatorChat gDefaultAllocator_945658; // 0x945658
// 0x89bb90 target: ??__EgPedGroupAllocator@@YAXXZ
// 0x89dbe0 target: ??__FgPedGroupAllocator@@YAXXZ
CPedGroupDefaultTaskAllocatorRandom gPedGroupAllocator; // 0x94565c
// 0x89bba0 target: ??__EgDefaultAllocator_945660@@YAXXZ
// 0x89dbf0 target: ??__FgDefaultAllocator_945660@@YAXXZ
CPedGroupDefaultTaskAllocatorSitInLeaderCar gDefaultAllocator_945660; // 0x945660
// a random held object for a new group member: cigarette, bottle or none (-1)
__declspec(noinline) int Func_612050();

static inline CVector Vec_611(float x, float y, float z) {
    CVector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}



// 0x611790
CEventCreatePartnerTask::CEventCreatePartnerTask(int type, CPed* partner, bool leader, float dist) {
    m_MeetDist = dist;
    m_PartnerType = type;
    m_Partner = partner;
    m_IsLeadSpeaker = leader;
    if (partner)
        ((CEntity*)partner)->RegisterReference((CEntity**)&m_Partner);
}

// 0x611800
CEventCreatePartnerTask::~CEventCreatePartnerTask() {
    if (m_Partner)
        ((CEntity*)m_Partner)->CleanUpOldReference((CEntity**)&m_Partner);
}

// 0x611860
int CEventCreatePartnerTask::GetEventType() { return 70; }

// 0x611870
int CEventCreatePartnerTask::GetLifeTime() { return 0; }

// 0x611910
bool CEventCreatePartnerTask::AffectsPed(void* p) { return true; }

// 0x611880
CEvent* CEventCreatePartnerTask::Clone() { return new CEventCreatePartnerTask(m_PartnerType, m_Partner, m_IsLeadSpeaker, m_MeetDist); }

// 0x6119b0
CEventPlayerCommandToGroupAttack::CEventPlayerCommandToGroupAttack(CPed* target)
    : CEventPlayerCommandToGroup(0, target) {}

// 0x6119d0
CEventPlayerCommandToGroupAttack::~CEventPlayerCommandToGroupAttack() {}

// 0x6119e0
int CEventPlayerCommandToGroupAttack::GetEventType() { return 71; }

// 0x611920 target: ??_GCEventCreatePartnerTask@@UAEPAXI@Z

// 0x6119f0
CEvent* CEventPlayerCommandToGroupAttack::CloneEditable() { return new CEventPlayerCommandToGroupAttack(field_18); }

// 0x611a50 target: ??_GCEventPlayerCommandToGroupAttack@@UAEPAXI@Z

// 0x611a80
int CEventPlayerCommandToGroupAttack::GetEventPriority() { return 44; }

// 0x611a90
int CEventCreatePartnerTask::GetEventPriority() { return 6; }

// 0x611aa0
void CTaskAllocatorIntSlot::Func_611aa0(int a0) { field_0 = a0; }

// 0x611ab0
CPedGroupDefaultTaskAllocator::CPedGroupDefaultTaskAllocator() {}

// 0x611ac0
CPedGroupDefaultTaskAllocator::~CPedGroupDefaultTaskAllocator() {}

// 0x611ad0
CPedGroupDefaultTaskAllocatorFollowAnyMeans::CPedGroupDefaultTaskAllocatorFollowAnyMeans() {}

// 0x611ae0
CPedGroupDefaultTaskAllocatorFollowAnyMeans::~CPedGroupDefaultTaskAllocatorFollowAnyMeans() {}

// 0x611af0
int CPedGroupDefaultTaskAllocatorFollowAnyMeans::GetType() { return 0; }

// 0x611b00
CPedGroupDefaultTaskAllocatorFollowLimited::CPedGroupDefaultTaskAllocatorFollowLimited() {}

// 0x611b10
CPedGroupDefaultTaskAllocatorFollowLimited::~CPedGroupDefaultTaskAllocatorFollowLimited() {}

// 0x611b20
int CPedGroupDefaultTaskAllocatorFollowLimited::GetType() { return 1; }

// 0x611b30
CPedGroupDefaultTaskAllocatorStandStill::CPedGroupDefaultTaskAllocatorStandStill() {}

// 0x611b40
CPedGroupDefaultTaskAllocatorStandStill::~CPedGroupDefaultTaskAllocatorStandStill() {}

// 0x611b50
int CPedGroupDefaultTaskAllocatorStandStill::GetType() { return 2; }

// 0x611b60
CPedGroupDefaultTaskAllocatorChat::CPedGroupDefaultTaskAllocatorChat() {}

// 0x611b70
CPedGroupDefaultTaskAllocatorChat::~CPedGroupDefaultTaskAllocatorChat() {}

// 0x611b80
int CPedGroupDefaultTaskAllocatorChat::GetType() { return 3; }

// 0x611b90
CPedGroupDefaultTaskAllocatorRandom::CPedGroupDefaultTaskAllocatorRandom() {}

// 0x611ba0
CPedGroupDefaultTaskAllocatorRandom::~CPedGroupDefaultTaskAllocatorRandom() {}

// 0x611bb0
int CPedGroupDefaultTaskAllocatorRandom::GetType() { return 5; }

// 0x611bc0
CPedGroupDefaultTaskAllocatorSitInLeaderCar::CPedGroupDefaultTaskAllocatorSitInLeaderCar() {}

// 0x611bd0
CPedGroupDefaultTaskAllocatorSitInLeaderCar::~CPedGroupDefaultTaskAllocatorSitInLeaderCar() {}

// 0x611be0
int CPedGroupDefaultTaskAllocatorSitInLeaderCar::GetType() { return 4; }

// 0x611bf0
void CTaskAllocatorIntSlot::Func_611bf0(int a0) { field_0 = a0; }

// out-of-line copy of the inline ctor
// 0x611c20 target: ??0CTaskSimpleChat@@QAE@H@Z

// 0x611c70
CTask* CTaskSimpleChat::Clone() { return new CTaskSimpleChat(m_durationMs); }

// 0x611cf0
bool CTaskSimpleChat::IsInterruptable(int a0) { return false; }

// 0x611d10
CTaskComplexBeStill::CTaskComplexBeStill() {}

// 0x611d40
CTask* CTaskComplexBeStill::Clone() { return new CTaskComplexBeStill(); }

// 0x611d90
int CTaskComplexBeStill::GetTaskType() { return 274; }

// 0x611da0 target: ??_GCTaskComplexBeStill@@UAEPAXI@Z

// 0x611e80 target: ??0CTaskSimpleWaitUntilLeaderAreaCodesMatch@@QAE@PAVCPed@@@Z

// 0x611eb0 target: ??1CTaskSimpleWaitUntilLeaderAreaCodesMatch@@UAE@XZ

// 0x611ec0
CTask* CTaskSimpleWaitUntilLeaderAreaCodesMatch::Clone() { return new CTaskSimpleWaitUntilLeaderAreaCodesMatch(m_pedToWaitFor); }

// 0x611f50 target: ??_GCTaskSimpleWaitUntilLeaderAreaCodesMatch@@UAEPAXI@Z

// the members (followers and leader) walk to where they are and face their heading, then
// take turns: each of n rounds one random member chats while the others stand still (looped)
// 0x611f80
CPedList* CPedList::Func_611f80() {
    Empty();
    return this;
}

// 0x611fa0
CTaskAllocatorKillThreatsBasicRandomGroup::CTaskAllocatorKillThreatsBasicRandomGroup(CPed* target)
    : CTaskAllocatorKillThreatsBasic(target) {}

// 0x611ff0 target: ??_GCTaskAllocatorKillThreatsBasicRandomGroup@@UAEPAXI@Z

// the group default task allocator type's value (types 0..5): the address of the entry, a float or an allocator
// 0x612990
void* GetDefaultTaskAllocator(int type) {
    switch (type) {
        case 0: return &gDefaultAllocator_94564c;
        case 1: return &gDefaultAllocator_945650;
        case 2: return &gPedGroupAllocStandStill_945654;
        case 3: return &gDefaultAllocator_945658;
        case 4: return &gPedGroupAllocator;
        case 5: return &gDefaultAllocator_945660;
    }
    return 0;
}

// 0x612e70
void CPedGroupIntelligence::SetAllocator290(CTaskAllocator* a) {
    if (m_PrimaryTaskAllocator)
        delete m_PrimaryTaskAllocator;
    m_PrimaryTaskAllocator = a;
}

// 0x612eb0
void CPedGroupIntelligence::SetAllocator294(CTaskAllocator* a) {
    if (m_EventResponseTaskAllocator)
        delete m_EventResponseTaskAllocator;
    m_EventResponseTaskAllocator = a;
}

// 0x613080
void CPedGroupIntelligence::SetPairTask(int i, CTask* t, CPedTaskPair* pairs, int slot, bool force) {
    CPedTaskPair* pr = &pairs[i];
    CTask* old = pr->task;
    if (old && (force || old->GetTaskType() != t->GetTaskType())) {
        CTask* o = pr->task;
        pr->task = t->Clone();
        pr->field_8 = slot;
        if (o)
            delete o;
        return;
    }
    if (!pr->task) {
        pr->task = t->Clone();
        pr->field_8 = slot;
    }
}

// 0x613110
CTask* CPedGroupIntelligence::GetPairTask(CPed* p, CPedTaskPair* pairs) {
    CTask* task = 0;
    for (int i = 0; i < 8; i++) {
        if (pairs[i].ped == p) {
            task = pairs[i].task;
            break;
        }
    }
    return task;
}

// 0x613150
int CPedGroupIntelligence::GetPairField8(CPed* p, CPedTaskPair* pairs) {
    int result = -1;
    for (int i = 0; i < 8; i++) {
        if (pairs[i].ped == p) {
            result = pairs[i].field_8;
            break;
        }
    }
    return result;
}

// 0x613210
void CPedGroupIntelligence::FlushPairTasks(CPedTaskPair* pairs) {
    for (int i = 0; i < 8; i++) {
        if (pairs[i].task) {
            delete pairs[i].task;
            pairs[i].task = 0;
        }
    }
}

// 0x613510
void CPedGroupIntelligence::FlushPairTasksOf(CPedTaskPair* pairs, CPed* p) {
    for (int i = 0; i < 8; i++) {
        if (!p || pairs[i].ped == p) {
            if (pairs[i].task)
                delete pairs[i].task;
            pairs[i].task = 0;
        }
    }
}

// whether the group may attack: always when +0x2d0 is 1, else when the leader's or any member's
// current weapon fails 0x76dcb0
// 0x6135b0
bool Func_6135b0(CPedGroup* g, CPed* leader) {
    if (g->field_2d0 == 1)
        return true;
    if (leader->m_weapons[leader->m_currentWeaponSlot].IsTypeMelee())
        return true;
    for (int i = 0; i < 8; i++) {
        CPed* m = g->membership.members[i];
        if (m && !m->m_weapons[m->m_currentWeaponSlot].IsTypeMelee())
            return true;
    }
    return false;
}

// 0x613820
void CPedGroup::PlayerGaveCommand_Attack(CPed* ped, CPed* target) {
    CEventGroupEvent ev(ped, new CEventPlayerCommandToGroupAttack(target));
    if (intel.AddEvent(&ev) && target && target->m_pedType != 8) {
        if (target->m_pedType >= 7 && target->m_pedType <= 16)
            ped->Say(0x93, 0, 1.0f, 0, 0, 0);
        else
            ped->Say(0x94, 0, 1.0f, 0, 0, 0);
    }
}

// 0x613910
bool CPedGroup::IsAnyoneUsingCar(CVehicle* v) {
    for (int i = 0; i < 8; i++) {
        CPed* m = membership.members[i];
        if (!m)
            continue;
        if (m->m_pVehicle && (m->m_nPedFlags & 0x100) && ((intptr_t)m->m_pVehicle) == (intptr_t)v)
            return true;
        CTask* t = m->GetIntelligence()->FindTaskInAnySlot(0x2bd);
        if (t && ((CTaskComplexEnterCar*)t)->m_Car == v)
            return true;
        t = m->GetIntelligence()->FindTaskInAnySlot(0x2bc);
        if (t && ((CTaskComplexEnterCar*)t)->m_Car == v)
            return true;
    }
    return false;
}

// 0x613b50 target: ??_GCTaskSimpleChat@@UAEPAXI@Z

// 0x613b80
void CPedGroupMembership::Assign_613b80(const CPedGroupMembership& o) {
    CPed** dst = members;
    for (int i = 0; i < 8; i++, dst++) { // the 7 followers and the leader
        CPed* p = o.members[i];
        *dst = p;
        p->RegisterReference((CEntity**)dst);
        if (this != &gPedGroups[0].membership && p) {
            // sic: searches the player group's followers and drops the result
            for (CPed** q = gPedGroups[0].membership.members; q < gPedGroups[0].membership.members + 7; q++)
                if (*q == p)
                    break;
        }
        if (!(*dst)->IsPlayer())
            (*dst)->GetIntelligence()->SetPedDecisionMakerType(0);
    }
    group = o.group;
    m_separationRange = o.m_separationRange;
}

// 0x613dc0
void CPedGroupDefaultTaskAllocatorChat::AllocateDefaultTasks(CPedGroup* a0, CPed* a1) {
    CPedGroup* g = a0;
    CPed* ped = a1;
    CPed** members = g->membership.members; // [7] is the leader
    int idx[8];
    int n = 0;
    if (members[0]) idx[n++] = 0;
    if (members[1]) idx[n++] = 1;
    if (members[2]) idx[n++] = 2;
    if (members[3]) idx[n++] = 3;
    if (members[4]) idx[n++] = 4;
    if (members[5]) idx[n++] = 5;
    if (members[6]) idx[n++] = 6;
    if (members[7]) idx[n++] = 7;
    CTaskComplexSequence seqs[8];
    for (int k = 0; k < n; k++) {
        int i = idx[k];
        CPed* m = members[i];
        CVector* pos = m->m_matrix ? &m->m_matrix->pos : (CVector*)&m->m_placement;
        seqs[i].AddTask(new CTaskComplexGoToPointAndStandStill(4, pos, 0.5f, 2.0f, 0, 0));
        seqs[i].AddTask(new CTaskSimpleAchieveHeading(m->m_fCurrentRotation, 0.5f, 0.2f));
        seqs[i].m_RepeatMode = 1;
    }
    if (n > 0) {
        float fn = (float)n;
        for (int round = n; round; round--) {
            float r = (rand() & 0xffff) * 3.0517578125e-05;
            int talker = (int)(fn * r);
            r = (rand() & 0xffff) * 3.0517578125e-05;
            int time = 3000 - (int)(r * -3000.0);
            for (int j = 0; j < n; j++) {
                int i = idx[j];
                if (talker == j)
                    seqs[i].AddTask(new CTaskSimpleChat(time));
                else
                    seqs[i].AddTask(new CTaskSimpleStandStill(time, false, false, 8.0f));
            }
        }
    }
    for (int k = 0; k < n; k++) {
        int i = idx[k];
        if (!ped || g->intel.pairs_1ec[i].ped == ped)
            g->intel.pairs_1ec[i].SetTask(seqs[i].Clone());
    }
}

// 0x611dd0
CTask* CTaskComplexSequence::Clone() {
    CTaskComplexSequence* s = new CTaskComplexSequence();
    for (int i = 0; i < 8; i++)
        s->tasks[i] = tasks[i] ? tasks[i]->Clone() : 0;
    s->m_RepeatMode = m_RepeatMode;
    s->m_CurrTaskIdx = m_CurrTaskIdx;
    return s;
}

// 0x611f40
int CTaskSimpleWaitUntilLeaderAreaCodesMatch::GetTaskType() { return 278; }

// 0x611fc0
void CTaskAllocator::Abort() {}

// 0x611fe0
int CTaskAllocatorKillThreatsBasicRandomGroup::GetType() { return 10; }

// 0x612050
int Func_612050() {
    float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
    int n = (int)(r * 100.0);
    if (n < 33)
        return gModelId;
    if (n < 66)
        return gModelId_93ffb0;
    return -1;
}

// 0x6120b0
CPed* CPedGroupMembership::GetLeader() { return leader; }

// 0x6120c0
CPed* CPedGroupMembership::GetMember(int i) { return members[i]; }

// 0x6120d0
int CPedGroupMembership::IsLeader(CPed* p) {
    if (p && leader == p) {
        return 1;
    }
    return 0;
}

// 0x6120f0
bool CPedGroupMembership::IsFollower(CPed* p) {
    bool r = false;
    if (p) {
        for (int i = 0; i < 7; i++)
            if (members[i] == p) {
                r = true;
                break;
            }
    }
    return r;
}

// 0x612120
int CPedGroupMembership::IsMember(CPed* p) {
    if (p) {
        for (int i = 0; i < 7; i++)
            if (members[i] == p)
                return 1;
        if (leader == p)
            return 1;
    }
    return 0;
}

// 0x612160
int CPedGroupMembership::CountMembers() {
    int n = 0;
    if (members[0]) n = 1;
    if (members[1]) n++;
    if (members[2]) n++;
    if (members[3]) n++;
    if (members[4]) n++;
    if (members[5]) n++;
    if (members[6]) n++;
    if (leader) n++;
    return n;
}

// 0x6121a0
int CPedGroupMembership::CountFollowers() {
    int n = 0;
    if (members[0]) n = 1;
    if (members[1]) n++;
    if (members[2]) n++;
    if (members[3]) n++;
    if (members[4]) n++;
    if (members[5]) n++;
    if (members[6]) n++;
    return n;
}

// 0x6121e0
void CPedGroupMembership::SetMember(CPed* p, int i) {
    CPed** slot = &members[i];
    *slot = p;
    p->RegisterReference((CEntity**)slot);
    if (this != &gPedGroups[0].membership && p) {
        // sic: a search of group 0's followers whose result is not used
        for (CPed** q = gPedGroups[0].membership.members; (intptr_t)q < (intptr_t)(gPedGroups[0].membership.members + 7); q++) // retail uses JL
            if (*q == p)
                break;
    }
    if (!(*slot)->IsPlayer())
        (*slot)->m_intelligence->SetPedDecisionMakerType(0);
}

// one follow-leader-any-means task per follower (all, or only ped's), a gang wander for the leader
// 0x612240
void CPedGroupDefaultTaskAllocatorFollowAnyMeans::AllocateDefaultTasks(CPedGroup* a0, CPed* a1) {
    CPedGroup* g = a0;
    CPed* ped = a1;
    CPedTaskPair* pair = g->intel.pairs_1ec;
    for (float* off = ((float(*)[2])&gGangFollowerOffsets)[0]; off < ((float(*)[2])&gGangFollowerOffsets)[7]; off += 2, pair++) {
        if (pair->ped && (!ped || pair->ped == ped)) {
            pair->SetTask(new CTaskComplexFollowLeaderAnyMeans(g, g->membership.leader, Vec_611(off[0], off[1], 0.0f)));
        }
    }
    CPedTaskPair* lead = &g->intel.pairs_1ec[7];
    if (lead->ped && (!ped || lead->ped == ped))
        lead->SetTask(new CTaskComplexWanderGang(4, (unsigned char)((float)((rand() & 0xffff) * 3.0517578125e-05) * 8.0), 5000, true, 0.5f));
}

// one formation task per follower (all, or only ped's), a gang wander for the leader
// 0x6123b0
void CPedGroupDefaultTaskAllocatorFollowLimited::AllocateDefaultTasks(CPedGroup* a0, CPed* a1) {
    CPedGroup* g = a0;
    CPed* ped = a1;
    CPedTaskPair* pair = g->intel.pairs_1ec;
    for (float* off = ((float(*)[2])&gGangFollowerOffsets)[0]; off < ((float(*)[2])&gGangFollowerOffsets)[7]; off += 2, pair++) {
        if (pair->ped && (!ped || pair->ped == ped)) {
            pair->SetTask(new CTaskComplexFollowLeaderInFormation(g, g->membership.leader, Vec_611(off[0], off[1], 0.0f), 10.0f));
        }
    }
    CPedTaskPair* lead = &g->intel.pairs_1ec[7];
    if (lead->ped && (!ped || lead->ped == ped))
        lead->SetTask(new CTaskComplexWanderGang(4, (unsigned char)((float)((rand() & 0xffff) * 3.0517578125e-05) * 8.0), 5000, true, 0.5f));
}

// everyone (or only ped) stands still
// 0x612520
void CPedGroupDefaultTaskAllocatorStandStill::AllocateDefaultTasks(CPedGroup* a0, CPed* a1) {
    CPedGroup* g = a0;
    CPed* ped = a1;
    CPedTaskPair* pair = g->intel.pairs_1ec;
    for (int i = 7; i; i--, pair++)
        if (pair->ped && (!ped || pair->ped == ped))
            pair->SetTask(new CTaskComplexBeStill());
    CPedTaskPair* lead = &g->intel.pairs_1ec[7];
    if (lead->ped && (!ped || lead->ped == ped))
        lead->SetTask(new CTaskComplexBeStill());
}

// one gang follower task per follower (all, or only ped's), and a gang leader task for the leader
// 0x612610
void CPedGroupDefaultTaskAllocatorRandom::AllocateDefaultTasks(CPedGroup* a0, CPed* a1) {
    CPedGroup* g = a0;
    CPed* ped = a1;
    CPedTaskPair* pair = g->intel.pairs_1ec;
    for (int i = 0; i < 7; i++, pair++) {
        if (pair->ped && (!ped || pair->ped == ped)) {
            CVector off;
            off.x = ((float(*)[2])&gGangFollowerOffsets)[i][0];
            off.y = ((float(*)[2])&gGangFollowerOffsets)[i][1];
            off.z = 0.0f;
            CTask* task = new CTaskComplexGangFollower(g, g->membership.leader, i, off, 10.0f);
            pair->SetTask(task);
            ((CTaskComplexGangFollower*)pair->task)->SetFollowLeader(g->m_bMembersEnterLeadersVehicle ? true : false);
        }
    }
    CPedTaskPair* lead = &g->intel.pairs_1ec[7];
    if (lead->ped && (!ped || lead->ped == ped)) {
        CTask* task = new CTaskComplexGangLeader(g);
        lead->SetTask(task);
    }
}

// the leader (re)enters his vehicle as driver, the followers as passengers while seats last
// 0x612760
void CPedGroupDefaultTaskAllocatorSitInLeaderCar::AllocateDefaultTasks(CPedGroup* a0, CPed* a1) {
    CPedGroup* g = a0;
    CPed* ped = a1;
    CPed* leader = g->membership.leader;
    if (!leader)
        return;
    CVehicle* veh = leader->m_pVehicle;
    if (!veh)
        return;
    CTaskComplexSequence* seq = new CTaskComplexSequence();
    seq->AddTask(new CTaskComplexEnterCarAsDriver(veh));
    seq->AddTask(new CTaskSimpleCarDrive(veh, 0, 0));
    CPedTaskPair* lead = &g->intel.pairs_1ec[7];
    if (lead->ped && (!ped || lead->ped == ped))
        lead->SetTask(seq);
    else if (seq)
        delete seq;
    int seats = veh->m_nMaxPassengers; // max passengers
    int n = 0;
    CPedTaskPair* pair = g->intel.pairs_1ec;
    CPed** member = g->membership.members;
    for (int i = 7; i; i--, member++, pair++) {
        if (*member && n < seats) {
            int seat = ComputeTargetDoorToEnterAsPassenger(veh, n);
            seq = new CTaskComplexSequence();
            seq->AddTask(new CTaskComplexEnterCarAsPassenger(veh, seat, false));
            seq->AddTask(new CTaskSimpleCarDrive(veh, 0, 0));
            if (pair->ped && (!ped || pair->ped == ped))
                pair->SetTask(seq);
            else if (seq)
                delete seq;
            n++;
        }
    }
}

// 0x6129f0
CPedGroupIntelligence::CPedGroupIntelligence() throw() {
    m_iDecisionMaker = -1;
    m_iSequenceTaskID = -1;
    for (int i = 0; i < 8; i++) {
        pairs_c[i].ped = 0;
        pairs_c[i].task = 0;
        pairs_ac[i].ped = 0;
        pairs_ac[i].task = 0;
        pairs_14c[i].ped = 0;
        pairs_14c[i].task = 0;
        pairs_1ec[i].ped = 0;
        pairs_1ec[i].task = 0;
    }
    defaultAllocator = &gPedGroupAllocStandStill_945654;
    m_PrimaryTaskAllocator = 0;
    m_EventResponseTaskAllocator = 0;
}

// 0x612d90
void CPedGroupIntelligence::Func_612d90(int a0) { m_iDecisionMaker = a0; }

// 0x612da0
void CPedGroupIntelligence::Flush() {
    for (int i = 0; i < 8; i++) {
        pairs_c[i].Flush();
        pairs_ac[i].Flush();
        pairs_1ec[i].Flush();
        pairs_14c[i].Flush();
    }
    if (m_pHighestPriorityEvent == m_CurrentEvent) {
        if (m_pHighestPriorityEvent)
            delete m_pHighestPriorityEvent;
        m_CurrentEvent = 0;
    } else {
        if (m_CurrentEvent)
            delete m_CurrentEvent;
        m_CurrentEvent = 0;
        if (m_pHighestPriorityEvent)
            delete m_pHighestPriorityEvent;
    }
    m_pHighestPriorityEvent = 0;
    if (m_PrimaryTaskAllocator)
        delete m_PrimaryTaskAllocator;
    m_PrimaryTaskAllocator = 0;
    if (m_EventResponseTaskAllocator)
        delete m_EventResponseTaskAllocator;
    m_EventResponseTaskAllocator = 0;
    m_iDecisionMaker = -1;
    m_iSequenceTaskID = -1;
}

// a group event (type 0x2f) for this group, kept (as a clone) when it beats the current one
// 0x612ef0
bool CPedGroupIntelligence::AddEvent(CEvent* e) {
    if (e->GetEventType() != 0x2f)
        return false;
    if (!e->AffectsPedGroup(group))
        return false;
    CEvent* inner = ((CEventGroupEvent*)e)->m_GroupEvent;
    if (!inner->AffectsPedGroup(group))
        return false;
    CEntity* src = inner->GetSourceEntity();
    if (src && src->m_type == 3 && group->membership.IsMember((CPed*)src))
        return false;
    CEvent* in = ((CEventGroupEvent*)e)->m_GroupEvent;
    if (in->HasEditableResponse()) {
        ((CEventEditableResponse*)in)->ComputeResponseTaskTypeForGroup(group);
        if (!((CEventEditableResponse*)in)->WillRespond())
            return false;
    }
    if (!m_pHighestPriorityEvent) {
        m_pHighestPriorityEvent = e->Clone();
        return true;
    }
    if (!((CEventGroupEvent*)e)->BaseEventTakesPriorityOverBaseEvent(m_pHighestPriorityEvent))
        return false;
    if (m_pHighestPriorityEvent)
        delete m_pHighestPriorityEvent;
    m_pHighestPriorityEvent = e->Clone();
    return true;
}

// 0x612fe0
void CPedGroupIntelligence::SetTask_612fe0(CPed* p, CTask* t, CPedTaskPair* pairs, int slot, bool force) {
    int i = 0;
    while (pairs[i].ped != p)
        if (++i > 7)
            return;
    if (pairs[i].task && (force || pairs[i].task->GetTaskType() != t->GetTaskType())) {
        CTask* old = pairs[i].task;
        pairs[i].task = t->Clone();
        pairs[i].field_8 = slot;
        if (old)
            delete old;
        return;
    }
    if (!pairs[i].task) {
        pairs[i].task = t->Clone();
        pairs[i].field_8 = slot;
    }
}

// p's pair whose task has t's type: its task deleted (true), else false
// 0x613190
bool CPedGroupIntelligence::Func_613190(CPed* p, CTask* t, CPedTaskPair* pairs) {
    for (int i = 0; i < 8; i++) {
        CTask* own;
        if (pairs[i].ped == p && (own = pairs[i].task) != 0 && t->GetTaskType() == own->GetTaskType()) {
            if (pairs[i].task)
                delete pairs[i].task;
            pairs[i].task = 0;
            return true;
        }
    }
    return false;
}

// the pairs at +0x14c re-ordered to the membership (followers, then the leader); tasks of
// peds no longer listed are deleted
// 0x613240
bool CPedGroupIntelligence::IsGroupResponding() {
    bool bResult = false;
    int i;
    for (i = 0; i < 8; i++) {
        if (pairs_c[i].ped && pairs_c[i].task) {
            bResult = true;
            break;
        }
        if (pairs_ac[i].ped && pairs_ac[i].task) {
            bResult = true;
            break;
        }
    }
    return bResult;
}

// false when the group event (type 0x47) comes from one of the group's own members
// 0x613280
bool CPedGroupIntelligence::IsCurrentEventValid() {
    if (m_CurrentEvent && ((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent->GetEventType() == 0x47) {
        CEvent* in = ((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent;
        if (in->GetSourceEntity() && in->GetSourceEntity()->m_type == 3 && group->membership.IsMember((CPed*)in->GetSourceEntity()))
            return false;
    }
    return true;
}

// 0x6132f0
void CPedGroupIntelligence::Func_6132f0() {
    CPed** members = group->membership.members;
    CPedTaskPair tmp[8];
    for (int i = 0; i < 8; i++) {
        CPed* m = members[i];
        tmp[i].ped = pairs_14c[i].ped;
        tmp[i].task = pairs_14c[i].task;
        if (m != pairs_14c[i].ped) {
            tmp[i].ped = m;
            CTask* t = 0;
            for (int j = 0; j < 8; j++)
                if (pairs_14c[j].ped == m) {
                    t = pairs_14c[j].task;
                    break;
                }
            tmp[i].task = t;
        }
    }
    for (int j = 0; j < 8; j++) {
        if (!pairs_14c[j].task)
            continue;
        int k;
        for (k = 0; k < 8; k++)
            if (tmp[k].ped == pairs_14c[j].ped)
                break;
        if (k < 8 && tmp[k].task)
            continue;
        delete pairs_14c[j].task;
        pairs_14c[j].ped = 0;
        pairs_14c[j].task = 0;
    }
    for (int i = 0; i < 8; i++) {
        pairs_14c[i].ped = tmp[i].ped;
        pairs_14c[i].task = tmp[i].task;
    }
}

// the group teleported (not while its current event is 0x4d): the leader to pos; when the leader is on
// foot the followers in vehicles (not mission peds) are set out first; then each follower to pos plus
// its offset (0xca6da0) and its primary task aborted
// 0x613550
CTaskAllocator* Func_613550(CPedGroup*, CPed* target, CPed*) {
    return new CTaskAllocatorKillThreatsDriveby(target);
}

// 0x613630
void CPedGroup::Teleport_613630(CVector* pos) {
    CPed* l = membership.leader;
    if (l && l->IsAlive())
        l->Teleport(*pos, 0);
    if (intel.m_CurrentEvent && ((CEventGroupEvent*)intel.m_CurrentEvent)->m_GroupEvent->GetEventType() == 0x4d)
        return;
    if (l && !(l->m_nPedFlags & 0x100)) {
        CPed** m = membership.members;
        for (int n = 7; n; n--, m++) {
            CPed* p = *m;
            if (p && (p->m_nPedFlags & 0x100) && p->m_createdBy != 2 && p->IsAlive()) {
                CTaskSimpleCarSetPedOut t(p->m_pVehicle, ComputeTargetDoorToExit(p->m_pVehicle, p), false);
                t.field_11 = 1;
                t.ProcessPed(p);
            }
        }
    }
    CPed** m = membership.members;
    for (int i = 0; i < 7; i++, m++) {
        CPed* p = *m;
        if (!p || !p->IsAlive())
            continue;
        CVector at;
        at.x = pos->x + ((float(*)[2])&gGangFollowerOffsets)[i][0];
        at.y = pos->y + ((float(*)[2])&gGangFollowerOffsets)[i][1];
        at.z = (float)(pos->z + 0.0);
        p->Teleport(at, 0);
        p->MoveToNearbyFreeSpot();
        CPedIntelligence* intelp = p->m_intelligence;
        CTask** prim = intelp->m_TaskMgr.primary;
        if (prim[0] || prim[1] || prim[2]) {
            CTask* t = prim[0] ? prim[0] : prim[1] ? prim[1]
                                                   : prim[2];
            t->MakeAbortable(p, 0, 0);
        }
    }
}

// 0x6139a0
void CPedGroups::RegisterKillByPlayer() {
    if (g_c96770) {
        g_c96774++;
    }
}
// p leads one of the active groups
// 0x6139b0
bool IsGroupLeader(CPed* p) {
    for (int i = 0; i < 8; i++)
        if (gPedGroupActive[i] && p && gPedGroups[i].membership.leader == p)
            return true;
    return false;
}
// 0x6139f0
CPedGroup* FindPedGroupOf(CPed* p) {
    for (int i = 0; i < 8; i++) {
        if (gPedGroupActive[i] && gPedGroups[i].membership.IsMember(p))
            return &gPedGroups[i];
    }
    return 0;
}

// 0x613a50
int GetPedGroupIndex(CPedGroup* g) {
    for (int i = 0; i < 8; i++)
        if (&gPedGroups[i] == g)
            return i;
    return -1;
}

// p is a member of group 0 (follower or leader) and has no player data (+0x480); the goto only
// puts the true block last, to match
// 0x613a80
bool IsInPedGroup(CPed* p) {
    if (!p->m_playerData) {
        for (int i = 0; i < 7; i++)
            if (gPedGroups[0].membership.members[i] == p)
                goto found;
        if (gPedGroups[0].membership.leader == p)
            goto found;
    }
    return false;
found:
    return true;
}

// 0x613ac0
bool PedsInSameGroup(CPed* a, CPed* b) {
    if (!a || !b)
        return false;
    CPedGroup* g = gPedGroups;
    for (int i = 0; g < &gPedGroups[8]; i++, g++) {
        if (!gPedGroupActive[i])
            continue;
        // IsMember (0x612120) inlined: followers, then the leader; each lookup is a separate loop
        int j = 0;
        for (; j < 7; j++)
            if (g->membership.members[j] == a)
                goto foundA;
        if (g->membership.leader != a)
            continue;
    foundA:
        for (j = 0; j < 7; j++)
            if (g->membership.members[j] == b)
                return true;
        if (g->membership.leader == b)
            return true;
    }
    return false;
}

// member i (7: the leader) dropped: its blip removed, its intelligence reset (0x61cee0) unless it is
// a player, flag 0x100000 at +0x470 set when the leader is a player
// 0x613d10
void CPedGroupMembership::RemoveMember(int i) {
    CPed** slot = &members[i];
    if (*slot)
        (*slot)->CleanUpOldReference((CEntity**)slot);
    if (!(*slot)->IsPlayer()) {
        if ((*slot)->m_nThirdPedFlags & 0x2000) {
            ClearBlip(2, gPedPool->GetRef(*slot));
            (*slot)->m_nThirdPedFlags &= ~0x2000u;
        }
        (*slot)->m_intelligence->RestorePedDecisionMakerType();
        if (leader && leader->m_playerData)
            (*slot)->m_nSecondPedFlags |= 0x100000;
    }
    *slot = 0;
}

// 0x613c10
void CPedGroupMembership::AddFollower(CPed* p) {
    p->m_nThirdPedFlags &= ~0x2000000;
    if (leader && leader->m_playerData)
        p->m_nSecondPedFlags &= ~0x100000;
    for (int i = 0; i < 7; i++)
        if (members[i] == p)
            return;
    if (leader == p)
        return;
    int i;
    for (i = 0; i < 7; i++)
        if (!members[i])
            break;
    if (i == 7)
        return;
    if (i == -1)
        return;
    CPed** slot = &members[i];
    *slot = p;
    p->RegisterReference((CEntity**)slot);
    if (this != &gPedGroups[0].membership) {
        // sic: a search of group 0's followers whose result is not used
        for (CPed** q = gPedGroups[0].membership.members; q < gPedGroups[0].membership.members + 7; q++)
            if (*q == p)
                break;
    }
    if (!(*slot)->IsPlayer())
        (*slot)->m_intelligence->SetPedDecisionMakerType(0);
    if (!group->field_2d0 && p->m_weapons[p->m_currentWeaponSlot].type == 0) {
        int model = Func_612050();
        if (model != -1)
            p->CreateHeldObject(model, 1);
    }
}
