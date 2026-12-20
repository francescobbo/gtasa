#include "Maths.h"
#include "AnimBlendAggregate.h"
#include <stdlib.h>
#include <new>
// 0x6b5690-0x6b876a: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Ped.h"
#include "PedGroup.h"
#include "Pad.h"
#include "Fx.h"
#include "FxManager.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "EventGroup.h"
#include "DamageCalc.h"
#include "Vector.h"
#include "Vector2D.h"
#include "events/EventClasses.h"
#include "Matrix.h"
#include <math.h>
#include "Timer.h"
#include "AnimBlock.h"
#include "AnimBlendAssocGroup.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "AnimManager.h"
#include "Camera.h"
#include "Cam.h"
#include "DataGlobals.h"
#include "GameLogic.h"
#include "Stats.h"
#include "WaterLevel.h"
#include "Streaming.h"
#include "RwHelpers.h"
// Ownership inferred from monotone .bss order between surrounding globals.
int gLastIdleAnimTime; // 0xca6d64 time of the last idle anim

// Tuning values (static members).
float CTaskSimpleSwim::SWIM_STOP_TIME = 15.0f; // 0x949224
float CTaskSimpleSwim::SWIM_DIVE_UNDER_ANGLE = -35.0f; // 0x949228

// Min only compares its arguments (VectorHelpers.cpp). Let MSVC keep the water level
// live across its call as it would with the inline definition visible.
__declspec(noalias) float Min(float a, float b); // 0x404350
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of these two floats, the second dynamically
// initialised as the first * 10.0 (230 copies). This unit holds three copies of the pair.
float gGameAccelerationConst_TaskSimpleSwim1 = 0.0004f; // 0x9491f0
// 0x89c250 target: ??__EgGameAccelerationConstX10_TaskSimpleSwim1@@YAXXZ
float gGameAccelerationConstX10_TaskSimpleSwim1 = gGameAccelerationConst_TaskSimpleSwim1 * 10.0; // 0xca6d60
float gGameAccelerationConst_TaskSimpleSwim2 = 0.0004f; // 0x949258
// 0x89c270 target: ??__EgGameAccelerationConstX10_TaskSimpleSwim2@@YAXXZ
float gGameAccelerationConstX10_TaskSimpleSwim2 = gGameAccelerationConst_TaskSimpleSwim2 * 10.0; // 0xca6d88
float gGameAccelerationConst_TaskSimpleSwim3 = 0.0004f; // 0x94937c
// 0x89c290 target: ??__EgGameAccelerationConstX10_TaskSimpleSwim3@@YAXXZ
float gGameAccelerationConstX10_TaskSimpleSwim3 = gGameAccelerationConst_TaskSimpleSwim3 * 10.0; // 0xca6d8c

// Helpers written as the original's inline code (no addresses).
static __forceinline float SwimMax(float a, float b) { return a > b ? a : b; }
static __forceinline float SwimMin(float a, float b) { return a < b ? a : b; }
static __forceinline float SwimQuarterTime(CAnimBlendAssociation* c) { return c->hier->totalTime * 0.25f; }
static float AbsF(float f) { return f < 0.0f ? -f : f; }
// x87 _CIcos / _CIsin (0x854350 / 0x854480): the argument is in st0.
static inline float __CIcos(float x) { return (float)cos((double)x); }
static inline float __CIsin(float x) { return (float)sin((double)x); }


// 0x6b5690
CTaskSimpleSwim::CTaskSimpleSwim(CVector* position, CPed* entity)
    : field_8(0), m_bAnimBlockRefAdded(0), field_10(-1.0f), m_vecPos(0, 0, 0),
      m_pPed(entity), m_fRotationX(0), m_fTurningRotationY(0), m_fUpperTorsoRotationX(0),
      m_fAimingRotation(0), m_fStateChanger(0), m_pEntity(0), m_fSwimStopTime(0), m_nTimeStep(0) {
    m_nSwimState = 0;
    m_AnimID = 0xbf;
    if (position)
        m_vecPos = *position;
    if (entity)
        entity->RegisterReference((CEntity**)&m_pPed);
    m_pFxSystem = 0;
    m_fRandomMoveBlendRatio = 0;
    m_bTriggerWaterSplash = 0;
}

// 0x6b5750
int CTaskSimpleSwim::GetTaskType() { return 1304; }

// 0x6b5760
// The entity references (+0x38, then +0x20) are released before the CTaskSimple dtor runs.
CTaskSimpleSwim::~CTaskSimpleSwim() {
    if (m_bAnimBlockRefAdded) {
        int idx = gAnimAssocGroups[71].block - gAnimBlocks;
        CAnimManager::RemoveAnimBlockRef(idx);
    }
    if (m_pEntity)
        m_pEntity->CleanUpOldReference((CEntity**)&m_pEntity);
    if (m_pPed)
        m_pPed->CleanUpOldReference((CEntity**)&m_pPed);
}



// Pad stick, jump/dive buttons set the swim state
// These clamps evaluate the inner comparison twice in the Steam code.
// Keep the arguments free of side effects.
#define SWIM_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SWIM_MIN(a, b) ((a) < (b) ? (a) : (b))

