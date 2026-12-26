// Boundary: unproven: objmap low confidence (0x624f50 run is one object; 0x622500-0x623985 is a unit-row range); address run, named by dominant class
#include <math.h>
#include "DataGlobals.h"
#include <new>
#include "DecisionMakers.h"
#include "Object.h"
#include "PedGroup.h"
#include "EventHandler.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Ped.h"
#include "Task.h"
#include "PedIntelligence.h"
#include "events/EventClasses.h"
#include "EventEditableResponse.h"
#include "tasks/TaskSimpleClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "AttractorScanner.h"
#include "ColSphere.h"
#include "EventScanner.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Sector.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
// 0x622500-0x623985: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#include "PedSlots.h"
#include "AEAudioUtility.h"
#include "PedObstacleRouting.h"
#include "PedScanners.h"


static inline CVector* GetPosition_4701d0(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; } // as 0x4701d0 (a thiscall), inlined
// 0x6236b0
CPedIntelligence::CPedIntelligence(CPed* ped) : m_pPed(ped), m_TaskMgr(ped), m_eventHandler(ped), m_eventGroup(ped) {
    this->m_fHearingRange = 15.0f;
    this->m_nDmNumPedsToScan = 3;
    this->m_fSeeingRange = 15.0f;
    m_nEventId = 0;
    m_nEventPriority = 0;
    this->m_fDmRadius = 15.0f;
    this->m_nDecisionMakerType = -1;
    this->m_nDecisionMakerTypeInGroup = -1;
    m_FollowNodeThresholdDistance = 30.0f;
    m_NextEventResponseSequence = 0xff;
    m_mentalState.anger = 0;
    m_mentalState.timer.set = 0;
    m_mentalState.timer.reset = 0;
    field_188 = 0;
    m_mentalState.timer.start = gTimeMs;
    m_mentalState.timer.length = 0;
    m_mentalState.timer.set = 1;
    m_collisionScanner.busy = 0;
    m_pedStuckChecker.count = 0;
    m_pedStuckChecker.state = 0;
    m_AnotherStaticCounter = 0;
    m_StaticCounter = 0;
    int type = ped->m_pedType;
    if (type >= 7 && type <= 16) {
        this->m_fSeeingRange = 40.0f;
        this->m_fHearingRange = 40.0f;
    }
    this->m_apInterestingEntities[0] = 0;
    this->m_apInterestingEntities[1] = 0;
    this->m_apInterestingEntities[2] = 0;
}

// CPedIntelligence dtor: off the ped slots (0x639950), scanners cleared, then the event group,
// event handler and task manager destroyed

// 0x6238f0
// The trailing calls are the member destructors (ped scanner, vehicle scanner, event group, event handler,
// task manager 0x6ad880) that the compiler emits in reverse declaration order.
CPedIntelligence::~CPedIntelligence() {
    GetPedSlots()->Remove(m_pPed);
}

// the receiver is the decisions array: this + i * 0x3c = &decisions[i]
