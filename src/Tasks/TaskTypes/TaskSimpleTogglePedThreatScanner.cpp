// 0x4986a0-0x49ccaf: trivial virtual overrides.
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

// 0x4986a0
CTaskSimpleTogglePedThreatScanner::CTaskSimpleTogglePedThreatScanner(char a0, char a1, char a2) {
    m_bScanAllowedScriptPed = a0;
    m_bScanAllowedInVehicle = a1;
    m_bScanAllowedScriptedTask = a2;
}

// 0x4986d0 target: ??1CTaskSimpleTogglePedThreatScanner@@UAE@XZ

// 0x4986e0
CTask* CTaskSimpleTogglePedThreatScanner::Clone() { return new CTaskSimpleTogglePedThreatScanner(m_bScanAllowedScriptPed, m_bScanAllowedInVehicle, m_bScanAllowedScriptedTask); }

// 0x498760
int CTaskSimpleTogglePedThreatScanner::GetTaskType() { return 1301; }

// 0x498770
bool CTaskSimpleTogglePedThreatScanner::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x498780 target: ??_GCTaskSimpleTogglePedThreatScanner@@UAEPAXI@Z

// 0x4987b0 reads shorts at +0x2d6: no owner found (no caller, not the seek task); the placeholder stays for it

// 0x4987b0
int CShortArrayHolder::DeadCode_4987b0(int a0) { return field_2d6[a0]; }

// 0x655bd0
bool CTaskSimpleTogglePedThreatScanner::ProcessPed(CPed* p) {
    CPed* ped = p;
    char c = m_bScanAllowedScriptedTask;
    CPedIntelligence* intel = ped->m_intelligence;
    char a = m_bScanAllowedScriptPed;
    char inVehicle = m_bScanAllowedInVehicle;
    intel->m_eventScanner.m_pedAcquaintanceScanner.m_bScanAllowedScriptPed = a;
    intel->m_eventScanner.m_pedAcquaintanceScanner.m_bScanAllowedInVehicle = inVehicle;
    intel->m_eventScanner.m_pedAcquaintanceScanner.m_bScanAllowedScriptedTask = c;
    return true;
}