// 0x6b57f0
// The ped-side swim movement (read from the asm at 0x6b57f0..0x6b64a5): the stick gives (lx, ly, len); the state
// (+0xa: 0..2 swimming, 3 / 5 stopped, 4 the camera-steered dive) steers the ped's heading and the body rotations
// (+0x24 pitch, +0x28 / +0x30 / +0x2c), then everything is damped. Keep the separate mouse and stick
// rotation updates to match both paths of state 4.
void CTaskSimpleSwim::ProcessControlInput(CPlayerPed* ped) {
    if (!field_8 || !m_bAnimBlockRefAdded) {
        ped->GetPlayerData()->m_fMoveBlendRatio = 0.0f;
        return;
    }
    CPad* pad = ped->GetPad();
    float x = pad->GetPedWalkLeftRight();
    float y = pad->GetPedWalkUpDown();
    CVector2D raw(x, y);
    CVector2D stick(raw.x * (1.0f / 128.0f), raw.y * (1.0f / 128.0f));
    float len = sqrtf(stick.x * stick.x + stick.y * stick.y);
    short& state = this->m_nSwimState;
    if (state < 2) {
        if (pad->JumpJustDown()) {
            state = 5;
        } else if (pad->WeaponJustDown(ped)) {
            state = 3;
            ped->GetPlayerData()->m_fMoveBlendRatio = 0.0f;
        }
    }
    switch (state) {
    case 3:
        if (m_fStateChanger > 0.0f)
            m_fStateChanger = 0.0f;
        break;
    case 4: {
        if (gUseMouse3rdPerson) {
            CVector v = gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront;
            if (gCamera.GetLookDirection() != 3) {
                v.x = v.x * -1.0;
                v.y = v.y * -1.0;
                v.z = 0.0f;
            }
            ped->m_fAimingRotation = (float)atan2((double)-v.x, (double)v.y); // 0x8547ea
            float d = -(ped->m_fAimingRotation - ped->m_fCurrentRotation);
            stick.x = d;
            if (stick.x > 3.1415927f) stick.x -= 6.2831855f;
            else if (stick.x < -3.1415927f) stick.x += 6.2831855f;
            stick.x = SwimMin(1.0f, SwimMax(-1.0f, stick.x * 10.0f));
            m_fTurningRotationY += 0.04f * stick.x * CTimer::GetTimeStep();
            m_fAimingRotation += 0.08f * stick.x * CTimer::GetTimeStep();
            float cameraAngle = (float)asin(v.z);
            stick.y = cameraAngle - m_fRotationX;
            stick.y = SwimMin(1.0f, SwimMax(-1.0f, stick.y * 10.0f));
            if (m_fStateChanger == 0.0f || stick.y > 0.0f)
                m_fRotationX += 0.02f * stick.y * CTimer::GetTimeStep();
            float z = stick.y - stick.x * 0.08f * SWIM_MAX(-1.0f, SWIM_MIN(1.0f, m_fTurningRotationY * 2.0f));
            z = SWIM_MAX(-1.0f, SWIM_MIN(1.0f, z));
            m_fUpperTorsoRotationX -= z * 0.08f * CTimer::GetTimeStep();
        } else if (len > 0.0f) {
            float inv = 1.0f / len;
            stick.x *= inv;
            stick.y *= inv;
            float r = ped->m_fAimingRotation - 0.03f * stick.x * CTimer::GetTimeStep();
            ped->m_fAimingRotation = r;
            if (ped->m_fAimingRotation > 3.1415927f) ped->m_fAimingRotation -= 6.2831855f;
            else if (ped->m_fAimingRotation < -3.1415927f) ped->m_fAimingRotation += 6.2831855f;
            m_fTurningRotationY += 0.04f * stick.x * CTimer::GetTimeStep();
            m_fAimingRotation += 0.08f * stick.x * CTimer::GetTimeStep();
            if (m_fStateChanger == 0.0f || stick.y > 0.0f)
                m_fRotationX += 0.02f * stick.y * CTimer::GetTimeStep();
            float z = stick.y - stick.x * 0.08f * SWIM_MAX(-1.0f, SWIM_MIN(1.0f, m_fTurningRotationY * 2.0f));
            // A distinct upper bound keeps the second clamp loaded on the x87 stack.
            static const float upper = 1.0f;
            z = SWIM_MAX(-1.0f, SWIM_MIN(upper, z));
            m_fUpperTorsoRotationX -= z * 0.08f * CTimer::GetTimeStep();
        }
        m_fRotationX += CTimer::GetTimeStep() * 0.001f;
        m_fRotationX = SWIM_MAX(-1.3962635f, SWIM_MIN(1.3962635f, m_fRotationX));
        if (ped->GetPlayerData()->m_fTimeCanRun <= 0.0f)
            ped->GetPlayerData()->m_fTimeCanRun = 0.1f; // 0x8a2564
        ped->ControlButtonSprint(3);
        break;
    }
    case 0:
    case 1:
    case 2: {
        bool other = false;
        if (IsOtherPlayerPed(ped)) {
            other = true;
            if (len > 0.0f) {
                float a = GetRadianAngleBetweenPoints(0.0f, 0.0f, -stick.x, stick.y);
                a = LimitAngle(a - gCamera.Orientation);
                CVector dir;
                dir.x = -sin(a); // 0x854480
                dir.y = cos(a);  // 0x854350
                dir.z = 0.0f;
                if (a > ped->m_fCurrentRotation + 3.1415927f)
                    a = a - 6.2831855f;
                else if (a < ped->m_fCurrentRotation - 3.1415927f)
                    a = a + 6.2831855f;
                a -= ped->m_fCurrentRotation;
                if (a > 1.0f)
                    a = 1.0f;
                else if (a < -1.0f)
                    a = -1.0f;
                float nr = ped->m_fCurrentRotation + a * 0.08f * CTimer::GetTimeStep();
                ped->m_fAimingRotation = nr;
                if (ped->m_fAimingRotation > PI) ped->m_fAimingRotation -= TWO_PI;
                else if (ped->m_fAimingRotation < -PI) ped->m_fAimingRotation += TWO_PI;
                if (IsPlayerAllowedToGoInThisDirection(ped, dir, 0.0f)) {
                    CMatrix* m = ped->m_matrix;
                    stick.x = DotProduct(dir, m->right) * len;
                    stick.y = DotProduct(dir, m->up) * -len;
                } else {
                    len = 0.0f;
                    stick.x = 0.0f;
                    stick.y = 0.0f;
                }
            }
        }
        if (gUseMouse3rdPerson) {
            ped->m_fAimingRotation = atan2f(-gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.x,
                                           gCamera.m_cams[gCamera.m_nActiveCam].m_vecFront.y); // 0x8547ea
            if (gCamera.GetLookDirection() != 3) {
                ped->m_fAimingRotation += 3.1415927f;
                if (ped->m_fAimingRotation > 3.1415927f)
                    ped->m_fAimingRotation -= 6.2831855f;
            }
            len = -stick.y;
            float lim = CTimer::GetTimeStep() * 0.07f;
            if (len - ped->GetPlayerData()->m_fMoveBlendRatio > lim)
                ped->GetPlayerData()->m_fMoveBlendRatio += lim;
            else
                ped->GetPlayerData()->m_fMoveBlendRatio = len;
            float d = -(ped->m_fAimingRotation - ped->m_fCurrentRotation);
            stick.x = d;
            if (stick.x > 3.1415927f) stick.x -= 6.2831855f;
            else if (stick.x < -3.1415927f) stick.x += 6.2831855f;
            stick.x = SwimMin(1.0f, SwimMax(-1.0f, stick.x * 10.0f));
        } else if (len > 0.0f) {
            if (!other) {
                float r = ped->m_fAimingRotation - stick.x * 0.03f * CTimer::GetTimeStep();
                ped->m_fAimingRotation = r;
                if (ped->m_fAimingRotation > 3.1415927f) ped->m_fAimingRotation -= 6.2831855f;
                else if (ped->m_fAimingRotation < -3.1415927f) ped->m_fAimingRotation += 6.2831855f;
                if (state == 0)
                    len = -stick.y;
                else if (stick.y > 0.0f)
                    len -= stick.y;
                if (len < 0.0f)
                    len = 0.0f;
            }
            float lim = CTimer::GetTimeStep() * 0.07f;
            if (len - ped->GetPlayerData()->m_fMoveBlendRatio > lim)
                ped->GetPlayerData()->m_fMoveBlendRatio += lim;
            else
                ped->GetPlayerData()->m_fMoveBlendRatio = len;
        } else {
            CPlayerPedData* m = ped->GetPlayerData();
            if (m->m_fMoveBlendRatio > 0.0f) {
                m->m_fMoveBlendRatio = SWIM_MAX(0.0f, m->m_fMoveBlendRatio - CTimer::GetTimeStep() * 0.05f);
            }
        }
        short swimState = state;
        m_fAimingRotation += 0.08f * stick.x * CTimer::GetTimeStep();
        if (swimState == 2)
            m_fTurningRotationY += stick.x * 0.04f * CTimer::GetTimeStep();
        else if (swimState == 1)
            m_fUpperTorsoRotationX += fabsf(stick.x) * 0.04f * CTimer::GetTimeStep();
        // The switch keeps MSVC from folding this second state test into the roll update.
        const bool notCrawling = swimState != 2;
        switch (notCrawling) {
        case false: {
            // The water levels ahead of and behind the ped determine the pitch.
            float l1 = 0.0f, l2 = 0.0f;
            CVector p1 = ped->m_matrix->up + *PLACEABLE_POS(ped);
            CVector p2 = *PLACEABLE_POS(ped) - ped->m_matrix->up;
            if (GetWaterLevel(p1.x, p1.y, p1.z, &l1, true, 0) && GetWaterLevel(p2.x, p2.y, p2.z, &l2, true, 0))
                m_fRotationX = atan2f(l1 - l2, 2.0f); // 0x8547ea
            break;
        }
        }
        if (ped->ControlButtonSprint(2) >= 1.0f)
            state = 2;
        else if (ped->GetPlayerData()->m_fMoveBlendRatio > 0.5f)
            state = 1;
        else
            state = 0;
    }
    }
    // damping (0x6b630b)
    short st = state;
    if (m_fTurningRotationY > 0.01f || m_fTurningRotationY < -0.01f)
        m_fTurningRotationY *= (float)pow((double)0.95f, (double)CTimer::GetTimeStep());
    else
        m_fTurningRotationY = 0.0f;
    if (st != 4 && st != 2) {
        if (m_fRotationX > 0.01f || m_fRotationX < -0.01f)
            m_fRotationX *= (float)pow((double)0.95f, (double)CTimer::GetTimeStep());
        else
            m_fRotationX = 0.0f;
    }
    float base = (st == 3 || st == 5) ? 0.95f : 0.92f; // 0x8bbb64 / 0x8bbb68
    if (m_fAimingRotation > 0.01f || m_fAimingRotation < -0.01f || m_fUpperTorsoRotationX > 0.01f || m_fUpperTorsoRotationX < -0.01f) {
        float k = pow(base, CTimer::GetTimeStep());
        m_fAimingRotation *= k;
        m_fUpperTorsoRotationX *= k;
    } else {
        m_fAimingRotation = 0.0f;
        m_fUpperTorsoRotationX = 0.0f;
    }
    if (st == 1) {
        ped->HandleSprintEnergy(false, 0.5f); // 0x6271e0
        return;
    }
    if (st != 2)
        ped->HandleSprintEnergy(false, 1.0f); // 0x6271e0
}

