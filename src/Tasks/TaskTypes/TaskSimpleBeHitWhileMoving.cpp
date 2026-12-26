// 0x63fa60-0x63ff74: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include <stdlib.h>
#include "Task.h"
#include "Ped.h"
#include "AnimBlendAssoc.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Timer.h"

// 0x63fa90
int CTaskSimpleBeHitWhileMoving::GetTaskType() { return 1009; }

// 0x63fb70
void CTaskSimpleBeHitWhileMoving::FinishAnimBeHitWhileMovingCB(CAnimBlendAssociation* anim, void* data) {
    CTaskSimpleBeHitWhileMoving* p1 = (CTaskSimpleBeHitWhileMoving*)data;
    p1->field_14 = 0;
    p1->field_8 = 1;
}


// 0x63fb90
void CTaskSimpleBeHitWhileMoving::StartAnim(CPed* p0) {
    CPed* ped = p0;
    int animId;
    bool bFall = true;
    if ((field_c == 4 || field_c == 2) &&
        ((!p0->IsPlayer() && (rand() & 1)) || (rand() & 7) == 0)) {
        switch (field_10) {
            case 1:
                animId = 0x19;
                break;
            case 2:
                if (rand() & 1) {
                    animId = 0x22;
                    bFall = false;
                } else
                    animId = 0x1a;
                break;
            case 3:
                animId = 0x1b;
                break;
            default:
                if (field_c == 2)
                    animId = 0x14;
                else if (rand() & 1) {
                    animId = 0x25;
                    bFall = false;
                } else if (rand() & 1) {
                    animId = 0x20;
                    bFall = false;
                } else
                    animId = 0x13;
                break;
        }
        if (bFall) {
            CAnimBlendAssociation* pAnim = 0;
            if (p0->m_attachedTo != 0)
                goto finish;
            p0->ClearLookFlag();
            p0->ClearAimFlag();
            if (animId != 0xbf) {
                pAnim = GetAssociation(p0->m_rwObject, animId);
                if (pAnim) {
                    pAnim->SetCurrentTime(0.0f);
                    pAnim->flags |= 1;
                    pAnim->blendAmount = 0.0f;
                    pAnim->blendDelta = 8.0f;
                } else {
                    field_14 = CAnimManager::BlendAnimation(p0->m_rwObject, 0, animId, 8.0f);
                }
            } else {
                if (p0->IsPlayer()) {
                    pAnim = GetAssociation(p0->m_rwObject, 0x6e);
                    if (!pAnim)
                        pAnim = GetAssociation(p0->m_rwObject, 0x6f);
                }
            }
            if (p0->IsPlayer()) {
                if (pAnim) {
                    if (pAnim->animId == 0x6e || pAnim->animId == 0x6f) {
                        float v = pAnim->hier->totalTime;
                        p0->m_nUnconsciousTimer =
                            (unsigned int)((float)gTimeMs + (double)v * 1000.0 - 1000.0 * (double)pAnim->currentTime + 100.0);
                    } else {
                        float v = pAnim->hier->totalTime;
                        p0->m_nUnconsciousTimer = (unsigned int)((double)v * 1000.0 + (float)gTimeMs + 500.0);
                    }
                } else {
                    unsigned r = ((unsigned)p0->m_randomSeed + CTimer::m_FrameCounter) % 1000u;
                    p0->m_nUnconsciousTimer = r + gTimeMs + 1000;
                }
            } else {
                if (pAnim) {
                    float v = pAnim->hier->totalTime;
                    unsigned r = ((unsigned)p0->m_randomSeed + CTimer::m_FrameCounter) % 1000u;
                    p0->m_nUnconsciousTimer = (unsigned int)((double)v * 1000.0 + (float)gTimeMs + 500.0 + (float)r);
                } else {
                    unsigned r = ((unsigned)p0->m_randomSeed + CTimer::m_FrameCounter) % 1000u;
                    p0->m_nUnconsciousTimer = r + gTimeMs + 1000;
                }
            }
        } else {
            field_14 = GetAssociation(p0->m_rwObject, animId);
            if (!field_14 || field_14->blendDelta < 0.0f)
                field_14 = CAnimManager::BlendAnimation(p0->m_rwObject, 0, animId, 8.0f);
            field_14->SetCurrentTime(0.0f);
            field_14->flags |= 1;
            field_14->flags |= 8;
        }
    } else if (!p0->IsPlayer() && (rand() & 1) == 0) {
        rand();
    } else {
        switch (field_10) {
            case 1:
                animId = 0x1d;
                break;
            case 2:
                animId = 0x1e;
                break;
            case 3:
                animId = 0x1f;
                break;
            default:
                animId = 0x1c;
                break;
        }
        field_14 = GetAssociation(p0->m_rwObject, animId);
        if (!field_14 || field_14->blendDelta < 0.0f)
            field_14 = CAnimManager::BlendAnimation(p0->m_rwObject, 0, animId, 8.0f);
        field_14->SetCurrentTime(0.0f);
        field_14->flags |= 1;
        field_14->flags |= 8;
    }
finish:
    field_14->SetFinishCallback(CTaskSimpleBeHitWhileMoving::FinishAnimBeHitWhileMovingCB, this);
}

// 0x63ff50
bool CTaskSimpleBeHitWhileMoving::ProcessPed(CPed* p0) {
    if (field_8) {
        return true;
    }
    if (!field_14) {
        StartAnim(p0);
    }
    return false;
}

// The constructor and the destructor are inline in the class (TaskSimpleClasses.h); the original has an
// out-of-line copy of each here, which these two emit (inline_depth(0): no inlining into them).
#pragma inline_depth(0)
// 0x63fa60 target: ??0CTaskSimpleBeHitWhileMoving@@QAE@HH@Z
CTask* gta_emit_CTaskSimpleBeHitWhileMoving_ctor(int a, int b) { return new CTaskSimpleBeHitWhileMoving(a, b); }
// 0x63faa0 target: ??1CTaskSimpleBeHitWhileMoving@@UAE@XZ
void gta_emit_CTaskSimpleBeHitWhileMoving_dtor(CTaskSimpleBeHitWhileMoving* t) { t->~CTaskSimpleBeHitWhileMoving(); }
#pragma inline_depth()

// Field offsets follow the original object layout.
// 0x63fb10
bool CTaskSimpleBeHitWhileMoving::MakeAbortable(CPed* param_2, int param_3, CEvent* unused0) {
    unsigned short* puVar1;

    if ((param_3 != 1) && (param_3 != 2)) {
        if (this->field_14 != 0) {
            puVar1 = &this->field_14->flags;
            *puVar1 = *puVar1 | 4;
            this->field_14->blendDelta = -4.0f;
        }
        return 0;
    }
    if (this->field_14 != 0) {
        this->field_14->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        this->field_14 = 0;
    }
    return 1;
}

