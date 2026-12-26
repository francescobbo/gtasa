// Boundary: unproven: objmap low confidence; the IK family (CTaskSimpleIKChain, CTaskSimpleIKLookAt, CTaskSimpleIKPointArm) kept in one file, named by its first class; CTaskSimpleIKPointArm::SetTarget (0x656830) appended here by address.
// 0x655e00-0x65682d: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "tasks/TaskSimpleClasses.h"
#include "Entity.h"
#include "IkMgr.h"
#include "IKChain.h"
#include "Timer.h"


// the first argument is unused
// 0x655e00 target: ??0CTaskSimpleIKChain@@QAE@PBDHUCVector@@HPAVCEntity@@H1MHH@Z
CTaskSimpleIKChain::CTaskSimpleIKChain(const char* name, int a2, CVector a3, int a6, CEntity* a7, int a8, CVector a9,
                                       float a12, int a13, int a14) {
    m_Speed = a12;
    m_Duration = a13;
    m_BlendDuration = a14;
    m_EffectorBone = a2;
    m_EffectorOffset = a3;
    m_PivotBone = a6;
    m_IKChain = 0;
    m_TargetEntity = a7;
    field_2c = a8;
    m_OffsetPos = a9;
    if (a7) {
        a7->RegisterReference(&m_TargetEntity);
        m_TargetEntityExisted = 1;
    } else
        m_TargetEntityExisted = 0;
    m_IsBlendingOut = 0;
}

// This unit inlines the default ctor (??0CTaskSimpleIKChain@@QAE@XZ, its out-of-line copy is 0x650dd0 in another unit): it saw an inline definition.
inline CTaskSimpleIKChain::CTaskSimpleIKChain() {}

// 0x655ec0
CTaskSimpleIKChain::~CTaskSimpleIKChain() {
    if (m_IKChain) {
        gIkMgr.RemoveIKChain(m_IKChain);
    }
    if (m_TargetEntity) {
        m_TargetEntity->CleanUpOldReference(&m_TargetEntity);
        return;
    }
}

// 0x655f30
CTask* CTaskSimpleIKChain::Clone() {
    CTaskSimpleIKChain* n = new CTaskSimpleIKChain("", m_EffectorBone, m_EffectorOffset, m_PivotBone, m_TargetEntity, field_2c, m_OffsetPos,
                                                   m_Speed, m_Duration, m_BlendDuration);
    if (((intptr_t)m_IKChain) != 0) {
        n->m_Blend = m_Blend; // sic: a failed allocation writes through null here too
        n->m_EndTime = m_EndTime;
        n->m_TargetBlend = m_TargetBlend;
        n->m_TargetTime = m_TargetTime;
    }
    return n;
}

// 0x656060
void CTaskSimpleIKChain::StartBlendOut(int time) {
    if (!m_IsBlendingOut) {
        if (m_Duration == -1)
            m_Duration = 0;
        int end = time + gTimeMs;
        m_EndTime = end;
        m_IsBlendingOut = 1;
    }
}

// 0x656090
IKChain_c* CTaskSimpleIKChain::GetIKChain() { return m_IKChain; }

// the chain's blend: started through slot 9 when there is none; blends field_44 towards field_4c
// over the blend time, lets go after the time (-1: never) or when the entity (+0x28) is gone
// 0x6560a0
bool CTaskSimpleIKChain::ProcessPed(CPed* ped) {
    float dt = gTimeStep / 50.0;
    int now = gTimeMs;
    int step = (int)(dt * 1000.0);
    if (!m_IKChain) {
        if (m_TargetEntityExisted && !m_TargetEntity)
            return true;
        if (!CreateIKChain(ped))
            return true;
        unsigned currTime = gTimeMs;
        if (m_Duration == -1)
            m_EndTime = -1;
        else
            m_EndTime = m_Duration + currTime;
        m_TargetBlend = 1.0f;
        m_TargetTime = currTime + m_BlendDuration;
    } else {
        if (m_Duration != -1 && now > m_EndTime) {
            gIkMgr.RemoveIKChain(m_IKChain);
            m_IKChain = nullptr;
            return true;
        }
        if (m_TargetEntityExisted && !m_TargetEntity) {
            m_TargetEntityExisted = 0;
            m_IKChain->UpdateTarget(0);
            if (!m_IsBlendingOut) {
                if (m_Duration == -1)
                    m_Duration = 0;
                m_EndTime = gTimeMs + 250;
                m_IsBlendingOut = 1;
            }
        }
        if (m_Duration != -1 && now >= m_EndTime - m_BlendDuration) {
            m_TargetTime = m_EndTime;
            m_TargetBlend = 0.0f;
        }
        if (now > m_TargetTime)
            m_Blend = m_TargetBlend;
        else {
            float t = (float)step / (m_TargetTime - step - now);
            if (t > 1.0f)
                t = 1.0f;
            m_Blend = (m_TargetBlend - m_Blend) * t + m_Blend;
        }
    }
    m_IKChain->SetBlend(m_Blend);
    return false;
}

