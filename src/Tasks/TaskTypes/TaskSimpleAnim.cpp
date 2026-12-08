// Boundary: unproven: CTaskSimpleAnim destructor (detaches the anim). The original calls 0x639da0 from 0x63a5a0 (the CTaskSimplePlayHandSignalAnim destructor, which runs the base destructor); it is a separate object from TaskAnimations.cpp (found by inlining trial).

#include "Task.h"
#include "AnimManager.h"
#include "tasks/TaskSimpleClasses.h"

void DefaultAnimCB_4db9e0(CAnimBlendAssociation*, void*); // 0x4db9e0 CDefaultAnimCallback (name from behaviour)

// 0x639da0
CTaskSimpleAnim::~CTaskSimpleAnim() {
    if (m_pAnim) {
        m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
        m_pAnim->flags |= 4;
        if (!(field_c & 4)) {
            CAnimBlendAssociation* a = m_pAnim;
            if (0.0f < a->blendAmount && 0.0f <= a->blendDelta)
                a->blendDelta = -4.0f;
        }
        m_pAnim = 0;
    }
}
