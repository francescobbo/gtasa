// 0x687414-0x687b20: trivial functions
#include <new>
#include "Vector2D.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
#include "GangFollowerOffsets.h"
#include "tasks/TaskPlaceholders.h"
#include "Maths.h"

// 0x687420
void CTaskComplexGangFollower::CalculateOffsetPosition(CVector& out) {
    CPed* leader = field_10;
    bool inCar = leader->m_nMoveState == 4 || leader->m_nMoveState == 6 || leader->m_nMoveState == 7;
    CVector* pos = leader->m_matrix ? &leader->m_matrix->pos : (CVector*)&leader->m_placement;
    CVector d;
    d.x = pos->x - leader_pos.x;
    d.y = pos->y - leader_pos.y;
    d.z = pos->z - leader_pos.z;
    if (!inCar) {
        float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (d2 > 9.0f || !bit4) {
            pos = leader->m_matrix ? &leader->m_matrix->pos : (CVector*)&leader->m_placement;
            leader_pos = *pos;
            bit4 = 1;
            field_20.x = ((float(*)[2])&gGangFollowerOffsets)[group_index][0];
            field_20.y = ((float(*)[2])&gGangFollowerOffsets)[group_index][1];
            field_20.z = 0.0f;
        }
    } else {
        CVector off;
        off.x = gGangFollowerOffsets.xy[16 + group_index * 2]; // pairs 8..15: the offsets behind a leader in a vehicle
        off.y = gGangFollowerOffsets.xy[17 + group_index * 2];
        off.z = 0.0f;
        field_20.FromMultiply3x3((CMatrix*)leader->m_matrix, &off);
        bit4 = 0;
    }
    out = field_20;
}

// 0x687570
void CTaskComplexGangFollower::SetFollowLeader(char followLeader) { bit2 = followLeader; }

// emits the out-of-line copy of CTaskSimpleGoToPointFine's inline ctor (TaskSimpleClasses.h) for 0x687590
#pragma inline_depth(0)
CTaskSimpleGoToPointFine* gta_emit_CTaskSimpleGoToPointFine_ctor(void* p, float moveSpeed, CVector target, float radius) { return ::new (p) CTaskSimpleGoToPointFine(moveSpeed, target, radius, 0); }
#pragma inline_depth()

// 0x687590 target: ??0CTaskSimpleGoToPointFine@@QAE@MUCVector@@MH@Z

// 0x6875c0
int CTaskSimpleGoToPointFine::GetTaskType() { return 926; }

// 0x6875e0
void CTaskSimpleGoToPointFine::Finish(CPed* ped) {
    ped->SetMoveState(1);
    ped->SetMoveAnim();
    ped->SetMoveState(move_state);
    ped->SetMoveAnim();
}

// 0x687620
float GetMoveSpeed(int moveState) {
    switch (moveState) {
        case 4:
            return 1.0f;
        case 6:
            return 2.0f;
        case 7:
            return 3.0f;
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
            return 0.0f;
        default:
            return 0.0f;
    }
}

