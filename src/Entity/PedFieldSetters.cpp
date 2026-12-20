#include "ScriptParam.h"
#include "Maths.h"
#include "Object.h"
#include "tasks/TaskSimpleClasses.h"
#include <new>
#include "Matrix.h"
#include "PlayerInfo.h"
#include "RunningScript.h"
#include "PedGroup.h"
#include "Pools.h"
#include "MissionCleanup.h"
#include "AnimAssoc.h"
#include "PedIntelligence.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "IkMgr.h"
#include "events/EventClasses.h"
#include "EventGroup.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "PointRoute.h"
#include "PathFind.h"
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "CopPed.h"
#include "TaskManager.h"
#include "FxManager.h"
#include <string.h>
#include <math.h>
#include "Vector.h"
#include "Timer.h"
#include "PopulationCounts.h"
#include "tasks/TaskComplexClasses.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "PtrListDouble.h"
#include "EventEditableResponse.h"
#include "PedScriptedTaskRecord.h"
#include "ShadowLights.h"
#include "Stats.h"
#include <stdlib.h>
#include "OnscreenTimer.h"
#include "TheScriptsData.h"
#include "Scripted2dEffects.h"
#include "UnidentifiedObjects.h"
#include "PlayerPed.h"
#include "PlayerPedData.h"
#include "PedAttractorManager.h"
#include "CarEnterExit.h"
#include "HudDraw.h"
#include "VisibilityPlugins.h"
#include "World.h"
extern char gHideAllFrontEndMapBlips; // 0xabbe21
extern char gRadarShowBlipOnAllLevels; // 0xabbe22
extern char gRadarZoomValue; // 0xabbe23
extern char gRiotIntensity; // 0xabbe25
extern char gPlayerHasMetDebbieHarry; // 0xabbe26
// Boundary: one dispatcher function per file (the object boundary is unproven; the head globals are shared by the extern lines).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


extern const int gStandStillTime;                    // 0x8b89c4
// the original calls CTaskComplexGoToPointAndStandStillTimed's inline ctor out of line here (0x691db0):
// no inlining in this dispatcher keeps that copy emitted
#pragma inline_depth()
// commands 1400-1499; written lazily: a command not written yet stops at its original case label
bool Func_586790(CVector* pos, CZoneName name, int type); // 0x586790










// 0x498620
void CPlayerPed::SetDisablePlayerSprint(char disable) { GetPlayerData()->m_bPlayerSprintDisabled = disable != 0; }

// 0x498680
void CPedIntelligence::SetFollowNodeThresholdDistance(float d) { m_FollowNodeThresholdDistance = d; }

// 0x498690
void CPedFieldSetters::Func_498690(int a0) { field_30 = a0; }

// the list is in use; the first free entry takes the ped type param_2 (model -2 = by ped type)
// 0x498640
bool tUserList::AddPedType(unsigned pedType) {
    int i = 0;
    m_bUseList = true;
    bool added = false;
    for (; i < 4 && !added; ++i) {
        if (m_UserTypes[i] == -1) {
            m_UserTypes[i] = -2;
            m_UserTypesByPedType[i] = pedType;
            added = true;
        }
    }
    return added;
}
