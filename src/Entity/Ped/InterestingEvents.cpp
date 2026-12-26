// Boundary: unproven: objmap low confidence (one object 0x61aec0-0x624ec0 per objmap); address run, named by dominant class
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor into Clone
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) in CEventEscalator::Clone
#include "Ped.h"
#include <float.h>
#include "ColPoint.h"
#include "Maths.h"
#include "PedGroup.h"
#include "Clothes.h"
#include "Common.h"
#include <new>
#include "AnimBlendAggregate.h"
#include "PedObstacleRouting.h"
#include "DamageCalc.h"
#include "AttractorScanner.h"
#include "EntityScanner.h"
#include "Vehicle.h"
#include "Object.h"
#include "IkMgr.h"
#include "Fx.h"
#include "PedAttractorManager.h"
#include "EventHandler.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Event.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroup.h"
#include "FireMgr.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "Timer.h"
#include "DecisionMakers.h"
#include "RwCamera.h"
#include "Pool.h"
#include "Bike.h"
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Pool.h"
#include "InterestingEvents.h"
#include "LoadMonitor.h"
#include "Sector.h"
#include "Scripted2dEffects.h"
#include "AnimBlock.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionChoice.h"
#include "Camera.h"
#include "Cam.h"
#include "rw_api.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "PedIntelligenceProcess.h"
// 0x61bb76-0x622500: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


class CEvent;
// ---- the stuck check (0x61f030)

// the scanner's 16 entities and its closest one released
// 0x61e7b0
CInterestingEvents::CInterestingEvents() {
    m_fRadius = 30.0f;
    m_nInterestingEvent = (char)0xff;
    m_nLastScanTimeUpdate = 0;
    m_scanFlags = (m_scanFlags & 0xfe) | 0xe;
    m_CurrentFrameCounter = CTimer::m_FrameCounter - 1;
    for (int i = 0; i < 8; i++) {
        refs[i].field_0 = 0;
        refs[i].field_4 = 0;
        refs[i].entity = 0;
    }
    for (int i = 0; i < 29; i++) {
        counts[i] = 0;
        times[i] = 2000;
        bytes[i] = 5;
    }
    bytes[18] = 7;
    bytes[20] = 7;
    bytes[19] = 6;
    bytes[28] = 10;
    bytes[27] = 10;
    bytes[26] = 9;
    bytes[25] = 9;
    bytes[24] = 9;
    bytes[23] = 9;
    bytes[22] = 9;
    bytes[21] = 8;
    bytes[17] = 8;
    bytes[16] = 9;
    bytes[15] = 9;
    bytes[14] = 5;
    bytes[13] = 6;
    bytes[12] = 6;
    bytes[11] = 6;
    bytes[10] = 5;
    bytes[9] = 4;
    bytes[8] = 4;
    bytes[7] = 2;
    bytes[6] = 2;
    bytes[5] = 2;
    bytes[4] = 2;
    bytes[3] = 1;
    bytes[2] = 1;
    bytes[1] = 1;
    times[28] = 4000;
    times[27] = 4000;
    times[26] = 8000;
    times[25] = 6000;
    times[24] = 6000;
    times[23] = 6000;
    times[22] = 5000;
    times[21] = 8000;
    times[20] = 6000;
    times[19] = 5000;
    times[18] = 6000;
    times[17] = 6000;
    times[16] = 6000;
    times[15] = 6000;
    times[14] = 6000;
    times[13] = 5000;
    times[12] = 8000;
    times[11] = 6000;
    times[10] = 6000;
    times[9] = 3000;
    times[8] = 3000;
    times[7] = 3000;
    times[6] = 3000;
    times[5] = 3000;
    times[4] = 3000;
    times[3] = 5000;
    times[2] = 5000;
    times[1] = 5000;
}

// a remark of type what about ped: when enabled (+0x12c bit 0), ped is within field_138 of the
// spot field_138 ahead of the player (seen from the camera), in front of the camera if bit 1, and
// in sight of the camera, it takes a slot: a free one or one whose remark is less important or
// stale, once the type's own wait (counts) is over (not the slot +0x154)