#undef SWIM_MAX
#undef SWIM_MIN


// The AI-driven swim: steers the ped towards its target
// 0x6b64c0
// Draft, not matched. Places the swim target (+0x14..+0x1c) between the ped and its entity
// (+0x20) using a per-task factor (+0x50, random on first use).
void CTaskSimpleSwim::ProcessControlAI(CPed* ped) {
    static float SWIM_AI_PED_MOVESPEED_MULT = 0.5f; // 0x9492b0
    m_nSwimState = 0;
    if (m_pPed) {
        CVector dir = *PLACEABLE_POS(m_pPed) - *PLACEABLE_POS(ped);
        dir.Normalise(); // 0x5b3380
        if (m_fRandomMoveBlendRatio == 0.0f)
            m_fRandomMoveBlendRatio = (float)((rand() & 3) * 0.5 + 1.5);
        CVector vecPosition = dir * m_fRandomMoveBlendRatio;
        m_vecPos = *PLACEABLE_POS(m_pPed) - vecPosition;
    }
    bool groupTargetLeader = false;
    if (m_vecPos.x != 0.0f || m_vecPos.y != 0.0f || m_vecPos.z != 0.0f) {
        {
            CVector aimTmp;
            aimTmp.y = m_vecPos.y - PLACEABLE_POS(ped)->y;
            float dx = m_vecPos.x - PLACEABLE_POS(ped)->x;
            ped->m_fAimingRotation = atan2(-dx, aimTmp.y); // 0x8547ea
        }
        float minDistance = 1.0f;
        if (ped->IsPlayer()) // 0x5fb9a0
            minDistance = 0.5f;
        {
            CVector distVec = m_vecPos - *PLACEABLE_POS(ped);
            if (distVec.Magnitude2D() > minDistance) {
            m_nSwimState = 1;
            bool checkAnimSpeed = true;
            if (m_pPed) {
                CPedGroup* group = FindPedGroupOf(ped); // 0x6139f0
                if (group) {
                    CPedGroup* groupForLeader = FindPedGroupOf(ped); // 0x6139f0
                    if (groupForLeader->membership.GetLeader() == m_pPed) { // 0x6120b0
                        groupTargetLeader = true;
                        checkAnimSpeed = false;
                        CTask* swimTask = m_pPed->m_intelligence->GetTaskSwim(); // 0x61d410
                        if (swimTask) {
                            swimTask = m_pPed->m_intelligence->GetTaskSwim(); // 0x61d410
                            if (((CTaskSimpleSwim*)swimTask)->m_nSwimState == 2) {
                                if ((m_vecPos - *PLACEABLE_POS(ped)).Magnitude2D() > 5.0f) // 0x406ec0
                                    m_nSwimState = 2;
                            }
                        }
                    }
                }
            }
            if (checkAnimSpeed && field_10 > 1.0f &&
                (m_vecPos - *PLACEABLE_POS(ped)).Magnitude2D() > 2.0f)
                m_nSwimState = 2;
            }
        }
    }
    if (m_pPed && m_pPed->bIsStanding && !(m_pPed->m_physicalFlags & 0x100)) {
        if (!((ped->m_randomSeed + CTimer::m_FrameCounter - 4) & 127) &&
            CTaskSimpleClimb::TestForClimb(ped, &climb_point, &climb_heading, &field_4c, 1)) // 0x6ac4c0
            m_nSwimState = 5;
    } else if ((ped->m_nFourthPedFlags & 0x2000) && !(m_pPed->m_physicalFlags & 0x100) &&
               (m_vecPos - *PLACEABLE_POS(ped)).Magnitude2D() < 1.0f) {
        // sic: the original reads m_pPed's physical flags here without a null check.
        if (!((ped->m_randomSeed + CTimer::m_FrameCounter - 4) & 127) &&
            CTaskSimpleClimb::TestForClimb(ped, &climb_point, &climb_heading, &field_4c, 1)) // 0x6ac4c0
            m_nSwimState = 5;
    }
    this->m_fAimingRotation = 0.0f;
    this->m_fUpperTorsoRotationX = 0.0f;
    if (!groupTargetLeader && !ped->IsPlayer() && field_10 < 0.0f) {
        ped->m_fAnimMovingShiftLocalX *= SWIM_AI_PED_MOVESPEED_MULT;
        ped->m_fAnimMovingShiftLocalY *= SWIM_AI_PED_MOVESPEED_MULT;
    }
}


