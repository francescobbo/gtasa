// Boundary: unproven: CTaskComplexTrackEntity methods at 0x687f30-0x688140 (the same class as TaskComplexTrackEntity.cpp, a separate address run); named by content.
#include <stddef.h> // intptr_t
#include <math.h>
#include "tasks/TaskComplexClasses.h"
#include "Placeable.h"
#ifdef GTA_PORT
#include "Timer.h"
#endif
// 0x687f22-0x6882d0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TaskComplexTrackEntityOffset1 = 0.0004f; // 0x9484c0
// 0x89c0c0 target: ??__EgGameAccelerationConstX10_TaskComplexTrackEntityOffset1@@YAXXZ
float gGameAccelerationConstX10_TaskComplexTrackEntityOffset1 = gGameAccelerationConst_TaskComplexTrackEntityOffset1 * 10.0; // 0xca646c
float gGameAccelerationConst_TaskComplexTrackEntityOffset2 = 0.0004f; // 0x9484e8
// 0x89c0e0 target: ??__EgGameAccelerationConstX10_TaskComplexTrackEntityOffset2@@YAXXZ
float gGameAccelerationConstX10_TaskComplexTrackEntityOffset2 = gGameAccelerationConst_TaskComplexTrackEntityOffset2 * 10.0; // 0xca6488

// 0x687f30
void CTaskComplexTrackEntity::SetOffsetPos(int a0, int a1, int a2) {
    *(int*)&field_10.x = a0; // sic: the original stores the dwords (0x687f30 matches)
    *(int*)&field_10.y = a1; // sic
    *(int*)&field_10.z = a2; // sic
}

// 0x688140
// (the five derived constants are guarded
// function statics, bits 1..16 of the guard at 0xca6484)
void CTaskComplexTrackEntity::CalcMoveRatio(CPed* pPed) {
    static const float IDLE_DIST = 0.2f;
    static const float RUN_DIST = 1.0f;
    static const float SPRINT_DIST = 5.0f;
    static const float IDLE_DIST_SQ = IDLE_DIST * IDLE_DIST;                     // 0xca6480 (guard 0xca6484)
    static const float RUN_DIST_SQ = RUN_DIST * RUN_DIST;                        // 0xca647c
    static const float SPRINT_DIST_SQ = SPRINT_DIST * SPRINT_DIST;               // 0xca6478
    static const float OO_SPRINT_TO_RUN_DIST = 1.0f / (SPRINT_DIST - RUN_DIST); // 0xca6474
    static const float OO_RUN_TO_IDLE_DIST = 1.0f / (RUN_DIST - IDLE_DIST);     // 0xca6470
    static const float BLEND_UP_AMOUNT = 0.2f;

    if (dist_sq < IDLE_DIST_SQ)
        field_40 = 0.0f;
    else if (dist_sq > SPRINT_DIST_SQ)
        field_40 = 1.0f;
    else if (dist_sq < RUN_DIST_SQ)
        field_40 = (sqrt(dist_sq) - IDLE_DIST) * OO_RUN_TO_IDLE_DIST * 0.5f;
    else
        field_40 = 0.5f + ((sqrt(dist_sq) - RUN_DIST) * OO_SPRINT_TO_RUN_DIST * 0.5f);

    field_40 = sqrt(field_40);
    field_40 *= 3.0f;

    if (!field_1c) {
        if (field_40 > 2.0f)
            field_40 = 2.0f;
    }

    float diff = field_40 - m_fMoveRatio;
#ifdef GTA_PORT
    // Port: the move ratio rose by 0.2 a frame, walk to sprint 5.5x faster at 165 fps (docs/fps T16). The step is
    // scaled to the 30 fps step (0.2 at 30 fps or slower).
    const float blendUp = BLEND_UP_AMOUNT * PortK();
    if (diff > blendUp)
        m_fMoveRatio += blendUp;
    else
        m_fMoveRatio = field_40;
#else
    if (diff > BLEND_UP_AMOUNT)
        m_fMoveRatio += BLEND_UP_AMOUNT;
    else
        m_fMoveRatio = field_40;
#endif
}

