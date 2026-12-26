#pragma once
// CImgSlot: shared class of the units' copies CImgSlot_408, CImgSlot_5d2 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// streaming image (IMG) list: 8 slots of 0x30 (name, flag +0x28, file handle +0x2c)
class CImgSlot {
public:
    char name[0x28]; // +0x0
    char used;       // +0x28
    char pad[3];
    int handle;      // +0x2c
};
extern CImgSlot gImgs[8]; // 0x95c4d0
