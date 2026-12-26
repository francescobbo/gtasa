// 0x4986a0-0x49ccaf: trivial virtual overrides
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
#include "PedTypes.h"
#include "Stats.h"
#include "Streaming.h"
#include "World.h"
#include "PedIntelligenceProcess.h"
#include "RunningScriptCommands1400.h"
#include "ScriptSearchLights.h"
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset> CSeekRadiusAngle_4986; // vtable 0x8a3c4c

// Our shared header's
// empty default constructor only stores the vtable; this local derived type restores the zeroing
// in the member-initialisation phase (the same schedule as the original).
struct ZeroSeekCalc_4986 : CEntitySeekPosCalculatorRadiusAngleOffset {
    ZeroSeekCalc_4986() {
        radius = 0.0f;
        angle = 0.0f;
    }
};
// commands 1600-1699; written lazily: a command not written yet stops at its original case label
// ---- commands 0x642.. (part 1): callees and globals ----
CPedAttractorManager* GetPedAttractorManager();                                                              // 0x608cd0

// 0x499120 target: ?SetMaximumMoveState@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@QAEXH@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::SetMaximumMoveState(int a0) { moveState = a0; }

// 0x499130 target: ??0?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@QAE@PAVCEntity@@HHMMM_N1@Z
// the template's ctor with the calculator's radius and angle zeroed (the original stores them
// as 0.0f after the vtable); the calculator's vtable comes from its default ctor
template <>
CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::CTaskComplexSeekEntity(
    CEntity* e, int t, int rt, float r, float r2, float c, bool b0, bool b1)
    : entity(e), time(t), retargetTime(rt), radius(r), radius2(r2), radius3(0.0f), field_24(c),
      calc(ZeroSeekCalc_4986()) {
    bit2 = 0;
    bit3 = 0;
    bit1 = b1;
    bit0 = b0;
    moveState = 6;
    if (entity)
        entity->RegisterReference((CEntity**)&entity);
}

// 0x499200 target: ?GetTaskType@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@UAEHXZ
template <>
int CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::GetTaskType() {
    return 0x38b;
}

// 0x499210 target: ??1?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@UAE@XZ

// 0x499270 target: ?MakeAbortable@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@UAE_NPAVCPed@@HPAVCEvent@@@Z
// the same body as the template's (0x470070, Standard calculator; defined in Scripts/ScriptBrainsAndTaskHelpers.cpp)
template <>
bool CSeekRadiusAngle_4986::MakeAbortable(CPed* ped, int b, CEvent* c) {
    if (!b) {
        time = -1;
        limitTimer.start = gTimeMs;
        limitTimer.length = (unsigned)-1;
        limitTimer.set = true;
    }
    bool aborted = m_pSubTask->MakeAbortable(ped, b, c);
    if (aborted) {
        retargetTimer.start = gTimeMs;
        retargetTimer.length = 0;
        retargetTimer.set = true;
    }
    return aborted;
}

// 0x4992d0 target: ??_G?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@UAEPAXI@Z

// 0x499350 target: ?SetTrackingEntity@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@QAEXD@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::SetTrackingEntity(char a0) { bit3 = a0; }

// 0x499370 target: ?SetMoveState@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@QAEXH@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::SetMoveState(int a0) { moveState = a0; }

// 0x499380 target: ?SetGoToPointDistance@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@QAEXM@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset>::SetGoToPointDistance(float a0) { radius3 = a0; }

// 0x499390 target: ?GetSeekPos@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorRadiusAngleOffset@@@@QAE?AUCVector@@PAVCPed@@@Z
// (a header inline of the template; nothing in this unit calls it, so instantiate it explicitly)
template CVector CSeekRadiusAngle_4986::GetSeekPos(CPed*);

// ---- commands 0x67b.. (part 2): callees and globals ----
static int PedHandle_1600(CPed* ped) { // the pool handle of a ped: flags byte + slot << 8 (inlined in the original)
    return gPedPool->GetRef(ped);
}
static float Rad_1600(float deg) { return (float)((double)deg * PI / 180.0); } // degrees -> radians as the original
