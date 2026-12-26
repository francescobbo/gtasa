// Boundary: unproven: named by content (fall tasks: CTaskComplexFallAndGetUp, FallAndStayDown, CTaskSimpleFall).
// 0x6a39e0-0x6a43e5: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Event.h"
#include "Task.h"
#include "Ped.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "AnimBlendAggregate.h"

// 0x6a3a20
int CTaskSimpleFall::GetTaskType() { return 207; }

// 0x6a3a30 target: ??1CTaskSimpleFall@@UAE@XZ
// (inline in the header; this is this object's out-of-line copy)

// 0x6a3a90
bool CTaskSimpleFall::MakeAbortable(CPed* a, int b, CEvent* c) {
    CPed* ped = a;
    CAnimBlendAssociation* anim = GetAssociation(ped->m_rwObject, 0x7d);
    if (!anim) anim = GetAssociation(ped->m_rwObject, 0x7c);
    if (b == 2) {
        // Naming the clump keeps the event calls in the original scratch registers.
        RwObject* rw = ped->m_rwObject;
        CAnimBlendAssociation* other = GetAssociation(rw, m_nAnimId);
        if (other) other->blendDelta = -1000.0f;
        if (anim) anim->blendDelta = -1000.0f;
        m_bIsFinished = 1;
        m_nCurrentDownTime = 0;
        return true;
    }
    if (b == 1 && c && ((c->GetEventType() == 9 && ped->m_fHealth < 1.0f) || c->GetEventType() == 0x42 || c->GetEventPriority() == 0x47 || c->GetEventType() == 0x5d)) {
        float v = -2.0f;
        if (c->GetEventType() == 0x42 || c->GetEventType() == 0x5d) v = -8.0f;
        if (anim) anim->blendDelta = v;
        if (m_pAnim) {
            m_pAnim->blendDelta = v;
            m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        }
        m_pAnim = 0;
        m_nCurrentDownTime = 0;
        m_bIsFinished = 1;
        return true;
    }
    return false;
}

// 0x6a3c00
void CTaskSimpleFall::ProcessFall(CPed* ped) {
    unsigned t = ped->m_nSecondPedFlags;
    RwObject* rw = ped->m_rwObject;
    if (ped->IsPlayer() && ((t & 0x10) || (int)t < 0) && !(ped->m_nPedFlags & 1)) {
        CAnimBlendAssociation* a = FirstAssocWithFlag(((void*)rw), 0x10);
        CAnimBlendAssociation* e = 0;
        if (a && (a->animId == 0x7c || a->animId == 0x7d)) e = a;
        else e = GetAssociation(rw, 0x7c);
        if (!e) e = GetAssociation(rw, 0x7d);
        if (e) {
            if (!(0.3f < e->blendAmount)) return;
            if (!(e->blendDelta >= 0.0f)) return;
            if (!(0.667f < e->currentTime)) return;
            if (!((double)(e->currentTime - e->timeStep) < 0.6669999957084656)) return;
            e->SetCurrentTime(0.0f);
            e->flags |= 1;
            return;
        }
        if (!a) return;
        if (!((double)a->hier->totalTime * 0.800000011920929 < (double)a->currentTime)) return;
        unsigned short fl = a->flags;
        if ((fl >> 0xb) & 1) CAnimManager::BlendAnimation(((void*)rw), 0, 0x7d, 8.0f);
        else CAnimManager::BlendAnimation(((void*)rw), 0, 0x7c, 8.0f);
        return;
    }
    if (((t & 0x10) || (int)t < 0) && (ped->m_nPedFlags & 1) && !((ped->m_nPedFlags >> 1) & 1)) {
        CAnimBlendAssociation* anim = GetAssociation(rw, 0x7c);
        if (!anim) anim = GetAssociation(rw, 0x7d);
        if (anim) {
            ped->m_nSecondPedFlags &= ~0x10u;
            anim->speed = 3.0f;
            return;
        }
        CAnimBlendAssociation* p = FirstAssocWithFlag(((void*)rw), 0x10);
        if (p && !(p->flags & 1)) ped->m_nSecondPedFlags &= ~0x10u;
    }
}

// CTaskSimpleFall::FinishFallAnimCB: the fall anim's finish callback
// 0x6a3de0
void FinishFallAnimCB(CAnimBlendAssociation* a0, void* d) {
    CTaskSimpleFall* p1 = (CTaskSimpleFall*)d;
    p1->m_pAnim = 0;
    p1->m_bIsFinished = 1;
}

// 0x6a3e00 target: ??0CTaskComplexFallAndGetUp@@QAE@HHH@Z
CTaskComplexFallAndGetUp::CTaskComplexFallAndGetUp(int a0, int a1, int a2) {
    m_nFallAnimId = a0;
    m_nFallAnimGroup = a1;
    m_nFallDownTime = a2;
}

