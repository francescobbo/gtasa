#pragma once
// CAnimBlock: shared class of the units' copies CAnimBlock_4dd, CAnimBlock_5cb, CAnimBlock_6b3, CAnimBlock_la (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAnimBlock {
public:
    CAnimBlock() {
        name[0] = 0;
        refCnt = 0;
    }
    char name[0x10];
    char isLoaded; // +0x10 loaded (CTaskComplexSunbathe 0x65b180)
    char pad_11;
    short refCnt; // +0x12 cleared by the constructor (static initializer 0x899d90 of the 180 blocks)
    int firstAnimIdx; // +0x14 index of the block's first animation in gAnimations (Animation/AnimBlendAggregate.cpp)
    int numAnims;  // +0x18 the animation count (Animation/AnimBlendAggregate.cpp; was named refs)
    int groupId;     // +0x1c 0x20 bytes per block: the callers index the array with >> 5 / * 0x20
    void SetName_4dd9e0(const char* name); // 0x4dd9e0
};
typedef char CAnimBlock_size_check[sizeof(CAnimBlock) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
extern CAnimBlock gAnimBlocks[]; // 0xbd4b90
