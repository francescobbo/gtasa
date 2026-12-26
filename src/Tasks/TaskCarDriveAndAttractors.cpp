// Boundary: unproven (objmap low confidence). Class runs 0x4c12b0-0x4c1d1f: CEventLeaderExitedCarAsDriver, CTaskSimpleStandStill/OnEscalator, CTaskComplexUseClosestFreeScriptedAttractor*, CTaskComplexCarDriveMission*, with CEventHandler/CEventHistory/CPedIntelligence inline pieces in the same run. Named by content. 0x651740 (CTaskSimpleOnEscalator, outside this unit's range) is kept here.
#define CTASK_PLAYERONFIRE_INLINE // the original inlines the CTaskSimplePlayerOnFire ctor (out-of-line copy 0x6559b0)
#define TASK_DTOR_EXTERN // ~CTaskComplexJump / ~CTaskComplexUseClosestFreeScriptedAttractor are called, not inlined, here
#define CEVENT_EDITABLE_DTOR_OUT_OF_LINE // the original deleting dtor calls CEventEditableResponse::~CEventEditableResponse at 0x4b3c80
#include "Common.h"
#include <stdlib.h>
#include "DataGlobals.h"
#include "PedStats.h"
#include "PlayerInfo.h"
#include <math.h>
#include "PedIntelligence.h"
#include "PedScriptedTaskRecord.h"
#include "Vehicle.h"
#include "Bike.h"
#include "Object.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Task.h"
#include "Ped.h"
#include "UnidentifiedObjects.h"
// 0x4c12b0-0x4c5f0e: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "EventHandler.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "IkMgr.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "Placeable.h"
#include "Matrix.h"
#include "Cam.h"
#include "Speech.h"
#include "DamageCalc.h"
#include "Wanted.h"
#include "PlayerData.h"
#include "Weapon.h"
#include "Timer.h"
#include "InterestingEvents.h"
#include "Camera.h"
#include "PedAttractorManager.h"
#include "Darkel.h"
#include "PedGroups.h"
#include "Maths.h"
#include "PedObstacleRouting.h"
#include "PedPopulation.h"
#include "Stats.h"
#include "Streaming.h"

#define INTEL_4C(p) ((p)->m_intelligence)
CPedAttractorManager* GetPedAttractorManager(); // 0x608cd0
// 0x4c12b0 target: ??0CEventLeaderExitedCarAsDriver@@QAE@XZ




// 0x4c12e0
int CEventLeaderExitedCarAsDriver::GetEventType() { return 55; }


// 0x4c12f0
int CEventLeaderExitedCarAsDriver::GetLifeTime() { return 0; }

// 0x4c1300
CEvent* CEventLeaderExitedCarAsDriver::CloneEditable() { return new CEventLeaderExitedCarAsDriver; }


// 0x4c1350
bool CEventLeaderExitedCarAsDriver::AffectsPed(void* p) { return false; }


// Inline body used by the deleting destructor at 0x4c1360.
CEventLeaderExitedCarAsDriver::~CEventLeaderExitedCarAsDriver() {}

// 0x4c1360 target: ??_GCEventLeaderExitedCarAsDriver@@UAEPAXI@Z


// 0x4c1490
int CEventLeaderExitedCarAsDriver::GetEventPriority() { return 47; }


// 0x4c14a0
char CAnimBlendStaticAssociation::IsFlagSet(unsigned flag) { return (flag & flags) != 0; }


// 0x4c14e0
void CAnimBlendAssociation::SetBlendAmount(float amount) { blendAmount = amount; }


// 0x4c1510
void CTaskSimpleBeHit::AnimAdded(int animId, int animGroup, bool added) {
    anim_id = animId;
    m_nAnimGroup = animGroup;
    m_bAnimAdded = added;
}

// 0x4c1560
void CPedIntelligence::StopTimers(CEvent* e) { m_TaskMgr.StopTimers(e); }


// 0x4c1580
CTask* CPedIntelligence::GetActivePrimaryTask() {
    if (!m_TaskMgr.primary[0]) {
        if (!m_TaskMgr.primary[1]) {
            return m_TaskMgr.primary[2];
        }
        return m_TaskMgr.primary[1];
    } else {
        return m_TaskMgr.primary[0];
    }
}


// 0x4c15f0
void CPedIntelligence::RemoveEvent(CEvent* e) { GetEventGroup()->Remove(e); }


// 0x4c1610
void CPedIntelligence::RemoveInvalidEvents(bool onlyScript) { GetEventGroup()->RemoveInvalidEvents(onlyScript); }


// 0x4c1670
bool CTaskSimpleStandStill::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (!a1) {
        timer.Set(gTimeMs, -1);
    }
    return true;
}


// 0x4c16b0
CTask* CTaskSimpleOnEscalator::Clone() { return new CTaskSimpleOnEscalator; }


// 0x4c1710
int CTaskSimpleOnEscalator::GetTaskType() { return 1308; }

// Inline body used by the deleting destructor at 0x4c1720.
CTaskSimpleOnEscalator::~CTaskSimpleOnEscalator() {}

// 0x4c1720 target: ??_GCTaskSimpleOnEscalator@@UAEPAXI@Z

