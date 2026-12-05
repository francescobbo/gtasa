// Unit 0x63f1d2–0x63f260: reconstructed game code.
#include <stddef.h> // intptr_t
#include "Entity.h"
#include "Vector.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"

// 0x63f1e0
void CTaskSimpleGunControl::Func_63f1e0(char command, CEntity* target, CVector* pos, CVector* moveTarget) {
    if (command != field_2e) {
        field_2e = command;
        field_34 = 0;
    }
    if (target != 0) {
        if (field_c != 0 && field_c != target)
            field_c->CleanUpOldReference(&field_c);
        field_c = target;
        target->RegisterReference(&field_c);
    }
    if (pos != 0)
        field_10 = *pos;
    if (moveTarget != 0)
        field_1c = *moveTarget;
}
