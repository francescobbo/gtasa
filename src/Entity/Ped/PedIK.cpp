#include "Common.h"
#include "Maths.h"
#include "Vehicle.h"
#include "IkMgr.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "PlayerPedData.h"
#include "AnimBlendClumpData.h"
#include "Camera.h"
#include "PedGroup.h"
#include "Placer_6196d0.h"
#include "PedIntelligence.h"
#include "Task.h"
#include "TaskAllocator.h"
#include "PedGroupDefaultTaskAllocator.h"
#include "GroupDecisionParams.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include <math.h>
#include <stdlib.h>
#include "Weapon.h"
#include "WeaponEffectRecord.h"
#include "ColModel.h"
#include "IdMatchSet.h"
#include "DecisionMakers.h"
#include "EventGroup.h"
#include "EventHandler.h"
#include "BaseModelInfo.h"
#include <new>
#ifdef GTA_PORT
#include "Timer.h"
#endif
#include "Vector2D.h"
#include "GangFollowerOffsets.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "rw_api.h"
#include "World.h"
#include "TheScripts.h"
#include "AnimBlendAggregate.h"
#include "PedPopulation.h"
#include "Radar.h"
#include "RwHelpers.h"
#include "Streaming.h"
#include "VisibilityPlugins.h"
#include "PedGroupIntelligence.h"
#include "PedGroupResponses.h"
#include "PedGroupTaskAllocation.h"
#include "PedIK.h"
char gPedGroupActive[8]; // 0xc96768
WeaponEffectRecord gWeaponEffects_d162e8[21]; // 0xd162e8
char g_c96770; // 0xc96770
int g_c96774; // 0xc96774
__declspec(noinline) class CTaskAllocator* Func_617e50(CEvent* e, CPedGroup* g); // 0x617e50 (kept out of line: 0x618090 calls it) the task allocator for a group event
// Boundary: unproven: one object at 0x617381-0x61aec0 (no split evidence). Dominant class CPedIK by
// function count (9); the same range also has CPedGroup / CPedGroupMembership / CPedGroupIntelligence methods, CPlacer,
// CIdMatchSet, CGroupDecisionParams and CWeaponInfo ones.
// 0x617381-0x61aec0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// script-created 3d markers / search lights (8 of 0x2d4 at 0xc96788): active flags at 0xc96768
// ---- group event responses (0x617e50): per event type, the response task (+0xe) against the
// event's ped (+0x14), as a task allocator
// the allocators by response (group, the event's ped, the reacting ped, ...)
char g_c97e20; // 0xc97e20
float gArmLimits[6] = {0.87266463f, -0.87266463f, 0.05235988f, 1.0471976f, -0.9599311f, 0.08726647f}; // 0x945694 the arm limits (0x619950)
CVector gAxisX = CVector(1.0f, 0.0f, 0.0f);                                               // 0x9456dc (1, 0, 0)
CVector gAxisZ = CVector(0.0f, 0.0f, 1.0f); // 0x9456f4 (0, 0, 1)
char g_945718 = 1; // 0x945718
// static initializers (.text$yc 0x898fa0-) and the globals they set
// 0x89bbb0 target: ??__EgPedGroups@@YAXXZ
// 0x89dc00 target: ??__FgPedGroups@@YAXXZ
CPedGroup gPedGroups[8]; // 0xc96780
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_PedIK1 = 0.0004f; // 0x945324
// 0x89bb10 target: ??__EgGameAccelerationConstX10_PedIK1@@YAXXZ
float gGameAccelerationConstX10_PedIK1 = gGameAccelerationConst_PedIK1 * 10.0; // 0xc96750
float gGameAccelerationConst_PedIK2 = 0.0004f; // 0x945644
// 0x89bb30 target: ??__EgGameAccelerationConstX10_PedIK2@@YAXXZ
float gGameAccelerationConstX10_PedIK2 = gGameAccelerationConst_PedIK2 * 10.0; // 0xc96778
float gGameAccelerationConst_PedIK3 = 0.0004f; // 0x945710
// 0x89bbe0 target: ??__EgGameAccelerationConstX10_PedIK3@@YAXXZ
float gGameAccelerationConstX10_PedIK3 = gGameAccelerationConst_PedIK3 * 10.0; // 0xc97e24

// ---- 0x6186a0 / 0x618be0 draft helpers (names and ecx objects are placeholders, see shortcut notes)

static inline CPedGroup* PlayerGroup_617() {
    return &gPedGroups[FindPlayerPed(-1)->m_playerData->m_nPlayerGroup];
}
static inline bool InGroup_617(CPedGroup* g, CPed* o) {
    for (int i = 0; i < 7; i++)
        if (g->membership.members[i] == o)
            return true;
    return g->membership.leader == o;
}

// event 0x5c: the leader gets the event's lean-on-vehicle task (a stand-in local; the original
// also builds an unused CTaskSimpleNone, sic)
// 0x6158a0
class CTaskAllocator* Func_6158a0(CEvent* e, CPedGroup* g, CPed* p) {
    CPed* leader = g->membership.leader;
    if (leader) {
        CTaskGoToVehicleAndLean task(((CEventLeanOnVehicle*)e)->m_vehicle, ((CEventLeanOnVehicle*)e)->m_leanAnimDurationInMs);
        {
            CTaskSimpleNone none; // unused, the original builds one here too (sic)
            g->intel.SetTask_612fe0(leader, (CTask*)&task, g->intel.pairs_c, -1, false);
        }
    }
    return 0;
}

// response 0x5e4: about a quarter of the followers hassle o (CTaskGangHasslePed, 8-12 s); the
// original also builds an unused CTaskSimpleNone each time (sic)
// responses 0x5e5 / 0x5ed: o within 12 of the leader: every member hassles o's car (an automobile
// with a free seat, only when b is clear) or o (mode 2 when b, else 1; 12-20 s)
// 0x615ac0
class CTaskAllocator* Func_615ac0(CPedGroup* g, CPed* o, CPed* p, bool b) {
    if (!o)
        return 0;
    CPed* leader = g->membership.leader;
    if (!leader)
        return 0;
    CVector* lp = leader->m_matrix ? &leader->m_matrix->pos : (CVector*)&leader->m_placement;
    CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
    CVector d;
    d.x = op->x - lp->x;
    d.y = op->y - lp->y;
    d.z = op->z - lp->z;
    float d2 = d.z * d.z + d.x * d.x + d.y * d.y;
    if (d2 > 144.0f)
        return 0;
    CPed** m = g->membership.members;
    if ((o->m_nPedFlags & 0x100) && o->m_pVehicle && !o->m_pVehicle->m_nVehicleSubType) {
        if (b)
            return 0;
        for (int n = 8; n; n--, m++) {
            if (*m && o->m_pVehicle->GetSpareHasslePosId() != -1) {
                CTaskGangHassleVehicle task(o->m_pVehicle, -1, 0, 0.25f, 0.65f);
                {
                    CTaskSimpleNone none; // unused, sic
                    g->intel.SetTask_612fe0(*m, (CTask*)&task, g->intel.pairs_c, -1, false);
                }
            }
        }
        return 0;
    }
    for (int n = 8; n; n--, m++) {
        if (*m) {
            CTaskGangHasslePed task(o, b ? 2 : 1, 12000, 20000);
            g->intel.SetTask_612fe0(*m, &task, g->intel.pairs_c, -1, false);
        }
    }
    return 0;
}

// 0x615d70
class CTaskAllocator* Func_615d70(CPedGroup* g, CPed* o, CPed* p) {
    if (o) {
        CPed** m = g->membership.members;
        for (int n = 7; n; n--, m++) {
            float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
            if ((int)(r * 100.0) > 0x4b && *m) {
                CTaskGangHasslePed task(o, 0, 8000, 12000);
                {
                    CTaskSimpleNone none; // unused, sic
                    g->intel.SetTask_612fe0(*m, &task, g->intel.pairs_c, -1, false);
                }
            }
        }
    }
    return 0;
}

