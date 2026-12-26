// 0x63d997-0x63eff0: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "AnimManager.h"
#include "tasks/TaskSimpleClasses.h"
#include "Entity.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Vector2D.h"
#include "Weapon.h"
#include "AnimBlendAssoc.h"
#include "Pad.h"
#include "PlayerPed.h"
#include "Camera.h"
#include "IkMgr.h"
#include <math.h>
#include "TaskSimpleUseGun.h"
// Drafts (0x63dd30, 0x63df70, 0x63e8d0): structure from ./decomp and the asm, not matched yet.
// Callee conventions are guessed from the call sites; the names are placeholders.
float gUseGunReqPistolWhipRange = 1.0f; // 0x94673c
float gUseGunReqPistolWhipAngleTan = 0.5773f; // 0x946740
float gArmIkAimRate = 0.5f; // 0x946744 ARM_IK_AIM_RATE
int gArmIkAimBlendTime = 250; // 0x946748 ARM_IK_AIM_BLEND_TIME
void* __fastcall GetTaskUseGun(void* self, int);                             // 0x61d310
void* __fastcall GetSimplestActiveTask(void* self, int);                             // 0x6adb90
void __fastcall SetCurrentTime(void* self, int, float v);                     // 0x4d8c70
unsigned short gBranchDraft_946804 = 250; // 0x946804

static inline bool WeaponFlag(const CWeaponInfo* wi, int bit) { return (wi->flags >> bit) & 1; }
static inline bool IkFlag(const CPedIK* ik, int bit) { return ((ik->m_flags >> bit) & 1) != 0; }
static inline void IkSetFlag(CPedIK* ik, unsigned f) { ik->m_flags |= f; }
static inline void IkClearFlag(CPedIK* ik, unsigned f) { ik->m_flags &= ~f; }
static inline float MathAbs(float f) { return fabsf(f); }
static inline float MathMax(float v1, float v2) { if (v1 > v2) return v1; else return v2; }
static inline float MathMin(float v1, float v2) { if (v1 < v2) return v1; else return v2; }
#define FIGHT_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define FIGHT_MIN(a, b) (((a) < (b)) ? (a) : (b))


// 0x63d9a0
CTaskSimpleUseGun::CTaskSimpleUseGun(CEntity* target, CVector v, char a, short b, char c) {
    m_IsFinished = 0;
    m_IsInControl = 1;
    m_HasMoveControl = 0;
    m_HasFiredGun = 0;
    field_c = 0;
    field_d = 0;
    field_e = 0;
    field_f = a;
    m_nLastCommand = -1;
    // The shared header splits the CVector2D at +0x14 into two floats; the
    // CVector2D assignment gives the original store order.
    CVector2D& mv = *(CVector2D*)&field_14;
    mv.x = 0.0f;
    mv.y = 0.0f;
    field_1c = target;
    if (field_1c) {
        field_1c->RegisterReference((CEntity**)&field_1c);
    }
    field_20 = v;
    field_2c = 0;
    weapon_info = 0;
    field_34 = b;
    field_3a = 0;
    field_36 = 0;
    field_38 = 0xff;
    field_39 = 0;
    field_3b = c;
}

// 0x63da50
int CTaskSimpleUseGun::GetTaskType() { return 1017; }

// 0x63da60
CTaskSimpleUseGun::~CTaskSimpleUseGun() {
    if (field_1c) {
        field_1c->CleanUpOldReference(&field_1c);
    }
    if (field_2c) {
        field_2c->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        return;
    }
}

// 0x63db60
bool CTaskSimpleUseGun::ControlGun(CPed* ped, CEntity* target, char mode) {
    m_IsInControl = 1;
    if (target != field_1c) {
        if (field_1c) {
            field_1c->CleanUpOldReference(&field_1c);
        }
        field_1c = target;
        if (target) {
            field_1c->RegisterReference(&field_1c);
        }
        AbortIK(ped);
        field_39 = 0;
        field_3a = 0;
    }
    if (mode > field_f) {
        field_f = mode;
    }
    return true;
}

