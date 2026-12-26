// 0x6a47e0-0x6a4e46: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "AnimManager.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Timer.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include <new>

// Draft bodies (haiku drafting pass). Raw offsets; callee signatures are placeholders.
float gFallScale_948e00 = 6.0f; // 0x948e00
float gFallZPos_948dfc = 9.0f; // 0x948dfc
float gFallZNeg_948df8 = 4.5f; // 0x948df8

// 0x6a4840
int CTaskComplexFallToDeath::GetTaskType() { return 277; }

// 0x6a47e0
CTaskComplexFallToDeath::CTaskComplexFallToDeath(unsigned char param_2, int* param_3, unsigned char param_4, unsigned char param_5) {
    field_c = param_3[0];
    field_10 = param_3[1];
    field_14 = param_3[2];
    m_nAnimId = -1;
    m_nAnimId1 = -1;
    m_nFallToDeathDir = param_2;
    field_21_b0 = 0;
    field_21_b1 = 0;
    field_21_b2 = 0;
    field_21_b3 = param_4 & 1;
    field_21_b4 = param_5 & 1;
}

// 0x6a4860
bool CTaskComplexFallToDeath::MakeAbortable(CPed* param_2_, int param_3, CEvent* unused0) {
    CPed* param_2 = param_2_;
    CAnimBlendAssociation* pvVar1;

    if (param_3 == 2) {
        if (this->m_nAnimId != -1) {
            pvVar1 = GetAssociation(param_2->m_rwObject, this->m_nAnimId);
            if (pvVar1 != (void*)0x0) {
                pvVar1->blendDelta = -1e+03f;
            }
        }
        if (this->m_nAnimId1 != -1) {
            pvVar1 = GetAssociation(param_2->m_rwObject, this->m_nAnimId1);
            if (pvVar1 != (void*)0x0) {
                pvVar1->blendDelta = -1e+03f;
            }
        }
        return 1;
    }
    return 0;
}

// 0x6a48d0
CTask* CTaskComplexFallToDeath::CreateFirstSubTask(CPed* ped) {
    CPed* edi = ped;
    float x = this->field_c * gFallScale_948e00;
    float y = this->field_10 * gFallScale_948e00;
    float z = field_21_b3 ? gFallZPos_948dfc : gFallZNeg_948df8;
    edi->m_nPedFlags &= ~1u;
    CVector f = CVector(x, y, z);
    edi->ApplyMoveForce(f);
    switch (m_nFallToDeathDir) {
        case 0: this->m_nAnimId = 0x18; break;
        case 1: this->m_nAnimId = 0x19; break;
        case 2: this->m_nAnimId = 0x1a; break;
        case 3: this->m_nAnimId = 0x1b; break;
        default: break;
    }
    int idx = this->m_nAnimId;
    if (idx >= 0 && idx < 4) {
        CAnimManager::BlendAnimation(edi->m_rwObject, 0, idx, 1000.0f);
    }
    return new CTaskSimpleInAir(0, 1, 0);
}

// 0x6a4a10
CTask* CTaskComplexFallToDeath::CreateNextSubTask(CPed* ped) {
    int r = this->m_pSubTask->GetTaskType();
    if (r == 0xf1) {
        float v = ped->m_vecMoveSpeed.z;
        if (v < 0.0f) v = -v;
        if ((double)v < 0.1f) {
            CTaskSimpleLand* land = new CTaskSimpleLand(-1);
            this->field_21_b2 = 0;
            return land;
        }
        CTaskSimpleLand* land = new CTaskSimpleLand(0x18);
        this->field_21_b2 = 1;
        return land;
    }
    if (r != 0xf2) return 0;
    if (!this->field_21_b0) {
        float v = ped->m_vecMoveSpeed.z;
        if (v < 0.0f) v = -v;
        if (v >= 0.01f) {
            CEntity* contact = ped->m_pContactEntity;
            if (contact == 0 || (contact->m_typeStatus & 7) == 1) {
                this->field_21_b0 = 1;
                return new CTaskSimpleInAir(0, 1, 0);
            }
        }
    }
    if (!this->field_21_b2) {
        if (this->m_nAnimId != -1) {
            CAnimBlendAssociation* assoc = GetAssociation(ped->m_rwObject, this->m_nAnimId);
            if (assoc) assoc->blendDelta = -1000.0f;
        }
        this->m_nAnimId1 = 0x18;
        CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x18, 8.0f);
    }
    ped->m_intelligence->ClearTasks(false, true);
    return new CTaskSimpleDead(gTimeMs, 0);
}

// 0x6a4c90
CTask* CTaskComplexFallToDeath::ControlSubTask(CPed* ped) {
    CPed* edi = ped;
    if ((edi->m_physicalFlags & 0x100) && !field_21_b1) {
        field_21_b1 = 1;
        edi->m_nSecondPedFlags |= 0x80000;
        return new CTaskComplexDie(0x35, 0, 0x8c, 4.0f, 1.0f, 0, 0, 0, 0);
    }

    if (!field_21_b0 || field_21_b1 || m_pSubTask->GetTaskType() == 218)
        return m_pSubTask;

    float speedZ = edi->m_vecMoveSpeed.z;
    if (speedZ < 0.0f)
        speedZ = -speedZ;
    if (!(speedZ < 0.01f))
        return m_pSubTask;

    field_21_b1 = 1;
    field_21_b2 = 1;
    if (m_nAnimId != -1) {
        CAnimBlendAssociation* assoc = GetAssociation(edi->m_rwObject, m_nAnimId);
        if (assoc)
            assoc->blendDelta = -1000.0f;
    }
    if (m_nAnimId1 != -1) {
        CAnimBlendAssociation* assoc = GetAssociation(edi->m_rwObject, m_nAnimId1);
        if (assoc)
            assoc->blendDelta = -1000.0f;
    }
    return new CTaskSimpleLand(24);
}
