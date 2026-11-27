#pragma once
// CChain: shared class of the units' copies CChain_5b9, CChain_c09ae0 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is a copy's size check.
class CChain {
public:
    char pad_0[0x328];
};
typedef char CChain_size_check[sizeof(CChain) == 0x328 ? 1 : -1];
