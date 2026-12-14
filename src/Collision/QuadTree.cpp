// Boundary: proven by the class: CQuadTreeNode and CQuadTreePool functions and their ObjectPool instances (0x567fe0-0x5688b0)
#include "Vector.h"
#include "RdataConsts.h"
#include "PtrList.h"
#include "QuadTreeNode.h"
#include "QuadTreePool.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "Rect.h"
#include "Box.h"
#include "ControllerCameraDrafts.h"
CQuadTreePool* gQuadTreePool; // 0xc019b0

// Keep the recursive destructor and pool Delete (0x5687b0) as separate calls.
// MSVC otherwise emits the scalar deleting destructor or inlines the slot update.
#pragma inline_depth(1)
static inline void DeleteChild(CQuadTreeNode* child) {
    child->CQuadTreeNode::~CQuadTreeNode();
    gQuadTreePool->Delete(child);
}

// 0x567fe0
CQuadTreeNode::~CQuadTreeNode() {
    for (int i = 0; i < 4; i++) {
        CQuadTreeNode* child = children[i];
        if (child)
            DeleteChild(child);
    }
} // items: the CPtrList destructor flushes the list
#pragma inline_depth()

// child index containing pos, or -1 in a leaf

// 0x568100
int CQuadTreeNode::FindSector(float* pos) {
    float centreX = (float)((rect.right + rect.left) * 0.5);
    float centreY = (float)((rect.top + rect.bottom) * 0.5);
    bool bTop;
    int child = -1;
    if (depth == 0)
        return child;
    if (pos[1] < centreY)
        bTop = false;
    else
        bTop = true;
    if (pos[0] < centreX)
        return bTop ? 0 : 2;
    else
        return bTop ? 1 : 3;
}

// the quad tree node pool (400 nodes, gQuadTreePool 0xc019b0); its flag accessors, as in the other pools
// 0x568290 target: ?IsFreeAt@?$ObjectPool@VCQuadTreeNode@@@@QAE_NH@Z
template bool ObjectPool<CQuadTreeNode>::IsFreeAt(int i);

// 0x5682b0 target: ?GetId@?$ObjectPool@VCQuadTreeNode@@@@QAEHH@Z
template int ObjectPool<CQuadTreeNode>::GetId(int i);

// 0x5682d0 target: ?SetFreeAt@?$ObjectPool@VCQuadTreeNode@@@@QAEXH_N@Z
template void ObjectPool<CQuadTreeNode>::SetFreeAt(int i, bool v);

// 0x568300 target: ?SetIdAt@?$ObjectPool@VCQuadTreeNode@@@@QAEXHE@Z
template void ObjectPool<CQuadTreeNode>::SetIdAt(int i, unsigned char id);

// 0x568320
CQuadTreeNode::CQuadTreeNode(const CRect& r, int d) : rect(r) { // items: the CPtrList constructor
    depth = d;
    children[0] = 0;
    children[1] = 0;
    children[2] = 0;
    children[3] = 0;
}

