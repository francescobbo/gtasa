// Boundary: unproven: objmap low confidence; split by CPointRoute / CPatrolRoute / CNodeRoute pools (0x467d80-0x468400) and camera/script one-liners by address.
#include "Common.h"
#include "Maths.h"
#include "Pad.h"
#include "HandlingMgr.h"
#include "World.h"
#include "StaticObjects.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "PathNode.h"
#include "NodeAddress.h"
#include "PathIntersectionInfo.h"
#include "PhoneBooth.h"
#include "Garage.h"
#include "HandlingData.h"
#include "VehicleModelInfo.h"
#include "Weapon.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
#include "Vector2D.h"
#include "Pickup.h"
#include "Automobile.h"
#include "Bike.h"
#include "Bmx.h"
#include "Boat.h"
#include "Heli.h"
#include "Plane.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "AudioEngine.h"
#include "Fx.h"
#include "FxManager.h"
#include "HudColours.h"
#include "TaskManager.h"
#include "Wanted.h"
#include "PathFind.h"
#include "PointRoute.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "StoredCar.h"
#include "PlayerInfo.h"
#include "Text.h"
#include "Camera.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Object.h"
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "HashSlotAccessors.h"
#include "RGBA.h"
#include "DamageMgr.h"
#include "Entity.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Sector.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pool.h"
#include "Building.h"
#include "Pools.h"
#include "OnscreenTimer.h"
#include "SearchGridCell.h"
#include "CIntList8.h"
#include "rw_api.h"
#include "CPathSearchLink.h"
#include "RunningScript.h"
#include "ColPoint.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Matrix.h"
#include "FireMgr.h"
#include "rw_min.h"
#include "DecisionMakers.h"
#include "PatrolRoute.h"
#include "FlagByteTable.h"
#include "CameraCutFlags.h"
#include "QueuedRoadBlock.h"
#include "GameLogic.h"
#include "CarRoadLinks.h"
#include "CollisionTests.h"
#include "FindPlayer.h"
#include "Font.h"
#include "Garages.h"
#include "HudDraw.h"
#include "MenuRows.h"
#include "PedPopulation.h"
#include "Stats.h"
#include "Streaming.h"
#include "TextFunctions.h"
#include "VisibilityPlugins.h"
#include "RoadBlocks.h"
#include "Routes.h"
#include "TaskComplexWanderCop.h"








// CGarage::Update (0x44dfa0) and what it uses. Garage fields by offset: door position +0x38, timer +0x3c,
// target vehicle +0x40, type +0x4c, state +0x4d, flags +0x4e
void DestroyVehicleAndDriverAndPassengers(CVehicle* v);                                             // 0x70c3a0
static int ClampPathCoordinate_4511(float coordinate);





extern unsigned int _ftol2_sse();                               // 0x853e30
extern float __CIatan2();                                       // 0x8547ea
// 0x466292-0x468550: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


ObjectPool<CPointRoute>* gPointRoutePool;   // 0xc018c8
ObjectPool<CPatrolRoute>* gPatrolRoutePool; // 0xc018cc
ObjectPool<CNodeRoute>* gNodeRoutePool;     // 0xc018d0
// 0x467d80 target: ?IsFreeAt@?$ObjectPool@UCPointRoute@@@@QAE_NH@Z
template bool ObjectPool<CPointRoute>::IsFreeAt(int i);

// the route pools' flag accessors, out of line (pools 0xc018c8 / 0xc018cc / 0xc018d0)
// 0x467da0 target: ?GetId@?$ObjectPool@UCPointRoute@@@@QAEHH@Z
template int ObjectPool<CPointRoute>::GetId(int i);
// 0x467dc0 target: ?SetFreeAt@?$ObjectPool@UCPointRoute@@@@QAEXH_N@Z
template void ObjectPool<CPointRoute>::SetFreeAt(int i, bool v);

// 0x467df0 target: ?SetIdAt@?$ObjectPool@UCPointRoute@@@@QAEXHE@Z
template void ObjectPool<CPointRoute>::SetIdAt(int i, unsigned char id);

// 0x467e10 target: ?IsFreeAt@?$ObjectPool@VCPatrolRoute@@@@QAE_NH@Z
template bool ObjectPool<CPatrolRoute>::IsFreeAt(int i);

// 0x467e30 target: ?GetId@?$ObjectPool@VCPatrolRoute@@@@QAEHH@Z
template int ObjectPool<CPatrolRoute>::GetId(int i);
// 0x467e50 target: ?SetFreeAt@?$ObjectPool@VCPatrolRoute@@@@QAEXH_N@Z
template void ObjectPool<CPatrolRoute>::SetFreeAt(int i, bool v);