// 0x63dad0
void CTaskSimpleUseGun::AbortIK(CPed* ped) {
    if (field_39) {
        if (gIkMgr.HasChain(0, ped))
            gIkMgr.AbortPointArm(0, ped, 250);
        if (gIkMgr.HasChain(1, ped))
            gIkMgr.AbortPointArm(1, ped, 250);
        field_39 = 0;
    }
    if (field_3a) {
        if (gIkMgr.IsLooking(ped))
            gIkMgr.AbortLookAt(ped, 250);
        field_3a = 0;
    }
    ped->m_pedIK.m_flags &= ~0x10u;
}

// 0x63dbc0
bool CTaskSimpleUseGun::PlayerPassiveControlGun() {
    m_IsInControl = 1;
    if (m_nLastCommand < 2) {
        if (field_f < 2) {
            field_f = 6;
            return true;
        }
        return false;
    }
    return false;
}

// 0x63dbe0
bool CTaskSimpleUseGun::ControlGunMove(CVector2D* pMoveVec) {
    float maxAccel = (float)(gTimeStep * 0.07000000029802322);
    float diff = pMoveVec->y - field_18;
    if (diff > maxAccel)
        field_18 = field_18 + maxAccel;
    else if (diff < -maxAccel)
        field_18 -= maxAccel;
    else
        field_18 = pMoveVec->y;
    diff = pMoveVec->x - field_14;
    if (diff > maxAccel)
        field_14 += maxAccel;
    else if (diff < -maxAccel)
        field_14 -= maxAccel;
    else
        field_14 = pMoveVec->x;
    m_HasMoveControl = 1;
    return true;
}

// 0x63dc90
void CTaskSimpleUseGun::StartCountDown(unsigned char frames, bool limit) {
    if (limit) {
        unsigned char count = field_38 < frames ? field_38 : frames;
        field_38 = count;
        m_HasFiredGun = 0;
    } else {
        field_38 = frames;
        m_HasFiredGun = 0;
    }
}

// 0x63efa0
void UseGunAnimFinishCB(CAnimBlendAssociation* param_1, void* task) {
    CTaskSimpleUseGun* param_2 = (CTaskSimpleUseGun*)task;
    if (((param_2->field_36 > 0) &&
         ((param_1->animId == 0xe2 || (param_1->animId == 0xe3)) &&
           (param_2->m_nLastCommand == '\x04'))) &&
        (param_2->field_f < '\x06')) {
        param_2->field_f = 4;
    }
    if (param_2->field_2c == param_1) {
        param_2->field_2c = 0;
    }
    return;
}


// Field offsets follow the original object layout.
// 0x63dcc0
void CTaskSimpleUseGun::ClearAnim(CPed* ped) {
    if (field_2c && field_2c->blendAmount > 0.0f && field_2c->blendDelta >= 0.0f)
        field_2c->blendDelta = -8.0f;
    if (field_2c)
        field_2c->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
    field_2c = 0;
    if (m_nLastCommand < 6)
        m_nLastCommand = 0;
    AbortIK(ped);
}

// the entity's reference point: its +0x14 sub-object (+0x30) or the entity itself (+4)
static CVector* DraftEntityPoint(CEntity* e) {
    CMatrixLink* q = e->m_matrix;
    return q ? &q->pos : e->m_placement.GetPos();
}