// 0x6a3e30
int CTaskComplexFallAndGetUp::GetTaskType() { return 208; }

// the fall anim by direction (0x18-0x1b, group 0); other directions leave the anim id unset
// 0x6a3e40 target: ??0CTaskComplexFallAndGetUp@@QAE@HH@Z
CTaskComplexFallAndGetUp::CTaskComplexFallAndGetUp(int direction, int downTime) {
    m_nFallDownTime = downTime;
    switch (direction) {
        case 0: m_nFallAnimId = 0x18; break;
        case 2: m_nFallAnimId = 0x1a; break;
        case 1: m_nFallAnimId = 0x19; break;
        case 3: m_nFallAnimId = 0x1b; break;
    }
    m_nFallAnimGroup = 0;
}

// 0x6a3ee0
void CTaskComplexFallAndGetUp::SetDownTime(int a) {
    m_nFallDownTime = a;
    if (m_pSubTask->GetTaskType() == 207) {
        CTaskSimpleFall* pTaskFall = (CTaskSimpleFall*)m_pSubTask;
        const int downTime = m_nFallDownTime;
        pTaskFall->m_nCurrentDownTime = downTime;
        pTaskFall->m_nTotalDownTime = downTime;
    }
}

// 0x6a3f10
int CTaskComplexFallAndGetUp::IsFalling() {
    if (m_pSubTask != 0) {
        if (m_pSubTask->GetTaskType() == 207) {
            return 1;
        }
    }
    return 0;
}

// 0x6a3f30
bool CTaskComplexFallAndGetUp::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) return m_pSubTask->MakeAbortable(a, 2, c);
    CPed* ped = a;
    if (ped->m_pedState != 0x3f && !(ped->m_nThirdPedFlags & 0x40)) {
        if (b == 1) return m_pSubTask->MakeAbortable(a, 1, c);
        if (m_pSubTask->GetTaskType() != 0xcf) {
            m_nFallDownTime = 0;
            m_pSubTask->MakeAbortable(a, b, c);
        }
    }
    return false;
}

// 0x6a3fc0
CTask* CTaskComplexFallAndGetUp::CreateFirstSubTask(CPed* p) { return new CTaskSimpleFall(m_nFallAnimId, m_nFallAnimGroup, m_nFallDownTime); }

// 0x6a4050
CTask* CTaskComplexFallAndGetUp::CreateSubTask(int type) {
    switch (type) {
        case 0xcd:
            return new CTaskSimpleGetUp();
        case 0xcf:
            return new CTaskSimpleFall(m_nFallAnimId, m_nFallAnimGroup, m_nFallDownTime);
        default: // 0x516 returns 0 too
            return 0;
    }
}

// 0x6a4040
CTask* CTaskComplexFallAndGetUp::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x6a4140 target: ??0CTaskComplexFallAndStayDown@@QAE@HH@Z
CTaskComplexFallAndStayDown::CTaskComplexFallAndStayDown(int a0, int a1) {
    field_c = a0;
    field_10 = a1;
}

// 0x6a4170
int CTaskComplexFallAndStayDown::GetTaskType() { return 209; }

// 0x6a4180 target: ??0CTaskComplexFallAndStayDown@@QAE@H@Z
CTaskComplexFallAndStayDown::CTaskComplexFallAndStayDown(int a0) {
    switch (a0) {
        case 0: field_c = 0x18; break;
        case 2: field_c = 0x1a; break;
        case 1: field_c = 0x19; break;
        case 3: field_c = 0x1b; break;
    }
    field_10 = 0;
}

// 0x6a4220
bool CTaskComplexFallAndStayDown::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) return m_pSubTask->MakeAbortable(a, 2, c);
    if (b == 1) {
        bool r = false;
        if (m_pSubTask->GetTaskType() != 0xcf) r = m_pSubTask->MakeAbortable(a, 1, c);
        return r;
    }
    if (m_pSubTask->GetTaskType() != 0xcf) m_pSubTask->MakeAbortable(a, b, c);
    return false;
}

// 0x6a42b0
CTask* CTaskComplexFallAndStayDown::CreateFirstSubTask(CPed* p) { return new CTaskSimpleFall(field_c, field_10, 99999999); }

// 0x6a4330
CTask* CTaskComplexFallAndStayDown::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x6a4340
CTaskSimpleFall* CTaskComplexFallAndStayDown::CreateSubTask(int taskType) {
    CTaskSimpleFall* result = 0;
    if (taskType == 207) {
        result = new CTaskSimpleFall(field_c, field_10, 99999999);
    } else if (taskType == 0x516) {
        result = 0; // sic: the original tests this second value and still yields null
    }
    return result;
}

// the out-of-line copy of the inline ctor in TaskSimpleClasses.h
// 0x6a39e0 target: ??0CTaskSimpleFall@@QAE@HHH@Z
