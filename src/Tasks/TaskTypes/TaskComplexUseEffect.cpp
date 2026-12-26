// 0x654510-0x654917: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedAttractor.h"
#include "PedAttractorManager.h"
#include "tasks/TaskComplexClasses.h"
#include "Entity.h"
#include "Ped.h"
#include "Event.h"
#include "Wanted.h"
#include "events/EventClasses.h"
#include "ScriptEffects.h"

// the attractor manager as seen from here (0x608cd0 creates it)
CPedAttractorManager* GetPedAttractorManager(); // 0x608cd0

// 0x654510
CTaskComplexUseEffect::CTaskComplexUseEffect(C2dEffectAttractor* fx, CEntity* e) {
    m_2dFx = fx;
    m_Entity = e;
    m_PedAttractor = 0;
    m_Ped = 0;
    m_MoveState = 4;
    m_bAbort = false;
    if (e)
        e->RegisterReference((CEntity**)&m_Entity);
}

// 0x654580
int CTaskComplexUseEffect::GetTaskType() { return 233; }

// 0x654590 target: ??1CTaskComplexUseEffect@@UAE@XZ

static inline void FromSubtract(CVector& d, const CVector& a, const CVector& b) { d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z; }

// the sub task aborted: the attractor dropped (the ped reference just cleared, sic); a ped bumping
// into a running sub task 0x393 within 2.25 of its point, its other ped near too and in state 1,
// keeps the effect from being used again
// 0x654610
bool CTaskComplexUseEffect::MakeAbortable(CPed* ped, int prio, CEvent* event) {
    if (m_pSubTask->MakeAbortable(ped, prio, event)) {
        GetPedAttractorManager()->DeRegisterPed(ped, m_PedAttractor);
        m_PedAttractor = 0;
        m_Ped = 0;
        if (event && m_pSubTask->GetTaskType() == 0x393) {
            const CVector& pos = ((CTaskComplexGoToAttractor*)m_pSubTask)->m_AttractPos;
            int t = event->GetEventType();
            if (t == 2 || t == 3) {
                CVector d;
                FromSubtract(d, *PLACEABLE_POS(ped), pos);
                d.z = 0.0f;
                float d2 = d.MagnitudeSqr();
                if (d2 < 2.25f) {
                    CEntity* o = ((CEventPedCollisionWithPed*)event)->m_victim;
                    if (o) {
                        FromSubtract(d, *PLACEABLE_POS(o), pos);
                        d.z = 0.0f;
                        if (d.MagnitudeSqr() < 2.25f && ((CPed*)o)->m_nMoveState == 1 /* t is 2/3: CEventPedCollisionWithPed(+Player), +0x14 the other ped */)
                            m_bAbort = true;
                    }
                }
            }
        }
        return true;
    }
    return false;
}

// the attractor's next task while the ped still holds it
// 0x654750
CTask* CTaskComplexUseEffect::CreateNextSubTask(CPed* ped) {
    if (m_PedAttractor && GetPedAttractorManager()->GetRelevantAttractor(ped, m_2dFx, m_Entity) == m_PedAttractor)
        return m_PedAttractor->GetTaskForPed(ped);
    return 0;
}

// registers the ped at the effect's attractor (none when used up, or a lone effect without a script
// index): its task, else a CTaskSimpleNone
// 0x654790
CTask* CTaskComplexUseEffect::CreateFirstSubTask(CPed* ped) {
    if (m_Ped)
        m_Ped->CleanUpOldReference((CEntity**)&m_Ped);
    m_Ped = ped;
    if (ped)
        ((CEntity*)ped)->RegisterReference((CEntity**)&m_Ped);
    if (m_bAbort)
        m_PedAttractor = 0;
    else if (!m_Entity && GetEffectIndex(m_2dFx) < 0)
        m_PedAttractor = 0;
    else if (m_Entity)
        m_PedAttractor = GetPedAttractorManager()->RegisterPedWithAttractor(ped, m_2dFx, m_Entity, m_MoveState);
    else
        m_PedAttractor = GetPedAttractorManager()->RegisterPedWithAttractor(ped, m_2dFx, 0, m_MoveState);
    if (m_PedAttractor)
        return m_PedAttractor->GetTaskForPed(ped);
    return new CTaskSimpleNone();
}

// cops drop the effect when the player is wanted and 0x57c1b0 agrees (and the sub task aborts)
// 0x654890
CTask* CTaskComplexUseEffect::ControlSubTask(CPed* ped) {
    if (ped->m_pedType == 6 && FindPlayerWanted(-1)->m_WantedLevel && FindPlayerWanted(-1)->CanCopJoinPursuit(ped) && m_pSubTask->MakeAbortable(ped, 1, 0)) {
        GetPedAttractorManager()->DeRegisterPed(ped, m_PedAttractor);
        return 0;
    }
    if (m_PedAttractor)
        return m_PedAttractor->GetTaskForPed(ped);
    return CreateFirstSubTask(ped);
}

// the deleting dtor (emitted with the vtable in this file)
// 0x65b550 target: ??_GCTaskComplexUseEffect@@UAEPAXI@Z
