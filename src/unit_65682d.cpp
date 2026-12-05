// Unit 0x65682d–0x656900: reconstructed game code.
#include <stddef.h> // intptr_t
#include "Task.h"
#include "IKChain.h"
#include "tasks/TaskSimpleClasses.h"
#include "Timer.h"

// 0x656830
// a new target for the point-arm task: entity (referenced, +0x40 set when there is one), bone and offset, the
// move speed and the blend time; a running chain takes the target over (0x635b80, 0x635ba0, 0x635bc0). Same
// shape as CTaskSimpleIKLookAt::Func_6564b0 (unit_655e00.cpp).
void CTaskSimpleIKPointArm::Func_656830(const char* name, CEntity* entity, int boneId, CVector offset, float speed, int blendTime) {
    if (field_28)
        field_28->CleanUpOldReference(&field_28);
    field_28 = entity;
    if (entity) {
        entity->RegisterReference(&field_28);
        field_40 = 1;
    } else {
        field_40 = 0;
    }
    field_3c = speed;
    field_2c = boneId;
    field_30 = offset;
    field_c = blendTime;
    int now = gTimeMs;
    field_4c = 1.0f;
    field_48 = now + 999999;
    field_50 = now + blendTime;
    field_54 = 0;
    if (field_10) {
        ((IKChain_c*)field_10)->Func_635b80((int)field_28);
        ((IKChain_c*)field_10)->Func_635ba0(field_2c, field_30);
        ((IKChain_c*)field_10)->Func_635bc0(1);
    }
}
