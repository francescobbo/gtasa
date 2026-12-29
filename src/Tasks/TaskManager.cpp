#define CEVENT_EDITABLE_DTOR_OUT_OF_LINE // CEventSoundQuiet dtor calls the base dtor 0x4b3c80
// 0x6ac4b8-0x6ae120: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "Vector.h"
#include "Entity.h"
#include "Matrix.h"
#include "Entity.h"
#include "Physical.h"
#include "Ped.h"
#include "Vehicle.h"
#include "EventGroup.h"
#include <math.h>
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "events/EventClasses.h"
#include "Pad.h"
#include "TaskManager.h"
#include "Timer.h"
#include "Zone.h"
#include "ColPoint.h"
#include "ControllerCameraDrafts.h"
#include "World.h"
#include "events/EventGlobalGroup.h"

// --- for CTaskSimpleInAir::ProcessPed (0x6ac750)
float CTaskSimpleInAir::ms_fMaxStuckVelocity = -0.05f; // 0x948de4 (-0.05)
int CTaskSimpleInAir::ms_iNumStuckFallingFramesBeforeQuitting = 10; // 0x948de0 (10)
float CTaskSimpleClimb::ms_fAtEdgeOffsetVert; // 0xca66b0
float CTaskSimpleClimb::ms_fAtEdgeOffsetHorz = -0.4f; // 0x948e0c (-0.4)
float CTaskSimpleClimb::ms_fHangingOffsetHorz = -0.4f; // 0x948e04
float CTaskSimpleClimb::ms_fHangingOffsetVert = -1.1f; // 0x948e08
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TaskManager = 0.0004f; // 0x94907c
// 0x89c230 target: ??__EgGameAccelerationConstX10_TaskManager@@YAXXZ
float gGameAccelerationConstX10_TaskManager = gGameAccelerationConst_TaskManager * 10.0; // 0xca6d5c

// This unit inlines the dtor (0x5faa00 is its out-of-line copy, in PedMethods.cpp).
#ifndef GTA_PORT // the port keeps one body: PedMethods.cpp
inline CEventSoundQuiet::~CEventSoundQuiet() {
    if (m_entity)
        m_entity->CleanUpOldReference(&m_entity);
}
#endif

