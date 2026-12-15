// Boundary: unproven: objmap low at 0x6bed10-0x6c2d40 (floating functions on both sides). Named after the class with
// the most functions in the run (CTaskSimpleHoldEntity, 15). The run also holds CTaskSimpleDuck and its whizzing variant,
// CTaskComplexFacial, GoPickUpEntity, PickUp/PutDownEntity, ShakeFist and AffectSecondaryBehaviour (RTTI names).
// Slot names are placeholders (see the base headers).
#include "Task.h"
#include "ColPoint.h"
#include "RdataConsts.h"
#include "PedIntelligence.h"
#include "AnimBlendAssoc.h"
#include "EventGroup.h"
#include "Pad.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include <stdlib.h>
#include "PlayerPed.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include <math.h>
#include <new>
#include "Vector2D.h"
#include "ControllerCameraDrafts.h"
#include "ColModel.h"
#include "Timer.h"
#include "Object.h"
#include "rw_min.h"
#include "AnimManager.h"
#include "AnimBlendAssocGroup.h"
#include "rw_api.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "Camera.h"

// This unit inlines the ctor (0x494050 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimplePause::CTaskSimplePause(int duration) : m_PauseIntervalMs(duration) {}


// 0x6bed10
CTaskSimpleShakeFist::CTaskSimpleShakeFist() {
    field_8 = 0;
    m_anim = nullptr;
}

// 0x6bed30
int CTaskSimpleShakeFist::GetTaskType() { return 302; }

// 0x6bed40
CTaskSimpleShakeFist::~CTaskSimpleShakeFist() {
    if (m_anim) {
        m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
    }
}

// the anim-finish callback pushed by CTaskSimpleShakeFist::ProcessPed
// 0x6bee00
void Func_6bee00(CAnimBlendAssociation* a0, void* data) {
    CTaskSimpleShakeFist* p1 = (CTaskSimpleShakeFist*)data;
    p1->m_anim = 0;
    p1->field_8 = 1;
}

// 0x6bee20 target: ??0CTaskSimpleFacial@@QAE@HH@Z

// 0x6bee50
int CTaskSimpleFacial::GetTaskType() { return 303; }

// 0x6bee70
int Func_6bee70(int a0) {
    switch (a0) {
        case 0:
            return 154;
        case 1:
            return 155;
        case 2:
        case 4:
            return 156;
        case 3:
        case 5:
            return 157;
        case 7:
            return 160;
        case 8:
            return 161;
        case 6:
        default:
            return -1;
    }
}

// 0x6beee0
CTaskComplexFacial::CTaskComplexFacial() {
    m_RequestA = -1;
    m_RequestB = -1;
    field_c = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 100.0) > 70;
    field_d = 0;
    field_e = 0;
}

// 0x6bef40
int CTaskComplexFacial::GetTaskType() { return 305; }

// 0x6bef60
bool CTaskComplexFacial::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2)
        return m_pSubTask->MakeAbortable(a, 2, c);
    return false;
}

// 0x6bef90
CTask* CTaskComplexFacial::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    if (!ped->IsAlive() && m_pSubTask->MakeAbortable(ped, 2, 0))
        return new CTaskSimplePause(5000);
    if (m_RequestB != -1) {
        int type = m_RequestB;
        m_RequestB = -1;
        return new CTaskSimpleFacial(type, m_DurationB);
    }
    if (m_pSubTask->GetTaskType() == 0x12f)
        return new CTaskSimplePause(5000);
    if (field_c)
        return new CTaskSimpleFacial(8, 5000);
    return new CTaskSimplePause(5000);
}

// 0x6bf140
CTask* CTaskComplexFacial::CreateFirstSubTask(CPed* p) {
    if (p->IsPlayer())
        field_c = 0;
    return new CTaskSimplePause(5000);
}

// 0x6bf1d0
CTask* CTaskComplexFacial::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!ped->IsAlive() && m_pSubTask->MakeAbortable(ped, 2, 0))
        return new CTaskSimplePause(5000);
    if (field_e && m_pSubTask->MakeAbortable(ped, 1, 0)) {
        *(short*)&field_d = 0;
        return new CTaskSimplePause(5000);
    }
    if (!GetAssociation(ped->m_rwObject, 0xc)) {
        if (field_d && m_pSubTask->MakeAbortable(ped, 1, 0)) {
            field_d = 0;
            return new CTaskSimplePause(5000);
        }
        if (m_RequestA != -1) {
            bool replace;
            if (m_pSubTask->GetTaskType() == 0x12f && ((CTaskSimpleFacial*)m_pSubTask)->m_Type == m_RequestA) {
                CTaskSimpleFacial* f = (CTaskSimpleFacial*)m_pSubTask;
                f->m_Timer.Set(gTimeMs, m_DurationA);
                replace = false;
            } else {
                replace = true;
            }
            int type = m_RequestA;
            m_RequestA = -1;
            if (replace)
                return new CTaskSimpleFacial(type, m_DurationA);
        }
    } else {
        CAnimBlendAssociation* a = GetAssociation(ped->m_rwObject, 0xa0);
        m_RequestB = -1;
        field_d = 1;
        if (!a)
            return new CTaskSimpleFacial(7, 0);
    }
    return m_pSubTask;
}

// 0x6bf420
void CTaskComplexFacial::SetRequest(int a0, int a1, int a2, int a3) {
    m_RequestA = a0;
    m_DurationA = a1;
    m_RequestB = a2;
    m_DurationB = a3;
}

// 0x6bf440
void CTaskComplexFacial::StopAll() {
    if (m_pSubTask->GetTaskType() == 0x12f)
        field_e = 1;
}

// 0x6bf460
CTaskSimpleAffectSecondaryBehaviour::CTaskSimpleAffectSecondaryBehaviour(char a0, int a1, CTask* a2) {
    m_bAdd = a0;
    m_secTaskType = a1;
    m_task = a2;
}

// 0x6bf4b0 target: ??1CTaskSimpleAffectSecondaryBehaviour@@UAE@XZ
// 0x6c1530 target: ??_GCTaskSimpleAffectSecondaryBehaviour@@UAEPAXI@Z
// The original inlines this body into the deleting dtor, so the dtor is `inline` here (same TU), not in the header.
inline CTaskSimpleAffectSecondaryBehaviour::~CTaskSimpleAffectSecondaryBehaviour() {
    if (m_task) delete m_task;
}

// 0x6bf490
int CTaskSimpleAffectSecondaryBehaviour::GetTaskType() { return 306; }

// 0x6bf4a0
bool CTaskSimpleAffectSecondaryBehaviour::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x6bf510
bool CTaskSimpleAffectSecondaryBehaviour::ProcessPed(CPed* p) {
    CPed* ped = p;
    CTask* cur = ped->m_intelligence->m_TaskMgr.GetTaskSecondary(m_secTaskType);
    bool r = false;
    if (m_bAdd) {
        if (!cur || cur->MakeAbortable(ped, 1, 0)) {
            CTask* t = m_task->Clone();
            ped->m_intelligence->m_TaskMgr.SetTaskSecondary(t, m_secTaskType);
            r = true;
        }
    } else if (cur) {
        cur->MakeAbortable(ped, 0, 0);
    } else {
        r = true; // sic: true when there was nothing to affect
    }
    return r;
}

// 0x6bf5a0 target: ??0CTaskSimpleHoldEntity@@QAE@PAVCEntity@@PAUCVector@@DDHH_N@Z
CTaskSimpleHoldEntity::CTaskSimpleHoldEntity(CEntity* e, CVector* offset, char bone, char flags, int animId, int animGroup, bool b) {
    m_pEntityToHold = e;
    // the offset is a CVector member with an inline ctor in the original: its stores go through a pointer, which
    // keeps every store in source order (direct float member stores let MSVC hoist the argument loads)
    CVector* v = (CVector*)&field_c;
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    m_nBoneFrameId = bone;
    m_bBoneFlags = flags;
    m_nAnimId = animId;
    m_nAnimGroupId = animGroup;
    m_pAnimBlock = 0;
    m_pAnimBlendHierarchy = 0;
    m_bEntityDropped = 0;
    m_bEntityRequiresProcessing = 1;
    m_bDisallowDroppingOnAnimEnd = b;
    m_pAnimBlendAssociation = 0;
    if (offset)
        *v = *offset;
    if (m_pEntityToHold) {
        m_pEntityToHold->m_flags |= 0x400;
        m_pEntityToHold->RegisterReference((CEntity**)&m_pEntityToHold);
    }
}

// 0x6bf660
int CTaskSimpleHoldEntity::GetTaskType() { return 307; }


