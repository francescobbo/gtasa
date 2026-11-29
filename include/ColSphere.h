#pragma once
struct CVector;
// CColSphere: shared class of the units' copies CColSphere_4192, CColSphere_41aa60, CColSphere_4d1, CColSphere_527, CColSphere_69c, CColSphere_749 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CColSphere {
public:
    void Set(float r, const CVector& c); // 0x41aa60  (from unit_4ce300.cpp)
    void Set_41aa80(float r, const CVector& c, unsigned char surface, unsigned char piece, unsigned char light); // 0x41aa80
};
