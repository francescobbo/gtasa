#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include "PtrList.h"
#include "PtrListDouble.h"
#include "Pools.h"
#include "PoolClasses.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "Rect.h"

// Unit 0x566000-0x567fe0 (split from FindPlayer.cpp; start: low objmap boundary): pools, ptr node pools.
class CPS2Keyboard;
// The 17 pool pointers, 0xc0189c-0xc018dc (the order of InitialisePools's stores). The two list-node pools are
// defined here; the others where their users define them (names ours).
ObjectPool<CPtrNode>* gPtrNodeSinglePool;       // 0xc0189c
ObjectPool<CPtrNodeDouble>* gPtrNodeDoublePool; // 0xc018a0
extern ObjectPool<CEntryInfoNode>* gEntryInfoPool_546;      // 0xc018a4
extern ObjectPool<CColModel>* gColModelPool;         // 0xc018bc
extern ObjectPool<CPointRoute>* gPointRoutePool;                   // 0xc018c8
extern ObjectPool<CPatrolRoute>* gPatrolRoutePool;                  // 0xc018cc
extern ObjectPool<CNodeRoute>* gNodeRoutePool;                    // 0xc018d0
extern ObjectPool<CTaskAllocatorPoolSlot>* gTaskAllocatorPool; // 0xc018d4
extern ObjectPool<CPedIntelligence>* gPedIntelPool;         // 0xc018d8

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_Pools = 0.0004f; // 0x9400fc
// 0x89acc0 target: ??__EgGameAccelerationConstX10_Pools@@YAXXZ
float gGameAccelerationConstX10_Pools = gGameAccelerationConst_Pools * 10.0; // 0xc018e0
// Drafts for 0x567a60 / 0x567bc0 (names are placeholders; the owning class is unknown).
float g_c01900[7]; // 0xc01900
float g_c01954[7]; // 0xc01954
float g_c01970[7]; // 0xc01970
float g_c018e4[7]; // 0xc018e4
float g_c0198c[7]; // 0xc0198c

// creates the entity / task / event pools (gta-reversed: CPools::Initialise): each pool constructor is
// inlined after its `new` (PoolClasses.h), the element size is sizeof(slot type)
// name: Android CPools::Initialise(): the same 17 pools
// 0x566000
void InitialisePools() {
    gPtrNodeSinglePool = new CPtrNodePool(70000, 0);
    gPtrNodeDoublePool = new CPtrNodeDoublePool(3200, 0);
    gEntryInfoPool_546 = new CEntryInfoNodePool(500, 0);
    gPedPool = new CPedEntityPool(140, 0);
    gVehiclePool = new CVehiclePool(110, 0);
    gBuildingPool = new CBuildingPool(13500, 0);
    gObjectPool = new CCutsceneObjectPool(350, 0);
    gDummyPool = new CDummyPool(2550, 0);
    gColModelPool = new CColModelPool(10150, 0);
    g_taskPool = new CTaskPool(500, 0);
    g_eventPool = new CEventPool(200, 0);
    gPointRoutePool = new CPointRoutePool(64, 0);
    gPatrolRoutePool = new CPatrolRoutePool(32, 0);
    gNodeRoutePool = new CNodeRoutePool(64, 0);
    gTaskAllocatorPool = new CTaskAllocatorPool(16, 0);
    gPedIntelPool = new CPedIntelligencePool(140, 0);
    gPedAttractorPool = new CPedAttractorPool(64, 0);
}

// The pools' scalar deleting destructors (compiler-generated for the deletes in ShutDownPools, which
// inlines them; same bytes for every pool, order assumed to be the pools' order)
// 0x566ef0 target: ??_G?$GamePool@VCPtrNode@@@@QAEPAXI@Z
// 0x566f50 target: ??_G?$GamePool@VCPtrNodeDouble@@@@QAEPAXI@Z
// 0x566fb0 target: ??_G?$GamePool@VCEntryInfoNode@@@@QAEPAXI@Z
// 0x567010 target: ??_G?$GamePool@VCPed@@@@QAEPAXI@Z
// 0x567070 target: ??_G?$GamePool@UCVehiclePoolSlot@@@@QAEPAXI@Z
// 0x5670d0 target: ??_G?$GamePool@VCBuilding@@@@QAEPAXI@Z
// 0x567130 target: ??_G?$GamePool@VCCutsceneObject@@@@QAEPAXI@Z
// 0x567190 target: ??_G?$GamePool@VCDummy@@@@QAEPAXI@Z
// 0x5671f0 target: ??_G?$GamePool@VCColModel@@@@QAEPAXI@Z
// 0x567250 target: ??_G?$GamePool@UCTaskPoolSlot@@@@QAEPAXI@Z
// 0x5672b0 target: ??_G?$GamePool@UCEventPoolSlot@@@@QAEPAXI@Z
// 0x567310 target: ??_G?$GamePool@UCPointRoute@@@@QAEPAXI@Z
// 0x567370 target: ??_G?$GamePool@VCPatrolRoute@@@@QAEPAXI@Z
// 0x5673d0 target: ??_G?$GamePool@UCNodeRoute@@@@QAEPAXI@Z
// 0x567430 target: ??_G?$GamePool@UCTaskAllocatorPoolSlot@@@@QAEPAXI@Z
// 0x567490 target: ??_G?$GamePool@VCPedIntelligence@@@@QAEPAXI@Z
// 0x5674f0 target: ??_G?$GamePool@UCPedAttractorSlot@@@@QAEPAXI@Z