// CTaskSimpleIKLookAt ctor (CTaskSimpleIKChain's 0x655e00 inlined; the first argument is unused)
// 0x656210
CTaskSimpleIKLookAt::CTaskSimpleIKLookAt(const char* name, CEntity* ent, int time, int bone, CVector offset, bool b,
                                         float f, int blend, int c) {
    CVector dir(0.0f, 0.05f, 0.0f);
    m_IKChain = nullptr;
    m_Duration = time;
    m_BlendDuration = blend;
    m_EffectorBone = 5;
    m_EffectorOffset = dir;
    m_TargetEntity = ent;
    field_2c = bone;
    m_OffsetPos = offset;
    m_Speed = f;
    m_bUseTorso = b;
    m_Blend = 0.0f;
    m_nPriority = c;
    m_IsBlendingOut = 0;
    if (ent) {
        ent->RegisterReference(&m_TargetEntity);
        m_TargetEntityExisted = 1;
    } else
        m_TargetEntityExisted = 0;
}

// 0x6562e0
int CTaskSimpleIKLookAt::GetTaskType() { return 266; }

// CTaskSimpleIKLookAt's Clone: the LookAt ctor (0x656210, 11 arguments) on the new 0x5c object
// 0x656360
CTask* CTaskSimpleIKLookAt::Clone() {
    CTaskSimpleIKLookAt* n = new CTaskSimpleIKLookAt("", m_TargetEntity, m_Duration, field_2c, m_OffsetPos, *(bool*)&m_bUseTorso, m_Speed,
                                                     m_BlendDuration, m_nPriority);
    if (((intptr_t)m_IKChain) != 0) {
        n->m_Blend = m_Blend;
        n->m_EndTime = m_EndTime;
        n->m_TargetBlend = m_TargetBlend;
        n->m_TargetTime = m_TargetTime;
        n->m_PivotBone = m_PivotBone;
    }
    return n;
}

// slot 9: a look-at chain from 0xca21e0 (type 4), bone 5 limits
// 0x656410
bool CTaskSimpleIKLookAt::CreateIKChain(CPed* ped) {
    m_PivotBone = 4;
    m_IKChain = (IKChain_c*)gIkMgr.AddIKChain("", 0, ped, m_EffectorBone, m_EffectorOffset, 4, m_TargetEntity,
                                  field_2c, m_OffsetPos, m_Speed, m_nPriority);
    if (!m_IKChain)
        return false;
    m_IKChain->ClampLimits(5, false, true, false, 1);
    return true;
}

// 0x656570
CEntity* CTaskSimpleIKChain::GetTargetEntity() { return m_TargetEntity; }

// 0x656580
CVector CTaskSimpleIKChain::GetTargetVector() {
    return m_OffsetPos;
}


// 0x6565a0
CTaskSimpleIKPointArm::CTaskSimpleIKPointArm(const char* name, int chain, CEntity* a4, int a5, CVector pos, float a7,
                                             int a8) {
    CVector dir(0.05f, 0.0f, 0.0f);
    this->field_58 = chain;
    m_IKChain = nullptr;
    m_BlendDuration = a8;
    if (chain == 0)
        m_EffectorBone = 0x18;
    else
        m_EffectorBone = 0x22;
    m_EffectorOffset = dir;
    m_TargetEntity = a4;
    field_2c = a5;
    m_OffsetPos = pos;
    m_Speed = a7;
    m_Blend = 0.0f;
    m_Duration = 999999;
    m_IsBlendingOut = 0;
    if (a4 != 0) {
        a4->RegisterReference(&m_TargetEntity);
        m_TargetEntityExisted = 1;
    } else {
        m_TargetEntityExisted = 0;
    }
}

// 0x656690
int CTaskSimpleIKPointArm::GetTaskType() { return 272; }

