#include "ScriptParam.h"
#include "Checkpoint.h"
#include "ColModel.h"
#include "Maths.h"
#include "Pad.h"
#include "Darkel.h"
#include "Object.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Plane.h"
#include "Physical.h"
#include "RunningScript.h"
#include "Pools.h"
#include "Clothes.h"
#include "PlayerInfo.h"
#include "TheScriptsData.h"
#include "DecisionMakers.h"
#include "StreamedScripts.h"
#include "MissionCleanup.h"
#include "AnimAssoc.h"
#include "Fx.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Vector.h"
#include "PedGroup.h"
#include "RGBA.h"
#include "Box.h"
#include "EventGroup.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "PatrolRoute.h"
#include "Vector2D.h"
#include "EntryExit.h"
#include <string.h>
#include <stdlib.h>
// One-line field accessors of CPhysical (mass, turn mass) and CCamera / CCameraFieldAccessors at 0x479dd0-0x479e90.
// Boundary: unproven: the address run ends at the next object (0x479eb0 is outside the unit); split by address.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <math.h>
#include "BaseModelInfo.h"
#include "Brains.h"
#include "Camera.h"
#include "CameraFieldAccessors.h"
#include "InteriorMgr.h"
#include "events/EventClasses.h"
#include "TaskManager.h"
#include "Text.h"
#include "PedIntelligence.h"
#include <new>
#include "tasks/TaskComplexClasses.h"
#include "PathFind.h"
#include "OnscreenTimer.h"
#include "ScriptModelList.h"
#include "DataGlobalsC.h"
#include "ZoneInfo.h"
#include "ScriptConnectLodsObject.h"
#include "Task.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "TheZones.h"
// the first record (type byte +2, model +0xc, chance in percent +0xe) of the entity's type and model wins a
// percent roll and starts (0x4724f0); peds with flags 0x800000 / 0x1000000 of +0x474 (objects with 0x300000
// of +0x140) are skipped
// 0x479dd0
float Func_479dd0(CVector2D* p0, CVector2D* p1) { return p0->y * p1->y + p0->x * p1->x; }

// 0x479df0
void CCamera::Func_479df0(char a0) { m_bCameraPersistTrack = a0; }

// 0x479e00
void CCamera::Func_479e00(char a0) { m_bCameraPersistPosition = a0; }

// 0x479e10
void CCamera::Func_479e10(char a0) { m_bBlockZoom = a0; }

// 0x479e20
int CCameraFieldAccessors::Func_479e20(int a0) { return field_28[a0]; }

// 0x479e30
void CPhysical::SetMass(float mass) { m_mass = mass; }

// 0x479e40
float CPhysical::GetMass() { return m_mass; }

// 0x479e50
void CPhysical::SetTurnMass(float mass) { m_turnMass = mass; }

// 0x479e60
float CPhysical::GetTurnMass() { return m_turnMass; }

// 0x479e70
void CCameraFieldAccessors::Func_479e70(float a0) { field_15c = a0; }

// 0x479e80
float CCameraFieldAccessors::Func_479e80() { return *(float*)&field_c; }

// 0x479e90
char CCameraFieldAccessors::Func_479e90(int a0) { return (1 << a0 & field_32) != 0; }