// Field offsets follow the original object layout.
// 0x687f50
void CTaskComplexTrackEntity::CalcTargetPos(CPed* param_2) {
    float fVar1;
    void* pvVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    int iVar6;
    float fVar7;
    float fVar8;
    float fVar9;
    CVector* puVar10;
    CVector* pfVar11;
    unsigned char bVar12;

    CEntity* tgt = this->m_toTrack;
    CEntity* ped = (CEntity*)(intptr_t)param_2;
    if (tgt->m_matrix == 0) {
        puVar10 = tgt->m_placement.GetPos();
    } else {
        puVar10 = &tgt->m_matrix->pos;
    }
    entity_pos = *puVar10;
    if (this->field_2c == '\0') {
        entity_pos.x = field_10.x + entity_pos.x;
        entity_pos.y = field_10.y + entity_pos.y;
    } else {
        if (tgt->m_matrix == 0) {
            ((CPlaceable*)tgt)->AllocateMatrix();
            tgt->m_placement.UpdateMatrix(tgt->m_matrix);
        }
        CMatrix* m1 = tgt->m_matrix;
        fVar3 = m1->right.x;
        tgt = this->m_toTrack;
        fVar4 = m1->right.y;
        fVar5 = m1->right.z;
        if (tgt->m_matrix == 0) {
            ((CPlaceable*)tgt)->AllocateMatrix();
            tgt->m_placement.UpdateMatrix(tgt->m_matrix);
        }
        fVar1 = field_10.x;
        CMatrix* m2 = tgt->m_matrix;
        fVar7 = m2->up.x;
        fVar8 = m2->up.y;
        fVar9 = m2->up.z;
        entity_pos.x = entity_pos.x + fVar1 * fVar3;
        entity_pos.y = entity_pos.y + fVar4 * fVar1;
        entity_pos.z = entity_pos.z + fVar1 * fVar5;
        fVar3 = field_10.y;
        entity_pos.x = entity_pos.x + fVar3 * fVar7;
        entity_pos.y = entity_pos.y + fVar8 * fVar3;
        entity_pos.z = entity_pos.z + fVar3 * fVar9;
    }
    CPhysical* phys = (CPhysical*)this->m_toTrack; // types 2 and 3 (vehicle, ped) are physicals
    bVar12 = phys->m_typeStatus & 7;
    if (bVar12 == 2) {
        fVar4 = phys->m_vecMoveSpeed.y * gTimeStep;
        fVar3 = gTimeStep * phys->m_vecMoveSpeed.z;
        entity_pos.x =
            entity_pos.x + gTimeStep * phys->m_vecMoveSpeed.x;
        entity_pos.y = entity_pos.y + fVar4;
        fVar3 = entity_pos.z + fVar3;
    } else {
        if (bVar12 != 3) goto LAB_006880fd;
        fVar4 = phys->m_vecMoveSpeed.y * gTimeStep;
        fVar3 = gTimeStep * phys->m_vecMoveSpeed.z;
        entity_pos.x =
            entity_pos.x + gTimeStep * phys->m_vecMoveSpeed.x;
        entity_pos.y = entity_pos.y + fVar4;
        fVar3 = fVar3 + entity_pos.z;
    }
    entity_pos.z = fVar3;
LAB_006880fd:
    if (ped->m_matrix == 0) {
        pfVar11 = ped->m_placement.GetPos();
    } else {
        pfVar11 = &ped->m_matrix->pos;
    }
    fVar3 = entity_pos.x - pfVar11->x;
    fVar4 = entity_pos.y - pfVar11->y;
    dist_sq = fVar4 * fVar4 + fVar3 * fVar3 + 0.0;
    return;
}