CPtrNode* PtrNodeSingleAlloc(size_t); // 0x567e30
// sector rect: 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right
__forceinline static void SectorRect_568(CRect& q, int sector) {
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
bool CQuadTreeNode::InSector(const CRect& r, int sector) {
    CRect q = rect;
    if (depth == 0)
        return false;
    SectorRect_568(q, sector);
    return r.right >= q.left && r.left <= q.right && r.bottom >= q.top && r.top <= q.bottom;
}

// every item of the nodes whose sectors overlap r, pushed onto *out
// 0x5683c0
void CQuadTreeNode::GetAllMatching(const CRect& r, CPtrList* out) {
    for (CPtrNode* l = items.head; l; l = l->next) {
        void* item = l->item;
        CPtrNode* n = PtrNodeSingleAlloc(8);
        if (n)
            n->item = item;
        else
            n = 0;
        n->next = out->head;
        out->head = n;
    }
    for (int i = 0; i < 4; i++)
        if (children[i] && InSector(r, i))
            children[i]->GetAllMatching(r, out);
}

// every item down the path of nodes containing pos, pushed onto *out
// 0x568440
void CQuadTreeNode::GetAllMatchingPos(float* pos, CPtrList* out) {
    for (CPtrNode* l = items.head; l; l = l->next) {
        void* item = l->item;
        CPtrNode* n = PtrNodeSingleAlloc(8);
        if (n)
            n->item = item;
        else
            n = 0;
        n->next = out->head;
        out->head = n;
    }
    int s = FindSector(pos);
    if (s != -1 && children[s])
        children[s]->GetAllMatchingPos(pos, out);
}

// 0x5684b0
void CQuadTreeNode::Func_5684b0(float* pos, void (*cb)(float*, void*)) {
    for (CPtrNode* l = items.head; l; l = l->next)
        cb(pos, l->item);
    for (int i = 0; i < 4; i++) {
        CQuadTreeNode* ch = children[i];
        if (!ch)
            continue;
        CRect q = rect;
        if (depth == 0)
            continue;
        // q is the child sector's half of rect. Preserve the retail x87 operand order.
        switch (i) {
            case 0:
                q.right = (q.right + q.left) * 0.5;
                q.top = (q.bottom + q.top) * 0.5;
                break;
            case 1:
                q.left = (q.right + q.left) * 0.5;
                q.top = (q.bottom + q.top) * 0.5;
                break;
            case 2:
                q.right = (q.right + q.left) * 0.5;
                q.bottom = (q.bottom + q.top) * 0.5;
                break;
            case 3:
                q.left = (q.right + q.left) * 0.5;
                q.bottom = (q.bottom + q.top) * 0.5;
                break;
        }
        // sic: inverted strict tests let unordered x87 comparisons through, as retail does.
        if (!(q.left > pos[2]) && !(q.right < pos[0]) && !(q.top > pos[1]) && !(q.bottom < pos[3]))
            ch->Func_5684b0(pos, cb);
    }
}

// the callback for every item down the path of nodes containing pos
// 0x5685e0
void CQuadTreeNode::ForAllMatching(float* pos, void (*cb)(float*, void*)) {
    CQuadTreeNode* n = this;
    int s;
    do {
        for (CPtrNode* l = n->items.head; l; l = l->next)
            cb(pos, l->item);
        s = n->FindSector(pos);
        if (s == -1)
            break;
        CQuadTreeNode* child = n->children[s];
        if (!child)
            break;
        n = child;
    } while (true);
}

// removes item from this node's list (first hit) and from every child
// 0x568630
void CQuadTreeNode::DeleteItem(void* item) {
    for (CPtrNode* l = items.head; l; l = l->next)
        if (l->item == item) {
            items.DeleteItem(item);
            break;
        }
    for (int i = 0; i < 4; i++)
        if (children[i])
            children[i]->DeleteItem(item);
}

// 0x5686f0
CQuadTreePool::CQuadTreePool(int n, const char*) {
    // Reserve slots without constructing the nodes. Each node is constructed on allocation.
    typedef unsigned char Slot[sizeof(CQuadTreeNode)];
    objects = reinterpret_cast<CQuadTreeNode*>(new Slot[n]);
    flags = new PoolFlags[n];
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

// 0x568750 target: ?New@?$ObjectPool@VCQuadTreeNode@@@@QAEPAVCQuadTreeNode@@XZ
template CQuadTreeNode* ObjectPool<CQuadTreeNode>::New();

// 0x5687b0 target: ?Delete@?$ObjectPool@VCQuadTreeNode@@@@QAEXPAVCQuadTreeNode@@@Z
template void ObjectPool<CQuadTreeNode>::Delete(CQuadTreeNode*);

// 0x5687e0
void Func_5687e0() {
    if (!gQuadTreePool)
        gQuadTreePool = new CQuadTreePool(400, "QuadTreeNodes");
}

// 0x568860 target: ??2CQuadTreeNode@@SAPAXI@Z
void* CQuadTreeNode::operator new(size_t) { return gQuadTreePool->New(); }

// frees the slot: flag bit 7 set, firstFree moves back if this slot is earlier
// 0x568870 target: ??3CQuadTreeNode@@SAXPAX@Z
void CQuadTreeNode::operator delete(void* p) {
    gQuadTreePool->Delete((CQuadTreeNode*)p);
}

// leaves keep the items; inner nodes pass them to every child sector the rect touches
// 0x5688b0 target: ?AddItem@CQuadTreeNode@@QAEXPAXPBX@Z
// noinline: the original calls itself (children[i]->AddItem), so MSVC must not inline one level
__declspec(noinline) void CQuadTreeNode::AddItem(void* item, const void* rectArg) {
    const CRect& r = *(const CRect*)rectArg;
    if (depth == 0) {
        CPtrNode* n = PtrNodeSingleAlloc(8);
        if (n)
            n->item = item;
        n->next = items.head;
        items.head = n;
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (!InSector(r, i))
            continue;
        if (!children[i]) {
            CRect q = rect;
            SectorRect_568(q, i);
            CQuadTreeNode* c = new CQuadTreeNode(q, depth - 1);
            children[i] = c;
        }
        children[i]->AddItem(item, &r);
    }
}

// random point inside the rect: x in [x0, x0+|x1-x0|), y in [y0, y0+|y1-y0|), via rand() % int size
// 0x568060
int CQuadTreeNode::Func_568060(const CRect* r) {
    float midX = (rect.right + rect.left) * (float)0.5;
    float midY = (rect.top + rect.bottom) * (float)0.5;
    if (depth != 0) {
        bool below;
        if (r->bottom < midY) {
            below = false;
        } else {
            if (!(midY < r->top)) {
                return -1;
            }
            below = true;
        }
        if (r->right < midX) {
            return ((below != 0) - 1) & 2;
        }
        if (midX < r->left) {
            return (!below) * 2 + 1;
        }
    }
    return -1;
}

// 0x568680
void CQuadTreeNode::Func_568680(void* item, const CRect* r) {
    for (CPtrNode* l = items.head; l; l = l->next)
        if (l->item == item) {
            items.DeleteItem(item);
            break;
        }
    for (int i = 0; i < 4; i++)
        if (InSector(*r, i))
            children[i]->Func_568680(item, r); // sic: no null check on the child, as in the original
}

// 0x568360
void CQuadTreeNode::GetAll(CPtrList* out) {
    for (CPtrNode* l = items.head; l; l = l->next) {
        void* item = l->item;
        CPtrNode* n = PtrNodeSingleAlloc(8);
        if (n)
            n->item = item;
        else
            n = 0;
        n->next = out->head;
        out->head = n;
    }
    for (int i = 0; i < 4; i++)
        if (children[i])
            children[i]->GetAll(out);
}
