// units.txt row 0x6403cb-0x640540: CTaskSimpleChoking (same fields as TaskSimpleChoking.cpp).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include <stdlib.h>
#include "Timer.h"

CTaskSimpleChoking* Func_640180(int a0, CTaskSimpleChoking* p1); // 0x640180 the anim's finish callback

// 0x6403d0
void CTaskSimpleChoking::Func_6403d0(CPed* ped, CPed* attacker, unsigned char b) {
    m_IsTeargas = b;
    if ((intptr_t)attacker != (int)(intptr_t)m_Attacker) {
        if (m_Attacker)
            m_Attacker->CleanUpOldReference((CEntity**)&m_Attacker);
        m_Attacker = (CPed*)(intptr_t)(intptr_t)attacker;
        if (attacker)
            ((CEntity*)attacker)->RegisterReference((CEntity**)&m_Attacker);
    }
    if (field_19)
        field_19 = 0;
    if (field_c && field_c->animId != 0x15) {
        field_c->SetFinishCallback((AnimCallback)DefaultAnimCB_4db9e0, 0);
        field_c = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x15, 4.0f);
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))Func_640180, this);
        float r = rand() / 32767.0;
        field_c->speed = r * 0.30000001192092896 + 0.800000011920929;
        m_TimeStarted = gTimeMs - m_TimeRemaining;
    }
    m_TimeRemaining = (unsigned)((float)(rand() & 0xffff) * 3.0517578125e-05 * 1000.0) + 1000;
}