// Idle swim anim blend, weapon fx kill, underwater check
// 0x6b6900
// Swim anim blending for the ped, driven by the task state (+0xa).
void CTaskSimpleSwim::ProcessSwimAnims(CPed* ped) {
    CPed* p = ped;
    // Separate constant keeps the first blend rate out of the other branches on x87.
    static const float idleRate = 8.0f;
    CAnimBlendAssociation* a = GetAssociation(p->m_rwObject, 0xe);
    if (!field_8) {
        if (!a)
            a = CAnimManager::BlendAnimation(p->m_rwObject, 0, 0xe, idleRate);
        if (a && a->GetBlendAmount() >= 1.0f)
            field_8 = 1;
        SetClumpBlendDelta(p->m_rwObject, 0x10, -8.0f);
        if (p->m_weapons[p->m_currentWeaponSlot].m_pFxSystem) {
            p->m_weapons[p->m_currentWeaponSlot].m_pFxSystem->Kill();
            p->m_weapons[p->m_currentWeaponSlot].m_pFxSystem = 0;
        }
        float level = 0.0f;
        if (p->IsPlayer() && m_nSwimState == 0) {
            if (GetWaterLevel(PLACEABLE_POS(p)->x, PLACEABLE_POS(p)->y, PLACEABLE_POS(p)->z, &level, true, 0)) {
                if (PLACEABLE_POS(p)->z < level - 2.0)
                    m_nSwimState = 4;
            }
        }
    } else if (a && a->GetBlendAmount() < 1.0f && a->blendDelta <= 0.0f) {
        CAnimManager::BlendAnimation(p->m_rwObject, 0, 0xe, 8.0f);
    }
    if (!m_bAnimBlockRefAdded) {
        CAnimBlock* block = gAnimAssocGroups[71].block;
        if (!block)
            block = CAnimManager::GetAnimationBlock(CAnimManager::GetAnimBlockName(0x47));
        int idx = (int)(block - gAnimBlocks);
        if (block->isLoaded != 1) {
            RequestModel(idx + 25575, 8);
        } else {
            CAnimManager::AddAnimBlockRef(idx);
            m_bAnimBlockRefAdded = 1;
        }
    }
    if (!field_8 || !m_bAnimBlockRefAdded)
        return;
    CAnimBlendAssociation* c;
    switch (m_nSwimState) {
        case 5: {
            if (m_AnimID == 0x13c) {
                c = GetAssociation(p->m_rwObject, 0x13c);
                if (c) {
                    if (c->GetAnimTime() + c->timeStep >= SwimQuarterTime(c)) {
                        CAnimBlendAssociation* d = CAnimManager::BlendAnimation(p->m_rwObject, 0, 0x80, 8.0f);
                        d->flags |= 8;
                        m_AnimID = 0x80;
                    }
                } else {
                    m_nSwimState = 0;
                }
            } else if (m_AnimID == 0x80) {
                c = GetAssociation(p->m_rwObject, 0x80);
                if (c) {
                    float level = 0.0f;
                    if (GetWaterLevel(PLACEABLE_POS(p)->x, PLACEABLE_POS(p)->y, PLACEABLE_POS(p)->z, &level, true, 0)) {
                        if (level > PLACEABLE_POS(p)->z + 0.5f)
                            m_nSwimState = 0;
                    }
                } else {
                    m_nSwimState = 0;
                }
            } else {
                CAnimManager::BlendAnimation(p->m_rwObject, 0x47, 0x13c, 8.0f);
                m_AnimID = 0x13c;
                p->m_vecMoveSpeed.z = (float)(8.0 / p->m_mass);
                m_pEntity = CTaskSimpleClimb::TestForClimb(p, &climb_point, &climb_heading, &field_4c, 1);
                if (m_pEntity)
                    m_pEntity->RegisterReference(&m_pEntity);
            }
            break;
        }
        case 3: {
            if (m_AnimID != 0x139) {
                CAnimManager::BlendAnimation(p->m_rwObject, 0x47, 0x139, 8.0f);
                m_AnimID = 0x139;
                break;
            }
            c = GetAssociation(p->m_rwObject, 0x139);
            if (c) {
                if (c->GetAnimTime() == c->hier->totalTime)
                    m_nSwimState = 4;
            } else {
                m_nSwimState = 0;
            }
            break;
        }
        case 4: {
            if ((m_AnimID != 0x13a && m_AnimID != 0x13b) || m_fStateChanger < 0.0f) {
                c = GetAssociation(p->m_rwObject, 0x13a);
                if (!c) {
                    CAnimManager::BlendAnimation(p->m_rwObject, 0x47, 0x13a, 1000.0f);
                    if (m_AnimID != 0xe && m_AnimID != 0xbf) {
                        m_fStateChanger = -1.0f;
                    } else {
                        m_fStateChanger = -2.0f;
                    }
                    m_AnimID = 0x13a;
                    break;
                }
                if (!(m_fStateChanger < 0.0f && c->GetBlendAmount() >= 0.99f))
                    break;
                if (m_fStateChanger <= -2.0f)
                    m_fRotationX = 1.3962635f;
                else
                    m_fRotationX = SWIM_DIVE_UNDER_ANGLE * 3.1415927f / 180.0f;
                m_fStateChanger = 0.0f;
                break;
            }
            if (p->GetPlayerData() && ((CPlayerPed*)p)->GetButtonSprintResults(3) >= 1.0f) {
                c = GetAssociation(p->m_rwObject, 0x13a);
                if (!c || c->blendDelta < 0.0f || c->GetBlendAmount() == 0.0f)
                    c = CAnimManager::BlendAnimation(p->m_rwObject, 0x47, 0x13a, 4.0f);
                if (c->GetAnimTime() == c->hier->totalTime) {
                    c->Start(0.0f);
                    c->speed = SwimMax(0.7f, ((CPlayerPed*)p)->GetButtonSprintResults(3));
                }
                m_AnimID = 0x13a;
            } else {
                c = GetAssociation(p->m_rwObject, 0x13b);
                if (!c || c->blendDelta < 0.0f || c->GetBlendAmount() == 0.0f)
                    CAnimManager::BlendAnimation(p->m_rwObject, 0x47, 0x13b, 4.0f);
                m_AnimID = 0x13b;
            }
            break;
        }
        case 1: {
            if (m_AnimID != 0x137) {
                CAnimManager::BlendAnimation(p->m_rwObject, 0x47, 0x137, 2.0f);
                m_AnimID = 0x137;
                break;
            }
            c = GetAssociation(p->m_rwObject, 0x137);
            if (c) {
                if (p->IsPlayer())
                    c->speed = p->GetPlayerData()->m_fMoveBlendRatio;
                else if (field_10 > 0.0f && field_10 <= 1.0f)
                    c->speed = field_10;
            } else {
                m_nSwimState = 0;
            }
            break;
        }
        case 2: {
            if (m_AnimID != 0x138) {
                CAnimManager::BlendAnimation(p->m_rwObject, 0x47, 0x138, 2.0f);
                m_AnimID = 0x138;
                break;
            }
            c = GetAssociation(p->m_rwObject, 0x138);
            if (c) {
                if (p->GetPlayerData()) {
                    c->speed = SwimMax(1.0f, ((CPlayerPed*)p)->GetButtonSprintResults(2));
                } else if (field_10 > 1.0f) {
                    c->speed = SwimMin(1.5f, field_10 - 1.0f);
                }
            } else {
                m_nSwimState = 0;
            }
            break;
        }
        case 0: {
            if (m_AnimID == 0xe)
                break;
            if ((c = GetAssociation(p->m_rwObject, 0x137)) != 0)
                c->blendDelta = -1.0f;
            if ((c = GetAssociation(p->m_rwObject, 0x138)) != 0)
                c->blendDelta = -1.0f;
            if ((c = GetAssociation(p->m_rwObject, 0x139)) != 0)
                c->blendDelta = -4.0f;
            if ((c = GetAssociation(p->m_rwObject, 0x13a)) != 0)
                c->blendDelta = -2.0f;
            if ((c = GetAssociation(p->m_rwObject, 0x13b)) != 0)
                c->blendDelta = -2.0f;
            if ((c = GetAssociation(p->m_rwObject, 0x13c)) != 0)
                c->blendDelta = -4.0f;
            if ((c = GetAssociation(p->m_rwObject, 0x80)) != 0)
                c->blendDelta = -4.0f;
            m_AnimID = 0xe;
            break;
        }
        default:
            break;
    }
    if (p->GetPlayerData() && (p->GetPlayerData()->m_fMoveBlendRatio > 0.5f || m_nSwimState == 4))
        UpdateStatsWhenSwimming(m_nSwimState == 4, m_nSwimState == 2);
}