// 0x63dd30
bool CTaskSimpleUseGun::RequirePistolWhip(CPed* ped, CEntity* target) {
    CPed* pTestPed = NULL;
    CEntity** ppClosePeds = ped->m_intelligence->m_pedScanner.m_apEntities;
    int i = 0;
    if (target && (target->m_typeStatus & 7) == 3) {
        pTestPed = (CPed*)target;
        i = 0xf;
    }
    CTaskSimpleUseGun* pTask = (CTaskSimpleUseGun*)ped->m_intelligence->GetTaskUseGun();
    if (pTask && pTask->m_nLastCommand == 5)
        return false;
    for (; i < 0x10; i++) {
        if (pTestPed == NULL)
            pTestPed = (CPed*)ppClosePeds[i];
        if (pTestPed) {
            CVector vecHeadPos;
            pTestPed->GetBonePosition(&vecHeadPos, 5, false);
            if (pTestPed->IsAlive() &&
                (double)vecHeadPos.z > ped->GetPosition()->z &&
                (double)vecHeadPos.z < ped->GetPosition()->z + 1.5) {
                if (!(pTestPed->m_nThirdPedFlags & 0x100000) ||
                    ped->m_intelligence->m_TaskMgr.GetSimplestActiveTask()->GetTaskType() == 0xcd) {
                    CMatrix* mat = ped->m_matrix;
                    float fFwd = DotProduct(*DraftEntityPoint((CEntity*)pTestPed) - *ped->GetPosition(), mat->up);
                    if (fFwd > 0.0f &&
                        (*DraftEntityPoint((CEntity*)pTestPed) - *ped->GetPosition()).Magnitude2D() < gUseGunReqPistolWhipRange) {
                        float fRight = DotProduct(*DraftEntityPoint((CEntity*)pTestPed) - *ped->GetPosition(), mat->right);
                        if (fabsf(fRight) / fFwd < gUseGunReqPistolWhipAngleTan)
                            return true;
                    }
                }
            }
        }
        pTestPed = NULL;
    }
    return false;
}

