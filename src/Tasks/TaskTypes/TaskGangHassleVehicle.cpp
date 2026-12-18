// units.txt row 0x6882d0-0x68861a: CTaskGangHassleVehicle (its slots 8, 9 and 10 at 0x6884c0, 0x68dea0 and
// 0x68c370; the deleting dtor at 0x68c340). Class names from RTTI; slot names are placeholders.
#include "Task.h"
#include "AnimManager.h"
#include "Ped.h"
#include "Vehicle.h"
#include "tasks/TaskComplexClasses.h"
#include <new>
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Timer.h"
#include "AnimBlock.h"
#include "AnimBlendAssoc.h"
#include "IkMgr.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "Matrix.h"
#include "ColPoint.h"
#include "CollisionTests.h"
#include "World.h"
#include <math.h>

// 0x6882d0
CTaskGangHassleVehicle::CTaskGangHassleVehicle(CVehicle* veh, int unused, char a, float r1, float r2) {
    m_nTime = 0;
    timer_interval = 0;
    timer_started = 0;
    timer_reset = 0;
    field_1c = r1;
    m_fOffsetX = r2;
    m_Vehicle = veh;
    m_nHasslePosId = -1;
    field_18 = a;
    m_bRemoveAnim = 0;
    field_34 = 0;
    if (veh)
        veh->RegisterReference((CEntity**)&m_Vehicle);
}

// 0x688360
int CTaskGangHassleVehicle::GetTaskType() { return 1205; }

// 0x688370
CTaskGangHassleVehicle::~CTaskGangHassleVehicle() {
    if (m_Vehicle) {
        if (m_nHasslePosId > -1)
            m_Vehicle->SetHasslePosId(m_nHasslePosId, false);
        if (m_Vehicle)
            m_Vehicle->CleanUpOldReference((CEntity**)&m_Vehicle);
    }
    if (field_34)
        field_34->CleanUpOldReference((CEntity**)&field_34);
    if (m_bRemoveAnim) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        m_bRemoveAnim = 0;
    }
}

// 0x688410
CTask* CTaskGangHassleVehicle::Clone() { return new CTaskGangHassleVehicle(m_Vehicle, 0, field_18, field_1c, m_fOffsetX); }

extern float g_9484d4; // 0x9484d4 1.0
extern const int g_8ba7a4;   // 0x8ba7a4 (1000000)
extern const int g_8ba7a8;   // 0x8ba7a8 (1000)
// slot 8: none while fleeing (0x38f) or without the vehicle; the vehicle's health (+0x4c0) under 250:
// flee it; else track it at +0x24 unless already at 0x4bc / 0x39d
// 0x6884c0
CTask* CTaskGangHassleVehicle::CreateNextSubTask(CPed* p) {
    if (!m_Vehicle)
        return 0;
    if (m_pSubTask && m_pSubTask->GetTaskType() == 0x38f)
        return 0;
    if (m_Vehicle->m_fHealth < 250.0)
        return new CTaskComplexSmartFleeEntity(m_Vehicle, 0, 30.0f, g_8ba7a4, g_8ba7a8, g_9484d4);
    if (m_pSubTask && m_pSubTask->GetTaskType() == 0x4bc || m_pSubTask && m_pSubTask->GetTaskType() == 0x39d)
        return 0;
    return new CTaskComplexTrackEntity(m_Vehicle, tracked_offset, 1, -1, 10.0f, 40.0f, 1);
}

int RandomRange(int lo, int hi);      // 0x407320
// slot 9: notes the driver (+0x460); only for vehicles at most 4 x 8 (the col model's box), with a free
// seat (taken); a timer of 150-250 s; a leave car first when in one, else slot 8
// 0x68dea0
CTask* CTaskGangHassleVehicle::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_Vehicle)
        return 0;
    field_34 = m_Vehicle->m_driver;
    if (field_34)
        field_34->RegisterReference((CEntity**)&field_34);
    CColModel* col = gModelInfos[m_Vehicle->m_modelIndex]->m_pColModel;
    CVector bmin = col->m_vecMin;
    CVector bmax = col->m_vecMax;
    if (bmax.x - bmin.x > 4.0)
        return 0;
    if (bmax.y - bmin.y > 8.0)
        return 0;
    m_nHasslePosId = m_Vehicle->GetSpareHasslePosId();
    if (m_nHasslePosId == -1)
        return 0;
    m_Vehicle->SetHasslePosId(m_nHasslePosId, true);
    CalcTargetOffset();
    field_31 = 0;
    ped->ReleaseHeldEntity(1);
    unsigned now = gTimeMs;
    int t = RandomRange(150000, 250000);
    m_nTime = now;
    timer_interval = t;
    timer_started = 1;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
        return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
    }
    return CreateNextSubTask(ped);
}

