// Boundary: unproven: objmap low at 0x6bed10-0x6c2d40 (floating functions on both sides). Named after the class with
// the most functions in the run (CTaskSimpleHoldEntity, 15). The run also holds CTaskSimpleDuck and its whizzing variant,
// CTaskComplexFacial, GoPickUpEntity, PickUp/PutDownEntity, ShakeFist and AffectSecondaryBehaviour (RTTI names).
// Slot names are placeholders (see the base headers).
#include "Task.h"
#include "ColPoint.h"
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
#include "Maths.h"
#include "Streaming.h"

// Timeouts and task transitions.
unsigned MAX_GOTO_TIME = 5000; // 0x949384
unsigned MAX_PICKUP_TIME = 8000; // 0x949388
typedef char CTaskSimplePickUpEntity_clone_size_check[sizeof(CTaskSimplePickUpEntity) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
typedef char CTaskSimplePutDownEntity_clone_size_check[sizeof(CTaskSimplePutDownEntity) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TaskSimpleHoldEntity1 = 0.0004f; // 0x949398
// 0x89c2b0 target: ??__EgGameAccelerationConstX10_TaskSimpleHoldEntity1@@YAXXZ
float gGameAccelerationConstX10_TaskSimpleHoldEntity1 = gGameAccelerationConst_TaskSimpleHoldEntity1 * 10.0; // 0xca6d90
float gGameAccelerationConst_TaskSimpleHoldEntity2 = 0.0004f; // 0x949650
// 0x89c2d0 target: ??__EgGameAccelerationConstX10_TaskSimpleHoldEntity2@@YAXXZ
float gGameAccelerationConstX10_TaskSimpleHoldEntity2 = gGameAccelerationConst_TaskSimpleHoldEntity2 * 10.0; // 0xca6d98
float gGameAccelerationConst_TaskSimpleHoldEntity3 = 0.0004f; // 0x949714
// 0x89c310 target: ??__EgGameAccelerationConstX10_TaskSimpleHoldEntity3@@YAXXZ
float gGameAccelerationConstX10_TaskSimpleHoldEntity3 = gGameAccelerationConst_TaskSimpleHoldEntity3 * 10.0; // 0xca6e24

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
        m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    }
}

// the anim-finish callback pushed by CTaskSimpleShakeFist::ProcessPed
// 0x6bee00
void CTaskSimpleShakeFist::FinishAnimShakeFistCB(CAnimBlendAssociation* a0, void* data) {
    CTaskSimpleShakeFist* p1 = (CTaskSimpleShakeFist*)data;
    p1->m_anim = 0;
    p1->field_8 = 1;
}

// 0x6bee20 target: ??0CTaskSimpleFacial@@QAE@HH@Z

// 0x6bee50
int CTaskSimpleFacial::GetTaskType() { return 303; }

