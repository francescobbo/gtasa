// Boundary: unproven: objmap low at 0x564930..0x566000; ObjectPool and GamePool template instances, pool dtor/ctor pairs and the handle helpers (GetPed, GetVehicle, GetObject)
#include "Vector.h"
#include "Darkel.h"
#include "Wanted.h"
#include "Object.h"
#include "Clothes.h"
#include "AEAudioEntity.h"
#include "PlayerData.h"
#include "PlayerPedData.h"
#include "PathFind.h"
#include "FireMgr.h"
#include "Text.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Pad.h"
#include <windows.h>
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "PlayerInfo.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "RunningScript.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "RwGlobals.h"
#include "Sector.h"
#include "Crosshair.h"
#include "Zone.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "TaskAllocator.h"
#include "PedAttractor.h"
#include "PoolClasses.h"
#include "StreamingInfo_407.h"
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
void SetBigMessage(char* text, unsigned short slot);                               // 0x5950f0
int Func_56f630();                                            // 0x56f630
const char* Func_570ae0();                                    // 0x570ae0 the criminal rating text
void DisplayStatUpdate(int how, unsigned stat, float value); // 0x572370 the stat-change message
extern CText gText;                                   // 0x949960
void RwTextureDestroy(void* tex); // 0x828060
void RwTextureDestroy(void* t);               // 0x828060
struct PoolSlot_564930;
class CVehicle;


extern char g_9e0c01; // 0x9e0c01

static const CVector* MapEntityPosition(CPhysical* entity) {
    CMatrixLink* matrix = entity->m_matrix;
    return matrix ? &matrix->pos : entity->m_placement.GetPos();
}

extern CVector gMapFallbackPosition; // 0xc0187c


// 0x564930 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564930@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564930>::IsFreeAt(int i);

struct PoolSlot_564970;
// 0x564970 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564970@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564970>::IsFreeAt(int i);
// 0x564990 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564970@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564970>::SetFreeAt(int i, bool v);
// 0x5649c0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564970@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564970>::SetIdAt(int i, unsigned char id);

struct PoolSlot_5649e0;
// 0x5649e0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_5649e0>::IsFreeAt(int i);
// 0x564a00 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_5649e0>::SetFreeAt(int i, bool v);
// 0x564a30 target: ?SetIdAt@?$ObjectPool@UPoolSlot_5649e0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_5649e0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564a50;
// 0x564a50 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564a50@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564a50>::IsFreeAt(int i);
// 0x564a70 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564a50@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564a50>::SetFreeAt(int i, bool v);
// 0x564aa0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564a50@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564a50>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564ac0;
// 0x564ac0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564ac0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564ac0>::SetFreeAt(int i, bool v);
// 0x564af0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564ac0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564ac0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564b10;
// 0x564b10 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564b10@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564b10>::SetFreeAt(int i, bool v);
// 0x564b40 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564b10@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564b10>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564b60;
// 0x564b60 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564b60@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564b60>::IsFreeAt(int i);
// 0x564b80 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564b60@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564b60>::SetFreeAt(int i, bool v);
// 0x564bb0 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564b60@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564b60>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564bd0;
// 0x564bd0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564bd0>::IsFreeAt(int i);
// 0x564bf0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564bd0>::SetFreeAt(int i, bool v);
// 0x564c20 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564bd0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564bd0>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564c40;
// 0x564c40 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564c40@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564c40>::IsFreeAt(int i);
// 0x564c60 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564c40@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564c40>::SetFreeAt(int i, bool v);
// 0x564c90 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564c40@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564c40>::SetIdAt(int i, unsigned char id);

struct PoolSlot_564cb0;
// 0x564cb0 target: ?IsFreeAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAE_NH@Z
template bool ObjectPool<PoolSlot_564cb0>::IsFreeAt(int i);
// 0x564cd0 target: ?SetFreeAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAEXH_N@Z
template void ObjectPool<PoolSlot_564cb0>::SetFreeAt(int i, bool v);
// 0x564d00 target: ?SetIdAt@?$ObjectPool@UPoolSlot_564cb0@@@@QAEXHE@Z
template void ObjectPool<PoolSlot_564cb0>::SetIdAt(int i, unsigned char id);

// 0x564d20 target: ?Flush@?$ObjectPool@UPoolSlot_564d20@@@@QAEXXZ
struct PoolSlot_564d20;
template void ObjectPool<PoolSlot_564d20>::Flush();

// 0x564d60 target: ?Flush@?$ObjectPool@UPoolSlot_564d60@@@@QAEXXZ
struct PoolSlot_564d60;
template void ObjectPool<PoolSlot_564d60>::Flush();

// 0x564da0 target: ?Flush@?$ObjectPool@UPoolSlot_564da0@@@@QAEXXZ
struct PoolSlot_564da0;
template void ObjectPool<PoolSlot_564da0>::Flush();