// 0x6bf670 target: ??0CTaskSimpleHoldEntity@@QAE@PAVCEntity@@PAUCVector@@DDPBD2H@Z
CTaskSimpleHoldEntity::CTaskSimpleHoldEntity(CEntity* e, CVector* offset, char bone, char flags, const char* anim, const char* block, int animFlags) {
    m_pEntityToHold = e;
    CVector* v = (CVector*)&field_c; // through a pointer: see 0x6bf5a0
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    m_nBoneFrameId = bone;
    m_bBoneFlags = flags;
    m_nAnimId = 0xbf; // anim id is fixed in this ctor
    m_nAnimGroupId = 0;
    m_bEntityDropped = 0;
    m_bEntityRequiresProcessing = 1;
    m_bDisallowDroppingOnAnimEnd = 0;
    m_pAnimBlendAssociation = 0;
    if (offset)
        *v = *offset;
    if (m_pEntityToHold) {
        m_pEntityToHold->m_flags |= 0x400;
        m_pEntityToHold->RegisterReference((CEntity**)&m_pEntityToHold);
    }
    m_animFlags = animFlags;
    m_pAnimBlock = CAnimManager::GetAnimationBlock(block);
    m_pAnimBlendHierarchy = CAnimManager::GetAnimation(anim, m_pAnimBlock);
    CAnimManager::AddAnimBlockRef(m_pAnimBlock - gAnimBlocks);
}

// 0x6bf750 target: ??0CTaskSimpleHoldEntity@@QAE@PAVCEntity@@PAUCVector@@DDPAVCAnimBlock@@PAVCAnimBlendHierarchy@@H@Z
CTaskSimpleHoldEntity::CTaskSimpleHoldEntity(CEntity* e, CVector* offset, char bone, char flags, CAnimBlock* block, CAnimBlendHierarchy* anim, int animFlags) {
    m_pEntityToHold = e;
    CVector* v = (CVector*)&field_c; // through a pointer: see 0x6bf5a0
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    m_nBoneFrameId = bone;
    m_bBoneFlags = flags;
    m_fRotation = 0.0f; // zeroed by this ctor only
    m_nAnimId = 0xbf; // anim id is fixed in this ctor
    m_nAnimGroupId = 0;
    m_bEntityDropped = 0;
    m_bEntityRequiresProcessing = 1;
    m_bDisallowDroppingOnAnimEnd = 0;
    m_pAnimBlendAssociation = 0;
    if (offset)
        *v = *offset;
    if (m_pEntityToHold) {
        m_pEntityToHold->m_flags |= 0x400;
        m_pEntityToHold->RegisterReference((CEntity**)&m_pEntityToHold);
    }
    m_animFlags = animFlags;
    m_pAnimBlock = block;
    m_pAnimBlendHierarchy = anim;
    CAnimManager::AddAnimBlockRef(m_pAnimBlock - gAnimBlocks);
}

// 0x6bf820
CTaskSimpleHoldEntity::~CTaskSimpleHoldEntity() {
    if (!m_bEntityRequiresProcessing && m_pEntityToHold) {
        m_pEntityToHold->m_flags &= ~0x400;
        m_pEntityToHold->CleanUpOldReference((CEntity**)&m_pEntityToHold);
        m_pEntityToHold->m_flags |= 0x800;
        m_pEntityToHold = 0;
    }
    if (m_pAnimBlendAssociation)
        m_pAnimBlendAssociation->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
    if (m_pAnimBlock)
        CAnimManager::RemoveAnimBlockRef(m_pAnimBlock - gAnimBlocks);
}

// 0x6bf8d0
void CTaskSimpleHoldEntity::ReleaseEntity() {
    if (m_pEntityToHold) {
        m_pEntityToHold->CleanUpOldReference((CEntity**)&m_pEntityToHold); // 0x568cf0
        m_pEntityToHold = 0;
        return;
    }
}

// 0x6bf8f0
bool CTaskSimpleHoldEntity::CanThrowEntity() {
    if (m_pEntityToHold && m_bBoneFlags == 16 && m_nBoneFrameId == 6) {
        return true;
    }
    return false;
}

// 0x6bf910
void CTaskSimpleHoldEntity::PlayAnim(int a0, int a1) {
    m_nAnimId = a0;
    m_nAnimGroupId = a1;
}

// the hold-entity anim's finish callback: a released one (+0x36) falls back to anim 0xbf; else
// a pick-up whose anim ended at blend 0 (sic: > 0 test) lets the entity go; done either way
// 0x6bf930
void Func_6bf930(CAnimBlendAssociation* assoc, void* data) {
    CTaskSimpleHoldEntity* t = (CTaskSimpleHoldEntity*)data;
    if (t->m_bDisallowDroppingOnAnimEnd) {
        t->m_nAnimId = 0xbf;
        t->m_nAnimGroupId = 0;
        t->m_pAnimBlendAssociation = 0;
        return;
    }
    if (t->GetTaskType() == 0x134 && assoc->blendAmount > 0.0f) {
        if (t->m_pEntityToHold) {
            t->m_pEntityToHold->CleanUpOldReference((CEntity**)&t->m_pEntityToHold);
            t->m_pEntityToHold = 0;
        }
    }
    t->m_bEntityDropped = 1;
    t->m_pAnimBlendAssociation = 0;
}

// 0x6bf9f0
int CTaskSimplePickUpEntity::GetTaskType() { return 308; }

// 0x6bfaf0
int CTaskSimplePutDownEntity::GetTaskType() { return 309; }

// 0x6bfc30
CTaskComplexGoPickUpEntity::CTaskComplexGoPickUpEntity(CEntity* entity, int a)
    : m_EntityToPickUp(entity), m_AnimGroupId(a) {
    m_HoldPosition.x = -999.0f;
    m_HoldPosition.y = 0.0f;
    m_HoldPosition.z = 0.0f;
    m_PickUpPosition.y = 0.0f;
    m_PickUpPosition.z = 0.0f;
    m_PickUpPosition.x = -999.0f;
    if (m_EntityToPickUp)
        m_EntityToPickUp->RegisterReference((CEntity**)&m_EntityToPickUp);
    m_SubTaskStartTimeMs = 0;
    m_IsAnimBlockReferenced = 0;
}

// 0x6bfcc0
int CTaskComplexGoPickUpEntity::GetTaskType() { return 310; }

// 0x6bfcd0 target: ??1CTaskComplexGoPickUpEntity@@UAE@XZ
CTaskComplexGoPickUpEntity::~CTaskComplexGoPickUpEntity() {
    if (m_EntityToPickUp)
        m_EntityToPickUp->CleanUpOldReference((CEntity**)&m_EntityToPickUp);
    if (m_IsAnimBlockReferenced) {
        CAnimBlock* block = gAnimAssocGroups[m_AnimGroupId].block;
        CAnimManager::RemoveAnimBlockRef(block - gAnimBlocks);
        m_IsAnimBlockReferenced = 0;
    }
}

// Position of a placeable: its matrix at +0x30 when the pointer at +0x14 is set, else the object's own +4 vector.
static inline float* PosOf_6bed10(CEntity* o) {
    CMatrixLink* m = o->m_matrix;
    return m ? &m->pos.x : &o->m_placement.x;
}
int gLayoutDraft_949384 = 5000; // 0x949384
int gLayoutDraft_949388 = 8000; // 0x949388
void RequestModel_408b00(int id, int flags);  // 0x408b00
float GetRadianAngleBetweenPoints_54cae0(float x1, float y1, float x2, float y2); // 0x54cae0

// 0x6bfd60
CTask* CTaskComplexGoPickUpEntity::CreateNextSubTask(CPed* p) {
    CEntity* ped = (CEntity*)p;
    if (m_EntityToPickUp == nullptr)
        return nullptr;
    int type = m_pSubTask->GetTaskType();
    if (type == 0x134) {
        m_SubTaskStartTimeMs = gTimeMs;
        CTaskManager& intel = p->GetIntelligence()->m_TaskMgr;
        if (intel.GetTaskSecondary(4) != nullptr)
            return nullptr;
        intel.SetTaskSecondary(new CTaskSimpleHoldEntity(m_EntityToPickUp, &m_HoldPosition, 6, 1, 0x13e, 0x51, false), 4);
        return nullptr;
    }
    if (type == 0x386) {
        float f = 0.6f;
        if (m_AnimGroupId == 0x51) {
            float* tp = PosOf_6bed10(m_EntityToPickUp);
            float sum = m_EntityToPickUp->GetColModel()->m_vecMin.z + tp[2];
            float pz = PosOf_6bed10(ped)[2];
            if (sum > pz) {
                m_AnimGroupId = 0x53;
                f = 0.2f;
            } else if (sum + 0.550000011920929 > pz) {
                m_AnimGroupId = 0x52;
                f = 0.26666668f;
            }
        }
        // draft: the original builds the hold-entity base, retags it to CTaskSimplePickUpEntity (0x8bbe68)
        // and copies field_1c into +0x40 even when the allocation failed (no null check).
        CTaskSimplePickUpEntity* pk = new CTaskSimplePickUpEntity(m_EntityToPickUp, &m_HoldPosition, 6, 1, 0x13d, m_AnimGroupId, f);
        if (pk)
            pk->bone_offset = m_PickUpPosition; // field_40/44/48 are the offset
        return pk;
    }
    if (type == 0x387) {
        float* tp = PosOf_6bed10(m_EntityToPickUp);
        float* pp = PosOf_6bed10(ped);
        float dx = tp[0] - pp[0];
        float dy = tp[1] - pp[1];
        float heading = atan2(-dx, dy); // draft: asm pushes 1.0 and gLayoutDraft_8a1fe0
        return new CTaskSimpleAchieveHeading(heading, 1.0f, 0.001f);
    }
    return nullptr;
}