// 0x687670
void CTaskSimpleGoToPointFine::SetBlendedMoveAnim(CPed* ped) {
    CAnimBlendAssociation* a3 = GetAssociation(ped->m_rwObject, 3);
    CAnimBlendAssociation* a0 = GetAssociation(ped->m_rwObject, 0);
    CAnimBlendAssociation* a1 = GetAssociation(ped->m_rwObject, 1);
    CAnimBlendAssociation* a2 = GetAssociation(ped->m_rwObject, 2);
    CAnimBlendAssociation* a10 = GetAssociation(ped->m_rwObject, 10);
    if ((ped->m_nPedFlags & 0x4000000) && ped->GetIntelligence()->GetTaskDuck(0)) {
        float v = (float)(m_fMoveRatio * 0.5);
        if (v > 1.0f)
            v = 1.0f;
        v = -v;
        ((CTaskSimpleDuck*)ped->GetIntelligence()->GetTaskDuck(0))->ControlDuckMove(CVector2D(0.0f, v));
        return;
    }
    if (ped->m_nSecondPedFlags & 1) {
        if (a0) a0->SetCurrentTime(0.0f);
        if (a1) a1->SetCurrentTime(0.0f);
        if (a2) a2->SetCurrentTime(0.0f);
        ped->m_nSecondPedFlags &= ~1;
    }
    if (m_fMoveRatio == 0.0f) {
        if (!a3)
            CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 4.0f);
        if (a0) delete a0;
        if (a1) delete a1;
        if (a2) delete a2;
        ped->m_nMoveState = 1;
        move_state = 1;
        return;
    }
    if (a3) {
        if (a0) a0->SetCurrentTime(0.0f);
        if (a1) a1->SetCurrentTime(0.0f);
        delete a3;
    }
    if (a10) {
        a10->blendDelta = -4.0f;
        delete a10;
    }
    if (m_fMoveRatio <= 1.0f) {
        if (!a0) {
            a0 = CAnimManager::AddAnimation(ped->m_rwObject, ped->m_animGroup, 0);
            a0->blendAmount = 0.0f;
            a0->speed = 1.0f;
        }
        a0->flags |= 1;
        a0->blendAmount = 1.0f;
        a0->blendDelta = 0.0f;
        if (a1) delete a1;
        if (a2) delete a2;
        ped->SetMoveState(4);
        ped->m_nSwimmingMoveState = 4;
        move_state = 4;
        return;
    }
    if (!(2.0f < m_fMoveRatio)) {
        if (!a0) {
            a0 = CAnimManager::AddAnimation(ped->m_rwObject, ped->m_animGroup, 0);
            a0->blendAmount = 0.0f;
            a0->speed = 1.0f;
        }
        a0->flags |= 1;
        a0->blendAmount = (float)(2.0 - m_fMoveRatio);
        a0->blendDelta = 0.0f;
        if (!a1) {
            a1 = CAnimManager::AddAnimation(ped->m_rwObject, ped->m_animGroup, 1);
            a1->blendAmount = 0.0f;
            a1->speed = 1.0f;
        }
        a1->flags |= 1;
        a1->blendAmount = (float)(m_fMoveRatio - 1.0);
        a1->blendDelta = 0.0f;
        if (a2) delete a2;
        ped->SetMoveState(6);
        ped->m_nSwimmingMoveState = 6;
        move_state = 6;
        return;
    }
    if (!(m_fMoveRatio <= 3.0f))
        return;
    if (a0) delete a0;
    if (!a1) {
        a1 = CAnimManager::AddAnimation(ped->m_rwObject, ped->m_animGroup, 1);
        a1->blendAmount = 0.0f;
        a1->speed = 1.0f;
    }
    a1->flags |= 1;
    a1->blendAmount = (float)(3.0 - m_fMoveRatio);
    a1->blendDelta = 0.0f;
    if (!a2) {
        a2 = CAnimManager::AddAnimation(ped->m_rwObject, ped->m_animGroup, 2);
        a2->blendAmount = 0.0f;
        a2->speed = 1.0f;
    }
    a2->flags |= 1;
    a2->blendAmount = (float)(m_fMoveRatio - 2.0);
    a2->blendDelta = 0.0f;
    ped->SetMoveState(7);
    ped->m_nSwimmingMoveState = 7;
    move_state = 7;
}

// 0x687b10
void CTaskSimpleGoToPointFine::SetMoveSpeed(float moveRatio) { m_fMoveRatio = moveRatio; }

// walk to the target at a fine pace: arrived within the radius (or once circled) = stand, then the
// move state again; otherwise the walk anims are set up, the ped faces the target and looks past it
// 0x68c080
bool CTaskSimpleGoToPointFine::ProcessPed(CPed* p) {
    CPed* ped = p;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = m_vecTargetPoint.x - pos->x;
    d.y = m_vecTargetPoint.y - pos->y;
    d.z = 0.0f;
    float r = field_18;
    float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
    if (r * r >= d2) {
        AbortLook(ped);
        ped->SetMoveState(1);
        ped->SetMoveAnim(); // SetMoveAnim (vtable +0x5c at 0x68c0f3): a draft called slot 21 = MarkForRemoval here, deleting every ped that arrived
        ped->SetMoveState(move_state);
        ped->SetMoveAnim();
        return true;
    }
    if (HasCircledTarget(ped)) {
        AbortLook(ped);
        ped->SetMoveState(1);
        ped->SetMoveAnim(); // SetMoveAnim (vtable +0x5c at 0x68c0f3): a draft called slot 21 = MarkForRemoval here, deleting every ped that arrived
        ped->SetMoveState(move_state);
        ped->SetMoveAnim();
        return true;
    }
    SetBlendedMoveAnim(ped);
    ped->m_fAimingRotation = LimitAngle(GetRadianAngleBetweenPoints(d.x, d.y, 0.0f, 0.0f));
    LookBeyondTarget(ped);
    return false;
}
