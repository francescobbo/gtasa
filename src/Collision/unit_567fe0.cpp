#include "Vector.h"
#include "PtrList.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x567fe0-0x568ca0 (split from unit_56061a.cpp; start: medium objmap boundary): quad tree.
class CUnk_56061a;

// quad tree node: rect (left, bottom?, right, top as used below) +0, item list +0x10, children +0x14,
// level +0x24 (0: leaf)
struct CQuadTreeSearch_568 {
    float r[4];
    void** items; // list nodes {item, next}
    CQuadTreeSearch_568* child[4];
    int level;
    __declspec(noinline) int FindSector(float* pos);
    void ForAllMatching(float* pos, void (*cb)(float*, void*));
    void Func_5684b0(float* pos, void (*cb)(float*, void*)); // 0x5684b0 (recursive, own items + children overlapping pos)
};
class CUnk_567fe0_2 { // placeholder: class unknown (row 0x567fe0)
public:
    bool Func_568a40(float a0, float a1);
    bool Func_568b40(float a0, float a1, float a2);
    float* Func_568be0(float* out);
    float field_0;  // +0x0
    float field_4;  // +0x4
    float field_8;  // +0x8
    float field_c;  // +0xc
    float field_10; // +0x10
    float field_14; // +0x14
};

// child index containing pos, or -1 in a leaf
// 0x568100
int CQuadTreeSearch_568::FindSector(float* pos) {
    if (level == 0)
        return -1;
    float midY = (float)((r[3] + r[1]) * 0.5);
    if (pos[0] < (float)((r[2] + r[0]) * 0.5))
        return midY <= pos[1] ? 0 : 2;
    return pos[1] < midY ? 3 : 1;
}

// 0x568290
bool CUnk_56061a::Func_568290(int a0) { return field_4[a0].free; }

// 0x5682b0
unsigned char CUnk_56061a_4::Func_5682b0(int a0) { return field_4[a0] & 127; }

// 0x5682d0
void CUnk_56061a_4::Func_5682d0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x568300
void CUnk_56061a::Func_568300(int a0, char a1) { field_4[a0].id = a1; }

// 0x568320
CUnk_56061a_3* CUnk_56061a_3::Func_568320(CUnk_56061a_3* p0, int a1) {
    field_0 = p0->field_0;
    field_4 = p0->field_4;
    field_8 = p0->field_8;
    field_c = p0->field_c;
    field_10 = 0;
    field_24 = a1;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    return this;
}

struct CQuadTreePool_5686f0 : CPoolRaw_566000 {
    __declspec(noinline) CQuadTreePool_5686f0(int n, const char* name); // 0x5686f0: 0x28-byte quad tree nodes
    void* New();
};
// Quad tree node (0x28): bounds, four lists of entries (+0x10), children (+0x14..+0x20), depth +0x24.
struct CPtrNode_568;
typedef CPtrNode_568 CPtrNode_568_fwd;
struct CQuadTreeNode_568 {
    CQuadTreeNode_568(const CRect& r, int depth); // 0x568320
    static void* operator new(size_t size);
    static void operator delete(void* p);
    __declspec(noinline) bool InSector(const CRect& r, int sector);
    void AddItem(void* item, const CRect& r);
    void GetAllMatching(const CRect& r, CPtrNode_568_fwd** out); // 0x5683c0
    void GetAllMatchingPos(float* pos, CPtrNode_568_fwd** out);  // 0x568440
    void DeleteItem(void* item);                                 // 0x568630
    CRect rect;
    void* items;
    void* children[4];
    int depth;
};