// 0x564de0 target: ?Flush@?$ObjectPool@UPoolSlot_564de0@@@@QAEXXZ
struct PoolSlot_564de0;
template void ObjectPool<PoolSlot_564de0>::Flush();

// 0x564e20 target: ?Flush@?$ObjectPool@UPoolSlot_564e20@@@@QAEXXZ
struct PoolSlot_564e20;
template void ObjectPool<PoolSlot_564e20>::Flush();

// 0x564e60 target: ?Flush@?$ObjectPool@UPoolSlot_564e60@@@@QAEXXZ
struct PoolSlot_564e60;
template void ObjectPool<PoolSlot_564e60>::Flush();

// 0x564ea0 target: ?Flush@?$ObjectPool@UPoolSlot_564ea0@@@@QAEXXZ
struct PoolSlot_564ea0;
template void ObjectPool<PoolSlot_564ea0>::Flush();

// 0x564ee0 target: ?Flush@?$ObjectPool@UPoolSlot_564ee0@@@@QAEXXZ
struct PoolSlot_564ee0;
template void ObjectPool<PoolSlot_564ee0>::Flush();

// 0x564f20 target: ?Flush@?$ObjectPool@UPoolSlot_564f20@@@@QAEXXZ
struct PoolSlot_564f20;
template void ObjectPool<PoolSlot_564f20>::Flush();

// 0x564f60 target: ?Flush@?$ObjectPool@UPoolSlot_564f60@@@@QAEXXZ
struct PoolSlot_564f60;
template void ObjectPool<PoolSlot_564f60>::Flush();

// 0x564fa0 target: ?Flush@?$ObjectPool@UPoolSlot_564fa0@@@@QAEXXZ
struct PoolSlot_564fa0;
template void ObjectPool<PoolSlot_564fa0>::Flush();

// 0x564fe0 target: ?Flush@?$ObjectPool@UPoolSlot_564fe0@@@@QAEXXZ
struct PoolSlot_564fe0;
template void ObjectPool<PoolSlot_564fe0>::Flush();

// 0x565020 target: ?Flush@?$ObjectPool@UPoolSlot_565020@@@@QAEXXZ
struct PoolSlot_565020;
template void ObjectPool<PoolSlot_565020>::Flush();

// 0x565060 target: ?Flush@?$ObjectPool@UPoolSlot_565060@@@@QAEXXZ
struct PoolSlot_565060;
template void ObjectPool<PoolSlot_565060>::Flush();

// 0x5650a0 target: ?Flush@?$ObjectPool@UPoolSlot_5650a0@@@@QAEXXZ
struct PoolSlot_5650a0;
template void ObjectPool<PoolSlot_5650a0>::Flush();

// 0x5650e0 target: ?Flush@?$ObjectPool@UPoolSlot_5650e0@@@@QAEXXZ
struct PoolSlot_5650e0;
template void ObjectPool<PoolSlot_5650e0>::Flush();

// 0x565120 target: ?Flush@?$ObjectPool@UPoolSlot_565120@@@@QAEXXZ
struct PoolSlot_565120;
template void ObjectPool<PoolSlot_565120>::Flush();

// 0x5656e0 target: ??1?$GamePool@UCVehiclePoolSlot@@@@QAE@XZ
template GamePool<CVehiclePoolSlot>::~GamePool();

// 0x565840 target: ??1?$GamePool@VCCutsceneObject@@@@QAE@XZ
template GamePool<CCutsceneObject>::~GamePool();

// 0x5653e0 target: ??1?$GamePool@VCPtrNode@@@@QAE@XZ
template GamePool<CPtrNode>::~GamePool();

// 0x565420 target: ?CountUsed@?$GamePool@VCPtrNode@@@@QAEHXZ
template int GamePool<CPtrNode>::CountUsed();

// 0x565440 target: ??0?$GamePool@VCPtrNodeDouble@@@@QAE@IH@Z
template GamePool<CPtrNodeDouble>::GamePool(unsigned int count, int); // CPtrNodeDoublePool

// 0x5654a0 target: ??1?$GamePool@VCPtrNodeDouble@@@@QAE@XZ
template GamePool<CPtrNodeDouble>::~GamePool();

// 0x5654e0 target: ?CountUsed@?$GamePool@VCPtrNodeDouble@@@@QAEHXZ
template int GamePool<CPtrNodeDouble>::CountUsed();

// 0x565500 target: ??0?$GamePool@VCEntryInfoNode@@@@QAE@IH@Z
template GamePool<CEntryInfoNode>::GamePool(unsigned int count, int); // CEntryInfoNodePool

// 0x5655c0 target: ??0?$GamePool@VCPed@@@@QAE@IH@Z
template GamePool<CPed>::GamePool(unsigned int count, int); // CPedEntityPool

