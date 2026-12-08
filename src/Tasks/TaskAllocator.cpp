// Boundary: CTaskAllocator family (include/TaskAllocator.h, RTTI names), address run 0x6c9550-0x6cb669: group task
// allocators that give each member of a ped group a kill / attack task. Placeholder names (Func_<addr>, field_<off>).
#include "TaskAllocator.h"
#include "RdataConsts.h"
#include "Pool.h"
#include "PedGroup.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Task.h"
#include "Formation.h"
#include "PedList.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include "Timer.h"
#include "InterestingEvents.h"
#include "Common.h"

ObjectPool<CTaskAllocatorPoolSlot>* gTaskAllocatorPool; // 0xc018d4
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
char gForcePlaceAroundCover; // 0xca70b4 forces the place-around-cover path of 0x6c96c0
__declspec(noinline) void Func_6ca260(CPedGroup* a, CPedGroup* b, CPed** out); // 0x6ca260 (the original never inlines it)
int RandomRange(int lo, int hi);                                               // 0x407320

static inline CVector* Pos_6c9(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
// a look-about of 1 to 2 s (the original's random number inlined)
static inline CTask* NewLookAbout_6c9() { return new CTaskSimpleLookAbout(1000 - (int)((float)(rand() & 0xffff) * 0.000030517578125 * -1000.0)); }

// 0x6c9550
CTaskAllocator::~CTaskAllocator() {}

// 0x6c9560
CTaskAllocator* CTaskAllocator::ProcessGroup(CPedGroupIntelligence* a0) { return 0; }

// 0x6c9590
CTaskAllocatorKillOnFoot::CTaskAllocatorKillOnFoot(CPed* t, int group) : target(t), m_GroupTargetID(group) {
    if (t)
        ((CEntity*)t)->RegisterReference((CEntity**)&target);
}

// 0x6c95f0
int CTaskAllocatorKillOnFoot::GetType() { return 4; }

// 0x6c9600
CTaskAllocatorKillOnFoot::~CTaskAllocatorKillOnFoot() {
    if (target)
        ((CEntity*)target)->CleanUpOldReference((CEntity**)&target);
}

// 0x6c9660
bool Func_6c9660(int type) {
    switch (type) {
        case 1020:
        case 1022:
        case 1023:
        case 1024:
        case 1026:
        case 1028:
        case 1029:
        case 1101:
        case 1502:
            return true;
    }
    return false;
}

// every member without a kill task: (out of its vehicle,) kill the target / its group, then look about;
// with gForcePlaceAroundCover or an unarmed target the armed members are first placed around cover near the target
// 0x6c96c0
void CTaskAllocatorKillOnFoot::AllocateTasks(CPedGroupIntelligence* a0) {
    CPedGroupIntelligence* intel = a0;
    CPedList members;
    CPedList placed;
    CFormation::m_Destinations.Func_6c7e40();
    members.BuildListFromGroup_NoLeader(&intel->group->membership);
    if (intel->group->membership.GetLeader() && intel->group->membership.GetLeader()->IsPlayer())
        members.RemovePedsThatDontListenToPlayer();
    if (gForcePlaceAroundCover || (target && !target->m_weapons[target->m_currentWeaponSlot].Func_76dcb0())) {
        placed.Func_6c8480(&members);
        CVector* p = Pos_6c9(target);
        CFormation::FindCoverPoints(p->x, p->y, p->z, 30.0f);
        p = Pos_6c9(target);
        CFormation::DistributeDestinations_CoverPoints(&placed, p->x, p->y, p->z);
        for (int i = 0; i < placed.count; i++) {
            CPed* ped = placed.peds[i];
            CTask* t = intel->GetPairTask(ped, intel->pairs_c);
            if (t && Func_6c9660(t->GetTaskType()))
                continue;
            CTaskComplexSequence seq;
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                seq.AddTask(new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0));
            CTask* kill;
            if (m_GroupTargetID == -1) {
                seq.AddTask(new CTaskComplexKillPedOnFoot(target, -1, 0, 0, 0, 2));
                kill = NewLookAbout_6c9();
            } else {
                kill = new CTaskComplexKillPedGroupOnFoot(m_GroupTargetID, target);
            }
            seq.AddTask(kill);
            CTaskSimpleNone none;
            intel->SetTask_614150(ped, true, &seq, false, &none, -1);
        }
    }
    for (int i = 0; i < members.count; i++) {
        CPed* ped = members.peds[i];
        CTask* t = intel->GetPairTask(ped, intel->pairs_c);
        if (t && Func_6c9660(t->GetTaskType()))
            continue;
        CTaskComplexSequence seq;
        if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
            seq.AddTask(new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0));
        CTask* kill;
        if (m_GroupTargetID == -1)
            kill = new CTaskComplexKillPedOnFoot(target, -1, 0, 0, 0, 1);
        else
            kill = new CTaskComplexKillPedGroupOnFoot(m_GroupTargetID, target);
        seq.AddTask(kill);
        intel->SetTask_612fe0(ped, &seq, intel->pairs_c, -1, false);
    }
}

