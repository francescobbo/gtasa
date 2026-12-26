// 0x63f830-0x63fa54: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "AnimManager.h"
#include "Ped.h"
#include "AnimBlendClumpData.h"
#include "tasks/TaskSimpleClasses.h"
#include "rw_api.h"
#include "GameFlags.h"
#include "AnimBlendAggregate.h"
#include "RwHelpers.h"


// 0x63f830
CTaskSimpleBeKickedOnGround::CTaskSimpleBeKickedOnGround() {
    field_8 = 0;
    m_Anim = nullptr;
}

// 0x63f850
int CTaskSimpleBeKickedOnGround::GetTaskType() { return 1007; }

// 0x63f860
CTaskSimpleBeKickedOnGround::~CTaskSimpleBeKickedOnGround() {
    if (m_Anim) {
        m_Anim->blendDelta = -4.0f;
        m_Anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
}

// 0x63f930
void CTaskSimpleBeKickedOnGround::FinishAnimBeKickedOnGroundCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleBeKickedOnGround* self = (CTaskSimpleBeKickedOnGround*)p1;
    self->m_Anim = 0;
    self->field_8 = 1;
}

// 0x63fa30
bool CTaskSimpleBeKickedOnGround::ProcessPed(CPed* p0) {
    if (field_8) {
        return true;
    }
    if (!m_Anim) {
        StartAnim(p0);
    }
    return false;
}

// 0x63f950
void CTaskSimpleBeKickedOnGround::StartAnim(CPed* param_2_) {
    CPed* param_2 = param_2_;
    CTaskSimpleBeKickedOnGround* param_1 = this;
    unsigned short* puVar1;
    unsigned char bVar2;
    CAnimBlendAssociation* puVar3;
    CAnimBlendAssociation* piVar4;
    void* uVar5;
    int iVar6;
    RwMatrix* pMatrix;
    RwV3d local_pt;

    bVar2 = CLocalisation::KickingWhenDown();
    if (bVar2 == 0) {
        this->field_8 = 1;
        return;
    }
    puVar3 = FirstAssocWithFlag(param_2->m_rwObject, 0x800);
    piVar4 = CAnimManager::BlendAnimation(param_2->m_rwObject,0, (int)((-(unsigned int)(puVar3 != 0) & 3) + 36), 8.0f);
    this->m_Anim = piVar4;
    this->m_Anim->SetCurrentTime((float)0.0);
    this->m_Anim->flags = this->m_Anim->flags | 1;
    this->m_Anim->flags = this->m_Anim->flags & 0xfff7;
    bVar2 = CLocalisation::KickingWhenDown();
    if (bVar2 != 0) {
        local_pt.x = 0.0f;
        local_pt.y = 0.0f;
        local_pt.z = 0.0f;
        uVar5 = GetAnimHierarchyFromSkinClump(param_2->m_rwObject);
        iVar6 = RpHAnimIDGetIndex((RpHAnimHierarchy*)uVar5, param_2->m_apBones[2]->nodeId);
        pMatrix = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy*)uVar5);
        RwV3dTransformPoints(&local_pt, &local_pt, 1, pMatrix + iVar6);
    }
    this->m_Anim->SetFinishCallback(CTaskSimpleBeKickedOnGround::FinishAnimBeKickedOnGroundCB, (CTaskSimple*)param_1);
    return;
}


// 0x63f8d0
bool CTaskSimpleBeKickedOnGround::MakeAbortable(CPed* param_2, int param_3, CEvent* unused0) {
    if ((param_3 != 1) && (param_3 != 2)) {
        if (this->m_Anim != 0) {
            this->m_Anim->flags = this->m_Anim->flags | 4;
            m_Anim->blendDelta = -4.0f;
        }
        return 0;
    }
    if (this->m_Anim != nullptr) {
        this->m_Anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        this->m_Anim = 0;
    }
    return 1;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x646120 target: ??_GCTaskSimpleBeKickedOnGround@@UAEPAXI@Z