struct CPtrNode_568 {
    void* item;
    CPtrNode_568* next;
};
void* PtrNodeSingleAlloc(size_t); // 0x567e30
// sector rect: 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right
static void SectorRect_568(CRect& q, int sector) {
    switch (sector) {
        case 0:
            q.right = (q.left + q.right) * 0.5f;
            q.top = (q.top + q.bottom) * 0.5f;
            break;
        case 1:
            q.left = (q.left + q.right) * 0.5f;
            q.top = (q.top + q.bottom) * 0.5f;
            break;
        case 2:
            q.right = (q.left + q.right) * 0.5f;
            q.bottom = (q.top + q.bottom) * 0.5f;
            break;
        case 3:
            q.left = (q.left + q.right) * 0.5f;
            q.bottom = (q.top + q.bottom) * 0.5f;
            break;
    }
}
// (leaves have no sectors)
// 0x568180
bool CQuadTreeNode_568::InSector(const CRect& r, int sector) {
    CRect q = rect;
    if (depth == 0)
        return false;
    SectorRect_568(q, sector);
    return r.right >= q.left && r.left <= q.right && r.bottom >= q.top && r.top <= q.bottom;
}

// every item of the nodes whose sectors overlap r, pushed onto *out
// 0x5683c0
void CQuadTreeNode_568::GetAllMatching(const CRect& r, CPtrNode_568** out) {
    for (CPtrNode_568* l = (CPtrNode_568*)items; l; l = l->next) {
        void* item = l->item;
        CPtrNode_568* n = (CPtrNode_568*)PtrNodeSingleAlloc(8);
        if (n)
            n->item = item;
        else
            n = 0;
        n->next = *out;
        *out = n;
    }
    for (int i = 0; i < 4; i++)
        if (children[i] && InSector(r, i))
            ((CQuadTreeNode_568*)children[i])->GetAllMatching(r, out);
}

// every item down the path of nodes containing pos, pushed onto *out
// 0x568440
void CQuadTreeNode_568::GetAllMatchingPos(float* pos, CPtrNode_568** out) {
    CQuadTreeNode_568* q = this;
    int s;
    do {
        for (CPtrNode_568* l = (CPtrNode_568*)q->items; l; l = l->next) {
            void* item = l->item;
            CPtrNode_568* n = (CPtrNode_568*)PtrNodeSingleAlloc(8);
            if (n)
                n->item = item;
            else
                n = 0;
            n->next = *out;
            *out = n;
        }
        s = ((CQuadTreeSearch_568*)q)->FindSector(pos);
    } while (s != -1 && (q = (CQuadTreeNode_568*)q->children[s]) != 0);
}

// 0x5684b0
void CQuadTreeSearch_568::Func_5684b0(float* pos, void (*cb)(float*, void*)) {
    for (void** l = items; l; l = (void**)l[1])
        cb(pos, l[0]);
    for (int i = 0; i < 4; i++) {
        CQuadTreeSearch_568* ch = child[i];
        if (!ch || level == 0)
            continue;
        // a, b, c, d = r[0..3] halved towards child i (quadrant-specific)
        float a = r[0], b = r[1], c = r[2], d = r[3];
        switch (i) {
            case 0:
                c = (a + c) * 0.5;
                d = (d + b) * 0.5;
                break;
            case 1:
                a = (a + c) * 0.5;
                d = (d + b) * 0.5;
                break;
            case 2:
                c = (a + c) * 0.5;
                b = (d + b) * 0.5;
                break;
            case 3:
                a = (a + c) * 0.5;
                b = (d + b) * 0.5;
                break;
        }
        if (pos[2] >= a && c >= pos[0] && pos[1] >= d && b >= pos[3])
            ch->Func_5684b0(pos, cb);
    }
}

// the callback for every item down the path of nodes containing pos
// 0x5685e0
void CQuadTreeSearch_568::ForAllMatching(float* pos, void (*cb)(float*, void*)) {
    CQuadTreeSearch_568* n = this;
    int s;
    do {
        for (void** l = n->items; l; l = (void**)l[1])
            cb(pos, l[0]);
        s = n->FindSector(pos);
    } while (s != -1 && (n = n->child[s]) != 0);
}