// 0x63df70
void CTaskSimpleUseGun::SetMoveAnim(CPed* ped) {
    float fMoveLength, fRealMoveLength;
    CAnimBlendAssociation* pAnimStance = GetAssociation(ped->m_rwObject, 0x31);
    CAnimBlendAssociation* pAnimFwd = GetAssociation(ped->m_rwObject, 0x32);
    CAnimBlendAssociation* pAnimLeft = GetAssociation(ped->m_rwObject, 0x33);
    CAnimBlendAssociation* pAnimBack = GetAssociation(ped->m_rwObject, 0x34);
    CAnimBlendAssociation* pAnimRight = GetAssociation(ped->m_rwObject, 0x35);
    if (ped->m_nPedFlags & 0x4000000) {
        CTaskSimpleDuck* duck = (CTaskSimpleDuck*)ped->m_intelligence->GetTaskDuck(1);
        if (duck && (m_nLastCommand == 2 || m_nLastCommand == 3 || m_nLastCommand == 4))
            duck->ForceStopMove();
        field_14 = 0.0f;
        field_18 = 0.0f;
        m_HasMoveControl = 0;
        return;
    }
    if (m_HasMoveControl && (m_nLastCommand != 2 || WeaponFlag(this->weapon_info, 5))) {
        fMoveLength = MathAbs(field_18) + MathAbs(field_14);
        fRealMoveLength = sqrt(field_18 * field_18 + field_14 * field_14);
    } else {
        fMoveLength = 0.0f;
        fRealMoveLength = 0.0f;
    }
    float fBlendAmountForMovement = 1.0f;
    if (fMoveLength < 0.1f) {
        if (WeaponFlag(this->weapon_info, 1)) {
            ped->SetMoveState(1);
            if ((ped->m_pedType >= 7 && ped->m_pedType <= 0xf) || ped->m_pedType == 6)
                pAnimStance = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0xbe, 4.0f);
            else
                pAnimStance = CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 8.0f);
        } else {
            pAnimStance = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x31, 8.0f);
        }
        if (pAnimFwd) pAnimFwd->flags &= 0xfffe;
        if (pAnimLeft) pAnimLeft->flags = pAnimLeft->flags & 0xfffe;
        if (pAnimBack) pAnimBack->flags &= 0xfffe;
        if (pAnimRight) pAnimRight->flags &= 0xfffe;
        if (pAnimStance && pAnimStance->blendAmount > (float)0.95f) {
            if (pAnimFwd) pAnimFwd->SetCurrentTime(0.0f);
            if (pAnimLeft) pAnimLeft->SetCurrentTime(0.0f);
            if (pAnimBack) pAnimBack->SetCurrentTime(0.0f);
            if (pAnimRight) pAnimRight->SetCurrentTime(0.0f);
        }
        field_14 = 0.0f;
        field_18 = 0.0f;
        m_HasMoveControl = 0;
        return;
    } else if (WeaponFlag(this->weapon_info, 1)) {
        if (field_14 > 0.75f)
            pAnimStance = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x35, 8.0f);
        else if (field_14 < -0.75f)
            pAnimStance = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x33, 8.0f);
        else if (field_18 > 0.0f)
            pAnimStance = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x34, 8.0f);
        else
            pAnimStance = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x32, 8.0f);
        pAnimStance->flags |= 1;
        ped->SetMoveState(0);
        return;
    }
    if (pAnimStance) {
        if (pAnimStance->blendDelta >= 0.0f) {
            pAnimStance->blendDelta = 0.0f;
            pAnimStance->blendAmount = MathMax(0.0f, pAnimStance->blendAmount + -8.0f * gTimeStep / 50.0f);
        }
        fBlendAmountForMovement = 1.0f -
            FIGHT_MAX(0.0f, FIGHT_MIN(1.0f, pAnimStance->blendAmount + pAnimStance->blendDelta * gTimeStep / 50.0f));
    }
    float fBlendX = (fBlendAmountForMovement * field_14) / fMoveLength;
    float fBlendY = (fBlendAmountForMovement * field_18) / fMoveLength;
    if (fBlendX > 0.0f) {
        if (pAnimLeft) {
            pAnimLeft->blendAmount = 0.0f;
            pAnimLeft->blendDelta = 0.0f;
        }
        if (!pAnimRight)
            pAnimRight = CAnimManager::AddAnimation(ped->m_rwObject, 0, 0x35);
        pAnimRight->blendAmount = fBlendX;
        pAnimRight->blendDelta = 0.0f;
        pAnimRight->speed = fRealMoveLength * this->weapon_info->m_fMoveSpeed;
        pAnimRight->flags |= 1;
    } else if (fBlendX < 0.0f) {
        if (pAnimRight) {
            pAnimRight->blendAmount = 0.0f;
            pAnimRight->blendDelta = 0.0f;
        }
        if (!pAnimLeft)
            pAnimLeft = CAnimManager::AddAnimation(ped->m_rwObject, 0, 0x33);
        pAnimLeft->blendAmount = -fBlendX;
        pAnimLeft->blendDelta = 0.0f;
        pAnimLeft->speed = fRealMoveLength * this->weapon_info->m_fMoveSpeed;
        pAnimLeft->flags |= 1;
    }
    if (fBlendY < 0.0f) {
        if (pAnimBack) {
            pAnimBack->blendAmount = 0.0f;
            pAnimBack->blendDelta = 0.0f;
        }
        if (!pAnimFwd)
            pAnimFwd = CAnimManager::AddAnimation(ped->m_rwObject, 0, 0x32);
        pAnimFwd->blendAmount = -fBlendY;
        pAnimFwd->blendDelta = 0.0f;
        pAnimFwd->speed = fRealMoveLength * this->weapon_info->m_fMoveSpeed;
        pAnimFwd->flags |= 1;
    } else if (fBlendY > 0.0f) {
        if (pAnimFwd) {
            pAnimFwd->blendAmount = 0.0f;
            pAnimFwd->blendDelta = 0.0f;
        }
        if (!pAnimBack)
            pAnimBack = CAnimManager::AddAnimation(ped->m_rwObject, 0, 0x34);
        pAnimBack->blendAmount = fBlendY;
        pAnimBack->blendDelta = 0.0f;
        pAnimBack->speed = fRealMoveLength * this->weapon_info->m_fMoveSpeed;
        pAnimBack->flags |= 1;
    }
    if (m_nLastCommand == 1 && field_2c && field_2c->blendAmount > 0.0f &&
        field_2c->blendDelta >= 0.0f && !WeaponFlag(this->weapon_info, 4)) {
        field_2c->blendDelta = -4.0f;
        m_HasMoveControl = 0;
        return;
    }
    m_HasMoveControl = 0;
}
static inline float DraftLoopStart(CWeaponInfo* w, bool duck) { return duck ? w->m_fAnimLoop2Start : w->m_fAnimLoopStart; }
static inline float DraftLoopEnd(CWeaponInfo* w, bool duck) { return duck ? w->m_fAnimLoop2End : w->m_fAnimLoopEnd; }
// 0x63e4a0
void CTaskSimpleUseGun::RemoveStanceAnims(CPed* pPed, float unused0_f) {
    if (field_2c && !(field_2c->flags & 1) && field_2c->currentTime < field_2c->hier->totalTime) {
        if (weapon_info && DraftLoopStart(weapon_info, false) == field_2c->currentTime)
            field_2c->SetCurrentTime(DraftLoopEnd(weapon_info, false));
        field_2c->flags |= 1;
    }
    bool bFoundAnim = false;
    CAnimBlendAssociation* pAnim = GetAssociation(pPed->m_rwObject, 0x31);
    if (pAnim) {
        pAnim->flags |= 4;
        bFoundAnim = true;
    }
    pAnim = GetAssociation(pPed->m_rwObject, 0x32);
    if (pAnim) {
        pAnim->flags |= 4;
        bFoundAnim = true;
    }
    pAnim = GetAssociation(pPed->m_rwObject, 0x33);
    if (pAnim) {
        pAnim->flags |= 4;
        bFoundAnim = true;
    }
    pAnim = GetAssociation(pPed->m_rwObject, 0x34);
    if (pAnim) {
        pAnim->flags |= 4;
        bFoundAnim = true;
    }
    pAnim = GetAssociation(pPed->m_rwObject, 0x35);
    if (pAnim) {
        pAnim->flags |= 4;
        bFoundAnim = true;
    }
    pPed->SetMoveState(1);
    pPed->m_nSwimmingMoveState = 1;
    if (bFoundAnim) {
        CPad* pPad;
        if (pPed->IsPlayer() && (pPad = pPed->GetPad()) != NULL &&
            (pPad->GetPedWalkUpDown() > 50.0 ||
             pPad->GetPedWalkUpDown() < -50.0 ||
             pPad->GetPedWalkLeftRight() > 50.0 ||
             pPad->GetPedWalkLeftRight() < -50.0)) {
            CAnimManager::BlendAnimation(pPed->m_rwObject, pPed->m_animGroup, 0, 8.0f)->flags |= 1;
            pPed->SetMoveState(4);
            pPed->m_nSwimmingMoveState = 4;
            if (pPed->m_playerData)
                pPed->m_playerData->m_fMoveBlendRatio = 1.0f;
        } else {
            CAnimManager::BlendAnimation(pPed->m_rwObject, pPed->m_animGroup, 3, 8.0f)->flags |= 1;
            if (field_f == 6 && pPed->m_animGroup != 0x39 && pPed->m_animGroup != 0x3a &&
                pPed->m_animGroup != 0x3b)
                CAnimManager::BlendAnimation(pPed->m_rwObject, 0, 0x36, 8.0f);
        }
    }
}

