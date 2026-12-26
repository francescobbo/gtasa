// Boundary: unproven: objmap low confidence (0x624f50-0x62d160 object per objmap); address run, named by dominant class
#include "PedRelations.h"
#include "tasks/TaskComplexClasses.h"
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor here
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from these
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#include "Common.h"
#include <new>
#include "DataGlobals.h"
#include "EventHandler.h"
#include "events/EventClasses.h"
#include <stdio.h>
#include <string.h>
#include "Ped.h"
#include "ColModel.h"
#include "ColPoint.h"
#include "Weapon.h"
#include "Vehicle.h"
#include "Bike.h"
#include "PlayerPed.h"
#include "Pool.h"
#include "StaticObjects.h"
#include "PedGroup.h"
#include "Task.h"
#include "Event.h"
#include "BaseModelInfo.h"
#include "Acquaintance.h"
#include "PedScriptedTaskRecord.h"
#include "LoadMonitor.h"
#include "EventGroup.h"
#include "PedIntelligence.h"
#include "DecisionMakers.h"
#include "TaskManager.h"
#include "Timer.h"
#include "DataGlobalsC.h"
#include "PedSlots.h"
#include "Fire.h"
#include "CollisionTests.h"
#include "World.h"
#include "AEAudioPlatform.h"
#include "PedObstacleRouting.h"
#include "WeaponProjectiles.h"
#include "PedIntelligenceProcess.h"
#include "PedScanners.h"
#include "PedScriptedTaskRecordData.h"
#include "TaskComplexUseMobilePhone.h"
// ---- CPedIntelligence (placeholder layout: raw offsets) per-frame processing
class CTask;
struct CIntelSub2_623;
__declspec(noinline) int GetPedTypeBit(int a0);                         // 0x6251d0
const char* gPedTypeNames_945a60[32] = {"PLAYER1", "PLAYER2", "PLAYER_NETWORK", "PLAYER_UNUSED", "CIVMALE", "CIVFEMALE", "COP", "GANG1", "GANG2", "GANG3", "GANG4", "GANG5", "GANG6", "GANG7", "GANG8", "GANG9", "GANG10", "DEALER", "MEDIC", "FIREMAN", "CRIMINAL", "BUM", "PROSTITUTE", "SPECIAL", "MISSION1", "MISSION2", "MISSION3", "MISSION4", "MISSION5", "MISSION6", "MISSION7", "MISSION8"}; // 0x945a60 "PLAYER1" ... "MISSION8"
// 0x89dc50 target: ??__Fms_scriptedTasks@@YAXXZ
CPedScriptedTaskRecordData ms_scriptedTasks[128]; // 0xc98580

// 0x623985-0x625a00: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
// 0x624cd0
void CPedScriptedTaskRecordData::Flush() {
    if (m_ped)
        m_ped->CleanUpOldReference(&m_ped);
    m_ped = 0;
    m_event = 0;
    m_task = 0;
    m_status = 3;
    m_opcode = -1;
}

// the record for ped (referenced) with id a1 and +0x4 a2, state 0

// 0x624d10
void CPedScriptedTaskRecordData::SetEvent(CEntity* ped, int opcode, CEvent* event) {
    // 0x624cd0 inlined
    if (m_ped)
        m_ped->CleanUpOldReference(&m_ped);
    m_ped = 0;
    m_event = 0;
    m_task = 0;
    m_status = 3;
    m_opcode = -1;
    m_ped = ped;
    ped->RegisterReference(&m_ped);
    m_task = 0;
    m_status = 0;
    m_opcode = opcode;
    m_event = event;
}

// the record for ped (referenced) with the script command and a task (state 1)

// 0x624d60
void CPedScriptedTaskRecordData::SetTask(CEntity* ped, int opcode, CTask* task) {
    // 0x624cd0 inlined
    if (m_ped)
        m_ped->CleanUpOldReference(&m_ped);
    m_event = 0;
    m_task = 0;
    m_status = 3;
    m_opcode = -1;
    m_ped = ped;
    ped->RegisterReference(&m_ped);
    m_opcode = opcode;
    m_event = 0;
    m_task = task;
    m_status = 1;
}