// 0x6bfff0
CTask* CTaskComplexGoPickUpEntity::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (m_AnimGroupId != 0 && m_IsAnimBlockReferenced == 0) {
        CAnimBlock* block = gAnimAssocGroups[m_AnimGroupId].block;
        if (block == 0)
            block = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_AnimGroupId));
        int idx = block - gAnimBlocks;
        if (block->isLoaded == 0) {
            RequestModel_408b00(idx + 0x63e7, 8);
        } else {
            CAnimManager::AddAnimBlockRef(idx);
            m_IsAnimBlockReferenced = 1;
        }
    }
    if (m_pSubTask != nullptr) {
        int type = m_pSubTask->GetTaskType();
        if (type == 0x134) {
            CTaskSimpleHoldEntity* sub = (CTaskSimpleHoldEntity*)m_pSubTask;
            if (sub->m_pAnimBlendAssociation == 0 && sub->m_bEntityDropped == 0 &&
                (unsigned)(m_SubTaskStartTimeMs + gLayoutDraft_949388) < gTimeMs) {
                m_pSubTask->MakeAbortable(p, 1, nullptr);
                return nullptr;
            }
        } else if (type == 0x387) {
            if ((unsigned)(m_SubTaskStartTimeMs + gLayoutDraft_949384) < gTimeMs) {
                m_pSubTask->MakeAbortable(p, 1, nullptr);
                return nullptr;
            }
            CPad* pad;
            if (ped->m_playerData != 0 && (pad = ped->GetPad()) != 0) {
                short padX = pad->GetPedWalkLeftRight();
                short padY = pad->GetPedWalkUpDown();
                float padXY[2] = {(float)padX, (float)padY};
                float fVar11 = ((CVector2D*)padXY)->Magnitude();
                float fVar3 = 0.0078125;
                float* pedPos = PosOf_6bed10(ped);
                CTaskComplexGoToPointAndStandStill* goTo = (CTaskComplexGoToPointAndStandStill*)m_pSubTask;
                float fVar1 = (float)atan2((double)-(goTo->m_vecTargetPoint.x - pedPos[0]), (double)(goTo->m_vecTargetPoint.y - pedPos[1])); // the heading to the go-to target
                float angle = GetRadianAngleBetweenPoints_54cae0(0, 0, -(float)padX, (float)padY) - gCamera.Orientation;
                if (angle <= fVar1 + 3.1415927410125732) {
                    if (angle < fVar1 - 3.1415927410125732)
                        angle += 6.2831854820251465;
                } else {
                    angle -= 6.2831854820251465;
                }
                if (pad->JumpJustDown() != 0 || pad->SprintJustDown() != 0 ||
                    (0.75f < fVar11 * fVar3 && 0.7853981852531433 < angle - fVar1)) {
                    m_pSubTask->MakeAbortable(p, 1, nullptr);
                    return nullptr;
                }
            }
        }
    }
    return m_pSubTask;
}

// 0x6c02f0
int CTaskSimpleDuck::GetTaskType() { return 415; }

// 0x6c0300 target: ??1CTaskSimpleDuck@@UAE@XZ
CTaskSimpleDuck::~CTaskSimpleDuck() {
    if (m_DuckAnim) {
        m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
        CAnimBlendAssociation* p = m_DuckAnim;
        if (p->blendAmount > 0.0f && p->blendDelta >= 0.0f && ((p->flags >> 4) & 1))
            p->blendDelta = -8.0f;
    }
    if (m_MoveAnim) {
        m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
        CAnimBlendAssociation* p = m_MoveAnim;
        if (p->blendAmount > 0.0f && p->blendDelta >= 0.0f && ((p->flags >> 4) & 1))
            p->blendDelta = -8.0f;
    }
}

// 0x6c03e0
bool CTaskSimpleDuck::MakeAbortable(CPed* a, int b, CEvent* c) {
    CPed* ped = a;
    if (b == 2) {
        if (m_DuckAnim) {
            CAnimBlendAssociation* p = m_DuckAnim;
            if ((p->flags >> 4) & 1)
                p->blendDelta = -1000.0f;
            else
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 1000.0f);
            m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
            m_DuckAnim = 0;
        }
        if (m_MoveAnim) {
            m_MoveAnim->blendDelta = -1000.0f;
            m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
            m_MoveAnim = 0;
        }
        ped->m_nPedFlags &= 0xfbffffffu;
        m_duckFlags[2] = 1;
        return true;
    }
    if (b == 1 && m_ShotWhizzingCounter > -1 && c != nullptr && c->GetEventType() == 0x31 &&
        ((CEventEditableResponse*)c)->field_e == 0x137 && c->GetSourceEntity() != 0) {
        ped->m_nPedFlags &= 0xfbffffffu;
        m_duckFlags[2] = 1;
        return true;
    }
    short taskType14 = m_MoveAnim ? m_MoveAnim->animId : 0;
    if (((intptr_t)m_MoveAnim) == 0 || (taskType14 != 0x39 && taskType14 != 0x3b)) {
        float speed = (b == 1) ? -8.0f : -4.0f;
        if (m_DuckAnim) {
            CAnimBlendAssociation* p = m_DuckAnim;
            if (p->blendAmount > 0.0f && p->blendDelta >= 0.0f) { // >= as the original (0x6c0515): a fully blended in anim has delta 0
                if ((p->flags >> 4) & 1)
                    p->blendDelta = speed;
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, -speed);
                ped->m_nSwimmingMoveState = 1;
            }
            if (b == 1) {
                m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
                m_DuckAnim = 0;
            }
        }
        if (m_MoveAnim) {
            CAnimBlendAssociation* p = m_MoveAnim;
            if (p->blendAmount > 0.0f && p->blendDelta >= 0.0f &&
                (b == 1 || taskType14 == 0x38 || taskType14 == 0x3a)) {
                p->blendDelta = speed;
                p->flags &= 0xfffe;
            }
            if (b == 1) {
                m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
                m_MoveAnim = 0;
            }
        }
        if (ped->GetIntelligence()->GetTaskUseGun() != 0)
            ((CTaskSimpleUseGun*)ped->GetIntelligence()->GetTaskUseGun())->ClearAnim(ped);
        if (b == 1) {
            m_duckFlags[0] = 1;
            ped->m_nPedFlags &= 0xfbffffffu;
            m_duckFlags[2] = 1;
            return true;
        }
        m_duckFlags[1] = 1;
    }
    return false;
}

extern float gTimeStep; // 0xc0fd50 frame time step (declared again below)

// 0x6c06f0
bool CTaskSimpleDuck::ControlDuckMove(float a, float b) {
    m_duckFlags[3] = 1;
    if (field_1c != 1.0f && field_1c != -1.0f) {
        float limit = gTimeStep * 0.07000000029802322;
        float d = b - field_20;
        if (d <= limit) {
            if (-limit <= d)
                field_20 = b;
            else
                field_20 -= limit;
        } else {
            field_20 += limit;
        }
        if (fabs(b) < 0.1f) {
            if (fabs(a) > 0.8999999761581421) {
                field_20 = 0.0f;
                field_1c = (0.0f < a) ? 1.0f : -1.0f;
            }
        }
    }
    return true;
}

// 0x6c07e0
void CTaskSimpleDuck::ForceStopMove() {
    m_duckFlags[3] = 1;
    field_20 = 0.0f;
}

// 0x6c0860
void CTaskSimpleDuck::RestartTimer(short a0) {
    if (m_DuckControlType != 4) {
        m_StartTime = gTimeMs;
        m_LengthOfDuck = a0;
        return;
    }
}

// 0x6c0940
bool Func_6c0940(CPed* ped) {
    if (ped->IsPlayer() && ped->m_nMoveState >= 6)
        return false;
    int type = ped->m_weapons[ped->m_currentWeaponSlot].type;
    CWeaponInfo* info = GetWeaponInfo(type, ped->GetCurrentWeaponSkill());
    if (info->fireType == 0 || info->fireType == 5)
        return true;
    if (ped->m_weapons[ped->m_currentWeaponSlot].type == 0x29)
        return true;
    if (((info->flags >> 13) & 1) == 0)
        return false;
    return true;
}

// 0x6c0a30
int CTaskSimpleDuckWhileShotsWhizzing::GetTaskType() { return 311; }

