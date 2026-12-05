#pragma once
#include "Pools.h" // Pool.h and the entity classes of the entity pools
#include "PtrNode.h"
#include "PtrNodeDouble.h"
#include "EntryInfoNode.h"
#include "ColModel.h"
#include "Task.h"
#include "Event.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "TaskAllocator.h"
#include "PedIntelligence.h"
#include "PedAttractor.h"
// The constructors of the game's object pools (0x565380-0x565fa0), in the order of gta-reversed's
// CPools::Initialise (the stride of each is the size of its element type). Each takes the slot count and a
// second stack argument it never reads (ret 0x8; gta-reversed CPool(size, name)): count elements of the slot
// size, then count flag bytes set to 0x80. The pool has no vtable; the derived struct only carries the
// out-of-line constructor, as in src/IplStore.cpp. Class names ours, after the element type (the stride is
// proved by the constructor; the type is named by gta-reversed's pool of that size and order).
struct CPtrNodePool : ObjectPool<CPtrNode> { // slot 8
    CPtrNodePool(unsigned int count, int unused); // 0x565380
};
struct CPtrNodeDoublePool : ObjectPool<CPtrNodeDouble> { // slot 0xc
    CPtrNodeDoublePool(unsigned int count, int unused); // 0x565440
};
struct CEntryInfoNodePool : ObjectPool<CEntryInfoNode> { // slot 0x14
    CEntryInfoNodePool(unsigned int count, int unused); // 0x565500
};
struct CPedEntityPool : ObjectPool<CPed> { // slot 0x7c4
    CPedEntityPool(unsigned int count, int unused); // 0x5655c0
};
struct CVehiclePool : ObjectPool<CVehiclePoolSlot> { // slot 0xa18
    CVehiclePool(unsigned int count, int unused); // 0x565680
};
struct CBuildingPool : ObjectPool<CBuilding> { // slot 0x38
    CBuildingPool(unsigned int count, int unused); // 0x565720
};
struct CCutsceneObjectPool : ObjectPool<CCutsceneObject> { // slot 0x19c
    CCutsceneObjectPool(unsigned int count, int unused); // 0x5657e0
};
struct CDummyPool : ObjectPool<CDummy> { // slot 0x38
    CDummyPool(unsigned int count, int unused); // 0x565880
};
struct CColModelPool : ObjectPool<CColModel> { // slot 0x30
    CColModelPool(unsigned int count, int unused); // 0x565940
};
struct CTaskPool : ObjectPool<CTaskPoolSlot> { // slot 0x80
    CTaskPool(unsigned int count, int unused); // 0x565a00
};
struct CEventPool : ObjectPool<CEventPoolSlot> { // slot 0x44
    CEventPool(unsigned int count, int unused); // 0x565ac0
};
struct CPointRoutePool : ObjectPool<CPointRoute> {
    CPointRoutePool(unsigned int count, int unused); // 0x565b80
};
struct CPatrolRoutePool : ObjectPool<CPatrolRoute> {
    CPatrolRoutePool(unsigned int count, int unused); // 0x565c40
};
struct CNodeRoutePool : ObjectPool<CNodeRoute> {
    CNodeRoutePool(unsigned int count, int unused); // 0x565d00
};
struct CTaskAllocatorPool : ObjectPool<CTaskAllocatorPlayerCommandAttack> { // slot 0x20, gta-reversed: CPool<CTaskAllocator, char[32]>
    CTaskAllocatorPool(unsigned int count, int unused); // 0x565dc0
};
struct CPedIntelligencePool : ObjectPool<CPedIntelligence> {
    CPedIntelligencePool(unsigned int count, int unused); // 0x565e80
};
struct CPedAttractorPool : ObjectPool<CPedAttractor> {
    CPedAttractorPool(unsigned int count, int unused); // 0x565f40
};