// an entity found by 0x6abe20 for targetPos; for a vehicle, ped or object (types 2..4) the point is moved
// into the entity's frame and grabHeading is turned by its heading. A second search from 0.4 behind that point
// (raised by 0xca66b0) that finds something sets *grabHeading to -9999.9 and returns 0
// 0x6ac4c0
CEntity* CTaskSimpleClimb::TestForClimb(CPed* ped, CVector* targetPos, float* grabHeading, unsigned char* surfaceType, int launch) {
    CVector out;
    CEntity* e = CTaskSimpleClimb_ScanToGrab(ped, targetPos, grabHeading, surfaceType, launch, 0, 0, 0);
    if (!e)
        return 0;
    CVector p = *targetPos;
    float heading = *grabHeading;
    if (e->m_type > 1 && e->m_type < 5) {
        if (!e->m_matrix) { // GetMatrix (0x410120) and GetHeading (0x444b40) inlined
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CVector t;
        p = *MultiplyMatrixWithVector(&t, e->m_matrix, &p);
        heading += e->m_matrix ? atan2(-e->m_matrix->up.x, e->m_matrix->up.y) : e->m_placement.heading;
    }
    p.x = p.x - sinf(heading) * CTaskSimpleClimb::ms_fAtEdgeOffsetHorz;
    p.y = cosf(heading) * CTaskSimpleClimb::ms_fAtEdgeOffsetHorz + p.y;
    p.z = CTaskSimpleClimb::ms_fAtEdgeOffsetVert + p.z;
    {
        float f2;
        unsigned char b2;
        if (!CTaskSimpleClimb_ScanToGrab(ped, &out, &f2, &b2, 0, 1, 0, &p))
            return e;
    }
    *grabHeading = -9999.9f;
    return 0;
}

// 0x6ac610
bool CTaskSimpleClimb::TestForVault(CPed* ped, CVector* pos, float heading) {
    CVector p = *pos;
    p.x = p.x - sinf(heading) * CTaskSimpleClimb::ms_fAtEdgeOffsetHorz;
    p.y = cosf(heading) * CTaskSimpleClimb::ms_fAtEdgeOffsetHorz + p.y;
    p.z = CTaskSimpleClimb::ms_fAtEdgeOffsetVert + p.z;
    if ((m_ClimbEntity->m_type & 7) != 2) {
        CVector out;
        float f2;
        unsigned char b2;
        if (!CTaskSimpleClimb_ScanToGrab(ped, &out, &f2, &b2, 0, 0, 1, &p))
            return true;
    }
    return false;
}
// 0x6ac6c0
bool __stdcall TestForStandUp(CPed* ped, CVector* pos, float heading) {
    CVector p = *pos;
    p.x = p.x - sinf(heading) * CTaskSimpleClimb::ms_fAtEdgeOffsetHorz;
    p.y = cosf(heading) * CTaskSimpleClimb::ms_fAtEdgeOffsetHorz + p.y;
    p.z = CTaskSimpleClimb::ms_fAtEdgeOffsetVert + p.z;
    CVector out;
    float f2;
    unsigned char b2;
    if (CTaskSimpleClimb_ScanToGrab(ped, &out, &f2, &b2, 0, 1, 0, &p))
        return false;
    return true;
}

// 0x6ac750
bool CTaskSimpleInAir::ProcessPed(CPed* p) {
    CPed* ped = p;
    CVector pos;
    float zStop;
    {
        float y = ped->m_matrix->pos.y;
        float z = ped->m_matrix->pos.z;
        pos.x = ped->m_matrix->pos.x;
        pos.y = y;
        pos.z = z;
        zStop = ped->m_matrix->pos.z - 4.0f;
    }
    if (((CTaskTimer*)&timer_start)->IsOutOfTime() && ped->m_pedState != 0x27 &&
        ped->m_vecMoveSpeed.z * 50.0f <= -20.0f) {
        if (ped->IsPlayer())
            ped->Say(0x166, 0, 1.0f, 0, 0, 0);
        else
            ped->Say(0x15a, 0, 1.0f, 0, 0, 0);
        timer_set = 0;
    }
    if (!m_pAnim) {
        ped->m_nPedFlags |= 0x200;
        if (m_bUsingJumpGlide) {
            m_pAnim = GetAssociation(ped->m_rwObject, 0x76);
            if (!m_pAnim)
                m_pAnim = GetAssociation(ped->m_rwObject, 0x80);
            if (!m_pAnim || (m_pAnim->GetBlendAmount() < 1.0f && m_pAnim->blendDelta <= 0.0f))
                CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x76, 4.0f); // sic: not stored
        } else if (m_bUsingFallGlide) {
            if (ped->m_vecMoveSpeed.z <= 0.0f) {
                m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x79, 4.0f);
                m_pAnim->SetDeleteCallback((AnimCallback)CTaskSimpleInAir::DeleteInAirAnimCB, this);
                m_pAnim->blendDelta = 0.5f;
                m_pAnim->blendAmount = 1.0f;
            }
        } else {
            if (!m_pAnim)
                m_pAnim = GetAssociation(ped->m_rwObject, 0x80);
            if (!m_pAnim || (m_pAnim->GetBlendAmount() < 1.0f && m_pAnim->blendDelta <= 0.0f))
                m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x79, 4.0f);
        }
        if (m_pAnim)
            m_pAnim->SetDeleteCallback((AnimCallback)CTaskSimpleInAir::DeleteInAirAnimCB, this);
    }
    CAnimBlendAssociation* a = m_pAnim;
    if (a && a->animId == 0x80 && !(ped->m_nPedFlags & 1) && a->currentTime < a->hier->totalTime &&
        (a->GetBlendAmount() >= 1.0f || a->blendDelta > 0.0f)) {
        float f = ped->m_mass * 0.0028000000853091456 * gTimeStep;
        ped->ApplyMoveForceXYZ(0.0f, 0.0f, f);
    } else if ((ped->m_vecMoveSpeed.z <= 0.0f ||
                (ped->m_vecMoveSpeed.x == 0.0f && ped->m_vecMoveSpeed.y == 0.0f && ped->m_vecMoveSpeed.z == 0.0f)) &&
               (m_bUsingFallGlide || (ped->m_pedState != 0x36 && ped->m_pedState != 0x37))) {
        if (ped->m_vecMoveSpeed.z < m_fMinZSpeed)
            m_fMinZSpeed = ped->m_vecMoveSpeed.z;
        CColPoint col;
        CEntity* hitEnt;
        bool hit = ped->m_nPedFlags & 1;
        if (!hit)
            hit = ProcessVerticalLine(&pos, zStop, &col, &hitEnt, true, true, false, true, false, false, 0);
        if (m_bUsingFallGlide) {
            if (ped->m_vecMoveSpeed.z <= 0.0f && ped->m_vecMoveSpeed.z > CTaskSimpleInAir::ms_fMaxStuckVelocity) {
#ifdef GTA_PORT
                // Port: the stuck-falling limit counted frames (docs/fps T1); counted on 30 fps ticks.
                if (Port30Tick())
                    ++m_nProcessCounter;
                if (m_nProcessCounter > CTaskSimpleInAir::ms_iNumStuckFallingFramesBeforeQuitting) {
#else
                if (++m_nProcessCounter > CTaskSimpleInAir::ms_iNumStuckFallingFramesBeforeQuitting) {
#endif
                    ped->m_nPedFlags |= 1;
                    hit = true;
                }
            } else
                m_nProcessCounter = 0;
        }
        if (!hit) {
            if (ped->m_pedState != 0x27 && ped->m_vecMoveSpeed.z < (double)-0.1f && m_pAnim &&
                m_pAnim->animId != 0x78 && m_pAnim) {
                m_pAnim->SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x78, 4.0f);
                m_pAnim->SetDeleteCallback((AnimCallback)CTaskSimpleInAir::DeleteInAirAnimCB, this);
            }
        } else {
            if (ped->m_matrix->pos.z - col.point.z < (double)1.3f || (ped->m_nPedFlags & 1) || ped->m_attachedTo) {
                if (m_pAnim && m_bUsingFallGlide) {
                    m_pAnim->blendDelta = -1000.0f;
                    m_pAnim->flags |= 4;
                    m_pAnim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                    m_pAnim = 0;
                }
                ped->m_nPedFlags &= ~0x200;
                return true;
            }
        }
    } else if (!m_bUsingFallGlide && m_Parent) {
        CTask* gp = m_Parent->m_Parent;
        if (gp && gp->GetTaskType() == 0xd3) {
        CMatrix* m = ped->m_matrix;
        float d = m->up.y * ped->m_vecMoveSpeed.y + m->up.x * ped->m_vecMoveSpeed.x +
                  m->up.z * ped->m_vecMoveSpeed.z;
        if (d < (double)0.05f && m_nProcessCounter < 1000) {
            float f = ((double)0.05f - d) * ped->m_mass;
            CVector v;
            v.x = m->up.x * f;
            v.y = m->up.y * f;
            v.z = f * m->up.z;
            ped->ApplyMoveForce(v);
            m_nProcessCounter += GetTimeElapsedInMilliseconds();
        }
        }
    }
    if (m_bUsingJumpGlide && !m_pClimbEntity && ped->m_pedState != 0x36 && ped->m_pedState != 0x37 &&
        ped->IsPlayer() && !gCurrArea && ped->m_vecMoveSpeed.z > (double)-0.2f &&
        ped->m_vecMoveSpeed.Magnitude2D() > (double)0.05f) {
        CTaskComplexInAirAndLand* t = 0;
        if (m_Parent && m_Parent->GetTaskType() == 0xf0) {
            t = (CTaskComplexInAirAndLand*)m_Parent;
            if (t && t->m_bInvalidClimb)
                return false;
        }
        m_pClimbEntity = CTaskSimpleClimb::TestForClimb(ped, (CVector*)&field_8, &m_fAngle, &m_nSurfaceType, 0);
        if (m_pClimbEntity) {
            m_pClimbEntity->RegisterReference(&m_pClimbEntity);
            return false;
        }
        if (m_fAngle < -1000.0 && t)
            t->m_bInvalidClimb = 1;
    }
    return false;
}

