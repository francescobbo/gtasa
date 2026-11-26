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

// Unit 0x567fe0-0x568ca0 (split from unit_56061a.cpp; start: medium objmap boundary): quad tree.
class CUnk_56061a;

// quad tree node: rect (left, bottom?, right, top as used below) +0, item list +0x10, children +0x14,
// level +0x24 (0: leaf)
struct CQuadTreeSearch_568 {
    float r[4];
    void** items;                  // list nodes {item, next}
    CQuadTreeSearch_568* child[4];
    int level;
    int FindSector(float* pos);
    void ForAllMatching(float* pos, void (*cb)(float*, void*));
};
class CUnk_567fe0_2 { // placeholder: class unknown (row 0x567fe0)
public:
    bool Func_568a40(float a0, float a1);
    bool Func_568b40(float a0, float a1, float a2);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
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
    CQuadTreePool_5686f0(int n, const char* name); // 0x5686f0: 0x28-byte quad tree nodes
    void* New();
};
// Quad tree node (0x28): bounds, four lists of entries (+0x10), children (+0x14..+0x20), depth +0x24.
struct CPtrNode_568;
typedef CPtrNode_568 CPtrNode_568_fwd;
struct CQuadTreeNode_568 {
    CQuadTreeNode_568(const CRect& r, int depth); // 0x568320
    static void* operator new(size_t size);
    bool InSector(const CRect& r, int sector);
    void AddItem(void* item, const CRect& r);
    void GetAllMatching(const CRect& r, CPtrNode_568_fwd** out);  // 0x5683c0
    void GetAllMatchingPos(float* pos, CPtrNode_568_fwd** out);   // 0x568440
    void DeleteItem(void* item);                                  // 0x568630
    CRect rect;
    void* items;
    void* children[4];
    int   depth;
};

struct CPtrNode_568 { void* item; CPtrNode_568* next; };
void* PtrNodeSingleAlloc_567e30(size_t); // 0x567e30
// sector rect: 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right
static void SectorRect_568(CRect& q, int sector) {
    switch (sector) {
    case 0: q.right = (q.left + q.right) * 0.5f; q.top = (q.top + q.bottom) * 0.5f; break;
    case 1: q.left = (q.left + q.right) * 0.5f; q.top = (q.top + q.bottom) * 0.5f; break;
    case 2: q.right = (q.left + q.right) * 0.5f; q.bottom = (q.top + q.bottom) * 0.5f; break;
    case 3: q.left = (q.left + q.right) * 0.5f; q.bottom = (q.top + q.bottom) * 0.5f; break;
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
        CPtrNode_568* n = (CPtrNode_568*)PtrNodeSingleAlloc_567e30(8);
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
            CPtrNode_568* n = (CPtrNode_568*)PtrNodeSingleAlloc_567e30(8);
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

struct CPtrList_568 { void DeleteItem(void* item); }; // 0x542f00
// removes item from this node's list (first hit) and from every child
// 0x568630
void CQuadTreeNode_568::DeleteItem(void* item) {
    for (CPtrNode_568* l = (CPtrNode_568*)items; l; l = l->next)
        if (l->item == item) {
            ((CPtrList_568*)&items)->DeleteItem(item);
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

extern CQuadTreePool_5686f0* gQuadTreePool_c019b0; // 0xc019b0
// pool New (see include/Pool.h)
// 0x568750
void* CQuadTreePool_5686f0::New() {
    struct Slot { char data[0x28]; };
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
    if (!gQuadTreePool_c019b0)
        gQuadTreePool_c019b0 = new CQuadTreePool_5686f0(400, "QuadTreeNodes");
}

// 0x568860 target: ??2CQuadTreeNode_568@@SAPAXI@Z
void* CQuadTreeNode_568::operator new(size_t) { return gQuadTreePool_c019b0->New(); }

// leaves keep the items; inner nodes pass them to every child sector the rect touches
// 0x5688b0
void CQuadTreeNode_568::AddItem(void* item, const CRect& r) {
    if (depth == 0) {
        CPtrNode_568* n = (CPtrNode_568*)PtrNodeSingleAlloc_567e30(8);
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
CUnk_56061a_2* CUnk_56061a_2::Func_568a90(float a0, float a1, float a2, float a3) { field_0 = a0; field_4 = a1; field_8 = a2; field_c = a3; return this; }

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
