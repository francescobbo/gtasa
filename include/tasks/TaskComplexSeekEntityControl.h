#pragma once
// Shared by the four calculator instantiations in Android TaskSeekEntity.h and Steam.
#include "tasks/TaskComplexSeekEntity.h"
#include "Vehicle.h"
#include "PedGroup.h"
#include "PedPlacement.h"
#include "Common.h"
#include "Timer.h"
#include "Matrix.h"
#include "Maths.h"
#include "PlayerPedData.h"

// Android's FromSubtract writes each component directly, even when d aliases an input.
inline void SeekSubtract(CVector& d, const CVector& a, const CVector& b) {
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
}

template <class T>
CTask* CTaskComplexSeekEntity<T>::ControlSubTask(CPed* pPed) {
    CTask* pReturnTask = m_pSubTask;
    if (entity && entity->m_type == 3) {
        CVehicle* pBoatStandingOn = 0;
        CPed* pTargetPed = (CPed*)entity;
        if (PedsInSameGroup(pPed, pTargetPed)) {
            // The explicit reset in the water branch keeps the original register allocation.
            if (pTargetPed->m_physicalFlags & 0x100)
                pBoatStandingOn = 0;
            else {
                if (pTargetPed->m_standingOnEntity && pTargetPed->m_standingOnEntity->m_type == 2 &&
                    (pPed->m_standingOnEntity == pTargetPed->m_standingOnEntity ||
                     pPed->m_pContactEntity == pTargetPed->m_standingOnEntity)) {
                    CVehicle* pVehicleStandingOn = (CVehicle*)pTargetPed->m_standingOnEntity;

                    if (pVehicleStandingOn->GetBaseVehicleType() == 5) {
                        pBoatStandingOn = pVehicleStandingOn;
                    }
                } else if (pTargetPed->m_pContactEntity && pTargetPed->m_pContactEntity->m_type == 2 &&
                           (pPed->m_standingOnEntity == pTargetPed->m_pContactEntity ||
                            pPed->m_pContactEntity == pTargetPed->m_pContactEntity)) {
                    CVehicle* pVehicleStandingOn = (CVehicle*)pTargetPed->m_pContactEntity;

                    if (pVehicleStandingOn->GetBaseVehicleType() == 5) {
                        pBoatStandingOn = pVehicleStandingOn;
                    }
                }
            }
            if (pPed->m_attachedTo && pBoatStandingOn == 0) {
                pPed->DetachFromEntity();
            } else if (pPed->m_attachedTo == 0 && pBoatStandingOn && m_pSubTask->GetTaskType() != 0xcb &&
                       m_pSubTask->MakeAbortable(pPed, 1, 0)) {
                CVector offset;
                SeekSubtract(offset, *PLACEABLE_POS(pBoatStandingOn), *PLACEABLE_POS(pPed));
                CVector direction = offset;
                direction.Normalise();
                offset -= direction * 0.25f;
                SeekSubtract(offset, *PLACEABLE_POS(pBoatStandingOn), offset);
                CVector ground = offset;
                if (CPedPlacement::FindZCoorForPed(&ground)) {
                    offset = ground;
                }
                SeekSubtract(offset, offset, *PLACEABLE_POS(pBoatStandingOn));
                CMatrix matInverse;
                InvertMatrix(pBoatStandingOn->m_matrix, &matInverse);
                CVector vPos;
                vPos.FromMultiply3x3(&matInverse, &offset);
                float fDesiredHeading = GetRadianAngleBetweenPoints(direction.x, direction.y, 0.0f, 0.0f);
                fDesiredHeading = LimitAngle(fDesiredHeading);
                // Steam truncates the heading to an unsigned short.
                pPed->AttachPedToEntity(pBoatStandingOn, vPos, (unsigned short)(int)fDesiredHeading, 0.2f,
                                        pPed->GetActiveWeapon().GetWeaponType());
                return CreateSubTask(0xcb, pPed);
            }
        }
    }

    if (m_pSubTask->GetTaskType() == 0x38a || m_pSubTask->GetTaskType() == 0x387) {
        if (entity == 0) {
            if (m_pSubTask->MakeAbortable(pPed, 1, 0))
                pReturnTask = CreateSubTask(0x516, pPed);
        } else if (limitTimer.set && limitTimer.IsOutOfTime()) {
            if (m_pSubTask->MakeAbortable(pPed, 1, 0)) {
                if (bit0)
                    pReturnTask = CreateSubTask(0xdb, pPed);
                else
                    pReturnTask = CreateSubTask(0x516, pPed);
            }
        } else if (retargetTimer.IsOutOfTime()) {
            retargetTimer.Set(gTimeMs, retargetTime);
            CVector vSeekPos = GetSeekPos(pPed);
            CVector vecDiff;
            SeekSubtract(vecDiff, *PLACEABLE_POS(pPed), vSeekPos);
            vecDiff.z = 0.0f;
            const float distanceSq = vecDiff.MagnitudeSqr();
            if (m_pSubTask->GetTaskType() == 0x38a) {
                if (radius3 != 0.0f && distanceSq < (radius3 - 1.0f) * (radius3 - 1.0f)) {
                    if (m_pSubTask->MakeAbortable(pPed, 1, 0))
                        return CreateSubTask(0x387, pPed);
                } else {
                    CTaskComplexFollowNodeRoute* p = (CTaskComplexFollowNodeRoute*)m_pSubTask;
                    p->SetTarget(pPed, &vSeekPos, radius, radius2, field_24, false);
                }
            } else if (!((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->field_24_10) {
                if (radius3 != 0.0f && distanceSq > (radius3 + 1.0f) * (radius3 + 1.0f)) {
                    if (m_pSubTask->MakeAbortable(pPed, 1, 0))
                        return CreateSubTask(0x38a, pPed);
                } else {
                    CTaskComplexGoToPointAndStandStill* p = (CTaskComplexGoToPointAndStandStill*)m_pSubTask;
                    p->SetTarget(&vSeekPos, radius, radius2, false);
                }
            }
            pReturnTask = m_pSubTask;
        }
    }

    if (entity && entity->m_type == 3 && ((CPed*)entity)->IsPlayer()) {
        CPedGroupMembership& members =
            gPedGroups[((CPed*)FindPlayerPed(-1))->GetPlayerData()->m_nPlayerGroup].membership;
        // Steam tests only AL from IsMember (0x612120).
        if ((unsigned char)members.IsMember(pPed) &&
            (pPed->GetMoveState() == 5 || pPed->GetMoveState() == 6 || pPed->GetMoveState() == 7) &&
            ((CTimer::m_FrameCounter + pPed->m_randomSeed) & 0x3FFF) == 0) {
            pPed->Say(0x5b, 0, 1.0f, false, false, false);
        }
    }
    return pReturnTask;
}
