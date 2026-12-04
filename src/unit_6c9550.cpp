// units.txt row 0x6c9550-0x6cb669: the CTaskAllocator family (RTTI names): group task allocators that
// give each member of a ped group a kill / attack task. Placeholder names (Func_<addr>, field_<off>).
#include "TaskAllocator.h"
#include "Pool.h"
#include "PedGroup.h"
#include "Ped.h"
#include "Task.h"
#include "Speech.h"
#include "Unk_6c7ba2.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include <stdio.h>
#include <stdlib.h>
#include <float.h>

extern ObjectPool<CTaskAllocatorPoolSlot>* gTaskAllocatorPool; // 0xc018d4
extern unsigned gTimeMs;                                       // 0xc0fd74
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern char g_ca70b4;                                                          // 0xca70b4 forces the place-around-cover path of 0x6c96c0
extern float g_8a3120;                                                         // 0x8a3120 30.0
extern double g_8a1cf8;                                                        // 0x8a1cf8 1/32768
extern double g_8a8d20;                                                        // 0x8a8d20 -1000.0
extern float g_8a251c;                                                         // 0x8a251c 8.0
extern float g_8a3e6c;                                                         // 0x8a3e6c FLT_MAX
extern CSpeech g_c97e88;                                                       // 0xc97e88
CPed* FindPlayerPed(int i);                                                    // 0x560ee0
void Func_6c8eb0(CUnk_6c7ba2_4* peds, float x, float y, float z);              // 0x6c8eb0
void Func_6c9090(CUnk_6c7ba2_4* peds);                                         // 0x6c9090
void Func_6c9260(float x, float y, float z, float maxDist);                    // 0x6c9260
void Func_6c7ea0(CPed* ped, CPed** out);                                       // 0x6c7ea0
__declspec(noinline) void Func_6ca260(CPedGroup* a, CPedGroup* b, CPed** out); // 0x6ca260 (the original never inlines it)
int RandomRange(int lo, int hi);                                               // 0x407320

class CUnk_6c9550 {
public:
    unsigned char Func_6caa90(int a0);
    char pad_0[0x4];
    unsigned char* field_4; // +0x4
};

