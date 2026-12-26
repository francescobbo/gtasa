// 0x652fb0-0x6530c8: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Ped.h"
#include "Timer.h"
#include "Clothes.h"



// 0x652fe0
int CTaskSimpleTired::GetTaskType() { return 219; }

// 0x652fb0
CTaskSimpleTired::CTaskSimpleTired(int time)
    : m_TiredDurationMs(time), m_TiredAnim(0) {}

// 0x653090
bool CTaskSimpleTired::MakeAbortable(CPed* ped, int priority, CEvent* ev) {
    if (m_TiredAnim && m_TiredAnim == GetAssociation(ped->m_rwObject, 10))
        m_TiredAnim->blendDelta = -4.0f;
    return true;
}

// 0x653000
void CTaskSimpleTired::StartAnim(CPed* ped) {
    ped->SetMoveState(1);
    ped->SetMoveAnim();
    m_Timer.Set(gTimeMs, m_TiredDurationMs);
    if ((void*)ped == FindPlayerPed(-1)) {
        if (CClothes::GetDefaultPlayerMotionGroup() == 0x37) {
            m_TiredAnim = CAnimManager::BlendAnimation(((void*)ped->m_rwObject), 0x4c, 10, 4.0f);
            return;
        }
    }
    m_TiredAnim = CAnimManager::BlendAnimation(((void*)ped->m_rwObject), 0, 10, 4.0f);
}