// response 0x5e2 (a drug deal): when o is doing task 0x390, the group's leader has +0x534 == 1
// and o is not a player: the follower nearest o (4..10 away) gets o's "CompDoDealResp" task, o a
// CEventCreatePartnerTask for it and the group +0 o; the other members look at that follower
// 0x615fd0
class CTaskAllocator* Func_615fd0(CPedGroup* g, CPed* o, CPed* p) {
    if (!o || !o->m_intelligence->m_TaskMgr.FindActiveTaskByType(0x390))
        return 0;
    CPed* leader = g->membership.leader;
    if (!leader || leader->m_nMoveState != 1)
        return 0;
    int type = o->m_pedType;
    if (!type || type == 1)
        return 0;
    CPed* best = 0;
    float bestD = 999999.0f;
    CPed** m = g->membership.members;
    for (int n = 7; n; n--, m++) {
        CPed* q = *m;
        if (!q)
            continue;
        CVector* qp = q->m_matrix ? &q->m_matrix->pos : (CVector*)&q->m_placement;
        CVector* op = o->GetPosition();
        CVector d;
        d.x = op->x - qp->x;
        d.y = op->y - qp->y;
        d.z = op->z - qp->z;
        float d2 = d.z * d.z + d.x * d.x + d.y * d.y;
        if (bestD > d2) {
            bestD = d2;
            best = q;
        }
    }
    if (!best || bestD < 16.0f || bestD > 100.0)
        return 0;
    CVector zero;
    zero.x = zero.y = zero.z = 0.0f;
    CTaskComplexPartnerDeal task("CompDoDealResp", o, true, 0.0f, zero);
    {
        CTaskSimpleNone none; // unused, sic
        g->intel.SetTask_612fe0(best, &task, g->intel.pairs_c, -1, false);
    }
    CEventCreatePartnerTask ev(0, best, false, 0.0f);
    o->m_intelligence->GetEventGroup()->Add(&ev, false);
    m = g->membership.members;
    for (int n = 8; n; n--, m++) {
        CPed* q = *m;
        if (q && q != best)
            gIkMgr.LookAt("CompDoDealResp", q, best, RandomRange(3000, 6000), 5, 0, true, 0.25f, 500, 3, 0);
    }
    g->field_0 = o;
    return 0;
}

// response 0x5e3 (a greeting): as 0x615fd0 with "CompGreetResp" and a random greeting 0..5 (the
// partner event's type is that + 1)
// 0x616260
class CTaskAllocator* Func_616260(CPedGroup* g, CPed* o, CPed* p) {
    if (!o || !o->m_intelligence->m_TaskMgr.FindActiveTaskByType(0x390))
        return 0;
    CPed* leader = g->membership.leader;
    if (!leader || leader->m_nMoveState != 1)
        return 0;
    int type = o->m_pedType;
    if (!type || type == 1)
        return 0;
    CPed* best = 0;
    float bestD = 999999.0f;
    CPed** m = g->membership.members;
    for (int n = 7; n; n--, m++) {
        CPed* q = *m;
        if (!q)
            continue;
        CVector* qp = q->m_matrix ? &q->m_matrix->pos : (CVector*)&q->m_placement;
        CVector* op = o->GetPosition();
        CVector d;
        d.x = op->x - qp->x;
        d.y = op->y - qp->y;
        d.z = op->z - qp->z;
        float d2 = d.z * d.z + d.x * d.x + d.y * d.y;
        if (bestD > d2) {
            bestD = d2;
            best = q;
        }
    }
    if (!best || bestD < 16.0f || bestD > 100.0)
        return 0;
    int greet = RandomRange(0, 6);
    CVector zero;
    zero.x = zero.y = zero.z = 0.0f;
    CTaskComplexPartnerGreet task("CompGreetResp", o, 1, 0.0f, greet, zero);
    {
        CTaskSimpleNone none; // unused, sic
        g->intel.SetTask_612fe0(best, &task, g->intel.pairs_c, -1, false);
    }
    CEventCreatePartnerTask ev(greet + 1, best, false, 0.0f);
    o->m_intelligence->GetEventGroup()->Add(&ev, false);
    m = g->membership.members;
    for (int n = 8; n; n--, m++) {
        CPed* q = *m;
        if (q && q != best)
            gIkMgr.LookAt("CompGreetResp", q, best, RandomRange(3000, 6000), 5, 0, true, 0.25f, 500, 3, 0);
    }
    g->field_0 = o;
    return 0;
}

// response 0x5eb: every non-player member (followers and leader) signals at o
// 0x616500
class CTaskAllocator* Func_616500(CPedGroup* g, CPed* o, CPed* p) {
    if (o) {
        CPed** m = g->membership.members;
        for (int n = 8; n; n--, m++) {
            CPed* q = *m;
            if (q && !q->IsPlayer()) {
                CTaskComplexSignalAtPed task(o, -1, 0);
                {
                    CTaskSimpleNone none; // unused, sic
                    g->intel.SetTask_612fe0(q, &task, g->intel.pairs_c, -1, false);
                }
            }
        }
    }
    return 0;
}

// the member (followers and leader, not ped) nearest to ped, its squared distance in *dist (if given)
// 0x616970
CPed* CPedGroup::GetClosestGroupPed(CPed* ped, float* dist) {
    float best = 100000000.0f;
    CPed* r = 0;
    CPed** m = membership.members;
    for (int n = 8; n; n--, m++) {
        CPed* q = *m;
        if (q && q != ped) {
            CVector* qp = q->m_matrix ? &q->m_matrix->pos : (CVector*)&q->m_placement;
            CVector* pp = ped->GetPosition();
            float dx = pp->x - qp->x, dy = pp->y - qp->y, dz = pp->z - qp->z;
            float d = dx * dx + dy * dy + dz * dz;
            if (best > d) {
                best = d;
                r = q;
            }
        }
    }
    if (dist)
        *dist = best;
    return r;
}

// the distance from the leader to its nearest follower (1e10 without a leader or followers); *out (when
// given) is set to the last follower looked at, not the nearest (as in the original)
// 0x616ae0
float CPedGroup::FindDistanceToNearestMember(CPed** out) {
    CPedGroup* g = this;
    float best = 10000000000.0f;
    CPed* leader = g->membership.leader;
    if (!leader)
        return best;
    for (int i = 0; i < 7; i++) {
        CPed* q = g->membership.members[i];
        if (!q)
            continue;
        CVector* qp = q->m_matrix ? &q->m_matrix->pos : (CVector*)&q->m_placement;
        CVector* lp = leader->GetPosition();
        float dx = qp->x - lp->x, dy = qp->y - lp->y, dz = qp->z - lp->z;
        float d = sqrtf(dy * dy + dx * dx + dz * dz);
        if (d <= best)
            best = d;
        if (out)
            *out = q;
    }
    return best;
}

// every member released: references dropped, a non-player's blip removed, decision maker reset
// 0x616bd0
void CPedGroupMembership::Flush() {
    CPed** slot = members;
    for (int n = 8; n; n--, slot++) {
        if (!*slot)
            continue;
        (*slot)->CleanUpOldReference((CEntity**)slot);
        if (!(*slot)->IsPlayer()) {
            CPed* p = *slot;
            if (p->m_nThirdPedFlags & 0x2000) {
                ClearBlip(2, gPedPool->GetRef(p));
                (*slot)->m_nThirdPedFlags &= ~0x2000;
            }
            (*slot)->m_intelligence->RestorePedDecisionMakerType();
            if (leader && leader->m_playerData)
                (*slot)->m_nSecondPedFlags |= 0x100000;
        }
        *slot = 0;
    }
}