// Per-state water speed from the swim anims
// 0x6b7190
// Per-frame swim motion of the ped: a stroke vector (from the ped's +0x4d8 / +0x4dc
// speeds and its frame) is blended into the ped's +0x44..+0x4c, and the ped is kept on the water
// surface. The state (+0xa) picks the vector; the water-surface and climb logic follows.
void CTaskSimpleSwim::ProcessSwimmingResistance(CPed* ped) {
    CPed* p = ped;
    CVector stroke(0.0f, 0.0f, 0.0f);
    float heightBelowWater = -1.0f;
#ifdef GTA_PORT
    // Port: the stroke speed is the anim's root motion of one frame (proportional to gTimeStep) used as a speed
    // without dividing by the time step (the original has no division here, 0x6b7190): at the 120 fps of the port
    // CJ swims 4x slower than at 30. Rescaled to the speed at 30 fps (time step 50/30), the rate of the port's frame limiter.
    const float tsFix = (50.0f / 30.0f) / (gTimeStep > 0.001f ? gTimeStep : 0.001f);
#define SWIM_TS(v) ((v) * tsFix)
    // Port: the pitch rate decay (m_fStateChanger *= 0.95 a frame) ran 5.5x faster at 165 fps (docs/fps T13). It is
    // scaled to the 30 fps step; k == 1 (30 fps or slower) keeps 0.95.
    const float swimK = PortK();
    const float swimDecay = swimK == 1.0f ? 0.95f : powf(0.95f, swimK);
#define SWIM_DECAY swimDecay
#else
#define SWIM_TS(v) (v)
#define SWIM_DECAY 0.95f
#endif
    switch (this->m_nSwimState) {
        case 0:
        case 1:
        case 2: {
            CAnimBlendAssociation* a = GetAssociation(p->m_rwObject, 0x137);
            CAnimBlendAssociation* b = GetAssociation(p->m_rwObject, 0x138);
            float idleBlend = 1.0f;
            heightBelowWater = 0.0f;
            if (a) {
                heightBelowWater = a->GetBlendAmount() * 0.4f;
                idleBlend = 1.0f - a->GetBlendAmount();
            }
            if (b) {
                heightBelowWater = b->GetBlendAmount() * 0.2f + heightBelowWater;
                idleBlend = idleBlend - b->GetBlendAmount();
            }
            heightBelowWater += (0.0f > idleBlend ? 0.0f : idleBlend) * 0.55f;
            CMatrix* m = p->m_matrix;
            stroke += m->right * SWIM_TS(p->m_fAnimMovingShiftLocalX);
            stroke += m->up * SWIM_TS(p->m_fAnimMovingShiftLocalY);
            break;
        }
        case 5: {
            CAnimBlendAssociation* a = GetAssociation(p->m_rwObject, 0x80);
            if (!a)
                a = GetAssociation(p->m_rwObject, 0x13c);
            if (!a)
                return;
            if (a->GetAnimTime() < a->hier->totalTime && (a->GetBlendAmount() >= 1.0f || a->blendDelta > 0.0f)) {
                // Steam combines the float constants in double precision here and in the height calculation.
                float lift = p->m_mass * ((double)0.008f * 0.3f) * CTimer::GetTimeStep();
                p->ApplyMoveForceXYZ(0.0f, 0.0f, lift);
            }
            return;
        }
        case 3: {
            CMatrix* m = p->m_matrix;
            stroke += m->right * SWIM_TS(p->m_fAnimMovingShiftLocalX);
            stroke += m->up * SWIM_TS(p->m_fAnimMovingShiftLocalY);
            CAnimBlendAssociation* a = GetAssociation(p->m_rwObject, 0x139);
            if (a)
                stroke.z = (a->GetAnimTime() * -0.1f) / a->hier->totalTime;
            break;
        }
        case 4: {
            CMatrix* m = p->m_matrix;
            stroke += m->right * SWIM_TS(p->m_fAnimMovingShiftLocalX);
            stroke += (m->up * cosf(m_fRotationX)) * SWIM_TS(p->m_fAnimMovingShiftLocalY);
            stroke.z += __CIsin(m_fRotationX) * SWIM_TS(p->m_fAnimMovingShiftLocalY);
            stroke.z += 0.01f;
            break;
        }
        default:
            break;
    }
    // Steam damps the old velocity here.
    float s = powf(0.9f, CTimer::GetTimeStep());
    p->m_vecMoveSpeed = s * p->m_vecMoveSpeed + stroke * (1.0f - s);
    CVector step = p->m_vecMoveSpeed * CTimer::GetTimeStep();
    CVector next = *PLACEABLE_POS(p) + step;
    float surface = 0.0f;
    bool inWater = GetWaterLevel(next.x, next.y, PLACEABLE_POS(p)->z, &surface, true, 0);
    if (inWater) {
        if (m_nSwimState == 4 && !(m_fStateChanger < 0.0f)) {
            if (surface < PLACEABLE_POS(p)->z + 0.65f && m_fRotationX > 0.7853982f) {
                m_fStateChanger = 0.0f;
                m_nSwimState = 0;
            } else if (m_fRotationX < 0.0f) {
                float sn = sinf(m_fRotationX);
                float z = PLACEABLE_POS(p)->z - sn;
                if (surface < z + 0.65f) {
                    m_fStateChanger += 0.002f * CTimer::GetTimeStep();
                    if (m_fStateChanger > 0.05f)
                        m_fStateChanger = 0.05f;
                } else if (m_fStateChanger > 0.001f) {
                    m_fStateChanger *= SWIM_DECAY;
                } else {
                    m_fStateChanger = 0.0f;
                }
                m_fRotationX += m_fStateChanger * CTimer::GetTimeStep();
            } else if (surface < PLACEABLE_POS(p)->z + 0.65f) {
                if (m_fStateChanger > 0.025f)
                    m_fStateChanger *= SWIM_DECAY;
                if (m_fStateChanger < 0.025f)
                    m_fStateChanger = Min(0.025f, m_fStateChanger + 0.002f * CTimer::GetTimeStep());
                m_fRotationX += m_fStateChanger * CTimer::GetTimeStep();
                heightBelowWater = m_fRotationX / 0.7853982f * 0.75f * ((double)0.55f - 0.2f) + 0.2f;
            } else if (m_fStateChanger > 0.001f) {
                m_fStateChanger *= SWIM_DECAY;
            } else {
                m_fStateChanger = 0.0f;
            }
        }
        if (heightBelowWater > 0.0f) {
            surface -= heightBelowWater + PLACEABLE_POS(p)->z;
            float speed = surface / CTimer::GetTimeStep();
            speed = SwimMax(-0.1f * CTimer::GetTimeStep(), SwimMin(0.1f * CTimer::GetTimeStep(), speed));
            speed -= p->m_vecMoveSpeed.z;
            speed = SwimMax(-0.02f * CTimer::GetTimeStep(), SwimMin(0.02f * CTimer::GetTimeStep(), speed));
            p->m_vecMoveSpeed.z += speed;
        }
    }
    // Keep the ped above the bottom of the water test.
    if (PLACEABLE_POS(p)->z < -69.0f) {
        PLACEABLE_POS(p)->z = -69.0f;
        p->m_vecMoveSpeed.z = SwimMax(0.0f, p->m_vecMoveSpeed.z);
    }
}

