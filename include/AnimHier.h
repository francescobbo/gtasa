#pragma once
// CAnimHier: shared class of the units' copies CAnimHier_4d8, CAnimHier_4da, CAnimHier_4de (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is a copy's size check.
class CAnimHier {
public:
    char pad_0[0x18];
};
typedef char CAnimHier_size_check[sizeof(CAnimHier) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
extern CAnimHier gAnimations[]; // 0xbc6130
