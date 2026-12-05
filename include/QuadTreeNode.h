#pragma once
// CQuadTreeNode: one node of a quad tree over a rect (the IPL tree 0x95bbb8, the collision tree 0x9e0558, the
// entry/exit tree 0x9e22a8). One definition for the former copies CQuadTreeNode_404/_405/_41b/_41c/_442/_4426/_568,
// CQuadTree, CQuadTreeSearch and CQuadTreeSearch_568 (names ours). Nodes come from a pool of 400 (gQuadTreePool).
#include <stddef.h>
#include "Rect.h"
#include "PtrList.h"
class CQuadTreeNode {
public:
    CRect rect;                  // +0x0 left, bottom, right, top
    CPtrList items;              // +0x10 the items kept here (leaves only: AddItem puts them where depth is 0)
    CQuadTreeNode* children[4];  // +0x14 sectors 0 .. 3 (see SectorRect: 0 left/top half, 1 right/top, 2 left/bottom, 3 right/bottom)
    int depth;                   // +0x24 0: leaf

    CQuadTreeNode(const CRect& r, int depth);                                   // 0x568320
    ~CQuadTreeNode();                                                           // 0x567fe0 frees the 4 children, then the item list
    static void* operator new(size_t size);                                     // 0x568860 (pool)
    static void operator delete(void* p);                                       // 0x568870 (pool)
    __declspec(noinline) int FindSector(float* pos);                            // 0x568100 child index containing pos, -1 in a leaf
    __declspec(noinline) bool InSector(const CRect& r, int sector);             // 0x568180
    void AddItem(void* item, const void* rect);                                 // 0x5688b0 (rect: a CRect, or an object that starts with one)
    void DeleteItem(void* item);                                                // 0x568630 removes item from this node and every child
    void GetAllMatching(const CRect& r, CPtrList* out);                         // 0x5683c0 every item of the nodes whose sectors overlap r, added to out
    void GetAllMatchingPos(float* pos, CPtrList* out);                          // 0x568440 every item down the path of nodes containing pos, added to out
    void ForAllMatching(float* pos, void (*cb)(float*, void*));                 // 0x5685e0 cb(pos, item) for every item down the path containing pos
    CQuadTreeNode* DeletingDtor_4045c0(unsigned char flags);                    // 0x4045c0 the compiler's ??_G, written out
    void Func_5684b0(float* pos, void (*cb)(float*, void*));                    // 0x5684b0 recursive, own items + children overlapping pos (a rect)
};
typedef char CQuadTreeNode_size_check[sizeof(CQuadTreeNode) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

// A list on the caller's stack that the quad tree queries (GetAllMatching, GetAllMatchingPos) fill; its
// nodes are freed at the end of the scope (the callers' destructor calls CPtrList::Flush, 0x567ec0).
struct CPtrListLocal : CPtrList {
    CPtrListLocal() { head = 0; }
    ~CPtrListLocal() { Flush(); }
};

extern CQuadTreeNode* gIplQuadTree;       // 0x95bbb8 the IPL files' bounds (3 levels over -3000 .. 3000, made by 0x405f90)
extern CQuadTreeNode* gColQuadTree;       // 0x9e0558 the collision files' bounds (3 levels, 0x41c180)
extern CQuadTreeNode* gEntryExitTree;     // 0x9e22a8 the entry/exits (4 levels, 0x4423b0)