// 0x6b7940
// The frame passed to RotateTorso is at ped +0x48c (m_apBones starts at +0x488).
void CTaskSimpleSwim::ApplyRollAndPitch(CPed* ped) {
    float ang[2] = {this->m_fAimingRotation, this->m_fUpperTorsoRotationX};
    ped->m_pedIK.RotateTorso(ped->m_apBones[1], ang, false);
    RwObject* root = ped->m_rwObject;
    RwMatrix* frame = root ? &root->parent->modelling : 0;
    CMatrix A(frame, false); // the constructor at 5b2770
    CMatrix B;                                 // a stack matrix, attached 0
    B.SetTranslate(0.0f, 0.0f, 0.0f);
    B.RotateY(this->m_fTurningRotationY);
    B.RotateX(this->m_fRotationX);
    A = A * B;
    A.UpdateRW();
    ped->UpdateRwFrame();
}


// Splashes, ripples, wake particles, water_swim bone effects
// 0x6b7ae0
// Draft, not matched. Swim effects: water splashes and ripples at the ped's feet (+0x14 frame, +0x4d8
// speed), the water_swim bone effects while the ped is in state 2, the climb-out splash (state 4) and
// the splash event (state 3). The per-state bone lookups and the random splash roll are transcribed.
void CTaskSimpleSwim::ProcessEffects(CPed* ped) {
    CPed* p = ped;
    float local_34, local_30, local_2c, local_18, local_14;
    CMatrix* mat = p->m_matrix;
    if (!mat) {
        local_14 = __CIcos(p->m_placement.heading);
        local_34 = -__CIsin(p->m_placement.heading);
        local_30 = local_14;
        local_2c = 0.0f;
    } else {
        local_34 = mat->up.x;
        local_30 = mat->up.y;
        local_2c = mat->up.z;
    }
    float* pfVar6 = mat ? &mat->pos.x : &p->m_placement.x;
    float fk = (float)0.4000000059604645;
    local_34 = pfVar6[0] + local_34 * fk;
    local_30 = pfVar6[1] + local_30 * fk;
    local_18 = pfVar6[2] + fk * local_2c;
    if (p->m_playerData == 0)
        local_2c = local_18 + (float)0.5;
    else
        local_2c = p->m_playerData->m_fWaterHeight;
    local_14 = local_30;
    if (this->m_nSwimState == 0) {
        RwMatrix* fx = RwMatrixCreate();
        fx->pos.x = local_34;
        fx->pos.y = local_30;
        fx->pos.z = local_2c;
        RwMatrixUpdate(fx);
        if (this->m_pFxSystem == 0) {
            float zero[3] = {0.0f, 0.0f, 0.0f};
            CFxSystem* ripple = gFxManager.CreateFxSystemByName("water_ripples", (CVector*)zero, fx, false);
            this->m_pFxSystem = ripple;
            if (ripple) {
                ripple->CopyParentMatrix();
                ripple->Play();
            }
        }
        if (this->m_pFxSystem != 0) {
            this->m_pFxSystem->SetMatrix(fx);
            this->m_pFxSystem->SetLocalParticles(1);
        }
        RwMatrixDestroy(fx);
    } else if (this->m_pFxSystem != 0) {
        this->m_pFxSystem->Kill();
        this->m_pFxSystem = 0;
    }
    short state = this->m_nSwimState;
    if (state != 3)
        this->m_bTriggerWaterSplash = 0;
    unsigned ev = 0;
    if (state == 1 || state == 2) {
        CMatrix* m = p->m_matrix;
        float vec[3] = {m->up.x, m->up.y, m->up.z};
        float a = GetAngleBetweenPoints(vec[0], vec[1], 0, 0);
        float b = LimitAngleDegrees(a);
        CFxPrtMult buf74(1.0f, 1.0f, 1.0f, 0.2f, 0.4f, 0.0f, 0.5f);
        float v58[3] = {0.0f, 0.0f, 0.0f};
        float v34[3] = {0.0f, 0.0f, 0.0f};
        gFx.prt_wake->AddParticle((CVector*)v34, (CVector*)v58, 0.0f, &buf74, b + (float)180.0, 1.2f, 0.6f, false);
        (&p->m_audio)->AddAudioEvent(0x4c, 0.0f, 1.0f, 0, 0, 0, 0);
        if (state != 2)
            return;
        RpHAnimHierarchy* root = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(p->m_rwObject);
        CVector* b18 = (CVector*)&RpHAnimHierarchyGetMatrixArray(root)[RpHAnimIDGetIndex(root, 0x18)].pos;
        CVector* b22 = (CVector*)&RpHAnimHierarchyGetMatrixArray(root)[RpHAnimIDGetIndex(root, 0x22)].pos;
        CVector* b35 = (CVector*)&RpHAnimHierarchyGetMatrixArray(root)[RpHAnimIDGetIndex(root, 0x35)].pos;
        CVector* b2b = (CVector*)&RpHAnimHierarchyGetMatrixArray(root)[RpHAnimIDGetIndex(root, 0x2b)].pos;
        float* wpos = p->m_matrix ? &p->m_matrix->pos.x : &p->m_placement.x;
        float wz = wpos[2];
        // The original checks the four bones one after the other (unrolled).
        if (AbsF(b18->z - wz) < (float)0.05000000074505806) {
            CFxSystem* fx = gFxManager.CreateFxSystemByName("water_swim", b18, 0, false);
            if (fx) {
                fx->PlayAndKill();
                (&p->m_audio)->AddAudioEvent(0x4a, 0.0f, 1.0f, 0, 0, 0, 0);
            }
        }
        if (AbsF(b22->z - wz) < (float)0.05000000074505806) {
            CFxSystem* fx = gFxManager.CreateFxSystemByName("water_swim", b22, 0, false);
            if (fx) {
                fx->PlayAndKill();
                (&p->m_audio)->AddAudioEvent(0x4a, 0.0f, 1.0f, 0, 0, 0, 0);
            }
        }
        if (AbsF(b35->z - wz) < (float)0.05000000074505806) {
            CFxSystem* fx = gFxManager.CreateFxSystemByName("water_swim", b35, 0, false);
            if (fx) {
                fx->PlayAndKill();
                (&p->m_audio)->AddAudioEvent(0x4a, 0.0f, 1.0f, 0, 0, 0, 0);
            }
        }
        if (AbsF(b2b->z - wz) < (float)0.05000000074505806) {
            CFxSystem* fx = gFxManager.CreateFxSystemByName("water_swim", b2b, 0, false);
            if (fx) {
                fx->PlayAndKill();
                (&p->m_audio)->AddAudioEvent(0x4a, 0.0f, 1.0f, 0, 0, 0, 0);
            }
        }
        return;
    } else {
        if (state != 3) {
            if (state != 4)
                return;
            int chance = 5;
            if (p->IsPlayer()) {
                float breath = (float)((double)p->m_playerData->m_fBreath / GetStatModifier(8));
                chance = (int)((100.0 - breath * 100.0) / 3.0);
            }
            int roll = RandomRange(0, 100);
            if (chance <= roll)
                return;
            RpHAnimHierarchy* root = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(p->m_rwObject);
            RwMatrix* base = RpHAnimHierarchyGetMatrixArray(root);
            float bone[4] = {base[3].pos.x, base[3].pos.y, base[3].pos.z, 0.0f};
            static CFxPrtMult fxMults(1.0f, 1.0f, 1.0f, 0.25f, 0.3f, 0.0f, 0.5f); // 0xca6d68 (guard 0xca6d84)
            float v40[3] = {0.0f, 0.0f, 2.0f};
            gFx.prt_bubble->AddParticle((CVector*)bone, (CVector*)v40, 0.0f, &fxMults, (-1.0f), 1.2f, 0.6f, false);
            return;
        }
        if (this->m_bTriggerWaterSplash != 0)
            return;
        float sp[3] = {local_34, local_30, local_2c};
        gFx.TriggerWaterSplash((CVector*)sp);
        this->m_bTriggerWaterSplash = 1;
        ev = 0x4b;
    }
    (&p->m_audio)->AddAudioEvent((int)ev, 0.0f, 1.0f, 0, 0, 0, 0);
}