// 0x565680 target: ??0?$GamePool@UCVehiclePoolSlot@@@@QAE@IH@Z
template GamePool<CVehiclePoolSlot>::GamePool(unsigned int count, int); // CVehiclePool

// 0x565560 target: ??1?$GamePool@VCEntryInfoNode@@@@QAE@XZ
template GamePool<CEntryInfoNode>::~GamePool();

// 0x5655a0 target: ?CountUsed@?$GamePool@VCEntryInfoNode@@@@QAEHXZ
template int GamePool<CEntryInfoNode>::CountUsed();

// 0x565620 target: ??1?$GamePool@VCPed@@@@QAE@XZ
template GamePool<CPed>::~GamePool();

// 0x565660 target: ?CountUsed@?$GamePool@VCPed@@@@QAEHXZ
template int GamePool<CPed>::CountUsed();

// 0x565780 target: ??1?$GamePool@VCBuilding@@@@QAE@XZ
template GamePool<CBuilding>::~GamePool();

// 0x5657c0 target: ?CountUsed@?$GamePool@VCBuilding@@@@QAEHXZ
template int GamePool<CBuilding>::CountUsed();

// 0x5658e0 target: ??1?$GamePool@VCDummy@@@@QAE@XZ
template GamePool<CDummy>::~GamePool();

// 0x565920 target: ?CountUsed@?$GamePool@VCDummy@@@@QAEHXZ
template int GamePool<CDummy>::CountUsed();

// 0x5659a0 target: ??1?$GamePool@VCColModel@@@@QAE@XZ
template GamePool<CColModel>::~GamePool();

// 0x5659e0 target: ?CountUsed@?$GamePool@VCColModel@@@@QAEHXZ
template int GamePool<CColModel>::CountUsed();

// 0x565a60 target: ??1?$GamePool@UCTaskPoolSlot@@@@QAE@XZ
template GamePool<CTaskPoolSlot>::~GamePool();

// 0x565aa0 target: ?CountUsed@?$GamePool@UCTaskPoolSlot@@@@QAEHXZ
template int GamePool<CTaskPoolSlot>::CountUsed();

// 0x565b20 target: ??1?$GamePool@UCEventPoolSlot@@@@QAE@XZ
template GamePool<CEventPoolSlot>::~GamePool();

// 0x565b60 target: ?CountUsed@?$GamePool@UCEventPoolSlot@@@@QAEHXZ
template int GamePool<CEventPoolSlot>::CountUsed();

// 0x565be0 target: ??1?$GamePool@UCPointRoute@@@@QAE@XZ
template GamePool<CPointRoute>::~GamePool();

// 0x565c20 target: ?CountUsed@?$GamePool@UCPointRoute@@@@QAEHXZ
template int GamePool<CPointRoute>::CountUsed();

// 0x565ca0 target: ??1?$GamePool@VCPatrolRoute@@@@QAE@XZ
template GamePool<CPatrolRoute>::~GamePool();

// 0x565ce0 target: ?CountUsed@?$GamePool@VCPatrolRoute@@@@QAEHXZ
template int GamePool<CPatrolRoute>::CountUsed();

// 0x565d60 target: ??1?$GamePool@UCNodeRoute@@@@QAE@XZ
template GamePool<CNodeRoute>::~GamePool();

// 0x565da0 target: ?CountUsed@?$GamePool@UCNodeRoute@@@@QAEHXZ
template int GamePool<CNodeRoute>::CountUsed();

// 0x565e20 target: ??1?$GamePool@UCTaskAllocatorPoolSlot@@@@QAE@XZ
template GamePool<CTaskAllocatorPoolSlot>::~GamePool();

// 0x565e60 target: ?CountUsed@?$GamePool@UCTaskAllocatorPoolSlot@@@@QAEHXZ
template int GamePool<CTaskAllocatorPoolSlot>::CountUsed();

// 0x565ee0 target: ??1?$GamePool@VCPedIntelligence@@@@QAE@XZ
template GamePool<CPedIntelligence>::~GamePool();

// 0x565f20 target: ?CountUsed@?$GamePool@VCPedIntelligence@@@@QAEHXZ
template int GamePool<CPedIntelligence>::CountUsed();

// 0x565fa0 target: ??1?$GamePool@UCPedAttractorSlot@@@@QAE@XZ
template GamePool<CPedAttractorSlot>::~GamePool();

// 0x565fe0 target: ?CountUsed@?$GamePool@UCPedAttractorSlot@@@@QAEHXZ
template int GamePool<CPedAttractorSlot>::CountUsed();

// Draft first-pass functions (bring-up). 0x561280 also has the gText/PrintBig/IncrementStat calls.
void PrintBig(const char* text, unsigned time, unsigned short style); // 0x6ccc90

// 0x565160
int GetPedRef(CPed* ped) {
    return gPedPool->GetRef(ped);
}

