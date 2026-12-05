#pragma once
// CAnimBlock: shared class of the units' copies CAnimBlock_4dd, CAnimBlock_5cb, CAnimBlock_6b3, CAnimBlock_la (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAnimBlock {
public:
    char pad_0[0x10];
    char field_10; // +0x10 loaded (CTaskComplexSunbathe 0x65b180)
    char pad_11[0x20 - 0x11]; // 0x20 bytes per block: the callers index the array with >> 5 / * 0x20
};
typedef char CAnimBlock_size_check[sizeof(CAnimBlock) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
extern CAnimBlock gAnimBlocks[]; // 0xbd4b90
