// 0x63ff80-0x6403cb: CTaskSimpleChoking (RTTI).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Event.h"
#include <stdlib.h>
#include <math.h>
#include "Timer.h"
#include "Streaming.h"



static inline CVector* EntityPos(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x63ff80
CTaskSimpleChoking::CTaskSimpleChoking(CPed* attacker, unsigned char b) {
    m_Attacker = (CPed*)(intptr_t)attacker;
    field_c = 0;
    m_IsTeargas = b;
    finished = 0;
    if (attacker)
        ((CEntity*)attacker)->RegisterReference((CEntity**)&m_Attacker);
    float r = (float)(rand() & 0xffff) * 3.0517578125e-05; // stored as a float before the *1000 (fstp/fld in the asm)
    m_TimeRemaining = (unsigned)((double)r * 1000.0) + 1000;
    m_TimeStarted = gTimeMs;
}

// 0x640040
int CTaskSimpleChoking::GetTaskType() { return 263; }

// 0x640050
CTaskSimpleChoking::~CTaskSimpleChoking() {
    if (field_c) {
        field_c->blendDelta = -4.0f;
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
    if (m_Attacker)
        m_Attacker->CleanUpOldReference((CEntity**)&m_Attacker);
}

// 0x6400d0
bool CTaskSimpleChoking::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio != 1 && prio != 2) {
        if (field_c) {
            field_c->flags |= 4;
            field_c->blendDelta = -4.0f;
            field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            field_c = 0;
        }
        return true;
    }
    CEvent* ev = e;
    if (ev && ev->GetEventType() != 0x20 && ev->GetEventPriority() < 0x39)
        return false;
    if (field_c) {
        field_c->blendDelta = -4.0f;
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        field_c = 0;
    }
    finished = 1;
    return true;
}

// 0x640180
void CTaskSimpleChoking::DeleteAnimChokeCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleChoking* t = (CTaskSimpleChoking*)p1;
    t->field_c = 0;
    t->finished = 1;
}

// 0x6401a0
bool CTaskSimpleChoking::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (finished)
        return true;
    if (m_Attacker && !ped->IsPlayer() && !m_IsTeargas) {
        CMatrixLink* m = ped->m_matrix;
        CVector* mine = EntityPos(ped);
        CVector* his = EntityPos(m_Attacker);
        CVector d;
        d.x = his->x - mine->x;
        d.y = his->y - mine->y;
        d.z = his->z - mine->z;
        float dot = m->up.y * d.y + m->up.x * d.x + m->up.z * d.z;
        if (dot > 0.0f)
            ped->m_fAimingRotation = atan2(-d.x, d.y);
    }
#ifdef GTA_PORT
    // Port: the frame's ms truncated from gTimeStep lose up to 14 % at high rates (docs/fps T20). Above 30 fps the
    // frame's gTimeMs delta (with the port's ms carry); at 30 fps or slower the original expression.
    unsigned step = PortK() == 1.0f ? (unsigned)(gTimeStep / 50.0 * 1000.0) : gTimeMs - gPrevTimeInMs;
#else
    unsigned step = (unsigned)(gTimeStep / 50.0 * 1000.0);
#endif
    if (m_TimeRemaining > step)
        m_TimeRemaining -= step;
    else
        m_TimeRemaining = 0;
    if (!field_c) {
        field_c = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x15, 4.0f);
        field_c->SetFinishCallback(CTaskSimpleChoking::DeleteAnimChokeCB, this);
        float r = rand() / 32767.0;
        field_c->speed = r * 0.25 + 0.75;
    } else if (m_TimeRemaining == 0) {
        if (field_c->animId == 0x15) {
            field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            field_c = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 10, 4.0f);
            field_c->SetFinishCallback(CTaskSimpleChoking::DeleteAnimChokeCB, this);
            unsigned t = gTimeMs - m_TimeStarted;
            m_TimeRemaining = t;
            if (t < (unsigned)RandomRange(8000, 12000))
                m_TimeRemaining = t;
            else
                m_TimeRemaining = RandomRange(8000, 12000);
        } else {
            field_c->blendDelta = -4.0f;
            field_c->flags |= 4;
        }
    }
    ped->Say(0x154, 0, 1.0f, 0, 0, 0);
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// merged from Tasks/TaskTypes/TaskSimpleChoking.cpp (a fragment of the old unit at 0x6403d0; objmap ties it to this object)
// 0x6403d0
void CTaskSimpleChoking::SetAttacker(CPed* ped, CPed* attacker, unsigned char b) {
    m_IsTeargas = b;
    if (attacker != m_Attacker) {
        if (m_Attacker)
            m_Attacker->CleanUpOldReference((CEntity**)&m_Attacker);
        m_Attacker = attacker;
        if (attacker)
            ((CEntity*)attacker)->RegisterReference((CEntity**)&m_Attacker);
    }
    if (finished)
        finished = 0;
    if (!field_c || field_c->animId == 0x15) {
        float t = (float)(rand() & 0xffff) * 3.0517578125e-05;
        m_TimeRemaining = (int)(t * 1000.0) + 1000;
        return;
    }
    field_c->SetFinishCallback((AnimCallback)DefaultAnimCB, 0);
    field_c = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x15, 4.0f);
    field_c->SetFinishCallback(CTaskSimpleChoking::DeleteAnimChokeCB, this);
    float r = rand() / 32767.0;
    field_c->speed = r * 0.30000001192092896 + 0.800000011920929;
    m_TimeStarted = gTimeMs - m_TimeRemaining;
    float t = (float)(rand() & 0xffff) * 3.0517578125e-05;
    m_TimeRemaining = (int)(t * 1000.0) + 1000;
}

// 0x646220 target: ??_GCTaskSimpleChoking@@UAEPAXI@Z
