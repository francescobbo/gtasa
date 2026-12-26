#pragma once
// CFileObjectInstance: shared class of the units' copies CFileObjectInstance_548, CFileObjectInstance_54862 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CFileObjectInstance {
public:
    float pos[3];  // +0x0 (CreateEntityForInstance 0x548020)
    float rot[4];  // +0xc quaternion
    int model;     // +0x1c
    unsigned flags; // +0x20 area / flags
    int lod;       // +0x24 lod index
};
typedef char CFileObjectInstance_size_check[sizeof(CFileObjectInstance) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
