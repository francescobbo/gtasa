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

// Unit 0x566000-0x567fe0 (split from unit_56061a.cpp; start: low objmap boundary): pools, ptr node pools.
class CPS2Keyboard;
// The 17 pool pointers, 0xc0189c-0xc018dc (the order of Func_566000's stores). The two list-node pools are
// defined here; the others where their users define them (names ours).
ObjectPool<CPtrNode>* gPtrNodeSinglePool;       // 0xc0189c
ObjectPool<CPtrNodeDouble>* gPtrNodeDoublePool; // 0xc018a0
extern ObjectPool<CEntryInfoNode>* gEntryInfoPool_546;      // 0xc018a4
extern ObjectPool<CColModel>* gColModelPool_c018bc;         // 0xc018bc
extern ObjectPool<CPointRoute>* gPointRoutePool;                   // 0xc018c8
extern ObjectPool<CPatrolRoute>* gPatrolRoutePool;                  // 0xc018cc
extern ObjectPool<CNodeRoute>* gNodeRoutePool;                    // 0xc018d0
extern ObjectPool<CTaskAllocatorPoolSlot>* gTaskAllocatorPool; // 0xc018d4
extern ObjectPool<CPedIntelligence>* gPedIntelPool;         // 0xc018d8

// creates the entity / task / event pools (gta-reversed: CPools::Initialise): each pool constructor is
// inlined after its `new` (PoolClasses.h), the element size is sizeof(slot type)
// 0x566000
void Func_566000() {
    gPtrNodeSinglePool = new CPtrNodePool(70000, 0);
    gPtrNodeDoublePool = new CPtrNodeDoublePool(3200, 0);
    gEntryInfoPool_546 = new CEntryInfoNodePool(500, 0);
    gPedPool = new CPedEntityPool(140, 0);
    gVehiclePool = new CVehiclePool(110, 0);
    gBuildingPool = new CBuildingPool(13500, 0);
    gObjectPool = new CCutsceneObjectPool(350, 0);
    gDummyPool = new CDummyPool(2550, 0);
    gColModelPool_c018bc = new CColModelPool(10150, 0);
    g_taskPool = new CTaskPool(500, 0);
    g_eventPool = new CEventPool(200, 0);
    gPointRoutePool = new CPointRoutePool(64, 0);
    gPatrolRoutePool = new CPatrolRoutePool(32, 0);
    gNodeRoutePool = new CNodeRoutePool(64, 0);
    gTaskAllocatorPool = new CTaskAllocatorPool(16, 0);
    gPedIntelPool = new CPedIntelligencePool(140, 0);
    gPedAttractorPool = new CPedAttractorPool(64, 0);
}

// The pools' scalar deleting destructors (compiler-generated for the deletes in ShutdownPools_567600, which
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

// 0x567550
// debug dump: prints every live object of type 5 that has a position, then "pools have been cleared"
void Func_567550() {
    ObjectPool<CCutsceneObject>* pool = gObjectPool;
    int i = pool->size;
    if (i != 0) {
        do {
            i--;
            if (!pool->flags[i].free) {
                CCutsceneObject* obj = &(pool->objects)[i];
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

// 0x567600
// Deletes the 17 pools (gta-reversed: CPools::ShutDown; strings "Shutdown pool started/done"): each delete
// inlines the pool's scalar deleting destructor (~GamePool flushes). The globals are declared as their
// ObjectPool<T> base elsewhere; the casts give the original's static type.
void ShutdownPools_567600() {
    printf("Shutdown pool started\n");
    delete static_cast<CPtrNodePool*>(gPtrNodeSinglePool);
    delete static_cast<CPtrNodeDoublePool*>(gPtrNodeDoublePool);
    delete static_cast<CEntryInfoNodePool*>(gEntryInfoPool_546);
    delete static_cast<CPedEntityPool*>(gPedPool);
    delete static_cast<CVehiclePool*>(gVehiclePool);
    delete static_cast<CBuildingPool*>(gBuildingPool);
    delete static_cast<CCutsceneObjectPool*>(gObjectPool);
    delete static_cast<CDummyPool*>(gDummyPool);
    delete static_cast<CColModelPool*>(gColModelPool_c018bc);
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
    ObjectPool<CPtrNode>* pool = gPtrNodeSinglePool;
    int i = (int)(p - pool->objects);
    pool->flags[i].byte |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// double-linked list node allocation (operator new in the original)
// 0x567e70
CPtrNodeDouble* PtrNodeDoubleAlloc(size_t) { return gPtrNodeDoublePool->New(); }

// double-linked list node free (operator delete in the original)
// 0x567e80
void PtrNodeDoubleFree(CPtrNodeDouble* p) {
    ObjectPool<CPtrNodeDouble>* pool = gPtrNodeDoublePool;
    int i = (int)(p - pool->objects);
    pool->flags[i].byte |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// unlinks and frees every node
// 0x567ec0
void CPtrList::Flush() {
    for (CPtrNode* n = head; n;) {
        CPtrNode* next = n->next;
        if (head == n)
            head = next;
        else
            for (CPtrNode* p = head; p; p = p->next)
                if (p->next == n) {
                    p->next = next;
                    break;
                }
        ObjectPool<CPtrNode>* pool = gPtrNodeSinglePool;
        int i = (int)(n - pool->objects);
        pool->flags[i].byte |= 0x80;
        if (i < pool->firstFree)
            pool->firstFree = i;
        n = next;
    }
}

// unlinks every node and returns it to the double-node pool
// 0x567f20
void CPtrListDouble::Flush() {
    CPtrNodeDouble* n = first;
    while (n) {
        CPtrNodeDouble* next = n->next;
        if (first == n)
            first = next;
        if (n->prev)
            n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        ObjectPool<CPtrNodeDouble>* pool = gPtrNodeDoublePool;
        int i = (int)(n - pool->objects);
        pool->flags[i].byte |= 0x80;
        if (i < pool->firstFree)
            pool->firstFree = i;
        n = next;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_9400fc = 0.0004f; // 0x9400fc
// 0x567f90
bool CRect::OverlapsWith(CRect* p0) {
    if (!(left > p0->right) && !(right < p0->left) && !(top > p0->bottom) && !(bottom < p0->top)) {
        return true;
    }
    return false;
}

// 0x89acc0 target: ??__Eg_c018e0@@YAXXZ
float g_c018e0 = g_9400fc * 10.0; // 0xc018e0

// 0x567c30
void CPtrNode::Func_567c30(CPtrNode** head) {
    CPtrNode* n = *head;
    if (n == this) {
        *head = next;
        return;
    }
    if (n != 0) {
        while (n->next != this) {
            n = n->next;
            if (n == 0) {
                return;
            }
        }
        n->next = next;
    }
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

// Drafts for 0x567a60 / 0x567bc0 (names are placeholders; the owning class is unknown).
float g_c01900[7]; // 0xc01900
float g_c01954[7]; // 0xc01954
float g_c01970[7]; // 0xc01970
float g_c018e4[7]; // 0xc018e4
float g_c0198c[7]; // 0xc0198c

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
