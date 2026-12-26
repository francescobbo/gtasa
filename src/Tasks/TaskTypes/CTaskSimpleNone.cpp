// Boundary: unproven: objmap low confidence; split by CTaskSimpleNone and CTaskSimpleFinishBrain (0x468400-0x468620).
#include "Common.h"
#include "ColPoint.h"
#include "PedIntelligence.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
// 0x466292-0x468550: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <math.h>
#include "PathNode.h"
#include <string.h>
#include <stdlib.h>
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pool.h"
#include "Matrix.h"
#include "Wanted.h"
#include "FireMgr.h"
#include "rw_min.h"
#include "World.h"
#include "Object.h"
#include "Automobile.h"
#include "Camera.h"
#include "DecisionMakers.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Timer.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "FlagByteTable.h"
#include "CameraCutFlags.h"
#include "QueuedRoadBlock.h"
#include "NodeAddress.h"
#include "RGBA.h"
#include "PathFind.h"
#include "CarRoadLinks.h"
#include "FindPlayer.h"
#include "PedPopulation.h"
#include "Streaming.h"
#include "VisibilityPlugins.h"
#include "CTaskSimpleNone.h"
#include "RoadBlocks.h"
#include "TaskComplexWanderCop.h"





// 0x8a3648: script-area debug flag (always 0 in the shipped exe); one .rdata byte just before the CTaskSimpleNone vtable, loaded by TheScripts.cpp / Radar.cpp
extern const char gDbgScriptAreas = 0; // 0x8a3648

// 0x468400
CTask* CPedIntelligence::FindTaskPrimaryByType(int type) {
    return m_TaskMgr.FindTaskByTypeInSlot(3, type);
}

// 0x468440 target: ??0CTaskSimpleNone@@QAE@XZ

// 0x468460 target: ??1CTaskSimpleNone@@UAE@XZ

// 0x468470
CTask* CTaskSimpleNone::Clone() { return new CTaskSimpleNone(); }

// 0x4684c0
int CTaskSimpleNone::GetTaskType() { return 200; }

// 0x4684d0
bool CTaskSimpleNone::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x4684e0
bool CTaskSimpleNone::ProcessPed(CPed* p) { return true; }

// 0x4684f0 target: ??_GCTaskSimpleNone@@UAEPAXI@Z

// 0x468520
void CTaskComplexSequence::SetClosed(char closed) {
    if (!m_RefCnt && closed == 1) {
        m_bFlushTasks = 0;
        ClearTasks();
        return;
    }
    m_bFlushTasks = closed;
}

// 0x468550
CTaskSimpleFinishBrain::CTaskSimpleFinishBrain() {}

// 0x468570
CTaskSimpleFinishBrain::~CTaskSimpleFinishBrain() {}

// 0x468580
CTask* CTaskSimpleFinishBrain::Clone() { return new CTaskSimpleFinishBrain; }

// 0x4685d0
int CTaskSimpleFinishBrain::GetTaskType() { return 1801; }

// 0x4685e0 target: ??_GCTaskSimpleFinishBrain@@UAEPAXI@Z

// Field offsets follow the original object layout.
// 0x468210
CRGBA& CRGBA::CopyChannels(const CRGBA& other) {
    r = other.r;
    g = other.g;
    b = other.b;
    a = other.a;
    return *this;
}