// 0x61e970
void CInterestingEvents::Add(int what, CPed* ped) {
    if (!(m_scanFlags & 1) || !ped)
        return;
    CVector cam = gCamera.m_cams[gCamera.m_nActiveCam].m_vecSource;
    if (m_CurrentFrameCounter != (int)CTimer::m_FrameCounter) {
        m_CurrentFrameCounter = CTimer::m_FrameCounter;
        CEntity* pl = (CEntity*)FindPlayerPed(-1);
        CVector* pp = pl->m_matrix ? &pl->m_matrix->pos : (CVector*)&pl->m_placement;
        CVector d;
        d.x = pp->x - cam.x;
        d.y = pp->y - cam.y;
        d.z = pp->z - cam.z;
        field_148 = d;
        field_148.z = 0.0f;
        if (0.0f == field_148.NormaliseAndMag()) {
            CMatrixLink* m = pl->m_matrix;
            field_148 = m->up;
        }
        float r = m_fRadius;
        CVector o;
        o.x = r * field_148.x;
        o.y = field_148.y * r;
        o.z = r * field_148.z;
        pp = pl->m_matrix ? &pl->m_matrix->pos : (CVector*)&pl->m_placement;
        CVector c;
        c.x = pp->x + o.x;
        c.y = pp->y + o.y;
        c.z = pp->z + o.z;
        m_vecCenter = c;
    }
    float r2 = m_fRadius * m_fRadius;
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector dist;
    dist.x = m_vecCenter.x - q->x;
    dist.y = m_vecCenter.y - q->y;
    float d2 = dist.x * dist.x + dist.y * dist.y;
    if (!(d2 <= r2))
        return;
    if (m_scanFlags & 2) {
        float dot = field_148.x * cam.x + cam.y * field_148.y + cam.z * field_148.z;
        float c = -dot;
        q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float s = q->y * field_148.y + q->x * field_148.x + q->z * field_148.z;
        s += c;
        if (s < 0.0f)
            return;
    }
    q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    if (!IsLineOfSightClear(&cam, q, 1, 0, 0, 0, 0, 1, 0))
        return;
    unsigned now = gTimeMs;
    int prio = bytes[what];
    bool due = now > (unsigned)counts[what];
    TInterestingEvent* e = refs;
    int i;
    for (i = 0; i < 8; i++, e++) {
        int t = e->field_0;
        bool fixed = m_nInterestingEvent == i;
        bool stale = now > times[t] + (unsigned)e->field_4;
        if (!e->entity) {
            e->field_0 = 0;
            e->entity = 0;
            break;
        }
        if (!t || ((prio >= bytes[t] || stale) && due && !fixed))
            break;
    }
    if (i == 8)
        return;
    if (e->entity)
        e->entity->CleanUpOldReference((CEntity**)&e->entity);
    e->field_0 = what;
    e->entity = ped;
    e->field_4 = now;
    ped->RegisterReference((CEntity**)&e->entity);
    if (m_scanFlags & 8)
        counts[what] = (times[what] >> 1) + now;
    else
        counts[what] = now;
}


// 0x61ee70 target: ?GetId@?$ObjectPool@VCPedIntelligence@@@@QAEHH@Z
template int ObjectPool<CPedIntelligence>::GetId(int i);


// 0x61eee0
void CDecisionMaker::SetDecision(int event, const CDecision* source) {
    decisions[event].Set(source);
}


// 0x61ef40
void CDecisionMaker::AddDecisionResponse(int event, int task, const float* probs, const int* flags) {
    decisions[event].Func_61c8f0(task, probs, flags);
}