// 0x6c0a50
bool CTaskSimpleDuckWhileShotsWhizzing::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2)
        return CTaskSimpleDuck::MakeAbortable(a, 2, c);
    // sic: the original calls CEvent slot 1 (GetEventType), not GetTaskType (slot 4)
    if (c && c->GetEventType() == 0x31) {
        if (m_DuckAnim != 0) {
            m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
            m_DuckAnim = 0;
            if (((intptr_t)m_MoveAnim) != 0) {
                m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
                m_MoveAnim = 0;
            }
            a->m_nPedFlags &= 0xfbffffff;
            return true;
        }
        return false;
    }
    return CTaskSimpleDuck::MakeAbortable(a, b, c);
}

// 0x6c0af0
CTask* CTaskSimpleShakeFist::Clone() { return new CTaskSimpleShakeFist(); }

// 0x6c0bf0
CTask* CTaskComplexFacial::Clone() { return new CTaskComplexFacial(); }

// 0x6c0b60
CTask* CTaskSimpleFacial::Clone() { return new CTaskSimpleFacial(m_Type, m_Duration); }

// 0x6c0c50
CTask* CTaskSimpleAffectSecondaryBehaviour::Clone() {
    CTask* sub = m_task ? m_task->Clone() : 0;
    return new CTaskSimpleAffectSecondaryBehaviour(m_bAdd, m_secTaskType, sub);
}

// 0x6c0cf0
CTask* CTaskSimpleHoldEntity::Clone() {
    if (m_pAnimBlendHierarchy != 0)
        return new CTaskSimpleHoldEntity(m_pEntityToHold, (CVector*)&field_c, m_nBoneFrameId, m_bBoneFlags, m_pAnimBlock, m_pAnimBlendHierarchy, m_animFlags);
    return new CTaskSimpleHoldEntity(m_pEntityToHold, (CVector*)&field_c, m_nBoneFrameId, m_bBoneFlags, m_nAnimId, m_nAnimGroupId, false);
}

// 0x6c0dc0
CTask* CTaskSimplePickUpEntity::Clone() {
    if (m_pAnimBlendHierarchy != 0)
        return new CTaskSimplePickUpEntity(m_pEntityToHold, (CVector*)&field_c, m_nBoneFrameId, m_bBoneFlags, m_pAnimBlock, m_pAnimBlendHierarchy, m_animFlags, m_fMovePedUntilAnimProgress);
    return new CTaskSimplePickUpEntity(m_pEntityToHold, (CVector*)&field_c, m_nBoneFrameId, m_bBoneFlags, m_nAnimId, m_nAnimGroupId, m_fMovePedUntilAnimProgress);
}
typedef char CTaskSimplePickUpEntity_clone_size_check[sizeof(CTaskSimplePickUpEntity) == 0x4c || sizeof(void*) != 4 ? 1 : -1];

// 0x6c0eb0
CTask* CTaskSimplePutDownEntity::Clone() {
    if (m_pAnimBlendHierarchy != 0)
        return new CTaskSimplePutDownEntity(m_pEntityToHold, (CVector*)&field_c, m_nBoneFrameId, m_bBoneFlags, m_pAnimBlock, m_pAnimBlendHierarchy, m_animFlags, m_fPutDownHeightZ);
    return new CTaskSimplePutDownEntity(m_pEntityToHold, (CVector*)&field_c, m_nBoneFrameId, m_bBoneFlags, m_nAnimId, m_nAnimGroupId, m_fPutDownHeightZ);
}
typedef char CTaskSimplePutDownEntity_clone_size_check[sizeof(CTaskSimplePutDownEntity) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

// 0x6c0fc0
CTask* CTaskComplexGoPickUpEntity::Clone() { return new CTaskComplexGoPickUpEntity(m_EntityToPickUp, m_AnimGroupId); }

// 0x6c1060
CTask* CTaskSimpleDuck::Clone() {
    unsigned short c = m_LengthOfDuck;
    short e = m_ShotWhizzingCounter;
    char a = m_DuckControlType;
    return new CTaskSimpleDuck(a, c, e);
}

// 0x6c1120
CTask* CTaskSimpleDuckWhileShotsWhizzing::Clone() {
    unsigned short c = m_LengthOfDuck;
    return new CTaskSimpleDuckWhileShotsWhizzing(c);
}

// 0x6c11d0 target: ??_GCTaskSimpleShakeFist@@UAEPAXI@Z

// 0x6c12c0
bool CTaskSimpleFacial::MakeAbortable(CPed* p, int, CEvent*) {
    int anim;
    switch (m_Type) {
        case 0: anim = 0x9a; break;
        case 1: anim = 0x9b; break;
        case 2:
        case 4: anim = 0x9c; break;
        case 3:
        case 5: anim = 0x9d; break;
        case 7: anim = 0xa0; break;
        case 8: anim = 0xa1; break;
        default: anim = -1; break;
    }
    CAnimBlendAssociation* a = GetAssociation(p->m_rwObject, anim);
    if (a)
        a->blendDelta = -4.0f;
    return true;
}

// 0x6c1350
bool CTaskSimpleFacial::ProcessPed(CPed* p) {
    CPed* ped = p;
    int anim;
    switch (m_Type) {
        case 0: anim = 0x9a; break;
        case 1: anim = 0x9b; break;
        case 2:
        case 4: anim = 0x9c; break;
        case 3:
        case 5: anim = 0x9d; break;
        case 7: anim = 0xa0; break;
        case 8: anim = 0xa1; break;
        default: anim = -1; break;
    }
    CAnimBlendAssociation* a = GetAssociation(ped->m_rwObject, anim);
    if (GetAssociation(ped->m_rwObject, 0xa0)) {
        if (anim == 0xa0) {
            float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
            if ((int)(r * 100.0) < 40) {
                float r2 = (float)(rand() / 32767.0);
                a->speed = (float)(r2 * 2.5 + 0.5);
            }
            return false;
        }
        if (a) {
            a->flags |= 4;
            a->blendDelta = -4.0f;
        }
        return true;
    }
    if (!m_Timer.set) {
        if (a)
            return true;
        CAnimManager::BlendAnimation(ped->m_rwObject, 0, anim, 4.0f);
        m_Timer.length = m_Duration;
        m_Timer.start = gTimeMs;
        m_Timer.set = 1;
        return false;
    }
    if (!a)
        return true;
    if (!m_Timer.set)
        return false;
    if (m_Timer.reset) {
        m_Timer.start = gTimeMs;
        m_Timer.reset = 0;
    }
    if ((unsigned)(m_Timer.length + m_Timer.start) <= gTimeMs) {
        a->blendDelta = -4.0f;
        return true;
    }
    return false;
}

// 0x6c21c0
bool CTaskSimpleShakeFist::ProcessPed(CPed* p) {
    if (field_8)
        return true;
    if (!m_anim) {
        CAnimBlendAssociation* a = CAnimManager::BlendAnimation(p->m_rwObject, 0, 0x90, 4.0f);
        m_anim = a;
        a->flags |= 8;
        m_anim->flags |= 4;
        m_anim->SetDeleteCallback(Func_6bee00, this);
    }
    return false;
}

// ---- 0x6c2a30 CTaskSimpleDuck::ProcessPed (process)
void Func_6c0880(CAnimBlendAssociation* param_1, void* data); // 0x6c0880 anim finish callback (data: the CTaskSimpleDuck)
// 0x6c2a30
bool CTaskSimpleDuck::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (m_duckFlags[0] || ped->m_fHealth < 1.0f) {
        if (!m_duckFlags[1])
            MakeAbortable(ped, 1, 0);
        if (!m_duckFlags[2])
            ped->m_nPedFlags &= ~0x4000000;
        return true;
    }
    if (m_duckFlags[2]) {
        CTask* b;
        CTask* a = ped->m_intelligence->m_TaskMgr.GetSimplestActiveTask();
        if (a && a->GetTaskType() != 0x19f)
            a = 0;
        b = ped->m_intelligence->m_TaskMgr.GetTaskSecondary(1);
        if (b && b->GetTaskType() != 0x19f)
            b = 0;
        if (b == this && a) {
            ((CTaskSimpleDuck*)a)->AbortBecauseOfOtherDuck(ped);
        } else if (a == this && b) {
            MakeAbortable(ped, 1, 0);
            return false;
        }
        if (ped->GetIntelligence()->GetTaskUseGun())
            ((CTaskSimpleUseGun*)ped->GetIntelligence()->GetTaskUseGun())->ClearAnim(ped);
        ped->m_nPedFlags |= 0x4000000;
        m_duckFlags[2] = 0;
    } else if (!(ped->m_nPedFlags & 0x4000000)) {
        m_duckFlags[0] = 1;
    }
    if (m_duckFlags[1])
        return false;
    if (m_duckFlags[3]) {
        field_25 = 4;
        if (m_LengthOfDuck && gTimeMs > m_LengthOfDuck + m_StartTime)
            MakeAbortable(ped, 0, 0);
        if (m_ShotWhizzingCounter > 0)
            m_ShotWhizzingCounter = m_LengthOfDuck - GetTimeElapsedInMilliseconds();
        if (!m_DuckAnim) {
            CAnimBlendAssociation* e = GetAssociation(ped->m_rwObject, 0xa);
            if (e)
                e->blendDelta = -2.0f;
            int id = 0x37;
            int id2 = id + 0x56;
            if (!m_DuckControlType) {
                id = id2;
                id2 = id - 0x56;
            }
            CAnimBlendAssociation* n = CAnimManager::BlendAnimation(ped->m_rwObject, 0, id, 4.0f);
            m_DuckAnim = n;
            n->SetDeleteCallback(Func_6c0880, this);
            CAnimBlendAssociation* o = GetAssociation(ped->m_rwObject, id2);
            if (o && o->blendAmount > 0.0f && o->blendDelta >= 0.0f) {
                if (o->flags & 0x10)
                    o->blendDelta = -4.0f;
                else
                    CAnimManager::BlendAnimation(ped->m_rwObject, 0, 3, 4.0f);
            }
        } else if (m_DuckAnim->blendAmount > 0.9900000095367432) {
            if (m_DuckControlType == 2 || m_DuckControlType == 4)
                Func_6c1fe0(ped);
        }
        if (m_DuckControlType == 2)
            m_duckFlags[3] = 0;
    } else if (field_25-- == 0) {
        if (MakeAbortable(ped, 1, 0)) {
            ped->m_nPedFlags &= ~0x4000000;
            return true;
        }
    }
    return false;
}