static inline CVector* Pos_6c9(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
// a look-about of 1 to 2 s (the original's random number inlined)
static inline CTask* NewLookAbout_6c9() { return new CTaskSimpleLookAbout(1000 - (int)((float)(rand() & 0xffff) * g_8a1cf8 * g_8a8d20)); }

// 0x6c9550
CTaskAllocator::~CTaskAllocator() {}

// 0x6c9560
int CTaskAllocator::ProcessGroup(int a0) { return 0; }

// 0x6c9590
CTaskAllocatorKillOnFoot::CTaskAllocatorKillOnFoot(CPed* t, int group) : target(t), field_8(group) {
    if (t)
        ((CEntity*)t)->RegisterReference((void**)&target);
}

// 0x6c95f0
int CTaskAllocatorKillOnFoot::GetType() { return 4; }

// 0x6c9600
CTaskAllocatorKillOnFoot::~CTaskAllocatorKillOnFoot() {
    if (target)
        ((CEntity*)target)->CleanUpOldReference((void**)&target);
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
// with g_ca70b4 or an unarmed target the armed members are first placed around cover near the target
// 0x6c96c0
void CTaskAllocatorKillOnFoot::AllocateTasks(int a0) {
    CPedGroupIntelligence* intel = (CPedGroupIntelligence*)a0;
    CUnk_6c7ba2_4 members;
    CUnk_6c7ba2_4 placed;
    members.Func_6c7cd0();
    placed.Func_6c7cd0();
    g_ca6e78.Func_6c7e40();
    members.Func_6c7d40(&intel->group->membership);
    if (intel->group->membership.GetLeader() && intel->group->membership.GetLeader()->IsPlayer())
        members.Func_6c8310();
    if (g_ca70b4 || (target && !target->m_weapons[target->m_currentWeaponSlot].Func_76dcb0())) {
        placed.Func_6c8480(&members);
        CVector* p = Pos_6c9(target);
        Func_6c9260(p->x, p->y, p->z, g_8a3120);
        p = Pos_6c9(target);
        Func_6c8eb0(&placed, p->x, p->y, p->z);
        for (int i = 0; i < placed.count; i++) {
            CPed* ped = placed.peds[i];
            CTask* t = intel->GetPairTask(ped, intel->pairs_c);
            if (t && Func_6c9660(t->GetTaskType()))
                continue;
            CTaskComplexSequence seq;
            if ((ped->field_46c & 0x100) && ped->field_58c)
                seq.AddTask(new CTaskComplexLeaveCar(((intptr_t)ped->field_58c), 0, 0, 1, 0));
            CTask* kill;
            if (field_8 == -1) {
                seq.AddTask(new CTaskComplexKillPedOnFoot((CReferenced*)target, -1, 0, 0, 0, 2));
                kill = NewLookAbout_6c9();
            } else {
                kill = new CTaskComplexKillPedGroupOnFoot(field_8, (CReferenced*)target);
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
        if ((ped->field_46c & 0x100) && ped->field_58c)
            seq.AddTask(new CTaskComplexLeaveCar(((intptr_t)ped->field_58c), 0, 0, 1, 0));
        CTask* kill;
        if (field_8 == -1)
            kill = new CTaskComplexKillPedOnFoot((CReferenced*)target, -1, 0, 0, 0, 1);
        else
            kill = new CTaskComplexKillPedGroupOnFoot(field_8, (CReferenced*)target);
        seq.AddTask(kill);
        intel->SetTask_612fe0(ped, &seq, intel->pairs_c, -1, false);
    }
}

// 0x6c9be0
CTaskAllocatorAttack::CTaskAllocatorAttack(CPed* t, int group, CPed* ped) : target(t), field_8(group), field_c(ped) {
    timer.start = 0;
    timer.length = 0;
    timer.set = false;
    timer.reset = false;
    if (target)
        ((CEntity*)target)->RegisterReference((void**)&target);
    if (field_c)
        ((CEntity*)field_c)->RegisterReference((void**)&field_c);
}

// 0x6c9c60
int CTaskAllocatorAttack::GetType() { return 1; }

// 0x6c9c70
CTaskAllocatorAttack::~CTaskAllocatorAttack() {
    if (target)
        ((CEntity*)target)->CleanUpOldReference((void**)&target);
    if (field_c)
        ((CEntity*)field_c)->CleanUpOldReference((void**)&field_c);
}

// 0x6c9d70
bool CTaskAllocator::IsFinished(int a0) {
    CPedGroupIntelligence* intelligence = (CPedGroupIntelligence*)a0;
    for (int i = 0; i < 8; ++i)
        if (intelligence->pairs_c[i].task)
            return false;
    return true;
}

// 0x6c9da0
void CTaskAllocatorAttack::AllocateTasks(int a0) {
    timer.start = gTimeMs;
    timer.length = 3000;
    timer.set = true;
    CTaskAllocatorKillOnFoot kill(target, field_8);
    kill.CTaskAllocatorKillOnFoot::AllocateTasks(a0);
}

// 0x6c9e50
CTaskAllocatorPlayerCommandAttack::CTaskAllocatorPlayerCommandAttack(CPed* t, int group, int pedType)
    : CTaskAllocatorAttack(t, group, FindPlayerPed(-1)) {
    field_1c = pedType;
}

// 0x6c9ee0
int CTaskAllocatorPlayerCommandAttack::GetType() { return 6; }

// every member: kill the ped (of the type) 0x6c9090 shares out to it, then stand still
// 0x6c9ef0
void CTaskAllocatorPlayerCommandAttack::AllocateTasks(int a0) {
    CPedGroupIntelligence* intel = (CPedGroupIntelligence*)a0;
    CUnk_6c7ba2_4 members;
    members.Func_6c7cd0();
    if (field_1c < 0) {
        if (target)
            CTaskAllocatorAttack::AllocateTasks(a0);
        return;
    }
    timer.start = gTimeMs;
    timer.length = 3000;
    timer.set = true;
    members.Func_6c7d40(&intel->group->membership);
    if (intel->group->membership.GetLeader() && intel->group->membership.GetLeader()->IsPlayer())
        members.Func_6c8310();
    members.Func_6c83b0(field_1c);
    g_ca6fb8.Func_6c82a0(field_1c);
    Func_6c9090(&members);
    for (int i = 0; i < members.count; i++) {
        CPed* ped = members.peds[i];
        CTaskComplexSequence seq;
        if ((ped->field_46c & 0x100) && ped->field_58c)
            seq.AddTask(new CTaskComplexLeaveCar(((intptr_t)ped->field_58c), 0, 0, 1, 0));
        CPed* victim;
        Func_6c7ea0(ped, &victim);
        seq.AddTask(new CTaskComplexKillPedOnFoot((CReferenced*)victim, -1, 0, 0, 0, 2));
        seq.AddTask(new CTaskSimpleStandStill(999999, true, false, g_8a251c));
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
        ((CEntity*)target)->RegisterReference((void**)&target);
}

// 0x6ca180
int CTaskAllocatorKillThreatsBasic::GetType() { return 9; }

// 0x6ca190
CTaskAllocatorKillThreatsBasic::~CTaskAllocatorKillThreatsBasic() {
    if (target)
        ((CEntity*)target)->CleanUpOldReference((void**)&target);
}

// 0x6ca1f0
int CTaskAllocatorKillThreatsBasic::ProcessGroup(int a0) {
    if (!timer.set) {
        timer.start = gTimeMs;
        timer.length = 0;
        timer.set = true;
        if (!timer.set)
            return (intptr_t)this;
    }
    if (timer.reset) {
        timer.start = gTimeMs;
        timer.reset = false;
    }
    if (timer.length + timer.start <= gTimeMs) {
        timer.start = gTimeMs;
        timer.length = 5000;
        timer.set = true;
        AllocateTasks(a0);
    }
    return (intptr_t)this;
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
    float big = g_8a3e6c;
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
            big = g_8a3e6c;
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
        ((CEntity*)target)->RegisterReference((void**)&target);
}

// 0x6ca590
int CTaskAllocatorKillThreatsDriveby::GetType() { return 11; }

// 0x6ca5a0
CTaskAllocatorKillThreatsDriveby::~CTaskAllocatorKillThreatsDriveby() {
    if (target)
        ((CEntity*)target)->CleanUpOldReference((void**)&target);
}

// 0x6ca600
int CTaskAllocatorKillThreatsDriveby::ProcessGroup(int a0) {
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
            AllocateTasks(a0);
        }
    }
    return (intptr_t)this;
}

// 0x6ca670
void CTaskAllocatorKillThreatsDriveby::AllocateTasks(int a0) {
    CPedGroupIntelligence* intelligence = (CPedGroupIntelligence*)a0;
    for (int i = 0; i < 8; ++i) {
        delete intelligence->pairs_c[i].task;
        intelligence->pairs_c[i].task = 0;
    }
    for (int i = 0; i < 8; ++i) {
        delete intelligence->pairs_ac[i].task;
        intelligence->pairs_ac[i].task = 0;
    }
    if (target)
        gta_missing_at(0x6ca6c9, "drive-by group task allocation");
}

// 0x6caa90
unsigned char CUnk_6c9550::Func_6caa90(int a0) { return field_4[a0] & 127; }

// 0x6caab0 target: ??1CTaskAllocatorAttack@@UAE@XZ

// 0x6cab20
int CTaskAllocatorAttack::ProcessGroup(int a0) {
    if (timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = false;
        }
        if (gTimeMs < timer.length + timer.start)
            return (intptr_t)this;
    }
    CTaskAllocatorAttack::AllocateTasks(a0);
    return (intptr_t)this;
}

// 0x6cab70
int CTaskAllocatorPlayerCommandAttack::ProcessGroup(int a0) {
    if (timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = false;
        }
        if (gTimeMs < timer.length + timer.start)
            goto check;
    }
    CTaskAllocatorAttack::AllocateTasks(a0);
check:
    return IsFinished(a0) ? 0 : (intptr_t)this;
}

// each member not a player: kill the threat (its group: the nearest member, 0x6ca260), then say so
// 0x6cabd0
void CTaskAllocatorKillThreatsBasic::AllocateTasks(int a0) {
    CPedGroupIntelligence* intel = (CPedGroupIntelligence*)a0;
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
                seq.AddTask(new CTaskComplexKillPedOnFoot((CReferenced*)target, -1, 0, 0, 0, 1));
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
                CTaskComplexKillPedGroupOnFoot kill(g, (CReferenced*)victims[i]);
                CTaskSimpleNone none;
                intel->SetTask_614150(ped, true, &kill, false, &none, -1);
            }
        }
        what = 24;
    }
    g_c97e88.Func_61e970(what, m->GetLeader());
}

// the same, but armed members whose weapon 0x76dcb0 fails seek cover until the target is dead
// 0x6caea0
void CTaskAllocatorKillThreatsBasicRandomGroup::AllocateTasks(int a0) {
    CPedGroupIntelligence* intel = (CPedGroupIntelligence*)a0;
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
                    CTaskComplexSeekCoverUntilTargetDead cover((CReferenced*)target);
                    CTaskSimpleNone none;
                    intel->SetTask_614150(ped, true, &cover, false, &none, -1);
                    continue;
                }
                CTaskComplexSequence seq;
                seq.AddTask(new CTaskComplexKillPedOnFoot((CReferenced*)target, -1, 0, 0, 0, 1));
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
                CTaskComplexKillPedGroupOnFoot kill(g, (CReferenced*)victims[i]);
                CTaskSimpleNone none;
                intel->SetTask_614150(ped, true, &kill, false, &none, -1);
            }
        }
        what = 24;
    }
    g_c97e88.Func_61e970(what, m->GetLeader());
}

template struct ObjectPool<CTaskAllocatorPoolSlot>;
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