// 0x6c9be0
CTaskAllocatorAttack::CTaskAllocatorAttack(CPed* t, int group, CPed* ped) : target(t), m_GroupTargetID(group), m_Originator(ped) {
    timer.start = 0;
    timer.length = 0;
    timer.set = false;
    timer.reset = false;
    if (target)
        ((CEntity*)target)->RegisterReference((CEntity**)&target);
    if (m_Originator)
        ((CEntity*)m_Originator)->RegisterReference((CEntity**)&m_Originator);
}

// 0x6c9c60
int CTaskAllocatorAttack::GetType() { return 1; }

// 0x6c9c70
CTaskAllocatorAttack::~CTaskAllocatorAttack() {
    if (target)
        ((CEntity*)target)->CleanUpOldReference((CEntity**)&target);
    if (m_Originator)
        ((CEntity*)m_Originator)->CleanUpOldReference((CEntity**)&m_Originator);
}

// 0x6c9d70
bool CTaskAllocator::IsFinished(CPedGroupIntelligence* a0) {
    CPedGroupIntelligence* intelligence = a0;
    for (int i = 0; i < 8; ++i)
        if (intelligence->pairs_c[i].task)
            return false;
    return true;
}

// 0x6c9da0
void CTaskAllocatorAttack::AllocateTasks(CPedGroupIntelligence* a0) {
    timer.start = gTimeMs;
    timer.length = 3000;
    timer.set = true;
    CTaskAllocatorKillOnFoot kill(target, m_GroupTargetID);
    kill.CTaskAllocatorKillOnFoot::AllocateTasks((CPedGroupIntelligence*)((intptr_t)a0));
}

// 0x6c9e50
CTaskAllocatorPlayerCommandAttack::CTaskAllocatorPlayerCommandAttack(CPed* t, int group, int pedType)
    : CTaskAllocatorAttack(t, group, (CPed*)FindPlayerPed(-1)) {
    m_PedTypeToAttack = pedType;
}

// 0x6c9ee0
int CTaskAllocatorPlayerCommandAttack::GetType() { return 6; }

