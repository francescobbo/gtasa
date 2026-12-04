#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x566000-0x567fe0 (split from unit_56061a.cpp; start: low objmap boundary): pools, ptr node pools.
class CUnk_56061a;
extern CPoolRaw_566000* gPools_c0189c[17]; // 0xc0189c: ptr nodes, double nodes, entry info, peds, vehicles,
                                           // buildings, objects, dummies, col models, tasks, events, point
                                           // routes, patrol routes, node routes, task allocators, ped
                                           // intelligence, ped attractors
static CPoolRaw_566000* NewPool_566000(int n, int elemSize) {
    CPoolRaw_566000* p = new CPoolRaw_566000;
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
class CUnk_566000_2 { // placeholder: class unknown (row 0x566000)
public:
    bool Func_567f90(CUnk_566000_2* p0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
};

class CUnk_566000_t442540 { // placeholder: layout of CUnk_440b90_3 (copy of 0x442540)
public:
    CUnk_566000_t442540* Func_566ef0(char a0);
    CUnk_566000_t442540* Func_566f50(char a0);
    CUnk_566000_t442540* Func_566fb0(char a0);
    CUnk_566000_t442540* Func_567010(char a0);
    CUnk_566000_t442540* Func_567070(char a0);
    CUnk_566000_t442540* Func_5670d0(char a0);
    CUnk_566000_t442540* Func_567130(char a0);
    CUnk_566000_t442540* Func_567190(char a0);
    CUnk_566000_t442540* Func_5671f0(char a0);
    CUnk_566000_t442540* Func_567250(char a0);
    CUnk_566000_t442540* Func_5672b0(char a0);
    CUnk_566000_t442540* Func_567310(char a0);
    CUnk_566000_t442540* Func_567370(char a0);
    CUnk_566000_t442540* Func_5673d0(char a0);
    CUnk_566000_t442540* Func_567430(char a0);
    CUnk_566000_t442540* Func_567490(char a0);
    CUnk_566000_t442540* Func_5674f0(char a0);
    int field_0;   // +0x0
    int field_4;   // +0x4
    int field_8;   // +0x8
    int field_c;   // +0xc
    char field_10; // +0x10
};

// creates the entity / task / event pools
// 0x566000
void Func_566000() {
    static const int def[17][2] = {
        {70000, 8}, {3200, 12}, {500, 20}, {140, 0x7c4}, {110, 0xa18}, {13500, 0x38}, {350, 0x19c}, {2550, 0x38}, {10150, 0x30}, {500, 0x80}, {200, 0x44}, {64, 100}, {32, 0x1a4}, {64, 0x24}, {16, 0x20}, {140, 0x294}, {64, 0xc4}};
    for (int i = 0; i < 17; i++)
        gPools_c0189c[i] = NewPool_566000(def[i][0], def[i][1]);
}

// 0x566ef0
CUnk_566000_t442540* CUnk_566000_t442540::Func_566ef0(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x566f50
CUnk_566000_t442540* CUnk_566000_t442540::Func_566f50(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x566fb0
CUnk_566000_t442540* CUnk_566000_t442540::Func_566fb0(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567010
CUnk_566000_t442540* CUnk_566000_t442540::Func_567010(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567070
CUnk_566000_t442540* CUnk_566000_t442540::Func_567070(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5670d0
CUnk_566000_t442540* CUnk_566000_t442540::Func_5670d0(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567130
CUnk_566000_t442540* CUnk_566000_t442540::Func_567130(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567190
CUnk_566000_t442540* CUnk_566000_t442540::Func_567190(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5671f0
CUnk_566000_t442540* CUnk_566000_t442540::Func_5671f0(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567250
CUnk_566000_t442540* CUnk_566000_t442540::Func_567250(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5672b0
CUnk_566000_t442540* CUnk_566000_t442540::Func_5672b0(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567310
CUnk_566000_t442540* CUnk_566000_t442540::Func_567310(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567370
CUnk_566000_t442540* CUnk_566000_t442540::Func_567370(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5673d0
CUnk_566000_t442540* CUnk_566000_t442540::Func_5673d0(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567430
CUnk_566000_t442540* CUnk_566000_t442540::Func_567430(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x567490
CUnk_566000_t442540* CUnk_566000_t442540::Func_567490(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// 0x5674f0
CUnk_566000_t442540* CUnk_566000_t442540::Func_5674f0(char a0) {
    if (field_8 > 0) {
        if (field_10) {
            operator delete[]((void*)field_0);
            operator delete[]((void*)field_4);
        }
        field_0 = 0;
        field_4 = 0;
        field_8 = 0;
        field_c = 0;
    }
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// object pool at 0xc018b4 (0x19c-byte slots; +0x13c type byte, +0x14 pointer, +0x22 model index)
extern CPoolRaw_566000* gObjectPool_566000; // 0xc018b4

// 0x567550
// debug dump: prints every live object of type 5 that has a position, then "pools have been cleared"
void Func_567550() {
    CPoolRaw_566000* pool = gObjectPool_566000;
    int i = pool->size;
    if (i != 0) {
        int off = i * 0x19c;
        do {
            i--;
            off -= 0x19c;
            if (!(((unsigned char*)pool->flags)[i] & 0x80)) {
                char* obj = (char*)pool->objects + off;
                if (obj != 0 && obj[0x13c] == 5) {
                    int base = *(int*)(obj + 0x14);
                    if (base == 0) {
                        printf("Offending object: MI:%d Coors:%f %f %f\n", (int)*(short*)(obj + 0x22),
                               (double)*(float*)(obj + 4), (double)*(float*)(obj + 8), (double)*(float*)(obj + 12));
                    } else {
                        printf("Offending object: MI:%d Coors:%f %f %f\n", (int)*(short*)(obj + 0x22),
                               (double)*(float*)(base + 0x30), (double)*(float*)(base + 0x34), (double)*(float*)(base + 0x38));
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
        CPoolRaw_566000* pool = gPools_c0189c[i];
        if (pool) {
            if (pool->size > 0) {
                if (pool->ownsArrays) {
                    delete[] (char*)pool->objects;
                    delete[] pool->flags;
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
bool CUnk_56061a::Func_567bf0(int a0, int a1, int a2) { return false; }

// 0x567c00
bool CUnk_56061a::Func_567c00(int a0, int a1, int a2) { return false; }

struct CPtrNode_567 {
    void* item;
    CPtrNode_567* next;
};
struct CPtrList_567 {
    bool IsMember(void* item); // 0x567cb0
    void Flush();              // 0x567ec0
    CPtrNode_567* head;
};
// 0x567cb0
bool CPtrList_567::IsMember(void* item) {
    for (CPtrNode_567* n = head; n; n = n->next)
        if (item == n->item)
            return true;
    return false;
}

// 0x567ce0
unsigned char CUnk_56061a_4::Func_567ce0(int a0) { return field_4[a0] & 127; }

// 0x567d00
unsigned char CUnk_56061a_4::Func_567d00(int a0) { return field_4[a0] & 127; }

struct CPtrNodePool_567 {
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CPtrNodePool_567* gPtrNodeSinglePool_c0189c; // 0xc0189c
// pool New for 8-byte list nodes (see include/Pool.h)
// 0x567d20
void* CPtrNodePool_567::New() {
    struct Slot {
        char data[8];
    };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return objects + firstFree * 8;
}

struct CPtrNodeDoublePool_567 {
    void* New();
    char* objects;
    unsigned char* flags;
    int size;
    int firstFree;
};
extern CPtrNodeDoublePool_567* gPtrNodeDoublePool_c018a0; // 0xc018a0
// pool New for 12-byte list nodes (see include/Pool.h)
// 0x567da0
void* CPtrNodeDoublePool_567::New() {
    struct Slot {
        char data[12];
    };
    ObjectPool<Slot>* pool = reinterpret_cast<ObjectPool<Slot>*>(this);
    bool wrapped = false;
    do {
        if (++firstFree == size) {
            firstFree = 0;
            if (wrapped)
                return 0;
            wrapped = true;
        }
    } while (!PoolIsFree(pool, firstFree));
    PoolSetFree(pool, firstFree, false);
    PoolSetId(pool, firstFree, PoolGetId(pool, firstFree) + 1);
    return objects + firstFree * 12;
}

// single-linked list node allocation (operator new in the original)
// 0x567e30
void* PtrNodeSingleAlloc(size_t) { return gPtrNodeSinglePool_c0189c->New(); }

// single-linked list node free (operator delete in the original)
// 0x567e40
void PtrNodeSingleFree(void* p) {
    CPtrNodePool_567* pool = gPtrNodeSinglePool_c0189c;
    int i = (int)((char*)p - pool->objects) >> 3;
    pool->flags[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// double-linked list node allocation (operator new in the original)
// 0x567e70
void* PtrNodeDoubleAlloc(size_t) { return gPtrNodeDoublePool_c018a0->New(); }

// double-linked list node free (operator delete in the original)
// 0x567e80
void PtrNodeDoubleFree(void* p) {
    CPtrNodeDoublePool_567* pool = gPtrNodeDoublePool_c018a0;
    int i = (int)((char*)p - pool->objects) / 12;
    pool->flags[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// unlinks and frees every node
// 0x567ec0
void CPtrList_567::Flush() {
    for (CPtrNode_567* n = head; n;) {
        CPtrNode_567* next = n->next;
        if (head == n)
            head = next;
        else
            for (CPtrNode_567* p = head; p; p = p->next)
                if (p->next == n) {
                    p->next = next;
                    break;
                }
        CPtrNodePool_567* pool = gPtrNodeSinglePool_c0189c;
        int i = (int)((char*)n - pool->objects) >> 3;
        pool->flags[i] |= 0x80;
        if (i < pool->firstFree)
            pool->firstFree = i;
        n = next;
    }
}

struct CPtrNodeDouble_567 {
    void* item;
    CPtrNodeDouble_567* next;
    CPtrNodeDouble_567* prev;
};
struct CPtrListDouble_567 {
    void Flush(); // 0x567f20
    CPtrNodeDouble_567* head;
};
// unlinks every node and returns it to the double-node pool
// 0x567f20
void CPtrListDouble_567::Flush() {
    CPtrNodeDouble_567* n = head;
    while (n) {
        CPtrNodeDouble_567* next = n->next;
        if (head == n)
            head = next;
        if (n->prev)
            n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
        CPoolRaw_566000* pool = gPools_c0189c[1];
        int i = (int)(n - (CPtrNodeDouble_567*)pool->objects);
        pool->flags[i] |= 0x80;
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
bool CUnk_566000_2::Func_567f90(CUnk_566000_2* p0) {
    if (!(field_0 > p0->field_8) && !(field_8 < p0->field_0) && !(field_c > p0->field_4) && !(field_4 < p0->field_c)) {
        return true;
    }
    return false;
}

// 0x89acc0 target: ??__Eg_c018e0@@YAXXZ
float g_c018e0 = g_9400fc * 10.0; // 0xc018e0

// Field offsets follow the original object layout.
class CBulkView_566000 {
public:
    void Func_567d80(int param_2);
    void Func_567e00(int param_2);
    void Func_567c30(int* param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4];
    int field_4; // +0x4
};

// 0x567c30
void CBulkView_566000::Func_567c30(int* param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;

    iVar2 = *param_2;
    if (iVar2 == param_1) {
        *param_2 = this->field_4;
        return;
    }
    if (iVar2 != 0) {
        while (iVar1 = *(int*)(iVar2 + 4), iVar1 != param_1) {
            iVar2 = iVar1;
            if (iVar1 == 0) {
                return;
            }
        }
        *(unsigned int*)(iVar2 + 4) = (*(unsigned int*)&this->field_4);
    }
    return;
}

// 0x567d80
void CBulkView_566000::Func_567d80(int param_2) {
    int* param_1 = (int*)this;
    int iVar1;

    iVar1 = param_2 - *param_1 >> 3;
    *(unsigned char*)(param_1[1] + iVar1) = *(unsigned char*)(param_1[1] + iVar1) | 0x80;
    if (iVar1 < param_1[3]) {
        param_1[3] = iVar1;
    }
    return;
}

// 0x567e00
void CBulkView_566000::Func_567e00(int param_2) {
    int* param_1 = (int*)this;
    int iVar1;

    iVar1 = (param_2 - *param_1) / 0xc;
    *(unsigned char*)(param_1[1] + iVar1) = *(unsigned char*)(param_1[1] + iVar1) | 0x80;
    if (iVar1 < param_1[3]) {
        param_1[3] = iVar1;
    }
    return;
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