// ---- 0x6c2290 CTaskSimpleHoldEntity::ProcessPed (process)
extern float gTimeStep;                                    // 0xc0fd50 the time step
// ---- 0x6c15d0
// starts the anim: the hierarchy (+0x30, flags +0x28 |= 0x414) or the group's anim, its block
// referenced (requested when not loaded yet); finish callback 0x6bf930 (pick ups on finish)
// 0x6c15d0
void CTaskSimpleHoldEntity::StartAnim(CPed* ped) {
    if (!m_pAnimBlendHierarchy) {
        int g = m_nAnimGroupId;
        if (g && !m_pAnimBlock) {
            CAnimBlock* block = gAnimAssocGroups[g].block;
            if (!block)
                block = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(g));
            int i = block - gAnimBlocks;
            if (!block->isLoaded) {
                RequestModel_408b00(i + 0x63e7, 8);
                return;
            }
            CAnimManager::AddAnimBlockRef(i);
            m_pAnimBlock = block;
        }
        m_pAnimBlendAssociation = CAnimManager::BlendAnimation(ped->m_rwObject, m_nAnimGroupId, m_nAnimId, 4.0f);
        m_pAnimBlendAssociation->flags |= 4;
        if (GetTaskType() == 0x133)
            m_pAnimBlendAssociation->flags |= 0x400;
    } else {
        m_animFlags |= 0x414;
        m_pAnimBlendAssociation = CAnimManager::BlendAnimation(ped->m_rwObject, m_pAnimBlendHierarchy, m_animFlags, 4.0f);
    }
    if (GetTaskType() == 0x134)
        m_pAnimBlendAssociation->SetFinishCallback((AnimCallback)Func_6bf930, this);
    else
        m_pAnimBlendAssociation->SetDeleteCallback((AnimCallback)Func_6bf930, this);
}

// ---- 0x6c16e0
// lets the entity go (collision back on, ignoring the ped): objects are thrown (a = true: the
// ped's speed plus a little up / sideways / forward; placed at the ped's feet when that collides,
// or for fixed objects) or just put down; a player's drop of a +0x140 0x2000 object makes a quiet
// sound (60)
// 0x6c16e0
void CTaskSimpleHoldEntity::DropEntity(CPed* ped, bool a) {
    if (!m_pEntityToHold)
        return;
    m_pEntityToHold->m_flags |= 1;
    CEntity* e = m_pEntityToHold;
    bool place = false;
    if ((e->m_typeStatus & 7) == 4) {
        CObject* o = (CObject*)e;
        o->m_ignoredCollisionEntity = ped;
        unsigned f40 = o->m_physicalFlags;
        CVector* vel = &o->m_vecMoveSpeed;
        if ((f40 & 4) && a) {
            unsigned char st = o->m_objectType;
            if (!(o->m_objectFlags & 0x2000) && st != 2 && st != 6) {
                if (st != 3)
                    gNumTempObjects++;
                e->m_flags &= ~0x81u;
                o->m_objectType = 3;
                o->m_removalTime = 0;
            } else
                place = true;
        } else {
            o->m_physicalFlags = f40 & ~0x2000000u;
            if (a) {
                unsigned f1c = e->m_flags;
                if ((f1c & 4) || (f1c & 0x40000)) {
                    e->SetIsStatic(0);
                    ((CPhysical*)e)->AddToMovingList();
                }
                *vel = ped->m_vecMoveSpeed;
                CMatrixLink* m = ped->m_matrix;
                float r = (float)(rand() / 32767.0);
                r = (float)(r * 0.03f + 0.03f);
                *vel += m->up * r;
                m = ped->m_matrix;
                r = (float)(rand() / 32767.0);
                r = (float)(r * 0.06f - 0.03f);
                *vel += m->right * r;
                m = ped->m_matrix;
                *vel += m->at * 0.01f;
                if (e->TestCollision(0))
                    place = true;
            } else {
                vel->x = 0.0f;
                vel->y = 0.0f;
                vel->z = 0.0f;
            }
        }
        if ((o->m_objectFlags & 0x2000) && ped->m_playerData && a) {
            CVector zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            CEventSoundQuiet ev(ped, 60.0f, -1, &zero);
            GetEventGlobalGroup()->Add(&ev, 0);
        }
        if (place) {
            CVector* vel2 = &o->m_vecMoveSpeed;
            vel2->x = 0.0f;
            vel2->y = 0.0f;
            vel2->z = 0.0f;
            e->SetIsStatic(1);
            ((CPhysical*)e)->RemoveFromMovingList();
            CVector pos = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
            CColModel* col = e->GetColModel();
            pos.z = (float)(pos.z - 1.0) - col->m_vecMin.z;
            e->SetPosnV(&pos);
            CEntity* h = e;
            if (h->m_rwObject) {
                RwMatrix* frame = &h->m_rwObject->parent->modelling;
                if (h->m_matrix)
                    h->m_matrix->UpdateRwMatrix(frame);
                else
                    h->m_placement.UpdateRwMatrix(frame);
            }
            h->UpdateRwFrame();
        }
    }
    m_pEntityToHold->CleanUpOldReference((CEntity**)&m_pEntityToHold);
    m_pEntityToHold = 0;
}

// priority 1 / 2: the anim faded out and released, the entity dropped (0x6c16e0); else only the fade
// Draft callees for 0x6c1a40 / 0x6c1c20 / 0x6c1fe0 (thiscall ones take the object as a first argument).

// 0x6c1a40
void CTaskSimpleHoldEntity::Func_6c1a40(CPed* ped) {
    CMatrix* m = ped->m_matrix;
    float k = (float)0.6499999761581421;
    CVector* p = m ? &m->pos : (CVector*)&ped->m_placement;
    CVector pos;
    CColPoint colPoint;
    CEntity* hit = 0;
    pos.x = p->x + m->up.x * k;
    pos.y = p->y + m->up.y * k;
    pos.z = p->z + k * m->up.z + (float)0.20000000298023224;
    float zStop = pos.z - (float)1.5;
    bool hitGround = ProcessVerticalLine(&pos, zStop, &colPoint, &hit, true, false, false, true, false, false, 0);
    int state = 0x51;
    if (hitGround) {
        CVector* p2 = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float hz = colPoint.point.z;
        if (p2->z - (float)0.20000000298023224 <= hz) {
            state = 0x53;
        } else if (p2->z - (float)0.699999988079071 <= hz) {
            state = 0x52;
        }
    }
    this->m_nAnimGroupId = state;
    int r = GetTaskType();
    if (r == 0x135) {
        if (state == 0x53) {
            ((CTaskSimplePutDownEntity*)this)->m_fPutDownHeightZ = 0.43333334f;
            return;
        }
        if (state == 0x52) {
            ((CTaskSimplePutDownEntity*)this)->m_fPutDownHeightZ = 0.36666667f;
            return;
        }
        ((CTaskSimplePutDownEntity*)this)->m_fPutDownHeightZ = 0.6f;
    }
}

// 0x6c1bf0 target: ??_GCTaskComplexGoPickUpEntity@@UAEPAXI@Z

// 0x6c2220
bool CTaskSimpleHoldEntity::MakeAbortable(CPed* ped, int prio, CEvent* ev) {
    if (prio == 1 || prio == 2) {
        if (m_pAnimBlendAssociation) {
            m_pAnimBlendAssociation->blendDelta = -4.0f;
            m_pAnimBlendAssociation->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
            m_pAnimBlendAssociation = 0;
        }
        DropEntity(ped, true);
        m_bEntityDropped = 1;
        return true;
    }
    if (m_pAnimBlendAssociation)
        m_pAnimBlendAssociation->blendDelta = -4.0f;
    return false;
}

