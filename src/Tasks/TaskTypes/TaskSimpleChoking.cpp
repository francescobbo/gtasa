// units.txt row 0x63ff80-0x6403cb: CTaskSimpleChoking (RTTI).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Event.h"
#include <stdlib.h>
#include <math.h>
#include "Timer.h"

extern float gTimeStep;           // 0xc0fd50 frame time step (50 = 1 s)
void DefaultAnimCB_4db9e0(CAnimBlendAssociation*, void*); // 0x4db9e0, an empty function used as a callback
int RandomRange(int lo, int hi);  // 0x407320

CTaskSimpleChoking* Func_640180(int a0, CTaskSimpleChoking* p1);

static inline CVector* EntityPos(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x63ff80
CTaskSimpleChoking::CTaskSimpleChoking(CPed* attacker, unsigned char b) {
    m_Attacker = (CPed*)(intptr_t)(intptr_t)attacker;
    field_c = 0;
    m_IsTeargas = b;
    field_19 = 0;
    if (attacker)
        ((CEntity*)attacker)->RegisterReference((CEntity**)&m_Attacker);
    m_TimeRemaining = (unsigned)((float)(rand() & 0xffff) * 3.0517578125e-05 * 1000.0) + 1000;
    m_TimeStarted = gTimeMs;
}

// 0x640040
int CTaskSimpleChoking::GetTaskType() { return 263; }

// 0x640050
CTaskSimpleChoking::~CTaskSimpleChoking() {
    if (field_c) {
        field_c->blendDelta = -4.0f;
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
    }
    if (m_Attacker)
        m_Attacker->CleanUpOldReference((CEntity**)&m_Attacker);
}

// 0x6400d0
bool CTaskSimpleChoking::MakeAbortable(void* ped, int prio, void* e) {
    if (prio != 1 && prio != 2) {
        if (field_c) {
            field_c->flags |= 4;
            field_c->blendDelta = -4.0f;
            field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
            field_c = 0;
        }
        return true;
    }
    CEvent* ev = (CEvent*)e;
    if (ev && ev->GetEventType() != 0x20 && ev->GetEventPriority() < 0x39)
        return false;
    if (field_c) {
        field_c->blendDelta = -4.0f;
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
        field_c = 0;
    }
    field_19 = 1;
    return true;
}

// 0x640180
CTaskSimpleChoking* Func_640180(int a0, CTaskSimpleChoking* p1) {
    p1->field_c = 0;
    p1->field_19 = 1;
    return p1;
}

// 0x6401a0
bool CTaskSimpleChoking::ProcessPed(void* p) {
    CPed* ped = (CPed*)p;
    if (field_19)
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
            ped->m_fAimingRotation = (float)atan2(-d.x, d.y);
    }
    unsigned step = (unsigned)(gTimeStep / 50.0 * 1000.0);
    if (m_TimeRemaining > step)
        m_TimeRemaining -= step;
    else
        m_TimeRemaining = 0;
    if (!field_c) {
        field_c = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x15, 4.0f);
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))Func_640180, this);
        float r = rand() / 32767.0;
        field_c->speed = r * 0.25 + 0.75;
    } else if (m_TimeRemaining == 0) {
        if (field_c->animId == 0x15) {
            field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
            field_c = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 10, 4.0f);
            field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))Func_640180, this);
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
// 0x646220 target: ??_GCTaskSimpleChoking@@UAEPAXI@Z
