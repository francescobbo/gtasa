// Unit 0x64cec0–0x64d340: reconstructed game code.
#include "PedIntelligence.h"
#include <new>
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Timer.h"

extern float gAcquaintanceScannerThresholdDotProduct;                                                                         // 0xc97e7c (threshold)
bool CanPedTargetPed(CEntity* e, CPed* ped, char facing);                                          // 0x60da60

// The TASK_FINISHED case of CreateSubTask, inlined on both paths in the original
static inline CTask* CreateFinished_64cec0(CPed* p) {
    p->m_nThirdPedFlags &= 0xffbfffff;
    return 0;
}
// 0x64cec0
CTask* CTaskComplexKillPedOnFootStealth::CreateNextSubTask(CPed* p) {
    // the null test and the first call share one load of the subtask; the second call reloads the member
    CTask* sub = m_pSubTask;
    if (sub && (sub->GetTaskType() == 0xf4 || m_pSubTask->GetTaskType() == 0x3a7) && field_44 == -1)
        return CTaskComplexKillPedOnFoot::CreateFirstSubTask(p);
    // sic: both paths create the same subtask, so only the dead health compare is left (fld1/fcomp/fnstsw)
    if (m_PedToKill == 0 || m_PedToKill->m_fHealth < 1.0f)
        return CreateFinished_64cec0(p);
    return CreateFinished_64cec0(p);
}


// 0x64cf30
CTask* CTaskComplexKillPedOnFootStealth::CreateFirstSubTask(CPed* param_2) {
    param_2->Say(0xcd, 0, 1.0f, 0, 0, 0);
    return CTaskComplexKillPedOnFoot::CreateFirstSubTask(param_2);
}

// Draft. Probably a thiscall member of CTaskComplexKillPedOnFootStealth (this = ecx, ret 4).
// header_needs: declare `int Func_64cf70(void* p);` in that class (include/tasks/TaskComplexClasses.h).
// Here self is an explicit first argument, so this does not match yet.

// Entity position: the matrix at +0x14 (+0x30 into it) when present, else the object at +0x4.
static CVector* GetPlaceablePosition(CPlaceable* o) {
    return o->m_matrix ? &o->m_matrix->pos : o->m_placement.GetPos();
}

// 0x64cf70
CTask* CTaskComplexKillPedOnFootStealth::ControlSubTask(CPed* p) {
    CPed* ped = m_PedToKill;
    if (!ped) return CTaskComplexKillPedOnFoot::ControlSubTask(p);

    char inRange = CanPedTargetPed(p, ped, 1);
    bool reset = false;
    if (this->field_44 == -1) {
        if (inRange)
            reset = true;
        else
            this->field_44 = gTimeMs;
    } else if (inRange) {
        CVector* pp = GetPlaceablePosition(p);
        CVector* pa = GetPlaceablePosition(m_PedToKill);
        CVector v = CVector(pa->x - pp->x, pa->y - pp->y, pa->z - pp->z);
        v.Normalise();
        CMatrix* m = p->m_matrix;
        float dot = m->up.y * v.y + m->up.x * v.x + m->up.z * v.z;
        if (p->m_intelligence->CanSeeEntityWithLights(m_PedToKill, 1) > 0.0f && dot > gAcquaintanceScannerThresholdDotProduct)
            reset = true;
    }
    if (reset) {
        this->field_44 = -1;
        this->target_pos = *GetPlaceablePosition(m_PedToKill);
    }

    if (this->field_44 != -1) {
        if ((int)(gTimeMs - this->field_44) > 5000) {
            p->Say(0xce, 0, 1.0f, 0, 0, 0);
            if (-9999.9f < this->target_pos.z && m_pSubTask && m_pSubTask->GetTaskType() != 0x3a7 &&
                m_pSubTask->MakeAbortable(p, 1, 0))
                return new CTaskComplexInvestigateDisturbance(&target_pos, m_PedToKill);
            if (this->target_pos.z <= -9999.9f && m_pSubTask && m_pSubTask->GetTaskType() != 0xf4 &&
                m_pSubTask->MakeAbortable(p, 1, 0)) {
                CTaskComplexSequence* seq = new CTaskComplexSequence();
                seq->AddTask(new CTaskSimpleStandStill(1000, false, false, 8.0f));
                seq->AddTask(new CTaskSimpleRunAnim(p->m_animGroup, 4, 4.0f, 0));
                seq->AddTask(new CTaskSimpleScratchHead());
                return seq;
            }
        }
    } else if (m_pSubTask && (m_pSubTask->GetTaskType() == 0x3a7 || m_pSubTask->GetTaskType() == 0xf4) &&
               m_pSubTask->MakeAbortable(p, 1, 0)) {
        return CTaskComplexKillPedOnFoot::CreateFirstSubTask(p);
    }
    return m_pSubTask;
}
