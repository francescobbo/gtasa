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
    if (m_TargetEntity)
        m_TargetEntity->CleanUpOldReference(&m_TargetEntity);
    m_TargetEntity = entity;
    if (entity) {
        entity->RegisterReference(&m_TargetEntity);
        m_TargetEntityExisted = 1;
    } else {
        m_TargetEntityExisted = 0;
    }
    m_Speed = speed;
    field_2c = boneId;
    m_OffsetPos = offset;
    m_BlendDuration = blendTime;
    int now = gTimeMs;
    m_TargetBlend = 1.0f;
    m_EndTime = now + 999999;
    m_TargetTime = now + blendTime;
    m_IsBlendingOut = 0;
    if (m_IKChain) {
        ((IKChain_c*)m_IKChain)->Func_635b80((int)m_TargetEntity);
        ((IKChain_c*)m_IKChain)->Func_635ba0(field_2c, m_OffsetPos);
        ((IKChain_c*)m_IKChain)->Func_635bc0(1);
    }
}
