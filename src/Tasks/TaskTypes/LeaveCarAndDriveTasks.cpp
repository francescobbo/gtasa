// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/LeaveCarAndDriveTasks.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "CarEnterExit.h"
#include "Common.h"
#include "Maths.h"
#include "ColModel.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "VehicleModelInfo.h"
#include <new>
#include <stdlib.h>
#include <math.h>
#include "PedIntelligence.h"
#include "tasks/TaskPlaceholders.h"
#include "Matrix.h"
#include "BaseModelInfo.h"
#include "AnimBlendAssoc.h"
#include "DamageMgr.h"
#include "VehicleAnimGroup.h"
#include "Timer.h"
#include "Camera.h"
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "TheScripts.h"
#include "PedPopulation.h"
#include "Streaming.h"
#include "Weather.h"

// in-car idle helpers of CTaskSimpleCarDrive (0x666ea0..0x6675d0)
typedef void (*AnimCb_666)(void*, void*);    // the build's name resolver needs the callback type named
float CTaskComplexSmartFleePoint::ms_fSafeDistance = 60.0f; // 0x9484cc
const int CTaskComplexSmartFleePoint::ms_iFleeTime = 1000000;   // 0x8ba79c

// This unit inlines the dtor (0x65f3f0 is its out-of-line copy, in CarDriveEnterLeaveTasks.cpp): the deleting dtor 0x666690 inlines it.
#ifndef GTA_PORT // the port keeps one body: CarDriveEnterLeaveTasks.cpp
inline CTaskComplexLeaveBoat::~CTaskComplexLeaveBoat() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}
#endif
// This unit inlines these ctors (0x6609d0, 0x664120, 0x664170 are their out-of-line copies, in other units): it saw inline definitions.
inline CTaskComplexEnterAnyCarAsDriver::CTaskComplexEnterAnyCarAsDriver() {}
inline CTaskComplexEnterCarAsDriver::CTaskComplexEnterCarAsDriver(CVehicle* veh) : CTaskComplexEnterCar(veh, true, false, false, false) {}
inline CTaskComplexEnterCarAsPassenger::CTaskComplexEnterCarAsPassenger(CVehicle* veh, int a1, bool a2)
    : CTaskComplexEnterCar(veh, false, false, false, a2) {
    field_1c = a1;
}

// 0x666e40
void CTaskSimpleCarDrive::StartAnimDoorCloseRolling(CPed* ped) {
    CVehicle* veh = ped->m_pVehicle;
    auto animGroup = veh->m_pHandling->m_nAnimGroup;
    int group = gVehicleAnimGroups[animGroup].GetDoorAnimIndex(0x182);
    CAnimBlendAssociation* a = CAnimManager::AddAnimation(ped->m_rwObject, group, 0x182);
    m_pAnimCloseDoorRolling = a;
    a->SetFinishCallback(CTaskSimpleCarDrive::FinishAnimCloseDoorRollingCB, this);
}

// the period of the idle anims: taken from another occupant's drive task, else a new one of
// 60..120 per minute

// 0x666ea0
void CTaskSimpleCarDrive::StartBopping(CPed* ped) {
    int start = -1;
    int period;
    CPed* d = ped->m_pVehicle->m_driver;
    if (d && d != ped) {
        CTaskSimpleCarDrive* t = (CTaskSimpleCarDrive*)(&d->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x2c5);
        if (t) {
            start = t->m_nBoppingStartTime;
            period = t->m_nBoppingEndTime;
        }
    }
    if (start == -1) {
        for (int i = 0; i < 3; i++) { // m_passengers[0..2] (+0x464 .. +0x46c)
            CPed* o = ped->m_pVehicle->m_passengers[i];
            if (o && o != ped) {
                CTaskSimpleCarDrive* t = (CTaskSimpleCarDrive*)(&o->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x2c5);
                if (t) {
                    period = t->m_nBoppingEndTime;
                    start = t->m_nBoppingStartTime;
                }
                if (start != -1)
                    break;
            }
        }
    }
    if (start != -1) {
        m_nBoppingEndTime = period;
        m_nBoppingStartTime = start;
        int t = (int)(gTimeMs - start);
        m_fBoppingProgress = (float)(t % period) / period;
        m_nBoppingCompletedTimes = t / period % 2;
        return;
    }
    m_nBoppingStartTime = gTimeMs;
    float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
    m_nBoppingEndTime = (int)(1.0 / ((60 - (int)(r * -60.0)) / 60.0) * 1000.0);
    m_fBoppingProgress = 0.0f;
}

