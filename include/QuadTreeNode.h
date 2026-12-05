#pragma once
// CQuadTreeNode: shared class of the units' copies CQuadTreeNode_404, CQuadTreeNode_405, CQuadTreeNode_41b, CQuadTreeNode_41c, CQuadTreeNode_442, CQuadTreeNode_4426, CQuadTreeNode_568 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CQuadTreeNode {
public:
    void AddItem(void* item, const void* rect);                 // 0x5688b0  (from IplStore.cpp)
    void DeleteItem(void* item);                                // 0x568630  (from unit_440b90.cpp)
    void GetAllMatching(const struct CRect* r, class CPtrList* out);           // 0x5683c0 every item whose rect overlaps r, added to out
    void GetAllMatchingPoint(const class CVector2D* p, class CPtrList* out);  // 0x568440 every item whose rect holds p
    void ForAllMatching(float* pos, void (*cb)(float*, void*)); // 0x5685e0  (from IplStore.cpp)
    CQuadTreeNode(const struct CRect& r, int depth);            // 0x568320
    ~CQuadTreeNode();                                           // 0x567fe0 frees the 4 children, then the item list at +0x10
    static void operator delete(void* p);                       // 0x568870 (pool)
    CQuadTreeNode* DeletingDtor_4045c0(unsigned char flags);    // 0x4045c0 the compiler's ??_G, written out
};