// 0x6acd70
bool CTaskSimpleJump::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (m_bIsFinished) {
        if ((ped->IsPlayer() || m_bCanClimb) && !gCurrArea) {
            m_pClimbEntity = CTaskSimpleClimb::TestForClimb(p, &climb_pos, &climb_angle, (unsigned char*)&climb_surface, 1);
        }
        if (!m_pClimbEntity) {
            CheckIfJumpBlocked(p);
        }
        if (!field_21) {
            Launch(p);
            return true;
        }
        if (ped->IsPlayer()) {
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            CEventSoundQuiet ev((CEntity*)p, 45.0f, -1, &zero);
            GetEventGlobalGroup()->Add((CEvent*)&ev, 0);
        }
        return true;
    }
    if (!m_pAnim) {
        if (StartLaunchAnim(p)) {
            field_23 = 1;
        } else {
            field_23 = 0;
            return true;
        }
    }
    return *(bool*)&m_bIsFinished;
}

// 0x6aced0
bool CTaskSimpleClimb::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (m_HasFinished) {
        if (((CPhysical*)ped)->m_ignoredCollisionEntity == this->m_ClimbEntity)
            ((CPhysical*)ped)->m_ignoredCollisionEntity = 0;
        return true;
    }
    CEntity* target = this->m_ClimbEntity;
    unsigned char targetType = 0;
    if (!target ||
        ((targetType = target->m_type & 7) == 4 && (target->m_flags & targetType) == 0 &&
         (target->m_flags & 0x40000) == 0 &&
         (*(unsigned char*)&((CPhysical*)target)->m_physicalFlags & targetType) == 0) ||
        (targetType == 2 && ((CVehicle*)target)->m_nVehicleSubType == 6 &&
         ((CPhysical*)target)->m_vecMoveSpeed.Magnitude() > 0.1f)) {
        MakeAbortable(ped, 1, 0);
        return true;
    }
    if (targetType == 2)
        ((CPhysical*)ped)->m_ignoredCollisionEntity = target;

    if (!m_Anim || m_HasToChangeAnimation != 0) {
        StartAnim(ped);
        StartSpeech(ped);
    }

    float heading = this->m_HandholdHeading;
    CVector climbPos = this->m_vecHandholdPos;

    target = this->m_ClimbEntity;
    unsigned char t = target->m_type & 7;
    if (t > 1 && t < 5) {
        if (!target->m_matrix) {
            target->AllocateMatrix();
            target->m_placement.UpdateMatrix(target->m_matrix);
        }
        CVector tmp;
        climbPos = *MultiplyMatrixWithVector(&tmp, target->m_matrix, &climbPos);
        target = this->m_ClimbEntity;
        float h = target->m_matrix ? atan2(-target->m_matrix->up.x, target->m_matrix->up.y)
                                   : target->m_placement.heading;
        heading += h;
    }

    bool blendDone = false;
    if (m_HasToChangePosition != 0 && m_Anim && m_Anim->blendAmount == 1.0f) {
        blendDone = true;
        m_HasToChangePosition = 0;
        m_HeightForPos = m_HeightForAnim;
    }

    signed char state = this->m_HeightForPos;
    if (state >= 1) {
        float offHoriz = 0.0f;
        float offZ = 0.0f;
        switch (state) {
            case 1:
            case 2:
                offHoriz = CTaskSimpleClimb::ms_fHangingOffsetHorz;
                offZ = CTaskSimpleClimb::ms_fHangingOffsetVert;
                break;
            case 3:
            case 5:
                offHoriz = CTaskSimpleClimb::ms_fAtEdgeOffsetHorz;
                offZ = CTaskSimpleClimb::ms_fAtEdgeOffsetVert;
                break;
            case 4:
                offHoriz = CTaskSimpleClimb::ms_fStandUpOffsetHorz;
                offZ = CTaskSimpleClimb::ms_fStandUpOffsetVert;
                break;
            case 6:
                offHoriz = CTaskSimpleClimb::ms_fVaultOffsetHorz;
                offZ = CTaskSimpleClimb::ms_fVaultOffsetVert;
                break;
        }

        CVector targetPos = climbPos;
        targetPos.x -= sinf(heading) * offHoriz;
        targetPos.y += cosf(heading) * offHoriz;
        targetPos.z += offZ;

        CVector* pedPos = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
        CVector diff = targetPos - *pedPos;
        float distSq = diff.MagnitudeSqr();

        CVector targetVel = CVector(0.0f, 0.0f, 0.0f);
        if ((target->m_flags & 4) == 0 && (target->m_flags & 0x40000) == 0) {
            unsigned char tt = target->m_type & 7;
            if (tt > 1 && tt < 5) {
                CVector* tPos = target->m_matrix ? &target->m_matrix->pos : target->m_placement.GetPos();
                CVector rel = targetPos - *tPos;
                targetVel = ((CPhysical*)target)->GetSpeedAtPoint(rel);
            }
        }

        if (blendDone) {
            ((CPhysical*)ped)->SetPosnV(&targetPos);
            ped->m_vecMoveSpeed = targetVel;
        } else if (distSq >= 0.1f) {
            ped->m_nPedFlags &= ~1u;
#ifdef GTA_PORT
            // Port: the ped closed 25 % of the distance each frame, 2.4x faster at 165 fps (docs/fps T12). The
            // fraction is scaled to the 30 fps step (0.25 at 30 fps or slower); the speed clamp stays.
            float k = PortK();
            ped->m_vecMoveSpeed = (diff * (k == 1.0f ? 0.25f : 1.0f - powf(0.75f, k))) / gTimeStep;
#else
            ped->m_vecMoveSpeed = (diff * 0.25f) / gTimeStep;
#endif
            float mag = ped->m_vecMoveSpeed.Magnitude();
            if (mag > 0.20000000298023224f) {
                ped->m_vecMoveSpeed = ped->m_vecMoveSpeed * (0.20000000298023224f / mag);
            }
            ped->m_vecMoveSpeed += targetVel;
            if ((m_Anim->flags & 1) == 0 || m_Anim->animId == 0x81) {
                short& timer = this->m_GetToPosCounter;
                timer = (short)(timer + (short)GetTimeElapsedInMilliseconds());
                if (timer > 1000 || (m_Anim->animId == 0x81 && timer > 500)) {
                    field_c = 1;
                    MakeAbortable(ped, 1, 0);
                    ped->ApplyMoveForce(ped->m_matrix->up * (ped->m_mass * -0.1f));
                }
            }
        } else {
            ped->m_nPedFlags &= ~1u;
            ped->m_vecMoveSpeed = diff / gTimeStep;
            ped->m_vecMoveSpeed += targetVel;
            if ((m_Anim->flags & 1) == 0 && m_HeightForAnim == 3) {
                if (TestForVault(ped, &climbPos, heading)) {
                    m_HeightForAnim = 5;
                    m_HasToChangeAnimation = 1;
                } else {
                    m_Anim->flags |= 1;
                }
            }
        }
    }

    if (blendDone && (m_HeightForPos == 4 || m_HeightForPos == 6)) {
        m_HasFinished = 1;
        ped->m_nPedFlags &= ~0x600u;
        static float CLIMB_VAULT_FALL_SPEED_Y = 0.02f;  // 0x94906c
        static float CLIMB_VAULT_FALL_SPEED_Z = -0.05f; // 0x949068
        if (m_HeightForPos == 6) {
            ped->m_nPedFlags = (ped->m_nPedFlags & ~1u) | 2u;
            ped->m_vecMoveSpeed = ped->m_matrix->up * CLIMB_VAULT_FALL_SPEED_Y + CVector(0.0f, 0.0f, CLIMB_VAULT_FALL_SPEED_Z);
        } else {
            ped->m_nPedFlags |= 3u;
            ped->m_vecMoveSpeed =
                ped->m_matrix->up * 0.05000000074505806 + CVector(0.0f, 0.0f, -0.009999999776482582);
        }
        if (ped->IsPlayer()) {
            CVector zero = CVector(0.0f, 0.0f, 0.0f);
            CEventSoundQuiet ev((CEntity*)p, 50.0f, -1, &zero);
            GetEventGlobalGroup()->Add((CEvent*)&ev, 0);
        }
        if (m_Anim)
            m_Anim->blendDelta = -8.0f;
        if (((CPhysical*)ped)->m_ignoredCollisionEntity == this->m_ClimbEntity)
            ((CPhysical*)ped)->m_ignoredCollisionEntity = 0;
        return true;
    }

    CPad* pad = 0;
    if (ped->IsPlayer())
        pad = ped->GetPad();

    if (m_Anim && m_Anim->blendAmount == 1.0f) {
        bool advance = false;
        switch (m_Anim->animId) {
            case 0x80: {
                float tNext = m_Anim->timeStep + m_Anim->currentTime;
                float dur = m_Anim->hier->totalTime;
                if (dur <= tNext) {
                    if (!m_HasToForceClimb && (!pad || !pad->GetJump())) {
                        StartAnim(ped);
                    } else {
                        m_HeightForAnim++;
                        m_HasToChangeAnimation = 1;
                        StartAnim(ped);
                    }
                }
                break;
            }
            case 0x81:
                if (m_HasToForceClimb || !pad || pad->GetJump())
                    advance = true;
                break;
            case 0x82:
            case 0x83:
                if (m_Anim->hier->totalTime == m_Anim->currentTime)
                    advance = true;
                break;
            case 0x85: {
                float tNext = m_Anim->timeStep + m_Anim->currentTime;
                float dur = m_Anim->hier->totalTime;
                if (dur <= tNext)
                    advance = true;
                break;
            }
            default:
                if (m_Anim->hier->totalTime == m_Anim->currentTime) {
                    if ((pad && pad->JumpJustDown()) || m_HasToForceClimb)
                        advance = true;
                }
                break;
        }
        if (advance) {
            m_HeightForAnim++;
            m_HasToChangeAnimation = 1;
        }
    }

    if (pad && pad->GetExitVehicle()) {
        MakeAbortable(ped, 1, 0);
    } else {
        signed char curState = this->m_HeightForPos;
        if ((curState == 3 || curState == 5) && m_Anim && (m_Anim->flags & 1)) {
            if (!TestForStandUp(ped, &climbPos, heading)) {
                MakeAbortable(ped, 1, 0);
            }
        } else if (m_HeightForAnim == 3 && curState < 3 && TestForVault(ped, &climbPos, heading)) {
            m_HeightForAnim = 5;
        }
    }

    ped->m_fAimingRotation = heading;
    ped->m_fCurrentRotation = heading;
    ((CPhysical*)ped)->SetOrientation(0.0f, 0.0f, heading);
    return false;
}

