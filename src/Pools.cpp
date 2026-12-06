#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include "PtrList.h"
#include "PtrListDouble.h"
#include "Pools.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "Rect.h"

// Unit 0x566000-0x567fe0 (split from unit_56061a.cpp; start: low objmap boundary): pools, ptr node pools.
class CPS2Keyboard;
extern CUntypedPool* gPools_c0189c[17]; // 0xc0189c: ptr nodes, double nodes, entry info, peds, vehicles,
                                           // buildings, objects, dummies, col models, tasks, events, point
                                           // routes, patrol routes, node routes, task allocators, ped
                                           // intelligence, ped attractors
static CUntypedPool* NewPool_566000(int n, int elemSize) {
    CUntypedPool* p = new CUntypedPool;
    if (!p)
        return 0;
    p->objects = new char[n * elemSize];
    p->flags = new unsigned char[n];
    p->ownsArrays = true;
    p->size = n;
    p->firstFree = -1;
    for (int i = 0; i < n; i++) {
        p->flags[i] |= 0x80;
        p->flags[i] &= 0x80;
    }
    return p;
}
// creates the entity / task / event pools
// 0x566000
void Func_566000() {
    static const int def[17][2] = {
        {70000, 8}, {3200, 12}, {500, 20}, {140, 0x7c4}, {110, 0xa18}, {13500, 0x38}, {350, 0x19c}, {2550, 0x38}, {10150, 0x30}, {500, 0x80}, {200, 0x44}, {64, 100}, {32, 0x1a4}, {64, 0x24}, {16, 0x20}, {140, 0x294}, {64, 0xc4}};
    for (int i = 0; i < 17; i++)
        gPools_c0189c[i] = NewPool_566000(def[i][0], def[i][1]);
}