// first call: a put-down (0x135) without an entity takes the one of a held entity (0x133) in the
// attack slot; the entity gets its collision off, objects leave the world lists; done when there
// is none. Then the anim (unless anim 0xbf without a block), and per type: hold: a player's
// drop button with anim 0x51..0x53 queues a put-down; pick up: until the anim reaches +0x3c the
// ped is pulled towards the +0x40 offset and turned to the entity; put down: ends the hold task
// 0x6c2290
bool CTaskSimpleHoldEntity::ProcessPed(CPed* p) {
    CPed* ped = p;
    CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
    if (m_bEntityRequiresProcessing) {
        m_bEntityRequiresProcessing = 0;
        if (GetTaskType() == 0x135 && !m_pEntityToHold && !m_pAnimBlendHierarchy && !m_nAnimGroupId) {
            CTaskSimpleHoldEntity* h;
            if (tm->GetTaskSecondary(4) && tm->GetTaskSecondary(4)->GetTaskType() == 0x133 && (h = (CTaskSimpleHoldEntity*)tm->GetTaskSecondary(4)) != 0 && h->m_pEntityToHold && h->m_nAnimGroupId) {
                m_pEntityToHold = h->m_pEntityToHold;
                m_pEntityToHold->RegisterReference((CEntity**)&m_pEntityToHold);
                field_c = h->field_c;
                field_10 = h->field_10;
                field_14 = h->field_14;
                m_nAnimId = 0x13f;
                m_nAnimGroupId = h->m_nAnimGroupId;
                Func_6c1a40(ped);
                h->ReleaseEntity();
            } else
                m_bEntityDropped = 1;
        }
        if (!m_pEntityToHold || m_bEntityDropped)
            m_bEntityDropped = 1;
        else {
            m_pEntityToHold->m_flags &= ~1u;
            CEntity* e = m_pEntityToHold;
            unsigned char type = e->m_typeStatus & 7;
            if (type == 4) {
                unsigned f = e->m_flags;
                if ((type & f) || (f & 0x40000)) {
                    e->SetIsStatic(0);
                    ((CPhysical*)m_pEntityToHold)->AddToMovingList();
                }
                ((CPhysical*)m_pEntityToHold)->m_physicalFlags |= 0x2000000;
                ((CPhysical*)m_pEntityToHold)->m_restFrames = 0;
            }
            float h = m_pEntityToHold->GetHeading();
            m_fRotation = h - ped->m_fCurrentRotation;
        }
    }
    if (m_bEntityDropped)
        return true;
    if (m_nAnimId != 0xbf || m_pAnimBlendHierarchy) {
        if (!m_pAnimBlendAssociation)
            StartAnim(ped);
        else if (m_pAnimBlendAssociation->blendDelta < 0.0f && !m_bDisallowDroppingOnAnimEnd)
            DropEntity(ped, true);
    }
    if (!m_pEntityToHold)
        return false;
    switch (GetTaskType()) {
        case 0x133: {
            int a = m_nAnimGroupId;
            if ((a == 0x51 || a == 0x52 || a == 0x53) && ped->IsPlayer() && ((CPlayerPed*)ped)->GetPad()->ExitVehicleJustDown()) {
                CTask* t = new CTaskSimplePutDownEntity();
                CEventScriptCommand ev(3, t, false);
                ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
            }
            return false;
        }
        case 0x134: {
            CTaskSimplePickUpEntity* pk = (CTaskSimplePickUpEntity*)this; // case 0x134 = GetTaskType of CTaskSimplePickUpEntity
            if (m_pAnimBlendAssociation && !(pk->m_fMovePedUntilAnimProgress > m_pAnimBlendAssociation->currentTime))
                return false;
            CVector* off = &pk->bone_offset;
            if (0.0f == off->x && 0.0f == off->y)
                return false;
            CVector w;
            MultiplyMatrixWithVector(&w, m_pEntityToHold->GetMatrix(), off);
            CMatrixLink* m = ped->m_matrix;
            CVector* pp = m ? &m->pos : (CVector*)&ped->m_placement;
            w.x -= pp->x;
            w.y -= pp->y;
            w.z -= pp->z;
            float k = (float)0.1;
            ped->m_fAnimMovingShiftLocalX += (m->right.y * w.y + m->right.x * w.x + m->right.z * w.z) * k / gTimeStep;
            ped->m_fAnimMovingShiftLocalY += k * (w.z * m->up.z + m->up.y * w.y + m->up.x * w.x) / gTimeStep;
            pp = m ? &m->pos : (CVector*)&ped->m_placement;
            CVector* ep = m_pEntityToHold->m_matrix ? &m_pEntityToHold->m_matrix->pos : (CVector*)&m_pEntityToHold->m_placement;
            float dx = ep->x - pp->x;
            float dy = ep->y - pp->y;
            ped->m_fAimingRotation = atan2(-dx, dy);
            return false;
        }
        case 0x135:
            if (tm->GetTaskSecondary(4) && tm->GetTaskSecondary(4)->GetTaskType() == 0x133) {
                tm->GetTaskSecondary(4)->MakeAbortable(ped, 1, 0);
                return false;
            }
    }
    return false;
}

