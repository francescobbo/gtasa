// 0x656900-0x656b1f: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Entity.h"
#include "Entity.h"
#include "IkMgr.h"
#include "Ped.h"

// 0x656900
CTaskSimpleTriggerLookAt::CTaskSimpleTriggerLookAt(CEntity* target, int time, int b, CVector pos, bool flag, float r,
                                                   int d, int e)
    : m_Entity(target), m_Time(time), m_OffsetBoneTag(b), m_OffsetPos(pos), m_UseTorso(flag), m_Speed(r),
      m_BlendTime(d), m_Priority(e) {
    if (m_Entity) {
        m_Entity->RegisterReference((CEntity**)&m_Entity);
        m_NonNullEntity = 1;
    } else {
        m_NonNullEntity = 0;
    }
}

// 0x6569a0
int CTaskSimpleTriggerLookAt::GetTaskType() { return 269; }

// 0x656a10
CTask* CTaskSimpleTriggerLookAt::Clone() {
    int time = m_Time;
    int b = m_OffsetBoneTag;
    if (b > -1 && m_Entity == 0) {
        b = -1;
        time = 100;
    }
    return new CTaskSimpleTriggerLookAt(m_Entity, time, b, m_OffsetPos, m_UseTorso, m_Speed, m_BlendTime, m_Priority);
}

// 0x656ac0
bool CTaskSimpleTriggerLookAt::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x6569b0
CTaskSimpleTriggerLookAt::~CTaskSimpleTriggerLookAt() {
    if (m_Entity != 0) {
        m_Entity->CleanUpOldReference((CEntity**)&m_Entity);
    }
}

// starts the IK look unless it is flagged (+0x2c) and has no target; always done
// 0x656ad0
bool CTaskSimpleTriggerLookAt::ProcessPed(CPed* ped) {
    if (!m_NonNullEntity || m_Entity)
        gIkMgr.LookAt("TaskTriggerLookAt", ped, m_Entity, m_Time, m_OffsetBoneTag, &m_OffsetPos, m_UseTorso, m_Speed,
                               m_BlendTime, m_Priority, 0);
    return true;
}