// the record for ped (referenced) with the script command and a brain task (state 5)

// 0x624dc0
void CPedScriptedTaskRecordData::SetAsAttractorScriptTask(CEntity* ped, int opcode, CTask* task) {
    // 0x624cd0 inlined
    if (m_ped)
        m_ped->CleanUpOldReference(&m_ped);
    m_event = 0;
    m_task = 0;
    m_status = 3;
    m_opcode = -1;
    m_ped = ped;
    ped->RegisterReference(&m_ped);
    m_opcode = opcode;
    m_event = 0;
    m_task = task;
    m_status = 5;
}

// the record for ped (referenced) with the script command and a group task (state 4)

// 0x624e20
void CPedScriptedTaskRecordData::SetAsGroupTask(CEntity* ped, int opcode, CTask* task) {
    // 0x624cd0 inlined
    if (m_ped)
        m_ped->CleanUpOldReference(&m_ped);
    m_event = 0;
    m_task = 0;
    m_status = 3;
    m_opcode = -1;
    m_ped = ped;
    ped->RegisterReference(&m_ped);
    m_opcode = opcode;
    m_event = 0;
    m_task = task;
    m_status = 4;
}


// 0x624e80
void CPedScriptedTaskRecordData::AssociateWithEvent(CEvent* event) {
    m_event = event;
    m_status = 0;
}


// 0x624ea0
void CPedScriptedTaskRecordData::AssociateWithTask(CTask* task) {
    m_event = 0;
    m_task = task;
    m_status = 1;
}

// the first record of ms_scriptedTasks with +0x4, +0x8 and +0xc clear (-1 if none)

// 0x624ec0
int GetScriptedTaskSlot() {
    int slot = -1;
    for (int i = 0; i < 128; i++) {
        if (!ms_scriptedTasks[i].m_event && !ms_scriptedTasks[i].m_task && !ms_scriptedTasks[i].m_ped) {
            slot = i;
            break;
        }
    }
    return slot;
}

// the record of ms_scriptedTasks whose +0x4 is p (0 if none)

// 0x624ef0
CPedScriptedTaskRecordData* GetRecordAssociatedWithEvent(CEvent* p) {
    CPedScriptedTaskRecordData* found = 0;
    for (int i = 0; i < 128; ++i) {
        if (ms_scriptedTasks[i].m_event == p) {
            found = &ms_scriptedTasks[i];
            break;
        }
    }
    return found;
}

// the first record of ms_scriptedTasks whose +0x8 is a0 (0 if none)

// 0x624f20
CPedScriptedTaskRecordData* GetRecordAssociatedWithTask(CTask* a0) {
    CPedScriptedTaskRecordData* found = 0;
    for (int i = 0; i < 128; ++i) {
        if (ms_scriptedTasks[i].m_task == a0) {
            found = &ms_scriptedTasks[i];
            break;
        }
    }
    return found;
}

// per frame: the records of ms_scriptedTasks follow their ped's event / task (+0x10 state: 0 event pending,
// 1 active task, 2 primary task, 6 secondary, 3 cleared; 4/5 group / other owners)

// 0x624cb0
CPedScriptedTaskRecordData::CPedScriptedTaskRecordData() {
    m_opcode = -1;
    m_event = 0;
    m_task = 0;
    m_ped = 0;
    m_status = 3;
}

// 0x89bca0 target: ??__Ems_scriptedTasks@@YAXXZ


// 0x624c60
CPedScriptedTaskRecordData::~CPedScriptedTaskRecordData() {}



// 0x624c90
void CPedIntelligence::Func_624c90(CTask* param_2) {
    CPedIntelligence* param_1 = this;
    param_1->m_TaskMgr.HasTaskSecondary(param_2);
    return;
}


// 0x624ca0
void CPedIntelligence::Func_624ca0(CEvent* param_2) {
    CPedIntelligence* param_1 = this;
    param_1->GetEventGroup()->HasEvent(param_2);
    return;
}

// frees the ped relationship table (0x14-byte elements, count at -4) when it exists