// object pool at 0xc018b4 (0x19c-byte slots; +0x13c type byte, +0x14 pointer, +0x22 model index): gObjectPool (ObjectPool.h)

// name: Android CPools::CheckPoolsEmpty (called at the end of CWorld::ClearForRestart)
// 0x567550
// debug dump: prints every live object of type 5 that has a position, then "pools have been cleared"
void CheckPoolsEmpty() {
    ObjectPool<CCutsceneObject>* pool = gObjectPool;
    int i = pool->size;
    if (i != 0) {
        do {
            i--;
            if (!pool->flags[i].free) {
                CCutsceneObject* obj = &pool->objects[i];
                if (obj != 0 && obj->m_objectType == 5) {
                    CMatrixLink* base = obj->m_matrix;
                    if (base == 0) {
                        printf("Offending object: MI:%d Coors:%f %f %f\n", (int)obj->m_modelIndex,
                               (double)obj->m_placement.x, (double)obj->m_placement.y, (double)obj->m_placement.z);
                    } else {
                        printf("Offending object: MI:%d Coors:%f %f %f\n", (int)obj->m_modelIndex,
                               (double)base->pos.x, (double)base->pos.y, (double)base->pos.z);
                    }
                }
            }
        } while (i != 0);
    }
    printf("pools have been cleared \n");
}

// name: Android CPools::ShutDown (same 17 deletes)
// 0x567600
// Deletes the 17 pools (gta-reversed: CPools::ShutDown; strings "Shutdown pool started/done"): each delete
// inlines the pool's scalar deleting destructor (~GamePool flushes). The globals are declared as their
// ObjectPool<T> base elsewhere; the casts give the original's static type.
void ShutDownPools() {
    printf("Shutdown pool started\n");
    delete static_cast<CPtrNodePool*>(gPtrNodeSinglePool);
    delete static_cast<CPtrNodeDoublePool*>(gPtrNodeDoublePool);
    delete static_cast<CEntryInfoNodePool*>(gEntryInfoPool_546);
    delete static_cast<CPedEntityPool*>(gPedPool);
    delete static_cast<CVehiclePool*>(gVehiclePool);
    delete static_cast<CBuildingPool*>(gBuildingPool);
    delete static_cast<CCutsceneObjectPool*>(gObjectPool);
    delete static_cast<CDummyPool*>(gDummyPool);
    delete static_cast<CColModelPool*>(gColModelPool);
    delete static_cast<CTaskPool*>(g_taskPool);
    delete static_cast<CEventPool*>(g_eventPool);
    delete static_cast<CPointRoutePool*>(gPointRoutePool);
    delete static_cast<CPatrolRoutePool*>(gPatrolRoutePool);
    delete static_cast<CNodeRoutePool*>(gNodeRoutePool);
    delete static_cast<CTaskAllocatorPool*>(gTaskAllocatorPool);
    delete static_cast<CPedIntelligencePool*>(gPedIntelPool);
    delete static_cast<CPedAttractorPool*>(gPedAttractorPool);
    printf("Shutdown pool done\n");
}

// 0x567bf0
bool CPS2Keyboard::Func_567bf0(int a0, int a1, const char* a2) { return false; }

// 0x567c00
bool CPS2Keyboard::Func_567c00(int a0, int a1, const char* a2) { return false; }

// 0x567cb0
bool CPtrList::IsMember(CEntity* item) {
    for (CPtrNode* n = head; n; n = n->next)
        if ((void*)item == n->item)
            return true;
    return false;
}

// the pool of 8-byte list nodes (CPtrNodePool in PoolClasses.h)
// 0x567ce0 target: ?GetId@?$ObjectPool@VCPtrNode@@@@QAEHH@Z
template int ObjectPool<CPtrNode>::GetId(int i);

// the pool of 12-byte list nodes (CPtrNodeDoublePool in PoolClasses.h)
// 0x567d00 target: ?GetId@?$ObjectPool@VCPtrNodeDouble@@@@QAEHH@Z
template int ObjectPool<CPtrNodeDouble>::GetId(int i);

