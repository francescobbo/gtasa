// Boundary: unproven: named by content (two CTaskSimpleLand queries and an anim callback, 0x6a4720-0x6a47a0).
// units.txt row 0x6a4714-0x6a47e0: an anim callback and two CTaskSimpleLand queries.
#include "Task.h"
#include "tasks/TaskPlaceholders.h"
#include "tasks/TaskSimpleClasses.h"

// anim finish callback (0x6a911f passes it): flags the data record, sets the anim's +0x1c for anims 0x77 / 0xa
// 0x6a4720
void FinishAnimLandCB(CAnimBlendAssociation* anim, void* d) {
    CTaskSimpleLand* data = (CTaskSimpleLand*)d;
    if (data) {
        data->m_nFlags |= 1;
        data->m_pAnim = 0;
    }
    if (anim && (anim->animId == 0x77 || anim->animId == 10))
        anim->blendDelta = -100.0f;
}

// 0x6a4760
bool CTaskSimpleLand::RightFootLanded() {
    const float landingTime = 0.1f;
    if (m_pAnim) {
        // the && result goes through a bool local: `if (..) return true;` reloads m_pAnim into eax, not ecx
        bool landed = m_pAnim->currentTime >= landingTime && m_pAnim->currentTime - m_pAnim->timeStep < landingTime;
        return landed;
    }
    return false;
}

// 0x6a47a0
bool CTaskSimpleLand::LeftFootLanded() {
    const float landingTime = 0.2f;
    if (m_pAnim) {
        // the && result goes through a bool local: `if (..) return true;` reloads m_pAnim into eax, not ecx
        bool landed = m_pAnim->currentTime >= landingTime && m_pAnim->currentTime - m_pAnim->timeStep < landingTime;
        return landed;
    }
    return false;
}