// the head turn: now and then (0.4%) started for 3..8 degrees about one or both axes, eased in
// and out by 0.05 a frame; applied to the head bone within 8 m of the camera

// 0x666fe0
void CTaskSimpleCarDrive::HeadTurn(CPed* ped, bool a, float distSq) {
    float target = 0.0f;
    if (a) {
        if (!(field_5c & 1)) {
#ifdef GTA_PORT
            // Port: the head-turn start and stop chances were rolled every frame (docs/fps T11). They roll on 30 fps
            // ticks only (every frame at 30 fps); a frame without a roll counts as a failed roll.
            if (m_fHeadBoppingFactor == 0.0f && Port30Tick()) {
#else
            if (m_fHeadBoppingFactor == 0.0f) {
#endif
                float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
                if ((int)(r * 1000.0) > 995) {
                    if (m_nBoppingStartTime == -1) {
                        StartBopping(ped);
                        field_34 = m_nBoppingStartTime;
                    } else
                        field_34 = gTimeMs;
                    field_38 = RandomRange(1, 3);
                    m_fRandomHeadBoppingMultiplier = RandomFloat(3.0f, 8.0f);
                    m_fHeadBoppingFactor = 0.0f;
                    m_fHeadBoppingOrientation = 0.0f;
                    target = 0.0f;
                } else
                    a = false;
            } else
                a = false;
        } else {
            target = (float)sin(m_fBoppingProgress * (double)PI);
#ifdef GTA_PORT
            // Port: per-frame chance, rolled on 30 fps ticks only (docs/fps T11).
            if (gTimeMs - field_34 > 5000 && Port30Tick()) {
#else
            if (gTimeMs - field_34 > 5000) {
#endif
                float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
                if ((int)(r * 1000.0) > 995)
                    a = false;
            }
        }
    }
    field_5c = (field_5c & ~1) | (a & 1);
    float x;
#ifdef GTA_PORT
    // Port: the ease step (0.05 a frame) and the orientation lerp (a fixed fraction a frame) ran 5.5x faster at
    // 165 fps (docs/fps T11). Both are scaled to the 30 fps step; k == 1 (30 fps or slower) keeps the original values.
    float k = PortK();
    if (field_5c & 1) {
        if (1.0f > m_fHeadBoppingFactor)
            m_fHeadBoppingFactor = (float)(m_fHeadBoppingFactor + (double)0.05f * k);
        if (1.0f < m_fHeadBoppingFactor)
            m_fHeadBoppingFactor = 1.0f;
        float f = m_fHeadBoppingFactor;
        if (k != 1.0f)
            f = 1.0f - powf(1.0f - f, k);
        x = (target - m_fHeadBoppingOrientation) * f;
    } else {
        if (0.0f < m_fHeadBoppingFactor)
            m_fHeadBoppingFactor = (float)(m_fHeadBoppingFactor - (double)0.05f * k);
        if (0.0f > m_fHeadBoppingFactor)
            m_fHeadBoppingFactor = 0.0f;
        float f = 1.0f - m_fHeadBoppingFactor;
        if (k != 1.0f)
            f = 1.0f - powf(1.0f - f, k);
        x = (target - m_fHeadBoppingOrientation) * f;
    }
#else
    if (field_5c & 1) {
        if (1.0f > m_fHeadBoppingFactor)
            m_fHeadBoppingFactor = (float)(m_fHeadBoppingFactor + (double)0.05f);
        if (1.0f < m_fHeadBoppingFactor)
            m_fHeadBoppingFactor = 1.0f;
        x = (target - m_fHeadBoppingOrientation) * m_fHeadBoppingFactor;
    } else {
        if (0.0f < m_fHeadBoppingFactor)
            m_fHeadBoppingFactor = (float)(m_fHeadBoppingFactor - (double)0.05f);
        if (0.0f > m_fHeadBoppingFactor)
            m_fHeadBoppingFactor = 0.0f;
        x = (target - m_fHeadBoppingOrientation) * (1.0f - m_fHeadBoppingFactor);
    }
#endif
    m_fHeadBoppingOrientation += x;
    if (64.0f > distSq && 0.0f < m_fHeadBoppingOrientation) {
        float ang = m_fRandomHeadBoppingMultiplier * m_fHeadBoppingOrientation;
        static const RwV3d xAxis = {1.0f, 0.0f, 0.0f}; // 0x8b9c0c
        static const RwV3d zAxis = {0.0f, 0.0f, 1.0f}; // 0x8b9c00
        RtQuat* frame = ped->m_apBones[2]->hanimFrame; // +0x490 the head bone
        if (field_38 >= 1)
            RtQuatRotate(frame, &xAxis, m_nBoppingCompletedTimes ? -ang : ang, rwCOMBINEPRECONCAT);
        RtQuatRotate(frame, &zAxis, field_38 == 2 ? ang : -ang, rwCOMBINEPRECONCAT);
        ped->m_nSecondPedFlags |= 0x4000;
    }
}

// the in-car idle anim (0xa2, 0xa3 on the passenger side): now and then (0.4%) blended in when the
// seat height suits it, its bone turned by the phase within 8 m of the camera, blended out after
// 5 s (0.4%); in rain the windows are wound up and no anim plays

// 0x667220
void CTaskSimpleCarDrive::PlayInCarIdleAnims(CPed* ped, bool a, float distSq) {
    if (ped->IsPlayer())
        return;
    CVehicle* v = ped->m_pVehicle;
    if (0.0f < gRain) {
        v->ClearWindowOpenFlag(10);
        ped->m_pVehicle->ClearWindowOpenFlag(8);
        ped->m_pVehicle->ClearWindowOpenFlag(11);
        ped->m_pVehicle->ClearWindowOpenFlag(9);
        a = false;
    } else if (v->m_driver == ped)
        v->SetWindowOpenFlag(10);
    else if (v->m_passengers[0] == ped)
        v->SetWindowOpenFlag(8);
    else if (v->m_passengers[1] == ped)
        v->SetWindowOpenFlag(11);
    else if (v->m_passengers[2] == ped)
        v->SetWindowOpenFlag(9);
    int anim = 0xa2;
    v = ped->m_pVehicle;
    if (v->m_passengers[0] == ped || v->m_passengers[2] == ped)
        anim = 0xa3;
    CAnimBlendAssociation* assoc = GetAssociation(ped->m_rwObject, anim);
    if (!a) {
        if (assoc)
            assoc->blendDelta = -4.0f;
        field_5c &= ~2;
        return;
    }
    if (!(field_5c & 2)) {
#ifdef GTA_PORT
        // Port: the idle-anim start and stop chances were rolled every frame (docs/fps T11). They roll on 30 fps
        // ticks only (every frame at 30 fps); no rand() call on the other frames.
        if (!Port30Tick())
            return;
#endif
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        if ((int)(r * 1000.0) <= 995)
            return;
        CVehicle* veh = m_pVehicle;
        bool ok = true;
        if (veh->m_nVehicleSubType == 0) {
            int door = ComputeTargetDoorToExit(veh, ped);
            if (((CAutomobile*)m_pVehicle)->m_damageManager.GetDoorStatus_Component(door) || CarHasDoorToClose(m_pVehicle, door) || !m_pVehicle->CanPedLeanOut(ped))
                ok = false;
            veh = m_pVehicle;
            CVehicleStructure* seats = ((CVehicleModelInfo*)gModelInfos[veh->m_modelIndex])->m_pVehicleStruct;
            CVector seat = seats->m_avDummyPos[10];
            if (seat.x == 0.0f && seat.y == 0.0f && seat.z == 0.0f)
                return;
            CVector other = seats->m_avDummyPos[4];
            float h = seat.z - other.z;
            if ((char)veh->m_vehicleFlagBytes[1] & 8)
                return;
            CVehicleAnimGroup* rec = &gVehicleAnimGroups[veh->m_pHandling->m_nAnimGroup];
            if ((rec->flags >> 3) & 1) {
                if (h < 0.4f || h > 0.44f)
                    return;
            } else {
                if (h < 0.39f || h > 0.46f)
                    return;
            }
            if (!ok)
                return;
        }
        CAnimManager::BlendAnimation(ped->m_rwObject, 0, anim, 4.0f);
        if (m_nBoppingStartTime == -1) {
            StartBopping(ped);
            field_5c |= 2;
            field_48 = m_nBoppingStartTime;
        } else {
            field_5c |= 2;
            field_48 = gTimeMs;
        }
        return;
    }
    if (!assoc) {
        field_5c &= ~2;
        return;
    }
    if (64.0f > distSq) {
        float ang = 0.0f;
        if (!(0.75f > m_fBoppingProgress))
            ang = (float)((m_fBoppingProgress - 0.75) * 45.0);
        CAnimBlendFrameData* bone = anim == 0xa2 ? ped->m_apBones[5] : ped->m_apBones[6]; // +0x49c / +0x4a0
        static const RwV3d zAxis = {0.0f, 0.0f, 1.0f}; // 0x8b9c18
        RtQuatRotate(bone->hanimFrame, &zAxis, -ang, rwCOMBINEPRECONCAT);
        ped->m_nSecondPedFlags |= 0x4000;
    }
#ifdef GTA_PORT
    // Port: per-frame chance, rolled on 30 fps ticks only (docs/fps T11).
    if (gTimeMs - field_48 > 5000 && Port30Tick() && RandomRange(0, 1000) > 995) {
#else
    if (gTimeMs - field_48 > 5000 && RandomRange(0, 1000) > 995) {
#endif
        assoc->blendDelta = -4.0f;
        field_5c &= ~2;
    }
}

// the idle anims and head turn of a random (not mission) driver of an automobile, unless the
// player drives it, the ped is a cop or has a 0x338 task

// 0x6675d0
void CTaskSimpleCarDrive::ProcessBopping(CPed* ped, bool a) {
    if (ped->m_pVehicle->m_driver == (CPed*)FindPlayerPed(0))
        return;
    if (ped->m_pedType == 6)
        return;
    if (ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x338))
        return;
    CVehicle* v = ped->m_pVehicle;
    if (v->m_nVehicleType != 0 || v->m_nVehicleSubType == 2 || ped->m_createdBy == 2)
        return;
    if (m_nBoppingStartTime != -1)
        UpdateBopping();
    CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = pos->x - cam->x;
    d.y = pos->y - cam->y;
    d.z = pos->z - cam->z;
    float distSq = d.MagnitudeSqr();
    HeadTurn(ped, a, distSq);
    PlayInCarIdleAnims(ped, a, distSq);
    if (m_nBoppingStartTime != -1 && !(field_5c & 3))
        m_nBoppingStartTime = -1;
}

// 0x667710
CTask* CTaskComplexCarDrive::CreateSubTask(int type, CPed* ped) {
    CVehicle* veh = this->m_Veh;
    switch (type) {
        case 0x2bc: {
            return new CTaskComplexEnterCarAsPassenger(veh, 0, false);
        }
        case 0x2bd: {
            return new CTaskComplexEnterCarAsDriver(veh);
        }
        case 0x2c5: {
            SetUpCar();
            return new CTaskSimpleCarDrive(this->m_Veh, 0, 0);
        }
        case 0x2ca: {
            return new CTaskComplexLeaveAnyCar(0, 1, 0);
        }
        case 0x2cd: {
            return new CTaskComplexEnterAnyCarAsDriver();
        }
        case 0x60d: {
            CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            return new CTaskSimpleCreateCarAndGetIn(p, this->m_DesiredCarModel);
        }
        case 0x65d:
            return GetWanderTaskByPedType(ped);
    }
    return 0;
}

// 0x667a90
bool CTaskComplexDriveToPoint::FindEntityNearTarget(CPed* p, CEntity** list, int count) {
    CPed* ped = p;
    CEntity* veh = (CEntity*)ped->m_pVehicle;
    if (!veh)
        return false;
    float myR = gModelInfos[veh->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    float x = vp->x - this->m_Point.x;
    float y = vp->y - this->m_Point.y;
    float z = vp->z - this->m_Point.z;
    float myD2 = y * y + x * x + z * z;
    for (int i = 0; i < count; i++) {
        CEntity* e = list[i];
        if (!e || e == veh)
            continue;
        CVector* ep = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        float ex = ep->x - this->m_Point.x;
        float ey = ep->y - this->m_Point.y;
        float ez = ep->z - this->m_Point.z;
        float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        float e2 = ey * ey + ex * ex + ez * ez;
        float r2 = r * r;
        if (r2 > e2) {
            float s = r + myR;
            if (s * s * 1.5 > myD2)
                return true;
        }
    }
    return false;
}

// 0x6679d0
CTask* CTaskComplexCarDriveWander::CreateSubTaskCannotGetInCar(CPed* ped) { return GetWanderTaskByPedType(ped); }


#pragma inline_depth(0)
// emits the out-of-line copy of CTaskComplexLeaveBoat's ctor, so its vtable and deleting dtor for 0x666690 exist here
CTaskComplexLeaveBoat* EmitLeaveBoat(void* p, CVehicle* veh) { // not in the original: only makes the compiler emit the copy
    return ::new (p) CTaskComplexLeaveBoat(veh, 0);
}
#pragma inline_depth()

// 0x666690 target: ??_GCTaskComplexLeaveBoat@@UAEPAXI@Z

// 0x666700
CTask* CTaskComplexLeaveBoat::CreateFirstSubTask(CPed* p) { return new CTaskSimpleCarSetPedOut(field_c, 0, true); }

// ped state 0x36 (dying in the car), then CTaskComplexLeaveCar's first subtask

// 0x666770
CTask* CTaskComplexLeaveCarAndDie::CreateFirstSubTask(CPed* p) {
    p->m_pedState = 0x36;
    return CTaskComplexLeaveCar::CreateFirstSubTask(p);
}

// out of the car (0xc8 / 0x2c0 done): a wander task in primary slot 4 unless one (0x390) is there

// CPedIntelligence::AddTaskDefault (inline): the task argument is evaluated before the pushes.
static inline void AddTaskDefault_666800(CPedIntelligence* in, CTask* t, bool b) { in->GetTaskManager()->SetTask(t, 4, b); }
// 0x666800
CTask* CTaskComplexLeaveCarAndWander::CreateNextSubTask(CPed* p) {
    CTask* next = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2c0:
        case 0xc8: {
            // The original repeats the call in both arms: the first reuses the loaded intelligence pointer, the
            // second reloads it after the virtual call (the two tails are merged by the compiler).
            CTask* t = p->GetIntelligence()->m_TaskMgr.primary[4];
            if (!t)
                AddTaskDefault_666800(p->GetIntelligence(), GetWanderTaskByPedType(p), false);
            else if (t->GetTaskType() != 0x390)
                AddTaskDefault_666800(p->GetIntelligence(), GetWanderTaskByPedType(p), false);
            next = 0;
            break;
        }
    }
    return next;
}

// CreateSubTask (0x65f6d0) is inlined here in the original, with two EH states per expansion:
// the 0x2c0 call uses state 0, the 0xc8 call state 2 + 1 = 3.
static inline CTask* CreateSubTask_666870(CTaskComplexLeaveCarAndWander* t, int type) {
    switch (type) {
        case 0x2c0:
            return new CTaskComplexLeaveCar(t->field_c, t->m_door, t->m_leaveDelayMs, t->m_bSensibleLeaveCar, 0);
        case 0xc8:
            return new CTaskSimpleNone();
        case 0x516:
            return 0;
    }
    return 0;
}

// 0x666870
CTask* CTaskComplexLeaveCarAndWander::CreateFirstSubTask(CPed* p) {
    if (p->m_nPedFlags & 0x100)
        return CreateSubTask_666870(this, 0x2c0);
    return CreateSubTask_666870(this, 0xc8);
}

// out of a boat (+0x590 5): first a go-to-point (6) to beside it (its up row times -2 bounding radii)

// 0x6669a0
CTask* CTaskComplexLeaveCarAndFlee::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    switch (m_pSubTask->GetTaskType()) {
        case 0x38e:
            ped->GetIntelligence()->GetTaskManager()->SetTask(GetWanderTaskByPedType(ped), 4, 0);
            return 0;
        case 0x384:
            return CreateSubTask(0x38e);
        case 0x2c0: {
            CEntity* veh = (CEntity*)ped->m_pVehicle;
            if (!veh || ((CVehicle*)veh)->m_nVehicleType != 5)
                return CreateSubTask(0x38e);
            CVector up = ((CMatrix*)veh->m_matrix)->up; // sic: no null check
            veh = (CEntity*)ped->m_pVehicle;
            float r = gModelInfos[veh->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            r *= -2.0;
            up.x *= r;
            up.y *= r;
            up.z *= r;
            CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
            m_fleePoint.x = pos->x + up.x;
            m_fleePoint.y = pos->y + up.y;
            m_fleePoint.z = pos->z + up.z;
            return new CTaskSimpleGoToPoint(6, &m_fleePoint, 0.5f, false, false);
        }
    }
    return 0;
}

// The original inlines a copy of CreateSubTask (0x65f8a0) with the constant 0x2c0 here: its table has
// 4 states, only the first `new` live (the other cases' states keep a null action). Shape of the copy
// from 0x65f8a0 (same 4 news, LeaveCar first); the 0x38e path still calls the out-of-line one.
static CTask* CreateSubTask_666b40(CTaskComplexLeaveCarAndFlee* t, int type) {
    switch (type) {
        case 0x2c0:
            return new CTaskComplexLeaveCar(t->field_c, t->m_door, t->m_fleeDelayMs, t->m_waitForCarToSlowDown, 1);
        case 0x384:
            return new CTaskSimpleGoToPoint(6, &t->m_fleePoint, 0.5f, false, false);
        case 0x38e:
            if (t->m_waitForCarToSlowDown) {
                CEntity* veh = (CEntity*)t->field_c;
                CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
                return new CTaskComplexSmartFleePoint(pos, false, CTaskComplexSmartFleePoint::ms_fSafeDistance, CTaskComplexSmartFleePoint::ms_iFleeTime);
            }
            return new CTaskComplexSmartFleePoint(&t->m_fleePoint, false, CTaskComplexSmartFleePoint::ms_fSafeDistance, CTaskComplexSmartFleePoint::ms_iFleeTime);
    }
    return 0;
}

// 0x666b40
CTask* CTaskComplexLeaveCarAndFlee::CreateFirstSubTask(CPed* p) {
    if (p->m_nPedFlags & 0x100)
        return CreateSubTask_666b40(this, 0x2c0);
    return CreateSubTask(0x38e);
}

// 0x666c50
CTask* CTaskComplexScreamInCarThenLeave::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x2c2: {
            CVehicle* veh;
            if (CTheScripts::IsPlayerOnAMission() || (rand() & 0x3ff) > 0x200) {
                veh = field_c;
                CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
                return new CTaskComplexLeaveCarAndFlee(veh, pos, 0, 0, false);
            }
            veh = field_c;
            CVector* pos = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
            return new CTaskComplexLeaveCarAndFlee(veh, pos, 0, 0, true);
        }
        case 0x2c5:
            field_14.start = gTimeMs;
            field_14.length = 5000;
            field_14.set = true;
            return new CTaskSimpleCarDrive(field_c, 0, 0);
        case 0x516:
            ped->GetIntelligence()->GetTaskManager()->SetTask(GetWanderTaskByPedType(ped), 4, 0);
            return 0;
    }
    return 0;
}

// 0x667990
CTask* CTaskComplexCarDrive::CreateSubTaskCannotGetInCar(CPed* ped) { return 0; }