// pool New for 8-byte list nodes: the ObjectPool<CPtrNode>::New instance (gPtrNodeSinglePool is this pool)
// 0x567d20 target: ?New@?$ObjectPool@VCPtrNode@@@@QAEPAVCPtrNode@@XZ
template CPtrNode* ObjectPool<CPtrNode>::New();

// pool New for 12-byte list nodes: the ObjectPool<CPtrNodeDouble>::New instance (gPtrNodeDoublePool)
// 0x567da0 target: ?New@?$ObjectPool@VCPtrNodeDouble@@@@QAEPAVCPtrNodeDouble@@XZ
template CPtrNodeDouble* ObjectPool<CPtrNodeDouble>::New();

// single-linked list node allocation (operator new in the original)
// 0x567e30
CPtrNode* PtrNodeSingleAlloc(size_t) { return gPtrNodeSinglePool->New(); }

// single-linked list node free (operator delete in the original)
// 0x567e40
void PtrNodeSingleFree(CPtrNode* p) {
    gPtrNodeSinglePool->Delete(p);
}

// double-linked list node allocation (operator new in the original)
// 0x567e70
CPtrNodeDouble* PtrNodeDoubleAlloc(size_t) { return gPtrNodeDoublePool->New(); }

// double-linked list node free (operator delete in the original)
// 0x567e80
void PtrNodeDoubleFree(CPtrNodeDouble* p) {
    gPtrNodeDoublePool->Delete(p);
}

// The nodes' inline Remove(list) (Android: CPtrNodeSingleLink::Remove, CPtrNodeDoubleLink::Remove, PtrList.h).
static inline void RemoveSingle_567(CPtrNode* self, CPtrList& list) {
    if (list.head == self)
        list.head = self->next;
    else {
        for (CPtrNode* prev = list.head; prev; prev = prev->next) {
            if (prev->next == self) {
                prev->next = self->next;
                break;
            }
        }
    }
}
static inline void RemoveDouble_567(CPtrNodeDouble* self, CPtrListDouble& list) {
    if (list.first == self)
        list.first = self->next;
    if (self->prev)
        self->prev->next = self->next;
    if (self->next)
        self->next->prev = self->prev;
}

// unlinks and frees every node
// 0x567ec0
void CPtrList::Flush() {
    CPtrNode* n = head;
    while (n) {
        CPtrNode* old = n;
        n = n->next;
        RemoveSingle_567(old, *this);
        gPtrNodeSinglePool->Delete(old);
    }
}

// unlinks every node and returns it to the double-node pool
// 0x567f20
void CPtrListDouble::Flush() {
    CPtrNodeDouble* n = first;
    while (n) {
        CPtrNodeDouble* old = n;
        n = n->next;
        RemoveDouble_567(old, *this);
        gPtrNodeDoublePool->Delete(old);
    }
}

// 0x567f90
bool CRect::OverlapsWith(CRect* p0) {
    if (!(left > p0->right) && !(right < p0->left) && !(top > p0->bottom) && !(bottom < p0->top)) {
        return true;
    }
    return false;
}

// 0x567c30
void CPtrNode::UnlinkFromList(CPtrNode** head) {
    if (*head == this) {
        *head = this->next;
        return;
    }
    CPtrNode* n = *head;
    while (n) {
        CPtrNode* following = n->next;
        if (following == this)
            break;
        n = following;
    }
    if (n)
        n->next = next;
}

// the 8-byte pool's slot free (CUntypedPool, see PS2Keyboard.h)
// 0x567d80
void CUntypedPool::Func_567d80(void* param_2) {
    int iVar1 = (int)((char*)param_2 - (char*)objects) >> 3;
    flags[iVar1] = flags[iVar1] | 0x80;
    if (iVar1 < firstFree) {
        firstFree = iVar1;
    }
}

// the 12-byte pool's slot free (CUntypedPool, see PS2Keyboard.h)
// 0x567e00
void CUntypedPool::Func_567e00(void* param_2) {
    int iVar1 = (int)((char*)param_2 - (char*)objects) / 0xc;
    flags[iVar1] = flags[iVar1] | 0x80;
    if (iVar1 < firstFree) {
        firstFree = iVar1;
    }
}

// 0x567a60
void Func_567a60() {
    for (int k = 0; k < 7; k++) {
        g_c01900[k] = (g_c01970[k] > g_c01900[k]) ? g_c01970[k] : g_c01900[k];
        g_c018e4[k] = (g_c01954[k] > g_c018e4[k]) ? g_c01954[k] : g_c018e4[k];
    }
}

// 0x567bc0
void Func_567bc0(int param_1) {
    float t = 0.0f - g_c0198c[param_1];
    g_c01970[param_1] = t;
    g_c01954[param_1] = t + g_c01954[param_1];
}
