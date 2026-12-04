#pragma once
struct CVector;
// CPathNode: shared class of the units' copies CPathNode_421, CPathNode_4234, CPathNode_42f, CPathNode_431, CPathNode_456, CPathNode_467, CPathNode_690, CPathNode_699 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPathNode {
public:
    void Func_690970(CVector* out); // 0x690970  (from unit_6939c0.cpp)
    CVector GetPos();               // 0x421b80  (from CarCtrl.cpp)
    char pad_0[0x8];                // +0x0 next / prev (gta-reversed CPathNode)
    short field_8;                  // +0x8 x, 1/8 units (gta-reversed m_vPos: CompressedLargeVector)
    short field_a;                  // +0xa y
    short field_c;                  // +0xc z
    char pad_e[0xe];
};
typedef char CPathNode_size_check[sizeof(CPathNode) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