// p dropped from the group (as 0x613d10 for its index; 7 is the leader)
// 0x616d30
void CPedGroupMembership::RemoveMemberPed(CPed* p) {
    int i;
    for (i = 0; i < 8; i++)
        if (p == members[i])
            break;
    if (i == 8 || i == -1)
        return;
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

// 0x616e00
void CPedGroupMembership::PromoteFollower() {
    if (leader)
        return;
    int i;
    for (i = 0; i < 7; i++)
        if (members[i])
            break;
    if (i == 7)
        return;
    if (i == -1)
        return;
    CPed* p = members[i];
    RemoveMember(i);
    leader = p;
    p->RegisterReference((CEntity**)&leader);
    if (this != &gPedGroups[0].membership && p) {
        // sic: a search of group 0's followers whose result is not used
        for (CPed** q = gPedGroups[0].membership.members; q < gPedGroups[0].membership.members + 7; q++)
            if (*q == p)
                break;
    }
    if (!leader->IsPlayer())
        leader->m_intelligence->SetPedDecisionMakerType(0);
}

// a respect/like event (0x26/0x27): about a ped outside the player's group and this one
// 0x616ee0
class CTaskAllocator* Func_616ee0(CEvent* e, CPedGroup* g, CPed* p) {
    int task = ((CEventAcquaintancePed*)e)->field_e;
    CPed* o = ((CEventAcquaintancePed*)e)->m_AcquaintancePed;
    if (!o)
        return 0;
    if (g == PlayerGroup_617())
        return 0;
    CPedGroupMembership* pm = &PlayerGroup_617()->membership;
    for (int i = 0; i < 7; i++)
        if (pm->members[i] == o)
            return 0;
    if (pm->leader == o || o == g->field_0 || g->membership.IsMember(o))
        return 0;
    if (task == 0x5e2)
        return Func_615fd0(g, o, p);
    if (task == 0x5e3)
        return Func_616260(g, o, p);
    return 0;
}

// a damage event (0x14): about a ped outside this group, when this is not the player's group
// and the ped is not in it
// 0x616fb0
class CTaskAllocator* Func_616fb0(CEvent* e, CPedGroup* g, CPed* p) {
    int task = ((CEventSexyPed*)e)->field_e;
    CPed* o = ((CEventSexyPed*)e)->m_SexyPed;
    if (!o || InGroup_617(g, o))
        return 0;
    if (g == PlayerGroup_617())
        return 0;
    if (PlayerGroup_617()->membership.IsMember(o))
        return 0;
    if (task == 0x5e0)
        return Func_615940(g, o, p, RandomRange(3000, 5000), 1000);
    if (task == 0x5e4)
        return Func_615d70(g, o, p);
    return 0;
}

// 0x617390
void CPedGroup::Flush_617390() {
    membership.Flush();
    intel.Flush();
    field_2d0 = 0;
}

// 0x6173e0
int AddPedGroup() {
    int result = -1;
    for (int i = 0; i < 8; ++i) {
        if (!gPedGroupActive[i]) {
            gPedGroupActive[i] = 1;
            CPedGroup* group = &gPedGroups[i];
            group->membership.Flush();
            group->intel.Flush();
            group->field_2d0 = 0;
            result = i;
            break;
        }
    }
    return result;
}

// 0x617430
void RemoveGroup(int i) {
    if (!gPedGroupActive[i])
        return;
    gPedGroupActive[i] = 0;
    CPedGroup* g = &gPedGroups[i];
    g->membership.Flush();
    g->intel.Flush();
    g->field_2d0 = 0;
}

// 0x617470
void RemoveAllFollowers(int i) {
    if (!gPedGroupActive[i])
        return;
    CPedGroupMembership* m = &gPedGroups[i].membership;
    for (int k = 0; k < 8; k++)
        if (m->members[k] && k != 7)
            m->RemoveMember(k);
}

// every group flushed (0x617390 inlined)
// 0x617520
void CleanUpPedGroupsForShutDown() {
    for (unsigned int i = 0; i < 8; i++)
        gPedGroups[i].Flush_617390();
}

// 0x617560
void CPedGroupMembership::Flush_617560() { Flush(); }

// 0x6174c0
void InitScriptMarkers() {
    for (int i = 0; i < 8; i++) {
        if (gPedGroupActive[i]) {
            gPedGroupActive[i] = 0;
            gPedGroups[i].membership.Flush();
            gPedGroups[i].intel.Flush();
            gPedGroups[i].field_2d0 = 0;
        }
        gGroupIds_c96758[i] = 1;
    }
}

// 0x617570
void CPedGroupMembership::SetLeader(CPed* p) {
    if (p) {
        for (int i = 0; i < 7; i++)
            if (members[i] == p) {
                RemoveMemberPed(p);
                break;
            }
    }
    if (leader)
        RemoveMember(7);
    SetMember(p, 7);
    if (!group->field_2d0 && p->m_weapons[p->m_currentWeaponSlot].type == 0) {
        int model = Func_612050();
        if (model != -1)
            p->CreateHeldObject(model, 1);
    }
}

// 0x617600
void CPedGroupMembership::Process() {
    for (int i = 0; i < 8; i++) {
        CPed* p = members[i];
        if (p && !p->IsAlive() && (i != 7 || !leader->IsPlayer()))
            RemoveMember(i);
    }
    if (!leader) {
        PromoteFollower();
        if (!leader)
            return;
    }
    for (int i = 0; i < 7; i++) {
        CPed* p = members[i];
        if (!p || (p->m_nThirdPedFlags & 0x4000))
            continue;
        CPed* l = leader;
        CVector* lp = l->m_matrix ? &l->m_matrix->pos : (CVector*)&l->m_placement;
        CVector* pp = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
        CVector d;
        d.x = pp->x - lp->x;
        d.y = pp->y - lp->y;
        d.z = pp->z - lp->z;
        float d2 = d.y * d.y + d.x * d.x + d.z * d.z;
        float r2 = m_separationRange * m_separationRange;
        if (r2 < d2 && p->m_areaCode == l->m_areaCode)
            RemoveMember(i);
    }
}

// a hate/dislike event (0x24/0x25): about a ped outside the group
// 0x6177b0
class CTaskAllocator* Func_6177b0(CEvent* e, CPedGroup* g, CPed* p) {
    CPed* o = ((CEventAcquaintancePed*)e)->m_AcquaintancePed;
    if (!o || InGroup_617(g, o))
        return 0;
    switch (((CEventAcquaintancePed*)e)->field_e) {
        case 0x5de: return Func_6171a0(g, o, p, 0);
        case 0x5e0: return Func_615940(g, o, p, 99999999, 0);
        case 0x5e1: return Func_615e70(g, o, p, 0);
        case 0x5e5: return Func_615ac0(g, o, p, true);
        case 0x5e6: return Func_616720(e, g, p);
        case 0x5ec: return Func_613550(g, o, p);
        case 0x5ed: return Func_615ac0(g, o, p, false);
    }
    return 0;
}

// event 0x48
// 0x6178d0
class CTaskAllocator* ComputeResponseSeenCop(CEvent* e, CPedGroup* g, CPed* p) {
    CPed* o = ((CEventSeenCop*)e)->m_AcquaintancePed;
    CTaskAllocator* r = 0;
    switch (((CEventSeenCop*)e)->field_e) {
        case 0x5de: r = Func_6171a0(g, o, p, 0); break;
        case 0x5e1: r = Func_615e70(g, o, p, 0); break;
        case 0x5eb: r = Func_616500(g, o, p); break;
    }
    return r;
}

// the event's ped (+0x28 slot): becomes response 0x5de (attack) when the group may (not +0x2d0, the
// ped a player, the leader armed and not liking it); then 0x5de attack, 0x5e1 flee, 0x5e6 each alone
// 0x617930
CTaskAllocator* Func_617930(CEvent* e, CPedGroup* g, CPed* p) {
    CEntity* src = e->GetSourceEntity();
    if (!src || (src->m_type & 7) != 3)
        return 0;
    CPed* o = (CPed*)src;
    if (!g->field_2d0 && o->IsPlayer()) {
        CPed* l = g->membership.leader;
        if (l && !l->m_weapons[l->m_currentWeaponSlot].IsTypeMelee() && !(char)l->GetIntelligence()->IsFriendlyWith(o))
            ((CEventEditableResponse*)e)->field_e = 0x5de;
    }
    switch (((CEventEditableResponse*)e)->field_e) {
        case 0x5de: return Func_6171a0(g, o, p, 0);
        case 0x5e1: return Func_615e70(g, o, p, 0);
        case 0x5e6: return Func_616720(e, g, p);
    }
    return 0;
}

// the event's ped (+0x14): 0x5de attack, 0x5e1 flee, 0x5e6 each alone
// 0x617a20
CTaskAllocator* Func_617a20(CEvent* e, CPedGroup* g, CPed* p) {
    CEntity* src = ((CEventGunShot*)e)->m_firedBy;
    if (!src || (src->m_type & 7) != 3)
        return 0;
    switch (((CEventEditableResponse*)e)->field_e) {
        case 0x5de: return Func_6171a0(g, (CPed*)src, p, 0);
        case 0x5e1: return Func_615e70(g, (CPed*)src, p, 0);
        case 0x5e6: return Func_616720(e, g, p);
    }
    return 0;
}

// as 0x617a20; 0x5de flees instead when the event's ped is a player p likes and the group may not
// attack (+0x2d0); 0x5e7 leaves the vehicles (0x614eb0)
// 0x617aa0
CTaskAllocator* Func_617aa0(CEvent* e, CPedGroup* g, CPed* p) {
    CPed* src = ((CEventDraggedOutCar*)e)->m_CarJacker;
    if (!src || (src->m_type & 7) != 3)
        return 0;
    switch (((CEventEditableResponse*)e)->field_e) {
        case 0x5de:
            if (src->IsPlayer() && p && p->GetIntelligence()->Respects(src) && !g->field_2d0)
                return Func_615e70(g, src, p, 0);
            return Func_6171a0(g, src, p, 0);
        case 0x5e1: return Func_615e70(g, src, p, 0);
        case 0x5e6: return Func_616720(e, g, p);
        case 0x5e7: return Func_614eb0(e, g, p);
    }
    return 0;
}

// as 0x617930 for the ped at +0x14 (the switch takes the response before the change); 0x5df kills
// it on foot
// 0x617ba0
CTaskAllocator* Func_617ba0(CEvent* e, CPedGroup* g, CPed* p) {
    int resp = ((CEventEditableResponse*)e)->field_e;
    CPed* src = (CPed*)((CEventDamage*)e)->m_pSourceEntity;
    CTaskAllocator* r = 0;
    if (!src || (src->m_type & 7) != 3)
        return r;
    if (!g->field_2d0 && src->IsPlayer()) {
        CPed* l = g->membership.leader;
        if (l && !l->m_weapons[l->m_currentWeaponSlot].IsTypeMelee() && !(char)l->GetIntelligence()->IsFriendlyWith(src))
            ((CEventEditableResponse*)e)->field_e = 0x5de;
    }
    switch (resp) {
        case 0x5de: r = Func_6171a0(g, src, p, 1); break;
        case 0x5df: r = Func_617280(g, src, p, 1); break;
        case 0x5e1: r = Func_615e70(g, src, p, 1); break;
        case 0x5e6: r = Func_616720(e, g, p); break;
    }
    return r;
}

// the ped at +0x18: 0x5de attack, 0x5df kill on foot, 0x5e1 flee, 0x5e6 each alone, 0x5ec drive-by
// 0x617cd0
CTaskAllocator* Func_617cd0(CEvent* e, CPedGroup* g, CPed* p) {
    CPed* src = (CPed*)((CEventVehicleDamage*)e)->m_attacker;
    if (!src || (src->m_type & 7) != 3)
        return 0;
    switch (((CEventEditableResponse*)e)->field_e) {
        case 0x5de: return Func_6171a0(g, src, p, 1);
        case 0x5df: return Func_617280(g, src, p, 1);
        case 0x5e1: return Func_615e70(g, src, p, 1);
        case 0x5e6: return Func_616720(e, g, p);
        case 0x5ec: return Func_613550(g, src, p);
    }
    return 0;
}

// the +0xc / +0xac tasks dropped; the task allocator for the group event
// 0x618090
CTaskAllocator* CPedGroupIntelligence::ComputeEventResponseTasks() {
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
    return Func_617e50(m_CurrentEvent, group);
}

// members mirrored into the pair lists; default tasks reallocated when they changed; the group
// event and its task allocator processed
// 0x618100
void CPedGroupIntelligence::Process() {
    ProcessIgnorePlayerGroup();
    CPedGroup* g = group;
    if (m_CurrentEvent && !m_PrimaryTaskAllocator) {
        if (!IsGroupResponding() || !IsCurrentEventValid()) {
            if (m_CurrentEvent)
                delete m_CurrentEvent;
            m_CurrentEvent = 0;
            if (m_EventResponseTaskAllocator)
                delete m_EventResponseTaskAllocator;
            m_EventResponseTaskAllocator = 0;
        }
    }
    bool changed = false;
    CPed** m = g->membership.members;
    for (int i = 0; i < 8; i++) {
        if (m[i] != pairs_c[i].ped) {
            pairs_c[i].ped = m[i];
            pairs_ac[i].ped = m[i];
            pairs_1ec[i].ped = m[i];
            changed = true;
        }
    }
    if (changed) {
        if (m_PrimaryTaskAllocator) {
            m_PrimaryTaskAllocator->AllocateTasks(this);
        } else {
            for (int i = 0; i < 8; i++) {
                if (pairs_1ec[i].task)
                    delete pairs_1ec[i].task;
                pairs_1ec[i].task = 0;
            }
            defaultAllocator->AllocateDefaultTasks(group, 0);
            Func_6132f0();
            if (m_CurrentEvent) {
                if (m_EventResponseTaskAllocator) {
                    for (int i = 0; i < 8; i++) {
                        if (pairs_c[i].task)
                            delete pairs_c[i].task;
                        pairs_c[i].task = 0;
                    }
                    m_EventResponseTaskAllocator->AllocateTasks(this);
                } else {
                    m_EventResponseTaskAllocator = ComputeEventResponseTasks();
                }
            }
        }
    }
    CEvent* repeat = 0;
    if (m_pHighestPriorityEvent) {
        bool replace = !m_CurrentEvent;
        if (!replace) {
            CEvent* in8 = ((CEventGroupEvent*)m_pHighestPriorityEvent)->m_GroupEvent;
            CEvent* in4 = ((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent;
            int t8 = in8->GetEventType();
            if ((t8 != in4->GetEventType() || in8->CanBeInterruptedBySameEvent()) && ((CEventGroupEvent*)m_pHighestPriorityEvent)->BaseEventTakesPriorityOverBaseEvent(m_CurrentEvent))
                replace = true;
        }
        if (replace) {
            if (m_CurrentEvent)
                delete m_CurrentEvent;
            m_CurrentEvent = m_pHighestPriorityEvent;
            m_pHighestPriorityEvent = 0;
            if (m_EventResponseTaskAllocator)
                delete m_EventResponseTaskAllocator;
            m_EventResponseTaskAllocator = 0;
            m_EventResponseTaskAllocator = ComputeEventResponseTasks();
        } else {
            CEvent* in8 = ((CEventGroupEvent*)m_pHighestPriorityEvent)->m_GroupEvent;
            CEvent* in4 = ((CEventGroupEvent*)m_CurrentEvent)->m_GroupEvent;
            int t8 = in8->GetEventType();
            if (t8 == in4->GetEventType() && ((CEventGroupEvent*)m_pHighestPriorityEvent)->m_GroupEvent->CanBeInterruptedBySameEvent())
                repeat = m_pHighestPriorityEvent->Clone();
        }
    }
    if (m_PrimaryTaskAllocator && !m_PrimaryTaskAllocator->ProcessGroup(this)) {
        if (m_PrimaryTaskAllocator)
            delete m_PrimaryTaskAllocator;
        m_PrimaryTaskAllocator = 0;
    }
    if (m_pHighestPriorityEvent && m_CurrentEvent != m_pHighestPriorityEvent) {
        delete m_pHighestPriorityEvent;
        m_pHighestPriorityEvent = 0;
    }
    if (!m_PrimaryTaskAllocator && m_CurrentEvent && m_EventResponseTaskAllocator)
        m_EventResponseTaskAllocator->ProcessGroup(this);
    if (repeat) {
        AddEvent(repeat);
        delete repeat;
    }
}

// 0x618480
void CPedGroup::Process() {
    membership.Process();
    intel.Process();
}

// every active group processed (an empty one freed); the groups' +0x298 set from 0x469de0
// 0x6184a0
void ProcessPedGroups() {
    for (int i = 0; i < 8; i++) {
        CPedGroup* g = &gPedGroups[i];
        if (!gPedGroupActive[i])
            continue;
        g->membership.Process();
        g->intel.Process();
        if (g->membership.CountMembers() == 0 && gPedGroupActive[i]) { // followers and leader (0x612160 inlined): a leader alone keeps the group
            gPedGroupActive[i] = 0;
            g->membership.Flush();
            g->intel.Flush();
            g->field_2d0 = 0;
        }
    }
    int v;
    if (CTheScripts::IsPlayerOnAMission() && !g_c96770) {
        g_c96774 = 0;
        v = 9;
    } else if (!CTheScripts::IsPlayerOnAMission() && g_c96770) {
        g_c96774 = 0;
        v = -1;
    } else if (CTheScripts::IsPlayerOnAMission() && g_c96774 == 8) {
        v = -1;
    } else if (CTheScripts::IsPlayerOnAMission()) {
        v = 9;
    } else {
        goto done;
    }
    for (int i = 0; i < 8; i++)
        if (gPedGroupActive[i] && !gPedGroups[i].field_2d0)
            gPedGroups[i].intel.m_iDecisionMaker = v;
done:
    g_c96770 = CTheScripts::IsPlayerOnAMission() != 0;
    if (!g_c96770)
        g_c96774 = 0;
}

// a gang group of n peds of type pedType on a circle round pos (out of the player's view or far
// enough), wandering as a gang; false (and the peds removed) when none could be placed
// 0x619130
char CPedGroupPlacer::Func_619130(int pedType, int n, CVector* pos, int type) {
    if (n < 2)
        return false;
    int g = AddPedGroup();
    if (g < 0)
        return false;
    float step = (float)((double)TWO_PI / n);
    float c = cosf(step);
    float r = sqrtf((float)(0.5 / (1.0f - c)));
    if (!gCamera.IsSphereVisible(pos, r)) {
        if (!IsPositionClearForPed(pos, r, -1, 0, 1, 1, 1))
            return false;
    } else {
        CPlayerPed* player = FindPlayerPed(-1);
        CVector* pp = ((CEntity*)player)->m_matrix ? &((CEntity*)player)->m_matrix->pos : (CVector*)&((CEntity*)player)->m_placement;
        float dx = pos->x - pp->x;
        float dy = pos->y - pp->y;
        float d = sqrtf(dx * dx + dy * dy);
        double dist = d;
        if (PedCreationDistMultiplier() * 42.5 > dist)
            return false;
        if (!IsPositionClearForPed(pos, r, -1, 0, 1, 1, 1))
            return false;
    }
    CPed* peds[9];
    int made = 0;
    CVector first;
    for (int i = 0; i < n; i++) {
        float ra = (float)(rand() / 32767.0);
        ra = (float)(ra * 0.4000000059604645 - 0.20000000298023224);
        float da = ra * step;
        float rr = (float)(rand() / 32767.0);
        rr = (float)(rr * 0.4000000059604645 - 0.20000000298023224);
        float dr = rr * r;
        float a = (float)i * step + da;
        double rad = r + dr;
        float ox = (float)(cosf(a) * rad);
        float oy = (float)(sinf(a) * rad);
        bool found;
        float z = (float)(GroundZ((pos->x + ox), (pos->y + oy), (float)(pos->z + 1.0), &found, 0) + 1.0);
        if (!found)
            continue;
        if (!(pos->z < z))
            z = pos->z;
        CVector at;
        at.x = pos->x + ox;
        at.y = pos->y + oy;
        at.z = z;
        if (i == 0)
            first = at;
        int model = ChooseGangOccupation((short)(pedType - 7));
        if (!gModelInfos[model]->m_pRwObject)
            continue;
        CEntity* near_[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
        IsPositionClearForPed(&at, gModelInfos[model]->m_pColModel->m_boundSphere.m_radius, 9, near_, 1, 1, 1);
        bool blocked = false;
        for (int k = 0; k < 9; k++) {
            if (!near_[k])
                continue;
            int m;
            for (m = 0; m < made; m++)
                if (near_[k] == (CEntity*)peds[m])
                    break;
            if (m == made) {
                blocked = true;
                break;
            }
        }
        bool clear, level;
        if (i == 0) {
            clear = true;
            level = true;
        } else {
            clear = IsLineOfSightClear(&at, &first, 1, 0, 0, 0, 0, 0, 0);
            level = fabsf(at.z - first.z) < 1.0f;
        }
        if (blocked || !clear || !level)
            continue;
        CPed* p = AddPed(pedType, model, &at, 0);
        if (!p) {
            RemovePedFromWorld(0); // sic: removes nothing
            continue;
        }
        peds[made++] = p;
        float h = GetRadianAngleBetweenPoints(pos->x, pos->y, at.x, at.y);
        p->m_fCurrentRotation = h;
        p->m_fAimingRotation = h;
        SetClumpPluginInt(p->m_rwObject, 0);
    }
    if (made < 1) {
        for (int k = 0; k < made; k++)
            RemovePedFromWorld(peds[k]);
        return false;
    }
    CPedGroup* grp = &gPedGroups[g];
    grp->intel.SetDefaultTaskAllocator(&gPedGroupAllocator);
    for (int k = 0; k < made; k++) {
        if (k == 0)
            grp->membership.SetLeader(peds[0]);
        else
            grp->membership.AddFollower(peds[k]);
        grp->membership.Process();
        grp->intel.Process();
        CTask* wander = new CTaskComplexWanderGang(4, (unsigned char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 8.0), 5000, 1, 0.5f);
        CPed* p = peds[k];
        p->m_intelligence->m_TaskMgr.SetTask(wander, 4, 0);
        CTask* be = new CTaskComplexBeInGroup(g, 0);
        p->m_intelligence->m_TaskMgr.SetTask(be, 3, 0);
    }
    return true;
}

// 0x6196d0
char CPedGroupPlacer::PlaceGroup(int a0, int a1, CVector* a2, int type) {
    char result; // sic: no default, other types return garbage
    switch (type) {
        case 0:
        case 1:
            result = Func_6186a0(a0, a1, a2, type);
            break;
        case 2:
        case 3:
            result = Func_618be0(a0, a1, a2, type);
            break;
        case 5:
            result = Func_619130(a0, a1, a2, 5);
            break;
    }
    return result;
}

// 0x619750
float CWeaponInfo::Func_619750(bool duck) {
    return duck ? gWeaponEffects_d162e8[m_nAimOffsetIndex].field_8 : gWeaponEffects_d162e8[m_nAimOffsetIndex].field_0;
}

// 0x619790
float CWeaponInfo::Func_619790(bool duck) {
    return duck ? gWeaponEffects_d162e8[m_nAimOffsetIndex].field_c : gWeaponEffects_d162e8[m_nAimOffsetIndex].field_4;
}

// 0x6197d0
CPedIK::CPedIK(CPed* a0) {
    field_4 = 0.0f;
    field_8 = 0.0f;
    m_ped = a0;
    m_fSlopePitch = 0.0f;
    m_flags = 0;
    m_fSlopePitchLimitMult = 0.0f;
    m_fSlopeRoll = 0.0f;
    m_fBodyRoll = 0.0f;
}

// the ped's anim frame (0x18-byte records, rw frame at +0x10) of a bone id
#define BONE_FRAME_61A(data, hier, id) ((data)->frames[RpHAnimIDGetIndex((RpHAnimHierarchy*)hier, id)].hanimFrame)
// +0xc / +0x14 / +0x18 clamped (outside +-0.01 only; +0xc scaled by +0x10, which eases to 1 or
// 0.85); in states 0x36 / 0x37 or with +0x474 flag 0x100000 the whole clump frame is turned
// instead; else bone 2 (or 0x33-0x35 and 0x29-0x2b with the frame) by +0xc, 0x2b / 0x35 by +0x14

// a frame's matrix combined with its parents' (+0x4: the parent, +0x10: the matrix)
// 0x619800
RwMatrix* Func_619800(RwFrame* frame, RwMatrix* out) {
    *out = frame->modelling;
    for (RwFrame* p = (RwFrame*)frame->object[1]; p; p = (RwFrame*)p->object[1])
        RwMatrixTransform(out, &p->modelling, (RwOpCombineType)2);
    return out;
}

// 0x619840
void CPedIK::Func_619840(RwMatrix* m, float* a, float* b) {
    float d = m->up.x * 0.0f + m->up.y + 0.0f * m->up.z;
    if (d < -1.0f)
        d = -1.0f;
    else if (1.0f < d)
        d = 1.0f;
    *a = acos(d);
    if (0.0f < m->up.x)
        *a = -*a;
    d = m->right.y * 0.0f + 0.0f * m->right.x + m->right.z;
    if (d < -1.0f)
        d = -1.0f;
    else if (1.0f < d)
        d = 1.0f;
    *b = acos(d);
    if (m->up.z > 0.0f)
        *b = -*b;
}

// lim: x max, x min, x step, y max, y min, y step; 0 when clamped, 2 when x arrived, else 1
// 0x619950
int CPedIK::Func_619950(float* cur, float x, float y, float* lim) {
#ifdef GTA_PORT
    // Port: the arm moved a fixed yaw/pitch step per frame, 5.5x faster at 165 fps (docs/fps P11). Above 30 fps the
    // steps (lim[2], lim[5], also used by the arrival tests) are scaled to a 30 fps frame, in a copy of lim.
    float portLim[6];
    if (PortK() != 1.0f) {
        for (int i = 0; i < 6; i++)
            portLim[i] = lim[i];
        portLim[2] *= PortK();
        portLim[5] *= PortK();
        lim = portLim;
    }
#endif
    int r = 1;
    float d = fabs(cur[0] - x);
    if (lim[2] > d) {
        r = 2;
        cur[0] = x;
    } else if (cur[0] < x) {
        cur[0] = cur[0] + lim[2];
    } else if (cur[0] > x) {
        cur[0] = cur[0] - lim[2];
    }
    if (lim[0] < cur[0]) {
        cur[0] = lim[0];
        r = 0;
    } else if (lim[1] > cur[0]) {
        cur[0] = lim[1];
        r = 0;
    }
    d = fabs(cur[1] - y);
    if (lim[5] > d) {
        cur[1] = y;
    } else if (cur[1] < y) {
        cur[1] = lim[5] + cur[1];
        r = 1;
    } else if (cur[1] > y) {
        cur[1] = cur[1] - lim[5];
        r = 1;
    }
    if (lim[3] < cur[1]) {
        cur[1] = lim[3];
        return 0;
    }
    if (lim[4] > cur[1]) {
        cur[1] = lim[4];
        return 0;
    }
    return r;
}

// 0x619a70
int CPedIK::Func_619a70(float* out, float x, float y, float* lim, float s) {
    int r = 1;
    out[0] = (x * s);
    out[1] = (y * s);
    if (lim[0] < out[0]) {
        out[0] = lim[0];
        r = 0;
    } else if (lim[1] > out[0]) {
        out[0] = lim[1];
        r = 0;
    }
    if (lim[3] < out[1]) {
        out[1] = lim[3];
        return 0;
    }
    if (lim[4] > out[1]) {
        out[1] = lim[4];
        return 0;
    }
    if (r && s > (double)0.9f) // original constant is the double of 0.9f
        return 2;
    return r;
}

// 0x619b30
char CPedIK::PointGunInDirection(float yaw, float pitch, bool b, float s) {
    bool ok = true;
    yaw = LimitAngle(yaw - m_ped->m_fCurrentRotation);
    m_flags = (m_flags & ~1) | 2;
    void* h = GetAnimHierarchyFromSkinClump(m_ped->m_rwObject);
    int i = RpHAnimIDGetIndex((RpHAnimHierarchy *)h, m_ped->m_apBones[16]->nodeId);
    RwMatrix* m = RwMatrixCreate();
    RwMatrix* src = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)h) + i;
    *m = *src;
    float a, c;
    Func_619840(m, &c, &a);
    RwMatrixDestroy(m);
    int r;
    if (s >= 0.0f)
        r = Func_619a70(&field_4, yaw, pitch, gArmLimits, s);
    else
        r = Func_619950(&field_4, yaw, pitch, gArmLimits);
    if (r == 0)
        ok = false;
    else if (r == 2)
        m_flags |= 1;
    RwMatrix* mats = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)GetAnimHierarchyFromSkinClump(m_ped->m_rwObject));
    float ang = atan2(-mats[2].at.y, -mats[2].at.x);
    ang = -LimitAngle(ang - m_ped->m_fCurrentRotation);
    CVector axis;
    axis.x = 0.0f;
    if (b) {
        axis.y = cos(ang);
        axis.z = sin(ang);
    } else {
        axis.y = -sin(ang);
        axis.z = cos(ang);
    }
    RtQuat* bone = m_ped->m_apBones[1]->hanimFrame;
    RtQuatRotate(bone, &axis, (float)(field_8 * 180.0 / (double)PI), rwCOMBINEPOSTCONCAT);
    RtQuatRotate(bone, &gAxisX, (float)(field_4 * 180.0 / (double)PI), rwCOMBINEPOSTCONCAT);
    m_ped->m_nSecondPedFlags |= 0x4000;
    return ok;
}

