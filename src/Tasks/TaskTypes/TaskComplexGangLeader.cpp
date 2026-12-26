// 0x6864f0-0x686d86: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "AnimManager.h"
#include "WanderView.h"
#include "EventGroup.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Common.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "PedGroup.h"
#include <stdlib.h>
#include <new>
#include <math.h>
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Streaming.h"
// ---- 0x686860

static float Rand01_686() { return (float)(unsigned short)rand() * (1.0 / 32768.0); }

// 0x6864f0
CTaskComplexGangLeader::CTaskComplexGangLeader(CPedGroup* group) {
    m_Gang = group;
    m_AnimsReferenced = 0;
}

// 0x686540
int CTaskComplexGangLeader::GetTaskType() { return 1201; }

// 0x686550
CTaskComplexGangLeader::~CTaskComplexGangLeader() {
    if (m_AnimsReferenced) {
        int r0 = CAnimManager::GetAnimationBlockIndex("gangs");
        CAnimManager::RemoveAnimBlockRef(r0);
        m_AnimsReferenced = 0;
        return;
    }
}

// 0x6865c0
bool CTaskComplexGangLeader::MakeAbortable(CPed* ped, int priority, CEvent* ev) {
    if (m_pSubTask) {
        if (m_pSubTask->MakeAbortable(ped, priority, ev)) {
            ped->m_nThirdPedFlags &= ~0x400000u;
            return true;
        }
        return false;
    }
    ped->m_nThirdPedFlags &= ~0x400000u;
    return true;
}

// 0x686610
CTask* CTaskComplexGangLeader::CreateNextSubTask(CPed* p) {
    int n = m_Gang->membership.CountMembers();
    if (m_pSubTask && (m_pSubTask->GetTaskType() == 203 || m_pSubTask->GetTaskType() == 426)) {
        float f = Rand01_686();
        CPed* m = m_Gang->membership.GetMember((int)(n * f));
        if (m)
            return new CTaskComplexTurnToFaceEntityOrCoord((CEntity*)m, 0.5f, 0.2f);
    }
    float f = Rand01_686();
    int r = (int)(f * 100.0);
    if (n >= 3 && r <= 95) {
        return new CTaskSimpleStandStill(5000, false, false, 8.0f);
    }
    f = Rand01_686();
    timer.start = gTimeMs;
    timer.length = 15000 - (int)(f * -15000.0);
    timer.set = 1;
    return new CTaskComplexWanderGang(4, (unsigned char)(Rand01_686() * 8.0), 5000, 1, 0.05f);
}

// 0x686850
CTask* CTaskComplexGangLeader::CreateFirstSubTask(CPed* p) { return CreateNextSubTask(p); }

// the leader's 10 s look-around (when the +0x1c timer ran out): 5 %: a gang member to lean on each
// near unused automobile (a group event, then 60 s); 1 %: a random ped of the leader's ped type
// that is in no group and not the player's group member (and not wandering in mode 4 unless
// 0x6937d0) is recruited while the group has < 7 followers, and chats with the nearest member
// (4..10 away)
// 0x686860
void CTaskComplexGangLeader::ScanForStuff(CPed* p) {
    CPed* ped = p;
    if (timer_1c.set) {
        if (timer_1c.reset) {
            timer_1c.start = gTimeMs;
            timer_1c.reset = 0;
        }
        if (!((unsigned)(timer_1c.length + timer_1c.start) <= gTimeMs))
            return;
    }
    float f = (float)((unsigned short)rand() * (1.0 / 32768.0));
    int r = (int)(f * 100.0);
    if (r < 5) {
        CPedIntelligence* intel = ped->m_intelligence;
        for (int i = 0; i < 0x10; i++) {
            CVehicle* v = (CVehicle*)intel->m_vehicleScanner.m_apEntities[i];
            if (!v || v->m_nVehicleSubType || (v->m_typeStatus & 0xf8) != 0x20 || (v->m_vehicleLowerFlagBytes[2] & 1) || v->m_nCreatedBy == 2)
                continue;
            CEntity* ve = v;
            CVector* vp = ve->m_matrix ? &ve->m_matrix->pos : (CVector*)&ve->m_placement;
            CVector* pp = ped->GetPosition();
            float dx = vp->x - pp->x, dy = vp->y - pp->y, dz = vp->z - pp->z;
            float d2 = dy * dy + dx * dx + dz * dz;
            if (!(d2 < 300.0f))
                continue;
            double vz = (ve->m_matrix ? &ve->m_matrix->pos : (CVector*)&ve->m_placement)->z;
            float h = (float)(vz - ped->GetPosition()->z);
            if (!(fabsf(h) < 5.0f))
                continue;
            int time = RandomRange(10000, 25000);
            CEventLeanOnVehicle* lean = new CEventLeanOnVehicle(ve, time);
            CEventGroupEvent ge(ped, lean);
            m_Gang->intel.AddEvent(&ge);
            timer_1c.start = gTimeMs;
            timer_1c.length = 60000;
            timer_1c.set = 1;
        }
        return;
    }
    if (r != 0x14)
        return;
    CPedIntelligence* intel = ped->m_intelligence;
    for (int i = 0; i < 0x10; i++) {
        CPed* o = (CPed*)intel->m_pedScanner.m_apEntities[i];
        if (!o || o->m_createdBy != 1 || ped->m_pedType != o->m_pedType)
            continue;
        CPedGroup* og = FindPedGroupOf(o);
        if (og == m_Gang || (o->m_nPedFlags & 0x100))
            continue;
        int pg = FindPlayerPed(-1)->m_playerData->m_nPlayerGroup;
        if (gPedGroups[pg].membership.IsMember(o))
            continue;
        CTask* w = (&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x390);
        if (w && ((CTaskComplexWander*)w)->GetWanderType() == 4 && !((CTaskComplexWanderGang*)w)->HasWanderTimerExpired())
            continue;
        if (!og) {
            int gi = GetPedGroupIndex(m_Gang);
            if (m_Gang->membership.CountFollowers() < 7) {
                CTask* t = new CTaskComplexBeInGroup(gi, 0);
                CEventScriptCommand ev(3, t, false);
                o->m_intelligence->GetEventGroup()->Add(&ev, 0);
                m_Gang->membership.AddFollower(o);
                m_Gang->Process();
            }
        }
        float best = 1e9f;
        CPed* closest = 0;
        for (int k = 0; k < 8; k++) {
            CPed* m = m_Gang->membership.GetMember(k);
            if (!m || m == o)
                continue;
            CVector* mp = m->m_matrix ? &m->m_matrix->pos : (CVector*)&m->m_placement;
            CVector* op = o->GetPosition();
            CVector d;
            d.x = op->x - mp->x;
            d.y = op->y - mp->y;
            d.z = op->z - mp->z;
            float dist = d.MagnitudeSqr(); // sic: the original takes the squared length (0x406f30) here, and compares it with 100 and 16 below
            if (best > dist) {
                best = dist;
                closest = m;
            }
        }
        if (best <= 100.0 && !(best < 16.0f)) {
            int type = RandomRange(0, 7);
            CEventCreatePartnerTask e1(type, closest, true, 0.5f);
            o->m_intelligence->GetEventGroup()->Add(&e1, 0);
            CEventCreatePartnerTask e2(type, o, false, 0.5f);
            closest->m_intelligence->GetEventGroup()->Add(&e2, 0);
        }
        timer_1c.start = gTimeMs;
        timer_1c.length = 10000;
        timer_1c.set = 1;
        return;
    }
}

// 0x68ad50 target: ??_GCTaskComplexGangLeader@@UAEPAXI@Z
