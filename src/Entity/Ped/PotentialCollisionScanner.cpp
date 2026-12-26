// Boundary: unproven: objmap low confidence (0x624f50 run is one object; 0x622500-0x623985 is a unit-row range); address run, named by dominant class
#include <math.h>
#include "DataGlobals.h"
#include <new>
#include "DecisionMakers.h"
#include "Object.h"
#include "PedGroup.h"
#include "EventHandler.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Ped.h"
#include "Task.h"
#include "PedIntelligence.h"
#include "events/EventClasses.h"
#include "EventEditableResponse.h"
#include "tasks/TaskSimpleClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "AttractorScanner.h"
#include "ColSphere.h"
#include "EventScanner.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "Sector.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
// 0x622500-0x623985: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#include "PedSlots.h"
#include "AEAudioPlatform.h"
#include "AEAudioUtility.h"
#include "PedObstacleRouting.h"
#include "PedScanners.h"


// 0x622570
CObjectScanner::CObjectScanner() {}

static __forceinline int SectorIndex_622(float v) {
    float f = (float)(v / 50.0 + 60.0);
    return (int)floor(f);
}
// every 1.5 s (3 s in task 0xe9): the nearest usable attractor around the ped (sectors within 15,
// script attractors allowed for its model / type) reported as an attractor event

// 0x622610
void CAttractorScanner::Func_622610(CPed* ped) {
    CAttractorScanner* b = this;
    if (!b->m_bActive || (ped->m_nPedFlags & 0x100))
        return;
    CTask* t = (&ped->m_intelligence->m_TaskMgr)->GetActiveTask();
    if (t && t->GetTaskType() == 0xe9) {
        b->m_timer.start = gTimeMs;
        b->m_timer.length = 3000;
        b->m_timer.set = 1;
        return;
    }
    if (!b->m_timer.set) {
        b->m_timer.start = gTimeMs;
        b->m_timer.length = 1500;
        b->m_timer.set = 1;
        if (!b->m_timer.set)
            return;
    }
    if (b->m_timer.reset) {
        b->m_timer.start = gTimeMs;
        b->m_timer.reset = 0;
    }
    if ((b->m_timer.length + b->m_timer.start) > gTimeMs)
        return;
    b->m_timer.start = gTimeMs;
    b->m_timer.length = 1500;
    b->m_timer.set = 1;
    Init();
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    int x0 = SectorIndex_622(p->x - 15.0f);
    if (x0 < 1) x0 = 0;
    int y0 = SectorIndex_622(p->y - 15.0f);
    if (y0 < 1) y0 = 0;
    int x1 = SectorIndex_622(p->x + 15.0f);
    if (x1 >= 0x77) x1 = 0x77;
    int y1 = SectorIndex_622(p->y + 15.0f);
    if (y1 >= 0x77) y1 = 0x77;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            int cx = x > 0 ? x : 0;
            if (cx > 0x76) cx = 0x77;
            int cy = y > 0 ? y : 0;
            if (cy > 0x76) cy = 0x77;
            ScanList_61fa00(&gSectors[cx + cy * 0x78].buildings, ped);
            ScanList_61fa00(gRepeatSectors[(x & 0xf) + (y & 0xf) * 16].lists[2].AsPtrList(), ped);
        }
    }
    for (int i = 0; i < 64; i++) {
        if (!g_cc6090[i])
            continue;
        tUserList* f = &gScriptedUserLists[i];
        bool ok = !f->m_bUseList;
        if (!ok) {
            for (int k = 0; k < 4 && !ok; k++)
                if (ped->m_modelIndex == f->m_UserTypes[k])
                    ok = true;
            for (int k = 0; k < 4 && !ok; k++)
                if (f->m_UserTypes[k] == -2 && f->m_UserTypesByPedType[k] == ped->m_pedType)
                    ok = true;
        }
        if (ok)
            Func_61c250((C2dEffectAttractor*)gScriptAttractors[i], (CEntity*)0, ped);
    }
    char* fx = 0;
    CEntity* e = 0;
    FindBest_61c410((C2dEffectAttractor**)&fx, &e); // blocker: fx should be C2dEffectAttractor*
    if (!fx || (fx == b->m_pEffectInUse && e == b->field_14))
        return;
    if (fx[0x34] == 7) {
        if (GetAttractorPed(fx) != ped)
            return;
        CEventScriptedAttractor ev((C2dEffect*)fx, e);
        if (ped->m_intelligence->GetEventGroup()->Add(&ev, 0)) {
            b->field_14 = e;
            b->m_pEffectInUse = fx;
        }
    } else {
        CEventAttractor ev((C2dEffect*)fx, e, 0);
        if (ped->m_intelligence->GetEventGroup()->Add(&ev, 0)) {
            b->field_14 = e;
            b->m_pEffectInUse = fx;
        }
    }
}

// a potential-walk-into-ped event for the nearest scanned ped in front whose 0.7 sphere the ped's
// go-to line crosses (skipped when both go the same way and the other is not slower)

// 0x6225d0
void CDecisionMaker::MakeDecision(int param_2, int param_3, char param_4, int param_5, int param_6, int param_7, unsigned int param_8, unsigned short* param_9, unsigned short* param_10) {
    decisions[param_2].MakeDecision(param_3, param_4, param_5, param_6, param_7, param_8, (short*)param_9, (short*)param_10);
}


// 0x622500
CEntityScanner::~CEntityScanner() {
    Clear();
}


// 0x622560
CVehicleScanner::~CVehicleScanner() {}


// 0x6225c0
CPedScanner::~CPedScanner() {}