// CTask has no declarations of the complex / simple virtuals: slot 7 is SetSubTask for a complex task and ProcessPed
// for a simple one, slots 8..10 are complex only; the task manager calls them on the base pointer, so they are cast.
// 0x6ad840
CTaskManager::CTaskManager(CPed* ped) {
    this->ped = ped;
    primary[0] = 0;
    primary[1] = 0;
    primary[2] = 0;
    primary[3] = 0;
    primary[4] = 0;
    secondary[0] = 0;
    secondary[1] = 0;
    secondary[2] = 0;
    secondary[3] = 0;
    secondary[4] = 0;
    secondary[5] = 0;
}

// 0x6ad880
CTaskManager::~CTaskManager() {
    for (int i = 0; i < 5; i++) {
        if (primary[i])
            delete primary[i];
        primary[i] = 0;
    }
    CTask** t = secondary;
    for (int i = 6; i != 0; i--, t++) {
        if (*t)
            delete *t;
        *t = 0;
    }
}

// 0x6ad8d0
CTask* CTaskManager::GetActiveTask() {
    for (int i = 0; i < 5; i++) {
        if (primary[i]) {
            return primary[i];
        }
    }
    return 0;
}

static inline CTask* FirstPrimaryTask(CTask* const* primary) {
    for (int i = 0; i < 5; i++) {
        if (primary[i])
            return primary[i];
    }
    return 0;
}

