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

// 0x6882d0
CTaskGangHassleVehicle::CTaskGangHassleVehicle(CVehicle* veh, int unused, char a, float r1, float r2) {
    m_nTime = 0;
    field_3c = 0;
    field_40 = 0;
    field_41 = 0;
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

extern const char g_8baa88_688[];        // 0x8baa88 "gangs"
// 0x688370
CTaskGangHassleVehicle::~CTaskGangHassleVehicle() {
    if (m_Vehicle) {
        if (m_nHasslePosId > -1)
            m_Vehicle->Func_70dd60(m_nHasslePosId, false);
        if (m_Vehicle)
            m_Vehicle->CleanUpOldReference((CEntity**)&m_Vehicle);
    }
    if (field_34)
        field_34->CleanUpOldReference((CEntity**)&field_34);
    if (m_bRemoveAnim) {
        CAnimManager::RemoveAnimBlockRef(CAnimManager::GetAnimationBlockIndex(g_8baa88_688));
        m_bRemoveAnim = 0;
    }
}

// 0x688410
CTask* CTaskGangHassleVehicle::Clone() { return new CTaskGangHassleVehicle(m_Vehicle, 0, field_18, field_1c, m_fOffsetX); }

extern float g_9484d4; // 0x9484d4 1.0
extern int g_8ba7a4;   // 0x8ba7a4 (999999)
extern int g_8ba7a8;   // 0x8ba7a8 (1000)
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
    void* m = CTask::operator new(0x58);
    return (CTask*)(m ? (void*)::new (m) CTaskComplexTrackEntity(m_Vehicle, field_24, 1, -1, 10.0f, 40.0f, 1) : 0);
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
    m_nHasslePosId = m_Vehicle->FindFreeSeat_70dd10();
    if (m_nHasslePosId == -1)
        return 0;
    m_Vehicle->Func_70dd60(m_nHasslePosId, true);
    CalcTargetOffset();
    field_31 = 0;
    ped->ReleaseHeldEntity(1);
    unsigned now = gTimeMs;
    int t = RandomRange(150000, 250000);
    m_nTime = now;
    field_3c = t;
    field_40 = 1;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
        void* m = CTask::operator new(0x34);
        return (CTask*)(m ? (void*)::new (m) CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0) : 0);
    }
    return (CTask*)(void*)CreateNextSubTask(ped);
}

// (in unit_688710's range; emitted here with the vtable)
// 0x68c340 target: ??_GCTaskGangHassleVehicle@@UAEPAXI@Z