// 0x619d50
void CPedIK::RotateTorso(CAnimBlendFrameData* frame, float* ang, bool replace) {
    RtQuat* m = frame->hanimFrame;
    RtQuatRotate(m, &gAxisX, (float)(ang[0] * 180.0 / (double)PI), replace ? rwCOMBINEPRECONCAT : rwCOMBINEREPLACE);
    RtQuatRotate(m, &gAxisZ, (float)(ang[1] * 180.0 / (double)PI), rwCOMBINEPRECONCAT);
    m_ped->m_nSecondPedFlags |= 0x4000;
}

// 0x619de0
void CPedIK::PointGunAtPosition(CVector* target, float s) {
    CPed* p = m_ped;
    CWeaponInfo* wi = GetWeaponInfo(p->m_weapons[p->m_currentWeaponSlot].type, p->GetCurrentWeaponSkill());
    CVector* pos = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
    CVector o = *pos;
    CMatrix* m = p->m_matrix; // sic: used even when there is none
    bool duck = (p->m_nPedFlags >> 26) & 1;
    float k = duck ? gWeaponEffects_d162e8[wi->m_nAimOffsetIndex].field_8 : gWeaponEffects_d162e8[wi->m_nAimOffsetIndex].field_0;
    o.x += m->right.x * k;
    o.y += m->right.y * k;
    o.z += m->right.z * k;
    k = duck ? gWeaponEffects_d162e8[wi->m_nAimOffsetIndex].field_c : gWeaponEffects_d162e8[wi->m_nAimOffsetIndex].field_4;
    o.x += m->at.x * k;
    o.y += m->at.y * k;
    o.z += m->at.z * k;
    float yaw = GetRadianAngleBetweenPoints(target->x, target->y, o.x, o.y);
    float dx = o.x - target->x;
    float dy = o.y - target->y;
    float dist = sqrt(dx * dx + dy * dy);
    float pitch = GetRadianAngleBetweenPoints(target->z, dist, o.z, 0.0f);
    PointGunInDirection(yaw, pitch, false, s);
}

