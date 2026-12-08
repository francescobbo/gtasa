// Boundary: unproven: one function (CTaskSimpleSitIdle::StartIdleAnim); its class's other functions are in TaskSimpleSitIdle.cpp, outside this range, so it keeps its own file.
// units.txt row 0x653308-0x6533a0: CTaskSimpleSitIdle's anim start (see TaskSimpleSitIdle.cpp).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <stdlib.h>
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Timer.h"
#include "Ped.h"
// the timer started for the task's time; the seat idle anim (0x35/0x136 with the flag, else
// 0/0x96) blended in at 256, its speed 0.9..1.5 at random
// 0x653310
void CTaskSimpleSitIdle::StartIdleAnim(CPed* ped) {
    field_14 = gTimeMs;
    field_18 = m_durationMs;
    field_1c = 1; // a byte store
    CAnimBlendAssociation* anim = m_bSitAfterStep ? CAnimManager::BlendAnimation(ped->m_rwObject, 0x35, 0x136, 256.0f)
                                          : CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x96, 256.0f);
    m_anim = (anim);
    if (anim)
        anim->speed = (float)((float)(rand() / 32767.0) * 0.6000000238418579 + 0.8999999761581421);
}
