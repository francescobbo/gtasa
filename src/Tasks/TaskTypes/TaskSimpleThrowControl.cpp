// 0x63f4d0-0x63f82d: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Vector.h"
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include <math.h>

static inline CVector* EntityPos(void* e) {
    CPlaceable* p = (CPlaceable*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}

// 0x63f4d0
CTaskSimpleThrowControl::CTaskSimpleThrowControl(CEntity* target, CVector* pos) {
    m_TargetEntity = target;
    CVector* tgt = &m_TargetPos;
    tgt->x = 0.0f;
    tgt->y = 0.0f;
    tgt->z = 0.0f;
    field_8 = 0;
    throw_started = 0;
    if (m_TargetEntity)
        m_TargetEntity->RegisterReference(&m_TargetEntity);
    if (pos)
        *tgt = *pos;
}

// 0x63f560
int CTaskSimpleThrowControl::GetTaskType() { return 1021; }

// 0x63f570
CTaskSimpleThrowControl::~CTaskSimpleThrowControl() {
    if (m_TargetEntity) {
        m_TargetEntity->CleanUpOldReference(&m_TargetEntity);
        return;
    }
}

// 0x63f5d0
bool CTaskSimpleThrowControl::MakeAbortable(CPed* p, int a, CEvent* b) {
    if (p->m_intelligence->GetTaskThrow())
        return p->m_intelligence->GetTaskSecondaryAttack()->MakeAbortable(p, a, b);
    return true;
}

// 0x63f620
bool CTaskSimpleThrowControl::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_8)
        return true;
    ped->SetMoveState(1);
    CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
    if (tm->GetTaskSecondary(0)) {
        if (tm->GetTaskSecondary(0)->GetTaskType() != 0x3fa) {
            tm->GetTaskSecondary(0)->MakeAbortable(ped, 1, 0);
            return false;
        }
    } else {
        if (throw_started)
            return true;
        tm->SetTaskSecondary(new CTaskSimpleThrowProjectile(m_TargetEntity, m_TargetPos), 0);
        throw_started = 1;
    }
    CTaskSimpleThrowProjectile* thrown = (CTaskSimpleThrowProjectile*)ped->m_intelligence->GetTaskThrow();
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    CVector* pos = VectorsDiffer(&m_TargetPos, &zero) ? &m_TargetPos : 0;
    if (m_TargetEntity || pos) {
        CVector* me = EntityPos(ped);
        CVector* to = m_TargetEntity ? EntityPos(m_TargetEntity) : pos;
        CVector d;
        d.x = to->x - me->x;
        d.y = to->y - me->y;
        d.z = to->z - me->z;
        ped->m_fAimingRotation = atan2f(-d.x, d.y);
    }
    if (throw_started) {
        if (thrown->m_bIsFinished)
            return true;
        if (pos)
            thrown->m_TargetPos = *pos;
    }
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x6460b0 target: ??_GCTaskSimpleThrowControl@@UAEPAXI@Z
