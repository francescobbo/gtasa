// 0x687b20-0x687f22: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Timer.h"


// 0x687b20
CTaskComplexTrackEntity::CTaskComplexTrackEntity(CEntity* e, CVector offset, unsigned char a5, int a6, float a7, float a8, unsigned char a9) : CTaskComplex() {
    m_toTrack = e;
    field_10 = offset;
    field_1c = a5;
    field_20 = a6;
    m_rangeMin = a7;
    m_rangeMax = a8;
    field_2c = a9;
    e->RegisterReference(&m_toTrack); // no null check in the original
    m_fMoveRatio = -1.0f;
}

// 0x687bc0
int CTaskComplexTrackEntity::GetTaskType() { return 925; }

// 0x687bd0
CTaskComplexTrackEntity::~CTaskComplexTrackEntity() {
    if (m_toTrack) {
        m_toTrack->CleanUpOldReference(&m_toTrack);
        return;
    }
}

// 0x68c190 target: ??_GCTaskComplexTrackEntity@@UAEPAXI@Z
// 0x687c30
bool CTaskComplexTrackEntity::MakeAbortable(CPed* p, int priority, CEvent* ev) {
    if (m_pSubTask->MakeAbortable(p, priority, ev))
        return true;
    return false;
}

// 0x687c60
CTask* CTaskComplexTrackEntity::Clone() {
    int offset;
    if (m_timer.set) {
        offset = m_timer.GetTimeLeft();
    } else
        offset = field_20;
    CTaskComplexTrackEntity* copy = new CTaskComplexTrackEntity(m_toTrack, field_10, field_1c, offset, m_rangeMin, m_rangeMax, field_2c);
    copy->m_fMoveRatio = m_fMoveRatio; // sic: no null check, as in the original
    return copy;
}


// shortcut: the original's SEH frame (fs:0 push, state in [ebp-4]) is not reproduced, it only matters for unwinding.
// 0x687d10
CTask* CTaskComplexTrackEntity::CreateNextSubTask(CPed* p) {
    if (m_toTrack == 0)
        return 0;
    if (m_pSubTask != 0 && m_pSubTask->GetTaskType() == 0xcb) {
        if (dist_sq < m_rangeMin * m_rangeMin)
            return new CTaskSimpleGoToPointFine(m_fMoveRatio, entity_pos, 0.25f, 0);
        return new CTaskComplexFollowNodeRoute(6, m_toTrack->m_matrix ? &m_toTrack->m_matrix->pos : (CVector*)&m_toTrack->m_placement, 0.5f, 0.2f, 2.0f, false, -1, true);
    }
    return new CTaskSimpleStandStill(0x32, false, false, 8.0f);
}


// 0x687eb0
CTask* CTaskComplexTrackEntity::CreateFirstSubTask(CPed* p) {
    if (m_fMoveRatio < 0.0f) {
        int t = p->m_nMoveState;
        if (t == 1)
            m_fMoveRatio = 0.0f;
        else if (t == 4)
            m_fMoveRatio = 1.0f;
        else if (t == 6)
            m_fMoveRatio = 2.0f;
        else
            m_fMoveRatio = 3.0f;
    }
    return CreateNextSubTask(p);
}