// 0x566ef0
CUntypedPool* CUntypedPool::Func_566ef0(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x566f50
CUntypedPool* CUntypedPool::Func_566f50(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x566fb0
CUntypedPool* CUntypedPool::Func_566fb0(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567010
CUntypedPool* CUntypedPool::Func_567010(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567070
CUntypedPool* CUntypedPool::Func_567070(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5670d0
CUntypedPool* CUntypedPool::Func_5670d0(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567130
CUntypedPool* CUntypedPool::Func_567130(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567190
CUntypedPool* CUntypedPool::Func_567190(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5671f0
CUntypedPool* CUntypedPool::Func_5671f0(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567250
CUntypedPool* CUntypedPool::Func_567250(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5672b0
CUntypedPool* CUntypedPool::Func_5672b0(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567310
CUntypedPool* CUntypedPool::Func_567310(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567370
CUntypedPool* CUntypedPool::Func_567370(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5673d0
CUntypedPool* CUntypedPool::Func_5673d0(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567430
CUntypedPool* CUntypedPool::Func_567430(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567490
CUntypedPool* CUntypedPool::Func_567490(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5674f0
CUntypedPool* CUntypedPool::Func_5674f0(char a0) {
    if (size > 0) {
        if (ownsArrays) {
            operator delete[](objects);
            operator delete[](flags);
        }
        objects = 0;
        flags = 0;
        size = 0;
        firstFree = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// object pool at 0xc018b4 (0x19c-byte slots; +0x13c type byte, +0x14 pointer, +0x22 model index): gObjectPool (ObjectPool.h)

// 0x567550
// debug dump: prints every live object of type 5 that has a position, then "pools have been cleared"
void Func_567550() {
    ObjectPool<CCutsceneObject>* pool = gObjectPool;
    int i = pool->size;
    if (i != 0) {
        int off = i * 0x19c;
        do {
            i--;
            off -= 0x19c;
            if (!(((unsigned char*)((unsigned char*)pool->flags))[i] & 0x80)) {
                CCutsceneObject* obj = (CCutsceneObject*)((char*)pool->objects + off);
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
// Frees every pool in gPools_c0189c (the 17 CPoolRaw globals): the asm is unrolled, one block per global.
// Strings "Shutdown pool started/done" are the evidence for the name.
void ShutdownPools_567600() {
    printf("Shutdown pool started\n");
    for (int i = 0; i < 17; i++) {
        CUntypedPool* pool = gPools_c0189c[i];
        if (pool) {
            if (pool->size > 0) {
                if (pool->ownsArrays) {
                    delete[] (char*)((char*)pool->objects);
                    delete[] ((unsigned char*)pool->flags);
                }
                pool->objects = 0;
                pool->flags = 0;
                pool->size = 0;
                pool->firstFree = 0;
            }
            delete pool;
        }
    }
    printf("Shutdown pool done\n");
}

// 0x567bf0
bool CPS2Keyboard::Func_567bf0(int a0, int a1, int a2) { return false; }

// 0x567c00
bool CPS2Keyboard::Func_567c00(int a0, int a1, int a2) { return false; }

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

// pool New for 8-byte list nodes: the ObjectPool<CPtrNode>::New instance (gPools_c0189c[0] is this pool)
// 0x567d20 target: ?New@?$ObjectPool@VCPtrNode@@@@QAEPAVCPtrNode@@XZ
template CPtrNode* ObjectPool<CPtrNode>::New();

// pool New for 12-byte list nodes: the ObjectPool<CPtrNodeDouble>::New instance (gPools_c0189c[1])
// 0x567da0 target: ?New@?$ObjectPool@VCPtrNodeDouble@@@@QAEPAVCPtrNodeDouble@@XZ
template CPtrNodeDouble* ObjectPool<CPtrNodeDouble>::New();

// single-linked list node allocation (operator new in the original)
// 0x567e30
CPtrNode* PtrNodeSingleAlloc(size_t) { return ((ObjectPool<CPtrNode>*)gPools_c0189c[0])->New(); }

// single-linked list node free (operator delete in the original)
// 0x567e40
void PtrNodeSingleFree(CPtrNode* p) {
    CUntypedPool* pool = gPools_c0189c[0];
    int i = (int)((char*)p - (char*)((char*)pool->objects)) >> 3;
    ((unsigned char*)pool->flags)[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// double-linked list node allocation (operator new in the original)
// 0x567e70
CPtrNodeDouble* PtrNodeDoubleAlloc(size_t) { return ((ObjectPool<CPtrNodeDouble>*)gPools_c0189c[1])->New(); }

// double-linked list node free (operator delete in the original)
// 0x567e80
void PtrNodeDoubleFree(CPtrNodeDouble* p) {
    CUntypedPool* pool = gPools_c0189c[1];
    int i = (int)((char*)p - (char*)((char*)pool->objects)) / 12;
    ((unsigned char*)pool->flags)[i] |= 0x80;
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
        CUntypedPool* pool = gPools_c0189c[0];
        int i = (int)((char*)n - (char*)((char*)pool->objects)) >> 3;
        ((unsigned char*)pool->flags)[i] |= 0x80;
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
        CUntypedPool* pool = gPools_c0189c[1];
        int i = (int)(n - (CPtrNodeDouble*)((char*)pool->objects));
        ((unsigned char*)pool->flags)[i] |= 0x80;
        if (i < pool->firstFree)
            pool->firstFree = i;
        n = next;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_9400fc; // 0x9400fc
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
void CUntypedPool::Func_567d80(int param_2) {
    int iVar1 = (param_2 - (int)(intptr_t)objects) >> 3;
    flags[iVar1] = flags[iVar1] | 0x80;
    if (iVar1 < firstFree) {
        firstFree = iVar1;
    }
}

// the 12-byte pool's slot free (CUntypedPool, see PS2Keyboard.h)
// 0x567e00
void CUntypedPool::Func_567e00(int param_2) {
    int iVar1 = (param_2 - (int)(intptr_t)objects) / 0xc;
    flags[iVar1] = flags[iVar1] | 0x80;
    if (iVar1 < firstFree) {
        firstFree = iVar1;
    }
}

// Drafts for 0x567a60 / 0x567bc0 (names are placeholders; the owning class is unknown).
extern float g_c01900[7]; // 0xc01900
extern float g_c01954[7]; // 0xc01954
extern float g_c01970[7]; // 0xc01970
extern float g_c018e4[7]; // 0xc018e4
extern float g_c0198c[];  // 0xc0198c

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
