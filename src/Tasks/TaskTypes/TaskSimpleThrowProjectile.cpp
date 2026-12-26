// 0x63f260-0x63f423: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Vector.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Weapon.h"
#include "Fx.h"
#include "Timer.h"
#include "RwHelpers.h"
#include "TaskSimpleThrowProjectile.h"

int RpHAnimIDGetIndex(void* hier, int tag);                                        // 0x7f99a0
RwMatrix* RpHAnimHierarchyGetMatrixArray(void* h);                                 // 0x7f9920 bone matrices
void RwV3dTransformPoints(CVector* out, const CVector* in, int n, RwMatrix_fx* m); // 0x8225a0
static inline CVector* EntityPos(void* e) {
    CPlaceable* p = (CPlaceable*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}


// 0x63f260
CTaskSimpleThrowProjectile::CTaskSimpleThrowProjectile(CEntity* target, CVector pos)
    : CTaskSimple(), m_bIsFinished(false), field_9(false), m_bButtonReleased(false), m_Anim(0), m_TargetEntity(target),
      m_TargetPos(pos) {
    if (m_TargetEntity)
        m_TargetEntity->RegisterReference(&m_TargetEntity);
    m_ButtonCounter = gTimeMs;
}

// 0x63f300
int CTaskSimpleThrowProjectile::GetTaskType() { return 1018; }

// 0x63f310
CTaskSimpleThrowProjectile::~CTaskSimpleThrowProjectile() {
    if (m_Anim) {
        m_Anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        m_Anim = 0;
    }
    if (m_TargetEntity) {
        m_TargetEntity->CleanUpOldReference(&m_TargetEntity);
        return;
    }
}

// 0x63f390
bool CTaskSimpleThrowProjectile::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2) {
        if (m_Anim) {
            m_Anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            m_Anim->blendDelta = -1000.0f;
            m_Anim = 0;
        }
        return true;
    }
    if (c) {
        CEvent* o = c;
        int r = c->GetEventType();
        if (r == 9 && ((((CEventDamage*)o)->response.field_8 && ((CEventDamage*)o)->m_bAddToEventGroup) || ((CEventDamage*)o)->m_bFallDown)) {
            if (m_Anim) {
                m_Anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                m_Anim->blendDelta = -4.0f;
                m_Anim = 0;
            }
            m_bIsFinished = 1;
        }
    }
    return true;
}

// merged from Tasks/TaskTypes/TaskSimpleThrowProjectile.cpp (a fragment of the old unit at 0x63f430; objmap ties it to this object)
// 0x63f4b0
void ThrowAnimFinishCB(CAnimBlendAssociation* a0, void* data) {
    CTaskSimpleThrowProjectile* p1 = (CTaskSimpleThrowProjectile*)data;
    // Zero from a one-member aggregate: keeps it in ECX for the store and the compare (needed to match; see
    // "Zero in a register" in docs/matching-patterns.md).
    struct { CAnimBlendAssociation* v; } zero = {};
    p1->m_Anim = zero.v;
    if (!p1->field_9) {
        p1->field_9 = 1;
    } else {
        p1->m_bIsFinished = 1;
    }
}

// 0x63f430 target: ?ControlThrow@CTaskSimpleThrowProjectile@@QAEXDPAVCEntity@@PAUCVector@@@Z
// Original returns bool in al (header says void). Layout from asm: +0x8 done, +0xa set-once, +0x10 ref slot, +0x14 vec, +0x20 time.
void CTaskSimpleThrowProjectile::ControlThrow(char a, CEntity* b, CVector* c) {
    if (m_bIsFinished) {
        return;
    }
    if (a && !m_bButtonReleased) {
        this->m_ButtonCounter = gTimeMs - this->m_ButtonCounter;
        m_bButtonReleased = 1;
    }
    if (b) {
        CEntity** slot = &m_TargetEntity;
        if (b != *slot) {
            if (*slot) {
                (*slot)->CleanUpOldReference(slot);
            }
            *slot = b;
            b->RegisterReference(slot);
        }
    }
    if (c) {
        this->m_TargetPos = *c;
    }
}

// 0x64c2b0
bool CTaskSimpleThrowProjectile::ProcessPed(CPed* p) {
    CPed* ped = p;
    CWeaponInfo* wi = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1);
    if (m_bIsFinished || !((wi->flags >> 8) & 1))
        return true;
    if (!m_Anim) {
        StartThrowAnim(ped);
        return false;
    }
    int id = m_Anim->animId;
    if (id != 0xe5 && id != 0xe6)
        return false;
    float release = wi->m_fAnimLoopFire;
    if (id == 0xe6)
        release = wi->m_fAnimLoop2Fire;
    // the release point lies in the frame this step covers
    if (!(release < m_Anim->currentTime) || !(m_Anim->currentTime - m_Anim->timeStep <= release))
        return false;
    if (!(m_Anim->flags & 1))
        return false;
    if (ped->IsPlayer()) {
        if (!m_bButtonReleased)
            m_ButtonCounter = gTimeMs - m_ButtonCounter;
        if (m_ButtonCounter > 0x215)
            m_ButtonCounter = 0x215;
        ped->m_playerData->m_fAttackButtonCounter = (float)(m_ButtonCounter * 50.0 / 1000.0);
    }
    if (m_TargetEntity)
        m_TargetPos = *EntityPos(m_TargetEntity);
    CVector v;
    v.x = wi->m_vecFireOffset.x;
    v.y = wi->m_vecFireOffset.y;
    v.z = wi->m_vecFireOffset.z;
    void* hier = GetAnimHierarchyFromSkinClump(ped->m_rwObject);
    int bone = RpHAnimIDGetIndex(hier, ped->m_apBones[6]->nodeId);
    RwV3dTransformPoints(&v, &v, 1, &RpHAnimHierarchyGetMatrixArray(hier)[bone]);
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    CWeapon* w = &ped->m_weapons[ped->m_currentWeaponSlot];
    w->Fire(ped, &v, &v, 0, VectorsDiffer(&m_TargetPos, &zero) ? &m_TargetPos : 0, 0);
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x645e50 target: ??_GCTaskSimpleThrowProjectile@@UAEPAXI@Z
