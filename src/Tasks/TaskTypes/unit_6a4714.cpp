// units.txt row 0x6a4714-0x6a47e0: an anim callback and two CTaskSimpleLand queries.
#include "Task.h"
#include "tasks/TaskPlaceholders.h"
#include "tasks/TaskSimpleClasses.h"
extern float g_8a36b8; // 0x8a36b8

// anim finish callback (0x6a911f passes it): flags the data record, sets the anim's +0x1c for anims 0x77 / 0xa
// 0x6a4720
void Func_6a4720(CAnimBlendAssociation* anim, CTaskSimpleLand* data) {
    if (data) {
        data->m_nFlags |= 1;
        data->m_pAnim = 0;
    }
    if (anim && (anim->animId == 0x77 || anim->animId == 10))
        anim->blendDelta = g_8a36b8;
}

// 0x6a4760
bool CTaskSimpleLand::RightFootLanded() {
    if (m_pAnim && m_pAnim->currentTime >= 0.1f) {
        if (m_pAnim->currentTime - m_pAnim->timeStep < 0.1f)
            return true;
    }
    return false;
}

// 0x6a47a0
bool CTaskSimpleLand::LeftFootLanded() {
    if (m_pAnim && m_pAnim->currentTime >= 0.2f) {
        if (m_pAnim->currentTime - m_pAnim->timeStep < 0.2f)
            return true;
    }
    return false;
}