// 0x619f90
void CPedIK::RotateTorsoForArm(CVector* target) {
    CPed* p = m_ped;
    CVector* pos = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
    float a = atan2(-(target->x - pos->x), target->y - pos->y);
    if (p->m_fCurrentRotation + (double)PI < a)
        a = (float)(a - (double)TWO_PI);
    else if (p->m_fCurrentRotation - (double)PI > a)
        a = (float)(a + (double)TWO_PI);
    a = a - p->m_fCurrentRotation;
    if (QUARTER_PI < a) {
        a = (a - QUARTER_PI);
        if (a > QUARTER_PI)
            a = 0.7853982f;
        else if (a == 0.0f)
            return;
    } else if (-1.0471976f > a) {
        a = (float)(a - (-1.0471975803375244));
        if (a < -0.34906587f)
            a = -0.34906587f;
        else if (a == 0.0f)
            return;
    } else {
        return;
    }
    if (g_945718) {
        double h = a * 0.5;
        RtQuatRotate(p->m_apBones[17]->hanimFrame, &gAxisX, (float)(h * 180.0 / (double)PI), rwCOMBINEPOSTCONCAT);
        a = (float)h;
    }
    RtQuatRotate(m_ped->m_apBones[1]->hanimFrame, &gAxisX, (float)(a * 180.0 / (double)PI), rwCOMBINEPOSTCONCAT);
}

