// 0x6a4440-0x6a45cf: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "Event.h"
#include "Ped.h"
#include "tasks/TaskSimpleClasses.h"
#include "Timer.h"
#include <string.h>


// 0x6a4440
CTaskSimpleInAir::CTaskSimpleInAir(unsigned char a0, unsigned char a1, unsigned char a2)
    : CTaskSimple(), m_pAnim(0), m_fMinZSpeed(0.0f), m_bUsingJumpGlide(a0), m_bUsingFallGlide(a1), m_bUsingClimbJump(a2) {
    m_nProcessCounter = 0;
    memset(&timer_start, 0, 10); // matching-only: the timer fields as one zero block
    m_pClimbEntity = 0;
    reinterpret_cast<CTaskTimer*>(&timer_start)->Set(gTimeMs, 500);
}

// 0x6a44b0
int CTaskSimpleInAir::GetTaskType() { return 241; }

// 0x6a44c0
CTaskSimpleInAir::~CTaskSimpleInAir() {
    if (m_pAnim) {
        m_pAnim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
    if (m_pClimbEntity) {
        m_pClimbEntity->CleanUpOldReference(&m_pClimbEntity);
        return;
    }
}

// 0x6a4530
bool CTaskSimpleInAir::MakeAbortable(CPed* p, int priority, CEvent* cause) {
    CPed* ped = p;
    CEvent* event = cause;
    // Shared exits keep the immediate-priority check after the animation cleanup in the binary.
    if (priority == 1) {
        if (ped->m_nSecondPedFlags & 0x80000)
            goto abort;
        if (event && ((event->GetEventType() == 0x20 && event->GetEventPriority() == 0x47) ||
                       event->GetEventType() == 0x5d))
            goto abort;
        goto fail;
    } else if (priority != 2)
        goto fail;
abort:
    if (m_pAnim) {
        m_pAnim->blendDelta = -8.0f;
        m_pAnim->flags |= 4;
        m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        m_pAnim = 0;
    }
    ped->m_nPedFlags &= ~0x200u;
    return true;
fail:
    return false;
}

// 0x6a8f90 target: ??_GCTaskSimpleInAir@@UAEPAXI@Z