static inline CVector* Pos_61f(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
// a ped that has hardly moved for a while (on the ground: put back onto it; on a building: pushed
// sideways towards the lower side): a CEventStuckInAir, unless one with +0xc over 1 is pending

// 0x61ee90 target: ?SetUsedAt@?$ObjectPool@VCPedIntelligence@@@@QAEXH@Z
template void ObjectPool<CPedIntelligence>::SetUsedAt(int handle);


// 0x61ef00
void CDecisionMaker::ClearDecision(int param_2) {
    CDecision* d = &decisions[param_2];
    int iVar1;

    iVar1 = 0;
    do {
        d->types[iVar1] = -1;
        d->probs[iVar1][0] = 0; // the original clears the four bytes with one dword store
        d->probs[iVar1][1] = 0;
        d->probs[iVar1][2] = 0;
        d->probs[iVar1][3] = 0;
        d->flags[iVar1][0] = 0;
        d->flags[iVar1][1] = 0;
        iVar1 = iVar1 + 1;
    } while (iVar1 < 6);
    return;
}


// 0x61ef70
bool CDecisionMaker::Func_61ef70(int param_2) {
    int* row = decisions[param_2].types;
    bool r = false;
    int i = 0;
    do {
        if (row[i] != 200) {
            r = true;
            break;
        }
        i++;
    } while (i < 6);
    return r;
}


// 0x61ed60
void CInterestingEvents::InvalidateEvent(TInterestingEvent* e) {
    int iVar2 = 0;
    TInterestingEvent* p = refs;
    do {
        if (p == e) {
            p->field_4 = 0;
            if (p->entity != 0) {
                p->entity->CleanUpOldReference((CEntity**)&p->entity);
                p->entity = 0;
            }
            if (m_nInterestingEvent == iVar2) {
                (*(unsigned char*)&m_nInterestingEvent) = 0xff;
            }
            return;
        }
        iVar2 = iVar2 + 1;
        p++;
    } while (iVar2 < 8);
    return;
}


// 0x61eca0
TInterestingEvent* CInterestingEvents::GetInterestingEvent() {
    TInterestingEvent* slots = refs;
    unsigned int now = gTimeMs;
    signed char cur;
    if ((m_scanFlags & 4) && (cur = (signed char)m_nInterestingEvent) != -1) {
        TInterestingEvent* s = &slots[cur];
        if (s->entity != 0 && now < (unsigned int)times[s->field_0] + s->field_4)
            return s;
    }
    int bestRank = 0;
    int best = -1;
    int i = 0;
    TInterestingEvent* s = slots;
    do {
        if (s->entity != 0 && now < (unsigned int)times[s->field_0] + s->field_4) {
            int rank = bytes[s->field_0];
            if (rank > bestRank || (rand() & 0xffff) < 0x80) {
                bestRank = bytes[s->field_0];
                best = i;
            }
        }
        i++;
        s++;
    } while (i < 8);
    m_nInterestingEvent = (char)best;
    if (best != -1)
        return &slots[best];
    return 0;
}


// 0x61edc0
void CInterestingEvents::InvalidateNonVisibleEvents() {
    CInterestingEvents* self = this;
    CVector cam = gCamera.m_cams[gCamera.m_nActiveCam].m_vecSource;
    for (int i = 0; i < 8; i++) {
        CEntity* ent = self->refs[i].entity;
        if (ent) {
            CVector* entPos = ent->m_matrix ? &ent->m_matrix->pos : (CVector*)&ent->m_placement;
            if (!IsLineOfSightClear(&cam, entPos, 1, 0, 0, 0, 0, 1, 0)) {
                self->refs[i].field_4 = 0;
                if (self->refs[i].entity)
                    self->refs[i].entity->CleanUpOldReference((CEntity**)&self->refs[i].entity);
                self->refs[i].entity = 0;
                if (self->m_nInterestingEvent == i)
                    self->m_nInterestingEvent = (char)0xff;
            }
        }
    }
}


// 0x61efb0
CEvent* CEventEscalator::Clone() {
    return new CEventEscalator();
}

// the deleting dtor of CEventEscalator: the original emits it in the TU of CEventEscalator::Clone (this file)
// 0x61f000 target: ??_GCEventEscalator@@UAEPAXI@Z