// 0x6ad8f0
CTask* CTaskManager::FindActiveTaskByType(int type) {
    CTask* found = 0;
    if (CTask* t = FirstPrimaryTask(primary)) {
        for (; t && !found; t = t->GetSubTask())
            if (t->GetTaskType() == type)
                found = t;
        if (found)
            return found;
    }
    CTask** slot = secondary;
    for (int j = 0; j < 6; ++j, ++slot) {
        for (CTask* t = *slot; t && !found; t = t->GetSubTask())
            if (t->GetTaskType() == type)
                found = t;
    }
    return found;
}

// 0x6ad990
CTask* CTaskManager::FindTaskByTypeInSlot(int slot, int type) {
    CTask* found = 0;
    for (CTask* t = primary[slot]; t && !found; t = t->GetSubTask())
        if (t->GetTaskType() == type)
            found = t;
    return found;
}

// 0x6ad9d0
CTask* CTaskManager::GetTaskSecondary(int slot) { return secondary[slot]; }

// 0x6ad9e0
bool CTaskManager::HasTaskSecondary(CTask* t) {
    bool found = false;
    for (int i = 0; i < 6; i++)
        if (t == secondary[i]) {
            found = true;
            break;
        }
    return found;
}
// deletes every primary and secondary task
// 0x6ada10
void CTaskManager::Flush() {
    for (int i = 0; i < 5; i++) {
        if (primary[i])
            delete primary[i];
        primary[i] = 0;
    }
    for (int i = 0; i < 6; i++) {
        if (secondary[i])
            delete secondary[i];
        secondary[i] = 0;
    }
}