// 0x467e80 target: ?SetIdAt@?$ObjectPool@VCPatrolRoute@@@@QAEXHE@Z
template void ObjectPool<CPatrolRoute>::SetIdAt(int i, unsigned char id);

// 0x467ea0 target: ?IsFreeAt@?$ObjectPool@UCNodeRoute@@@@QAE_NH@Z
template bool ObjectPool<CNodeRoute>::IsFreeAt(int i);

// 0x467ec0 target: ?GetId@?$ObjectPool@UCNodeRoute@@@@QAEHH@Z
template int ObjectPool<CNodeRoute>::GetId(int i);
// 0x467ee0 target: ?SetFreeAt@?$ObjectPool@UCNodeRoute@@@@QAEXH_N@Z
template void ObjectPool<CNodeRoute>::SetFreeAt(int i, bool v);

// 0x467f10 target: ?SetIdAt@?$ObjectPool@UCNodeRoute@@@@QAEXHE@Z
template void ObjectPool<CNodeRoute>::SetIdAt(int i, unsigned char id);

// 0x467f30 target: ?New@?$ObjectPool@UCPointRoute@@@@QAEPAUCPointRoute@@XZ

// 0x467f90 target: ?Delete@?$ObjectPool@UCPointRoute@@@@QAEXPAUCPointRoute@@@Z
template void ObjectPool<CPointRoute>::Delete(CPointRoute* p);

// 0x467fc0 target: ?New@?$ObjectPool@VCPatrolRoute@@@@QAEPAVCPatrolRoute@@XZ

// 0x468020 target: ?Delete@?$ObjectPool@VCPatrolRoute@@@@QAEXPAVCPatrolRoute@@@Z
template void ObjectPool<CPatrolRoute>::Delete(CPatrolRoute* p);

// 0x468050 target: ?New@?$ObjectPool@UCNodeRoute@@@@QAEPAUCNodeRoute@@XZ

// 0x4680b0 target: ?Delete@?$ObjectPool@UCNodeRoute@@@@QAEXPAUCNodeRoute@@@Z
template void ObjectPool<CNodeRoute>::Delete(CNodeRoute* p);

// 0x4680e0 target: ??2CPointRoute@@SAPAXI@Z
void* CPointRoute::operator new(size_t size) { return gPointRoutePool->New(); }

// frees a route (pool 0xc018c8, 100 bytes)
// 0x4680f0 target: ??3CPointRoute@@SAXPAX@Z
void CPointRoute::operator delete(void* route) { gPointRoutePool->Delete((CPointRoute*)route); }

// 0x468130 target: ??2CPatrolRoute@@SAPAXI@Z
void* CPatrolRoute::operator new(size_t size) { return gPatrolRoutePool->New(); }

// 0x468140 target: ??3CPatrolRoute@@SAXPAX@Z
void CPatrolRoute::operator delete(void* p) {
    gPatrolRoutePool->Delete((CPatrolRoute*)p);
}

// 0x468180 target: ??2CNodeRoute@@SAPAXI@Z
void* CNodeRoute::operator new(size_t size) { return gNodeRoutePool->New(); }

// frees a point route (pool 0xc018d0, 0x24 bytes)
// 0x468190 target: ??3CNodeRoute@@SAXPAX@Z
void CNodeRoute::operator delete(void* route) { gNodeRoutePool->Delete((CNodeRoute*)route); }

// 0x4681d0 target: ?Set@CVector@@QAEXMMM@Z

// 0x4681f0
void CCamera::Func_4681f0(char a0) { m_bCinemaCamera = a0; }

// 0x468240
int CEntity::IsStaticOrWaitingForCollision() {
    if (!(m_flags & 4) && !(m_flags & 0x40000)) {
        return 0;
    }
    return 1;
}

// 0x468270
unsigned GetRealFrameMilliseconds() {
    return (unsigned)(gTimeStepNonClipped / 50.0 * 1000.0);
}

// 0x4682d0
void CFlagByteTable::Func_4682d0(int a0, char a1) { field_4[a0].field_0 = a1; }

// 0x4682f0
CCameraCutFlags* Func_4682f0(CCameraCutFlags* p0, CCameraCutFlags* p1) {
    p0->field_0 = p1->field_0;
    return p1;
}

// 0x468300
short* Func_468300(short* p0, short* p1) {
    *p0 = *p1;
    return p1;
}

// 0x468390
void CCamera::Func_468390(char a0) {
    if (m_bJust_Switched != 57) {
        if (m_bJust_Switched != 58) {
            m_bJust_Switched = a0;
            return;
        }
        return;
    } else {
        return;
    }
}

// 0x4683b0
void CCameraCutFlags::Func_4683b0(float a0) { field_24 = a0; }

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x4682b0
unsigned Func_4682b0() { return 0; }