// every member: kill the ped (of the type) 0x6c9090 shares out to it, then stand still
// 0x6c9ef0
void CTaskAllocatorPlayerCommandAttack::AllocateTasks(CPedGroupIntelligence* a0) {
    CPedGroupIntelligence* intel = a0;
    CPedList members;
    if (m_PedTypeToAttack < 0) {
        if (target)
            CTaskAllocatorAttack::AllocateTasks((CPedGroupIntelligence*)((intptr_t)a0));
        return;
    }
    timer.start = gTimeMs;
    timer.length = 3000;
    timer.set = true;
    members.BuildListFromGroup_NoLeader(&intel->group->membership);
    if (intel->group->membership.GetLeader() && intel->group->membership.GetLeader()->IsPlayer())
        members.RemovePedsThatDontListenToPlayer();
    members.Func_6c83b0(m_PedTypeToAttack);
    CFormation::m_DestinationPeds.BuildListOfPedsOfPedType(m_PedTypeToAttack);
    CFormation::DistributeDestinations_PedsToAttack(&members);
    for (int i = 0; i < members.count; i++) {
        CPed* ped = members.peds[i];
        CTaskComplexSequence seq;
        if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
            seq.AddTask(new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0));
        CPed* victim;
        CFormation::ReturnTargetPedForPed(ped, &victim);
        seq.AddTask(new CTaskComplexKillPedOnFoot(victim, -1, 0, 0, 0, 2));
        seq.AddTask(new CTaskSimpleStandStill(999999, true, false, 8.0f));
        intel->SetTask_612fe0(ped, &seq, intel->pairs_c, -1, false);
    }
}

// 0x6ca120
CTaskAllocatorKillThreatsBasic::CTaskAllocatorKillThreatsBasic(CPed* t) : target(t) {
    timer.start = 0;
    timer.length = 0;
    timer.set = false;
    timer.reset = false;
    if (target)
        ((CEntity*)target)->RegisterReference((CEntity**)&target);
}

// 0x6ca180
int CTaskAllocatorKillThreatsBasic::GetType() { return 9; }

// 0x6ca190
CTaskAllocatorKillThreatsBasic::~CTaskAllocatorKillThreatsBasic() {
    if (target)
        ((CEntity*)target)->CleanUpOldReference((CEntity**)&target);
}

// 0x6ca1f0
CTaskAllocator* CTaskAllocatorKillThreatsBasic::ProcessGroup(CPedGroupIntelligence* a0) {
    if (!timer.set) {
        timer.start = gTimeMs;
        timer.length = 0;
        timer.set = true;
        if (!timer.set)
            return this;
    }
    if (timer.reset) {
        timer.start = gTimeMs;
        timer.reset = false;
    }
    if (timer.length + timer.start <= gTimeMs) {
        timer.start = gTimeMs;
        timer.length = 5000;
        timer.set = true;
        AllocateTasks((CPedGroupIntelligence*)((intptr_t)a0));
    }
    return this;
}

// 0x6ca260
void Func_6ca260(CPedGroup* a, CPedGroup* b, CPed** out) {
    for (int i = 0; i < 8; i++)
        out[i] = 0;
    float dist[8][8];
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            dist[i][j] = FLT_MAX;
    CPedGroupMembership* ma = &a->membership;
    CPedGroupMembership* mb = &b->membership;
    for (int i = 0; i < 8; i++) {
        CPed* p = ma->GetMember(i);
        if (p && p->IsAlive() && !p->IsPlayer()) {
            for (int j = 0; j < 8; j++) {
                CPed* q = mb->GetMember(j);
                if (q && q->IsAlive()) {
                    CVector* qp = Pos_6c9(q);
                    CVector* pp = p->GetPosition();
                    float dx = pp->x - qp->x;
                    float dy = pp->y - qp->y;
                    float dz = pp->z - qp->z;
                    dist[i][j] = dz * dz + dy * dy + dx * dx;
                }
            }
        }
    }
    float big = FLT_MAX;
    for (int k = 8; k; k--) {
        int bi = -1;
        int bj = -1;
        float best = big;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (dist[i][j] < best) {
                    best = dist[i][j];
                    bj = j;
                    bi = i;
                }
            }
        }
        if (bi > -1 && bj > -1) {
            for (int n = 0; n < 8; n++) {
                dist[bi][n] = big;
                dist[n][bj] = big;
            }
            out[bi] = mb->GetMember(bj);
            big = FLT_MAX;
        }
    }
    CPed* fallback = mb->GetLeader();
    if (!fallback || !fallback->IsAlive()) {
        int i = 0;
        while (!(fallback = mb->GetMember(i)) || !fallback->IsAlive()) {
            i++;
            if (i > 6)
                return;
        }
    }
    for (int i = 0; i < 8; i++)
        if (ma->GetMember(i) && !out[i])
            out[i] = fallback;
}