// ---- 0x6c2720 CTaskSimpleHoldEntity::SetPedPosition (set the entity's position)
void* GetAnimHierarchyFromSkinClump(void* clump);                      // 0x761890
static __forceinline RwMatrix* BoneMatrix_6c2(CPed* ped, int bone) {
    RpHAnimHierarchy* hier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(ped->m_rwObject);
    int i = RpHAnimIDGetIndex(hier, ped->m_apBones[bone]->nodeId);
    return RpHAnimHierarchyGetMatrixArray(hier) + i;
}
// pick up / put down wait for the anim (a put down past it drops the entity); then the entity
// follows the ped (its position, or the bone with the offset: in the bone's frame with flag 0x10,
// else turned with the ped by +0x1c); none: the task asks to be aborted
// 0x6c2720
bool CTaskSimpleHoldEntity::SetPedPosition(void* p) {
    CPed* ped = (CPed*)p;
    float f3c = ((CTaskSimplePutDownEntity*)this)->m_fPutDownHeightZ; // +0x3c: read here on the base, a field of the derived class (task type 0x134 is the put down)
    if (GetTaskType() == 0x134) {
        if (!m_pAnimBlendAssociation || !(f3c <= m_pAnimBlendAssociation->currentTime))
            return false;
    } else if (GetTaskType() == 0x135 && !m_bEntityRequiresProcessing) {
        if (!m_pAnimBlendAssociation || f3c < m_pAnimBlendAssociation->currentTime) {
            if (m_pEntityToHold)
                DropEntity(ped, false);
            return false;
        }
    }
    if (!m_pEntityToHold) {
        MakeAbortable(ped, 1, 0);
        return false;
    }
    CEntity* e = m_pEntityToHold;
    e->m_flags ^= (ped->m_flags ^ e->m_flags) & 0x80;
    if (!(ped->m_nThirdPedFlags & 0x400)) {
        m_pEntityToHold->SetPosnV(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
    } else if (m_bBoneFlags & 0x10) {
        CVector v;
        v.x = field_c;
        v.y = field_10;
        v.z = field_14;
        RwMatrix* bone = BoneMatrix_6c2(ped, (unsigned char)m_nBoneFrameId);
        RwV3dTransformPoints(&v, &v, 1, bone);
        CEntity* h = m_pEntityToHold;
        if (!h->m_matrix) {
            h->AllocateMatrix();
            h->m_placement.UpdateMatrix(h->m_matrix);
        }
        h->m_matrix->UpdateMatrix((CMatrix*)bone);
        m_pEntityToHold->SetPosnV(&v);
    } else {
        CVector off;
        off.x = field_c;
        off.y = field_10;
        off.z = field_14;
        CVector tmp;
        CVector v = *Multiply3x3_MV(&tmp, ped->m_matrix, &off);
        RwMatrix* bone = BoneMatrix_6c2(ped, (unsigned char)m_nBoneFrameId);
        CVector bp = CVector(bone->pos.x, bone->pos.y, bone->pos.z);
        v.x = bp.x + v.x;
        v.y = bp.y + v.y;
        v.z = bp.z + v.z;
        char mbuf[0x48];
        CMatrix* m = (CMatrix*)mbuf;
        new (m) CMatrix(*ped->m_matrix);
        m->RotateZ(m_fRotation);
        CEntity* h = m_pEntityToHold;
        if (!h->m_matrix) {
            h->AllocateMatrix();
            h->m_placement.UpdateMatrix(h->m_matrix);
        }
        h->m_matrix->CMatrix::operator=(*m);
        m_pEntityToHold->SetPosnV(&v);
        m->~CMatrix();
    }
    CEntity* h = m_pEntityToHold;
    if (h->m_rwObject) {
        RwMatrix* frame = &h->m_rwObject->parent->modelling;
        if (h->m_matrix)
            h->m_matrix->UpdateRwMatrix(frame);
        else
            h->m_placement.UpdateRwMatrix(frame);
    }
    m_pEntityToHold->UpdateRwFrame();
    return true;
}

// 0x6c1290 target: ??_GCTaskSimpleFacial@@UAEPAXI@Z

// 0x6c1500 target: ??_GCTaskComplexFacial@@UAEPAXI@Z

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_949398 = 0.0004f; // 0x949398
// 0x6c15a0 target: ??_GCTaskSimpleHoldEntity@@UAEPAXI@Z

// 0x89c2b0 target: ??__Eg_ca6d90@@YAXXZ
float g_ca6d90 = g_949398 * 10.0; // 0xca6d90
float g_949650 = 0.0004f; // 0x949650
// 0x89c2d0 target: ??__Eg_ca6d98@@YAXXZ
float g_ca6d98 = g_949650 * 10.0; // 0xca6d98
float g_949714 = 0.0004f; // 0x949714
// 0x89c310 target: ??__Eg_ca6e24@@YAXXZ
float g_ca6e24 = g_949714 * 10.0; // 0xca6e24


// 0x6c07f0
void CTaskSimpleDuck::StartCountDown(unsigned char frames, bool limit) {
    if (limit)
        field_25 = field_25 < frames ? field_25 : frames;
    else
        field_25 = frames;
}

// 0x6c0820
unsigned char CTaskSimpleDuck::SetControlType(char param_2) {
    if (this->m_duckFlags[0] != '\0' || this->m_duckFlags[1] != '\0')
        return 0;
    if (param_2 == '\x04')
        this->m_LengthOfDuck = 0;
    this->m_StartTime = gTimeMs;
    this->m_DuckControlType = param_2;
    this->m_duckFlags[3] = 1;
    return 1;
}


// 0x6c1240
void CTaskSimpleShakeFist::Func_6c1240(CPed* param_2) {
    CTaskSimpleShakeFist* param_1 = this;
    unsigned short* puVar1;
    CAnimBlendAssociation* piVar2;

    piVar2 = CAnimManager::BlendAnimation((void*)param_2->m_rwObject, 0, 0x90, 4.0f);
    this->m_anim = piVar2;
    piVar2->flags = piVar2->flags | 8;
    puVar1 = &this->m_anim->flags;
    *puVar1 = *puVar1 | 4;
    this->m_anim->SetDeleteCallback(Func_6bee00, (CTaskSimple*)(intptr_t)param_1);
    return;
}

// 0x6c1b90 target: ??_GCTaskSimplePickUpEntity@@UAEPAXI@Z

// 0x6c1bc0 target: ??_GCTaskSimplePutDownEntity@@UAEPAXI@Z

// 0x6c1c20
CTask* CTaskComplexGoPickUpEntity::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    CEntity* e = this->m_EntityToPickUp;
    if (e == 0) return 0;
    this->m_SubTaskStartTimeMs = gTimeMs;
    CMatrix* ec = e->m_matrix;
    float* pe = ec ? &ec->pos.x : &e->m_placement.x;
    float* pp = ped->m_matrix ? &ped->m_matrix->pos.x : &ped->m_placement.x;
    float d[3] = {pp[0] - pe[0], pp[1] - pe[1], pp[2] - pe[2]};
    CColModel* q = gModelInfos[e->m_modelIndex]->m_pColModel; // q[0..4] = m_vecMin.x, m_vecMin.y, m_vecMin.z, m_vecMax.x, m_vecMax.y
    this->m_HoldPosition.x = -0.2f;
    this->m_HoldPosition.y = -q->m_vecMin.y - (float)0.20000000298023224;
    this->m_HoldPosition.z = -q->m_vecMin.z;
    float local18 = d[2];
    double fv8 = 0.0;
    bool storeHeading = true;
    if (q->m_vecMax.x <= q->m_vecMax.y * (float)2.0) {
        if (q->m_vecMax.x * (float)2.0 < q->m_vecMax.y) {
            fv8 = atan2((double)-d[0], (double)d[1]) - 1.5707963705062866; // the heading from the entity to the ped, turned a quarter (a long thin model)
        } else {
            ec = e->m_matrix;
            if (ec == 0) {
                ((CPlaceable*)e)->AllocateMatrix();
                (&e->m_placement)->UpdateMatrix(e->m_matrix);
                ec = e->m_matrix;
            }
            if ((float)0.8999999761581421 <= ec->at.z) {
                storeHeading = false;
            } else {
                fv8 = ((CPlaceable*)e)->GetHeading();
            }
        }
    } else {
        fv8 = atan2((double)-d[0], (double)d[1]);
    }
    if (storeHeading) {
        ec = e->m_matrix;
        if (ec == 0) e->m_placement.heading = (float)fv8;
        else ec->SetRotateZOnly((float)fv8);
    }
    e = this->m_EntityToPickUp;
    if ((e->m_typeStatus & 7) == 4) {
        CPhysical* ph = (CPhysical*)e;
        ph->m_vecMoveSpeed.x = 0;
        ph->m_vecMoveSpeed.z = 0;
        ph->m_vecTurnSpeed.y = 0;
        ph->m_vecMoveSpeed.y = 0;
        ph->m_vecTurnSpeed.x = 0;
        ph->m_vecTurnSpeed.z = 0;
        e->SetIsStatic(1); // vtable slot 4
    }
    RwObject* t = this->m_EntityToPickUp->m_rwObject;
    if (t != 0) {
        RwMatrix* rw = &t->parent->modelling;
        e = this->m_EntityToPickUp;
        if (e->m_matrix == 0) e->m_placement.UpdateRwMatrix(rw);
        else e->m_matrix->UpdateRwMatrix(rw);
    }
    e = this->m_EntityToPickUp;
    if (e->m_matrix == 0) {
        ((CPlaceable*)e)->AllocateMatrix();
        (&e->m_placement)->UpdateMatrix(e->m_matrix);
    }
    CMatrix* pf4 = this->m_EntityToPickUp->m_matrix;
    local18 = pf4->right.z * d[2] + d[0] * pf4->right.x + pf4->right.y * d[1];
    e = this->m_EntityToPickUp;
    if (e->m_matrix == 0) {
        ((CPlaceable*)e)->AllocateMatrix();
        (&e->m_placement)->UpdateMatrix(e->m_matrix);
    }
    float f3 = 0.0f;
    CMatrix* mm = this->m_EntityToPickUp->m_matrix;
    float fv1 = mm->up.z * d[2] + mm->up.x * d[0] + mm->up.y * d[1];
    float fv2 = fv1 < 0.0f ? -fv1 : fv1;
    float* pf1c = &m_PickUpPosition.x;
    if (local18 <= fv2) {
        if (-fv2 <= local18) {
            *pf1c = 0.0f;
            if (fv1 <= 0.0f) f3 = q->m_vecMin.y - (float)0.4000000059604645;
            else f3 = q->m_vecMax.y + (float)0.4000000059604645;
        } else {
            *pf1c = q->m_vecMin.x - (float)0.4000000059604645;
        }
    } else {
        *pf1c = q->m_vecMax.x + (float)0.4000000059604645;
    }
    this->m_PickUpPosition.y = f3;
    this->m_PickUpPosition.z = q->m_vecMin.z + (float)1.0;
    e = this->m_EntityToPickUp;
    if (e->m_matrix == 0) {
        ((CPlaceable*)e)->AllocateMatrix();
        (&e->m_placement)->UpdateMatrix(e->m_matrix);
    }
    CVector tmp;
    CVector* out = MultiplyMatrixWithVector(&tmp, e->m_matrix, (CVector*)pf1c);
    float dir[3] = {out->x, out->y, out->z};
    return new CTaskComplexGoToPointAndStandStill(4, (CVector*)dir, 0.2f, 0.0f, 0, 1);
}

// 0x6c1fb0 target: ??_GCTaskSimpleDuck@@UAEPAXI@Z

// 0x6c1fe0
void CTaskSimpleDuck::Func_6c1fe0(CPed* ped) {
    if (this->field_1c != 0.0f) {
        CAnimBlendAssociation* e = this->m_MoveAnim;
        if (e != 0) {
            short kind = e->animId;
            if (kind != 0x38 && kind != 0x3a) return;
            this->m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
        }
        RwObject* clump = ped->m_rwObject;
        int id = (this->field_1c <= 0.0f) ? 0x39 : 0x3b;
        this->m_MoveAnim = CAnimManager::BlendAnimation(((void*)clump), 0, id, 8.0f);
        this->m_MoveAnim->SetDeleteCallback(Func_6c0880, this);
        return;
    }
    float v20 = this->field_20;
    float fv1;
    if (v20 <= 0.0f) {
        if (0.0f <= v20) {
            CAnimBlendAssociation* e = this->m_MoveAnim;
            if (e != 0 && (e->animId == 0x38 || e->animId == 0x3a)) {
                e->flags = e->flags & 0xfffe;
                this->m_MoveAnim->blendDelta = -4.0f;
            }
            return;
        }
        CAnimBlendAssociation* e = this->m_MoveAnim;
        if (e == 0 || e->animId == 0x3a) {
            if (e != 0) this->m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
            this->m_MoveAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x38, 8.0f);
            this->m_MoveAnim->SetDeleteCallback(Func_6c0880, this);
        }
        fv1 = -v20;
    } else {
        CAnimBlendAssociation* e = this->m_MoveAnim;
        if (e == 0 || e->animId == 0x38) {
            if (e != 0) this->m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
            this->m_MoveAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x3a, 8.0f);
            this->m_MoveAnim->SetDeleteCallback(Func_6c0880, this);
        }
        fv1 = v20;
    }
    if (fv1 < (float)0.6000000238418579) fv1 = 0.6f;
    this->m_MoveAnim->speed = fv1;
}

