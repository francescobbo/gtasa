#include "ScriptParam.h"
#include "Maths.h"
#include "Object.h"
#include "RdataConsts.h"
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
extern char gHideAllFrontEndMapBlips; // 0xabbe21
extern char gRadarShowBlipOnAllLevels; // 0xabbe22
extern char gRadarZoomValue; // 0xabbe23
extern char gPlayerIsOffTheMap; // 0xabbe24
extern char gRiotIntensity; // 0xabbe25
extern char gPlayerHasMetDebbieHarry; // 0xabbe26
extern int gPedTypeCounts[21]; // 0xc9bf78
// Boundary: one dispatcher function per file (the object boundary is unproven; the head globals are shared by the extern lines).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


float FindGroundZFor2DCoord(float x, float y);              // 0x5829f0
float Func_56f8c0();                                        // 0x56f8c0
extern const int gStandStillTime;                    // 0x8b89c4
void WorldRemove(class CEntity* e);                                  // 0x57c480
void WorldAdd(class CEntity* e);                                     // 0x57c410
void IncrementStat_572cd0(unsigned short stat, float v);    // 0x572cd0
float Func_56f540(unsigned short a0);                       // 0x56f540
void SetStatValue(unsigned short stat, float v);            // 0x570900
// the original calls CTaskComplexGoToPointAndStandStillTimed's inline ctor out of line here (0x691db0):
// no inlining in this dispatcher keeps that copy emitted
#pragma inline_depth()
// commands 1400-1499; written lazily: a command not written yet stops at its original case label
void Func_570a10(unsigned short a, int b);                        // 0x570a10
bool Func_586790(CVector* pos, CZoneName name, int type); // 0x586790
void SetClumpPluginInt(void* obj, int v);                         // 0x767200
extern float gTimeStep;                                                                                              // 0xc0fd50
CVector* Multiply3x3_MV(CVector* out, CMatrix* m, CVector* v); // 0x5b3260 rotation only
extern const int g_8ba794;                   // 0x8ba794
int ComputeTargetDoorToEnterAsPassenger(CVehicle* veh, int i); // 0x6758b0 the door of passenger i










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