// 0x6ca530
CTaskAllocatorKillThreatsDriveby::CTaskAllocatorKillThreatsDriveby(CPed* ped)
    : target(ped), field_8(0), field_c(0), field_10(false), field_11(false) {
    if (target)
        ((CEntity*)target)->RegisterReference((CEntity**)&target);
}

// 0x6ca590
int CTaskAllocatorKillThreatsDriveby::GetType() { return 11; }

// 0x6ca5a0
CTaskAllocatorKillThreatsDriveby::~CTaskAllocatorKillThreatsDriveby() {
    if (target)
        ((CEntity*)target)->CleanUpOldReference((CEntity**)&target);
}

// 0x6ca600
CTaskAllocator* CTaskAllocatorKillThreatsDriveby::ProcessGroup(CPedGroupIntelligence* a0) {
    if (!field_10) {
        field_8 = gTimeMs;
        field_c = 0;
        field_10 = true;
    }
    if (field_10) {
        if (field_11) {
            field_8 = gTimeMs;
            field_11 = false;
        }
        if (field_8 + field_c <= gTimeMs) {
            field_8 = gTimeMs;
            field_c = 5000;
            field_10 = true;
            AllocateTasks((CPedGroupIntelligence*)((intptr_t)a0));
        }
    }
    return this;
}

// 0x6ca670
void CTaskAllocatorKillThreatsDriveby::AllocateTasks(CPedGroupIntelligence* a0) {
    CPedGroupIntelligence* intel = a0;
    intel->FlushPairTasksOf(intel->pairs_c, 0);
    intel->FlushPairTasksOf(intel->pairs_ac, 0);
    CPedGroup* group = intel->group;
    CPedGroupMembership* m = &group->membership;
    if (!target)
        return;
    CTask* t = target->m_intelligence->m_TaskMgr.FindTaskByTypeInSlot(3, 0xf3);
    if (t) {
        int gid = ((CTaskComplexKillPedGroupOnFoot*)t)->m_grpId;
        if (&gPedGroups[gid] == group) {
            printf("ComputeKillThreatsDriveby() - threat ped already in group\n");
            return;
        }
        CPed* nearest[8];
        Func_6ca260(&gPedGroups[gid], group, nearest);
        for (int i = 0; i < 8; i++) {
            CPed* p = m->GetMember(i);
            if (!p || p->IsPlayer())
                continue;
            if (p->m_nPedFlags & 0x100) {
                if (p->m_pVehicle->m_driver == p)
                    continue;
                CTaskSimpleGangDriveBy gdb(nearest[i], 0, 60.0f, 0x5a, 8, 0);
                CTaskSimpleNone none;
                intel->SetTask_614150(p, true, &gdb, false, &none, -1);
            } else {
                CTaskComplexKillPedGroupOnFoot kpg(gid, nearest[i]);
                CTaskSimpleNone none;
                intel->SetTask_614150(p, true, &kpg, false, &none, -1);
            }
        }
        g_c97e88.Add(0x18, m->GetLeader());
        return;
    }
    for (int g = 0; g < 8; g++) {
        CPed* p = m->GetMember(g);
        if (!p || p->IsPlayer())
            continue;
        if (p->m_nPedFlags & 0x100) {
            if (p->m_pVehicle->m_driver == p)
                continue;
            CTaskSimpleGangDriveBy gdb(target, 0, 60.0f, 0x5a, 8, 0);
            CTaskSimpleNone none;
            intel->SetTask_614150(p, true, &gdb, false, &none, -1);
        } else {
            CTaskComplexSequence seq;
            CTask* kill = new CTaskComplexKillPedOnFoot(target, -1, 0, 0, 0, 1);
            seq.AddTask(kill);
            CTaskSimpleLookAbout* look = new CTaskSimpleLookAbout(RandomRange(1000, 2000));
            seq.AddTask(look);
            CTaskSimpleNone none;
            intel->SetTask_614150(p, true, &seq, false, &none, -1);
        }
    }
    g_c97e88.Add(0x17, m->GetLeader());
}

