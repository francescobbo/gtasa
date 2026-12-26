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
#include "tasks/TaskPlaceholders.h"
#include "ColPoint.h"
#include "Pad.h"
#include "Vehicle.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "ColModel.h"
#include "PointRoute.h"
#include "PedObstacleRouting.h"
#include "Event.h"
#include <stdlib.h>
#include "DamageCalc.h"
#include "ColSphere.h"
#include "TaskSimpleHitData.h"
#include "Wanted.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "Checkpoints.h"
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorRadiusAngleOffset> CSeekRadiusAngle_4986; // vtable 0x8a3c4c

class CPed;

// Pass-through inline: makes MSVC spill the angle to a temp before the other arguments, as the
// original does (0x679a30). The real source construct is unknown.
inline float AngleArg_679(float a) { return a; }

// 0x4987d0 target: ??0CTaskComplexDiveFromAttachedEntityAndGetUp@@QAE@H@Z
CTaskComplexDiveFromAttachedEntityAndGetUp::CTaskComplexDiveFromAttachedEntityAndGetUp(int side)
    : CTaskComplexEvasiveDiveAndGetUp(0, side, CVector(0.0f, 0.0f, 0.0f), true) {}

// 0x498820
CTask* CTaskComplexDiveFromAttachedEntityAndGetUp::Clone() {
    return new CTaskComplexDiveFromAttachedEntityAndGetUp(m_UnconsciousTime);
}

// 0x498890
int CTaskComplexDiveFromAttachedEntityAndGetUp::GetTaskType() { return 513; }

// a script fx slot (handle, type 1) freed

// 0x4988a0 target: ??_GCTaskComplexDiveFromAttachedEntityAndGetUp@@UAEPAXI@Z
CTaskComplexDiveFromAttachedEntityAndGetUp::~CTaskComplexDiveFromAttachedEntityAndGetUp() {}

// 0x4988f0 target: ??0CEntitySeekPosCalculatorRadiusAngleOffset@@QAE@MM@Z
CEntitySeekPosCalculatorRadiusAngleOffset::CEntitySeekPosCalculatorRadiusAngleOffset(float radius, float angle) {
    this->radius = radius;
    this->angle = angle;
}

// 0x498910 target: ??1CEntitySeekPosCalculator@@QAE@XZ

// CVector is an aggregate (C++03): the original's CVector(x, y, z) temporaries
static inline CVector MakeVector(float x, float y, float z) {
    CVector v = CVector(x, y, z);
    return v;
}