// 0x61a140
void CPedIK::PitchForSlope() {
    CAnimBlendClumpData* data = *RWPLUGINOFFSET(CAnimBlendClumpData*, m_ped->m_rwObject, gPluginAnim);
    void* hier = GetAnimHierarchyFromSkinClump(m_ped->m_rwObject);
    CPed* ped = m_ped;
    int st = ped->m_pedState;
    bool whole = false;
    if (st == 0x36 || st == 0x37 || (ped->m_nThirdPedFlags & 0x100000))
        whole = true;
    if ((m_fSlopePitch > 0.01f || m_fSlopePitch < -0.01f) && st != 0x36 && st != 0x37) {
        float k = 1.0f;
        if (ped->m_nMoveState == 4)
            k = 0.85f;
#ifdef GTA_PORT
        // Port: a per-frame 0.9/0.1 blend, 5.5x faster at 165 fps (docs/fps P20). Above 30 fps: weight 0.9^K.
        if (PortK() == 1.0f) {
            k = m_fSlopePitchLimitMult * 0.9f + k * 0.1;
        } else {
            float a = powf(0.9f, PortK());
            k = m_fSlopePitchLimitMult * a + k * (1.0f - a);
        }
#else
        k = m_fSlopePitchLimitMult * 0.9f + k * 0.1;
#endif
        m_fSlopePitchLimitMult = k;
        if (m_fSlopePitch > k * (double)(PI / 6.0f))
            m_fSlopePitch = (double)(PI / 6.0f) * k;
        else if (m_fSlopePitch < k * -0.6108652949333191)
            m_fSlopePitch = k * -0.6108652949333191;
    }
    if ((m_fSlopeRoll > 0.01f || m_fSlopeRoll < -0.01f) && ped->m_pedState != 0x36 && ped->m_pedState != 0x37) {
        if (m_fSlopeRoll > (double)QUARTER_PI)
            m_fSlopeRoll = QUARTER_PI;
        if (m_fSlopeRoll < -(double)QUARTER_PI)
            m_fSlopeRoll = -QUARTER_PI;
    }
    if (m_fBodyRoll > 0.01f || m_fBodyRoll < -0.01f) {
        if ((PI / 6.0f) < m_fBodyRoll)
            m_fBodyRoll = (PI / 6.0f);
        if (-(PI / 6.0f) > m_fBodyRoll)
            m_fBodyRoll = -(PI / 6.0f);
    }
    if (whole) {
        RwObject* clump = ped->m_rwObject;
        CMatrix m(clump ? &clump->parent->modelling : 0, false);
        CMatrix r;
        r.SetTranslate(0.0f, 0.0f, 1.0f);
        r.RotateX(-m_fSlopePitch);
        r.RotateY(m_fSlopeRoll);
        m = m * r;
        m.pos.x += 0.0f;
        m.pos.y += 0.0f;
        m.pos.z -= 1.0;
        m.UpdateRW();
        m_ped->UpdateRwFrame();
    } else {
        if (m_fSlopePitch > 0.01f || m_fSlopePitch < -0.01f) {
            RtQuat* frame = BONE_FRAME_61A(data, hier, 2);
            CTask* task = m_ped->m_intelligence->m_TaskMgr.GetActiveTask();
            if (task && m_ped->m_intelligence->m_TaskMgr.GetActiveTask()->GetTaskType() == 0x403) {
                RtQuatRotate(frame, &gAxisZ, (float)(m_fSlopePitch * 180.0 / (double)PI), rwCOMBINEPRECONCAT);
                m_ped->m_nSecondPedFlags |= 0x4000;
            } else {
                RtQuatRotate(frame, &gAxisZ, (float)(-m_fSlopePitch * 180.0 / (double)PI * 0.75), rwCOMBINEPRECONCAT);
                m_ped->m_nSecondPedFlags |= 0x4000;
                for (int side = 0; side < 2; side++) {
                    int b = side ? 0x29 : 0x33;
                    int i = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, b);
                    float a = asin(RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier)[i].up.z);
                    float v = a;
                    if (g_c97e20)
                        v = fabs(a);
                    RtQuatRotate(BONE_FRAME_61A(data, hier, b), &gAxisZ, (float)(v * 30.0 * m_fSlopePitch), rwCOMBINEPOSTCONCAT);
                    float t = -m_fSlopePitch * a;
                    if (t < 0.0)
                        t = 0.0f;
                    RtQuatRotate(BONE_FRAME_61A(data, hier, b + 1), &gAxisZ, (float)(t * -30.0), rwCOMBINEPOSTCONCAT);
                    t = a;
                    if (t < 0.0)
                        t = 0.0f;
                    RtQuatRotate(BONE_FRAME_61A(data, hier, b + 2), &gAxisZ, (float)(t * -30.0 * m_fSlopePitch), rwCOMBINEPOSTCONCAT);
                }
                RwObject* clump = m_ped->m_rwObject;
                CMatrix m(clump ? &clump->parent->modelling : 0, false);
                CMatrix r;
                r.SetTranslate(0.0f, 0.0f, 0.0f);
                r.RotateX((float)(-m_fSlopePitch * 0.5));
                m = m * r;
                float s = (float)(sin(m_fSlopePitch) * 0.75);
                CMatrixLink* pm = m_ped->m_matrix;
                float x = pm->up.x * s, y = pm->up.y * s, z = pm->up.z * s;
                m.pos.x += x;
                m.pos.y += y;
                m.pos.z += z;
                float dz = (float)(0.30000001192092896 / cos(m_fSlopeRoll) - 0.30000001192092896);
                m.pos.x += 0.0f;
                m.pos.y += 0.0f;
                m.pos.z += dz;
                m.UpdateRW();
                m_ped->UpdateRwFrame();
            }
        } else
            m_fSlopePitch = 0.0f;
        if (m_fSlopeRoll > 0.01f || m_fSlopeRoll < -0.01f) {
            CVector axis;
            axis.x = 0.0f;
            for (int k = 0; k < 2; k++) {
                int b = k ? 0x35 : 0x2b;
                int i = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, b);
                RtQuat* frame = data->frames[i].hanimFrame;
                RwMatrix* mt = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier) + i;
                float h = LimitAngle(atan2(mt->at.y, mt->at.x) - m_ped->m_fCurrentRotation);
                axis.y = cos(h);
                axis.z = sin(h);
                RtQuatRotate(frame, &axis, (float)(m_fSlopeRoll * 180.0 / (double)PI), rwCOMBINEPRECONCAT);
            }
            m_ped->m_nSecondPedFlags |= 0x4000;
        } else
            m_fSlopeRoll = 0.0f;
    }
    m_flags &= ~8u;
}

