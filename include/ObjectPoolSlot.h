#pragma once
// CObjectPoolSlot: shared class of the units' copies CObjectPoolSlot_5b6, CObjectPoolSlot_5b9 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CObjectPoolSlot {
public:
    char data[0x19c]; // a slot of the object pool (0xc018b4); CObject and the larger subclasses
};
typedef char CObjectPoolSlot_size_check[sizeof(CObjectPoolSlot) == 0x19c || sizeof(void*) != 4 ? 1 : -1];
