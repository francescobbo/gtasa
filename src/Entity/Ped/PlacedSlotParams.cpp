// Boundary: unproven: objmap low confidence; split by CPlacedSlotParams and small CEntity/CByteField/CPedIntelligence one-liners at 0x46f1d0-0x46f370.
#include "ScriptParam.h"
#include "Pickups.h"
#include "Brains.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "PedIntelligence.h"
#include "RunningScript.h"
#include "BuildingSwaps.h"
#include "PatrolRoute.h"
#include "MenuMgr.h"
#include "ScrObj.h"
#include "Text.h"
#include "MissionCleanup.h"
#include "UpsideDownCarCheck.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "RGBA.h"
#include "StuckCarCheck.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "AudioEngine.h"
#include "EventGroup.h"
#include "FireMgr.h"
#include "Pad.h"
#include "Common.h"
#include "AEAudioPlatform.h"
#include "Camera.h"
#include "DecisionMakers.h"
#include "PedGroup.h"
#include "Fx.h"
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "CopPed.h"
#include "PathFind.h"
#include "events/EventClasses.h"
#include "Vector.h"
#include "Task.h"


#include "Vehicle.h"
#include "StaticObjects.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <new>
#include "PlayerPed.h"
#include "Wanted.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Zone.h"
#include "TxdPool.h"
#include "PopulationCounts.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "PedScriptedTaskRecord.h"
#include "ScriptModelList.h"
// 0x46ad39-0x46f3a0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#include "PlacedSlotParams.h"
#include "CByteField_e.h"
#include "StreamedScripts.h"

#define B_(a) (*(char*)(a))
#include "WaitingForBrain.h"                 // gWaitingEntities (0xabf020): entity, short brain index
#include "RoadBlocks.h"
#include "TheScripts.h"
#include "AnimBlendAggregate.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "Clock.h"
#include "ControllerCameraDrafts.h"
#include "EntryExitManager.h"
#include "FileIO.h"
#include "Garages.h"
#include "HudDraw.h"
#include "Object.h"
#include "PathSteering.h"
#include "PedPopulation.h"
#include "PedTypes.h"
#include "Plane.h"
#include "PostEffects.h"
#include "SaveGame.h"
#include "ScriptBrainsAndTaskHelpers.h"
#include "ScriptEffects.h"
#include "Stats.h"
#include "Streaming.h"
#include "TextFunctions.h"
#include "TheZones.h"
#include "Train.h"
#include "TxdStore.h"
#include "Weather.h"
#include "World.h"
#include "CEvent.h"
#include "Chain.h"
#include "ColourSet.h"
#include "GameLogic.h"
#include "GangWars.h"
#include "LoadingScreen.h"
#include "MarkerRecords.h"
#include "MenuPages.h"
#include "PedIK.h"
#include "PedIntelligenceProcess.h"
#include "PlayerPedControl.h"
#include "Restart.h"
#include "RunningScriptCommands1400.h"
#include "ScriptManager.h"
#include "ScriptSearchLightTests.h"
#include "ScriptSearchLights.h"
#include "TaskComplexSequenceSlots.h"
#include "TaskComplexUseMobilePhone.h"
#include "TaskSimpleSetCharIgnoreWeaponRangeFlag.h"

// script engine state is a large set of globals; they are addressed by original address here
// (each is an extern array starting at the given address)
extern int gMissionLocals[0x400];         // 0xac02d0
extern int gMissionLocals[0x400];                                                                  // 0xac02d0
extern CRunningScript* gActiveScripts;                                                        // 0xb02d98
extern CRunningScript* gIdleScripts;                                                          // 0xac02cc
typedef char CSequence_46ad_size_check[sizeof(CTaskComplexSequence) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

typedef CVector CVec_46e2;
CVehicle* CreateCar(int model, CVec_46e2 pos, bool missionCleanup);                // 0x434170
void HighlightImportantArea(intptr_t id, float x1, float y1, float x2, float y2, float z); // 0x48b370
// commands 100-199; written lazily: a command not written yet stops at its original case label
class CBoat;

// mission cleanup (0x4b entries of type, handle): the game state a mission may have changed reset
// (fade back in, wanted / traffic / camera / hud / pad / player state), then every registered
// entity released by type, and the ped-type relationships 24..31 cleared
// ProcessCommandsNtoN+99 member functions, one per hundred opcodes (data at 0x914bb0)
typedef char (CRunningScript::*CommandFn_46e)(int command);

// commands 200-299; written lazily: a command not written yet stops at its original case label

// 0x46f1d0
void CPlacedSlotParams::Func_46f1d0(float a0, float a1, float a2, float a3) {
    field_0 = a0;
    field_4 = a1;
    field_8 = a2;
    field_c = a3;
}

// 0x46f200
void* CEntity::GetModellingMatrix() {
    if (m_rwObject) {
        return &m_rwObject->parent->modelling;
    }
    return 0;
}

// 0x46f220
char CEntity::Func_46f220() {
    unsigned flags = m_flags;
    return (flags & 0x200) || !(flags & 0x80);
}

// 0x46f240
void CPlacedSlotParams::Func_46f240(char a0) { field_42a_b5 = a0; }

// 0x46f270
CPatrolRoute::PointInfo::PointInfo(const char* first, const char* second) {
    strcpy(name, first);
    strcpy(name2, second);
}

// 0x46f2d0
void CPatrolRoute::PointInfo::CopyFrom(const PointInfo* source) {
    strcpy(name, source->name);
    strcpy(name2, source->name2);
}

// 0x46f320
void CByteField_e::Func_46f320(char a0) { field_e = a0; }

// 0x46f330
void CPlacedSlotParams::Func_46f330(float a0, int a1) {
    field_c8 = a0;
    field_c4 = a1;
}

// 0x46f350
void CPedIntelligence::SetSecondaryTask0(CTask* task) {
    (&m_TaskMgr)->SetTaskSecondary(task, 0);
}

// 0x46f370
void CPedIntelligence::SetSecondaryTask4(CTask* task) {
    (&m_TaskMgr)->SetTaskSecondary(task, 4);
}
