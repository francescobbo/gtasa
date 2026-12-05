#pragma once
struct CVector;
// CPathNode: shared class of the units' copies CPathNode_421, CPathNode_4234, CPathNode_42f, CPathNode_431, CPathNode_456, CPathNode_467, CPathNode_690, CPathNode_699 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPathNode {
public:
    void Func_690970(CVector* out);                 // 0x690970  (from unit_6939c0.cpp)
    CVector GetPos();                               // 0x421b80  (from CarCtrl.cpp)
    void Func_4507d0(float a0, float a1, float a2); // 0x4507d0 (from unit_44a000.cpp: x, y, z in 1/8 units into field_8/a/c)
    char pad_0[0x8];                                // +0x0 next / prev (gta-reversed CPathNode)
    short field_8;                                  // +0x8 x, 1/8 units (gta-reversed m_vPos: CompressedLargeVector)
    short field_a;                                  // +0xa y
    short field_c;                                  // +0xc z
    // +0xe: gta-reversed m_totalDistFromOrigin. The pedestrian-node loader (0x455ff0) stores 0x7ffe here as a
    // short, through pad_e. Kept as a byte pair: unit_427520.cpp reads the short at +0x10 as pad_e[2].
    char pad_e[0x2];
    short field_10;         // +0x10 m_wBaseLinkId (first link index of the node)
    short field_12;         // +0x12 m_wAreaId (pedestrian nodes: area + 0x40)
    short field_14;         // +0x14 m_wNodeId
    unsigned char field_16; // +0x16 path width
    char field_17;          // +0x17 flood fill
    unsigned char : 4;      // +0x18 low nibble: number of links (0x455ff0, 0x452280 read it as node[0x18] & 0xf)
    unsigned char f18_4 : 1;
    unsigned char f18_5 : 1;
    unsigned char f18_6 : 1;
    unsigned char f18_7 : 1;
    unsigned char f19_0 : 1;
    unsigned char f19_1 : 1;
    unsigned char f19_2 : 1;
    unsigned char f19_3 : 1;
    unsigned char f19_45 : 2;
    unsigned char : 2;
    unsigned char f1a_lo : 4; // +0x1a low nibble: set to 0xf by the pedestrian loader (0x455ff0)
    unsigned char f1a_hi : 4; // +0x1a high nibble: behaviour type (1 roadblock, 2 parking; gta-reversed, 0x450ce0 tests it)
    char pad_1b;
};
typedef char CPathNode_size_check[sizeof(CPathNode) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