// 0x61aa60
void CGroupDecisionParams::Func_61aa60(int a0) { field_4 = a0; }

// 0x61aa70
bool CGroupDecisionParams::Func_61aa70() {
    bool wasZero = false;
    if (field_0 == 0)
        wasZero = true;
    if (++field_0 > field_4)
        field_0 = 0;
    return wasZero;
}

// 0x61aa90
void CGroupDecisionParams::Func_61aa90(int a0) { field_0 = a0; }

// 0x61aaa0
bool CIdMatchSet::MatchesId(int id) {
    if (!field_20)
        return true;
    bool found = false;
    for (int i = 0; i < 4; i++) {
        if (id == field_0[i]) {
            found = true;
            break;
        }
    }
    return found;
}

// 0x61aad0
bool CIdMatchSet::AllowsId(int a) {
    if (!field_20)
        return true;
    for (int i = 0; i < 4; i++)
        if (field_0[i] == -2 && field_10[i] == a)
            return true;
    return false;
}

// 0x61ab10
CVector2D* Func_61ab10(CVector2D* p0, CVector2D* p1) {
    p0->x = -p1->x;
    p0->y = -p1->y;
    return p0;
}

// 0x61ab30
bool Func_61ab30(int type) { return (unsigned)(type - 7) <= 9; }

// 0x61ab50
bool CEventHandler::HasEventOfType_61ab50(int type) { return history.HasEventOfType(type); }

// 0x61ab70
int CGroupDecisionParams::Func_61ab70() const { return field_4; }

// 0x61abc0
void CGroupDecisionParams::Func_61abc0(int a0) { field_10 = a0; }

// 0x61abd0
int CGroupDecisionParams::Func_61abd0() const { return field_10; }

// 0x61ac90
void CGroupDecisionParams::ResetWithFlags(char a0, char a1, char a2) {
    field_0 = 0;
    field_4 = 0;
    field_8 = 0;
    field_c = a0;
    field_d = a1;
    field_e = a2;
}

// 0x61ae00
int CDecisionMakers::Func_61ae00(int a0) { return eventMap[a0]; }

// ---- ped group intelligence (group + 0x30): default task allocator +0x28c, 8 task slots of
// 0x14 at +0x1f0 (task at +0), the group at +0.
// the default task allocator: old default tasks deleted, new ones allocated
// 0x616e80
void CPedGroupIntelligence::SetDefaultTaskAllocator(CPedGroupDefaultTaskAllocator* a_) {
    this->defaultAllocator = a_;
    for (int i = 0; i < 8; i++) {
        if (pairs_1ec[i].task)
            delete pairs_1ec[i].task;
        pairs_1ec[i].task = 0;
    }
    this->defaultAllocator->AllocateDefaultTasks(group, 0);
}

// default allocator by type 0..5 (0 for another)
// 0x617720
void CPedGroupIntelligence::SetDefaultTaskAllocatorType(int t) {
    CPedGroupDefaultTaskAllocator* a = 0;
    switch (t) {
        case 0: a = &gDefaultAllocator_94564c; break;
        case 1: a = &gDefaultAllocator_945650; break;
        case 2: a = &gPedGroupAllocStandStill_945654; break;
        case 3: a = &gDefaultAllocator_945658; break;
        case 5: a = &gPedGroupAllocator; break;
        case 4: a = &gDefaultAllocator_945660; break;
    }
    SetDefaultTaskAllocator(a);
}

// 0x617db0
CPedGroup::CPedGroup() {
    field_2d0 = 0;
    field_0 = 0;
    membership.group = this;
    intel.group = this;
    m_bMembersEnterLeadersVehicle = 1;
}

// 0x617e00
CPedGroup::~CPedGroup() {}

// the group's task allocator for a group event (+0xc the ped, +0x10 the event)
// 0x617e50
class CTaskAllocator* Func_617e50(CEvent* ge, CPedGroup* g) {
    CPed* p = ((CEventGroupEvent*)ge)->field_c;
    CEvent* e = ((CEventGroupEvent*)ge)->m_GroupEvent;
    switch (e->GetEventType()) {
        case 0x07: return Func_617aa0(e, g, p);
        case 0x09: return Func_617ba0(e, g, p);
        case 0x0f: return Func_617a20(e, g, p);
        case 0x14: return Func_616fb0(e, g, p);
        case 0x1f: return Func_617930(e, g, p);
        case 0x24:
        case 0x25: return Func_6177b0(e, g, p);
        case 0x26:
        case 0x27: return Func_616ee0(e, g, p);
        case 0x29:
        case 0x49: return Func_617cd0(e, g, p);
        case 0x36: return ComputeResponseLeaderEnteredCarAsDriver(e, g, p);
        case 0x37: return Func_614eb0(e, g, p);
        case 0x39: return Func_6152d0(e, g, p);
        case 0x47:
        case 0x4c: return Func_617090(e, g, p);
        case 0x48: return ComputeResponseSeenCop(e, g, p);
        case 0x4b: return ComputeResponseDanger(e, g, p);
        case 0x4d: return Func_615490(e, g, p);
        case 0x5a: return Func_6155a0(e, g, p);
        case 0x5c: return Func_6158a0(e, g, p);
    }
    return 0;
}

// the placement a ped is positioned by: its own (+4) or its attached parent's matrix (+0x30)
static CVector* EntityPos_617(CPed* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}

