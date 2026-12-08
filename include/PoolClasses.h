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
// The game's object pools (gta-reversed's CPool<T>; the template name is ours). Constructor and destructor are inline:
// CPools::Initialise (0x566000) inlines all 17 after `new` (operator new 0x14 bytes, an EH state that frees
// it if the constructor throws). The out-of-line instances at 0x565380-0x565f40 (PoolInstances.cpp, explicit
// instantiations; no caller), each followed by its destructor, are the template's COMDAT copies.
// The constructor takes the slot count and a second stack argument it never reads (ret 0x8; gta-reversed
// CPool(size, name)): count elements of sizeof(T), then count flag bytes set to 0x80. The pool has no vtable.
// The element type is the pool's slot: the largest class it holds (tools/layout64.py checks that on 64-bit).

// sizeof(T) bytes without T's constructor: `new PoolSlotBytes<T>[n]` is the original's allocation, n * sizeof(T)
// overflow-checked (mul, seto: 0x56538e) through operator new[] (0x852ef2, <new> is included); the slots are
// constructed later by the users' placement news. On 64-bit the stride stays sizeof(T), a multiple of its
// alignment, and operator new[] returns memory aligned for any type.
template <class T>
struct PoolSlotBytes {
    char bytes[sizeof(T)];
};

template <class T>
struct GamePool : ObjectPool<T> {
    GamePool(unsigned int count, int) {
        this->objects = (T*)new PoolSlotBytes<T>[count];
        this->flags = new PoolFlags[count];
        this->ownsArrays = true;
        this->size = count;
        this->firstFree = -1;
        for (int i = 0; i < (int)count; i++) { // the flag helpers: 0x566000 56% (direct bitfields 45%)
            PoolSetFree(this, i, true);
            PoolSetId(this, i, 0);
        }
    }
    // 0x5653e0, ... (each after its constructor, PoolInstances.cpp); delete through the pool's own type gives the
    // scalar deleting destructors 0x566ef0-0x5674f0 and ShutdownPools (0x567600) inlines them
    ~GamePool() { this->Flush(); }
};
// Names ours, after the element type. The element type of each is the class whose size is the pool's stride
// (gta-reversed names the largest class of each pool, in the same order).
typedef GamePool<CPtrNode> CPtrNodePool;                         // 0xc0189c, slot 8
typedef GamePool<CPtrNodeDouble> CPtrNodeDoublePool;             // 0xc018a0, slot 0xc
typedef GamePool<CEntryInfoNode> CEntryInfoNodePool;             // 0xc018a4, slot 0x14
typedef GamePool<CPed> CPedEntityPool;                           // 0xc018a8, slot 0x7c4
typedef GamePool<CVehiclePoolSlot> CVehiclePool;                 // 0xc018ac, slot 0xa18
typedef GamePool<CBuilding> CBuildingPool;                       // 0xc018b0, slot 0x38
typedef GamePool<CCutsceneObject> CCutsceneObjectPool;           // 0xc018b4, slot 0x19c
typedef GamePool<CDummy> CDummyPool;                             // 0xc018b8, slot 0x38
typedef GamePool<CColModel> CColModelPool;                       // 0xc018bc, slot 0x30
typedef GamePool<CTaskPoolSlot> CTaskPool;                       // 0xc018c0, slot 0x80
typedef GamePool<CEventPoolSlot> CEventPool;                     // 0xc018c4, slot 0x44
typedef GamePool<CPointRoute> CPointRoutePool;                   // 0xc018c8, slot 0x64
typedef GamePool<CPatrolRoute> CPatrolRoutePool;                 // 0xc018cc, slot 0x1a4
typedef GamePool<CNodeRoute> CNodeRoutePool;                     // 0xc018d0, slot 0x24
typedef GamePool<CTaskAllocatorPoolSlot> CTaskAllocatorPool;     // 0xc018d4, slot 0x20 (gta-reversed: CPool<CTaskAllocator, char[32]>)
typedef GamePool<CPedIntelligence> CPedIntelligencePool;         // 0xc018d8, slot 0x294
typedef GamePool<CPedAttractorSlot> CPedAttractorPool;           // 0xc018dc, slot 0xc4