// 0x6bee70
int CTaskSimpleFacial::GetAnimId(int a0) {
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
    CTask* cur = ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(m_secTaskType);
    bool r = false;
    if (m_bAdd) {
        if (!cur || cur->MakeAbortable(ped, 1, 0)) {
            ped->GetIntelligence()->GetTaskManager()->SetTaskSecondary(m_task->Clone(), m_secTaskType);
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
        m_pAnimBlendAssociation->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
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
void CTaskSimpleHoldEntity::FinishAnimHoldEntityCB(CAnimBlendAssociation* assoc, void* data) {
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
    : m_EntityToPickUp(entity), m_HoldPosition(-999.0f, 0.0f, 0.0f),
      m_PickUpPosition(-999.0f, 0.0f, 0.0f), m_AnimGroupId(a) {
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

// 0x6bfd60
CTask* CTaskComplexGoPickUpEntity::CreateNextSubTask(CPed* ped) {
    CTask* task = nullptr;
    if (!m_EntityToPickUp)
        return nullptr;

    switch (m_pSubTask->GetTaskType()) {
    case 0x387: {
        CVector diff = *PLACEABLE_POS(m_EntityToPickUp) - *PLACEABLE_POS(ped);
        task = new CTaskSimpleAchieveHeading(atan2(-diff.x, diff.y), 1.0f, 0.001f);
        break;
    }
    case 0x386: {
        float attachTime = 0.6f;
        if (m_AnimGroupId == 0x51) {
            float height = PLACEABLE_POS(m_EntityToPickUp)->z + m_EntityToPickUp->GetColModel()->m_vecMin.z;
            if (PLACEABLE_POS(ped)->z < height) {
                attachTime = 0.2f;
                m_AnimGroupId = 0x53;
            } else if (PLACEABLE_POS(ped)->z < height + 0.55f) {
                attachTime = 8.0f / 30.0f;
                m_AnimGroupId = 0x52;
            }
        }
        CTaskSimplePickUpEntity* pickup = new CTaskSimplePickUpEntity(
            m_EntityToPickUp, &m_HoldPosition, 6, 1, 0x13d, m_AnimGroupId, attachTime);
        // SetTargetOffset takes its vector by value. Keep the copy for register allocation.
        pickup->bone_offset = CVector(m_PickUpPosition); // sic: unconditional even if allocation failed
        task = pickup;
        break;
    }
    case 0x134:
        m_SubTaskStartTimeMs = gTimeMs;
        if (!ped->GetIntelligence()->m_TaskMgr.GetTaskSecondary(4))
            ped->GetIntelligence()->m_TaskMgr.SetTaskSecondary(
                new CTaskSimpleHoldEntity(m_EntityToPickUp, &m_HoldPosition, 6, 1, 0x13e, 0x51, false), 4);
        return nullptr;
    }
    return task;
}

// 0x6bfff0
CTask* CTaskComplexGoPickUpEntity::ControlSubTask(CPed* ped) {
    if (m_AnimGroupId != 0 && m_IsAnimBlockReferenced == 0) {
        CAnimBlock* block = gAnimAssocGroups[m_AnimGroupId].block;
        if (block == 0)
            block = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_AnimGroupId));
        int idx = block - gAnimBlocks;
        if (block->isLoaded) {
            CAnimManager::AddAnimBlockRef(idx);
            m_IsAnimBlockReferenced = 1;
        } else {
            RequestModel(idx + 25575, 8);
        }
    }
    if (m_pSubTask) {
        switch (m_pSubTask->GetTaskType()) {
        case 0x387:
            if (gTimeMs > m_SubTaskStartTimeMs + MAX_GOTO_TIME) {
                m_pSubTask->MakeAbortable(ped, 1, nullptr);
                return nullptr;
            }
            if (ped->m_playerData) {
                CTaskComplexGoToPointAndStandStill* goTo = (CTaskComplexGoToPointAndStandStill*)m_pSubTask;
                CPad* pad = ped->GetPad();
                if (pad) {
                    CVector2D stick;
                    stick.x = pad->GetPedWalkLeftRight();
                    stick.y = pad->GetPedWalkUpDown();
                    float magnitude = stick.Magnitude() / 128.0f;
                    float heading = atan2(-(goTo->m_vecTargetPoint.x - PLACEABLE_POS(ped)->x),
                                          goTo->m_vecTargetPoint.y - PLACEABLE_POS(ped)->y);
                    float angle = GetRadianAngleBetweenPoints(0, 0, -stick.x, stick.y) - gCamera.Orientation;
                    if (angle > heading + PI)
                        angle -= TWO_PI;
                    else if (angle < heading - PI)
                        angle += TWO_PI;

                    // sic: Steam takes the absolute value of the comparison itself.
                    if (pad->JumpJustDown() || pad->SprintJustDown() ||
                        (magnitude > 0.75f && fabs((float)(angle - heading > QUARTER_PI)))) {
                        m_pSubTask->MakeAbortable(ped, 1, nullptr);
                        return nullptr;
                    }
                }
            }
            break;
        case 0x134: {
            CTaskSimpleHoldEntity* sub = (CTaskSimpleHoldEntity*)m_pSubTask;
            if (!sub->m_pAnimBlendAssociation && !sub->m_bEntityDropped &&
                gTimeMs > m_SubTaskStartTimeMs + MAX_PICKUP_TIME) {
                m_pSubTask->MakeAbortable(ped, 1, nullptr);
                return nullptr;
            }
            break;
        }
        }
    }
    return m_pSubTask;
}

// 0x6c02f0
int CTaskSimpleDuck::GetTaskType() { return 415; }

static __forceinline bool AnimFlag4_6c03(CAnimBlendAssociation* p) {
    return ((p->flags >> 4) & 1) != 0;
}
// 0x6c0300 target: ??1CTaskSimpleDuck@@UAE@XZ
CTaskSimpleDuck::~CTaskSimpleDuck() {
    if (m_DuckAnim) {
        m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        CAnimBlendAssociation* p = m_DuckAnim;
        float blend = p->blendAmount;
        if (blend > 0.0f) {
            blend = p->blendDelta;
            if (blend >= 0.0f) {
                if (AnimFlag4_6c03(p))
                    p->blendDelta = -8.0f;
            }
        }
    }
    if (m_MoveAnim) {
        m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        CAnimBlendAssociation* p = m_MoveAnim;
        float blend = p->blendAmount;
        if (blend > 0.0f) {
            blend = p->blendDelta;
            if (blend >= 0.0f)
                p->blendDelta = -8.0f;
        }
    }
}

// 0x6c03e0
bool CTaskSimpleDuck::MakeAbortable(CPed* a, int b, CEvent* c) {
    CPed* ped = a;
    if (b == 2) {
        if (m_DuckAnim) {
            CAnimBlendAssociation* p = m_DuckAnim;
            if (AnimFlag4_6c03(p))
                p->blendDelta = -1000.0f;
            else
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 1000.0f);
            m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_DuckAnim = 0;
        }
        if (m_MoveAnim) {
            m_MoveAnim->blendDelta = -1000.0f;
            m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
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
    if (m_MoveAnim == 0 || (m_MoveAnim->animId != 0x39 && m_MoveAnim->animId != 0x3b)) {
        float speed = -4.0f;
        if (b == 1)
            speed = -8.0f;
        if (m_DuckAnim) {
            CAnimBlendAssociation* p = m_DuckAnim;
            if (p->blendAmount > 0.0f && p->blendDelta >= 0.0f) { // >= as the original (0x6c0515): a fully blended in anim has delta 0
                if (AnimFlag4_6c03(p))
                    p->blendDelta = speed;
                CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, -speed);
                ped->m_nSwimmingMoveState = 1;
            }
            if (b == 1) {
                m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                m_DuckAnim = 0;
            }
        }
        if (m_MoveAnim) {
            CAnimBlendAssociation* p = m_MoveAnim;
            if (p->blendAmount > 0.0f && p->blendDelta >= 0.0f &&
                (b == 1 || m_MoveAnim->animId == 0x38 || m_MoveAnim->animId == 0x3a)) {
                p->blendDelta = speed;
                m_MoveAnim->flags &= 0xfffe;
            }
            if (b == 1) {
                m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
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

// 0x6c06f0
bool CTaskSimpleDuck::ControlDuckMove(CVector2D move) {
    float a = move.x;
    float b = move.y;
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
bool CTaskSimpleDuck::CanPedDuck(CPed* ped) {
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
            m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_DuckAnim = 0;
            if (((intptr_t)m_MoveAnim) != 0) {
                m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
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
    CTask* sub = 0;
    if (m_task)
        sub = m_task->Clone();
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

// 0x6c0eb0
CTask* CTaskSimplePutDownEntity::Clone() {
    if (m_pAnimBlendHierarchy != 0)
        return new CTaskSimplePutDownEntity(m_pEntityToHold, (CVector*)&field_c, m_nBoneFrameId, m_bBoneFlags, m_pAnimBlock, m_pAnimBlendHierarchy, m_animFlags, m_fPutDownHeightZ);
    return new CTaskSimplePutDownEntity(m_pEntityToHold, (CVector*)&field_c, m_nBoneFrameId, m_bBoneFlags, m_nAnimId, m_nAnimGroupId, m_fPutDownHeightZ);
}

// 0x6c0fc0
CTask* CTaskComplexGoPickUpEntity::Clone() { return new CTaskComplexGoPickUpEntity(m_EntityToPickUp, m_AnimGroupId); }

// 0x6c1060
CTask* CTaskSimpleDuck::Clone() {
    return new CTaskSimpleDuck(m_DuckControlType, m_LengthOfDuck, m_ShotWhizzingCounter);
}

// 0x6c1120
CTask* CTaskSimpleDuckWhileShotsWhizzing::Clone() {
    return new CTaskSimpleDuckWhileShotsWhizzing(m_LengthOfDuck);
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
        m_Timer.Set(gTimeMs, m_Duration);
        return false;
    }
    if (!a)
        return true;
    if (!m_Timer.IsOutOfTime())
        return false;
    a->blendDelta = -4.0f;
    return true;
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
        m_anim->SetDeleteCallback(CTaskSimpleShakeFist::FinishAnimShakeFistCB, this);
    }
    return false;
}

// ---- 0x6c2a30 CTaskSimpleDuck::ProcessPed (process)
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
            int id2 = id + 86;
            if (!m_DuckControlType) {
                id = id2;
                id2 = id - 86;
            }
            CAnimBlendAssociation* n = CAnimManager::BlendAnimation(ped->m_rwObject, 0, id, 4.0f);
            m_DuckAnim = n;
            n->SetDeleteCallback(CTaskSimpleDuck::DeleteDuckAnimCB, this);
            CAnimBlendAssociation* o = GetAssociation(ped->m_rwObject, id2);
            if (o && o->blendAmount > 0.0f && o->blendDelta >= 0.0f) {
                if (AnimFlag4_6c03(o))
                    o->blendDelta = -4.0f;
                else
                    CAnimManager::BlendAnimation(ped->m_rwObject, 0, 3, 4.0f);
            }
        } else if (m_DuckAnim->blendAmount > 0.9900000095367432) {
            if (m_DuckControlType == 2 || m_DuckControlType == 4)
                SetMoveAnim(ped);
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

// ---- 0x6c15d0
// starts the anim: the hierarchy (+0x30, flags +0x28 |= 0x414) or the group's anim, its block
// referenced (requested when not loaded yet); finish callback 0x6bf930 (pick ups on finish)
// 0x6c15d0
void CTaskSimpleHoldEntity::StartAnim(CPed* ped) {
    if (m_pAnimBlendHierarchy) {
        m_animFlags |= 0x414;
        m_pAnimBlendAssociation = CAnimManager::BlendAnimation(ped->m_rwObject, m_pAnimBlendHierarchy, m_animFlags, 4.0f);
    } else {
        if (m_nAnimGroupId && !m_pAnimBlock) {
            CAnimBlock* block = gAnimAssocGroups[m_nAnimGroupId].block;
            if (!block)
                block = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(m_nAnimGroupId));
            int i = block - gAnimBlocks;
            if (block->isLoaded) {
                CAnimManager::AddAnimBlockRef(i);
                m_pAnimBlock = block;
            } else {
                RequestModel(i + 25575, 8);
                return;
            }
        }
        m_pAnimBlendAssociation = CAnimManager::BlendAnimation(ped->m_rwObject, m_nAnimGroupId, m_nAnimId, 4.0f);
        m_pAnimBlendAssociation->flags |= 4;
        if (GetTaskType() == 0x133)
            m_pAnimBlendAssociation->flags |= 0x400;
    }
    if (GetTaskType() == 0x134)
        m_pAnimBlendAssociation->SetFinishCallback((AnimCallback)CTaskSimpleHoldEntity::FinishAnimHoldEntityCB, this);
    else
        m_pAnimBlendAssociation->SetDeleteCallback((AnimCallback)CTaskSimpleHoldEntity::FinishAnimHoldEntityCB, this);
}

static inline const CVector& HoldPedPosition(CPed* ped) {
    return *PLACEABLE_POS(ped);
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
        CVector pos; // Match the shared stack slot. The sound event copies its position.
        if ((o->m_physicalFlags & 4) && a) {
            if (!(o->m_objectFlags & 0x2000) && o->m_objectType != 2 && o->m_objectType != 6) {
                if (o->m_objectType != 3)
                    gNumTempObjects++;
                e->m_flags &= ~0x81u;
                o->m_objectType = 3;
                o->m_removalTime = 0;
            } else
                place = true;
        } else {
            o->m_physicalFlags &= ~0x2000000u;
            if (a) {
                unsigned f1c = e->m_flags;
                if ((f1c & 4) || (f1c & 0x40000)) {
                    e->SetIsStatic(0);
                    ((CPhysical*)e)->AddToMovingList();
                }
                o->m_vecMoveSpeed = ped->m_vecMoveSpeed;
                CMatrixLink* m = ped->m_matrix;
                float r = (float)(rand() / 32767.0) * 0.03f + 0.03f;
                o->m_vecMoveSpeed += r * m->up;
                m = ped->m_matrix;
                r = (float)(rand() / 32767.0) * 0.06f - 0.03f;
                o->m_vecMoveSpeed += r * m->right;
                m = ped->m_matrix;
                const float lift = 0.01f;
                o->m_vecMoveSpeed += lift * m->at;
                if (e->TestCollision(0))
                    place = true;
            } else {
                pos.Set(0.0f, 0.0f, 0.0f);
                o->m_vecMoveSpeed = pos;
            }
        }
        if ((o->m_objectFlags & 0x2000) && ped->m_playerData && a) {
            pos.Set(0.0f, 0.0f, 0.0f);
            CEventSoundQuiet ev(ped, 60.0f, -1, &pos);
            GetEventGlobalGroup()->Add(&ev, 0);
        }
        if (place) {
            pos.Set(0.0f, 0.0f, 0.0f);
            o->m_vecMoveSpeed = pos;
            e->SetIsStatic(1);
            ((CPhysical*)e)->RemoveFromMovingList();
            // The ped position cannot alias the local. Keep the three loads together.
            const CVector* __restrict p = &HoldPedPosition(ped);
            pos = *p;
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

// 0x6c1a40
void CTaskSimpleHoldEntity::ChoosePutDownHeight(CPed* ped) {
    CVector pos = HoldPedPosition(ped) + 0.65f * ped->m_matrix->up;
    pos.z += 0.2f;
    CColPoint colPoint;
    CEntity* hit = nullptr;
    if (ProcessVerticalLine(&pos, pos.z - 1.5f, &colPoint, &hit, true, false, false, true, false, false, nullptr)) {
        if (colPoint.point.z >= PLACEABLE_POS(ped)->z - 0.2f)
            m_nAnimGroupId = 0x53;
        else if (colPoint.point.z >= PLACEABLE_POS(ped)->z - 0.7f)
            m_nAnimGroupId = 0x52;
        else
            m_nAnimGroupId = 0x51;
    } else {
        m_nAnimGroupId = 0x51;
    }

    if (GetTaskType() == 0x135) {
        CTaskSimplePutDownEntity* putDown = (CTaskSimplePutDownEntity*)this;
        if (m_nAnimGroupId == 0x53)
            putDown->m_fPutDownHeightZ = 13.0f / 30.0f;
        else if (m_nAnimGroupId == 0x52)
            putDown->m_fPutDownHeightZ = 11.0f / 30.0f;
        else
            putDown->m_fPutDownHeightZ = 0.6f;
    }
}

// 0x6c1bf0 target: ??_GCTaskComplexGoPickUpEntity@@UAEPAXI@Z

// 0x6c2220
bool CTaskSimpleHoldEntity::MakeAbortable(CPed* ped, int prio, CEvent* ev) {
    if (prio == 1 || prio == 2) {
        if (m_pAnimBlendAssociation) {
            m_pAnimBlendAssociation->blendDelta = -4.0f;
            m_pAnimBlendAssociation->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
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
bool CTaskSimpleHoldEntity::ProcessPed(CPed* ped) {
    if (m_bEntityRequiresProcessing) {
        m_bEntityRequiresProcessing = 0;
        if (GetTaskType() == 0x135 && !m_pEntityToHold && !m_pAnimBlendHierarchy && !m_nAnimGroupId) {
            CTaskSimpleHoldEntity* h;
            if (ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4) &&
                ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4)->GetTaskType() == 0x133 &&
                (h = (CTaskSimpleHoldEntity*)ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4)) != 0 &&
                h->m_pEntityToHold && h->m_nAnimGroupId) {
                m_pEntityToHold = h->m_pEntityToHold;
                m_pEntityToHold->RegisterReference(&m_pEntityToHold);
                *(CVector*)&field_c = *(CVector*)&h->field_c;
                m_nAnimId = 0x13f;
                m_nAnimGroupId = h->m_nAnimGroupId;
                ChoosePutDownHeight(ped);
                h->ReleaseEntity();
            } else
                m_bEntityDropped = 1;
        }
        if (!m_pEntityToHold || m_bEntityDropped) {
            m_bEntityDropped = 1;
        } else {
            m_pEntityToHold->m_flags &= ~1u;
            CEntity* e = m_pEntityToHold;
            if ((e->m_typeStatus & 7) == 4) {
                unsigned f = e->m_flags;
                // fresh masked copy: the original tests the type variable against f (test dl,al)
                unsigned char type = e->m_typeStatus & 7;
                if ((type & f) || (f & 0x40000)) {
                    e->SetIsStatic(0);
                    ((CPhysical*)m_pEntityToHold)->AddToMovingList();
                }
                ((CPhysical*)m_pEntityToHold)->m_physicalFlags |= 0x2000000;
                ((CPhysical*)m_pEntityToHold)->m_restFrames = 0;
            }
            float h = m_pEntityToHold->m_matrix ? atan2(-m_pEntityToHold->m_matrix->up.x, m_pEntityToHold->m_matrix->up.y)
                                                : m_pEntityToHold->m_placement.heading;
            float cur = ped->m_fCurrentRotation;
            m_fRotation = h - cur;
        }
    }
    if (m_bEntityDropped)
        return true;
    if (m_nAnimId != 0xbf || m_pAnimBlendHierarchy) {
        if (!m_pAnimBlendAssociation)
            StartAnim(ped);
        else {
            float blendDelta = m_pAnimBlendAssociation->blendDelta;
            if (blendDelta < 0.0f && !m_bDisallowDroppingOnAnimEnd)
                DropEntity(ped, true);
        }
    }
    if (!m_pEntityToHold)
        return false;
    switch (GetTaskType()) {
        case 0x133: {
            if ((m_nAnimGroupId == 0x51 || m_nAnimGroupId == 0x52 || m_nAnimGroupId == 0x53) &&
                ped->IsPlayer() && ped->GetPad()->ExitVehicleJustDown()) {
                CTask* t = new CTaskSimplePutDownEntity();
                CEventScriptCommand ev(3, t, false);
                ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
            }
            return false;
        }
        case 0x134: {
            CTaskSimplePickUpEntity* pk = (CTaskSimplePickUpEntity*)this;
            if ((!m_pAnimBlendAssociation ||
                 m_pAnimBlendAssociation->currentTime < pk->m_fMovePedUntilAnimProgress) &&
                (pk->bone_offset.x != 0.0f || pk->bone_offset.y != 0.0f)) {
                CVector w;
                MultiplyMatrixWithVector(&w, m_pEntityToHold->GetMatrix(), &pk->bone_offset);
                CMatrixLink* m = ped->m_matrix;
                CVector* pp = m ? &m->pos : (CVector*)&ped->m_placement;
                w.x -= pp->x;
                w.y -= pp->y;
                w.z -= pp->z;
                float fDotProd;
                double fScale;
                fDotProd = ped->m_matrix->right.y * w.y + ped->m_matrix->right.x * w.x + ped->m_matrix->right.z * w.z;
#ifdef GTA_PORT
                // Port: the shift is this frame's displacement, so each frame closed 0.1 / step of the offset: 6 % at
                // 30 fps, 33 % at 165 fps (docs/fps T15). Above 30 fps each frame closes 1 - 0.94^k (k = the frame
                // against a 30 fps frame); at 30 fps or slower the original expression.
                const float k = PortK();
                const double frac = 1.0 - pow(1.0 - 0.1 / (50.0 / 30.0), (double)k);
                fScale = k == 1.0f ? fDotProd * (double)0.1f / gTimeStep : fDotProd * frac;
                ped->m_fAnimMovingShiftLocalX += (float)fScale;
                fDotProd = ped->m_matrix->up.y * w.y + ped->m_matrix->up.x * w.x + ped->m_matrix->up.z * w.z;
                fScale = k == 1.0f ? fDotProd * (double)0.1f / gTimeStep : fDotProd * frac;
                ped->m_fAnimMovingShiftLocalY += (float)fScale;
#else
                fScale = fDotProd * (double)0.1f / gTimeStep; // 0.1f widened to double (0x8a1d10)
                ped->m_fAnimMovingShiftLocalX += (float)fScale;
                fDotProd = ped->m_matrix->up.y * w.y + ped->m_matrix->up.x * w.x + ped->m_matrix->up.z * w.z;
                fScale = fDotProd * (double)0.1f / gTimeStep;
                ped->m_fAnimMovingShiftLocalY += (float)fScale;
#endif
                CVector* pp2 = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                CVector* ep = m_pEntityToHold->m_matrix ? &m_pEntityToHold->m_matrix->pos : (CVector*)&m_pEntityToHold->m_placement;
                CVector d;
                d.x = ep->x - pp2->x;
                d.y = ep->y - pp2->y;
                ped->m_fAimingRotation = atan2(-d.x, d.y);
            }
            return false;
        }
        case 0x135:
            if (ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4) &&
                ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4)->GetTaskType() == 0x133) {
                ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(4)->MakeAbortable(ped, 1, 0);
                return false;
            }
    }
    return false;
}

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
    bool bUpdate = false;
    if (GetTaskType() == 0x134) {
        if (!m_pAnimBlendAssociation)
            return false;
        float currentTime = m_pAnimBlendAssociation->currentTime;
        float until = ((CTaskSimplePickUpEntity*)this)->m_fMovePedUntilAnimProgress;
        if (currentTime < until)
            return false;
        bUpdate = true;
    } else {
        CTaskSimplePutDownEntity* pd = (CTaskSimplePutDownEntity*)this;
        if (GetTaskType() != 0x135 || m_bEntityRequiresProcessing) {
            bUpdate = true;
        } else if (m_pAnimBlendAssociation) {
            float currentTime = m_pAnimBlendAssociation->currentTime;
            float height = pd->m_fPutDownHeightZ;
            if (!(currentTime > height)) // negated form gives the original's test ah,5 / jp
                bUpdate = true;
        }
    }
    if (!bUpdate) {
        if (m_pEntityToHold)
            DropEntity(ped, false);
        return false;
    }
    {
        if (!m_pEntityToHold) {
            MakeAbortable(ped, 1, 0);
            return false;
        }
        m_pEntityToHold->m_flagBits.bit7 = ped->m_flagBits.bit7;
        if (!(ped->m_nThirdPedFlags & 0x400)) {
            m_pEntityToHold->SetPosnV(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
        } else if (m_bBoneFlags & 0x10) {
            CVector v;
            *(CVector*)&v = *(CVector*)&field_c;
            RpHAnimHierarchy* hier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(ped->m_rwObject);
            int animIndex = RpHAnimIDGetIndex(hier, ped->m_apBones[(unsigned char)m_nBoneFrameId]->nodeId);
            RwMatrix* bone = RpHAnimHierarchyGetMatrixArray(hier) + animIndex;
            RwV3dTransformPoints(&v, &v, 1, bone);
            CEntity* h = m_pEntityToHold;
            if (!h->m_matrix) {
                h->AllocateMatrix();
                h->m_placement.UpdateMatrix(h->m_matrix);
            }
            h->m_matrix->UpdateMatrix((CMatrix*)bone);
            m_pEntityToHold->SetPosnV(&v);
        } else {
            CVector v;
            *(CVector*)&v = *(CVector*)&field_c;
            CVector tmp;
            CMatrixLink* pm = ped->m_matrix; // separate load fixes the original's eax/edx order
            v = *Multiply3x3_MV(&tmp, pm, &v);
            RpHAnimHierarchy* hier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(ped->m_rwObject);
            int animIndex = RpHAnimIDGetIndex(hier, ped->m_apBones[(unsigned char)m_nBoneFrameId]->nodeId);
            RwMatrix* bone = RpHAnimHierarchyGetMatrixArray(hier) + animIndex;
            CMatrixLink* mat = ped->m_matrix;
            CVector bp = *(CVector*)&bone->pos;
            v.x = v.x + bp.x;
            v.y = v.y + bp.y;
            v.z = v.z + bp.z;
            CMatrix m(*mat);
            m.RotateZ(m_fRotation);
            CEntity* h = m_pEntityToHold;
            if (!h->m_matrix) {
                h->AllocateMatrix();
                h->m_placement.UpdateMatrix(h->m_matrix);
            }
            *static_cast<CMatrix*>(h->m_matrix) = m;
            m_pEntityToHold->SetPosnV(&v);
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
}

// 0x6c1290 target: ??_GCTaskSimpleFacial@@UAEPAXI@Z

// 0x6c1500 target: ??_GCTaskComplexFacial@@UAEPAXI@Z

// 0x6c15a0 target: ??_GCTaskSimpleHoldEntity@@UAEPAXI@Z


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
void CTaskSimpleShakeFist::StartAnim(CPed* param_2) {
    CTaskSimpleShakeFist* param_1 = this;
    unsigned short* puVar1;
    CAnimBlendAssociation* piVar2;

    piVar2 = CAnimManager::BlendAnimation((void*)param_2->m_rwObject, 0, 0x90, 4.0f);
    this->m_anim = piVar2;
    piVar2->flags = piVar2->flags | 8;
    puVar1 = &this->m_anim->flags;
    *puVar1 = *puVar1 | 4;
    this->m_anim->SetDeleteCallback(CTaskSimpleShakeFist::FinishAnimShakeFistCB, (CTaskSimple*)(intptr_t)param_1);
    return;
}

// 0x6c1b90 target: ??_GCTaskSimplePickUpEntity@@UAEPAXI@Z

// 0x6c1bc0 target: ??_GCTaskSimplePutDownEntity@@UAEPAXI@Z

// The inlined GetMatrix and SetHeading paths in CreateFirstSubTask.
static inline CMatrix& PickUpMatrix(CEntity* entity) {
    if (!entity->m_matrix) {
        entity->AllocateMatrix();
        entity->m_placement.UpdateMatrix(entity->m_matrix);
    }
    return *entity->m_matrix;
}

static inline void SetPickUpHeading(CEntity* entity, float heading) {
    if (entity->m_matrix)
        entity->m_matrix->SetRotateZOnly(heading);
    else
        entity->m_placement.heading = heading;
}

// 0x6c1c20
CTask* CTaskComplexGoPickUpEntity::CreateFirstSubTask(CPed* ped) {
    if (!m_EntityToPickUp)
        return nullptr;

    m_SubTaskStartTimeMs = gTimeMs;
    CVector delta = *PLACEABLE_POS(ped) - *PLACEABLE_POS(m_EntityToPickUp);
    CBaseModelInfo* model = gModelInfos[m_EntityToPickUp->m_modelIndex];
    CColModel& col = *model->m_pColModel;
    const CVector& boundsMax = col.m_vecMax;
    const CVector& boundsMin = col.m_vecMin;
    m_HoldPosition.x = -0.2f;
    m_HoldPosition.y = -boundsMin.y - 0.2f;
    m_HoldPosition.z = -boundsMin.z;

    // The comparisons use single-precision products in the Steam build.
    if (boundsMax.x > (float)(2.0f * boundsMax.y))
        SetPickUpHeading(m_EntityToPickUp, atan2(-delta.x, delta.y));
    else if (boundsMax.y > (float)(2.0f * boundsMax.x))
        SetPickUpHeading(m_EntityToPickUp, atan2(-delta.x, delta.y) - HALF_PI);
    else if (PickUpMatrix(m_EntityToPickUp).at.z < 0.9f)
        SetPickUpHeading(m_EntityToPickUp, m_EntityToPickUp->GetHeading());

    if ((m_EntityToPickUp->m_typeStatus & 7) == 4) {
        ((CPhysical*)m_EntityToPickUp)->m_vecMoveSpeed = CVector(0, 0, 0);
        ((CPhysical*)m_EntityToPickUp)->m_vecTurnSpeed = CVector(0, 0, 0);
        m_EntityToPickUp->SetIsStatic(true);
    }
    CEntity* entity = m_EntityToPickUp;
    RwObject* object = entity->m_rwObject;
    if (object) {
        RwMatrix* frame = &object->parent->modelling;
        CMatrix* matrix = entity->m_matrix;
        if (matrix)
            matrix->UpdateRwMatrix(frame);
        else
            entity->m_placement.UpdateRwMatrix(frame);
    }

    // Keep the named bounds and axes for the x87 operand order in the first dot product.
    const CVector& right = PickUpMatrix(m_EntityToPickUp).right;
    float side = DotProduct(delta, right);
    const CVector& forward = PickUpMatrix(m_EntityToPickUp).up;
    float front = DotProduct(delta, forward);
    if (side > fabs(front)) {
        m_PickUpPosition.x = boundsMax.x + 0.4f;
        m_PickUpPosition.y = 0.0f;
    } else if (side < -fabs(front)) {
        m_PickUpPosition.x = boundsMin.x - 0.4f;
        m_PickUpPosition.y = 0.0f;
    } else if (front > 0.0f) {
        m_PickUpPosition.x = 0.0f;
        m_PickUpPosition.y = boundsMax.y + 0.4f;
    } else {
        m_PickUpPosition.x = 0.0f;
        m_PickUpPosition.y = boundsMin.y - 0.4f;
    }
    m_PickUpPosition.z = boundsMin.z + 1.0f;

    CVector target;
    delta = *MultiplyMatrixWithVector(&target, &PickUpMatrix(m_EntityToPickUp), &m_PickUpPosition);
    return new CTaskComplexGoToPointAndStandStill(4, &delta, 0.2f, 0.0f, 0, 1);
}

// 0x6c1fb0 target: ??_GCTaskSimpleDuck@@UAEPAXI@Z

// 0x6c1fe0
void CTaskSimpleDuck::SetMoveAnim(CPed* ped) {
    if (this->field_1c != 0.0f) {
        CAnimBlendAssociation* e = this->m_MoveAnim;
        if (e != 0) {
            short kind = e->animId;
            if (kind != 0x38 && kind != 0x3a) return;
            this->m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        }
        RwObject* clump = ped->m_rwObject;
        int id = (this->field_1c <= 0.0f) ? 0x39 : 0x3b;
        this->m_MoveAnim = CAnimManager::BlendAnimation(((void*)clump), 0, id, 8.0f);
        this->m_MoveAnim->SetDeleteCallback(CTaskSimpleDuck::DeleteDuckAnimCB, this);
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
            if (e != 0) this->m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            this->m_MoveAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x38, 8.0f);
            this->m_MoveAnim->SetDeleteCallback(CTaskSimpleDuck::DeleteDuckAnimCB, this);
        }
        fv1 = -v20;
    } else {
        CAnimBlendAssociation* e = this->m_MoveAnim;
        if (e == 0 || e->animId == 0x38) {
            if (e != 0) this->m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            this->m_MoveAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x3a, 8.0f);
            this->m_MoveAnim->SetDeleteCallback(CTaskSimpleDuck::DeleteDuckAnimCB, this);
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
        m_DuckAnim->SetDeleteCallback(CTaskSimpleDuck::DeleteDuckAnimCB, this);
    }
    return CTaskSimpleDuck::ProcessPed(p);
}


// The pick-up and put-down tasks: the hold-entity constructor of the same argument shape, then the
// float at +0x3c (and, for the pick-up, the offset at +0x40 cleared).
// 0x6bf9a0 target: ??0CTaskSimplePickUpEntity@@QAE@PAVCEntity@@PAUCVector@@DDHHM@Z
CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity* e, CVector* offset, char bone, char flags, int animId, int animGroup, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, animId, animGroup, false),
      m_fMovePedUntilAnimProgress(f), bone_offset(0.0f, 0.0f, 0.0f) {
}

// 0x6bfa10 target: ??0CTaskSimplePickUpEntity@@QAE@PAVCEntity@@PAUCVector@@DDPBD2HM@Z
CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity* e, CVector* offset, char bone, char flags, const char* anim, const char* block, int animFlags, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, anim, block, animFlags),
      m_fMovePedUntilAnimProgress(f), bone_offset(0.0f, 0.0f, 0.0f) {
}

// 0x6bfa60 target: ??0CTaskSimplePickUpEntity@@QAE@PAVCEntity@@PAUCVector@@DDPAVCAnimBlock@@PAVCAnimBlendHierarchy@@HM@Z
CTaskSimplePickUpEntity::CTaskSimplePickUpEntity(CEntity* e, CVector* offset, char bone, char flags, CAnimBlock* block, CAnimBlendHierarchy* anim, int animFlags, float f)
    : CTaskSimpleHoldEntity(e, offset, bone, flags, block, anim, animFlags),
      m_fMovePedUntilAnimProgress(f), bone_offset(0.0f, 0.0f, 0.0f) {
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
    // the move command (a CVector2D, assigned with its inline operator=) is stored through a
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
void CTaskSimpleDuck::DeleteDuckAnimCB(CAnimBlendAssociation* param_1, void* data) {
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
        this->m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        this->m_anim = nullptr;
    }
    return 1;
}

// 0x6c0630
void CTaskSimpleDuck::AbortBecauseOfOtherDuck(CPed* unused0) {
    if (this->m_DuckAnim != 0) {
        this->m_DuckAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        this->m_DuckAnim = 0;
    }
    if (((intptr_t)this->m_MoveAnim) != 0) {
        this->m_MoveAnim->blendDelta = -8.0f;
        this->m_MoveAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        this->m_MoveAnim = 0;
    }
    this->m_duckFlags[0] = 1;
    this->m_duckFlags[2] = 1; // +0x1a
    return;
}


// 0x6c0680
// Partial reconstruction. Unwritten call paths stop at their original addresses.
CTaskSimpleDuck* CTaskSimpleDuck::RestartTask(CPed* param_2) {
    CTaskSimpleDuck* param_1 = this;
    short sVar1;

    if (this->m_duckFlags[2] != '\0') {
        param_2->m_nPedFlags = param_2->m_nPedFlags | 0x4000000;
        this->m_duckFlags[2] = 0;
    }
    this->m_StartTime = gTimeMs;
    if (this->m_ShotWhizzingCounter > -1) {
        float spread = (float)((rand() & 0xffff) * 3.0517578125e-05); // rand() / 32768 in [0, 2)
        sVar1 = (short)(int)(spread * -1500.0);
        this->m_ShotWhizzingCounter = 1000 - sVar1;
    }
    return param_1;
}
