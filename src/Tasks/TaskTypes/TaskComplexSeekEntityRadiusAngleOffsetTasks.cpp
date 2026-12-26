// 0x4986a0-0x49ccaf: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Maths.h"
#include "ScriptParam.h"
#include "RunningScript.h"
#include "Pickups.h"
#include "rw_min.h"
#include "VehicleModelInfo.h"
#include "Fx.h"
#include "Pools.h"
#include "MissionCleanup.h"
#include "PedIntelligence.h"
#include "Ped.h"
#include "Matrix.h"
#include "AEAudioPlatform.h"
#include "Entity.h"
#include "Task.h"
#include <new>
#include "PedAttractorManager.h"
#include "IkMgr.h"
#include "Sequence.h"
#include "Camera.h"
#include "PlayerInfo.h"
#include "Automobile.h"
#include "Weapon.h"
#include "PedGroup.h"
#include "PlayerPedData.h"
#include "FxManager.h"
#include <math.h>
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "tasks/TaskComplexClasses.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
#include "DataGlobals.h"
#include "ScriptModelList.h"
#include "TheScriptsData.h"
#include "CShortArrayHolder.h"
#include "TheScripts.h"
#include "PedRelations.h"
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset> CSeekRadiusAngle_4986; // vtable 0x8a3c4c

// declared before its first use below
template <>
CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CreateFirstSubTask(CPed* pedPtr);

// 0x49b9b0
CEntitySeekPosCalculatorRadiusAngleOffset* CEntitySeekPosCalculatorRadiusAngleOffset::CopyRadiusAngle(CEntitySeekPosCalculatorRadiusAngleOffset* p0) {
    radius = p0->radius;
    angle = p0->angle;
    return this; // eax = this in the asm (0x49b9b3)
}

// This unit inlines the ctor (0x49ba80) where others call the out-of-line copy 0x46fe80: it saw an inline definition.
inline CTaskSimpleCarDriveTimed::CTaskSimpleCarDriveTimed(CVehicle* veh, int time)
    : CTaskSimpleCarDrive(veh, 0, 0), duration(time) {}

// CreateSubTask is the template's (include/tasks/TaskComplexSeekEntity.h): the EH states follow its case order
// 0x49b9d0 target: ?Clone@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@UAEPAVCTask@@XZ
// the RadiusAngleOffset instance: a new one from the same arguments (the timers and the flag
// 1 for the last ctor argument), then the calculator's two floats, moveState, bit 3 and radius3 copied
template <>
CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::Clone() {
    CSeekRadiusAngle_4986* n = new CSeekRadiusAngle_4986(entity, time, retargetTime, radius, radius2, field_24, bit0, 1);
    n->calc.radius = this->calc.radius;
    n->calc.angle = this->calc.angle;
    n->moveState = this->moveState;
    n->bit3 = bit3;
    n->radius3 = this->radius3;
    n->moveState = this->moveState;
    return n;
}

// 0x49ba80 target: ?CreateSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@QAEPAVCTask@@HPAVCPed@@@Z
template CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CreateSubTask(int type, CPed* ped);

// 0x49be00 target: ?SetEntitySeekPosCalculator@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@QAEPAVCEntitySeekPosCalculatorRadiusAngleOffset@@PAV2@@Z
// copies another calculator's radius and angle into this task's calculator
template <>
CEntitySeekPosCalculatorRadiusAngleOffset* CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::SetEntitySeekPosCalculator(
    CEntitySeekPosCalculatorRadiusAngleOffset* p0) {
    calc.radius = p0->radius;
    calc.angle = p0->angle;
    return p0;
}