// aborts (priority 2) and deletes every task that agrees
// 0x6ada60
void CTaskManager::FlushImmediately() {
    for (int i = 0; i < 5; i++) {
        if (primary[i] && primary[i]->MakeAbortable(ped, 2, 0)) {
            if (primary[i])
                delete primary[i];
            primary[i] = 0;
        }
    }
    CTask** t = secondary;
    for (int j = 6; j != 0; j--, t++) {
        if (*t && (*t)->MakeAbortable(ped, 2, 0)) {
            if (*t)
                delete *t;
            *t = 0;
        }
    }
}

// a finished sub task: the next one of the nearest parent that has one
// 0x6adae0
void CTaskManager::ParentTaskUpdated(CTask* t) {
    for (; t; t = t->m_Parent) {
        CTask* n = ((CTaskComplex*)t)->CreateNextSubTask(ped);
        if (n) {
            ((CTaskComplex*)t)->SetSubTask(n);
            AddSubTasks(n);
            return;
        }
        ((CTaskComplex*)t)->SetSubTask(0);
    }
}
// 0x6adb30
CTask* CTaskManager::GetSimplestTaskOf(CTask* t) {
    CTask* last = 0;
    for (; t; t = t->GetSubTask())
        last = t;
    return last;
}

// the chain of first sub tasks down to a simple task
// 0x6adb60
void CTaskManager::StopTimers(CEvent* p) {
    for (int i = 0; i < 5; i++) {
        CTask* t = primary[i];
        if (t)
            t->StopTimer(p);
    }
}

