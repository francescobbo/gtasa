// units.txt row 0x6403cb-0x640540: CTaskSimpleChoking (same fields as TaskSimpleChoking.cpp).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include <stdlib.h>

extern unsigned gTimeMs;                                         // 0xc0fd74
void AssocDeleteCB(void*, void*);                                // 0x4db9e0, an empty function used as a callback
CTaskSimpleChoking* Func_640180(int a0, CTaskSimpleChoking* p1); // 0x640180 the anim's finish callback

// 0x6403d0
void CTaskSimpleChoking::Func_6403d0(CPed* ped, int attacker, unsigned char b) {
    field_18 = b;
    if (attacker != field_8) {
        if (field_8)
            ((CEntity*)field_8)->CleanUpOldReference((CEntity**)&field_8);
        field_8 = attacker;
        if (attacker)
            ((CEntity*)attacker)->RegisterReference((CEntity**)&field_8);
    }
    if (field_19)
        field_19 = 0;
    if (field_c && field_c->animId != 0x15) {
        field_c->Func_4d8e10((intptr_t)AssocDeleteCB, 0);
        field_c = Func_4de870(ped->m_rwObject, 0, 0x15, 4.0f);
        field_c->Func_4d8e10((intptr_t)Func_640180, (intptr_t)this);
        float r = rand() / 32767.0;
        field_c->speed = r * 0.30000001192092896 + 0.800000011920929;
        field_14 = gTimeMs - field_10;
    }
    field_10 = (unsigned)((float)(rand() & 0xffff) * 3.0517578125e-05 * 1000.0) + 1000;
}