// 0x565190
CPed* GetPed(int handle) {
    return gPedPool->GetAtRef(handle);
}

// 0x5651c0
int GetVehicleRef(CVehicle* v) {
    return gVehiclePool->GetRef((CVehiclePoolSlot*)v);
}

// 0x5651f0
CVehicle* GetVehicle(int handle) {
    return (CVehicle*)gVehiclePool->GetAtRef(handle);
}

// Draft pool helpers (object pool, slot size 0x19c), first pass.
class CObject;

// 0x565220
int GetObjectRef(CObject* o) {
    return gObjectPool->GetRef((CCutsceneObject*)o);
}

// 0x565250
CObject* GetObject(int handle) {
    return (CObject*)gObjectPool->GetAtRef(handle);
}

bool Func_76cd00(CObject* obj);      // 0x76cd00
void WorldRemove(class CEntity* e);        // 0x57c480
void WorldAdd(class CEntity* e);           // 0x57c410

// 0x565280
// Draft-faithful: a non-free slot in state 3 is deleted; otherwise it is moved into a fresh
// object of the same model (the copy keeps 0x19c bytes), and the old slot is deleted.
void MakeSureSlotInObjectPoolIsEmpty(int slot) {
    if (gObjectPool->flags[slot].free)
        return;
    CObject* obj = &gObjectPool->objects[slot];
    if (obj->m_objectType == 3) {
        WorldRemove((CEntity*)obj);
        delete obj;
        return;
    }
    if (Func_76cd00(obj))
        return;
    CObject* dst = new CObject(obj->m_modelIndex, false);
    WorldRemove((CEntity*)obj);
    memcpy(((void*)dst), obj, sizeof(CCutsceneObject)); // the whole pool slot: slots are 0x19c, the size of the largest CObject subclass (CCutsceneObject), though dst is built as a 0x17c CObject
    WorldAdd((CEntity*)dst);
    obj->m_rwObject = 0;
    delete obj;
    dst->m_references = 0;
}

// The pool constructors (GamePool<T>, inline in PoolClasses.h): out-of-line template instances, unreferenced
// 0x565380 target: ??0?$GamePool@VCPtrNode@@@@QAE@IH@Z
template GamePool<CPtrNode>::GamePool(unsigned int count, int); // CPtrNodePool

// 0x565720 target: ??0?$GamePool@VCBuilding@@@@QAE@IH@Z
template GamePool<CBuilding>::GamePool(unsigned int count, int); // CBuildingPool

// 0x5657e0 target: ??0?$GamePool@VCCutsceneObject@@@@QAE@IH@Z
template GamePool<CCutsceneObject>::GamePool(unsigned int count, int); // CCutsceneObjectPool

// 0x565880 target: ??0?$GamePool@VCDummy@@@@QAE@IH@Z
template GamePool<CDummy>::GamePool(unsigned int count, int); // CDummyPool

// 0x565940 target: ??0?$GamePool@VCColModel@@@@QAE@IH@Z
template GamePool<CColModel>::GamePool(unsigned int count, int); // CColModelPool

// 0x565a00 target: ??0?$GamePool@UCTaskPoolSlot@@@@QAE@IH@Z
template GamePool<CTaskPoolSlot>::GamePool(unsigned int count, int); // CTaskPool

// 0x565ac0 target: ??0?$GamePool@UCEventPoolSlot@@@@QAE@IH@Z
template GamePool<CEventPoolSlot>::GamePool(unsigned int count, int); // CEventPool

// 0x565b80 target: ??0?$GamePool@UCPointRoute@@@@QAE@IH@Z
template GamePool<CPointRoute>::GamePool(unsigned int count, int); // CPointRoutePool

// 0x565c40 target: ??0?$GamePool@VCPatrolRoute@@@@QAE@IH@Z
template GamePool<CPatrolRoute>::GamePool(unsigned int count, int); // CPatrolRoutePool

// 0x565d00 target: ??0?$GamePool@UCNodeRoute@@@@QAE@IH@Z
template GamePool<CNodeRoute>::GamePool(unsigned int count, int); // CNodeRoutePool

// 0x565dc0 target: ??0?$GamePool@UCTaskAllocatorPoolSlot@@@@QAE@IH@Z
template GamePool<CTaskAllocatorPoolSlot>::GamePool(unsigned int count, int); // CTaskAllocatorPool

// 0x565e80 target: ??0?$GamePool@VCPedIntelligence@@@@QAE@IH@Z
template GamePool<CPedIntelligence>::GamePool(unsigned int count, int); // CPedIntelligencePool

// 0x565f40 target: ??0?$GamePool@UCPedAttractorSlot@@@@QAE@IH@Z
template GamePool<CPedAttractorSlot>::GamePool(unsigned int count, int); // CPedAttractorPool