// removes item from this node's list (first hit) and from every child
// 0x568630
void CQuadTreeNode_568::DeleteItem(void* item) {
    for (CPtrNode_568* l = (CPtrNode_568*)items; l; l = l->next)
        if (l->item == item) {
            ((CPtrList*)&items)->DeleteItem(item);
            break;
        }
    for (int i = 0; i < 4; i++)
        if (children[i])
            ((CQuadTreeNode_568*)children[i])->DeleteItem(item);
}

// 0x5686f0
CQuadTreePool_5686f0::CQuadTreePool_5686f0(int n, const char*) {
    objects = operator new(n * 0x28);
    flags = (unsigned char*)operator new(n);
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i] |= 0x80;
        flags[i] &= 0x80;
    }
}

extern CQuadTreePool_5686f0* gQuadTreePool; // 0xc019b0
// pool New (see include/Pool.h)
// 0x568750
void* CQuadTreePool_5686f0::New() {
    struct Slot {
        char data[0x28];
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
    return (char*)objects + firstFree * 0x28;
}

// 0x5687e0
void Func_5687e0() {
    if (!gQuadTreePool)
        gQuadTreePool = new CQuadTreePool_5686f0(400, "QuadTreeNodes");
}

// 0x568860 target: ??2CQuadTreeNode_568@@SAPAXI@Z
void* CQuadTreeNode_568::operator new(size_t) { return gQuadTreePool->New(); }

// frees the slot: flag bit 7 set, firstFree moves back if this slot is earlier
// 0x568870 target: ??3CQuadTreeNode_568@@SAXPAX@Z
void CQuadTreeNode_568::operator delete(void* p) {
    CQuadTreePool_5686f0* pool = gQuadTreePool;
    int i = ((char*)p - (char*)pool->objects) / 0x28;
    pool->flags[i] |= 0x80;
    if (i < pool->firstFree)
        pool->firstFree = i;
}

// leaves keep the items; inner nodes pass them to every child sector the rect touches
// 0x5688b0
void CQuadTreeNode_568::AddItem(void* item, const CRect& r) {
    if (depth == 0) {
        CPtrNode_568* n = (CPtrNode_568*)PtrNodeSingleAlloc(8);
        if (n)
            n->item = item;
        n->next = (CPtrNode_568*)items;
        items = n;
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (!InSector(r, i))
            continue;
        if (!children[i]) {
            CRect q = rect;
            SectorRect_568(q, i);
            CQuadTreeNode_568* c = (CQuadTreeNode_568*)operator new(0x28);
            if (c) {
                int d = depth;
                c->rect = q;
                c->items = 0;
                c->depth = d - 1;
                c->children[0] = c->children[1] = c->children[2] = c->children[3] = 0;
            }
            children[i] = c;
        }
        ((CQuadTreeNode_568*)children[i])->AddItem(item, r);
    }
}

// random point inside the rect: x in [x0, x0+|x1-x0|), y in [y0, y0+|y1-y0|), via rand() % int size
int Func_853e0c(); // 0x853e0c (rand)
struct CRandRect_568ab0 {
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    float* Func_568ab0(float* out);
};
// 0x568ab0
float* CRandRect_568ab0::Func_568ab0(float* out) {
    float fw = field_8 - field_0;
    if (!(0 < fw))
        fw = -fw;
    int w = (int)fw;
    out[0] = (float)(Func_853e0c() % w) + field_0;
    float fh = field_c - field_4;
    if (!(0 < fh))
        fh = -fh;
    int h = (int)fh;
    out[1] = (float)(Func_853e0c() % h) + field_4;
    return out;
}

// 0x568a40
bool CUnk_567fe0_2::Func_568a40(float a0, float a1) {
    if (a0 > field_0) {
        if (a0 < field_8) {
            if (a1 > field_4) {
                if (a1 < field_c) {
                    return true;
                }
                return false;
            }
        }
        return false;
    }
    return false;
}

// 0x568a90
CUnk_56061a_2* CUnk_56061a_2::Func_568a90(float a0, float a1, float a2, float a3) {
    field_0 = a0;
    field_4 = a1;
    field_8 = a2;
    field_c = a3;
    return this;
}

// 0x568b40
bool CUnk_567fe0_2::Func_568b40(float a0, float a1, float a2) {
    if (a0 > field_0) {
        if (a0 < field_c) {
            if (a1 > field_4) {
                if (a1 < field_10) {
                    if (a2 > field_8) {
                        if (a2 < field_14) {
                            return true;
                        }
                        return false;
                    }
                }
                return false;
            }
        }
        return false;
    }
    return false;
}

// 0x568be0
float* CUnk_567fe0_2::Func_568be0(float* out) {
    int ix = (int)(field_c - field_0 < 0 ? field_0 - field_c : field_c - field_0);
    int iy = (int)(field_10 - field_4 < 0 ? field_4 - field_10 : field_10 - field_4);
    double fz = field_14 - field_8;
    int iz = (int)(fz < 0 ? -fz : fz);
    out[0] = (float)(Func_853e0c() % ix) + field_0;
    out[1] = (float)(Func_853e0c() % iy) + field_4;
    out[2] = (float)(Func_853e0c() % iz) + field_8;
    return out;
}

extern double gDraft_8a1dd0; // 0x8a1dd0

// Field offsets follow the original object layout.
class CBulkView_567fe0 {
public:
    void Func_5687b0(int param_2);
    void Func_568bb0(unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
    unsigned int Func_568060(float* param_2);
};

// 0x568060
unsigned int CBulkView_567fe0::Func_568060(float* param_2) {
    float* param_1 = (float*)this;
    float fVar1;
    float fVar2;
    bool bVar3;

    fVar1 = (param_1[2] + *param_1) * (float)0.5;
    fVar2 = (param_1[3] + param_1[1]) * (float)0.5;
    if (param_1[9] != 0.0) {
        if (fVar2 <= param_2[1]) {
            if (param_2[3] <= fVar2) {
                return 0xffffffff;
            }
            bVar3 = true;
        } else {
            bVar3 = false;
        }
        if (param_2[2] < fVar1) {
            return bVar3 - 1 & 2;
        }
        if (fVar1 < *param_2) {
            return (unsigned int)!bVar3 * 2 + 1;
        }
    }
    return 0xffffffff;
}

// 0x5687b0
void CBulkView_567fe0::Func_5687b0(int param_2) {
    int* param_1 = (int*)this;
    int iVar1;

    iVar1 = (param_2 - *param_1) / 0x28;
    *(unsigned char*)(param_1[1] + iVar1) = *(unsigned char*)(param_1[1] + iVar1) | 0x80;
    if (iVar1 < param_1[3]) {
        param_1[3] = iVar1;
    }
    return;
}

// 0x568bb0
void CBulkView_567fe0::Func_568bb0(unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7) {
    unsigned int* param_1 = (unsigned int*)this;
    *param_1 = param_2;
    param_1[1] = param_3;
    param_1[3] = param_5;
    param_1[2] = param_4;
    param_1[4] = param_6;
    param_1[5] = param_7;
    return;
}

class CTypedBulkCall_542f00 {
public:
    void Call(int); // 0x542f00
};
class CTypedBulkCall_568680 {
public:
    void Call(int, unsigned int); // 0x568680
};

// Field offsets follow the original object layout.

class CEhBulkCall_567ec0 {
public:
    void Call(); // 0x567ec0
};
class CEhBulkCall_567fe0 {
public:
    void Call(); // 0x567fe0
};
class CEhBulkCall_5687b0 {
public:
    void Call(int); // 0x5687b0
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern unsigned int gEhDraft_c019b0; // 0xc019b0

// Field offsets follow the original object layout.
class CEhBulkView_567fe0 {
public:
    void Func_567fe0();
};

// 0x567fe0
void CEhBulkView_567fe0::Func_567fe0() {
    int param_1 = (intptr_t)this;
    try {
        int iVar1;
        int iVar2;
        int* piVar3;

        piVar3 = (int*)(param_1 + 0x14);
        iVar2 = 4;
        do {
            iVar1 = *piVar3;
            if (iVar1 != 0) {
                ((CEhBulkCall_567fe0*)(iVar1))->Call();
                ((CEhBulkCall_5687b0*)(gEhDraft_c019b0))->Call((int)(iVar1));
            }
            piVar3 = piVar3 + 1;
            iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
        ((CEhBulkCall_567ec0*)((int*)(param_1 + 0x10)))->Call();
        return;
    } catch (...) {
        gta_missing_at(0x8898db, "unwritten exception cleanup for 0x567fe0");
    }
}

class CNextBulkCall_542f00 {
public:
    void Call(void*); // 0x542f00
};
class CNextBulkCall_568180 {
public:
    bool Call(float*, int); // 0x568180
};
class CNextBulkCall_568680 {
public:
    void Call(int, unsigned int); // 0x568680
};

// Field offsets follow the original object layout.
class CNextBulkView_567fe0 {
public:
    void Func_568680(int param_2, unsigned int param_3);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x10];
    int* field_10; // +0x10
};

// 0x568680
void CNextBulkView_567fe0::Func_568680(int param_2, unsigned int param_3) {
    int param_1 = (intptr_t)this;
    bool bVar1;
    int* piVar2;
    int iVar3;

    piVar2 = this->field_10;
    if (piVar2 == (int*)0x0) {
    LAB_005686b5:
        iVar3 = 0;
        piVar2 = (int*)(param_1 + 0x14);
    } else {
        do {
            if (*piVar2 == param_2) {
                ((CNextBulkCall_542f00*)((void*)(param_1 + 0x10)))->Call((void*)((void*)param_2));
                goto LAB_005686b5;
            }
            piVar2 = (int*)piVar2[1];
        } while (piVar2 != (int*)0x0);
        iVar3 = 0;
        piVar2 = (int*)(param_1 + 0x14);
    }
    do {
        bVar1 = ((CNextBulkCall_568180*)((void*)param_1))->Call((float*)((void*)param_3), (int)(iVar3));
        if (bVar1) {
            ((CNextBulkCall_568680*)(*piVar2))->Call((int)(param_2), (unsigned int)(param_3));
        }
        iVar3 = iVar3 + 1;
        piVar2 = piVar2 + 1;
    } while (iVar3 < 4);
    return;
}

class CBranchBulkCall_568360 {
public:
    void Call(unsigned int*); // 0x568360
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

// Field offsets follow the original object layout.
class CBranchBulkView_567fe0 {
public:
    void Func_568360(unsigned int* param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x10];
    unsigned int* field_10; // +0x10
};

// 0x568360
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_567fe0::Func_568360(unsigned int* param_2) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;
    unsigned int uVar2;
    unsigned int* puVar3;
    int* piVar4;
    int iVar5;

    for (puVar1 = this->field_10; puVar1 != (unsigned int*)0x0;
         puVar1 = (unsigned int*)puVar1[1]) {
        uVar2 = *puVar1;
        puVar3 = (unsigned int*)(gta_missing_at(0x568378, "unwritten call in bulk reconstruction"), (unsigned int*)0);
        if (puVar3 == (unsigned int*)0x0) {
            puVar3 = (unsigned int*)0x0;
        } else {
            *puVar3 = uVar2;
        }
        puVar3[1] = *param_2;
        *param_2 = (uintptr_t)puVar3;
    }
    piVar4 = (int*)(param_1 + 0x14);
    iVar5 = 4;
    do {
        if (*piVar4 != 0) {
            ((CBranchBulkCall_568360*)(*piVar4))->Call((unsigned int*)(param_2));
        }
        piVar4 = piVar4 + 1;
        iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
    return;
}