// 0x6caab0 target: ??1CTaskAllocatorAttack@@UAE@XZ

// 0x6cab20
CTaskAllocator* CTaskAllocatorAttack::ProcessGroup(CPedGroupIntelligence* a0) {
    if (timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = false;
        }
        if (gTimeMs < timer.length + timer.start)
            return this;
    }
    CTaskAllocatorAttack::AllocateTasks((CPedGroupIntelligence*)((intptr_t)a0));
    return this;
}

// 0x6cab70
CTaskAllocator* CTaskAllocatorPlayerCommandAttack::ProcessGroup(CPedGroupIntelligence* a0) {
    if (timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = false;
        }
        if (gTimeMs < timer.length + timer.start)
            goto check;
    }
    CTaskAllocatorAttack::AllocateTasks((CPedGroupIntelligence*)((intptr_t)a0));
check:
    return IsFinished((CPedGroupIntelligence*)((intptr_t)a0)) ? 0 : this;
}

// each member not a player: kill the threat (its group: the nearest member, 0x6ca260), then say so
// 0x6cabd0
void CTaskAllocatorKillThreatsBasic::AllocateTasks(CPedGroupIntelligence* a0) {
    CPedGroupIntelligence* intel = a0;
    intel->FlushPairTasksOf(intel->pairs_c, 0);
    intel->FlushPairTasksOf(intel->pairs_ac, 0);
    CPedGroup* group = intel->group;
    CPedGroupMembership* m = &group->membership;
    if (!target)
        return;
    CPedGroup* threats = FindPedGroupOf(target);
    int what;
    if (!threats) {
        for (int i = 0; i < 8; i++) {
            CPed* ped = m->GetMember(i);
            if (ped && !ped->IsPlayer()) {
                CTaskComplexSequence seq;
                seq.AddTask(new CTaskComplexKillPedOnFoot(target, -1, 0, 0, 0, 1));
                seq.AddTask(NewLookAbout_6c9());
                CTaskSimpleNone none;
                intel->SetTask_614150(ped, true, &seq, false, &none, -1);
            }
        }
        what = 23;
    } else {
        int g = GetPedGroupIndex(threats);
        if (&gPedGroups[g] == group) {
            printf("ComputeKillThreatsBasicResponse() - threat ped already in group\n");
            return;
        }
        CPed* victims[8];
        Func_6ca260(group, &gPedGroups[g], victims);
        for (int i = 0; i < 8; i++) {
            CPed* ped = m->GetMember(i);
            if (ped && !ped->IsPlayer()) {
                CTaskComplexKillPedGroupOnFoot kill(g, victims[i]);
                CTaskSimpleNone none;
                intel->SetTask_614150(ped, true, &kill, false, &none, -1);
            }
        }
        what = 24;
    }
    g_c97e88.Add(what, m->GetLeader());
}