static inline CTask* Simplest_6ad(CTask* t) {
    CTask* last = 0;
    for (; t; t = t->GetSubTask())
        last = t;
    return last;
}

// 0x6adb90
CTask* CTaskManager::GetSimplestActiveTask() {
    return Simplest_6ad(FirstPrimaryTask(primary));
}

// 0x6adbc0
CTask* CTaskManager::GetSimplestTask(int slot) {
    return Simplest_6ad(primary[slot]);
}

// 0x6adbf0
void CTaskManager::AddSubTasks(CTask* t) {
    if (t) {
        do {
            if (t->IsSimple())
                break;
            CTask* s = ((CTaskComplex*)t)->CreateFirstSubTask(ped);
            if (s) {
                ((CTaskComplex*)t)->SetSubTask(s);
            } else {
                CTask* p = t->m_Parent;
                if (p) {
                    CTask* n = ((CTaskComplex*)p)->CreateNextSubTask(ped);
                    if (n) {
                        ((CTaskComplex*)p)->SetSubTask(n);
                        AddSubTasks(n);
                    } else {
                        ((CTaskComplex*)p)->SetSubTask(0);
                        ParentTaskUpdated(p->m_Parent);
                    }
                }
            }
            t = s;
        } while (t);
    }
}
// 0x6adc80
void CTaskManager::ManageTask(CTask* t) {
    while (t && !t->IsSimple()) {
        CTask* sub = t->GetSubTask();
        CTask* n = ((CTaskComplex*)t)->ControlSubTask(ped);
        if (sub != n) {
            sub->MakeAbortable(ped, 1, 0);
            ((CTaskComplex*)t)->SetSubTask(n);
            AddSubTasks(n);
            return;
        }
        t = t->GetSubTask();
    }
}