// 0x656710
CTask* CTaskSimpleIKPointArm::Clone() {
    CTaskSimpleIKPointArm* n = new CTaskSimpleIKPointArm("", this->field_58, m_TargetEntity, field_2c, m_OffsetPos,
                                                         m_Speed, m_BlendDuration);
    if (((intptr_t)m_IKChain) != 0) {
        n->m_Blend = m_Blend; // sic: a failed allocation writes through null here too
        n->m_EndTime = m_EndTime;
        n->m_TargetBlend = m_TargetBlend;
        n->m_TargetTime = m_TargetTime;
    }
    return (CTask*)n;
}

// 0x6564b0
// a new target for the look-at: entity (referenced, +0x40 set when there is one), its bone and offset,
// how long (time ms) and the blend time; a running chain takes the target over (0x635b80, 0x635ba0, 0x635bc0)
void CTaskSimpleIKLookAt::UpdateLookAtInfo(const char* unused0, CPed* ped, CEntity* entity, int time, int boneId, CVector offset,
                                      bool useTorso, float speed, int blendTime, int priority) {
    if (m_TargetEntity)
        m_TargetEntity->CleanUpOldReference(&m_TargetEntity);
    m_TargetEntity = entity;
    if (entity) {
        entity->RegisterReference(&m_TargetEntity);
        m_TargetEntityExisted = 1;
    } else {
        m_TargetEntityExisted = 0;
    }
    field_2c = boneId;
    m_OffsetPos = offset;
    m_bUseTorso = useTorso;
    m_Duration = time;
    m_Speed = speed;
    m_BlendDuration = blendTime;
    unsigned now = gTimeMs;
    m_TargetBlend = 1.0f;
    m_EndTime = time + now;
    m_TargetTime = now + blendTime;
    m_IsBlendingOut = 0;
    if (m_IKChain) {
        m_IKChain->UpdateEntity(m_TargetEntity);
        m_IKChain->UpdateOffset(field_2c, m_OffsetPos);
        m_IKChain->UpdateTarget(1);
    }
}

// CTaskSimpleIKChain's dtor (0x655ec0) is inlined: the chain vtable store and the field_10/field_28 cleanup
// 0x6562f0
CTaskSimpleIKLookAt::~CTaskSimpleIKLookAt() {}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65c670 target: ??_GCTaskSimpleIKLookAt@@UAEPAXI@Z

// slot 9 of CTaskSimpleIKChain: the base chain (bone 3, no blend limits), the LookAt override sets field_16 first
// 0x655ff0
bool CTaskSimpleIKChain::CreateIKChain(CPed* ped) {
    IKChain_c* chain = (IKChain_c*)gIkMgr.AddIKChain("", 3, ped, m_EffectorBone, m_EffectorOffset, m_PivotBone, m_TargetEntity,
                                     field_2c, m_OffsetPos, m_Speed, 3);
    m_IKChain = chain;
    if (chain)
        return true;
    return false;
}

// same steps as 0x6562f0
// 0x6566a0
CTaskSimpleIKPointArm::~CTaskSimpleIKPointArm() {}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65c6f0 target: ??_GCTaskSimpleIKPointArm@@UAEPAXI@Z

// the point-arm chain: bone 3 with the blend (field_58 selects the second arg), field_16 = 4 before the call
// 0x6567b0
bool CTaskSimpleIKPointArm::CreateIKChain(CPed* ped) {
    m_PivotBone = 4;
    int slotId;
    if (this->field_58 == 0)
        slotId = 1;
    else
        slotId = 2;
    m_IKChain = (IKChain_c*)gIkMgr.AddIKChain("", slotId, ped, m_EffectorBone,
                                     m_EffectorOffset, 4, m_TargetEntity, field_2c, m_OffsetPos, m_Speed, 3);
    bool r = m_IKChain != 0;
    return r;
}

// 0x656830
// a new target for the point-arm task: entity (referenced, +0x40 set when there is one), bone and offset, the
// move speed and the blend time; a running chain takes the target over (0x635b80, 0x635ba0, 0x635bc0). Same
// shape as CTaskSimpleIKLookAt::UpdateLookAtInfo (TaskSimpleIKChain.cpp).
void CTaskSimpleIKPointArm::SetTarget(const char* name, CEntity* entity, int boneId, CVector offset, float speed, int blendTime) {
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
        m_IKChain->UpdateEntity(m_TargetEntity);
        m_IKChain->UpdateOffset(field_2c, m_OffsetPos);
        m_IKChain->UpdateTarget(1);
    }
}
