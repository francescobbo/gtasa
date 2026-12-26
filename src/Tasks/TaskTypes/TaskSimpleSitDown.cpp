// 0x6530d0-0x6531f0: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"

// 0x6530d0
CTaskSimpleSitDown::CTaskSimpleSitDown(char a0) {
    m_sitOnStep = a0;
    m_animFinished = 0;
    m_anim = 0;
}

// 0x653100
int CTaskSimpleSitDown::GetTaskType() { return 220; }

// 0x653110
CTaskSimpleSitDown::~CTaskSimpleSitDown() {
    if (m_anim) {
        m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
}

// 0x653170
bool CTaskSimpleSitDown::MakeAbortable(CPed* ped, int prio, CEvent* e) {
    if (prio == 2) {
        if (m_anim) {
            m_anim->blendDelta = -1000.0f;
            m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_anim = 0;
        }
        return true;
    }
    if (prio == 1) {
        if (m_anim) {
            m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_anim = 0;
        }
        return true;
    }
    if (m_anim) {
        m_anim->flags |= 4;
        m_anim->blendDelta = -4.0f;
    }
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65a680 target: ??_GCTaskSimpleSitDown@@UAEPAXI@Z
