#pragma once
// CColTrianglePlane: shared class of the units' copies CColTrianglePlane_41a, CColTrianglePlane_41c (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CColTrianglePlane {
public:
    void Set(const char* verts, const char* tri); // 0x41c350
    float Func_746380();                          // 0x746380 normal x (short at +0 / 4096)
    float Func_7463a0();                          // 0x7463a0 normal y (short at +2 / 4096)
    short normalX;                                // +0x0
    short normalY;                                // +0x2
    char pad_4[6];                                // elements are 10 bytes apart (unit_6ce0a7.cpp)
};