// 0x622b40
void CPedPotentialCollisionScanner::Func_622b40(CPed* ped, CEntity* a) {
    if (!a || !(ped->m_flags & 1))
        return;
    CPedIntelligence* intel = ped->m_intelligence;
    CTask* t = (&intel->m_TaskMgr)->GetSimplestActiveTask();
    if (!t || !CTask::IsGoToTask(t) || ped->m_intelligence->GetMoveStateFromGoToTask() == 1)
        return;
    CVector* target = &((CTaskSimpleGoTo*)t)->m_vecTargetPoint; // CTask::IsGoToTask: task type 900 or 926 (go-to family)
    float best = 6.25f;
    CPed* closest = 0;
    for (int i = 0; i < 16; i++) {
        CPed* o = (CPed*)intel->m_pedScanner.m_apEntities[i];
        if (!o || !o->IsAlive() || !(o->m_flags & 1))
            continue;
        CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        CVector* mp = ped->GetPositionCopy();
        CVector d;
        d.x = op->x - mp->x;
        d.y = op->y - mp->y;
        d.z = op->z - mp->z;
        if (!(DotProduct(d, ped->m_matrix->up) > 0.0f))
            continue;
        CColSphere sp;
        sp.Set(0.7f, *(o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement), 0, 0, (char)0xff);
        CVector i1, i2;
        if (sp.IntersectLine(ped->GetPositionCopy(), target, &i1, &i2)) {
            float d2 = d.MagnitudeSqr();
            if (d2 < best) {
                best = d2;
                closest = o;
            }
        }
    }
    if (!closest)
        return;
    CTask* ot = (&closest->m_intelligence->m_TaskMgr)->GetSimplestActiveTask();
    if (ot && CTask::IsGoToTask(ot)) {
        float dot = DotProduct(ped->m_matrix->up, closest->m_matrix->up);
        if (!(dot < 0.923f)) {
            CVector va, vb;
            va.x = ped->m_vecMoveSpeed.x * 50.0;
            va.y = ped->m_vecMoveSpeed.y * 50.0;
            va.z = 0.0f;
            vb.x = closest->m_vecMoveSpeed.x * 50.0;
            vb.y = 50.0 * closest->m_vecMoveSpeed.y;
            vb.z = 0.0f;
            float ma = va.MagnitudeSqr();
            float mb = (float)(vb.MagnitudeSqr() + 0.25);
            if (1.0f < best && !AreAudioFloatsEqual(mb, 0.0f, 0.01f) && ma < mb)
                return;
        }
    }
    CEventPotentialWalkIntoPed ev((CEntity*)closest, target, ped->m_intelligence->GetMoveStateFromGoToTask());
    ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
}

// every 500 ms: a potential-walk-into-object event for the closest scanned object within 7.5
// whose outline the ped's go-to line runs into

// 0x622e30
void CObjectPotentialCollisionScanner::ScanForObjectPotentialCollisionEvents(CPed* ped) {
    CTaskTimerData* tm_ = &m_timer;
    if (!tm_->set) {
        tm_->set = 1;
        tm_->start = gTimeMs;
        tm_->length = 500;
        if (!tm_->set)
            return;
    }
    if (tm_->reset) {
        tm_->start = gTimeMs;
        tm_->reset = 0;
    }
    if (tm_->length + tm_->start > gTimeMs)
        return;
    tm_->length = 500;
    tm_->start = gTimeMs;
    tm_->set = 1;
    CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
    CTask* t = tm->GetSimplestActiveTask();
    int move = (t && CTask::IsGoToTask(t)) ? ((CTaskSimpleGoTo*)t)->move_state : 1;
    if (ped->IsPlayer() || move == 1)
        return;
    t = (&ped->m_intelligence->m_TaskMgr)->GetSimplestActiveTask();
    if (!t || !CTask::IsGoToTask(t))
        return;
    CObjectScanner scanner;
    scanner.ScanForObjectsInRange(ped);
    CEntity* obj = scanner.m_pClosestEntityInRange;
    if (obj && !(((CObject*)obj)->m_objectFlags & 0x400) && !(((CObject*)obj)->m_objectFlags & 1) && (obj->m_flags & 1)) {
        CVector* op = obj->m_matrix ? &obj->m_matrix->pos : (CVector*)&obj->m_placement;
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector d;
        d.x = pp->x - op->x;
        d.y = pp->y - op->y;
        d.z = pp->z - op->z;
        if (d.MagnitudeSqr() < 56.25) {
            CVector* c = obj->GetBoundCentre(&d);
            pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            float zLo = pp->z - 1.0f;
            pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            float zHi = pp->z + 1.0f;
            float r = gModelInfos[obj->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            float oLo = c->z - r;
            float oHi = c->z + r;
            if (zLo <= oHi && oLo <= zHi) {
                float len = 0.0f;
                if (!GetIsLineOfSightClearForPed(ped, &((CTaskSimpleGoTo*)t)->m_vecTargetPoint, obj, &len) && 0.5f < len) {
                    pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                    CVector from;
                    from.x = pp->x - 0.0f;
                    from.y = pp->y - 0.0f;
                    from.z = (float)(pp->z - 0.75);
                    if (!GetIsLineOfSightClear(&from, &((CTaskSimpleGoTo*)t)->m_vecTargetPoint, obj)) {
                        CEventPotentialWalkIntoObject ev((CObject*)obj, move);
                        ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
                    }
                }
            }
        }
    }
    // the local scanner's references are released by its dtor (inlined in the original)
}

// an acquaintance event (respect, like, seen cop, dislike, hate) about other for the ped; hate
// goes to the ped's group when it has one