// Ped is unused there too
// 0x6b7a70
void CTaskSimpleSwim::CreateFxSystem(CPed* ped, RwMatrix* parent) {
    float pos[3] = {0.0f, 0.0f, 0.0f};
    m_pFxSystem = gFxManager.CreateFxSystemByName("water_ripples", (CVector*)pos, parent, false);
    if (m_pFxSystem) {
        m_pFxSystem->CopyParentMatrix();
        m_pFxSystem->Play();
    }
}

// 0x6b7ac0
void CTaskSimpleSwim::DestroyFxSystem() {
    if (m_pFxSystem) {
        m_pFxSystem->Kill();
        m_pFxSystem = 0;
        return;
    }
}

// This unit inlines the ctor (0x6b23a0 is its out-of-line copy, in TaskSimplePlayerOnFoot.cpp): it saw an inline definition.
inline CTaskSimplePlayerOnFoot::CTaskSimplePlayerOnFoot() {
    m_PlayerIdlesAnimBlockId = CAnimManager::GetAnimationBlockIndex("playidles");
    field_14 = 0.0f;
    m_FrameCounter = CTimer::m_FrameCounter;
    field_10 = 0;
    m_LookingAtEntity = 0;
}

// 0x6b8160
CTask* CTaskSimplePlayerOnFoot::Clone() { return new CTaskSimplePlayerOnFoot(); }