// 0x6186a0
char CPedGroupPlacer::Func_6186a0(int a0, int a1, CVector* a2, int type) {
    CVector* p = a2;
    int g = AddPedGroup();
    if (g < 0)
        return 0;
    if (gCamera.IsSphereVisibleM(p, 3.0f, &gCamera.m_matInverse) || (gCamera.m_bMirrorActive && gCamera.IsSphereVisibleM(p, 3.0f, &gCamera.m_matMirrorInverse))) {
        CVector* pp = EntityPos_617((CPed*)FindPlayerPed(-1));
        float dx = p->x - pp->x, dy = p->y - pp->y;
        if (sqrt(dx * dx + dy * dy) < PedCreationDistMultiplier() * 42.5)
            return 0;
    }
    if (!IsPositionClearForPed(p, 3.0f, -1, 0, 1, 1, 1))
        return 0;
    bool found = false;
    float gz = GroundZ(p->x, p->y, p->z + 1.0, &found, 0);
    if (!found)
        return 0;
    float z = gz + 1.0;
    if (z < p->z)
        z = p->z;
    short kind = (short)(a0 - 7);
    int model = ChooseGangOccupation(kind);
    if (gModelInfos[model]->m_pRwObject == 0)
        return 0;
    float at[3] = {p->x, p->y, z};
    CPed* first = AddPed(a0, model, (CVector*)at, 0);
    if (!first)
        return 0;
    CPed* peds[8];
    int n = 1;
    peds[0] = first;
    for (int k = 1; k < a1 && n < 8; k++) { // shortcut: group capped at 8 peds (the original's local array size)
        model = ChooseGangOccupation(kind);
        if (gModelInfos[model]->m_pRwObject == 0)
            continue;
        float q[3] = {p->x, p->y, z};
        CPed* np = AddPed(a0, model, (CVector*)q, 0);
        if (!np)
            continue;
        // ring offset around the first point (table at 0xca6da0), placed on the ground
        float ox = gGangFollowerOffsets.xy[2 * k], oy = gGangFollowerOffsets.xy[2 * k + 1];
        CVector* cam = first->GetPosition(); // ecx = the first ped in the original (ebp-0x20)
        float v[3] = {cam->x + ox, cam->y + oy, cam->z + 0.0};
        np->SetPosnV((CVector*)v);
        CVector* ep = EntityPos_617(np);
        float ps[3] = {ep->x, ep->y, ep->z};
        bool onGround = false;
        float gz2 = GroundZ(ps[0], ps[1], ps[2] + 1.0, &onGround, 0);
        float h = gz2 + 1.0;
        if (h < ps[2])
            h = ps[2];
        if (!onGround) {
            RemovePedFromWorld((CEntity*)np);
            continue;
        }
        float dh = fabs(h - first->GetPosition()->z);
        if (dh > 1.0f) {
            RemovePedFromWorld((CEntity*)np);
            continue;
        }
        float pos2[3] = {ps[0], ps[1], h};
        if (!IsLineOfSightClear((CVector*)pos2, first->GetPosition(), 1, 1, 1, 1, 1, 1, 1)) {
            RemovePedFromWorld((CEntity*)np);
            continue;
        }
        np->SetPosn(ps[0], ps[1], h);
        peds[n++] = np;
        SetClumpPluginInt(np->m_rwObject, 0);
    }
    // group setup: default allocator, leader = first ped, followers = the rest
    CPedGroup* grp = &gPedGroups[g];
    grp->intel.SetDefaultTaskAllocator(&gDefaultAllocator_94564c);
    grp->membership.SetLeader(peds[0]);
    grp->membership.Process();
    grp->intel.Process();
    CTask* t = 0;
    t = new CTaskComplexBeInGroup(g, 1);
    peds[0]->m_intelligence->m_TaskMgr.SetTask(t, 3, 0);
    for (int i = 1; i < n; i++) {
        grp->membership.AddFollower(peds[i]);
        grp->membership.Process();
        grp->intel.Process();
        t = new CTaskComplexBeInGroup(g, 0);
        peds[i]->m_intelligence->m_TaskMgr.SetTask(t, 3, 0);
    }
    return 1;
}

// 0x618be0
char CPedGroupPlacer::Func_618be0(int a0, int a1, CVector* a2, int type) {
    CVector* p = a2;
    if (a1 < 2)
        return 0;
    int g = AddPedGroup();
    if (g < 0)
        return 0;
    float spacing = 6.2831854820251465 / (float)a1;
    float r = cos(spacing);
    r = 0.5 / (1.0f - r);
    float len = sqrt(r);
    if (gCamera.IsSphereVisible(p, len)) {
        CVector* pp = EntityPos_617((CPed*)FindPlayerPed(-1));
        float dx = p->x - pp->x, dy = p->y - pp->y;
        if (sqrt(dx * dx + dy * dy) < PedCreationDistMultiplier() * 42.5)
            return 0;
    }
    if (!IsPositionClearForPed(p, len, -1, 0, 1, 1, 1))
        return 0;
    int placed = 0;
    CPed* peds[8];
    // the first candidate point (ped 0's spot, saved at i == 0): later spots must be in its line of sight, within 1.0 in height
    float first[3] = {0.0f, 0.0f, 0.0f};
    for (int i = 0; i < a1 && placed < 8; i++) { // shortcut: capped at 8 peds (local array size)
        float jitter = (float)(rand() / 32767.0);
        jitter = jitter * 0.4000000059604645 - 0.20000000298023224;
        float angleJitter = jitter * spacing;
        float distJitter = (float)(rand() / 32767.0);
        distJitter = distJitter * 0.4000000059604645 - 0.20000000298023224;
        double dist = len + distJitter * len;
        float angle = i * spacing + angleJitter;
        float ca = cos(angle);
        float sa = sin(angle);
        float px = p->x + ca * dist;
        float py = p->y + sa * dist;
        float pz = p->z + 1.0;
        bool onGround = false;
        float gz2 = GroundZ(px, py, pz, &onGround, 0);
        float h = gz2 + 1.0;
        if (!onGround)
            continue;
        if (h < p->z)
            h = p->z;
        float cand[3] = {px, py, h};
        if (i == 0) {
            first[0] = cand[0];
            first[1] = cand[1];
            first[2] = cand[2];
        }
        int model = ChooseGangOccupation((short)(a0 - 7));
        if (gModelInfos[model]->m_pRwObject == 0)
            continue;
        // objects already within the model's bounding sphere of the spot (9 slots); a slot that is not one of our peds blocks it
        CEntity* hits[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
        IsPositionClearForPed((CVector*)cand, gModelInfos[model]->m_pColModel->m_boundSphere.m_radius, 9, hits, 1, 1, 1);
        bool blocked = false;
        for (int k = 0; k < 9 && !blocked; k++) {
            if (!hits[k])
                continue;
            bool ours = false;
            for (int j = 0; j < placed; j++) {
                if (hits[k] == (CEntity*)peds[j]) {
                    ours = true;
                    break;
                }
            }
            if (!ours)
                blocked = true;
        }
        // the first spot needs no test; later ones need line of sight to it and a height within 1.0 of it
        bool clear = true;
        bool level = true;
        if (i != 0) {
            clear = IsLineOfSightClear((CVector*)cand, (CVector*)first, true, false, false, false, false, false, false);
            level = fabs(cand[2] - first[2]) < 1.0f;
        }
        if (blocked || !clear || !level)
            continue;
        CPed* np = AddPed(a0, model, (CVector*)cand, 0);
        if (!np) {
            RemovePedFromWorld(0); // sic: the original calls the removal with a null ped here
            continue;
        }
        peds[placed++] = np;
        // heading of the ped towards the group's first spot, from p to the spot (both fields, as the original stores them)
        float ang = GetRadianAngleBetweenPoints(p->x, p->y, cand[0], cand[1]);
        np->m_fCurrentRotation = ang;
        np->m_fAimingRotation = ang;
        SetClumpPluginInt(np->m_rwObject, 0);
    }
    if (placed == 0) {
        for (int i = 0; i < placed; i++)
            RemovePedFromWorld((CEntity*)peds[i]);
        return 0;
    }
    CPedGroup* grp = &gPedGroups[g];
    grp->intel.SetDefaultTaskAllocator(&gPedGroupAllocStandStill_945654);
    grp->membership.SetLeader(peds[0]);
    grp->membership.Process();
    grp->intel.Process();
    CTask* t = new CTaskComplexBeInGroup(g, 1);
    peds[0]->m_intelligence->m_TaskMgr.SetTask(t, 3, 0);
    for (int i = 1; i < placed; i++) {
        grp->membership.AddFollower(peds[i]);
        grp->membership.Process();
        grp->intel.Process();
        t = new CTaskComplexBeInGroup(g, 0);
        peds[i]->m_intelligence->m_TaskMgr.SetTask(t, 3, 0);
    }
    return 1;
}

// 0x61ae40
void CPedIntelligence::Func_61ae40(CTask* t) { GetTaskManager()->SetTaskSecondary(t, 1); }

// 0x61ae60
CTask* CPedIntelligence::Func_61ae60(int type) {
    CTask* t = GetTaskManager()->FindTaskByTypeInSlot(1, type);
    if (!t)
        t = GetTaskManager()->FindTaskByTypeInSlot(2, type);
    return t;
}

// 0x61ae90
CTask* CPedIntelligence::Func_61ae90(int type) { return GetTaskManager()->FindTaskByTypeInSlot(4, type); }

// 0x61aeb0
bool CPedIntelligence::Func_61aeb0(CEvent* e) { return GetEventGroup()->Func_4b2d00(e); }

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x61abf0
void* __fastcall Func_61abf0(void* self) { return self; }

// 0x61ac50
void* __fastcall Func_61ac50(void* self) { return self; }

// 0x61ac80
void* __fastcall Func_61ac80(void* self) { return self; }

// 0x61acd0
void* __fastcall Func_61acd0(void* self) { return self; }

// 0x61ad00
void* __fastcall Func_61ad00(void* self) { return self; }

// 0x61ad40
void* __fastcall Func_61ad40(void* self) { return self; }