// (in Tasks/TaskTypes/TaskSocialInteractions.cpp's range; emitted here with the vtable)
// 0x68c340 target: ??_GCTaskGangHassleVehicle@@UAEPAXI@Z

// callees of ControlSubTask (0x68c370)
bool IsGangAnimBlockWanted();                                  // 0x686ed0 the gangs anim block is wanted
void RequestModel(int id, int flags);         // 0x408b00
int ChooseStareGesture(CPed* ped, CEntity* held);    // 0x686dd0
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
extern CColModel gStrikeColModel; // 0xca505c the fight's col model (Tasks/TaskTypes/TaskComplexKillPedSubTasks.cpp)

// (in Tasks/TaskTypes/TaskSocialInteractions.cpp's range, after the deleting dtor; slot 10 of the vtable emitted here)
// 0x68c370
// keeps the gangs anim block referenced; after the timer, a kill-on-foot of the driver (when field_18); a driver
// who left the vehicle is hassled on foot; near the vehicle a look at the driver; then a small state machine:
// 0 walk up (a shake-fist now and then), 1 turn to the target heading, 2 gestures and, with the anims, kicks
// that rock the vehicle (a fight strike against its col model, health kept)
CTask* CTaskGangHassleVehicle::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (m_pSubTask && m_pSubTask->GetTaskType() != 1000 && !m_Vehicle) {
        if (m_pSubTask->MakeAbortable(ped, 1, 0))
            return 0;
        return m_pSubTask;
    }
    if (!m_bRemoveAnim) {
        if (IsGangAnimBlockWanted()) {
            int i = CAnimManager::GetAnimationBlockIndex("gangs");
            if (gAnimBlocks[i].isLoaded == 1) {
                CAnimManager::AddAnimBlockRef(i);
                m_bRemoveAnim = 1;
            } else
                RequestModel(i + 25575, 8);
        }
    } else if (!IsGangAnimBlockWanted()) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex("gangs"));
        m_bRemoveAnim = 0;
    }
    if (timer_started) {
        if (timer_reset) {
            m_nTime = gTimeMs;
            timer_reset = 0;
        }
        bool outOfTime = m_nTime + timer_interval <= gTimeMs;
        if (outOfTime && field_18) {
            if (m_pSubTask->GetTaskType() == 1000)
                return m_pSubTask;
            return new CTaskComplexKillPedOnFoot(field_34, -1, 0, 0, 0, 1);
        }
    }
    if (m_Vehicle && !m_Vehicle->m_driver && field_34 && m_pSubTask->GetTaskType() != 0x4bc &&
        m_pSubTask->MakeAbortable(ped, 1, 0)) {
        field_31 = 3;
        if (field_18)
            return new CTaskGangHasslePed(field_34, 2, 12000, 20000);
        return new CTaskGangHasslePed(field_34, 1, 12000, 20000);
    }
    float distSq = 100.0f;
    if (m_pSubTask->GetTaskType() == 0x39d)
        distSq = ((CTaskComplexTrackEntity*)m_pSubTask)->dist_sq;
    if (ped->IsVisibleOnScreen() && distSq < 4.0f && !gIkMgr.Func_635f30(ped) && RandomRange(0, 100) > 60) {
        float time = RandomRange(1000, 3000);
        CPed* driver = m_Vehicle->m_driver;
        if (driver)
            gIkMgr.LookAt("TaskHassleVehicle", ped, driver, (int)time, 5, 0, true, 0.15f, 500, 3, 0);
    }
    if (!m_pSubTask || m_pSubTask->GetTaskType() != 0x39d && m_pSubTask->GetTaskType() != 0x38a)
        return m_pSubTask;
    if (m_Vehicle->m_fHealth < 250.0 && m_pSubTask->MakeAbortable(ped, 1, 0))
        return CreateNextSubTask(ped);
    char state = field_31;
    if (state == 0) {
        if (!ped->m_intelligence->m_TaskMgr.GetTaskSecondary(4) && RandomRange(0, 100) > 60)
            ped->m_intelligence->m_TaskMgr.SetTaskSecondary(new CTaskSimpleShakeFist(), 4);
        if (distSq <= field_1c * field_1c)
            field_31 = 1;
        ped->Say(0x101, 0, 1.0f, 0, 0, 0);
    } else if (state == 1) {
        float heading = GetTargetHeading(ped);
        ped->m_fAimingRotation = heading;
        float current = ped->GetHeading();
        if (m_pSubTask->GetTaskType() != 0x39d)
            return m_pSubTask;
        if (distSq <= field_1c * field_1c) {
            if (fabs(current - heading) < 0.05000000074505806)
                field_31 = 2;
        } else
            field_31 = 0;
    } else if (state == 2) {
        if (m_pSubTask->GetTaskType() == 0x39d && field_1c * field_1c + 0.05000000074505806 < distSq)
            field_31 = 0;
        float heading = GetTargetHeading(ped);
        float diff = fabs(ped->GetHeading() - heading);
        if (diff >= 0.1f)
            field_31 = 1;
        int say = RandomRange(0, 3);
        if (say == 0)
            ped->Say(0xfe, 0, 1.0f, 0, 0, 0);
        else if (say == 1)
            ped->Say(0xff, 0, 1.0f, 0, 0, 0);
        else if (say == 2)
            ped->Say(0x100, 0, 1.0f, 0, 0, 0);
        if (!m_bRemoveAnim || ped->m_nMoveState >= 6)
            return m_pSubTask;
        if (!ped->m_intelligence->m_TaskMgr.GetTaskSecondary(4)) {
            float r = RandomRange(0, 200);
            CTask* t;
            if (r > 166.0f)
                t = new CTaskSimpleRunAnim(0x34, 0x128, 4.0f, 0);
            else if (r > 133.0f)
                t = new CTaskSimpleRunAnim(0x34, 0x129, 4.0f, 0);
            else if (r > 100.0)
                t = new CTaskSimpleRunAnim(0x34, 0x12a, 4.0f, 0);
            else if (r > 70.0f)
                t = new CTaskSimpleRunAnim(0x34, ChooseStareGesture(ped, 0), 4.0f, 0);
            else if (r > 60.0) {
                if (ped->IsPlayingHandSignalAnim())
                    return m_pSubTask;
                t = new CTaskComplexPlayHandSignalAnim(-1, 4.0f);
            } else {
                if (r > 40.0f)
                    field_31 = 0;
                return m_pSubTask;
            }
            ped->m_intelligence->m_TaskMgr.SetTaskSecondary(t, 4);
            return m_pSubTask;
        }
        if (distSq > field_1c * field_1c)
            m_pSubTask->MakeAbortable(ped, 1, 0);
        // the kick anims and the time in each that lands the kick
        float hitTime = 0.5f;
        CAnimBlendAssociation* anim = GetAssociation(ped->m_rwObject, 0x128);
        if (!anim) {
            hitTime = 0.7f;
            anim = GetAssociation(ped->m_rwObject, 0x129);
            if (!anim) {
                hitTime = 0.5f;
                anim = GetAssociation(ped->m_rwObject, 0x12a);
                if (!anim)
                    return m_pSubTask;
            }
        }
        if (hitTime < anim->currentTime && anim->currentTime - anim->timeStep <= hitTime) {
            CVector force = CVector(0.0f, 0.0f, m_Vehicle->m_mass * 0.019999999552965164);
            CVector dir;
            CMatrixLink* vm;
            int side = m_nHasslePosId;
            if (side == 0 || side == 2) {
                vm = m_Vehicle->m_matrix;
                CVector n = CVector(-vm->right.x, -vm->right.y, -vm->right.z);
                dir = n;
            } else if (side == 1 || side == 3) {
                dir = m_Vehicle->m_matrix->right;
            } else if (side == 4) {
                vm = m_Vehicle->m_matrix;
                CVector n = CVector(-vm->up.x, -vm->up.y, -vm->up.z);
                dir = n;
            } else if (side == 5) {
                dir = m_Vehicle->m_matrix->up;
            }
            m_Vehicle->ApplyTurnForce(force, dir);
            float health = m_Vehicle->m_fHealth;
            CTaskSimpleFight fight(m_Vehicle, 0xb, 20000);
            CMatrix m(*ped->m_matrix);
            m.pos += ped->m_matrix->up;
            fight.Func_63cf50(0.5f);
            fight.m_nComboSet = 4;
            fight.combo_move = 1;
            fight.m_nLastCommand = 0xb;
            if (ProcessColModels(&m, &gStrikeColModel, m_Vehicle->m_matrix, m_Vehicle->GetColModel(), gSharedTempColPoints, 0, 0, 0) > 0)
                fight.Func_63ca30(ped, m_Vehicle, &gSharedTempColPoints[0].point, &gSharedTempColPoints[0].normal, gSharedTempColPoints[0].field_24[0], gSharedTempColPoints[0].surfaceB);
            m_Vehicle->m_fHealth = health;
            m_Vehicle->m_vehicleAudio.AddAudioEvent(0x6c, 0.0f);
        }
    }
    return m_pSubTask;
}