// the same, but armed members whose weapon 0x76dcb0 fails seek cover until the target is dead
// 0x6caea0
void CTaskAllocatorKillThreatsBasicRandomGroup::AllocateTasks(CPedGroupIntelligence* a0) {
    CPedGroupIntelligence* intel = a0;
    intel->FlushPairTasksOf(intel->pairs_c, 0);
    intel->FlushPairTasksOf(intel->pairs_ac, 0);
    CPedGroup* group = intel->group;
    CPedGroupMembership* m = &group->membership;
    if (!target)
        return;
    CPedGroup* threats = FindPedGroupOf(target);
    int what;
    if (!threats) {
        for (int i = 0; i < 8; i++) {
            CPed* ped = m->GetMember(i);
            if (ped && !ped->IsPlayer()) {
                if (ped->m_weapons[ped->m_currentWeaponSlot].Func_76dcb0() && !target->m_weapons[target->m_currentWeaponSlot].Func_76dcb0()) {
                    CTaskComplexSeekCoverUntilTargetDead cover(target);
                    CTaskSimpleNone none;
                    intel->SetTask_614150(ped, true, &cover, false, &none, -1);
                    continue;
                }
                CTaskComplexSequence seq;
                seq.AddTask(new CTaskComplexKillPedOnFoot(target, -1, 0, 0, 0, 1));
                seq.AddTask(new CTaskSimpleLookAbout(RandomRange(1000, 2000)));
                CTaskSimpleNone none;
                intel->SetTask_614150(ped, true, &seq, false, &none, -1);
            }
        }
        what = 23;
    } else {
        int g = GetPedGroupIndex(threats);
        if (&gPedGroups[g] == group) {
            printf("ComputeKillThreatsBasicResponse() - threat ped already in group\n");
            return;
        }
        CPed* victims[8];
        Func_6ca260(group, &gPedGroups[g], victims);
        for (int i = 0; i < 8; i++) {
            CPed* ped = m->GetMember(i);
            if (ped && !ped->IsPlayer()) {
                if (ped->m_weapons[ped->m_currentWeaponSlot].Func_76dcb0() && !target->m_weapons[target->m_currentWeaponSlot].Func_76dcb0()) {
                    CTaskComplexSeekCoverUntilTargetDead cover(g);
                    CTaskSimpleNone none;
                    intel->SetTask_614150(ped, true, &cover, false, &none, -1);
                    continue;
                }
                CTaskComplexKillPedGroupOnFoot kill(g, victims[i]);
                CTaskSimpleNone none;
                intel->SetTask_614150(ped, true, &kill, false, &none, -1);
            }
        }
        what = 24;
    }
    g_c97e88.Add(what, m->GetLeader());
}

template struct ObjectPool<CTaskAllocatorPoolSlot>;
// 0x6caa90 target: ?GetId@?$ObjectPool@UCTaskAllocatorPoolSlot@@@@QAEHH@Z
// 0x6cb2d0 target: ?New@?$ObjectPool@UCTaskAllocatorPoolSlot@@@@QAEPAUCTaskAllocatorPoolSlot@@XZ
// 0x6cb330 target: ?Delete@?$ObjectPool@UCTaskAllocatorPoolSlot@@@@QAEXPAUCTaskAllocatorPoolSlot@@@Z

// 0x6cb350 target: ??2CTaskAllocator@@SAPAXI@Z
void* CTaskAllocator::operator new(size_t size) { return gTaskAllocatorPool->New(); }

// 0x6cb360 target: ??3CTaskAllocator@@SAXPAX@Z
void CTaskAllocator::operator delete(void* obj) {
    gTaskAllocatorPool->Delete((CTaskAllocatorPoolSlot*)obj);
}

// 0x6cb390 target: ??_GCTaskAllocatorKillOnFoot@@UAEPAXI@Z

// 0x6cb410 target: ??_GCTaskAllocatorAttack@@UAEPAXI@Z

// 0x6cb4a0 target: ??_GCTaskAllocatorKillThreatsBasic@@UAEPAXI@Z

// 0x6cb520 target: ??_GCTaskAllocatorKillThreatsDriveby@@UAEPAXI@Z
// 0x6cb5a0 target: ??_GCTaskAllocator@@UAEPAXI@Z

// 0x6cb5e0 target: ??_GCTaskAllocatorPlayerCommandAttack@@UAEPAXI@Z