// 0x49be20 target: ?CreateNextSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
// per-frame check of a ped against this object's region. Type 0x2cf (or a ped with no flag 0x100) makes the
// 0x2cf task through 0x49ba80, the 0x387/0x38a branch picks a task from the ped's distance to this object.
// Draft: the SEH frame is not reproduced.
template <>
CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CreateNextSubTask(CPed* pedPtr) {
    CPed* ped = pedPtr;
    if (entity == 0)
        return 0;
    CTask* sub = m_pSubTask;
    int type = sub->GetTaskType();
    if (type < 0x2d0) {
        if (type == 0x2cf)
            return CreateFirstSubTask(ped); // vtable slot 9 (CTaskComplex: CreateFirstSubTask)
        if (type < 0xf5) {
            if (type == 0xf4)
                return 0;
            if (type == 0xcb) {
                if (ped->m_attachedTo == 0)
                    return CreateFirstSubTask(ped); // vtable slot 9
                return new CTaskSimpleStandStill(2000, false, false, 8.0f);
            }
            if (type == 0xdb) {
                CTaskSimpleStandStill st(-1, false, false, 8.0f);
                st.ProcessPed(ped);
                return 0;
            }
        } else if (type == 0x2c0) {
            if ((ped->m_nPedFlags & 0x100) == 0)
                return (CTask*)(intptr_t)CreateSubTask(0x2cf, ped);
            return 0;
        }
        return 0;
    }
    if (type == 0x387 || type == 0x38a) {
        CVector vec;
        CEntitySeekPosCalculator* seek = &calc;
        seek->Compute(ped, entity, &vec);
        float* pos = (ped->m_matrix == 0) ? &ped->m_placement.x : &ped->m_matrix->pos.x;
        float dx = pos[0] - vec.x;
        float dy = pos[1] - vec.y;
        float d2 = dx * dx + dy * dy;
        float r1 = radius;
        float r2 = radius2;
        if (d2 <= r1 * r1) {
            bool seekFlag = bit1;
            bit2 = 1;
            if (!seekFlag)
                return 0;
            return new CTaskComplexTurnToFaceEntityOrCoord(entity, 0.5f, 0.2f);
        }
        if (radius3 == 0.0f) {
            seek->Compute(ped, entity, &vec);
            return new CTaskComplexFollowNodeRoute(moveState, &vec, r1, r2, field_24, 0, -1, 1);
        }
        if (d2 <= radius3 * radius3) {
            seek->Compute(ped, entity, &vec);
            return new CTaskComplexGoToPointAndStandStill(moveState, &vec, r1, r2, 0, 0);
        }
        seek->Compute(ped, entity, &vec);
        return new CTaskComplexFollowNodeRoute(moveState, &vec, r1, r2, field_24, 0, -1, 1);
    }
    return 0;
}

// 0x49c220 target: ?CreateFirstSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
// draft: same object family as 0x49ba80 (this+0x8 sub-object with slots 4/6, this+0x40 object with slot 0),
// timers at +0x28/+0x34, flags at +0x30/+0x3c. SEH frame and exact arg order not reproduced.
template <>
CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CreateFirstSubTask(CPed* pedPtr) {
    CPed* ped = pedPtr;
    CEntitySeekPosCalculator* seek = &calc;
    retargetTimer.start = gTimeMs;
    retargetTimer.length = retargetTime;
    retargetTimer.set = 1;
    if (time != -1) {
        limitTimer.start = gTimeMs;
        limitTimer.length = time;
        limitTimer.set = 1;
    }
    if (((intptr_t)entity) == 0) {
        return new CTaskSimpleTired(1000);
    }
    if ((ped->m_nPedFlags & 0x100) != 0 && ped->m_pVehicle != 0) {
        return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
    }
    CVector out;
    seek->Compute(ped, entity, &out);
    float* pos = ped->m_matrix == 0 ? &ped->m_placement.x : &ped->m_matrix->pos.x;
    float dx = pos[0] - out.x;
    float dy = pos[1] - out.y;
    float d2 = dx * dx + dy * dy + 0.0f;
    if (d2 < radius * radius) {
        bit2 = 1;
        ped->SetMoveState(1);
        return (CTask*)(intptr_t)CreateSubTask(0xf4, ped);
    }
    float r = radius3;
    if (r == 0.0f) {
        CVector vec;
        seek->Compute(ped, entity, &vec);
        return new CTaskComplexFollowNodeRoute(moveState, &vec, radius, radius2, field_24, 0, -1, 1);
    }
    if (d2 <= r * r) {
        seek->Compute(ped, entity, &out);
        CTaskComplexGoToPointAndStandStill* t =
            new CTaskComplexGoToPointAndStandStill(moveState, &out, radius, radius2, 0, 0);
        // sic: the original also writes flag bit 8 through the failed (null) task pointer here
        t->m_bTrackingEntity = bit3;
        return (CTask*)(intptr_t)t;
    }
    seek->Compute(ped, entity, &out);
    return new CTaskComplexFollowNodeRoute(moveState, &out, radius, radius2, field_24, 0, -1, 1);
}

#include "tasks/TaskComplexSeekEntityControl.h"

// 0x49c560 target: ?ControlSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
template CTask* CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::ControlSubTask(CPed*);
