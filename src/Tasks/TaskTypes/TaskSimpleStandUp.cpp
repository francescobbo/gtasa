// Boundary: unproven: objmap low confidence; kept whole, named by its dominant class (CTaskSimpleStandUp; also CTaskComplexSitDownThenIdleThenStandUp).
// 0x6533a0-0x653855: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include <new>                                     // placement new for the sub task ctors
#include "AnimManager.h"
#include "Streaming.h"

// with the seat anims wanted (+0x10): the "attractors" anim block referenced once loaded, else
// requested (model 0x63e7 + block)

// 0x6533a0
CTaskSimpleStandUp::CTaskSimpleStandUp(char a0) {
    m_sitAfterStep = a0;
    m_hasAnimFinished = 0;
    m_anim = 0;
}

// 0x6533d0
int CTaskSimpleStandUp::GetTaskType() { return 222; }

// 0x6533e0
CTaskSimpleStandUp::~CTaskSimpleStandUp() {
    if (m_anim) {
        m_anim->SetFinishCallback(DefaultAnimCB, 0);
    }
}

// urgent: the anim blended out fast and dropped; asked (1): dropped; else it is made to blend out
// (-4, flag 4 at +0x2e) and the task goes on
// 0x653440
bool CTaskSimpleStandUp::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio == 2) {
        if (m_anim) {
            m_anim->blendDelta = -1000.0f;
            m_anim->SetFinishCallback(DefaultAnimCB, 0);
            m_anim = nullptr;
        }
        return true;
    }
    if (prio == 1) {
        if (m_anim) {
            m_anim->SetFinishCallback(DefaultAnimCB, 0);
            m_anim = nullptr;
        }
        return true;
    }
    if (m_anim) {
        m_anim->flags |= 4;
        m_anim->blendDelta = -4.0f;
    }
    return false;
}

// 0x6534c0
void CTaskSimpleStandUp::FinishAnimStandUpCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleStandUp* task = (CTaskSimpleStandUp*)p1;
    task->m_anim = 0;
    task->m_hasAnimFinished = 1;
}

// the stand-up anim (0x35/0x135 with the flag, else 0/0x95) blended in at 4, 0x6534c0 when done
// 0x6534e0
void CTaskSimpleStandUp::StartAnim(CPed* ped) {
    CAnimBlendAssociation* anim = m_sitAfterStep ? CAnimManager::BlendAnimation(((void*)ped->m_rwObject), 0x35, 0x135, 4.0f)
                                          : CAnimManager::BlendAnimation(((void*)ped->m_rwObject), 0, 0x95, 4.0f);
    m_anim = anim;
    anim->SetFinishCallback(CTaskSimpleStandUp::FinishAnimStandUpCB, this);
}

// 0x653540
CTaskComplexSitDownThenIdleThenStandUp::CTaskComplexSitDownThenIdleThenStandUp(int a0, char a1, char a2) {
    m_durationMs = a0;
    m_sitOnStep = a1;
    m_doInstantly = a2;
    m_animBlockRefAdded = 0;
}

// 0x653570
int CTaskComplexSitDownThenIdleThenStandUp::GetTaskType() { return 223; }

// 0x653580
CTaskComplexSitDownThenIdleThenStandUp::~CTaskComplexSitDownThenIdleThenStandUp() {
    if (m_animBlockRefAdded) {
        int r0 = CAnimManager::GetAnimationBlockIndex("attractors");
        CAnimManager::RemoveAnimBlockRef(r0);
        m_animBlockRefAdded = 0;
    }
}

// urgent: up to the sub task; else the time ends (0) and the sub task is asked to stop, false
// 0x6535f0
bool CTaskComplexSitDownThenIdleThenStandUp::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio == 2)
        return m_pSubTask->MakeAbortable(ped, 2, e);
    m_durationMs = 0;
    m_pSubTask->MakeAbortable(ped, 0, e);
    return false;
}

// the next sub task by id: 0xdc SitDown, 0xdd SitIdle (time +0xc, flag +0x10), 0xde StandUp (flag
// +0x10), else null. A thiscall member (ecx = the task, ret 4), not virtual; nothing calls it.
// 0x653640
CTaskSimple* CTaskComplexSitDownThenIdleThenStandUp::CreateSubTask(int id) {
    if (id == 0xdc)
        return new CTaskSimpleSitDown(this->m_sitOnStep);
    if (id == 0xdd)
        return new CTaskSimpleSitIdle(this->m_durationMs, this->m_sitOnStep != 0);
    if (id == 0xde)
        return new CTaskSimpleStandUp(this->m_sitOnStep);
    return 0;
}

// a stand-still of 100 ms (blend 8) first
// This unit inlines the ctor (0x651550 is its out-of-line copy, in TaskSimpleDie.cpp): it saw an inline definition.
inline CTaskSimpleStandStill::CTaskSimpleStandStill(int time, bool looped, bool idle, float blend)
    : field_8(time), field_18(looped), ends_with_idle_anim(idle), blend_delta(blend) {}

// 0x653770
CTask* CTaskComplexSitDownThenIdleThenStandUp::CreateFirstSubTask(CPed* ped) {
    return new CTaskSimpleStandStill(100, false, false, 8.0f);
}

// 0x653800
CTask* CTaskComplexSitDownThenIdleThenStandUp::ControlSubTask(CPed* ped) {
    if (!m_animBlockRefAdded && m_sitOnStep) {
        int i = CAnimManager::GetAnimationBlockIndex("attractors");
        if (gAnimBlocks[i].isLoaded != 1)
            RequestModel(i + 25575, 8);
        else {
            CAnimManager::AddAnimBlockRef(i);
            m_animBlockRefAdded = 1;
        }
    }
    return m_pSubTask;
}

// the deleting dtors (emitted with the vtables in this file)
// 0x65aa60 target: ??_GCTaskSimpleStandUp@@UAEPAXI@Z
// 0x65ab00 target: ??_GCTaskComplexSitDownThenIdleThenStandUp@@UAEPAXI@Z