// 0x6add10
void CTaskManager::SetTask(CTask* t, int slot, int) {
    if (!t && primary[slot]) {
        delete primary[slot];
        primary[slot] = 0;
        return;
    }
    if (primary[slot] == t)
        return;
    if (primary[slot])
        delete primary[slot];
    primary[slot] = t;
    AddSubTasks(t);
    if (primary[slot] && !Simplest_6ad(primary[slot])->IsSimple()) {
        if (primary[slot])
            delete primary[slot];
        primary[slot] = 0;
    }
}
// 0x6adda0
void CTaskManager::SetTaskSecondary(CTask* t, int slot) {
    if (secondary[slot] == t)
        return;
    if (secondary[slot])
        delete secondary[slot];
    secondary[slot] = t;
    AddSubTasks(t);
    if (secondary[slot] && !Simplest_6ad(secondary[slot])->IsSimple()) {
        if (secondary[slot])
            delete secondary[slot];
        secondary[slot] = 0;
    }
}

// The temp event response (+4), else the non-temp one (+8)
// 0x6ade20
void CTaskManager::ClearTaskEventResponse() {
    if (primary[1])
        SetTask(NULL, 1, false);
    else if (primary[2])
        SetTask(NULL, 2, false);
}

static inline void Advance_6ad(CTaskManager* m, CTask* s) {
    CTask* p = s->m_Parent;
    if (p) {
        CTask* n = ((CTaskComplex*)p)->CreateNextSubTask(m->ped);
        if (n) {
            ((CTaskComplex*)p)->SetSubTask(n);
            m->AddSubTasks(n);
        } else {
            ((CTaskComplex*)p)->SetSubTask(0);
            m->ParentTaskUpdated(p->m_Parent);
        }
    }
}

// 0x6ade70
void CTaskManager::ManageTasks() {
    int i = 0;
    do {
        if (primary[i])
            goto found;
        i++;
    } while (i < 5);
    goto secondaries;
found:
    if (i > -1) {
        CTask* s = Simplest_6ad(primary[i]);
        if (!s->IsSimple()) {
            delete primary[i];
            primary[i] = 0;
            return;
        }
        // Keep both deletion paths in the loop. Sharing a label changes the
        // register used for the argument to ManageTask.
        int n = 0;
        bool stop = false;
        while (!stop) {
            if (++n > 10)
                stop = true;
            ManageTask(primary[i]);
            s = Simplest_6ad(primary[i]);
            if (!s->IsSimple()) {
                Advance_6ad(this, s);
                if (!Simplest_6ad(primary[i])->IsSimple()) {
                    delete primary[i];
                    primary[i] = 0;
                    break;
                }
            }
            s = Simplest_6ad(primary[i]);
            if (!((CTaskSimple*)s)->ProcessPed(ped))
                goto secondaries;
            Advance_6ad(this, s);
            if (!primary[i]->GetSubTask()) {
                delete primary[i];
                primary[i] = 0;
                break;
            }
        }
    }
secondaries:
    for (int j = 0; j < 6; j++) {
        CTask* t = secondary[j];
        if (!t)
            continue;
        for (;;) {
            ManageTask(t);
            if (!Simplest_6ad(t)->IsSimple())
                break;
            CTask* s = Simplest_6ad(t);
            if (!((CTaskSimple*)s)->ProcessPed(ped))
                goto next;
            Advance_6ad(this, s);
            if (t->GetSubTask())
                continue;
            break;
        }
        delete t;
        secondary[j] = 0;
    next:;
    }
}