// 0x6b8200
CTask* CTaskSimpleSwim::Clone() { return new CTaskSimpleSwim(&m_vecPos, m_pPed); }

// 0x6b82a0 target: ??_GCTaskSimpleSwim@@UAEPAXI@Z

// 0x6b82d0
bool CTaskSimpleSwim::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (priority == 2) {
        CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 1000.0f);
        ped->m_nMoveState = 1;
        ped->m_nSwimmingMoveState = 1;
        if (m_AnimID != 0xbf) {
            CAnimBlendAssociation* anim = GetAssociation(ped->m_rwObject,m_AnimID);
            if (anim)
                anim->blendDelta = -1000.0f;
        }
        ped->ResetTurnSpeed();
        if (m_pFxSystem) {
            m_pFxSystem->Kill();
            m_pFxSystem = 0;
        }
        return true;
    } else if (event) {
        if (event->GetEventPriority() >= 0x47 ||
            (event->GetEventType() == 9 && ((CEventDamage*)event)->response.field_8 && ((CEventDamage*)event)->m_bAddToEventGroup)) {
        if (m_pFxSystem) {
            m_pFxSystem->Kill();
            m_pFxSystem = 0;
        }
        return true;
        }
        return false;
    }
    return false;
}

// Each frame: out of the water (the ped climbs out onto field_38), or finished (field_54 > 15 or in a
// vehicle: the end anim plays and the fx stops), or swimming on: the player's dive timer / heading,
// anim speed and breath speech; other peds are hurt once (weapon 0x35) when diving
// 0x6b8390
bool CTaskSimpleSwim::ProcessPed(CPed* ped) {
    if (m_pEntity) {
        CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 8.0f);
        ped->m_nMoveState = 1;
        ped->m_nSwimmingMoveState = 1;
    } else if (m_fSwimStopTime > SWIM_STOP_TIME || (ped->m_nPedFlags & 0x100)) {
        CAnimBlendAssociation* anim = 0;
        if (m_AnimID != 0xbf)
            anim = GetAssociation(ped->m_rwObject,m_AnimID);
        int id = 3;
        ped->m_nSwimmingMoveState = 1;
        ped->m_nMoveState = 1;
        if (anim) {
            if (anim->animId == 0x80)
                anim->flags |= 8;
            else
                anim->blendDelta = -4.0f;
            if (m_AnimID == 0x137) {
                id = 0;
                ped->m_nSwimmingMoveState = 4;
                ped->m_nMoveState = 4;
            } else if (m_AnimID == 0x138) {
                id = 1;
                ped->m_nSwimmingMoveState = 6;
                ped->m_nMoveState = 6;
            }
        }
        CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, id, 4.0f);
        ped->ResetTurnSpeed();
    } else {
        ped->m_nPedFlags &= ~0x200u;
        if (ped->IsPlayer()) {
            float v;
            if (m_nTimeStep > 0 && m_nSwimState != 4) {
                ProcessControlAI(ped);
                unsigned t = GetTimeElapsedInMilliseconds();
                if (m_nTimeStep > t)
                    m_nTimeStep -= t;
                else
                    m_nTimeStep = 0;
                CVector d = m_vecPos - *PLACEABLE_POS(ped);
                ped->m_playerData->m_fMoveBlendRatio = d.Magnitude2D();
                if (ped->m_playerData->m_fMoveBlendRatio < 0.5f) {
                    ped->m_playerData->m_fMoveBlendRatio = 0.0f;
                    CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 4.0f);
                    ped->ResetTurnSpeed();
                    DestroyFxSystem();
                    return true;
                }
                if (ped->m_playerData->m_fMoveBlendRatio > 1.0f)
                    ped->m_playerData->m_fMoveBlendRatio = 1.0f;
            } else {
                ProcessControlInput((CPlayerPed*)ped);
                m_nTimeStep = 0;
            }
            v = 1.0f;
            char flag = 0;
            if (m_nSwimState == 4) {
                flag = 1;
                CAnimBlendAssociation* a = GetAssociation(ped->m_rwObject,0x13a);
                if (a)
                    v = (float)(a->speed * a->blendAmount + 1.0);
            }
            ((CPlayerPed*)ped)->HandlePlayerBreath(flag, v);
            if (field_8 && m_nSwimState != 4 &&
                ped->GetPlayerData()->m_fBreath < GetStatModifier(8) * 0.5f)
                ped->Say(0x164, 0, 1.0f, 0, 0, 0);
            ped->SetMoveState(0);
        } else {
            ProcessControlAI(ped);
            if (m_nSwimState == 4) {
                CDamageCalc dc(0, gTimeStep, 0x35, 3, false);
                CEventDamage ev(0, gTimeMs, 0x35, 3, 0, 0, (ped->m_nPedFlags >> 8) & 1);
                if (ev.AffectsPed(ped))
                    dc.ComputeDamageResponse(ped, &ev.response, true);
                else
                    ev.response.field_a = 1;
                ped->GetIntelligence()->GetEventGroup()->Add(&ev, false);
            }
        }
        ProcessSwimAnims(ped);
        ProcessSwimmingResistance(ped);
        ProcessEffects(ped);
        return false;
    }
    if (m_pFxSystem) {
        m_pFxSystem->Kill();
        m_pFxSystem = 0;
    }
    return true;
}