// 0x63e6f0
void CTaskSimpleUseGun::FireGun(CPed* ped, int hand) {
    CVector vecShotPos(0.0f, 0.0f, 0.0f);
    CVector vecBarrelPos = weapon_info->m_vecFireOffset;
    if (!(ped->m_nThirdPedFlags & 0x400)) {
        vecShotPos = *DraftEntityPoint((CEntity*)ped);
        vecShotPos.z += 0.7;
        vecBarrelPos = vecShotPos;            if ((ped->m_pedIK.m_flags >> 2 & 1) != 0)
            ped->m_pedIK.m_flags |= 1;
    } else {
        if ((char)hand != 0) {
            ped->GetBonePosition(&vecShotPos, 0x22, false);
            vecShotPos.z += vecBarrelPos.z + 0.15;
            ped->GetTransformedBonePosition(&vecBarrelPos, 0x22, false);            if ((ped->m_pedIK.m_flags >> 2 & 1) != 0) {
                if (gIkMgr.IsFacingTarget(ped, 2))
                    ped->m_pedIK.m_flags |= 1;
                else
                    ped->m_pedIK.m_flags &= ~1u;
            }
        } else {
            ped->GetBonePosition(&vecShotPos, 0x18, false);
            vecShotPos.z += vecBarrelPos.z + 0.15;
            ped->GetTransformedBonePosition(&vecBarrelPos, 0x18, false);            if ((ped->m_pedIK.m_flags >> 2 & 1) != 0) {
                if (gIkMgr.IsFacingTarget(ped, 1))
                    ped->m_pedIK.m_flags |= 1;
                else
                    ped->m_pedIK.m_flags &= ~1u;
            }
        }
    }
    if (field_20.x != 0.0f && field_20.y != 0.0f)
        ped->m_weapons[ped->m_currentWeaponSlot].Fire(ped, &vecShotPos, &vecBarrelPos, field_1c, &field_20, 0);
    else
        ped->m_weapons[ped->m_currentWeaponSlot].Fire(ped, &vecShotPos, &vecBarrelPos, field_1c, 0, 0);
    if (ped->m_weapons[ped->m_currentWeaponSlot].state == 1)
        ped->DoGunFlash(gBranchDraft_946804, (char)hand);
}