// 0x6c2ce0
bool CTaskSimpleDuckWhileShotsWhizzing::ProcessPed(CPed* p) {
    if (m_DuckAnim == 0) {
        CAnimBlendAssociation* assoc = CAnimManager::BlendAnimation((void*)(intptr_t)p->m_rwObject, 0, 0x8d, 4.0f);
        m_DuckAnim = assoc;
        m_DuckAnim->SetDeleteCallback(Func_6c0880, this);
    }
    return CTaskSimpleDuck::ProcessPed(p);
}


// The pick-up and put-down tasks: the hold-entity constructor of the same argument shape, then the
// float at +0x3c (and, for the pick-up, the offset at +0x40 cleared).
// 0x6bf9a0 target: ??0CTaskSimplePickUpEntity@@QAE@PAVCEntity@@PAUCVector@@DDHHM@Z
CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity* e, CVector* offset, char bone, char flags, int animId, int animGroup, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, animId, animGroup, false) {
    m_fMovePedUntilAnimProgress = f;
    bone_offset.x = 0.0f;
    bone_offset.y = 0.0f;
    bone_offset.z = 0.0f;
}

// 0x6bfa10 target: ??0CTaskSimplePickUpEntity@@QAE@PAVCEntity@@PAUCVector@@DDPBD2HM@Z
CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity* e, CVector* offset, char bone, char flags, const char* anim, const char* block, int animFlags, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, anim, block, animFlags) {
    m_fMovePedUntilAnimProgress = f;
    bone_offset.x = 0.0f;
    bone_offset.y = 0.0f;
    bone_offset.z = 0.0f;
}

// 0x6bfa60 target: ??0CTaskSimplePickUpEntity@@QAE@PAVCEntity@@PAUCVector@@DDPAVCAnimBlock@@PAVCAnimBlendHierarchy@@HM@Z
CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity* e, CVector* offset, char bone, char flags, CAnimBlock* block, CAnimBlendHierarchy* anim, int animFlags, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, block, anim, animFlags) {
    m_fMovePedUntilAnimProgress = f;
    bone_offset.x = 0.0f;
    bone_offset.y = 0.0f;
    bone_offset.z = 0.0f;
}

// 0x6bfab0 target: ??0CTaskSimplePutDownEntity@@QAE@PAVCEntity@@PAUCVector@@DDHHM@Z
CTaskSimplePutDownEntity::CTaskSimplePutDownEntity(CEntity* e, CVector* offset, char bone, char flags, int animId, int animGroup, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, animId, animGroup, false) {
    m_fPutDownHeightZ = f;
}

// 0x6bfb10 target: ??0CTaskSimplePutDownEntity@@QAE@PAVCEntity@@PAUCVector@@DDPBD2HM@Z
CTaskSimplePutDownEntity::CTaskSimplePutDownEntity(CEntity* e, CVector* offset, char bone, char flags, const char* anim, const char* block, int animFlags, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, anim, block, animFlags) {
    m_fPutDownHeightZ = f;
}

// 0x6bfb50 target: ??0CTaskSimplePutDownEntity@@QAE@PAVCEntity@@PAUCVector@@DDPAVCAnimBlock@@PAVCAnimBlendHierarchy@@HM@Z
CTaskSimplePutDownEntity::CTaskSimplePutDownEntity(CEntity* e, CVector* offset, char bone, char flags, CAnimBlock* block, CAnimBlendHierarchy* anim, int animFlags, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, block, anim, animFlags) {
    m_fPutDownHeightZ = f;
}

// 0x6bfb90 target: ??0CTaskSimplePutDownEntity@@QAE@XZ
CTaskSimplePutDownEntity::CTaskSimplePutDownEntity()
    : CTaskSimpleHoldEntity(0, 0, 6, 1, 0xbf, 0, false), m_fPutDownHeightZ(0.6f) {}

// 0x6c0290
CTaskSimpleDuck::CTaskSimpleDuck(char a, unsigned short time, short b) {
    m_duckFlags[0] = 0;
    m_duckFlags[1] = 0;
    m_duckFlags[2] = 1;
    m_duckFlags[3] = 1;
    // the move command (a CVector2D in the Android source, assigned with its inline operator=) is stored through a
    // pointer: direct member stores are scheduled before the vtable store
    float* v = &field_1c;
    v[0] = 0.0f;
    v[1] = 0.0f;
    field_25 = -1;
    m_DuckControlType = a;
    m_StartTime = gTimeMs;
    m_LengthOfDuck = time;
    m_ShotWhizzingCounter = b;
    m_DuckAnim = 0;
    m_MoveAnim = 0;
}

// the 0xffff / 0xff00 stores are the Duck constructor's arguments 0, -1
// 0x6c09d0 target: ??0CTaskSimpleDuckWhileShotsWhizzing@@QAE@G@Z
CTaskSimpleDuckWhileShotsWhizzing::CTaskSimpleDuckWhileShotsWhizzing(unsigned short time) : CTaskSimpleDuck(0, time, -1) {}

// 0x6c2190 target: ??_GCTaskSimpleDuckWhileShotsWhizzing@@UAEPAXI@Z

// 0x6c0880
void Func_6c0880(CAnimBlendAssociation* param_1, void* data) {
    CTaskSimpleDuck* param_2 = (CTaskSimpleDuck*)data;
    if (param_2 == 0) {
        return;
    }
    if (param_1 == 0) {
        return;
    }
    switch ((short)param_1->animId) {
        case 0x37:
        case 0x8d:
            param_2->m_DuckAnim = 0;
            if (param_2->m_MoveAnim != 0) {
                if (param_2->m_duckFlags[1] != '\0') {
                    return;
                }
                param_2->m_duckFlags[0] = 1;
                return;
            }
            goto LAB_006c08cd;
        case 0x38:
        case 0x3a:
            goto switchD_006c08a6_caseD_38;
        case 0x39:
        case 0x3b:
            param_2->field_1c = 0;
        switchD_006c08a6_caseD_38:
            param_2->m_MoveAnim = 0;
            if (param_2->m_duckFlags[1] != '\0') {
            LAB_006c08cd:
                param_2->m_duckFlags[0] = 1;
            }
        switchD_006c08a6_caseD_3c:
            return;
        default:
            goto switchD_006c08a6_caseD_3c;
    }
}


// 0x6beda0
bool CTaskSimpleShakeFist::MakeAbortable(CPed* param_2, int param_3, CEvent* unused0) {
    if ((param_3 != 1) && (param_3 != 2)) {
        if (((intptr_t)this->m_anim) != 0) {
            this->m_anim->blendDelta = -4.0f;
        }
        return 0;
    }
    if (((intptr_t)this->m_anim) != 0) {
        this->m_anim->blendDelta = -4.0f;
        this->m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
        this->m_anim = nullptr;
    }
    return 1;
}

// 0x6c0630
void CTaskSimpleDuck::AbortBecauseOfOtherDuck(CPed* unused0) {
    if (this->m_DuckAnim != 0) {
        this->m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
        this->m_DuckAnim = 0;
    }
    if (((intptr_t)this->m_MoveAnim) != 0) {
        this->m_MoveAnim->blendDelta = -8.0f;
        this->m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB_4db9e0, 0);
        this->m_MoveAnim = 0;
    }
    this->m_duckFlags[0] = 1;
    this->m_duckFlags[2] = 1; // +0x1a
    return;
}


// 0x6c0680
// Partial reconstruction. Unwritten call paths stop at their original addresses.
CTaskSimpleDuck* CTaskSimpleDuck::Func_6c0680(CPed* param_2) {
    CTaskSimpleDuck* param_1 = this;
    short sVar1;

    if (this->m_duckFlags[2] != '\0') {
        param_2->m_nPedFlags = param_2->m_nPedFlags | 0x4000000;
        this->m_duckFlags[2] = 0;
    }
    this->m_StartTime = gTimeMs;
    if (-1 < this->m_ShotWhizzingCounter) {
        float spread = (float)((rand() & 0xffff) * 3.0517578125e-05); // rand() / 32768 in [0, 2)
        sVar1 = (short)(int)(spread * -1500.0);
        this->m_ShotWhizzingCounter = 1000 - sVar1;
    }
    return param_1;
}