// 0x4c1780 target: ??0CTaskComplexUseClosestFreeScriptedAttractorRun@@QAE@XZ


// 0x4c17b0
CTask* CTaskComplexUseClosestFreeScriptedAttractorRun::Clone() { return new CTaskComplexUseClosestFreeScriptedAttractorRun(); }


// 0x4c1810
int CTaskComplexUseClosestFreeScriptedAttractorRun::GetTaskType() { return 261; }

// 0x4c1820 target: ??_GCTaskComplexUseClosestFreeScriptedAttractorRun@@UAEPAXI@Z

// 0x4c1850 target: ??0CTaskComplexUseClosestFreeScriptedAttractorSprint@@QAE@XZ


// 0x4c1880
CTask* CTaskComplexUseClosestFreeScriptedAttractorSprint::Clone() { return new CTaskComplexUseClosestFreeScriptedAttractorSprint(); }


// 0x4c18e0
int CTaskComplexUseClosestFreeScriptedAttractorSprint::GetTaskType() { return 262; }

// 0x4c18f0 target: ??_GCTaskComplexUseClosestFreeScriptedAttractorSprint@@UAEPAXI@Z

// 0x4c1930 target: ??0CTaskComplexCarDriveMissionFleeScene@@QAE@PAVCVehicle@@@Z


// 0x4c1970
CTask* CTaskComplexCarDriveMissionFleeScene::Clone() { return new CTaskComplexCarDriveMissionFleeScene(m_Veh); }


// 0x4c19e0
int CTaskComplexCarDriveMissionFleeScene::GetTaskType() { return 726; }

// Inline body used by the deleting destructor at 0x4c19f0.
CTaskComplexCarDriveMissionFleeScene::~CTaskComplexCarDriveMissionFleeScene() {}

// 0x4c19f0 target: ??_GCTaskComplexCarDriveMissionFleeScene@@UAEPAXI@Z

// 0x4c1a20 target: ??0CTaskComplexCarDriveMissionKillPed@@QAE@PAVCVehicle@@PAVCEntity@@@Z

// 0x4c1a50 target: ??1CTaskComplexCarDriveMissionKillPed@@UAE@XZ
CTaskComplexCarDriveMissionKillPed::~CTaskComplexCarDriveMissionKillPed() {}

// 0x4c1a60
CTask* CTaskComplexCarDriveMissionKillPed::Clone() { return new CTaskComplexCarDriveMissionKillPed(m_Veh, m_pTargetVehicle); }


// 0x4c1ad0
int CTaskComplexCarDriveMissionKillPed::GetTaskType() { return 729; }

// 0x4c1ae0 target: ??_GCTaskComplexCarDriveMissionKillPed@@UAEPAXI@Z


// 0x4c1b80
void CEventHandler::SetSecondaryPartialAnimTask(CTask* a0) { m_PartialAnimTask = a0; }


// 0x4c1ba0
void CEventHandler::SetResponseTasks(CTask* a0, CTask* a1, CTask* a2) {
    m_PhysicalResponseTask = a0;
    m_EventResponseTask = a1;
    m_AttackTask = a2;
}


// 0x4c1bc0
bool CEventHistory::HasEventOfType(int type) {
    if (type == -1) {
        if (!current && !stored)
            return false;
        return true;
    }

    bool found = false;
    if (current && current->GetEventType() == type)
        found = true;
    if (stored && stored->GetEventType() == type)
        return true;
    return found;
}

// 0x4c1c30
void CEventHistory::StoreCurrent_4c1c30() {
    delete stored;
    stored = current;
    storedTime = gTimeMs;
    storedFor = 2000;
    field_18 = true;
}


// 0x4c1c80
void CEventHistory::ClearTemp_4c1c80() {
    delete temp;
    temp = 0;
}


// 0x4c1ca0
void CEventHistory::ClearCurrent_4c1ca0() {
    delete current;
    current = 0;
}


// 0x4c1cf0
CEvent* CEventHistory::GetCurrentEvent() {
    if (temp)
        return temp;
    if (current)
        return current;
    return 0;
}


// 0x4c1d00
CEvent* CEventHistory::GetStoredEvent() { return stored; }


// 0x4c1d10
int CEventHandler::GetCurrentEventType() {
    int type = -1;
    CEvent* event = history.GetCurrentEvent();
    if (event)
        type = event->GetEventType();
    return type;
}


// the stand-still, then while the ped stands on an escalator (model +0x22) it faces the way the ground moves
// 0x651740
bool CTaskSimpleOnEscalator::ProcessPed(CPed* p) {
    CPed* ped = p;
    CTaskSimpleStandStill::ProcessPed(p);
    CEntity* ground = ped->m_pContactEntity;
    if (ground && (ground->m_modelIndex == gModelId_93fefc || ground->m_modelIndex == gModelId_93ff00)) {
        float a = GetRadianAngleBetweenPoints(((CPhysical*)ground)->m_vecMoveSpeed.x, ((CPhysical*)ground)->m_vecMoveSpeed.y, 0.0f, 0.0f); // the escalator is an object
        ped->m_fAimingRotation = LimitAngle(a);
        return false;
    }
    return true;
}