// shared tail of the use-gun update (the decomp's LAB_0063ef4d)
static void DraftUseGunTail(CTaskSimpleUseGun* self, CPed* p) {
    if (((self->weapon_info->flags >> 0xb) & 1) &&
        (p->m_nThirdPedFlags & 0x20000) && gIkMgr.HasChain(1, p))
        gIkMgr.AbortPointArm(1, p, 0xfa);
}

// Arm IK flags, target bone, LookAt "TaskUseGun"
// 0x63e8d0
void CTaskSimpleUseGun::AimGun(CPed* ped) {
    float armIKAimRate = gArmIkAimRate;
    int armIKBlendTime = gArmIkAimBlendTime;
    if (this->field_3b != 0) {
        armIKAimRate = 1.0f;
        armIKBlendTime = 0;
        this->field_3b = 0;
    }
    if (!(ped->m_nPedFlags & 0x4000000) && WeaponFlag(this->weapon_info, 1)) {
        IkSetFlag(&ped->m_pedIK, 4);
        IkClearFlag(&ped->m_pedIK, 0x10);
    } else {
        if (!IkFlag(&ped->m_pedIK, 4))
            AbortIK(ped);
        IkClearFlag(&ped->m_pedIK, 4);
        IkSetFlag(&ped->m_pedIK, 0x10);
    }
    if (field_1c) {
        CVector posn;
        if ((field_1c->m_typeStatus & 7) == 3) {
            CPlayerPedData* pd = ped->m_playerData;
            if (pd) {
                posn = *(CVector*)pd->m_vecTargetBoneOffset;
                ((CPed*)field_1c)->GetTransformedBonePosition(&posn, (int)pd->m_nTargetBone, false);
            } else {
                ((CPed*)field_1c)->GetBonePosition(&posn, 3, false);
            }
        } else {
            posn = *DraftEntityPoint(field_1c);
        }
        if (!ped->IsPlayer())
            ped->Say(0xdc, 0, 1.0f, 0, 0, 0);
        if (IkFlag(&ped->m_pedIK, 2)) {
            if (this->field_39 == 0 || this->field_3a == 0) {
                int who = -1;
                if ((field_1c->m_typeStatus & 7) == 3) {
                    if (ped->IsPlayer())
                        who = ped->m_playerData->m_nTargetBone;
                    else
                        who = 3;
                }
                if (this->field_3a == 0 && 0.9800000190734863 < this->field_2c->blendAmount) {
                    gIkMgr.LookAt("TaskUseGun", ped, field_1c, 0x98967f, who, 0, 1, 0.25f, 0xfa, 3, 0);
                    this->field_3a = 1;
                }
                if (this->field_39 == 0) {
                    gIkMgr.PointArm("CTaskSimpleUseGun", 0, ped, field_1c, who, 0, armIKAimRate, armIKBlendTime, 100.0f);
                    if (WeaponFlag(this->weapon_info, 0xb) && !(ped->m_nThirdPedFlags & 0x20000))
                        gIkMgr.PointArm("CTaskSimpleUseGun", 1, ped, field_1c, who, 0, armIKAimRate, armIKBlendTime, 100.0f);
                    this->field_39 = 1;
                }
            }
            ped->m_pedIK.RotateTorsoForArm(DraftEntityPoint(field_1c));
        } else {
            ped->m_pedIK.PointGunAtPosition(&posn, this->field_2c->blendAmount);
        }
    } else if (IkFlag(&ped->m_pedIK, 2)) {
        if (ped->m_playerData != 0 && (ped->m_playerData->m_nPlayerFlags & 8) &&
            this->field_20.x == 0.0f && this->field_20.y == 0.0f &&
            (gCamera.m_cams[0].GetMode() == 0x35 || gCamera.m_cams[0].GetMode() == 0x41)) {
            CVector start, end;
            gCamera.Find3rdPersonCamTargetVector(20.0f, *DraftEntityPoint((CEntity*)ped) + CVector(0.0f, 0.0f, 0.7f), &start.x, &end.x);
            if (0.9800000190734863 < this->field_2c->blendAmount) {
                gIkMgr.LookAt("TaskUseGun", ped, 0, 0x98967f, -1, &end, 1, 0.25f, 0xfa, 3, 0);
                this->field_3a = 1;
            }
            gIkMgr.PointArm("CTaskSimpleUseGun", 0, ped, 0, -1, &end, armIKAimRate, armIKBlendTime, 100.0f);
            if (WeaponFlag(this->weapon_info, 0xb) && !(ped->m_nThirdPedFlags & 0x20000))
                gIkMgr.PointArm("CTaskSimpleUseGun", 1, ped, 0, -1, &end, armIKAimRate, armIKBlendTime, 100.0f);
            this->field_39 = 1;
            ped->m_pedIK.RotateTorsoForArm(&end);
        } else if (this->field_39 != 0 && this->field_3a != 0) {
            // both IK chains already run
        } else if (this->field_20.x != 0.0f && this->field_20.y != 0.0f) {
            if (0.9800000190734863 < this->field_2c->blendAmount)
                gIkMgr.LookAt("TaskUseGun", ped, 0, 0x98967f, -1, &this->field_20, 1, 0.25f, 0xfa, 3, 0);
            gIkMgr.PointArm("CTaskSimpleUseGun", 0, ped, 0, -1, &this->field_20, armIKAimRate, armIKBlendTime, 100.0f);
            if (WeaponFlag(this->weapon_info, 0xb) && !(ped->m_nThirdPedFlags & 0x20000))
                gIkMgr.PointArm("CTaskSimpleUseGun", 1, ped, 0, -1, &this->field_20, armIKAimRate, armIKBlendTime, 100.0f);
            this->field_39 = 1;
        } else {
            CVector offset;
            offset.x = 0.0f;
            offset.y = 2.0f;
            offset.z = 0.0f;
            if (0.9800000190734863 < this->field_2c->blendAmount && this->field_3a == 0) {
                gIkMgr.LookAt("TaskUseGun", ped, (CEntity*)ped, 0x98967f, 0x16, &offset, 1, 0.25f, 0xfa, 3, 0);
                this->field_3a = 1;
            }
            gIkMgr.PointArm("CTaskSimpleUseGun", 0, ped, ped, 0x16, &offset, armIKAimRate, armIKBlendTime, 100.0f);
            if (WeaponFlag(this->weapon_info, 0xb) && !(ped->m_nThirdPedFlags & 0x20000))
                gIkMgr.PointArm("CTaskSimpleUseGun", 1, ped, ped, 0x16, &offset, armIKAimRate, armIKBlendTime, 100.0f);
            this->field_39 = 1;
        }
    } else if (this->field_20.x != 0.0f && this->field_20.y != 0.0f) {
        ped->m_pedIK.PointGunAtPosition(&this->field_20, this->field_2c->blendAmount);
    } else if (ped->IsPlayer()) {
        ped->m_pedIK.PointGunInDirection(ped->m_fCurrentRotation, ped->m_playerData->m_fLookPitch, false, this->field_2c->blendAmount);
    } else {
        ped->m_pedIK.PointGunInDirection(ped->m_fLookDirection, 0.0f, false, this->field_2c->blendAmount);
    }
    if (WeaponFlag(this->weapon_info, 0xb) && (ped->m_nThirdPedFlags & 0x20000) &&
        gIkMgr.HasChain(1, ped))
        gIkMgr.AbortPointArm(1, ped, 0xfa);
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x6450b0 target: ??_GCTaskSimpleUseGun@@UAEPAXI@Z
